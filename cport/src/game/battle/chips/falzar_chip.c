/*
 * battle/chips/falzar_chip.c
 * The Falzar chip.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x26_80BFDFC ── */
void sync_to_related_object(BattleObject *object);
void dispatch_current_action_battle_objectDispatchCurAction(BattleObject *object);
u32 destroy_battle_object_battleObject_destroy_8016C4E(BattleObject *obj);
u32 battle_time_stop_flag(void);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Run the object's state handler, then advance its sprite unless time is stopped. */
static void update_battle_object_t1_0x26_80BFDFC(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        sync_to_related_object(object);
        break;
    case CUR_STATE_UPDATE:
        dispatch_current_action_battle_objectDispatchCurAction(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_battle_object_battleObject_destroy_8016C4E(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }

    if (battle_time_stop_flag() == 0) {
        update_object_sprite_object_updateSprite(object);
    }
}

/* t1_0x26_80BFDFC(r5 = battle object) */
Next t1_0x26_80BFDFC(void) {
    u32 object = R5;
    update_battle_object_t1_0x26_80BFDFC(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_syncToRelatedObject ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void dispatch_current_action_battle_objectDispatchCurAction(BattleObject *object);

/* Sprite that the attached object loads */
enum { ATTACHED_SPRITE_LOAD_FLAGS = 0x80, ATTACHED_SPRITE_CATEGORY = 8, ATTACHED_SPRITE_INDEX = 0x15 };

/* Object header flag bit that this routine clears (hides the object). */

/* Initialize an attached object so that it mirrors its parent: load its sprite,
 * pick the animation matching the parent's, face and position it, then switch
 * to the update state and run that state's first frame. */
void sync_to_related_object(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    load_object_sprite_sprite_load(ATTACHED_SPRITE_LOAD_FLAGS, ATTACHED_SPRITE_CATEGORY, ATTACHED_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);

    u32 flags = object->Flags;
    object->Flags = flags & ~OBJECT_FLAG_VISIBLE;

    /* Own animation = parent's animation - Param2 + Param1 */
    BattleObject *parent = object->RelatedObject1Ptr;
    u32 anim = parent->CurAnim;
    anim -= object->Param2;
    anim += object->Param1;
    object->CurAnim = anim;
    object->CurAnimCopy = anim;

    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);
    set_coordinates_from_panels(object);

    /* This word also resets the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    sprite_update_frame(header);
    dispatch_current_action_battle_objectDispatchCurAction(object);
}

/* object_syncToRelatedObject(r5 = battle object, r10 = toolkit)
 * r5 and r8-r12 are left as battle_objectDispatchCurAction leaves them. */
Next object_syncToRelatedObject(void) {
    sync_to_related_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchCurAction ── */
/* the handlers of off_80BFE88 (typed functions, called directly) */
void sync_from_related_object(BattleObject *obj);
/* Selectors of off_80BFE88 (a byte offset; the ROM words, in order: 0x080bfe8d). */
enum {
    RUN_SPRITE_SYNC_FROM_RELATED_OBJECT = 0,
};

/* Run the handler for the battle object's current action. CurAction is used as
 * a byte offset into the handler table, whose only entry here is
 * sprite_syncFromRelatedObject. */
void dispatch_current_action_battle_objectDispatchCurAction(BattleObject *object) {
    u32 action = object->CurAction;

    switch (action) {
    case RUN_SPRITE_SYNC_FROM_RELATED_OBJECT:
        sync_from_related_object(object);
        break;
    default: /* out of domain: byte offset 4 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x6cecb510) */
        break;
    }
}

/* battle_objectDispatchCurAction(r5 = battle object) */
Next battle_objectDispatchCurAction(void) {
    dispatch_current_action_battle_objectDispatchCurAction(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_syncFromRelatedObject ── */
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u16 get_sprite_color_shader(BattleObject *object);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);

/* The object header flag that is mirrored from the related object. */

/* Make an attached object's animation, position and sprite effects follow its parent
 * (RelatedObject1). */
void sync_from_related_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    BattleObject *parent = obj->RelatedObject1Ptr;

    /* Same animation as the parent, shifted from base Param2 to base Param1. */
    u32 anim = parent->CurAnim;
    anim -= obj->Param2;
    anim += obj->Param1;
    obj->CurAnim = anim;

    /* Copy the parent's X, Y and Z. */
    parent = obj->RelatedObject1Ptr;
    u32 x = parent->XCoord;
    u32 y = parent->YCoord;
    u32 z = parent->ZCoord;
    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;

    /* Lower both Y and Z by Param3 pixels. */
    u32 drop = obj->Param3;
    obj->Y16 -= drop;
    obj->Z16 -= drop;

    /* Take over one object flag from the parent, keeping the others. */
    parent = obj->RelatedObject1Ptr;
    u32 own_flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 parent_flag = parent->Flags & OBJECT_FLAG_VISIBLE;
    obj->Flags = own_flags | parent_flag;

    /* Mirror the parent's sprite palette, color shader and render effects. */
    u32 palette = sprite_palette_of_object((ObjectHeader *)obj->RelatedObject1Ptr);
    set_sprite_palette(palette, header);

    u32 shader = get_sprite_color_shader(obj->RelatedObject1Ptr);
    set_color_shader(shader, header);

    u32 final_palette = sprite_palette_of((ObjectHeader *)obj->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette(header, final_palette);

    SpriteFlagMosaic render = read_sprite_flag10_and_mosaic_high((ObjectHeader *)obj->RelatedObject1Ptr);
    apply_mosaic(render.mosaic_high, render.sprite_flag10, header);

    MosaicScalingResult scaling = get_mosaic_scaling_params((ObjectHeader *)obj->RelatedObject1Ptr);
    sprite_set_alpha(scaling.scalingParam, scaling.spriteFlags, header);
}

/* sprite_syncFromRelatedObject(r5 = battle object) */
Next sprite_syncFromRelatedObject(void) {
    sync_from_related_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj26 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { SPAWN_OBJ26_INDEX = 0x26 };

/* Spawn type-1 battle object 0x26 on panel (panelX, panelY), linked to `related`
 * and facing the same way as `owner`.
 * panelY, related and z also reach the spawner as the new object's x, y and z.
 * Returns the new object, or 0 if none could be spawned. */
u32 spawn_obj26(u32 panelX, u32 panelY, BattleObject *related, u32 z, u32 params, BattleObject *owner) {
    SpawnedBattleObject spawned = spawn_type1(SPAWN_OBJ26_INDEX, panelY, (uintptr_t)related, z, params);

    if (spawned.object != NULL) {
        BattleObject *obj = spawned.object;

        obj->PanelX = panelX;
        obj->PanelY = panelY;
        obj->RelatedObject1Ptr = related;
        obj->DamageAndStaminaDamageCounterDisabler = 0;
        obj->AllianceAndDirectionFlip = owner->AllianceAndDirectionFlip;
        obj->Flags |= OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return (uintptr_t)spawned.object;
}

/* battle_spawnObj26(r0 = panel X, r1 = panel Y, r2 = related object, r3 = z,
 *                   r4 = params, r5 = owner object) -> r0 = new object or 0; r5 kept */
Next battle_spawnObj26(void) {
    u32 owner = R5;
    R0 = spawn_obj26(R0, R1, G(BattleObject, R2), R3, R4, G(BattleObject, owner));
    R5 = owner; /* the spawner leaves the new object in r5 */
    RETURN_TO_CALLER();
}

/* ── setBytes10And11IfNotNull_80BFF28 ── */
/*
 * setBytes10And11IfNotNull_80BFF28: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080BFF28-080BFF34 THUMB, bn6f asm31.s:18897). Contract: inputs r0 r1 lr; outputs nz r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80BFF28_typed) */
static Next L_setBytes10And11IfNotNull_80BFF28(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080BFF28: tst r0, r0 */
    nz = r0 & r0;
    /* 080BFF2A: beq locret_80BFF32 */
    if (COND_EQ) {
        goto L_080BFF32;
    }
    /* 080BFF2C: strb r1, [r0,#0x10] */
    ST8(r0 + 0x10, r1);
    /* 080BFF2E: mov r1, #0xff */
    r1 = 0xFF;
    nz = r1;
    /* 080BFF30: strb r1, [r0,#0x11] */
    ST8(r0 + 0x11, r1);
L_080BFF32:;
    /* 080BFF32: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80BFF28_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_setBytes10And11IfNotNull_80BFF28);
    LR = return_address;
}

/*
 * setBytes10And11IfNotNull_80BFF28(r0 = a0, r1 = a1) -> nothing. The other results its contract lists (nz r1) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setBytes10And11IfNotNull_80BFF28(void) {
    sub_80BFF28_typed(R0, R1);
    return DONE;
}

/* ── object_markInactive ── */
/*
 * object_markInactive: Null-safely writes 0xFF to an object/task's byte at +0x11, used by a caller to
 * deactivate three object pointers held in a struct
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080BFF34-080BFF3E
 * THUMB, bn6f asm31.s:18912). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_markInactive_typed) */
static Next L_object_markInactive(void) {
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
    /* 080BFF34: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080BFF3C;
    }
    /* 080BFF36: beq locret_80BFF3C */
    /* 080BFF38: mov r1, #0xff */
    r1 = 0xFF;
    /* 080BFF3A: strb r1, [r0,#0x11] */
    ST8(r0 + 0x11, r1);
L_080BFF3C:;
    /* 080BFF3C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void object_markInactive_typed(u32 object_task_pointer) {
    R0 = object_task_pointer;
    u32 return_address = LR;
    run(L_object_markInactive);
    LR = return_address;
}

/*
 * object_markInactive(r0 = object_task_pointer) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next object_markInactive(void) {
    object_markInactive_typed(R0);
    return DONE;
}

/* ── sprite_updateFlipFromDirection ── */
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    FLIP_BITS_MASK = 0x30 /* the sprite's two flip bits, left behind by sprite_setFlip */
};

/* What the flip update leaves for its caller. */

/* Face the object's sprite according to its side of the field and its direction flip.
 * Does nothing for a null object: the values passed in are then returned unchanged. */
UpdateFlipResult update_flip_from_direction(BattleObject *object, u32 object_addr, u32 frame, u32 flip, u32 sprite,
                                            bool carry, bool overflow) {
    if (object_addr == 0) {
        return (UpdateFlipResult){0, frame, flip, sprite, 0, carry, overflow};
    }

    u32 flip_mode = object->Alliance ^ object->DirectionFlip ^ 1;
    SpriteFlipResult applied = set_sprite_flip_sprite_setFlip(flip_mode, object_addr);

    return (UpdateFlipResult){FLIP_BITS_MASK, applied.frame, applied.flip,    applied.sprite,
                              applied.frame,  applied.carry, applied.overflow};
}

/* sprite_updateFlipFromDirection: the battle object or null */
Next sprite_updateFlipFromDirection(void) {
    UpdateFlipResult r = update_flip_from_direction(G(BattleObject, R0), R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── object_syncSpriteFlip ── */
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

/* Returned when the sprite's new frame is negative; the adapter turns it into N. */
static const u32 RESULT_NEGATIVE_FLAG_SET = 0x80000000u;

/* What syncing a sprite's flip leaves for the caller. */
typedef struct {
    u32 status; /* value the zero/negative flags follow */
    bool carry;
    bool overflow;
} SpriteFlipSync;

/* Copy a battle object's facing direction onto its sprite. A null object is ignored
 * and the values passed in are handed back unchanged. */
static SpriteFlipSync apply_object_facing(BattleObject *obj, u32 object, bool carry, bool overflow) {
    SpriteFlipSync sync = {0, carry, overflow};
    if (object == 0) {
        return sync;
    }

    u32 facing = read_object_flip(obj).flipped;
    SpriteFlipResult result = set_sprite_flip_sprite_setFlip(facing, object);

    sync.status = result.frame;
    sync.carry = result.carry;
    sync.overflow = result.overflow;
    return sync;
}

/* Sync a battle object's sprite flip for other game code. */
u32 sync_sprite_flip(BattleObject *object) {
    u32 status = apply_object_facing(object, (uintptr_t)object, false, false).status;

    if ((s32)status < 0) {
        return RESULT_NEGATIVE_FLAG_SET;
    }
    return status != 0;
}

/* object_syncSpriteFlip(r0 = battle object or 0) */
Next object_syncSpriteFlip(void) {
    SpriteFlipSync sync = apply_object_facing(G(BattleObject, R0), R0, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = sync.carry, cpu.v = sync.overflow;
    RETURN_TO_CALLER();
}
