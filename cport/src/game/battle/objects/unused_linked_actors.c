/*
 * battle/objects/unused_linked_actors.c
 * UNSURE: Four linked objects (type 1, 0x28 to 0x2b) with effects around a parent; most of the code never runs.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x28_80C0178 ── */
/* the handlers of off_80C018C (typed functions, called directly) */
void setup_object_sprite_enter_update(BattleObject *object);
void mirror_related_sprite_state(BattleObject *self);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Selectors of off_80C018C (a byte offset; the ROM words, in order: 0x080c0199, 0x080c01d9, 0x08003459). */
/* Per-frame update of a battle object: run the handler for its current state
 * (sprite setup/enter-update, mirror related sprite state, or free the object).
 * CurState is already a byte offset into the table (0, 4, 8). */
static void run_object_state_t1_0x28_80C0178(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        setup_object_sprite_enter_update(object);
        break;
    case CUR_STATE_UPDATE:
        mirror_related_sprite_state(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b580) */
        break;
    }
}

/* t1_0x28_80C0178(r5 = battle object) */
Next t1_0x28_80C0178(void) {
    run_object_state_t1_0x28_80C0178(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setupObjectSpriteEnterUpdate ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

u32 sprite_palette_of_object(ObjectHeader *object);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette_battle_setupObjectSpriteEnterUpdate(ObjectHeader *object) {
    return sprite_palette_of_object(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void mirror_related_sprite_state(BattleObject *self);

/* Object header flag bit cleared when the object enters its update state. */

/* Arguments to sprite_load for this object's sprite. */
#define SETUP_SPRITE_LOAD_MODE 0x80
#define SETUP_SPRITE_CATEGORY  0x08
#define SETUP_SPRITE_INDEX     0x0A

#define SETUP_SPRITE_ANIMATION 0x0F

/* First-frame setup of a battle object: load its sprite (no shadow, palette
 * taken from the related object), start its animation, switch to the update
 * state and mirror the related object's sprite state. */
void setup_object_sprite_enter_update(BattleObject *object) {
    object->Flags &= ~OBJECT_FLAG_VISIBLE; /* Object header flag bit cleared when the object enters its update state */

    ObjectHeader *header = (ObjectHeader *)object;
    load_object_sprite_sprite_load(SETUP_SPRITE_LOAD_MODE, SETUP_SPRITE_CATEGORY, SETUP_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    u32 palette = call_sprite_getPalette_battle_setupObjectSpriteEnterUpdate((ObjectHeader *)object->RelatedObject1Ptr);
    set_sprite_palette(palette, header);

    set_sprite_animation_sprite_setAnimation(header, SETUP_SPRITE_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    mirror_related_sprite_state(object);
}

/* battle_setupObjectSpriteEnterUpdate(r5 = battle object) */
Next battle_setupObjectSpriteEnterUpdate(void) {
    u32 saved_r7 = R7;
    setup_object_sprite_enter_update(G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_mirrorRelatedSpriteState_80C01D8 ── */
/* the handlers of off_80C0234 (typed functions, called directly) */
u32 clear_display_and_anim(BattleObject *object, BattleObject *object_addr);
void play_one_shot_anim_state(BattleObject *object, u32 sound_arg);
/* typed functions of the game functions it calls */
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

/* Selectors of off_80C0234 (a byte offset into the handler table). */
enum {
    RUN_OBJECT_CLEAR_DISPLAY_AND_ANIM = 0,
    RUN_BATTLE_PLAY_ONE_SHOT_ANIM_STATE = 4,
};

/* Make object `self` copy the sprite appearance of its related object
 * (visibility bit, shader, palette, render info, flip, mosaic/alpha),
 * then run the handler for its current action. */
void mirror_related_sprite_state(BattleObject *self) {
    BattleObject *related = self->RelatedObject1Ptr;
    u32 own_flags = self->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 related_bit = related->Flags & OBJECT_FLAG_VISIBLE;
    self->Flags = own_flags | related_bit;

    u32 shader = get_sprite_color_shader(self->RelatedObject1Ptr);
    set_color_shader(shader, (ObjectHeader *)self);

    u32 palette = sprite_palette_of((ObjectHeader *)self->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)self, palette);

    SpriteFlagMosaic info = read_sprite_flag10_and_mosaic_high((ObjectHeader *)self->RelatedObject1Ptr);
    apply_mosaic(info.mosaic_high, info.sprite_flag10, (ObjectHeader *)self);

    related = self->RelatedObject1Ptr;
    self->DirectionFlip = related->DirectionFlip;
    u32 flip = read_object_flip(self).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)self);

    MosaicScalingResult mosaic = get_mosaic_scaling_params((ObjectHeader *)self->RelatedObject1Ptr);
    sprite_set_alpha(mosaic.scalingParam, mosaic.spriteFlags, (ObjectHeader *)self);

    /* CurAction is a byte offset into the handler table:
     * object_clearDisplayAndAnim or battle_playOneShotAnimState */
    u32 action = self->CurAction;
    switch (action) {
    case RUN_OBJECT_CLEAR_DISPLAY_AND_ANIM:
        clear_display_and_anim(self, self);
        break;
    case RUN_BATTLE_PLAY_ONE_SHOT_ANIM_STATE:
        play_one_shot_anim_state(self, 0);
        break;
    default: /* out of domain: not an entry of the two-handler table */
        break;
    }
}

Next battleObject_mirrorRelatedSpriteState_80C01D8(void) {
    u32 saved_r5 = R5;
    mirror_related_sprite_state(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_clearDisplayAndAnim ── */
u32 check_related_object_alive(BattleObject *object_addr);
void sync_to_related_object_and_rise(BattleObject *object_addr);
void update_sprite_if_related_active(BattleObject *object);

/* Object header flag bit that makes the object get drawn. */

/* Hide a battle object and reset its animation. If its related object is still
 * alive, also re-sync to it and refresh the sprite.
 * object_addr is the same object, handed on to the callees.
 * Returns the object's address. */
u32 clear_display_and_anim(BattleObject *object, BattleObject *object_addr) {
    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurAnim = 0;

    if (check_related_object_alive(object_addr) != 0) {
        sync_to_related_object_and_rise(object_addr);
        update_sprite_if_related_active(object_addr);
    }
    return (uintptr_t)object_addr;
}

/* object_clearDisplayAndAnim(r5 = battle object) -> r5 */
Next object_clearDisplayAndAnim(void) {
    R5 = clear_display_and_anim(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_playOneShotAnimState ── */
u32 check_related_object_alive(BattleObject *object_addr);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_sprite_if_related_active(BattleObject *object);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    SOUND_ONE_SHOT_ANIM = 0x17B, /* sound effect played during the animation */
    ONE_SHOT_ANIM = 0x21,        /* animation this state plays once */
    PHASE_PLAYING = 4,
    SOUND_TICK = 2,
    FRAME_FLAG_ANIM_END = 0x80
};

/* Battle object state that plays its one-shot animation, with a sound effect on the
 * second tick, then returns the object to action 0, phase 0.
 * Does nothing if the related object is no longer alive.
 * sound_arg is the caller's value handed on to the sound effect. */
void play_one_shot_anim_state(BattleObject *object, u32 sound_arg) {
    if (check_related_object_alive(object) == 0) {
        return;
    }

    /* first tick: start the animation */
    if (object->CurPhase == 0) {
        object->CurPhase = PHASE_PLAYING;
        object->Timer = 0;
        object->CurAnim = ONE_SHOT_ANIM;
    }

    if (++object->Timer == SOUND_TICK) {
        play_sound_effect(SOUND_ONE_SHOT_ANIM, sound_arg);
    }

    update_sprite_if_related_active(object);

    /* once the animation has finished, go back to the idle action */
    if (read_sprite_frame_params((ObjectHeader *)object).attr_flags & FRAME_FLAG_ANIM_END) {
        object->Timer = 0;
        object->CurAction = 0;
        object->CurPhase = 0;
    }
}

/* battle_playOneShotAnimState(r5 = battle object, r2 = passed to the sound effect) -> r5 */
Next battle_playOneShotAnimState(void) {
    u32 object = R5;
    play_one_shot_anim_state(G(BattleObject, object), R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_spawnType28LinkedToParent ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

/* BattleObject type index passed to spawn_type1 */
#define SPAWNED_OBJECT_INDEX_object_spawnType28LinkedToParent 0x28

/* The spawn's result and the parent of the new child. The second word of the
 * spawn's leftovers is replaced by the copied alliance/facing when a child was made. */

/* Spawn a type 1 object (index 0x28) that belongs to `parent`: link it back
 * to the parent and give it the same alliance and facing direction. */
Type28ChildSpawn spawn_type28_child(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    Type28ChildSpawn result;
    BattleObject *child;

    result.outcome = spawn_type1(SPAWNED_OBJECT_INDEX_object_spawnType28LinkedToParent, x, y, z, params);
    result.parent = parent;

    child = result.outcome.object;
    if (child != NULL) {
        child->RelatedObject1Ptr = parent;
        result.outcome.list_head_or_slot_map = parent->AllianceAndDirectionFlip;
        child->AllianceAndDirectionFlip = result.outcome.list_head_or_slot_map;
    }
    return result;
}

/* object_spawnType28LinkedToParent(r1 = x, r2 = y, r3 = z, r4 = params, r5 = parent)
 * -> r0 = child (flags set from it), r5 = parent */
Next object_spawnType28LinkedToParent(void) {
    Type28ChildSpawn spawn = spawn_type28_child(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)spawn.outcome.object;
    R3 = spawn.outcome.z_or_pool_end;
    R5 = (u32)(uintptr_t)spawn.parent;
    RETURN_TO_CALLER();
}

/* ── setWord8To8IfNonNullSaveRegs_80C02BE ── */
/*
 * setWord8To8IfNonNullSaveRegs_80C02BE: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C02BE-080C02CA
 * THUMB, bn6f asm31.s:19487). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C02BE_typed) */
static Next L_setWord8To8IfNonNullSaveRegs_80C02BE(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 080C02BE: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 080C02C0: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080C02C8;
    }
    /* 080C02C2: beq locret_80C02C8 */
    /* 080C02C4: mov r1, #8 */
    r1 = 8;
    /* 080C02C6: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
L_080C02C8:;
    /* 080C02C8: pop {r4-r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80C02BE_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setWord8To8IfNonNullSaveRegs_80C02BE);
    LR = return_address;
}

/*
 * setWord8To8IfNonNullSaveRegs_80C02BE(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setWord8To8IfNonNullSaveRegs_80C02BE(void) {
    sub_80C02BE_typed(R0);
    return DONE;
}

/* ── sub_80C02CA ── */
/* Object state bytes: the action number and the step (phase) within that action */
/* action: switch to action 4 */
#define OBJECT_ACTION_4 4

/* Switch an object to action 4, starting at its first phase. A null object is ignored.
 * Returns 0 after the writes, or value_if_null when the object is null (the result is left unchanged). */
u32 set_object_action_4(BattleObject *object, u32 value_if_null) {
    if (object == NULL) {
        return value_if_null;
    }

    object->CurAction = OBJECT_ACTION_4;
    object->CurPhase = 0; /* first phase of the action */
    return 0;
}

Next sub_80C02CA(void) {
    set_object_action_4(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── object_syncRelatedFieldsAndRise ── */
/* The object's 16.16 fixed-point position: three consecutive words starting at
 * the X member. Layout as this function uses it. */
typedef struct {
    u32 X;
    u32 Y;
    u32 Z;
} ObjectPosition;

/* Snap this object to its related object's position, then nudge the integer
 * (pixel) halves of Y and Z up by one. */
void sync_to_related_object_and_rise(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    ObjectPosition *source = (ObjectPosition *)&related->X;
    ObjectPosition *destination = (ObjectPosition *)&object->X;

    /* Read the whole position before writing any of it. */
    u32 x = source->X;
    u32 y = source->Y;
    u32 z = source->Z;
    destination->X = x;
    destination->Y = y;
    destination->Z = z;

    u16 y_pixels = object->Y16;
    u16 z_pixels = object->Z16;
    object->Y16 = y_pixels + 1;
    object->Z16 = z_pixels + 1;
}

/* object_syncRelatedFieldsAndRise(r5 = battle object) -> r5 unchanged */
Next object_syncRelatedFieldsAndRise(void) {
    sync_to_related_object_and_rise(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteIfRelatedActive_80C02F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battleObject_updateSpriteIfRelatedActive_80C02F8(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);

/* Collision ObjectFlags1 bits on the related object that stop the sprite update */
#define SPRITE_UPDATE_BLOCKING_FLAGS 0x80110C00

/* Update this object's sprite, but only while the battle is running and its related object is still
 * active (has HP and none of the blocking flags). */
void update_sprite_if_related_active(BattleObject *object) {
    if (!call_battle_isPaused_battleObject_updateSpriteIfRelatedActive_80C02F8()) {
        return;
    }

    BattleObject *related = object->RelatedObject1Ptr;
    if (related->HP == 0) {
        return;
    }

    CollisionData *collision = related->CollisionDataPtr;
    if (collision->ObjectFlags1 & SPRITE_UPDATE_BLOCKING_FLAGS) {
        return;
    }

    /* the two kept values only come back in the result, which is not used here */
    update_battle_object_sprite_UpdateBattleObjectSprite(object, 0, 0);
}

/* battleObject_updateSpriteIfRelatedActive_80C02F8(r5 = battle object) */
Next battleObject_updateSpriteIfRelatedActive_80C02F8(void) {
    update_sprite_if_related_active(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_checkRelatedObjectAlive ── */
/* State word written when the related object has died: CurState = 8, with
 * CurAction, CurPhase and PhaseInitialized all cleared. */

/* If this object's first related object has run out of HP, move this object
 * to state 8. Returns the related object's remaining HP (0 = dead). */
u32 check_related_object_alive(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    u32 related_hp = related->HP;

    if (related_hp == 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return related_hp;
}

/* battle_checkRelatedObjectAlive(r5 = battle object) -> r0 = related object's HP */
Next battle_checkRelatedObjectAlive(void) {
    R0 = check_related_object_alive(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t1_0x29_80C0334 ── */
/*
 * t1_0x29_80C0334: Per-state dispatcher for a battle object: initializes it, runs its per-frame logic, then
 * frees it. It also ticks the sprite animation after every call.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C0334-080C0358 THUMB, bn6f asm31.s:19583). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t1_0x29_80C0334_typed) */
static Next L_t1_0x29_80C0334(void) {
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
L_080C0334:;
    /* 080C0334: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C0336: ldr r1, off_80C0348 // =off_80C034C */
    r1 = A_off_80C034C;
    /* 080C0338: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080C033A: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080C033C: mov lr, pc */
    lr = 0x80C0340;
    /* 080C033E: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80C0340, 0)) {
            RET_MISMATCH(0x80C0340);
        }
    }
    /* 080C0340: bl object_updateSprite */
    {
        SYNC_SNAP(R5) LR = (u32)0x80C0344 | 1u;
        CALL_LEAF(object_updateSprite, 0x80C0344);
        SYNC_CHECK(0x80C0344, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80C0344);
    }
    /* 080C0344: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t1_0x29_80C0334_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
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
    run(L_t1_0x29_80C0334);
    LR = return_address;
    return R0;
}

/*
 * t1_0x29_80C0334(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t1_0x29_80C0334(void) {
    R0 = t1_0x29_80C0334_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── init_battleObject ── */
/*
 * init_battleObject: Initializes a battle object: recomputes pixel coords from grid, sets
 * animation/palette/shader/flip from Param1/RelatedObject1Ptr/Param3, enables shadow, clears flip marker, sets
 * Flags bit 1, writes CUR_STATE_UPDATE, and sets CurAction=4 when Param2==0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C0358-080C03AE THUMB, bn6f asm31.s:19606). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is init_battleObject_typed) */
static Next L_init_battleObject(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C0358:;
    /* 080C0358: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 080C035A: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80C035E | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80C035E);
        SYNC_CHECK(0x80C035E, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C035E);
    }
    /* 080C035E: mov r0, #0x80 */
    r0 = 0x80;
    /* 080C0360: mov r1, #8 */
    r1 = 8;
    /* 080C0362: mov r2, #0x13 */
    r2 = 0x13;
    /* 080C0364: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80C0368 | 1u;
        CALL_LEAF(sprite_load, 0x80C0368);
        SYNC_CHECK(0x80C0368, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80C0368);
    }
    /* 080C0368: ldrb r0, [r5,#oBattleObject_Param1] */
    r0 = LD8(r5 + oBattleObject_Param1);
    /* 080C036A: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080C036C: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x80C0370 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x80C0370);
        SYNC_CHECK(0x80C0370, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C0370);
    }
    /* 080C0370: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80C0374 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80C0374);
        SYNC_CHECK(0x80C0374, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80C0374);
    }
    /* 080C0374: bl sprite_hasShadow */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80C0378 | 1u;
        CALL_LEAF(sprite_hasShadow, 0x80C0378);
        SYNC_CHECK(0x80C0378, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C0378);
    }
    /* 080C0378: bl sprite_setField0x3Bit5 */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80C037C | 1u;
        CALL_LEAF(sprite_setField0x3Bit5, 0x80C037C);
        SYNC_CHECK(0x80C037C, R2, R4, R5, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80C037C);
    }
    /* 080C037C: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C037E: bl sprite_getPalette */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x80C0382 | 1u;
        CALL_LEAF(sprite_getPalette, 0x80C0382);
        SYNC_CHECK(0x80C0382, R1, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80C0382);
    }
    /* 080C0382: bl sprite_setPalette // (int pallete) -> void */
    {
        SYNC_SNAP(R0, R1, R2, R4, R5, R7) LR = (u32)0x80C0386 | 1u;
        CALL_LEAF(sprite_setPalette, 0x80C0386);
        SYNC_CHECK(0x80C0386, R0, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C0386);
    }
    /* 080C0386: ldr r0, [r5,#oBattleObject_ExtraVars] */
    r0 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080C0388: bl sprite_setColorShader */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x80C038C | 1u;
        CALL_LEAF(sprite_setColorShader, 0x80C038C);
        SYNC_CHECK(0x80C038C, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C038C);
    }
    /* 080C038C: ldrb r0, [r5,#oBattleObject_Param3] */
    r0 = LD8(r5 + oBattleObject_Param3);
    /* 080C038E: bl sprite_setFlip */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80C0392 | 1u;
        CALL_LEAF(sprite_setFlip, 0x80C0392);
        SYNC_CHECK(0x80C0392, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80C0392);
    }
    /* 080C0392: mov r0, #2 */
    r0 = 2;
    /* 080C0394: strb r0, [r5,#oBattleObject_Param3] */
    ST8(r5 + oBattleObject_Param3, r0);
    /* 080C0396: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C0398: mov r1, #2 */
    r1 = 2;
    /* 080C039A: orr r0, r1 */
    r0 = r0 | r1;
    /* 080C039C: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080C039E: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    /* 080C03A0: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080C03A2: ldrb r0, [r5,#oBattleObject_Param2] */
    r0 = LD8(r5 + oBattleObject_Param2);
    /* 080C03A4: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080C03A6: bne locret_80C03AC */
    if (COND_NE) {
        goto L_080C03AC;
    }
    /* 080C03A8: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080C03AA: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
L_080C03AC:;
    /* 080C03AC: pop {r4,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 init_battleObject_typed(u32 object_ptr) {
    R5 = object_ptr;
    u32 return_address = LR;
    run(L_init_battleObject);
    LR = return_address;
    return R0;
}

/*
 * init_battleObject(r5 = object_ptr) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r7 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next init_battleObject(void) {
    R0 = init_battleObject_typed(R5);
    return DONE;
}

/* ── battleObject_runActionUnlessTimeStop_80C03AE ── */
/*
 * battleObject_runActionUnlessTimeStop_80C03AE: Proposed name: battleObject_dispatchActionUnlessTimeStop_80C03AE. Runs the current action
 * handler of a battle object through a jump table, but skips it when the object is on the ground and a time
 * stop is active.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C03AE-080C03D4 THUMB, bn6f asm31.s:19646). Contract: inputs r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr;
 * outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C03AE_typed) */
static Next L_battleObject_runActionUnlessTimeStop_80C03AE(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C03AE:;
    /* 080C03AE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C03B0: ldr r0, [r5,#oBattleObject_ZVelocity] */
    r0 = LD32(r5 + oBattleObject_ZVelocity);
    /* 080C03B2: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080C03B4: bne loc_80C03BC */
    if (COND_NE) {
        goto L_080C03BC;
    }
    /* 080C03B6: bl battle_isTimeStop */
    {
        SYNC_SNAP(R5) LR = (u32)0x80C03BA | 1u;
        CALL_LEAF(battle_isTimeStop, 0x80C03BA);
        SYNC_CHECK(0x80C03BA, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x80C03BA);
    }
    /* 080C03BA: bne locret_80C03C6 */
    if (COND_NE) {
        goto L_080C03C6;
    }
L_080C03BC:;
    /* 080C03BC: ldr r1, off_80C03C8 // =off_80C03CC */
    r1 = A_off_80C03CC;
    /* 080C03BE: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080C03C0: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080C03C2: mov lr, pc */
    lr = 0x80C03C6;
    /* 080C03C4: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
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
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80C03C6, 0)) {
            RET_MISMATCH(0x80C03C6);
        }
    }
L_080C03C6:;
    /* 080C03C6: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80C03AE_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battleObject_runActionUnlessTimeStop_80C03AE);
    LR = return_address;
    return R0;
}

/*
 * battleObject_runActionUnlessTimeStop_80C03AE(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) ->
 * r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_runActionUnlessTimeStop_80C03AE(void) {
    R0 = sub_80C03AE_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── battle_objectBlinkTimerTick ── */
/* Blink-timer tick for a battle object. The blink bit in the object flags is
 * always set. Param3 counts down the blink phase: when it reaches zero it
 * reloads to 3 and clears the blink bit. Param2 counts down the blink
 * duration: when it reaches zero, the object switches to action 4 and its
 * phase is reset. */
#define BLINK_FLAG_BIT    0x02
#define BLINK_PHASE_TICKS 3
#define BLINK_ACTION_DONE 4

static void tick_blink_timer(Rec_tick_blink_timer_obj *obj) {
    /* Keep the blink bit set while the timer runs. */
    obj->Flags = obj->Flags | BLINK_FLAG_BIT;

    /* Advance the blink phase; on wrap, reset it and clear the blink bit. */
    if (--obj->Param3 == 0) {
        obj->Param3 = BLINK_PHASE_TICKS;
        obj->Flags = obj->Flags & ~BLINK_FLAG_BIT;
    }

    /* Count down the blink duration; when it ends, move to the done action. */
    u32 before = obj->Param2;
    u32 remaining = before - 1;
    obj->Param2 = remaining;
    if (remaining == 0) {
        obj->CurAction = BLINK_ACTION_DONE;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battle_objectBlinkTimerTick(void) {
    tick_blink_timer(G(Rec_tick_blink_timer_obj, (u32)R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_moveFlickerUntilTimerEnds_80C0404 ── */
/*
 * battleObject_moveFlickerUntilTimerEnds_80C0404: Proposed name: battleObject_stepVelocityAndExpireTimer_80C0404. Advances a battle object by its
 * X, Y and Z velocities each frame, cycles a flag and a counter, and sends the object to the destroy state when
 * its timer runs out.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C0404-080C0448 THUMB, bn6f asm31.s:19705). Contract: inputs r5 lr; outputs nz c v r0 r1 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C0404_typed) */
static Next L_battleObject_moveFlickerUntilTimerEnds_80C0404(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C0404:;
    /* 080C0404: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 080C0406: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C0408: mov r1, #2 */
    r1 = 2;
    /* 080C040A: orr r0, r1 */
    r0 = r0 | r1;
    /* 080C040C: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080C040E: ldrb r0, [r5,#oBattleObject_Param3] */
    r0 = LD8(r5 + oBattleObject_Param3);
    /* 080C0410: sub r0, #1 */
    r0 = r0 - 1;
    nz = r0;
    /* 080C0412: strb r0, [r5,#oBattleObject_Param3] */
    ST8(r5 + oBattleObject_Param3, r0);
    /* 080C0414: bne loc_80C0422 */
    if (COND_NE) {
        goto L_080C0422;
    }
    /* 080C0416: mov r0, #3 */
    r0 = 3;
    /* 080C0418: strb r0, [r5,#oBattleObject_Param3] */
    ST8(r5 + oBattleObject_Param3, r0);
    /* 080C041A: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C041C: mov r1, #2 */
    r1 = 2;
    /* 080C041E: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080C0420: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
L_080C0422:;
    /* 080C0422: ldr r1, [r5,#oBattleObject_XVelocity] */
    r1 = LD32(r5 + oBattleObject_XVelocity);
    /* 080C0424: ldr r0, [r5,#oBattleObject_X] */
    r0 = LD32(r5 + oBattleObject_X);
    /* 080C0426: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080C0428: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080C042A: ldr r1, [r5,#oBattleObject_YVelocity] */
    r1 = LD32(r5 + oBattleObject_YVelocity);
    /* 080C042C: ldr r0, [r5,#oBattleObject_YFraction] */
    r0 = LD32(r5 + oBattleObject_YFraction);
    /* 080C042E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080C0430: str r0, [r5,#oBattleObject_YFraction] */
    ST32(r5 + oBattleObject_YFraction, r0);
    /* 080C0432: ldr r0, [r5,#oBattleObject_Z] */
    r0 = LD32(r5 + oBattleObject_Z);
    /* 080C0434: ldr r1, [r5,#oBattleObject_ZVelocity] */
    r1 = LD32(r5 + oBattleObject_ZVelocity);
    /* 080C0436: sub r0, r0, r1 */
    r0 = r0 - r1;
    /* 080C0438: str r0, [r5,#oBattleObject_Z] */
    ST32(r5 + oBattleObject_Z, r0);
    /* 080C043A: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C043C: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080C043E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C0440: bne locret_80C0446 */
    if (COND_NE) {
        goto L_080C0446;
    }
    /* 080C0442: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080C0444: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080C0446:;
    /* 080C0446: pop {r6,r7,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80C0404_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_moveFlickerUntilTimerEnds_80C0404);
    LR = return_address;
    return R0;
}

/*
 * battleObject_moveFlickerUntilTimerEnds_80C0404(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r6 r7) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_moveFlickerUntilTimerEnds_80C0404(void) {
    R0 = sub_80C0404_typed(R5);
    return DONE;
}

/* ── object_spawnType29FromTemplate ── */
/*
 * object_spawnType29FromTemplate: Spawns battle object id 0x29 via object_spawnType1 and initialises it from
 * fields of a caller-provided template struct, returning the new object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C0448-080C047A
 * THUMB, bn6f asm31.s:19749). Contract: inputs r1 r2 r3 r4 r5 r6 r7 lr; outputs r0 r5.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_spawnType29FromTemplate_typed) */
static Next L_object_spawnType29FromTemplate(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080C0448: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C044A: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080C044C: mov r0, #0x29 */
    r0 = 0x29;
    /* 080C044E: bl object_spawnType1 // (obj_idx: u8, x: u32, y: u32, z: u32, params: u32) -> * BattleObject $r5 */
    {
        R0 = r0;
        SYNC_SNAP(R6, R7) LR = (u32)0x80C0452 | 1u;
        CALL_LEAF(object_spawnType1, 0x80C0452);
        SYNC_CHECK(0x80C0452, R6, R7);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80C0452);
    }
    /* 080C0452: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080C0454: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080C0456: beq locret_80C0478 */
    if (COND_EQ) {
        goto L_080C0478;
    }
    /* 080C0458: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
    /* 080C045A: ldrh r1, [r5,#0x16] */
    r1 = LD16(r5 + 0x16);
    /* 080C045C: strh r1, [r0,#0x16] */
    ST16(r0 + 0x16, r1);
    /* 080C045E: str r6, [r0,#0x60] */
    ST32(r0 + 0x60, r6);
    /* 080C0460: ldrh r1, [r5,#0x12] */
    r1 = LD16(r5 + 0x12);
    /* 080C0462: strh r1, [r0,#0x12] */
    ST16(r0 + 0x12, r1);
    /* 080C0464: ldr r1, [r7,#0x10] */
    r1 = LD32(r7 + 0x10);
    /* 080C0466: str r1, [r0,#0x20] */
    ST32(r0 + 0x20, r1);
    /* 080C0468: ldr r1, [r5,#0x40] */
    r1 = LD32(r5 + 0x40);
    /* 080C046A: str r1, [r0,#0x40] */
    ST32(r0 + 0x40, r1);
    /* 080C046C: ldr r1, [r5,#0x44] */
    r1 = LD32(r5 + 0x44);
    /* 080C046E: str r1, [r0,#0x44] */
    ST32(r0 + 0x44, r1);
    /* 080C0470: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080C0472: mov r2, #0x10 */
    r2 = 0x10;
    /* 080C0474: bic r1, r2 */
    r1 = r1 & ~r2;
    /* 080C0476: strb r1, [r0] */
    ST8(r0, r1);
L_080C0478:;
    /* 080C0478: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r2,
 * r3, r4, r5, r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_spawnType29FromTemplate_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 source_struct_ptr, u32 a6,
                                                u32 extra_values) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = source_struct_ptr;
    R6 = a6;
    R7 = extra_values;
    u32 return_address = LR;
    run(L_object_spawnType29FromTemplate);
    LR = return_address;
    return R0;
}

/*
 * object_spawnType29FromTemplate(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = source_struct_ptr, r6 = a6, r7 =
 * extra_values) -> r0. The other results its contract lists (r5) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_spawnType29FromTemplate(void) {
    R0 = object_spawnType29FromTemplate_typed(R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── object_spawnType29AndSetExtraFields_80C047A ── */
/*
 * object_spawnType29AndSetExtraFields_80C047A: Proposed name: battleObject_spawnType29LinkedChild_80C047A. Spawns a type 0x29 child object from
 * a template and copies a link value and a field from the current object into it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C047A-080C0498
 * THUMB, bn6f asm31.s:19780). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C047A_typed) */
static Next L_object_spawnType29AndSetExtraFields_80C047A(void) {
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
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR;
    /* 080C047A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C047C: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 080C047E: bl object_spawnType29FromTemplate */
    {
        SYNC_SNAP(R5) LR = (u32)0x80C0482 | 1u;
        CALL_LEAF(object_spawnType29FromTemplate, 0x80C0482);
        SYNC_CHECK(0x80C0482, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80C0482);
    }
    /* 080C0482: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 080C0484: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080C0496;
    }
    /* 080C0486: beq locret_80C0496 */
    /* 080C0488: str r1, [r0,#0x48] */
    ST32(r0 + 0x48, r1);
    /* 080C048A: ldr r1, [r5,#0x3c] */
    r1 = LD32(r5 + 0x3C);
    /* 080C048C: str r1, [r0,#0x3c] */
    ST32(r0 + 0x3C, r1);
    /* 080C048E: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080C0490: mov r2, #0x10 */
    r2 = 0x10;
    /* 080C0492: orr r1, r2 */
    r1 = r1 | r2;
    /* 080C0494: strb r1, [r0] */
    ST8(r0, r1);
L_080C0496:;
    /* 080C0496: pop {pc} */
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
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80C047A_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_object_spawnType29AndSetExtraFields_80C047A);
    LR = return_address;
}

/*
 * object_spawnType29AndSetExtraFields_80C047A(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next object_spawnType29AndSetExtraFields_80C047A(void) {
    sub_80C047A_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── writeWord8At8IfNonNull_80C0498 ── */
/*
 * writeWord8At8IfNonNull_80C0498: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C0498-080C04A2
 * THUMB, bn6f asm31.s:19801). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C0498_typed) */
static Next L_writeWord8At8IfNonNull_80C0498(void) {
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
    /* 080C0498: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080C04A0;
    }
    /* 080C049A: beq locret_80C04A0 */
    /* 080C049C: mov r1, #8 */
    r1 = 8;
    /* 080C049E: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
L_080C04A0:;
    /* 080C04A0: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80C0498_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_writeWord8At8IfNonNull_80C0498);
    LR = return_address;
}

/*
 * writeWord8At8IfNonNull_80C0498(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next writeWord8At8IfNonNull_80C0498(void) {
    sub_80C0498_typed(R0);
    return DONE;
}

/* ── setByte11ToFFIfNonNull_80C04A2 ── */
/*
 * setByte11ToFFIfNonNull_80C04A2: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C04A2-080C04AC
 * THUMB, bn6f asm31.s:19813). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C04A2_typed) */
static Next L_setByte11ToFFIfNonNull_80C04A2(void) {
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
    /* 080C04A2: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080C04AA;
    }
    /* 080C04A4: beq locret_80C04AA */
    /* 080C04A6: mov r1, #0xff */
    r1 = 0xFF;
    /* 080C04A8: strb r1, [r0,#0x11] */
    ST8(r0 + 0x11, r1);
L_080C04AA:;
    /* 080C04AA: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80C04A2_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setByte11ToFFIfNonNull_80C04A2);
    LR = return_address;
}

/*
 * setByte11ToFFIfNonNull_80C04A2(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setByte11ToFFIfNonNull_80C04A2(void) {
    sub_80C04A2_typed(R0);
    return DONE;
}

/* ── t1_0x2a_80C04AC ── */
/*
 * t1_0x2a_80C04AC: State dispatcher for a battle object. It picks a handler from the object's current state:
 * first state sets up the sprite and spawns its linked effect, middle state runs the object's action, last
 * state frees the object's memory slot.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C04AC-080C04CC THUMB, bn6f asm31.s:19825). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t1_0x2a_80C04AC_typed) */
static Next L_t1_0x2a_80C04AC(void) {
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
L_080C04AC:;
    /* 080C04AC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C04AE: ldr r1, off_80C04BC // =off_80C04C0 */
    r1 = A_off_80C04C0;
    /* 080C04B0: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080C04B2: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080C04B4: mov lr, pc */
    lr = 0x80C04B8;
    /* 080C04B6: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80C04B8, 0)) {
            RET_MISMATCH(0x80C04B8);
        }
    }
    /* 080C04B8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t1_0x2a_80C04AC_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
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
    run(L_t1_0x2a_80C04AC);
    LR = return_address;
    return R0;
}

/*
 * t1_0x2a_80C04AC(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t1_0x2a_80C04AC(void) {
    R0 = t1_0x2a_80C04AC_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_initSpriteAndSpawnEffect ── */
/*
 * battle_initSpriteAndSpawnEffect: Initializes a battle object's sprite (load 0x80/8/0xB, reset anims, toggle
 * shadow, set visible flag), plays sound 0x8C, spawns a linked effect via battle_dispatchSpawnHelperByKind_8010DF6(1, Param1, 1), and
 * transitions to the CUR_STATE_UPDATE handler battle_dispatchAction.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C04CC-080C0526 THUMB, bn6f asm31.s:19847). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initSpriteAndSpawnEffect_typed) */
static Next L_battle_initSpriteAndSpawnEffect(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_080C04CC:;
    /* 080C04CC: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 080C04CE: mov r1, #8 */
    r1 = 8;
    /* 080C04D0: mov r2, #0xb */
    r2 = 0xB;
    /* 080C04D2: mov r0, #0x80 */
    r0 = 0x80;
    /* 080C04D4: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80C04D8 | 1u;
        CALL_LEAF(sprite_load, 0x80C04D8);
        SYNC_CHECK(0x80C04D8, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C04D8);
    }
    /* 080C04D8: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80C04DC | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80C04DC);
        SYNC_CHECK(0x80C04DC, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80C04DC);
    }
    /* 080C04DC: bl sprite_hasShadow */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80C04E0 | 1u;
        CALL_LEAF(sprite_hasShadow, 0x80C04E0);
        SYNC_CHECK(0x80C04E0, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C04E0);
    }
    /* 080C04E0: bl sprite_removeShadow */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80C04E4 | 1u;
        CALL_LEAF(sprite_removeShadow, 0x80C04E4);
        SYNC_CHECK(0x80C04E4, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C04E4);
    }
    /* 080C04E4: mov r0, #0 */
    r0 = 0;
    /* 080C04E6: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080C04E8: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 080C04EA: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x80C04EE | 1u;
        CALL_LEAF(sprite_setAnimation, 0x80C04EE);
        SYNC_CHECK(0x80C04EE, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C04EE);
    }
    /* 080C04EE: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80C04F2 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80C04F2);
        SYNC_CHECK(0x80C04F2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C04F2);
    }
    /* 080C04F2: bl sprite_update */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80C04F6 | 1u;
        CALL_LEAF(sprite_update, 0x80C04F6);
        SYNC_CHECK(0x80C04F6, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80C04F6);
    }
    /* 080C04F6: mov r0, #0 */
    r0 = 0;
    /* 080C04F8: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x80C04FC | 1u;
        CALL_LEAF(sprite_setPalette, 0x80C04FC);
        SYNC_CHECK(0x80C04FC, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C04FC);
    }
    /* 080C04FC: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80C0500 | 1u;
        CALL_LEAF(object_getFlip, 0x80C0500);
        SYNC_CHECK(0x80C0500, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80C0500);
    }
    /* 080C0500: bl sprite_setFlip */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80C0504 | 1u;
        CALL_LEAF(sprite_setFlip, 0x80C0504);
        SYNC_CHECK(0x80C0504, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80C0504);
    }
    /* 080C0504: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C0506: mov r1, #2 */
    r1 = 2;
    /* 080C0508: orr r0, r1 */
    r0 = r0 | r1;
    /* 080C050A: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080C050C: mov r0, #0x8c */
    r0 = 0x8C;
    /* 080C050E: bl PlaySoundEffect */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80C0512 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80C0512);
        SYNC_CHECK(0x80C0512, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80C0512);
    }
    /* 080C0512: mov r0, #1 */
    r0 = 1;
    /* 080C0514: ldrb r1, [r5,#oBattleObject_Param1] */
    r1 = LD8(r5 + oBattleObject_Param1);
    /* 080C0516: mov r2, #1 */
    r2 = 1;
    /* 080C0518: bl battle_dispatchSpawnHelperByKind_8010DF6 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x80C051C | 1u;
        CALL_LEAF(battle_dispatchSpawnHelperByKind_8010DF6, 0x80C051C);
        r2 = R2;
        r4 = R4;
        r5 = R5;
        r7 = R7;
        lr = LR;
        RET_ASSERT(0x80C051C);
    }
    /* 080C051C: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    nz = r0;
    /* 080C051E: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080C0520: bl battle_dispatchAction */
    {
        cpu.nz = nz;
        LR = (u32)0x80C0524 | 1u;
        CALL_LEAF(battle_dispatchAction, 0x80C0524);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r5 = R5;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x80C0524);
    }
    /* 080C0524: pop {r4,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_initSpriteAndSpawnEffect_typed(u32 a4, u32 battle_object_pointer, u32 a6, u32 a7, u32 a8, u32 a9,
                                                 u32 a11, u32 a12) {
    R4 = a4;
    R5 = battle_object_pointer;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battle_initSpriteAndSpawnEffect);
    LR = return_address;
    return R0;
}

/*
 * battle_initSpriteAndSpawnEffect(r4 = a4, r5 = battle_object_pointer, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11
 * = a11, r12 = a12) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_initSpriteAndSpawnEffect(void) {
    R0 = battle_initSpriteAndSpawnEffect_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── battle_dispatchAction ── */
/*
 * battle_dispatchAction: Dispatches execution to the handler indexed by the battle object's current action ID
 * via the function table at off_80C0538.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C0526-080C0544 THUMB, bn6f asm31.s:19887). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_dispatchAction_typed) */
static Next L_battle_dispatchAction(void) {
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
L_080C0526:;
    /* 080C0526: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C0528: ldr r1, off_80C0534 // =off_80C0538 */
    r1 = A_off_80C0538;
    /* 080C052A: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080C052C: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080C052E: mov lr, pc */
    lr = 0x80C0532;
    /* 080C0530: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80C0532, 0)) {
            RET_MISMATCH(0x80C0532);
        }
    }
    /* 080C0532: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 battle_dispatchAction_typed(u32 a2, u32 a3, u32 a4, u32 battle_object_header, u32 a6, u32 a7, u32 a8, u32 a9,
                                       u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = battle_object_header;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battle_dispatchAction);
    LR = return_address;
    return R0;
}

/*
 * battle_dispatchAction(r2 = a2, r3 = a3, r4 = a4, r5 = battle_object_header, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_dispatchAction(void) {
    R0 = battle_dispatchAction_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battleObject_countdownDisplaceRelatedTick_80C0544 ── */
/*
 * battleObject_countdownDisplaceRelatedTick_80C0544: Proposed name:
 * battleObject_countdownDisplaceRelatedTick_80C0544. Runs a countdown for a battle object. On the first call it
 * sets the timer to 0x16 and marks the phase as initialised. Each frame it decrements the timer, calls
 * battle_displaceRelatedObjectByAngle with an angle and magnitude derived from the timer, and sets color shader
 * 0x2108. When the timer goes negative it sets the object's action to 4 and clears the phase.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C0544-080C0584 THUMB, bn6f asm31.s:19906). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_countdownDisplaceRelatedTick_80C0544_typed) */
static Next L_battleObject_countdownDisplaceRelatedTick_80C0544(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C0544:;
    /* 080C0544: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C0546: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080C0548: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080C0554;
    }
    /* 080C054A: bne loc_80C0554 */
    /* 080C054C: mov r0, #0x16 */
    r0 = 0x16;
    /* 080C054E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C0550: mov r0, #4 */
    r0 = 4;
    /* 080C0552: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080C0554:;
    /* 080C0554: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C0556: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080C0558: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C055A: bge loc_80C0566 */
    if (COND_GE) {
        goto L_080C0566;
    }
    /* 080C055C: mov r0, #4 */
    r0 = 4;
    /* 080C055E: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080C0560: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080C0562: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080C0564: b locret_80C057E */
    goto L_080C057E;
L_080C0566:;
    /* 080C0566: ldrh r1, [r5,#oBattleObject_Timer] */
    r1 = LD16(r5 + oBattleObject_Timer);
    /* 080C0568: lsl r0, r1, #2 */
    r0 = (r1 << 2);
    /* 080C056A: ldrh r1, [r5,#oBattleObject_Timer] */
    r1 = LD16(r5 + oBattleObject_Timer);
    /* 080C056C: mov r2, #0x70 */
    r2 = 0x70;
    /* 080C056E: mul r1, r2 */
    r1 = r1 * r2;
    /* 080C0570: mov r2, #0xff */
    r2 = 0xFF;
    /* 080C0572: and r1, r2 */
    r1 = r1 & r2;
    /* 080C0574: bl battle_displaceRelatedObjectByAngle */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80C0578 | 1u;
        CALL_LEAF(battle_displaceRelatedObjectByAngle, 0x80C0578);
        SYNC_CHECK(0x80C0578, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80C0578);
    }
    /* 080C0578: ldr r0, dword_80C0580 // =0x2108 */
    r0 = 0x2108;
    /* 080C057A: bl sprite_setColorShader */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5) LR = (u32)0x80C057E | 1u;
        CALL_LEAF(sprite_setColorShader, 0x80C057E);
        SYNC_CHECK(0x80C057E, R1, R2, R5);
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80C057E);
    }
L_080C057E:;
    /* 080C057E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_countdownDisplaceRelatedTick_80C0544_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_countdownDisplaceRelatedTick_80C0544);
    LR = return_address;
    return R0;
}

/*
 * battleObject_countdownDisplaceRelatedTick_80C0544(r5 = a5) -> r0. The other results its contract lists (nz c
 * v r1 r2 r3 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battleObject_countdownDisplaceRelatedTick_80C0544(void) {
    R0 = battleObject_countdownDisplaceRelatedTick_80C0544_typed(R5);
    return DONE;
}

/* ── object_updateBlinkTimed ── */
/*
 * object_updateBlinkTimed: Battle-object phase handler that counts down 30 frames while toggling
 * oObjectHeader_Flags bit 1 in a ~4-frame blink pattern; on expiry, sets CurAction=8 and clears
 * CurPhaseAndPhaseInitialized to advance to the next action.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C0584-080C05C6 THUMB, bn6f asm31.s:19948). Contract: inputs r5 lr; outputs nz c v r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_updateBlinkTimed_typed) */
static Next L_object_updateBlinkTimed(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C0584:;
    /* 080C0584: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C0586: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080C0588: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080C0594;
    }
    /* 080C058A: bne loc_80C0594 */
    /* 080C058C: mov r0, #0x1e */
    r0 = 0x1E;
    /* 080C058E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C0590: mov r0, #4 */
    r0 = 4;
    /* 080C0592: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080C0594:;
    /* 080C0594: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C0596: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080C0598: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C059A: bge loc_80C05AE */
    if (COND_GE) {
        goto L_080C05AE;
    }
    /* 080C059C: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C059E: mov r1, #2 */
    r1 = 2;
    /* 080C05A0: orr r0, r1 */
    r0 = r0 | r1;
    /* 080C05A2: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080C05A4: mov r0, #8 */
    r0 = 8;
    /* 080C05A6: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080C05A8: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080C05AA: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080C05AC: b locret_80C05C4 */
    goto L_080C05C4;
L_080C05AE:;
    /* 080C05AE: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C05B0: mov r1, #2 */
    r1 = 2;
    /* 080C05B2: orr r0, r1 */
    r0 = r0 | r1;
    /* 080C05B4: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080C05B6: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C05B8: lsr r0, r0, #2 */
    {
        u32 t = (r0 >> 2);
        c = ((r0 >> 1) & 1);
        r0 = t;
    }
    nz = r0;
    /* 080C05BA: bcc locret_80C05C4 */
    if (COND_CC) {
        goto L_080C05C4;
    }
    /* 080C05BC: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C05BE: mov r1, #2 */
    r1 = 2;
    /* 080C05C0: bic r0, r1 */
    r0 = r0 & ~r1;
    nz = r0;
    /* 080C05C2: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
L_080C05C4:;
    /* 080C05C4: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_updateBlinkTimed_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_object_updateBlinkTimed);
    LR = return_address;
    return R0;
}

/*
 * object_updateBlinkTimed(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next object_updateBlinkTimed(void) {
    R0 = object_updateBlinkTimed_typed(R5);
    return DONE;
}

/* ── battle_alphaFadeOutDestroy ── */
/*
 * battle_alphaFadeOutDestroy: Battle-object phase that alpha-fades an effect out, then disables alpha, clears a
 * header flag, calls battle_runObjectTeardownByNameID(1, Param1), and transitions the object to CUR_STATE_DESTROY.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C05C6-080C060A THUMB, bn6f asm31.s:19992). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_alphaFadeOutDestroy_typed) */
static Next L_battle_alphaFadeOutDestroy(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C05C6:;
    /* 080C05C6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C05C8: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080C05CA: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080C05DE;
    }
    /* 080C05CC: bne loc_80C05DE */
    /* 080C05CE: mov r0, #0 */
    r0 = 0;
    /* 080C05D0: mov r1, #0 */
    r1 = 0;
    /* 080C05D2: bl battle_displaceRelatedObjectByAngle */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80C05D6 | 1u;
        CALL_LEAF(battle_displaceRelatedObjectByAngle, 0x80C05D6);
        SYNC_CHECK(0x80C05D6, R5);
        lr = LR;
        RET_ASSERT(0x80C05D6);
    }
    /* 080C05D6: mov r0, #8 */
    r0 = 8;
    /* 080C05D8: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C05DA: mov r0, #4 */
    r0 = 4;
    /* 080C05DC: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080C05DE:;
    /* 080C05DE: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C05E0: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080C05E2: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C05E4: bge loc_80C0600 */
    if (COND_GE) {
        goto L_080C0600;
    }
    /* 080C05E6: bl sprite_disableAlpha */
    {
        SYNC_SNAP(R5) LR = (u32)0x80C05EA | 1u;
        CALL_LEAF(sprite_disableAlpha, 0x80C05EA);
        SYNC_CHECK(0x80C05EA, R5);
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80C05EA);
    }
    /* 080C05EA: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C05EC: mov r1, #2 */
    r1 = 2;
    /* 080C05EE: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080C05F0: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080C05F2: mov r0, #1 */
    r0 = 1;
    /* 080C05F4: ldrb r1, [r5,#oBattleObject_Param1] */
    r1 = LD8(r5 + oBattleObject_Param1);
    /* 080C05F6: bl battle_runObjectTeardownByNameID */
    {
        R0 = r0;
        R1 = r1;
        LR = (u32)0x80C05FA | 1u;
        CALL_LEAF(battle_runObjectTeardownByNameID, 0x80C05FA);
        r1 = R1;
        r5 = R5;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80C05FA);
    }
    /* 080C05FA: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080C05FC: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080C05FE: b locret_80C0608 */
    goto L_080C0608;
L_080C0600:;
    /* 080C0600: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C0602: add r0, r0, r0 */
    r0 = r0 + r0;
    /* 080C0604: bl sprite_setAlpha_8002c7a */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80C0608 | 1u;
        CALL_DIRECT(sprite_setAlpha_8002c7a);
        SYNC_CHECK(0x80C0608, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80C0608);
    }
L_080C0608:;
    /* 080C0608: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_alphaFadeOutDestroy_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_alphaFadeOutDestroy);
    LR = return_address;
    return R0;
}

/*
 * battle_alphaFadeOutDestroy(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next battle_alphaFadeOutDestroy(void) {
    R0 = battle_alphaFadeOutDestroy_typed(R5);
    return DONE;
}

/* ── battle_displaceRelatedObjectByAngle ── */
/*
 * battle_displaceRelatedObjectByAngle: Moves a battle object's attached/related object along a direction taken
 * from the trig tables by a caller-supplied magnitude, while drifting the owner's Y/Z up by 2 each call (used
 * for dash/charge motion effects).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C060A-080C063C THUMB, bn6f asm31.s:20034). Contract: inputs r0 r1 r5 lr; outputs r1 r2 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_displaceRelatedObjectByAngle_typed) */
static Next L_battle_displaceRelatedObjectByAngle(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 080C060A: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 080C060C: ldr r2, off_80C0654 // =math_cosTable */
    r2 = A_math_cosTable;
    /* 080C060E: add r3, r1, r1 */
    r3 = r1 + r1;
    /* 080C0610: ldrsh r6, [r2,r3] */
    r6 = LDS16(r2 + r3);
    /* 080C0612: mul r6, r0 */
    r6 = r6 * r0;
    /* 080C0614: lsl r6, r6, #8 */
    r6 = (r6 << 8);
    /* 080C0616: ldr r2, off_80C0658 // =math_sinTable */
    r2 = A_math_sinTable;
    /* 080C0618: ldrsh r7, [r2,r3] */
    r7 = LDS16(r2 + r3);
    /* 080C061A: mul r7, r0 */
    r7 = r7 * r0;
    /* 080C061C: lsl r7, r7, #8 */
    r7 = (r7 << 8);
    /* 080C061E: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C0620: add r0, #0x34 */
    r0 = r0 + 0x34;
    /* 080C0622: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080C0624: add r1, r1, r6 */
    r1 = r1 + r6;
    /* 080C0626: add r3, r3, r7 */
    r3 = r3 + r7;
    /* 080C0628: mov r0, #0x34 */
    r0 = 0x34;
    /* 080C062A: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080C062C: stmia r0!, {r1-r3} */
    {
        u32 a = r0;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        r0 = a + 12;
    }
    /* 080C062E: ldrh r0, [r5,#oBattleObject_Y16] */
    r0 = LD16(r5 + oBattleObject_Y16);
    /* 080C0630: add r0, #2 */
    r0 = r0 + 2;
    /* 080C0632: strh r0, [r5,#oBattleObject_Y16] */
    ST16(r5 + oBattleObject_Y16, r0);
    /* 080C0634: ldrh r0, [r5,#oBattleObject_Z16] */
    r0 = LD16(r5 + oBattleObject_Z16);
    /* 080C0636: add r0, #2 */
    r0 = r0 + 2;
    /* 080C0638: strh r0, [r5,#oBattleObject_Z16] */
    ST16(r5 + oBattleObject_Z16, r0);
    /* 080C063A: pop {r6,r7,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_displaceRelatedObjectByAngle_typed(u32 magnitude_fixed_point, u32 angle_index, u32 a5) {
    R0 = magnitude_fixed_point;
    R1 = angle_index;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_displaceRelatedObjectByAngle);
    LR = return_address;
}

/*
 * battle_displaceRelatedObjectByAngle(r0 = magnitude_fixed_point, r1 = angle_index, r5 = a5) -> nothing. The
 * other results its contract lists (r1 r2 r6 r7) stay in the guest registers as the lifted body leaves them.
 * The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_displaceRelatedObjectByAngle(void) {
    battle_displaceRelatedObjectByAngle_typed(R0, R1, R5);
    return DONE;
}

/* ── object_spawn2A ── */
/*
 * object_spawn2A: Wrapper that spawns battle object type 0x2A and self-links it before returning it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C063C-080C065C
 * THUMB, bn6f asm31.s:20066). Contract: inputs r1 r2 r3 r4 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_spawn2A_typed) */
static Next L_object_spawn2A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080C063C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C063E: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080C0640: mov r0, #0x2a */
    r0 = 0x2A;
    /* 080C0642: bl object_spawnType1 // (obj_idx: u8, x: u32, y: u32, z: u32, params: u32) -> * BattleObject $r5 */
    {
        R0 = r0;
        LR = (u32)0x80C0646 | 1u;
        CALL_LEAF(object_spawnType1, 0x80C0646);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80C0646);
    }
    /* 080C0646: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080C0648: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080C064A: beq locret_80C0652 */
    if (COND_EQ) {
        goto L_080C0652;
    }
    /* 080C064C: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
    /* 080C064E: ldrh r1, [r5,#0x16] */
    r1 = LD16(r5 + 0x16);
    /* 080C0650: strh r1, [r0,#0x16] */
    ST16(r0 + 0x16, r1);
L_080C0652:;
    /* 080C0652: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r2,
 * r3, r4, r5, and LR is kept as GUEST_CALL keeps it
 */
static void object_spawn2A_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    u32 return_address = LR;
    run(L_object_spawn2A);
    LR = return_address;
}

/*
 * object_spawn2A(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next object_spawn2A(void) {
    object_spawn2A_typed(R1, R2, R3, R4, R5);
    return DONE;
}

/* ── t1_0x2b_80C065C ── */
/*
 * t1_0x2b_80C065C: State dispatcher for a battle object that sinks into the ground and then leaves. The first
 * state sinks the object, the second state is a separate handler at battleObject_dispatchSinkLeavePhase_80C06BC, and the last state frees the
 * object's memory slot. The sprite is updated every frame after the state handler runs.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C065C-080C0680 THUMB, bn6f asm31.s:20089). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t1_0x2b_80C065C_typed) */
static Next L_t1_0x2b_80C065C(void) {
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
L_080C065C:;
    /* 080C065C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C065E: ldr r1, off_80C0670 // =off_80C0674 */
    r1 = A_off_80C0674;
    /* 080C0660: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080C0662: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080C0664: mov lr, pc */
    lr = 0x80C0668;
    /* 080C0666: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80C0668, 0)) {
            RET_MISMATCH(0x80C0668);
        }
    }
    /* 080C0668: bl object_updateSprite */
    {
        SYNC_SNAP(R5) LR = (u32)0x80C066C | 1u;
        CALL_LEAF(object_updateSprite, 0x80C066C);
        SYNC_CHECK(0x80C066C, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80C066C);
    }
    /* 080C066C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t1_0x2b_80C065C_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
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
    run(L_t1_0x2b_80C065C);
    LR = return_address;
    return R0;
}

/*
 * t1_0x2b_80C065C(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t1_0x2b_80C065C(void) {
    R0 = t1_0x2b_80C065C_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_objectSinkIntoGround ── */
/*
 * battle_objectSinkIntoGround: Battle-object state handler that blanks the object's sprite (removing its
 * shadow), syncs fields from a related object, nudges it down, and resumes the update state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C0680-080C06BC THUMB, bn6f asm31.s:20111). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectSinkIntoGround_typed) */
static Next L_battle_objectSinkIntoGround(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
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
L_080C0680:;
    /* 080C0680: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C0682: ldr r0, dword_80C07B0 // =0x1000000 */
    r0 = 0x1000000;
    /* 080C0684: bl battle_setupObjectSpriteAnim */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80C0688 | 1u;
        CALL_LEAF(battle_setupObjectSpriteAnim, 0x80C0688);
        SYNC_CHECK(0x80C0688, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80C0688);
    }
    /* 080C0688: bl sprite_removeShadow */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x80C068C | 1u;
        CALL_LEAF(sprite_removeShadow, 0x80C068C);
        SYNC_CHECK(0x80C068C, R2, R5);
        lr = LR;
        RET_ASSERT(0x80C068C);
    }
    /* 080C068C: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C068E: mov r1, #2 */
    r1 = 2;
    /* 080C0690: orr r0, r1 */
    r0 = r0 | r1;
    /* 080C0692: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080C0694: mov r0, #1 */
    r0 = 1;
    /* 080C0696: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5) LR = (u32)0x80C069A | 1u;
        CALL_LEAF(sprite_setPalette, 0x80C069A);
        SYNC_CHECK(0x80C069A, R1, R2, R5);
        lr = LR;
        RET_ASSERT(0x80C069A);
    }
    /* 080C069A: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C069C: add r0, #0x34 */
    r0 = r0 + 0x34;
    /* 080C069E: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080C06A0: mov r0, #0x34 */
    r0 = 0x34;
    /* 080C06A2: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080C06A4: stmia r0!, {r1-r3} */
    {
        u32 a = r0;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        r0 = a + 12;
    }
    /* 080C06A6: ldrh r0, [r5,#oBattleObject_Y16] */
    r0 = LD16(r5 + oBattleObject_Y16);
    /* 080C06A8: add r0, #2 */
    r0 = r0 + 2;
    /* 080C06AA: strh r0, [r5,#oBattleObject_Y16] */
    ST16(r5 + oBattleObject_Y16, r0);
    /* 080C06AC: ldrh r0, [r5,#oBattleObject_Z16] */
    r0 = LD16(r5 + oBattleObject_Z16);
    /* 080C06AE: add r0, #2 */
    r0 = ADDS(r0, 2);
    /* 080C06B0: strh r0, [r5,#oBattleObject_Z16] */
    ST16(r5 + oBattleObject_Z16, r0);
    /* 080C06B2: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    nz = r0;
    /* 080C06B4: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080C06B6: bl battleObject_dispatchSinkLeavePhase_80C06BC */
    {
        R2 = r2;
        R3 = r3;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        LR = (u32)0x80C06BA | 1u;
        CALL_LEAF(battleObject_dispatchSinkLeavePhase_80C06BC, 0x80C06BA);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r5 = R5;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80C06BA);
    }
    /* 080C06BA: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_objectSinkIntoGround_typed(u32 a4, u32 battle_object, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11,
                                             u32 a12) {
    R4 = a4;
    R5 = battle_object;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battle_objectSinkIntoGround);
    LR = return_address;
    return R0;
}

/*
 * battle_objectSinkIntoGround(r4 = a4, r5 = battle_object, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 =
 * a12) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_objectSinkIntoGround(void) {
    R0 = battle_objectSinkIntoGround_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── battleObject_dispatchSinkLeavePhase_80C06BC ── */
/*
 * battleObject_dispatchSinkLeavePhase_80C06BC: Proposed name: battleObject_dispatchSinkLeavePhase_80C06BC.
 * Dispatches to the handler for the object's current phase. It indexes a table of three function pointers by
 * oBattleObject_CurPhase and calls the matching handler.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C06BC-080C06DC THUMB, bn6f asm31.s:20143). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_dispatchSinkLeavePhase_80C06BC_typed) */
static Next L_battleObject_dispatchSinkLeavePhase_80C06BC(void) {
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
L_080C06BC:;
    /* 080C06BC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C06BE: ldr r1, off_80C06CC // =off_80C06D0 */
    r1 = A_off_80C06D0;
    /* 080C06C0: ldrb r0, [r5,#oBattleObject_CurPhase] */
    r0 = LD8(r5 + oBattleObject_CurPhase);
    /* 080C06C2: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080C06C4: mov lr, pc */
    lr = 0x80C06C8;
    /* 080C06C6: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80C06C8, 0)) {
            RET_MISMATCH(0x80C06C8);
        }
    }
    /* 080C06C8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 battleObject_dispatchSinkLeavePhase_80C06BC_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                                                             u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c,
                                                             u32 flag_v) {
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
    run(L_battleObject_dispatchSinkLeavePhase_80C06BC);
    LR = return_address;
    return R0;
}

/*
 * battleObject_dispatchSinkLeavePhase_80C06BC(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9
 * = a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_dispatchSinkLeavePhase_80C06BC(void) {
    R0 = battleObject_dispatchSinkLeavePhase_80C06BC_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c,
                                                           cpu.v);
    return DONE;
}

/* ── battle_slideStepPhase4 ── */
/*
 * battle_slideStepPhase4: Battle phase handler that on init sets a 20-frame timer and slides the object at ±2
 * px/frame (twice its facing multiplier) along X, then advances to phase 4 when the timer expires.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C06DC-080C0710 THUMB, bn6f asm31.s:20165). Contract: inputs r5 lr; outputs nz c v r0 r1 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_slideStepPhase4_typed) */
static Next L_battle_slideStepPhase4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C06DC:;
    /* 080C06DC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C06DE: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080C06E0: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080C06F6;
    }
    /* 080C06E2: bne loc_80C06F6 */
    /* 080C06E4: mov r0, #0x14 */
    r0 = 0x14;
    /* 080C06E6: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C06E8: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R5) LR = (u32)0x80C06EC | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80C06EC, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80C06EC);
    }
    /* 080C06EC: add r0, r0, r0 */
    r0 = r0 + r0;
    /* 080C06EE: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 080C06F0: str r0, [r5,#oBattleObject_XVelocity] */
    ST32(r5 + oBattleObject_XVelocity, r0);
    /* 080C06F2: mov r0, #4 */
    r0 = 4;
    /* 080C06F4: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080C06F6:;
    /* 080C06F6: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C06F8: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080C06FA: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C06FC: bgt loc_80C0706 */
    if (COND_GT) {
        goto L_080C0706;
    }
    /* 080C06FE: mov r0, #0 */
    r0 = 0;
    /* 080C0700: str r0, [r5,#oBattleObject_XVelocity] */
    ST32(r5 + oBattleObject_XVelocity, r0);
    /* 080C0702: mov r0, #4 */
    r0 = 4;
    /* 080C0704: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080C0706:;
    /* 080C0706: ldr r0, [r5,#oBattleObject_X] */
    r0 = LD32(r5 + oBattleObject_X);
    /* 080C0708: ldr r1, [r5,#oBattleObject_XVelocity] */
    r1 = LD32(r5 + oBattleObject_XVelocity);
    /* 080C070A: add r0, r0, r1 */
    r0 = ADDS(r0, r1);
    nz = r0;
    /* 080C070C: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080C070E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_slideStepPhase4_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_slideStepPhase4);
    LR = return_address;
    return R0;
}

/*
 * battle_slideStepPhase4(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1 lr) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_slideStepPhase4(void) {
    R0 = battle_slideStepPhase4_typed(R5);
    return DONE;
}

/* ── battle_objectWait30FramesToPhase8 ── */
/*
 * battle_objectWait30FramesToPhase8: Battle-object phase step: on first run waits 30 frames (timer = 0x1E),
 * then advances the object's phase to 8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C0710-080C072E THUMB, bn6f asm31.s:20201). Contract: inputs r5 lr; outputs nz c v r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectWait30FramesToPhase8_typed) */
static Next L_battle_objectWait30FramesToPhase8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C0710:;
    /* 080C0710: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C0712: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080C0714: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080C0720;
    }
    /* 080C0716: bne loc_80C0720 */
    /* 080C0718: mov r0, #0x1e */
    r0 = 0x1E;
    /* 080C071A: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C071C: mov r0, #4 */
    r0 = 4;
    /* 080C071E: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080C0720:;
    /* 080C0720: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C0722: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080C0724: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C0726: bgt locret_80C072C */
    if (COND_GT) {
        goto L_080C072C;
    }
    /* 080C0728: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 080C072A: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080C072C:;
    /* 080C072C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_objectWait30FramesToPhase8_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_objectWait30FramesToPhase8);
    LR = return_address;
    return R0;
}

/*
 * battle_objectWait30FramesToPhase8(r5 = battle_object) -> r0. The other results its contract lists (nz c v)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_objectWait30FramesToPhase8(void) {
    R0 = battle_objectWait30FramesToPhase8_typed(R5);
    return DONE;
}

/* ── battle_objectCountdownSelfDestructPhase ── */
/*
 * battle_objectCountdownSelfDestructPhase: Battle object state handler: runs a 20-frame countdown, then sets
 * the object's state to destroy.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C072E-080C075E THUMB, bn6f asm31.s:20226). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectCountdownSelfDestructPhase_typed) */
static Next L_battle_objectCountdownSelfDestructPhase(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C072E:;
    /* 080C072E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C0730: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080C0732: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080C073E;
    }
    /* 080C0734: bne loc_80C073E */
    /* 080C0736: mov r0, #0x14 */
    r0 = 0x14;
    /* 080C0738: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C073A: mov r0, #4 */
    r0 = 4;
    /* 080C073C: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080C073E:;
    /* 080C073E: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C0740: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080C0742: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C0744: bge loc_80C074C */
    if (COND_GE) {
        goto L_080C074C;
    }
    /* 080C0746: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080C0748: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080C074A: b locret_80C075C */
    goto L_080C075C;
L_080C074C:;
    /* 080C074C: ldrh r1, [r5,#oBattleObject_Timer] */
    r1 = LD16(r5 + oBattleObject_Timer);
    /* 080C074E: add r0, r1, r1 */
    r0 = r1 + r1;
    /* 080C0750: mov r2, #0x70 */
    r2 = 0x70;
    /* 080C0752: mul r1, r2 */
    r1 = r1 * r2;
    /* 080C0754: mov r2, #0xff */
    r2 = 0xFF;
    /* 080C0756: and r1, r2 */
    r1 = r1 & r2;
    /* 080C0758: bl battle_applyOrbitOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80C075C | 1u;
        CALL_LEAF(battle_applyOrbitOffset, 0x80C075C);
        SYNC_CHECK(0x80C075C, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80C075C);
    }
L_080C075C:;
    /* 080C075C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_objectCountdownSelfDestructPhase_typed(u32 battle_object_pointer) {
    R5 = battle_object_pointer;
    u32 return_address = LR;
    run(L_battle_objectCountdownSelfDestructPhase);
    LR = return_address;
    return R0;
}

/*
 * battle_objectCountdownSelfDestructPhase(r5 = battle_object_pointer) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next battle_objectCountdownSelfDestructPhase(void) {
    R0 = battle_objectCountdownSelfDestructPhase_typed(R5);
    return DONE;
}

/* ── battle_applyOrbitOffset ── */
/*
 * battle_applyOrbitOffset: Adds a circular X/Z offset (cos/sin table * radius, fixed-point <<8) onto three
 * position words copied from the related object, then increments Y16 and Z16 by 2 on the calling object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C075E-080C0790 THUMB, bn6f asm31.s:20261). Contract: inputs r0 r1 r5 lr; outputs nz c v r0 r1 r2 r3 r6
 * r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_applyOrbitOffset_typed) */
static Next L_battle_applyOrbitOffset(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080C075E: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 080C0760: ldr r2, off_80C07B4 // =math_cosTable */
    r2 = A_math_cosTable;
    /* 080C0762: add r3, r1, r1 */
    r3 = r1 + r1;
    /* 080C0764: ldrsh r6, [r2,r3] */
    r6 = LDS16(r2 + r3);
    /* 080C0766: mul r6, r0 */
    r6 = r6 * r0;
    /* 080C0768: lsl r6, r6, #8 */
    r6 = (r6 << 8);
    /* 080C076A: ldr r2, off_80C07B8 // =math_sinTable */
    r2 = A_math_sinTable;
    /* 080C076C: ldrsh r7, [r2,r3] */
    r7 = LDS16(r2 + r3);
    /* 080C076E: mul r7, r0 */
    r7 = r7 * r0;
    /* 080C0770: lsl r7, r7, #8 */
    r7 = (r7 << 8);
    /* 080C0772: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C0774: add r0, #0x34 */
    r0 = r0 + 0x34;
    /* 080C0776: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080C0778: add r1, r1, r6 */
    r1 = r1 + r6;
    /* 080C077A: add r3, r3, r7 */
    r3 = r3 + r7;
    /* 080C077C: mov r0, #0x34 */
    r0 = 0x34;
    /* 080C077E: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080C0780: stmia r0!, {r1-r3} */
    {
        u32 a = r0;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        r0 = a + 12;
    }
    /* 080C0782: ldrh r0, [r5,#oBattleObject_Y16] */
    r0 = LD16(r5 + oBattleObject_Y16);
    /* 080C0784: add r0, #2 */
    r0 = r0 + 2;
    /* 080C0786: strh r0, [r5,#oBattleObject_Y16] */
    ST16(r5 + oBattleObject_Y16, r0);
    /* 080C0788: ldrh r0, [r5,#oBattleObject_Z16] */
    r0 = LD16(r5 + oBattleObject_Z16);
    /* 080C078A: add r0, #2 */
    r0 = ADDS(r0, 2);
    nz = r0;
    /* 080C078C: strh r0, [r5,#oBattleObject_Z16] */
    ST16(r5 + oBattleObject_Z16, r0);
    /* 080C078E: pop {r6,r7,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_applyOrbitOffset_typed(u32 radius_amplitude, u32 angle_index, u32 a5) {
    R0 = radius_amplitude;
    R1 = angle_index;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_applyOrbitOffset);
    LR = return_address;
    return R0;
}

/*
 * battle_applyOrbitOffset(r0 = radius_amplitude, r1 = angle_index, r5 = a5) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_applyOrbitOffset(void) {
    R0 = battle_applyOrbitOffset_typed(R0, R1, R5);
    return DONE;
}

/* ── battle_spawnType1Obj2BLinked_80C0790 ── */
/*
 * battle_spawnType1Obj2BLinked_80C0790: Proposed name: battleObject_spawnLinkedChild_80C0790. Spawns a type 0x2b child object and links
 * it back to the calling battle object, copying one 16-bit field across.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C0790-080C07BC
 * THUMB, bn6f asm31.s:20292). Contract: inputs r1 r2 r3 r4 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C0790_typed) */
static Next L_battle_spawnType1Obj2BLinked_80C0790(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080C0790: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C0792: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080C0794: mov r0, #0x2b */
    r0 = 0x2B;
    /* 080C0796: bl object_spawnType1 // (obj_idx: u8, x: u32, y: u32, z: u32, params: u32) -> * BattleObject $r5 */
    {
        R0 = r0;
        LR = (u32)0x80C079A | 1u;
        CALL_LEAF(object_spawnType1, 0x80C079A);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80C079A);
    }
    /* 080C079A: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080C079C: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080C079E: beq locret_80C07AE */
    if (COND_EQ) {
        goto L_080C07AE;
    }
    /* 080C07A0: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
    /* 080C07A2: ldrh r1, [r5,#0x16] */
    r1 = LD16(r5 + 0x16);
    /* 080C07A4: strh r1, [r0,#0x16] */
    ST16(r0 + 0x16, r1);
    /* 080C07A6: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080C07A8: mov r2, #4 */
    r2 = 4;
    /* 080C07AA: orr r1, r2 */
    r1 = r1 | r2;
    /* 080C07AC: strb r1, [r0] */
    ST8(r0, r1);
L_080C07AE:;
    /* 080C07AE: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r2,
 * r3, r4, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80C0790_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_spawnType1Obj2BLinked_80C0790);
    LR = return_address;
}

/*
 * battle_spawnType1Obj2BLinked_80C0790(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_spawnType1Obj2BLinked_80C0790(void) {
    sub_80C0790_typed(R1, R2, R3, R4, R5);
    return DONE;
}
