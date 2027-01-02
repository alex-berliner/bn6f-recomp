/*
 * battle/enemies/dark_mech_object.c
 * The object that the enemy DarkMech sends out.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x27_80BFF68 ── */
/* the handlers of off_80BFF7C (typed functions, called directly) */
void init_sprite_for_battle_object(BattleObject *object);
void sync_sprite_with_related_object_syncSpriteWithRelated(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Selectors of off_80BFF7C (a byte offset; the ROM words, in order: 0x080bff89, 0x080bffc1, 0x08003459). */
/* Run the handler for the object's current state:
 * init the sprite, sync the sprite with the related object, or free the object. */
static void run_object_state_t1_0x27_80BFF68(BattleObject *object) {
    u32 state = object->CurState; /* byte offset into the handler table */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_sprite_for_battle_object(object);
        break;
    case CUR_STATE_UPDATE:
        sync_sprite_with_related_object_syncSpriteWithRelated(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2080b580) */
        break;
    }
}

/* t1_0x27_80BFF68(r5 = battle object) */
Next t1_0x27_80BFF68(void) {
    run_object_state_t1_0x27_80BFF68(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteForObject ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void sync_sprite_with_related_object_syncSpriteWithRelated(BattleObject *object);

enum {
    BATTLE_SPRITE_LOAD_MODE = 0x80, /* first argument of sprite_load */
    BATTLE_SPRITE_CATEGORY = 4,
    BATTLE_SPRITE_INDEX = 0x19,
    BATTLE_SPRITE_INIT_ANIMATION = 6,
};

/* Set up the sprite of a newly spawned battle object: load it without a shadow,
 * copy the palette of the related object, start its animation, move the object
 * to the update state and sync the sprite with the related object. */
void init_sprite_for_battle_object(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    load_object_sprite_sprite_load(BATTLE_SPRITE_LOAD_MODE, BATTLE_SPRITE_CATEGORY, BATTLE_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Use the same palette as the related object. */
    u32 palette = sprite_palette_of_object((ObjectHeader *)object->RelatedObject1Ptr);
    set_sprite_palette(palette, header);

    set_sprite_animation_sprite_setAnimation(header, BATTLE_SPRITE_INIT_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    /* Also resets the action, phase and phase-initialized bytes. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    sync_sprite_with_related_object_syncSpriteWithRelated(object);
}

/* battle_initSpriteForObject(r5 = battle object) */
Next battle_initSpriteForObject(void) {
    u32 kept_r7 = R7;
    init_sprite_for_battle_object(G(BattleObject, R5));
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── object_syncSpriteWithRelated ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 get_sprite_color_shader(BattleObject *object);
/* generated wrapper: sprite_getColorShader calls its typed function get_sprite_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_getColorShader_object_syncSpriteWithRelated(BattleObject *object) {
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
u32 sync_and_check_action_change(BattleObject *obj);
u32 update_object_with_extras(u32 arg1, u32 arg2, u32 arg3, BattleObject *object);
void sub_80C006A_noop(void);
void return_to_caller_only_sub_80C006E(void);
void tick_destroy_timer(BattleObject *object, u32 kept_palette_record);

/* CurAction values: byte offsets into the table of action handlers */
enum {
    ACTION_SYNC_AND_CHECK = 0x0,
    ACTION_UPDATE_WITH_EXTRAS = 0x4,
    ACTION_SPRITE_SYNC_NOOP = 0x8,
    ACTION_NOOP = 0xC,
    ACTION_DESTROY_TIMER = 0x10
};

/* Make an attached object's sprite mirror its related object (visibility flag, color shader,
 * palette, render info, flip, mosaic/alpha), then run the handler for its current action. */
void sync_sprite_with_related_object_syncSpriteWithRelated(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;

    u32 ownFlags = object->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 relatedFlag = related->Flags & OBJECT_FLAG_VISIBLE;
    object->Flags = ownFlags | relatedFlag;

    u32 shader = call_sprite_getColorShader_object_syncSpriteWithRelated(object->RelatedObject1Ptr);
    set_color_shader(shader, (ObjectHeader *)object);

    u32 palette = sprite_palette_of((ObjectHeader *)object->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)object, palette);

    SpriteFlagMosaic render = read_sprite_flag10_and_mosaic_high((ObjectHeader *)object->RelatedObject1Ptr);
    apply_mosaic(render.mosaic_high, render.sprite_flag10, (ObjectHeader *)object);

    BattleObject *source = object->RelatedObject1Ptr;
    object->DirectionFlip = source->DirectionFlip;
    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    MosaicScalingResult mosaic = get_mosaic_scaling_params((ObjectHeader *)object->RelatedObject1Ptr);
    SpriteAlphaResult_sprite_setAlpha alpha =
        sprite_set_alpha(mosaic.scalingParam, mosaic.spriteFlags, (ObjectHeader *)object);

    u32 action = object->CurAction;
    switch (action) {
    case ACTION_SYNC_AND_CHECK:
        sync_and_check_action_change(object);
        break;
    case ACTION_UPDATE_WITH_EXTRAS:
        /* the handler also receives its own table entry and two values left by the alpha setup */
        update_object_with_extras(off_80C001C[action / sizeof(*off_80C001C)], alpha.blendControl, alpha.blendBlock,
                                  object);
        break;
    case ACTION_SPRITE_SYNC_NOOP:
        sub_80C006A_noop();
        break;
    case ACTION_NOOP:
        return_to_caller_only_sub_80C006E();
        break;
    case ACTION_DESTROY_TIMER:
        tick_destroy_timer(object, alpha.blendControl);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* object_syncSpriteWithRelated(r5 = object) */
Next object_syncSpriteWithRelated(void) {
    sync_sprite_with_related_object_syncSpriteWithRelated(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_syncRelatedAndCheckAction_80C0030 ── */
SyncResult_battle_syncFromRelatedAndAdvanceYZ sync_from_related_and_advance_yz(BattleObject *object);
u32 read_alliance_permission_flags(void);
u32 update_object_with_extras(u32 arg1, u32 arg2, u32 arg3, BattleObject *object);

enum {
    PERMISSION_FLAG_SWITCH_TO_WAIT_ANIM = 1 << 1,
};

/* Follow the related object. When the battle state's permission flags ask for it,
 * switch to the wait-animation action (restarting its phase) and run the object update.
 * Returns the object's address, as the object update hands it back. */
u32 sync_and_check_action_change(BattleObject *obj) {
    /* The sync's position results are passed on to the object update. */
    SyncResult_battle_syncFromRelatedAndAdvanceYZ sync = sync_from_related_and_advance_yz(obj);

    if (!(read_alliance_permission_flags() & PERMISSION_FLAG_SWITCH_TO_WAIT_ANIM)) {
        return (uintptr_t)obj;
    }

    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
    return update_object_with_extras(sync.newZ, sync.relatedY, sync.relatedZ, obj);
}

/* battleObject_syncRelatedAndCheckAction_80C0030(r5 = battle object) -> r5 (the same object) */
Next battleObject_syncRelatedAndCheckAction_80C0030(void) {
    u32 kept_r4 = R4;
    u32 object = R5;
    sync_and_check_action_change(G(BattleObject, object));
    R5 = object;
    R4 = kept_r4;
    RETURN_TO_CALLER();
}

/* ── object_updateWithExtras ── */
u32 spawn_on_related_death(u32 arg1, u32 arg2, u32 arg3, BattleObject *object);
void spawn_illusion_at_object(BattleObject *obj);
bool update_related_object_sprite_if_active(BattleObject *object, u32 kept_palette_record);

SyncResult_battle_syncFromRelatedAndAdvanceYZ sync_from_related_and_advance_yz(BattleObject *object);
/* generated wrapper: battle_syncFromRelatedAndAdvanceYZ calls its typed function sync_from_related_and_advance_yz directly (C values, no guest registers) */
static inline void call_battle_syncFromRelatedAndAdvanceYZ_object_updateWithExtras(BattleObject *object) {
    sync_from_related_and_advance_yz(object);
}

/* Per-frame update for a battle object that has a related (parent/linked) object.
 * spawn_on_related_death returns the related object's HP: at 0 there is nothing
 * left to update. Otherwise: follow the related object's position, spawn the
 * facing illusion if the object's extra variable is set, then update the related
 * sprite. Returns the object's address. */
u32 update_object_with_extras(u32 arg1, u32 arg2, u32 arg3, BattleObject *object) {
    if (spawn_on_related_death(arg1, arg2, arg3, object) == 0) {
        return (uintptr_t)object;
    }

    call_battle_syncFromRelatedAndAdvanceYZ_object_updateWithExtras(object);

    if (object->ExtraWord60 != 0) {
        spawn_illusion_at_object(object);
    }

    update_related_object_sprite_if_active(object, arg2);
    return (uintptr_t)object;
}

/* object_updateWithExtras(r1, r2, r3, r5 = battle object) -> r5 */
Next object_updateWithExtras(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    R5 = update_object_with_extras(R1, R2, R3, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_syncSpriteNoop_80C006A ── */
/* An empty routine in the original game: it does nothing and returns at once. */
void sub_80C006A_noop(void) {
}

/* object_syncSpriteNoop_80C006A() */
Next object_syncSpriteNoop_80C006A(void) {
    sub_80C006A_noop();
    RETURN_TO_CALLER();
}

/* ── nullsub_80C006E ── */
/* nullsub_80C006E: a bare return. The original pushes lr and pops it straight into pc,
 * so the net effect is returning to the caller. The stack round-trip is not reproduced. */
void return_to_caller_only_sub_80C006E(void) {
    /* Nothing to do: the routine only returns. */
}

/* nullsub_80C006E(lr = return address): returns to the caller. */
Next nullsub_80C006E(void) {
    return_to_caller_only_sub_80C006E();
    RETURN_TO_CALLER();
}

/* ── battle_objectTimerDestroyTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SyncResult_battle_syncFromRelatedAndAdvanceYZ sync_from_related_and_advance_yz(BattleObject *object);
/* generated wrapper: battle_syncFromRelatedAndAdvanceYZ calls its typed function sync_from_related_and_advance_yz directly (C values, no guest registers) */
static inline void call_battle_syncFromRelatedAndAdvanceYZ(BattleObject *object) {
    sync_from_related_and_advance_yz(object);
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_objectTimerDestroyTick(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

bool update_related_object_sprite_if_active(BattleObject *object, u32 kept_palette_record);
u32 notify_spawner_if_present(BattleObject *spawner, u32 unchanged_value);

/* Per-frame tick of a timed battle object: follow the related object, and unless time is
 * stopped, animate it and count down the timer. When it expires, notify the object that
 * spawned this one and switch to the destroy state. */
void tick_destroy_timer(BattleObject *object, u32 kept_palette_record) {
    call_battle_syncFromRelatedAndAdvanceYZ(object);

    if (!call_battle_isTimeStop_battle_objectTimerDestroyTick()) {
        return;
    }

    update_related_object_sprite_if_active(object, kept_palette_record);

    if (--object->Timer != 0) {
        return;
    }

    /* the value handed back for a missing spawner is not used here */
    notify_spawner_if_present(object->AIDataPtr->SpawnedSourceObjectPtr, 0);

    /* Sets the state byte and clears action, phase and phase-initialized */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_objectTimerDestroyTick(r5 = battle object) */
Next battle_objectTimerDestroyTick(void) {
    tick_destroy_timer(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj27LinkedToR5 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWNED_OBJECT_INDEX 0x27
#define SPAWNED_EXTRA_FLAG   0x04

/* Spawn type 1 object #0x27 as a child of `parent`, facing the same way and on
 * the same side. x, y, z and params go straight through to the spawner. */
SpawnLinkedResult_battle_spawnObj27LinkedToR5 spawn_obj27_linked(u32 x, u32 y, u32 z, u32 params,
                                                                 BattleObject *parent) {
    SpawnedBattleObject spawn = spawn_type1(SPAWNED_OBJECT_INDEX, x, y, z, params);
    BattleObject *object = spawn.object;

    if (object == NULL) {
        /* no free slot: object, spawner's list value, y, parent, object */
        return (SpawnLinkedResult_battle_spawnObj27LinkedToR5){(uintptr_t)object, spawn.list_head_or_slot_map, y,
                                                               parent, (uintptr_t)object};
    }

    object->RelatedObject1Ptr = parent;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    u32 header_flags = object->Flags | OBJECT_FLAG_PAUSE_UPDATE;
    object->Flags = header_flags;

    /* linked: object, new header flags, the added flag, parent, new header flags */
    return (SpawnLinkedResult_battle_spawnObj27LinkedToR5){(uintptr_t)object, header_flags, SPAWNED_EXTRA_FLAG, parent,
                                                           header_flags};
}

/* battle_spawnObj27LinkedToR5(r1 = x, r2 = y, r3 = z, r4 = params, r5 = parent) -> r0 = object */
Next battle_spawnObj27LinkedToR5(void) {
    SpawnLinkedResult_battle_spawnObj27LinkedToR5 result = spawn_obj27_linked(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = result.object;
    R5 = (u32)(uintptr_t)result.parent;
    RETURN_TO_CALLER();
}

/* ── setWord8To8IfNonNull_80C00B8 ── */
/*
 * setWord8To8IfNonNull_80C00B8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C00B8-080C00C2
 * THUMB, bn6f asm31.s:19160). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C00B8_typed) */
static Next L_setWord8To8IfNonNull_80C00B8(void) {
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
    /* 080C00B8: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080C00C0;
    }
    /* 080C00BA: beq locret_80C00C0 */
    /* 080C00BC: mov r1, #8 */
    r1 = 8;
    /* 080C00BE: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
L_080C00C0:;
    /* 080C00C0: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80C00B8_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setWord8To8IfNonNull_80C00B8);
    LR = return_address;
}

/*
 * setWord8To8IfNonNull_80C00B8(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setWord8To8IfNonNull_80C00B8(void) {
    sub_80C00B8_typed(R0);
    return DONE;
}

/* ── sub_80C00C2 ── */
/* Set a battle object's animation byte (offset 0x10, taken to be CurAnim),
 * ignoring a null object pointer. */
void set_battle_object_anim(BattleObject *obj, u8 anim) {
    if (obj != NULL) {
        obj->CurAnim = anim;
    }
}

/* sub_80C00C2(r0 = battle object or 0, r1 = value); r5 is left as the caller had it */
Next sub_80C00C2(void) {
    set_battle_object_anim(G(BattleObject, R0), (u8)R1);
    RETURN_TO_CALLER();
}

/* ── battle_syncFromRelatedAndAdvanceYZ ── */

/* Values the original leaves behind for the caller */

/* Snap this object to its related object's position, then nudge it by one
 * whole unit along both Y and Z. */
SyncResult_battle_syncFromRelatedAndAdvanceYZ sync_from_related_and_advance_yz(BattleObject *object) {
    BattleObject *relatedObject = object->RelatedObject1Ptr;

    u32 relatedX = relatedObject->XCoord;
    u32 relatedY = relatedObject->YCoord;
    u32 relatedZ = relatedObject->ZCoord;

    object->XCoord = relatedX;
    object->YCoord = relatedY;
    object->ZCoord = relatedZ;

    /* Y16/Z16 are the integer halves of the position just copied */
    u32 newY = object->Y16 + 1;
    u32 newZ = object->Z16 + 1;
    object->Y16 = newY;
    object->Z16 = newZ;

    SyncResult_battle_syncFromRelatedAndAdvanceYZ result = {newZ, relatedY, relatedZ};
    return result;
}

/* battle_syncFromRelatedAndAdvanceYZ(battle object in R5) -> R1, R2, R3 */
Next battle_syncFromRelatedAndAdvanceYZ(void) {
    SyncResult_battle_syncFromRelatedAndAdvanceYZ result = sync_from_related_and_advance_yz(G(BattleObject, R5));
    R1 = result.newZ;
    R2 = result.relatedY;
    R3 = result.relatedZ;
    RETURN_TO_CALLER();
}

/* ── sprite_updateRelatedObjectIfActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_sprite_updateRelatedObjectIfActive(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_sprite_updateRelatedObjectIfActive(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);

/* Collision flags (0x80110C00) that stop the related object's sprite from being updated */
#define RELATED_SPRITE_BLOCKING_FLAGS_sprite_updateRelatedObjectIfActive 0x80110C00u

/* Unless the battle is paused or time-stopped, the first related object has no HP left, or one of
 * its collision flags blocks it, advance the sprite of this object. Returns true if the update ran. */
bool update_related_object_sprite_if_active(BattleObject *object, u32 kept_palette_record) {
    if (!call_battle_isPaused_sprite_updateRelatedObjectIfActive()) {
        return false;
    }
    if (!call_battle_isTimeStop_sprite_updateRelatedObjectIfActive()) {
        return false;
    }

    BattleObject *related = object->RelatedObject1Ptr;
    if (related->HP == 0) {
        return false;
    }

    CollisionData *collision = related->CollisionDataPtr;
    if (collision->ObjectFlags1 & RELATED_SPRITE_BLOCKING_FLAGS_sprite_updateRelatedObjectIfActive) {
        return false;
    }

    /* The update is given the current object; the related object's address is the value it may carry through */
    update_battle_object_sprite_UpdateBattleObjectSprite(object, kept_palette_record, (uintptr_t)related);
    return true;
}

/* sprite_updateRelatedObjectIfActive(r5 = battle object) */
Next sprite_updateRelatedObjectIfActive(void) {
    update_related_object_sprite_if_active(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_spawnOnRelatedDeath ── */
BattleObject *spawn_linked_object_battle_spawnLinkedObject_80E1A6A(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                                                   BattleObject *parent, u32 *slot_addr);

#define SPAWN_ON_DEATH_OBJECT 0x10000u /* fourth argument of the linked object spawn */
#define SPAWN_ON_DEATH_TIMER  0x20
#define SPAWN_ON_DEATH_ACTION 0x10

/* Once the related object's HP reaches 0, spawn a linked object (tracked in the
 * AI data), then start its timer and switch it to its first action.
 * Returns the related object's HP while it is still alive, or 0 after spawning. */
u32 spawn_on_related_death(u32 arg1, u32 arg2, u32 arg3, BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    u32 relatedHp = related->HP;
    if (relatedHp != 0) {
        return relatedHp;
    }

    AIData *aiData = object->AIDataPtr;
    BattleObject *spawned = spawn_linked_object_battle_spawnLinkedObject_80E1A6A(
        arg1, arg2, arg3, SPAWN_ON_DEATH_OBJECT, object, (u32 *)&aiData->SpawnedSourceObjectPtr);

    spawned->Timer = SPAWN_ON_DEATH_TIMER;
    spawned->CurAction = SPAWN_ON_DEATH_ACTION;
    return 0;
}

/* battle_spawnOnRelatedDeath(r1, r2, r3, r5 = object) -> r0, r5 = object */
Next battle_spawnOnRelatedDeath(void) {
    BattleObject *object = G(BattleObject, R5);
    u32 savedR4 = R4; /* the spawn may leave r4 and r7 changed */
    u32 savedR7 = R7;
    R0 = spawn_on_related_death(R1, R2, R3, object);
    R4 = savedR4;
    R5 = (u32)(uintptr_t)object;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_setField60IfNonNull_80C0136 ── */
/* Set the word at +0x60 of an object to 1; a null pointer is ignored. */
void set_object_field_60_battleObject_setField60IfNonNull_80C0136(Rec_set_object_field_60_object *object) {
    if (object != 0) {
        object->unk_60 = 1;
    }
}

/* battleObject_setField60IfNonNull_80C0136(r0 = object pointer or 0); r5 is left as the caller had it */
Next battleObject_setField60IfNonNull_80C0136(void) {
    set_object_field_60_battleObject_setField60IfNonNull_80C0136(G(Rec_set_object_field_60_object, R0));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnFacingIllusionAtSelf_80C0144 ── */
ObjectFlip read_object_flip(BattleObject *obj);
illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);

#define ILLUSION_PARAMS      0xA1904 /* spawn parameters; the flip flag goes in the top byte */
#define ILLUSION_EXTRA_VAR_0 0x83E0
#define ILLUSION_EXTRA_VAR_1 0x1010008

/* Spawn an illusion object at this battle object's position, facing the same way.
 * The object's first ExtraVars word is cleared first. */
void spawn_illusion_at_object(BattleObject *obj) {
    obj->ExtraWord60 = 0;

    u32 flip = read_object_flip(obj).flipped;
    u32 params = (flip << 24) | ILLUSION_PARAMS;

    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord;

    spawn_illusion_object(x, y, z, params, obj, ILLUSION_EXTRA_VAR_0, ILLUSION_EXTRA_VAR_1);
}

/* battleObject_spawnFacingIllusionAtSelf_80C0144(r5 = battle object); r4-r7 are left unchanged */
Next battleObject_spawnFacingIllusionAtSelf_80C0144(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7; /* a callee may still change these */
    spawn_illusion_at_object(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
