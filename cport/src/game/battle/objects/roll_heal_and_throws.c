/*
 * battle/objects/roll_heal_and_throws.c
 * The healing object of the Roll chip, and a thrown object that changes the panels where it lands.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x4e_80CE118 ── */
/* Battle-object state dispatcher (t3 = task 0x4e).
 *
 * The object's current-state byte selects one of three handlers: spawn the
 * object, run its current action, or release its slot. */

void battleObject_spawnEntry(BattleObject *object);
void run_action_then_update_sprite(BattleObject *object, u32 context);
void release_object_slot(BattleObject *obj);

/* Run the handler for the object's current state. */
static void dispatch_object_state_t3_0x4e_80CE118(BattleObject *obj, u32 actionContext) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        battleObject_spawnEntry(obj);
        break;
    case CUR_STATE_UPDATE:
        run_action_then_update_sprite(obj, actionContext);
        break;
    case CUR_STATE_DESTROY:
        release_object_slot(obj);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* t3_0x4e_80CE118: dispatch one battle object's state handler. */
Next t3_0x4e_80CE118(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_object_state_t3_0x4e_80CE118(G(BattleObject, R5), R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnEntry_80CE138 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void run_action_then_update_sprite(BattleObject *object, u32 context);
enum {
    DESCENDING_SPRITE_FLAGS = 0x80,
    DESCENDING_SPRITE_CATEGORY = 0xC,
    DESCENDING_SPRITE_INDEX = 0x50,
    DESCENDING_ANIMATION = 4,
    DESCENDING_START_HEIGHT = 0xA0 << 16
};

/* Set up a battle object that comes down onto its panel: load its sprite, place it high above the panel and run its
 * first action. */
void battleObject_spawnEntry(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    object->Flags |= OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(DESCENDING_SPRITE_FLAGS, DESCENDING_SPRITE_CATEGORY, DESCENDING_SPRITE_INDEX,
                                   header);
    object->CurAnimAndCurAnimCopy = DESCENDING_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, DESCENDING_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_no_shadow(header);
    set_coordinates_from_panels(object);
    object->ZCoord = DESCENDING_START_HEIGHT;
    object->Timer = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    run_action_then_update_sprite(object, 0);
}

/* battleObject_spawnEntry_80CE138(r5 = battle object) */
Next battleObject_spawnEntry_80CE138(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battleObject_spawnEntry(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runAction_80CE178 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
/* the handlers of off_80CE190 (typed functions, called directly) */
void descend_with_effects(BattleObject *object);
u32 update_heal_object(BattleObject *self, u32 sound_param);
/* battleObject_runAction_80CE178 - per-frame action step for one battle object.
 *
 * Dispatches the handler selected by the object's current action
 * (CurAction indexes the two-entry table off_80CE190) with the object
 * and the caller's context passed straight through, then refreshes the
 * object's sprite animation. The registers the handler and
 * object_updateSprite leave behind are the results, so nothing is
 * returned explicitly. */

/* Selectors of off_80CE190 (a byte offset; the ROM words, in order: 0x080ce199, 0x080ce1d7). */
enum {
    RUN_BATTLE_OBJECT_DESCEND_AND_SPARK_STEP_80CE198 = 0,
    RUN_BATTLE_OBJECT_HEAL_TARGET_THEN_DESTROY_80CE1D6 = 4,
};

void run_action_then_update_sprite(BattleObject *object, u32 context) {
    u32 action = object->CurAction;

    switch (action) {
    case RUN_BATTLE_OBJECT_DESCEND_AND_SPARK_STEP_80CE198:
        descend_with_effects(object);
        break;
    case RUN_BATTLE_OBJECT_HEAL_TARGET_THEN_DESTROY_80CE1D6:
        update_heal_object(object, context);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x8c28b500) */
        break;
    }

    update_object_sprite_object_updateSprite(object);
}

Next battleObject_runAction_80CE178(void) {
    run_action_then_update_sprite(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_descendAndSparkStep_80CE198 ── */
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

#define SPARK_INTERVAL 10   /* frames between spawned effects */
#define SPARK_VARIANCE 0x10 /* random position spread of each effect */
#define SPARK_EFFECT   0x26 /* effect object type */
#define DESCENT_SPEED  3    /* height lost per frame */

/* Descend a battle object, spawning an effect near it every few frames.
 * Once it can't descend any further, hide it and move to action 4. */
void descend_with_effects(BattleObject *object) {
    u32 timer = object->Timer + 1;
    object->Timer = timer;

    if ((u32)bios_divide(timer, SPARK_INTERVAL).remainder == 0) {
        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z = object->ZCoord;

        /* Only X and Z are randomised; Y is used as is. */
        VarianceResult varied = add_random_variance_to_two_coords(x, z, SPARK_VARIANCE, y, 0, 0, 0);
        spawn_effect_object_0(varied.x, y, varied.y, SPARK_EFFECT);
    }

    s32 height = object->Z16 - DESCENT_SPEED;
    if (height >= 0) {
        object->Z16 = height;
    } else {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
        object->CurAction = CUR_ACTION_WAIT_ANIM;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObject_descendAndSparkStep_80CE198(r5 = battle object) */
Next battleObject_descendAndSparkStep_80CE198(void) {
    u32 object = R5;
    descend_with_effects(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_healTargetThenDestroy_80CE1D6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void object_add_hp(BattleObject *object, s32 amount);
/* generated wrapper: object_addHP calls its typed function object_add_hp directly (C values, no guest registers) */
static inline void call_object_addHP(u32 r0, BattleObject *object) {
    object_add_hp(object, (s32)r0);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80CE1D6(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: spawn_t1_0x0_EffectObject calls its typed function spawn_effect_object_0 directly (C values, no guest registers) */
static inline void call_spawn_t1_0x0_EffectObject_sub_80CE1D6(u32 x, u32 y, u32 z, u32 params) {
    spawn_effect_object_0(x, y, z, params);
}

enum {
    HEAL_EFFECT_ID = 6, /* effect spawned on the healed object */
    HEAL_LINGER_FRAMES = 0x3c,
    HEAL_PHASE_WAIT = 4,
};

/* Heal the related object, then wait a while and destroy this object.
 * A Damage value of 0 heals by the target's max HP.
 * sound_param is handed on to PlaySoundEffect.
 * Returns this object. */
u32 update_heal_object(BattleObject *self, u32 sound_param) {
    if (self->CurPhase == 0) {
        BattleObject *target = self->RelatedObject1Ptr;
        u32 amount = self->Damage;
        if (amount == 0) {
            amount = target->MaxHP;
        }
        call_object_addHP(amount, target);

        call_PlaySoundEffect_sub_80CE1D6(SOUND_UNK_8A, sound_param);

        /* spawn the effect at the target's position */
        BattleObject *healed = self->RelatedObject1Ptr;
        u32 x = healed->XCoord;
        u32 y = healed->YCoord;
        u32 z = healed->ZCoord;
        call_spawn_t1_0x0_EffectObject_sub_80CE1D6(x, y, z, HEAL_EFFECT_ID);

        self->Timer = HEAL_LINGER_FRAMES;
        self->CurPhase = HEAL_PHASE_WAIT;
    } else {
        u32 timer = self->Timer - 1;
        self->Timer = timer;
        if (timer == 0) {
            self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        }
    }
    return (uintptr_t)self;
}

/* battleObject_healTargetThenDestroy_80CE1D6(r5 = this object, r2 = passed on to PlaySoundEffect) -> r5 unchanged */
Next battleObject_healTargetThenDestroy_80CE1D6(void) {
    R5 = update_heal_object(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_releaseSlotAndReturn_80CE21C ── */
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Release the battle object's slot; the object pointer itself stays valid for the caller. */
void release_object_slot(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* object_releaseSlotAndReturn_80CE21C(r5 = object) -> r5 = object (unchanged) */
Next object_releaseSlotAndReturn_80CE21C(void) {
    release_object_slot(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelChildObject_80CE224 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_CHILD_OBJECT_INDEX_battle_spawnPanelChildObject_80CE224 = 0x4E, /* type-3 object spawned by this function */
};

/* Spawn a type-3 child battle object on the given panel, owned by `parent`:
 * it takes the parent's alliance and carries the given damage word.
 * The other spawner arguments are handed on unchanged. */
void spawn_child_object_4e(u32 panel_x, u32 panel_y, u32 spawn_y, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                           u32 damage) {
    BattleObject *spawned = spawn_type3(PANEL_CHILD_OBJECT_INDEX_battle_spawnPanelChildObject_80CE224, panel_y, spawn_y,
                                        spawn_z, spawn_params)
                                .object;
    if (spawned == 0) { /* no object was spawned */
        return;
    }

    BattleObject *child = spawned;
    child->PanelX = panel_x;
    child->PanelY = panel_y;
    child->DamageAndStaminaDamageCounterDisabler = damage;
    child->Alliance = parent->Alliance;
    child->RelatedObject1Ptr = parent;
    child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

/* battle_spawnPanelChildObject_80CE224(r0 = panel X, r1 = panel Y, r2-r4 = spawner arguments,
 *             r5 = parent object, r6 = damage word) */
Next battle_spawnPanelChildObject_80CE224(void) {
    u32 parent = R5;
    spawn_child_object_4e(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent; /* the spawner leaves the new object in r5; the caller keeps its own */
    RETURN_TO_CALLER();
}

/* ── t3_0x4f_80CE24C ── */
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void spawn_object_from_param(BattleObject *object);
void update_hit_reaction(BattleObject *object);

/* Per-frame update of battle object type 3, index 0x4F: run the handler for its
 * current state (spawn, hit reaction or destroy), then advance its sprite.
 * The other values are handed on unchanged to the state handlers. */
static void update_object_0x4f(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        /* spawning runs straight on into the hit reaction update */
        spawn_object_from_param(object);
        break;
    case CUR_STATE_UPDATE:
        update_hit_reaction(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        break; /* no handler: outside the table */
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x4f_80CE24C(r5 = battle object) */
Next t3_0x4f_80CE24C(void) {
    u32 object = R5;
    update_object_0x4f(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectFromParam ── */
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
void set_hit_effect_from_element(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void update_hit_reaction(BattleObject *object);

enum {
    SPAWN_PACKED_ANIM_battle_spawnObjectFromParam = 0x1090C02,      /* sprite/animation description of this object */
    SPAWN_PACKED_COLLISION_battle_spawnObjectFromParam = 0x4050100, /* collision description of this object */
};

/* Set up a freshly spawned battle object whose element is chosen by Param1 and
 * whose palette is Param2, then run its first update. The object is freed if its
 * sprite/collision setup fails. kept_value and handler_value are only handed on
 * to the update. */
static void spawn_and_update_object(BattleObject *object) {
    object->Element = dword_80CE2B0[object->Param1];

    if (battle_object_init_body(SPAWN_PACKED_ANIM_battle_spawnObjectFromParam,
                                SPAWN_PACKED_COLLISION_battle_spawnObjectFromParam, object) == 0) {
        release_battle_object_memory(object);
        return;
    }

    set_hit_effect_from_element(object);
    present_collision_data(object);

    set_sprite_palette(object->Param2, (ObjectHeader *)object);

    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Switch to the update state, clearing action, phase and phase-initialized. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* The update works on this object's own collision data. */
    update_hit_reaction(object);
}

/* Entry for other files, which have no value to keep across the update. */
void spawn_object_from_param(BattleObject *object) {
    spawn_and_update_object(object);
}

Next battle_spawnObjectFromParam(void) {
    u32 kept_value = R4;
    spawn_and_update_object(G(BattleObject, R5));
    R4 = kept_value;
    RETURN_TO_CALLER();
}

/* ── object_updateHitReaction ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 update_thrown_object(BattleObject *obj);
u32 destroy_object_with_panel_effect_battle_objDestroyWithPanelEffect(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

enum { THROWN_ITEM_END_EFFECT = 0x14 }; /* effect parameter */

/* CurAction values (byte offsets into the handler table) */
enum { THROWN_ITEM_FLY = 0, THROWN_ITEM_BURST = 4 };

/* Per-frame update of a thrown object that changes the panels where it lands: take its collision off the
 * panels, run its current action (not during time stop) and put the collision back. At the end of the battle
 * it goes with an effect. */
void update_hit_reaction(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord, THROWN_ITEM_END_EFFECT);
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    if (battle_time_stop_flag() == 0) {
        switch (object->CurAction) {
        case THROWN_ITEM_FLY:
            update_thrown_object(object);
            break;
        case THROWN_ITEM_BURST:
            destroy_object_with_panel_effect_battle_objDestroyWithPanelEffect(object);
            break;
        default: /* past the handler table */
            break;
        }
    }
    present_collision_data(object);
}

/* object_updateHitReaction(r5 = battle object) */
Next object_updateHitReaction(void) {
    u32 saved_r4 = R4;
    update_hit_reaction(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickThrowFlightAndLand_80CE308 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80CE308(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelXY_convertBattleObjectXYToPanelXY_800E24C convert_battle_object_to_panel_xy(const BattleObject *obj);

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_80CE308(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

typedef struct {
    u32 is_solid;
} call_object_isCurrentPanelSolid_result_sub_80CE308;
u32 check_current_panel_solid(BattleObject *obj);
/* generated wrapper: object_isCurrentPanelSolid calls its typed function check_current_panel_solid directly (C values, no guest registers) */
static inline call_object_isCurrentPanelSolid_result_sub_80CE308 call_object_isCurrentPanelSolid_sub_80CE308(
    BattleObject *r5) {
    u32 result = check_current_panel_solid(r5);
    return (call_object_isCurrentPanelSolid_result_sub_80CE308){result};
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_sub_80CE308(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_80CE308(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

enum {
    THROW_FLIGHT_FRAMES = 0x28,
    THROW_ACTION_LANDED = 4,
    LANDING_CLEARED_FLAG = 2, /* object header flag cleared on landing */
    LANDED_COLLISION_REGION = 1,
    HOLE_EFFECT_PARAMS = 1
};

/* Move a thrown object along its arc. When the flight time runs out, either leave it
 * on the panel it landed on, or destroy it (with an effect if the panel is a hole).
 * Returns the Y position while in flight, what setting the collision region gives
 * after a solid landing, and the cleared flag bit when the object is destroyed. */
u32 update_thrown_object(BattleObject *obj) {
    /* First frame: set up the arc, mirroring the X speed to face forward. */
    if (obj->PhaseInitialized == 0) {
        u32 direction = call_object_getFrontDirection_sub_80CE308(obj);
        u32 x_speed = byte_80CE3AC.unk_00;
        u32 z_accel = byte_80CE3AC.unk_04;
        u32 z_speed = byte_80CE3AC.unk_08;

        obj->XVelocity = x_speed * direction;
        obj->YVelocity = z_accel;
        obj->ZVelocity = z_speed;
        obj->Timer = THROW_FLIGHT_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Apply gravity to the Z velocity, then move in X and Z. */
    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord;
    u32 x_velocity = obj->XVelocity;
    u32 z_accel = obj->YVelocity;
    u32 z_velocity = obj->ZVelocity;

    z_velocity += z_accel;
    obj->XCoord = x + x_velocity;
    obj->YCoord = y;
    obj->ZCoord = z + z_velocity;
    obj->ZVelocity = z_velocity;

    if (--obj->Timer != 0) {
        return y;
    }

    /* Landed: record which panel the object is on. */
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;

    PanelXY_convertBattleObjectXYToPanelXY_800E24C panel = convert_battle_object_to_panel_xy(obj);
    obj->PanelX = panel.panel_x;
    obj->PanelY = panel.panel_y;
    CollisionData *collision = obj->CollisionDataPtr;
    collision->PanelX = panel.panel_x;
    collision->PanelY = panel.panel_y;

    if (call_object_isValidPanel_sub_80CE308(panel.panel_x, panel.panel_y) != 0) {
        if (call_object_isCurrentPanelSolid_sub_80CE308(obj).is_solid != 0) {
            /* Solid ground: turn on collision and move to the landed action. */
            u32 region_result = call_object_setCollisionRegion_sub_80CE308(LANDED_COLLISION_REGION, obj);
            obj->CurAction = THROW_ACTION_LANDED;
            obj->CurPhaseAndPhaseInitialized = 0;
            return region_result;
        }

        /* Hole: spawn an effect where the object fell. */
        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, HOLE_EFFECT_PARAMS);
    }

    call_object_clearCollisionRegion_sub_80CE308(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    return LANDING_CLEARED_FLAG;
}

/* battleObject_tickThrowFlightAndLand_80CE308(r5 = object) -> r1; r4 and r5 are preserved */
Next battleObject_tickThrowFlightAndLand_80CE308(void) {
    u32 saved_r4 = R4;
    u32 object = R5; /* the effect spawn can leave the new object here */
    R1 = update_thrown_object(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objDestroyWithPanelEffect ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void spawn_panel_pattern_effect(u32 originX, u32 originY, u32 effect, u32 pattern, u32 alliance, u32 height);
void set_panel_type_shape(u32 originX, u32 originY, u32 panelType, u32 shape);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    PANEL_SHAPE_COLLIDED = 1,      /* panel shape used when the object hit something */
    PANEL_SHAPE_NO_COLLISION = 0xF /* panel shape used when it hit nothing */
};

/* Destroy the object: drop its collision region, spawn the variant's effect over the
 * panels around it, change their panel type, play the variant's sound and enter the
 * destroy state. Returns the address of the sound table, which the original leaves behind. */
u32 destroy_object_with_panel_effect_battle_objDestroyWithPanelEffect(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);

    CollisionData *collision = object->CollisionDataPtr;
    u32 collisionFlags = collision->FlagsFromCollision;
    u32 shape = collisionFlags ? PANEL_SHAPE_COLLIDED : PANEL_SHAPE_NO_COLLISION;

    /* Spawn the destruction effect over the affected panels. */
    u8 variant = object->Param1;
    u8 effect = byte_80CE421[variant];
    u8 x = object->PanelX;
    u8 y = object->PanelY;
    u16 allianceAndFlip = object->AllianceAndDirectionFlip;
    spawn_panel_pattern_effect(x, y, effect, shape, allianceAndFlip, 0);

    /* Change the panel type across the same shape. */
    x = object->PanelX;
    y = object->PanelY;
    variant = object->Param1;
    u8 panelType = byte_80CE41E[variant];
    set_panel_type_shape(x, y, panelType, shape);

    variant = object->Param1;
    const u16 *soundTable = byte_80CE418;
    u16 sound = soundTable[variant];
    play_sound_effect(sound, panelType);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return A_byte_80CE418;
}

Next battle_objDestroyWithPanelEffect(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    /* The panel-type change expects the origin row here, as its own entry point sets it. */
    R7 = G(BattleObject, R5)->PanelY;
    R1 = destroy_object_with_panel_effect_battle_objDestroyWithPanelEffect(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_setPanelTypeShape ── */
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);

/* Marks the end of a panel offset list (in the dx position). */
#define PANEL_OFFSET_LIST_END 0x7F

/* One entry of a panel shape list, layout as this function uses it: a panel relative to the origin panel. */
typedef struct {
    s8 dx;
    s8 dy;
} PanelOffset_battle_setPanelTypeShape;

/* Set every panel of a shape to panelType. A shape is a list of signed (dx, dy)
 * pairs relative to the origin panel, picked by index from
 * PanelOffsetListsPointerTable. */
void set_panel_type_shape(u32 originX, u32 originY, u32 panelType, u32 shape) {
    const PanelOffset_battle_setPanelTypeShape *offset =
        (const PanelOffset_battle_setPanelTypeShape *)PanelOffsetListsPointerTable[shape];

    for (;;) {
        s32 dx = offset->dx;
        s32 dy = offset->dy;

        if (dx == PANEL_OFFSET_LIST_END) {
            break;
        }

        set_panel_type_object_setPanelType(originX + dx, originY + dy, panelType);
        offset++;
    }
}

/* battle_setPanelTypeShape(r0 = panel x, r1 = panel y, r2 = panel type, r3 = shape index)
 * r2 is left as the last object_setPanelType left it (unchanged for an empty list);
 * r4 to r7 keep the caller's values. */
Next battle_setPanelTypeShape(void) {
    u32 callerR4 = R4, callerR5 = R5, callerR6 = R6, callerR7 = R7;
    R7 = R1; /* the original holds the origin row in r7 across the calls */
    set_panel_type_shape(R0, R1, R2, R3);
    R4 = callerR4;
    R5 = callerR5;
    R6 = callerR6;
    R7 = callerR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedChild_80CE44E ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { CHILD_OBJECT_ID = 0x4F };

/* Spawn a type-3 object (id 0x4F) on behalf of `parent`. The child takes the parent's
 * alliance and facing, receives the damage word, and links back to the parent.
 * Nothing is written if the spawn fails. Returns what the spawn produced. */
SpawnedBattleObject spawn_child_object_sub_80CE44E(u32 x, u32 y, u32 z, u32 params, u32 damage, BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type3(CHILD_OBJECT_ID, x, y, z, params);

    if (spawned.object != NULL) {
        BattleObject *child = spawned.object;

        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->RelatedObject1Ptr = parent;
    }
    return spawned;
}

/* battleObject_spawnLinkedChild_80CE44E(r1-r4 = spawn arguments, r5 = parent object, r6 = damage word)
 * -> r3 as left by object_spawnType3, r5 = parent object */
Next battleObject_spawnLinkedChild_80CE44E(void) {
    u32 parent = R5;
    SpawnedBattleObject spawned = spawn_child_object_sub_80CE44E(R1, R2, R3, R4, R6, G(BattleObject, parent));
    R3 = spawned.z_or_pool_end;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── object_spawnPanelPatternEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_object_getAllianceDirection(u32 alliance) {
    u32 result = alliance_direction_offset(alliance);
    return 0u - result;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_object_spawnPanelPatternEffect(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

typedef struct {
    PanelData *panel;
} call_object_getPanelDataOffset_result_object_spawnPanelPatternEffect;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_object_spawnPanelPatternEffect
call_object_getPanelDataOffset_object_spawnPanelPatternEffect(u32 r0, u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_object_spawnPanelPatternEffect){result.panelData};
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_object_spawnPanelPatternEffect;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_object_spawnPanelPatternEffect
call_object_getCoordinatesForPanels_object_spawnPanelPatternEffect(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_object_spawnPanelPatternEffect){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_spawnPanelPatternEffect(u32 object, u32 aux, u32 wanted_set,
                                                                                  u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

#define PATTERN_BY_PANEL_FLAGS                         0x80 /* select panels by their flags instead of by an offset list */
#define PATTERN_ID_MASK                                0x7F
#define OFFSET_LIST_END_object_spawnPanelPatternEffect 0x7F
#define FIELD_COLUMNS_object_spawnPanelPatternEffect   6
#define FIELD_ROWS_object_spawnPanelPatternEffect      3

enum { LIST_ENTRIES_PER_PANEL = 2 }; /* each panel of a list is a dx, dy pair */

/* Spawn the effect on each panel of an offset list, relative to the origin panel.
 * The list holds signed (dx, dy) pairs; dx is mirrored to face the alliance's direction. */
static void spawn_on_offset_list(u32 originX, u32 originY, u32 effect, u32 listId, u32 direction, u32 height) {
    s8 *offsets = PanelOffsetListsPointerTable[listId];

    for (u32 i = 0;; i += LIST_ENTRIES_PER_PANEL) {
        s32 dx = offsets[i];
        if (dx == OFFSET_LIST_END_object_spawnPanelPatternEffect) {
            break;
        }

        u32 panelX = originX + dx * direction;
        u32 panelY = originY + offsets[i + 1];

        if (call_object_isValidPanel_object_spawnPanelPatternEffect(panelX, panelY) == 0) {
            continue;
        }

        PanelData *panelData = call_object_getPanelDataOffset_object_spawnPanelPatternEffect(panelX, panelY).panel;
        if (panelData->Type == 0) {
            continue;
        }

        call_object_getCoordinatesForPanels_result_object_spawnPanelPatternEffect pos =
            call_object_getCoordinatesForPanels_object_spawnPanelPatternEffect(panelX, panelY);
        spawn_effect_object_0(pos.x, pos.y, height, effect);
    }
}

/* Spawn the effect at ground level on every field panel whose flags match the filter. */
static void spawn_on_matching_panels(u32 effect, u32 filterId) {
    const Rec_byte_8019C34 *filter = &byte_8019C34[filterId];
    u32 requiredFlags = filter->unk_00;
    u32 forbiddenFlags = filter->unk_04;

    for (u32 row = FIELD_ROWS_object_spawnPanelPatternEffect; row != 0; row--) {
        for (u32 column = FIELD_COLUMNS_object_spawnPanelPatternEffect; column != 0; column--) {
            if (call_object_checkPanelParameters_object_spawnPanelPatternEffect(column, row, requiredFlags,
                                                                                forbiddenFlags) == 0) {
                continue;
            }

            call_object_getCoordinatesForPanels_result_object_spawnPanelPatternEffect pos =
                call_object_getCoordinatesForPanels_object_spawnPanelPatternEffect(column, row);
            spawn_effect_object_0(pos.x, pos.y, 0, effect);
        }
    }
}

/* Spawn an effect object on a pattern of panels.
 * pattern: bit 7 clear = offset list number (0 = nothing), bit 7 set = panel flag filter number.
 * height is only used by the offset list patterns. */
void spawn_panel_pattern_effect(u32 originX, u32 originY, u32 effect, u32 pattern, u32 alliance, u32 height) {
    u32 direction = call_object_getAllianceDirection(alliance);
    u32 patternId = pattern & PATTERN_ID_MASK;

    if (pattern & PATTERN_BY_PANEL_FLAGS) {
        spawn_on_matching_panels(effect, patternId);
    } else if (patternId != 0) {
        spawn_on_offset_list(originX, originY, effect, patternId, direction, height);
    }
}

/* object_spawnPanelPatternEffect(r0 = panel X, r1 = panel Y, r2 = effect, r3 = pattern,
 *                                r4 = alliance, r7 = height) */
Next object_spawnPanelPatternEffect(void) {
    u32 alliance = R4;
    u32 object = R5;
    spawn_panel_pattern_effect(R0, R1, R2, R3, alliance, R7);
    R4 = alliance;
    R5 = object;
    RETURN_TO_CALLER();
}
