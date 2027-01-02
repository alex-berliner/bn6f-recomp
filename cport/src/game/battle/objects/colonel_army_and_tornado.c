/*
 * battle/objects/colonel_army_and_tornado.c
 * The soldiers of ColArmy and the Tornado.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x30_80C9D00 ── */
void init_panel_object_object_initPanelObject(BattleObject *object);
void step_collision(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of a panel object: runs the handler of its state, then the shared update of its sprite. */
static void update_object_by_state_t3_0x30_80C9D00(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_object_object_initPanelObject(object);
        break;
    case CUR_STATE_UPDATE:
        step_collision(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
    step_paused_sprite(object);
}

/* t3_0x30_80C9D00(r5 = battle object) */
Next t3_0x30_80C9D00(void) {
    const u32 saved[] = {R4, R5, R6, R7, R8, R9, R11, R12, LR};
    update_object_by_state_t3_0x30_80C9D00(G(BattleObject, R5));
    R4 = saved[0], R5 = saved[1], R6 = saved[2], R7 = saved[3];
    R8 = saved[4], R9 = saved[5], R11 = saved[6], R12 = saved[7];
    LR = saved[8];
    RETURN_TO_CALLER();
}

/* ── object_initPanelObject ── */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 decide_direction_flip(BattleObject *object, AIAttackVars *attack_vars);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
void step_collision(BattleObject *object);

enum {
    PANEL_GUARD_SPRITE_FLAGS = 0x80,
    PANEL_GUARD_SPRITE_CATEGORY = 0x10,
    PANEL_GUARD_SPRITE_INDEX = 0x1D,
    PANEL_GUARD_FRAMES = 0x30,
    PANEL_GUARD_SELF_COLLISION = 0xC,
    PANEL_GUARD_TARGET_COLLISION = 0xD,
    PANEL_GUARD_HIT_MODIFIER = 3
};

static void load_panel_guard_sprite(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    load_object_sprite_sprite_load(PANEL_GUARD_SPRITE_FLAGS, PANEL_GUARD_SPRITE_CATEGORY, PANEL_GUARD_SPRITE_INDEX,
                                   header);
    set_sprite_no_shadow(header);
    set_sprite_flip_sprite_setFlip(decide_direction_flip(object, NULL), (uintptr_t)object);
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
}

/* Initialise an object that stands on a panel: set up its sprite, timer and collision, reserve its panel and run its
 * first update. It is freed instead if it is not on a valid panel or there is no free collision data. */
void init_panel_object_object_initPanelObject(BattleObject *object) {
    if (check_current_panel(object).resultX == 0) {
        release_battle_object_memory(object);
        return;
    }
    load_panel_guard_sprite(object);
    object->Timer = PANEL_GUARD_FRAMES;
    set_coordinates_from_panels(object);

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }
    setup_collision_data(collision, object, object, PANEL_GUARD_SELF_COLLISION, PANEL_GUARD_TARGET_COLLISION,
                         PANEL_GUARD_HIT_MODIFIER);
    set_collision_hit_effect(object, 0);
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    object->FuturePanelX = object->PanelX;
    object->FuturePanelY = object->PanelY;
    reserve_panel_with_lookup(object->PanelX, object->PanelY, (ObjectHeader *)object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    step_collision(object);
}

/* object_initPanelObject(r5 = object) */
Next object_initPanelObject(void) {
    u32 saved_r5 = R5;
    init_panel_object_object_initPanelObject(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_stepCollision ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 battle_time_stop_flag(void);
u32 timer_wait_step(BattleObject *obj, u32 scratch_value, u32 sound_param);
u32 spawn_ahead_random_height_tick(BattleObject *object, u32 spawn_output);
u32 destroy_on_frame_delete_flag(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

/* CurAction values (byte offsets into the handler table) */
enum { SPITTER_WAIT = 0, SPITTER_ATTACK = 4, SPITTER_LEAVE = 8 };

/* Per-frame update of an object that attacks the panels ahead: take its collision off the panels, run its
 * current action (not during time stop) and put the collision back. */
void step_collision(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (battle_time_stop_flag() == 0) {
        switch (object->CurAction) {
        case SPITTER_WAIT:
            timer_wait_step(object, 0, 0);
            break;
        case SPITTER_ATTACK:
            spawn_ahead_random_height_tick(object, 0);
            break;
        case SPITTER_LEAVE:
            destroy_on_frame_delete_flag(object);
            break;
        default: /* past the handler table */
            break;
        }
    }
    present_collision_data(object);
}

/* object_stepCollision(r5 = battle object) */
Next object_stepCollision(void) {
    u32 saved_r7 = R7;
    step_collision(G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectTimerWaitStep ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_objectTimerWaitStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    /* Timer value at which the one-time wait event fires. */
    TIMER_WAIT_TRIGGER = 0x1E,
    /* Sound effect id: 0x45 + 0xFF. */
    SOUND_TIMER_WAIT_TRIGGER = 0x144,
    /* Timer2 value set when the wait expires. Not named as a shot wait: nothing here fires a shot. */
    NEXT_ACTION_TIMER2 = 3
};

/* One frame of a battle object's timed wait.
 * Returns 0 if the wait event cleared the collision region this frame, else scratch_value unchanged. */
u32 timer_wait_step(BattleObject *obj, u32 scratch_value, u32 sound_param) {
    if (obj->Timer == TIMER_WAIT_TRIGGER) {
        /* One-time event: show the object, reset its animation,
         * clear its collision region and play the sound. */
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->CurAnim = 0;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
        clear_collision_region_object_clearCollisionRegion(obj);
        scratch_value = 0;
        call_PlaySoundEffect_battle_objectTimerWaitStep(SOUND_TIMER_WAIT_TRIGGER, sound_param);
    }

    /* Count the timer down by one, reading it again after the calls. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining > 0) {
        /* Still counting down. */
        return scratch_value;
    }

    /* Timer expired: switch to the next animation, action and phase. */
    obj->CurAnim = 1; /* animation that follows the wait */
    obj->Timer2 = NEXT_ACTION_TIMER2;
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
    return scratch_value;
}

/* battle_objectTimerWaitStep (0x080C9DE0): r5 = object, r2 = sound argument. */
Next battle_objectTimerWaitStep(void) {
    R1 = timer_wait_step(G(BattleObject, R5), R1, R2);
    RETURN_TO_CALLER();
}

/* ── ai_spawnAheadRandomHeightPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_ai_spawnAheadRandomHeightPhase(void) {
    return step_positive_rng().value;
}

FrontDirection front_direction_of(BattleObject *obj);

SpawnT3Result spawn_t3_then_init(u32 owner_obj, u32 spawn_a, u32 spawn_b, u32 arg3, u32 arg4, BattleObject *init_arg,
                                 u32 damage);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_spawnAheadRandomHeightPhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* ai_spawnAheadRandomHeightPhase: one tick of the spawn-ahead attack phase.
 * Phase 0 arms the object (phase 1, timer 10), fires a t3 attack in front of
 * it at a random height from a 4-entry table, and plays a sound. Each tick
 * counts Timer down. When Timer runs out, Timer2 counts down, and when that
 * runs out too, the object moves to the next animation and action with the
 * phase cleared. */

enum {
    PHASE_ATTACK = 0,                                   /* arm the countdown and fire */
    PHASE_COUNTDOWN_ai_spawnAheadRandomHeightPhase = 1, /* wait for the countdown to run out */
    HEIGHT_TABLE_INDEX_MASK = 3,                        /* the height table has four entries */
    SPAWN_AHEAD_ATTACK_PARAMS = 0x11,                   /* parameters given to the spawned attack */
    SPAWN_AHEAD_ATTACK_SOUND = 0xB9                     /* sound effect played when the attack is fired */
};

/* Fire the attack in the column in front of the object, at a random height.
 * Returns the spawner's first output. */
static u32 spawn_ahead_attack(BattleObject *object) {
    u32 table_index = call_GetPositiveSignedRNG_ai_spawnAheadRandomHeightPhase() & HEIGHT_TABLE_INDEX_MASK;
    u32 height_bits = dword_80C9E84[table_index] << 16;

    u32 column = front_direction_of(object).facing_multiplier;
    column += object->PanelX;
    u32 row = object->PanelY;
    u32 element = object->Element;

    SpawnT3Result spawn = spawn_t3_then_init(column, row, element, height_bits, SPAWN_AHEAD_ATTACK_PARAMS, object,
                                             object->DamageAndStaminaDamageCounterDisabler);
    call_PlaySoundEffect_ai_spawnAheadRandomHeightPhase(SPAWN_AHEAD_ATTACK_SOUND, spawn.out_second);
    return spawn.out_first;
}

/* Returns the attack spawner's first output on a tick that fires, else
 * spawn_output unchanged. */
u32 spawn_ahead_random_height_tick(BattleObject *object, u32 spawn_output) {
    /* Phase 0: arm the object and fire the attack. */
    if (object->CurPhase == PHASE_ATTACK) {
        object->CurPhase = PHASE_COUNTDOWN_ai_spawnAheadRandomHeightPhase;
        object->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;
        spawn_output = spawn_ahead_attack(object);
    }

    /* Main countdown. The original's signed "greater than zero" test after
     * decrementing is timer > 1 for the value before the decrement. */
    u32 timer = object->Timer;
    object->Timer = timer - 1;
    if (timer > 1) {
        return spawn_output;
    }

    /* Second countdown. */
    u32 timer2 = object->Timer2;
    object->Timer2 = timer2 - 1;
    if (timer2 > 1) {
        /* Still waiting: go back to phase 0 for the next cycle. */
        object->CurPhase = PHASE_ATTACK;
        return spawn_output;
    }

    /* Both countdowns done: switch to the next animation and action. */
    object->CurAnim = CUR_ANIM_SETTLE;
    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;
    return spawn_output;
}

/* ai_spawnAheadRandomHeightPhase: 080C9E20. r5 = battle object. The attack spawner takes the actor's
 * damage word in r6. The original restores r4 and r6 from its push/pop, so the preserved registers are
 * saved at entry and written back here. */
Next ai_spawnAheadRandomHeightPhase(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R6 = G(BattleObject, R5)->DamageAndStaminaDamageCounterDisabler;
    R1 = spawn_ahead_random_height_tick(G(BattleObject, R5), R1);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_destroyOnFrameDeleteFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_object_destroyOnFrameDeleteFlag(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_object_destroyOnFrameDeleteFlag(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_object_destroyOnFrameDeleteFlag(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

/* Frame-parameter bit: the object is destroyed when its frame's delete flag is set. */
#define FRAME_FLAG_DESTROY_ON_DELETE 0x80u

/* Results of object_destroyOnFrameDeleteFlag. */

/* If the object's current frame has the delete flag set, release its reserved panel and
 * collision region, then move it to the destroy state. */
u32 destroy_on_frame_delete_flag(BattleObject *object) {
    u32 out;
    u32 frame_flags = call_sprite_getFrameParameters_object_destroyOnFrameDeleteFlag((ObjectHeader *)object);
    u32 masked = frame_flags & FRAME_FLAG_DESTROY_ON_DELETE;

    if (masked == 0) {
        out = FRAME_FLAG_DESTROY_ON_DELETE;
        return out;
    }

    /* Release the panel reservation and collision region, then enter the destroy state. */
    call_object_removePanelReserve_object_destroyOnFrameDeleteFlag(object->FuturePanelX, object->FuturePanelY,
                                                                   (uintptr_t)object);
    out = call_object_clearCollisionRegion_object_destroyOnFrameDeleteFlag(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    return out;
}

/* object_destroyOnFrameDeleteFlag: 080C9E88-080C9EA6 THUMB */
Next object_destroyOnFrameDeleteFlag(void) {
    u32 res = destroy_on_frame_delete_flag(G(BattleObject, R5));
    R1 = res;
    RETURN_TO_CALLER();
}

/* ── object_spawnType30WithSourceLink ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SOURCE_LINK_SPAWN_INDEX = 0x30 /* type-3 object index of the spawned object */
};

/* Spawn a type-3 object linked to its source. If that succeeds, give it the panel
 * position, element and damage, copy the source's alliance and direction flip,
 * link it back to the source and let it update during time stop.
 * Returns the new header flags, or panelX unchanged if the spawn failed. */
u32 spawn_type30_linked_to_source(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, u32 damage,
                                  BattleObject *source) {
    SpawnedBattleObject spawned = spawn_type3(SOURCE_LINK_SPAWN_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        return panelX;
    }

    BattleObject *newObj = spawned.object;
    newObj->PanelX = panelX;
    newObj->PanelY = panelY;
    newObj->Element = element;
    newObj->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
    newObj->DamageAndStaminaDamageCounterDisabler = damage;
    newObj->RelatedObject1Ptr = source;

    ObjectHeader *header = (ObjectHeader *)newObj;
    u8 flags = header->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    header->Flags = flags;
    return flags;
}

/* object_spawnType30WithSourceLink(r0 = panelX, r1 = panelY, r2 = element,
 *                                  r3 = spawn z, r4 = spawn params, r5 = source, r6 = damage) */
Next object_spawnType30WithSourceLink(void) {
    u32 sourceObject = R5;
    R1 = spawn_type30_linked_to_source(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    R5 = sourceObject;
    RETURN_TO_CALLER();
}

/* ── battle_queuePartyObjectSprites ── */
u32 queue_object_sprite(BattleObject *const *slot, u32 queue_value, u32 spawn_params, u32 damage, u32 element,
                        BattleObject *source);

#define PARTY_OBJECT_SLOTS 8

/* Queue the sprite of each of the 8 entries in the battle object list. Returns what the last one leaves. */
u32 queue_party_object_sprites(u32 queue_value, u32 spawn_params, u32 damage, u32 element, BattleObject *source) {
    BattleObjectListState *list = (BattleObjectListState *)eToolkit.BattleStatePtr;
    for (u32 slot = 0; slot < PARTY_OBJECT_SLOTS; slot++) {
        queue_value = queue_object_sprite(&list->Objects[slot], queue_value, spawn_params, damage, element, source);
    }
    return queue_value;
}

/* battle_queuePartyObjectSprites(r1, r4, r6 = passed through, r2 = element, r5 = source) -> r1, r3 */
Next battle_queuePartyObjectSprites(void) {
    R1 = queue_party_object_sprites(R1, R4, R6, R2, G(BattleObject, R5));
    R3 = 0; /* the loop counter has run out */
    RETURN_TO_CALLER();
}

/* ── battle_queueObjectSprite ── */
u32 spawn_type30_linked_to_source(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, u32 damage,
                                  BattleObject *source);
void battleObject_setCollisionFlag40000(BattleObject *object, u32 collisionData, u32 flags2);

/* An object with this name ID never gets the effect */
#define QOS_EXCLUDED_NAME_ID 0xDA
/* Collision status bits that suppress the effect */
#define QOS_BLOCKING_FLAGS 0x348000

/* Spawn a type-30 object linked to SOURCE, on the panel of the battle object in *SLOT. Nothing is spawned if the slot
 * is empty, the object is excluded, it has no collision data, or its collision flags block it. Returns the last value
 * looked at, or the result of the spawn; an empty slot returns QUEUE_VALUE unchanged. */
u32 queue_object_sprite(BattleObject *const *slot, u32 queue_value, u32 spawn_params, u32 damage, u32 element,
                        BattleObject *source) {
    BattleObject *object = *slot;
    if (object == NULL) {
        return queue_value;
    }
    if (object->NameID == QOS_EXCLUDED_NAME_ID) {
        return object->NameID;
    }
    CollisionData *collision = object->CollisionDataPtr;
    if (collision == NULL) {
        return 0;
    }
    u32 collision_flags = collision->ObjectFlags2;
    if ((collision_flags & QOS_BLOCKING_FLAGS) != 0) {
        return collision_flags;
    }
    battleObject_setCollisionFlag40000(object, collision_flags, QOS_BLOCKING_FLAGS);
    return spawn_type30_linked_to_source(object->PanelX, object->PanelY, element, 0, spawn_params, damage, source);
}

/* battle_queueObjectSprite(r0 = address of a list slot, r4, r6, r7 = spawn arguments, r5 = source) -> r1 */
Next battle_queueObjectSprite(void) {
    R1 = queue_object_sprite(G(BattleObject *const, R0), R1, R4, R6, R7, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_decideFacingFlip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_decideFacingFlip(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_object_decideFacingFlip;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_object_decideFacingFlip
call_GetAllianceDependentPanelParamArgs_object_decideFacingFlip(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_object_decideFacingFlip){result.param, result.args};
}

u32 find_last_matching_panel_x(u32 startX, u32 startY, u32 requiredFlags, u32 forbiddenFlags, u32 xStep);
/* generated wrapper: battle_scanRowForLastMatchingPanel_800D120 calls its typed function find_last_matching_panel_x directly (C values, no guest registers) */
static inline u32 call_battle_scanRowForLastMatchingPanel_800D120(u32 startX, u32 startY, u32 requiredFlags,
                                                                  u32 forbiddenFlags, u32 xStep) {
    return find_last_matching_panel_x(startX, startY, requiredFlags, forbiddenFlags, xStep);
}

RowPickRegs pick_random_row_object_field(u32 row, BattleObject *object);

enum {
    /* Distance from the first panel column to the last one. */
    PANEL_COLUMN_SPAN = 5
};

/* object_decideFacingFlip: decides whether the object flips its facing.
 * Stores the flip into DirectionFlip and returns flip ^ Alliance (the resulting facing side). */
u32 decide_direction_flip(BattleObject *object, AIAttackVars *attack_vars) {
    u32 front_direction = call_object_getFrontDirection_object_decideFacingFlip(object);
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;

    /* Alliance-dependent panel table for the object's side. */
    call_GetAllianceDependentPanelParamArgs_result_object_decideFacingFlip table =
        call_GetAllianceDependentPanelParamArgs_object_decideFacingFlip(A_off_80C9F64, object);

    /* Nonzero when a matching panel exists in the object's row: no flip needed. */
    u32 match_in_row =
        call_battle_scanRowForLastMatchingPanel_800D120(panel_x, panel_y, table.param, table.args, front_direction);

    u32 flip;
    if (match_in_row != 0) {
        flip = 0;
    } else {
        RowPickRegs pick;
        pick = pick_random_row_object_field(object->PanelY, object);
        if (pick.column_or_count != 0) {
            flip = 1;
        } else {
            /* Flip when the object's column matches the column implied by its alliance. */
            u32 alliance = object->Alliance;
            u32 target_x = ((alliance ^ 1) * PANEL_COLUMN_SPAN) + 1;
            flip = 0;
            if (target_x == object->PanelX) {
                flip = 1;
            }
        }
    }

    object->DirectionFlip = flip;
    return flip ^ object->Alliance;
}

Next object_decideFacingFlip(void) {
    /* The original pushes and pops r4 and r7, so it returns with their entry values. */
    u32 entry_r4 = R4;
    u32 entry_r7 = R7;
    R0 = decide_direction_flip(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = entry_r4;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0x31_80C9F78 ── */
u32 init_trap_object(u32 r4, BattleObject *obj, u32 r8);
void per_frame_update(BattleObject *obj, u32 r8);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Per-frame entry of a trap object: run the handler for its current state
 * (init, per-frame update or destroy). Returns the object address the caller
 * continues with: the destroy handler's result, else the one passed in. */
static u32 run_trap_object_state(BattleObject *object, u32 objectAddress, u32 collisionValue4, u32 handlerValue8) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_trap_object(collisionValue4, object, handlerValue8);
        break;
    case CUR_STATE_UPDATE:
        per_frame_update(object, handlerValue8);
        break;
    case CUR_STATE_DESTROY:
        return release_battle_object_object_genericDestroy(object);
    default:
        break; /* past the handler table: out of domain */
    }
    return objectAddress;
}

/* t3_0x31_80C9F78(r5 = battle object) */
Next t3_0x31_80C9F78(void) {
    u32 object = R5, saved_r6 = R6;
    R5 = run_trap_object_state(G(BattleObject, object), object, R4, R8);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_initTrapObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 lookup_value_for_object_panel(BattleObject *object);
/* generated wrapper: sub_80CA234 calls its typed function lookup_value_for_object_panel directly (C values, no guest registers) */
static inline u32 call_sub_80CA234(BattleObject *object) {
    return lookup_value_for_object_panel(object);
}

u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline u32 call_object_isCurrentPanelValid_battle_initTrapObject(BattleObject *battleObject) {
    return check_current_panel(battleObject).resultX;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_initTrapObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initTrapObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battle_initTrapObject(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_initTrapObject(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_initTrapObject(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initTrapObject(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initTrapObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battle_initTrapObject(BattleObject *object) {
    return create_collision_data(object).data;
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_battle_initTrapObject(CollisionData *data, u32 table_self,
                                                                       u32 table_target, u32 hit_modifier,
                                                                       BattleObject *parent) {
    return setup_collision_data(data, parent, parent, table_self, table_target, hit_modifier).status_arg;
}

void set_hit_effect_from_element(BattleObject *object);
/* generated wrapper: battle_setCollisionHitEffectFromElement calls its typed function set_hit_effect_from_element directly (C values, no guest registers) */
static inline void call_battle_setCollisionHitEffectFromElement(BattleObject *object) {
    set_hit_effect_from_element(object);
}

u32 set_collision_status_effect(u8 status, BattleObject *object);
/* generated wrapper: object_setCollisionStatusEffect1 calls its typed function set_collision_status_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionStatusEffect1_battle_initTrapObject(u32 status, BattleObject *object) {
    set_collision_status_effect((u8)status, object);
}

PackedParamResult set_collision_packed_param(BattleObject *object, u32 low, u32 high);
/* generated wrapper: battle_collisionSetPackedParam calls its typed function set_collision_packed_param directly (C values, no guest registers) */
static inline u32 call_battle_collisionSetPackedParam_battle_initTrapObject(u32 low, u32 high, BattleObject *object) {
    return set_collision_packed_param(object, low, high).packed;
}

u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void per_frame_update(BattleObject *obj, u32 collision_data_address);

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_battle_initTrapObject(BattleObject *obj) {
    release_battle_object_memory(obj);
}

enum {
    /* Panel type set under a trap that changed type */
    TRAP_PANEL_TYPE = 2,
    TRAP_DAMAGE_FLAG_BITS = 0xf800,
    /* Sprite loaded for a placed trap */
    TRAP_SPRITE_FLAGS = 0x80,
    TRAP_SPRITE_CATEGORY = 0x0c,
    TRAP_SPRITE_INDEX = 0x17,
    /* Collision setup */
    TRAP_COLLISION_SELF_TYPE = 0x12,
    TRAP_COLLISION_TARGET_TYPE = 5,
    TRAP_HIT_MODIFIER = 1,
    TRAP_PACKED_PARAM_LOW = 0x54,
    TRAP_PACKED_PARAM_HIGH = 5,
    /* Sound played when the trap appears */
    TRAP_PLACE_SOUND = 0xb8
};

/* Set up a newly placed trap object: its panel and damage, sprite, position and
 * collision data. The object is freed if its panel is invalid or no collision
 * data is available. Param1 is the trap type.
 * Returns the address of the trap type's table entry, or the address passed in
 * if the panel is invalid and the entry is never looked up. */
u32 init_trap_object(u32 type_entry_address, BattleObject *obj, u32 collision_data_address) {
    /* Type 1 may turn into another type here. If it does, mark the panel and
     * double the damage, leaving the damage flag bits as they are. */
    if (obj->Param1 == 1) {
        u32 new_type = call_sub_80CA234(obj);
        obj->Param1 = new_type;
        if (new_type != 1) {
            u32 panel_x = obj->PanelX;
            u32 panel_y = obj->PanelY;
            set_panel_type_object_setPanelType(panel_x, panel_y, TRAP_PANEL_TYPE);

            u32 damage = obj->Damage;
            u32 flag_bits = damage & TRAP_DAMAGE_FLAG_BITS;
            u32 amount = damage & ~TRAP_DAMAGE_FLAG_BITS;
            obj->Damage = (amount << 1) | flag_bits;
        }
    }

    if (call_object_isCurrentPanelValid_battle_initTrapObject(obj) == 0) {
        call_object_freeMemory_battle_initTrapObject(obj);
        return type_entry_address;
    }

    /* Sprite setup */
    obj->Flags |= OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(TRAP_SPRITE_FLAGS, TRAP_SPRITE_CATEGORY, TRAP_SPRITE_INDEX, (ObjectHeader *)obj);
    call_sprite_noShadow_battle_initTrapObject((ObjectHeader *)obj);
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_battle_initTrapObject(0, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battle_initTrapObject((ObjectHeader *)obj);
    call_sprite_setFlip_battle_initTrapObject(call_object_getFlip_battle_initTrapObject(obj), (uintptr_t)obj);

    obj->ExtraWord60 = 1;
    call_object_setCoordinatesFromPanels_battle_initTrapObject(obj);
    obj->ZCoord = 0;

    /* Per-type table of { palette, timer } byte pairs */
    const Rec_byte_80CA064 *type_entry = &byte_80CA064[obj->Param1];
    u32 timer = type_entry->unk_01;
    obj->ExtraWord64 = timer;
    obj->Timer2 = timer;
    call_sprite_setPalette_battle_initTrapObject(type_entry->unk_00, (ObjectHeader *)obj);

    /* Collision setup */
    CollisionData *collision = call_object_createCollisionData_battle_initTrapObject(obj);
    if (collision == 0) {
        call_object_freeMemory_battle_initTrapObject(obj);
        return (uintptr_t)type_entry;
    }

    call_object_setupCollisionData_battle_initTrapObject(collision, TRAP_COLLISION_SELF_TYPE,
                                                         TRAP_COLLISION_TARGET_TYPE, TRAP_HIT_MODIFIER, obj);
    call_battle_setCollisionHitEffectFromElement(obj);

    u32 status_effect = obj->Param2;
    if (status_effect != 0) {
        call_object_setCollisionStatusEffect1_battle_initTrapObject(status_effect, obj);
    }

    if (obj->Param1 == BATTLE_OBJECT_PARAM1_TRAP) {
        call_battle_collisionSetPackedParam_battle_initTrapObject(TRAP_PACKED_PARAM_LOW, TRAP_PACKED_PARAM_HIGH, obj);
    }

    present_collision_data(obj);
    /* The sound parameter is not used for anything this function keeps. */
    play_sound_effect(TRAP_PLACE_SOUND, 0);

    /* Switch to the update state and run the first frame right away. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    per_frame_update(obj, collision_data_address);
    return (uintptr_t)type_entry;
}

/* battle_initTrapObject(r5 = trap object, r7, r8) -> r4; r6 is kept */
Next battle_initTrapObject(void) {
    u32 saved_r6 = R6;
    R4 = init_trap_object(R4, G(BattleObject, R5), R8);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_perFrameUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
/* generated wrapper: object_removeCollisionData calls its typed function remove_collision_data_object_removeCollisionData directly (C values, no guest registers) */
static inline void call_object_removeCollisionData_object_perFrameUpdate(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
}

void spawn_collision_effect(BattleObject *object);

BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline bool call_battle_isBattleOver_object_perFrameUpdate(void) {
    BattleOverResult result = check_battle_over();
    return result.lastByte == 0;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_perFrameUpdate(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

void update_timed_collision_pulse(BattleObject *obj);
/* generated wrapper: battle_timedCollisionPulseUpdate calls its typed function update_timed_collision_pulse directly (C values, no guest registers) */
static inline void call_battle_timedCollisionPulseUpdate(BattleObject *obj) {
    update_timed_collision_pulse(obj);
}

struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
/* generated wrapper: object_updateSprite calls its typed function update_object_sprite_object_updateSprite directly (C values, no guest registers) */
static inline u32 call_object_updateSprite_object_perFrameUpdate(BattleObject *obj) {
    return update_object_sprite_object_updateSprite(obj).next_collision_accumulator;
}

u32 present_collision_data(BattleObject *battle_object);

/* Per-frame upkeep of a battle object: refresh its collision data and sprite.
 * Once the battle is over, hide the object and move it to the destroy state instead.
 * The callers hand over a collision data address that none of the steps here takes. */
void per_frame_update(BattleObject *obj, u32 collision_data_address) {
    (void)collision_data_address;

    call_object_removeCollisionData_object_perFrameUpdate(obj);
    spawn_collision_effect(obj);

    if (!call_battle_isBattleOver_object_perFrameUpdate()) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        call_object_clearCollisionRegion_object_perFrameUpdate(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Something hit the object this frame: clear its collision region. */
    CollisionData *collision_data = obj->CollisionDataPtr;
    if (collision_data->FlagsFromCollision != 0) {
        call_object_clearCollisionRegion_object_perFrameUpdate(obj);
    }

    call_battle_timedCollisionPulseUpdate(obj);
    call_object_updateSprite_object_perFrameUpdate(obj);
    present_collision_data(obj);
}

Next object_perFrameUpdate(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_lr = LR;
    per_frame_update(G(BattleObject, R5), R8);
    R4 = saved_r4;
    R6 = saved_r6;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_timedCollisionPulseUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_timedCollisionPulseUpdate(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_timedCollisionPulseUpdate(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

enum { PULSE_FLAG_CLEAR_ON_EXPIRY = 1 << 1 };

/* Re-register the collision region periodically until the object's lifetime expires. */
void update_timed_collision_pulse(BattleObject *obj) {
    if (--obj->Timer == 0) {
        call_object_clearCollisionRegion_battle_timedCollisionPulseUpdate(obj);
        obj->Flags &= ~PULSE_FLAG_CLEAR_ON_EXPIRY;
        /* Enter destruction and reset the action and phase bytes together. */
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    s32 pulse_timer = obj->Timer2;
    s32 pulse_step = obj->ExtraWord60;
    obj->Timer2 = pulse_timer - pulse_step;

    /* Reload the pulse timer when this step reaches or passes zero. */
    if (pulse_timer <= pulse_step) {
        obj->Timer2 = obj->ExtraWord64;
        call_object_setCollisionRegion_battle_timedCollisionPulseUpdate(1, obj);
    }
}

/* battle_timedCollisionPulseUpdate(r5 = battle object) */
Next battle_timedCollisionPulseUpdate(void) {
    update_timed_collision_pulse(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject31 ── */
enum {
    SPAWNED_OBJECT31_INDEX = 0x31 /* type 3 battle object index */
};

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn battle object #0x31 (a type 3 object) at a panel, on the same side as its parent. */
void spawn_object31(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                    u32 damage) {
    /* The spawner gets the panel row, element and the two extra arguments as they were passed in. */
    BattleObject *object = spawn_type3(SPAWNED_OBJECT31_INDEX, panelY, element, spawnArg3, spawnArg4).object;

    if (object == NULL) { /* no free object slot */
        return;
    }

    object->Element = element;
    object->PanelX = panelX;
    object->PanelY = panelY;
    /* the timer starts from the halfword that begins at Param3 */
    object->Timer = *(const u16 *)&object->Param3;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->Alliance = parent->Alliance;
}

Next battle_spawnObject31(void) {
    u32 panelX = R0, panelY = R1, element = R2, parent = R5;
    spawn_object31(panelX, panelY, element, R3, R4, G(BattleObject, parent), R6);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAreaPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_spawnAreaPanels(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void spawn_object31(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                    u32 damage);

enum {
    PATTERN_END = 0x7F, /* dx value that terminates a panel pattern */
    MAX_PATTERN = 3     /* largest pattern index; bigger sizes are capped to it */
};

/* One panel of an area pattern, relative to the centre panel (layout as this function uses it). */
typedef struct {
    s8 dx;
    s8 dy;
} PanelOffset_battle_spawnAreaPanels;

/* Spawn one type-31 battle object on every panel of an area pattern around
 * (panel_x, panel_y). The pattern's X offsets are given for a caster facing
 * forward and are mirrored by the caster's front direction.
 * element, spawn_arg3 and the caster are handed unchanged to every object.
 * Returns element once an object has been spawned, else spawn_arg3. */
u32 spawn_area_panels(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg3, BattleObject *caster, s32 size,
                      u32 damage) {
    if (size > MAX_PATTERN) {
        size = MAX_PATTERN;
    }

    u32 front = call_object_getFrontDirection_battle_spawnAreaPanels(caster);
    u32 object_params = byte_80CA170[size];

    const PanelOffset_spawnAreaPanels *panel = off_80CA160[size];
    u32 last_value = spawn_arg3;

    for (; panel->dx != PATTERN_END; panel++) {
        u32 x = panel->dx * front + panel_x;
        u32 y = panel->dy + panel_y;

        spawn_object31(x, y, element, spawn_arg3, object_params, caster, damage);
        last_value = element;
    }
    return last_value;
}

/* battle_spawnAreaPanels(r0 = panel X, r1 = panel Y, r2 = element, r3, r5 = caster, r7 = size)
 * r3 is left as the last spawn leaves it; r4 and r5 are preserved. */
Next battle_spawnAreaPanels(void) {
    u32 saved_r4 = R4;
    u32 caster = R5;
    R3 = spawn_area_panels(R0, R1, R2, R3, G(BattleObject, caster), (s32)R7, R6);
    R4 = saved_r4;
    R5 = caster;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectPattern ── */
FrontDirection front_direction_of(BattleObject *obj);
void spawn_object31(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                    u32 damage);

/* Effect pattern tables in ROM. Each pattern is a list of (dx, dy) byte pairs
 * ended by 0x7F. dx is scaled by the object's facing direction. */
enum {
    EFFECT_PATTERN_MAX = 3,   /* larger pattern ids are clamped to this */
    EFFECT_PATTERN_END = 0x7F /* terminator byte of a pattern's offset list */
};

/* One entry of a pattern's offset list, layout as this function uses it. */

/* Spawn one object per (dx, dy) entry of the pattern, centred on (baseX, baseY).
 * Returns the element if anything was spawned, else spawnArg3 unchanged. */
u32 spawn_effect_pattern(u32 baseX, u32 baseY, u32 element, u32 spawnArg3, BattleObject *parent, s32 pattern,
                         u32 damage) {
    u32 result = spawnArg3;

    if (pattern > EFFECT_PATTERN_MAX) {
        pattern = EFFECT_PATTERN_MAX;
    }

    /* Each table holds one 4-byte entry per pattern: the spawn flags word and the offset list. */
    u32 tableOffset = pattern << 2;
    u32 spawnFlags = byte_80CA208[tableOffset / sizeof(*byte_80CA208)];

    const EffectOffset *offset = off_80CA1F8[tableOffset / sizeof(*off_80CA1F8)];
    u32 facing = front_direction_of(parent).facing_multiplier;

    while (offset->dx != EFFECT_PATTERN_END) {
        s32 dx = offset->dx;
        s32 dy = offset->dy;

        spawn_object31(baseX + dx * facing, /* x offset is scaled by facing direction */
                       baseY + dy, element, spawnArg3, spawnFlags, parent, damage);

        result = element;
        offset++;
    }

    return result;
}

Next battle_spawnEffectPattern(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    R3 = spawn_effect_pattern(R0, R1, R2, R3, G(BattleObject, R5), (s32)R7, R6);
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_80CA234 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel;
} call_object_getPanelDataOffset_result_sub_80CA234;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_sub_80CA234 call_object_getPanelDataOffset_sub_80CA234(u32 r0,
                                                                                                           u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_sub_80CA234){result.panelData};
}

/* byte_80CA25C: entries keyed by panel type, ending with an entry of this type
 * that supplies the default for every other panel type. */
enum { PANEL_TABLE_END = 0xFF };

/* Look up the type of the panel under the object and return the matching
 * entry's second value (the default entry's if the type is not listed). */
u32 lookup_value_for_object_panel(BattleObject *object) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    PanelData *panelData = call_object_getPanelDataOffset_sub_80CA234(panelX, panelY).panel;
    u32 panelType = panelData->Type;

    const Rec_byte_80CA25C *entry = byte_80CA25C;
    for (;;) {
        u32 entryType = entry->unk_00;
        if (entryType == PANEL_TABLE_END || entryType == panelType) {
            break;
        }
        entry++;
    }

    return entry->unk_02;
}

/* sub_80CA234(r5 = battle object) -> r0 */
Next sub_80CA234(void) {
    R0 = lookup_value_for_object_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
