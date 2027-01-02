/*
 * battle/objects/barrier_and_charge.c
 * The barrier around an actor, the charge glow, sparks and the white flash.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x7_80E0AD4 ── */
void init_type_sprite_object(BattleObject *obj);
void update_type_sprite(BattleObject *obj);
void free_battle_object_object_freeMemoryWrapper_8016C9C(BattleObject *object);
u32 battle_get_flags(void);
BattlePauseQuery query_battle_paused(void);
SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);

/* CurState values: byte offsets into the handler table */
enum {
    BATTLE_FLAG_HOLD_SPRITE_WHEN_PAUSED = 1 /* battle flags bit 0 */
};

/* Per-frame entry of battle sprite object type 0x7: dispatch on the current state,
 * then update the sprite unless the battle is paused and flag bit 0 is set. */
static void update_sprite_object_type7(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_type_sprite_object(object);
        break;
    case CUR_STATE_UPDATE:
        update_type_sprite(object);
        break;
    case CUR_STATE_DESTROY:
        free_battle_object_object_freeMemoryWrapper_8016C9C(object);
        break;
    default:
        break; /* no handler: the game never uses another state */
    }

    /* skip the sprite update while the battle is paused under flag bit 0 */
    if ((battle_get_flags() & BATTLE_FLAG_HOLD_SPRITE_WHEN_PAUSED) != 0 && query_battle_paused().paused != 0) {
        return;
    }
    /* the values the sprite update only hands back are not used here */
    update_battle_object_sprite_UpdateBattleObjectSprite(object, 0, 0);
}

/* t4_0x7_80E0AD4(r5 = battle object) */
Next t4_0x7_80E0AD4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    update_sprite_object_type7(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_initTypeSpriteObject ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);

