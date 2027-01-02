/*
 * battle/objects/navi_helpers.c
 * Linked helper sprites of GroundMan, EraseMan, ProtoMan, ChargeMan and Gregar, with the start of the Sensor
 * chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x61_80E7788 ── */
u32 adopt_sprite_from_related(BattleObject *obj);
void sync_related_sprite(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Run the current state, then update the object's sprite: by the paused rules
 * when Param1 is 0, else by the time stop rules. */
static void battle_object_state_tick(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        adopt_sprite_from_related(object);
        break;
    case CUR_STATE_UPDATE:
        sync_related_sprite(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* past the state table: out of domain */
        break;
    }

    if (object->Param1 == 0) {
        /* the leftover values and flags passed here only reach results nobody reads */
        step_paused_sprite(object);
    } else {
        ObjectHeader *header = (ObjectHeader *)object;

        update_sprite_timestop_object_updateSpriteTimestop(header, header, object);
    }
}

/* t4_0x61_80E7788(r5 = object) */
Next t4_0x61_80E7788(void) {
    battle_object_state_tick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_adoptSpriteFromRelated ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

/* Arguments of sprite_load for the sprite this function gives the object. */
enum { ADOPTED_SPRITE_LOAD_FLAGS = 0x80, ADOPTED_SPRITE_CATEGORY = 0x10, ADOPTED_SPRITE_INDEX = 0x4F };

/* object_adoptSpriteFromRelated: give this object the sprite of its related object.
 * Copies the related object's 12-byte position block, loads the sprite,
 * starts it on animation 0 and palette 0, applies the object's flip, takes the
 * related object's visibility flag and enters the update state.
 * Returns the object's address. */
u32 adopt_sprite_from_related(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;
    ObjectHeader *header = (ObjectHeader *)obj;

    /* Copy the three position words from the related object (read all, then write). */
    Rec_adopt_sprite_from_related_srcBlock position = *(Rec_adopt_sprite_from_related_srcBlock *)&(related)->XCoord;
    *(Rec_adopt_sprite_from_related_srcBlock *)&(obj)->XCoord = position;

    /* Load the sprite and its animation data, without a shadow. */
    load_object_sprite_sprite_load(ADOPTED_SPRITE_LOAD_FLAGS, ADOPTED_SPRITE_CATEGORY, ADOPTED_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Make the object visible and reset its animation. */
    header->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* Palette 0, then apply the flip the object reports. */
    set_sprite_palette(0, header);
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* The visibility flag comes from the related object; clear ours and take its bit. */
    u32 ownFlags = header->Flags & ~OBJECT_FLAG_VISIBLE;
    ObjectHeader *source = ((ObjectHeader *)obj->RelatedObject1Ptr);
    u32 relatedFlags = source->Flags & OBJECT_FLAG_VISIBLE;
    header->Flags = ownFlags | relatedFlags;

    /* Set the state machine to the update state. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)obj;
}

/* object_adoptSpriteFromRelated: r5 = object. Returns r5 = object. */
Next object_adoptSpriteFromRelated(void) {
    R5 = adopt_sprite_from_related(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_mirrorRelatedObjectSprite_80E7816 ── */
/* typed functions of the game functions it calls */
BattleOverResult check_battle_over(void);

u32 sprite_palette_of_object(ObjectHeader *object_addr);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette_sub_80E7816(ObjectHeader *object_addr) {
    return sprite_palette_of_object(object_addr);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);

u16 get_sprite_color_shader(BattleObject *object);
/* generated wrapper: sprite_getColorShader calls its typed function get_sprite_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_getColorShader_sub_80E7816(BattleObject *object) {
    return get_sprite_color_shader(object);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);

/* Mirror the linked object's sprite state onto this battle object, then destroy the
 * object if its linked action no longer matches or the battle-over check is nonzero.
 * The linked object pointer is re-read at each use, as the original does. */

static BattleObject *related_object_sub_80E7816(BattleObject *object) {
    return object->RelatedObject1Ptr;
}

static void set_state_destroy(BattleObject *object) {
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

void sync_related_sprite(BattleObject *object) {
    /* A nonzero battle-over check destroys this object and stops. */
    if (check_battle_over().result != 0) {
        set_state_destroy(object);
        return;
    }

    /* Copy the position from the linked object. */
    BattleObject *source = related_object_sub_80E7816(object);
    u32 x = source->XCoord;
    u32 y = source->YCoord;
    u32 z = source->ZCoord;
    object->XCoord = x;
    object->YCoord = y;
    object->ZCoord = z;

    /* Keep our own header flags except visibility, which comes from the linked object. */
    u32 ownFlags = object->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 linkedVisible = related_object_sub_80E7816(object)->Flags & OBJECT_FLAG_VISIBLE;
    object->Flags = ownFlags | linkedVisible;

    /* Palette, color shader and final palette come from the linked sprite. */
    u32 palette = call_sprite_getPalette_sub_80E7816((ObjectHeader *)related_object_sub_80E7816(object));
    set_sprite_palette(palette, (ObjectHeader *)object);
    u32 colorShader = call_sprite_getColorShader_sub_80E7816(related_object_sub_80E7816(object));
    set_color_shader(colorShader, (ObjectHeader *)object);
    u32 finalPalette = sprite_palette_of((ObjectHeader *)related_object_sub_80E7816(object));
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)object, finalPalette);

    /* Apply the linked sprite's mosaic setting. */
    SpriteFlagMosaic flagMosaic =
        read_sprite_flag10_and_mosaic_high((ObjectHeader *)related_object_sub_80E7816(object));
    apply_mosaic(flagMosaic.mosaic_high, flagMosaic.sprite_flag10, (ObjectHeader *)object);

    /* Copy the direction flip from the linked object, then apply the flip. */
    u32 linkedDirectionFlip = related_object_sub_80E7816(object)->DirectionFlip;
    object->DirectionFlip = linkedDirectionFlip;
    u32 facing = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(facing, (uintptr_t)object);

    /* Alpha comes from the linked sprite. */
    MosaicScalingResult scaling = get_mosaic_scaling_params((ObjectHeader *)related_object_sub_80E7816(object));
    sprite_set_alpha(scaling.scalingParam, scaling.spriteFlags, (ObjectHeader *)object);

    /* Stay alive while Param1 is set, or while the linked action matches Param2. */
    if (object->Param1 != 0) {
        return;
    }
    if (related_object_sub_80E7816(object)->CurAction == object->Param2) {
        return;
    }
    set_state_destroy(object);
}

/* battle_mirrorRelatedObjectSprite_80E7816: r5 = battle object. Outputs none; clobbers the scratch registers. */
Next battle_mirrorRelatedObjectSprite_80E7816(void) {
    sync_related_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedChildObject_80E7896 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object type spawned by this routine */
enum { SPAWNED_TYPE4_ID_sub_80E7896 = 0x61 };

/* The spawn result and the parent the child was spawned from (layout as this function uses it) */

/* Spawn type 4 object #0x61 as a child of `parent`. The child is linked back to its parent
 * and takes the parent's alliance and facing direction. */
LinkedChildSpawn_80E7896 spawn_linked_child_80E7896(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    LinkedChildSpawn_80E7896 result;
    BattleObject *child;

    result.spawned = spawn_type4(SPAWNED_TYPE4_ID_sub_80E7896, x, y, z, params);
    result.parent = parent;
    child = result.spawned.object;

    if (child != NULL) {
        child->RelatedObject1Ptr = parent;
        result.spawned.list_head_or_slot_map = parent->AllianceAndDirectionFlip;
        child->AllianceAndDirectionFlip = result.spawned.list_head_or_slot_map;
    }
    return result;
}

/* battleObject_spawnLinkedChildObject_80E7896(r1..r4 = spawn arguments, r5 = parent object) -> r0 = child (or 0) */
Next battleObject_spawnLinkedChildObject_80E7896(void) {
    LinkedChildSpawn_80E7896 child = spawn_linked_child_80E7896(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)child.spawned.object;
    R5 = (u32)(uintptr_t)child.parent; /* the caller expects the parent object back */
    RETURN_TO_CALLER();
}

/* ── battleObject_requestDespawnIfValid_80E78AE ── */
/* Value written to the object's state word to request that it be removed. */
enum { DESPAWN_REQUEST_STATE = 8 };

/* Request the object's removal by setting its state word, if there is an object.
 * With a null object nothing is written and the incoming value is passed through unchanged. */
SetWordResult request_object_despawn(BattleObject *object, u32 previousValue) {
    SetWordResult result;

    if (object == NULL) {
        result.outValue = previousValue;
        result.flagValue = 0;
        return result;
    }

    object->CurStateActionPhaseAndPhaseInitialized = DESPAWN_REQUEST_STATE;
    result.outValue = DESPAWN_REQUEST_STATE;
    result.flagValue = DESPAWN_REQUEST_STATE;
    return result;
}

Next battleObject_requestDespawnIfValid_80E78AE(void) {
    SetWordResult result = request_object_despawn(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── t4_0x62_80E78BC ── */
void setup_timed_sprite_state(BattleObject *object);
TimedDespawnResult update_timed_despawn(BattleObject *object, BattleObject *object_addr);
UnscalableResult release_battle_object_memory(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of this type-4 object: run the handler for its current state
 * (set up the timed sprite, count down to despawn, or free its slot), then update
 * its sprite, respecting timestop. */
static void update_object(BattleObject *object, BattleObject *object_addr) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        setup_timed_sprite_state(object);
        break;
    case CUR_STATE_UPDATE:
        update_timed_despawn(object, object_addr);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        /* no handler: a state past the table is out of domain */
        break;
    }

    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
}

/* t4_0x62_80E78BC(r5 = object) */
Next t4_0x62_80E78BC(void) {
    update_object(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setupTimedSpriteState_80E78E0 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

/* Which sprite the timed object loads. */
enum { TIMED_SPRITE_LOAD_FLAGS = 0x80, TIMED_SPRITE_CATEGORY = 0x10, TIMED_SPRITE_INDEX = 0x50 };

/* battleObject_setupTimedSpriteState_80E78E0: sets up a timed sprite state for a battle object. */
void setup_timed_sprite_state(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    set_coordinates_from_panels(object);
    object->Z16 = 0;

    load_object_sprite_sprite_load(TIMED_SPRITE_LOAD_FLAGS, TIMED_SPRITE_CATEGORY, TIMED_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start on animation 0. */
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_palette(0, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    /* Timer comes from the object's first parameter byte. */
    object->Timer = object->Param1;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_setupTimedSpriteState_80E78E0(void) {
    setup_timed_sprite_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateTimedDespawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battle_updateTimedDespawn(void) {
    return check_battle_over().result;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
typedef struct {
    u32 value;
    bool z;
    bool n;
    bool c;
    bool v;
} call_object_freeMemory_result_battle_updateTimedDespawn;
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline call_object_freeMemory_result_battle_updateTimedDespawn call_object_freeMemory_battle_updateTimedDespawn(
    BattleObject *obj) {
    UnscalableResult result = release_battle_object_memory(obj);
    return (call_object_freeMemory_result_battle_updateTimedDespawn){
        result.value, (u32)result.flags_a + (u32)result.flags_b == 0,
        (s32)((u32)result.flags_a + (u32)result.flags_b) < 0,
        (u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a,
        ((~((u32)result.flags_a ^ (u32)result.flags_b) &
          ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >>
         31) != 0};
}

/* Operand values used to build the carry and overflow flags. */
static const u32 U32_SIGN_BIT = 0x80000000;
static const u32 U32_ALL_ONES_battle_updateTimedDespawn = 0xFFFFFFFF;
static const u32 S32_MAX_VALUE_battle_updateTimedDespawn = 0x7FFFFFFF;

/* Operand pair whose ADD produces the given carry and overflow flags. */
static void encode_carry_overflow_battle_updateTimedDespawn(TimedDespawnResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->addA = U32_SIGN_BIT;
        result->addB = U32_SIGN_BIT;
    } else if (carry) {
        result->addA = U32_ALL_ONES_battle_updateTimedDespawn;
        result->addB = 1;
    } else if (overflow) {
        result->addA = S32_MAX_VALUE_battle_updateTimedDespawn;
        result->addB = 1;
    } else {
        result->addA = 0;
        result->addB = 0;
    }
}

/* Count down a battle object's lifetime and free it once the timer runs out,
 * or immediately if the battle is over. */
TimedDespawnResult update_timed_despawn(BattleObject *object, BattleObject *object_addr) {
    TimedDespawnResult result;

    if (call_battle_isBattleOver_battle_updateTimedDespawn() == 0) {
        u32 timeLeft = object->Timer - 1;
        object->Timer = timeLeft;

        if ((s32)timeLeft > 0) {
            /* Still alive: flags are those of the decrement (no borrow, no overflow). */
            result.value = timeLeft;
            result.nzValue = timeLeft;
            encode_carry_overflow_battle_updateTimedDespawn(&result, true, false);
            return result;
        }
    }

    call_object_freeMemory_result_battle_updateTimedDespawn freed =
        call_object_freeMemory_battle_updateTimedDespawn(object_addr);
    result.value = freed.value;
    if (freed.z) {
        result.nzValue = 0;
    } else if (freed.n) {
        result.nzValue = U32_SIGN_BIT;
    } else {
        result.nzValue = 1;
    }
    encode_carry_overflow_battle_updateTimedDespawn(&result, freed.c, freed.v);
    return result;
}

Next battle_updateTimedDespawn(void) {
    TimedDespawnResult result = update_timed_despawn(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnSweepPanelObject_80E7942 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SWEEP_PANEL_OBJECT_INDEX = 0x62, /* type-4 object spawned on the panel */
};

/* Spawn the sweep object (type 4) on panel (panelX, panelY), with the same alliance and facing as
 * the parent object. spawnY, spawnZ and spawnParams are passed through to the spawner. */
void spawn_type4_object_on_panel(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                 BattleObject *parent) {
    /* the panel row goes in as the spawner's x argument */
    SpawnedBattleObject spawned = spawn_type4(SWEEP_PANEL_OBJECT_INDEX, panelY, spawnY, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        return;
    }

    /* the spawn result holds the new object's address as a number */
    BattleObject *object = spawned.object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
}

Next battle_spawnSweepPanelObject_80E7942(void) {
    u32 panelX = R0;
    u32 panelY = R1;
    u32 parent = R5;
    spawn_type4_object_on_panel(panelX, panelY, R2, R3, R4, G(BattleObject, parent));
    R2 = panelY;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x63_80E795C ── */
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
u32 battle_init_sprite_enter_update(BattleObject *object);
void update_battle_object_sub_80E79CE(BattleObject *battleObj);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Run the object's current state, then step its sprite.
 * Param1 selects whether time stop can freeze the animation. */
static void run_state_and_update_sprite_t4_0x63_80E795C(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        battle_init_sprite_enter_update(object);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_sub_80E79CE(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        break; /* no handler: outside the state table */
    }

    if (object->Param1 != 0) {
        update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
    } else {
        /* the zero arguments only feed leftover values that no caller reads */
        step_paused_sprite(object);
    }
}

/* t4_0x63_80E795C(r5 = object) -> r5 */
Next t4_0x63_80E795C(void) {
    u32 object = R5;
    run_state_and_update_sprite_t4_0x63_80E795C(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteEnterUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void place_in_front_of_related_battle_spawnInFrontOfRelated(BattleObject *obj);
/* generated wrapper: battle_spawnInFrontOfRelated calls its typed function place_in_front_of_related_battle_spawnInFrontOfRelated directly (C values, no guest registers) */
static inline void call_battle_spawnInFrontOfRelated(BattleObject *obj) {
    place_in_front_of_related_battle_spawnInFrontOfRelated(obj);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_initSpriteEnterUpdate(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initSpriteEnterUpdate(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initSpriteEnterUpdate(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_initSpriteEnterUpdate(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_initSpriteEnterUpdate(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* The sprite resource loaded for the enter animation */
enum { ENTER_SPRITE_LOAD_FLAGS = 0x80, ENTER_SPRITE_CATEGORY = 0xC, ENTER_SPRITE_INDEX = 0x1B };

/* battle_initSpriteEnterUpdate (080E798C): build the sprite for a battle object's
 * enter animation, switch it to the settle animation, and put the object into the
 * update state. Returns the object. */
u32 battle_init_sprite_enter_update(BattleObject *object) {
    call_battle_spawnInFrontOfRelated(object);

    load_object_sprite_sprite_load(ENTER_SPRITE_LOAD_FLAGS, ENTER_SPRITE_CATEGORY, ENTER_SPRITE_INDEX,
                                   (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    call_sprite_noShadow_battle_initSpriteEnterUpdate((ObjectHeader *)object);

    /* Show the object and start the settle animation */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = CUR_ANIM_SETTLE;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_VARIANT_SPAWN;
    call_sprite_setAnimation_battle_initSpriteEnterUpdate(CUR_ANIM_SETTLE, (ObjectHeader *)object);

    /* Reload the animation data, use palette 0, and apply the object's flip */
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    call_sprite_setPalette_battle_initSpriteEnterUpdate(0, (ObjectHeader *)object);
    u32 flip = call_object_getFlip_battle_initSpriteEnterUpdate(object);
    call_sprite_setFlip_battle_initSpriteEnterUpdate(flip, (uintptr_t)object);

    /* Enter the update state */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)object;
}

/* battle_initSpriteEnterUpdate: r5 = object -> r5 */
Next battle_initSpriteEnterUpdate(void) {
    R5 = battle_init_sprite_enter_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_followInFrontOfRelatedAndRunAction_80E79CE ── */
u32 sprite_palette_of_object(ObjectHeader *object_addr);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette_sub_80E79CE(ObjectHeader *object_addr) {
    return sprite_palette_of_object(object_addr);
}

u16 get_sprite_color_shader(BattleObject *object);
/* generated wrapper: sprite_getColorShader calls its typed function get_sprite_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_getColorShader_sub_80E79CE(BattleObject *object) {
    return get_sprite_color_shader(object);
}

BattleOverResult check_battle_over(void);
void place_in_front_of_related_battle_spawnInFrontOfRelated(BattleObject *obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
void check_related_action(BattleObject *battleObj);
void tick_battle_object_timer(BattleObject *obj);

enum {
    FLAG_COPIED_FROM_RELATED = 0x02, /* header flag bit shared with the related object */

    /* Actions, as byte offsets into the action table. */
    ACTION_CHECK_RELATED = 0,
    ACTION_TIMED_DESTROY = 4
};

/* battle_followInFrontOfRelatedAndRunAction_80E79CE: 080E79CE-080E7A50 (bn6f)
 * Syncs a battle object with its related sprite, then runs the object's action
 * handler. If the battle-over check returns nonzero, the object is marked for
 * destruction instead. */

/* Re-read the related object pointer at each use, since callees may change it. */
static BattleObject *related_object_of(BattleObject *battleObj) {
    return battleObj->RelatedObject1Ptr;
}

/* Copy the related sprite's palette, shader, final palette, flip and alpha onto the
 * battle object's sprite, and share bit 1 of the object flags with the related object. */
static void sync_sprite_with_related(BattleObject *battleObj) {
    place_in_front_of_related_battle_spawnInFrontOfRelated(battleObj);

    /* Keep the object's other flag bits; take bit 1 from the related object. */
    u8 ownFlags = battleObj->Flags;
    u8 relatedFlags = related_object_of(battleObj)->Flags;
    battleObj->Flags = (ownFlags & ~OBJECT_FLAG_VISIBLE) | (relatedFlags & FLAG_COPIED_FROM_RELATED);

    /* Palette and color shader. */
    u32 palette = call_sprite_getPalette_sub_80E79CE(((ObjectHeader *)related_object_of(battleObj)));
    set_sprite_palette(palette, (ObjectHeader *)battleObj);
    u32 colorShader = call_sprite_getColorShader_sub_80E79CE(related_object_of(battleObj));
    set_color_shader(colorShader, (ObjectHeader *)battleObj);

    /* Final palette. */
    u32 finalPalette = sprite_palette_of((ObjectHeader *)related_object_of(battleObj));
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)battleObj, finalPalette);

    /* Sprite flags and render info. */
    SpriteFlagMosaic info = read_sprite_flag10_and_mosaic_high((ObjectHeader *)related_object_of(battleObj));
    apply_mosaic(info.mosaic_high, info.sprite_flag10, (ObjectHeader *)battleObj);

    /* Direction flip: copy from the related object, then apply it to the sprite. */
    u8 relatedFlip = related_object_of(battleObj)->DirectionFlip;
    battleObj->DirectionFlip = relatedFlip;
    u32 flip = read_object_flip(battleObj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)battleObj);

    /* Mosaic and alpha. */
    MosaicScalingResult mosaic = get_mosaic_scaling_params((ObjectHeader *)related_object_of(battleObj));
    sprite_set_alpha(mosaic.scalingParam, mosaic.spriteFlags, (ObjectHeader *)battleObj);
}

/* Call the handler for the object's current action. */
static void run_action_handler_sub_80E79CE(BattleObject *battleObj) {
    switch (battleObj->CurAction) {
    case ACTION_CHECK_RELATED:
        check_related_action(battleObj);
        break;
    case ACTION_TIMED_DESTROY:
        tick_battle_object_timer(battleObj);
        break;
    default:
        break; /* outside the action table: not a valid action */
    }
}

void update_battle_object_sub_80E79CE(BattleObject *battleObj) {
    if (check_battle_over().result != 0) {
        battleObj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    sync_sprite_with_related(battleObj);
    run_action_handler_sub_80E79CE(battleObj);
}

Next battle_followInFrontOfRelatedAndRunAction_80E79CE(void) {
    update_battle_object_sub_80E79CE(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_checkRelatedAction ── */
/* battle_checkRelatedAction: unless the related object's current action is 0x0B,
 * reset this object's action to 4 and clear its phase/initialized field.
 * Returns nothing (no output registers). */
#define ACTION_RELATED_EXEMPT 0x0B
#define ACTION_RELATED_RESET  0x04

void check_related_action(BattleObject *battleObj) {
    BattleObject *relatedObj = battleObj->RelatedObject1Ptr;
    u8 relatedAction = relatedObj->CurAction;

    if (relatedAction == ACTION_RELATED_EXEMPT) {
        return;
    }

    battleObj->CurAction = ACTION_RELATED_RESET;
    battleObj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_checkRelatedAction(r5 = battle object) */
Next battle_checkRelatedAction(void) {
    check_related_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_timedDestroyActionTick_80E7A66 ── */
/* Ticks a battle object's countdown timer. On the first tick of the wait phase
 * (CurPhase == 0) it switches the object to the wait phase with the wait
 * animation and a fourteen-frame timer. Each call then decrements the timer,
 * and when it runs out the object is set to CUR_STATE_DESTROY. */
void tick_battle_object_timer(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        obj->Timer = BATTLE_OBJECT_TIMER_FOURTEEN_FRAME_WAIT;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_timedDestroyActionTick_80E7A66(r5 = battle object) -> nothing; r0, r1 and the flags are clobbered. */
Next battleObject_timedDestroyActionTick_80E7A66(void) {
    tick_battle_object_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_spawnLinkedGuardObject_80E7A88 ── */
/* Spawn type 4 object 0x63 and, if a slot was free, link it to the owner:
 * the new object's RelatedObject1Ptr points at the owner, and it takes the
 * owner's alliance and direction flip. */
#define GUARD_OBJECT_SPAWN_TYPE 0x63

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

LinkedSpawnResult_ai_spawnLinkedGuardObject_80E7A88 spawn_linked_guard_object(u32 x, u32 y, u32 z, u32 params,
                                                                              BattleObject *owner) {
    SpawnedBattleObject record = spawn_type4(GUARD_OBJECT_SPAWN_TYPE, x, y, z, params);
    BattleObject *guard = record.object;

    if (guard != NULL) {
        /* Link the new object back to its owner and copy the owner's facing. */
        guard->RelatedObject1Ptr = owner;
        record.list_head_or_slot_map = owner->AllianceAndDirectionFlip;
        guard->AllianceAndDirectionFlip = record.list_head_or_slot_map;
    }

    /* The new object (or 0), the two values left for the caller, the owner;
     * the spawn leaves the attack variables pointer alone. */
    return (LinkedSpawnResult_ai_spawnLinkedGuardObject_80E7A88){(uintptr_t)guard, record.list_head_or_slot_map,
                                                                 record.z_or_pool_end, (uintptr_t)owner, NULL};
}

Next ai_spawnLinkedGuardObject_80E7A88(void) {
    LinkedSpawnResult_ai_spawnLinkedGuardObject_80E7A88 res =
        spawn_linked_guard_object(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = res.object_address;
    R5 = res.owner;
    RETURN_TO_CALLER();
}

/* ── ai_setEntityGuardState ── */
/* Guard entities use this action as a guard state, not CUR_ACTION_WAIT_ANIM. */
enum { GUARD_STATE = 4 };

u32 set_entity_guard_state(BattleObject *entity, u32 previous_result) {
    if (entity == NULL) {
        return previous_result;
    }

    entity->CurAction = GUARD_STATE;
    entity->CurPhaseAndPhaseInitialized = 0; /* Clear the guard timer. */
    return 0;
}

Next ai_setEntityGuardState(void) {
    set_entity_guard_state(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── battle_spawnInFrontOfRelated ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_spawnInFrontOfRelated(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum { SPAWN_DISTANCE_PIXELS = 16 };

/* Place the object one facing step ahead of its related object. */
void place_in_front_of_related_battle_spawnInFrontOfRelated(BattleObject *obj) {
    u32 facing = call_object_getFrontDirection_battle_spawnInFrontOfRelated(obj);
    BattleObject *related = obj->RelatedObject1Ptr;

    obj->X16 = related->X16 + facing * SPAWN_DISTANCE_PIXELS;
    obj->Y16 = related->Y16;
    obj->Z16 = related->Z16;
}

/* battle_spawnInFrontOfRelated: r5 = object. No outputs. */
Next battle_spawnInFrontOfRelated(void) {
    place_in_front_of_related_battle_spawnInFrontOfRelated(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t4_0x64_80E7ACC ── */
void init_sprite_from_related(BattleObject *obj);
AppearanceSyncResult sync_appearance_from_related(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Run the visual clone's state handler, then advance its sprite animation. */
static void run_state_and_update_sprite(BattleObject *clone, u32 palette_record, u32 last_value) {
    switch (clone->CurState) {
    case CUR_STATE_INITIALIZE:
        init_sprite_from_related(clone);
        break;
    case CUR_STATE_UPDATE:
        sync_appearance_from_related(clone);
        break;
    case CUR_STATE_DESTROY: {
        UnscalableResult released = release_battle_object_memory(clone);
        palette_record = released.flag_word;
        last_value = released.offset_or_mask;
        break;
    }
    default:
        /* past the end of the handler table: out of domain */
        break;
    }

    /* Param1 selects whether time stop freezes the clone's animation. */
    if (clone->Param1 != 0) {
        update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)clone, (ObjectHeader *)clone, clone);
    } else {
        /* carry set and overflow clear, as comparing Param1 with 0 leaves them */
        step_paused_sprite(clone);
    }
}

Next t4_0x64_80E7ACC(void) {
    run_state_and_update_sprite(G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteFromRelated ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    SPAWNED_SPRITE_LOAD_FLAGS = 0x80,
    SPAWNED_SPRITE_CATEGORY = 0x10,
    SPAWNED_SPRITE_INDEX = 0x53,
    UPDATE_START_TIMER_FRAMES = 0x13
};

/* Set up the visuals of a spawned battle object. Copies the related object's 12-byte position
 * block into this object, loads the sprite and its animation data, sets the animation from
 * Param2 and applies the palette and flip. Then it starts the update state with its timer. */
void init_sprite_from_related(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;
    Rec_init_sprite_from_related_src *src = (Rec_init_sprite_from_related_src *)&related->X;
    Rec_init_sprite_from_related_dst *dst = (Rec_init_sprite_from_related_dst *)&obj->X;

    /* Read all three words before writing any of them. */
    u32 word0 = src->unk_00;
    u32 word1 = src->unk_04;
    u32 word2 = src->unk_08;
    dst->unk_00 = word0;
    dst->unk_04 = word1;
    dst->unk_08 = word2;

    ObjectHeader *header = (ObjectHeader *)obj;
    load_object_sprite_sprite_load(SPAWNED_SPRITE_LOAD_FLAGS, SPAWNED_SPRITE_CATEGORY, SPAWNED_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start with the animation index from Param2. */
    u8 animation = obj->Param2;
    obj->CurAnim = animation;
    obj->CurAnimCopy = animation;
    set_sprite_animation_sprite_setAnimation(header, animation);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_palette(0, header);
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    obj->Timer = UPDATE_START_TIMER_FRAMES;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* sub_080E7AFC: r5 = battle object. */
Next battle_initSpriteFromRelated(void) {
    init_sprite_from_related(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_syncAppearanceFromRelated ── */
u32 sprite_palette_of_object(ObjectHeader *object_addr);
u16 get_sprite_color_shader(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);

enum {
    /* Param2 value for a clone that lives only while its timer runs. */
    SYNC_LIFETIME_TIMED = 1
};

/* Mark the object for destruction. */
static AppearanceSyncResult destroy_synced_object(BattleObject *obj, u32 detail) {
    AppearanceSyncResult result = {CUR_STATE_DESTROY, detail};

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return result;
}

/* Make an attached object look like the object it follows: position, visibility,
 * palette, shader, mosaic, flip and alpha. The object destroys itself when
 * the battle-over check returns nonzero, when its timer runs out (Param2 == 1),
 * or, if Param1 is 0, when the followed object leaves the action stored in
 * Param3. */
AppearanceSyncResult sync_appearance_from_related(BattleObject *obj) {
    BattleOverResult battle = check_battle_over();
    if (battle.result != 0) {
        return destroy_synced_object(obj, battle.lastByte);
    }

    if (obj->Param2 == SYNC_LIFETIME_TIMED) {
        if (obj->Timer-- <= 1) {
            return destroy_synced_object(obj, battle.lastByte);
        }
    }

    BattleObject *related = obj->RelatedObject1Ptr;
    ObjectHeader *header = (ObjectHeader *)obj;
    ObjectHeader *relatedHeader = (ObjectHeader *)related;

    /* Follow the related object's position. */
    u32 x = related->XCoord;
    u32 y = related->YCoord;
    u32 z = related->ZCoord;
    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;

    /* Copy its visibility. */
    u32 ownFlags = header->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 relatedVisible = relatedHeader->Flags & OBJECT_FLAG_VISIBLE;
    header->Flags = ownFlags | relatedVisible;

    /* Copy its sprite appearance. */
    set_sprite_palette(sprite_palette_of_object(relatedHeader), header);
    set_color_shader(get_sprite_color_shader(related), header);
    set_final_palette_sprite_setFinalPalette(header, sprite_palette_of(relatedHeader));

    SpriteFlagMosaic render = read_sprite_flag10_and_mosaic_high(relatedHeader);
    apply_mosaic(render.mosaic_high, render.sprite_flag10, header);

    obj->DirectionFlip = related->DirectionFlip;
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    MosaicScalingResult scaling = get_mosaic_scaling_params(relatedHeader);
    sprite_set_alpha(scaling.scalingParam, scaling.spriteFlags, header);

    /* A nonzero Param1 means the object does not depend on the related action. */
    u32 ignoreAction = obj->Param1;
    if (ignoreAction != 0) {
        AppearanceSyncResult result = {ignoreAction, 0};
        return result;
    }

    u32 action = related->CurAction;
    u32 expectedAction = obj->Param3;
    if (action != expectedAction) {
        return destroy_synced_object(obj, expectedAction);
    }

    AppearanceSyncResult result = {action, expectedAction};
    return result;
}

/* object_syncAppearanceFromRelated(r5 = object) -> r0, r1 */
Next object_syncAppearanceFromRelated(void) {
    AppearanceSyncResult result = sync_appearance_from_related(G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── object_spawnType4Id0x64Child_80E7BD8 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWN_TYPE4_ID_sub_80E7BD8 0x64

/* Spawn type-4 object 0x64 as a child of `parent`. The child keeps a link back to
 * its parent and takes the parent's alliance and facing direction.
 * Returns the new object, or 0 if none could be spawned. */
u32 spawn_child_object_sub_80E7BD8(BattleObject *parent, u32 x, u32 y, u32 z, u32 params) {
    SpawnedBattleObject spawned = spawn_type4(SPAWN_TYPE4_ID_sub_80E7BD8, x, y, z, params);

    if (spawned.object != NULL) {
        BattleObject *child = spawned.object;

        child->RelatedObject1Ptr = parent;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    }
    return (uintptr_t)spawned.object;
}

/* object_spawnType4Id0x64Child_80E7BD8(r1-r4 = spawn arguments, r5 = parent object) -> r0 = child object or 0 */
Next object_spawnType4Id0x64Child_80E7BD8(void) {
    u32 parent = R5;
    R0 = spawn_child_object_sub_80E7BD8(G(BattleObject, parent), R1, R2, R3, R4);
    R5 = parent; /* the parent object stays the caller's current object */
    RETURN_TO_CALLER();
}

/* ── object_delete ── */
/* Word at +8 of a battle object: CurState, CurAction, CurPhase and CurPhaseInitialized.
 * Writing it whole sets the state and resets the other three to zero. */
#define OBJECT_STATE_DELETE 8 /* state 8: deleted/free */

/* Put an object into its delete state; a null object is ignored. */
void delete_object(BattleObject *object) {
    if (object != NULL) {
        object->CurStateActionPhaseAndPhaseInitialized = OBJECT_STATE_DELETE;
    }
}

/* object_delete(r0 = object) */
Next object_delete(void) {
    delete_object(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── t4_0x65_80E7BFC ── */
void object_timefreeze_begin(BattleObject *obj);
u32 object_chip_name_display_update(BattleObject *battle_object);
u32 end_time_freeze(BattleObject *obj);

/* Run the current step of a time-freeze chip's object: begin the freeze,
 * update the chip name display, or end the freeze.
 * Returns the object handle as the step leaves it (beginning the freeze keeps it). */
static u32 update_timefreeze_object_t4_0x65_80E7BFC(BattleObject *object, u32 object_handle) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(object);
        break;
    case CUR_STATE_UPDATE:
        return object_chip_name_display_update(object);
    case CUR_STATE_DESTROY:
        return end_time_freeze(object);
    default:
        break; /* no such step in the handler table */
    }
    return object_handle;
}

/* t4_0x65_80E7BFC(r5 = battle object) -> r5 = the object as the current step leaves it */
Next t4_0x65_80E7BFC(void) {
    R5 = update_timefreeze_object_t4_0x65_80E7BFC(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── object_chipNameDisplayUpdate ── */
/* the handlers of off_80E7C30 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void battleObject_spawnFrontChipEffectWait(BattleObject *obj);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E7C30 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e7c41, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_object_chipNameDisplayUpdate = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_object_chipNameDisplayUpdate = 4,
    RUN_BATTLE_OBJECT_SPAWN_FRONT_CHIP_EFFECT_WAIT_80E7C40 = 8,
    RUN_OBJECT_UNDIM_SCREEN_object_chipNameDisplayUpdate = 12,
};

/* Runs the chip-name display step for the current action of a battle object.
 * The action byte is used directly as a byte offset into the handler table,
 * as the original does. */
u32 object_chip_name_display_update(BattleObject *battle_object) {
    u32 action = battle_object->CurAction;
    /* Chip name display handler table, indexed by the action byte (used as a byte offset) */
    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_object_chipNameDisplayUpdate:
        update_dim_screen(battle_object);
        return (uintptr_t)battle_object;
    case RUN_OBJECT_DRAW_CHIP_NAME_object_chipNameDisplayUpdate:
        chip_name_dispatch(battle_object);
        return (uintptr_t)battle_object;
    case RUN_BATTLE_OBJECT_SPAWN_FRONT_CHIP_EFFECT_WAIT_80E7C40:
        battleObject_spawnFrontChipEffectWait(battle_object);
        return (uintptr_t)battle_object;
    case RUN_OBJECT_UNDIM_SCREEN_object_chipNameDisplayUpdate:
        return undim_battle_object(battle_object);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b5d0) */
        return (uintptr_t)battle_object;
    }
}

/* object_chipNameDisplayUpdate: R5 = battle object. Leaves the handler's registers and flags as they are. */
Next object_chipNameDisplayUpdate(void) {
    R5 = object_chip_name_display_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnFrontChipEffectWait_80E7C40 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
void spawn_chip_effect_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg, u32 spawnParam, BattleObject *user,
                              u32 damage);

/* Fires the front chip effect when the panel in front passes the check. */
static void spawn_front_chip_effect(BattleObject *obj) {
    u32 front_dir = front_direction_of(obj).facing_multiplier;

    /* The required panel flags depend on the object's side. */
    const Rec_byte_80E7C98 *panel_rule = &byte_80E7C98[obj->Alliance];
    u32 wanted_set = panel_rule->unk_00;
    u32 wanted_clear = panel_rule->unk_04;

    u32 target_x = front_dir + obj->PanelX;
    u32 panel_y = obj->PanelY;

    /* Only spawn when the panel check passes. */
    if (check_panel_flags(target_x, panel_y, wanted_set, wanted_clear).result == 0) {
        return;
    }

    u32 element = obj->Element;
    u32 params = obj->Params;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler + obj->Z16Save;

    spawn_chip_effect_object(target_x, panel_y, element, 0, params, obj, damage);
}

/* One frame of the wait. On the first frame it spawns the effect and starts a
 * one-second timer. Then it counts the timer down; when it expires the action ends. */
void battleObject_spawnFrontChipEffectWait(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        spawn_front_chip_effect(obj);
        obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    /* Timer expired: switch to the next action and clear the phase state. */
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next battleObject_spawnFrontChipEffectWait_80E7C40(void) {
    u32 held_r4 = R4;
    u32 object = R5;
    u32 held_r6 = R6;
    battleObject_spawnFrontChipEffectWait(G(BattleObject, object));
    R4 = held_r4;
    R5 = object;
    R6 = held_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelLinkedChild_80E7CA8 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_LINKED_CHILD_SPAWN_INDEX = 0x65 /* type-4 object spawned by this function */
};

/* Spawn a type-4 object as a child of `parent` and set up its panel, element,
 * side, damage and chip ID. spawnZ and spawnParams are only passed to the spawner.
 * Returns the new object, or 0 if none was free. */
BattleObject *spawn_panel_linked_child_battleObject_spawnPanelLinkedChild_80E7CA8(u32 panelX, u32 panelY, u32 element,
                                                                                  u32 spawnZ, u32 spawnParams,
                                                                                  BattleObject *parent, u32 damage,
                                                                                  u32 chipId) {
    SpawnedBattleObject spawned = spawn_type4(PANEL_LINKED_CHILD_SPAWN_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawned.object != NULL) {
        /* The spawner's result type holds the object as a number, so this G() cannot be removed here. */
        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->ChipIDAndZ16Save = chipId;
    }
    return spawned.object;
}

/* battleObject_spawnPanelLinkedChild_80E7CA8(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = new object or 0 */
Next battleObject_spawnPanelLinkedChild_80E7CA8(void) {
    u32 element = R2;
    u32 parent = R5;

    R0 = (u32)(uintptr_t)spawn_panel_linked_child_battleObject_spawnPanelLinkedChild_80E7CA8(
        R0, R1, element, R3, R4, G(BattleObject, parent), R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── type3Object_0xb6_80E7CCC ── */
/*
 * type3Object_0xb6_80E7CCC: Per-frame state router for a battle object. It runs the handler for the object's
 * current state, and the last state hands off to the memory release routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E7CCC-080E7CEC
 * THUMB, bn6f asm31.s:112678). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v
 * r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is type3Object_0xb6_80E7CCC_typed) */
static Next L_type3Object_0xb6_80E7CCC(void) {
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
L_080E7CCC:;
    /* 080E7CCC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E7CCE: ldr r1, off_80E7CDC // =off_80E7CE0 */
    r1 = A_off_80E7CE0;
    /* 080E7CD0: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E7CD2: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E7CD4: mov lr, pc */
    lr = 0x80E7CD8;
    /* 080E7CD6: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80E7CD8, 0)) {
            RET_MISMATCH(0x80E7CD8);
        }
    }
    /* 080E7CD8: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 type3Object_0xb6_80E7CCC_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11,
                                          u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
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
    run(L_type3Object_0xb6_80E7CCC);
    LR = return_address;
    return R0;
}

/*
 * type3Object_0xb6_80E7CCC(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11,
 * r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next type3Object_0xb6_80E7CCC(void) {
    R0 = type3Object_0xb6_80E7CCC_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_spawnFourSpawn1AObjects_80E7CEC ── */
/*
 * battle_spawnFourSpawn1AObjects_80E7CEC: Proposed name: battleObject_spawnFourExtraVarChildren_80E7CEC. Spawns four child objects through
 * battle_spawn1A, stores each in the parent's extra variable slots, then sets the state to update.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E7CEC-080E7D6A
 * THUMB, bn6f asm31.s:112698). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E7CEC_typed) */
static Next L_battle_spawnFourSpawn1AObjects_80E7CEC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz;
L_080E7CEC:;
    /* 080E7CEC: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080E7CEE: mov r0, #6 */
    r0 = 6;
    /* 080E7CF0: mov r1, #2 */
    r1 = 2;
    /* 080E7CF2: ldr r2, [r5,#oBattleObject_RelatedObject1Ptr] */
    r2 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E7CF4: mov r4, #0 */
    r4 = 0;
    /* 080E7CF6: mov r3, #0x40 */
    r3 = 0x40;
    /* 080E7CF8: lsl r3, r3, #8 */
    r3 = (r3 << 8);
    /* 080E7CFA: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E7CFC: mov r3, #4 */
    r3 = 4;
    /* 080E7CFE: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080E7D00: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E7D02: mov r3, #1 */
    r3 = 1;
    /* 080E7D04: lsl r3, r3, #0x18 */
    r3 = (r3 << 24);
    /* 080E7D06: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E7D08: mov r3, #0 */
    r3 = 0;
    /* 080E7D0A: bl battle_spawn1A */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80E7D0E | 1u;
        CALL_LEAF(battle_spawn1A, 0x80E7D0E);
        SYNC_CHECK(0x80E7D0E, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E7D0E);
    }
    /* 080E7D0E: str r0, [r5,#oBattleObject_ExtraVars] */
    ST32(r5 + oBattleObject_ExtraVars, r0);
    /* 080E7D10: mov r0, #6 */
    r0 = 6;
    /* 080E7D12: mov r1, #2 */
    r1 = 2;
    /* 080E7D14: ldr r2, [r5,#oBattleObject_RelatedObject1Ptr] */
    r2 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E7D16: mov r4, #0x10 */
    r4 = 0x10;
    /* 080E7D18: mov r3, #0x40 */
    r3 = 0x40;
    /* 080E7D1A: lsl r3, r3, #8 */
    r3 = (r3 << 8);
    /* 080E7D1C: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E7D1E: mov r3, #3 */
    r3 = 3;
    /* 080E7D20: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080E7D22: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E7D24: mov r3, #0 */
    r3 = 0;
    /* 080E7D26: bl battle_spawn1A */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80E7D2A | 1u;
        CALL_LEAF(battle_spawn1A, 0x80E7D2A);
        SYNC_CHECK(0x80E7D2A, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E7D2A);
    }
    /* 080E7D2A: str r0, [r5,#oBattleObject_ExtraVars+4] */
    ST32(r5 + (oBattleObject_ExtraVars + 4), r0);
    /* 080E7D2C: mov r0, #6 */
    r0 = 6;
    /* 080E7D2E: mov r1, #2 */
    r1 = 2;
    /* 080E7D30: ldr r2, [r5,#oBattleObject_RelatedObject1Ptr] */
    r2 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E7D32: mov r4, #0x20 */
    r4 = 0x20;
    /* 080E7D34: mov r3, #0x40 */
    r3 = 0x40;
    /* 080E7D36: lsl r3, r3, #8 */
    r3 = (r3 << 8);
    /* 080E7D38: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E7D3A: mov r3, #2 */
    r3 = 2;
    /* 080E7D3C: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080E7D3E: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E7D40: mov r3, #0 */
    r3 = 0;
    /* 080E7D42: bl battle_spawn1A */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80E7D46 | 1u;
        CALL_LEAF(battle_spawn1A, 0x80E7D46);
        SYNC_CHECK(0x80E7D46, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E7D46);
    }
    /* 080E7D46: str r0, [r5,#oBattleObject_ExtraVars+8] */
    ST32(r5 + (oBattleObject_ExtraVars + 8), r0);
    /* 080E7D48: mov r0, #6 */
    r0 = 6;
    /* 080E7D4A: mov r1, #2 */
    r1 = 2;
    /* 080E7D4C: ldr r2, [r5,#oBattleObject_RelatedObject1Ptr] */
    r2 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E7D4E: mov r4, #0x30 */
    r4 = 0x30;
    /* 080E7D50: mov r3, #0x40 */
    r3 = 0x40;
    /* 080E7D52: lsl r3, r3, #8 */
    r3 = (r3 << 8);
    /* 080E7D54: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E7D56: mov r3, #1 */
    r3 = 1;
    /* 080E7D58: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080E7D5A: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E7D5C: mov r3, #0 */
    r3 = 0;
    /* 080E7D5E: bl battle_spawn1A */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80E7D62 | 1u;
        CALL_LEAF(battle_spawn1A, 0x80E7D62);
        SYNC_CHECK(0x80E7D62, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E7D62);
    }
    /* 080E7D62: str r0, [r5,#oBattleObject_ExtraVars+0xc] */
    ST32(r5 + (oBattleObject_ExtraVars + 0xC), r0);
    /* 080E7D64: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    nz = r0;
    /* 080E7D66: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080E7D68: pop {r4,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E7CEC_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_spawnFourSpawn1AObjects_80E7CEC);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnFourSpawn1AObjects_80E7CEC(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnFourSpawn1AObjects_80E7CEC(void) {
    R0 = sub_80E7CEC_typed(R5);
    return DONE;
}

/* ── object_runActionHandler ── */
/*
 * object_runActionHandler: Dispatches a battle object's per-action state handler via a jump table indexed by
 * the object's CurAction field
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E7D6A-080E7D80
 * THUMB, bn6f asm31.s:112765). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v
 * r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_runActionHandler_typed) */
static Next L_object_runActionHandler(void) {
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
L_080E7D6A:;
    /* 080E7D6A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E7D6C: ldr r1, off_80E7D78 // =off_80E7D7C */
    r1 = A_off_80E7D7C;
    /* 080E7D6E: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E7D70: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E7D72: mov lr, pc */
    lr = 0x80E7D76;
    /* 080E7D74: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80E7D76, 0)) {
            RET_MISMATCH(0x80E7D76);
        }
    }
    /* 080E7D76: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 object_runActionHandler_typed(u32 a2, u32 a3, u32 a4, u32 battle_object_pointer, u32 a6, u32 a7, u32 a8,
                                         u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = battle_object_pointer;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_object_runActionHandler);
    LR = return_address;
    return R0;
}

/*
 * object_runActionHandler(r2 = a2, r3 = a3, r4 = a4, r5 = battle_object_pointer, r6 = a6, r7 = a7, r8 = a8, r9
 * = a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_runActionHandler(void) {
    R0 = object_runActionHandler_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_emptyHandler_80E7D80 ── */
/*
 * object_emptyHandler_80E7D80: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E7D80-080E7D84
 * THUMB, bn6f asm31.s:112782). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E7D80_typed) */
static Next L_object_emptyHandler_80E7D80(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_080E7D80:;
    /* 080E7D80: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E7D82: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80E7D80_typed(void) {
    u32 return_address = LR;
    run(L_object_emptyHandler_80E7D80);
    LR = return_address;
}

/*
 * object_emptyHandler_80E7D80() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_emptyHandler_80E7D80(void) {
    sub_80E7D80_typed();
    return DONE;
}

/* ── battleObject_spawnLinkedChildAlliance_80E7D84 ── */
/*
 * battleObject_spawnLinkedChildAlliance_80E7D84: Proposed name: battleObject_spawnLinkedChildAlliance_80E7D84.
 * Spawns a type 0x66 object, links it to the calling object through RelatedObject1Ptr, copies the caller's
 * AllianceAndDirectionFlip onto it, and sets flags 0x14 on it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E7D84-080E7DA4
 * THUMB, bn6f asm31.s:112790). Contract: inputs r1 r2 r3 r4 r5 lr; outputs r0 r5 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_spawnLinkedChildAlliance_80E7D84_typed) */
static Next L_battleObject_spawnLinkedChildAlliance_80E7D84(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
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
    /* 080E7D84: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E7D86: push {r2,r3,r5} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r2);
        ST32(a + 4, r3);
        ST32(a + 8, r5);
    }
    /* 080E7D88: mov r0, #0x66 */
    r0 = 0x66;
    /* 080E7D8A: bl object_spawnType4 */
    {
        R0 = r0;
        LR = (u32)0x80E7D8E | 1u;
        CALL_LEAF(object_spawnType4, 0x80E7D8E);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E7D8E);
    }
    /* 080E7D8E: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E7D90: pop {r2,r3,r5} */
    {
        u32 a = SP;
        r2 = LD32(a);
        r3 = LD32(a + 4);
        r5 = LD32(a + 8);
        SP = a + 12;
    }
    /* 080E7D92: beq locret_80E7DA2 */
    if (COND_EQ) {
        goto L_080E7DA2;
    }
    /* 080E7D94: str r5, [r0,#oBattleObject_RelatedObject1Ptr] */
    ST32(r0 + oBattleObject_RelatedObject1Ptr, r5);
    /* 080E7D96: ldrh r3, [r5,#oBattleObject_AllianceAndDirectionFlip] */
    r3 = LD16(r5 + oBattleObject_AllianceAndDirectionFlip);
    /* 080E7D98: strh r3, [r0,#oBattleObject_AllianceAndDirectionFlip] */
    ST16(r0 + oBattleObject_AllianceAndDirectionFlip, r3);
    /* 080E7D9A: ldrb r1, [r0,#oObjectHeader_Flags] */
    r1 = LD8(r0);
    /* 080E7D9C: mov r2, #0x14 */
    r2 = 0x14;
    /* 080E7D9E: orr r1, r2 */
    r1 = r1 | r2;
    /* 080E7DA0: strb r1, [r0,#oObjectHeader_Flags] */
    ST8(r0, r1);
L_080E7DA2:;
    /* 080E7DA2: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r1, r2,
 * r3, r4, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_spawnLinkedChildAlliance_80E7D84_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_spawnLinkedChildAlliance_80E7D84);
    LR = return_address;
    return R0;
}

/*
 * battleObject_spawnLinkedChildAlliance_80E7D84(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5) -> r0. The other
 * results its contract lists (r5 r7) stay in the guest registers as the lifted body leaves them. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_spawnLinkedChildAlliance_80E7D84(void) {
    R0 = battleObject_spawnLinkedChildAlliance_80E7D84_typed(R1, R2, R3, R4, R5);
    return DONE;
}

/* ── battle_endSubObjectSlots ── */
/*
 * battle_endSubObjectSlots: Marks the four sub-object slots at offsets 0x60/0x64/0x68/0x6C of an object as
 * ended.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E7DA4-080E7DC4
 * THUMB, bn6f asm31.s:112813). Contract: inputs r0 lr; outputs r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_endSubObjectSlots_typed) */
static Next L_battle_endSubObjectSlots(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
    /* 080E7DA4: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 080E7DA6: mov r5, r0 */
    r5 = r0;
    /* 080E7DA8: ldr r0, [r5,#0x60] */
    r0 = LD32(r5 + 0x60);
    /* 080E7DAA: bl object_endSubObject */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80E7DAE | 1u;
        CALL_LEAF(object_endSubObject, 0x80E7DAE);
        SYNC_CHECK(0x80E7DAE, R5);
        lr = LR;
        RET_ASSERT(0x80E7DAE);
    }
    /* 080E7DAE: ldr r0, [r5,#0x64] */
    r0 = LD32(r5 + 0x64);
    /* 080E7DB0: bl object_endSubObject */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80E7DB4 | 1u;
        CALL_LEAF(object_endSubObject, 0x80E7DB4);
        SYNC_CHECK(0x80E7DB4, R5);
        lr = LR;
        RET_ASSERT(0x80E7DB4);
    }
    /* 080E7DB4: ldr r0, [r5,#0x68] */
    r0 = LD32(r5 + 0x68);
    /* 080E7DB6: bl object_endSubObject */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80E7DBA | 1u;
        CALL_LEAF(object_endSubObject, 0x80E7DBA);
        SYNC_CHECK(0x80E7DBA, R5);
        lr = LR;
        RET_ASSERT(0x80E7DBA);
    }
    /* 080E7DBA: ldr r0, [r5,#0x6c] */
    r0 = LD32(r5 + 0x6C);
    /* 080E7DBC: bl object_endSubObject */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80E7DC0 | 1u;
        CALL_LEAF(object_endSubObject, 0x80E7DC0);
        SYNC_CHECK(0x80E7DC0, R5);
        lr = LR;
        RET_ASSERT(0x80E7DC0);
    }
    /* 080E7DC0: pop {r5,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_endSubObjectSlots_typed(u32 base_object_pointer) {
    R0 = base_object_pointer;
    u32 return_address = LR;
    run(L_battle_endSubObjectSlots);
    LR = return_address;
}

/*
 * battle_endSubObjectSlots(r0 = base_object_pointer) -> nothing. The other results its contract lists (r5 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_endSubObjectSlots(void) {
    battle_endSubObjectSlots_typed(R0);
    return DONE;
}
