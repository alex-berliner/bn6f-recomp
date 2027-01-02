/*
 * battle/objects/boomerang_and_rocks.c
 * The Boomer blade, the CrakShot panel piece and the IronShl shell.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x32_80CA2A8 ── */
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
void init_projectile_from_table(BattleObject *obj);
void present_collision_and_handle_hit(BattleObject *obj);
void destroy_battle_object_battleObject_runGenericDestroy_80CA2CC(BattleObject *object);

/*
 * Battle-object update, object type 3 (t3_0x32), a projectile-like object.
 *
 * The object's CurState byte selects one of three per-state routines (the
 * byte offsets into the jump table at off_80CA2C0); afterwards the object's
 * sprite is refreshed.
 */
/* Dispatch on the object's current state, then refresh its sprite. */
static void update_type3_object(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_projectile_from_table(object);
        break;
    case CUR_STATE_UPDATE:
        present_collision_and_handle_hit(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_battle_object_battleObject_runGenericDestroy_80CA2CC(object);
        break;
    default:
        /* Past the end of the jump table: not a state of this object. */
        break;
    }

    /* The sprite ticker only hands these three values back, and this update has no use for them. */
    update_object_sprite_frame(object, 0, 0, 0);
}

/* t3_0x32_80CA2A8(r5 = object) -> r5 */
Next t3_0x32_80CA2A8(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    u32 return_addr = LR;
    update_type3_object(G(BattleObject, R5));
    R5 = object;
    LR = return_addr;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_runGenericDestroy_80CA2CC ── */
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Tear down the battle object with the generic destructor, which releases its
 * panel reserves, collision data and memory. */
void destroy_battle_object_battleObject_runGenericDestroy_80CA2CC(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* battleObject_runGenericDestroy_80CA2CC(r5 = object) -> r5
 * Runs the generic destructor on the object; the caller keeps the same object pointer. */
Next battleObject_runGenericDestroy_80CA2CC(void) {
    u32 object = R5;
    destroy_battle_object_battleObject_runGenericDestroy_80CA2CC(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initProjectileFromTable_80CA2D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_battleObject_initProjectileFromTable_80CA2D4(u32 flags2, u32 category, u32 index,
                                                                                 ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initProjectileFromTable_80CA2D4(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_battleObject_initProjectileFromTable_80CA2D4(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initProjectileFromTable_80CA2D4(u32 animationIndex,
                                                                                         ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_initProjectileFromTable_80CA2D4(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_initProjectileFromTable_80CA2D4(u32 palette,
                                                                                       ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_initProjectileFromTable_80CA2D4(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battleObject_initProjectileFromTable_80CA2D4(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initProjectileFromTable_80CA2D4(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battleObject_initProjectileFromTable_80CA2D4(
    BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline void call_object_setupCollisionData_battleObject_initProjectileFromTable_80CA2D4(
    CollisionData *r0, u32 table_self, u32 table_target, u32 hit_modifier, BattleObject *r5) {
    setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier);
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_battleObject_initProjectileFromTable_80CA2D4(
    u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);
u32 break_enemy_cracked_panel(BattleObject *object, u32 r2);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_initProjectileFromTable_80CA2D4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Projectile types are entries of three words in byte_80CA26C, indexed by
 * Param1: word 1 is the X velocity and word 2 the Y velocity. */
#define PROJECTILE_X_VELOCITY_WORD 1
#define PROJECTILE_Y_VELOCITY_WORD 2

#define PROJECTILE_TYPE_NO_SHADOW  4 /* uses its own sprite and casts no shadow */
#define PROJECTILE_KEEP_Y_VELOCITY 3 /* Param2 value that leaves Y velocity as is */
#define PROJECTILE_SOUND           0xB7

#define PROJECTILE_SPRITE_LOAD_MODE       0x80
#define PROJECTILE_SPRITE_CATEGORY        0x10
#define PROJECTILE_SPRITE_INDEX           7
#define PROJECTILE_SPRITE_INDEX_NO_SHADOW 0x57

#define PROJECTILE_ANIM_DEFAULT    0
#define PROJECTILE_ANIM_LOWER_ROWS 1
#define PROJECTILE_FIRST_ROW       1
#define PROJECTILE_MIRRORED_ROW    3

#define PROJECTILE_COLLISION_SELF_TYPE                                     4
#define PROJECTILE_COLLISION_TARGET_TYPE                                   5
#define PROJECTILE_COLLISION_MODE                                          1
#define PROJECTILE_COLLISION_MODE_PARAM4                                   3 /* used when Param4 is set */
#define PROJECTILE_COLLISION_REGION                                        1
#define PROJECTILE_HIT_EFFECT_battleObject_initProjectileFromTable_80CA2D4 4

/* Set up a newly spawned projectile: sprite, velocity from its type's table
 * entry, and collision. Frees the object if no collision data is available. */
void init_projectile_from_table(BattleObject *obj) {
    /* Sprite */
    u32 sprite_index = PROJECTILE_SPRITE_INDEX;
    if (obj->Param1 == PROJECTILE_TYPE_NO_SHADOW) {
        sprite_index = PROJECTILE_SPRITE_INDEX_NO_SHADOW;
    }
    call_sprite_load_battleObject_initProjectileFromTable_80CA2D4(
        PROJECTILE_SPRITE_LOAD_MODE, PROJECTILE_SPRITE_CATEGORY, sprite_index, ((ObjectHeader *)obj));

    if (obj->Param1 == PROJECTILE_TYPE_NO_SHADOW) {
        call_sprite_noShadow_battleObject_initProjectileFromTable_80CA2D4(((ObjectHeader *)obj));
    } else {
        call_sprite_hasShadow_battleObject_initProjectileFromTable_80CA2D4(((ObjectHeader *)obj));
    }

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* The shadowless type uses its other animation outside the first panel row */
    u32 animation = PROJECTILE_ANIM_DEFAULT;
    if (obj->Param1 == PROJECTILE_TYPE_NO_SHADOW && obj->PanelY != PROJECTILE_FIRST_ROW) {
        animation = PROJECTILE_ANIM_LOWER_ROWS;
    }
    obj->CurAnim = animation;
    obj->CurAnimCopy = animation;
    call_sprite_setAnimation_battleObject_initProjectileFromTable_80CA2D4(animation, ((ObjectHeader *)obj));
    call_sprite_loadAnimationData_battleObject_initProjectileFromTable_80CA2D4((ObjectHeader *)obj);

    /* Velocity, from this projectile type's table entry */
    const Rec_byte_80CA26C *entry = &byte_80CA26C[obj->Param1];
    const u32 *entry_words = (u32 *)entry;
    obj->XVelocity = entry_words[PROJECTILE_X_VELOCITY_WORD];
    if (obj->Param2 != PROJECTILE_KEEP_Y_VELOCITY) {
        u32 y_velocity = entry_words[PROJECTILE_Y_VELOCITY_WORD];
        if (obj->PanelY == PROJECTILE_MIRRORED_ROW) {
            y_velocity = 0u - y_velocity; /* mirrored from the third row */
        }
        obj->YVelocity = y_velocity;
    }
    /* the related-object field keeps the table entry of this projectile type */
    obj->RelatedObject1Ptr = (BattleObject *)entry;
    obj->Timer = 0;

    call_sprite_setPalette_battleObject_initProjectileFromTable_80CA2D4(0, ((ObjectHeader *)obj));
    u32 flip = call_object_getFlip_battleObject_initProjectileFromTable_80CA2D4(obj);
    call_sprite_setFlip_battleObject_initProjectileFromTable_80CA2D4(flip, (uintptr_t)obj);
    call_object_setCoordinatesFromPanels_battleObject_initProjectileFromTable_80CA2D4(obj);

    /* Collision */
    CollisionData *collision = call_object_createCollisionData_battleObject_initProjectileFromTable_80CA2D4(obj);
    if (collision == 0) {
        release_battle_object_memory(obj);
        return;
    }

    u32 collision_mode = PROJECTILE_COLLISION_MODE;
    if (obj->Param4 != 0) {
        collision_mode = PROJECTILE_COLLISION_MODE_PARAM4;
    }
    call_object_setupCollisionData_battleObject_initProjectileFromTable_80CA2D4(
        collision, PROJECTILE_COLLISION_SELF_TYPE, PROJECTILE_COLLISION_TARGET_TYPE, collision_mode, obj);
    collision->Region = PROJECTILE_COLLISION_REGION;
    call_object_setCollisionHitEffect_battleObject_initProjectileFromTable_80CA2D4(
        PROJECTILE_HIT_EFFECT_battleObject_initProjectileFromTable_80CA2D4, obj);
    present_collision_data(obj);

    /* The panel break also takes the collision data pointer. What it returns goes on to the
     * sound call; it is given the collision target type, still held from the collision setup. */
    u32 sound_param = break_enemy_cracked_panel(obj, PROJECTILE_COLLISION_TARGET_TYPE);
    call_PlaySoundEffect_battleObject_initProjectileFromTable_80CA2D4(PROJECTILE_SOUND, sound_param);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initProjectileFromTable_80CA2D4(r5 = battle object) */
Next battleObject_initProjectileFromTable_80CA2D4(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_projectile_from_table(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_presentCollisionAndHandleHit_80CA3A0 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 present_collision_data(BattleObject *battle_object);
HighlightRegionLeftovers highlight_collision_region(BattleObject *object);
u32 move_linear_charge_and_return(BattleObject *obj);

/* object_presentCollisionAndHandleHit_80CA3A0: 080CA3A0-080CA408 THUMB, bn6f asm31.s:41685
 *
 * Runs once per frame for a linear-charge attack's hit object. It removes the old collision
 * data, spawns the hit effect, runs the per-action handler, re-claims the region when needed,
 * and then either presents the collision or destroys the object (battle over, or panel no
 * longer valid).
 */

enum {
    ACTION_LINEAR_CHARGE = 0, /* the only entry of the action table */
    REARMED_REGION = 1        /* collision region set again once the object leaves the remembered panel */
};

/* collision flags (bits 23-31) that make the object drop its collision region */
#define REGION_DROP_COLLISION_FLAGS 0xFF800000u

/* Clear the object's collision region and mark it for destruction. */
static void destroy_hit_object_object_presentCollisionAndHandleHit_80CA3A0(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

void present_collision_and_handle_hit(BattleObject *obj) {
    CollisionData *collision;
    call_object_isValidPanel_result_object_isCurrentPanelValid panel;

    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    /* Battle over: just destroy the object. */
    if (check_battle_over().result != 0) {
        destroy_hit_object_object_presentCollisionAndHandleHit_80CA3A0(obj);
        return;
    }

    /* Hit: drop the old region and remember the panel. */
    collision = obj->CollisionDataPtr;
    if (collision->FlagsFromCollision & REGION_DROP_COLLISION_FLAGS) {
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->ExtraWord60 = obj->PanelXY;
    }

    /* Run the handler for the current action. */
    switch (obj->CurAction) {
    case ACTION_LINEAR_CHARGE:
        move_linear_charge_and_return(obj);
        break;
    default:
        break; /* past the end of the action table: does not occur */
    }

    /* Claim the region again if it is free and the object has left the remembered panel. */
    if (obj->CollisionDataPtr->Region == 0 && obj->PanelXY != obj->ExtraWord60) {
        set_collision_region_object_setCollisionRegion(obj, REARMED_REGION);
    }

    /* Present the collision if the current panel is still valid, otherwise destroy. */
    panel = check_current_panel(obj);
    if (panel.resultX == 0) {
        destroy_hit_object_object_presentCollisionAndHandleHit_80CA3A0(obj);
        return;
    }

    present_collision_data(obj);
    highlight_collision_region(obj);
}

/* object_presentCollisionAndHandleHit_80CA3A0 (r5 = object; r5 and r7 preserved) */
Next object_presentCollisionAndHandleHit_80CA3A0(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6, entry_r7 = R7, return_addr = LR;
    present_collision_and_handle_hit(G(BattleObject, R5));
    R5 = object;
    R7 = entry_r7; /* r7 is preserved: the original pops its saved value back */
    LR = return_addr, R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_moveLinearChargeAndReturn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_moveLinearChargeAndReturn(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 flip_direction(u32 a, u32 b);
/* generated wrapper: object_getFlipDirection calls its typed function flip_direction directly (C values, no guest registers) */
static inline u32 call_object_getFlipDirection_object_moveLinearChargeAndReturn(u32 a, u32 b) {
    return flip_direction(a, b);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_moveLinearChargeAndReturn(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_object_moveLinearChargeAndReturn(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 break_enemy_cracked_panel(BattleObject *object, u32 r2);

/* Phases of a linear charge-and-return move, stored in Param3. */
enum {
    CHARGE_PHASE_HORIZONTAL = 0, /* sliding along X in the object's front direction */
    CHARGE_PHASE_VERTICAL = 1,   /* sliding along Y until the turnaround point */
    CHARGE_PHASE_RETURN = 2,     /* sliding back along X in the flipped direction */
};

/* Y turnaround thresholds, in the same units as the object's Y coordinate. */
#define CHARGE_Y_LIMIT_NEGATIVE 0x40000  /* moving up: turn once Y is at or above this */
#define CHARGE_Y_LIMIT_POSITIVE 0x340000 /* moving down: turn once Y reaches this */

/* Horizontal phase: slide X by XVelocity times the front direction.
 * Turns (switches to the vertical phase) when X passes the limit from Param2.
 * Returns true when the object turned around. */
static bool move_horizontal_charge(BattleObject *obj) {
    u32 frontDirection = call_object_getFrontDirection_object_moveLinearChargeAndReturn(obj);
    u32 step = obj->XVelocity * frontDirection;
    u32 newX = obj->XCoord + step;
    obj->XCoord = newX;

    /* A zero Y velocity disables the turnaround check. */
    if (obj->YVelocity == 0) {
        return false;
    }

    /* Param2 selects the X limit for the direction of travel. */
    if ((s32)step < 0) {
        s32 leftLimit = byte_80CA4B4[obj->Param2];
        if ((s32)newX > leftLimit) {
            return false;
        }
    } else {
        s32 rightLimit = byte_80CA4C4[obj->Param2];
        if ((s32)newX < rightLimit) {
            return false;
        }
    }

    obj->Param3 = CHARGE_PHASE_VERTICAL;
    return true;
}

/* Vertical phase: slide Y by YVelocity. The original multiplies by the phase
 * value, which is 1 on this path, so the step is YVelocity itself.
 * Turns (switches to the return phase) at the Y threshold.
 * Returns true when the object turned around. */
static bool move_vertical_charge(BattleObject *obj) {
    u32 step = obj->YVelocity;
    u32 newY = obj->YCoord + step;
    obj->YCoord = newY;

    if ((s32)step < 0) {
        if ((s32)newY > CHARGE_Y_LIMIT_NEGATIVE) {
            return false;
        }
    } else {
        if ((s32)newY < CHARGE_Y_LIMIT_POSITIVE) {
            return false;
        }
    }

    obj->Param3 = CHARGE_PHASE_RETURN;
    return true;
}

/* Return phase: slide X back by XVelocity times the flip direction of the
 * opposite side. This phase never turns. */
static void move_return_charge(BattleObject *obj) {
    u32 oppositeSide = obj->Alliance ^ 1;
    u32 flipDirection = call_object_getFlipDirection_object_moveLinearChargeAndReturn(oppositeSide, obj->DirectionFlip);
    u32 step = obj->XVelocity * flipDirection;
    obj->XCoord = obj->XCoord + step;
}

/* Advances one frame of the charge-and-return move. Returns obj. */
u32 move_linear_charge_and_return(BattleObject *obj) {
    obj->Timer++;

    u8 phase = obj->Param3;
    if (phase == CHARGE_PHASE_RETURN) {
        move_return_charge(obj);
        call_object_setPanelsFromCoordinates_object_moveLinearChargeAndReturn(obj);
    } else {
        bool turned;
        if (phase == CHARGE_PHASE_VERTICAL) {
            turned = move_vertical_charge(obj);
        } else {
            turned = move_horizontal_charge(obj);
        }

        if (turned) {
            call_object_setCoordinatesFromPanels_object_moveLinearChargeAndReturn(obj);
        } else {
            call_object_setPanelsFromCoordinates_object_moveLinearChargeAndReturn(obj);
        }
    }

    update_collision_panels_object_updateCollisionPanels(obj);

    /* A nonzero collision direction means a cracked panel was hit this frame. */
    u8 collisionDirection = obj->CollisionDataPtr->Direction;
    if (collisionDirection != 0) {
        /* The last argument is only handed back by the callee and is not used here. */
        break_enemy_cracked_panel(obj, 0);
    }

    return (uintptr_t)obj;
}

Next object_moveLinearChargeAndReturn(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 return_addr = LR;
    R5 = move_linear_charge_and_return(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAnimEffectFromSource_80CA4D8 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object id of the effect this routine spawns. */
enum { ANIM_EFFECT_OBJECT_ID = 0x32 };

/* Spawn a type-3 effect object. If it succeeds, copy the panel position, element,
 * damage-counter disabler and alliance/direction flags into it. */
SpawnCopyOutputs spawn_and_copy_state(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                      u32 counter_disabler, BattleObject *source_obj) {
    SpawnedBattleObject spawned = spawn_type3(ANIM_EFFECT_OBJECT_ID, panel_y, element, spawn_z, spawn_params);

    SpawnCopyOutputs out = {panel_x, panel_y, element};
    if (spawned.object == 0) {
        return out; /* spawn failed: nothing is written */
    }

    BattleObject *effect = spawned.object;
    effect->PanelX = panel_x;
    effect->PanelY = panel_y;
    effect->Element = element;
    effect->DamageAndStaminaDamageCounterDisabler = counter_disabler;

    /* The effect takes the source object's alliance and facing. */
    out.element_or_flip = source_obj->AllianceAndDirectionFlip;
    effect->AllianceAndDirectionFlip = out.element_or_flip;
    return out;
}

/* battle_spawnAnimEffectFromSource_80CA4D8: thin adapter. Inputs and outputs follow the original register contract. */
Next battle_spawnAnimEffectFromSource_80CA4D8(void) {
    u32 source_object = R5;
    SpawnCopyOutputs res = spawn_and_copy_state(R0, R1, R2, R3, R4, R6, G(BattleObject, source_object));
    R1 = res.panel_x;
    R3 = res.element_or_flip;
    R5 = source_object;
    RETURN_TO_CALLER();
}

/* ── battle_playSideVariantAnim ── */
SpawnCopyOutputs spawn_and_copy_state(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                      u32 counter_disabler, BattleObject *source_obj);

/* The effect goes on column (Alliance XOR DirectionFlip) * SIDE_COLUMN_SPACING
 * + SIDE_COLUMN_BASE of row EFFECT_PANEL_ROW, with a fixed first spawn parameter. */
enum {
    SIDE_COLUMN_SPACING = 5,
    SIDE_COLUMN_BASE = 1,
    EFFECT_PANEL_ROW = 3,
    EFFECT_SPAWN_PARAM = (0x10u << 16),
};

/* Spawn the animation effect of a battle object in the side-dependent column and return
 * what the spawner hands back. */
SpawnCopyOutputs spawn_side_variant_effect(BattleObject *battle_object, BattleObject *source_obj, u32 element,
                                           u32 spawn_params, u32 damage) {
    u32 alliance = battle_object->Alliance;
    u32 direction_flip = battle_object->DirectionFlip;
    u32 panel_column = (alliance ^ direction_flip) * SIDE_COLUMN_SPACING + SIDE_COLUMN_BASE;
    return spawn_and_copy_state(panel_column, EFFECT_PANEL_ROW, element, EFFECT_SPAWN_PARAM, spawn_params, damage,
                                source_obj);
}

/* Play the side-variant animation for a battle object, which is also the effect's source.
 * The effect_arg values are the element, the spawn parameter word and the damage word. */
void play_side_variant_anim(BattleObject *battle_object, BattleObject *battle_object_addr, u32 effect_arg_a,
                            u32 effect_arg_b, u32 effect_arg_c) {
    spawn_side_variant_effect(battle_object, battle_object_addr, effect_arg_a, effect_arg_b, effect_arg_c);
}

/* battle_playSideVariantAnim: the object is at the address in the fifth argument register. */
Next battle_playSideVariantAnim(void) {
    SpawnCopyOutputs res = spawn_side_variant_effect(G(BattleObject, R5), G(BattleObject, R5), R2, R4, R6);
    R1 = res.panel_x;
    R3 = res.element_or_flip;
    RETURN_TO_CALLER();
}

/* ── object_breakEnemyCrackedPanel ── */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);

/* Bits of the panel parameter flags. */
#define PANEL_PARAM_CRACKED  0x10 /* tested bit; meaning taken from the function's name */
#define PANEL_PARAM_ALLIANCE 0x20 /* which side owns the panel */

#define PANEL_TYPE_AFTER_BREAK 6 /* panel type given to the broken panel */

/* If the object's panel has the cracked bit and belongs to the opposing side, change
 * its type. Nothing happens when the first related object's list index is 0.
 * `own_side_result` receives the panel's side bit only when the panel is the object's
 * own; on every other path it is not written. */
void break_opposing_cracked_panel(BattleObject *object, u32 *own_side_result) {
    BattleObject *related = object->RelatedObject1Ptr;
    if (related->ListIndex == 0) {
        return;
    }

    PanelLookup_object_getPanelParameters panel = find_panel_parameters(object->PanelX, object->PanelY);
    if (!(panel.flags & PANEL_PARAM_CRACKED)) {
        return;
    }

    u32 own_side = object->Alliance * PANEL_PARAM_ALLIANCE;
    u32 panel_side = panel.flags & PANEL_PARAM_ALLIANCE;
    if (panel_side == own_side) {
        *own_side_result = panel_side;
        return;
    }

    set_panel_type_object_setPanelType(object->PanelX, object->PanelY, PANEL_TYPE_AFTER_BREAK);
}

/* The same panel break for the other objects' code. Returns the panel's side bit when
 * the panel is the object's own, else the value passed in. */
u32 break_enemy_cracked_panel(BattleObject *object, u32 value) {
    break_opposing_cracked_panel(object, &value);
    return value;
}

/* object_breakEnemyCrackedPanel(r5 = battle object, r7) -> r2 */
Next object_breakEnemyCrackedPanel(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    break_opposing_cracked_panel(G(BattleObject, R5), &R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── t3_0x33_80CA544 ── */
void init_panel_break_bounce(BattleObject *object);
u32 update_panel_break_bounce(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of battle object type 3, index 0x33: run the handler of its state, then update its sprite. */
static void update_panel_break_object(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_break_bounce(object);
        break;
    case CUR_STATE_UPDATE:
        update_panel_break_bounce(object);
        present_collision_data(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x33_80CA544(r5 = battle object) */
Next t3_0x33_80CA544(void) {
    u32 object = R5;
    update_panel_break_object(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelBreakBounce_80CA568 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 get_panel_parameters(u32 panelX, u32 panelY);
CrackPanelResult try_crack_panel(u32 panel_x, u32 panel_y);
UnscalableResult release_battle_object_memory(BattleObject *obj);
PanelBreakResult break_panel_object_breakPanel(u32 panel_x, u32 panel_y);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ObjectFlip read_object_flip(BattleObject *obj);
FrontDirection front_direction_of(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
u32 update_panel_break_bounce(BattleObject *obj);

enum {
    BOUNCER_PANEL_SOLID = 0x10, /* panel parameter bits */
    BOUNCER_PANEL_UNBREAKABLE = 0x0F880080,
    BOUNCER_START_EFFECT = 0x30, /* effect parameter */
    BOUNCER_SPRITE_LOAD_FLAGS = 0x80,
    BOUNCER_SPRITE_CATEGORY = 0xC,
    BOUNCER_SPRITE_INDEX = 0x33,
    BOUNCER_START_SOUND = 0xDA,
    BOUNCER_SPEED = 8 << 16, /* per frame along X and up, 16.16 */
    BOUNCER_BOUNCES = 2,
    BOUNCER_SELF_TYPE = 4, /* collision types of itself and its targets */
    BOUNCER_TARGET_TYPE = 5,
    BOUNCER_HIT_MODIFIER = 1,
    BOUNCER_HIT_EFFECT = 5,
};

/* Sets up the object that breaks its panel and bounces on ahead. On a panel that it cannot break it only
 * cracks the panel (if that is allowed) and frees itself. */
void init_panel_break_bounce(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    set_coordinates_from_panels(object);
    spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord, BOUNCER_START_EFFECT);

    u32 panel = get_panel_parameters(object->PanelX, object->PanelY);
    if ((panel & BOUNCER_PANEL_SOLID) == 0 || (panel & BOUNCER_PANEL_UNBREAKABLE) != 0) {
        try_crack_panel(object->PanelX, object->PanelY);
        release_battle_object_memory(object);
        return;
    }
    break_panel_object_breakPanel(object->PanelX, object->PanelY);
    play_sound_effect(BOUNCER_START_SOUND, 0);

    load_object_sprite_sprite_load(BOUNCER_SPRITE_LOAD_FLAGS, BOUNCER_SPRITE_CATEGORY, BOUNCER_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    set_sprite_palette(0, header);
    object->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    object->XVelocity = front_direction_of(object).facing_multiplier * BOUNCER_SPEED;
    object->Timer = BOUNCER_BOUNCES;
    object->ZVelocity = BOUNCER_SPEED;

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }
    u32 frozen_self_flags = BOUNCER_TARGET_TYPE;
    setup_collision_data_reporting_frozen_flags(collision, object, object, BOUNCER_SELF_TYPE, BOUNCER_TARGET_TYPE,
                                                BOUNCER_HIT_MODIFIER, &frozen_self_flags);
    set_collision_hit_effect(object, BOUNCER_HIT_EFFECT);
    present_collision_data(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_panel_break_bounce(object);
    present_collision_data(object); /* the first update */
}

/* battleObject_initPanelBreakBounce_80CA568(r5 = battle object) */
Next battleObject_initPanelBreakBounce_80CA568(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    init_panel_break_bounce(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_updatePanelBreakBounce_80CA61A ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
u32 is_value_in_range(s32 value, s32 bound_a, s32 bound_b);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    HOP_APEX_HEIGHT = 0x14 /* whole pixels of Z at which the hop stops and the object moves along X */
};

/* Refresh the object's panel from its position and sync it into the collision record.
 * Returns true if that panel is still on the field; *present_input receives the second
 * value of the panel check, which is handed on to the collision presentation. */
static bool revalidate_panel(BattleObject *obj, u32 *present_input) {
    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
    call_object_isValidPanel_result_object_isCurrentPanelValid valid = check_current_panel(obj);
    *present_input = valid.resultY;
    return valid.resultX != 0;
}

/* Per-tick update of a bouncing panel-break attack object: hop up to the apex, then slide
 * along X, counting a bounce each time the panel position is crossed. It is destroyed on a
 * collision, when the bounces run out or when it leaves the field.
 * Returns the value the collision presentation takes next. */
u32 update_panel_break_bounce(BattleObject *obj) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    u32 present_input = 0;
    bool destroy = false;

    if (obj->CollisionDataPtr->FlagsFromCollision != 0) {
        /* hit something */
        destroy = true;
    } else {
        u32 height = obj->ZCoord;

        if ((height >> 16) < HOP_APEX_HEIGHT) {
            /* still rising */
            obj->ZCoord = obj->ZVelocity + height;
            present_input = height;
        } else {
            u32 panel_x_coord = panel_to_screen_coords(obj->PanelX, obj->PanelY).x;
            u32 old_x = obj->XCoord;
            u32 new_x = obj->XVelocity + old_x;
            obj->XCoord = new_x;

            if (is_value_in_range(panel_x_coord, new_x, old_x) != 0) {
                /* crossed the panel position: use up one bounce */
                s32 bounces_left = obj->Param1 - 1;
                obj->Param1 = bounces_left;
                destroy = bounces_left <= 0;
            }

            if (!destroy) {
                destroy = !revalidate_panel(obj, &present_input);
            }
        }
    }

    if (destroy) {
        /* hide the object, drop its collision region and switch to the destroy state */
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        clear_collision_region_object_clearCollisionRegion(obj);
        present_input = 0;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return present_input;
}

/* Adapter: the object is in r5; r8 is left as the collision presentation leaves it.
 * The collision handler reads r4, so the entry value is put back before presenting. */
Next battleObject_updatePanelBreakBounce_80CA61A(void) {
    BattleObject *object = G(BattleObject, R5);
    u32 saved_r4 = R4, saved_r6 = R6, return_addr = LR;
    update_panel_break_bounce(object);
    present_collision_data(object);
    R4 = saved_r4;
    R6 = saved_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAndInitObject0x33_80CA686 ── */
/* Object type this part spawns; the game's ID has no name yet. */
static const u32 SPAWN_TYPE_BATTLE_OBJECT = 0x33;

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType3 calls its typed function spawn_type3 directly (C values, no guest registers) */
static inline BattleObject *call_object_spawnType3_battle_spawnAndInitObject0x33_80CA686(u32 index, u32 x, u32 y, u32 z,
                                                                                         u32 params) {
    return G(BattleObject, spawn_type3(index, x, y, z, params).object);
}

u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline void call_BasicBattleObjectInitialize_battle_spawnAndInitObject0x33_80CA686(
    BattleObject *object, u32 panelX, u32 panelY, u32 element, BattleObject *relatedObject, u32 damageCounterDisabler) {
    basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

/* battle_spawnAndInitObject0x33_80CA686: 080CA686-080CA69C THUMB, bn6f asm31.s:42081.
 * Spawns an object of type SPAWN_TYPE_BATTLE_OBJECT using the caller's arguments 1-4.
 * If the spawn returned an object, initializes it with the caller's first argument and
 * the caller's kept value, and the second spawn result. Returns the spawned object, the
 * caller's kept value, and the second and third spawn results.
 *
 * Caveat: the BasicBattleObjectInitialize wrapper returns nothing, so the adapter
 * writes the object, kept value and spawn results after that call. This matches the
 * original only if the init call leaves those four values as it received them.
 * Verify on the init path in testing. */

SpawnInitResult_battle_spawnAndInitObject0x33_80CA686 spawn_and_init_object_0x33(u32 init_arg0, u32 spawn_arg1,
                                                                                 u32 spawn_arg2, u32 spawn_arg3,
                                                                                 u32 spawn_arg4,
                                                                                 BattleObject *caller_value,
                                                                                 u32 damage) {
    BattleObject *spawned = call_object_spawnType3_battle_spawnAndInitObject0x33_80CA686(
        SPAWN_TYPE_BATTLE_OBJECT, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4);
    SpawnInitResult_battle_spawnAndInitObject0x33_80CA686 result = {(uintptr_t)spawned, (uintptr_t)caller_value};

    /* Initialize only when the spawn produced an object. */
    if (spawned != 0) {
        call_BasicBattleObjectInitialize_battle_spawnAndInitObject0x33_80CA686(spawned, init_arg0, spawn_arg1,
                                                                               spawn_arg2, caller_value, damage);
    }

    return result;
}

Next battle_spawnAndInitObject0x33_80CA686(void) {
    SpawnInitResult_battle_spawnAndInitObject0x33_80CA686 out =
        spawn_and_init_object_0x33(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R0 = out.object;
    R5 = out.caller_value;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject0x33SetFlag0x10_80CA69C ── */
/*
 * battle_spawnObject0x33SetFlag0x10_80CA69C: Proposed name: battleObject_spawnAndFlagObject_80CA69C. Spawns a type 0x33 battle object and
 * sets flag bit 0x10 in its header byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080CA69C-080CA6B8
 * THUMB, bn6f asm31.s:43468). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80CA69C_typed) */
static Next L_battle_spawnObject0x33SetFlag0x10_80CA69C(void) {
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
    /* 080CA69C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080CA69E: bl battle_spawnAndInitObject0x33_80CA686 */
    {
        LR = (u32)0x80CA6A2 | 1u;
        CALL_LEAF(battle_spawnAndInitObject0x33_80CA686, 0x80CA6A2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80CA6A2);
    }
    /* 080CA6A2: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080CA6AE;
    }
    /* 080CA6A4: beq locret_80CA6AE */
    /* 080CA6A6: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080CA6A8: mov r2, #0x10 */
    r2 = 0x10;
    /* 080CA6AA: orr r1, r2 */
    r1 = r1 | r2;
    /* 080CA6AC: strb r1, [r0] */
    ST8(r0, r1);
L_080CA6AE:;
    /* 080CA6AE: pop {pc} */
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
static void sub_80CA69C_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_spawnObject0x33SetFlag0x10_80CA69C);
    LR = return_address;
}

/*
 * battle_spawnObject0x33SetFlag0x10_80CA69C(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6) -> nothing. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnObject0x33SetFlag0x10_80CA69C(void) {
    sub_80CA69C_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── t3_0x34_80CA6B8 ── */
/* the handlers of off_80CA6CC (typed functions, called directly) */
void init_travelling_object(BattleObject *self);
void update_panel_object_battle_panelObjectUpdate(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Per-frame update of battle object type 3 #0x34: run the handler for its
 * current state (init, panel object update, or generic destroy).
 * CurState is a byte offset into the handler table (0, 4, 8). */
static void run_object_state(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_travelling_object(object);
        break;
    case CUR_STATE_UPDATE:
        update_panel_object_battle_panelObjectUpdate(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf743b510) */
        break;
    }
}

/* t3_0x34_80CA6B8(r5 = battle object); registers and flags are left as the handler leaves them */
Next t3_0x34_80CA6B8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    run_object_state(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_initTravellingAttack_80CA6D8 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
SpriteCollisionInit init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(u32 packed_anim,
                                                                                          u32 packed_collision,
                                                                                          BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
FrontDirection front_direction_of(BattleObject *obj);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_panel_object_battle_panelObjectUpdate(BattleObject *object);

enum {
    PANEL_PARAM_SOLID = 0x10, /* panel flag required for the object to appear */
    VANISH_EFFECT_PARAMS_battleObject_initTravellingAttack_80CA6D8 =
        0x14,                              /* effect shown when the object cannot appear */
    VANISH_EFFECT_RISE = 0x10 << 16,       /* height of that effect above the object */
    ATTACK_SPRITE_SETUP = 0x103041B,       /* packed sprite/animation of the attack */
    COLLISION_SETUP_NORMAL = 0x6050300,    /* packed collision data setup */
    COLLISION_SETUP_ALTERNATE = 0x6050100, /* for variants and objects starting at either end */
    FIRST_COLUMN = 1,
    LAST_COLUMN_battleObject_initTravellingAttack_80CA6D8 = 6,
    VARIANT_SPEED_INDEX = 2,
    ATTACK_HIT_EFFECT_battleObject_initTravellingAttack_80CA6D8 = 0xA,
    VARIANT_TRAVEL_PANELS = 4,
    FIRST_TO_LAST_COLUMN = 5,
    PANEL_WIDTH_battleObject_initTravellingAttack_80CA6D8 = 0x280000, /* 0x28 pixels, 16.16 fixed point */
    LAUNCH_SOUND_ID = 0x187
};

/* Puff of effect above the object's position, then delete the object. */
static void vanish_with_effect(BattleObject *self) {
    u32 x = self->XCoord;
    u32 y = self->YCoord;
    u32 z = self->ZCoord;

    spawn_effect_object_0(x, y, z + VANISH_EFFECT_RISE, VANISH_EFFECT_PARAMS_battleObject_initTravellingAttack_80CA6D8);
    release_battle_object_memory(self);
}

/* Init state of a horizontally travelling battle object: set up its sprite, collision,
 * velocity and lifetime, or vanish if its panel can't hold it. */
void init_travelling_object(BattleObject *self) {
    set_coordinates_from_panels(self);

    if (check_current_panel(self).resultX == 0) {
        vanish_with_effect(self);
        return;
    }

    u32 panel_x = self->PanelX;
    u32 panel_y = self->PanelY;
    if ((find_panel_parameters(panel_x, panel_y).flags & PANEL_PARAM_SOLID) == 0) {
        vanish_with_effect(self);
        return;
    }

    /* Variant objects, and those starting in the first or last column, use different collision data. */
    u32 collision_setup = COLLISION_SETUP_NORMAL;
    if (self->Param3 != 0) {
        collision_setup = COLLISION_SETUP_ALTERNATE;
    } else {
        u32 column = self->PanelX;
        if (column == FIRST_COLUMN || column >= LAST_COLUMN_battleObject_initTravellingAttack_80CA6D8) {
            collision_setup = COLLISION_SETUP_ALTERNATE;
        }
    }

    if (init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(ATTACK_SPRITE_SETUP, collision_setup,
                                                                              self)
            .created == 0) {
        vanish_with_effect(self);
        return;
    }

    /* Make the object visible, facing and coloured correctly. */
    self->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_flip_sprite_setFlip(read_object_flip(self).flipped, (uintptr_t)self);
    set_sprite_palette(self->Param1, (ObjectHeader *)self);

    /* Horizontal speed comes from a table, signed by the facing direction. */
    u32 front = front_direction_of(self).facing_multiplier;
    u32 speed_index = VARIANT_SPEED_INDEX;
    if (self->Param3 != 1) {
        speed_index = self->Param1;
    }
    u32 speed = byte_80CA7A0[speed_index];
    self->XVelocity = front * speed;

    set_collision_hit_effect(self, ATTACK_HIT_EFFECT_battleObject_initTravellingAttack_80CA6D8);

    /* Number of panels to travel: fixed for variants, else the distance to the far column. */
    u32 panels = VARIANT_TRAVEL_PANELS;
    if (self->Param3 == 0) {
        u32 far_column = (self->Alliance ^ 1) * FIRST_TO_LAST_COLUMN + FIRST_COLUMN;
        panels = far_column - self->PanelX;
        if ((s32)panels < 0) {
            panels = -panels;
        }
    }

    /* Lifetime = distance / speed, plus one frame. */
    BiosDivision travel = bios_divide(PANEL_WIDTH_battleObject_initTravellingAttack_80CA6D8 * panels, speed);
    self->Timer = travel.quotient + 1;

    present_collision_data(self);
    play_sound_effect(LAUNCH_SOUND_ID, panels);

    self->CurState = CUR_STATE_UPDATE;
    update_panel_object_battle_panelObjectUpdate(self);
}

Next battleObject_initTravellingAttack_80CA6D8(void) {
    u32 saved_r4 = R4, object = R5, saved_r7 = R7, return_address = LR;
    init_travelling_object(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    R7 = saved_r7;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_panelObjectUpdate ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
highlight_result highlight_panel(u32 panel, u32 arg1);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void step_cross_field_movement(BattleObject *obj);
BounceStepResult bounce_step(BattleObject *obj, BattleObject *obj_addr, u32 prior_collision_data);
u32 apply_velocity_and_cull_off_field(BattleObject *object);

enum {
    PANEL_OBJECT_CAN_STAY = 0x10,
    ACTION_CROSS_FIELD = 0,
    ACTION_BOUNCE = 4,
    ACTION_APPLY_VELOCITY = 8,
    ACTIVE_COLLISION_REGION_battle_panelObjectUpdate = 1,
    DISAPPEAR_EFFECT_HEIGHT = 0x10 << 16,
    DISAPPEAR_EFFECT_PARAMS = 0x14
};

/* CurAction is a byte offset into the movement handler table. */
static void run_panel_object_action(BattleObject *object) {
    u32 actionOffset = object->CurAction;
    u32 handler = off_80CA828[actionOffset / sizeof(*off_80CA828)];

    switch (actionOffset) {
    case ACTION_CROSS_FIELD:
        step_cross_field_movement(object);
        break;
    case ACTION_BOUNCE:
        bounce_step(object, object, handler);
        break;
    case ACTION_APPLY_VELOCITY:
        apply_velocity_and_cull_off_field(object);
        break;
    default:
        /* Outside the movement table. */
        break;
    }
}

/* Update a moving panel object and refresh its collision and sprite. */
void update_panel_object_battle_panelObjectUpdate(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    /* Remember the panel where the object was hit and drop its collision region. */
    CollisionData *collisionData = object->CollisionDataPtr;
    if (collisionData->FlagsFromCollision != 0) {
        object->ExtraWord60 = object->PanelXY;
        clear_collision_region_object_clearCollisionRegion(object);
    }

    run_panel_object_action(object);

    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 panelFlags = find_panel_parameters(panelX, panelY).flags;

    if ((panelFlags & PANEL_OBJECT_CAN_STAY) == 0) {
        /* Spawn an effect above the object as it leaves the usable field. */
        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z = object->ZCoord;
        spawn_effect_object_0(x, y, z + DISAPPEAR_EFFECT_HEIGHT, DISAPPEAR_EFFECT_PARAMS);
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Restore collision once the object leaves the panel where it was hit. */
    collisionData = object->CollisionDataPtr;
    bool regionActive = collisionData->Region != 0;
    if (!regionActive && object->PanelXY != object->ExtraWord60) {
        set_collision_region_object_setCollisionRegion(object, ACTIVE_COLLISION_REGION_battle_panelObjectUpdate);
        regionActive = true;
    }

    /* Highlight the panel while the object can hit things. */
    if (regionActive) {
        panelX = object->PanelX;
        panelY = object->PanelY;
        highlight_panel(panelX, panelY);
    }

    /* The word the sprite update leaves becomes the new collision accumulator. */
    update_object_sprite_object_updateSprite(object);
    present_collision_data(object);
}

Next battle_panelObjectUpdate(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7, savedLR = LR;
    update_panel_object_battle_panelObjectUpdate(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R7 = savedR7;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── battle_stepCrossFieldMovement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_stepCrossFieldMovement(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
/* generated wrapper: object_updateCollisionData calls its typed function update_collision_data directly (C values, no guest registers) */
static inline void call_object_updateCollisionData(u32 self_table_arg, u32 target_table_arg, u32 hit_modifier_base,
                                                   BattleObject *obj) {
    update_collision_data(obj, hit_modifier_base, self_table_arg, target_table_arg);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_stepCrossFieldMovement(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

enum {
    /* Columns from the first column of the field to the last one */
    FIELD_COLUMN_SPAN_battle_stepCrossFieldMovement = 5,
    /* Collision data arguments applied once the far column is reached */
    FAR_COLUMN_SELF_COLLISION_TYPE = 6,
    FAR_COLUMN_TARGET_COLLISION_TYPE = 5,
    FAR_COLUMN_HIT_MODIFIER = 1,
    /* Action and timer values used when the crossing movement finishes */
    ACTION_AFTER_CROSSING = 4,
    AFTER_CROSSING_TIMER_SHORT = 8,
    AFTER_CROSSING_TIMER_LONG = 0x10
};

/* ExtraVars layout as this function uses it */
typedef struct {
    u8 pad_00[4];
    u32 ReachedFarColumn; /* set once the object has reached the far column of the field */
} CrossMoverVars;

/* Advance an object one frame across the field. On reaching the far column (6 for
 * alliance 0, 1 for alliance 1) its collision data is changed once. When the timer
 * runs out, it snaps to its panel and moves on to the next action. */
void step_cross_field_movement(BattleObject *obj) {
    CrossMoverVars *vars = (CrossMoverVars *)obj->ExtraVars;

    obj->XCoord += obj->XVelocity;
    call_object_setPanelsFromCoordinates_battle_stepCrossFieldMovement(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    if (vars->ReachedFarColumn == 0) {
        u32 farColumn = (obj->Alliance ^ 1) * FIELD_COLUMN_SPAN_battle_stepCrossFieldMovement + 1;

        if (farColumn == obj->PanelX) {
            vars->ReachedFarColumn = 1;
            call_object_updateCollisionData(FAR_COLUMN_SELF_COLLISION_TYPE, FAR_COLUMN_TARGET_COLLISION_TYPE,
                                            FAR_COLUMN_HIT_MODIFIER, obj);
        }
    }

    if (--obj->Timer == 0) {
        u32 nextTimer = AFTER_CROSSING_TIMER_SHORT;

        call_object_setCoordinatesFromPanels_battle_stepCrossFieldMovement(obj);
        if (obj->Param3 != 0) {
            nextTimer = AFTER_CROSSING_TIMER_LONG;
        }
        obj->Timer = nextTimer;
        obj->CurAction = ACTION_AFTER_CROSSING;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_stepCrossFieldMovement(r5 = battle object) */
Next battle_stepCrossFieldMovement(void) {
    step_cross_field_movement(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_bounceStep ── */
/* Generated wrappers of the game functions it calls (tools/abi/gen.py). */

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_object_bounceStep(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_object_bounceStep(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_object_bounceStep(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);

enum {
    /* Arguments of the collision update: hit modifier base, self table and target table. */
    COLLISION_HIT_MODIFIER_BASE = 3,
    COLLISION_SELF_TABLE_ARG = 6,
    COLLISION_TARGET_TABLE_ARG = 5,

    /* Upward speed given to a battle object that hops instead of turning around. */
    BOUNCE_HOP_Z_VELOCITY = 0x40000,

    /* Value returned while the bounce goes on. The script result ID is not named yet. */
    BOUNCE_CONTINUE_RESULT = 8
};

/* Count down the current bounce of a battle object. When the timer expires, either start the
 * next bounce, or, after the last one, rebound (reverse direction or hop upward), refresh the
 * collision data and finish the step. prior_collision_data is the collision data value the
 * caller had, returned unchanged when the timer is still running. */
BounceStepResult bounce_step(BattleObject *obj, BattleObject *obj_addr, u32 prior_collision_data) {
    BounceStepResult result;
    u32 timer, timer_left;
    u32 bounces, bounces_left;
    u32 collision_data;

    timer = obj->Timer;
    timer_left = timer - 1;
    obj->Timer = timer_left;
    if (timer_left != 0) {
        result.value = timer_left;
        result.collision_data = prior_collision_data;
        result.cmp_lhs = timer;
        result.cmp_rhs = 1;
        return result;
    }

    collision_data = call_object_setCollisionRegion_object_bounceStep(1, obj_addr);

    bounces = obj->Param2;
    bounces_left = bounces - 1;
    obj->Param2 = bounces_left;
    if (bounces_left != 0) {
        /* more bounces to go: restart the timer */
        obj->Timer = BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP;
        result.value = BOUNCE_CONTINUE_RESULT;
        result.collision_data = collision_data;
        result.cmp_lhs = bounces;
        result.cmp_rhs = 1;
        return result;
    }

    if (obj->Param3 != 0) {
        /* turn around: reverse horizontal velocity and mirror the sprite */
        obj->XVelocity = 0u - obj->XVelocity;
        obj->DirectionFlip = obj->DirectionFlip ^ 1;
        call_sprite_setFlip_object_bounceStep(call_object_getFlip_object_bounceStep(obj_addr), (uintptr_t)obj_addr);
    } else {
        /* hop upward */
        obj->ZVelocity = BOUNCE_HOP_Z_VELOCITY;
    }

    update_collision_data(obj_addr, COLLISION_HIT_MODIFIER_BASE, COLLISION_SELF_TABLE_ARG, COLLISION_TARGET_TABLE_ARG);

    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;

    /* the step is over; callers use neither the value nor the compare operands */
    result.value = 0;
    result.collision_data = collision_data;
    result.cmp_lhs = 0;
    result.cmp_rhs = 1;
    return result;
}

Next object_bounceStep(void) {
    BounceStepResult result = bounce_step(G(BattleObject, R5), G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_applyVelocityAndCullOffField ── */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Move a battle object by its X/Z velocity, refresh its panel position and collision, and set it to be
 * destroyed once it is no longer on a valid panel.
 * Returns the value handed back by the panel position update, which the caller receives. */
u32 apply_velocity_and_cull_off_field(BattleObject *object) {
    u32 x = object->XCoord + object->XVelocity;
    object->XCoord = x;

    u32 z = object->ZCoord + object->ZVelocity;
    object->ZCoord = z;

    u32 panel_update_value = set_panels_from_object(object);
    update_collision_panels_object_updateCollisionPanels(object);

    if (check_current_panel(object).resultX == 0) {
        /* Off the field: drop its collision and switch to the destroy state.
         * The word store also resets the action, phase and phase-initialized bytes. */
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return panel_update_value;
}

/* The caller's saved registers and return address are kept across the calls. */
Next battle_applyVelocityAndCullOffField(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    apply_velocity_and_cull_off_field(G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3AndInit_80CA90E ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);

enum {
    COLUMN_HIT_OBJECT_ID = 0x34, /* type-3 battle object spawned here */
};

/* Spawn the type-3 column hit object and give it its basic setup on panel
 * (panel_x, panel_y) with the parent object. Does nothing more if no object slot
 * is free. Hands the position and parent back to the caller. */
SpawnEffect34Result spawn_type3_object_34(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                          BattleObject *parent, u32 damage_counter_disabler) {
    SpawnedBattleObject spawned = spawn_type3(COLUMN_HIT_OBJECT_ID, panel_y, element, spawn_z, spawn_params);
    SpawnEffect34Result result = {panel_x, element, (uintptr_t)parent};

    if (spawned.object != 0) {
        BattleObject *object = spawned.object;
        result.x = basic_battle_object_initialize(object, panel_x, panel_y, element, parent, damage_counter_disabler);
    }

    return result;
}

/* battleObject_spawnType3AndInit_80CA90E(panel x, panel y, element, spawn z, spawn params,
 * parent object, damage counter disabler) */
Next battleObject_spawnType3AndInit_80CA90E(void) {
    SpawnEffect34Result result = spawn_type3_object_34(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = result.x;
    R3 = result.z;
    R5 = result.parent;
    RETURN_TO_CALLER();
}
