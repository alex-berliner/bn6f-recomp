/*
 * battle/objects/blastman_attacks.c
 * Attack objects of BlastMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x1f_80C8098 ── */
/* t3_0x1f_80C8098 -- battle object task dispatcher.
 *
 * Reads the object's current phase (oBattleObject_CurState) and calls the
 * matching handler from the jump table at off_80C80AC:
 *   0 -> battleObject_initActionPhase_80C80B8  (begin the object's action phase)
 *   1 -> battleObject_updateCollisionPerFrame_80C8100
 *   2 -> object_genericDestroy                 (remove the object)
 * The handler is entered with r0 = current state and r1 = its own table
 * entry (the original loads both right before `mov lr, pc; bx r1`); every
 * other register, including the object pointer in r5, passes through
 * untouched.  The original tail-calls the handler, so whatever the handler
 * leaves in r5/r8-r12 is this function's result; here the handler returns
 * into our helper and the adapter returns straight to the caller, which
 * touches nothing in between and leaves those registers exactly as the
 * handler set them. */

/* the handlers of off_80C80AC (typed functions, called directly) */
void battleObject_initActionPhase(BattleObject *object);
void collision_step(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Run the handler selected by the object's current state.  No result value:
 * the handler's effects are the guest register/memory state it leaves
 * behind (r5, r8-r12 and its memory writes), which the guest call has
 * already put in place. */
static void dispatch_object_state_t3_0x1f_80C8098(BattleObject *object) {
    u32 state = object->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        battleObject_initActionPhase(object);
        break;
    case CUR_STATE_UPDATE:
        collision_step(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf746b510) */
        break;
    }
}