InvertResult battle_network_invert(u32 value);
typedef struct {
    u32 result;
    u32 player_side;
} call_battle_networkInvert_result_battle_initTypeSpriteObject;
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline call_battle_networkInvert_result_battle_initTypeSpriteObject
call_battle_networkInvert_battle_initTypeSpriteObject(u32 value) {
    InvertResult result = battle_network_invert(value);
    return (call_battle_networkInvert_result_battle_initTypeSpriteObject){result.result, result.player_side};
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
void set_sprite_cur_frame_flag(ObjectHeader *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_initTypeSpriteObject(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void update_type_sprite(BattleObject *obj);

enum {
    TYPE_SPRITE_LOAD_FLAGS = 0x80,   /* flags passed to the sprite loader */
    OWNER_ACTOR_TYPE_MAY_INVERT = 2, /* owner actor type that may depend on the alliance */
    SOUND_APPEAR = 0x89,             /* appearance sound of most type sprites */
    SOUND_APPEAR_TYPE_SPRITE = 0x12D /* appearance sound of BATTLE_OBJECT_PARAM1_TYPE_SPRITE */
};

/* Set up a battle type-sprite object from the table entry chosen by its Param1,
 * play its appearance sound and run its first update. */
void init_type_sprite_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    const Rec_byte_80E0A14 *type_data = &byte_80E0A14[obj->Param1];
    obj->ExtraWord60 = (uintptr_t)type_data;

    u32 category = type_data->unk_00;
    u32 index = type_data->unk_01;
    load_object_sprite_sprite_load(TYPE_SPRITE_LOAD_FLAGS, category, index, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    u8 animation = type_data->unk_02;
    obj->CurAnim = animation;
    obj->CurAnimCopy = animation;
    set_sprite_animation_sprite_setAnimation(header, animation);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* the palette record address from the sprite update is still passed on to PlaySoundEffect */
    SpriteUpdateResult update = sprite_update_frame(header);
    u32 sound_param = update.palette_record;
    set_sprite_palette(type_data->unk_03, header);

    u32 script_param = type_data->unk_08;
    if (obj->Param1 == BATTLE_OBJECT_PARAM1_TYPE_SPRITE_ALT) {
        /* this type picks the value according to who owns the object */
        AIData *owner_ai = obj->RelatedObject1Ptr->AIDataPtr;
        bool use_timer = true;

        sound_param = owner_ai->ActorType;
        if (sound_param == OWNER_ACTOR_TYPE_MAY_INVERT) {
            sound_param = owner_ai->AIIndex;
            if (sound_param == 0) {
                call_battle_networkInvert_result_battle_initTypeSpriteObject invert =
                    call_battle_networkInvert_battle_initTypeSpriteObject(obj->Alliance);
                sound_param = invert.player_side;
                /* a zero result is itself the value passed on */
                script_param = invert.result;
                use_timer = invert.result != 0;
            }
        }
        if (use_timer) {
            script_param = A_timer_2000000;
        }
    }
    store_script_param(header, script_param);
    set_sprite_cur_frame_flag(header);

    u32 sound = SOUND_APPEAR;
    if (obj->Param1 == BATTLE_OBJECT_PARAM1_TYPE_SPRITE) {
        sound = SOUND_APPEAR_TYPE_SPRITE;
    }
    call_PlaySoundEffect_battle_initTypeSpriteObject(sound, sound_param);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_type_sprite(obj);
}

/* battle_initTypeSpriteObject(r5 = battle object) */
Next battle_initTypeSpriteObject(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    u32 saved_r6 = R6;
    init_type_sprite_object(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_updateTypeSpriteObject_80E0B8C ── */
void nullsub_10_body(void);
/* generated wrapper: nullsub_10 calls its typed function nullsub_10_body directly (C values, no guest registers) */
static inline void call_nullsub_10_battle_updateTypeSpriteObject_80E0B8C(void) {
    nullsub_10_body();
}

BlindLookup look_up_blinded_player(u32 alliance, bool carry, u32 *player_side);
PanelOnGrid panel_on_grid(u32 column, u32 row);
u32 flip_direction(u32 a, u32 b);
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);
IndexedBytePair get_indexed_signed_byte_pair(u32 tableOffset, u32 rowIndex, u32 index, u32 preservedValue);
void process_barrier_on_hit(BattleObject *barrier);
void update_hit_effect(BattleObject *object, u32 sound_param);
void slide_and_free(BattleObject *obj);

enum {
    FOLLOW_NUDGE_PIXELS = 2,   /* subtracted from Y and Z when following */
    ACTION_BARRIER_ON_HIT = 0, /* current action: byte offsets into the handler table */
    ACTION_HIT_EFFECT = 4,
    ACTION_SLIDE_AND_FREE = 8 /* this one also does not follow the related object */
};

/* layouts as this function uses them */
typedef struct {
    u8 pad_00[4];
    u8 Variant;
} TypeSpriteSource; /* Variant selects the arm offset */
typedef struct {
    TypeSpriteSource *Source;
} TypeSpriteVars; /* start of the object's ExtraVars */

static void hide_sprite(ObjectHeader *obj) {
    obj->Flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;
}

static void show_sprite(ObjectHeader *obj) {
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;
}

/* Hide the sprite if the related object is not on a valid panel. */
static void hide_if_off_panel(ObjectHeader *obj, BattleObject *related) {
    if (!panel_on_grid(related->PanelX, related->PanelY).valid) {
        hide_sprite(obj);
    }
    call_nullsub_10_battle_updateTypeSpriteObject_80E0B8C();
}

/* Copy the related object's position, nudged by 2 pixels in Y and Z. */
static void follow_related_object(BattleObject *obj, BattleObject *related) {
    u32 x = related->XCoord;
    u32 y = related->YCoord;
    u32 z = related->ZCoord;

    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;
    obj->Y16 -= FOLLOW_NUDGE_PIXELS;
    obj->Z16 -= FOLLOW_NUDGE_PIXELS;
}

/* Run the handler for the current action. */
static void run_action_handler_battle_updateTypeSpriteObject_80E0B8C(BattleObject *obj, u32 action, u32 z) {
    switch (action) {
    case ACTION_BARRIER_ON_HIT:
        process_barrier_on_hit(obj);
        break;
    case ACTION_HIT_EFFECT:
        update_hit_effect(obj, z);
        break;
    case ACTION_SLIDE_AND_FREE:
        slide_and_free(obj);
        break;
    default: /* no such action in the table */
        break;
    }
}

void update_type_sprite(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;
    u32 player_side = 0; /* reported by the blind lookup, not used here */

    /* Visible only while the blind lookup allows it and the direction angle is nonzero. */
    show_sprite((ObjectHeader *)obj);
    if (look_up_blinded_player(obj->Alliance, false, &player_side).result == 0) {
        hide_sprite((ObjectHeader *)obj);
    } else {
        show_sprite((ObjectHeader *)obj);
        if (obj->DirectionAngle == 0) {
            hide_sprite((ObjectHeader *)obj);
        }
    }
    hide_if_off_panel((ObjectHeader *)obj, related);

    if (obj->CurAction != ACTION_SLIDE_AND_FREE) {
        follow_related_object(obj, related);
    }

    /* Offset the sprite to the related object's arm, mirrored by its facing. */
    u32 flip = flip_direction(related->Alliance, related->DirectionFlip);
    ArmPositionValues arm = lookup_arm_position(related->NameID, (uintptr_t)related);
    u32 variant = ((TypeSpriteVars *)obj->ExtraVars)->Source->Variant;
    IndexedBytePair offset = get_indexed_signed_byte_pair(arm.x, arm.y, variant, arm.unk_04);

    obj->XCoord += (offset.first * flip) << 16;
    u32 z = obj->ZCoord + (offset.second << 16);
    obj->ZCoord = z;

    run_action_handler_battle_updateTypeSpriteObject_80E0B8C(obj, obj->CurAction, z);

    /* The last panel check follows the arm lookup, which can replace the related object. */
    related = (BattleObject *)arm.unk_04;

    /* Re-check visibility after the action. */
    if (look_up_blinded_player(obj->Alliance, false, &player_side).result == 0) {
        hide_sprite((ObjectHeader *)obj);
    } else if (obj->DirectionAngle == 0) {
        hide_sprite((ObjectHeader *)obj);
    }
    hide_if_off_panel((ObjectHeader *)obj, related);
}

/* battle_updateTypeSpriteObject_80E0B8C(r5 = sprite object); r4, r5 and r6 are preserved */
Next battle_updateTypeSpriteObject_80E0B8C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    update_type_sprite(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_processBarrierOnHit ── */
/* Barrier object's CurAction values set here. */
enum { BARRIER_ACTION_BREAK = 4, BARRIER_ACTION_HIT_MODIFIER = 8 };

/* Barrier type that reacts to any hit by recording the hit's modifier. */
#define BARRIER_TYPE_HIT_REACTIVE 0x10

/* The barrier object's extra variables, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u32 *FlagPtr;
    u32 HitModifier;
} BarrierExtraVars;

/* Switch the object to a new action, restarting its phase. */
static void set_barrier_action(BattleObject *object, u32 action) {
    object->CurAction = action;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* After a hit, decide whether the barrier object stays up, breaks, or reacts to the hit.
 * The barrier's state lives in the collision data of the object it protects. */
void process_barrier_on_hit(BattleObject *barrier) {
    BarrierExtraVars *vars = (BarrierExtraVars *)barrier->ExtraVars;

    if (*vars->FlagPtr != 0) {
        BattleObject *owner = barrier->RelatedObject1Ptr;
        CollisionData *collision = owner->CollisionDataPtr;
        u32 barrier_type = collision->Barrier;

        if (barrier_type == BARRIER_TYPE_HIT_REACTIVE) {
            /* Record the hit's modifier in the barrier's extra variables. */
            vars->HitModifier = collision->SavedHitModifier;
            set_barrier_action(barrier, BARRIER_ACTION_HIT_MODIFIER);
            return;
        }

        /* An existing barrier with HP left survives the hit. */
        if (barrier_type != 0 && collision->BarrierHP != 0) {
            return;
        }
    }

    set_barrier_action(barrier, BARRIER_ACTION_BREAK);
}

/* battle_processBarrierOnHit(r5 = barrier object) */
Next battle_processBarrierOnHit(void) {
    process_barrier_on_hit(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_hitEffectUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_battle_hitEffectUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battle_hitEffectUpdate(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_battle_hitEffectUpdate(BattleObject *obj) {
    release_battle_object_memory(obj);
}

enum {
    HIT_EFFECT_PARAM_SPECIAL = 8,        /* Param1 variant that has its own sounds */
    HIT_EFFECT_SE_SPECIAL_SPAWN = 0x124, /* played when the special variant starts */
    HIT_EFFECT_SE_BARRIER = 0x89,        /* played when a barrier takes the hit */
    HIT_EFFECT_SE_BARRIER_SPEC = 0x12D,  /* same, for the special variant */
    HIT_EFFECT_FLAG_BIT = 0x02,          /* object header flag toggled around barrier hits */
    HIT_EFFECT_ANIM_ENDED = 0x80         /* bit of the sprite frame parameters */
};

#define HIT_EFFECT_FLAGS1_NO_BARRIER_BLOCK 0x80000000u

/* Per-frame update of a hit effect.
 * If the target has a barrier with HP left, the effect turns into the barrier-hit
 * animation and restarts. Otherwise it plays out and frees itself.
 * sound_param is only carried along as PlaySoundEffect's second argument. */
void update_hit_effect(BattleObject *object, u32 sound_param) {
    if (object->PhaseInitialized == 0) {
        /* first frame: advance to the next animation */
        u8 anim = object->CurAnim;
        object->CurAnim = anim + 1;

        if (object->Param1 == HIT_EFFECT_PARAM_SPECIAL) {
            sound_param = call_PlaySoundEffect_battle_hitEffectUpdate(HIT_EFFECT_SE_SPECIAL_SPAWN, sound_param);
        }

        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    BattleObject *target = object->RelatedObject1Ptr;
    CollisionData *collision = target->CollisionDataPtr;

    if (collision->Barrier != 0) {
        if (collision->BarrierHP != 0 && !(collision->ObjectFlags1 & HIT_EFFECT_FLAGS1_NO_BARRIER_BLOCK)) {
            /* barrier holds: go back one animation and restart the effect */
            u8 anim = object->CurAnim;
            object->CurAnim = anim - 1;

            u8 flags = object->Flags;
            object->Flags = flags | HIT_EFFECT_FLAG_BIT;

            u32 sound = HIT_EFFECT_SE_BARRIER;
            if (object->Param1 == HIT_EFFECT_PARAM_SPECIAL) {
                sound = HIT_EFFECT_SE_BARRIER_SPEC;
            }
            call_PlaySoundEffect_battle_hitEffectUpdate(sound, sound_param);

            object->CurAction = 0;
            object->CurPhaseAndPhaseInitialized = 0;
            return;
        }

        /* barrier animation finished: clear the flag bit again */
        if (call_sprite_getFrameParameters_battle_hitEffectUpdate((ObjectHeader *)object) & HIT_EFFECT_ANIM_ENDED) {
            u8 flags = object->Flags;
            object->Flags = flags & ~HIT_EFFECT_FLAG_BIT;
        }
        return;
    }

    /* no barrier: free the effect once its animation ends */
    if (call_sprite_getFrameParameters_battle_hitEffectUpdate((ObjectHeader *)object) & HIT_EFFECT_ANIM_ENDED) {
        /* drop the owner's reference if it still points at this effect */
        u32 *owner_slot = object->ExtraWords64;
        if (*owner_slot == object) {
            *owner_slot = 0;
        }
        call_object_freeMemory_battle_hitEffectUpdate(object);
    }
}

/* Entry point: updates the given effect object; the second value is passed on to PlaySoundEffect. */
Next battle_hitEffectUpdate(void) {
    update_hit_effect(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_slideAndFree ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_slideAndFree(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_slideAndFree(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Slide velocities: 8 pixels per frame horizontally (16.16 fixed point), 2.5 upward. */
#define SLIDE_X_SPEED      0xFFF80000u /* -8.0, multiplied by the front direction */
#define SLIDE_Y_SPEED      0xFFFD8000u /* -2.5 */
#define SLIDE_FRAMES       0x14
#define SLIDE_REVERSE_MASK 0x14 /* bits of ExtraVars+8 that flip the slide direction */

/* First frame of the slide: set the velocity, advance the animation and start the timer. */
static void start_slide_object_slideAndFree(BattleObject *obj) {
    u32 x_velocity = call_object_getFrontDirection_object_slideAndFree(obj) * SLIDE_X_SPEED;

    if (obj->ExtraWord68 & SLIDE_REVERSE_MASK) {
        x_velocity = 0u - x_velocity;
    }

    obj->XVelocity = x_velocity;
    obj->YVelocity = SLIDE_Y_SPEED;
    obj->CurAnim = obj->CurAnim + 1;
    obj->Timer = SLIDE_FRAMES;
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Slide the object off for a few frames, then hide it and free it. */
void slide_and_free(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        start_slide_object_slideAndFree(obj);
    }

    obj->XCoord = obj->XVelocity + obj->XCoord;
    obj->YCoord = obj->YVelocity + obj->YCoord;

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    obj->Flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;

    /* Clear the owner's reference if it still points at this object. */
    u32 *owner_slot = obj->ExtraWords64;
    if (*owner_slot == obj) {
        *owner_slot = 0;
    }

    call_object_freeMemory_object_slideAndFree(obj);
}

/* object_slideAndFree(r5 = battle object) */
Next object_slideAndFree(void) {
    slide_and_free(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnType4Obj7Linked_80E0D98 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    TYPE4_LINKED_CHILD_OBJECT = 7, /* type-4 object that this function spawns */
    CHILD_START_DIRECTION = 1,
};

/* The linked child's result, with everything the spawn itself returned. */

/* Spawn type-4 object #7 as a child of `parent`, facing the same way, and
 * record it in the slot at `owner_slot`.
 * The member names of both result types come from the shared headers. */
LinkedSpawn_sub_80E0D98 spawn_and_link_child(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 *owner_slot) {
    LinkedSpawn_sub_80E0D98 result;

    result.spawned = spawn_type4(TYPE4_LINKED_CHILD_OBJECT, x, y, z, params);
    result.child.object = (uintptr_t)result.spawned.object;
    result.child.start_direction_or_slot_map = result.spawned.list_head_or_slot_map;
    result.child.pause_flag_or_slot_mask = result.spawned.neighbor_or_slot_mask;
    result.child.flag_value = (uintptr_t)result.spawned.object;
    if (result.spawned.object == 0) {
        return result;
    }

    BattleObject *child = result.spawned.object;
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    child->RelatedObject1Ptr = parent;
    /* The child remembers the slot that points at it. */
    child->ExtraWord64 = (uintptr_t)owner_slot;
    *owner_slot = (uintptr_t)result.spawned.object;

    child->Flags |= OBJECT_FLAG_PAUSE_UPDATE;
    child->DirectionAngle = CHILD_START_DIRECTION;

    result.child.start_direction_or_slot_map = CHILD_START_DIRECTION;
    result.child.pause_flag_or_slot_mask = OBJECT_FLAG_PAUSE_UPDATE;
    result.child.flag_value = 1;
    return result;
}

SpawnChildResult_sub_80E0D98 spawn_linked_child_sub_80E0D98(u32 x, u32 y, u32 z, u32 params, BattleObject *parent,
                                                            u32 *owner_slot_addr) {
    return spawn_and_link_child(x, y, z, params, parent, owner_slot_addr).child;
}

Next object_spawnType4Obj7Linked_80E0D98(void) {
    u32 parent = R5;
    LinkedSpawn_sub_80E0D98 result = spawn_and_link_child(R1, R2, R3, R4, G(BattleObject, parent), G(u32, R7));
    R2 = result.child.pause_flag_or_slot_mask;
    R3 = result.spawned.z_or_pool_end;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_setStateIfPresent_80E0DC0 ── */
/* Set the word at offset 8 of the target to 8, if there is a target.
 * Returns the value written, else r1 unchanged (the original leaves r1 alone). */
u32 set_target_field_to_8(Rec_set_target_field_to_8_target *target, u32 r1_unchanged) {
    enum { NEW_VALUE = 8 };

    if (target == 0) {
        return r1_unchanged;
    }

    target->unk_08 = NEW_VALUE;
    return NEW_VALUE;
}

/* battleObject_setStateIfPresent_80E0DC0(r0 = target address or 0) -> r1 */
Next battleObject_setStateIfPresent_80E0DC0(void) {
    R1 = set_target_field_to_8(G(Rec_set_target_field_to_8_target, R0), R1);
    RETURN_TO_CALLER();
}

/* ── battle_clearSubordinateObjectField0C ── */
/* Clear the DirectionAngle byte (offset 0x0C) of a battle object.
 * Returns the zero that was written, which the adapter passes back to the caller. */
u32 clear_subordinate_field_0c(BattleObject *object) {
    object->DirectionAngle = 0;
    return 0;
}

/* battle_clearSubordinateObjectField0C(object) -> returns 0 in the output register */
Next battle_clearSubordinateObjectField0C(void) {
    clear_subordinate_field_0c(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── object_setByte0CTo1_80E0DD0 ── */

/* Mark the object by setting its flag byte at +0x0C. */
void set_object_flag_0c(BattleObject *object) {
    object->DirectionAngle = 1;
}

/* object_setByte0CTo1_80E0DD0(r0 = object) */
Next object_setByte0CTo1_80E0DD0(void) {
    set_object_flag_0c(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── chargeShotChargeObject_80E0DF0 ── */
/* the handlers of off_80E0E04 (typed functions, called directly) */
void charge_shot_charge_object_init(BattleObject *obj);
void charge_shot_charge_object_update(BattleObject *obj_addr);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Calls the handler for the battle object's current state. The handler table at
 * off_80E0E04 holds three words (init, update, freeMemory), indexed by the state byte
 * used as a byte offset. Handlers receive the battle object in r5. */

/* Selectors of off_80E0E04 (a byte offset; the ROM words, in order: 0x080e0e11, 0x080e0e21, 0x08003459). */
static void dispatch_charge_shot_state(BattleObject *chargeObject) {
    u32 state = chargeObject->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        charge_shot_charge_object_init(chargeObject);
        break;
    case CUR_STATE_UPDATE:
        charge_shot_charge_object_update(chargeObject);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(chargeObject);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2001b500) */
        break;
    }
}

Next chargeShotChargeObject_80E0DF0(void) {
    dispatch_charge_shot_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── chargeShotChargeObject_init_80E0E10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void charge_shot_charge_object_update(BattleObject *obj_addr);
/* generated wrapper: chargeShotChargeObject_update_80E0E20 calls its typed function charge_shot_charge_object_update directly (C values, no guest registers) */
static inline void call_chargeShotChargeObject_update_80E0E20(BattleObject *obj_addr) {
    charge_shot_charge_object_update(obj_addr);
}

/* chargeShotChargeObject_init_80E0E10 (080E0E10): mark the object as initialized,
 * set its state to UPDATE, then run the first update step. The update step
 * leaves r5 and r10 as its own results, so this function does not return them. */
void charge_shot_charge_object_init(BattleObject *obj) {
    obj->ExtraWord64 = 1;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    call_chargeShotChargeObject_update_80E0E20(obj);
}

/* r5 = battle object; r5 and r10 come back from the update step. */
Next chargeShotChargeObject_init_80E0E10(void) {
    charge_shot_charge_object_init(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── chargeShotChargeObject_update_80E0E20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 find_player_by_alliance(u32 alliance);
/* generated wrapper: battle_findPlayerByAlliance_800EB6C calls its typed function find_player_by_alliance directly (C values, no guest registers) */
static inline u32 call_battle_findPlayerByAlliance_800EB6C_chargeShotChargeObject_update_80E0E20(u32 alliance) {
    return find_player_by_alliance(alliance);
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline bool call_object_isValidPanel_chargeShotChargeObject_update_80E0E20(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return result.valid == 0;
}

InvertResult battle_network_invert(u32 value);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert(u32 value) {
    return battle_network_invert(value).result;
}

void battle_set_extra_anim_state(u32 requested_state, BattleObject *obj);
/* generated wrapper: battle_setExtraAnimState_80E0F2E calls its typed function battle_set_extra_anim_state directly (C values, no guest registers) */
static inline void call_battle_setExtraAnimState_80E0F2E(u32 requested_state, BattleObject *obj) {
    battle_set_extra_anim_state(requested_state, obj);
}

void play_charge_sounds(BattleObject *object);
/* generated wrapper: battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E calls its typed function play_charge_sounds directly (C values, no guest registers) */
static inline void call_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(BattleObject *object) {
    play_charge_sounds(object);
}

ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
typedef struct {
    u32 x;
    u32 y;
} call_getBattleArmPositionMaybe_8018810_result_chargeShotChargeObject_update_80E0E20;
/* generated wrapper: getBattleArmPositionMaybe_8018810 calls its typed function get_battle_arm_position directly (C values, no guest registers) */
static inline call_getBattleArmPositionMaybe_8018810_result_chargeShotChargeObject_update_80E0E20
call_getBattleArmPositionMaybe_8018810_chargeShotChargeObject_update_80E0E20(u32 r0, u32 pose, u32 facing_a,
                                                                             u32 facing_b) {
    ArmPosition_getBattleArmPositionMaybe_8018810 result = get_battle_arm_position((s32)r0, pose, facing_a, facing_b);
    return (call_getBattleArmPositionMaybe_8018810_result_chargeShotChargeObject_update_80E0E20){result.x, result.y};
}

struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
/* generated wrapper: object_updateSprite calls its typed function update_object_sprite_object_updateSprite directly (C values, no guest registers) */
static inline void call_object_updateSprite_chargeShotChargeObject_update_80E0E20(BattleObject *obj) {
    update_object_sprite_object_updateSprite(obj);
}

enum {
    /* Power attack button value for which the charge skips the side check. */
    PWR_ATK_BUTTON_NO_SIDE_CHECK = 2,
};

/* Shows or hides the object through its header flags. */
static void set_object_visible(ObjectHeader *obj, bool visible) {
    u8 flags = obj->Flags;
    if (visible) {
        flags |= OBJECT_FLAG_VISIBLE;
    } else {
        flags &= ~OBJECT_FLAG_VISIBLE;
    }
    obj->Flags = flags;
}

/* Per-frame update of a charge-shot charge object. Its owner is the battle object
 * that is charging the shot. */
void charge_shot_charge_object_update(BattleObject *obj) {
    BattleObject *owner = obj->RelatedObject1Ptr;

    if (!call_battle_isPaused()) {
        /* Battle is paused: only hide the charge if the power attack button is not held. */
        AIData *ai_data = owner->AIDataPtr;
        if (ai_data->PwrAtkButton == 0) {
            set_object_visible((ObjectHeader *)obj, false);
        }
        return;
    }

    /* The first of the extra words points to a state word. If that is zero, the charge is over. */
    u32 *charge_state_ptr = obj->ExtraWords60;
    if (*charge_state_ptr == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Show the charge, then hide it if the player lookup for the owner's alliance fails,
     * the second extra word is zero, or the owner's panel check fails. */
    set_object_visible((ObjectHeader *)obj, true);
    u32 player = call_battle_findPlayerByAlliance_800EB6C_chargeShotChargeObject_update_80E0E20(owner->Alliance);
    if (player == 0) {
        set_object_visible((ObjectHeader *)obj, false);
    } else {
        set_object_visible((ObjectHeader *)obj, true);
        if (obj->ExtraWord64 == 0) {
            set_object_visible((ObjectHeader *)obj, false);
        } else {
            set_object_visible((ObjectHeader *)obj, true);
            if (call_object_isValidPanel_chargeShotChargeObject_update_80E0E20(owner->PanelX, owner->PanelY)) {
                set_object_visible((ObjectHeader *)obj, false);
            }
        }
    }

    /* The held power attack button also decides whether the charge is shown. */
    AIData *ai_data = owner->AIDataPtr;
    u32 button = ai_data->PwrAtkButton;
    if (button == 0) {
        set_object_visible((ObjectHeader *)obj, false);
    } else if (button != PWR_ATK_BUTTON_NO_SIDE_CHECK) {
        /* Any other button: hide the charge if the inverted alliance is nonzero. */
        if (call_battle_networkInvert(owner->Alliance) != 0) {
            set_object_visible((ObjectHeader *)obj, false);
        }
    }

    call_battle_setExtraAnimState_80E0F2E(button, obj);

    /* Remember the previous charge animation and switch to the current one. */
    obj->ExtraWord78 = obj->ExtraWord74;
    u32 power_state = ai_data->PwrAtkState;
    obj->ExtraWord74 = power_state;
    obj->CurAnim = power_state;
    if (power_state == 0) {
        set_object_visible((ObjectHeader *)obj, false);
    }

    call_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(obj);

    /* Look up the owner's arm offset. It is queried twice; only the second result is used. */
    call_getBattleArmPositionMaybe_8018810_chargeShotChargeObject_update_80E0E20(owner->NameID, 0, owner->Alliance,
                                                                                 owner->DirectionFlip);
    call_getBattleArmPositionMaybe_8018810_result_chargeShotChargeObject_update_80E0E20 arm =
        call_getBattleArmPositionMaybe_8018810_chargeShotChargeObject_update_80E0E20(owner->NameID, 0, owner->Alliance,
                                                                                     owner->DirectionFlip);
    /* The offsets apply to the upper halves of the coordinates. */
    u32 offset_x = arm.x << 16;
    u32 offset_z = arm.y << 16;

    /* Read all three owner coordinates before writing, in case the objects overlap. */
    u32 pos_x = owner->XCoord;
    u32 pos_y = owner->YCoord;
    u32 pos_z = owner->ZCoord;
    obj->XCoord = pos_x + offset_x;
    obj->YCoord = pos_y;
    obj->ZCoord = pos_z + offset_z;

    call_object_updateSprite_chargeShotChargeObject_update_80E0E20(obj);
}

/* chargeShotChargeObject_update_80E0E20: per-frame update of the charge object. */
Next chargeShotChargeObject_update_80E0E20(void) {
    charge_shot_charge_object_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnChargeShotChargeObject_80E0F02 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHARGE_SHOT_EFFECT_INDEX = 8 /* type 4 object: charge shot buildup effect */
};

/* Object-link helper: the new charge object points back to the object that
 * spawned it (related), the caller's slot receives the object pointer, the
 * charge object remembers that slot, and its header gets the pause-update
 * flag. */
static void link_charge_object(BattleObject *object, BattleObject *owner, BattleObject **slot) {
    object->RelatedObject1Ptr = owner;
    *slot = object;
    object->ExtraWord60 = (uintptr_t)slot;
    object->Flags |= OBJECT_FLAG_PAUSE_UPDATE;
}

/* Spawns the charge shot buildup effect and, if the spawn succeeded, links it
 * to its owner and to the owner's slot for it. */
void spawn_charge_shot_charge(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, BattleObject **slot) {
    SpawnedBattleObject spawned = spawn_type4(CHARGE_SHOT_EFFECT_INDEX, x, y, z, params);

    if (spawned.object != NULL) {

        link_charge_object(spawned.object, owner, slot);
    }
}

/* spawnChargeShotChargeObject_80E0F02: spawn position and parameters, the owner
 * (kept across the spawn) and the owner's slot for the charge object */
Next spawnChargeShotChargeObject_80E0F02(void) {
    u32 owner = R5;
    spawn_charge_shot_charge(R1, R2, R3, R4, G(BattleObject, owner), G(BattleObject *, R7));
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── clearField64_80E0F22 ── */
/* Zero the 32-bit field at offset 0x64 of the caller's structure at `obj`. The part does not identify
 * the struct. oBattleState_SpriteRenderFrameCounter is the best match among the structs with a field
 * at 0x64; correct the name if the caller shows a different owner. */
u32 clear_object_field_64(BattleState *obj) {
    const u32 zero = 0;
    obj->SpriteRenderFrameCounter = zero;
    return zero;
}

Next clearField64_80E0F22(void) {
    clear_object_field_64(G(BattleState, R0));
    RETURN_TO_CALLER();
}

/* ── sub_80E0F28 ── */
/* Set the layer priority override of the overworld NPC object to 1.
 * The original returns the stored value in the output register. */
u32 set_npc_layer_priority_override(OverworldNPCObject *npc) {
    const u32 value = 1;
    npc->LayerPriorityOverride = value;
    return value;
}

Next sub_80E0F28(void) {
    set_npc_layer_priority_override(G(OverworldNPCObject, R0));
    RETURN_TO_CALLER();
}

/* ── battle_setExtraAnimState_80E0F2E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_battle_setExtraAnimState_80E0F2E(u32 flags2, u32 category, u32 index,
                                                                              ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline BattleObject *call_sprite_loadAnimationData_battle_setExtraAnimState_80E0F2E(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_setExtraAnimState_80E0F2E(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

enum {
    CHARGE_SPRITE_LOAD_FLAGS = 0x80,
    CHARGE_SPRITE_CATEGORY = 0x14,
    CHARGE_SPRITE_INDEX_REQUEST_ONE = 0x15,   /* used when the requested state is 1 */
    CHARGE_SPRITE_INDEX_REQUEST_OTHER = 0x08, /* used for any other requested state */
    CHARGE_HEADER_STOP_SPRITE_UPDATE = 0x08   /* header flag cleared after a sprite reload */
};

/* battle_setExtraAnimState_80E0F2E: 080E0F2E-080E0F5E THUMB, bn6f asm31.s:92650
 *
 * Picks the object's extra sprite from the requested state and records it. Only
 * when the choice changes, reloads the sprite and animation data without a
 * shadow, clears the cached animation index, and clears the header flag that
 * stops sprite updates.
 */
void battle_set_extra_anim_state(u32 requested_state, BattleObject *obj) {
    u32 new_sprite_index = (requested_state == 1) ? CHARGE_SPRITE_INDEX_REQUEST_ONE : CHARGE_SPRITE_INDEX_REQUEST_OTHER;
    u32 old_sprite_index = obj->ExtraWord6c;

    obj->ExtraWord6c = new_sprite_index;
    if (old_sprite_index == new_sprite_index) {
        return;
    }

    /* Each sprite call hands back the object pointer it was given. */
    obj = call_sprite_load_battle_setExtraAnimState_80E0F2E(CHARGE_SPRITE_LOAD_FLAGS, CHARGE_SPRITE_CATEGORY,
                                                            new_sprite_index, ((ObjectHeader *)obj));
    obj = call_sprite_loadAnimationData_battle_setExtraAnimState_80E0F2E(((ObjectHeader *)obj));
    call_sprite_noShadow_battle_setExtraAnimState_80E0F2E(((ObjectHeader *)obj));

    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    (obj)->Flags &= ~CHARGE_HEADER_STOP_SPRITE_UPDATE;
}

/* battle_setExtraAnimState_80E0F2E(r0 = requested state, r5 = object) */
Next battle_setExtraAnimState_80E0F2E(void) {
    battle_set_extra_anim_state(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InvertResult battle_network_invert(u32 value);
typedef struct {
    u32 result;
    u32 player_side;
} call_battle_networkInvert_result;
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline call_battle_networkInvert_result
call_battle_networkInvert_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(u32 value) {
    InvertResult result = battle_network_invert(value);
    return (call_battle_networkInvert_result){result.result, result.player_side};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(u32 sound_id,
                                                                                                     u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum { POWER_ATTACK_BUTTON_BYPASS_ALLIANCE_CHECK = 2 };

/* Play the buster charge sounds at the start of each charge phase. */
void play_charge_sounds(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    AIData *aiData = related->AIDataPtr;
    u32 powerAttackButton = aiData->PwrAtkButton;
    u32 soundParam = (uintptr_t)aiData;

    /* Other buttons only allow charge sounds on the player's side. */
    if (powerAttackButton != POWER_ATTACK_BUTTON_BYPASS_ALLIANCE_CHECK) {
        call_battle_networkInvert_result alliance =
            call_battle_networkInvert_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(related->Alliance);
        if (alliance.result != 0) {
            return;
        }

        soundParam = alliance.player_side;
    }

    u32 chargePhase = object->ExtraWord74;
    if (chargePhase == 1) {
        if (object->ExtraWord78 == 0) {
            call_PlaySoundEffect_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(SOUND_BUSTER_CHARGE,
                                                                                              soundParam);
        }
    } else if (chargePhase == BATTLE_OBJ_EXTRA_ATTACK_STEP) {
        if (object->ExtraWord78 == 1) {
            call_PlaySoundEffect_battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(SOUND_UNK_72, soundParam);
        }
    }
}

/* inputs: r5 = BattleObject*, r10, lr
 * outputs: r4 r5 r10 (unchanged) */
Next battleObject_chargeShotChargeObject_playChargeSounds_80E0F5E(void) {
    play_charge_sounds(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t4_0x9_80E0FA0 ── */
/* the handlers of off_80E0FB4 (typed functions, called directly) */
u32 spawn_init_sprite_state(BattleObject *object);
void update_action_state(BattleObject *object);
void free_object_memory(BattleObject *object);
/* Per-frame entry of this battle object: run the handler for its current state
 * (spawn/init sprite, action update, or battleObject_freeMemoryTrampoline_80E107C).
 * CurState is stored as a byte offset into the table (0, 4, 8). */
static void run_object_state_t4_0x9_80E0FA0(BattleObject *obj) {
    u8 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        spawn_init_sprite_state(obj);
        break;
    case CUR_STATE_UPDATE:
        update_action_state(obj);
        break;
    case CUR_STATE_DESTROY:
        free_object_memory(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b500) */
        break;
    }
}

/* t4_0x9_80E0FA0(r5 = battle object) */
Next t4_0x9_80E0FA0(void) {
    run_object_state_t4_0x9_80E0FA0(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnInitSpriteState ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void update_action_state(BattleObject *object);

/* Bits 0 and 1 of a battle object's Flags, set on spawn. */
enum { SPAWN_INIT_FLAG_BITS = (1 << 0) | (1 << 1) };

/* sprite_load arguments for the spawned object's sprite: load flags, sprite category and index in it. */
enum {
    SPAWN_SPRITE_LOAD_FLAGS_object_spawnInitSpriteState = 0x80,
    SPAWN_SPRITE_CATEGORY_object_spawnInitSpriteState = 0x10,
    SPAWN_SPRITE_INDEX_object_spawnInitSpriteState = 5
};

/* First-frame setup of a spawned battle object: load its sprite, start animation 1,
 * set priority and facing, then switch the object to its update state and run it once.
 * Returns the object's address. */
u32 spawn_init_sprite_state(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    header->Flags |= SPAWN_INIT_FLAG_BITS;

    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS_object_spawnInitSpriteState,
                                   SPAWN_SPRITE_CATEGORY_object_spawnInitSpriteState,
                                   SPAWN_SPRITE_INDEX_object_spawnInitSpriteState, header);
    set_sprite_shadow_flags(header);

    object->CurAnim = 1;
    set_sprite_animation_sprite_setAnimation(header, 1);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    set_sprite_priority_sprite_setPriority_8002E14(object->DirectionAngle, (ObjectHeader *)object);
    object->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;

    /* Mirror the sprite to match the object's facing. */
    u32 facing_flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(facing_flip, (uintptr_t)object);

    /* Writes the state, action, phase and phase-initialized bytes together. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_action_state(object);
    return (uintptr_t)object;
}

/* object_spawnInitSpriteState(r5 = battle object) */
Next object_spawnInitSpriteState(void) {
    spawn_init_sprite_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_actionStateUpdate ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void apply_throw_physics(BattleObject *object);
u32 tick_blink(BattleObject *object);

/* CurAction is a byte offset into the two-entry handler table */
enum { ACTION_THROW_PHYSICS = 0, ACTION_BLINK = 4 };

/* Per-frame update of an object: run the handler for its current action
 * (thrown-object physics or blink tick), then advance its sprite. */
void update_action_state(BattleObject *object) {
    switch (object->CurAction) {
    case ACTION_THROW_PHYSICS:
        apply_throw_physics(object);
        break;
    case ACTION_BLINK:
        tick_blink(object);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    update_object_sprite_object_updateSprite(object);
}

/* object_actionStateUpdate(r5 = battle object) */
Next object_actionStateUpdate(void) {
    update_action_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectApplyThrowPhysics ── */
/* Downward acceleration applied to a thrown object's Z velocity each frame (-0x3000). */
#define THROW_GRAVITY 0xFFFFD000u

/* CurAction value the object switches to once it falls below the ground. */
#define THROW_LANDED_ACTION 4

/* Advance a thrown object one frame: move along X, apply gravity to the Z
 * velocity, move along Z, and switch to the landed action once below ground. */
void apply_throw_physics(BattleObject *object) {
    /* The header declares X and Z as 16-bit, but the physics step reads and
     * writes the whole 32-bit position word that starts at each of them. */
    u32 *x_position = (u32 *)&object->X;
    u32 *z_position = (u32 *)&object->Z;

    *x_position += object->XVelocity;

    u32 z_velocity = object->ZVelocity + THROW_GRAVITY;
    object->ZVelocity = z_velocity;

    u32 old_z = *z_position;
    u32 new_z = old_z + z_velocity;
    *z_position = new_z;

    /* The original's `bge` also sees the overflow flag of the Z addition, so
     * this tests the sign of the exact (unwrapped) sum, not just of new_z. */
    bool negative = (new_z >> 31) != 0;
    bool overflowed = ((~(old_z ^ z_velocity) & (old_z ^ new_z)) >> 31) != 0;
    if (negative != overflowed) {
        object->CurAction = THROW_LANDED_ACTION;
        /* restart the new action from its first phase, uninitialized */
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_objectApplyThrowPhysics(r5 = battle object) */
Next battle_objectApplyThrowPhysics(void) {
    apply_throw_physics(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_blinkTick ── */
void free_object_memory(BattleObject *object);

enum {
    BLINK_PHASE_BIT = 0x02, /* timer bit that flips visibility every 2 frames */
};

/* One frame of a blinking object: show or hide it according to the timer,
 * then count the timer down and free the object when it reaches zero.
 * Returns the object's address, which the caller keeps using.
 * The header (flags) sits at the start of the battle object. */
u32 tick_blink(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    /* hidden by default, visible during every other 2-frame phase */
    header->Flags &= ~OBJECT_FLAG_VISIBLE;
    if (object->Timer & BLINK_PHASE_BIT) {
        header->Flags |= OBJECT_FLAG_VISIBLE;
    }

    /* a timer already at 0 wraps around and does not count as expired */
    if (--object->Timer == 0) {
        free_object_memory(object);
    }

    return (uintptr_t)object;
}

/* object_blinkTick(object = BattleObject) -> object */
Next object_blinkTick(void) {
    R5 = tick_blink(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_freeMemoryTrampoline_80E107C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80E107C(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Release the memory held by the object (the one in r5). */
void free_object_memory(BattleObject *object) {
    call_object_freeMemory_sub_80E107C(object);
}

/* battleObject_freeMemoryTrampoline_80E107C(r5 = object); r0-r3, r5 and the flags are as object_freeMemory leaves them */
Next battleObject_freeMemoryTrampoline_80E107C(void) {
    free_object_memory(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnVelocityParticle ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object type 4 index of the particle spawned here */
#define VELOCITY_PARTICLE_INDEX 9

/* Spawn a battle particle at (x, y, z) that flies off with the given velocity.
 * It has no Y velocity. Returns the new object, or 0 if none could be spawned. */
u32 spawn_velocity_particle(u32 angle, u32 x, u32 y, u32 z, u32 params, u32 xVelocity, u32 zVelocity) {
    SpawnedBattleObject spawned = spawn_type4(VELOCITY_PARTICLE_INDEX, x, y, z, params);

    if (spawned.object != 0) {
        BattleObject *particle = spawned.object;

        particle->DirectionAngle = angle;
        particle->XVelocity = xVelocity;
        particle->YVelocity = 0;
        particle->ZVelocity = zVelocity;
    }
    return (uintptr_t)spawned.object;
}

/* battle_spawnVelocityParticle(r0 = angle, r1 = x, r2 = y, r3 = z, r4 = spawn params,
 *                              r6 = X velocity, r7 = Z velocity) -> r2 = particle, r5 kept */
Next battle_spawnVelocityParticle(void) {
    u32 callerObject = R5; /* the spawn leaves the new object in r5 */
    R2 = spawn_velocity_particle(R0, R1, R2, R3, R4, R6, R7);
    R5 = callerObject;
    RETURN_TO_CALLER();
}

/* ── t4_0xa_80E10A4 ── */
void flash_palette_object_update(BattleObject *object);
void update_white_flash(BattleObject *object);

/* Param1: the kind of the flash */
enum { FLASH_KIND_PALETTE = 0, FLASH_KIND_WHITE = 1 };

/* Per-frame update of a flash of the screen: Param1 selects its kind. */
static void dispatch_flash_update(BattleObject *object) {
    switch (object->Param1) {
    case FLASH_KIND_PALETTE:
        flash_palette_object_update(object);
        break;
    case FLASH_KIND_WHITE:
        update_white_flash(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* t4_0xa_80E10A4(r5 = battle object) */
Next t4_0xa_80E10A4(void) {
    dispatch_flash_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_flashPaletteObjectUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battle_flashPaletteObjectUpdate(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_flashPaletteObjectUpdate(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);
/* generated wrapper: palette_fillSoftwareSlot_8002378 calls its typed function set_palette_slot directly (C values, no guest registers) */
static inline void call_palette_fillSoftwareSlot_8002378_battle_flashPaletteObjectUpdate(u32 priority, u32 source,
                                                                                         u32 color_count, u32 r3,
                                                                                         u32 palette_ptr) {
    set_palette_slot(G(Palette20097a0, A_ePalette20097a0 + r3 * oPalette20097a0_Size), priority, source, color_count,
                     palette_ptr);
}

PaletteSlot terminate_palette_slot(u32 slotIndex);
/* generated wrapper: Terminate_ePalette20097a0_Transform calls its typed function terminate_palette_slot directly (C values, no guest registers) */
static inline void call_Terminate_ePalette20097a0_Transform_battle_flashPaletteObjectUpdate(u32 slotIndex) {
    terminate_palette_slot(slotIndex);
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_battle_flashPaletteObjectUpdate(BattleObject *obj) {
    release_battle_object_memory(obj);
}

enum {
    FLASH_PALETTE_SLOT = 0x14,     /* software palette slot the flash occupies */
    FLASH_PALETTE_COLOR_COUNT = 9, /* colour count/depth passed to the palette fill */
    FLASH_IGNORE_TIME_STOP = 1,    /* Param3 bit: keep running during time stop */
    FLASH_IGNORE_PAUSE = 2,        /* Param3 bit: keep running during pause and time stop */
    FLASH_BLANK_FRAME_BIT = 4      /* frame counter bit: while set, fill with colour 0 */
};

/* Fill the flash's software palette slot with the given colour source. */
static void fill_flash_palette(u32 flash_color) {
    call_palette_fillSoftwareSlot_8002378_battle_flashPaletteObjectUpdate(0, flash_color, FLASH_PALETTE_COLOR_COUNT,
                                                                          FLASH_PALETTE_SLOT, A_iPalette3001B60);
}

/* True when the object should show a solid flash instead of advancing its timer.
 * FLASH_IGNORE_PAUSE skips the pause/time-stop checks entirely.
 * FLASH_IGNORE_TIME_STOP skips only the time-stop check. */
static bool flash_holds_solid(BattleObject *object) {
    if (object->Param3 & FLASH_IGNORE_PAUSE) {
        return false;
    }
    if (!call_battle_isPaused_battle_flashPaletteObjectUpdate()) {
        return true;
    }
    if (object->Param3 & FLASH_IGNORE_TIME_STOP) {
        return false;
    }
    return !call_battle_isTimeStop_battle_flashPaletteObjectUpdate();
}

void flash_palette_object_update(BattleObject *object) {
    if (flash_holds_solid(object)) {
        fill_flash_palette(0);
        return;
    }

    /* First frame of the effect: load the duration and reset the frame counter. */
    if (object->CurState == CUR_STATE_INITIALIZE) {
        object->Timer2 = object->Param2;
        object->Timer = 0;
        object->CurState = CUR_STATE_UPDATE;
    }

    /* Count down the remaining duration; when it runs out, free the palette slot and the object. */
    s32 remaining = object->Timer2 - 1;
    object->Timer2 = remaining;
    if (remaining < 0) {
        call_Terminate_ePalette20097a0_Transform_battle_flashPaletteObjectUpdate(FLASH_PALETTE_SLOT);
        call_object_freeMemory_battle_flashPaletteObjectUpdate(object);
        return;
    }

    /* Advance the frame counter. While the blank bit is clear, pick the colour from the table
     * indexed by Param4; the other frames fill with colour 0. */
    u16 frame = object->Timer + 1;
    object->Timer = frame;

    u32 flash_color = 0;
    if (!(frame & FLASH_BLANK_FRAME_BIT)) {
        u32 table_offset = object->Param4 << 2;
        flash_color = byte_80E113C[table_offset / sizeof(*byte_80E113C)];
    }
    fill_flash_palette(flash_color);
}

/* Thin adapter: the object pointer arrives in r5 and r10 is always the toolkit. */
Next battle_flashPaletteObjectUpdate(void) {
    flash_palette_object_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_whiteFlashUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battle_whiteFlashUpdate(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_whiteFlashUpdate(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);
/* generated wrapper: palette_fillSoftwareSlot_8002378 calls its typed function set_palette_slot directly (C values, no guest registers) */
static inline void call_palette_fillSoftwareSlot_8002378(u32 priority, u32 source, u32 color_count, u32 r3,
                                                         u32 palette_ptr) {
    set_palette_slot(G(Palette20097a0, A_ePalette20097a0 + r3 * oPalette20097a0_Size), priority, source, color_count,
                     palette_ptr);
}

PaletteSlot terminate_palette_slot(u32 slotIndex);
/* generated wrapper: Terminate_ePalette20097a0_Transform calls its typed function terminate_palette_slot directly (C values, no guest registers) */
static inline void call_Terminate_ePalette20097a0_Transform(u32 slotIndex) {
    terminate_palette_slot(slotIndex);
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_battle_whiteFlashUpdate(BattleObject *obj) {
    release_battle_object_memory(obj);
}

enum {
    /* Param3 bit: the flash keeps running through pause and time stop. */
    WHITE_FLASH_IGNORES_PAUSE = 0x2,

    /* Software palette slots that the flash overrides. */
    WHITE_FLASH_SLOT_A = 0x14,
    WHITE_FLASH_SLOT_B = 0x15,

    /* Arguments of the slot fill: priority, color and color counts. */
    WHITE_FLASH_PRIORITY = 0,
    WHITE_FLASH_COLOR = 0x7FFF,
    WHITE_FLASH_COLOR_COUNT = 0xF,
    SUSPENDED_FLASH_COLOR = 0,
    SUSPENDED_FLASH_COLOR_COUNT = 9
};

/* True if the flash must be hidden (and its timer frozen) because the battle
 * is paused or time is stopped. */
static bool white_flash_is_suspended(BattleObject *object) {
    if (object->Param3 & WHITE_FLASH_IGNORES_PAUSE) {
        return false;
    }
    if (!call_battle_isPaused_battle_whiteFlashUpdate()) {
        return true;
    }
    if (object->Param3 & WHITE_FLASH_IGNORES_PAUSE) {
        return false;
    }
    return !call_battle_isTimeStop_battle_whiteFlashUpdate();
}

/* Per-frame update of the screen's white flash effect object.
 * Param2 holds the flash duration in frames. */
void update_white_flash(BattleObject *object) {
    if (white_flash_is_suspended(object)) {
        /* Refill both slots with color 0 while suspended. */
        call_palette_fillSoftwareSlot_8002378(WHITE_FLASH_PRIORITY, SUSPENDED_FLASH_COLOR, SUSPENDED_FLASH_COLOR_COUNT,
                                              WHITE_FLASH_SLOT_A, A_iPalette3001B60);
        call_palette_fillSoftwareSlot_8002378(WHITE_FLASH_PRIORITY, SUSPENDED_FLASH_COLOR, SUSPENDED_FLASH_COLOR_COUNT,
                                              WHITE_FLASH_SLOT_B, A_iPallete3001750);
        return;
    }

    if (object->CurState == CUR_STATE_INITIALIZE) {
        /* First frame: start the countdown. */
        object->Timer2 = object->Param2;
        object->Timer = 0;
        object->CurState = CUR_STATE_UPDATE;
    }

    s32 frames_left = object->Timer2 - 1;
    object->Timer2 = frames_left;

    if (frames_left >= 0) {
        /* Still flashing: paint both slots white. */
        call_palette_fillSoftwareSlot_8002378(WHITE_FLASH_PRIORITY, WHITE_FLASH_COLOR, WHITE_FLASH_COLOR_COUNT,
                                              WHITE_FLASH_SLOT_A, A_iPalette3001B60);
        call_palette_fillSoftwareSlot_8002378(WHITE_FLASH_PRIORITY, WHITE_FLASH_COLOR, WHITE_FLASH_COLOR_COUNT,
                                              WHITE_FLASH_SLOT_B, A_iPallete3001750);
    } else {
        /* Flash over: drop the palette transforms and free the object. */
        call_Terminate_ePalette20097a0_Transform(WHITE_FLASH_SLOT_A);
        call_Terminate_ePalette20097a0_Transform(WHITE_FLASH_SLOT_B);
        call_object_freeMemory_battle_whiteFlashUpdate(object);
    }
}

/* battle_whiteFlashUpdate(r5 = effect object) */
Next battle_whiteFlashUpdate(void) {
    update_white_flash(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnExtraVarsObject ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* battle_spawnExtraVarsObject (080E11E0): spawn a type-4 object and, if that
 * succeeds, store extra_vars in its ExtraVars field and set the extra-vars
 * bits in its header flags. */

enum {
    EXTRA_VARS_OBJECT_INDEX = 0x0A, /* kind of type-4 object spawned here */
    OBJ_FLAGS_EXTRA_VARS = 0x14
};

/* The values handed back to callers: the pair other code reads, plus the third
 * word that the spawn leaves behind. */

/* On failure the pair is what the spawn left, passed through unchanged; on
 * success it is the object's new flags and the bits that were set. */
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars) {
    SpawnedBattleObject spawned = spawn_type4(EXTRA_VARS_OBJECT_INDEX, x, y, z, params);
    SpawnExtraOutcome out = {{spawned.list_head_or_slot_map, spawned.neighbor_or_slot_mask}, spawned.z_or_pool_end};
    BattleObject *object;
    u8 flags;

    if (spawned.object == 0) { /* spawn failed: nothing to set up */
        return out;
    }

    object = spawned.object;
    object->ExtraWord60 = extra_vars;

    flags = object->Flags | OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    out.pair = (spawn_extra_regs){flags, OBJ_FLAGS_EXTRA_VARS};
    object->Flags = flags;
    return out;
}

spawn_extra_regs spawn_extra_vars_object(u32 x, u32 y, u32 z, u32 params, u32 extra_vars) {
    return spawn_with_extra_vars(x, y, z, params, extra_vars).pair;
}

Next battle_spawnExtraVarsObject(void) {
    u32 entry_r5 = R5;
    SpawnExtraOutcome out = spawn_with_extra_vars(R1, R2, R3, R4, R7);
    R2 = out.pair.added_flags_or_slot_mask;
    R3 = out.third;
    R5 = entry_r5; /* original pops r5 back to its entry value */
    RETURN_TO_CALLER();
}
