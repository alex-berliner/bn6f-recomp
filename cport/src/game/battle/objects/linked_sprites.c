/*
 * battle/objects/linked_sprites.c
 * UNSURE: Five small objects (type 1, 0x54 to 0x58) that copy or follow another object.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x54_80C3EE0 ── */
/* the handlers of off_80C3EF4 (typed functions, called directly) */
u32 sub_80C3F00_typed(BattleObject *obj);
u32 update_from_related_object_t1_0x54_updateFromRelatedObject_80C3F52(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Selectors of off_80C3EF4 (a byte offset; the ROM words, in order: 0x080c3f01, 0x080c3f53, 0x08003459). */
/* Runs the handler for the object's current state. The handler table is
 * indexed by the state byte used as a plain byte offset. */
static u32 run_state_handler_t1_0x54_80C3EE0(BattleObject *battle_object) {
    u8 cur_state = battle_object->CurState;
    switch (cur_state) {
    case CUR_STATE_INITIALIZE:
        sub_80C3F00_typed(battle_object);
        return (uintptr_t)battle_object;
    case CUR_STATE_UPDATE:
        return update_from_related_object_t1_0x54_updateFromRelatedObject_80C3F52(battle_object);
    case CUR_STATE_DESTROY:
        release_battle_object_memory(battle_object);
        return (uintptr_t)battle_object;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf74ab5f0) */
        return (uintptr_t)battle_object;
    }
}

/* t1_0x54_80C3EE0: runs the per-state handler for the battle object in r5.
 * r5 and r10 are left as the handler leaves them; no results are written here. */
