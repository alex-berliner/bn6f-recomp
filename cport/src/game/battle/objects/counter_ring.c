/*
 * battle/objects/counter_ring.c
 * The pink ring after a counter hit.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x5e_pinkRingOnCounter_80C4B18 ── */
u32 battle_time_stop_flag(void);
BattlePauseQuery query_battle_paused(void);
SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);
void battle_state_enter_load_sprite(BattleObject *obj);
u32 sub_80C4B84_body(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* t1_0x5e_pinkRingOnCounter_80C4B18: shows the pink ring on the battle object
 * when Mega Man hits a counter. Runs the handler for the object's current
 * state, then animates its sprite unless time is stopped or the battle is
 * paused. */
static void pink_ring_on_counter(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        battle_state_enter_load_sprite(obj);
        break;
    case CUR_STATE_UPDATE:
        sub_80C4B84_body(obj);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }

    /* Do not animate the ring while time is stopped. */
    if (battle_time_stop_flag() != 0) {
        return;
    }

    /* Do not animate the ring while the battle is paused. */
    if (query_battle_paused().paused != 0) {
        return;
    }

    /* The pass-through values only feed scratch results, which are unused. */
    update_battle_object_sprite_UpdateBattleObjectSprite(obj, 0, 0);
}

/* Thin adapter: the battle object stays in place for the caller. */
Next t1_0x5e_pinkRingOnCounter_80C4B18(void) {
    u32 object = R5;
    pink_ring_on_counter(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_stateEnter_loadSprite0x80_80C4B48 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 decide_death_effect_kind(BattleObject *battleObject);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 sub_80C4B84_body(BattleObject *obj);

/* Which sprite this state loads. */
enum {
    SPRITE_LOAD_FLAGS_battle_stateEnter_loadSprite0x80_80C4B48 = 0x80,
    SPRITE_CATEGORY_battle_stateEnter_loadSprite0x80_80C4B48 = 0x14,
    SPRITE_INDEX_battle_stateEnter_loadSprite0x80_80C4B48 = 0x16,
};

/* State entry: load the object's sprite and its animation data, hide the shadow,
 * make the object visible, start the animation chosen by its death effect kind,
 * switch to the update state and run the first refresh. */
void battle_state_enter_load_sprite(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battle_stateEnter_loadSprite0x80_80C4B48,
                                   SPRITE_CATEGORY_battle_stateEnter_loadSprite0x80_80C4B48,
                                   SPRITE_INDEX_battle_stateEnter_loadSprite0x80_80C4B48, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    header->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start the animation picked for this object's death effect. */
    u32 anim_id = decide_death_effect_kind(obj);
    obj->CurAnim = anim_id;
    obj->CurAnimCopy = anim_id;
    set_sprite_animation_sprite_setAnimation(header, anim_id);

    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    sub_80C4B84_body(obj);
}

Next battle_stateEnter_loadSprite0x80_80C4B48(void) {
    /* The original saves r4 on entry and restores it on exit, so it is put back
     * after the callees. */
    u32 saved_r4 = R4;
    battle_state_enter_load_sprite(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_refreshAndMirrorRelated_80C4B84 ── */
/* battleObject_refreshAndMirrorRelated_80C4B84: refresh a battle object – update its animation, alliance gate,
 * mirror related-object state (position, direction/sprite flip), and
 * handle the emotion data before freeing the object. */

enum {
    RELATED_FLAG_HIDES_OBJECT = 0x04, /* object flag of the related object that hides this one */
    EMOTION_KEEPS_OBJECT = 2          /* battle emotion for which the object is not freed yet */
};

u32 decide_death_effect_kind(BattleObject *battleObject);
u32 find_player_by_alliance(u32 alliance);
void nullsub_10_body(void);
u32 object_read_flags(BattleObject *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
BattleEmotion forward_battle_emotion(u32 alliance);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Show the object, then hide it again if the alliance check fails or it has no direction angle. */
static void update_visible_flag(BattleObject *obj) {
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    if (find_player_by_alliance(obj->Alliance) == 0) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    } else {
        obj->Flags |= OBJECT_FLAG_VISIBLE;

        if (obj->DirectionAngle == 0) {
            obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        }
    }
}

/* Mirror the related object's properties into this object. Returns the related object. */
static BattleObject *mirror_related(BattleObject *obj) {
    /* Hide this object if the related object carries the hiding flag. */
    if (object_read_flags(obj->RelatedObject1Ptr) & RELATED_FLAG_HIDES_OBJECT) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    BattleObject *related = obj->RelatedObject1Ptr;

    /* Copy the position. */
    obj->XCoord = related->XCoord;
    obj->YCoord = related->YCoord;
    obj->ZCoord = related->ZCoord;

    obj->DirectionFlip = related->DirectionFlip;

    /* Sync the sprite's horizontal flip. */
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    return related;
}

/* If the emotion data is set, check the player's battle emotion: one emotion keeps the object,
 * any other clears the data. The object is freed unless it was kept. */
static void process_emotion(BattleObject *obj) {
    if (*obj->ExtraWords64 != 0) {
        if (forward_battle_emotion(obj->Alliance).emotion == EMOTION_KEEPS_OBJECT) {
            return;
        }

        *obj->ExtraWords64 = 0;
    }

    release_battle_object_memory(obj);
}

/* Main body: returns the address of the related object. */
u32 sub_80C4B84_body(BattleObject *obj) {
    obj->CurAnim = decide_death_effect_kind(obj);

    update_visible_flag(obj);

    nullsub_10_body();

    BattleObject *related = mirror_related(obj);

    process_emotion(obj);

    return (uintptr_t)related;
}

/* battleObject_refreshAndMirrorRelated_80C4B84(r5 = battle object) -> r4 = related object; r0–r3/flags from last callee */
Next battleObject_refreshAndMirrorRelated_80C4B84(void) {
    R4 = sub_80C4B84_body(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── SpawnCounterPinkRingMaybe_80C4C12 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PINK_RING_OBJECT_INDEX = 0x5E /* pink ring shown when a counter lands */
};

/* Spawn the pink counter-hit ring, link it to `owner`, and store the ring's
 * address in the given slot. Returns `owner`. */
BattleObject *spawn_counter_pink_ring(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 *slot_addr) {
    SpawnedBattleObject spawned = spawn_type1(PINK_RING_OBJECT_INDEX, x, y, z, params);
    if (spawned.object == NULL) {
        return owner;
    }

    /* the spawn result holds the new object's address as a number */
    BattleObject *ring = spawned.object;

    /* Copy the owner's alliance and direction-flip bits to the ring */
    ring->AllianceAndDirectionFlip = owner->AllianceAndDirectionFlip;
    ring->RelatedObject1Ptr = owner;
    ring->ExtraWord64 = (uintptr_t)slot_addr;
    *slot_addr = (uintptr_t)spawned.object;

    /* Face the ring in the default direction and pause its own update */
    ring->DirectionAngle = 1;
    ring->Flags |= OBJECT_FLAG_PAUSE_UPDATE;
    return owner;
}

Next SpawnCounterPinkRingMaybe_80C4C12(void) {
    R5 = (u32)(uintptr_t)spawn_counter_pink_ring(R1, R2, R3, R4, G(BattleObject, R5), G(u32, R7));
    RETURN_TO_CALLER();
}

/* ── object_resetAnimFrame ── */
enum {
    ANIM_FRAME_STATE_RESET = 8 /* value of the animation state word after a reset */
};

/* Reset an object's animation: put its animation state word back to the reset
 * value, then clear the frame counter its animation pointer refers to. The store
 * order matters in case the pointer aliases the state word. */
void object_reset_anim_frame(Rec_object_reset_anim_frame_obj *obj) {
    u32 *frameCounter;

    obj->unk_08 = ANIM_FRAME_STATE_RESET;
    frameCounter = obj->unk_64;
    *frameCounter = 0;
}

/* object_resetAnimFrame(r0 = object) */
Next object_resetAnimFrame(void) {
    object_reset_anim_frame(G(Rec_object_reset_anim_frame_obj, R0));
    RETURN_TO_CALLER();
}

/* ── battle_aIScriptClearCurrent ── */
/* Clear the battle object's current AI script (the byte the header calls DirectionAngle),
 * which ends the script. Returns 0, which the original leaves behind.
 * The object's address is a u32 because other files call this function with that type. */
u32 clear_current_ai_script(BattleObject *object) {
    object->DirectionAngle = 0;
    return 0;
}

Next battle_aIScriptClearCurrent(void) {
    clear_current_ai_script(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── object_markDeleted ── */

/* Mark an object for deletion by setting its flag byte to 1. */
u32 mark_object_deleted(Rec_mark_object_deleted_object *object) {
    const u32 deleted = 1;
    object->unk_0C = deleted;
    return deleted;
}

Next object_markDeleted(void) {
    mark_object_deleted(G(Rec_mark_object_deleted_object, R0));
    RETURN_TO_CALLER();
}

/* ── battleObject_decideDeathEffectKind_80C4C52 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline u32 call_unpackVerActorTyAndAIIdx_800F29C_battleObject_decideDeathEffectKind_80C4C52(u32 enemy_index) {
    return unpack_ver_actor_type_and_ai_index(enemy_index).ai_index;
}

enum {
    /* AI indices that select a death effect */
    FIRST_SPECIAL_AI_INDEX = 0x23,    /* lower indices are passed through */
    SECONDARY_EFFECT_AI_INDEX = 0x24, /* the exception inside the primary range */
    LAST_PRIMARY_RANGE_AI_INDEX = 0x29,
    EXTRA_PRIMARY_AI_INDEX = 0x2F, /* primary effect, outside the range */

    /* death effect kinds */
    DEATH_EFFECT_PRIMARY = 0xC,
    DEATH_EFFECT_SECONDARY = 0xD
};

/* Pick the death effect kind for a battle object from the enemy AI index of its related object.
 * Indices below the special ones are returned unchanged; the primary range (except one index)
 * and one extra index give the primary effect; every other higher index gives the secondary one. */
u32 decide_death_effect_kind(BattleObject *battleObject) {
    BattleObject *relatedObject = battleObject->RelatedObject1Ptr;
    u32 nameId = relatedObject->NameID;
    u32 aiIndex = call_unpackVerActorTyAndAIIdx_800F29C_battleObject_decideDeathEffectKind_80C4C52(nameId);

    if ((s32)aiIndex < FIRST_SPECIAL_AI_INDEX) {
        return aiIndex;
    }
    if (aiIndex == FIRST_SPECIAL_AI_INDEX || aiIndex == EXTRA_PRIMARY_AI_INDEX) {
        return DEATH_EFFECT_PRIMARY;
    }
    if (aiIndex == SECONDARY_EFFECT_AI_INDEX) {
        return DEATH_EFFECT_SECONDARY;
    }
    if ((s32)aiIndex <= LAST_PRIMARY_RANGE_AI_INDEX) {
        return DEATH_EFFECT_PRIMARY;
    }
    return DEATH_EFFECT_SECONDARY;
}

/* battleObject_decideDeathEffectKind_80C4C52(r5 = battle object) -> r1 = death effect kind */
Next battleObject_decideDeathEffectKind_80C4C52(void) {
    R1 = decide_death_effect_kind(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
