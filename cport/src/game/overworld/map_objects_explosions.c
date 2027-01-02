/*
 * overworld/map_objects_explosions.c
 * Story explosions, jack-out effects and CopyBots as map objects of types 0x1e to 0x2e.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── owMapObject_storyExplosionDispatch_80A9824 ── */
/* The object's state is a byte offset into the handler table. */
enum { STATE_BEGIN = 0, STATE_SPAWN_TICK = 4, STATE_FREE_owMapObject_storyExplosionDispatch_80A9824 = 8 };

void story_explosion_begin_phase4_with_spawnedZ(Rec_story_explosion_begin_phase4_object *object, u32 *spawnedZ);
EmitterResult tick_explosion_emitter(Rec_story_explosion_begin_phase4_object *emitter, u32 *spawnedZ);
UnscalableResult free_overworld_map_object_and_return(OverworldMapObject *object);

/* Story explosion object update: run the handler for its current state (begin
 * phase, spawn explosion puffs, or free the object). The three outputs start as
 * the handler finds or leaves them; freeing the object also reports its results
 * through them. */
static void update_story_explosion_sub_80A9824(Rec_update_story_explosion_sub_80A9824_object *object,
                                               u32 *maskOrAddrOut, u32 *passOrAfterOut, u32 *offsetOrMaskOut) {
    u8 state = object->unk_08;

    /* the handlers are entered with the state offset in this slot */
    *maskOrAddrOut = state;

    switch (state) {
    case STATE_BEGIN:
        story_explosion_begin_phase4_with_spawnedZ((Rec_story_explosion_begin_phase4_object *)object, offsetOrMaskOut);
        break;
    case STATE_SPAWN_TICK:
        tick_explosion_emitter((Rec_story_explosion_begin_phase4_object *)object, offsetOrMaskOut);
        break;
    case STATE_FREE_owMapObject_storyExplosionDispatch_80A9824: {
        UnscalableResult freed = free_overworld_map_object_and_return((OverworldMapObject *)object);

        *maskOrAddrOut = freed.mask_or_addr;
        *passOrAfterOut = freed.flag_word;
        *offsetOrMaskOut = freed.offset_or_mask;
        break;
    }
    default:
        /* past the handler table: not a valid state */
        break;
    }
}

