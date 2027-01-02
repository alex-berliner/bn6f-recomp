/*
 * battle/objects/train_arrow_and_panel_grab.c
 * The hits of MachGun and swords, the TrnArrw arrow, a landing object, and the falling PanlGrab ball.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x9_80C5DDC ── */
void rebuild_object_collision(BattleObject *obj);
void resolve_battle_object_collision(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Run the handler of the object's current state, then tick the object's sprite. */
static void t3_object_stateUpdate(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        rebuild_object_collision(obj);
        break;
    case CUR_STATE_UPDATE:
        resolve_battle_object_collision(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* no such state: past the end of the table */
        break;
    }

    /* The palette record, frame data and flag pass-through have no value of this function's own. */
    update_object_sprite_frame(obj, 0, 0, 0);
}

Next t3_0x9_80C5DDC(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    t3_object_stateUpdate(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_placeOnPanelAndSetupCollision_80C5E00 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    SELF_COLLISION_TYPE = 10,  /* index of the object's own collision-type flags */
    TARGET_COLLISION_TYPE = 5, /* index of the collision-type flags it can hit */
    HIT_MODIFIER_PARAM3_IS_0 = 3,
    HIT_MODIFIER_PARAM3_IS_1 = 1,
    HIT_MODIFIER_PARAM3_OTHER = 0
};

/* Pick the collision hit modifier from the object's Param3. */
static u32 hit_modifier_from_param3(u8 param3) {
    if (param3 == 0) {
        return HIT_MODIFIER_PARAM3_IS_0;
    }
    if (param3 == 1) {
        return HIT_MODIFIER_PARAM3_IS_1;
    }
    return HIT_MODIFIER_PARAM3_OTHER;
}

/* Place the object on its panel, seed its timer and build its collision.
 * If no collision data can be created, free the object's memory and stop.
 * Otherwise set up the data, present it, and move the object to its update state. */
void rebuild_object_collision(BattleObject *obj) {
    set_coordinates_from_panels(obj);

    obj->Timer = obj->Param2;

    CollisionData *created = create_collision_data(obj).data;
    if (created == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    u32 hit_modifier = hit_modifier_from_param3(obj->Param3);
    setup_collision_data(created, obj, obj, SELF_COLLISION_TYPE, TARGET_COLLISION_TYPE, hit_modifier);
    set_collision_hit_effect(obj, 0);

    clear_collision_region_object_clearCollisionRegion(obj);
    present_collision_data(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_placeOnPanelAndSetupCollision_80C5E00(r5 = object) */
Next battleObject_placeOnPanelAndSetupCollision_80C5E00(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    rebuild_object_collision(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCollisionFrameStep_80C5E44 ── */
/* Actions of this object, as byte offsets into its handler table. */
enum { ACTION_PANEL_BREAK_TIMER = 0, ACTION_WAIT_FOR_FRAME_END = 4 };

void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_highlight_teleport(BattleObject *obj);
u32 update_object_phase_battleObject_waitForFrameEndThenDestroy_80C5F0C(BattleObject *object);

/* Collision step for a battle object: drop old collision data, spawn the hit
 * effect, then either tear the object down (battle check returns nonzero) or run
 * its current action handler and present the collision data. */
void resolve_battle_object_collision(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    /* An object flagged to update during time stop skips the battle check. */
    if ((object->Flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP) == 0 && check_battle_over().result != 0) {
        /* Leave the collision region and switch the object to the destroy state. */
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Run the current action. */
    switch (object->CurAction) {
    case ACTION_PANEL_BREAK_TIMER:
        battle_highlight_teleport(object);
        break;
    case ACTION_WAIT_FOR_FRAME_END:
        update_object_phase_battleObject_waitForFrameEndThenDestroy_80C5F0C(object);
        break;
    default: /* no such action in the handler table */
        break;
    }

    present_collision_data(object);
}

Next battleObject_runCollisionFrameStep_80C5E44(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    u32 saved_lr = LR;
    resolve_battle_object_collision(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_panelBreakEffectTimer_80C5E84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 result;
    u32 soundParam;
} call_sub_8109794_result;
CrackPanelResult try_crack_panel(u32 panel_x, u32 panel_y);
/* generated wrapper: object_crackPanelIfAllowed_8109794 calls its typed function try_crack_panel directly (C values, no guest registers) */
static inline call_sub_8109794_result call_sub_8109794(u32 r0, u32 r1) {
    CrackPanelResult result = try_crack_panel(r0, r1);
    return (call_sub_8109794_result){result.panel_flags, result.panel_type_or_mask};
}

highlight_result highlight_panel(u32 panel, u32 arg1);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    HIGHLIGHT_BLINK_TIMER_BIT = 4,  /* the panel is highlighted while this timer bit is clear */
    PANEL_FLAG_ALLOWS_BREAK = 0x10, /* panel status bit needed for the break to go ahead */
    BREAK_SPRITE_LOAD_FLAGS = 0x80,
    BREAK_SPRITE_CATEGORY = 0x10,
    BREAK_SPRITE_INDEX = 0x26,
    BREAK_COLLISION_REGION = 1,
    PANEL_BREAK_SOUND = 0xB9
};

/* Per-frame handler of the panel break effect: blinks the panel highlight while the timer runs.
 * When it expires, swaps to the break sprite, optionally cracks the panel and plays the break sound,
 * or destroys the object if it has to check the panel and the panel refuses.
 * The return value is what the original leaves in its second output register. */
u32 battle_highlight_teleport(BattleObject *obj) {
    u32 result = HIGHLIGHT_BLINK_TIMER_BIT;

    if ((obj->Timer & HIGHLIGHT_BLINK_TIMER_BIT) == 0) {
        result = highlight_panel(obj->PanelX, obj->PanelY).highlighted;
    }

    s32 ticks_left = obj->Timer - 1;
    obj->Timer = ticks_left;
    if (ticks_left > 0) {
        return result;
    }

    if (obj->Param4 != 0) {
        u32 panel_flags = find_panel_parameters(obj->PanelX, obj->PanelY).flags;
        if ((panel_flags & PANEL_FLAG_ALLOWS_BREAK) == 0) {
            clear_collision_region_object_clearCollisionRegion(obj);
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return 0; /* clearing the collision region leaves 0 */
        }
    }

    load_object_sprite_sprite_load(BREAK_SPRITE_LOAD_FLAGS, BREAK_SPRITE_CATEGORY, BREAK_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);

    u32 flip = read_object_flip(obj).flipped;
    u32 sound_param = set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj).flip;

    result = set_collision_region_object_setCollisionRegion(obj, BREAK_COLLISION_REGION);

    if (obj->Param1 != 0) {
        call_sub_8109794_result cracked = call_sub_8109794(obj->PanelX, obj->PanelY);
        result = cracked.result;
        sound_param = cracked.soundParam;
    }

    play_sound_effect(PANEL_BREAK_SOUND, sound_param);

    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;

    return result;
}

/* battleObject_panelBreakEffectTimer_80C5E84(r5 = battle object pointer) -> r1 */
Next battleObject_panelBreakEffectTimer_80C5E84(void) {
    R1 = battle_highlight_teleport(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_waitForFrameEndThenDestroy_80C5F0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_80C5F0C(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

/* Bit 7 of the frame parameters from sprite_getFrameParameters. When set, the object enters the destroy state. */
#define FRAME_PARAM_DESTROY_MASK 0x80

/* Clears the object's collision region once, on its first update. Ends the object
 * when its current sprite frame has the destroy bit set.
 * Returns the mask used for that test (the original leaves r1 = 0x80). */
u32 update_object_phase_battleObject_waitForFrameEndThenDestroy_80C5F0C(BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = 1;
        call_object_clearCollisionRegion_sub_80C5F0C(object);
    }

    u32 frame = call_sprite_getFrameParameters((ObjectHeader *)object);
    if (frame & FRAME_PARAM_DESTROY_MASK) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return FRAME_PARAM_DESTROY_MASK;
}

/* battleObject_waitForFrameEndThenDestroy_80C5F0C(r5 = object) -> r1 */
Next battleObject_waitForFrameEndThenDestroy_80C5F0C(void) {
    R1 = update_object_phase_battleObject_waitForFrameEndThenDestroy_80C5F0C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnAttackAtPanel_80C5F2C ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    ATTACK_OBJECT_INDEX = 9, /* which type-3 object is spawned as the attack */
};

/* Spawn type-3 object #9 on a panel with the given element and damage,
 * facing the same way and on the same side as the parent object. */
SpawnAttackResult_battleObject_spawnAttackAtPanel_80C5F2C spawn_type3_object_9(u32 panelX, u32 panelY, u32 element,
                                                                               u32 spawnArg3, u32 spawnArg4,
                                                                               BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(ATTACK_OBJECT_INDEX, panelY, element, spawnArg3, spawnArg4);
    BattleObject *attack = spawned.object;
    /* the element, replaced by the parent's side and facing when the spawn succeeded */
    u32 lastValue = element;

    if (attack != NULL) {
        attack->PanelX = panelX;
        attack->PanelY = panelY;
        attack->Element = element;
        attack->DamageAndStaminaDamageCounterDisabler = damage;
        lastValue = parent->AllianceAndDirectionFlip;
        attack->AllianceAndDirectionFlip = lastValue;
    }
    return (SpawnAttackResult_battleObject_spawnAttackAtPanel_80C5F2C){attack, panelX, panelY, lastValue, parent};
}

Next battleObject_spawnAttackAtPanel_80C5F2C(void) {
    SpawnAttackResult_battleObject_spawnAttackAtPanel_80C5F2C result =
        spawn_type3_object_9(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R0 = (u32)(uintptr_t)result.object;
    R5 = (u32)(uintptr_t)result.parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnSummonWithFlag ── */
SpawnAttackResult_battleObject_spawnAttackAtPanel_80C5F2C spawn_type3_object_9(u32 panelX, u32 panelY, u32 element,
                                                                               u32 spawnArg3, u32 spawnArg4,
                                                                               BattleObject *parent, u32 damage);

/* Object header flag bit that marks a summon spawned through this entry point. */

/* Spawn a summon object at the given panel for the parent object and, if one was created, set its
 * extra header flag. The arguments are passed straight on to the spawner. */
void spawn_summon_with_flag(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                            u32 damage) {
    /* the parent object's address is still passed as a u32 by this function's callers */
    BattleObject *summon = spawn_type3_object_9(panelX, panelY, element, spawnArg3, spawnArg4, parent, damage).object;

    if (summon != NULL) {
        summon->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
}

/* Entry point: passes the spawn arguments on; the parent object is left as it was. */
Next battleObject_spawnSummonWithFlag(void) {
    spawn_summon_with_flag(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── t3_0xa_80C5F60 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void initHitStateCollision(BattleObject *object_addr, u32 hit_state_arg);
void battle_updateHitState(u32 r4, BattleObject *obj);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Runs the handler for the object's current state, then updates its sprite. */
static void update_object_state_sprite(BattleObject *object, u32 update_context, u32 hit_state_arg) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        initHitStateCollision(object, hit_state_arg);
        break;
    case CUR_STATE_UPDATE:
        battle_updateHitState(update_context, object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default: /* not a state of this object: past the end of the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0xa_80C5F60: 080C5F60-080C5F84 THUMB, bn6f asm31.s:33146
 * Inputs: r5 = battle object; r4, r7 and r8 are handed on to the state handlers. */
Next t3_0xa_80C5F60(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_object_state_sprite(G(BattleObject, R5), R4, R8);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initHitStateCollision_80C5F84 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_initHitStateCollision_80C5F84(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initHitStateCollision_80C5F84(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initHitStateCollision_80C5F84(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionAlloc create_collision_data(BattleObject *object);

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_battleObject_initHitStateCollision_80C5F84(BattleObject *obj) {
    release_battle_object_memory(obj);
}

CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data_reporting_frozen_flags directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_battleObject_initHitStateCollision_80C5F84(
    CollisionData *out_ptr, u32 table_self, u32 table_target, u32 hit_modifier, BattleObject *r5) {
    u32 frozen_self_flags = table_target;
    CollisionSetupResult result = setup_collision_data_reporting_frozen_flags(out_ptr, r5, r5, table_self, table_target,
                                                                              hit_modifier, &frozen_self_flags);
    return result.status_arg;
}

void set_hit_effect_from_element(BattleObject *object);
/* generated wrapper: battle_setCollisionHitEffectFromElement calls its typed function set_hit_effect_from_element directly (C values, no guest registers) */
static inline void call_battle_setCollisionHitEffectFromElement(BattleObject *object) {
    set_hit_effect_from_element(object);
}

u32 present_collision_data(BattleObject *battle_object);
void battle_updateHitState(u32 update_context, BattleObject *obj);

enum {
    HIT_SPRITE_LOAD_FLAGS = 0x80,
    HIT_SPRITE_CATEGORY = 0xC,
    HIT_SPRITE_INDEX = 0,
    HIT_COLLISION_SELF_TABLE = 4,
    HIT_COLLISION_TARGET_TABLE = 5,
    HIT_COLLISION_MODIFIER = 3
};

/* Set up a hit-state object: load its sprite and animation, place it on the panels,
 * build its collision data, present it and process the hit once. If no collision
 * data can be created, free the object's memory instead. */
static void set_up_hit_state_object(BattleObject *object, u32 update_context) {
    load_object_sprite_sprite_load(HIT_SPRITE_LOAD_FLAGS, HIT_SPRITE_CATEGORY, HIT_SPRITE_INDEX,
                                   (ObjectHeader *)object);
    call_sprite_loadAnimationData_battleObject_initHitStateCollision_80C5F84((ObjectHeader *)object);
    call_sprite_noShadow_battleObject_initHitStateCollision_80C5F84((ObjectHeader *)object);

    object->Flags |= OBJECT_FLAG_VISIBLE;

    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    /* The timer starts from the object's second parameter byte. */
    object->Timer = object->Param2;

    call_object_setCoordinatesFromPanels_battleObject_initHitStateCollision_80C5F84(object);
    object->ZCoord = 0;

    CollisionAlloc collision = create_collision_data(object);
    if (collision.data == NULL) {
        call_object_freeMemory_battleObject_initHitStateCollision_80C5F84(object);
        return;
    }

    call_object_setupCollisionData_battleObject_initHitStateCollision_80C5F84(
        collision.data, HIT_COLLISION_SELF_TABLE, HIT_COLLISION_TARGET_TABLE, HIT_COLLISION_MODIFIER, object);
    call_battle_setCollisionHitEffectFromElement(object);
    present_collision_data(object);

    /* Move to the update state, then process the hit. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    battle_updateHitState(update_context, object);
}

/* Entry for other C code: the hit-state argument serves as the hit processor's update context. */
void initHitStateCollision(BattleObject *object_addr, u32 hit_state_arg) {
    set_up_hit_state_object(object_addr, hit_state_arg);
}

/* battleObject_initHitStateCollision_80C5F84(r5 = object, r4 = update context) */
Next battleObject_initHitStateCollision_80C5F84(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    set_up_hit_state_object(G(BattleObject, R5), R4);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_processObjectHitState ── */
BattleOverResult check_battle_over(void);
typedef struct {
    u32 result;
    u32 lastByte;
} call_battle_isBattleOver_result_battle_processObjectHitState;
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline call_battle_isBattleOver_result_battle_processObjectHitState
call_battle_isBattleOver_battle_processObjectHitState(void) {
    BattleOverResult result = check_battle_over();
    return (call_battle_isBattleOver_result_battle_processObjectHitState){result.result, result.lastByte};
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_processObjectHitState(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

/* Object hit-state update. While the battle runs, count the object's timer down and keep presenting it
 * until the timer runs out or something has hit it. Otherwise hide it, release its collision region
 * and switch it to the DESTROY state. */

void battle_updateHitState(u32 update_context, BattleObject *obj) {
    call_battle_isBattleOver_result_battle_processObjectHitState over;
    bool stillActive = false;

    /* Part of the shared interface; nothing here needs them. */
    (void)update_context;

    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);
    over = call_battle_isBattleOver_battle_processObjectHitState();

    if (over.result == 0) {
        /* The timer is always counted down; the object expires when it was already 0. */
        u16 timer = obj->Timer--;

        /* Still alive only if the timer has not run out and nothing has hit it. */
        if (timer != 0) {
            CollisionData *collisionData = obj->CollisionDataPtr;
            stillActive = collisionData->FlagsFromCollision == 0;
        }
    }

    if (stillActive) {
        present_collision_data(obj);
    } else {
        /* Hide the object, release the collision region, and set the state to DESTROY. */
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        call_object_clearCollisionRegion_battle_processObjectHitState(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

Next battle_processObjectHitState(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedLr = LR;
    battle_updateHitState(R4, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    LR = savedLr;
    RETURN_TO_CALLER();
}

/* ── object_spawnType3PanelHit ── */
/* Spawn a type-3 object (kind 0x0A) at a panel and copy its panel position, element,
 * related-object pointer, damage-counter flag and alliance onto it.
 *
 * The stored panel X, panel Y and element are the first three arguments, while the spawn
 * call receives the second to fourth arguments as its position. The related object is
 * always handed back. The other result is the alliance when an object was spawned,
 * otherwise the panel X that was passed in. */

enum { PANEL_HIT_OBJECT_INDEX = 0xA };

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

PanelHitResult spawn_type3_panel_hit(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                     u32 damageCounterDisabler, BattleObject *relatedObj) {
    SpawnedBattleObject spawned = spawn_type3(PANEL_HIT_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);
    if (spawned.object == NULL) {
        return (PanelHitResult){panelX, (uintptr_t)relatedObj};
    }

    BattleObject *newObj = spawned.object;

    /* Copy the panel location and element onto the new object. */
    newObj->PanelX = panelX;
    newObj->PanelY = panelY;
    newObj->Element = element;

    /* Link it to the related object and take over its damage-counter flag and alliance. */
    newObj->RelatedObject1Ptr = relatedObj;
    newObj->DamageAndStaminaDamageCounterDisabler = damageCounterDisabler;
    u8 alliance = relatedObj->Alliance;
    newObj->Alliance = alliance;
    return (PanelHitResult){alliance, (uintptr_t)relatedObj};
}

/* object_spawnType3PanelHit(r0, r1, r2, r3, r4, r5 = related object, r6) -> r1, r5 */
Next object_spawnType3PanelHit(void) {
    PanelHitResult res = spawn_type3_panel_hit(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    R1 = res.panel_x_or_alliance;
    R5 = res.object_address;
    RETURN_TO_CALLER();
}

/* ── t3_0xb_80C60A8 ── */
void init_train_arrow_variant(BattleObject *obj, u32 r8);
void update_train_arrow(BattleObject *arrow);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Run the train arrow's current-state handler, then refresh its sprite. */
static void object_run_state_handler_and_update_sprite(BattleObject *object, u32 collision_data) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_train_arrow_variant(object, collision_data);
        break;
    case CUR_STATE_UPDATE:
        update_train_arrow(object);
        break;
    case CUR_STATE_DESTROY: /* train arrow state destroy */
        destroy_and_report_slot_release(object);
        break;
    default: /* no other state has a handler in the table */
        break;
    }

    /* The last three arguments are only carried through to values no caller of this function reads. */
    update_object_sprite_frame(object, 0, 0, 0);
}

/* t3_0xb_80C60A8: state handler dispatch + sprite update for the object in r5. */
Next t3_0xb_80C60A8(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    object_run_state_handler_and_update_sprite(G(BattleObject, R5), R8);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initTrainArrowVariant_80C60CC ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_cur_frame_flag(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_panels_from_object(BattleObject *obj);
FrontDirection front_direction_of(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
void update_train_arrow(BattleObject *arrow);

enum {
    TRAIN_ARROW_CUSTOM_VARIANT = 6, /* sprite and animation come from ExtraVars */
    TRAIN_ARROW_SPRITE_LOAD_FLAGS = 0x80,
    CUSTOM_ANIM_MASK = 0xF,
    CUSTOM_FRAME_FLAG_SPRITE_INDEX = 0x23 /* custom sprite that gets the frame flag instead of a flip */
};

#define TRAIN_ARROW_RISING_Z_VEL 0xFFFEE000u

/* Set up a newly spawned train arrow object (sprite, motion, collision) according to
 * the variant in Param1, then run its first update. */
void init_train_arrow_variant(BattleObject *obj, u32 collision_data) {
    u32 custom = obj->ExtraWord60;
    u32 variant = obj->Param1;
    const Rec_byte_80C6038 *entry = &byte_80C6038[variant];
    obj->RelatedObject1Ptr = (BattleObject *)entry;

    /* sprite */
    u32 category = entry->unk_05;
    u32 index = entry->unk_06;
    if (variant == TRAIN_ARROW_CUSTOM_VARIANT) {
        category = (custom >> 16) & 0xFF;
        index = (custom >> 24) & 0xFF;
    }
    load_object_sprite_sprite_load(TRAIN_ARROW_SPRITE_LOAD_FLAGS, category, index, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);

    if (entry->unk_0A != 0) {
        set_sprite_shadow_flags((ObjectHeader *)obj);
    } else {
        set_sprite_no_shadow((ObjectHeader *)obj);
    }

    u32 anim = entry->unk_07;
    if (variant == TRAIN_ARROW_CUSTOM_VARIANT) {
        anim = (custom >> 4) & CUSTOM_ANIM_MASK;
    }
    obj->CurAnim = anim;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    if (variant == TRAIN_ARROW_CUSTOM_VARIANT && (custom >> 24) == CUSTOM_FRAME_FLAG_SPRITE_INDEX) {
        set_sprite_cur_frame_flag((ObjectHeader *)obj);
    } else {
        set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);
    }
    set_sprite_palette(obj->Param4, (ObjectHeader *)obj);

    /* stats and horizontal motion (towards the front) */
    obj->Element = entry->unk_03;
    obj->Param4 = entry->unk_09;
    set_panels_from_object(obj);
    u32 direction = front_direction_of(obj).facing_multiplier;
    obj->XVelocity = direction * entry->unk_0C;
    obj->ExtraWord64 = entry->unk_08;

    /* collision; give up on the object if none can be allocated */
    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }
    setup_collision_data(collision, obj, obj, entry->unk_00, entry->unk_01, entry->unk_02);
    set_collision_hit_effect(obj, entry->unk_04);
    u8 status_effect = entry->unk_0B;
    if (status_effect != 0) {
        set_collision_status_effect(status_effect, obj);
    }
    present_collision_data(obj);

    u32 z_velocity = 0;
    if (obj->Param3 != 0) {
        z_velocity = TRAIN_ARROW_RISING_Z_VEL;
    }
    obj->ZVelocity = z_velocity;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    update_train_arrow(obj);
}

/* battleObject_initTrainArrowVariant_80C60CC(r5 = battle object, r8) */
/* The caller expects r4/r6/r7 preserved (the original's push/pop), and callees may
 * change them, so they are saved and restored here. */
Next battleObject_initTrainArrowVariant_80C60CC(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    init_train_arrow_variant(G(BattleObject, R5), R8);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── trainArrow_80C619C ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
void spawn_hit_effect_at_panel(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
u32 is_value_in_range(s32 value, s32 bound_a, s32 bound_b);
void set_coordinates_from_panels(BattleObject *battleObject);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void highlight_current_collision_panels(BattleObject *object);

enum {
    TRAIN_ARROW_IMPACT_EFFECT = 7,   /* effect left on the arrow's final panel */
    TRAIN_ARROW_LAUNCH_SOUND = 0x18A /* played when a panel-breaking arrow starts moving */
};

/* Hide the arrow, drop its collision region and switch to the destroy state.
 * Returns the collision flags to present afterwards (none). */
static u32 destroy_train_arrow(BattleObject *arrow) {
    arrow->Flags &= ~OBJECT_FLAG_VISIBLE; /* object header flag dropped when the arrow is destroyed */

    clear_collision_region_object_clearCollisionRegion(arrow);
    arrow->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

/* Move the arrow one frame and update its panel.
 * Returns the value handed on to the collision presentation. */
static u32 advance_train_arrow(BattleObject *arrow) {
    u32 z = arrow->ZCoord;
    arrow->ZCoord = z + arrow->ZVelocity;

    u32 panelX = arrow->PanelX;
    u32 panelY = arrow->PanelY;
    u32 centerX = panel_to_screen_coords(panelX, panelY).x;
    u32 oldX = arrow->XCoord;
    u32 newX = oldX + arrow->XVelocity;
    arrow->XCoord = newX;

    /* Count down the remaining range as the arrow crosses panel centers. */
    if (is_value_in_range(centerX, newX, oldX)) {
        s32 remaining = arrow->Param4 - 1;
        arrow->Param4 = remaining;

        if (remaining <= 0) {
            /* A shot arrow leaves an effect at the center of its final panel. */
            if (arrow->Param1 == BATTLE_OBJECT_PARAM1_SHOT) {
                set_coordinates_from_panels(arrow);
                spawn_effect_object_0(arrow->XCoord, arrow->YCoord, arrow->ZCoord, TRAIN_ARROW_IMPACT_EFFECT);
            }
            return destroy_train_arrow(arrow);
        }
    }

    set_panels_from_object(arrow);
    update_collision_panels_object_updateCollisionPanels(arrow);
    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(arrow);

    if (!panel.resultX) {
        return destroy_train_arrow(arrow);
    }

    return panel.resultY;
}

/* One frame of a train arrow: hit effects, launch delay or flight, then collision. */
void update_train_arrow(BattleObject *arrow) {
    remove_collision_data_object_removeCollisionData(arrow);

    if (arrow->Param1 == BATTLE_OBJECT_PARAM1_PANEL_BREAK) {
        spawn_hit_effect_at_panel(arrow);
    } else {
        spawn_collision_effect(arrow);
    }

    CollisionData *collision = arrow->CollisionDataPtr;
    u32 collisionFlags = collision->FlagsFromCollision;

    if (collisionFlags != 0) {
        collisionFlags = destroy_train_arrow(arrow);
    } else if (arrow->Param2 != 0) {
        /* Movement starts on the frame after the delay expires. */
        if (--arrow->Param2 == 0 && arrow->Param1 == BATTLE_OBJECT_PARAM1_PANEL_BREAK) {
            play_sound_effect(TRAIN_ARROW_LAUNCH_SOUND, 0);
        }
    } else {
        collisionFlags = advance_train_arrow(arrow);
    }

    present_collision_data(arrow);
    if (arrow->ExtraWord64 != 0) {
        highlight_current_collision_panels(arrow);
    }
}

Next trainArrow_80C619C(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    update_train_arrow(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── object_spawnLinkedType3 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_INDEX_object_spawnLinkedType3 = 0xB /* which type-3 battle object this function spawns */
};

/* object_spawnLinkedType3: 080C6248-080C6264 THUMB, bn6f asm31.s:32396
 * Spawns type-3 object 0xB and, if the spawn succeeded, links it to the owner:
 * sets its damage, copies the owner's alliance/direction flags, points the new
 * object back at the owner, and passes on the extra variables.
 * The linked result holds the new object (0 on failure), then the copied
 * alliance/direction halfword (on failure, the spawn's list value), then the owner. */
SpawnLinkedResult_object_spawnLinkedType3 spawn_linked_type3_object_spawnLinkedType3(u32 x, u32 y, u32 z, u32 params,
                                                                                     BattleObject *owner, u32 damage,
                                                                                     u32 extra_vars) {
    SpawnedBattleObject spawned = spawn_type3(LINKED_OBJECT_INDEX_object_spawnLinkedType3, x, y, z, params);
    BattleObject *object = spawned.object;
    u32 link_value = spawned.list_head_or_slot_map;

    if (object != NULL) {
        /* Link the new object to its owner. */
        object->DamageAndStaminaDamageCounterDisabler = damage;
        link_value = owner->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = link_value;
        object->RelatedObject1Ptr = owner;
        object->ExtraWord60 = extra_vars;
    }

    return (SpawnLinkedResult_object_spawnLinkedType3){(uintptr_t)object, link_value, owner,
                                                       spawned.neighbor_or_slot_mask, spawned.z_or_pool_end};
}

Next object_spawnLinkedType3(void) {
    u32 owner = R5;
    SpawnLinkedResult_object_spawnLinkedType3 outcome =
        spawn_linked_type3_object_spawnLinkedType3(R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = outcome.object;
    R1 = outcome.link_value;
    R2 = outcome.neighbor_or_slot_mask;
    R3 = outcome.z_or_pool_end;
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── object_spawnLinkedType3Flagged ── */
/*
 * object_spawnLinkedType3Flagged: Spawns a linked type-3 battle object via object_spawnLinkedType3 and sets bit
 * 0x10 in the new object's first status byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C6264-080C6280
 * THUMB, bn6f asm31.s:33513). Contract: inputs r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_spawnLinkedType3Flagged_typed) */
static Next L_object_spawnLinkedType3Flagged(void) {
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
    /* 080C6264: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C6266: bl object_spawnLinkedType3 */
    {
        LR = (u32)0x80C626A | 1u;
        CALL_LEAF(object_spawnLinkedType3, 0x80C626A);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80C626A);
    }
    /* 080C626A: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080C6276;
    }
    /* 080C626C: beq locret_80C6276 */
    /* 080C626E: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080C6270: mov r2, #0x10 */
    r2 = 0x10;
    /* 080C6272: orr r1, r2 */
    r1 = r1 | r2;
    /* 080C6274: strb r1, [r0] */
    ST8(r0, r1);
L_080C6276:;
    /* 080C6276: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r2,
 * r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void object_spawnLinkedType3Flagged_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_object_spawnLinkedType3Flagged);
    LR = return_address;
}

/*
 * object_spawnLinkedType3Flagged(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> nothing. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_spawnLinkedType3Flagged(void) {
    object_spawnLinkedType3Flagged_typed(R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── t3_0xe_80C6280 ── */
/* the handlers of off_80C6294 (typed functions, called directly) */
void land_object_on_panel(BattleObject *object);
void update_wait_for_related_action(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Dispatches on the object's CurState through the table at off_80C6294.
 * The table is indexed by byte offset, not by word index.
 * Returns the caller's return address, which the caller restores into LR. */
static u32 dispatch_battle_object_state_t3_0xe_80C6280(Rec_dispatch_battle_object_state_t3_0xe_80C6280_object *object,
                                                       u32 return_addr, BattleObject *object_2) {
    u32 state = object->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        land_object_on_panel(object_2);
        break;
    case CUR_STATE_UPDATE:
        update_wait_for_related_action(object_2);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object_2);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf747b500) */
        break;
    }
    return return_addr;
}

/* t3_0xe_80C6280: r5 = object. Calls the state handler, then returns to the caller. */
Next t3_0xe_80C6280(void) {
    LR = dispatch_battle_object_state_t3_0xe_80C6280(G(Rec_dispatch_battle_object_state_t3_0xe_80C6280_object, R5), LR,
                                                     G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectLandOnPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_objectLandOnPanel(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

/* battle_objectLandOnPanel: 080C62A0-080C62B0 THUMB, bn6f asm31.s:33555. Snap the object to its panel,
 * clear its Z height, and set its state to CUR_STATE_UPDATE. */
void land_object_on_panel(BattleObject *object) {
    call_object_setCoordinatesFromPanels_battle_objectLandOnPanel(object);
    object->Z16 = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battle_objectLandOnPanel(void) {
    land_object_on_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateWaitForRelatedAction ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
ObjTickResult battle_obj_tick(BattleObject *obj);

enum {
    PARAM_SKIP_RELATED_CHECK = 2, /* Param3: run without watching the related object */
    ACTION_TIMED_TICK = 0         /* CurAction (byte offset into the handler table) */
};

/* Run the object's current action. The object is destroyed if the battle-over check
 * returns nonzero. Unless Param3 skips the check, it is also destroyed once its related
 * object is not in the action expected for Param3, and it pauses during time stop. */
void update_wait_for_related_action(BattleObject *object) {
    if (check_battle_over().result != 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (object->Param3 != PARAM_SKIP_RELATED_CHECK) {
        BattleObject *related = object->RelatedObject1Ptr;

        if (related->CurAction != dword_80C62F4[object->Param3]) {
            object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return;
        }
        if (battle_time_stop_flag() != 0) {
            return;
        }
    }

    switch (object->CurAction) {
    case ACTION_TIMED_TICK:
        battle_obj_tick(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* battle_updateWaitForRelatedAction(r5 = battle object) */
Next battle_updateWaitForRelatedAction(void) {
    update_wait_for_related_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateTimedCollisionObject_80C62F8 ── */
AdjacentPanelLeftovers for_each_adjacent_panel(BattleObject *object);
void spawn_object_collision_region(BattleObject *object);

/* Per-frame update of a timed collision object: on the first run it loads its
 * lifetime from Param2 and applies the effect to the adjacent panels. It then
 * spawns its collision region at once and every 12 frames, until the lifetime
 * runs out and the object is destroyed. No caller reads the result. */
ObjTickResult battle_obj_tick(BattleObject *object) {
    const ObjTickResult no_result = {0};

    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->Timer = object->Param2;
        for_each_adjacent_panel(object);
        object->Timer2 = 0;
    }

    /* Lifetime: on its last tick the object moves to the destroy state. */
    u32 lifetime = object->Timer;
    object->Timer = lifetime - 1;
    if (lifetime <= 1) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return no_result;
    }

    /* Respawn delay: wait while it stays above zero. */
    u32 spawn_delay = object->Timer2;
    object->Timer2 = spawn_delay - 1;
    if (spawn_delay > 1) {
        return no_result;
    }

    object->Timer2 = BATTLE_OBJ_TIMER2_SPAWN_COLLISION;
    spawn_object_collision_region(object);
    return no_result;
}

Next battle_updateTimedCollisionObject_80C62F8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_obj_tick(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_spawnTypeEFromSourceObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_INDEX_FROM_SOURCE = 0xE /* object kind this function spawns */
};

#define OBJECT_FLAG_SPAWNED 0x10

/* What the caller finds after the spawn: each value depends on whether it succeeded. */
/* Spawn a type-0xE object linked to a source object. If the spawn returned no object,
 * the setup is skipped. Otherwise the new object takes the panel position, element and
 * damage word, links to the source, copies the source's alliance and direction-flip
 * bits, and gets the spawned flag set. */
SpawnTypeEResult spawn_type_e_from_source(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                          u32 damageWord, BattleObject *sourceObject) {
    SpawnedBattleObject spawned = spawn_type3(SPAWN_INDEX_FROM_SOURCE, panelY, element, spawnZ, spawnParams);
    SpawnTypeEResult out;

    if (spawned.object == NULL) {
        out.panelXOrSpawnedFlag = panelX;
        out.elementOrAllianceFlip = element;
        return out;
    }

    BattleObject *newObject = spawned.object;

    /* Position, element, and link back to the source object. */
    newObject->PanelX = panelX;
    newObject->PanelY = panelY;
    newObject->Element = element;
    newObject->RelatedObject1Ptr = sourceObject;
    newObject->DamageAndStaminaDamageCounterDisabler = damageWord;

    /* Copy the alliance and direction-flip bits from the source object. */
    u16 allianceFlip = sourceObject->AllianceAndDirectionFlip;
    newObject->AllianceAndDirectionFlip = allianceFlip;

    /* Mark the new object as spawned. */
    (newObject)->Flags |= OBJECT_FLAG_SPAWNED;

    out.panelXOrSpawnedFlag = OBJECT_FLAG_SPAWNED;
    out.elementOrAllianceFlip = allianceFlip;
    return out;
}

/* object_spawnTypeEFromSourceObject(r0 = panelX, r1 = panelY, r2 = element,
 *                                   r3, r4 = spawn args, r5 = source object, r6 = damage word) */
Next object_spawnTypeEFromSourceObject(void) {
    u32 source = R5;
    SpawnTypeEResult out = spawn_type_e_from_source(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    R1 = out.panelXOrSpawnedFlag;
    R3 = out.elementOrAllianceFlip;
    R5 = source;
    RETURN_TO_CALLER();
}

/* ── battle_foreachAdjacentPanel ── */
void spawn_panel_object_sub_80E21AC(u32 panelX, u32 panelY, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4,
                                    Rec_spawn_panel_object_sub_80E21AC_sourceObj *sourceObj, BattleObject *related);
PanelOnGrid panel_on_grid(u32 column, u32 row);

/* The panel itself and its eight neighbours, as (dx, dy) signed byte pairs. */
enum { ADJACENT_PANEL_COUNT = 9 };

/* Spawn the panel object (type 4 object 0x19) on every valid panel of the 3x3 area around a battle object. */
AdjacentPanelLeftovers for_each_adjacent_panel(BattleObject *object) {
    const Rec_byte_80C639C *offsets = &byte_80C639C;
    AdjacentPanelLeftovers left = {0};

    for (s32 i = 0; i < ADJACENT_PANEL_COUNT; i++) {
        u32 dx = offsets[i].unk_00;
        u32 dy = offsets[i].unk_01;
        u32 x = object->PanelX + dx;
        u32 y = object->PanelY + dy;

        if (!panel_on_grid(x, y).valid) {
            left = (AdjacentPanelLeftovers){y, dx, dy};
            continue;
        }

        /* Param2/Param3 form one 16-bit argument. */
        u32 param_high = object->Param3 << 8;
        u32 param = object->Param2 | param_high;

        spawn_panel_object_sub_80E21AC(x, y, dx, param_high, param,
                                       (Rec_spawn_panel_object_sub_80E21AC_sourceObj *)object,
                                       object->RelatedObject1Ptr);
        left = (AdjacentPanelLeftovers){y, dx, param_high};
    }

    return left;
}

Next battle_foreachAdjacentPanel(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    /* The spawn also takes the object's related object, which is not a parameter of its typed function;
     * it is the same for all nine panels. */
    R7 = (u32)(uintptr_t)G(BattleObject, R5)->RelatedObject1Ptr;
    for_each_adjacent_panel(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_spawnCollisionRegionByParam3 ── */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    PARAM3_DIMMING_REGION = 2,                /* Param3 value that selects the timestop-proof region */
    COLLISION_REGION_COLOR_BYTES = 0x400FF0F, /* color bytes stored in the region's extra vars */
    COLLISION_REGION_ENABLE = 1
};

/* Spawns the collision region for a battle object, using the dimming variant when
 * Param3 == 2. Param3 values 1 and 3 (and any other value) use the plain region. */
void spawn_object_collision_region(BattleObject *object) {
    u8 param3 = object->Param3;
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;
    u32 z = object->ZCoord;
    u32 damage_disabler = object->DamageAndStaminaDamageCounterDisabler;

    if (param3 == PARAM3_DIMMING_REGION) {
        spawn_dimming_region(panel_x, panel_y, element, z, COLLISION_REGION_COLOR_BYTES, object, damage_disabler,
                             COLLISION_REGION_ENABLE);
    } else {
        spawn_collision_region_impl(panel_x, panel_y, element, z, COLLISION_REGION_COLOR_BYTES, object, damage_disabler,
                                    COLLISION_REGION_ENABLE);
    }
}

/* object_spawnCollisionRegionByParam3(r5 = battle object) */
Next object_spawnCollisionRegionByParam3(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7; /* the callees leave these changed */
    spawn_object_collision_region(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0xf_80C6414 ── */
/* t3_0xf_80C6414 (0x080C6414): per-frame state dispatch of a battle object that acts as an item pickup.
 * Runs the handler for the object's CurState (init, update or destroy), then advances its sprite
 * animation with time stop taken into account. */

enum {
    /* CurState values: byte offsets into the three-entry handler table */
    STATE_HANDLER_UPDATE = CUR_STATE_UPDATE,
};

void battleobject_item_react(BattleObject *obj);
void update_object_by_action_battle_objectUpdateByAction(BattleObject *object, u32 sfx_arg);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* sfxArg is only used by the update handler, which passes it on to the object's action. */
static void dispatch_state(BattleObject *battleObj, u32 sfxArg) {
    ObjectHeader *header;

    switch (battleObj->CurState) {
    case CUR_STATE_INITIALIZE:
        battleobject_item_react(battleObj);
        break;
    case STATE_HANDLER_UPDATE:
        update_object_by_action_battle_objectUpdateByAction(battleObj, sfxArg);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(battleObj);
        break;
    default:
        /* outside the handler table: not a state this object takes */
        break;
    }

    /* After the handler returns, update the sprite for timestop visibility */
    header = (ObjectHeader *)battleObj;
    update_sprite_timestop_object_updateSpriteTimestop(header, header, battleObj);
}

/* t3_0xf_80C6414(the battle object, sound effect argument of the update handler) */
Next t3_0xf_80C6414(void) {
    dispatch_state(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_initItemPickup_80C6438 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_object_by_action_battle_objectUpdateByAction(BattleObject *object, u32 sfx_arg);

enum {
    ITEM_SPRITE_LOAD_FLAGS = 0x80,
    ITEM_SPRITE_CATEGORY = 0xC,
    ITEM_SPRITE_INDEX = 0x13,
    ITEM_PICKUP_SOUND = 0xA1,
    ITEM_START_SPEED = 0x80000, /* 16.16 fixed point */
    ITEM_START_HEIGHT = 0x1000000
};

/* "Item get" reaction: show the object, load its sprite, put it on its panel's world coordinates
 * with its start height and speed, play the pickup sound, and run its first update. */
void battleobject_item_react(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(ITEM_SPRITE_LOAD_FLAGS, ITEM_SPRITE_CATEGORY, ITEM_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    obj->CurAnim = 0;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    obj->ZVelocity = ITEM_START_SPEED;

    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(obj->PanelX, obj->PanelY);
    obj->XCoord = position.x;
    obj->YCoord = position.y;
    obj->ZCoord = ITEM_START_HEIGHT;

    play_sound_effect(ITEM_PICKUP_SOUND, 0);
    obj->CurState = CUR_STATE_UPDATE;
    update_object_by_action_battle_objectUpdateByAction(obj, 0);
}

/* battleObject_initItemPickup_80C6438(r5 = battle object) */
Next battleObject_initItemPickup_80C6438(void) {
    battleobject_item_react(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateByAction ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void land_and_claim_panel(BattleObject *obj);
void play_hurt_anim_and_set_action(BattleObject *battle_object, u32 sfx_arg);
void destroy_object_if_frame_flag(BattleObject *obj);

/* CurAction is a byte offset into the 3-entry action handler table. */
enum {
    ACTION_LAND_battle_objectUpdateByAction = 0,
    ACTION_HURT_battle_objectUpdateByAction = 4,
    ACTION_DESTROY_ON_FRAME_FLAG = 8
};

/* Runs the handler for the object's current action. */
static void run_action_handler_battle_objectUpdateByAction(BattleObject *object, u32 sfx_arg) {
    switch (object->CurAction) {
    case ACTION_LAND_battle_objectUpdateByAction:
        land_and_claim_panel(object);
        break;
    case ACTION_HURT_battle_objectUpdateByAction:
        play_hurt_anim_and_set_action(object, sfx_arg);
        break;
    case ACTION_DESTROY_ON_FRAME_FLAG:
        destroy_object_if_frame_flag(object);
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }
}

/* Per-frame update of a battle object: its action handler, then its sprite
 * animation. */
void update_object_by_action_battle_objectUpdateByAction(BattleObject *object, u32 sfx_arg) {
    run_action_handler_battle_objectUpdateByAction(object, sfx_arg);
    update_object_sprite_object_updateSprite(object);
}

/* battle_objectUpdateByAction: 080C647C-080C64A0 THUMB, bn6f asm31.s:32742
 * inputs: r2 r5 r10 lr   outputs: r5 r8 r9 r10 r11 r12
 * clobbers: nz c v r0 r1 r2 r3 r4 r6 r7 lr   preserved: - */
Next battle_objectUpdateByAction(void) {
    update_object_by_action_battle_objectUpdateByAction(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_landAndClaimPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    ObjectHeader *object;
    u32 collisionFlags, spawner, damage;
} call_object_spawnCollisionRegion_result_object_landAndClaimPanel;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_object_landAndClaimPanel
call_object_spawnCollisionRegion_object_landAndClaimPanel(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5,
                                                          u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_object_landAndClaimPanel){
        (ObjectHeader *)region.object, r4, (u32)(uintptr_t)region.template_object, r6};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

PanelScanResult_sub_800D668 search_row_for_panel(u32 start, u32 context, u32 wanted);
/* generated wrapper: sub_800D668 calls its typed function search_row_for_panel directly (C values, no guest registers) */
static inline u32 call_sub_800D668(u32 start, u32 context, u32 wanted, u32 unused_r4, u32 unused_r5, u32 unused_r6,
                                   u32 unused_r7) {
    return search_row_for_panel(start, context, wanted).result;
}

PanelAllianceResult set_panel_alliance(u32 object, u32 position, u32 alliance, u32 preservedFirst,
                                       BattleObject *preservedSecond, u32 preservedThird, u32 context);

u32 set_panel_alliance_timer_long(u32 panel);
/* generated wrapper: object_setPanelAllianceTimerLong calls its typed function set_panel_alliance_timer_long directly (C values, no guest registers) */
static inline void call_object_setPanelAllianceTimerLong(u32 panel) {
    set_panel_alliance_timer_long(panel);
}

#define LAND_ELEMENT_COLLISION_FLAGS 0x0A05FF01u
#define OBJECT_FLAG_LANDED_COLLISION 0x10
#define ACTION_LANDED                4

/* Apply Z velocity; once the object reaches the ground, spawn its landing
 * collision region, claim the panel for its side if allowed, and switch action. */
void land_and_claim_panel(BattleObject *obj) {
    s32 z = obj->ZCoord;
    s32 zVelocity = obj->ZVelocity;
    s32 newZ = z - zVelocity;
    obj->ZCoord = newZ;
    if (z > zVelocity) {
        return; /* still in the air */
    }

    obj->ZCoord = 0;

    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 element = obj->Element;
    u32 groundZ = obj->ZCoord;
    u32 damageDisabler = obj->DamageAndStaminaDamageCounterDisabler;

    call_object_spawnCollisionRegion_result_object_landAndClaimPanel spawned =
        call_object_spawnCollisionRegion_object_landAndClaimPanel(panelX, panelY, element, groundZ,
                                                                  LAND_ELEMENT_COLLISION_FLAGS, obj, damageDisabler, 1);
    if (spawned.object != NULL) {
        u32 flags = spawned.object->Flags;
        spawned.object->Flags = flags | OBJECT_FLAG_LANDED_COLLISION;
    }

    panelX = obj->PanelX;
    panelY = obj->PanelY;
    u32 alliance = obj->Alliance;
    /* panel flags this side requires set and clear */
    const Rec_byte_80C6514 *panelMasks = &byte_80C6514[alliance];
    u32 wantedSet = panelMasks->unk_04;
    u32 wantedClear = panelMasks->unk_00;

    u32 panelMatches = call_object_checkPanelParameters(panelX, panelY, wantedSet, wantedClear);
    if (panelMatches != 0) {
        panelX = obj->PanelX;
        panelY = obj->PanelY;
        alliance = obj->Alliance;

        u32 rowMatches = call_sub_800D668(panelX, panelY, alliance ^ 1, LAND_ELEMENT_COLLISION_FLAGS, (uintptr_t)obj,
                                          damageDisabler, (uintptr_t)panelMasks);
        if (rowMatches != 0) {
            panelX = obj->PanelX;
            panelY = obj->PanelY;
            u32 claimingAlliance = obj->Param1;
            set_panel_alliance(panelX, panelY, claimingAlliance, LAND_ELEMENT_COLLISION_FLAGS, obj, damageDisabler,
                               (uintptr_t)panelMasks);
            call_object_setPanelAllianceTimerLong(panelX);
        }
    }

    obj->CurAction = ACTION_LANDED;
}

/* object_landAndClaimPanel(r5 = battle object) -> r5 (unchanged)
 * r4, r6, r7 are preserved like the original's push/pop; r5 is put back too,
 * since a callee can leave it changed. */
Next object_landAndClaimPanel(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    land_and_claim_panel(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_PlayHurtAnimAndSetAction8_80C6524 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_PlayHurtAnimAndSetAction8_80C6524(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* IDs used by the hurt reaction */
enum {
    ANIM_HURT = 1,   /* animation: hurt */
    SFX_HURT = 0xA2, /* sound effect: hurt */
    ACTION_HURT = 8  /* action: hurt */
};

/* Start the hurt animation on a battle object: set its current animation to hurt,
 * play the hurt sound effect, then set its current action to hurt. */
void play_hurt_anim_and_set_action(BattleObject *battle_object, u32 sfx_arg) {
    battle_object->CurAnim = ANIM_HURT;
    call_PlaySoundEffect_battleObject_PlayHurtAnimAndSetAction8_80C6524(SFX_HURT, sfx_arg);
    battle_object->CurAction = ACTION_HURT;
}

/* battleObject_PlayHurtAnimAndSetAction8_80C6524: battle object pointer and sound argument */
Next battleObject_PlayHurtAnimAndSetAction8_80C6524(void) {
    play_hurt_anim_and_set_action(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_destroyObjectOnFrameFlag_80C6536 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Frame flag bit 7: the frame asks the object to destroy itself. */
enum { FRAME_FLAG_SELF_DESTRUCT = 0x80 };

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battle_destroyObjectOnFrameFlag_80C6536(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

/* Destroy the object when bit 7 of its current frame parameters is set. */
void destroy_object_if_frame_flag(BattleObject *obj) {
    u32 frame_flags = call_sprite_getFrameParameters_battle_destroyObjectOnFrameFlag_80C6536((ObjectHeader *)obj);

    if (frame_flags & FRAME_FLAG_SELF_DESTRUCT) {
        obj->CurState = CUR_STATE_DESTROY;
    }
}

/* battle_destroyObjectOnFrameFlag_80C6536(r5 = battle object) */
Next battle_destroyObjectOnFrameFlag_80C6536(void) {
    destroy_object_if_frame_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnTypeFObjectInitState_80C6548 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    TYPE_F_OBJECT_INDEX = 0xF, /* which type-3 object this spawns */
};

/* Spawns type-3 object 0xF and, if it succeeded, copies the panel position and
 * element into it, the alliance from the caller's object, and sets its
 * damage/stamina counter disabler. */
SpawnTypeFResult spawnTypeFObjectInitState(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                           BattleObject *sourceObj, u32 damageCounterDisabler) {
    /* The spawn receives panelY and element in its x and y arguments. */
    SpawnedBattleObject spawned = spawn_type3(TYPE_F_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);
    /* pointer field object is still u32: spawn_type3 returns the new object's address as a number */
    BattleObject *object = spawned.object;

    if (spawned.object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->Alliance = sourceObj->Alliance;
        object->DamageAndStaminaDamageCounterDisabler = damageCounterDisabler;
    }

    SpawnTypeFResult result;
    result.object = (ObjectHeader *)object;
    result.element = element;
    result.source = sourceObj;
    return result;
}

/* battle_spawnTypeFObjectInitState_80C6548(r0 = panelX, r1 = panelY, r2 = element,
 *   r3, r4, r5 = source object, r6 = counter disabler) -> r0 = object, r3 = element, r5 = source */
Next battle_spawnTypeFObjectInitState_80C6548(void) {
    SpawnTypeFResult result = spawnTypeFObjectInitState(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R0 = (u32)(uintptr_t)result.object;
    R3 = result.element;
    R5 = (u32)(uintptr_t)result.source;
    RETURN_TO_CALLER();
}
