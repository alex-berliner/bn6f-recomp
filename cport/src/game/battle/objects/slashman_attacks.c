/*
 * battle/objects/slashman_attacks.c
 * Attack objects of SlashMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x43_80CC76C ── */
/* the handlers of off_80CC784 (typed functions, called directly) */
void init_battle_enemy(BattleObject *obj);
void resolve_collision_hit(BattleObject *object, u32 caller_value);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x43_80CC76C(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of a battle enemy object: dispatch on its current state
 * (init, resolve collision/hit, destroy), then update its sprite.
 * Returns the object the sprite update leaves behind. */
static u32 update_battle_enemy(BattleObject *object) {
    /* CurState is a byte offset into the table of handler pointers:
     *   spawn_initBattleEnemy, battleObject_resolveCollisionHit, object_genericDestroy */
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_battle_enemy(object);
        break;
    case CUR_STATE_UPDATE:
        resolve_collision_hit(object, 0);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf741b500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x43_80CC76C(object);
}

/* t3_0x43_80CC76C(r5 = battle object); registers and flags are left as the callees set them */
Next t3_0x43_80CC76C(void) {
    u32 saved_r4 = R4;
    R5 = update_battle_enemy(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── spawn_initBattleEnemy ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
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
    ENEMY_SPRITE_LOAD_FLAGS = 0x80,
    ENEMY_SPRITE_CATEGORY = 0x10,
    ENEMY_SPRITE_INDEX = 0x39,
    ENEMY_SELF_COLLISION_TYPE = 0x40,
    ENEMY_TARGET_COLLISION_TYPE = 0xD,
    ENEMY_HIT_MODIFIER = 3,
    ENEMY_HIT_EFFECT = 0xFF /* hit-effect type stored in the enemy's collision data */
};

/* First-frame setup of an enemy battle object: place it on its panel, load its
 * sprite, attach collision data and give it its HP. If no collision data can be
 * allocated, the object is freed instead. */
void init_battle_enemy(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    set_coordinates_from_panels(obj);
    obj->Z16 = BATTLE_OBJ_Z16_SPAWN_INIT;

    /* load the sprite and start its first animation */
    load_object_sprite_sprite_load(ENEMY_SPRITE_LOAD_FLAGS, ENEMY_SPRITE_CATEGORY, ENEMY_SPRITE_INDEX, header);
    set_sprite_shadow_flags(header);
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        /* no collision slot: despawn */
        release_battle_object_memory(obj);
        return;
    }

    u32 frozen_self_flags = ENEMY_TARGET_COLLISION_TYPE;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, ENEMY_SELF_COLLISION_TYPE,
                                                ENEMY_TARGET_COLLISION_TYPE, ENEMY_HIT_MODIFIER, &frozen_self_flags);
    set_collision_hit_effect(obj, ENEMY_HIT_EFFECT);
    present_collision_data(obj);

    /* starting HP comes from a per-variant table */
    u16 hp = byte_80CC764[obj->Param1];
    obj->HP = hp;
    obj->MaxHP = hp;

    /* switch to the update state from the next frame on */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* spawn_initBattleEnemy(r5 = battle object, r8) */
Next spawn_initBattleEnemy(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 return_address = LR;
    init_battle_enemy(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_resolveCollisionHit ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageResult object_apply_damage(u32 r0, u32 r2, BattleObject *r5);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 play_sound_then_exit(BattleObject *obj, u32 incoming_value, u32 sound_param);
u32 wait_phase_then_next_action(BattleObject *object, u32 callerArg, u32 carry, u32 overflow);
u32 update_sliding_projectile(u32 sound_param, BattleObject *obj);

enum {
    /* CurAction values: byte offsets into the handler table */
    ACTION_SOUND_THEN_EXIT = 0,
    ACTION_WAIT_THEN_NEXT_battleObject_resolveCollisionHit = 4,
    ACTION_SLIDE_battleObject_resolveCollisionHit = 8,
    /* battle flag bit that the time-stop check tests; passed on when time is stopped */
};

/* Drop the object's collision region and switch it to the destroy state. */
static void destroy_after_hit(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurState = CUR_STATE_DESTROY;
}

/* Handle a battle object's hit: apply damage, then either run its current
 * action and present its collision data again, or destroy it (battle-over check
 * non-zero, damage result negative, or it touched something its alliance's mask
 * says ends it). */
void resolve_collision_hit(BattleObject *object, u32 caller_value) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        destroy_after_hit(object);
        return;
    }

    DamageResult damage = object_apply_damage(0, 0, object);

    /* signed "less than" against the overflow left by the damage routine's last compare */
    u32 lhs = damage.flags.a;
    u32 rhs = damage.flags.b;
    bool damage_overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
    bool damage_negative = (s32)damage.check_result < 0;
    if (damage_negative != damage_overflow) {
        destroy_after_hit(object);
        return;
    }

    u32 collision_flags = object->CollisionDataPtr->FlagsFromCollision;
    if (byte_80CC860[object->Alliance] & collision_flags) {
        destroy_after_hit(object);
        return;
    }

    /* the per-action handler is skipped while time is stopped */
    if (battle_time_stop_flag() == 0) {
        u32 action = object->CurAction;
        u32 handler = off_80CC850[action / sizeof(*off_80CC850)];
        switch (action) {
        case ACTION_SOUND_THEN_EXIT:
            play_sound_then_exit(object, handler, collision_flags);
            break;
        case ACTION_WAIT_THEN_NEXT_battleObject_resolveCollisionHit:
            wait_phase_then_next_action(object, handler, 0, damage_overflow);
            break;
        case ACTION_SLIDE_battleObject_resolveCollisionHit:
            update_sliding_projectile(collision_flags, object);
            break;
        default: /* no such action for this object */
            break;
        }
    }

    present_collision_data(object);
}

Next battleObject_resolveCollisionHit(void) {
    u32 object = R5, saved_r4 = R4;
    u32 return_address = LR;
    resolve_collision_hit(G(BattleObject, R5), R4);
    R5 = object;
    LR = return_address;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_actPlaySoundThenExit ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ACTION_START_SOUND_battle_actPlaySoundThenExit = 0xB7, /* sound effect played when the step begins */
    PHASE_WAITING = 4,                                     /* sound played, countdown running */
    ACTION_AFTER_WAIT_battle_actPlaySoundThenExit = 4      /* action the object switches to once the countdown ends */
};

/* Battle object action: play a sound, wait the start value frames, then switch to the next action.
 * The passed-through value is returned unchanged, except on the tick that plays the sound,
 * where it is the new phase. */
u32 play_sound_then_exit(BattleObject *obj, u32 incoming_value, u32 sound_param) {
    if (obj->CurPhase == 0) {
        /* first tick: play the sound and start the countdown */
        obj->CurPhase = PHASE_WAITING;
        play_sound_effect(ACTION_START_SOUND_battle_actPlaySoundThenExit, sound_param);
        obj->Timer = obj->Param2;
        return PHASE_WAITING;
    }

    if (obj->Timer-- == 0) {
        /* countdown expired: move on to the next action and reset the phase */
        obj->CurAction = ACTION_AFTER_WAIT_battle_actPlaySoundThenExit;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return incoming_value;
}

/* battle_actPlaySoundThenExit(battle object = R5, sound parameter = R2) */
Next battle_actPlaySoundThenExit(void) {
    R1 = play_sound_then_exit(G(BattleObject, R5), R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitPhaseThenNextAction ── */

/* Bit patterns used to build the compare operands below. */
#define INT32_MAX_BITS_battle_objectWaitPhaseThenNextAction 0x7FFFFFFF
#define INT32_MIN_BITS_battle_objectWaitPhaseThenNextAction 0x80000000

/* Second result of the first call (the wait's start). The value the object enters; name unconfirmed. */
#define WAIT_START_RESULT_ARG 4

/* Indexed by (carry * 2 + overflow). */
static const u32 sKeepFlagsLeft[4] = {0, INT32_MAX_BITS_battle_objectWaitPhaseThenNextAction, 0,
                                      INT32_MIN_BITS_battle_objectWaitPhaseThenNextAction};
static const u32 sKeepFlagsRight[4] = {1, 0xFFFFFFFF, 0, 1};

/* First call: start a one-tick wait with animation 1.
 * Later calls: count the timer down, and once it runs out, switch to action 8. */
u32 wait_phase_then_next_action(BattleObject *object, u32 callerArg, u32 carry, u32 overflow) {
    u32 result;
    u32 phase = object->CurPhase;

    if (phase == 0) {
        /* Index of the C/V pair to keep: carry in bit 1, overflow in bit 0. */

        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = 1;
        object->Timer = 1;

        result = WAIT_START_RESULT_ARG;
    } else {
        u32 timer = object->Timer;
        u32 remaining = timer - 1;

        object->Timer = remaining;

        result = callerArg;

        if ((s32)remaining < 0) {
            /* Wait is over: move to the next action and reset its phase. */
            object->CurAction = CUR_ACTION_DELAY_WAIT;
            object->CurPhaseAndPhaseInitialized = 0;
        }
    }
    return result;
}

Next battle_objectWaitPhaseThenNextAction(void) {
    u32 result = wait_phase_then_next_action(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSlidingProjectile_80CC8BA ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum { PROJECTILE_LAUNCH_SOUND = 0xB3 };

/* Update a projectile that slides horizontally across the field.
 * First frame: play its sound and set its speed (picked by Param1) toward the front.
 * Later frames: move it, update the panels it hits, and destroy it once it leaves the field.
 * Returns the direction-flip byte on the first frame, the panel Y while on the field,
 * and 0 once the projectile is destroyed. */
u32 update_sliding_projectile(u32 sound_param, BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        play_sound_effect(PROJECTILE_LAUNCH_SOUND, sound_param);
        FrontDirection front = front_direction_of(obj);

        obj->XVelocity = byte_80CC908[obj->Param1] * front.facing_multiplier;
        return front.direction_flip;
    }

    obj->XCoord += obj->XVelocity;
    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(obj);
    if (panel.resultX != 0) {
        return panel.resultY;
    }

    /* off the field */
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurState = CUR_STATE_DESTROY;
    return 0;
}

/* battleObject_updateSlidingProjectile_80CC8BA(r2 = sound parameter, r5 = battle object) -> r1 */
Next battleObject_updateSlidingProjectile_80CC8BA(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = update_sliding_projectile(R2, G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildType43_80CC918 ── */
/* Type-3 object spawned here. */
#define SPAWNED_OBJECT_ID_sub_80CC918 0x43
/* Bit set in the new object's header flags after it is set up. */
#define SPAWNED_OBJECT_FLAG_sub_80CC918 0x10

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn object 0x43 for `parent` at the given panel, with the given element and damage.
 * The new object takes the parent's alliance and facing direction.
 * spawnArg3 and spawnArg4 are only handed on to the spawner (as are panelY and element). */
SpawnRegs_80CC918 spawn_child_object_43(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                        BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(SPAWNED_OBJECT_ID_sub_80CC918, panelY, element, spawnArg3, spawnArg4);

    /* If nothing could be spawned, the panel and element are handed back. */
    if (spawned.object == NULL) {
        return (SpawnRegs_80CC918){panelX, panelY, element};
    }

    BattleObject *object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    u32 flags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = flags;

    return (SpawnRegs_80CC918){SPAWNED_OBJECT_FLAG_sub_80CC918, flags, allianceAndFlip};
}

Next battleObject_spawnChildType43_80CC918(void) {
    u32 parent = R5;
    SpawnRegs_80CC918 regs = spawn_child_object_43(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent; /* the spawner returns the new object in r5 */
    RETURN_TO_CALLER();
}

/* ── t3_0x62_80D07CC ── */
void init_battle_object_sub_80D07FC(BattleObject *obj);
void update_collision_gated_object(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of a type 3 object (index 0x62): run the handler for its current state
 * (two object-specific states, then generic destroy), then update its sprite. Param1
 * selects whether the sprite uses the paused or the timestop update. */
static void update_t3_0x62(BattleObject *object, u32 palette_record, u32 last_value, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_sub_80D07FC(object);
        break;
    case CUR_STATE_UPDATE:
        update_collision_gated_object(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* no handler: out of domain */
        break;
    }

    if (object->Param1 == 0) {
        step_paused_sprite(object);
    } else {
        ObjectHeader *header = (ObjectHeader *)object;
        advance_sprite_timestop(header, header, object, palette_record, last_value, carry, overflow);
    }
}

/* t3_0x62_80D07CC(r5 = object) -> r5 */
Next t3_0x62_80D07CC(void) {
    u32 entry_r4 = R4, entry_r6 = R6;
    u32 object_addr = R5;
    update_t3_0x62(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object_addr;
    R4 = entry_r4, R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelSpriteAndCollision_80D07FC ── */
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    SPRITE_LOAD_FLAGS_battleObject_initPanelSpriteAndCollision_80D07FC = 0x80,
    SPRITE_CATEGORY_battleObject_initPanelSpriteAndCollision_80D07FC = 0x10,
    SPRITE_INDEX_battleObject_initPanelSpriteAndCollision_80D07FC = 0x39,
    COLLISION_SELF_TYPE = 4,
    COLLISION_TARGET_TYPE = 5,
    COLLISION_HIT_MODIFIER_battleObject_initPanelSpriteAndCollision_80D07FC = 3,
    COLLISION_HIT_EFFECT_battleObject_initPanelSpriteAndCollision_80D07FC = 0xFF
};

/* First-state setup of a battle object: place it on its panel, load and start its sprite,
 * then give it collision data. If no collision data can be allocated, the object is freed. */
void init_battle_object_sub_80D07FC(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    set_coordinates_from_panels(obj);
    obj->Z16 = BATTLE_OBJ_Z16_SPAWN_INIT;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_initPanelSpriteAndCollision_80D07FC,
                                   SPRITE_CATEGORY_battleObject_initPanelSpriteAndCollision_80D07FC,
                                   SPRITE_INDEX_battleObject_initPanelSpriteAndCollision_80D07FC, header);
    set_sprite_shadow_flags(header);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    u32 frozen_self_flags = COLLISION_TARGET_TYPE;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, COLLISION_SELF_TYPE, COLLISION_TARGET_TYPE,
                                                COLLISION_HIT_MODIFIER_battleObject_initPanelSpriteAndCollision_80D07FC,
                                                &frozen_self_flags);
    set_collision_hit_effect(obj, COLLISION_HIT_EFFECT_battleObject_initPanelSpriteAndCollision_80D07FC);
    clear_collision_region_object_clearCollisionRegion(obj);
    present_collision_data(obj);

    obj->Param2 = 0;
    /* advance to the update state, clearing action and phase */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initPanelSpriteAndCollision_80D07FC(r5 = battle object, r8) */
Next battleObject_initPanelSpriteAndCollision_80D07FC(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 saved_lr = LR;
    init_battle_object_sub_80D07FC(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCollisionGatedAction_80D0868 ── */
void delay_phase_wait(BattleObject *object, u32 *last_value);
u32 fly_off_field_step(BattleObject *obj, u32 soundParam);
u32 update_countdown_phase_battle_countdownPhaseHandler(BattleObject *obj, BattleObject *obj_addr, u32 sound_param);

/* CurAction values: byte offsets into the action table */
enum { GATED_ACTION_COUNTDOWN = 0, GATED_ACTION_DELAY = 4, GATED_ACTION_FLY_OFF = 8 };

/* Per-frame update of an attack object: destroy it if the battle is over or it hit something, otherwise run its current
 * action. An object with Param1 0 waits during time stop. */
void update_collision_gated_object(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);
    bool finished = check_battle_over().result != 0;
    u32 hit_flags = 0;
    if (!finished) {
        hit_flags = object->CollisionDataPtr->FlagsFromCollision;
        finished = (byte_80D08C4[object->Alliance] & hit_flags) != 0;
    }
    if (finished) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurState = CUR_STATE_DESTROY;
        return;
    }
    if (object->Param1 == 0 && battle_time_stop_flag() != 0) {
        return;
    }
    u32 action = object->CurAction;
    u32 collision_flags = off_80D08B4[action / sizeof(*off_80D08B4)];
    switch (action) {
    case GATED_ACTION_COUNTDOWN:
        collision_flags = update_countdown_phase_battle_countdownPhaseHandler(object, object, hit_flags);
        break;
    case GATED_ACTION_DELAY:
        delay_phase_wait(object, &collision_flags);
        break;
    case GATED_ACTION_FLY_OFF:
        collision_flags = fly_off_field_step(object, hit_flags);
        break;
    default:
        break; /* no such action in the table */
    }
    present_collision_data(object);
}

/* battleObject_runCollisionGatedAction_80D0868(r5 = battle object) */
Next battleObject_runCollisionGatedAction_80D0868(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_collision_gated_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_countdownPhaseHandler ── */
u32 spawn_element_panel_hitbox(BattleObject *obj, BattleObject *obj_addr, CollisionRegionResult *region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* battle_countdownPhaseHandler: 080D08CC-080D0916 THUMB, bn6f asm31.s:57723. Countdown phase of a
 * battle object. The first tick sets the phase to "wait", spawns the panel hitbox, plays the warning
 * sound and loads the countdown length from a table indexed by Param1. Later calls tick the
 * timer down, spawn the hitbox again when the timer reaches the respawn mark (10 ticks into the
 * countdown), and end the phase when the timer runs out. */

enum { WARNING_SOUND = 0xB7, RESPAWN_DELAY_FRAMES = 10 };

/* First tick: start the countdown. Returns the address of the countdown length table. */
static u32 countdown_start(BattleObject *obj, BattleObject *obj_addr, u32 sound_param) {
    CollisionRegionResult region = {0};
    u32 duration;

    obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
    spawn_element_panel_hitbox(obj, obj_addr, &region);

    /* The sound parameter is the hitbox's panel row if one was spawned, else it is unchanged. */
    play_sound_effect(WARNING_SOUND, (sound_param & ~region.done_mask) | region.panel_y);

    /* Countdown length comes from a table indexed by Param1. */
    duration = byte_80D0914[obj->Param1];
    obj->Timer = duration;
    obj->Timer2 = duration;

    return A_byte_80D0914;
}

/* Later calls: tick the timer down and handle the respawn mark and expiry. Returns the respawn
 * mark, or the hitbox's panel column if a hitbox was spawned. */
static u32 countdown_tick(BattleObject *obj, BattleObject *obj_addr) {
    /* Signed 32-bit values: a zero timer counts down to -1. */
    s32 timer = obj->Timer - 1;
    s32 respawn_mark;

    obj->Timer = timer;
    respawn_mark = obj->Timer2 - RESPAWN_DELAY_FRAMES;

    if (timer == respawn_mark) {
        /* Spawn the hitbox a second time. */
        CollisionRegionResult region = {0};

        spawn_element_panel_hitbox(obj, obj_addr, &region);
        return (respawn_mark & ~region.done_mask) | region.panel_x;
    }

    if (timer <= 0) {
        /* Expired: end the phase. */
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return respawn_mark;
}

/* Phase dispatch: phase 0 starts the countdown, any other phase ticks it. */
u32 update_countdown_phase_battle_countdownPhaseHandler(BattleObject *obj, BattleObject *obj_addr, u32 sound_param) {
    if (obj->CurPhase == 0) {
        return countdown_start(obj, obj_addr, sound_param);
    }
    return countdown_tick(obj, obj_addr);
}

/* battle_countdownPhaseHandler(r5 = battle object, r2 = sound parameter) -> r1 */
Next battle_countdownPhaseHandler(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = update_countdown_phase_battle_countdownPhaseHandler(G(BattleObject, R5), G(BattleObject, R5), R2);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_delayPhaseWait ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 check_b_button_confirm(BattleObject *obj, u32 previous_result, u32 sound_param);

enum { DELAY_WAIT_ANIMATION = 1, DELAY_WAIT_REGION = 1 };

/* Battle object action: wait out a short delay (its length is chosen by Param1), then move on to the next action. A
 * held B button can confirm the object meanwhile. LAST_VALUE gets what the last call leaves. */
void delay_phase_wait(BattleObject *object, u32 *last_value) {
    *last_value = check_b_button_confirm(object, *last_value, 0);
    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = DELAY_WAIT_ANIMATION;
        set_collision_region_object_setCollisionRegion(object, DELAY_WAIT_REGION);
        object->Timer = byte_80D0950[object->Param1];
        *last_value = A_byte_80D0950;
        return;
    }
    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left < 0) {
        object->CurAction = CUR_ACTION_DELAY_WAIT;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_delayPhaseWait(r5 = battle object) -> r1 */
Next battle_delayPhaseWait(void) {
    delay_phase_wait(G(BattleObject, R5), &R1);
    RETURN_TO_CALLER();
}

/* ── object_flyOffFieldStep ── */
enum {
    SOUND_FLY_OFF_FIELD = 0xB3,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_flyOffFieldStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

FlyOffResult init_fly_off_velocities(BattleObject *obj);

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_object_flyOffFieldStep(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_object_flyOffFieldStep(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* One frame of an object flying off the field.
 * First frame: play the sound and set up the velocities.
 * Later frames: move the object, and destroy it once it has left the panels.
 * Returns the secondary value left by the last step: the horizontal speed on the
 * first frame, the panel check's second result while on the field, 0 once destroyed. */
u32 fly_off_field_step(BattleObject *obj, u32 soundParam) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        call_PlaySoundEffect_object_flyOffFieldStep(SOUND_FLY_OFF_FIELD, soundParam);

        FlyOffResult velocities = init_fly_off_velocities(obj);
        return velocities.speed;
    }

    obj->YCoord += obj->YVelocity;
    obj->XCoord += obj->XVelocity;

    call_object_setPanelsFromCoordinates_object_flyOffFieldStep(obj);
    call_object_updateCollisionPanels_object_flyOffFieldStep(obj);

    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(obj);
    if (panel.resultX != 0) {
        return panel.resultY;
    }

    /* off the field: drop its collision and destroy it */
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurState = CUR_STATE_DESTROY;
    return 0;
}

/* object_flyOffFieldStep(r5 = battle object, r2 = passed on to PlaySoundEffect) -> r1 */
Next object_flyOffFieldStep(void) {
    u32 savedR4 = R4; /* the callees may change r4; the original saves it */
    R1 = fly_off_field_step(G(BattleObject, R5), R2);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3Object62_80D0996 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_TYPE3_INDEX_battleObject_spawnType3Object62_80D0996 = 0x62, /* type-3 object spawned here */
    LINKED_OBJECT_HEADER_FLAG_battleObject_spawnType3Object62_80D0996 = 0x10  /* header flag set on the new object */
};

/* Spawn type-3 object 0x62 on a panel, linked to its owner and facing the same way.
 * The spawner gets the panel Y, element and two further arguments of the caller;
 * the panel and element written to the new object are panelX, panelY and element.
 *
 * The result is filled in declaration order: new object (or 0), three leftover
 * values, owner, value the flags come from. On a failed spawn the leftovers are
 * panel X, panel Y and element. */
struct sub_80D0996_result spawn_linked_object_62(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                                 BattleObject *owner, u32 damage) {
    BattleObject *object = spawn_type3(LINKED_OBJECT_TYPE3_INDEX_battleObject_spawnType3Object62_80D0996, panelY,
                                       element, spawnArg3, spawnArg4)
                               .object;

    if (object == NULL) {
        return (struct sub_80D0996_result){0, panelX, panelY, element, (uintptr_t)owner, 0};
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = owner;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    /* Copy the owner's side and facing direction. */
    u16 allianceAndFlip = owner->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    u8 headerFlags = object->Flags | LINKED_OBJECT_HEADER_FLAG_battleObject_spawnType3Object62_80D0996;
    object->Flags = headerFlags;

    return (struct sub_80D0996_result){
        (uintptr_t)object, LINKED_OBJECT_HEADER_FLAG_battleObject_spawnType3Object62_80D0996,
        headerFlags,       allianceAndFlip,
        (uintptr_t)owner,  headerFlags};
}

Next battleObject_spawnType3Object62_80D0996(void) {
    struct sub_80D0996_result result = spawn_linked_object_62(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R3 = result.r3;
    R5 = result.owner;
    RETURN_TO_CALLER();
}

/* ── object_flyOffFieldInitVelocities ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);

enum {
    FLY_OFF_ROW_TRIES = 5, /* row offsets to the target are tried in the order byte_80D0A48 lists them */
    PANEL_WIDTH_FIXED_object_flyOffFieldInitVelocities = 0x28 << 16, /* 16.16 fixed point */
    PANEL_HEIGHT_FIXED_object_flyOffFieldInitVelocities = 0x18 << 16 /* 16.16 fixed point */
};

/* Horizontal fly-off speed for this object's Param1 */
static u32 fly_off_speed(BattleObject *obj) {
    return byte_80D0A54[obj->Param1];
}

/* If Param2 is set, look ahead for a panel to fly to (own row first, then the
 * neighbouring rows) and pick the Y velocity that drifts to that row in the time
 * the object takes to cover the horizontal distance. Then launch it forward. */
FlyOffResult init_fly_off_velocities(BattleObject *obj) {
    FlyOffResult result;

    if (obj->Param2 == 0) {
        obj->YVelocity = 0;
    } else {
        s32 rowOffset = 0;
        u32 targetX = 0;
        u32 i;

        for (i = 0; i < FLY_OFF_ROW_TRIES; i++) {
            u32 step = front_direction_of(obj).facing_multiplier;
            u32 startX = obj->PanelX + step;
            u32 panelY = obj->PanelY;
            u32 filter;

            rowOffset = byte_80D0A48[i];
            filter = off_80D0A3C[obj->Alliance];
            targetX = find_first_panel_in_direction(startX, panelY + rowOffset, filter, 0, step).panelX;
            if (targetX != 0) {
                break;
            }
        }

        if (targetX == 0) {
            obj->YVelocity = 0;
        } else {
            s32 columns = targetX - obj->PanelX;
            u32 frames;

            if (columns < 0) {
                columns = -columns;
            }
            frames =
                bios_divide(columns * PANEL_WIDTH_FIXED_object_flyOffFieldInitVelocities, fly_off_speed(obj)).quotient;
            obj->YVelocity =
                bios_divide(PANEL_HEIGHT_FIXED_object_flyOffFieldInitVelocities * rowOffset, frames).quotient;
        }
    }

    {
        FrontDirection front = front_direction_of(obj);

        result.speed = fly_off_speed(obj);
        result.xVelocity = front.facing_multiplier * result.speed;
        /* signed overflow of the direction lookup's final negation (0 - value) */
        result.v = ((front.pre_negation & (0 - front.pre_negation)) >> 31) != 0;
        obj->XVelocity = result.xVelocity;
    }
    return result;
}

/* object_flyOffFieldInitVelocities(r5 = battle object) -> r0 = X velocity, flags */
Next object_flyOffFieldInitVelocities(void) {
    u32 savedR4 = R4; /* the original keeps r4 across the panel search */
    FlyOffResult result = init_fly_off_velocities(G(BattleObject, R5));
    R1 = result.speed;
    R2 = A_byte_80D0A54;
    /* C is clear (from the table index shift); V stays as the direction lookup left it */
    SET_FLAGS_ADD((u32)result.v << 30, (u32)result.v << 30);
    SET_FLAGS_NZ(R0 = result.xVelocity);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── object_spawnElementPanelHitbox ── */
/* Parameter word passed to object_spawnCollisionRegion for the element panel hitbox.
 * Packed value; its fields have no names yet. */
#define ELEMENT_PANEL_HITBOX_PARAMS 0x405FF01

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 spawned_object, result1, result2, result3, result5;
    bool z, n, c, v;
} call_object_spawnCollisionRegion_result_object_spawnElementPanelHitbox;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_object_spawnElementPanelHitbox
call_object_spawnCollisionRegion_object_spawnElementPanelHitbox(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                BattleObject *r5, u32 r6, u32 r7,
                                                                CollisionRegionResult *region) {
    *region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_object_spawnElementPanelHitbox){
        (u32)(uintptr_t)region->object,
        region->panel_x,
        region->panel_y,
        region->element,
        (u32)(uintptr_t)region->template_object,
        true,
        false,
        region->flag_b != 0,
        false};
}

/* Spawn the panel hitbox that carries this object's element, on the panel it stands on.
 * Only objects with Param1 == 0 spawn one.
 * Returns the spawned hitbox object, or Param1 when nothing is spawned. */
u32 spawn_element_panel_hitbox(BattleObject *obj, BattleObject *obj_addr, CollisionRegionResult *region) {
    u32 param1 = obj->Param1;
    if (param1 != 0) {
        return param1;
    }

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    return call_object_spawnCollisionRegion_object_spawnElementPanelHitbox(
               panel_x, panel_y, element, 0, ELEMENT_PANEL_HITBOX_PARAMS, obj_addr, damage, 1, region)
        .spawned_object;
}

/* object_spawnElementPanelHitbox(r5 = battle object) */
Next object_spawnElementPanelHitbox(void) {
    /* Nothing spawned: the flags of comparing a nonzero Param1 with 0. A spawn overwrites them. */
    CollisionRegionResult region = {.flag_a = 0xFFFFFFFF, .flag_b = 2};
    u32 r4 = R4, r6 = R6, r7 = R7;
    R0 = spawn_element_panel_hitbox(G(BattleObject, R5), G(BattleObject, R5), &region),
    R3 = (R3 & ~region.done_mask) | region.element, R1 = (R1 & ~region.done_mask) | region.panel_x,
    R2 = (R2 & ~region.done_mask) | region.panel_y;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    SET_FLAGS_ADD(region.flag_a, region.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_slashWaveConfirmOnBPress_80D0A80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80D0A80(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* B button bit in the joypad state */
enum { HELD_B_BUTTON = 0x0002 };

/* The sound call leaves the previous result untouched, so it is returned as it was passed in. */
static u32 play_confirm_sound(u32 previous_result, u32 sound_param) {
    call_PlaySoundEffect_sub_80D0A80(SOUND_OK_8B, sound_param);
    return previous_result;
}

/* While the object is armed (Param1) and not yet confirmed (Param2), holding B on the
 * owner's joypad confirms it and plays the OK sound.
 * Returns the new result: unchanged on an early exit, else the B mask. */
u32 check_b_button_confirm(BattleObject *obj, u32 previous_result, u32 sound_param) {
    if (obj->Param1 == 0) {
        return previous_result;
    }
    if (obj->Param2 != 0) {
        return previous_result;
    }

    BattleObject *owner = obj->RelatedObject1Ptr;
    AIData *ai_data = owner->AIDataPtr;
    if ((ai_data->JoypadHeld & HELD_B_BUTTON) == 0) {
        return HELD_B_BUTTON;
    }

    obj->Param2 = 1;
    return play_confirm_sound(HELD_B_BUTTON, sound_param);
}

/* battle_slashWaveConfirmOnBPress_80D0A80: the battle object is passed in the object register */
Next battle_slashWaveConfirmOnBPress_80D0A80(void) {
    R1 = check_b_button_confirm(G(BattleObject, R5), R1, R2);
    RETURN_TO_CALLER();
}
