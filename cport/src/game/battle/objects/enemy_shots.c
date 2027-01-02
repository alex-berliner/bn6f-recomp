/*
 * battle/objects/enemy_shots.c
 * The wave of the Mettaur variant, a hit box driven by its parent, the shots of FgtrPlne and Gunner, and a
 * second AirSpin object.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xd1_80DF90C ── */
/* the handlers of off_80DF924 (typed functions, called directly) */
void init_flying_object(BattleObject *obj);
void update_collision_state_basic(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0xd1_80DF90C(u32 obj) {
    step_paused_sprite(G(BattleObject, obj));
    return obj;
}

/* Per-frame update of battle object type 3, index 0xD1: run the handler for its
 * current state (battleObject_initFlyingFromPanelX7_80DF930, collision-state update or destroy), then update
 * its sprite. Returns the object address as the sprite update leaves it. */
static u32 update_object_t3_d1(BattleObject *obj) {
    /* CurState is already a byte offset into the handler table. */
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_flying_object(obj);
        break;
    case CUR_STATE_UPDATE:
        update_collision_state_basic(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b500) */
        break;
    } /* the handlers keep the object in place */
    return call_object_updateSpritePaused_t3_0xd1_80DF90C((uintptr_t)obj);
}

/* t3_0xd1_80DF90C(r5 = battle object) -> r5 */
Next t3_0xd1_80DF90C(void) {
    R5 = update_object_t3_d1(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initFlyingFromPanelX7_80DF930 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PositiveRngResult step_positive_rng(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
void update_collision_state_basic(BattleObject *object);

enum {
    SPRITE_LOAD_FLAGS_battleObject_initFlyingFromPanelX7_80DF930 = 0x80,
    SPRITE_CATEGORY_battleObject_initFlyingFromPanelX7_80DF930 = 0x10,
    SPRITE_INDEX_battleObject_initFlyingFromPanelX7_80DF930 = 0x56,
    LOW_HP_RATIO = 2,              /* max HP / HP at which the owner is at half HP or less */
    RANDOM_TABLE_INDEX_MASK = 0xF, /* picks one of the 16 entries of a random table */
    KEEP_VARIANT = 0xFF,           /* table entry that leaves the variant as it is */
    SPRITE_PALETTE = 0,
    START_PANEL_COLUMN = 7,
    SELF_COLLISION_TABLE = 4,
    TARGET_COLLISION_TABLE = 5,
    COLLISION_HIT_MODIFIER_battleObject_initFlyingFromPanelX7_80DF930 = 2,
    HIT_EFFECT_NONE = 0xFF
};

/* The attack object's extra variables, layout as this function uses it
 * (the variant and speed bytes before the owner are in BattleObject). */
typedef struct {
    u8 pad_00[4];
    BattleObject *owner;
} FlyingObjectVars;

/* Set up the object's sprite, position, speed, damage and collision, then
 * move it to the update state. Frees the object if no collision data is left. */
void init_flying_object(BattleObject *obj) {
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_initFlyingFromPanelX7_80DF930,
                                   SPRITE_CATEGORY_battleObject_initFlyingFromPanelX7_80DF930,
                                   SPRITE_INDEX_battleObject_initFlyingFromPanelX7_80DF930, (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    /* Once the owner is down to half HP or less, there is a chance to
     * replace the variant with a random one from the table */
    BattleObject *owner = ((FlyingObjectVars *)obj->ExtraVars)->owner;
    s32 hp_ratio = bios_divide(owner->MaxHP, owner->HP).quotient;
    if (hp_ratio >= LOW_HP_RATIO) {
        u32 roll = step_positive_rng().value & RANDOM_TABLE_INDEX_MASK;
        u32 new_variant = byte_80DFA48[roll];
        if (new_variant != KEEP_VARIANT) {
            obj->ExtraByte60 = new_variant;
        }
    }

    u32 anim = byte_80DF9F4[obj->ExtraByte60];
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, anim);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(SPRITE_PALETTE, (ObjectHeader *)obj);

    /* Start in column 7, on a random row */
    u32 row_roll = step_positive_rng().value & RANDOM_TABLE_INDEX_MASK;
    obj->PanelY = byte_80DFA10[row_roll];
    obj->PanelX = START_PANEL_COLUMN;
    set_coordinates_from_panels(obj);

    obj->XVelocity = byte_80DFA00[obj->ExtraByte61];
    obj->Damage = byte_80DFA24[obj->ExtraByte60];

    CollisionData *created = create_collision_data(obj).data;
    if (created == NULL) {
        release_battle_object_memory(obj);
        return;
    }
    u32 frozen_self_flags = TARGET_COLLISION_TABLE;
    setup_collision_data_reporting_frozen_flags(created, obj, obj, SELF_COLLISION_TABLE, TARGET_COLLISION_TABLE,
                                                COLLISION_HIT_MODIFIER_battleObject_initFlyingFromPanelX7_80DF930,
                                                &frozen_self_flags);

    /* Add the variant's own collision type flags */
    u32 type_flags = byte_80DFA30[obj->ExtraByte60];
    CollisionData *collision = obj->CollisionDataPtr;
    collision->SelfCollisionTypeFlags |= type_flags;

    set_collision_hit_effect(obj, HIT_EFFECT_NONE);
    present_collision_data(obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_collision_state_basic(obj);
}

/* battleObject_initFlyingFromPanelX7_80DF930(r5 = object, r4, r7, r8) */
Next battleObject_initFlyingFromPanelX7_80DF930(void) {
    init_flying_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionStateBasic ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void move_x_until_offscreen_with_step(BattleObject *object, u32 *step_or_hitbox_value);
void set_state_destroy_object_setStateDestroy(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
void increment_related_object_counter(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* CurAction values (byte offsets into the handler table) */
enum { CROSSER_FLY = 0, CROSSER_END = 4 };

/* Per-frame update of an object that crosses the field: take its collision off the panels, run its current
 * action and put the collision back. Time stop holds it. A hit counts for its related object and destroys
 * it; the end of the battle destroys it too. */
void update_collision_state_basic(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    bool hit = false;
    if (check_battle_over().result == 0) {
        hit = object->CollisionDataPtr->FlagsFromCollision != 0;
        if (!hit) {
            if (battle_time_stop_flag() != 0) {
                return;
            }
            u32 step = 0; /* handed back by the movement; not used */
            switch (object->CurAction) {
            case CROSSER_FLY:
                move_x_until_offscreen_with_step(object, &step);
                break;
            case CROSSER_END:
                set_state_destroy_object_setStateDestroy(object);
                break;
            default: /* past the handler table */
                break;
            }
            present_collision_data(object);
            return;
        }
    }
    if (hit) {
        increment_related_object_counter(object);
    }
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* object_updateCollisionStateBasic(r5 = battle object) */
Next object_updateCollisionStateBasic(void) {
    update_collision_state_basic(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_moveXByVelocityUntilOffscreen_80DFAA8 ── */
OffscreenLeftResult check_offscreen_left_with_field_hitbox_and_pattern_value(BattleObject *object,
                                                                             u32 *field_hitbox_and_pattern_value);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Battle state action the object switches to once it has left the screen. */
#define ACTION_LEFT_SCREEN 4

/* World X at or below which an object has left the screen on the left. */
#define OFFSCREEN_LEFT_LIMIT_X 0xFF740000

/* Move a battle object horizontally by its X velocity and refresh its panels,
 * until it is offscreen; then switch it to action 4, phase 0.
 * step_or_hitbox_value receives the panel Y step of the collision update if the object moved, or what the
 * field hitbox spawn left if one ran; otherwise it stays as it is. */
void move_x_until_offscreen_with_step(BattleObject *object, u32 *step_or_hitbox_value) {
    if (check_offscreen_left_with_field_hitbox_and_pattern_value(object, step_or_hitbox_value).isOffscreen != 0) {
        object->CurAction = ACTION_LEFT_SCREEN;
        object->CurPhase = 0;
        return;
    }

    u32 x = object->XCoord;
    u32 x_velocity = object->XVelocity;
    object->XCoord = x + x_velocity;

    set_panels_from_object(object);
    *step_or_hitbox_value = update_collision_panels_object_updateCollisionPanels(object).delta_y;
}

/* The same move, for callers that do not need the panel step. */
void move_x_by_velocity_until_offscreen(BattleObject *object) {
    u32 panel_step_y = 0;
    move_x_until_offscreen_with_step(object, &panel_step_y);
}

/* battleObject_moveXByVelocityUntilOffscreen_80DFAA8(r5 = battle object) -> r1 */
Next battleObject_moveXByVelocityUntilOffscreen_80DFAA8(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = OFFSCREEN_LEFT_LIMIT_X;
    move_x_until_offscreen_with_step(G(BattleObject, R5), &R1);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_setStateDestroy ── */
/* Move a battle object into its destroy state. The word write also clears the
 * current action, phase and phase-initialized fields that follow CurState. */
void set_state_destroy_object_setStateDestroy(BattleObject *object) {
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* object_setStateDestroy(r5 = battle object) */
Next object_setStateDestroy(void) {
    set_state_destroy_object_setStateDestroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_spawnSubObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SUB_OBJECT_TYPE3_ID = 0xD1,
    KIND_FORCES_FIRST_VARIANT = 3,
    KIND_FORCES_SECOND_VARIANT = 4,
};

/* Spawn a type-3 sub-object owned by `parent`, facing the same way and on the same side.
 * Kind 3 forces variant 0 and kind 4 forces variant 1; other kinds keep the given variant.
 * Does nothing more if no object could be spawned. */
void spawn_sub_object(u32 kind, u32 variant, u32 param, u32 spawn_params, BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type3(SUB_OBJECT_TYPE3_ID, 0, 0, 0, spawn_params);

    if (spawned.object == NULL) {
        return;
    }

    BattleObject *child = spawned.object;

    child->RelatedObject1Ptr = parent;
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    child->Element = 0;

    child->ExtraByte60 = kind;
    if (kind == KIND_FORCES_FIRST_VARIANT) {
        variant = 0;
    } else if (kind == KIND_FORCES_SECOND_VARIANT) {
        variant = 1;
    }
    child->ExtraByte61 = variant;
    child->ExtraWord64 = param;

    child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

Next ai_spawnSubObject(void) {
    u32 param = R2;
    u32 parent = R5;
    spawn_sub_object(R0, R1, param, R4, G(BattleObject, parent));
    R5 = parent; /* spawning can leave the new object in r5 */
    RETURN_TO_CALLER();
}

/* ── setWordAt8To8IfNonNull_80DFB20 ── */
/*
 * setWordAt8To8IfNonNull_80DFB20: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080DFB20-080DFB2C
 * THUMB, bn6f asm31.s:92982). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80DFB20_typed) */
static Next L_setWordAt8To8IfNonNull_80DFB20(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 080DFB20: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 080DFB22: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080DFB2A;
    }
    /* 080DFB24: beq locret_80DFB2A */
    /* 080DFB26: mov r1, #8 */
    r1 = 8;
    /* 080DFB28: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
L_080DFB2A:;
    /* 080DFB2A: pop {r5,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80DFB20_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setWordAt8To8IfNonNull_80DFB20);
    LR = return_address;
}

/*
 * setWordAt8To8IfNonNull_80DFB20(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setWordAt8To8IfNonNull_80DFB20(void) {
    sub_80DFB20_typed(R0);
    return DONE;
}

/* ── battle_objectIsOffscreenLeft ── */
PatternSpawnResult spawn_field_hitbox_and_pattern(BattleObject *object, BattleObject *object_addr);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Left screen edge in 16.16 fixed point (-140.0): an object at or left of this X is offscreen. */
#define OFFSCREEN_LEFT_X ((s32)0xFF740000)

/* Object types 3 and 4 spawn a field hitbox and play a sound on leaving. */
enum {
    OFFSCREEN_TYPE_HITBOX_A = 3,
    OFFSCREEN_TYPE_HITBOX_B = 4,
    SOUND_OFFSCREEN_HIT = 0xC3,
    /* the sound routine's second argument only shapes its flags, which this function discards */
    SOUND_PARAM_UNUSED = 0
};

/* Check whether a battle object has gone past the left side of the screen.
 * Some object types also spawn a field hitbox and play a sound when they do.
 * field_hitbox_and_pattern_value is set from the last spawn_field_hitbox call; it stays as it is when there is none. */
OffscreenLeftResult check_offscreen_left_with_field_hitbox_and_pattern_value(BattleObject *object,
                                                                             u32 *field_hitbox_and_pattern_value) {
    OffscreenLeftResult result = {0, OFFSCREEN_LEFT_X};

    if ((s32)object->XCoord > OFFSCREEN_LEFT_X) {
        return result;
    }

    u32 type = object->ExtraByte60;
    if (type == OFFSCREEN_TYPE_HITBOX_A || type == OFFSCREEN_TYPE_HITBOX_B) {
        *field_hitbox_and_pattern_value = spawn_field_hitbox_and_pattern(object, object).leftover;
        play_sound_effect(SOUND_OFFSCREEN_HIT, SOUND_PARAM_UNUSED);
    }

    result.isOffscreen = 1;
    return result;
}

/* The same for callers that do not need field_hitbox_and_pattern_value. */
OffscreenLeftResult check_offscreen_left(BattleObject *object) {
    u32 field_hitbox_and_pattern_value = 0;
    return check_offscreen_left_with_field_hitbox_and_pattern_value(object, &field_hitbox_and_pattern_value);
}

/* battle_objectIsOffscreenLeft(r5 = battle object) -> r0, r1
 * r1 is the left edge, unless the hitbox spawn replaces it with what it leaves there. */
Next battle_objectIsOffscreenLeft(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = OFFSCREEN_LEFT_X;
    OffscreenLeftResult result = check_offscreen_left_with_field_hitbox_and_pattern_value(G(BattleObject, R5), &R1);
    R0 = result.isOffscreen;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnFieldHitbox ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
PatternSpawnOutcome spawn_pattern_object_with_scratch(u32 selector, u32 timer, u32 spawn_y, u32 spawn_z,
                                                      u32 spawn_params, BattleObject *caller, u32 *checked_index);

/* Collision flags/attributes used for the field-wide hitbox. */
#define FIELD_HITBOX_FLAGS 0x405FF81
/* Panel and region colors the field hitbox is spawned with. */
#define FIELD_HITBOX_PANEL_X       2
#define FIELD_HITBOX_PANEL_Y       2
#define FIELD_HITBOX_REGION_COLORS 2
/* Spawn parameters of the follow-up pattern object. */
#define FIELD_HITBOX_PATTERN_PARAMS 1

/* Spawn the field hitbox: first the collision region, then the follow-up
 * pattern object with the same flags. Returns what the pattern spawn reports. */
PatternSpawnResult spawn_field_hitbox_and_pattern(BattleObject *object, BattleObject *object_addr) {
    u32 damage_word = object->DamageAndStaminaDamageCounterDisabler;
    CollisionRegionResult region =
        spawn_collision_region_impl(FIELD_HITBOX_PANEL_X, FIELD_HITBOX_PANEL_Y, 0, 0, FIELD_HITBOX_FLAGS, object_addr,
                                    damage_word, FIELD_HITBOX_REGION_COLORS);

    u32 checked_index;
    /* the follow-up spawn uses the values handed back by the region spawn */
    return spawn_pattern_object_with_scratch(FIELD_HITBOX_FLAGS, 0, region.panel_y, 0, FIELD_HITBOX_PATTERN_PARAMS,
                                             region.template_object, &checked_index)
        .values;
}

/* Spawn the object's field hitbox.
 * object_addr is the object's guest address; object is the same object. */
void spawn_field_hitbox(BattleObject *object, BattleObject *object_addr) {
    spawn_field_hitbox_and_pattern(object, object_addr);
}

/* battle_spawnFieldHitbox(battle object) -> the second value of the pattern object spawn */
Next battle_spawnFieldHitbox(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7; /* the callees may overwrite these */
    R1 = spawn_field_hitbox_and_pattern(G(BattleObject, R5), G(BattleObject, R5)).leftover;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_incrementRelatedObjectCounter ── */
void spawn_bump_effect(BattleObject *object);

/* If this object was hit by something its kind reacts to, advance the related
 * object's counter (capped at its maximum). Always tries to spawn the bump effect. */
void increment_related_object_counter(BattleObject *object) {
    /* ExtraByte60 is the object's bump kind: it selects the hit mask and the counter step */
    u32 hit_mask = byte_80DFBC0[object->ExtraByte60];
    CollisionData *collision = object->CollisionDataPtr;

    if (hit_mask & collision->FlagsFromCollision) {
        u32 step = byte_80DFBD8[object->ExtraByte60];
        /* on the related object, ExtraHalf60 is the count and ExtraHalf62 its cap */
        BattleObject *related = object->RelatedObject1Ptr;
        u32 count = step + related->ExtraHalf60;
        u32 max = related->ExtraHalf62;

        if (count > max) {
            count = max;
        }
        related->ExtraHalf60 = count;
    }

    spawn_bump_effect(object);
}

/* battle_incrementRelatedObjectCounter(r5 = battle object) */
Next battle_incrementRelatedObjectCounter(void) {
    u32 saved_r4 = R4;
    increment_related_object_counter(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnBumpEffect ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_spawnBumpEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    BUMP_COLLISION_FLAG = 0x2000,  /* collision flag that triggers the bump effect */
    BUMP_EFFECT_HEIGHT = 0x180000, /* the effect appears this far above the object (16.16) */
    BUMP_SOUND = 0xA3 + 0xFF
};

/* If the object's collision this frame includes a bump, spawn the bump effect
 * just above it and play the bump sound. */
void spawn_bump_effect(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    if (!(collision->FlagsFromCollision & BUMP_COLLISION_FLAG)) {
        return;
    }

    u32 variant = object->ExtraByte60;
    u32 effect_params = byte_80DFC18[variant];

    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord + BUMP_EFFECT_HEIGHT;

    spawn_effect_object_0(x, y, z, effect_params);

    /* the sound's second parameter is the effect's height */
    call_PlaySoundEffect_battle_spawnBumpEffect(BUMP_SOUND, z);
}

/* battle_spawnBumpEffect(r5 = battle object) */
Next battle_spawnBumpEffect(void) {
    u32 saved_r4 = R4; /* callers expect the object and this value kept */
    u32 saved_r5 = R5;
    spawn_bump_effect(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── t3_0xd2_80DFC38 ── */
/* the handlers of off_80DFC4C (typed functions, called directly) */
void activate_object_with_collision(ObjectHeader *object, BattleObject *battle_object, u32 object_addr,
                                    u32 collision_mode);
void step_object_frame(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Run one frame of a battle object: dispatch on its current state
 * (activate with collision, step the object, or destroy it).
 * CurState is a byte offset into the handler table (0, 4, 8). */
static void update_object_by_state_t3_0xd2_80DFC38(BattleObject *object, u32 collision_mode) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        activate_object_with_collision((ObjectHeader *)object, object, (uintptr_t)object, collision_mode);
        break;
    case CUR_STATE_UPDATE:
        step_object_frame(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b500) */
        break;
    }
}

/* t3_0xd2_80DFC38(r5 = battle object) */
Next t3_0xd2_80DFC38(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_object_by_state_t3_0xd2_80DFC38(G(BattleObject, R5), R8);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_activateWithCollision ── */
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void step_object_frame(BattleObject *object);

/* Object header flag bit 1 (the visible flag), cleared while the object is activated. */

/* Arguments of the collision data setup: the self and target collision-type table entries, and the hit modifier. */
enum {
    COLLISION_SETUP_SELF_TYPE = 1,
    COLLISION_SETUP_TARGET_TYPE = 2,
    COLLISION_SETUP_HIT_MODIFIER = 3,
};

/* Finish spawning a battle object that needs collision: hide it, give it collision data,
 * place that data on the field, switch the object to its update state and run its first frame.
 * If no collision data is available, the object is freed instead.
 * `object` and `battle_object` are the same object, the one the caller passed in.
 * The object's address and the collision mode are not read here: the callees take the object itself. */
void activate_object_with_collision(ObjectHeader *object, BattleObject *battle_object, u32 object_addr,
                                    u32 collision_mode) {
    /* Object header flag bit 1 (the visible flag), cleared while the object is activated */
    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    CollisionData *collision_data = create_collision_data(battle_object).data;
    if (collision_data == NULL) {
        release_battle_object_memory(battle_object);
        return;
    }

    /* The setup also reports the frozen self flags, which nothing here uses. */
    u32 frozen_self_flags = COLLISION_SETUP_TARGET_TYPE;
    setup_collision_data_reporting_frozen_flags(collision_data, battle_object, battle_object, COLLISION_SETUP_SELF_TYPE,
                                                COLLISION_SETUP_TARGET_TYPE, COLLISION_SETUP_HIT_MODIFIER,
                                                &frozen_self_flags);
    clear_collision_region_object_clearCollisionRegion(battle_object);
    present_collision_data(battle_object);

    battle_object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    step_object_frame(battle_object);
}

/* object_activateWithCollision(object = the object, collision_mode) */
Next object_activateWithCollision(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    activate_object_with_collision(G(ObjectHeader, R5), G(BattleObject, R5), R5, R8);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_stepObjectFrame ── */
u32 get_related_object_hp(BattleObject *object);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
void set_panel_type_from_collision(BattleObject *obj);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 update_collision_side_and_flags(BattleObject *object);
void toggle_ignore_collision_flag(BattleObject *battleObject);
void clear_object_state_object_clearState(BattleObject *battle_object);

/* CurAction values: byte offsets into the action routine table */
enum { ACTION_UPDATE_SIDE_AND_FLAGS = 0, ACTION_TOGGLE_IGNORE_COLLISION = 4, ACTION_CLEAR_STATE = 8 };

/* Run the object's current collision action. */
static void run_object_action_battle_stepObjectFrame(BattleObject *object) {
    switch (object->CurAction) {
    case ACTION_UPDATE_SIDE_AND_FLAGS:
        update_collision_side_and_flags(object);
        break;
    case ACTION_TOGGLE_IGNORE_COLLISION:
        toggle_ignore_collision_flag(object);
        break;
    case ACTION_CLEAR_STATE:
        clear_object_state_object_clearState(object);
        break;
    default:
        break; /* past the end of the action table: out of domain */
    }
}

/* One frame of a battle object's collision handling.
 * While its related object has HP and the battle is not over, refresh its collision data and
 * (outside time stop) run its current action. Otherwise clear its collision region and mark
 * the object for destruction. */
void step_object_frame(BattleObject *object) {
    if (get_related_object_hp(object) != 0) {
        remove_collision_data_object_removeCollisionData(object);
        spawn_collision_effect(object);

        if (check_battle_over().result == 0) {
            set_panel_type_from_collision(object);
            if (battle_time_stop_flag() != 0) {
                return;
            }

            run_object_action_battle_stepObjectFrame(object);
            present_collision_data(object);
            return;
        }
    }

    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_stepObjectFrame(r5 = battle object) */
Next battle_stepObjectFrame(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    step_object_frame(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionSideAndFlags ── */
CollisionPanelsResult place_in_front_of_related(BattleObject *obj);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
HighlightRegionLeftovers highlight_collision_region(BattleObject *object);

/* Side bits in SelfCollisionTypeFlags */
#define SELF_COLLISION_SIDE_1000 0x1000
#define SELF_COLLISION_SIDE_2000 0x2000
#define SELF_COLLISION_SIDE_MASK (SELF_COLLISION_SIDE_1000 | SELF_COLLISION_SIDE_2000)

/* Pending collision change requested in the object's ExtraVars */
enum {
    COLLISION_REQUEST_CLEAR = 0,      /* remove the collision region */
    COLLISION_REQUEST_SIDE_1000 = 1,  /* set the side region with side bit 0x1000 */
    COLLISION_REQUEST_SIDE_2000 = -~1 /* set the side region with side bit 0x2000 */
};

/* Collision region used for both side requests */
enum { SIDE_COLLISION_REGION = 1 };

/* Set the side collision region, tag it with a side bit and mark the request as handled
 * (ExtraVars goes back to 0, so the region is cleared on the next update). */
static void set_side_collision_region(BattleObject *object, u32 sideFlag) {
    set_collision_region_object_setCollisionRegion(object, SIDE_COLLISION_REGION);

    object->CollisionDataPtr->SelfCollisionTypeFlags |= sideFlag;
    object->ExtraWord60 = 0;
}

/* Move the object in front of its related object, apply the requested collision
 * change with fresh side bits, then highlight the panels it now covers. */
u32 update_collision_side_and_flags(BattleObject *object) {
    object->CollisionDataPtr->SelfCollisionTypeFlags &= ~SELF_COLLISION_SIDE_MASK;
    place_in_front_of_related(object);

    switch (object->ExtraWord60) {
    case COLLISION_REQUEST_CLEAR:
        clear_collision_region_object_clearCollisionRegion(object);
        break;
    case COLLISION_REQUEST_SIDE_1000:
        set_side_collision_region(object, SELF_COLLISION_SIDE_1000);
        break;
    case COLLISION_REQUEST_SIDE_2000:
        set_side_collision_region(object, SELF_COLLISION_SIDE_2000);
        break;
    }

    /* what this call leaves behind is also this function's second output */
    return highlight_collision_region(object).highlighted;
}

/* object_updateCollisionSideAndFlags(r5 = battle object) -> r1 (left by the highlight call) */
Next object_updateCollisionSideAndFlags(void) {
    R1 = update_collision_side_and_flags(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_toggleIgnoreCollisionFlag ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void highlight_current_collision_panels(BattleObject *object);

/* Toggle the ignore-collision flag in the object's self collision flags,
 * clear its extra vars and current action, then refresh its collision region
 * and the highlighted collision panels. */
#define COLLISION_IGNORE_FLAG 0x1000u

void toggle_ignore_collision_flag(BattleObject *battleObject) {
    battleObject->ExtraWord60 = 0;

    CollisionData *collisionData = battleObject->CollisionDataPtr;
    collisionData->SelfCollisionTypeFlags ^= COLLISION_IGNORE_FLAG;

    clear_collision_region_object_clearCollisionRegion(battleObject);

    battleObject->CurAction = 0;

    highlight_current_collision_panels(battleObject);
}

/* object_toggleIgnoreCollisionFlag(r5 = battle object) -> r1 = 0 */
Next object_toggleIgnoreCollisionFlag(void) {
    toggle_ignore_collision_flag(G(BattleObject, R5));
    R1 = 0; /* left behind by the collision region clear */
    RETURN_TO_CALLER();
}

/* ── object_clearState ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void highlight_current_collision_panels(BattleObject *object);

/* Constant: the self-collision type flag bit that object_clearState toggles (0x2000). */
#define SELF_COLLISION_TOGGLE_BIT 0x2000u

/* Reset an object's action and collision state. Clears its first extra-var word,
 * flips the self-collision toggle bit, clears its collision region and current
 * action, then refreshes the highlighted collision panels. */
void clear_object_state_object_clearState(BattleObject *battle_object) {
    battle_object->ExtraWord60 = 0;

    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->SelfCollisionTypeFlags ^= SELF_COLLISION_TOGGLE_BIT;

    clear_collision_region_object_clearCollisionRegion(battle_object);
    battle_object->CurAction = 0;
    highlight_current_collision_panels(battle_object);
}

/* object_clearState: r5 = battle object. r1 is left at 0, as the collision region
 * clear leaves it, unless the panel highlight changes it. */
Next object_clearState(void) {
    BattleObject *battle_object = G(BattleObject, R5);
    R1 = 0;
    clear_object_state_object_clearState(battle_object);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnRelatedChildObject_80DFD74 ── */
enum {
    CHILD_OBJECT_TYPE3_INDEX_battleObject_spawnRelatedChildObject_80DFD74 = 0xD2, /* type-3 object spawned here */
    CHILD_SPAWN_COORD = 0,                                                        /* x, y and z given to the spawner */
    SPAWNED_HEADER_FLAG_10 = 0x10 /* header flag set on the new object */
};

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* The new child and the other values this function leaves for its caller. */

/* Spawn type-3 object 0xD2 as a child of `parent`: it links back to the parent,
 * takes its alliance and facing, and has no element. */
RelatedChildSpawn spawn_related_child(u32 spawn_params, BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type3(CHILD_OBJECT_TYPE3_INDEX_battleObject_spawnRelatedChildObject_80DFD74,
                                              CHILD_SPAWN_COORD, CHILD_SPAWN_COORD, CHILD_SPAWN_COORD, spawn_params);
    RelatedChildSpawn child = {spawned.object, spawned.list_head_or_slot_map, spawned.neighbor_or_slot_mask,
                               spawned.z_or_pool_end};

    if (child.object != NULL) {
        child.object->RelatedObject1Ptr = parent;
        child.object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child.object->Element = 0;

        u8 flags = child.object->Flags | SPAWNED_HEADER_FLAG_10;
        child.object->Flags = flags;

        child.header_flag = SPAWNED_HEADER_FLAG_10;
        child.header_flags = flags;
    }
    return child;
}

/* battleObject_spawnRelatedChildObject_80DFD74(r4 = spawner argument, r5 = parent object) -> r0 = child, r1, r2, r3; r5 kept */
Next battleObject_spawnRelatedChildObject_80DFD74(void) {
    BattleObject *parent = G(BattleObject, R5);
    RelatedChildSpawn child = spawn_related_child(R4, parent);
    R0 = (u32)(uintptr_t)child.object;
    R1 = child.header_flag;
    R2 = child.header_flags;
    R3 = child.z_or_pool_end;
    R5 = (u32)(uintptr_t)parent; /* the parent object stays current */
    RETURN_TO_CALLER();
}

/* ── setWordAt8To8IfNonNull_80DFDA0 ── */
/*
 * setWordAt8To8IfNonNull_80DFDA0: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080DFDA0-080DFDAC
 * THUMB, bn6f asm31.s:93363). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80DFDA0_typed) */
static Next L_setWordAt8To8IfNonNull_80DFDA0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 080DFDA0: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 080DFDA2: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080DFDAA;
    }
    /* 080DFDA4: beq locret_80DFDAA */
    /* 080DFDA6: mov r1, #8 */
    r1 = 8;
    /* 080DFDA8: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
L_080DFDAA:;
    /* 080DFDAA: pop {r5,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80DFDA0_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setWordAt8To8IfNonNull_80DFDA0);
    LR = return_address;
}

/*
 * setWordAt8To8IfNonNull_80DFDA0(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setWordAt8To8IfNonNull_80DFDA0(void) {
    sub_80DFDA0_typed(R0);
    return DONE;
}

/* ── object_placeInFrontOfRelated ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_placeInFrontOfRelated(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_placeInFrontOfRelated(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Put this object on the panel directly in front of its related object
 * (same row, one column along this object's facing direction), then update
 * its world coordinates and collision panels to match. */
CollisionPanelsResult place_in_front_of_related(BattleObject *obj) {
    u32 front =
        call_object_getFrontDirection_object_placeInFrontOfRelated(obj); /* column step of the facing direction */
    BattleObject *related = obj->RelatedObject1Ptr;

    obj->PanelX = related->PanelX + front;
    obj->PanelY = related->PanelY;

    call_object_setCoordinatesFromPanels_object_placeInFrontOfRelated(obj);
    return update_collision_panels_object_updateCollisionPanels(obj);
}

/* object_placeInFrontOfRelated(r5 = battle object) */
Next object_placeInFrontOfRelated(void) {
    CollisionPanelsResult panels = place_in_front_of_related(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getRelatedObjectHp ── */
/* HP of the object linked as this battle object's first related object
 * (0 if that object has no HP left). */
u32 get_related_object_hp(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    return related->HP;
}

/* battle_getRelatedObjectHp(r5 = battle object) -> r0 = related object's HP */
Next battle_getRelatedObjectHp(void) {
    R0 = get_related_object_hp(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setPanelTypeFromCollision ── */

/* Number of collision flags in the table at byte_80DFE08. */
#define PANEL_COLLISION_FLAG_COUNT 5

/* Choose the panel type from what the object collided with: the first flag of
 * the table that is set in the collision flags gives type 1..5, otherwise 0. */
void set_panel_type_from_collision(BattleObject *obj) {
    obj->RelatedObject1Ptr->ExtraByte74 = 0;

    CollisionData *collision = obj->CollisionDataPtr;
    u32 hit_flags = collision->FlagsFromCollision;

    for (u32 i = 0; i < PANEL_COLLISION_FLAG_COUNT; i++) {
        u32 flag = byte_80DFE08[i];
        if (hit_flags & flag) {
            obj->RelatedObject1Ptr->ExtraByte74 = i + 1;
            return;
        }
    }
}

/* battle_setPanelTypeFromCollision(r5 = battle object); r5 is left unchanged */
Next battle_setPanelTypeFromCollision(void) {
    set_panel_type_from_collision(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setWord60ToOneIfNonNull_80DFE1C ── */
/* Set the word at offset 0x60 of a battle object (the charge attack stage) to 1;
 * a null object is ignored. */
void set_charge_attack_stage_1(BattleObject *obj) {
    enum { CHARGE_ATTACK_STAGE_STARTED = 1 };

    if (obj != NULL) {
        obj->ExtraWord60 = CHARGE_ATTACK_STAGE_STARTED;
    }
}

/* battle_setWord60ToOneIfNonNull_80DFE1C(r0 = battle object, or 0) */
Next battle_setWord60ToOneIfNonNull_80DFE1C(void) {
    set_charge_attack_stage_1(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battleObject_setOwnerFieldTwoIfPresent_80DFE28 ── */
/* Value the owner-field-two setter writes to the word at +0x60 of an object. */
#define OWNER_FIELD_TWO_VALUE 2

/* Set the word at +0x60 of the given object to OWNER_FIELD_TWO_VALUE; a null object is ignored. */
void set_object_field_60(Rec_set_object_field_60_object_2 *object) {
    if (object != NULL) {
        object->unk_60 = OWNER_FIELD_TWO_VALUE;
    }
}

/* battleObject_setOwnerFieldTwoIfPresent_80DFE28(r0 = object or 0); r5 and r7 are left as the caller had them */
Next battleObject_setOwnerFieldTwoIfPresent_80DFE28(void) {
    set_object_field_60(G(Rec_set_object_field_60_object_2, R0));
    RETURN_TO_CALLER();
}

/* ── t3_0xd3_80DFE40 ── */
/* the handlers of off_80DFE58 (typed functions, called directly) */
void init_collision_phase(BattleObject *object);
void destroy_on_collision(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
/* generated wrapper: object_updateSprite calls its typed function update_object_sprite_object_updateSprite directly (C values, no guest registers) */
static inline u32 call_object_updateSprite_t3_0xd3_80DFE40(BattleObject *obj) {
    update_object_sprite_object_updateSprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Runs the state handler for one battle object, then refreshes its sprite.
 * The handler table is indexed by the raw CurState byte (not scaled by 4), as the original does.
 * The handler is assumed to leave the object in place for object_updateSprite, as its callers expect. */
static u32 battle_object_state_frame(BattleObject *object) {
    u32 state = object->CurState;
    /* State handler table in ROM, indexed by the raw state byte */
    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_collision_phase(object);
        break;
    case CUR_STATE_UPDATE:
        destroy_on_collision(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf72eb580) */
        break;
    }
    return call_object_updateSprite_t3_0xd3_80DFE40(object);
}

/* t3_0xd3_80DFE40(r5 = battle object) -> r5 (r8-r12 are left as the callees leave them) */
Next t3_0xd3_80DFE40(void) {
    R5 = battle_object_state_frame(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_battleInitPhase_80DFE64 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

/* object_battleInitPhase_80DFE64: battle-object init phase.
 * Builds the object's collision data. If that fails, frees the object and stops.
 * Otherwise it picks a hit modifier from Param3, sets up and presents the data,
 * and moves the object to the update state. */

enum {
    SELF_COLLISION_TYPE_object_battleInitPhase_80DFE64 = 0xA,
    TARGET_COLLISION_TYPE_object_battleInitPhase_80DFE64 = 5,
    HIT_MODIFIER_PARAM_ZERO = 3,
    HIT_MODIFIER_PARAM_ONE = 1,
    HIT_MODIFIER_PARAM_OTHER = 0
};

/* Param3 selects the hit modifier of the collision data. */
static u32 hit_modifier_for_param(u32 param3) {
    if (param3 == 0) {
        return HIT_MODIFIER_PARAM_ZERO;
    }
    if (param3 == 1) {
        return HIT_MODIFIER_PARAM_ONE;
    }
    return HIT_MODIFIER_PARAM_OTHER;
}

void init_collision_phase(BattleObject *object) {
    set_coordinates_from_panels(object);

    /* Copy Param2 into the object's timer (stored as a halfword). */
    object->Timer = object->Param2;

    CollisionData *collision_data = create_collision_data(object).data;
    if (collision_data == NULL) {
        /* No collision data available: release the object and stop. */
        release_battle_object_memory(object);
        return;
    }

    u32 hit_modifier = hit_modifier_for_param(object->Param3);
    setup_collision_data(collision_data, object, object, SELF_COLLISION_TYPE_object_battleInitPhase_80DFE64,
                         TARGET_COLLISION_TYPE_object_battleInitPhase_80DFE64, hit_modifier);
    set_collision_hit_effect(object, 0);

    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* Thin adapter: r5 = object. */
Next object_battleInitPhase_80DFE64(void) {
    u32 saved_r4 = R4;
    init_collision_phase(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_destroyOnCollision_80DFEA8 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 crack_panel_action(BattleObject *obj);
u32 crack_panel_finish_check(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);

/* CurAction values (byte offsets into the handler table) */
enum { PANEL_CRACKER_COUNT_DOWN = 0, PANEL_CRACKER_FINISH_ANIM = 4 };

/* Per-frame update of the object that cracks its panel: take its collision off the panels, run its current
 * action and put the collision back. The end of the battle destroys it, unless it also runs during time
 * stop. */
void destroy_on_collision(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if ((object->Flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP) == 0 && check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    switch (object->CurAction) {
    case PANEL_CRACKER_COUNT_DOWN:
        crack_panel_action(object);
        break;
    case PANEL_CRACKER_FINISH_ANIM:
        crack_panel_finish_check(object);
        break;
    default: /* past the handler table */
        break;
    }
    present_collision_data(object);
}

/* battleObject_destroyOnCollision_80DFEA8(r5 = battle object) */
Next battleObject_destroyOnCollision_80DFEA8(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    destroy_on_collision(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_crackPanelAction_80DFEE8 ── */
PanelHighlight highlight_panel_with_lookup(u32 column, u32 row, u32 lookupRoutine, u32 checkedIndex);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
CrackPanelResult try_crack_panel(u32 panel_x, u32 panel_y);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    HIGHLIGHT_BLINK_TIMER_BIT = 4,  /* the panel is highlighted while this timer bit is clear */
    PANEL_FLAG_SHOWS_SPRITE = 0x10, /* panel flag that makes the object visible */
    CRACK_SPRITE_LOAD_FLAGS = 0x80,
    CRACK_SPRITE_CATEGORY = 0x10,
    CRACK_SPRITE_INDEX = 0x26,
    PANEL_CRACK_SOUND = 0xB9
};

/* Delayed panel crack: blink a highlight on the object's panel while the timer counts down, then
 * load the sprite, set up collision, crack the panel if Param1 is set and play the sound.
 * Returns the value the original leaves behind: on the early exit the highlight result (or the
 * blink bit if no highlight ran); on the full path the panel flags from the crack attempt, or the
 * collision data pointer if no crack was attempted. */
u32 crack_panel_action(BattleObject *obj) {
    u32 highlighted = HIGHLIGHT_BLINK_TIMER_BIT;

    /* Highlight the target panel on every other blink period. */
    if ((obj->Timer & HIGHLIGHT_BLINK_TIMER_BIT) == 0) {
        /* The lookup's two extra values are not used here. */
        highlighted = highlight_panel_with_lookup(obj->PanelX, obj->PanelY, 0, 0).highlight.highlighted;
    }

    /* Count the timer down; keep waiting while it is still positive (signed compare). */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return highlighted;
    }

    /* Timer expired: set up the cracked-panel sprite and effects. */
    u32 panel_flags = find_panel_parameters(obj->PanelX, obj->PanelY).flags;
    if (panel_flags & PANEL_FLAG_SHOWS_SPRITE) {
        obj->Flags |= OBJECT_FLAG_VISIBLE;
    }

    load_object_sprite_sprite_load(CRACK_SPRITE_LOAD_FLAGS, CRACK_SPRITE_CATEGORY, CRACK_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);

    u32 flipped = read_object_flip(obj).flipped;
    /* The flip bits are what the sound call receives unless a crack attempt replaces them. */
    u32 sound_param = set_sprite_flip_sprite_setFlip(flipped, (uintptr_t)obj).flip;
    u32 result = set_collision_region_object_setCollisionRegion(obj, 1);

    /* Crack the panel itself if this object is meant to. */
    if (obj->Param1 != 0) {
        CrackPanelResult crack = try_crack_panel(obj->PanelX, obj->PanelY);
        result = crack.panel_flags;
        sound_param = crack.panel_type_or_mask;
    }

    play_sound_effect(PANEL_CRACK_SOUND, sound_param);
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
    return result;
}

/* Frame attribute bit that marks the end of the crack animation. */
#define FRAME_DESTROY_FLAG 0x80u

/* Per-frame check that ends the crack animation.
 * Returns FRAME_DESTROY_FLAG, the test mask the original leaves behind. */
u32 crack_panel_finish_check(BattleObject *obj) {
    /* First frame in this phase: mark it and drop the collision region. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    /* Once the sprite reports its destroy frame, move the object to the destroy state. */
    u32 frame_flags = read_sprite_frame_params((ObjectHeader *)obj).attr_flags;
    if (frame_flags & FRAME_DESTROY_FLAG) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return FRAME_DESTROY_FLAG;
}

Next battleObject_crackPanelAction_80DFEE8(void) {
    R1 = crack_panel_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

Next loc_80DFF64(void) {
    R1 = crack_panel_finish_check(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84 ── */
/* battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84: 080DFF84-080DFFA2 THUMB */

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_ATTACK_OBJECT_INDEX_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84 =
        0xD3 /* type-3 battle object that this function spawns */
};

/* Results handed back to the thin adapter: the new object (or 0), the panel
 * column and row and the source object on every path. The fourth value is the
 * element when the spawn failed and the copied alliance halfword otherwise. */

/* Spawn a type-0xD3 object, then give it the panel, element and damage, and the
 * alliance/direction of the source object, when the spawn succeeded. */
SpawnTypeD3Result spawn_typeD3_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 spawnParams,
                                      BattleObject *sourceObj, u32 damage) {
    /* the spawn receives the panel row and the element as its first two coordinates */
    SpawnedBattleObject spawned =
        spawn_type3(PANEL_ATTACK_OBJECT_INDEX_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84, panelY,
                    element, z, spawnParams);
    u32 elementOrAlliance = element;

    if (spawned.object != NULL) {
        BattleObject *attack = spawned.object;

        attack->PanelX = panelX;
        attack->PanelY = panelY;
        attack->Element = element;
        attack->DamageAndStaminaDamageCounterDisabler = damage;
        elementOrAlliance = sourceObj->AllianceAndDirectionFlip;
        attack->AllianceAndDirectionFlip = elementOrAlliance;
    }

    return (SpawnTypeD3Result){(uintptr_t)spawned.object, panelX, panelY, elementOrAlliance, (uintptr_t)sourceObj};
}

Next battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84(void) {
    SpawnTypeD3Result out = spawn_typeD3_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R0 = out.object;
    R1 = out.panelX;
    R5 = out.sourceObj;
    RETURN_TO_CALLER();
}

/* ── battle_spawnTypeD3ObjectWithPanelElementAndDamageSettingFlag10 ── */
/*
 * battle_spawnTypeD3ObjectWithPanelElementAndDamageSettingFlag10: Thin wrapper that spawns a type-0xD3 battle
 * object and, on success, sets bit 0x10 in its first (flags/status) byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080DFFA2-080DFFB8
 * THUMB, bn6f asm31.s:93689). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_spawnTypeD3ObjectWithPanelElementAndDamageSettingFlag10_typed) */
static Next L_battle_spawnTypeD3ObjectWithPanelElementAndDamageSettingFlag10(void) {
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
    /* 080DFFA2: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080DFFA4: bl battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84 */
    {
        LR = (u32)0x80DFFA8 | 1u;
        CALL_LEAF(battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84, 0x80DFFA8);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80DFFA8);
    }
    /* 080DFFA8: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080DFFB4;
    }
    /* 080DFFAA: beq locret_80DFFB4 */
    /* 080DFFAC: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080DFFAE: mov r2, #0x10 */
    r2 = 0x10;
    /* 080DFFB0: orr r1, r2 */
    r1 = r1 | r2;
    /* 080DFFB2: strb r1, [r0] */
    ST8(r0, r1);
L_080DFFB4:;
    /* 080DFFB4: pop {pc} */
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
 * r2, r3, r4, r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void battle_spawnTypeD3ObjectWithPanelElementAndDamageSettingFlag10_typed(u32 a0, u32 a1, u32 a2,
                                                                                 u32 args_passed_through, u32 a4,
                                                                                 u32 a5, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = args_passed_through;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_spawnTypeD3ObjectWithPanelElementAndDamageSettingFlag10);
    LR = return_address;
}

/*
 * battle_spawnTypeD3ObjectWithPanelElementAndDamageSettingFlag10(r0 = a0, r1 = a1, r2 = a2, r3 =
 * args_passed_through, r4 = a4, r5 = a5, r6 = a6) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_spawnTypeD3ObjectWithPanelElementAndDamageSettingFlag10(void) {
    battle_spawnTypeD3ObjectWithPanelElementAndDamageSettingFlag10_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── t3_0xd4_80DFFB8 ── */
/*
 * t3_0xd4_80DFFB8: Per-frame state machine for a battle object: runs a handler picked by its current state (an
 * unnamed first state, a generic update, or a destroy), then refreshes its sprite.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080DFFB8-080DFFDC THUMB, bn6f asm31.s:93706). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t3_0xd4_80DFFB8_typed) */
static Next L_t3_0xd4_80DFFB8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080DFFB8:;
    /* 080DFFB8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080DFFBA: ldr r1, off_80DFFCC // =off_80DFFD0 */
    r1 = A_off_80DFFD0;
    /* 080DFFBC: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080DFFBE: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080DFFC0: mov lr, pc */
    lr = 0x80DFFC4;
    /* 080DFFC2: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80DFFC4, 0)) {
            RET_MISMATCH(0x80DFFC4);
        }
    }
    /* 080DFFC4: bl object_updateSprite */
    {
        SYNC_SNAP(R5) LR = (u32)0x80DFFC8 | 1u;
        CALL_LEAF(object_updateSprite, 0x80DFFC8);
        SYNC_CHECK(0x80DFFC8, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80DFFC8);
    }
    /* 080DFFC8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t3_0xd4_80DFFB8_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t3_0xd4_80DFFB8);
    LR = return_address;
    return R0;
}

/*
 * t3_0xd4_80DFFB8(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t3_0xd4_80DFFB8(void) {
    R0 = t3_0xd4_80DFFB8_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battleObject_enterFieldAndStartUpdate_80DFFDC ── */
/*
 * battleObject_enterFieldAndStartUpdate_80DFFDC: Proposed name: battleObject_enterFieldAndStartUpdate_80DFFDC.
 * Copies the object's panel X and Y to its future panel fields, recomputes its pixel position, offsets X
 * opposite to its facing direction, sets Z, initializes sprite and collision, sets flag 2, presents collision,
 * plays sound 0x140, and switches to the update state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080DFFDC-080E002C THUMB, bn6f asm31.s:93727). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_enterFieldAndStartUpdate_80DFFDC_typed) */
static Next L_battleObject_enterFieldAndStartUpdate_80DFFDC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080DFFDC:;
    /* 080DFFDC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080DFFDE: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080DFFE0: strb r0, [r5,#oBattleObject_FuturePanelX] */
    ST8(r5 + oBattleObject_FuturePanelX, r0);
    /* 080DFFE2: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080DFFE4: strb r1, [r5,#oBattleObject_FuturePanelY] */
    ST8(r5 + oBattleObject_FuturePanelY, r1);
    /* 080DFFE6: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x80DFFEA | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80DFFEA);
        SYNC_CHECK(0x80DFFEA, R5);
        lr = LR;
        RET_ASSERT(0x80DFFEA);
    }
    /* 080DFFEA: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R5) LR = (u32)0x80DFFEE | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80DFFEE, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80DFFEE);
    }
    /* 080DFFEE: neg r0, r0 */
    r0 = 0 - r0;
    /* 080DFFF0: mov r1, #0x50 */
    r1 = 0x50;
    /* 080DFFF2: lsl r1, r1, #0x10 */
    r1 = (r1 << 16);
    /* 080DFFF4: mul r0, r1 */
    r0 = r0 * r1;
    /* 080DFFF6: ldr r1, [r5,#oBattleObject_X] */
    r1 = LD32(r5 + oBattleObject_X);
    /* 080DFFF8: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080DFFFA: str r1, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r1);
    /* 080DFFFC: mov r0, #0xa0 */
    r0 = 0xA0;
    /* 080DFFFE: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 080E0000: str r0, [r5,#oBattleObject_Z] */
    ST32(r5 + oBattleObject_Z, r0);
    /* 080E0002: ldr r0, dword_80E0388 // =0x100d */
    r0 = 0x100D;
    /* 080E0004: ldr r1, dword_80E038C // =0x4050100 */
    r1 = 0x4050100;
    /* 080E0006: bl battleObject_initSpriteAndCollision_8011504 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80E000A | 1u;
        CALL_LEAF(battleObject_initSpriteAndCollision_8011504, 0x80E000A);
        SYNC_CHECK(0x80E000A, R5);
        lr = LR;
        RET_ASSERT(0x80E000A);
    }
    /* 080E000A: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E000C: mov r1, #2 */
    r1 = 2;
    /* 080E000E: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E0010: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080E0012: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E0016 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80E0016);
        SYNC_CHECK(0x80E0016, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E0016);
    }
    /* 080E0016: bl object_presentCollisionData */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E001A | 1u;
        CALL_LEAF(object_presentCollisionData, 0x80E001A);
        SYNC_CHECK(0x80E001A, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E001A);
    }
    /* 080E001A: mov r0, #0x41 */
    r0 = 0x41;
    /* 080E001C: add r0, #0xff */
    r0 = r0 + 0xFF;
    /* 080E001E: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x80E0022 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80E0022);
        SYNC_CHECK(0x80E0022, R1, R5);
        lr = LR;
        RET_ASSERT(0x80E0022);
    }
    /* 080E0022: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    /* 080E0024: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080E0026: bl battle_updateObjectState */
    {
        LR = (u32)0x80E002A | 1u;
        CALL_LEAF(battle_updateObjectState, 0x80E002A);
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E002A);
    }
    /* 080E002A: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_enterFieldAndStartUpdate_80DFFDC_typed(u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11,
                                                               u32 a12) {
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battleObject_enterFieldAndStartUpdate_80DFFDC);
    LR = return_address;
    return R0;
}

/*
 * battleObject_enterFieldAndStartUpdate_80DFFDC(r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 =
 * a11, r12 = a12) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_enterFieldAndStartUpdate_80DFFDC(void) {
    R0 = battleObject_enterFieldAndStartUpdate_80DFFDC_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── battle_updateObjectState ── */
/*
 * battle_updateObjectState: Per-frame state update for a battle object: rebuilds its collision presence,
 * dispatches a handler for the current action, then re-places its collision region and highlights its panel.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E002C-080E00B0 THUMB, bn6f asm31.s:93767). Contract: inputs r3 r4 r5 r6 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_updateObjectState_typed) */
static Next L_battle_updateObjectState(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E002C:;
    /* 080E002C: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 080E002E: ldr r7, [r5,#oBattleObject_CollisionDataPtr] */
    r7 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080E0030: bl object_removeCollisionData */
    {
        R7 = r7;
        SYNC_SNAP(R4, R5) LR = (u32)0x80E0034 | 1u;
        CALL_LEAF(object_removeCollisionData, 0x80E0034);
        SYNC_CHECK(0x80E0034, R4, R5);
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E0034);
    }
    /* 080E0034: ldr r1, [r7,#oCollisionData_FlagsFromCollision] */
    r1 = LD32(r7 + oCollisionData_FlagsFromCollision);
    /* 080E0036: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E0048;
    }
    /* 080E0038: beq loc_80E0048 */
    /* 080E003A: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80E003E | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80E003E);
        SYNC_CHECK(0x80E003E, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E003E);
    }
    /* 080E003E: ldr r0, [r5,#oBattleObject_ExtraVars+0x10] */
    r0 = LD32(r5 + (oBattleObject_ExtraVars + 0x10));
    /* 080E0040: add r0, #1 */
    r0 = r0 + 1;
    /* 080E0042: str r0, [r5,#oBattleObject_ExtraVars+0x10] */
    ST32(r5 + (oBattleObject_ExtraVars + 0x10), r0);
    /* 080E0044: mov r0, #8 */
    r0 = 8;
    /* 080E0046: str r0, [r5,#oBattleObject_ExtraVars+0x14] */
    ST32(r5 + (oBattleObject_ExtraVars + 0x14), r0);
L_080E0048:;
    /* 080E0048: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E004A: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080E004C: beq loc_80E0066 */
    if (COND_EQ) {
        goto L_080E0066;
    }
    /* 080E004E: cmp r0, #0xc */
    nz = SUBS(r0, 0xC);
    /* 080E0050: beq loc_80E0066 */
    if (COND_EQ) {
        goto L_080E0066;
    }
    /* 080E0052: ldrb r0, [r7,#oCollisionData_Region] */
    r0 = LD8(r7 + oCollisionData_Region);
    /* 080E0054: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080E0056: bne loc_80E0066 */
    if (COND_NE) {
        goto L_080E0066;
    }
    /* 080E0058: ldr r0, [r5,#oBattleObject_ExtraVars+0x14] */
    r0 = LD32(r5 + (oBattleObject_ExtraVars + 0x14));
    /* 080E005A: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E005C: str r0, [r5,#oBattleObject_ExtraVars+0x14] */
    ST32(r5 + (oBattleObject_ExtraVars + 0x14), r0);
    /* 080E005E: bgt loc_80E0066 */
    if (COND_GT) {
        goto L_080E0066;
    }
    /* 080E0060: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 080E0062: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80E0066 | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x80E0066);
        SYNC_CHECK(0x80E0066, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E0066);
    }
L_080E0066:;
    /* 080E0066: ldr r0, [r5,#oBattleObject_CollisionDataPtr] */
    r0 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080E0068: ldrh r4, [r0,#oCollisionData_PanelXY] */
    r4 = LD16(r0 + oCollisionData_PanelXY);
    /* 080E006A: ldr r1, off_80E009C // =off_80E00A0 */
    r1 = A_off_80E00A0;
    /* 080E006C: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E006E: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E0070: mov lr, pc */
    lr = 0x80E0074;
    /* 080E0072: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        R4 = r4;
        LR = lr;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80E0074, 0)) {
            RET_MISMATCH(0x80E0074);
        }
    }
    /* 080E0074: ldr r0, [r5,#oBattleObject_CollisionDataPtr] */
    r0 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080E0076: ldrh r0, [r0,#oCollisionData_PanelXY] */
    r0 = LD16(r0 + oCollisionData_PanelXY);
    /* 080E0078: cmp r0, r4 */
    if (r0 == r4) {
        goto L_080E008C;
    }
    /* 080E007A: beq loc_80E008C */
    /* 080E007C: mov r0, #0 */
    r0 = 0;
    /* 080E007E: str r0, [r5,#oBattleObject_ExtraVars+0x10] */
    ST32(r5 + (oBattleObject_ExtraVars + 0x10), r0);
    /* 080E0080: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E0082: cmp r0, #0xc */
    nz = SUBS(r0, 0xC);
    /* 080E0084: beq loc_80E008C */
    if (COND_EQ) {
        goto L_080E008C;
    }
    /* 080E0086: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 080E0088: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80E008C | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x80E008C);
        SYNC_CHECK(0x80E008C, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E008C);
    }
L_080E008C:;
    /* 080E008C: ldr r2, [r5,#oBattleObject_CollisionDataPtr] */
    r2 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080E008E: ldrb r0, [r2,#oCollisionData_PanelX] */
    r0 = LD8(r2 + oCollisionData_PanelX);
    /* 080E0090: ldrb r1, [r2,#oCollisionData_PanelY] */
    r1 = LD8(r2 + oCollisionData_PanelY);
    /* 080E0092: bl object_highlightPanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80E0096 | 1u;
        CALL_LEAF(object_highlightPanel, 0x80E0096);
        SYNC_CHECK(0x80E0096, R4, R5, R7);
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E0096);
    }
    /* 080E0096: bl object_presentCollisionData */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80E009A | 1u;
        CALL_LEAF(object_presentCollisionData, 0x80E009A);
        SYNC_CHECK(0x80E009A, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E009A);
    }
    /* 080E009A: pop {r4,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r3,
 * r4, r5, r6, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_updateObjectState_typed(u32 a3, u32 a4, u32 battle_object_pointer, u32 a6, u32 a8, u32 a9, u32 a11,
                                          u32 a12) {
    R3 = a3;
    R4 = a4;
    R5 = battle_object_pointer;
    R6 = a6;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battle_updateObjectState);
    LR = return_address;
    return R0;
}

/*
 * battle_updateObjectState(r3 = a3, r4 = a4, r5 = battle_object_pointer, r6 = a6, r8 = a8, r9 = a9, r11 = a11,
 * r12 = a12) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_updateObjectState(void) {
    R0 = battle_updateObjectState_typed(R3, R4, R5, R6, R8, R9, R11, R12);
    return DONE;
}

/* ── object_flyInLandingPhase ── */
/*
 * object_flyInLandingPhase: Battle-object phase that flies the object in sideways while descending, then lands
 * on its panel and picks the next action from a panel check.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E00B0-080E0118 THUMB, bn6f asm31.s:93836). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_flyInLandingPhase_typed) */
static Next L_object_flyInLandingPhase(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E00B0:;
    /* 080E00B0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E00B2: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E00B4: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E00CE;
    }
    /* 080E00B6: bne loc_80E00CE */
    /* 080E00B8: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E00BC | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80E00BC, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E00BC);
    }
    /* 080E00BC: ldr r1, dword_80E0390 // =0x40000 */
    r1 = 0x40000;
    /* 080E00BE: mul r0, r1 */
    r0 = r0 * r1;
    /* 080E00C0: str r0, [r5,#oBattleObject_XVelocity] */
    ST32(r5 + oBattleObject_XVelocity, r0);
    /* 080E00C2: ldr r1, dword_80E0394 // =0xfff80000 */
    r1 = 0xFFF80000;
    /* 080E00C4: str r1, [r5,#oBattleObject_ZVelocity] */
    ST32(r5 + oBattleObject_ZVelocity, r1);
    /* 080E00C6: mov r0, #0x14 */
    r0 = 0x14;
    /* 080E00C8: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E00CA: mov r0, #4 */
    r0 = 4;
    /* 080E00CC: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080E00CE:;
    /* 080E00CE: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E00D0: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E00D2: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E00D4: bgt loc_80E0106 */
    if (COND_GT) {
        goto L_080E0106;
    }
    /* 080E00D6: mov r0, #0 */
    r0 = 0;
    /* 080E00D8: str r0, [r5,#oBattleObject_Z] */
    ST32(r5 + oBattleObject_Z, r0);
    /* 080E00DA: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 080E00DC: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80E00E0 | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x80E00E0);
        SYNC_CHECK(0x80E00E0, R5);
        lr = LR;
        RET_ASSERT(0x80E00E0);
    }
    /* 080E00E0: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080E00E2: str r0, [r5,#oBattleObject_ExtraVars+8] */
    ST32(r5 + (oBattleObject_ExtraVars + 8), r0);
    /* 080E00E4: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080E00E6: str r1, [r5,#oBattleObject_ExtraVars+0xc] */
    ST32(r5 + (oBattleObject_ExtraVars + 0xC), r1);
    /* 080E00E8: mov r0, #0 */
    r0 = 0;
    /* 080E00EA: str r0, [r5,#oBattleObject_ExtraVars+0x18] */
    ST32(r5 + (oBattleObject_ExtraVars + 0x18), r0);
    /* 080E00EC: str r0, [r5,#oBattleObject_ExtraVars+0x1c] */
    ST32(r5 + (oBattleObject_ExtraVars + 0x1C), r0);
    /* 080E00EE: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080E00F0: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080E00F2: bl battle_checkPanelForOpposingObject_80E02AC */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80E00F6 | 1u;
        CALL_LEAF(battle_checkPanelForOpposingObject_80E02AC, 0x80E00F6);
        SYNC_CHECK(0x80E00F6, R5);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E00F6);
    }
    /* 080E00F6: mov r1, #4 */
    r1 = 4;
    /* 080E00F8: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E00FE;
    }
    /* 080E00FA: beq loc_80E00FE */
    /* 080E00FC: mov r1, #8 */
    r1 = 8;
L_080E00FE:;
    /* 080E00FE: strb r1, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r1);
    /* 080E0100: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E0102: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080E0104: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080E0106:;
    /* 080E0106: ldr r0, [r5,#oBattleObject_X] */
    r0 = LD32(r5 + oBattleObject_X);
    /* 080E0108: ldr r1, [r5,#oBattleObject_XVelocity] */
    r1 = LD32(r5 + oBattleObject_XVelocity);
    /* 080E010A: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080E010C: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080E010E: ldr r0, [r5,#oBattleObject_Z] */
    r0 = LD32(r5 + oBattleObject_Z);
    /* 080E0110: ldr r1, [r5,#oBattleObject_ZVelocity] */
    r1 = LD32(r5 + oBattleObject_ZVelocity);
    /* 080E0112: add r0, r0, r1 */
    r0 = ADDS(r0, r1);
    nz = r0;
    /* 080E0114: str r0, [r5,#oBattleObject_Z] */
    ST32(r5 + oBattleObject_Z, r0);
    /* 080E0116: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_flyInLandingPhase_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_object_flyInLandingPhase);
    LR = return_address;
    return R0;
}

/*
 * object_flyInLandingPhase(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4
 * r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next object_flyInLandingPhase(void) {
    R0 = object_flyInLandingPhase_typed(R5);
    return DONE;
}

/* ── battleObject_slideToNextPanel_80E0118 ── */
/*
 * battleObject_slideToNextPanel_80E0118: Proposed name: battleObject_slideToNextPanel_80E0118. Slides a battle
 * object one panel at a time toward a target panel, lerping its position over six frames and keeping its
 * collision panels in sync. It ends when the target is reached, or aborts when the current panel is solid or
 * the new position is invalid.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E0118-080E01EE THUMB, bn6f asm31.s:93894). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_slideToNextPanel_80E0118_typed) */
static Next L_battleObject_slideToNextPanel_80E0118(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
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
L_080E0118:;
    /* 080E0118: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 080E011A: ldr r2, [r5,#oBattleObject_CollisionDataPtr] */
    r2 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080E011C: ldrb r0, [r2,#oCollisionData_PanelX] */
    r0 = LD8(r2 + oCollisionData_PanelX);
    /* 080E011E: ldrb r1, [r2,#oCollisionData_PanelY] */
    r1 = LD8(r2 + oCollisionData_PanelY);
    /* 080E0120: bl object_isPanelSolid */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E0124 | 1u;
        CALL_LEAF(object_isPanelSolid, 0x80E0124);
        SYNC_CHECK(0x80E0124, R5, R6, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E0124);
    }
    /* 080E0124: beq loc_80E01E0 */
    if (COND_EQ) {
        goto L_080E01E0;
    }
    /* 080E0126: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E0128: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E0152;
    }
    /* 080E012A: bne loc_80E0152 */
    /* 080E012C: ldr r0, [r5,#oBattleObject_ExtraVars+0x18] */
    r0 = LD32(r5 + (oBattleObject_ExtraVars + 0x18));
    /* 080E012E: ldr r1, [r5,#oBattleObject_ExtraVars+0x1c] */
    r1 = LD32(r5 + (oBattleObject_ExtraVars + 0x1C));
    /* 080E0130: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_080E013E;
    }
    /* 080E0132: bne loc_80E013E */
    /* 080E0134: bl object_getPanelInFrontOffset */
    {
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E0138 | 1u;
        CALL_LEAF(object_getPanelInFrontOffset, 0x80E0138);
        SYNC_CHECK(0x80E0138, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E0138);
    }
    /* 080E0138: str r2, [r5,#oBattleObject_ExtraVars+0x18] */
    ST32(r5 + (oBattleObject_ExtraVars + 0x18), r2);
    /* 080E013A: str r3, [r5,#oBattleObject_ExtraVars+0x1c] */
    ST32(r5 + (oBattleObject_ExtraVars + 0x1C), r3);
    /* 080E013C: b loc_80E0142 */
    goto L_080E0142;
L_080E013E:;
    /* 080E013E: bl object_getRelativePanelScreenPos_80E0376 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R5, R6, R7) LR = (u32)0x80E0142 | 1u;
        CALL_LEAF(object_getRelativePanelScreenPos_80E0376, 0x80E0142);
        SYNC_CHECK(0x80E0142, R3, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E0142);
    }
L_080E0142:;
    /* 080E0142: str r0, [r5,#oBattleObject_ExtraVars] */
    ST32(r5 + oBattleObject_ExtraVars, r0);
    /* 080E0144: str r1, [r5,#oBattleObject_ExtraVars+4] */
    ST32(r5 + (oBattleObject_ExtraVars + 4), r1);
    /* 080E0146: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E014A | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80E014A);
        SYNC_CHECK(0x80E014A, R5, R6, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E014A);
    }
    /* 080E014A: mov r0, #0 */
    r0 = 0;
    /* 080E014C: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E014E: mov r0, #4 */
    r0 = 4;
    /* 080E0150: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080E0152:;
    /* 080E0152: mov r7, #6 */
    r7 = 6;
    /* 080E0154: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E0156: add r0, #1 */
    r0 = r0 + 1;
    /* 080E0158: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E015A: lsr r1, r7, #1 */
    r1 = (r7 >> 1);
    /* 080E015C: cmp r0, r1 */
    if (r0 != r1) {
        goto L_080E0172;
    }
    /* 080E015E: bne loc_80E0172 */
    /* 080E0160: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 080E0162: ldr r0, [r5,#oBattleObject_ExtraVars] */
    r0 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080E0164: ldr r1, [r5,#oBattleObject_ExtraVars+4] */
    r1 = LD32(r5 + (oBattleObject_ExtraVars + 4));
    /* 080E0166: bl convertXYToPanelXY_800E258 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E016A | 1u;
        CALL_LEAF(convertXYToPanelXY_800E258, 0x80E016A);
        SYNC_CHECK(0x80E016A, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E016A);
    }
    /* 080E016A: ldr r2, [r5,#oBattleObject_CollisionDataPtr] */
    r2 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080E016C: strb r0, [r2,#oCollisionData_PanelX] */
    ST8(r2 + oCollisionData_PanelX, r0);
    /* 080E016E: strb r1, [r2,#oCollisionData_PanelY] */
    ST8(r2 + oCollisionData_PanelY, r1);
    /* 080E0170: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
L_080E0172:;
    /* 080E0172: cmp r0, r7 */
    if (r0 != r7) {
        goto L_080E01BA;
    }
    /* 080E0174: bne loc_80E01BA */
    /* 080E0176: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080E0178: str r0, [r5,#oBattleObject_ExtraVars+8] */
    ST32(r5 + (oBattleObject_ExtraVars + 8), r0);
    /* 080E017A: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080E017C: str r1, [r5,#oBattleObject_ExtraVars+0xc] */
    ST32(r5 + (oBattleObject_ExtraVars + 0xC), r1);
    /* 080E017E: ldr r0, [r5,#oBattleObject_ExtraVars+0x18] */
    r0 = LD32(r5 + (oBattleObject_ExtraVars + 0x18));
    /* 080E0180: ldr r1, [r5,#oBattleObject_ExtraVars+0x1c] */
    r1 = LD32(r5 + (oBattleObject_ExtraVars + 0x1C));
    /* 080E0182: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_080E0190;
    }
    /* 080E0184: bne loc_80E0190 */
    /* 080E0186: bl object_getPanelInFrontOffset */
    {
        R7 = r7;
        SYNC_SNAP(R5, R6) LR = (u32)0x80E018A | 1u;
        CALL_LEAF(object_getPanelInFrontOffset, 0x80E018A);
        SYNC_CHECK(0x80E018A, R5, R6);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E018A);
    }
    /* 080E018A: str r2, [r5,#oBattleObject_ExtraVars+0x18] */
    ST32(r5 + (oBattleObject_ExtraVars + 0x18), r2);
    /* 080E018C: str r3, [r5,#oBattleObject_ExtraVars+0x1c] */
    ST32(r5 + (oBattleObject_ExtraVars + 0x1C), r3);
    /* 080E018E: b loc_80E0194 */
    goto L_080E0194;
L_080E0190:;
    /* 080E0190: bl object_getRelativePanelScreenPos_80E0376 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R5, R6, R7) LR = (u32)0x80E0194 | 1u;
        CALL_LEAF(object_getRelativePanelScreenPos_80E0376, 0x80E0194);
        SYNC_CHECK(0x80E0194, R3, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E0194);
    }
L_080E0194:;
    /* 080E0194: str r0, [r5,#oBattleObject_ExtraVars] */
    ST32(r5 + oBattleObject_ExtraVars, r0);
    /* 080E0196: str r1, [r5,#oBattleObject_ExtraVars+4] */
    ST32(r5 + (oBattleObject_ExtraVars + 4), r1);
    /* 080E0198: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E019C | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80E019C);
        SYNC_CHECK(0x80E019C, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80E019C);
    }
    /* 080E019C: mov r0, #0 */
    r0 = 0;
    /* 080E019E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E01A0: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080E01A2: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080E01A4: bl battle_checkPanelForOpposingObject_80E02AC */
    {
        R0 = r0;
        R1 = r1;
        R7 = r7;
        SYNC_SNAP(R5, R6) LR = (u32)0x80E01A8 | 1u;
        CALL_LEAF(battle_checkPanelForOpposingObject_80E02AC, 0x80E01A8);
        SYNC_CHECK(0x80E01A8, R5, R6);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E01A8);
    }
    /* 080E01A8: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E01BA;
    }
    /* 080E01AA: beq loc_80E01BA */
    /* 080E01AC: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R3, R5, R6, R7) LR = (u32)0x80E01B0 | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80E01B0);
        SYNC_CHECK(0x80E01B0, R3, R5, R6, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E01B0);
    }
    /* 080E01B0: mov r0, #8 */
    r0 = 8;
    /* 080E01B2: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E01B4: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E01B6: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080E01B8: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
L_080E01BA:;
    /* 080E01BA: ldr r0, [r5,#oBattleObject_ExtraVars+8] */
    r0 = LD32(r5 + (oBattleObject_ExtraVars + 8));
    /* 080E01BC: ldr r1, [r5,#oBattleObject_ExtraVars+0xc] */
    r1 = LD32(r5 + (oBattleObject_ExtraVars + 0xC));
    /* 080E01BE: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R5, R6, R7) LR = (u32)0x80E01C2 | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x80E01C2);
        SYNC_CHECK(0x80E01C2, R3, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E01C2);
    }
    /* 080E01C2: ldr r2, [r5,#oBattleObject_ExtraVars] */
    r2 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080E01C4: ldr r3, [r5,#oBattleObject_ExtraVars+4] */
    r3 = LD32(r5 + (oBattleObject_ExtraVars + 4));
    /* 080E01C6: ldrh r6, [r5,#oBattleObject_Timer] */
    r6 = LD16(r5 + oBattleObject_Timer);
    /* 080E01C8: bl object_lerpCoordinates */
    {
        R2 = r2;
        R3 = r3;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80E01CC | 1u;
        CALL_LEAF(object_lerpCoordinates, 0x80E01CC);
        SYNC_CHECK(0x80E01CC, R5);
        r0 = R0;
        r1 = R1;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E01CC);
    }
    /* 080E01CC: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080E01CE: str r1, [r5,#oBattleObject_YFraction] */
    ST32(r5 + oBattleObject_YFraction, r1);
    /* 080E01D0: bl object_setPanelsFromCoordinates */
    {
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E01D4 | 1u;
        CALL_LEAF(object_setPanelsFromCoordinates, 0x80E01D4);
        SYNC_CHECK(0x80E01D4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E01D4);
    }
    /* 080E01D4: ldr r2, [r5,#oBattleObject_CollisionDataPtr] */
    r2 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080E01D6: ldrb r0, [r2,#oCollisionData_PanelX] */
    r0 = LD8(r2 + oCollisionData_PanelX);
    /* 080E01D8: ldrb r1, [r2,#oCollisionData_PanelY] */
    r1 = LD8(r2 + oCollisionData_PanelY);
    /* 080E01DA: bl object_isValidPanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R3, R5, R6, R7) LR = (u32)0x80E01DE | 1u;
        CALL_LEAF(object_isValidPanel, 0x80E01DE);
        SYNC_CHECK(0x80E01DE, R2, R3, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E01DE);
    }
    /* 080E01DE: bne locret_80E01EC */
    if (COND_NE) {
        goto L_080E01EC;
    }
L_080E01E0:;
    /* 080E01E0: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R5, R6, R7) LR = (u32)0x80E01E4 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80E01E4);
        SYNC_CHECK(0x80E01E4, R2, R3, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E01E4);
    }
    /* 080E01E4: mov r0, #0xc */
    r0 = 0xC;
    /* 080E01E6: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E01E8: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E01EA: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E01EC:;
    /* 080E01EC: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_slideToNextPanel_80E0118_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_slideToNextPanel_80E0118);
    LR = return_address;
    return R0;
}

/*
 * battleObject_slideToNextPanel_80E0118(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battleObject_slideToNextPanel_80E0118(void) {
    R0 = battleObject_slideToNextPanel_80E0118_typed(R5);
    return DONE;
}

/* ── object_updatePanelAction ── */
/*
 * object_updatePanelAction: Per-frame check that selects a battle object's next action (0xC if panel became
 * non-solid, else 4 if battle_checkPanelForOpposingObject_80E02AC returns 0 or ExtraVars+0x10 counter reaches 3); falling into a hole clears
 * collision.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E01EE-080E0226 THUMB, bn6f asm31.s:94003). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_updatePanelAction_typed) */
static Next L_object_updatePanelAction(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E01EE:;
    /* 080E01EE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E01F0: ldr r2, [r5,#oBattleObject_CollisionDataPtr] */
    r2 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080E01F2: ldrb r0, [r2,#oCollisionData_PanelX] */
    r0 = LD8(r2 + oCollisionData_PanelX);
    /* 080E01F4: ldrb r1, [r2,#oCollisionData_PanelY] */
    r1 = LD8(r2 + oCollisionData_PanelY);
    /* 080E01F6: bl object_isPanelSolid */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80E01FA | 1u;
        CALL_LEAF(object_isPanelSolid, 0x80E01FA);
        SYNC_CHECK(0x80E01FA, R5);
        r2 = R2;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E01FA);
    }
    /* 080E01FA: bne loc_80E020A */
    if (COND_NE) {
        goto L_080E020A;
    }
    /* 080E01FC: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x80E0200 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80E0200);
        SYNC_CHECK(0x80E0200, R2, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E0200);
    }
    /* 080E0200: mov r0, #0xc */
    r0 = 0xC;
    /* 080E0202: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E0204: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E0206: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080E0208: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080E020A:;
    /* 080E020A: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080E020C: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080E020E: bl battle_checkPanelForOpposingObject_80E02AC */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80E0212 | 1u;
        CALL_LEAF(battle_checkPanelForOpposingObject_80E02AC, 0x80E0212);
        SYNC_CHECK(0x80E0212, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E0212);
    }
    /* 080E0212: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E021C;
    }
    /* 080E0214: beq loc_80E021C */
    /* 080E0216: ldr r0, [r5,#oBattleObject_ExtraVars+0x10] */
    r0 = LD32(r5 + (oBattleObject_ExtraVars + 0x10));
    /* 080E0218: cmp r0, #3 */
    nz = SUBS(r0, 3);
    /* 080E021A: blt locret_80E0224 */
    if (COND_LT) {
        goto L_080E0224;
    }
L_080E021C:;
    /* 080E021C: mov r0, #4 */
    r0 = 4;
    /* 080E021E: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E0220: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E0222: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E0224:;
    /* 080E0224: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_updatePanelAction_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_object_updatePanelAction);
    LR = return_address;
    return R0;
}

/*
 * object_updatePanelAction(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4
 * r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next object_updatePanelAction(void) {
    R0 = object_updatePanelAction_typed(R5);
    return DONE;
}

/* ── battle_objectStateWait5FramesThenDestroy ── */
/*
 * battle_objectStateWait5FramesThenDestroy: Battle-object state handler: on entry sets anim 1 and a 5-frame
 * timer, then counts down and switches the object to the destroy state when it expires.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E0226-080E0248 THUMB, bn6f asm31.s:94040). Contract: inputs r5 lr; outputs nz c v r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectStateWait5FramesThenDestroy_typed) */
static Next L_battle_objectStateWait5FramesThenDestroy(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E0226:;
    /* 080E0226: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E0228: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E022A: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E023A;
    }
    /* 080E022C: bne loc_80E023A */
    /* 080E022E: mov r0, #1 */
    r0 = 1;
    /* 080E0230: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080E0232: mov r0, #5 */
    r0 = 5;
    /* 080E0234: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E0236: mov r0, #4 */
    r0 = 4;
    /* 080E0238: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080E023A:;
    /* 080E023A: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E023C: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E023E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E0240: bgt locret_80E0246 */
    if (COND_GT) {
        goto L_080E0246;
    }
    /* 080E0242: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080E0244: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080E0246:;
    /* 080E0246: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_objectStateWait5FramesThenDestroy_typed(u32 battle_object_pointer) {
    R5 = battle_object_pointer;
    u32 return_address = LR;
    run(L_battle_objectStateWait5FramesThenDestroy);
    LR = return_address;
    return R0;
}

/*
 * battle_objectStateWait5FramesThenDestroy(r5 = battle_object_pointer) -> r0. The other results its contract
 * lists (nz c v) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_objectStateWait5FramesThenDestroy(void) {
    R0 = battle_objectStateWait5FramesThenDestroy_typed(R5);
    return DONE;
}

/* ── battleObject_spawnTypeThreeAndInit_80E0248 ── */
/*
 * battleObject_spawnTypeThreeAndInit_80E0248: Proposed name: battleObject_spawnTypeThreeAndInit_80E0248. Spawns
 * a type 3 battle object with the fixed id 0xd4 through object_spawnType3, and if the spawn succeeded, runs
 * BasicBattleObjectInitialize on the new object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E0248-080E025E THUMB, bn6f asm31.s:94065). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs nz c v r0 r1
 * r2 r3 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_spawnTypeThreeAndInit_80E0248_typed) */
static Next L_battleObject_spawnTypeThreeAndInit_80E0248(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E0248: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E024A: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080E024C: mov r0, #0xd4 */
    r0 = 0xD4;
    /* 080E024E: bl object_spawnType3 */
    {
        R0 = r0;
        LR = (u32)0x80E0252 | 1u;
        CALL_LEAF(object_spawnType3, 0x80E0252);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E0252);
    }
    /* 080E0252: mov r0, r5 */
    r0 = ADDS(r5, 0);
    nz = r0;
    /* 080E0254: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080E0256: beq locret_80E025C */
    if (COND_EQ) {
        goto L_080E025C;
    }
    /* 080E0258: bl BasicBattleObjectInitialize */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R5 = r5;
        LR = (u32)0x80E025C | 1u;
        CALL_LEAF(BasicBattleObjectInitialize, 0x80E025C);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E025C);
    }
L_080E025C:;
    /* 080E025C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r5, r6, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_spawnTypeThreeAndInit_80E0248_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battleObject_spawnTypeThreeAndInit_80E0248);
    LR = return_address;
    return R0;
}

/*
 * battleObject_spawnTypeThreeAndInit_80E0248(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6) ->
 * r0. The other results its contract lists (nz c v r1 r2 r3 r5 r6 r7 lr) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_spawnTypeThreeAndInit_80E0248(void) {
    R0 = battleObject_spawnTypeThreeAndInit_80E0248_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── battle_spawnType3AtFirstPanelAhead_80E025E ── */
/*
 * battle_spawnType3AtFirstPanelAhead_80E025E: Proposed name: ai_beastSpFireAtFirstFrontPanel_80E025E. Finds the first valid panel in front of
 * a Beast PET along its row and runs the follow-up attack on it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E025E-080E02AC THUMB, bn6f asm31.s:94081). Contract: inputs r0 r1 r2 r4 r5 r6 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E025E_typed) */
static Next L_battle_spawnType3AtFirstPanelAhead_80E025E(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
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
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E025E:;
    /* 080E025E: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080E0260: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 080E0262: str r0, [sp] */
    ST32(SP, r0);
    /* 080E0264: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 080E0266: str r2, [sp,#8] */
    ST32(SP + 8, r2);
    /* 080E0268: str r4, [sp,#0xc] */
    ST32(SP + 0xC, r4);
    /* 080E026A: str r6, [sp,#0x10] */
    ST32(SP + 0x10, r6);
    /* 080E026C: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6) LR = (u32)0x80E0270 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80E0270, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E0270);
    }
    /* 080E0270: mov r4, r0 */
    r4 = r0;
    /* 080E0272: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 080E0274: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
    /* 080E0276: ldrb r3, [r5,#oBattleObject_Alliance] */
    r3 = LD8(r5 + oBattleObject_Alliance);
    /* 080E0278: lsl r3, r3, #3 */
    r3 = (r3 << 3);
    /* 080E027A: ldr r2, off_80E0298 // =byte_80E029C */
    r2 = A_byte_80E029C;
    /* 080E027C: add r3, r3, r2 */
    r3 = r3 + r2;
    /* 080E027E: ldr r2, [r3] */
    r2 = LD32(r3);
    /* 080E0280: ldr r3, [r3,#4] */
    r3 = LD32(r3 + 4);
    /* 080E0282: bl object_getFirstPanelInDirectionFiltered */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6) LR = (u32)0x80E0286 | 1u;
        CALL_LEAF(object_getFirstPanelInDirectionFiltered, 0x80E0286);
        SYNC_CHECK(0x80E0286, R5, R6);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E0286);
    }
    /* 080E0286: tst r0, r0 */
    nz = r0 & r0;
    /* 080E0288: beq loc_80E0294 */
    if (COND_EQ) {
        goto L_080E0294;
    }
    /* 080E028A: ldr r2, [sp,#8] */
    r2 = LD32(SP + 8);
    /* 080E028C: ldr r4, [sp,#0xc] */
    r4 = LD32(SP + 0xC);
    /* 080E028E: ldr r6, [sp,#0x10] */
    r6 = LD32(SP + 0x10);
    /* 080E0290: bl battleObject_spawnTypeThreeAndInit_80E0248 */
    {
        R2 = r2;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5) LR = (u32)0x80E0294 | 1u;
        CALL_LEAF(battleObject_spawnTypeThreeAndInit_80E0248, 0x80E0294);
        SYNC_CHECK(0x80E0294, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E0294);
    }
L_080E0294:;
    /* 080E0294: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 080E0296: pop {r4,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r4, r5, r6, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
u32 sub_80E025E_typed(u32 a0, u32 a1, u32 a2, u32 a4, u32 a5, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_spawnType3AtFirstPanelAhead_80E025E);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnType3AtFirstPanelAhead_80E025E(r0 = a0, r1 = a1, r2 = a2, r4 = a4, r5 = a5, r6 = a6) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnType3AtFirstPanelAhead_80E025E(void) {
    R0 = sub_80E025E_typed(R0, R1, R2, R4, R5, R6);
    return DONE;
}

/* ── battle_checkPanelForOpposingObject_80E02AC ── */
/*
 * battle_checkPanelForOpposingObject_80E02AC: Proposed name: object_checkPanelOpposingTargetValid_80E02AC. Checks whether a panel holds a
 * valid opposing-side object that the battle object can target, returning 1 if so.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E02AC-080E02F4 THUMB, bn6f asm31.s:94120). Contract: inputs r0 r1 r5 r10 lr; outputs c v r0 r1 r2 r3 r4
 * r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E02AC_typed) */
static Next L_battle_checkPanelForOpposingObject_80E02AC(void) {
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
    /* 080E02AC: push {r5-r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E02AE: mov r6, r0 */
    r6 = r0;
    /* 080E02B0: mov r7, r1 */
    r7 = r1;
    /* 080E02B2: bl object_getPanelParameters */
    {
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E02B6 | 1u;
        CALL_LEAF(object_getPanelParameters, 0x80E02B6);
        SYNC_CHECK(0x80E02B6, R5, R6, R7);
        r0 = R0;
        r3 = R3;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80E02B6);
    }
    /* 080E02B6: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080E02B8: lsl r1, r1, #2 */
    {
        u32 t = (r1 << 2);
        c = ((r1 >> 30) & 1);
        r1 = t;
    }
    /* 080E02BA: ldr r2, off_80E02E8 // =byte_80E02EC */
    r2 = A_byte_80E02EC;
    /* 080E02BC: ldr r1, [r2,r1] */
    r1 = LD32(r2 + r1);
    /* 080E02BE: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_080E02E2;
    }
    /* 080E02C0: beq loc_80E02E2 */
    /* 080E02C2: mov r0, r6 */
    r0 = r6;
    /* 080E02C4: mov r1, r7 */
    r1 = r7;
    /* 080E02C6: ldrb r2, [r5,#oBattleObject_Alliance] */
    r2 = LD8(r5 + oBattleObject_Alliance);
    /* 080E02C8: mov r3, #1 */
    r3 = 1;
    /* 080E02CA: eor r2, r3 */
    r2 = r2 ^ r3;
    /* 080E02CC: bl battle_findStateEntryByTagBytes_800AE54 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80E02D0 | 1u;
        CALL_LEAF(battle_findStateEntryByTagBytes_800AE54, 0x80E02D0);
        SYNC_CHECK(0x80E02D0, R5);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E02D0);
    }
    /* 080E02D0: mov r5, r0 */
    r5 = ADDS(r0, 0);
    nz = r5;
    /* 080E02D2: beq loc_80E02E2 */
    if (COND_EQ) {
        goto L_080E02E2;
    }
    /* 080E02D4: bl object_getFlag // () -> int */
    {
        R5 = r5;
        SYNC_SNAP(R2, R3, R6, R7) LR = (u32)0x80E02D8 | 1u;
        CALL_LEAF(object_getFlag, 0x80E02D8);
        SYNC_CHECK(0x80E02D8, R2, R3, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E02D8);
    }
    /* 080E02D8: mov r1, #6 */
    r1 = 6;
    /* 080E02DA: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_080E02E2;
    }
    /* 080E02DC: bne loc_80E02E2 */
    /* 080E02DE: mov r0, #1 */
    r0 = 1;
    /* 080E02E0: pop {r5-r7,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
L_080E02E2:;
    /* 080E02E2: mov r0, #0 */
    r0 = 0;
    /* 080E02E4: pop {r5-r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E02AC_typed(u32 a0, u32 a1, u32 a5) {
    R0 = a0;
    R1 = a1;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_checkPanelForOpposingObject_80E02AC);
    LR = return_address;
    return R0;
}

/*
 * battle_checkPanelForOpposingObject_80E02AC(r0 = a0, r1 = a1, r5 = a5) -> r0. The other results its contract lists (c v r1 r2 r3 r4 r5 r6 r7
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_checkPanelForOpposingObject_80E02AC(void) {
    R0 = sub_80E02AC_typed(R0, R1, R5);
    return DONE;
}

/* ── object_getPanelInFrontOffset ── */
/*
 * object_getPanelInFrontOffset: Finds a valid panel just in front of the battle object (same row, else one row
 * up or down) and returns its screen position plus the facing and the vertical offset used.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E02F4-080E0348 THUMB, bn6f asm31.s:94160). Contract: inputs r5 r10 lr; outputs r0 r1 r2 r3 r4 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_getPanelInFrontOffset_typed) */
static Next L_object_getPanelInFrontOffset(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 080E02F4: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E02F6: mov r4, #0 */
    r4 = 0;
    /* 080E02F8: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80E02FC | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80E02FC, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E02FC);
    }
    /* 080E02FC: ldrb r1, [r5,#oBattleObject_PanelX] */
    r1 = LD8(r5 + oBattleObject_PanelX);
    /* 080E02FE: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080E0300: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080E0302: mov r6, r0 */
    r6 = r0;
    /* 080E0304: mov r7, r1 */
    r7 = r1;
    /* 080E0306: bl battle_checkPanelForOpposingObject_80E02AC */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80E030A | 1u;
        CALL_LEAF(battle_checkPanelForOpposingObject_80E02AC, 0x80E030A);
        SYNC_CHECK(0x80E030A, R5);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E030A);
    }
    /* 080E030A: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E0332;
    }
    /* 080E030C: bne loc_80E0332 */
    /* 080E030E: mov r0, r6 */
    r0 = r6;
    /* 080E0310: sub r1, r7, #1 */
    r1 = r7 - 1;
    /* 080E0312: bl battle_checkPanelForOpposingObject_80E02AC */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E0316 | 1u;
        CALL_LEAF(battle_checkPanelForOpposingObject_80E02AC, 0x80E0316);
        SYNC_CHECK(0x80E0316, R4, R5, R6, R7);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E0316);
    }
    /* 080E0316: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E0322;
    }
    /* 080E0318: beq loc_80E0322 */
    /* 080E031A: mov r4, #1 */
    r4 = 1;
    /* 080E031C: neg r4, r4 */
    r4 = 0 - r4;
    /* 080E031E: sub r7, #1 */
    r7 = r7 - 1;
    /* 080E0320: b loc_80E0332 */
    goto L_080E0332;
L_080E0322:;
    /* 080E0322: mov r0, r6 */
    r0 = r6;
    /* 080E0324: add r1, r7, #1 */
    r1 = r7 + 1;
    /* 080E0326: bl battle_checkPanelForOpposingObject_80E02AC */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E032A | 1u;
        CALL_LEAF(battle_checkPanelForOpposingObject_80E02AC, 0x80E032A);
        SYNC_CHECK(0x80E032A, R4, R5, R6, R7);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E032A);
    }
    /* 080E032A: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E0332;
    }
    /* 080E032C: beq loc_80E0332 */
    /* 080E032E: add r7, #1 */
    r7 = r7 + 1;
    /* 080E0330: mov r4, #1 */
    r4 = 1;
L_080E0332:;
    /* 080E0332: mov r0, r6 */
    r0 = r6;
    /* 080E0334: mov r1, r7 */
    r1 = r7;
    /* 080E0336: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80E033A | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x80E033A);
        SYNC_CHECK(0x80E033A, R3, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E033A);
    }
    /* 080E033A: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080E033C: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80E0340 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80E0340, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E0340);
    }
    /* 080E0340: mov r2, r0 */
    r2 = r0;
    /* 080E0342: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080E0344: mov r3, r4 */
    r3 = r4;
    /* 080E0346: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_getPanelInFrontOffset_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_object_getPanelInFrontOffset);
    LR = return_address;
    return R0;
}

/*
 * object_getPanelInFrontOffset(r5 = battle_object) -> r0. The other results its contract lists (r1 r2 r3 r4 r5
 * r6 r7) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next object_getPanelInFrontOffset(void) {
    R0 = object_getPanelInFrontOffset_typed(R5);
    return DONE;
}

/* ── object_lerpCoordinates ── */
/*
 * object_lerpCoordinates: Linearly interpolates a battle object's X/Y between a start and target point by
 * Timer/Duration, used for gliding across panels.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E0348-080E0376 THUMB, bn6f asm31.s:94206). Contract: inputs r0 r1 r2 r3 r6 r7 lr; outputs r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_lerpCoordinates_typed) */
static Next L_object_lerpCoordinates(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r6 = R6, r7 = R7, lr = LR;
    /* 080E0348: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E034A: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080E034C: sub r2, r2, r0 */
    r2 = r2 - r0;
    /* 080E034E: sub r3, r3, r1 */
    r3 = r3 - r1;
    /* 080E0350: mul r2, r6 */
    r2 = r2 * r6;
    /* 080E0352: mul r3, r6 */
    r3 = r3 * r6;
    /* 080E0354: push {r3} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r3);
    }
    /* 080E0356: mov r0, r2 */
    r0 = r2;
    /* 080E0358: mov r1, r7 */
    r1 = r7;
    /* 080E035A: svc 6 */
    SWI(6);
    /* 080E035C: pop {r3} */
    {
        u32 a = SP;
        r3 = LD32(a);
        SP = a + 4;
    }
    /* 080E035E: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 080E0360: mov r0, r3 */
    r0 = r3;
    /* 080E0362: mov r1, r7 */
    r1 = r7;
    /* 080E0364: svc 6 */
    SWI(6);
    /* 080E0366: mov r1, r0 */
    r1 = r0;
    /* 080E0368: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 080E036A: mov r2, r0 */
    r2 = r0;
    /* 080E036C: mov r3, r1 */
    r3 = r1;
    /* 080E036E: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080E0370: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 080E0372: add r1, r1, r3 */
    r1 = r1 + r3;
    /* 080E0374: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_lerpCoordinates_typed(u32 startx, u32 starty, u32 targetx, u32 targety, u32 progress_timer,
                                        u32 total_duration) {
    R0 = startx;
    R1 = starty;
    R2 = targetx;
    R3 = targety;
    R6 = progress_timer;
    R7 = total_duration;
    u32 return_address = LR;
    run(L_object_lerpCoordinates);
    LR = return_address;
    return R0;
}

/*
 * object_lerpCoordinates(r0 = startx, r1 = starty, r2 = targetx, r3 = targety, r6 = progress_timer, r7 =
 * total_duration) -> r0. The other results its contract lists (r1) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_lerpCoordinates(void) {
    R0 = object_lerpCoordinates_typed(R0, R1, R2, R3, R6, R7);
    return DONE;
}

/* ── object_getRelativePanelScreenPos_80E0376 ── */
/*
 * object_getRelativePanelScreenPos_80E0376: Proposed name: object_getRelativePanelScreenPos_80E0376. Takes a
 * panel column and row relative to the battle object, adds the object's own PanelX and PanelY to them, and
 * returns the screen coordinates for that panel through object_getCoordinatesForPanels.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E0376-080E0548 THUMB, bn6f asm31.s:94235). Contract: inputs r0 r1 r5 lr; outputs r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_getRelativePanelScreenPos_80E0376_typed) */
static Next L_object_getRelativePanelScreenPos_80E0376(void) {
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
    /* 080E0376: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E0378: ldrb r2, [r5,#oBattleObject_PanelX] */
    r2 = LD8(r5 + oBattleObject_PanelX);
    /* 080E037A: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 080E037C: ldrb r2, [r5,#oBattleObject_PanelY] */
    r2 = LD8(r5 + oBattleObject_PanelY);
    /* 080E037E: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 080E0380: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80E0384 | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x80E0384);
        SYNC_CHECK(0x80E0384, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E0384);
    }
    /* 080E0384: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_getRelativePanelScreenPos_80E0376_typed(u32 a0, u32 a1, u32 a5) {
    R0 = a0;
    R1 = a1;
    R5 = a5;
    u32 return_address = LR;
    run(L_object_getRelativePanelScreenPos_80E0376);
    LR = return_address;
    return R0;
}

/*
 * object_getRelativePanelScreenPos_80E0376(r0 = a0, r1 = a1, r5 = a5) -> r0. The other results its contract
 * lists (r1) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next object_getRelativePanelScreenPos_80E0376(void) {
    R0 = object_getRelativePanelScreenPos_80E0376_typed(R0, R1, R5);
    return DONE;
}
