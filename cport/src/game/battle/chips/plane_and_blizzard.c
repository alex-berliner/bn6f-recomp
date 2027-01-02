/*
 * battle/chips/plane_and_blizzard.c
 * The AirRaid plane, the snowball of BlzrdBal, and a short-lived attack object.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x3_80B88D0 ── */
/* the handlers of off_80B88E4 (typed functions, called directly) */
BattleObject *battle_initObjectDefaultSprite_impl(BattleObject *obj);
void sync_sprite_from_related_object(BattleObject *self);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Selectors of off_80B88E4 (a byte offset; the ROM words, in order: 0x080b88f1, 0x080b8933, 0x08003459). */
static void update_t1_0x3_80B88D0(BattleObject *object) {
    u32 state = object->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        battle_initObjectDefaultSprite_impl(object);
        break;
    case CUR_STATE_UPDATE:
        sync_sprite_from_related_object(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf755b500) */
        break;
    }
}

/* t1_0x3_80B88D0: dispatch the object in r5 according to its CurState.
 * Inputs arrive in r5/r10/lr; the r5/r8-r12 outputs are whatever the selected
 * handler leaves behind, so the adapter computes no results of its own. */
Next t1_0x3_80B88D0(void) {
    update_t1_0x3_80B88D0(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initObjectDefaultSprite ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    DEFAULT_SPRITE_LOAD_FLAGS = 0x80,
    DEFAULT_SPRITE_CATEGORY = 0x10,
    DEFAULT_SPRITE_INDEX = 0x3D,
    DEFAULT_ANIMATION_battle_initObjectDefaultSprite = 0,
    DEFAULT_PALETTE_battle_initObjectDefaultSprite = 0,
};

/* Reset a battle object to its default sprite setup: reload its standard
 * sprite resources, clear animation state, re-apply its current flip, and
 * hand it over to the normal per-frame update logic. Returns the object. */
BattleObject *battle_initObjectDefaultSprite_impl(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* Recompute the object's panel coordinates from its world position. */
    update_object_panels(obj);

    /* Load the default sprite and its animation data, without a shadow. */
    load_object_sprite_sprite_load(DEFAULT_SPRITE_LOAD_FLAGS, DEFAULT_SPRITE_CATEGORY, DEFAULT_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start the default animation and load its data. */
    obj->CurAnim = DEFAULT_ANIMATION_battle_initObjectDefaultSprite;
    obj->CurAnimCopy = DEFAULT_ANIMATION_battle_initObjectDefaultSprite;
    set_sprite_animation_sprite_setAnimation(header, DEFAULT_ANIMATION_battle_initObjectDefaultSprite);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* Default palette, and the facing the object already has. */
    set_sprite_palette(DEFAULT_PALETTE_battle_initObjectDefaultSprite, header);
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* Enter the standard state-machine phase for per-frame updates. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return obj;
}

/* battle_initObjectDefaultSprite: (r5 = battle object) -> r5 */
Next battle_initObjectDefaultSprite(void) {
    R5 = (uintptr_t)battle_initObjectDefaultSprite_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_syncSpriteFromRelatedObject_80B8932 ── */
struct ShadowOffset get_shadow_offset(ObjectHeader *sprite_object, u32 target_frame);
FrontDirection front_direction_of(BattleObject *obj);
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
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

enum {
    FOLLOW_Y_NUDGE = 0x20,  /* added to the copied Y position */
    FOLLOW_Z_NUDGE = 0x1F,  /* added to the copied Z position */
    SHADOW_ANCHOR_FRAME = 1 /* animation frame whose shadow point the sprite sits by */
};

#define SPRITE_FREEZE_FLAGS 0x80110C00u /* related object's collision flags that pause the animation */

/* Make this object's sprite follow its related object: position (offset to
 * sit by that sprite's shadow point), visibility, colors, flip, mosaic/alpha,
 * and animation. */
void sync_sprite_from_related_object(BattleObject *self) {
    u32 facing = front_direction_of(self).facing_multiplier;

    /* Copy the related object's X, Y and Z, then nudge Y and Z. */
    BattleObject *related = self->RelatedObject1Ptr;
    u32 x = related->XCoord;
    u32 y = related->YCoord;
    u32 z = related->ZCoord;
    self->XCoord = x;
    self->YCoord = y;
    self->ZCoord = z;
    self->Y16 += FOLLOW_Y_NUDGE;
    self->Z16 += FOLLOW_Z_NUDGE;

    /* Add the shadow offset (whole pixels), mirrored by the facing direction. */
    struct ShadowOffset shadow = get_shadow_offset((ObjectHeader *)related, SHADOW_ANCHOR_FRAME);
    u32 offset_x = (shadow.x << 16) * facing;
    u32 offset_y = shadow.y << 16;
    self->XCoord += offset_x;
    self->YCoord += offset_y;

    /* Match the related object's visibility. */
    related = self->RelatedObject1Ptr;
    u32 own_flags = self->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 visible = related->Flags & OBJECT_FLAG_VISIBLE;
    self->Flags = own_flags | visible;

    /* Color shader, palette and mosaic. */
    u32 shader = get_sprite_color_shader(self->RelatedObject1Ptr);
    set_color_shader(shader, (ObjectHeader *)self);

    u32 palette = sprite_palette_of((ObjectHeader *)self->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)self, palette);

    SpriteFlagMosaic related_mosaic = read_sprite_flag10_and_mosaic_high((ObjectHeader *)self->RelatedObject1Ptr);
    apply_mosaic(related_mosaic.mosaic_high, related_mosaic.sprite_flag10, (ObjectHeader *)self);

    /* Follow the related object's flip only when ExtraVars is zero. */
    if (self->ExtraWord60 == 0) {
        related = self->RelatedObject1Ptr;
        self->DirectionFlip = related->DirectionFlip;
        u32 flipped = read_object_flip(self).flipped;
        set_sprite_flip_sprite_setFlip(flipped, (uintptr_t)self);
    }

    MosaicScalingResult scaling = get_mosaic_scaling_params((ObjectHeader *)self->RelatedObject1Ptr);
    SpriteAlphaResult_sprite_setAlpha alpha =
        sprite_set_alpha(scaling.scalingParam, scaling.spriteFlags, (ObjectHeader *)self);

    /* Animate unless time is stopped or the related object's state forbids it. */
    if (battle_time_stop_flag() != 0) {
        return;
    }
    related = self->RelatedObject1Ptr;
    CollisionData *collision = related->CollisionDataPtr;
    if (collision->ObjectFlags1 & SPRITE_FREEZE_FLAGS) {
        return;
    }

    /* The sprite update takes over the carry and overflow left by setting the alpha
     * (those of 0 - alphaMinus16). It only hands the palette record back, and nothing
     * here reads it, so it starts empty. */
    bool carry = alpha.alphaMinus16 == 0;
    bool overflow = ((alpha.alphaMinus16 & (0 - alpha.alphaMinus16)) >> 31) != 0;
    u32 carry_overflow = (carry << 31) | ((carry != overflow) << 30);
    update_object_sprite_frame(self, 0, alpha.blendBlock, carry_overflow);
}

/* battleObject_syncSpriteFromRelatedObject_80B8932(r5 = battle object) */
Next battleObject_syncSpriteFromRelatedObject_80B8932(void) {
    sync_sprite_from_related_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedType1Obj3 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJ_INDEX = 3,   /* which type-1 object is spawned */
    LINKED_OBJ_FLAGS = 0x14 /* header flag bits added to the linked object */
};

/* Spawn a type-1 object (index 3) and link it to the parent object: it copies the parent's position
 * and alliance/flip, gets a pointer back to the parent, and has extra flags set. */
LinkedSpawnResult_battle_spawnLinkedType1Obj3 spawn_linked_type1_obj3(u32 x, u32 y, u32 extraVars, u32 params,
                                                                      BattleObject *parent) {
    SpawnedBattleObject spawn = spawn_type1(LINKED_OBJ_INDEX, x, y, extraVars, params);
    BattleObject *obj = spawn.object;
    /* working values that are also part of the result */
    u32 scratchValue = spawn.list_head_or_slot_map;
    u32 scratchBits = spawn.neighbor_or_slot_mask;

    if (obj != NULL) {
        obj->ExtraWord60 = extraVars;
        obj->XCoord = parent->XCoord;
        obj->YCoord = parent->YCoord;
        obj->ZCoord = parent->ZCoord;
        scratchValue = parent->AllianceAndDirectionFlip;
        obj->AllianceAndDirectionFlip = scratchValue;
        obj->RelatedObject1Ptr = parent;

        scratchBits = LINKED_OBJ_FLAGS;
        scratchValue = obj->Flags | OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        obj->Flags = scratchValue;
    }

    /* the new object, the two working values, the extra vars and the parent */
    return (LinkedSpawnResult_battle_spawnLinkedType1Obj3){obj, scratchValue, scratchBits, extraVars, parent};
}

/* battle_spawnLinkedType1Obj3(r1 = x, r2 = y, r3 = extra vars, r4 = params, r5 = parent) -> r0 = new object */
Next battle_spawnLinkedType1Obj3(void) {
    LinkedSpawnResult_battle_spawnLinkedType1Obj3 res = spawn_linked_type1_obj3(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)res.obj;
    R2 = res.r2;
    R3 = res.r3;
    R5 = (u32)(uintptr_t)res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_setObjectPhase8_80B8A0A ── */
/* Move a battle object to its destroy state, restarting its action and phase,
 * unless the object pointer is null. */
void reset_battle_object_phase_sub_80B8A0A(BattleObject *object) {
    if (object != 0) {
        /* whole state word: state 8 (destroy), with action, phase and phase-initialized cleared */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_setObjectPhase8_80B8A0A(r0 = battle object pointer) -> nothing */
Next battle_setObjectPhase8_80B8A0A(void) {
    reset_battle_object_phase_sub_80B8A0A(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── t1_0x4_80B8A18 ── */
void init_mirrored_object(BattleObject *obj);
void update_elemental_projectile_spawner(BattleObject *spawner, u32 spawn_arg, u32 caller_value);
UnscalableResult release_battle_object_memory(BattleObject *obj);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of a battle object: run the handler for its current state
 * (set up the mirrored object, update the elemental projectile spawner, or release
 * the object's memory), then update its sprite. */
static void update_object_by_state_t1_0x4_80B8A18(BattleObject *object, u32 spawn_arg, u32 caller_value) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_mirrored_object(object);
        break;
    case CUR_STATE_UPDATE:
        update_elemental_projectile_spawner(object, spawn_arg, caller_value);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    update_object_sprite_object_updateSprite(object);
}

/* t1_0x4_80B8A18(r5 = battle object) */
Next t1_0x4_80B8A18(void) {
    u32 object = R5, saved_r4 = R4;
    update_object_by_state_t1_0x4_80B8A18(G(BattleObject, R5), R3, R4);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_mirroredObjectInitSprite_80B8A3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80B8A3C;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80B8A3C
call_unpackVerActorTyAndAIIdx_800F29C_sub_80B8A3C(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80B8A3C){result.actor_type, result.ai_index};
}

CleanupResult cleanup_battle_object(BattleObject *object_addr, u32 skipMask, BattleObject *callerR5);
typedef struct {
    u32 spawn_value;
} call_battle_objectCleanup_result_sub_80B8A3C;
/* generated wrapper: battle_objectCleanup calls its typed function cleanup_battle_object directly (C values, no guest registers) */
static inline call_battle_objectCleanup_result_sub_80B8A3C call_battle_objectCleanup_sub_80B8A3C(BattleObject *object,
                                                                                                 u32 skip_mask,
                                                                                                 BattleObject *owner) {
    CleanupResult result = cleanup_battle_object(object, skip_mask, owner);
    return (call_battle_objectCleanup_result_sub_80B8A3C){result.flagValue};
}

AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
NaviPaletteLookup look_up_navi_palette(BattleObject *battle_obj, u32 last_operand);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);
void update_elemental_projectile_spawner(BattleObject *spawner, u32 spawn_arg, u32 caller_value);

enum {
    MIRRORED_ACTOR_TYPE_NAVI = 2, /* actor type whose sprite comes from the navi stats */
    NAVI_STAT_SPRITE_CLASS_battle_mirroredObjectInitSprite_80B8A3C =
        0x29, /* navi stat: class given to the sprite lookup */
    NAVI_STAT_SPRITE_CODE_battle_mirroredObjectInitSprite_80B8A3C =
        0x2C,                          /* navi stat: code given to the sprite lookup */
    MIRRORED_SPRITE_LOAD_FLAGS = 0x80, /* load flags for the mirrored sprite */
    PARENT_CLEANUP_SKIP_MASK = 0xF     /* cleanup steps left out for the parent */
};

/* Initialise a battle object that mirrors its related (parent) object: load the parent's
 * sprite, copy its position, palette and facing, clean up the parent's battle state, then
 * enter the update state and run the first update. */
void init_mirrored_object(BattleObject *obj) {
    BattleObject *source = obj->RelatedObject1Ptr;
    u32 sprite_category;
    u32 sprite_index;

    /* Pick the sprite matching the parent's actor. */
    if (call_unpackVerActorTyAndAIIdx_800F29C_sub_80B8A3C(source->NameID).actor_type == MIRRORED_ACTOR_TYPE_NAVI) {
        /* A navi: choose the sprite from the parent's battle navi stats. */
        BattleObject *navi = obj->RelatedObject1Ptr;
        u32 sprite_code =
            read_alliance_navi_stat(navi, NAVI_STAT_SPRITE_CODE_battle_mirroredObjectInitSprite_80B8A3C).value;
        u32 sprite_class =
            read_alliance_navi_stat(navi, NAVI_STAT_SPRITE_CLASS_battle_mirroredObjectInitSprite_80B8A3C).value;
        sprite_index = chip_class_lookup(sprite_class, sprite_code, &sprite_category);
    } else {
        /* The lookup is handed the parent and gives it back for the actors mirrored here. */
        ArmPositionValues sprite = lookup_arm_position(source->NameID, (uintptr_t)source);
        sprite_category = sprite.x;
        sprite_index = sprite.y;
    }

    load_object_sprite_sprite_load(MIRRORED_SPRITE_LOAD_FLAGS, sprite_category, sprite_index, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);

    obj->CurAnim = 0;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* differs from CurAnim: restart the animation */
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Copy the parent's X/Y/Z position. */
    BattleObject *parent = obj->RelatedObject1Ptr;
    u32 x = parent->XCoord;
    u32 y = parent->YCoord;
    u32 z = parent->ZCoord;
    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;
    u32 row_magnitude = z;
    ObjectPanelUpdate panels = update_object_panels_with_row_magnitude(obj, &row_magnitude);

    /* Match the parent's palette and facing. */
    u32 palette = look_up_navi_palette(obj->RelatedObject1Ptr, panels.panel.row).choice.palette;
    set_sprite_palette(palette, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80B8A3C actor =
        call_unpackVerActorTyAndAIIdx_800F29C_sub_80B8A3C(source->NameID);
    dispatch_spawn_helper(actor.actor_type, actor.ai_index, 1, obj);

    call_battle_objectCleanup_result_sub_80B8A3C cleanup =
        call_battle_objectCleanup_sub_80B8A3C(obj->RelatedObject1Ptr, PARENT_CLEANUP_SKIP_MASK, obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* First update. */
    update_elemental_projectile_spawner(obj, cleanup.spawn_value, (uintptr_t)source);
}

/* battle_mirroredObjectInitSprite_80B8A3C(r5 = battle object); r4 and r7 are preserved for the caller. */
Next battle_mirroredObjectInitSprite_80B8A3C(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 saved_r7 = R7;
    init_mirrored_object(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_updateElementalProjectileSpawner_80B8AD4 ── */
u32 find_player_by_alliance(u32 alliance);
ElemProjResult spawn_elemental_projectile_forward(u32 r3, u32 r4, BattleObject *obj);
TimerExpireResult tick_expiry_timer(BattleObject *self, u8 *r1);

/* byte offsets into the phase handler table */
enum { PHASE_SPAWN_PROJECTILE = 0, PHASE_EXPIRE_battle_updateElementalProjectileSpawner_80B8AD4 = 4 };

/* Per-frame update of the spawner: keep header flag 0x02 set only if a player of its
 * alliance can be found, then run its current phase (spawn projectile / expire).
 * The two incoming values are only handed on to the spawn phase. */
void update_elemental_projectile_spawner(BattleObject *spawner, u32 spawn_arg, u32 caller_value) {
    spawner->Flags |= OBJECT_FLAG_VISIBLE;

    if (find_player_by_alliance(spawner->Alliance) == 0) {
        spawner->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    u32 phase = spawner->CurPhase;
    u32 handler = off_80B8B00[phase / sizeof(*off_80B8B00)];

    switch (phase) {
    case PHASE_SPAWN_PROJECTILE:
        spawn_elemental_projectile_forward(spawn_arg, caller_value, spawner);
        break;
    case PHASE_EXPIRE_battle_updateElementalProjectileSpawner_80B8AD4:
        tick_expiry_timer(spawner, NULL);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* battle_updateElementalProjectileSpawner_80B8AD4(r5 = object); r4 and r5 are preserved */
Next battle_updateElementalProjectileSpawner_80B8AD4(void) {
    u32 object = R5;
    u32 caller_value = R4;
    update_elemental_projectile_spawner(G(BattleObject, R5), R3, R4);
    R4 = caller_value;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnElementalProjectileForward ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnB2Result spawn_type_b2_object(u32 x, u32 y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                                   u32 damage);

enum {
    ELEMPROJ_WINDUP_TICKS = 0x22, /* total delay before the projectile is fired */
    ELEMPROJ_FIRE_ANIM_TICK = 4,  /* timer value at which the firing animation starts */
    ELEMPROJ_FIRE_ANIM = 0xC,
    ELEMPROJ_RECOVER_TICKS = 0x5A, /* delay after a successful shot */
    ELEMPROJ_ABORT_TICKS = 1,      /* delay when the panel check fails */
    ELEMPROJ_NEXT_PHASE = 4,
    ELEMPROJ_PANEL_FLAG = 0x10,
    ELEMPROJ_FIRE_SOUND = 0x33 + 0xFF,
    ELEMPROJ_SPAWN_SOUND = 0xAC + 0xFF,
    ELEMPROJ_SPAWN_DISTANCE = 0xA
};

/* operands of a subtraction that overflows */
#define COMPARE_MOST_NEGATIVE 0x80000000u
#define COMPARE_MOST_POSITIVE 0x7FFFFFFFu
#define COMPARE_ALL_ONES      0xFFFFFFFFu

/* Pick compare operands whose carry and overflow equal the given ones. */
static void flags_to_compare(bool carry, bool overflow, ElemProjResult *result) {
    if (!overflow) {
        result->cmp_a = carry ? 1 : 0;
        result->cmp_b = carry ? 0 : 1;
    } else {
        result->cmp_a = carry ? COMPARE_MOST_NEGATIVE : COMPARE_MOST_POSITIVE;
        result->cmp_b = carry ? 1 : COMPARE_ALL_ONES;
    }
}

/* Store the next delay and advance the object to the following phase. */
static void finish_projectile_phase(BattleObject *obj, u32 delay, bool carry, bool overflow, ElemProjResult *result) {
    obj->Timer = delay;
    obj->CurPhaseAndPhaseInitialized = ELEMPROJ_NEXT_PHASE;
    result->status_value = ELEMPROJ_NEXT_PHASE;
    flags_to_compare(carry, overflow, result);
}

/* Wind up, then fire an elemental projectile in front of the object.
 * spawn_z and spawn_params are passed through to the spawned object. */
ElemProjResult spawn_elemental_projectile_forward(u32 spawn_z, u32 spawn_params, BattleObject *obj) {
    ElemProjResult result = {0};

    if (obj->PhaseInitialized == 0) {
        obj->Timer = ELEMPROJ_WINDUP_TICKS;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Timer == ELEMPROJ_FIRE_ANIM_TICK) {
        PanelLookup_object_getPanelParameters panel = find_panel_parameters(obj->PanelX, obj->PanelY);

        if (!(panel.flags & ELEMPROJ_PANEL_FLAG)) {
            /* panel check failed: give up on the shot */
            finish_projectile_phase(obj, ELEMPROJ_ABORT_TICKS, true, false, &result);
            return result;
        }

        obj->CurAnim = ELEMPROJ_FIRE_ANIM;
        play_sound_effect(ELEMPROJ_FIRE_SOUND, 0);
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;
    if ((s32)remaining >= 0) {
        /* still counting down */
        result.status_value = remaining;
        result.cmp_a = timer;
        result.cmp_b = 1;
        return result;
    }

    /* timer expired: spawn the projectile some distance ahead */
    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 x = ((direction * ELEMPROJ_SPAWN_DISTANCE) << 16) + obj->XCoord;
    u32 y = obj->YCoord;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    SpawnB2Result spawned = spawn_type_b2_object(x, y, element, spawn_z, spawn_params, obj, damage);
    SoundQueueFlags sound = play_sound_effect(ELEMPROJ_SPAWN_SOUND, spawned.y_or_header_flags);

    /* carry and signed overflow of the sound queue's final addition */
    u32 sum = sound.lhs + sound.rhs;
    bool carry = sum < sound.lhs;
    bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;

    finish_projectile_phase(obj, ELEMPROJ_RECOVER_TICKS, carry, overflow, &result);
    return result;
}

/* Adapter for the attack phase of the battle object, with its spawn parameters. */
Next battle_spawnElementalProjectileForward(void) {
    u32 saved_r6 = R6;
    spawn_elemental_projectile_forward(R3, R4, G(BattleObject, R5));
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_timerExpireKillSelfAndRelated ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_battle_timerExpireKillSelfAndRelated;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_timerExpireKillSelfAndRelated
call_unpackVerActorTyAndAIIdx_800F29C_battle_timerExpireKillSelfAndRelated(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_timerExpireKillSelfAndRelated){result.actor_type,
                                                                                               result.ai_index};
}

void teardown_run(u32 kind, u32 slot, u32 entry_r5);
KillResult kill_object_with_dependents(BattleObject *obj);

#define SIGN_BIT_battle_timerExpireKillSelfAndRelated 0x80000000u
#define ALL_BITS                                      0xFFFFFFFFu
#define MAX_SIGNED                                    0x7FFFFFFFu

/* Choose addends whose sum produces the given carry and overflow flags. */
static void addends_for_carry_overflow_battle_timerExpireKillSelfAndRelated(bool carry, bool overflow, u32 *lhs,
                                                                            u32 *rhs) {
    if (carry && overflow) {
        *lhs = SIGN_BIT_battle_timerExpireKillSelfAndRelated;
        *rhs = SIGN_BIT_battle_timerExpireKillSelfAndRelated;
    } else if (carry) {
        *lhs = ALL_BITS;
        *rhs = 1;
    } else if (overflow) {
        *lhs = MAX_SIGNED;
        *rhs = 1;
    } else {
        *lhs = 0;
        *rhs = 0;
    }
}

/* Count down the object's timer. When it runs out, tear down the related object
 * (by its name ID), destroy this object and the related one, and clear the byte
 * that ExtraVars points to. */
TimerExpireResult tick_expiry_timer(BattleObject *self, u8 *expired_flag) {
    u32 flag_lhs;
    u32 flag_rhs;
    u32 timer = self->Timer;

    self->Timer = timer - 1;
    if (timer != 0) {
        addends_for_carry_overflow_battle_timerExpireKillSelfAndRelated(true, false, &flag_lhs, &flag_rhs);
        return (TimerExpireResult){timer - 1, expired_flag, flag_lhs, flag_rhs};
    }

    BattleObject *related = self->RelatedObject1Ptr;
    call_unpackVerActorTyAndAIIdx_800F29C_result_battle_timerExpireKillSelfAndRelated actor =
        call_unpackVerActorTyAndAIIdx_800F29C_battle_timerExpireKillSelfAndRelated(related->NameID);
    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)self);

    self->Flags &= ~OBJECT_FLAG_VISIBLE;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    KillResult killed = kill_object_with_dependents(self->RelatedObject1Ptr);

    u8 *owner_flag = self->ExtraBytes60;
    *owner_flag = 0;

    /* carry and overflow as the kill's final compare leaves them */
    u32 difference = killed.cmp_lhs - killed.cmp_rhs;
    bool carry = killed.cmp_lhs >= killed.cmp_rhs;
    bool overflow = (((killed.cmp_lhs ^ killed.cmp_rhs) & (killed.cmp_lhs ^ difference)) >> 31) != 0;
    addends_for_carry_overflow_battle_timerExpireKillSelfAndRelated(carry, overflow, &flag_lhs, &flag_rhs);
    return (TimerExpireResult){0, owner_flag, flag_lhs, flag_rhs};
}

/* battle_timerExpireKillSelfAndRelated(r5 = battle object) */
Next battle_timerExpireKillSelfAndRelated(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    tick_expiry_timer(G(BattleObject, R5), G(u8, R1));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildAtPanel_80B8BA0 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_CHILD_OBJECT_INDEX = 4 /* type 1 object index spawned here */
};

/* Spawn a type 1 battle object on a panel, as a child of `parent`.
 * The new object stores the damage word and a pointer to the owner's
 * "object is alive" byte, which is set to 1.
 * Note the spawn coordinates are taken one argument along from the panel ones:
 * it receives (panel_y, element, z) as its x, y and z. */
void spawn_panel_object_battleObject_spawnChildAtPanel_80B8BA0(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params,
                                                               BattleObject *parent, u32 damage, u8 *alive_flag) {
    BattleObject *object = spawn_type1(PANEL_CHILD_OBJECT_INDEX, panel_y, element, z, params).object;
    if (object == NULL) {
        return;
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->RelatedObject1Ptr = parent;
    object->ExtraWord60 = (uintptr_t)alive_flag;
    *alive_flag = 1;

    /* Inherit the parent's side, facing and name. */
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->NameID = parent->NameID;

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

Next battleObject_spawnChildAtPanel_80B8BA0(void) {
    u32 parent = R5;
    spawn_panel_object_battleObject_spawnChildAtPanel_80B8BA0(R0, R1, R2, R3, R4, G(BattleObject, parent), R6,
                                                              G(u8, R7));
    R5 = parent; /* the spawn leaves the new object in r5; the caller keeps its own */
    RETURN_TO_CALLER();
}

/* ── t1_0x5_tempAttackObject_80B8CD8 ── */
void init_battle_navi_sprite(BattleObject *obj);
void sync_sprite_from_owner(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Run the handler for the temp-attack object's current state. */
static void temp_attack_dispatch(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_navi_sprite(obj);
        break;
    case CUR_STATE_UPDATE:
        sync_sprite_from_owner(obj);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default: /* no other state has a handler */
        break;
    }
}

Next t1_0x5_tempAttackObject_80B8CD8(void) {
    temp_attack_dispatch(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initNaviSprite_80B8CF8 ── */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
NaviStatsByte read_navi_stats_byte(u32 alliance, u32 offset);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void sync_sprite_from_owner(BattleObject *obj);

/* One entry of byte_80B8BD4: what a weapon or an overlay on its owner looks like */
typedef struct {
    u8 sprite_category;
    u8 sprite_index;
    u8 palette;
    u8 first_angle; /* goes to DirectionAngle */
    u8 arm_pose;    /* 0: it stays at the owner's position */
} OverlaySpriteEntry;

enum {
    OVERLAY_SPRITE_LOAD_FLAGS = 0x80,
    OVERLAY_TRANSFORMED_ANGLE = 0xF8,  /* DirectionAngle on a transformed player */
    OVERLAY_FIRST_PLAYER_NAME = 0x1AC, /* name IDs of the navis of the player */
    OVERLAY_LAST_PLAYER_NAME = 0x1B5,
    OVERLAY_FIXED_OFFSET = 0xF,     /* Param1: the offset depends on the owner only */
    OVERLAY_NAME_NO_OFFSET = 0x1A0, /* owners with an offset of their own in that case */
    OVERLAY_NAME_IN_FRONT = 0x1B6,
    OVERLAY_IN_FRONT_X = 11, /* offsets from the owner */
    OVERLAY_IN_FRONT_Z = -7,
    OVERLAY_ABOVE_Z = 13,
};

/* The offset from the owner is kept in the velocity fields, 16.16. */
static void set_overlay_offset(BattleObject *overlay, s32 x, s32 z) {
    overlay->XVelocity = x << 16;
    overlay->ZVelocity = z << 16;
}

static void place_overlay_on_owner(BattleObject *overlay, u32 arm_pose) {
    u32 owner_name = overlay->RelatedObject1Ptr->NameID;

    if (overlay->Param1 == OVERLAY_FIXED_OFFSET) {
        if (owner_name == OVERLAY_NAME_IN_FRONT) {
            set_overlay_offset(overlay, OVERLAY_IN_FRONT_X, OVERLAY_IN_FRONT_Z);
        } else if (owner_name != OVERLAY_NAME_NO_OFFSET) {
            set_overlay_offset(overlay, 0, OVERLAY_ABOVE_Z);
        }
    } else if (arm_pose != 0) {
        ArmPosition_getBattleArmPositionMaybe_8018810 arm =
            get_battle_arm_position(owner_name, arm_pose, overlay->Alliance, overlay->DirectionFlip);
        set_overlay_offset(overlay, arm.x, arm.y);
    }
}

/* Sets up the sprite of a weapon or an overlay that belongs to another object, as its table entry (chosen by
 * Param1) says: animation from Param2, palette moved by Param4, place from the arm of the owner. */
void init_battle_navi_sprite(BattleObject *overlay) {
    ObjectHeader *header = (ObjectHeader *)overlay;
    const OverlaySpriteEntry *entry = &((const OverlaySpriteEntry *)byte_80B8BD4)[overlay->Param1];

    load_object_sprite_sprite_load(OVERLAY_SPRITE_LOAD_FLAGS, entry->sprite_category, entry->sprite_index, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    u32 owner_name = overlay->RelatedObject1Ptr->NameID;
    bool owner_transformed = owner_name >= OVERLAY_FIRST_PLAYER_NAME && owner_name <= OVERLAY_LAST_PLAYER_NAME &&
                             read_navi_stats_byte(overlay->Alliance, offsetof(NaviStats, Transformation)).value != 0;
    overlay->DirectionAngle = owner_transformed ? OVERLAY_TRANSFORMED_ANGLE : entry->first_angle;
    overlay->CurAnim = overlay->Param2;
    overlay->CurAnimCopy = overlay->Param2;
    set_sprite_animation_sprite_setAnimation(header, overlay->Param2);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    overlay->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_palette(entry->palette + overlay->Param4, header);

    set_overlay_offset(overlay, 0, 0);
    place_overlay_on_owner(overlay, entry->arm_pose);
    overlay->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    sync_sprite_from_owner(overlay);
}

/* battle_initNaviSprite_80B8CF8(r5 = battle object) */
Next battle_initNaviSprite_80B8CF8(void) {
    u32 saved_r4 = R4;
    init_battle_navi_sprite(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_syncSpriteFromOwner_80B8DA6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 get_sprite_color_shader(BattleObject *object);
/* generated wrapper: sprite_getColorShader calls its typed function get_sprite_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_getColorShader_battleObject_syncSpriteFromOwner_80B8DA6(BattleObject *object) {
    return get_sprite_color_shader(object);
}

u32 get_sprite_flip_bits(BattleObject *object);
/* generated wrapper: sprite_getFlip calls its typed function get_sprite_flip_bits directly (C values, no guest registers) */
static inline u32 call_sprite_getFlip(BattleObject *object) {
    return get_sprite_flip_bits(object);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 battle_time_stop_flag(void);
BattlePauseQuery query_battle_paused(void);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* battleObject_syncSpriteFromOwner_80B8DA6: 080B8DA6-080B8E30
 * Copies the owner's sprite position (plus this object's velocity and a height
 * offset) into this object, copies the owner's visible flag, and syncs the owner's
 * sprite appearance to this object's sprite. Then it updates this object's sprite
 * unless time is stopped or the battle is paused. If the extra-vars target is
 * empty, the object is hidden and marked destroyed instead. */
void sync_sprite_from_owner(BattleObject *obj) {
    BattleObject *owner = obj->RelatedObject1Ptr;

    /* Position: owner position + own velocity, with Y and Z lowered by a height
     * offset taken from the signed byte at +0xC, shifted into the high halfword. */
    u32 posX = owner->XCoord + obj->XVelocity;
    u32 posY = owner->YCoord;
    u32 posZ = owner->ZCoord + obj->ZVelocity;
    u32 heightOffset = (s8)obj->DirectionAngle << 16;
    posY -= heightOffset;
    posZ -= heightOffset;
    obj->XCoord = posX;
    obj->YCoord = posY;
    obj->ZCoord = posZ;

    /* The visible flag is copied from the owner; the other flags stay. */
    obj->Flags = (owner->Flags & OBJECT_FLAG_VISIBLE) | (obj->Flags & ~OBJECT_FLAG_VISIBLE);

    /* Copy the owner's sprite look (colour shader, palette, alpha, flip) to this object. */
    set_color_shader(call_sprite_getColorShader_battleObject_syncSpriteFromOwner_80B8DA6(obj->RelatedObject1Ptr),
                     (ObjectHeader *)obj);

    u32 palette = sprite_palette_of((ObjectHeader *)obj->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)obj, palette);

    MosaicScalingResult mosaic = get_mosaic_scaling_params((ObjectHeader *)obj->RelatedObject1Ptr);
    sprite_set_alpha(mosaic.scalingParam, mosaic.spriteFlags, (ObjectHeader *)obj);

    u32 flip = call_sprite_getFlip(obj->RelatedObject1Ptr);
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* No extra-vars target: hide this object and mark it as destroyed. */
    if (*obj->ExtraWords60 == 0) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* A nonzero Param3 lets the sprite animate through time stop. */
    if (obj->Param3 == 0 && battle_time_stop_flag() != 0) {
        return;
    }

    if (query_battle_paused().paused != 0) {
        return;
    }

    update_object_sprite_object_updateSprite(obj);
}

Next battleObject_syncSpriteFromOwner_80B8DA6(void) {
    u32 object = R5;
    sync_sprite_from_owner(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── spawn_t1_0x5_tempAttackObject_80B8E30 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    TEMP_ATTACK_OBJECT_INDEX = 5, /* type-1 battle object: temporary attack */
    TEMP_ATTACK_HEADER_FLAGS = OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP
};

/* Spawn a temporary attack object, link it to a related object, inherit its panel position and
 * alliance, and set the pause-update and update-during-timestop header flags. The new object (or
 * NULL) is written to *result_addr. The Z coordinate left by the spawn (with no free slot, the end
 * of the object pool) goes to *z_or_pool_end. */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end) {
    SpawnedBattleObject spawned = spawn_type1(TEMP_ATTACK_OBJECT_INDEX, x, y, z, params);
    BattleObject *obj = spawned.object;
    *z_or_pool_end = spawned.z_or_pool_end;

    /* Without a free slot: the incoming value and the spawn's slot mask are handed back */
    u32 second_value = incoming_value;
    u32 flags_or_slot_mask = spawned.neighbor_or_slot_mask;
    u32 nz_value = 0;

    if (obj != NULL) {
        obj->RelatedObject1Ptr = related_obj;
        obj->ExtraWord60 = (uintptr_t)result_addr;

        obj->PanelXY = related_obj->PanelXY;
        obj->AllianceAndDirectionFlip = related_obj->AllianceAndDirectionFlip;

        u8 flags = obj->Flags | TEMP_ATTACK_HEADER_FLAGS;
        obj->Flags = flags;

        second_value = TEMP_ATTACK_HEADER_FLAGS;
        flags_or_slot_mask = flags;
        nz_value = flags;
    }

    /* Publish the spawned object (or 0) to the caller's result slot */
    *result_addr = (uintptr_t)obj;

    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 res = {obj, second_value, flags_or_slot_mask, nz_value, 0};
    return res;
}

/* Spawn a linked temporary attack object, for callers that do not need the spawn's Z value. */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 incoming_value) {
    u32 z_or_pool_end;
    return spawn_linked_temp_attack(x, y, z, params, related_obj, result_addr, incoming_value, &z_or_pool_end);
}

/* spawn_t1_0x5_tempAttackObject_80B8E30
 * (r1=x, r2=y, r3=z, r4=params, r5=related_obj, r7=result_addr,
 *  r0=incoming value [restored into r1 on failure], r6=saved) */
Next spawn_t1_0x5_tempAttackObject_80B8E30(void) {
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 res =
        spawn_linked_temp_attack(R1, R2, R3, R4, G(BattleObject, R5), G(u32, R7), R0, &R3);
    R0 = (u32)(uintptr_t)res.object;
    R1 = res.active_flags_or_incoming_value;
    R2 = res.header_flags_or_slot_mask;
    cpu.c = res.c_flag;
    cpu.v = 0;
    RETURN_TO_CALLER();
}

/* ── battle_resetObjectPhaseCounter_80B8E58 ── */
/* Clear a battle object's state-action phase counter, marking the current
 * phase as not yet initialized. Does nothing if the object pointer is NULL. */
void reset_battle_object_phase(BattleObject *battle_object) {
    if (battle_object != NULL) {
        battle_object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_resetObjectPhaseCounter_80B8E58(r0 = battle object) -> r1: the value stored, or r1 as it was */
Next battle_resetObjectPhaseCounter_80B8E58(void) {
    BattleObject *battle_object = G(BattleObject, R0);
    reset_battle_object_phase(battle_object);
    R1 = set_or_kept(battle_object != NULL, PHASE_NOT_INITIALIZED, R1);
    RETURN_TO_CALLER();
}

/* ── getSpawnTablePos ── */

/* Look up the spawn position stored in entry `index` of the spawn table. */
SpawnPos get_spawn_table_pos(u32 index) {
    const Rec_byte_80B8BD4 *entry = &byte_80B8BD4[index];
    SpawnPos pos;

    pos.x = entry->unk_00;
    pos.y = entry->unk_01;
    return pos;
}

/* getSpawnTablePos(r0 = entry index) -> r0 = x, r1 = y */
Next getSpawnTablePos(void) {
    SpawnPos pos = get_spawn_table_pos(R0);
    R0 = pos.x;
    R1 = pos.y;
    RETURN_TO_CALLER();
}

/* ── battle_setObjectAnim ── */
/* Set the animation and invalidate the cached copy so the renderer
 * picks up the change. A null object leaves the animation value unchanged. */
u32 battle_set_object_anim(BattleObject *object, u32 anim) {
    if (object == NULL) {
        return anim;
    }

    object->CurAnim = anim;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    return BATTLE_OBJ_ANIM_NONE;
}

/* battle_setObjectAnim(r0 = object, r1 = anim) -> r1 */
Next battle_setObjectAnim(void) {
    R1 = battle_set_object_anim(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── battle_setEntityField11FF ── */

/* Clear the entity's animation copy. A null entity leaves the previous value unchanged. */
SetField11Result set_entity_field_11_ff(BattleObject *entity, u32 currentValue) {
    if (entity == NULL) {
        return (SetField11Result){currentValue, 0};
    }

    entity->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    return (SetField11Result){BATTLE_OBJ_ANIM_NONE, BATTLE_OBJ_ANIM_NONE};
}

Next battle_setEntityField11FF(void) {
    SetField11Result result = set_entity_field_11_ff(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}
