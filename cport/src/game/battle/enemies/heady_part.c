/*
 * battle/enemies/heady_part.c
 * A part of the enemy HeadyA as its own battle object.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x19_80BC17C ── */
void init_object_sprite_battle_initObjectSprite(BattleObject *object);
void mirror_related_sprite_and_dispatch(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Per-frame entry of battle object type 1, index 0x19: dispatch on its current
 * state (init sprite, update, free). The sprite initializer takes the object's
 * guest address, the other handlers take the object itself. */
static void update_object_by_state_t1_0x19_80BC17C(BattleObject *object, BattleObject *object_address) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_battle_initObjectSprite(object_address);
        break;
    case CUR_STATE_UPDATE:
        mirror_related_sprite_and_dispatch(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* no such state: outside the handler table */
        break;
    }
}

/* t1_0x19_80BC17C(r5 = battle object) */
Next t1_0x19_80BC17C(void) {
    u32 saved_r5 = R5;
    update_object_by_state_t1_0x19_80BC17C(G(BattleObject, R5), G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectSprite ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowClearResult clear_shadow_flags(ObjectHeader *object);
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void mirror_related_sprite_and_dispatch(BattleObject *obj);

enum {
    SPRITE_LOAD_FLAGS_battle_initObjectSprite = 0x80,
    SPRITE_LOAD_CATEGORY_battle_initObjectSprite = 4,
    SPRITE_LOAD_INDEX_battle_initObjectSprite = 3,
    INITIAL_ANIMATION = 3,
    INITIAL_EXTRA_BYTE = 0x60
};

/* Set up the object's sprite without a shadow, take over the related object's palette,
 * start its animation and run the first update. */
void init_object_sprite_battle_initObjectSprite(BattleObject *object) {
    /* The callers of this function pass the object as a number. */
    BattleObject *obj = object;
    ObjectHeader *header = (ObjectHeader *)obj;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battle_initObjectSprite,
                                   SPRITE_LOAD_CATEGORY_battle_initObjectSprite,
                                   SPRITE_LOAD_INDEX_battle_initObjectSprite, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    clear_shadow_flags(header);

    /* Match the related object's palette. */
    u32 palette = sprite_palette_of_object((ObjectHeader *)obj->RelatedObject1Ptr);
    set_sprite_palette(palette, header);

    /* Start the animation and prepare its first frame. */
    obj->CurAnimAndCurAnimCopy = INITIAL_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, INITIAL_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    /* Enter the update state and dispatch the first update. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    obj->ExtraByte65 = INITIAL_EXTRA_BYTE;
    mirror_related_sprite_and_dispatch(obj);
}

Next battle_initObjectSprite(void) {
    u32 saved_r5 = R5;
    u32 saved_r7 = R7; /* the original pushes and pops r7 */
    init_object_sprite_battle_initObjectSprite(G(BattleObject, R5));
    R7 = saved_r7;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA ── */
u16 get_sprite_color_shader(BattleObject *object);
u32 get_battle_mode(void);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
void start_action4_on_battle_flag(BattleObject *object);
void update_sprite_and_partner_death(BattleObject *object);
void dispatch_phase_after_sprite_update(u32 spawnArg1, u32 spawnArg2, BattleObject *spawnArg3, BattleObject *object);
void object_timer_expire(BattleObject *object, u32 sprite_arg, BattleObject *related_arg);

enum {
    UNPAUSE_BATTLE_MODE = 6,   /* battle mode in which the mirror object may be unpaused */
    UNPAUSE_PHASE_INDEX = 0xC, /* battle state phase in which it is unpaused */

    /* CurAction: byte offsets into the handler table */
    ACTION_RESET_ON_BATTLE_FLAG = 0x0,
    ACTION_UPDATE_AND_PARTNER_DEATH = 0x4,
    ACTION_DISPATCH_PHASE = 0x8,
    ACTION_TIMER_EXPIRE = 0xC
};

/* Make this battle object's sprite mirror its related object (visibility, color shader,
 * palette, render info, facing, mosaic/alpha), then run its current action. */
void mirror_related_sprite_and_dispatch(BattleObject *obj) {
    /* In this battle mode and phase, unpause the object if it is paused */
    if (get_battle_mode() == UNPAUSE_BATTLE_MODE && (obj->Flags & OBJECT_FLAG_PAUSE_UPDATE) != 0) {
        BattleState *battle_state = eToolkit.BattleStatePtr;
        if (battle_state->PhaseIndex == UNPAUSE_PHASE_INDEX) {
            obj->Flags &= ~OBJECT_FLAG_PAUSE_UPDATE;
        }
    }

    /* Copy the related object's visibility */
    BattleObject *related = obj->RelatedObject1Ptr;
    u32 own_flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 related_visible = related->Flags & OBJECT_FLAG_VISIBLE;
    obj->Flags = own_flags | related_visible;

    u32 shader = get_sprite_color_shader(obj->RelatedObject1Ptr);
    set_color_shader(shader, (ObjectHeader *)obj);

    u32 palette = sprite_palette_of((ObjectHeader *)obj->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)obj, palette);

    SpriteFlagMosaic sprite_info = read_sprite_flag10_and_mosaic_high((ObjectHeader *)obj->RelatedObject1Ptr);
    apply_mosaic(sprite_info.mosaic_high, sprite_info.sprite_flag10, (ObjectHeader *)obj);

    /* Face the same way as the related object */
    BattleObject *source = obj->RelatedObject1Ptr;
    obj->DirectionFlip = source->DirectionFlip;
    u32 flipped = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flipped, (uintptr_t)obj);

    MosaicScalingResult mosaic = get_mosaic_scaling_params((ObjectHeader *)obj->RelatedObject1Ptr);
    SpriteAlphaResult_sprite_setAlpha alpha =
        sprite_set_alpha(mosaic.scalingParam, mosaic.spriteFlags, (ObjectHeader *)obj);

    /* CurAction is a byte offset into the handler table. The last two handlers also
     * receive their own table entry and values left by setting the alpha; the blend
     * block address has no typed pointer source here. */
    u32 action = obj->CurAction;
    u32 handler = off_80BC258[action / sizeof(*off_80BC258)];
    switch (action) {
    case ACTION_RESET_ON_BATTLE_FLAG:
        start_action4_on_battle_flag(obj);
        break;
    case ACTION_UPDATE_AND_PARTNER_DEATH:
        update_sprite_and_partner_death(obj);
        break;
    case ACTION_DISPATCH_PHASE:
        dispatch_phase_after_sprite_update(handler, alpha.blendControl, (BattleObject *)alpha.blendBlock, obj);
        break;
    case ACTION_TIMER_EXPIRE:
        object_timer_expire(obj, handler, (BattleObject *)alpha.blendBlock);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(r5 = battle object, r10 = toolkit) */
Next battleObject_mirrorRelatedSpriteAndDispatch_80BC1DA(void) {
    u32 object = R5;
    mirror_related_sprite_and_dispatch(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_resetActionIfBattleFlag_80BC268 ── */
Field34 copy_related_object_field34(BattleObject *battle_object);
u32 read_alliance_permission_flags(void);
void update_sprite_and_partner_death(BattleObject *object);

enum {
    BATTLE_FLAG_RESET_ACTION = 1 << 1 /* bit of the battle state's unk5c byte */
};

/* Copy the related object's field block. Then, when the reset bit of the battle
 * state's unk5c byte is set, switch the object to action 4 (phase reset) and run
 * its sprite update and partner death check right away. */
void start_action4_on_battle_flag(BattleObject *object) {
    copy_related_object_field34(object);

    if (!(read_alliance_permission_flags() & BATTLE_FLAG_RESET_ACTION)) {
        return;
    }

    object->CurAction = CUR_ACTION_WAIT_ANIM;
    object->CurPhaseAndPhaseInitialized = 0;
    update_sprite_and_partner_death(object);
}

/* battleObject_resetActionIfBattleFlag_80BC268(r5 = battle object) -> r5 */
Next battleObject_resetActionIfBattleFlag_80BC268(void) {
    u32 saved_r5 = R5;
    start_action4_on_battle_flag(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteThenPartnerDeath_80BC284 ── */
SpriteUpdateAttempt_battle_tryUpdateObjectSprite attempt_sprite_update(BattleObject *object, u32 flags_or_palette_row,
                                                                       BattleObject *related_obj, u32 palette_record);
u32 spawn_on_partner_death(BattleObject *obj, u32 spawnArg1, u32 spawnArg2, u32 spawnArg3);
Field34 copy_related_object_field34(BattleObject *battle_object);

/* Update the battle object's sprite; if that reports that it ran, run the
 * partner-death spawn, and if that also runs, copy the coordinates from the related object.
 * The extra arguments are values the sprite update may hand on to the spawn. */
static void update_sprite_then_spawn_for_partner(BattleObject *object, u32 flags_or_palette_row,
                                                 BattleObject *related_obj, u32 palette_record) {
    SpriteUpdateAttempt_battle_tryUpdateObjectSprite sprite =
        attempt_sprite_update(object, flags_or_palette_row, related_obj, palette_record);
    if (sprite.updated == 0) {
        return;
    }

    if (spawn_on_partner_death(object, sprite.flags_or_palette_row, sprite.palette_record, sprite.last_value) == 0) {
        return;
    }

    copy_related_object_field34(object);
}

/* The same for callers that have only the object: nothing is left over to hand on. */
void update_sprite_and_partner_death(BattleObject *object) {
    update_sprite_then_spawn_for_partner(object, 0, NULL, 0);
}

/* battleObject_updateSpriteThenPartnerDeath_80BC284(r5 = battle object) */
Next battleObject_updateSpriteThenPartnerDeath_80BC284(void) {
    update_sprite_then_spawn_for_partner(G(BattleObject, R5), R1, G(BattleObject, R3), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchPhaseAfterSpriteUpdate ── */
u32 spawn_on_partner_death(BattleObject *obj, u32 spawnArg1, u32 spawnArg2, u32 spawnArg3);
TryUpdateSpriteResult try_update_object_sprite(BattleObject *object, u32 r1, BattleObject *r3);
void update_decelerating_flight(BattleObject *obj);
void step_decel_slide(BattleObject *object);

/* CurPhase values: byte offsets of the handlers in the phase jump table. */
enum { PHASE_DECEL_FLIGHT = 0, PHASE_DECEL_SLIDE = 4 };

/* Handle a partner's death, update the battle object's sprite, then run the handler for its
 * current phase. Either of the first two steps can end the update by returning 0. */
void dispatch_phase_after_sprite_update(u32 spawnArg1, u32 spawnArg2, BattleObject *spawnArg3, BattleObject *object) {
    if (spawn_on_partner_death(object, spawnArg1, spawnArg2, (uintptr_t)spawnArg3) == 0) {
        return;
    }

    if (try_update_object_sprite(object, spawnArg1, spawnArg3).updated == 0) {
        return;
    }

    switch (object->CurPhase) {
    case PHASE_DECEL_FLIGHT:
        update_decelerating_flight(object);
        break;
    case PHASE_DECEL_SLIDE:
        step_decel_slide(object);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* battle_objectDispatchPhaseAfterSpriteUpdate(r1, r2, r3, r5 = battle object) */
Next battle_objectDispatchPhaseAfterSpriteUpdate(void) {
    u32 object = R5;
    dispatch_phase_after_sprite_update(R1, R2, G(BattleObject, R3), G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objUpdateDeceleratingFlight ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Field34 copy_related_object_field34(BattleObject *battle_object);
/* generated wrapper: battle_copyRelatedObjectField34 calls its typed function copy_related_object_field34 directly (C values, no guest registers) */
static inline void call_battle_copyRelatedObjectField34_battle_objUpdateDeceleratingFlight(
    BattleObject *battle_object) {
    copy_related_object_field34(battle_object);
}

u32 set_panels_from_object(BattleObject *obj);
void link_related_object_to_owner(BattleObject *object);

/* Move a flying object horizontally, slowing it each frame (the Y velocity field
 * holds the deceleration). When the flight timer runs out, reset the related
 * object's state and switch this object to its next animation and action. */
void update_decelerating_flight(BattleObject *obj) {
    /* ExtraHalf68 counts down the frames of flight left. */
    if (--obj->ExtraHalf68 != 0) {
        obj->XCoord = obj->XVelocity + obj->XCoord;
        obj->XVelocity = obj->XVelocity - obj->YVelocity;
    } else {
        call_battle_copyRelatedObjectField34_battle_objUpdateDeceleratingFlight(obj);

        obj->RelatedObject1Ptr->ExtraWord60 = 0;
        obj->RelatedObject1Ptr->ExtraWord6c = 1;

        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }

    /* Refresh the panel position, then update the link to the related object. */
    set_panels_from_object(obj);
    link_related_object_to_owner(obj);
}

/* battle_objUpdateDeceleratingFlight(r5 = battle object) -> r5 (unchanged) */
Next battle_objUpdateDeceleratingFlight(void) {
    update_decelerating_flight(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepDecelSlide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_stepDecelSlide(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

Field34 copy_related_object_field34(BattleObject *battle_object);
/* generated wrapper: battle_copyRelatedObjectField34 calls its typed function copy_related_object_field34 directly (C values, no guest registers) */
static inline void call_battle_copyRelatedObjectField34_battle_stepDecelSlide(BattleObject *battle_object) {
    copy_related_object_field34(battle_object);
}

u32 set_panels_from_object(BattleObject *obj);
void link_related_object_to_owner(BattleObject *object);

/* Slide distance (fixed point) at which the deceleration slide ends. */
#define DECEL_SLIDE_TRAVEL_LIMIT 0x780000
/* Minimum horizontal velocity (fixed point) kept while decelerating. */
#define DECEL_MIN_VELOCITY 0x10000

/* Ends the slide: resets the related object's extra words and puts this object
 * into the action that waits for its animation. */
static void end_decel_slide(BattleObject *object) {
    call_battle_copyRelatedObjectField34_battle_stepDecelSlide(object);
    object->RelatedObject1Ptr->ExtraWord60 = 0;
    object->RelatedObject1Ptr->ExtraWord6c = 1;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    object->CurAction = CUR_ACTION_WAIT_ANIM;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* One step of the decelerating slide for a battle object. The direction is the
 * negated front direction, so the slide moves against the object's facing. */
void step_decel_slide(BattleObject *object) {
    u32 direction = 0u - call_object_getFrontDirection_battle_stepDecelSlide(object);
    u32 xVelocity = object->XVelocity;

    /* Accumulate travel distance; the slide ends once it reaches the limit. */
    u32 travel = object->ExtraWord74 + xVelocity * direction;
    object->ExtraWord74 = travel;

    if ((s32)travel >= DECEL_SLIDE_TRAVEL_LIMIT) {
        end_decel_slide(object);
    } else {
        /* Move by the current velocity. */
        object->XCoord += xVelocity;

        /* Decelerate: the velocity drops by the Y velocity, but never below the minimum
         * magnitude in the slide direction. */
        u32 reducedVelocity = xVelocity - object->YVelocity;
        u32 newVelocity;
        if ((s32)(reducedVelocity * direction) >= DECEL_MIN_VELOCITY) {
            newVelocity = reducedVelocity;
        } else {
            newVelocity = DECEL_MIN_VELOCITY * direction;
        }
        object->XVelocity = newVelocity;
    }

    /* Always refresh the panel position, then update the link to the owner. */
    set_panels_from_object(object);
    link_related_object_to_owner(object);
}

/* battle_stepDecelSlide: 080BC30E-080BC36E THUMB, bn6f asm31.s:9909
 * Thin adapter; the typed function takes the object from r5. */
Next battle_stepDecelSlide(void) {
    step_decel_slide(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectTimerExpire ── */
TryUpdateSpriteResult try_update_object_sprite(BattleObject *object, u32 r1, BattleObject *r3);
u32 notify_spawner_if_present(BattleObject *spawner, u32 unchanged_value);

/* Count down a battle object's timer; when it runs out, notify the object that
 * spawned it and switch this object to its destroy state. */
void object_timer_expire(BattleObject *object, u32 sprite_arg, BattleObject *related_arg) {
    /* Keep the object's sprite updated while it waits. */
    try_update_object_sprite(object, sprite_arg, related_arg);

    if (--object->Timer != 0) {
        return;
    }

    /* The returned value is not used here, so the value to hand back is 0. */
    notify_spawner_if_present(object->AIDataPtr->SpawnedSourceObjectPtr, 0);

    /* One word write: sets the state and clears the action, phase and init flag. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_objectTimerExpire(r5 = battle object) */
Next battle_objectTimerExpire(void) {
    object_timer_expire(G(BattleObject, R5), R1, G(BattleObject, R3));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildLinked_80BC38A ── */
/* declared callee */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_INDEX_battleObject_spawnChildLinked_80BC38A = 0x19 /* type 1 object index of the child spawned here */
};

/* Spawn a type 1 battle object at (x, y, z) as a child of `parent`.
 * The child takes the parent's alliance and facing direction and remembers the
 * spawn parameter. Returns what the spawn reports, including the new object (0 if none). */
SpawnedBattleObject spawn_child_object_sub_80BC38A(u32 x, u32 y, u32 z, u32 param, BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type1(CHILD_OBJECT_INDEX_battleObject_spawnChildLinked_80BC38A, x, y, z, param);

    if (spawned.object != NULL) {

        BattleObject *child = spawned.object;

        child->RelatedObject1Ptr = parent;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->Flags |= OBJECT_FLAG_PAUSE_UPDATE;
        child->ExtraByte64 = param;
    }
    return spawned;
}

/* battleObject_spawnChildLinked_80BC38A(r1 = x, r2 = y, r3 = z, r4 = param, r5 = parent) -> r0 = new object or 0 */
Next battleObject_spawnChildLinked_80BC38A(void) {
    u32 parent = R5;
    SpawnedBattleObject spawned = spawn_child_object_sub_80BC38A(R1, R2, R3, R4, G(BattleObject, parent));
    R0 = (u32)(uintptr_t)spawned.object;
    R3 = spawned.z_or_pool_end;
    R5 = parent; /* the spawn leaves the new object in r5; the caller keeps its own */
    RETURN_TO_CALLER();
}

/* ── object_setWord08To8IfNonNull_80BC3AE ── */
/* Layout as this function uses it: offset 8 is the object's state word
 * (current state, action and phase bytes written together). */
enum { LINKED_OBJECT_STATE_DESTROY = 8, WORD_MISALIGNMENT_MASK = 3 };

/* Puts the object into its destroy state, resetting action and phase, if there is an object. */
void set_object_state_if_present_sub_80BC3AE(BattleObject *object) {
    if (object == NULL) {
        return;
    }
    /* The hardware word store ignores the low address bits, and some callers pass
     * a value that is not word-aligned: round down to match. */
    BattleObject *word_aligned = (BattleObject *)((u8 *)object - ((uintptr_t)object & WORD_MISALIGNMENT_MASK));
    word_aligned->CurStateActionPhaseAndPhaseInitialized = LINKED_OBJECT_STATE_DESTROY;
}

/* object_setWord08To8IfNonNull_80BC3AE(r0 = object pointer, lr = return address) */
Next object_setWord08To8IfNonNull_80BC3AE(void) {
    set_object_state_if_present_sub_80BC3AE(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── ai_chargeAttackLaunch ── */
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
u32 spawn_a2_from_source(u32 extraVar0, u32 extraVar1, u32 hp, u32 spawnArg3, u32 spawnArg4, BattleObject *source,
                         u32 damage);
Field34 copy_related_object_field34(BattleObject *battle_object);

enum {
    CHARGE_ACTION_WAITING = 4,
    CHARGE_ACTION_LAUNCHED = 8,
    CHARGE_ANIM_LAUNCH = 4,
    SPAWNED_EXTRA_VAR1 = 4, /* second extra variable of the accompanying object */
};

/* What a launch attempt leaves for the caller. */

/* Launch a waiting charge attack toward the given panel: place it there, set its
 * velocity in the facing direction and spawn the object that accompanies it.
 * Does nothing if there is no object or it is not waiting to be launched. */
ChargeLaunchResult launch_charge_attack(BattleObject *obj, u32 damage, u32 panelX, u32 panelY) {
    if (obj == NULL || obj->CurAction != CHARGE_ACTION_WAITING) {
        return (ChargeLaunchResult){panelX, panelY};
    }

    obj->DamageAndStaminaDamageCounterDisabler = damage;
    obj->ExtraByte60 = panelX; /* target panel */
    obj->ExtraByte61 = panelY;
    obj->PanelX = panelX;
    obj->PanelY = panelY;
    set_coordinates_from_panels(obj);
    obj->CurAnim = CHARGE_ANIM_LAUNCH;

    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 speedIndex = obj->ExtraByte64;             /* selects the speed and timer table entries */
    u32 velocityOffset = speedIndex * sizeof(u32); /* word tables */
    obj->XVelocity = byte_810AA3C[velocityOffset / sizeof(*byte_810AA3C)] * direction;
    obj->YVelocity = byte_810AA54[velocityOffset / sizeof(*byte_810AA54)] * direction;

    u32 timerOffset = speedIndex * sizeof(u16); /* halfword table */
    obj->ExtraHalf68 = byte_810AA30[timerOffset / sizeof(*byte_810AA30)];

    /* Spawn the accompanying object, giving it the address of the owner's action,
     * the related object's HP and the attack's damage. */
    u32 relatedHp = obj->RelatedObject1Ptr->HP;
    u32 attackDamage = obj->DamageAndStaminaDamageCounterDisabler;
    obj->ExtraWord6c = spawn_a2_from_source((uintptr_t)&obj->CurAction, SPAWNED_EXTRA_VAR1, relatedHp, timerOffset, 1,
                                            obj, attackDamage);

    Field34 copied = copy_related_object_field34(obj);
    obj->CurAction = CHARGE_ACTION_LAUNCHED;
    obj->CurPhaseAndPhaseInitialized = 0;
    return (ChargeLaunchResult){0, copied.word2};
}

Next ai_chargeAttackLaunch(void) {
    u32 callerR5 = R5;
    ChargeLaunchResult result = launch_charge_attack(G(BattleObject, R0), R1, R2, R3);
    R2 = result.panelXOrZero;
    R5 = callerR5;
    RETURN_TO_CALLER();
}

/* ── battle_copyRelatedObjectField34 ── */
/* Copy the three coordinate words (likely the X, Y, Z position) from the
 * object's first related object into the object itself, and return the
 * copied words. */
Field34 copy_related_object_field34(BattleObject *battle_object) {
    BattleObject *related_object = battle_object->RelatedObject1Ptr;
    Rec_copy_related_object_field34_source_field *source_field =
        (Rec_copy_related_object_field34_source_field *)&related_object->XCoord;
    Rec_copy_related_object_field34_dest_field *dest_field =
        (Rec_copy_related_object_field34_dest_field *)&battle_object->XCoord;
    Field34 field;

    field.word0 = source_field->unk_00;
    field.word1 = source_field->unk_04;
    field.word2 = source_field->unk_08;

    dest_field->unk_00 = field.word0;
    dest_field->unk_04 = field.word1;
    dest_field->unk_08 = field.word2;

    return field;
}

/* battle_copyRelatedObjectField34(battle object) -> the three copied words */
Next battle_copyRelatedObjectField34(void) {
    Field34 field = copy_related_object_field34(G(BattleObject, R5));
    R1 = field.word0;
    R2 = field.word1;
    R3 = field.word2;
    RETURN_TO_CALLER();
}

/* ── battle_tryUpdateObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
BattlePauseQuery query_battle_paused(void);
u32 battle_time_stop_flag(void);
SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);

typedef struct {
    u32 palette_row, palette_record, last_value;
} call_UpdateBattleObjectSprite_result_battle_tryUpdateObjectSprite;
/* generated wrapper: UpdateBattleObjectSprite calls its typed function directly (C values, no guest registers) */
static inline call_UpdateBattleObjectSprite_result_battle_tryUpdateObjectSprite
call_UpdateBattleObjectSprite_battle_tryUpdateObjectSprite(BattleObject *object, u32 kept_palette_record,
                                                           u32 kept_last_value) {
    SpriteUpdateResult result =
        update_battle_object_sprite_UpdateBattleObjectSprite(object, kept_palette_record, kept_last_value);
    return (call_UpdateBattleObjectSprite_result_battle_tryUpdateObjectSprite){
        result.palette_row, result.palette_record, result.last_sub_frame};
}

/* Object flags (ObjectFlags1) that stop the sprite from being updated */
#define SPRITE_UPDATE_BLOCKING_FLAGS_battle_tryUpdateObjectSprite 0x110C00

/* battle_isPaused is skipped in this battle mode, so pausing does not hold the sprite */
#define BATTLE_MODE_IGNORES_PAUSE 6

/* the battle flags bit the time-stop check tests; it is left over for the caller */
#define TIME_STOP_BATTLE_FLAG_battle_tryUpdateObjectSprite (1 << 2)

/* Outcome of an update attempt, with the leftover values the original hands back */

/* Update the battle object's sprite, unless the battle is paused or in time stop,
 * or its related object has no HP or has a blocking flag set.
 * Values passed in are returned unchanged on paths that never set them. */
SpriteUpdateAttempt_battle_tryUpdateObjectSprite attempt_sprite_update(BattleObject *object, u32 leftover,
                                                                       BattleObject *related_obj, u32 palette_record) {
    SpriteUpdateAttempt_battle_tryUpdateObjectSprite attempt = {0, leftover, related_obj, palette_record,
                                                                (uintptr_t)related_obj};

    if (get_battle_mode() != BATTLE_MODE_IGNORES_PAUSE) {
        BattlePauseQuery pause = query_battle_paused();
        attempt.flags_or_palette_row = (uintptr_t)pause.game_state;
        if (pause.paused != 0) {
            return attempt;
        }
    }

    attempt.related_obj = object->RelatedObject1Ptr;
    attempt.last_value = (uintptr_t)attempt.related_obj;
    if (attempt.related_obj->HP == 0) {
        return attempt;
    }

    CollisionData *collision = attempt.related_obj->CollisionDataPtr;
    u32 flags = collision->ObjectFlags1;
    attempt.flags_or_palette_row = SPRITE_UPDATE_BLOCKING_FLAGS_battle_tryUpdateObjectSprite;
    if (flags & SPRITE_UPDATE_BLOCKING_FLAGS_battle_tryUpdateObjectSprite) {
        return attempt;
    }

    u32 time_stop = battle_time_stop_flag();
    attempt.flags_or_palette_row = TIME_STOP_BATTLE_FLAG_battle_tryUpdateObjectSprite;
    if (time_stop != 0) {
        return attempt;
    }

    call_UpdateBattleObjectSprite_result_battle_tryUpdateObjectSprite sprite =
        call_UpdateBattleObjectSprite_battle_tryUpdateObjectSprite(object, attempt.palette_record, attempt.last_value);
    attempt.flags_or_palette_row = sprite.palette_row;
    attempt.palette_record = sprite.palette_record;
    attempt.last_value = sprite.last_value;
    attempt.updated = 1;
    return attempt;
}

/* Entry for other typed code: reports whether the sprite was updated and which related object was checked.
 * The palette record and the sprite update's last working value are not handed on. */
TryUpdateSpriteResult try_update_object_sprite(BattleObject *object, u32 leftover, BattleObject *related_obj) {
    SpriteUpdateAttempt_battle_tryUpdateObjectSprite attempt = attempt_sprite_update(object, leftover, related_obj, 0);

    return (TryUpdateSpriteResult){attempt.updated, attempt.flags_or_palette_row, attempt.related_obj};
}

/* battle_tryUpdateObjectSprite(r5 = battle object) -> r0 = 1 if updated; r1-r3, r5 leftovers */
Next battle_tryUpdateObjectSprite(void) {
    SpriteUpdateAttempt_battle_tryUpdateObjectSprite attempt =
        attempt_sprite_update(G(BattleObject, R5), R1, G(BattleObject, R3), R2);
    R0 = attempt.updated;
    R1 = attempt.flags_or_palette_row;
    R2 = attempt.palette_record;
    R3 = attempt.last_value;
    RETURN_TO_CALLER();
}

/* ── battle_linkRelatedObjectToOwner ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
typedef struct {
    u32 paused;
    u32 value;
    bool z;
    bool n;
} call_battle_isPaused_result_battle_linkRelatedObjectToOwner;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result_battle_linkRelatedObjectToOwner
call_battle_isPaused_battle_linkRelatedObjectToOwner(void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result_battle_linkRelatedObjectToOwner){
        result.paused, (u32)(uintptr_t)result.game_state, result.paused == 0, (s32)result.paused < 0};
}

SetSlotResult set_owned_slot_values(u32 value4, u32 value5, u32 owner);
typedef struct {
    u32 notFound;
    u32 activeMask;
    u32 slotsLeft;
    bool z;
    bool n;
    bool c;
    bool v;
} call_sub_801DCCC_result;
/* generated wrapper: battle_setOwnedSlotValues_801DCCC calls its typed function set_owned_slot_values directly (C values, no guest registers) */
static inline call_sub_801DCCC_result call_sub_801DCCC(u32 value4, u32 value5, u32 owner) {
    SetSlotResult result = set_owned_slot_values(value4, value5, owner);
    return (call_sub_801DCCC_result){result.notFound,
                                     result.activeMask,
                                     result.slotsLeft,
                                     result.notFound == 0,
                                     (s32)result.notFound < 0,
                                     true,
                                     false};
}

/* HP-collision object flags that stop the owner from being updated */
#define LINK_BLOCKING_OBJECT_FLAGS 0x110C00

/* Unless the battle is paused, pass the horizontal distance between this object and
 * its related (owner) object to battle_setOwnedSlotValues_801DCCC, running it on the owner. Nothing happens
 * if the owner has no HP left or has one of the blocking collision flags. */
void link_related_object_to_owner(BattleObject *object) {
    call_battle_isPaused_result_battle_linkRelatedObjectToOwner pause =
        call_battle_isPaused_battle_linkRelatedObjectToOwner();
    if (!pause.z) {
        return;
    }

    BattleObject *owner = object->RelatedObject1Ptr;
    if (owner->HP == 0) {
        return;
    }

    CollisionData *collision = owner->CollisionDataPtr;
    if (collision->ObjectFlags1 & LINK_BLOCKING_OBJECT_FLAGS) {
        return;
    }

    /* whole-pixel part of the 16.16 X difference */
    u32 owner_x = owner->XCoord;
    u32 object_x = object->XCoord;
    u32 distance_x = (object_x - owner_x) >> 16;

    call_sub_801DCCC(distance_x, 0, (uintptr_t)owner);
}

/* battle_linkRelatedObjectToOwner(r5 = battle object) */
Next battle_linkRelatedObjectToOwner(void) {
    link_related_object_to_owner(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnOnPartnerDeath ── */
BattleObject *spawn_linked_object_battle_spawnLinkedObject_80E1A6A(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                                                   BattleObject *parent, u32 *slot_addr);

enum {
    PARTNER_DEATH_SPAWN_PARAM = 0x10000, /* fourth spawn argument used for the follow-up object */
};

/* Once the partner object's HP reaches 0, spawn the linked follow-up object and
 * switch this object to its next action with a 0x20-frame timer.
 * The three spawn arguments are passed through unchanged to the spawner.
 * Returns the partner's remaining HP (0 when the spawn happened). */
u32 spawn_on_partner_death(BattleObject *obj, u32 spawnArg1, u32 spawnArg2, u32 spawnArg3) {
    BattleObject *partner = obj->RelatedObject1Ptr;
    u32 partnerHp = partner->HP;
    if (partnerHp != 0) {
        return partnerHp;
    }

    AIData *aiData = obj->AIDataPtr;
    BattleObject *self = spawn_linked_object_battle_spawnLinkedObject_80E1A6A(
        spawnArg1, spawnArg2, spawnArg3, PARTNER_DEATH_SPAWN_PARAM, obj, (u32 *)&aiData->SpawnedSourceObjectPtr);

    self->Timer = BATTLE_OBJECT_TIMER_SPAWN_DELAY;
    self->CurAction = CUR_ACTION_WAIT_TIMER;
    return 0;
}

/* battle_spawnOnPartnerDeath(r1, r2, r3 = spawn arguments, r5 = battle object) -> r0 */
Next battle_spawnOnPartnerDeath(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7; /* the spawn call may reuse these */
    R0 = spawn_on_partner_death(G(BattleObject, R5), R1, R2, R3);
    R4 = savedR4;
    R5 = savedR5;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_getFrontSigned0x7333_unused_80BC4B4 ── */
/*
 * battleObject_getFrontSigned0x7333_unused_80BC4B4: Proposed name: battleObject_computeDirectionalMoveDelta_80BC4B4. Computes a movement amount from
 * two lookup tables and scales it by the object's facing direction.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080BC4B4-080BC4FC
 * THUMB, bn6f asm31.s:10178). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80BC4B4_typed) */
static Next L_battleObject_getFrontSigned0x7333_unused_80BC4B4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 080BC4B4: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 080BC4B6: ldr r0, off_80BC4F4 // =byte_810AA3C */
    r0 = A_byte_810AA3C;
    /* 080BC4B8: mov r1, #0x64 */
    r1 = 0x64;
    /* 080BC4BA: ldrb r1, [r5,r1] */
    r1 = LD8(r5 + r1);
    /* 080BC4BC: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 080BC4BE: ldr r1, off_80BC4F8 // =byte_810AA54 */
    r1 = A_byte_810AA54;
    /* 080BC4C0: mov r2, #0x64 */
    r2 = 0x64;
    /* 080BC4C2: ldrb r2, [r5,r2] */
    r2 = LD8(r5 + r2);
    /* 080BC4C4: ldrb r1, [r1,r2] */
    r1 = LD8(r1 + r2);
    /* 080BC4C6: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 080BC4C8: svc 6 */
    SWI(6);
    /* 080BC4CA: mov r0, #0x1b */
    r0 = 0x1B;
    /* 080BC4CC: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 080BC4CE: mov r1, #0x3c */
    r1 = 0x3C;
    /* 080BC4D0: svc 6 */
    SWI(6);
    /* 080BC4D2: mov r2, r0 */
    r2 = r0;
    /* 080BC4D4: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x80BC4D8 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80BC4D8, R2, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80BC4D8);
    }
    /* 080BC4D8: mul r0, r2 */
    r0 = r0 * r2;
    /* 080BC4DA: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80BC4B4_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_getFrontSigned0x7333_unused_80BC4B4);
    LR = return_address;
}

/*
 * battleObject_getFrontSigned0x7333_unused_80BC4B4(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_getFrontSigned0x7333_unused_80BC4B4(void) {
    sub_80BC4B4_typed(R5);
    return DONE;
}