/* owMapObject_storyExplosionDispatch_80A9824(r5 = object) */
Next owMapObject_storyExplosionDispatch_80A9824(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    update_story_explosion_sub_80A9824(G(Rec_update_story_explosion_sub_80A9824_object, R5), &R1, &R2, &R3);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── object_storyExplosionBeginPhase4 ── */
EmitterResult tick_explosion_emitter(Rec_story_explosion_begin_phase4_object *emitter, u32 *spawnedZ);

enum { EXPLOSION_STATE_PHASE4 = 4 };

/* Begin phase 4 of the story explosion object: set its state, latch two byte
 * fields into word fields, then run its update (spawns explosion puffs).
 * spawnedZ is set from the last update_explosion_emitter call; it stays as it is when there is none. */
void story_explosion_begin_phase4_with_spawnedZ(Rec_story_explosion_begin_phase4_object *object, u32 *spawnedZ) {
    object->unk_08 = EXPLOSION_STATE_PHASE4;
    object->unk_24 = object->unk_05;
    object->unk_28 = object->unk_06;
    tick_explosion_emitter(object, spawnedZ);
}

/* The same for callers that do not need spawnedZ. */
void story_explosion_begin_phase4(Rec_story_explosion_begin_phase4_object *object) {
    u32 spawnedZ = 0;
    story_explosion_begin_phase4_with_spawnedZ(object, &spawnedZ);
}

/* object_storyExplosionBeginPhase4 (0x080A9844): r5 = object */
Next object_storyExplosionBeginPhase4(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    story_explosion_begin_phase4_with_spawnedZ(G(Rec_story_explosion_begin_phase4_object, R5), &R3);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── owMapObject_storyExplosionSpawnTick_80A9858 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool z;
    bool n;
    bool c;
    bool v;
} call_PlaySoundEffect_result_sub_80A9858;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_sub_80A9858 call_PlaySoundEffect_sub_80A9858(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_sub_80A9858){
        (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0,
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PositiveRngResult step_positive_rng(void);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);

#define SPAWNED_OBJECT_TYPE  2
#define SPAWNED_OBJECT_PARAM 0x140000

/* spawn position jitter: a 4-bit random value, centred to -7..+8 */
#define JITTER_MASK_owMapObject_storyExplosionSpawnTick_80A9858 0xF
#define JITTER_CENTER                                           7
#define JITTER_Y_SHIFT                                          8

/* operands of an addition that produces a wanted set of condition flags */
#define FLAG_SIGN_BIT       0x80000000u
#define FLAG_LARGEST_S32    0x7FFFFFFFu
#define FLAG_CARRY_ONLY_LHS 2

/* layout as this function uses it: the byte of eStruct200a6a0 that lowers the spawn height */
typedef struct {
    u8 pad_00[13];
    u8 heightOffset;
} ExplosionHeightRecord;

/* Flags of a timer counting down by one. */
static EmitterResult counted_down(u32 timer) {
    EmitterResult result = {timer - 1, timer, -1};
    return result;
}

/* Result carrying a value and the given condition flags. */
static EmitterResult with_flags(u32 value, bool n, bool z, bool c, bool v) {
    EmitterResult result = {value, 0, 1}; /* no flags set */

    if (z) {
        if (v) {
            result.flagLhs = FLAG_SIGN_BIT;
            result.flagRhs = FLAG_SIGN_BIT;
        } else {
            result.flagLhs = c ? 1 : 0;
            result.flagRhs = c ? -1 : 0;
        }
    } else if (n) {
        if (v) {
            result.flagLhs = FLAG_LARGEST_S32;
            result.flagRhs = 1;
        } else {
            result.flagLhs = c ? -1 : 0;
            result.flagRhs = -1;
        }
    } else if (c) {
        result.flagLhs = v ? FLAG_SIGN_BIT : FLAG_CARRY_ONLY_LHS;
        result.flagRhs = v ? FLAG_SIGN_BIT + 1 : -1;
    }
    return result;
}

/* Periodically spawn a map object near the emitter, with a bomb-hit sound every few spawns.
 * spawnedZ receives the new object's Z position, and is left alone when nothing is spawned. */
EmitterResult tick_explosion_emitter(Rec_story_explosion_begin_phase4_object *emitter, u32 *spawnedZ) {
    u32 spawnTimer = emitter->unk_24;
    if ((s32)spawnTimer > 1) {
        emitter->unk_24 = spawnTimer - 1;
        return counted_down(spawnTimer);
    }
    emitter->unk_24 = emitter->unk_05; /* reload spawn period */

    u32 rng = step_positive_rng().value;

    /* integer parts of the emitter's coordinates */
    u32 x = emitter->unk_0E;
    u32 y = emitter->unk_12;
    u32 z = emitter->unk_16;
    z -= ((const ExplosionHeightRecord *)&eStruct200a6a0)->heightOffset;

    /* jitter x and y */
    x += (rng & JITTER_MASK_owMapObject_storyExplosionSpawnTick_80A9858) - JITTER_CENTER;
    y += ((rng >> JITTER_Y_SHIFT) & JITTER_MASK_owMapObject_storyExplosionSpawnTick_80A9858) - JITTER_CENTER;

    u32 worldY = y << 16;
    *spawnedZ = z << 16;
    /* the coordinate additions cannot overflow, so the overflow input is clear */
    spawn_overworld_map_object(SPAWNED_OBJECT_TYPE, x << 16, worldY, *spawnedZ, SPAWNED_OBJECT_PARAM, 0);

    u32 soundTimer = emitter->unk_28;
    if ((s32)soundTimer > 1) {
        emitter->unk_28 = soundTimer - 1;
        return counted_down(soundTimer);
    }
    emitter->unk_28 = emitter->unk_06; /* reload sound period */

    /* the sound parameter is the spawned object's Y position */
    call_PlaySoundEffect_result_sub_80A9858 sound = call_PlaySoundEffect_sub_80A9858(SOUND_HIT_BOMB_1, worldY);
    return with_flags(SOUND_HIT_BOMB_1, sound.n, sound.z, sound.c, sound.v);
}

EmitterResult update_explosion_emitter(Rec_story_explosion_begin_phase4_object *emitter) {
    u32 spawnedZ = 0;
    return tick_explosion_emitter(emitter, &spawnedZ);
}

Next owMapObject_storyExplosionSpawnTick_80A9858(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    u32 spawnedZ = R3;
    tick_explosion_emitter(G(Rec_story_explosion_begin_phase4_object, R5), &spawnedZ);
    R3 = spawnedZ;
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── owMapObject_storyExplosionFree_80A98CC ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free an overworld map object used by the story explosion: a plain forward to
 * FreeOverworldMapObject, whose results are handed back to the caller. */
UnscalableResult free_overworld_map_object_and_return(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

/* owMapObject_storyExplosionFree_80A98CC(r5 = map object) -> results of FreeOverworldMapObject */
Next owMapObject_storyExplosionFree_80A98CC(void) {
    UnscalableResult res = free_overworld_map_object_and_return(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── object_storyExplosionUpdate ── */
void init_story_explosion(OverworldMapObject *explosion);
void emitter_tick(OverworldMapObject *emitter);
UnscalableResult forward_free_overworld_map_object(OverworldMapObject *map_object);

/* The state is a byte offset into the handler table off_80A98E8. */
enum { STATE_INIT_object_storyExplosionUpdate = 0, STATE_EMIT = 4, STATE_FREE_object_storyExplosionUpdate = 8 };

/* Runs the handler for the explosion's current state.
 * state_or_mask receives the state before the handler runs; freeing the object
 * then replaces it and also fills flag_word and offset_or_mask. */
static void update_story_explosion(Rec_update_story_explosion_object *object, u32 *state_or_mask, u32 *flag_word,
                                   u32 *offset_or_mask) {
    u8 state = object->unk_08;
    *state_or_mask = state;

    switch (state) {
    case STATE_INIT_object_storyExplosionUpdate:
        init_story_explosion((OverworldMapObject *)object);
        break;
    case STATE_EMIT:
        emitter_tick((OverworldMapObject *)object);
        break;
    case STATE_FREE_object_storyExplosionUpdate: {
        UnscalableResult freed = forward_free_overworld_map_object((OverworldMapObject *)object);
        *state_or_mask = freed.mask_or_addr;
        *flag_word = freed.flag_word;
        *offset_or_mask = freed.offset_or_mask;
        break;
    }
    default: /* past the end of the table: never happens */
        break;
    }
}

/* object_storyExplosionUpdate(r5 = object) */
Next object_storyExplosionUpdate(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r8 = R8;
    update_story_explosion(G(Rec_update_story_explosion_object, R5), &R1, &R2, &R3);
    (R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R8 = entry_r8);
    RETURN_TO_CALLER();
}

/* ── object_storyExplosionInit ── */
void emitter_tick(OverworldMapObject *emitter);

/* Marks the story explosion as active, copies two byte-sized spawn parameters
 * into its working slots, then runs the first tick of the explosion emitter. */
void init_story_explosion(OverworldMapObject *explosion) {
    explosion->CurState = CUR_STATE_UPDATE;
    explosion->Timer = explosion->Param2;
    explosion->ExtraWord28 = explosion->Param3;
    emitter_tick(explosion);
}

/* object_storyExplosionInit(r5 = explosion object); r1-r3 are left as the
 * emitter tick left them. */
Next object_storyExplosionInit(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_r8 = R8;
    init_story_explosion(G(OverworldMapObject, R5));
    (R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7, R8 = entry_r8);
    RETURN_TO_CALLER();
}

/* ── owMapObject_explosionEmitterTableSpawn_80A9908 ── */
PositiveRngResult step_positive_rng(void);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);

enum {
    EXPLOSION_OBJECT_TYPE = 0x20,
    EXPLOSION_PARAMS = 0x02140001,
    EMITTER_PLACES = 8,
    JITTER_RANGE_owMapObject_explosionEmitterTableSpawn_80A9908 = 16, /* the jitter runs from -7 to 8 */
    JITTER_CENTRE = 7,
    JITTER_Y_SHIFT_owMapObject_explosionEmitterTableSpawn_80A9908 = 8,
    JITTER_Z_SHIFT = 16,
    EMITTER_PIXEL_UNITS = 1 << 16, /* positions are 16.16 */
    PLACE_TABLE_ENTRY_BYTES = 4
};

/* A place near the emitter, in pixels */
typedef struct {
    s16 X, Y, Z;
} EmitterPlace;

/* One step of a count-down that starts again from its reload value. Returns true when it has run out. */
static bool tick_reloading_timer(u32 *timer, u8 reload) {
    s32 left = *timer - 1;

    *timer = left > 0 ? left : reload;
    return left <= 0;
}

static s32 emitter_jitter(u32 roll) {
    return roll % JITTER_RANGE_owMapObject_explosionEmitterTableSpawn_80A9908 - JITTER_CENTRE;
}

/* Let an explosion go off at one of the emitter's places, moved a little at random. */
static void spawn_explosion_near(const OverworldMapObject *emitter) {
    const EmitterPlace *places = (const EmitterPlace *)off_80A999C[emitter->Param1 / PLACE_TABLE_ENTRY_BYTES];
    const EmitterPlace *place = &places[step_positive_rng().value % EMITTER_PLACES];
    u32 roll = step_positive_rng().value;
    u32 x = emitter->X + (place->X + emitter_jitter(roll)) * EMITTER_PIXEL_UNITS;
    u32 y = emitter->Y +
            (place->Y + emitter_jitter(roll >> JITTER_Y_SHIFT_owMapObject_explosionEmitterTableSpawn_80A9908)) *
                EMITTER_PIXEL_UNITS;
    u32 z = emitter->Z + (place->Z + emitter_jitter(roll >> JITTER_Z_SHIFT)) * EMITTER_PIXEL_UNITS;

    spawn_overworld_map_object(EXPLOSION_OBJECT_TYPE, x, y, z, EXPLOSION_PARAMS, 0);
}

/* One frame of an emitter of explosions: the second timer counts the explosions, not the frames. */
void emitter_tick(OverworldMapObject *emitter) {
    if (tick_reloading_timer(&emitter->Timer, emitter->Param2)) {
        spawn_explosion_near(emitter);
        tick_reloading_timer(&emitter->ExtraWord28, emitter->Param3);
    }
}

/* owMapObject_explosionEmitterTableSpawn_80A9908(r5 = emitter) */
Next owMapObject_explosionEmitterTableSpawn_80A9908(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    emitter_tick(G(OverworldMapObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8;
    RETURN_TO_CALLER();
}

/* ── owMapObject_storyExplosionFree_80A9A04 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Story explosion cleanup: releases the explosion's overworld map object. The
 * callee's results are handed back to the caller unchanged. */
UnscalableResult forward_free_overworld_map_object(OverworldMapObject *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
}

Next owMapObject_storyExplosionFree_80A9A04(void) {
    UnscalableResult res = forward_free_overworld_map_object(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchAnimStateHandler ── */
/* Animation-state dispatcher for overworld map objects. The object's state byte
 * is a byte offset into the handler table (not scaled), so the states are
 * multiples of 4. */

enum { STATE_UPDATE_SPRITE = 0, STATE_ANIMATE = 4, STATE_FREE = 8 };

/* Leftover mask after freeing: every bit of the leftover values is replaced. */
#define REPLACE_ALL_BITS_sprite_dispatchAnimStateHandler 0xFFFFFFFF

OwObjectSpriteRefresh refresh_ow_object_sprite(OverworldMapObject *sprite);
SpriteUpdateResult advance_animation_and_update(OverworldMapObject *sprite);
UnscalableResult free_overworld_map_object_sub_80A9A96(OverworldMapObject *map_object);

/* Run the handler for this object's animation state. Only the sprite update
 * produces a new value; the other states hand back the one passed in.
 * offset_or_mask_value is set by the last of these calls: sprite_advanceAnimation, free_overworld_map_object_sub_80A9A96; it stays as it is when there is none. */
static u32 dispatch_anim_state_handler(OverworldMapObject *object, u32 update_value, HandlerLeftovers *left,
                                       u32 *offset_or_mask_value) {
    UnscalableResult freed;

    switch (object->CurState) {
    case STATE_UPDATE_SPRITE:
        OwObjectSpriteRefresh sprite_refresh = refresh_ow_object_sprite(object);
        *offset_or_mask_value = sprite_refresh.last_sub_frame;
        update_value = sprite_refresh.z;
        break;
    case STATE_ANIMATE:
        *offset_or_mask_value = advance_animation_and_update(object).last_sub_frame;
        break;
    case STATE_FREE:
        UnscalableResult unscalable_result = free_overworld_map_object_sub_80A9A96(object);
        *offset_or_mask_value = unscalable_result.offset_or_mask;
        freed = unscalable_result;
        *left = (HandlerLeftovers){freed.mask_or_addr, freed.flag_word, freed.offset_or_mask,
                                   REPLACE_ALL_BITS_sprite_dispatchAnimStateHandler};
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }
    return update_value;
}

/* sprite_dispatchAnimStateHandler(r5 = object, r6 = value kept unless the sprite is updated) -> r6 */
Next sprite_dispatchAnimStateHandler(void) {
    u32 saved_r5 = R5;
    u32 return_address = LR; /* the original pushes it; a handler may change it */
    HandlerLeftovers left = {0};
    R6 = dispatch_anim_state_handler(G(OverworldMapObject, R5), R6, &left, &R3);
    LR = return_address, R2 = (R2 & ~left.done_mask) | left.third, R3 = (R3 & ~left.done_mask) | left.fourth;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_updateObjectSprite ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
s32 check_z_coord_modifiers(SourceCoords *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult advance_animation_and_update(OverworldMapObject *sprite);

enum { MAP_OBJECT_SPRITE_LOAD_FLAGS_ow_updateObjectSprite = 0x80 };

/* Load and set up the sprite of an overworld object, then run its first animation frame. */
OwObjectSpriteRefresh refresh_ow_object_sprite(OverworldMapObject *sprite) {
    OwObjectSpriteRefresh refresh;
    ObjectHeader *header = (ObjectHeader *)sprite;
    u32 ground_z;
    u32 layer_priority;

    sprite->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(MAP_OBJECT_SPRITE_LOAD_FLAGS_ow_updateObjectSprite, sprite->Param3, sprite->Param4,
                                   header);

    /* Apply the layer effect as if the object stood at the height given by the
     * map's Z modifiers, then restore its real Z coordinate. */
    refresh.z = sprite->Z;
    ground_z = check_z_coord_modifiers((SourceCoords *)&sprite->Coords);
    sprite->Z = ground_z << 16;
    layer_priority = apply_layer_effect_to_ow_object((LayerPoint *)&sprite->Coords);
    sprite->Z = refresh.z;

    set_sprite_priority_sprite_setPriority_8002E14(layer_priority, header);
    set_sprite_animation_sprite_setAnimation(header, sprite->Param1);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(sprite->Param2, header);

    sprite->CurState = CUR_STATE_UPDATE;
    refresh.last_sub_frame = advance_animation_and_update(sprite).last_sub_frame;

    return refresh;
}

/* Refresh an overworld object's sprite and return the object's Z coordinate. */
u32 update_ow_object_sprite(OverworldMapObject *sprite_addr) {
    return refresh_ow_object_sprite(sprite_addr).z;
}

/* ow_updateObjectSprite(r5 = overworld object sprite) */
Next ow_updateObjectSprite(void) {
    u32 object = R5;
    u32 return_address = LR;
    OwObjectSpriteRefresh refresh = refresh_ow_object_sprite(G(OverworldMapObject, R5));
    R3 = refresh.last_sub_frame;
    R5 = object;
    R6 = refresh.z;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── sprite_animateCheckAttributeFlag ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Animation tick for a sprite: advance its animation word by one step (upper half-word),
 * flag the sprite state when the current frame's attribute bit is set, then update the sprite. */
enum {
    SPRITE_ANIM_STEP = 0x20000, /* one animation step, in the animation word (bits 16+) */
    SPRITE_STATE_FLAGGED = 8,   /* state value set when the frame attribute bit is on */
    FRAME_ATTRIBUTE_BIT = 0x80  /* bit in the frame parameters that flags the sprite */
};

SpriteUpdateResult advance_animation_and_update(OverworldMapObject *sprite) {
    /* Step the animation word forward. */
    sprite->Z += SPRITE_ANIM_STEP;

    /* If the current frame carries the attribute bit, set the sprite's state. */
    u32 attr_flags = read_sprite_frame_params((ObjectHeader *)sprite).attr_flags;
    if (attr_flags & FRAME_ATTRIBUTE_BIT) {
        sprite->CurState = SPRITE_STATE_FLAGGED;
    }

    /* Finish with the regular sprite update. */
    return sprite_update_frame((ObjectHeader *)sprite);
}

void sprite_advanceAnimation(OverworldMapObject *sprite) {
    advance_animation_and_update(sprite);
}

/* sprite_animateCheckAttributeFlag: r5 = sprite -> r3 = last sub-frame index read by the sprite update */
Next sprite_animateCheckAttributeFlag(void) {
    SpriteUpdateResult update = advance_animation_and_update(G(OverworldMapObject, R5));
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── owMapObject_stateFree_80A9A96 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline UnscalableResult call_FreeOverworldMapObject_sub_80A9A96(OverworldMapObject *r5) {
    return free_overworld_map_object_FreeOverworldMapObject(((ObjectHeader *)r5));
}

/* Frees the overworld map object whose pointer is in r5. FreeOverworldMapObject
 * leaves r0-r3, r5 and the flags as its own return state, and the wrapper call
 * keeps them in the guest registers, so nothing is copied back here. */
UnscalableResult free_overworld_map_object_sub_80A9A96(OverworldMapObject *map_object) {
    return call_FreeOverworldMapObject_sub_80A9A96(map_object);
}

/* owMapObject_stateFree_80A9A96(r5 = map object) -> r2, r3 */
Next owMapObject_stateFree_80A9A96(void) {
    UnscalableResult result = free_overworld_map_object_sub_80A9A96(G(OverworldMapObject, R5));
    R2 = result.flag_word;
    R3 = result.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectBehaviorStep_80A9B70 ── */
/* the handlers of off_80A9B8C (typed functions, called directly) */
u32 spawn_ow_object(OverworldMapObject *obj, Rec_spawn_ow_object_cfg *cfg, u32 savedZ);
void update_event_flag_object(OverworldMapObject *obj, Rec_update_event_flag_object_script *script);
UnscalableResult free_overworld_map_object_for_battle_object(ObjectHeader *mapObject);
/* Per-object behavior dispatch. The object's first parameter byte selects a
 * behavior record in byte_80A9AA0. Its current state is a byte offset into the
 * handler table at off_80A9B8C. The handler receives its own code address,
 * that offset, the record address and the object.
 */

#define BEHAVIOR_RECORD_SIZE 0x10

/* Selectors of off_80A9B8C (a byte offset; the ROM words, in order: 0x080a9b9d, 0x080a9c27, 0x080a9ca7). */
enum {
    RUN_OW_SPAWN_OBJECT_FROM_CONFIG_80A9B9C = 0,
    RUN_EVENT_FLAG_NPC_UPDATE_80A9C26 = 4,
    RUN_BATTLE_OBJECT_FREE_OVERWORLD_MAP_OBJECT_80A9CA6 = 8,
};

/* Run the current behavior step of a battle object. */
static void dispatch_object_behavior_step(BattleObject *obj) {
    u32 record = A_byte_80A9AA0 + BEHAVIOR_RECORD_SIZE * obj->Param1;

    u32 handler_offset = obj->CurState;

    switch (handler_offset) {
    case RUN_OW_SPAWN_OBJECT_FROM_CONFIG_80A9B9C: {
        spawn_ow_object((OverworldMapObject *)obj, (Rec_spawn_ow_object_cfg *)record, 0);
        break;
    }
    case RUN_EVENT_FLAG_NPC_UPDATE_80A9C26:
        update_event_flag_object((OverworldMapObject *)obj, (Rec_update_event_flag_object_script *)record);
        break;
    case RUN_BATTLE_OBJECT_FREE_OVERWORLD_MAP_OBJECT_80A9CA6:
        free_overworld_map_object_for_battle_object((ObjectHeader *)obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x080a9aa0) */
        break;
    }
}

/* battle_dispatchObjectBehaviorStep_80A9B70 (r5 = object) */
Next battle_dispatchObjectBehaviorStep_80A9B70(void) {
    dispatch_object_behavior_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_spawnObjectFromConfig_80A9B9C ── */
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_set(u32 flag);
EventFlagByte story_flag_clear(u32 flag);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
s32 check_z_coord_modifiers(SourceCoords *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void update_event_flag_object(OverworldMapObject *obj, Rec_update_event_flag_object_script *script);

enum { MAP_OBJECT_SPRITE_LOAD_FLAGS_ow_spawnObjectFromConfig_80A9B9C = 0x80, PRIORITY_FROM_LAYER = 0xFF };

/* Initialise a freshly spawned overworld object from its config entry. */
u32 spawn_ow_object(OverworldMapObject *obj, Rec_spawn_ow_object_cfg *cfg, u32 savedZ) {
    ObjectHeader *header = (ObjectHeader *)obj;
    EventFlagByte spawnedFlag;
    u32 priority;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    obj->Timer = 0;

    spawnedFlag = story_flag_test(cfg->unk_00);
    if (spawnedFlag.value & spawnedFlag.mask) {
        /* On a repeat spawn, set the object's flag and clear its companion. */
        story_flag_set(cfg->unk_02);
        story_flag_clear(cfg->unk_04);
    } else {
        /* Keep the object hidden on its first spawn. */
        obj->Flags = OBJECT_FLAG_ACTIVE;
        story_flag_clear(cfg->unk_02);
    }

    load_object_sprite_sprite_load(MAP_OBJECT_SPRITE_LOAD_FLAGS_ow_spawnObjectFromConfig_80A9B9C, cfg->unk_06,
                                   cfg->unk_07, header);

    priority = cfg->unk_0C;
    if (priority == PRIORITY_FROM_LAYER) {
        /* Use the modified height only while determining the drawing layer. */
        savedZ = obj->Z;
        obj->Z = check_z_coord_modifiers((SourceCoords *)&obj->X) << 16;
        priority = apply_layer_effect_to_ow_object((LayerPoint *)&obj->X);
        obj->Z = savedZ;
    }
    set_sprite_priority_sprite_setPriority_8002E14(priority, header);

    set_sprite_animation_sprite_setAnimation(header, cfg->unk_08);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    store_script_param(header, cfg->unk_0A << 24);
    set_sprite_palette(cfg->unk_0B, header);
    set_sprite_flip_sprite_setFlip(cfg->unk_0D, (uintptr_t)obj);

    obj->CurState = NPC_CUR_STATE_STANDARD;
    update_event_flag_object(obj, (Rec_update_event_flag_object_script *)cfg);
    return savedZ;
}

Next ow_spawnObjectFromConfig_80A9B9C(void) {
    R6 = spawn_ow_object(G(OverworldMapObject, R5), G(Rec_spawn_ow_object_cfg, R7), R6);
    RETURN_TO_CALLER();
}

/* ── eventFlagNpcUpdate_80A9C26 ── */
/* ------------------------------------------------------------------ */
/* Register-form helpers: thin wrappers for game functions that have  */
/* no typed C interface yet.                                          */
/* ------------------------------------------------------------------ */

/* register form: calls TestEventFlag outside this file, which has no typed C interface yet */
static u32 test_event_flag(u32 flag) {
    R0 = flag;
    GUEST_CALL(TestEventFlag);
    return !ZERO_FLAG(); /* TestEventFlag: Z set if the flag is clear */
}

/* register form: calls SetEventFlag outside this file, which has no typed C interface yet */
static void set_event_flag_sub_80A9C26(u32 flags) {
    R0 = flags;
    GUEST_CALL(SetEventFlag);
}

/* register form: calls ClearEventFlag outside this file, which has no typed C interface yet */
static void clear_event_flag_sub_80A9C26(u32 flags) {
    R0 = flags;
    GUEST_CALL(ClearEventFlag);
}

/* register form: calls npc_isPlayerNearPos outside this file, which has no typed C interface yet */
static u32 event_npc_check(void) {
    /* r0 is deliberately NOT set here: the original passes along whatever
     * r0 the preceding TestEventFlag call left behind. */
    GUEST_CALL(npc_isPlayerNearPos);
    return R0;
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_set_animation_sub_80A9C26(u32 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_load_animation_data_sub_80A9C26(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_no_shadow_sub_80A9C26(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_effect_eventFlagNpcUpdate_80A9C26(u32 id) {
    R0 = id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls sprite_update outside this file, which has no typed C interface yet */
static void run_sprite_update(void) {
    GUEST_CALL(sprite_update);
}

/* ------------------------------------------------------------------ */
/* Event-flag driven object update.                                   */
/*                                                                    */
/* `script` (r7 in the original) points at a three-word flag record:  */
/*   +0: trigger flag that selects between the two states,            */
/*   +2: flag kept in sync with the object's idle/active state,       */
/*   +4: flag cleared once the object switches to its active state.   */
/*                                                                    */
/* `obj` (r5 in the original) is the object: +0 is its state byte,    */
/* +0x24 a word tracking whether the active animation is showing.     */
/* ------------------------------------------------------------------ */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_event_flag_object(OverworldMapObject *obj, Rec_update_event_flag_object_script *script) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)obj;
    u32 trigger_flag = script->unk_00;

    if (test_event_flag(trigger_flag)) {
        /* Trigger flag on: object enters state 3, raise the sync flag,
         * retire the one-shot flag. */
        obj->Flags = 3;
        set_event_flag_sub_80A9C26(script->unk_02);
        clear_event_flag_sub_80A9C26(script->unk_04);
    } else {
        /* Trigger flag off: object rests in state 1, sync flag cleared. */
        obj->Flags = 1;
        clear_event_flag_sub_80A9C26(script->unk_02);
    }

    if (test_event_flag(script->unk_00)) {
        if (event_npc_check() != 0) {
            /* Condition met: play the "appear" animation (with sound)
             * once, when not already showing it. */
            if (obj->Timer == 0) {
                obj->Timer = 1;
                sprite_set_animation_sub_80A9C26(3);
                sprite_load_animation_data_sub_80A9C26();
                sprite_no_shadow_sub_80A9C26();
                play_sound_effect_eventFlagNpcUpdate_80A9C26(0x1D8); /* 0xD9 + 0xFF */
            }
        } else {
            /* Condition gone: play the "disappear" animation once, when
             * the active one is still up. */
            if (obj->Timer != 0) {
                sprite_set_animation_sub_80A9C26(5);
                sprite_load_animation_data_sub_80A9C26();
                sprite_no_shadow_sub_80A9C26();
                obj->Timer = 0;
            }
        }
    }

    run_sprite_update();
    R5 = kept_r5;
}

/* eventFlagNpcUpdate_80A9C26(r5 = object, r7 = flag script record)
 *
 * All register outputs (r0-r3 and nz/c/v) are whatever the final
 * sprite_update call leaves behind, and r4/r6/r10/lr are untouched,
 * so the adapter only forwards r5/r7 and returns. */
Next eventFlagNpcUpdate_80A9C26(void) {
    update_event_flag_object(G(OverworldMapObject, R5), G(Rec_update_event_flag_object_script, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_freeOverworldMapObject_80A9CA6 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Behaviour step of a battle object: frees the overworld map object it refers to
 * and passes on whatever the release routine produced. */
UnscalableResult free_overworld_map_object_for_battle_object(ObjectHeader *mapObject) {
    return free_overworld_map_object_FreeOverworldMapObject(mapObject);
}

/* battleObject_freeOverworldMapObject_80A9CA6(r5 = overworld map object) */
Next battleObject_freeOverworldMapObject_80A9CA6(void) {
    UnscalableResult res = free_overworld_map_object_for_battle_object(G(ObjectHeader, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── npc_isPlayerNearPos ── */
/* Returns 1 if the NPC at npc_ptr belongs to the player and its grid position
   is within the threshold of the player's position. Returns 0 otherwise. */
s32 npc_is_player_near(OverworldMapObject *npc_ptr) {
    /* Ownership check: player[0x24] must equal npc[0x14] + table entry at +8 */
    s32 player_owner = eOWPlayerObject.Z;
    s32 npc_owner_adj = npc_ptr->Z + dword_80A9D00.unk_08;
    if (player_owner != npc_owner_adj) {
        return 0;
    }

    /* Player subpixel position */
    s32 player_x = eOWPlayerObject.X;
    s32 player_y = eOWPlayerObject.Y;

    /* NPC coords adjusted by the subpixel grid offsets stored in the data table */
    s32 npc_x = npc_ptr->X + dword_80A9D00.unk_00;
    s32 npc_y = npc_ptr->Y + dword_80A9D00.unk_04;

    /* Absolute difference in each axis */
    s32 dx = player_x - npc_x;
    if (dx < 0) {
        dx = -dx;
    }

    s32 dy = player_y - npc_y;
    if (dy < 0) {
        dy = -dy;
    }

    /* Both must be within the threshold (table entry at +0xC = 0x100000) */
    s32 limit = dword_80A9D00.unk_0C;
    if (dx > limit || dy > limit) {
        return 0;
    }

    return 1;
}

/* npc_isPlayerNearPos(r5 = NPC pointer) -> r0 = 1 if near, 0 otherwise */
Next npc_isPlayerNearPos(void) {
    R0 = (u32)npc_is_player_near(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_dispatchSpriteObjectState_80A9D10 ── */
/* the handlers of off_80A9D24 (typed functions, called directly) */
void ow_init_sprite(OverworldMapObject *object);
call_sprite_update_result_ow_spriteObjectUpdate sprite_object_update(OverworldNPCObject *object, u32 handler_arg);
call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8
free_overworld_map_object_ow_stateFreeMapObject_80A9DB8(OverworldMapObject *object_id);
/* Overworld sprite-object dispatcher. The object's state byte selects one of
 * three routines from the jump table:
 * 0 = ow_initSpriteObject, 1 = ow_spriteObjectUpdate, 2 = ow_stateFreeMapObject_80A9DB8.
 * The selected routine receives the toolkit and the object and leaves its
 * results in the guest registers; the object pointer survives the call
 * (the original pushes and pops it around the dispatch). */

/* Selectors of off_80A9D24 (a byte offset; the ROM words, in order: 0x080a9d31, 0x080a9d87, 0x080a9db9). */
enum {
    RUN_OW_INIT_SPRITE_OBJECT = 0,
    RUN_OW_SPRITE_OBJECT_UPDATE = 4,
    RUN_OW_STATE_FREE_MAP_OBJECT_80A9DB8 = 8,
};

/* Run the routine for one overworld sprite object. */
static void run_object_routine(u32 extraArg, BattleObject *object) {
    u32 kind = object->CurState;
    switch (kind) {
    case RUN_OW_INIT_SPRITE_OBJECT:
        ow_init_sprite((OverworldMapObject *)object);
        break;
    case RUN_OW_SPRITE_OBJECT_UPDATE:
        sprite_object_update((OverworldNPCObject *)object, extraArg);
        break;
    case RUN_OW_STATE_FREE_MAP_OBJECT_80A9DB8:
        free_overworld_map_object_ow_stateFreeMapObject_80A9DB8((OverworldMapObject *)object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2001b5f0) */
        break;
    }
}

/* ow_dispatchSpriteObjectState_80A9D10(r2, r5 = object, r10 = toolkit) -> r2 r3 r4 r5 r8 r9 r10 r11 r12
 * The selected routine's register results are already in the guest registers
 * after the dispatch call, and the object pointer comes back unchanged, so the
 * adapter has nothing to write. */
Next ow_dispatchSpriteObjectState_80A9D10(void) {
    run_object_routine(R2, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_initSpriteObject ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
call_sprite_update_result_ow_spriteObjectUpdate sprite_object_update(OverworldNPCObject *object, u32 handler_arg);
CutsceneDirOffsetResult cutscene_dir_offset(OverworldMapObject *actor);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);

enum {
    ACTOR_SPRITE_LOAD_FLAGS = 0x80,
    ACTOR_SPRITE_CATEGORY = 0x1C,
    ACTOR_SPRITE_INDEX = 0x9E,
    ACTOR_INITIAL_STATE = 4, /* movement mode the actor starts in */
    ACTOR_INITIAL_ANIM_PARAM_28 = 0x2AAAA,
    ACTOR_INITIAL_ANIM_PARAM_2C = 0x16C1
};

/* Initialize an overworld sprite object: mark active, set position, load
 * graphics/animation, apply layer effects, set behavior parameters,
 * then run the first update tick. */
void ow_init_sprite(OverworldMapObject *spawned) {
    OverworldMapObject *object = spawned;

    object->Flags = OBJECT_FLAG_ACTIVE;

    /* cutscene-adjusted position next to the player */
    CutsceneDirOffsetResult pos = cutscene_dir_offset(object);
    object = pos.actor;

    /* current position, then previous position */
    object->X = pos.x;
    object->Y = pos.y;
    object->Z = pos.z;
    object->ExtraWord30 = pos.x;
    object->ExtraWord34 = pos.y;
    object->ExtraWord38 = pos.z;

    load_object_sprite_sprite_load(ACTOR_SPRITE_LOAD_FLAGS, ACTOR_SPRITE_CATEGORY, ACTOR_SPRITE_INDEX,
                                   (ObjectHeader *)object);

    /* first animation and its frame data */
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);

    set_sprite_no_shadow((ObjectHeader *)object);

    /* draw layer from the map, then the matching sprite priority */
    u32 layer = apply_layer_effect_to_ow_object((LayerPoint *)&object->X);
    u32 priorityMask = set_sprite_priority_sprite_setPriority_8002E14(layer, (ObjectHeader *)object).priorityMask;

    /* animation counters: both halves of the timer word */
    object->Timer16 = 0;
    ((u16 *)&object->Timer)[1] = 0;
    object->ExtraWord28 = ACTOR_INITIAL_ANIM_PARAM_28;
    object->ExtraWord2c = ACTOR_INITIAL_ANIM_PARAM_2C;

    object->CurState = ACTOR_INITIAL_STATE;
    object->CurAction = 0;

    /* first per-frame update */
    sprite_object_update((OverworldNPCObject *)object, priorityMask);
}

Next ow_initSpriteObject(void) {
    ow_init_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_spriteObjectUpdate ── */
/* the handlers of off_80A9DA4 (typed functions, called directly) */
void timer_state_tick(OverworldMapObject *obj);
void beastsp_updateMotion_body(u32 sound_param, OverworldMapObject *sprite);
void tick_object_timer_object_tick8SetState(BattleObject *obj);
void decel_rise_update(OverworldMapObject *obj);
void mark_cutscene_state_active(void);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* ow_spriteObjectUpdate — per-frame update for one overworld sprite object.
 *
 * The object's current action byte selects which state handler to run, as in
 * the jump table at off_80A9DA4 (object_timerStateTick,
 * beastsp_updateMotion, object_tick8SetState, e_decelRiseUpdate,
 * cutscene_setStateActive_80A9EB6). After the state handler returns,
 * the object's sprite animation is advanced.
 */

/* Selectors of off_80A9DA4 (a byte offset into the table). */
enum {
    RUN_OBJECT_TIMER_STATE_TICK = 0,
    RUN_BEASTSP_UPDATE_MOTION = 4,
    RUN_OBJECT_TICK8_SET_STATE = 8,
    RUN_E_DECEL_RISE_UPDATE = 12,
    RUN_CUTSCENE_SET_STATE_ACTIVE_80A9EB6 = 16,
};

/* Run the object's current state handler, then advance its sprite animation.
 * The sprite header is at the start of the object itself. */
call_sprite_update_result_ow_spriteObjectUpdate sprite_object_update(OverworldNPCObject *object, u32 handler_arg) {
    u32 action = object->CurAction;

    switch (action) {
    case RUN_OBJECT_TIMER_STATE_TICK:
        timer_state_tick((OverworldMapObject *)object);
        break;
    case RUN_BEASTSP_UPDATE_MOTION:
        beastsp_updateMotion_body(handler_arg, (OverworldMapObject *)object);
        break;
    case RUN_OBJECT_TICK8_SET_STATE:
        tick_object_timer_object_tick8SetState((BattleObject *)object);
        break;
    case RUN_E_DECEL_RISE_UPDATE:
        decel_rise_update((OverworldMapObject *)object);
        break;
    case RUN_CUTSCENE_SET_STATE_ACTIVE_80A9EB6:
        mark_cutscene_state_active();
        break;
    default: /* out of domain: not an entry of the table */
        break;
    }

    SpriteUpdateResult update = sprite_update_frame((ObjectHeader *)object);
    u32 doubled = update.carry_overflow + update.carry_overflow;

    /* The sprite update's four values, then its zero, negative, carry and overflow flags. */
    return (call_sprite_update_result_ow_spriteObjectUpdate){
        update.sub_frame_offset,
        update.palette_row,
        update.palette_record,
        update.last_sub_frame,
        update.palette_row == 0,
        (update.palette_row >> 31) != 0,
        (update.carry_overflow >> 31) != 0,
        ((update.carry_overflow ^ doubled) >> 31) != 0,
    };
}

Next ow_spriteObjectUpdate(void) {
    call_sprite_update_result_ow_spriteObjectUpdate res = sprite_object_update(G(OverworldNPCObject, R5), R2);
    R2 = res.passed_on;
    R3 = res.leftover;
    RETURN_TO_CALLER();
}

/* ── ow_stateFreeMapObject_80A9DB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8
call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9DB8(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8){result.mask_or_addr, result.flag_word,
                                                                              result.offset_or_mask};
}

/* Free the overworld map object whose id is in r5 (the original pushes and pops
 * r4-r7/lr around the call, so those registers come back unchanged). Returns the
 * callee's results and flags as it left them. */
call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8
free_overworld_map_object_ow_stateFreeMapObject_80A9DB8(OverworldMapObject *object_id) {
    return call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9DB8(object_id);
}

Next ow_stateFreeMapObject_80A9DB8(void) {
    call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8 res =
        free_overworld_map_object_ow_stateFreeMapObject_80A9DB8(G(OverworldMapObject, R5));
    R2 = res.r2;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── object_timerStateTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_timerStateTick(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_object_timerStateTick(ObjectHeader *object) {
    return load_sprite_animation_data_sprite_loadAnimationData(object).sum;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_timerStateTick(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    APPEAR_FRAME = 5,        /* frame of the wait on which the object is made visible */
    WAIT_FRAMES = 30,        /* length of the whole wait */
    SOUND_WAIT_OVER = 0x123, /* sound effect played when the wait ends */
    ACTION_AFTER_WAIT = 4    /* action entered when the wait ends */
};

/* Tick for an object sitting in a timed waiting state.
 *
 * The object counts frames in its timer. On frame APPEAR_FRAME it is flagged
 * active and visible; once the count reaches WAIT_FRAMES the wait is over: the
 * timer restarts, the sprite switches to animation 1, its shadow is removed,
 * a sound plays (unless the object's first spawn parameter suppresses it) and
 * the object moves on to its next action. */
void timer_state_tick(OverworldMapObject *obj) {
    u32 timer = obj->Timer16 + 1;
    obj->Timer16 = timer;

    if (timer == APPEAR_FRAME) {
        obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
        return;
    }
    if (timer < WAIT_FRAMES) {
        return; /* not done waiting yet */
    }

    /* wait finished: restart the timer and reset the sprite */
    obj->Timer16 = 0;
    call_sprite_setAnimation_object_timerStateTick(1, (ObjectHeader *)obj);
    u32 anim = call_sprite_loadAnimationData_object_timerStateTick((ObjectHeader *)obj);
    call_sprite_noShadow_object_timerStateTick((ObjectHeader *)obj);

    if (obj->Param1 == 0) { /* a set parameter suppresses the sound */
        play_sound_effect(SOUND_WAIT_OVER, anim);
    }

    obj->CurAction = ACTION_AFTER_WAIT;
}

/* object_timerStateTick: 080A9DC0-080A9DFE THUMB, bn6f asm29.s:9999
 *   inputs:  r5 lr   outputs: r5 r10   clobbers: nz c v r0-r3 lr
 *   preserved: r4 r5 r6 r7 r10 */
Next object_timerStateTick(void) {
    u32 obj = R5;
    timer_state_tick(G(OverworldMapObject, obj));
    R5 = obj;
    RETURN_TO_CALLER();
}

/* ── beastsp_updateMotion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_beastsp_updateMotion(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_beastsp_updateMotion(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

/* Beast sprite motion update: moves the sprite along Z with a changing speed and advances
 * its tick timer, switching animation at tick 12 and ending the cycle at tick 30. */

enum {
    BEASTSP_ANIM_SWITCH_TICK = 12,
    BEASTSP_TIMER_RESET_TICK = 30,
    BEASTSP_SWITCH_ANIMATION = 2,
    BEASTSP_CYCLE_END_ACTION = 8,
    BEASTSP_SWITCH_SOUND_EFFECT = 0x135
};

void beastsp_updateMotion_body(u32 sound_param, OverworldMapObject *sprite) {
    /* Apply the Z speed, then slow it by the deceleration */
    sprite->Z = sprite->Z + sprite->ExtraWord28;
    sprite->ExtraWord28 = sprite->ExtraWord28 - sprite->ExtraWord2c;

    /* Advance the 16-bit tick counter */
    u32 tick = sprite->Timer16 + 1;
    sprite->Timer16 = tick;

    if (tick == BEASTSP_ANIM_SWITCH_TICK) {
        /* Switch animation, with a sound when the first parameter is zero */
        if (sprite->Param1 == 0) {
            play_sound_effect(BEASTSP_SWITCH_SOUND_EFFECT, sound_param);
        }
        call_sprite_setAnimation_beastsp_updateMotion(BEASTSP_SWITCH_ANIMATION, (ObjectHeader *)sprite);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
        call_sprite_noShadow_beastsp_updateMotion((ObjectHeader *)sprite);
    } else if (tick >= BEASTSP_TIMER_RESET_TICK) {
        /* Reset the timer and move on to the next action */
        sprite->Timer16 = 0;
        sprite->CurAction = BEASTSP_CYCLE_END_ACTION;
    }
}

/* beastsp_updateMotion(r5 = sprite, r2 = sound param) */
Next beastsp_updateMotion(void) {
    beastsp_updateMotion_body(R2, G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_tick8SetState ── */
/* object_tick8SetState: 080A9E48-080A9E5E THUMB, bn6f asm29.s:10266 */

enum {
    TICK_PERIOD = 8,          /* frames before the object changes action */
    STATE_AFTER_PERIOD = 0x0C /* action number written when the period elapses;
                                 named for its role here, not for what the action does */
};

/* Advance the object's 16-bit tick counter by one frame. When the counter
 * reaches TICK_PERIOD, reset it and move the object to its next action.
 * The counter is in the field the battle object layout calls HP.
 * The sum is kept at full width so a wrap from 0xFFFF still counts as
 * reaching the period, matching the original's 32-bit compare. */
void tick_object_timer_object_tick8SetState(BattleObject *obj) {
    u32 ticks = obj->HP + 1;
    obj->HP = ticks;
    if (ticks < TICK_PERIOD) {
        return;
    }
    obj->HP = 0;
    obj->CurAction = STATE_AFTER_PERIOD;
}

/* object_tick8SetState(object base) -> object base unchanged */
Next object_tick8SetState(void) {
    tick_object_timer_object_tick8SetState(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_decelRiseUpdate ── */
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
OverworldMapObject *clear_cutscene_entry_flags(OverworldMapObject *mapObject);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_e_decelRiseUpdate(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_e_decelRiseUpdate(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

enum {
    RISE_FRAMES = 0x1e,       /* the rise lasts until the timer passes this */
    RISE_LAND_ANIM = 5,       /* animation shown on landing */
    RISE_STATE_LANDED = 0x10, /* action once landed */
    RISE_LANDING_SOUND = 0xAE + 0xFF
};

/* Advance the height and decelerate every frame. When the rise timer expires,
 * switch to the landing animation (flip + animation + reload), remove the shadow,
 * clear the cutscene's entry event flags, teleport to the backup coordinates,
 * optionally play the landing sound, and mark the object as landed.
 * ExtraWord28 is the vertical velocity, ExtraWord2c the per-frame deceleration,
 * ExtraWord30/34/38 the backup X/Y/Z. Param1 == 0 asks for the landing sound,
 * Param2 is the sprite flip mode. */
void decel_rise_update(OverworldMapObject *obj) {
    obj->Z += obj->ExtraWord28;
    obj->ExtraWord28 -= obj->ExtraWord2c;

    u32 timer = obj->Timer16 + 1;
    obj->Timer16 = timer;
    if (timer <= RISE_FRAMES) {
        return;
    }

    /* Timer expired: begin the landing sequence */
    obj->Timer16 = 0;

    set_sprite_flip_sprite_setFlip(obj->Param2, (uintptr_t)obj);
    call_sprite_setAnimation_e_decelRiseUpdate(RISE_LAND_ANIM, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);

    call_sprite_noShadow_e_decelRiseUpdate((ObjectHeader *)obj);
    obj = clear_cutscene_entry_flags(obj);

    /* Teleport to the backup coordinates */
    obj->X = obj->ExtraWord30;
    obj->Y = obj->ExtraWord34;
    obj->Z = obj->ExtraWord38;

    if (obj->Param1 == 0) {
        play_sound_effect(RISE_LANDING_SOUND, obj->ExtraWord34);
    }

    obj->CurAction = RISE_STATE_LANDED;
}

/* e_decelRiseUpdate(r5 = object pointer, r10 = state) */
Next e_decelRiseUpdate(void) {
    decel_rise_update(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── cutscene_setStateActive_80A9EB6 ── */
/* Marks the cutscene state as active. The byte at offset 8 of eCutsceneState
 * is the active flag. The header has no name for it yet and keeps it inside
 * pad_08, so it is written through that array member. Touches nothing else. */
void mark_cutscene_state_active(void) {
    eCutsceneState.pad_08[0] = 1;
}

/* cutscene_setStateActive_80A9EB6: sets eCutsceneState+8 to 1 (cutscene running).
 * r4-r7 and r5 (listed as an output) are preserved untouched. */
Next cutscene_setStateActive_80A9EB6(void) {
    mark_cutscene_state_active();
    RETURN_TO_CALLER();
}

/* ── ow_logoutDispatchState ── */
/* the handlers of off_80A9EE0 (typed functions, called directly) */
void ow_startLogoutEffect_impl(OverworldMapObject *effect);
SpriteUpdateResult tick_sprite_and_mark(BattleObject *obj);
call_FreeOverworldMapObject_result_ow_releaseMapObject release_map_object(OverworldMapObject *object);
/* Dispatch a logout sub-state by the byte at [object+8] into a 3-entry
 * jump table at off_80A9EE0:
 *   0 → ow_startLogoutEffect
 *   4 → sprite_frameTickMarkState8_80A9F30
 *   8 → ow_releaseMapObject
 * The original guards r4–r7 with push/pop around the indirect call. */

/* Selectors of off_80A9EE0 (a byte offset; the ROM words, in order: 0x080a9eed, 0x080a9f31, 0x080a9f4f). */
enum {
    RUN_OW_START_LOGOUT_EFFECT = 0,
    RUN_SPRITE_FRAME_TICK_MARK_STATE8_80A9F30 = 4,
    RUN_OW_RELEASE_MAP_OBJECT = 8,
};

static void update_ow_logoutDispatchState(OverworldMapObject *object_ptr) {
    u32 state_index = object_ptr->CurState;
    switch (state_index) {
    case RUN_OW_START_LOGOUT_EFFECT:
        ow_startLogoutEffect_impl(object_ptr);
        break;
    case RUN_SPRITE_FRAME_TICK_MARK_STATE8_80A9F30:
        tick_sprite_and_mark((BattleObject *)object_ptr);
        break;
    case RUN_OW_RELEASE_MAP_OBJECT:
        release_map_object(object_ptr);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2003b5f0) */
        break;
    }
}

Next ow_logoutDispatchState(void) {
    u32 saved_r8 = R8;
    update_ow_logoutDispatchState(G(OverworldMapObject, R5));
    R8 = saved_r8;
    RETURN_TO_CALLER();
}

/* ── ow_startLogoutEffect ── */
CutsceneDirOffsetResult cutscene_dir_offset(OverworldMapObject *actor);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_startLogoutEffect(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_startLogoutEffect(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

void sprite_frame_tick(BattleObject *obj);
/* generated wrapper: sprite_frameTickMarkState8_80A9F30 calls its typed function sprite_frame_tick directly (C values, no guest registers) */
static inline void call_sub_80A9F30(u32 obj) {
    sprite_frame_tick(G(BattleObject, obj));
}

enum {
    LOGOUT_SPRITE_LOAD_FLAGS = 0x80,
    LOGOUT_SPRITE_CATEGORY = 0x1C,
    /* this map object's own state after the effect has been set up */
    LOGOUT_STATE_DONE = 4
};

/* Start the internet "log out" overworld effect: positions the logout
 * sprite, loads its visuals, plays the sound, advances the state machine. */
void ow_startLogoutEffect_impl(OverworldMapObject *effect) {
    effect->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    /* Place the effect next to the player using the cutscene direction offset */
    CutsceneDirOffsetResult position = cutscene_dir_offset(effect);
    effect->X = position.x;
    effect->Y = position.y;
    effect->Z = position.z;

    /* Instantiate the logout sprite */
    load_object_sprite_sprite_load(LOGOUT_SPRITE_LOAD_FLAGS, LOGOUT_SPRITE_CATEGORY, 0, (ObjectHeader *)effect);
    call_sprite_setAnimation_ow_startLogoutEffect(0, (ObjectHeader *)effect);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)effect);
    call_sprite_noShadow_ow_startLogoutEffect((ObjectHeader *)effect);

    /* Pick the overworld draw layer from the effect's coordinates */
    u32 layer = apply_layer_effect_to_ow_object((LayerPoint *)&effect->X);

    /* Set the sprite priority to match that layer */
    SpritePriorityResult priority = set_sprite_priority_sprite_setPriority_8002E14(layer, (ObjectHeader *)effect);

    play_sound_effect(SOUND_LOG_OUT_76, priority.priorityMask);

    effect->CurState = LOGOUT_STATE_DONE;

    /* Tick the sprite animation */
    call_sub_80A9F30((uintptr_t)effect);
}

/* ow_startLogoutEffect(r5 = OW object) */
Next ow_startLogoutEffect(void) {
    ow_startLogoutEffect_impl(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_frameTickMarkState8_80A9F30 ── */
/* Frame flag: when set, the object is marked for this frame. */
#define FRAME_FLAG_MARK_OBJECT 0x80
/* Object state written when the object is marked. */
#define OBJECT_STATE_MARKED 8

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Per-frame sprite work for one object:
 *  - read the current animation frame's flags; when the mark flag is set,
 *    the object's state becomes OBJECT_STATE_MARKED;
 *  - then advance the sprite animator and hand back what it reports. */
SpriteUpdateResult tick_sprite_and_mark(BattleObject *obj) {
    u32 frame_flags = read_sprite_frame_params((ObjectHeader *)obj).attr_flags;

    if ((frame_flags & FRAME_FLAG_MARK_OBJECT) != 0) {
        obj->CurState = OBJECT_STATE_MARKED;
    }

    return sprite_update_frame((ObjectHeader *)obj);
}

/* Per-frame sprite tick for callers that do not use the animator's results. */
void sprite_frame_tick(BattleObject *obj) {
    tick_sprite_and_mark(obj);
}

/* sprite_frameTickMarkState8_80A9F30(r5 = object) -> r2 = address of the palette record; r8 is restored */
Next sprite_frameTickMarkState8_80A9F30(void) {
    u32 preserved_r8 = R8;
    SpriteUpdateResult update = tick_sprite_and_mark(G(BattleObject, R5));
    R2 = update.palette_record;
    R8 = preserved_r8;
    RETURN_TO_CALLER();
}

/* ── ow_releaseMapObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* FreeOverworldMapObject has no typed interface yet, so its four results are named by position. */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_ow_releaseMapObject call_FreeOverworldMapObject_ow_releaseMapObject(
    OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_ow_releaseMapObject){
        result.value,
        result.mask_or_addr,
        result.flag_word,
        result.offset_or_mask,
        ((u32)result.flags_a + (u32)result.flags_b == 0),
        ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0),
        ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a),
        (((~((u32)result.flags_a ^ (u32)result.flags_b) &
           ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >>
          31) != 0)};
}

/* Release a map object slot on the overworld: hand the object to
 * FreeOverworldMapObject, which frees it and reports the release status and
 * related values. The caller only uses detail2 and detail3, which are
 * whatever FreeOverworldMapObject produced. */
call_FreeOverworldMapObject_result_ow_releaseMapObject release_map_object(OverworldMapObject *object) {
    return call_FreeOverworldMapObject_ow_releaseMapObject(object);
}

/* ow_releaseMapObject(r5 = map object) -> r2 r3 from FreeOverworldMapObject */
Next ow_releaseMapObject(void) {
    call_FreeOverworldMapObject_result_ow_releaseMapObject released = release_map_object(G(OverworldMapObject, R5));
    R2 = released.detail2;
    R3 = released.detail3;
    RETURN_TO_CALLER();
}

/* ── ow_runObjectStateHandler ── */
/* The handlers of off_80A9F6C, called directly. */
ApproachStepResult init_object_sprite_ow_initObjectSprite(ObjectHeader *obj);
ApproachStepResult update_approach_object(OverworldMapObject *object);
UnscalableResult free_overworld_map_object_ow_stateFreeMapObject_80A9FFC(OverworldMapObject *objectSlot);

/* CurState is a byte offset into the handler table. */
enum {
    RUN_OW_INIT_OBJECT_SPRITE = 0,
    RUN_OW_UPDATE_APPROACH_OBJECT = 4,
    RUN_OW_STATE_FREE_MAP_OBJECT_80A9FFC = 8,
};

/* Run the current overworld state. Freeing the object leaves the approach step unchanged. */
static void run_object_state_handler_ow_runObjectStateHandler(OverworldMapObject *object, ObjectHeader *header,
                                                              ApproachStepResult *approach, u32 *flag_word,
                                                              u32 *mask_or_addr, u32 *offset_or_mask) {
    switch (object->CurState) {
    case RUN_OW_INIT_OBJECT_SPRITE:
        *approach = init_object_sprite_ow_initObjectSprite(header);
        break;

    case RUN_OW_UPDATE_APPROACH_OBJECT:
        *approach = update_approach_object(object);
        break;

    case RUN_OW_STATE_FREE_MAP_OBJECT_80A9FFC: {
        UnscalableResult freed = free_overworld_map_object_ow_stateFreeMapObject_80A9FFC(object);
        *mask_or_addr = freed.mask_or_addr;
        *flag_word = freed.flag_word;
        *offset_or_mask = freed.offset_or_mask;
        break;
    }

    default:
        /* Outside the three valid handler table entries. */
        break;
    }
}

/* ow_runObjectStateHandler(r5 = overworld object) */
Next ow_runObjectStateHandler(void) {
    ApproachStepResult approach = {.step = R4, .sprite.palette_record = R2};
    HandlerLeftovers left = {R1, R2, R3};
    run_object_state_handler_ow_runObjectStateHandler(G(OverworldMapObject, R5), G(ObjectHeader, R5), &approach,
                                                      &approach.sprite.palette_record, &left.second, &left.fourth);
    R2 = approach.sprite.palette_record;
    R3 = left.fourth;
    R4 = approach.step;
    RETURN_TO_CALLER();
}

/* ── ow_initObjectSprite ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 get_approach_target(u32 index);
ApproachStepResult update_approach_object(OverworldMapObject *object);

enum {
    APPROACH_SPRITE_LOAD_FLAGS = 0x80, /* first argument of sprite_load for this object */
    APPROACH_SPRITE_CATEGORY = 0x1C,   /* sprite category the object's sprite is loaded from */
    APPROACH_INITIAL_STATE = 4         /* state the object starts in before its first update */
};

/* Set up an overworld approach object: load and configure its sprite, look up
 * what it approaches, then run its first update. */
ApproachStepResult init_object_sprite_ow_initObjectSprite(ObjectHeader *obj) {
    OverworldMapObject *mapObject = (OverworldMapObject *)obj;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    /* spawn parameters: 1 = target id, 2 = sprite, 3 = animation, 4 = priority */
    load_object_sprite_sprite_load(APPROACH_SPRITE_LOAD_FLAGS, APPROACH_SPRITE_CATEGORY, mapObject->Param2, obj);
    set_sprite_animation_sprite_setAnimation(obj, mapObject->Param3);
    load_sprite_animation_data_sprite_loadAnimationData(obj);
    set_sprite_no_shadow(obj);
    set_sprite_priority_sprite_setPriority_8002E14(mapObject->Param4, obj);
    set_sprite_palette(0, obj);

    mapObject->Z = get_approach_target(mapObject->Param1);
    mapObject->Timer = 0;
    mapObject->CurState = APPROACH_INITIAL_STATE;

    return update_approach_object(mapObject);
}

/* ow_initObjectSprite(r5 = object) */
Next ow_initObjectSprite(void) {
    ApproachStepResult result = init_object_sprite_ow_initObjectSprite(G(ObjectHeader, R5));
    R2 = result.sprite.palette_record;
    R4 = result.step;
    RETURN_TO_CALLER();
}

/* ── ow_updateApproachObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_approach_target(u32 index);
/* generated wrapper: ow_getApproachTarget calls its typed function get_approach_target directly (C values, no guest registers) */
static inline u32 call_ow_getApproachTarget_ow_updateApproachObject(u32 index) {
    return get_approach_target(index);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_ow_updateApproachObject(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_updateApproachObject(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline SpriteUpdateResult call_sprite_update_ow_updateApproachObject(OverworldMapObject *r5) {
    return sprite_update_frame(((ObjectHeader *)r5));
}

/* Event flag 0x1640, split into the two immediates the flag routines take */
#define APPROACH_ARRIVED_FLAG_HI 0x16
#define APPROACH_ARRIVED_FLAG_LO 0x40

enum {
    APPROACH_KIND_FLAGGED = 8,                      /* the kind that reports through the event flag */
    APPROACH_FLAGGED_COORD = 0x20,                  /* whole-pixel coordinate at which the flag stays set */
    APPROACH_STEP_ow_updateApproachObject = 0x10000 /* one pixel per update */
};

/* Move an overworld object one pixel towards its target, then animate its sprite.
 * For kind 8, the event flag is left set only while the object is at coordinate 0x20. */
ApproachStepResult update_approach_object(OverworldMapObject *object) {
    u32 step = 1; /* stays 1 when the object is already at its target */
    u32 target = call_ow_getApproachTarget_ow_updateApproachObject(object->Param1);
    u32 position = object->Z;

    if (target != position) {
        if ((s32)target > (s32)position) {
            step = APPROACH_STEP_ow_updateApproachObject;
        } else {
            step = 0u - APPROACH_STEP_ow_updateApproachObject;
        }
        object->Z = position + step;
    }

    if (object->Param1 == APPROACH_KIND_FLAGGED) {
        call_SetEventFlagFromImmediate_ow_updateApproachObject(APPROACH_ARRIVED_FLAG_HI, APPROACH_ARRIVED_FLAG_LO);
        if (((u32)object->Z >> 16) != APPROACH_FLAGGED_COORD) {
            call_ClearEventFlagFromImmediate_ow_updateApproachObject(APPROACH_ARRIVED_FLAG_HI,
                                                                     APPROACH_ARRIVED_FLAG_LO);
        }
    }

    return (ApproachStepResult){step, call_sprite_update_ow_updateApproachObject(object)};
}

/* ow_updateApproachObject(r5 = overworld object) */
Next ow_updateApproachObject(void) {
    ApproachStepResult result = update_approach_object(G(OverworldMapObject, R5));
    R2 = result.sprite.palette_record;
    R4 = result.step;
    RETURN_TO_CALLER();
}

/* ── ow_stateFreeMapObject_80A9FFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline UnscalableResult call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9FFC(OverworldMapObject *r5) {
    return free_overworld_map_object_FreeOverworldMapObject(((ObjectHeader *)r5));
}

/* ow_stateFreeMapObject_80A9FFC: state handler that frees an overworld map object.
 * The original pushes lr, calls FreeOverworldMapObject with r5, then pops pc,
 * so r0-r3, r5, the flags and the return target are whatever that callee leaves. */
UnscalableResult free_overworld_map_object_ow_stateFreeMapObject_80A9FFC(OverworldMapObject *objectSlot) {
    return call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9FFC(objectSlot);
}

Next ow_stateFreeMapObject_80A9FFC(void) {
    UnscalableResult result = free_overworld_map_object_ow_stateFreeMapObject_80A9FFC(G(OverworldMapObject, R5));
    R2 = result.flag_word;
    R3 = result.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── copyOamEntry_80AA004 ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

enum { OAM_TEMPLATE_BYTES = 0x10 };

/* Copy 16 bytes from the indexed entry of the OAM templates at byte_80AA01C into the
 * chip/pet header buffer at byte_2001130. Returns the last byte copied. */
u8 copy_oam_template(u32 index) {
    const u8 *templates = (const u8 *)(uintptr_t)A_byte_80AA01C;
    return copy_bytes_backward(&templates[index * OAM_TEMPLATE_BYTES], (u8 *)(uintptr_t)A_byte_2001130,
                               OAM_TEMPLATE_BYTES);
}

Next copyOamEntry_80AA004(void) {
    R3 = copy_oam_template(R0);
    R1 = A_byte_2001130;
    R2 = 0;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_getApproachTarget ── */
/* Look up the signed byte at the given index of the table at byte_2001130
 * and return it shifted into the upper halfword (an integer in 16.16 fixed point). */
u32 get_approach_target(u32 index) {
    /* The approach target table has no header definition */
    s32 target = byte_2001130[index];

    return target << 16;
}

/* ow_getApproachTarget(r0 = index) -> r0 */
Next ow_getApproachTarget(void) {
    R0 = get_approach_target(R0);
    RETURN_TO_CALLER();
}

/* ── object_dispatchStep ── */
/* The object's current step is a byte offset into the handler table. */
enum { STEP_INIT_SPRITE = 0, STEP_APPROACH_TARGET = 4, STEP_FREE_OBJECT = 8 };

ApproachStepResult init_object_sprite_object_initSprite(ObjectHeader *obj);
ApproachStepResult step_approach_target(OverworldMapObject *object);
void free_overworld_map_object_ow_stateFreeMapObject_80AA0FC(OverworldMapObject *mapObject);

/* Run the handler for the object's current step: sprite initialisation,
 * approaching the target, or freeing the map object.
 * Only the first two produce a new approach result; otherwise the one passed in is returned. */
static ApproachStepResult dispatch_object_step(OverworldMapObject *object, ApproachStepResult approach) {
    switch (object->CurState) {
    case STEP_INIT_SPRITE:
        approach = init_object_sprite_object_initSprite((ObjectHeader *)object);
        break;
    case STEP_APPROACH_TARGET:
        approach = step_approach_target(object);
        break;
    case STEP_FREE_OBJECT:
        free_overworld_map_object_ow_stateFreeMapObject_80AA0FC(object);
        break;
    default:
        break; /* past the handler table: never happens */
    }
    return approach;
}

Next object_dispatchStep(void) {
    HandlerLeftovers left = {R1, R2, R3};
    ApproachStepResult entry = {.step = R4, .sprite.palette_record = R2};
    ApproachStepResult result = dispatch_object_step(G(OverworldMapObject, R5), entry);
    R1 = left.second, R2 = result.sprite.palette_record, R3 = left.fourth;
    R4 = result.step;
    RETURN_TO_CALLER();
}

/* ── object_initSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

ShadowClearResult clear_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_removeShadow calls its typed function clear_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_removeShadow_object_initSprite(ObjectHeader *object) {
    clear_shadow_flags(object);
}

typedef struct {
    u32 attributes, priorityMask;
} call_sprite_setPriority_8002E14_result_object_initSprite;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_object_initSprite
call_sprite_setPriority_8002E14_object_initSprite(u32 r0, ObjectHeader *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, r5);
    return (call_sprite_setPriority_8002E14_result_object_initSprite){result.attributes, result.priorityMask};
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);

u32 get_palette_work_byte_shifted(u32 offset);
/* generated wrapper: object_readPaletteWorkByteShifted_80AA134 calls its typed function get_palette_work_byte_shifted directly (C values, no guest registers) */
static inline u32 call_sub_80AA134(u32 offset) {
    return get_palette_work_byte_shifted(offset);
}

ApproachStepResult step_approach_target(OverworldMapObject *object);

enum { INIT_OBJ_FIRST_STATE = 4, INIT_OBJ_SPRITE_LOAD_ARG = 0x80, INIT_OBJ_SPRITE_CATEGORY = 0x1C };

/* Set up a newly spawned object: load its sprite, apply its animation, priority
 * and default palette without a shadow, then take the first approach step. */
ApproachStepResult init_object_sprite_object_initSprite(ObjectHeader *obj) {
    OverworldMapObject *object = (OverworldMapObject *)obj;

    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);

    /* spawn parameters: 2 = sprite index, 3 = animation, 4 = sprite priority */
    load_object_sprite_sprite_load(INIT_OBJ_SPRITE_LOAD_ARG, INIT_OBJ_SPRITE_CATEGORY, object->Param2, obj);
    call_sprite_setAnimation_object_initSprite(object->Param3, obj);
    load_sprite_animation_data_sprite_loadAnimationData(obj);
    call_sprite_removeShadow_object_initSprite(obj);
    call_sprite_setPriority_8002E14_object_initSprite(object->Param4, obj);
    set_sprite_palette(0, obj);

    /* parameter 1 selects the palette work byte that gives the starting value */
    object->Z = call_sub_80AA134(object->Param1);
    object->Timer = 0;
    object->CurState = INIT_OBJ_FIRST_STATE;

    return step_approach_target(object);
}

/* object_initSprite(r5 = object) -> r2, r4 as left by object_stepApproachTarget */
Next object_initSprite(void) {
    ApproachStepResult result = init_object_sprite_object_initSprite(G(ObjectHeader, R5));
    R2 = result.sprite.palette_record;
    R4 = result.step;
    RETURN_TO_CALLER();
}

/* ── object_stepApproachTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_palette_work_byte_shifted(u32 offset);
/* generated wrapper: object_readPaletteWorkByteShifted_80AA134 calls its typed function get_palette_work_byte_shifted directly (C values, no guest registers) */
static inline u32 call_sub_80AA134_object_stepApproachTarget(u32 offset) {
    return get_palette_work_byte_shifted(offset);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_object_stepApproachTarget(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_object_stepApproachTarget(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline SpriteUpdateResult call_sprite_update_object_stepApproachTarget(OverworldMapObject *r5) {
    return sprite_update_frame(((ObjectHeader *)r5));
}

/* The two argument bytes of `movflag EVENT_1640` */
enum { APPROACH_FLAG_HI = 0x16, APPROACH_FLAG_LO = 0x40 };

#define APPROACH_STEP       0x10000 /* one whole unit per call, in 16.16 */
#define APPROACH_FLAG_PIXEL 0x20    /* whole-unit position at which the flag stays set */

/* Move the object one unit toward the target for its current state, update the
 * arrival flag in state 0, then update its sprite.
 * Returns what the original leaves in r4: the signed step that was applied,
 * or 1 if the object was already at the target. */
ApproachStepResult step_approach_target(OverworldMapObject *object) {
    s32 target = call_sub_80AA134_object_stepApproachTarget(object->Param1);
    s32 position = object->Z;
    u32 step = 1;

    if (target != position) {
        step = target > position ? APPROACH_STEP : -APPROACH_STEP;
        object->Z = position + step;
    }

    if (object->Param1 == 0) {
        /* The flag is set first, then cleared again unless the object is at the spot. */
        call_SetEventFlagFromImmediate_object_stepApproachTarget(APPROACH_FLAG_HI, APPROACH_FLAG_LO);
        if (((u32)object->Z >> 16) != APPROACH_FLAG_PIXEL) {
            call_ClearEventFlagFromImmediate_object_stepApproachTarget(APPROACH_FLAG_HI, APPROACH_FLAG_LO);
        }
    }

    return (ApproachStepResult){step, call_sprite_update_object_stepApproachTarget(object)};
}

/* object_stepApproachTarget(r5 = object) -> r4 = step (r2 comes from sprite_update) */
Next object_stepApproachTarget(void) {
    ApproachStepResult result = step_approach_target(G(OverworldMapObject, R5));
    R2 = result.sprite.palette_record;
    R4 = result.step;
    RETURN_TO_CALLER();
}

/* ── ow_stateFreeMapObject_80AA0FC ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release the overworld map object's slot and hand back what the release reports. */
static UnscalableResult release_map_object_ow_stateFreeMapObject_80AA0FC(OverworldMapObject *mapObject) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)mapObject);
}

/* State handler: free the overworld map object. Nothing else is computed here. */
void free_overworld_map_object_ow_stateFreeMapObject_80AA0FC(OverworldMapObject *mapObject) {
    release_map_object_ow_stateFreeMapObject_80AA0FC(mapObject);
}

/* ow_stateFreeMapObject_80AA0FC(r5 = map object) -> returns to the caller */
Next ow_stateFreeMapObject_80AA0FC(void) {
    UnscalableResult released = release_map_object_ow_stateFreeMapObject_80AA0FC(G(OverworldMapObject, R5));
    R2 = released.flag_word;
    R3 = released.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── palette_copyTableRow_80AA104 ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

/* Size of one palette-table row in bytes. */
enum { PALETTE_ROW_BYTES = 8 };

/* Copy the 8-byte palette-table row selected by rowIndex into the palette copy
 * work buffer. Returns the byte that the backwards copy reports. */
static u8 copy_palette_row_bytes(u32 rowIndex) {
    /* the ROM row table has no typed declaration */
    const u8 *row = byte_80AA11C + rowIndex * PALETTE_ROW_BYTES;
    return copy_bytes_backward(row, paletteCopyWorkBuffer, PALETTE_ROW_BYTES);
}

/* Load a palette-table row into the work buffer. Always returns 0. */
u32 copy_palette_table_row(u32 rowIndex) {
    copy_palette_row_bytes(rowIndex);
    return 0;
}

Next palette_copyTableRow_80AA104(void) {
    R3 = copy_palette_row_bytes(R0);
    R1 = A_paletteCopyWorkBuffer;
    R2 = 0;
    RETURN_TO_CALLER();
}

/* ── object_readPaletteWorkByteShifted_80AA134 ── */
/* Read a signed byte from the palette copy work buffer and return it
 * shifted into the upper halfword (value << 16). */
u32 get_palette_work_byte_shifted(u32 offset) {
    s32 value = paletteCopyWorkBuffer[offset];

    return value << 16;
}

/* object_readPaletteWorkByteShifted_80AA134(r0 = byte offset into paletteCopyWorkBuffer) -> r0 */
Next object_readPaletteWorkByteShifted_80AA134(void) {
    R0 = get_palette_work_byte_shifted(R0);
    RETURN_TO_CALLER();
}

/* ── ow_dispatchRevealObjectState_80AA140 ── */
/* the handlers of off_80AA154 (typed functions, called directly) */
void init_ow_object_sprite(OverworldMapObject *object);
void reveal_object_on_flag(ObjectHeader *obj);
void update_object_free_on_frame_flag(ObjectHeader *object);

/* Selectors of off_80AA154 (a byte offset; the ROM words, in order: 0x080aa161, 0x080aa195, 0x080aa1c9). */
enum {
    RUN_OW_INIT_REVEAL_OBJECT_SPRITE_80AA160 = 0,
    RUN_OBJECT_REVEAL_ON_FLAG = 4,
    RUN_OBJECT_UPDATE_FREE_ON_FRAME_FLAG = 8,
};

/* Run the handler for the reveal object's current state. */
static void dispatch_reveal_object_state(OverworldMapObject *object, ObjectHeader *obj, ObjectHeader *object_2) {
    u32 state = object->CurState;

    switch (state) {
    case RUN_OW_INIT_REVEAL_OBJECT_SPRITE_80AA160:
        init_ow_object_sprite(object);
        break;
    case RUN_OBJECT_REVEAL_ON_FLAG:
        reveal_object_on_flag(obj);
        break;
    case RUN_OBJECT_UPDATE_FREE_ON_FRAME_FLAG:
        update_object_free_on_frame_flag(object_2);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2003b5f0) */
        break;
    }
}

/* ow_dispatchRevealObjectState_80AA140(r5 = object) */
Next ow_dispatchRevealObjectState_80AA140(void) {
    dispatch_reveal_object_state(G(OverworldMapObject, R5), G(ObjectHeader, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── ow_initRevealObjectSprite_80AA160 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void reveal_object_on_flag(ObjectHeader *obj);

enum {
    REVEAL_OBJECT_SPRITE_LOAD_FLAGS = 0x80,
    REVEAL_OBJECT_SPRITE_CATEGORY = 0x1C,
    REVEAL_OBJECT_SPRITE_INDEX = 0x82,
    REVEAL_OBJECT_ANIMATION = 2,
    REVEAL_OBJECT_STATE_INITIALIZED = 4
};

/* Set up an overworld object's sprite: load it, start its animation without a
 * shadow, place it on the right layer, then reveal it if its flag allows. */
void init_ow_object_sprite(OverworldMapObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(REVEAL_OBJECT_SPRITE_LOAD_FLAGS, REVEAL_OBJECT_SPRITE_CATEGORY,
                                   REVEAL_OBJECT_SPRITE_INDEX, header);
    set_sprite_animation_sprite_setAnimation(header, REVEAL_OBJECT_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* The layer effect reads the object's position and picks the priority
     * that the sprite is then given. */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&object->X);
    set_sprite_priority_sprite_setPriority_8002E14(priority, header);

    object->CurState = REVEAL_OBJECT_STATE_INITIALIZED;
    reveal_object_on_flag(header);
}

/* ow_initRevealObjectSprite_80AA160(r5 = overworld object) */
Next ow_initRevealObjectSprite_80AA160(void) {
    init_ow_object_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_revealOnFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntryFlagPair groundman_entry_flag_pair(u32 add_value);
/* generated wrapper: groundmanMinigame_getEntryFlagPair_8143B5E calls its typed function groundman_entry_flag_pair directly (C values, no guest registers) */
static inline u32 call_groundmanMinigame_getEntryFlagPair_8143B5E(u32 add_value) {
    return groundman_entry_flag_pair(add_value).first;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_object_revealOnFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_revealOnFlag(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    REVEAL_OBJ_ANIM_REVEALED = 1,
    REVEAL_OBJ_STATE_REVEALED = 8,
    REVEAL_SHAKE_INTENSITY = 2,
    REVEAL_SHAKE_DURATION = 0x14,
    REVEAL_SOUND = 0x17B
};

/* Once the object's event flag is set, switch it to its revealed animation with a screen
 * shake and sound effect. The sprite is updated either way, and that update is returned. */
static SpriteUpdateResult reveal_object_and_update(ObjectHeader *obj) {
    OverworldMapObject *map_object = (OverworldMapObject *)obj;
    /* Param1: which GroundMan minigame entry this object belongs to */
    u32 flag = call_groundmanMinigame_getEntryFlagPair_8143B5E(map_object->Param1);

    if (!call_TestEventFlag_object_revealOnFlag(flag)) { /* the flag is set */
        call_sprite_setAnimation_object_revealOnFlag(REVEAL_OBJ_ANIM_REVEALED, obj);
        load_sprite_animation_data_sprite_loadAnimationData(obj);

        /* the sound effect takes the value that the shake setup returns as its parameter */
        u32 sound_param = camera_initShakeEffect(REVEAL_SHAKE_INTENSITY, REVEAL_SHAKE_DURATION);
        play_sound_effect(REVEAL_SOUND, sound_param);

        map_object->CurState = REVEAL_OBJ_STATE_REVEALED;
    }

    return sprite_update_frame(obj);
}

void reveal_object_on_flag(ObjectHeader *obj) {
    reveal_object_and_update(obj);
}

/* object_revealOnFlag(r5 = object); r2 is left as the sprite update sets it */
Next object_revealOnFlag(void) {
    R2 = reveal_object_and_update(G(ObjectHeader, R5)).palette_record;
    RETURN_TO_CALLER();
}

/* ── object_updateFreeOnFrameFlag ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Frame-parameter bit that asks for the object to be freed. */
#define FRAME_FLAG_FREE_OBJECT 0x80

/* Free the overworld map object if its current animation frame carries the
 * free flag, then advance its sprite (this still happens on the freeing frame). */
static SpriteUpdateResult free_on_frame_flag_and_update_sprite(ObjectHeader *object) {

    ObjectHeader *header = object;

    if (read_sprite_frame_params(header).attr_flags & FRAME_FLAG_FREE_OBJECT) {
        free_overworld_map_object_FreeOverworldMapObject(object);
    }

    return sprite_update_frame(header);
}

void update_object_free_on_frame_flag(ObjectHeader *object) {
    free_on_frame_flag_and_update_sprite(object);
}

/* object_updateFreeOnFrameFlag(object in the R5 register) -> R2 as left by sprite_update */
Next object_updateFreeOnFrameFlag(void) {
    R2 = free_on_frame_flag_and_update_sprite(G(ObjectHeader, R5)).palette_record;
    RETURN_TO_CALLER();
}

/* ── object_dispatchStateHandler_80AA1E0 ── */
void npc_init_sprite_and_save_home_pos_with_expire_timer(OverworldMapObject *npc_addr, u32 *expire_timer);
u32 run_expire_timer(OverworldMapObject *object);
SpriteUpdateResult arm_landing_wait_and_update_sprite(OverworldMapObject *sprite);
SpriteUpdateResult run_wait_timer(OverworldMapObject *object);

/* The state byte is a byte offset into the handler table, so the states step by 4. */
enum { STATE_INIT_sub_80AA1E0 = 0, STATE_FALL = 4, STATE_ARM_WAIT = 8, STATE_WAIT = 12 };

/* Run the handler for this map object's current state.
 * last_sub_frame is set by the last of these calls: update_object_on_timer, update_sprite_frame_sub_80AA282, wait_timer_step_object_waitTimerUpdate; it stays as it is when there is none. */
static void run_object_state(OverworldMapObject *object, OverworldMapObject *object_addr, u32 *last_sub_frame) {
    switch (object->CurState) {
    case STATE_INIT_sub_80AA1E0:
        npc_init_sprite_and_save_home_pos_with_expire_timer(object, last_sub_frame);
        break;
    case STATE_FALL:
        u32 expire_timer = run_expire_timer(object);
        *last_sub_frame = expire_timer;
        break;
    case STATE_ARM_WAIT:
        *last_sub_frame = arm_landing_wait_and_update_sprite(object).last_sub_frame;
        break;
    case STATE_WAIT:
        *last_sub_frame = run_wait_timer(object_addr).last_sub_frame;
        break;
    default:
        break; /* past the end of the table: never happens */
    }
}

Next object_dispatchStateHandler_80AA1E0(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    run_object_state(G(OverworldMapObject, R5), G(OverworldMapObject, R5), &R3);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── npc_initSpriteAndSaveHomePos_80AA204 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_npc_initSpriteAndSaveHomePos_80AA204(u32 animationIndex,
                                                                                 ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 run_expire_timer(OverworldMapObject *object);
/* generated wrapper: object_updateOnTimerExpire calls its typed function update_object_on_timer directly (C values, no guest registers) */
static inline void call_object_updateOnTimerExpire(OverworldMapObject *object, u32 *expire_timer) {
    *expire_timer = run_expire_timer(object);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

enum {
    NPC_SPRITE_LOAD_FLAGS_npc_initSpriteAndSaveHomePos_80AA204 = 0x80,
    NPC_SPRITE_CATEGORY_npc_initSpriteAndSaveHomePos_80AA204 = 0x1C,
    NPC_SPRITE_INDEX_npc_initSpriteAndSaveHomePos_80AA204 = 0x82,
    NPC_INITIAL_ANIMATION = 0
};

/* NPC initialisation: load its sprite, apply the layer effect for where it
 * stands, remember its spawn point as "home" and move on to the update state.
 * expire_timer is set from the last update_object_on_timer call. */
void npc_init_sprite_and_save_home_pos_with_expire_timer(OverworldMapObject *npc_addr, u32 *expire_timer) {
    ObjectHeader *header = (ObjectHeader *)npc_addr;

    npc_addr->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(NPC_SPRITE_LOAD_FLAGS_npc_initSpriteAndSaveHomePos_80AA204,
                                   NPC_SPRITE_CATEGORY_npc_initSpriteAndSaveHomePos_80AA204,
                                   NPC_SPRITE_INDEX_npc_initSpriteAndSaveHomePos_80AA204, header);
    call_sprite_setAnimation_npc_initSpriteAndSaveHomePos_80AA204(NPC_INITIAL_ANIMATION, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* the layer effect is chosen from the object's coordinates */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&npc_addr->X);
    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)npc_addr);

    /* home position = spawn position */
    s32 x = npc_addr->X;
    s32 y = npc_addr->Y;
    s32 z = npc_addr->Z;
    npc_addr->ExtraWord28 = x;
    npc_addr->ExtraWord2c = y;
    npc_addr->ExtraWord30 = z;

    npc_addr->Timer = 0;
    npc_addr->CurState = CUR_STATE_UPDATE;

    /* what this leaves behind is also what this function returns */
    call_object_updateOnTimerExpire(npc_addr, expire_timer);
}

/* The same for callers that do not need expire_timer. */
void npc_init_sprite_and_save_home_pos(OverworldMapObject *npc_addr) {
    u32 expire_timer = 0;
    npc_init_sprite_and_save_home_pos_with_expire_timer(npc_addr, &expire_timer);
}

/* npc_initSpriteAndSaveHomePos_80AA204(r5 = NPC object) */
Next npc_initSpriteAndSaveHomePos_80AA204(void) {
    npc_init_sprite_and_save_home_pos_with_expire_timer(G(OverworldMapObject, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── object_updateOnTimerExpire ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    TIMER_STEP = 5 << 16, /* 5.0 in 16.16 fixed point, per frame */
    EXPIRE_ANIMATION = 1,
    EXPIRE_SHAKE_MAGNITUDE = 1,
    EXPIRE_SHAKE_FRAMES = 10,
    EXPIRE_FIRST_SOUND = 0xDA,
    EXPIRE_SECOND_SOUND = 0xC0,
    /* state of an overworld map object once its timer has run out; the shared names of this
     * value are for battle objects and NPCs */
    MAP_OBJECT_STATE_EXPIRED = 8
};

/* Counts the object's timer (kept in Z) down each frame. When it runs out, it clears the
 * timer, starts the expire animation, shakes the camera, plays two sound effects and moves
 * the object to its expired state. Then it always updates the sprite.
 * Returns the index of the last sub-frame the sprite update read. */
u32 run_expire_timer(OverworldMapObject *object) {
    s32 timer = object->Z;
    object->Z = timer - TIMER_STEP;

    if (timer < TIMER_STEP) {
        object->Z = 0;
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, EXPIRE_ANIMATION);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);

        /* the sound calls take on what the camera shake call returns */
        u32 sound_param = camera_initShakeEffect(EXPIRE_SHAKE_MAGNITUDE, EXPIRE_SHAKE_FRAMES);
        play_sound_effect(EXPIRE_FIRST_SOUND, sound_param);
        play_sound_effect(EXPIRE_SECOND_SOUND, sound_param);

        object->CurState = MAP_OBJECT_STATE_EXPIRED;
    }

    return sprite_update_frame((ObjectHeader *)object).last_sub_frame;
}

void update_object_on_timer(OverworldMapObject *object) {
    run_expire_timer(object);
}

/* The original pops r4-r7 on return, so the entry values of the preserved registers are
 * put back after the calls. */
Next object_updateOnTimerExpire(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7, entry_r5 = R5;
    R3 = run_expire_timer(G(OverworldMapObject, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80AA282 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
RngStep advance_rng_GetRNG(void);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    FRAME_FLAG_LANDING = 0x80, /* frame attribute: the falling object has landed */
    WAIT_TIMER_RANDOM_MASK = 0x1F,
    WAIT_TIMER_MIN_FRAMES = 8, /* the landing wait is 8..39 frames */
    STATE_LANDING_WAIT = 0x0C
};

/* On a landing frame, arm a random wait timer and move the object to the
 * waiting state. The sprite is then updated on every call. */
SpriteUpdateResult arm_landing_wait_and_update_sprite(OverworldMapObject *sprite) {
    u32 frame_flags = read_sprite_frame_params((ObjectHeader *)sprite).attr_flags;

    if (frame_flags & FRAME_FLAG_LANDING) {
        sprite->Flags = OBJECT_FLAG_ACTIVE;
        u32 random = advance_rng_GetRNG().result;
        sprite->Timer = (random & WAIT_TIMER_RANDOM_MASK) + WAIT_TIMER_MIN_FRAMES;
        sprite->CurState = STATE_LANDING_WAIT;
    }

    return sprite_update_frame((ObjectHeader *)sprite);
}

void update_sprite_frame_sub_80AA282(OverworldMapObject *sprite) {
    arm_landing_wait_and_update_sprite(sprite);
}

Next sub_80AA282(void) {
    SpriteUpdateResult update = arm_landing_wait_and_update_sprite(G(OverworldMapObject, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_waitTimerUpdate ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* object_waitTimerUpdate: 080AA2A8-080AA2D8 THUMB, bn6f asm29.s:11205
 * Counts down the object's wait timer. When it runs out, switches the object
 * to its post-wait state, reloads its animation, and copies the saved
 * position words into the active slots. Always ends by running sprite_update. */

enum {
    WAIT_OVER_ANIMATION = 0, /* animation restarted when the wait ends */
    STATE_AFTER_WAIT = 4     /* state entered after the wait */
};

/* The three position words of an object, layout as this function uses it. */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} WaitPosition;

SpriteUpdateResult run_wait_timer(OverworldMapObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    s32 frames_before = object->Timer;
    object->Timer--;

    /* Still waiting: just update the sprite. */
    if (frames_before <= 1) {
        /* Wait over: set the object's flags and reload the animation. */
        object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);
        set_sprite_animation_sprite_setAnimation(header, WAIT_OVER_ANIMATION);
        load_sprite_animation_data_sprite_loadAnimationData(header);

        /* Copy the saved position into the active one. */
        *(WaitPosition *)&object->X = *(WaitPosition *)&object->ExtraWord28;

        object->CurState = STATE_AFTER_WAIT;
    }

    return sprite_update_frame(header);
}

void wait_timer_step_object_waitTimerUpdate(OverworldMapObject *object) {
    run_wait_timer(object);
}

Next object_waitTimerUpdate(void) {
    SpriteUpdateResult update = run_wait_timer(G(OverworldMapObject, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_object_dispatchSpriteState3_80AA2D8 ── */
void init_sprite_state3(OverworldMapObject *object);
void refresh_npc_sprite(Rec_refresh_npc_sprite_record *record);
UnscalableResult free_map_object_ow_deleteMapObject(OverworldMapObject *mapObject);

/* Run the sprite-state-3 handler picked by the object's current state byte:
 * initialize its sprite, refresh it each frame, or delete the map object. */
static void dispatch_sprite_state3(OverworldMapObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_sprite_state3(object);
        break;
    case CUR_STATE_UPDATE:
        /* the NPC refresh views the same map object through its own record layout */
        refresh_npc_sprite((Rec_refresh_npc_sprite_record *)object);
        break;
    case CUR_STATE_DESTROY:
        free_map_object_ow_deleteMapObject(object);
        break;
    default:
        /* outside the handler table */
        break;
    }
}

/* battle_object_dispatchSpriteState3_80AA2D8(r5 = overworld map object) */
Next battle_object_dispatchSpriteState3_80AA2D8(void) {
    u32 entry_r4 = R4;
    dispatch_sprite_state3(G(OverworldMapObject, R5));
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── object_initSpriteState3_80AA2F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_object_initSpriteState3_80AA2F8(u32 flags2, u32 category, u32 index,
                                                                             ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initSpriteState3_80AA2F8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_initSpriteState3_80AA2F8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
void refresh_npc_sprite(Rec_refresh_npc_sprite_record *record);

/* object_initSpriteState3_80AA2F8: 080AA2F8-080AA322 THUMB.
 * Sets up an overworld map object: marks it active and visible, loads its sprite,
 * starts animation 0 with its animation data and no shadow, moves it to state 4,
 * then runs the follow-up NPC sprite refresh. */

enum {
    MAP_SPRITE_LOAD_FLAGS = 0x80,
    MAP_SPRITE_CATEGORY = 0x1C,
    MAP_SPRITE_INDEX = 0x98,
    /* state of an overworld map object once its sprite is set up (the shared
     * state names are for battle and NPC objects) */
    MAP_OBJECT_STATE_READY = 4,
    /* mode the NPC sprite refresh runs in after this setup */
    NPC_REFRESH_MODE_INIT = 1
};

void init_sprite_state3(OverworldMapObject *object) {
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    call_sprite_load_object_initSpriteState3_80AA2F8(MAP_SPRITE_LOAD_FLAGS, MAP_SPRITE_CATEGORY, MAP_SPRITE_INDEX,
                                                     (ObjectHeader *)object);

    /* Start on animation 0. */
    object->Param1 = 0;
    call_sprite_setAnimation_object_initSpriteState3_80AA2F8(0, (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    call_sprite_noShadow_object_initSpriteState3_80AA2F8((ObjectHeader *)object);

    object->CurState = MAP_OBJECT_STATE_READY;
    refresh_npc_sprite((Rec_refresh_npc_sprite_record *)object);
}

/* object_initSpriteState3_80AA2F8(r5 = object) */
Next object_initSpriteState3_80AA2F8(void) {
    u32 entry_r4 = R4;
    R4 = NPC_REFRESH_MODE_INIT; /* the sprite refresh takes its mode here */
    init_sprite_state3(G(OverworldMapObject, R5));
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── ow_npc_updateSpriteForCutscene_80AA322 ── */
u32 check_story_event_flags(void);

u32 check_original_cutscene_script_pos(u32 scriptPos, u32 *posOut, u32 *flagOut);
/* generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F70 calls its typed function check_original_cutscene_script_pos directly (C values, no guest registers) */
static inline bool call_cutscene_checkOriginalCutsceneScriptPos_8036F70_sub_80AA322(u32 scriptPos) {
    u32 posOut;
    u32 flagOut;
    u32 result = check_original_cutscene_script_pos(scriptPos, &posOut, &flagOut);
    return result == 0;
}

u32 apply_layer_effect_to_ow_object(LayerPoint *object);

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline void call_sprite_setPriority_8002E14_sub_80AA322(u32 priority, ObjectHeader *object) {
    set_sprite_priority_sprite_setPriority_8002E14(priority, object);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline void call_sprite_update_sub_80AA322(ObjectHeader *header) {
    sprite_update_frame(header);
}

/* Word indices in eOverworldNPCObjects of the NPC position copied into the sprite. */
enum {
    NPC_POSITION_X_WORD = 9,
    NPC_POSITION_Y_WORD = 10,
    NPC_POSITION_Z_WORD = 11,
};

/* Show or hide the cutscene NPC's sprite, move it to the NPC's position and animate it. */
void refresh_npc_sprite(Rec_refresh_npc_sprite_record *record) {
    u32 objectFlags = OBJECT_FLAG_ACTIVE;

    /* The sprite is made visible only if the story event gate returns 0 and both cutscene script checks pass. */
    if (check_story_event_flags() == 0 &&
        call_cutscene_checkOriginalCutsceneScriptPos_8036F70_sub_80AA322(A_homePagesNpcCutsceneScript_8088514) &&
        call_cutscene_checkOriginalCutsceneScriptPos_8036F70_sub_80AA322(A_homePagesFirstVisitCutsceneScript_8088708)) {
        objectFlags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    }

    record->unk_00 = objectFlags;

    /* Read the whole position before writing any of it. */
    u32 npcX = eOverworldNPCObjects[NPC_POSITION_X_WORD];
    u32 npcY = eOverworldNPCObjects[NPC_POSITION_Y_WORD];
    u32 npcZ = eOverworldNPCObjects[NPC_POSITION_Z_WORD];
    record->unk_0C = npcX;
    record->unk_10 = npcY;
    record->unk_14 = npcZ;

    /* The layer at the new position gives the sprite's priority. */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&record->unk_0C);
    call_sprite_setPriority_8002E14_sub_80AA322(priority, (ObjectHeader *)record);
    call_sprite_update_sub_80AA322((ObjectHeader *)record);
}

/* ow_npc_updateSpriteForCutscene_80AA322: the object is in r5. r10 and r11 are left as the callees leave them. */
Next ow_npc_updateSpriteForCutscene_80AA322(void) {
    refresh_npc_sprite(G(Rec_refresh_npc_sprite_record, R5));
    RETURN_TO_CALLER();
}

/* ── ow_deleteMapObject ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free an overworld map object and hand back what the free routine reports. */
UnscalableResult free_map_object_ow_deleteMapObject(OverworldMapObject *mapObject) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)mapObject);
}

Next ow_deleteMapObject(void) {
    UnscalableResult freed = free_map_object_ow_deleteMapObject(G(OverworldMapObject, R5));
    R2 = freed.flag_word;
    R3 = freed.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── npc_dispatchHandlerBySelector_80AA374 ── */
/* the handlers of off_80AA388 (typed functions, called directly) */
void init_copybot_state(OverworldMapObject *state);
void update_timed_sequence(OverworldMapObject *object);
UnscalableResult release_overworld_object(OverworldMapObject *objectId);
/* Jump-table dispatch: the current state byte of the object is a byte offset
 * into a table of handler code addresses. */

/* Selectors of off_80AA388 (a byte offset; the ROM words, in order: 0x080aa395, 0x080aa403, 0x080aa4b9). */
enum {
    RUN_COPY_BOT_INIT_WORK_AREA_80AA394 = 0,
    RUN_OVERWORLD_OBJECT_TICK_TIMED_SEQUENCE_80AA402 = 4,
    RUN_NPC_RELEASE_OVERWORLD_OBJECT_80AA4B8 = 8,
};

/* The release handler's leftover values replace the previous ones in every bit. */
#define REPLACE_ALL_BITS 0xFFFFFFFF

/* Look up the handler for the object's current state and call it. */
static void dispatch_record_handler(BattleObject *obj, OverworldMapObject *state, HandlerLeftovers *left) {
    UnscalableResult freed;
    u32 stateOffset = obj->CurState;
    /* Table of handler addresses, indexed by byte offset */
    switch (stateOffset) {
    case RUN_COPY_BOT_INIT_WORK_AREA_80AA394:
        init_copybot_state(state);
        break;
    case RUN_OVERWORLD_OBJECT_TICK_TIMED_SEQUENCE_80AA402:
        update_timed_sequence(state);
        break;
    case RUN_NPC_RELEASE_OVERWORLD_OBJECT_80AA4B8:
        freed = release_overworld_object(state);
        *left = (HandlerLeftovers){freed.mask_or_addr, freed.flag_word, freed.offset_or_mask, REPLACE_ALL_BITS};
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2003b5f0) */
        break;
    }
}

/* npc_dispatchHandlerBySelector_80AA374(r5 = object) */
Next npc_dispatchHandlerBySelector_80AA374(void) {
    HandlerLeftovers left = {0};
    dispatch_record_handler(G(BattleObject, R5), G(OverworldMapObject, R5), &left);
    R2 = (R2 & ~left.done_mask) | left.third;
    R3 = (R3 & ~left.done_mask) | left.fourth;
    RETURN_TO_CALLER();
}

/* ── copyBot_initWorkArea_80AA394 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_80AA394(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 setup_object_sprite_overworldObject_loadSprite_80AA3C2(u32 entry_index, OverworldMapObject *object);
void update_timed_sequence(OverworldMapObject *object);

enum {
    COPYBOT_MODE_ACTIVE = 0,     /* EVENT_COPYBOT_ACTIVE is set */
    COPYBOT_MODE_INACTIVE = 2,   /* EVENT_COPYBOT_ACTIVE is clear */
    COPYBOT_SPRITE_ENTRY = 0,    /* sprite entry loaded at start */
    COPYBOT_TIMER_FRAMES = 0x5A, /* starting timer of the Copy Bot */
    COPYBOT_STATE_UPDATE = 4     /* state of this map object; the shared names belong to battle and NPC objects */
};

/* Start the Copy Bot state block. Picks the mode from the EVENT_COPYBOT_ACTIVE
 * flag, loads the sprite, writes the starting timer and state fields, then
 * runs the first tick of the timed sequence. */
void init_copybot_state(OverworldMapObject *state) {
    state->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    u32 mode = COPYBOT_MODE_ACTIVE;
    if (call_TestEventFlagFromImmediate_sub_80AA394(EVENT_COPYBOT_ACTIVE >> 8, EVENT_COPYBOT_ACTIVE & 0xFF)) {
        mode = COPYBOT_MODE_INACTIVE;
    }
    state->Param2 = mode;

    setup_object_sprite_overworldObject_loadSprite_80AA3C2(COPYBOT_SPRITE_ENTRY, state);

    state->Timer = COPYBOT_TIMER_FRAMES;
    state->ExtraWord28 = 1;
    state->CurState = COPYBOT_STATE_UPDATE;

    update_timed_sequence(state);
}

/* copyBot_initWorkArea_80AA394(r5 = state block) */
Next copyBot_initWorkArea_80AA394(void) {
    u32 saved_r4 = R4;
    init_copybot_state(G(OverworldMapObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── overworldObject_loadSprite_80AA3C2 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

enum {
    SPRITE_ENTRY_SIZE = 8,   /* bytes per entry of byte_80AA430 */
    SPRITE_ENTRY_RESULT = 4, /* entry byte handed back to the caller */
    NO_SPRITE_CATEGORY = 0xFF,
    FULL_ANIM_CATEGORY = 0x18, /* this category uses the animation number unhalved */
    SPRITE_LOAD_FLAGS = 0x80   /* flags the overworld object's sprite is loaded with */
};

/* Load and set up the sprite of an overworld object from entry `entry_index` of
 * byte_80AA430. Returns the entry's byte 4, or 0xFF if the entry names no sprite.
 * `priority_mask` receives the mask from setting the sprite priority and is left
 * alone if there is no sprite. */
u32 setup_sprite_from_entry(u32 entry_index, OverworldMapObject *object, u32 *priority_mask) {
    const u8 *entry = &byte_80AA430[entry_index * SPRITE_ENTRY_SIZE];
    const u8 *sprite = entry + object->Param2; /* { category, index } */
    u32 category = *sprite;

    if (category == NO_SPRITE_CATEGORY) {
        return category;
    }

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS, category, sprite[1], (ObjectHeader *)object);

    u32 animation = object->Param1;
    if (*sprite != FULL_ANIM_CATEGORY) {
        animation >>= 1;
    }

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_shadow_flags((ObjectHeader *)object);

    /* give the sprite the priority of the map layer the object stands on */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&object->X);
    *priority_mask = set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)object).priorityMask;

    return entry[SPRITE_ENTRY_RESULT];
}

/* Set up an overworld object's sprite, for callers that only need the entry's result byte. */
u32 setup_object_sprite_overworldObject_loadSprite_80AA3C2(u32 entry_index, OverworldMapObject *object) {
    u32 priority_mask = 0;
    return setup_sprite_from_entry(entry_index, object, &priority_mask);
}

/* overworldObject_loadSprite_80AA3C2(r0 = sprite entry index, r5 = overworld object) -> r1, r2 */
Next overworldObject_loadSprite_80AA3C2(void) {
    u32 priority_mask = R2;
    R1 = setup_sprite_from_entry(R0, G(OverworldMapObject, R5), &priority_mask);
    R2 = priority_mask;
    RETURN_TO_CALLER();
}

/* ── overworldObject_tickTimedSequence_80AA402 ── */
u32 setup_sprite_from_entry(u32 entry_index, OverworldMapObject *object, u32 *priority_mask);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    SEQ_END = 0xFF,         /* step duration that marks the end of the sequence */
    SEQ_STEP_SOUND = 0x1CE, /* sound effect played on each new step */
};

/* Count down the current step's timer. When it runs out, load the sprite for the next step:
 * unless the sequence has ended, play a sound and advance the step index.
 * The timer is reloaded with the step's duration (or the end marker).
 * The sprite is updated every frame. */
static SpriteUpdateResult tick_timed_sequence(OverworldMapObject *object, u32 priority_mask) {
    s32 timer = object->Timer;

    object->Timer = timer - 1;
    if (timer < 1) {
        u32 duration = setup_sprite_from_entry(object->ExtraWord28, object, &priority_mask);

        if (duration != SEQ_END) {
            play_sound_effect(SEQ_STEP_SOUND, priority_mask);
            object->ExtraWord28++;
        }
        object->Timer = duration;
    }

    return sprite_update_frame((ObjectHeader *)object);
}

/* One frame of the object's timed sequence, for C callers that have no priority mask to hand on. */
void update_timed_sequence(OverworldMapObject *object) {
    tick_timed_sequence(object, 0);
}

/* overworldObject_tickTimedSequence_80AA402(r5 = object, r2 = priority mask) -> r2 as the sprite update leaves it */
Next overworldObject_tickTimedSequence_80AA402(void) {
    u32 saved_r4 = R4; /* the callees can change r4; the caller expects it kept */
    R2 = tick_timed_sequence(G(OverworldMapObject, R5), R2).palette_record;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── npc_releaseOverworldObject_80AA4B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline UnscalableResult call_FreeOverworldMapObject_npc_releaseOverworldObject_80AA4B8(OverworldMapObject *r5) {
    return free_overworld_map_object_FreeOverworldMapObject(((ObjectHeader *)r5));
}

/* Frees the map object in `objectId`. The free routine's results and flags
 * are left in the registers by the call, as the original leaves them. */
UnscalableResult release_overworld_object(OverworldMapObject *objectId) {
    return call_FreeOverworldMapObject_npc_releaseOverworldObject_80AA4B8(objectId);
}

/* npc_releaseOverworldObject_80AA4B8(r5 = object id); returns to the caller. */
Next npc_releaseOverworldObject_80AA4B8(void) {
    UnscalableResult result = release_overworld_object(G(OverworldMapObject, R5));
    R2 = result.flag_word;
    R3 = result.offset_or_mask;
    RETURN_TO_CALLER();
}