Next t1_0x54_80C3EE0(void) {
    R5 = run_state_handler_t1_0x54_80C3EE0(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObj_initSprite_80C3F00 ── */
/* battleObj_initSprite_80C3F00: initialize a battle object's sprite (panels, sprite, anim, palette, flip),
 * set the state phase to the update phase, then run the follower's update handler. */

enum {
    SPRITE_LOAD_FLAGS_battleObj_initSprite_80C3F00 = 0x80, /* flags passed to sprite_load for this object */
};

ObjectPanelUpdate update_object_panels(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 update_from_related_object_t1_0x54_updateFromRelatedObject_80C3F52(BattleObject *obj);

u32 sub_80C3F00_typed(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    update_object_panels(obj);

    /* Param1 and Param2 select the sprite's category and index. */
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObj_initSprite_80C3F00, obj->Param1, obj->Param2, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* The starting animation comes from the object's extra variables. */
    u32 anim = obj->ExtraWord64;
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* Palette: Param4, unless Param3 is 0, which inherits the related object's palette. */
    u32 palette = obj->Param4;
    if (obj->Param3 == 0) {
        palette = sprite_palette_of_object((ObjectHeader *)obj->RelatedObject1Ptr);
    }
    set_sprite_palette(palette, header);

    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return update_from_related_object_t1_0x54_updateFromRelatedObject_80C3F52(obj);
}

Next battleObj_initSprite_80C3F00(void) {
    u32 saved_r5 = R5;
    sub_80C3F00_typed(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── t1_0x54_updateFromRelatedObject_80C3F52 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_palette_of_object(ObjectHeader *object_addr);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette_t1_0x54_updateFromRelatedObject_80C3F52(ObjectHeader *object_addr) {
    return sprite_palette_of_object(object_addr);
}

u16 get_sprite_color_shader(BattleObject *object);
/* generated wrapper: sprite_getColorShader calls its typed function get_sprite_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_getColorShader_t1_0x54_updateFromRelatedObject_80C3F52(BattleObject *object) {
    return get_sprite_color_shader(object);
}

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
BattleObject *apply_back_row_offset(BattleObject *object, BattleObject *object_addr);
u32 battle_time_stop_flag(void);
BattlePauseQuery query_battle_paused(void);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* t1_0x54_updateFromRelatedObject_80C3F52 (080C3F52-080C4038, bn6f)
 * Per-frame sync of a battle object with its related object. */

#define ONE_PIXEL           0x10000u    /* 1.0 in 16.16 fixed point */
#define COLLISION_SKIP_MASK 0x80110C00u /* collision flags that suppress the sprite update */

/* The object's ExtraVars, layout as this function uses it (the first word is ExtraWord60). */
typedef struct {
    u8 pad_00[8];
    u32 Sink;          /* 0x08: nonzero: move down one pixel per frame instead of up */
    u32 ZVelocity;     /* 0x0C: added to Z every frame */
    u32 BackRow;       /* 0x10: nonzero: apply the back-row offset */
    u32 HideWhenDead;  /* 0x14: nonzero: skip the sprite update once the related object's HP is 0 */
    u32 KeepOwnSprite; /* 0x18: zero: inherit the visibility flag and color shader */
} FollowerExtraVars;

/* Copy the position (X, Y, Z) from the related object. */
static void copy_position_from_related(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;
    u32 x = related->XCoord;
    u32 y = related->YCoord;
    u32 z = related->ZCoord;
    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;
}

/* Z follows its velocity; then Y and Z move one pixel up, or down when sinking. */
static void step_height(BattleObject *obj) {
    FollowerExtraVars *extra = (FollowerExtraVars *)obj->ExtraVars;

    obj->ZCoord += extra->ZVelocity;
    if (extra->Sink != 0) {
        obj->YCoord -= ONE_PIXEL;
        obj->ZCoord -= ONE_PIXEL;
    } else {
        obj->YCoord += ONE_PIXEL;
        obj->ZCoord += ONE_PIXEL;
    }
}

/* Copy the visibility bit of the header flags from the related object; the other bits stay ours. */
static void inherit_visibility(BattleObject *obj) {
    u8 own = obj->Flags;
    u8 theirs = obj->RelatedObject1Ptr->Flags;
    obj->Flags = (own & ~OBJECT_FLAG_VISIBLE) | (theirs & OBJECT_FLAG_VISIBLE);
}

/* Mirror the related object's position and sprite look, then advance our sprite if allowed. */
u32 update_from_related_object_t1_0x54_updateFromRelatedObject_80C3F52(BattleObject *obj) {
    FollowerExtraVars *extra = (FollowerExtraVars *)obj->ExtraVars;

    copy_position_from_related(obj);
    step_height(obj);

    if (extra->KeepOwnSprite == 0) {
        inherit_visibility(obj);
    }

    if (obj->Param3 == 0) {
        u32 palette =
            call_sprite_getPalette_t1_0x54_updateFromRelatedObject_80C3F52((ObjectHeader *)obj->RelatedObject1Ptr);
        set_sprite_palette(palette, (ObjectHeader *)obj);
    }

    if (extra->KeepOwnSprite == 0) {
        u32 shader = call_sprite_getColorShader_t1_0x54_updateFromRelatedObject_80C3F52(obj->RelatedObject1Ptr);
        set_color_shader(shader, (ObjectHeader *)obj);
    }

    u32 final_palette = sprite_palette_of((ObjectHeader *)obj->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)obj, final_palette);

    SpriteFlagMosaic sprite_state = read_sprite_flag10_and_mosaic_high((ObjectHeader *)obj->RelatedObject1Ptr);
    apply_mosaic(sprite_state.mosaic_high, sprite_state.sprite_flag10, (ObjectHeader *)obj);

    if (obj->ExtraWord60 == 0) {
        obj->DirectionFlip = obj->RelatedObject1Ptr->DirectionFlip;
        u32 flip = read_object_flip(obj).flipped;
        set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);
    }

    MosaicScalingResult scaling = get_mosaic_scaling_params((ObjectHeader *)obj->RelatedObject1Ptr);
    sprite_set_alpha(scaling.scalingParam, scaling.spriteFlags, (ObjectHeader *)obj);

    if (extra->BackRow != 0) {
        obj = apply_back_row_offset(obj, obj);
    }

    if (battle_time_stop_flag() != 0) {
        return (uintptr_t)obj;
    }
    if (query_battle_paused().paused != 0) {
        return (uintptr_t)obj;
    }

    CollisionData *collision = obj->RelatedObject1Ptr->CollisionDataPtr;
    if ((collision->ObjectFlags1 & COLLISION_SKIP_MASK) != 0) {
        return (uintptr_t)obj;
    }

    extra = (FollowerExtraVars *)obj->ExtraVars;
    if (extra->HideWhenDead != 0 && obj->RelatedObject1Ptr->HP == 0) {
        return (uintptr_t)obj;
    }

    /* the ticker's remaining arguments are leftovers it hands back; nothing here uses them */
    update_object_sprite_frame(obj, 0, 0, 0);
    return (uintptr_t)obj;
}

/* Thin adapter: r5 = battle object in; r5 still holds the same object on return. */
Next t1_0x54_updateFromRelatedObject_80C3F52(void) {
    u32 object = R5;
    update_from_related_object_t1_0x54_updateFromRelatedObject_80C3F52(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnOwnedObject54 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    OWNED_OBJECT_SPAWN_INDEX = 0x54, /* type 1 object spawned for an owner */
};

/* Spawn object 0x54 owned by `owner`. On success, copy the four entry arguments into the
 * new object's extra vars, copy the owner's position and alliance, and link it back to the
 * owner. The result holds the new object (or none), two leftover values that differ between
 * success and failure, the third argument and the owner. */
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner) {
    SpawnedBattleObject spawned = spawn_type1(OWNED_OBJECT_SPAWN_INDEX, arg1, arg2, arg3, arg4);

    if (spawned.object == NULL) {
        /* Spawn failed: the first two arguments are handed back. */
        return (SpawnOwnedResult){NULL, arg0, arg2};
    }

    /* The spawn result carries the new object's address as a number. */
    BattleObject *obj = spawned.object;

    /* Store the entry arguments in the new object's extra vars. */
    obj->ExtraWord6c = arg0;
    obj->ExtraWord68 = arg1;
    obj->ExtraWord64 = arg2;
    obj->ExtraWord60 = arg3;

    /* Copy the owner's position and alliance, and link back to the owner. */
    obj->XCoord = owner->XCoord;
    obj->YCoord = owner->YCoord;
    obj->ZCoord = owner->ZCoord;
    obj->AllianceAndDirectionFlip = owner->AllianceAndDirectionFlip;
    obj->RelatedObject1Ptr = owner;

    obj->Flags |= OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    /* Clear the two trailing extra vars. */
    obj->ExtraWord70 = 0;
    obj->ExtraWord74 = 0;

    return (SpawnOwnedResult){obj, 0, arg2};
}

/* battle_spawnOwnedObject54(r0..r5 = entry args, owner in r5) -> r0, r1, r3. */
Next battle_spawnOwnedObject54(void) {
    SpawnOwnedResult res = spawn_owned_object54(R0, R1, R2, R3, R4, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)res.object;
    R1 = res.first_param;
    R3 = res.third_param;
    RETURN_TO_CALLER();
}

/* ── battle_ResetObjectTimerTo8_80C4072 ── */
/* The whole state word of a battle object: destroy state, with the action,
 * phase and phase-initialized bytes cleared. */
enum { OBJECT_STATE_WORD_DESTROY = 8 };

/* Puts the battle object into its destroy state unless there is no object.
 * Returns the state word if it was written, otherwise previous_value unchanged. */
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value) {
    if (object == NULL) {
        return previous_value;
    }
    object->CurStateActionPhaseAndPhaseInitialized = OBJECT_STATE_WORD_DESTROY;
    return OBJECT_STATE_WORD_DESTROY;
}

/* battle_ResetObjectTimerTo8_80C4072(r0 = object) -> r1 */
Next battle_ResetObjectTimerTo8_80C4072(void) {
    R1 = set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_setExtraVar10_80C407C ── */
/* Raise the flag at ExtraVars+0x10 of a battle object, if there is an object (non-null). */
void set_object_extra_flag_sub_80C407C(BattleObject *object) {
    if (object != 0) {
        object->ExtraWord70 = 1;
    }
}

/* battleObject_setExtraVar10_80C407C(r0 = battle object or 0) */
Next battleObject_setExtraVar10_80C407C(void) {
    set_object_extra_flag_sub_80C407C(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battle_SetObjectExtraFlag14_80C4086 ── */
/* Mark a battle object's ExtraVars+0x14 flag as set.
 * A null object pointer is ignored. */
void set_object_extra_flag14(BattleObject *object) {
    if (object == 0) {
        return;
    }
    object->ExtraWord74 = 1;
}

/* battle_SetObjectExtraFlag14_80C4086(r0 = object) */
Next battle_SetObjectExtraFlag14_80C4086(void) {
    set_object_extra_flag14(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battleObject_setExtraFlagIfPresent_80C4090 ── */
/* Set the flag word at ExtraVars+0x18 of a battle object, if there is an object.
 * Returns the value left in r1: 1 if the flag was set, else r1 unchanged. */
u32 set_object_extra_flag_sub_80C4090(BattleObject *object, u32 r1_in) {
    if (object == 0) {
        return r1_in;
    }

    object->ExtraWord78 = 1;
    return 1;
}

/* battleObject_setExtraFlagIfPresent_80C4090(r0 = battle object or 0) -> r1 */
Next battleObject_setExtraFlagIfPresent_80C4090(void) {
    R1 = set_object_extra_flag_sub_80C4090(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── battle_applyBackRowOffset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_applyBackRowOffset(BattleObject *obj) {
    set_panels_from_object(obj);
}

#define BACK_ROW_PANEL_Y 3        /* panel row that gets no offset */
#define BACK_ROW_STEP    0x180000 /* 16.16 fixed point: 24 pixels per row */

/* Shift a battle object according to how many rows it is from row 3. The same
 * amount is added to Y and Z, then both whole-pixel halves (Y16, Z16) get one
 * more pixel. Y and Z are 32-bit values split into a low halfword (Y, Z) and a
 * high halfword (Y16, Z16); they are read and written as those two halves.
 * Returns object_addr unchanged. */
BattleObject *apply_back_row_offset(BattleObject *object, BattleObject *object_addr) {
    call_object_setPanelsFromCoordinates_battle_applyBackRowOffset(object_addr);

    u32 rows_from_back = BACK_ROW_PANEL_Y - object->PanelY;
    u32 offset = rows_from_back * BACK_ROW_STEP;

    u32 y = object->YFraction | (object->Y16 << 16);
    u32 z = object->Z | (object->Z16 << 16);
    u32 new_y = y + offset;
    u32 new_z = z + offset;

    object->YFraction = new_y;
    object->Y16 = new_y >> 16;
    object->Z = new_z;
    object->Z16 = new_z >> 16;

    /* Y16/Z16 are the whole-pixel halves of the coordinates; nudge each by one pixel. */
    object->Y16++;
    object->Z16++;

    return object_addr;
}

/* battle_applyBackRowOffset(battle object) -> battle object */
Next battle_applyBackRowOffset(void) {
    R5 = (u32)(uintptr_t)apply_back_row_offset(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t1_0x55_80C40D8 ── */
/* the handlers of off_80C40EC (typed functions, called directly) */
u32 spawn_beast_object(BattleObject *object);
u32 update_from_related_object(BattleObject *r5);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* State dispatch for battle object template 0x55.
 *
 * The object's CurState byte selects one of three handlers from a table:
 *   0 -> battle_object_spawnBeast_80C40F8      (state init)
 *   1 -> t1_0x55_updateFromRelatedObject_80C4146      (state update)
 *   2 -> object_freeMemory
 * The original jumps through the table with the state byte as a raw offset
 * (no bounds check, exactly as in the game), so out-of-range states
 * read past the table just like the original does.
 *
 * The handler is entered with the state byte and its own entry address as
 * arguments and the object pointer in place.  Its results are the final
 * object/toolkit-related registers, which the guest call leaves in the
 * register file, so nothing needs to be copied through return values.
 */

/* Selectors of off_80C40EC (a byte offset; the ROM words, in order: 0x080c40f9, 0x080c4147, 0x08003459). */
static u32 t1_0x55_80C40D8_dispatch(BattleObject *object) {
    u32 state = object->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        return spawn_beast_object(object);
    case CUR_STATE_UPDATE:
        return update_from_related_object(object);
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        return (uintptr_t)object;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf74ab500) */
        return (uintptr_t)object;
    }
}

/* t1_0x55_80C40D8(r5 = object, r10 = pass-through) -> r5 r8 r9 r10 r11 r12 */
Next t1_0x55_80C40D8(void) {
    R5 = t1_0x55_80C40D8_dispatch(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_object_spawnBeast_80C40F8 ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_battle_object_spawnBeast_80C40F8(u32 flags2, u32 category, u32 index,
                                                                              ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_object_spawnBeast_80C40F8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_object_spawnBeast_80C40F8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 sprite_palette_of_object(ObjectHeader *object);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette_battle_object_spawnBeast_80C40F8(ObjectHeader *object) {
    return sprite_palette_of_object(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_object_spawnBeast_80C40F8(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_object_spawnBeast_80C40F8(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_object_spawnBeast_80C40F8(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

enum { BEAST_SPRITE_LOAD_FLAGS = 0x80 };

/* Spawn a beast object: place it on its panel, load its sprite and animation,
 * then give it the update state. Returns the object pointer (unchanged). */
u32 spawn_beast_object(BattleObject *object) {
    const Rec_dword_80C40D4 *sprite_entry;
    u32 palette, flip;

    /* Place the object on its panel before loading its sprite. */
    update_object_panels(object);

    /* Param1 selects the sprite: category and index within it. */
    sprite_entry = &dword_80C40D4[object->Param1];
    object = call_sprite_load_battle_object_spawnBeast_80C40F8(BEAST_SPRITE_LOAD_FLAGS, sprite_entry->unk_00,
                                                               sprite_entry->unk_01, (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    call_sprite_noShadow_battle_object_spawnBeast_80C40F8((ObjectHeader *)object);

    /* Make the object visible and reset the animation. */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = 0;
    object->CurAnimCopy = 0;

    call_sprite_setAnimation_battle_object_spawnBeast_80C40F8(0, (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);

    /* Copy the palette of the related object, then apply this object's flip. */
    palette = call_sprite_getPalette_battle_object_spawnBeast_80C40F8((ObjectHeader *)object->RelatedObject1Ptr);
    call_sprite_setPalette_battle_object_spawnBeast_80C40F8(palette, (ObjectHeader *)object);
    flip = call_object_getFlip_battle_object_spawnBeast_80C40F8(object);
    call_sprite_setFlip_battle_object_spawnBeast_80C40F8(flip, (uintptr_t)object);

    /* Hand the object to the update state. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)object;
}

/* battle_object_spawnBeast_80C40F8: 080C40F8-080C4146 THUMB
 * inputs: r5 lr   outputs: r5   preserved: r4 r5 r6 */
Next battle_object_spawnBeast_80C40F8(void) {
    R5 = spawn_beast_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t1_0x55_updateFromRelatedObject_80C4146 ── */
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u16 get_sprite_color_shader(BattleObject *object);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
u32 battle_time_stop_flag(void);
BattlePauseQuery query_battle_paused(void);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

enum {
    RELATED_ANIMATING_Z = 0xFF /* Z16 while the related object plays an animation other than the first */
};

/* Mirror the sprite and render state of RelatedObject1 onto the battle object, then tick its sprite
 * unless the battle is paused or time is stopped. Returns the object. */
u32 update_from_related_object(BattleObject *obj) {
    BattleObject *src = obj->RelatedObject1Ptr;

    /* position */
    obj->XCoord = src->XCoord;
    obj->YCoord = src->YCoord;
    obj->ZCoord = src->ZCoord;

    /* visibility follows the related object, the other flags are kept */
    u8 flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;
    flags |= src->Flags & OBJECT_FLAG_VISIBLE;
    obj->Flags = flags;

    set_sprite_palette(sprite_palette_of_object((ObjectHeader *)src), (ObjectHeader *)obj);
    set_color_shader(get_sprite_color_shader(src), (ObjectHeader *)obj);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)obj, sprite_palette_of((ObjectHeader *)src));

    /* mosaic */
    SpriteFlagMosaic mosaic = read_sprite_flag10_and_mosaic_high((ObjectHeader *)src);
    apply_mosaic(mosaic.mosaic_high, mosaic.sprite_flag10, (ObjectHeader *)obj);

    /* facing */
    obj->DirectionFlip = src->DirectionFlip;
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* alpha blending */
    MosaicScalingResult scaling = get_mosaic_scaling_params((ObjectHeader *)src);
    SpriteAlphaResult_sprite_setAlpha alpha =
        sprite_set_alpha(scaling.scalingParam, scaling.spriteFlags, (ObjectHeader *)obj);

    /* carry and overflow as they stand when the sprite update is reached */
    bool carry;
    bool overflow;
    if (obj->ExtraWord60 == 0) {
        /* without extra vars, the Z value follows the related object's animation */
        obj->Z16 = src->CurAnim != 0 ? RELATED_ANIMATING_Z : 0;
        carry = true;
        overflow = false;
    } else {
        carry = alpha.alphaMinus16 == 0;
        overflow = ((alpha.alphaMinus16 & (0 - alpha.alphaMinus16)) >> 31) != 0;
    }

    if (battle_time_stop_flag() == 0 && query_battle_paused().paused == 0) {
        u32 carry_overflow = (carry << 31) | ((carry != overflow) << 30);
        update_object_sprite_frame(obj, alpha.blendControl, alpha.blendBlock, carry_overflow);
    }

    return (uintptr_t)obj;
}

/* t1_0x55_updateFromRelatedObject_80C4146(r5 = battle object) -> r5 */
Next t1_0x55_updateFromRelatedObject_80C4146(void) {
    R5 = update_from_related_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnType55Linked ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { OBJECT_TYPE_LINKED = 0x55 };

/* Spawn a linked battle object at the parent's position on the same side.
 * Returns the spawn result with a NULL object if no slot was available. */
SpawnedBattleObject spawn_linked_object_object_spawnType55Linked(BattleObject *parent, u32 x, u32 y, u32 z,
                                                                 u32 params) {
    SpawnedBattleObject spawn = spawn_type1(OBJECT_TYPE_LINKED, x, y, z, params);
    BattleObject *child = spawn.object;

    if (child == NULL) {
        return spawn;
    }

    /* Inherit the parent's position and alliance. */
    child->XCoord = parent->XCoord;
    child->YCoord = parent->YCoord;
    child->ZCoord = parent->ZCoord;
    child->Alliance = parent->Alliance;

    /* Link the child back to the parent and set its update flags. */
    child->RelatedObject1Ptr = parent;
    child->Flags |= (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);

    return spawn;
}

Next object_spawnType55Linked(void) {
    BattleObject *parent = G(BattleObject, R5);
    SpawnedBattleObject spawn = spawn_linked_object_object_spawnType55Linked(parent, R1, R2, R3, R4);
    R0 = (u32)(uintptr_t)spawn.object;
    R3 = spawn.z_or_pool_end;
    R5 = (u32)(uintptr_t)parent;
    RETURN_TO_CALLER();
}

/* ── battle_setActionPhase8 ── */
enum { ACTION_PHASE_RESTART_UNINITIALIZED = 8 };

/* Restart the battle state machine at phase 8 with initialization pending. */
u32 set_action_phase_8(BattleObject *battle_object, u32 passed_value) {
    if (battle_object == NULL) {
        return passed_value;
    }

    battle_object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY; /* action phase restart uninitialized */
    return ACTION_PHASE_RESTART_UNINITIALIZED;
}

/* battle_setActionPhase8: 080C4204-080C420C, bn6f asm31.s:28169 inputs: r0 lr; clobbers: nz;
 * preserved: - */
Next battle_setActionPhase8(void) {
    set_action_phase_8(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── t1_0x56_80C4348 ── */
/* t1_0x56_80C4348: 080C4348-080C4368 THUMB, bn6f asm31.s:28233
 * State dispatcher of a battle object that follows a parent object: set up the
 * sprite, keep it synced with the parent, or free the object. CurState is a raw
 * byte offset into the original handler table (not scaled). */

void battle_object_sprite_setup(BattleObject *battle_object_ptr);
void sync_sprite_with_related_battleObject_syncSpriteWithRelatedObject_80C43C4(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

static void dispatch_object_state(BattleObject *battle_object) {
    switch (battle_object->CurState) {
    case CUR_STATE_INITIALIZE:
        battle_object_sprite_setup(battle_object);
        break;
    case CUR_STATE_UPDATE:
        sync_sprite_with_related_battleObject_syncSpriteWithRelatedObject_80C43C4(battle_object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(battle_object);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

/* t1_0x56_80C4348(r5 = battle object, lr = return address) */
Next t1_0x56_80C4348(void) {
    u32 return_address = LR;
    dispatch_object_state(G(BattleObject, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_setupSprite_80C4368 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void sync_sprite_with_related_battleObject_syncSpriteWithRelatedObject_80C43C4(BattleObject *object);

enum {
    SPRITE_LOAD_FLAGS_battleObject_setupSprite_80C4368 = 0x80 /* flags the battle object's sprite is loaded with */
};

/* Set up a battle object's sprite: collision data, sprite/animation data, shadow off,
 * palette and initial animation, then move to the update state and sync with the
 * related object. The last two arguments are only handed on to the sync routine. */
void battle_object_sprite_setup(BattleObject *battle_object_ptr) {
    ObjectHeader *header = (ObjectHeader *)battle_object_ptr;
    u8 param1 = battle_object_ptr->Param1;

    /* Collision data table indexed by Param1. */
    battle_object_ptr->CollisionDataPtr = off_80C42D4[param1];

    /* Sprite category and index from the per-Param1 entry table. */
    const Rec_byte_80C4320 *sprite_table_entry = &byte_80C4320[param1];
    u8 sprite_category = sprite_table_entry->unk_00;
    u8 sprite_index = sprite_table_entry->unk_01;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_setupSprite_80C4368, sprite_category, sprite_index,
                                   header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Palette 0, unless Param2 is 0: then take the related object's palette. */
    u32 palette = 0;
    if (battle_object_ptr->Param2 == 0) {
        palette = sprite_palette_of_object((ObjectHeader *)battle_object_ptr->RelatedObject1Ptr);
    }
    set_sprite_palette(palette, header);

    /* Kick off the requested initial animation. */
    u8 initial_anim = battle_object_ptr->Param4;
    battle_object_ptr->CurAnimAndCurAnimCopy = initial_anim;
    set_sprite_animation_sprite_setAnimation(header, initial_anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    battle_object_ptr->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    sync_sprite_with_related_battleObject_syncSpriteWithRelatedObject_80C43C4(battle_object_ptr);
}

Next battleObject_setupSprite_80C4368(void) {
    u32 saved_r4 = R4;
    battle_object_sprite_setup(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_syncSpriteWithRelatedObject_80C43C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_palette_of_object(ObjectHeader *object);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette_battleObject_syncSpriteWithRelatedObject_80C43C4(ObjectHeader *object) {
    return sprite_palette_of_object(object);
}

u16 get_sprite_color_shader(BattleObject *object);
/* generated wrapper: sprite_getColorShader calls its typed function get_sprite_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_getColorShader_battleObject_syncSpriteWithRelatedObject_80C43C4(BattleObject *object) {
    return get_sprite_color_shader(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void update_battle_object_sprite_battleObject_updateSprite_80C4484(BattleObject *obj);

/* battleObject_syncSpriteWithRelatedObject_80C43C4: 080C43C4-080C4484 THUMB, bn6f asm31.s:28298 */

enum {
    FIXED_POINT_ONE = 0x10000, /* one unit in 16.16 fixed point, added to Y and Z */
    ACTION_UPDATE_SPRITE_battleObject_syncSpriteWithRelatedObject_80C43C4 =
        0 /* byte offset of the only action handler */
};

/* Advance the animation by this object's Param4, using the related object's CurAnim. */
static void advance_animation(BattleObject *object, BattleObject *related) {
    object->CurAnim = related->CurAnim + object->Param4;
}

/* Copy the position from the related object. All three coordinates are read before any is written. */
static void copy_related_position(BattleObject *object, BattleObject *related) {
    u32 x = related->XCoord;
    u32 y = related->YCoord;
    u32 z = related->ZCoord;
    object->XCoord = x;
    object->YCoord = y;
    object->ZCoord = z;
}

/* Set the Y and Z heights. With extra vars, rise one unit. Otherwise, look up the byte
 * table at (CurAnim - Param4): if that entry is 0, drop one unit, else copy both heights
 * from the related object. */
static void update_height(BattleObject *object, BattleObject *related) {
    if (object->ExtraWord60 != 0) {
        object->ZCoord += FIXED_POINT_ONE;
        object->YCoord += FIXED_POINT_ONE;
    } else {
        s32 parent_anim = object->CurAnim - object->Param4;
        const u8 *offset_table = (const u8 *)object->CollisionDataPtr;
        if (offset_table[parent_anim] == 0) {
            object->ZCoord -= FIXED_POINT_ONE;
            object->YCoord -= FIXED_POINT_ONE;
        } else {
            object->ZCoord = related->ZCoord;
            object->YCoord = related->YCoord;
        }
    }
}

/* While the phase is not initialised, copy the visibility flag from the related object
 * into this object's header flags. */
static void sync_visibility(BattleObject *object, BattleObject *related) {
    if (object->PhaseInitialized == 0) {
        u32 own_flags = object->Flags & ~OBJECT_FLAG_VISIBLE;
        u32 related_flag = related->Flags & OBJECT_FLAG_VISIBLE;
        object->Flags = own_flags | related_flag;
    }
}

/* Keep an attached sprite object in step with the object it follows, then run its action handler.
 * The last two parameters are unused here; other files pass them. */
void sync_sprite_with_related_battleObject_syncSpriteWithRelatedObject_80C43C4(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;

    advance_animation(object, related);
    copy_related_position(object, related);
    update_height(object, related);
    sync_visibility(object, related);

    /* Copy the palette unless Param2 is set. */
    if (object->Param2 == 0) {
        u32 palette = call_sprite_getPalette_battleObject_syncSpriteWithRelatedObject_80C43C4(
            (ObjectHeader *)object->RelatedObject1Ptr);
        set_sprite_palette(palette, (ObjectHeader *)object);
    }

    /* Copy the colour shader and the final palette. */
    u32 shader = call_sprite_getColorShader_battleObject_syncSpriteWithRelatedObject_80C43C4(object->RelatedObject1Ptr);
    set_color_shader(shader, (ObjectHeader *)object);

    u32 final_palette = sprite_palette_of((ObjectHeader *)object->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)object, final_palette);

    /* Sprite mosaic, then the direction flip. */
    SpriteFlagMosaic render = read_sprite_flag10_and_mosaic_high((ObjectHeader *)object->RelatedObject1Ptr);
    apply_mosaic(render.mosaic_high, render.sprite_flag10, (ObjectHeader *)object);

    object->DirectionFlip = object->RelatedObject1Ptr->DirectionFlip;

    u32 flipped = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flipped, (uintptr_t)object);

    /* Run the handler for the current action. */
    switch (object->CurAction) {
    case ACTION_UPDATE_SPRITE_battleObject_syncSpriteWithRelatedObject_80C43C4:
        update_battle_object_sprite_battleObject_updateSprite_80C4484(object);
        break;
    default: /* outside the jump table: not a valid action */
        break;
    }
}

Next battleObject_syncSpriteWithRelatedObject_80C43C4(void) {
    u32 entry_r4 = R4;
    u32 object = R5;
    u32 return_address = LR;
    sync_sprite_with_related_battleObject_syncSpriteWithRelatedObject_80C43C4(G(BattleObject, R5));
    R4 = entry_r4;
    R5 = object;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSprite_80C4484 ── */
u32 battle_time_stop_flag(void);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
AnimUpdateResult battleObject_updateSpriteAnimIfChanged(BattleObject *obj, ObjectHeader *objAddr);

/* Is a time-stop effect freezing the battle? Called directly from other files. */
bool battle_is_time_stopped(void) {
    return battle_time_stop_flag() != 0;
}

/* Per-frame sprite update for a battle object: takes the mosaic scaling
 * parameters of the related object's sprite and applies them as this object's
 * alpha setup. A non-zero Param3 selects the "refresh animation if changed"
 * update; otherwise the generic sprite update runs unless time is stopped. */
void update_battle_object_sprite_battleObject_updateSprite_80C4484(BattleObject *obj) {
    MosaicScalingResult mosaic = get_mosaic_scaling_params((ObjectHeader *)obj->RelatedObject1Ptr);

    sprite_set_alpha(mosaic.scalingParam, mosaic.spriteFlags, (ObjectHeader *)obj);

    if (obj->Param3 != 0) {
        battleObject_updateSpriteAnimIfChanged(obj, (ObjectHeader *)obj);
    } else if (!battle_is_time_stopped()) {
        update_object_sprite_object_updateSprite(obj);
    }
}

Next battleObject_updateSprite_80C4484(void) {
    update_battle_object_sprite_battleObject_updateSprite_80C4484(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject56LinkedToOwner_80C44A8 ── */
enum {
    LINKED_OBJECT_SPAWN_INDEX_battle_spawnObject56LinkedToOwner_80C44A8 = 0x56, /* type 1 battle object spawned here */
};

/* The linked spawn plus what only this function's own entry point hands back. */

SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawns object 0x56 and, if it was created, links it to its owner:
 * stores the owner pointer, copies the owner's alliance/direction flags,
 * and sets the pause-update and update-during-timestop bits in the new object's header flags. */
Object56Spawn spawn_and_link_object56(BattleObject *owner, u32 x, u32 y, u32 z, u32 params) {
    SpawnedBattleObject spawn =
        spawn_type1(LINKED_OBJECT_SPAWN_INDEX_battle_spawnObject56LinkedToOwner_80C44A8, x, y, z, params);
    BattleObject *spawned = spawn.object;
    /* Without a new object these two stay as the spawn left them. */
    u32 header_flags = spawn.list_head_or_slot_map;
    u32 flag_mask = spawn.neighbor_or_slot_mask;
    u32 nz_value = 0;

    if (spawned != NULL) {
        spawned->RelatedObject1Ptr = owner;
        spawned->AllianceAndDirectionFlip = owner->AllianceAndDirectionFlip;

        flag_mask = OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        header_flags = spawned->Flags | flag_mask;
        spawned->Flags = header_flags;
        nz_value = header_flags;
    }

    /* linked: the new object, its header flags, the flag bits, the value that gives N/Z */
    return (Object56Spawn){{spawned, header_flags, flag_mask, nz_value}, spawn.z_or_pool_end, owner};
}

/* The linked spawn as the other spawners use it. */
linked_spawn_result spawn_object56_linked_to_owner(BattleObject *owner, u32 x, u32 y, u32 z, u32 params) {
    return spawn_and_link_object56(owner, x, y, z, params).linked;
}

/* battle_spawnObject56LinkedToOwner_80C44A8(r1..r4 = spawn args, r5 = owner)
 * -> r0 = new object or 0; r5 is restored to the owner. */
Next battle_spawnObject56LinkedToOwner_80C44A8(void) {
    Object56Spawn result = spawn_and_link_object56(G(BattleObject, R5), R1, R2, R3, R4);
    R0 = (u32)(uintptr_t)result.linked.spawned;
    R1 = result.linked.header_flags;
    R2 = result.linked.flag_mask;
    R3 = result.z_or_pool_end;
    R5 = (u32)(uintptr_t)result.owner;
    SET_FLAGS_ADD(result.linked.nz_value, 0);
    RETURN_TO_CALLER();
}

/* ── battle_objectSetStateActionPhase8 ── */
/* State word of an object being released: state 8 (destroy), with the action,
 * phase and phase-initialized bytes above it cleared. */
enum { OBJECT_STATE_WORD_DESTROY_battle_objectSetStateActionPhase8 = 8 };

/* Switch a battle object to its destroy state, if there is one.
 * Returns the new state word when the object was updated, else the incoming
 * value unchanged (the original leaves it alone when the object pointer is null). */
u32 set_object_action_phase8(BattleObject *battle_object, u32 passthrough_value) {
    if (battle_object == 0) {
        return passthrough_value;
    }
    battle_object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return OBJECT_STATE_WORD_DESTROY_battle_objectSetStateActionPhase8;
}

Next battle_objectSetStateActionPhase8(void) {
    set_object_action_phase8(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── battle_EndObjectCurrentAnim_80C44D2 ── */
/* what ending the animation leaves for the caller: the two values and the palette record from the
 * sprite refresh, its last value, and the flags */

SpriteAnimRefresh refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(
    BattleObject *obj, ObjectHeader *objAddr, u32 paletteRecord, u32 lastUpdateValue, bool carry, bool overflow);

/* End the object's current animation: mark the animation copy as 0xFF and let
 * the sprite animation update pick up the change. A NULL object is a no-op that
 * hands back the values it was given. */
EndAnimResult end_anim_and_refresh(BattleObject *object, u32 secondValue, u32 paletteRecord, u32 lastUpdateValue,
                                   bool carry, bool overflow) {
    EndAnimResult result = {0, secondValue, paletteRecord, lastUpdateValue, {0, carry, overflow}};

    if (object != NULL) {
        object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

        /* the refresh is entered with carry and overflow clear */
        SpriteAnimRefresh refresh = refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(
            object, (ObjectHeader *)object, paletteRecord, lastUpdateValue, false, false);
        u32 addend = refresh.carryAddend;

        result.firstValue = refresh.update.firstValue;
        result.secondValue = refresh.update.secondValue;
        result.paletteRecord = refresh.paletteRecord;
        result.lastUpdateValue = refresh.lastUpdateValue;
        result.flags.nzValue = refresh.update.flagResult;
        /* carry and overflow of addend + addend */
        result.flags.carry = (addend >> 31) != 0;
        result.flags.overflow = ((addend ^ (addend + addend)) >> 31) != 0;
    }
    return result;
}

/* End the object's current animation, reporting only the flags. */
EndAnimFlags end_object_current_anim(BattleObject *object, bool carry, bool overflow) {
    return end_anim_and_refresh(object, 0, 0, 0, carry, overflow).flags;
}

/* battle_EndObjectCurrentAnim_80C44D2(r0 = battle object) -> r0-r3, flags */
Next battle_EndObjectCurrentAnim_80C44D2(void) {
    u32 savedR5 = R5;
    EndAnimResult r = end_anim_and_refresh(G(BattleObject, R0), R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = r.firstValue, R1 = r.secondValue;
    R2 = r.paletteRecord, R3 = r.lastUpdateValue;
    R5 = savedR5;
    SET_FLAGS_NZ(r.flags.nzValue);
    cpu.c = r.flags.carry, cpu.v = r.flags.overflow;
    RETURN_TO_CALLER();
}

/* ── object_setByte0BAndSetFlagBit02_80C44E4 ── */
/*
 * object_setByte0BAndSetFlagBit02_80C44E4: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C44E4-080C44FA
 * THUMB, bn6f asm31.s:29463). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C44E4_typed) */
static Next L_object_setByte0BAndSetFlagBit02_80C44E4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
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
    /* 080C44E4: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 080C44E6: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080C44F8;
    }
    /* 080C44E8: beq locret_80C44F8 */
    /* 080C44EA: mov r1, #1 */
    r1 = 1;
    /* 080C44EC: strb r1, [r0,#0xb] */
    ST8(r0 + 0xB, r1);
    /* 080C44EE: mov r5, r0 */
    r5 = r0;
    /* 080C44F0: ldrb r0, [r5] */
    r0 = LD8(r5);
    /* 080C44F2: mov r1, #2 */
    r1 = 2;
    /* 080C44F4: orr r0, r1 */
    r0 = r0 | r1;
    /* 080C44F6: strb r0, [r5] */
    ST8(r5, r0);
L_080C44F8:;
    /* 080C44F8: pop {r5,pc} */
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
static void sub_80C44E4_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_object_setByte0BAndSetFlagBit02_80C44E4);
    LR = return_address;
}

/*
 * object_setByte0BAndSetFlagBit02_80C44E4(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_setByte0BAndSetFlagBit02_80C44E4(void) {
    sub_80C44E4_typed(R0);
    return DONE;
}

/* ── object_setByte0BAndClearFlagBit02_80C44FA ── */
/*
 * object_setByte0BAndClearFlagBit02_80C44FA: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C44FA-080C4510
 * THUMB, bn6f asm31.s:29481). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C44FA_typed) */
static Next L_object_setByte0BAndClearFlagBit02_80C44FA(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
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
    /* 080C44FA: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 080C44FC: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080C450E;
    }
    /* 080C44FE: beq locret_80C450E */
    /* 080C4500: mov r1, #1 */
    r1 = 1;
    /* 080C4502: strb r1, [r0,#0xb] */
    ST8(r0 + 0xB, r1);
    /* 080C4504: mov r5, r0 */
    r5 = r0;
    /* 080C4506: ldrb r0, [r5] */
    r0 = LD8(r5);
    /* 080C4508: mov r1, #2 */
    r1 = 2;
    /* 080C450A: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080C450C: strb r0, [r5] */
    ST8(r5, r0);
L_080C450E:;
    /* 080C450E: pop {r5,pc} */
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
static void sub_80C44FA_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_object_setByte0BAndClearFlagBit02_80C44FA);
    LR = return_address;
}

/*
 * object_setByte0BAndClearFlagBit02_80C44FA(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_setByte0BAndClearFlagBit02_80C44FA(void) {
    sub_80C44FA_typed(R0);
    return DONE;
}

/* ── clearByte0BIfNonNull_80C4510 ── */
/*
 * clearByte0BIfNonNull_80C4510: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C4510-080C451A
 * THUMB, bn6f asm31.s:29499). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C4510_typed) */
static Next L_clearByte0BIfNonNull_80C4510(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080C4510: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080C4518;
    }
    /* 080C4512: beq locret_80C4518 */
    /* 080C4514: mov r1, #0 */
    r1 = 0;
    /* 080C4516: strb r1, [r0,#0xb] */
    ST8(r0 + 0xB, r1);
L_080C4518:;
    /* 080C4518: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80C4510_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_clearByte0BIfNonNull_80C4510);
    LR = return_address;
}

/*
 * clearByte0BIfNonNull_80C4510(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next clearByte0BIfNonNull_80C4510(void) {
    sub_80C4510_typed(R0);
    return DONE;
}

/* ── addToByte07IfNonNull_80C451A ── */
/*
 * addToByte07IfNonNull_80C451A: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C451A-080C4526
 * THUMB, bn6f asm31.s:29511). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C451A_typed) */
static Next L_addToByte07IfNonNull_80C451A(void) {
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
    /* 080C451A: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080C4524;
    }
    /* 080C451C: beq locret_80C4524 */
    /* 080C451E: ldrb r2, [r0,#7] */
    r2 = LD8(r0 + 7);
    /* 080C4520: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 080C4522: strb r1, [r0,#7] */
    ST8(r0 + 7, r1);
L_080C4524:;
    /* 080C4524: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_80C451A_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_addToByte07IfNonNull_80C451A);
    LR = return_address;
}

/*
 * addToByte07IfNonNull_80C451A(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next addToByte07IfNonNull_80C451A(void) {
    sub_80C451A_typed(R0, R1);
    return DONE;
}

/* ── battle_setExtraVars ── */
/* Store the extra-vars word of a battle object.
 * r0 = battle object address, r1 = value to write into ExtraVars. */
void battle_setExtraVars_impl(BattleObject *object, u32 extraVars) {
    object->ExtraWord60 = extraVars;
}

Next battle_setExtraVars(void) {
    battle_setExtraVars_impl(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── t1_0x57_80C4530 ── */
/* t1_0x57_80C4530 -- battle-object state handler dispatch.
 *
 * Runs the handler for the object's CurState: initialise it from its related
 * object and load its sprite, copy state and sprite attributes from the
 * related object, or free its memory. */

u32 battleObject_initFromRelatedAndLoadSprite(BattleObject *obj);
void copy_state_from_related(BattleObject *self);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Run the state handler for this object. Only initialisation hands back an
 * object value, which is stored in *current_object; the other states leave it
 * as their handler does. */
static void battle_object_state_dispatch(BattleObject *object, u32 *current_object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        *current_object = battleObject_initFromRelatedAndLoadSprite(object);
        break;
    case CUR_STATE_UPDATE:
        copy_state_from_related(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        /* past the handler table: not a valid state */
        break;
    }
}

Next t1_0x57_80C4530(void) {
    battle_object_state_dispatch(G(BattleObject, R5), &R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initFromRelatedAndLoadSprite_80C4550 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 battleObject_getDamageElementOrPalette(BattleObject *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void copy_state_from_related(BattleObject *self);

enum {
    BATTLE_SPRITE_LOAD_FLAGS = 0x80, /* flags argument of the object's sprite load */
};

/* Bring a freshly created battle object into play: load its sprite resource
 * from its own parameters, apply its damage-element palette, start the
 * animation of its related object (offset by Param4), and enter the update
 * phase. Returns the object. */
u32 battleObject_initFromRelatedAndLoadSprite(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* Load the sprite resource described by the object's parameters. */
    u32 sprite_category = obj->Param1;
    u32 sprite_index = obj->Param2;
    load_object_sprite_sprite_load(BATTLE_SPRITE_LOAD_FLAGS, sprite_category, sprite_index, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Apply the palette for this object's damage element. */
    u32 palette = battleObject_getDamageElementOrPalette(obj);
    set_sprite_palette(palette, header);

    /* Start the animation the related object is in, advanced by Param4,
     * and record it in the object's CurAnim pair. */
    BattleObject *related = obj->RelatedObject1Ptr;
    u32 anim = related->CurAnim + obj->Param4;
    obj->CurAnimAndCurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);

    /* Load the new animation's frame data and run one sprite update. */
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    /* Enter the update state, then sync state and sprite with the related object. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    copy_state_from_related(obj);
    return (uintptr_t)obj;
}

/* Adapter: battle object in, the same object out. */
Next battleObject_initFromRelatedAndLoadSprite_80C4550(void) {
    R5 = battleObject_initFromRelatedAndLoadSprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_copyStateAndSyncSpriteFromRelated_80C458C ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 battleObject_getDamageElementOrPalette(BattleObject *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u16 get_sprite_color_shader(BattleObject *object);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void battleObject_updateSpriteMosaicAndExitIfNotScaled(BattleObject *object);
u32 battleObject_updateSprite_body(BattleObject *object);

enum {
    FOLLOWER_OFFSET = 0x10000,     /* 1.0 in 16.16 fixed point */
    ACTION_UPDATE_WITH_MOSAIC = 0, /* handler table byte offsets */
    ACTION_UPDATE_SPRITE = 4
};

/* Make this object mirror its related object (animation, position, visibility,
 * palette, shading and facing), then run the handler for its current action. */
void copy_state_from_related(BattleObject *self) {
    BattleObject *related = self->RelatedObject1Ptr;

    /* Animation is the related object's, shifted by Param4; restart it only on change. */
    u32 anim = related->CurAnim + self->Param4;
    self->CurAnim = anim;
    if (anim != self->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)self, anim);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)self);
    }

    /* Copy the position, pulling Y and Z back by one unit if the extra word is set. */
    u32 x = related->XCoord;
    u32 y = related->YCoord;
    u32 z = related->ZCoord;
    if (self->ExtraWord60 != 0) {
        y -= FOLLOWER_OFFSET;
        z -= FOLLOWER_OFFSET;
    }
    self->XCoord = x;
    self->YCoord = y;
    self->ZCoord = z;

    /* Take over the related object's visibility bit. */
    u32 own_flags = self->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 visible = related->Flags & OBJECT_FLAG_VISIBLE;
    self->Flags = own_flags | visible;

    /* Palette and color effects. */
    set_sprite_palette(battleObject_getDamageElementOrPalette(self), (ObjectHeader *)self);

    u32 shader = get_sprite_color_shader(self->RelatedObject1Ptr);
    set_color_shader(shader, (ObjectHeader *)self);

    u32 final_palette = sprite_palette_of((ObjectHeader *)self->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)self, final_palette);

    SpriteFlagMosaic info = read_sprite_flag10_and_mosaic_high((ObjectHeader *)self->RelatedObject1Ptr);
    apply_mosaic(info.mosaic_high, info.sprite_flag10, (ObjectHeader *)self);

    /* Face the same way as the related object. */
    BattleObject *source = self->RelatedObject1Ptr;
    self->DirectionFlip = source->DirectionFlip;
    set_sprite_flip_sprite_setFlip(read_object_flip(self).flipped, (uintptr_t)self);

    /* CurAction is a byte offset into the handler table. */
    switch (self->CurAction) {
    case ACTION_UPDATE_WITH_MOSAIC:
        battleObject_updateSpriteMosaicAndExitIfNotScaled(self);
        break;
    case ACTION_UPDATE_SPRITE:
        battleObject_updateSprite_body(self);
        break;
    default: /* outside the handler table: never happens */
        break;
    }
}

/* battleObject_copyStateAndSyncSpriteFromRelated_80C458C(r5 = battle object) */
Next battleObject_copyStateAndSyncSpriteFromRelated_80C458C(void) {
    u32 object = R5;
    copy_state_from_related(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C ── */
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
u32 read_alliance_permission_flags(void);
u32 battleObject_updateSprite_body(BattleObject *object);

/* Apply the related object's mosaic scaling to this battle object's sprite alpha.
 * If the battle state's mosaic bit is set, also end the object's current action
 * and update its sprite. */
void battleObject_updateSpriteMosaicAndExitIfNotScaled(BattleObject *object) {
    MosaicScalingResult mosaic = get_mosaic_scaling_params((ObjectHeader *)object->RelatedObject1Ptr);
    sprite_set_alpha(mosaic.scalingParam, mosaic.spriteFlags, (ObjectHeader *)object);

    /* Nothing more to do while bit 1 of the battle state word is clear. */
    u32 battle_flags = read_alliance_permission_flags();
    if (((battle_flags >> 1) & 1u) == 0u) {
        return;
    }

    if (object->Param3 == 0) {
        object->Flags &= ~OBJECT_FLAG_PAUSE_UPDATE;
    }

    /* The current action is over: switch to waiting for the animation. */
    object->CurAction = CUR_ACTION_WAIT_ANIM;
    object->CurPhaseAndPhaseInitialized = 0;

    battleObject_updateSprite_body(object);
}

/* inputs: r5 r10 lr; outputs: r5; clobbers: nz c v r0-r3 lr */
Next battleObject_updateSpriteMosaicAndExitIfNotScaled_80C461C(void) {
    u32 object = R5;
    battleObject_updateSpriteMosaicAndExitIfNotScaled(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSprite_80C464C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
typedef struct {
    u32 scalingParam;
    u32 spriteFlags;
} call_sprite_getMosaicScalingParameters_result;
/* generated wrapper: sprite_getMosaicScalingParameters calls its typed function get_mosaic_scaling_params directly (C values, no guest registers) */
static inline call_sprite_getMosaicScalingParameters_result call_sprite_getMosaicScalingParameters(
    ObjectHeader *object) {
    MosaicScalingResult result = get_mosaic_scaling_params(object);
    return (call_sprite_getMosaicScalingParameters_result){result.scalingParam, result.spriteFlags};
}

SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
/* generated wrapper: sprite_setAlpha calls its typed function sprite_set_alpha directly (C values, no guest registers) */
static inline void call_sprite_setAlpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase) {
    sprite_set_alpha(alpha, spriteBits, objectBase);
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battleObject_updateSprite_80C464C(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
/* generated wrapper: object_updateSprite calls its typed function update_object_sprite_object_updateSprite directly (C values, no guest registers) */
static inline void call_object_updateSprite_battleObject_updateSprite_80C464C(BattleObject *obj) {
    update_object_sprite_object_updateSprite(obj);
}

TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
/* generated wrapper: object_updateSpriteTimestop calls its typed function update_sprite_timestop_object_updateSpriteTimestop directly (C values, no guest registers) */
static inline void call_object_updateSpriteTimestop_battleObject_updateSprite_80C464C(u32 r5) {
    update_sprite_timestop_object_updateSpriteTimestop(G(ObjectHeader, r5), G(ObjectHeader, r5), G(BattleObject, r5));
}

AnimUpdateResult battleObject_updateSpriteAnimIfChanged(BattleObject *obj, ObjectHeader *objAddr);
/* generated wrapper: battleObject_updateSpriteAnimIfChanged_801BCD0 calls its typed function battleObject_updateSpriteAnimIfChanged directly (C values, no guest registers) */
static inline void call_battleObject_updateSpriteAnimIfChanged_801BCD0(u32 r5) {
    battleObject_updateSpriteAnimIfChanged(G(BattleObject, r5), G(ObjectHeader, r5));
}

enum {
    SPRITE_UPDATE_BLOCKING_FLAGS_battleObject_updateSprite_80C464C = 0x100800,
    SPRITE_UPDATE_TIMESTOP_AWARE = 1,
    SPRITE_UPDATE_ANIMATION_ONLY = 2
};

/* Apply the related object's blend settings, then update this object's sprite. */
u32 battleObject_updateSprite_body(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    BattleObject *objectAddr = object;

    call_sprite_getMosaicScalingParameters_result mosaic =
        call_sprite_getMosaicScalingParameters((ObjectHeader *)related);
    call_sprite_setAlpha(mosaic.scalingParam, mosaic.spriteFlags, ((ObjectHeader *)objectAddr));

    /* The related object's collision flags can suppress any update mode. */
    if (object->ExtraWord6c != 0) {
        CollisionData *collision = related->CollisionDataPtr;
        if (collision->ObjectFlags1 & SPRITE_UPDATE_BLOCKING_FLAGS_battleObject_updateSprite_80C464C) {
            return (uintptr_t)objectAddr;
        }
    }

    switch (object->Param3) {
    case SPRITE_UPDATE_TIMESTOP_AWARE:
        call_object_updateSpriteTimestop_battleObject_updateSprite_80C464C((uintptr_t)objectAddr);
        break;
    case SPRITE_UPDATE_ANIMATION_ONLY:
        call_battleObject_updateSpriteAnimIfChanged_801BCD0((uintptr_t)objectAddr);
        break;
    default:
        /* The time-stop wrapper returns true when battle time is running. */
        if (!call_battle_isTimeStop_battleObject_updateSprite_80C464C()) {
            return (uintptr_t)objectAddr;
        }
        call_object_updateSprite_battleObject_updateSprite_80C464C(objectAddr);
        break;
    }

    return (uintptr_t)objectAddr;
}

/* battleObject_updateSprite_80C464C(r5 = object) -> r5 */
Next battleObject_updateSprite_80C464C(void) {
    R5 = battleObject_updateSprite_body(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawn_t1_0x47_probablyGeneric_80C468C ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_OBJECT_ID = 0x57, /* type-1 object index passed to the spawner */
    SPAWNED_FLAG_BIT = 0x04,  /* header flag set on the new object */
};

/* Spawn object 0x57 as a child of `parent`: link it back to the parent, copy the
 * parent's alliance, store two extra vars and set a header flag. */
ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type1(SPAWNED_OBJECT_ID, x, y, z, params);

    /* no free slot: hand back what the spawner left, with no object */
    if (spawned.object == 0) {
        return (ChildSpawn){NULL, spawned.list_head_or_slot_map, y, z, parent};
    }

    BattleObject *child = spawned.object;

    child->RelatedObject1Ptr = parent;
    child->Alliance = parent->Alliance;
    /* the y and z arguments double as the child's first two extra vars */
    child->ExtraWord60 = y;
    child->ExtraWord64 = z;

    u32 flags = child->Flags | OBJECT_FLAG_PAUSE_UPDATE;
    child->Flags = flags;

    /* the new flags and the flag bit are part of what callers get back */
    return (ChildSpawn){child, flags, SPAWNED_FLAG_BIT, z, parent};
}

/* spawn_t1_0x47(r1 = x, r2 = y, r3 = z, r4 = params, r5 = parent) -> r0 = new object or 0 */
Next spawn_t1_0x47_probablyGeneric_80C468C(void) {
    ChildSpawn spawn = spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)spawn.object;
    R1 = spawn.flagsOrListHead;
    R2 = spawn.flagBitOrFirstVar;
    R3 = spawn.extra_var1;
    R5 = (u32)(uintptr_t)spawn.parent;
    RETURN_TO_CALLER();
}

/* ── battle_setObjectStateActionPhase8 ── */
/* Action phase this function moves an object into. */
static const u32 ACTION_PHASE_ADVANCED = 8;

/* Advance an object into action phase 8: store the phase and report it in the result. */
u32 battle_setObjectStateActionPhase8_impl(BattleObject *object) {
    object->CurStateActionPhaseAndPhaseInitialized = ACTION_PHASE_ADVANCED;
    return ACTION_PHASE_ADVANCED;
}

Next battle_setObjectStateActionPhase8(void) {
    battle_setObjectStateActionPhase8_impl(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battle_objectInvalidateAnimCopy ── */
/* Invalidate the cached animation so it will be copied again. */
u32 invalidate_anim_copy(BattleObject *obj, u32 previous_result) {
    if (obj == NULL) {
        return previous_result;
    }

    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    return BATTLE_OBJ_ANIM_NONE;
}

Next battle_objectInvalidateAnimCopy(void) {
    R1 = invalidate_anim_copy(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── object_setFlag ── */
/* Set the "flag" slot of a battle object's extra vars to 1.
 * Returns the stored value, 1. */
u32 object_setFlag_impl(BattleObject *battleObject) {
    battleObject->ExtraWord68 = 1;
    return 1;
}

Next object_setFlag(void) {
    R1 = object_setFlag_impl(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battle_setObjectExtraFlagC_80C46C6 ── */
/* Mark a battle object's 13th extra var as 1 (likely a "has acted"/reset flag). */
void set_object_extra_flag(BattleObject *object) {
    object->ExtraWord6c = 1;
}

/* battle_setObjectExtraFlagC_80C46C6(r0 = battle object) */
Next battle_setObjectExtraFlagC_80C46C6(void) {
    set_object_extra_flag(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battleObject_getDamageElementOrPalette_80C46CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_palette_of_object(ObjectHeader *object);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette_battleObject_getDamageElementOrPalette_80C46CC(ObjectHeader *object) {
    return sprite_palette_of_object(object);
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

enum {
    NAVI_STAT_PALETTE_SELECTOR = 0x0E, /* NaviStats byte that is checked for the object's side */
    NAVI_STAT_UNKNOWN = 0xFF,          /* the stats byte holds no known value */
    FALLBACK_SELECTOR = 0x0C           /* selector used when the stats byte is unknown */
};

/* Get the damage-element / palette selector for a battle object.
 *
 * - If the first extra word holds the "no override" value, the object defers to
 *   its related object and the result is that object's sprite palette.
 * - Otherwise that word itself is the result. If the second extra word holds a
 *   Navi ID, the side's NaviStats byte is also checked: when it is unknown,
 *   the fallback selector is returned instead.
 */
u32 battleObject_getDamageElementOrPalette(BattleObject *object) {
    u32 override = object->ExtraWord64;

    if (override == BATTLE_OBJ_EXTRA_NO_OVERRIDE) {
        BattleObject *related = object->RelatedObject1Ptr;
        return call_sprite_getPalette_battleObject_getDamageElementOrPalette_80C46CC((ObjectHeader *)related);
    }

    u32 naviId = object->ExtraWord68;
    if (naviId == 0) {
        return override;
    }

    u8 statsByte = get_alliance_navi_stats_byte(object, NAVI_STAT_PALETTE_SELECTOR);
    if (statsByte == NAVI_STAT_UNKNOWN) {
        return FALLBACK_SELECTOR;
    }
    return override;
}

/* battleObject_getDamageElementOrPalette_80C46CC(r5 = battle object) -> r0 */
Next battleObject_getDamageElementOrPalette_80C46CC(void) {
    R0 = battleObject_getDamageElementOrPalette(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t1_0x58_80C46FC ── */
void init_spawned_battle_object_spawn_initBattleObject(BattleObject *obj);
u32 mirror_parent_sprite(BattleObject *self);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Run the current lifecycle state of this battle object: spawn it, mirror its
 * related sprite each frame, or release its slot.
 * Returns the object address the caller continues with; the update handler
 * supplies its own, the other states keep the one passed in. */
static u32 run_object_state_t1_0x58_80C46FC(BattleObject *object, u32 object_address) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_spawned_battle_object_spawn_initBattleObject(object);
        break;
    case CUR_STATE_UPDATE:
        object_address = mirror_parent_sprite(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        /* past the end of the handler table: not a valid state */
        break;
    }
    return object_address;
}

/* t1_0x58_80C46FC(r5 = battle object) */
Next t1_0x58_80C46FC(void) {
    R5 = run_object_state_t1_0x58_80C46FC(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── spawn_initBattleObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_spawn_initBattleObject(BattleObject *obj) {
    set_panels_from_object(obj);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_spawn_initBattleObject(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_spawn_initBattleObject(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_spawn_initBattleObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_spawn_initBattleObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 sprite_palette_of_object(ObjectHeader *object);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette_spawn_initBattleObject(ObjectHeader *object) {
    return sprite_palette_of_object(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_spawn_initBattleObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_spawn_initBattleObject(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_spawn_initBattleObject(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

u32 mirror_parent_sprite(BattleObject *self);
/* generated wrapper: battleObject_mirrorRelatedSpriteTick_80C4766 calls its typed function mirror_parent_sprite directly (C values, no guest registers) */
static inline void call_sub_80C4766(BattleObject *self) {
    mirror_parent_sprite(self);
}

enum {
    SPAWNED_OBJECT_SPRITE_LOAD_FLAGS = 0x80,
    SPAWNED_OBJECT_SPRITE_CATEGORY = 0x10,
    SPAWNED_OBJECT_SPRITE_INDEX = 0x5A
};

/* Finish setting up a freshly spawned battle object: place it on its panel,
 * load its sprite, start the animation chosen by Param1, copy the palette and
 * facing, then switch to the update state and run the first update. */
void init_spawned_battle_object_spawn_initBattleObject(BattleObject *obj) {
    u32 anim;
    u32 palette;
    u32 flip;

    call_object_setPanelsFromCoordinates_spawn_initBattleObject(obj);

    /* load the object's sprite; no shadow */
    call_sprite_load_spawn_initBattleObject(SPAWNED_OBJECT_SPRITE_LOAD_FLAGS, SPAWNED_OBJECT_SPRITE_CATEGORY,
                                            SPAWNED_OBJECT_SPRITE_INDEX, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_spawn_initBattleObject((ObjectHeader *)obj);
    call_sprite_noShadow_spawn_initBattleObject((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Param1 selects the animation */
    anim = obj->Param1;
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    call_sprite_setAnimation_spawn_initBattleObject(anim, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_spawn_initBattleObject((ObjectHeader *)obj);

    /* use the same palette as the related object */
    palette = call_sprite_getPalette_spawn_initBattleObject(((ObjectHeader *)obj->RelatedObject1Ptr));
    call_sprite_setPalette_spawn_initBattleObject(palette, (ObjectHeader *)obj);

    flip = call_object_getFlip_spawn_initBattleObject(obj);
    call_sprite_setFlip_spawn_initBattleObject(flip, (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    call_sub_80C4766(obj);
}

/* spawn_initBattleObject(r5 = battle object) */
Next spawn_initBattleObject(void) {
    init_spawned_battle_object_spawn_initBattleObject(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_mirrorRelatedSpriteTick_80C4766 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_palette_of_object(ObjectHeader *object_addr);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette_sub_80C4766(ObjectHeader *object_addr) {
    return sprite_palette_of_object(object_addr);
}

u16 get_sprite_color_shader(BattleObject *object);
/* generated wrapper: sprite_getColorShader calls its typed function get_sprite_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_getColorShader_sub_80C4766(ObjectHeader *object) {
    return get_sprite_color_shader((BattleObject *)object);
}

SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
typedef struct {
    u32 palette_record, frame_data;
} call_sprite_setAlpha_result_sub_80C4766;
/* generated wrapper: sprite_setAlpha calls its typed function sprite_set_alpha directly (C values, no guest registers) */
static inline call_sprite_setAlpha_result_sub_80C4766 call_sprite_setAlpha_sub_80C4766(u32 alpha, u32 spriteBits,
                                                                                       ObjectHeader *object) {
    SpriteAlphaResult_sprite_setAlpha result = sprite_set_alpha(alpha, spriteBits, object);
    return (call_sprite_setAlpha_result_sub_80C4766){result.blendControl, result.blendBlock};
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
u32 battle_time_stop_flag(void);
BattlePauseQuery query_battle_paused(void);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* carry set, overflow clear (the state after an equal compare), in the packed
 * form the sprite update takes */
#define ANIM_MATCH_CARRY_OVERFLOW 0xC0000000

/* Effect object that shadows its parent (RelatedObject1): it copies the parent's
 * position, visibility and sprite look every frame, and frees itself once the
 * parent leaves the animation given in Param2. Returns the object's address. */
u32 mirror_parent_sprite(BattleObject *self) {
    BattleObject *parent = self->RelatedObject1Ptr;

    /* follow the parent's position */
    u32 x = parent->XCoord;
    u32 y = parent->YCoord;
    u32 z = parent->ZCoord;
    self->XCoord = x;
    self->YCoord = y;
    self->ZCoord = z;

    /* be visible exactly when the parent is */
    parent = self->RelatedObject1Ptr;
    u32 ownFlags = self->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 parentVisible = parent->Flags & OBJECT_FLAG_VISIBLE;
    self->Flags = ownFlags | parentVisible;

    /* copy the parent's palettes and color effects */
    u32 palette = call_sprite_getPalette_sub_80C4766((ObjectHeader *)self->RelatedObject1Ptr);
    set_sprite_palette(palette, (ObjectHeader *)self);

    u32 colorShader = call_sprite_getColorShader_sub_80C4766((ObjectHeader *)self->RelatedObject1Ptr);
    set_color_shader(colorShader, (ObjectHeader *)self);

    u32 finalPalette = sprite_palette_of((ObjectHeader *)self->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)self, finalPalette);

    SpriteFlagMosaic flagMosaic = read_sprite_flag10_and_mosaic_high((ObjectHeader *)self->RelatedObject1Ptr);
    apply_mosaic(flagMosaic.mosaic_high, flagMosaic.sprite_flag10, (ObjectHeader *)self);

    /* face the same way as the parent */
    parent = self->RelatedObject1Ptr;
    self->DirectionFlip = parent->DirectionFlip;
    ObjectFlip flip = read_object_flip(self);
    set_sprite_flip_sprite_setFlip(flip.flipped, (uintptr_t)self);

    /* copy the parent's mosaic/scaling and alpha */
    MosaicScalingResult scaling = get_mosaic_scaling_params((ObjectHeader *)self->RelatedObject1Ptr);
    call_sprite_setAlpha_result_sub_80C4766 alpha =
        call_sprite_setAlpha_sub_80C4766(scaling.scalingParam, scaling.spriteFlags, (ObjectHeader *)self);

    /* the parent has moved on to another animation: this effect is done */
    parent = self->RelatedObject1Ptr;
    if (parent->CurAnim != self->Param2) {
        release_battle_object_memory(self);
        return (uintptr_t)self;
    }

    /* animate only while the battle is running */
    if (battle_time_stop_flag() != 0) {
        return (uintptr_t)self;
    }
    if (query_battle_paused().paused != 0) {
        return (uintptr_t)self;
    }
    update_object_sprite_frame(self, alpha.palette_record, alpha.frame_data, ANIM_MATCH_CARRY_OVERFLOW);
    return (uintptr_t)self;
}

/* battleObject_mirrorRelatedSpriteTick_80C4766(r5 = effect object) -> r5 */
Next battleObject_mirrorRelatedSpriteTick_80C4766(void) {
    R5 = mirror_parent_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildFromParent_80C47EC ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_INDEX_battleObject_spawnChildFromParent_80C47EC = 0x58, /* type-1 battle object spawned as the child */
    CHILD_OBJECT_FLAGS = 0x14                                            /* header flags added to the new child */
};

/* What spawning a child hands back: the two values in ChildSpawnRegs and the spawner's third leftover. */

/* Spawn type-1 battle object 0x58 as a child of `parent`. The child takes the
 * parent's position, side and current animation. x, y, z and params are
 * handed straight to the spawner. If the spawn fails, the spawner's leftovers
 * are returned unchanged. */
Type1ChildOutcome spawn_child(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    SpawnedBattleObject spawn;
    spawn = spawn_type1(CHILD_OBJECT_INDEX_battleObject_spawnChildFromParent_80C47EC, x, y, z, params);
    BattleObject *child = spawn.object;

    if (child == NULL) {
        return (Type1ChildOutcome){{spawn.list_head_or_slot_map, spawn.neighbor_or_slot_mask}, spawn.z_or_pool_end};
    }

    child->XCoord = parent->XCoord;
    child->YCoord = parent->YCoord;
    child->ZCoord = parent->ZCoord;
    child->Alliance = parent->Alliance;
    child->RelatedObject1Ptr = parent;
    child->Param2 = parent->CurAnim;

    u32 child_flags = child->Flags | OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    child->Flags = child_flags;
    return (Type1ChildOutcome){{child_flags, CHILD_OBJECT_FLAGS}, spawn.z_or_pool_end};
}

ChildSpawnRegs spawn_child_object_sub_80C47EC(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    return spawn_child(x, y, z, params, parent).values;
}

Next battleObject_spawnChildFromParent_80C47EC(void) {
    BattleObject *parent = G(BattleObject, R5);
    Type1ChildOutcome result = spawn_child(R1, R2, R3, R4, parent);
    R2 = result.values.child_flags_or_slot_mask;
    R5 = (u32)(uintptr_t)parent;
    RETURN_TO_CALLER();
}

/* ── setWord08To8IfNonNull_80C481C ── */
/*
 * setWord08To8IfNonNull_80C481C: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C481C-080C4828
 * THUMB, bn6f asm31.s:29980). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C481C_typed) */
static Next L_setWord08To8IfNonNull_80C481C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080C481C: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080C4824;
    }
    /* 080C481E: beq locret_80C4824 */
    /* 080C4820: mov r1, #8 */
    r1 = 8;
    /* 080C4822: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
L_080C4824:;
    /* 080C4824: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80C481C_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setWord08To8IfNonNull_80C481C);
    LR = return_address;
}

/*
 * setWord08To8IfNonNull_80C481C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setWord08To8IfNonNull_80C481C(void) {
    sub_80C481C_typed(R0);
    return DONE;
}