Next t3_0x1f_80C8098(void) {
    dispatch_object_state_t3_0x1f_80C8098(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initActionPhase_80C80B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initActionPhase_80C80B8(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battleObject_initActionPhase_80C80B8(
    BattleObject *object) {
    return create_collision_data(object).data;
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_battleObject_initActionPhase_80C80B8(CollisionData *r0, u32 table_self,
                                                                                      u32 table_target,
                                                                                      u32 hit_modifier,
                                                                                      BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_battleObject_initActionPhase_80C80B8(u32 hit_effect,
                                                                                          BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    COLLISION_SELF_TYPE_battleObject_initActionPhase_80C80B8 = 4,
    COLLISION_TARGET_TYPE_battleObject_initActionPhase_80C80B8 = 5,
    COLLISION_HIT_MODIFIER_battleObject_initActionPhase_80C80B8 = 3,
    ENTRY_EFFECT_Z = 0x20 << 16,
    ENTRY_EFFECT_PARAMS = 0,
    ACTION_ENTRY_SOUND = 0x106
};

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline u32 spawn_entry_effect(u32 x, u32 y, u32 z, u32 params) {
    SpawnedBattleObject result = spawn_type4(0, x, y, z, params);
    return result.neighbor_or_slot_mask;
}

/* battleObject_initActionPhase_80C80B8: 080C80B8-080C8100 THUMB, bn6f asm31.s:36737
 *
 * Once the object's collision data is set up, present it, spawn its effect
 * and play the sound, then enter the action phase. If no collision data
 * could be created, free the object's memory and stop. */
void battleObject_initActionPhase(BattleObject *object) {
    call_object_setCoordinatesFromPanels_battleObject_initActionPhase_80C80B8(object);
    object->ZCoord = 0;

    CollisionData *created = call_object_createCollisionData_battleObject_initActionPhase_80C80B8(object);
    if (created == NULL) {
        /* No collision data: release the object and stop. */
        release_battle_object_memory(object);
        return;
    }

    /* Set up the collision data, show the hit effect and present it. */
    call_object_setupCollisionData_battleObject_initActionPhase_80C80B8(
        created, COLLISION_SELF_TYPE_battleObject_initActionPhase_80C80B8,
        COLLISION_TARGET_TYPE_battleObject_initActionPhase_80C80B8,
        COLLISION_HIT_MODIFIER_battleObject_initActionPhase_80C80B8, object);
    call_object_setCollisionHitEffect_battleObject_initActionPhase_80C80B8(1, object);
    present_collision_data(object);

    /* Spawn the entry effect at the object's position. */
    u32 sound_param = spawn_entry_effect(object->XCoord, object->YCoord, ENTRY_EFFECT_Z, ENTRY_EFFECT_PARAMS);

    play_sound_effect(ACTION_ENTRY_SOUND, sound_param);

    /* Enter the action phase. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initActionPhase_80C80B8(void) {
    u32 entry_r4 = R4;
    u32 object_address = R5;
    battleObject_initActionPhase(G(BattleObject, R5));
    R4 = entry_r4;
    R5 = object_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateCollisionPerFrame_80C8100 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 step_object_forward(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

/* Per-frame update of an object that steps ahead: take its collision off the panels, and outside time stop
 * run its step and put the collision back. A hit or the end of the battle destroys it. */
void collision_step(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0 || object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    if (battle_time_stop_flag() == 0) {
        if (object->CurAction == 0) { /* the handler table has one entry */
            step_object_forward(object);
        }
        present_collision_data(object);
    }
}

/* battleObject_updateCollisionPerFrame_80C8100(r5 = battle object) */
Next battleObject_updateCollisionPerFrame_80C8100(void) {
    collision_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_stepForwardPanelOnTimer_80C8144 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
highlight_result highlight_panel(u32 column, u32 row);

enum {
    STEPPER_COUNTING = 4,             /* CurPhase once the countdown runs */
    STEPPER_EFFECT_HEIGHT = 32 << 16, /* of the effect at each step, 16.16 */
    STEPPER_SOUND = 0x106,
};

/* Moves the object one panel ahead each time its countdown (Param2 frames) ends, with an effect and a
 * sound, and highlights its panel. Off the field it destroys itself. Returns whether its panel
 * was highlighted. */
u32 step_object_forward(BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = STEPPER_COUNTING;
        object->Timer = object->Param2;
    }
    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left <= 0) {
        object->PanelX += front_direction_of(object).facing_multiplier;
        if (panel_on_grid(object->PanelX, object->PanelY).valid == 0) {
            clear_collision_region_object_clearCollisionRegion(object);
            object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return 0;
        }
        set_coordinates_from_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);
        object->Timer = object->Param2;
        spawn_effect_object_0(object->XCoord, object->YCoord, STEPPER_EFFECT_HEIGHT, 0);
        play_sound_effect(STEPPER_SOUND, 0);
    }
    return highlight_panel(object->PanelX, object->PanelY).highlighted;
}

/* battleObject_stepForwardPanelOnTimer_80C8144(r5 = battle object) -> r1 */
Next battleObject_stepForwardPanelOnTimer_80C8144(void) {
    u32 saved_r4 = R4;
    R1 = step_object_forward(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnProjectileAtPanel_80C81A6 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PROJECTILE_SPAWN_ID = 0x1F,   /* type-3 object spawned by this function */
    PROJECTILE_OBJECT_FLAG = 0x10 /* header flag set on the new projectile */
};

/* Spawn a projectile on the given panel, on the same side and facing as the source object.
 * The result always hands the source object back to the caller. */
PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6
spawn_panel_object_battleObject_spawnProjectileAtPanel_80C81A6(u32 panelX, u32 panelY, u32 element, u32 arg3, u32 arg4,
                                                               BattleObject *sourceObj, u32 damage) {
    BattleObject *projectile = spawn_type3(PROJECTILE_SPAWN_ID, panelY, element, arg3, arg4).object;

    if (projectile == NULL) {
        return (PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6){panelX, element, (uintptr_t)sourceObj};
    }

    projectile->PanelX = panelX;
    projectile->PanelY = panelY;
    projectile->Element = element;
    projectile->DamageAndStaminaDamageCounterDisabler = damage;

    u32 allianceAndFlip = sourceObj->AllianceAndDirectionFlip;
    projectile->AllianceAndDirectionFlip = allianceAndFlip;

    projectile->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return (PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6){PROJECTILE_OBJECT_FLAG, allianceAndFlip,
                                                                          (uintptr_t)sourceObj};
}

Next battleObject_spawnProjectileAtPanel_80C81A6(void) {
    PanelSpawnResult_battleObject_spawnProjectileAtPanel_80C81A6 res =
        spawn_panel_object_battleObject_spawnProjectileAtPanel_80C81A6(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── t3_0x20_80C81CC ── */
u32 battleObject_initSpriteAndEnterUpdate(BattleObject *object);
BattleObject *battle_object_action_update(BattleObject *obj);
u32 sub_80C829C_body(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* t3_0x20_80C81CC: per-frame tick of this battle object. Runs the handler for
 * its current state, then steps its sprite with the paused-object update.
 * Returns the object the handler leaves current. */
static BattleObject *t3_update_object(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        battleObject_initSpriteAndEnterUpdate(object);
        break;
    case CUR_STATE_UPDATE:
        /* this handler can leave a different object current */
        object = battle_object_action_update(object);
        break;
    case CUR_STATE_DESTROY:
        sub_80C829C_body(object);
        break;
    default:
        /* past the end of the table: not a valid state */
        break;
    }

    /* The entry values passed here only feed the sprite update's leftover
     * results, which nothing reads after this tick. */
    step_paused_sprite(object);
    return object;
}

/* The object output is the one the state handler left current. */
Next t3_0x20_80C81CC(void) {
    R5 = (u32)(uintptr_t)t3_update_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndEnterUpdate_80C81F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initSpriteAndEnterUpdate_80C81F0(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_battleObject_initSpriteAndEnterUpdate_80C81F0(u32 flags2, u32 category, u32 index,
                                                                                  ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndEnterUpdate_80C81F0 =
        0x80, /* sprite_load settings for this object's sprite */
    OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndEnterUpdate_80C81F0 = 8,
    OBJECT_SPRITE_INDEX_battleObject_initSpriteAndEnterUpdate_80C81F0 = 0xC,
    DEFAULT_ANIMATION = 0xD
};

/* battleObject_initSpriteAndEnterUpdate_80C81F0: set up a battle object's sprite,
 * make it visible, play its default animation, and enter the update state.
 * Takes the object pointer and returns it unchanged. */
u32 battleObject_initSpriteAndEnterUpdate(BattleObject *object) {
    call_object_setCoordinatesFromPanels_battleObject_initSpriteAndEnterUpdate_80C81F0(object);
    object->Z16 = 0;

    call_sprite_load_battleObject_initSpriteAndEnterUpdate_80C81F0(
        OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndEnterUpdate_80C81F0,
        OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndEnterUpdate_80C81F0,
        OBJECT_SPRITE_INDEX_battleObject_initSpriteAndEnterUpdate_80C81F0, (ObjectHeader *)object);
    call_sprite_noShadow((ObjectHeader *)object);

    object->Flags |= OBJECT_FLAG_VISIBLE;

    object->CurAnim = DEFAULT_ANIMATION;
    object->CurAnimCopy = DEFAULT_ANIMATION;
    call_sprite_setAnimation(DEFAULT_ANIMATION, (ObjectHeader *)object);
    call_sprite_loadAnimationData((ObjectHeader *)object);

    /* Palette 0, then copy the object's flip state to the sprite */
    call_sprite_setPalette(0, (ObjectHeader *)object);
    call_sprite_setFlip(call_object_getFlip(object), (uintptr_t)object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)object;
}

/* battleObject_initSpriteAndEnterUpdate_80C81F0: inputs r5 (lr), outputs r5 */
Next battleObject_initSpriteAndEnterUpdate_80C81F0(void) {
    R5 = battleObject_initSpriteAndEnterUpdate(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_followLeaderActionTick_80C8232 ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
BattleObject *battleObject_runPhase4AndDestroy(u32 scan_param, BattleObject *obj);

/* Byte offsets into the follower's action table (off_80C8264), as held in CurAction. */
enum { FOLLOWER_ACTION_RUN_PHASE4 = 0 };

/* Per-frame update for a battle object that follows a leader object.
 * If the battle-over check returns nonzero, or the leader has left its
 * follow-owner action, the object is marked for destruction. Otherwise, while
 * time is not stopped, the handler for the object's current action runs. */

/* Mark the object for destruction in its state/action/phase word. */
static void destroy_battle_object_sub_80C8232(BattleObject *obj) {
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Run the handler for the object's current action and return the object
 * pointer the handler leaves behind. */
static BattleObject *run_current_action_handler(u32 scan_param, BattleObject *obj) {
    switch (obj->CurAction) {
    case FOLLOWER_ACTION_RUN_PHASE4:
        return battleObject_runPhase4AndDestroy(scan_param, obj);
    default:
        /* past the end of the one-entry table: out of domain */
        break;
    }
    return obj;
}

BattleObject *battle_object_action_update(BattleObject *obj) {
    BattleOverResult battle_check = check_battle_over();
    BattleObject *leader;

    if (battle_check.result != 0) {
        destroy_battle_object_sub_80C8232(obj);
        return obj;
    }

    leader = obj->RelatedObject1Ptr;
    if (leader->CurAction != CUR_ACTION_FOLLOW_OWNER) {
        destroy_battle_object_sub_80C8232(obj);
        return obj;
    }

    /* Time stop holds the action in place: skip the handler while it is active. */
    if (battle_time_stop_flag() != 0) {
        return obj;
    }

    /* The handler's scan parameter is the battle state address left by the battle-over check. */
    return run_current_action_handler((uintptr_t)battle_check.battleState, obj);
}

/* battleObject_followLeaderActionTick_80C8232(r5 = battle object) -> r5 */
Next battleObject_followLeaderActionTick_80C8232(void) {
    R5 = (u32)(uintptr_t)battle_object_action_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runPhase4AndDestroy_80C8268 ── */
panel_sweep_result sweep_panels_ahead(u32 reach, u32 spawn_z, BattleObject *object);
void run_panel_effects(BattleObject *object, u32 effect_state);

void highlight_front_panels_battleObject_highlightFrontPanels_80C8310(BattleObject *object, s32 count);
/* generated wrapper: battleObject_highlightFrontPanels_80C8310 calls its typed function highlight_front_panels_battleObject_highlightFrontPanels_80C8310 directly (C values, no guest registers) */
static inline void call_battleObject_highlightFrontPanels_80C8310(u32 r0, BattleObject *object) {
    highlight_front_panels_battleObject_highlightFrontPanels_80C8310(object, (s32)r0);
}

/* battleObject_runPhase4AndDestroy
 * On the first call (phase 0) this enters phase 4, arms the timer from Param2 and
 * runs the two setup calls. Every call then counts the timer down: while it is still
 * running the front panels are highlighted, and when it runs out the object is destroyed.
 * scan_param is passed on to the panel scan, whose carried value goes to the panel effects.
 * Returns the object. */
BattleObject *battleObject_runPhase4AndDestroy(u32 scan_param, BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

        panel_sweep_result sweep = sweep_panels_ahead(obj->Param3, scan_param, obj);

        obj->Timer = obj->Param2;
        obj->Timer2 = 1;

        run_panel_effects(obj, sweep.z_or_pool_end);
    }

    /* Count the timer down. Signed, so a timer already at 0 goes negative and expires. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer > 0) {
        call_battleObject_highlightFrontPanels_80C8310(obj->Param3, obj);
    } else {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return obj;
}

/* battleObject_runPhase4AndDestroy_80C8268: r3 r5 -> r5 */
Next battleObject_runPhase4AndDestroy_80C8268(void) {
    u32 keep_a = R4, keep_b = R6, keep_c = R7;
    R5 = (u32)battleObject_runPhase4AndDestroy(R3, G(BattleObject, R5));
    R4 = keep_a;
    R6 = keep_b;
    R7 = keep_c;
    RETURN_TO_CALLER();
}

/* ── battleObject_runOneFrameAndDestroy_80C829C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void battle_runObjects(BattleObject *table_base);
/* generated wrapper: battle_runObjects_80C8368 calls its typed function battle_runObjects directly (C values, no guest registers) */
static inline void call_battle_runObjects_80C8368(BattleObject *table_base) {
    battle_runObjects(table_base);
}

/* object_genericDestroy: releases the object's panel tile reserves, collision data and memory.
 * The object pointer is passed back unchanged. */
void destroy_battle_object_object_genericDestroy(BattleObject *battleObject);

/* battleObject_runOneFrameAndDestroy_80C829C: run one frame of battle object updates for the object,
 * then destroy it. The object is returned as it was passed in. */
u32 sub_80C829C_body(BattleObject *object) {
    call_battle_runObjects_80C8368(object);
    destroy_battle_object_object_genericDestroy(object);
    return (uintptr_t)object;
}

Next battleObject_runOneFrameAndDestroy_80C829C(void) {
    R5 = sub_80C829C_body(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelHitObject_80C82A8 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_HIT_OBJECT_INDEX = 0x20 /* type 3 object spawned for a panel hit */
};

/* What the spawn leaves for the caller: the new object's header flags and copied alliance/direction,
 * or the panel Y and element unchanged when no object could be spawned. */

/* Spawns a panel hit object. If a slot was free, gives it the panel position, element,
 * related object and damage-counter disabler, copies the related object's alliance and
 * direction, and lets it update during timestop. */
PanelHitSpawnResult spawn_panel_object_sub_80C82A8(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                   u32 counter_disabler, BattleObject *related_obj) {
    PanelHitSpawnResult result;
    SpawnedBattleObject spawn = spawn_type3(PANEL_HIT_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);

    if (spawn.object == NULL) {
        result.header_flags = panel_y;
        result.alliance = element;
        return result;
    }

    BattleObject *new_obj = spawn.object;

    new_obj->PanelX = panel_x;
    new_obj->PanelY = panel_y;
    new_obj->Element = element;
    new_obj->RelatedObject1Ptr = related_obj;
    new_obj->DamageAndStaminaDamageCounterDisabler = counter_disabler;

    result.alliance = related_obj->AllianceAndDirectionFlip;
    new_obj->AllianceAndDirectionFlip = result.alliance;

    new_obj->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    result.header_flags = new_obj->Flags;
    return result;
}

Next battle_spawnPanelHitObject_80C82A8(void) {
    u32 related_object = R5;
    PanelHitSpawnResult out = spawn_panel_object_sub_80C82A8(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    R2 = out.header_flags;
    R5 = related_object;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnAheadPanelEffectLine_80C82D0 ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 spawn_linked_object_battleObject_spawnLinkedEffect_80CC9FC(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                                                               u32 spawnArg4, BattleObject *relatedObj, u32 damage,
                                                               u32 effect_flags);

enum {
    /* packed extra variables given to every effect of the line */
    PANEL_EFFECT_EXTRA_VARS = 0x4050101,
    /* fixed low and high bytes of every effect's flags word */
    PANEL_EFFECT_FLAGS_LOW = 3,
    PANEL_EFFECT_FLAGS_HIGH = 0x0B
};

/* Damage word (with the stamina damage counter disabler) each effect inherits. */
static u32 panel_effect_damage(BattleObject *object) {
    return object->DamageAndStaminaDamageCounterDisabler;
}

/* Flags word of each effect: the object's Param2 between the two fixed bytes. */
static u32 panel_effect_flags(BattleObject *object) {
    return PANEL_EFFECT_FLAGS_LOW | (object->Param2 << 16) | (PANEL_EFFECT_FLAGS_HIGH << 24);
}

/* Spawns the linked panel effect Param3 times (at least once). Effect n aims at the
 * panel n steps ahead of the object's own panel, in the direction it faces. Each
 * spawn's result is the next spawn's fourth argument. Returns the object unchanged. */
void run_panel_effects(BattleObject *object, u32 effect_state) {
    s32 step = 1;
    do {
        u32 front_direction = front_direction_of(object).facing_multiplier;
        u32 target_x = front_direction * step + object->PanelX;

        effect_state = spawn_linked_object_battleObject_spawnLinkedEffect_80CC9FC(
            target_x, object->PanelY, object->Element, effect_state, PANEL_EFFECT_EXTRA_VARS, object->RelatedObject1Ptr,
            panel_effect_damage(object), panel_effect_flags(object));
        step++;
    } while (step <= object->Param3);
}

/* battleObject_spawnAheadPanelEffectLine_80C82D0(r5 = object, r3 = first effect's spawn argument) */
Next battleObject_spawnAheadPanelEffectLine_80C82D0(void) {
    run_panel_effects(G(BattleObject, R5), R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_highlightFrontPanels_80C8310 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battleObject_highlightFrontPanels_80C8310(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battleObject_highlightFrontPanels_80C8310(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

/* Highlight the panels in front of a battle object, one per step.
 * Step k (k = 1..count) lights the panel k cells ahead of the object's own panel,
 * in the object's facing direction. Runs at least once, as the original does. */
void highlight_front_panels_battleObject_highlightFrontPanels_80C8310(BattleObject *object, s32 count) {
    s32 step = 1;
    do {
        u32 front_direction = call_object_getFrontDirection_battleObject_highlightFrontPanels_80C8310(object);
        u32 panel_x = object->PanelX;
        u32 panel_y = object->PanelY;
        call_object_highlightPanel_battleObject_highlightFrontPanels_80C8310(front_direction * step + panel_x, panel_y);
        step++;
    } while (step <= count);
}

/* battleObject_highlightFrontPanels_80C8310(r0 = count, r5 = object) */
Next battleObject_highlightFrontPanels_80C8310(void) {
    highlight_front_panels_battleObject_highlightFrontPanels_80C8310(G(BattleObject, R5), (s32)R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_scanPanelsAhead_80C832E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80C832E(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_80C832E(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

SpawnedBattleObject spawn_panel_object_battle_spawnPanelObjectAndLink_80E1B1E(u32 panelX, u32 panelY, u32 spawnY,
                                                                              u32 spawnZ, u32 spawnParams,
                                                                              const BattleObject *sourceObj,
                                                                              BattleObject **ownerSlot);

/* Walks outward from the object's panel along its facing, one step at a time, while
 * step <= reach (the first step is always tried). Stops at the first panel outside
 * the grid; every panel before that gets a panel object spawned and linked to the
 * step's slot in the object's extra variables.
 * The carried value and object that each spawn leaves are used by the next step. */
panel_sweep_result sweep_panels_ahead(u32 reach, u32 carried_value, BattleObject *object) {
    s32 step = 1;

    do {
        u32 direction = call_object_getFrontDirection_sub_80C832E(object);
        u32 panel_x = direction * step + object->PanelX;
        u32 panel_y = object->PanelY;

        if (call_object_isValidPanel_sub_80C832E(panel_x, panel_y) == 0) {
            break;
        }

        /* One 4-byte target-list slot per step of distance. */
        u32 slot_offset = (step - 1) << 2;

        SpawnedBattleObject spawned = spawn_panel_object_battle_spawnPanelObjectAndLink_80E1B1E(
            panel_x, panel_y, slot_offset, carried_value, step, object,
            (BattleObject **)&object->ExtraVars[slot_offset]);

        carried_value = spawned.z_or_pool_end;

        step++;
    } while (step <= (s32)reach);

    return (panel_sweep_result){carried_value, object};
}

/* battleObject_scanPanelsAhead_80C832E(reach, carried value, object) -> carried value, object */
Next battleObject_scanPanelsAhead_80C832E(void) {
    /* The object stays the caller's; the spawns use other registers that the original keeps. */
    u32 keep_a = R4, object = R5, keep_b = R6, keep_c = R7;
    panel_sweep_result swept = sweep_panels_ahead(R0, R3, G(BattleObject, R5));
    R3 = swept.z_or_pool_end;
    R4 = keep_a;
    R5 = object;
    R6 = keep_b;
    R7 = keep_c;
    RETURN_TO_CALLER();
}

/* ── battle_runObjects_80C8368 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_object_field8_if_valid(BattleObject *object);
/* generated wrapper: battleObject_setStateIfNonNull_80E1B3C calls its typed function set_object_field8_if_valid directly (C values, no guest registers) */
static inline void call_sub_80E1B3C(BattleObject *object) {
    set_object_field8_if_valid(object);
}

enum { SUBORDINATE_SLOT_COUNT = 5 };

/* Layout of the owner's ExtraVars as this function uses it: its attached objects. */
typedef struct {
    BattleObject *Subordinates[SUBORDINATE_SLOT_COUNT];
} SubordinateObjectVars;

/* Update each object attached to the owner, skipping empty slots. */
void battle_runObjects(BattleObject *table_base) {
    /* the exported interface passes the owner object as a u32 */
    BattleObject *owner = table_base;
    SubordinateObjectVars *vars = (SubordinateObjectVars *)owner->ExtraVars;

    for (u32 slot = 0; slot < SUBORDINATE_SLOT_COUNT; slot++) {
        BattleObject *object = vars->Subordinates[slot];
        if (object != NULL) {
            call_sub_80E1B3C(object);
        }
    }
}

/* battle_runObjects_80C8368: r5 = owner object; no outputs. */
Next battle_runObjects_80C8368(void) {
    battle_runObjects(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x21_80C8388 ── */
void step_paused_sprite(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);
void init_flying_attack(BattleObject *obj);
void update_attack_object_sub_80C8498(BattleObject *self);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

enum {
    /* CurState values: byte offsets of the handlers in the state table */

    /* Param1 of the variant whose sprite follows the timestop rules */
    PARAM1_TIMESTOP_SPRITE_t3_0x21_80C8388 = 4,
};

/* Per-frame update of battle object type 3, index 0x21 (a flying attack): run
 * the handler for the current state, then advance its sprite. */
static void update_flying_attack(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_flying_attack(obj);
        break;
    case CUR_STATE_UPDATE:
        update_attack_object_sub_80C8498(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* no other state exists */
        break;
    }

    /* The sprite updates take leftover values and flags only to hand them back,
     * and nothing here reads them. */
    if (obj->Param1 == PARAM1_TIMESTOP_SPRITE_t3_0x21_80C8388) {
        ObjectHeader *header = (ObjectHeader *)obj;

        advance_sprite_timestop(header, header, obj, 0, 0, false, false);
    } else {
        step_paused_sprite(obj);
    }
}

Next t3_0x21_80C8388(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_flying_attack(G(BattleObject, object));
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initFlyingAttack_80C83B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80C83B8(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);

enum {
    FLYING_ATTACK_SPRITE_LOAD_FLAGS = 0x80,
    FLYING_ATTACK_SPRITE_CATEGORY = 8,
    FLYING_ATTACK_SPRITE_INDEX = 0xC,
    FLYING_ATTACK_SELF_COLLISION_TYPE = 4,
    FLYING_ATTACK_TARGET_COLLISION_TYPE = 5,
    FLYING_ATTACK_HIT_MODIFIER = 3
};

/* Init state of a flying attack object.
 * Param1 selects its speed, Param2 its direction (left, right, up, down). */
void init_flying_attack(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_sub_80C83B8(obj);
    obj->ZCoord = 0;

    /* velocity = unit direction vector * speed */
    u32 speed = byte_80C8454[obj->Param1];
    const Rec_byte_80C846C *direction_vector = &byte_80C846C[obj->Param2];
    s32 dir_x = direction_vector->unk_00;
    s32 dir_y = direction_vector->unk_01;
    obj->XVelocity = dir_x * speed;
    obj->YVelocity = dir_y * speed;

    /* lifetime in frames = distance to cover in this direction / speed */
    u32 distance = byte_80C8488[obj->Param2];
    obj->Timer = bios_divide(distance, speed).quotient;

    /* sprite: no shadow, animation and flip depend on the direction */
    ObjectHeader *header = (ObjectHeader *)obj;
    load_object_sprite_sprite_load(FLYING_ATTACK_SPRITE_LOAD_FLAGS, FLYING_ATTACK_SPRITE_CATEGORY,
                                   FLYING_ATTACK_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    u32 animation = dword_80C8480[obj->Param2];
    obj->CurAnim = animation;
    obj->CurAnimCopy = animation;
    set_sprite_animation_sprite_setAnimation(header, animation);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
    set_sprite_flip_sprite_setFlip(dword_80C8478[obj->Param2], (uintptr_t)obj);

    /* collision: give up on the object if none can be allocated */
    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }
    u32 frozen_self_flags = FLYING_ATTACK_TARGET_COLLISION_TYPE;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, FLYING_ATTACK_SELF_COLLISION_TYPE,
                                                FLYING_ATTACK_TARGET_COLLISION_TYPE, FLYING_ATTACK_HIT_MODIFIER,
                                                &frozen_self_flags);
    set_collision_hit_effect(obj, 1);
    present_collision_data(obj);

    /* advance to the update state */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initFlyingAttack_80C83B8(r5 = battle object, r8) */
Next battleObject_initFlyingAttack_80C83B8(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_flying_attack(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickAttackCollision_80C8498 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
highlight_result move_by_velocity_expire_on_timer(BattleObject *obj);

enum {
    /* byte offset of the movement routine in the action table */
    ACTION_MOVE_BY_VELOCITY = 0,
};

/* Per-frame update of an attack object: refresh its collision, then either destroy it
 * (battle over, or it has hit something) or move it and present its collision again. */
void update_attack_object_sub_80C8498(BattleObject *self) {
    remove_collision_data_object_removeCollisionData(self);
    spawn_collision_effect(self);

    bool finished = check_battle_over().result != 0;
    if (!finished) {
        finished = self->CollisionDataPtr->FlagsFromCollision != 0;
    }

    if (finished) {
        clear_collision_region_object_clearCollisionRegion(self);
        self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Time stop freezes movement, except for objects whose Param1 is 4. */
    bool moves = self->Param1 == BATTLE_OBJECT_PARAM1_MOVE;
    if (!moves) {
        moves = battle_time_stop_flag() == 0;
    }

    if (moves) {
        switch (self->CurAction) {
        case ACTION_MOVE_BY_VELOCITY:
            move_by_velocity_expire_on_timer(self);
            break;
        default: /* past the end of the action table: out of domain */
            break;
        }
    }

    present_collision_data(self);
}

Next battleObject_tickAttackCollision_80C8498(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_attack_object_sub_80C8498(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectMoveByVelocityExpireOnTimer ── */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
highlight_result highlight_panel(u32 panel, u32 arg1);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Advance the object by its velocity, update its panels and collision, and
 * highlight the panel it is on. When its timer runs out, remove its collision
 * and move it to the destroy state.
 * Returns the result of the panel highlight, cleared to zero once the
 * collision has been removed. */
highlight_result move_by_velocity_expire_on_timer(BattleObject *obj) {
    /* the header declares X and Y as 16 bits wide, but the movement updates
     * the whole 32-bit position word that starts at each of them */
    u32 *position_x = (u32 *)&obj->X;
    u32 *position_y = (u32 *)&obj->YFraction;
    *position_x += obj->XVelocity;
    *position_y += obj->YVelocity;

    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
    highlight_result highlight = highlight_panel(obj->PanelX, obj->PanelY);

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left <= 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        /* removing the collision leaves zero behind */
        highlight = (highlight_result){0};
        /* also resets the action, phase and phase-initialized bytes */
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return highlight;
}

/* battle_objectMoveByVelocityExpireOnTimer(r5 = battle object) -> r1 */
Next battle_objectMoveByVelocityExpireOnTimer(void) {
    /* the original preserves r4 and r6 across the callees */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    R1 = move_by_velocity_expire_on_timer(G(BattleObject, R5)).highlighted;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject21 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType3 calls its typed function spawn_type3 directly (C values, no guest registers) */
static inline BattleObject *call_object_spawnType3_battle_spawnObject21(u32 index, u32 x, u32 y, u32 z, u32 params) {
    return G(BattleObject, spawn_type3(index, x, y, z, params).object);
}

#define BATTLE_OBJECT21_ID   0x21
#define OBJECT21_HEADER_FLAG 0x10

/* Spawn an object on the requested panel with the parent's alliance and facing. */
SpawnObject21Result spawn_object21(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                   BattleObject *parent, u32 damage) {
    BattleObject *object =
        call_object_spawnType3_battle_spawnObject21(BATTLE_OBJECT21_ID, panelY, element, spawnArg3, spawnArg4);

    if (object == NULL) {
        return (SpawnObject21Result){panelX, panelY, element};
    }

    ObjectHeader *header = (ObjectHeader *)object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    u32 headerFlags = header->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    header->Flags = headerFlags;

    return (SpawnObject21Result){OBJECT21_HEADER_FLAG, headerFlags, allianceAndFlip};
}

Next battle_spawnObject21(void) {
    u32 parentAddress = R5;
    SpawnObject21Result result = spawn_object21(R0, R1, R2, R3, R4, G(BattleObject, parentAddress), R6);
    R2 = result.panelYOrFlags;
    R5 = parentAddress;
    RETURN_TO_CALLER();
}

/* ── t3_0x44_80CC944 ── */
/* the handlers of off_80CC958 (typed functions, called directly) */
void init_attack_object(BattleObject *obj);
void update_action_hitbox(BattleObject *object, u32 r4, u32 r7, u32 r8);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Battle object state dispatcher (task type 3 handler).
 *
 * The object's current-state byte indexes the handler table at off_80CC958:
 *   0 -> battleObject_setupAttackHitbox_80CC964, 1 -> battleObject_updateActionHitbox_80CC9AA, 2 -> object_genericDestroy
 * (a state past the end reads whatever follows the table, as in the original).
 *
 * The chosen handler is tail-called with the state byte as its first argument and
 * its own table entry as its second, and it returns straight to this function's
 * caller. The handler's register state therefore IS this function's result: the
 * callee leaves the outputs in the guest register file and they must not be
 * re-written here. */

/* Read the object's state byte, look up its handler in the table and run it. */
static void dispatch_battle_object_state_t3_0x44_80CC944(BattleObject *object, u32 panel_r8, u32 arg4, u32 arg7) {
    u32 state = object->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_attack_object(object);
        break;
    case CUR_STATE_UPDATE:
        update_action_hitbox(object, arg4, arg7, panel_r8);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf741b510) */
        break;
    }
}

Next t3_0x44_80CC944(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    dispatch_battle_object_state_t3_0x44_80CC944(G(BattleObject, R5), R8, R4, R7);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_setupAttackHitbox_80CC964 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

/* Sets up an invisible hitbox on its panel. Its spawner has chosen everything: collision types (Param4,
 * Param3), hit modifier, status effect and lifetime (ExtraVars), hit effect (Param2), region (Param1).
 * Without free collision data it frees itself. */
void init_attack_object(BattleObject *hitbox) {
    set_coordinates_from_panels(hitbox);
    hitbox->ZCoord = 0;

    CollisionData *collision = create_collision_data(hitbox).data;
    if (collision == NULL) {
        release_battle_object_memory(hitbox);
        return;
    }
    u32 frozen_self_flags = hitbox->Param3;
    setup_collision_data_reporting_frozen_flags(collision, hitbox, hitbox, hitbox->Param4, hitbox->Param3,
                                                hitbox->ExtraWord60, &frozen_self_flags);
    set_collision_hit_effect(hitbox, hitbox->Param2);
    collision->Region = hitbox->Param1;
    if (hitbox->ExtraWord64 != 0) {
        set_collision_status_effect(hitbox->ExtraWord64, hitbox);
    }
    present_collision_data(hitbox);
    hitbox->Timer = hitbox->ExtraWord68;
    hitbox->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_setupAttackHitbox_80CC964(r5 = battle object) */
Next battleObject_setupAttackHitbox_80CC964(void) {
    u32 saved_r4 = R4;
    init_attack_object(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateActionHitbox_80CC9AA ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Per-alliance masks of collision flags that end the hitbox when set */
#define HITBOX_END_FLAGS_BY_ALLIANCE byte_80CC9F4

/* ExtraVars of an action hitbox, layout as this function uses it */
typedef struct {
    u8 pad_00[0xC];
    u32 OwnerAction; /* the owner's action for which the hitbox stays alive */
} ActionHitboxVars;

/* Per-frame update of a collision object tied to its owner's current action.
 * It is destroyed when the battle ends, it collides with something that stops
 * it, the owner changes action, or its timer runs out. Otherwise its collision
 * data is presented again for this frame.
 * The last three parameters are not read here. */
void update_action_hitbox(BattleObject *object, u32 unused_value, u32 unused_record, u32 unused_collision) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result == 0) {
        CollisionData *collision = object->CollisionDataPtr;
        u32 hit_flags = collision->FlagsFromCollision;
        u32 alliance = object->Alliance;
        u32 end_mask = HITBOX_END_FLAGS_BY_ALLIANCE[alliance];

        if ((hit_flags & end_mask) == 0) {
            BattleObject *owner = object->RelatedObject1Ptr;
            u32 current_action = owner->CurAction;
            ActionHitboxVars *vars = (ActionHitboxVars *)object->ExtraVars;
            u32 expected_action = vars->OwnerAction;

            if (current_action == expected_action) {
                s32 time_left = object->Timer - 1;
                object->Timer = time_left;

                if (time_left > 0) {
                    present_collision_data(object);
                    return;
                }
            }
        }
    }

    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_updateActionHitbox_80CC9AA(r5 = battle object); r8 is left as the collision routines leave it */
Next battleObject_updateActionHitbox_80CC9AA(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    update_action_hitbox(G(BattleObject, R5), R4, R7, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedEffect_80CC9FC ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_EFFECT_OBJECT_INDEX = 0x44, /* type 3 battle object to spawn */
    PACKED_EXTRA_VAR_COUNT = 4,        /* bytes packed into one word, one per extra variable */
    BITS_PER_BYTE = 8
};

/* Spawn the linked effect object and link it to relatedObj.
 * Returns the copied AllianceAndDirectionFlip halfword on success, or `element`
 * when the spawn returns no object. */
u32 spawn_linked_object_battleObject_spawnLinkedEffect_80CC9FC(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                                                               u32 spawnArg4, BattleObject *relatedObj, u32 damage,
                                                               u32 packedExtraVars) {
    BattleObject *newObj = spawn_type3(LINKED_EFFECT_OBJECT_INDEX, panelY, element, spawnArg3, spawnArg4).object;
    u32 *extraWords;
    u32 i;
    u16 allianceFlip;

    if (newObj == NULL) {
        return element;
    }

    newObj->PanelX = panelX;
    newObj->PanelY = panelY;
    newObj->Element = element;
    newObj->DamageAndStaminaDamageCounterDisabler = damage;

    /* Each packed byte goes into its own word at the start of ExtraVars. */
    extraWords = (u32 *)newObj->ExtraVars;
    for (i = 0; i < PACKED_EXTRA_VAR_COUNT; i++) {
        extraWords[i] = (packedExtraVars >> (BITS_PER_BYTE * i)) & 0xFF;
    }

    /* The related object's side and facing are read after the stores above. */
    allianceFlip = relatedObj->AllianceAndDirectionFlip;
    newObj->AllianceAndDirectionFlip = allianceFlip;
    newObj->RelatedObject1Ptr = relatedObj;

    /* The effect keeps updating during time stop. */
    (newObj)->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    return allianceFlip;
}

Next battleObject_spawnLinkedEffect_80CC9FC(void) {
    /* The spawn can change r5; the caller's value is restored before returning. */
    u32 relatedObj = R5;
    R3 = spawn_linked_object_battleObject_spawnLinkedEffect_80CC9FC(R0, R1, R2, R3, R4, G(BattleObject, relatedObj), R6,
                                                                    R7);
    R5 = relatedObj;
    RETURN_TO_CALLER();
}
