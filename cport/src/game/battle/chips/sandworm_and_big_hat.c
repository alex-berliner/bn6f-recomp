/*
 * battle/chips/sandworm_and_big_hat.c
 * The worm parts of the SandWrm chip and the object of the enemy BigHat.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── snakearmRelatedObject_80BC87C ── */
BattleOverResult check_battle_over(void);
void snakearm_related_object_init(BattleObject *object);
void snakearm_related_object_update_snakearmRelatedObject_update_80BC8EC(BattleObject *object,
                                                                         BattleObject *object_addr);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Per-frame update of the snake arm object: force it into the destroy state when the
 * battle-over check returns nonzero, then run the handler for its current state
 * (init, update or free).
 * Note: the symbol summary of battle_isBattleOver says 0 means the battle should end,
 * which disagrees with this test; the test follows the original code. */
static void update_snake_arm_object(BattleObject *object, BattleObject *object_addr) {
    if (check_battle_over().result != 0) {
        /* also resets the action, phase and phase-initialized bytes */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE: /* snake arm state init */
        snakearm_related_object_init(object);
        break;
    case CUR_STATE_UPDATE: /* snake arm state update */
        snakearm_related_object_update_snakearmRelatedObject_update_80BC8EC(object, object_addr);
        break;
    case CUR_STATE_DESTROY: /* snake arm state free */
        release_battle_object_memory(object);
        break;
    default:
        /* no handler outside the table */
        break;
    }
}

/* snakearmRelatedObject_80BC87C(r5 = battle object) */
Next snakearmRelatedObject_80BC87C(void) {
    update_snake_arm_object(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_init_80BC8A8 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
void snakearm_related_object_update_snakearmRelatedObject_update_80BC8EC(BattleObject *object,
                                                                         BattleObject *object_addr);

/* Init state of a snake-arm related battle object: shows it, loads its sand sprite
 * with the palette chosen by its spawner, places it on its panel, then switches to
 * the update state and runs the first update right away. */
void snakearm_related_object_init(BattleObject *object) {
    enum { SAND_SPRITE_LOAD_MODE = 0x80, SAND_SPRITE_CATEGORY = 0x10, SAND_SPRITE_INDEX = 0x48 };

    object->Flags |= OBJECT_FLAG_VISIBLE;

    ObjectHeader *header = (ObjectHeader *)object;
    load_object_sprite_sprite_load(SAND_SPRITE_LOAD_MODE, SAND_SPRITE_CATEGORY, SAND_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    u32 palette = sprite_palette_of_object((ObjectHeader *)object->ExtraObject60);
    set_sprite_palette(palette, header);

    set_sprite_animation_sprite_setAnimation(header, 0); /* animation: first */
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_coordinates_from_panels(object);

    /* Also resets the action, phase and phase-initialized bytes. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    snakearm_related_object_update_snakearmRelatedObject_update_80BC8EC(object, object);
}

/* snakearmRelatedObject_init_80BC8A8(r5 = object); r8-r12 are left as the first update leaves them */
Next snakearmRelatedObject_init_80BC8A8(void) {
    snakearm_related_object_init(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_update_80BC8EC ── */
u32 snakearm_related_object_action0(BattleObject *obj, BattleObject *object_addr);
void snakearm_related_update(BattleObject *object);
u32 snakearm_destroy_when_anim_ends(BattleObject *object);

/* Per-frame update of the snake arm's related object: run the current action, then copy bit 0x02
 * of the parent object's header flags onto this object. */
void snakearm_related_object_update_snakearmRelatedObject_update_80BC8EC(BattleObject *object,
                                                                         BattleObject *object_addr) {
    enum {
        ACTION_WAIT = 0x0,
        ACTION_ACTIVE = 0x4,
        ACTION_DESTROY_WAIT = 0x8,
    };

    /* CurAction is a byte offset into the original's handler table */
    switch (object->CurAction) {
    case ACTION_WAIT:
        snakearm_related_object_action0(object, object);
        break;
    case ACTION_ACTIVE:
        snakearm_related_update(object);
        break;
    case ACTION_DESTROY_WAIT:
        snakearm_destroy_when_anim_ends(object_addr);
        break;
    default:
        break; /* out of domain: the table has only these three entries */
    }

    u32 own_flags = object->Flags;
    BattleObject *parent = object->RelatedObject1Ptr;
    u32 parent_flags = parent->Flags;
    object->Flags = (own_flags & ~OBJECT_FLAG_VISIBLE) | (parent_flags & OBJECT_FLAG_VISIBLE);
}

/* snakearmRelatedObject_update_80BC8EC(r5 = battle object) */
Next snakearmRelatedObject_update_80BC8EC(void) {
    snakearm_related_object_update_snakearmRelatedObject_update_80BC8EC(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_action0x0_80BC920 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 related_object1_hp(BattleObject *object);
/* generated wrapper: GetRelatedObject1HP calls its typed function related_object1_hp directly (C values, no guest registers) */
static inline u32 call_GetRelatedObject1HP(BattleObject *object) {
    return related_object1_hp(object);
}

u32 update_sprite_if_status_permits(BattleObject *object_addr);

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_snakearmRelatedObject_action0x0_80BC920(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

/* Bit of the sprite's frame parameters that marks the last frame of the animation. */
#define SNAKEARM_FRAME_ANIM_END 0x80

/* Animation and action the snake arm part switches to. */
enum {
    SNAKEARM_ANIM_DESTROY_snakearmRelatedObject_action0x0_80BC920 = 2,
    SNAKEARM_ACTION_DESTROY_snakearmRelatedObject_action0x0_80BC920 = 8,
    SNAKEARM_ANIM_NEXT = 1,
    SNAKEARM_ACTION_NEXT = 4
};

/* Switch the object to a new animation and action, restarting the action's phase. */
static void set_snakearm_state(BattleObject *obj, u8 anim, u8 action) {
    obj->CurAnim = anim;
    obj->CurAction = action;
    obj->CurPhase = 0;
}

/* First action of the snake arm's related object: destroy it once its related
 * object has no HP left; otherwise animate it and move on to the next action
 * when the animation ends. Returns the object address, which is left unchanged. */
u32 snakearm_related_object_action0(BattleObject *obj, BattleObject *object_addr) {
    u32 related = call_GetRelatedObject1HP(object_addr);

    if (related == 0) {
        set_snakearm_state(obj, SNAKEARM_ANIM_DESTROY_snakearmRelatedObject_action0x0_80BC920,
                           SNAKEARM_ACTION_DESTROY_snakearmRelatedObject_action0x0_80BC920);
        return (uintptr_t)object_addr;
    }

    u32 sprite_updated = update_sprite_if_status_permits(object_addr);
    if (sprite_updated == 0) {
        return (uintptr_t)object_addr; /* sprite was not updated */
    }

    if (call_sprite_getFrameParameters_snakearmRelatedObject_action0x0_80BC920((ObjectHeader *)object_addr) &
        SNAKEARM_FRAME_ANIM_END) {
        set_snakearm_state(obj, SNAKEARM_ANIM_NEXT, SNAKEARM_ACTION_NEXT);
    }

    return (uintptr_t)object_addr;
}

Next snakearmRelatedObject_action0x0_80BC920(void) {
    R5 = snakearm_related_object_action0(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_action0x4_80BC958 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 related_object1_hp(BattleObject *object);
/* generated wrapper: GetRelatedObject1HP calls its typed function related_object1_hp directly (C values, no guest registers) */
static inline u32 call_GetRelatedObject1HP_snakearmRelatedObject_action0x4_80BC958(BattleObject *object) {
    return related_object1_hp(object);
}

u32 update_sprite_if_status_permits(BattleObject *object);
/* generated wrapper: UpdateBattleObjectSpriteIfStatusPermits calls its typed function update_sprite_if_status_permits directly (C values, no guest registers) */
static inline void call_UpdateBattleObjectSpriteIfStatusPermits_snakearmRelatedObject_action0x4_80BC958(
    BattleObject *object) {
    update_sprite_if_status_permits(object);
}

/* Battle object state values written when the related object has no HP left. */
enum { SNAKEARM_ANIM_DESTROY = 2, SNAKEARM_ACTION_DESTROY = 8 };

/* Keep the sprite updating while the related object is alive; once its HP is 0,
 * switch this object to its destroy action. The object itself is left unchanged. */
void snakearm_related_update(BattleObject *object) {
    u32 related = call_GetRelatedObject1HP_snakearmRelatedObject_action0x4_80BC958(object);

    if (related != 0) {
        call_UpdateBattleObjectSpriteIfStatusPermits_snakearmRelatedObject_action0x4_80BC958(object);
    } else {
        object->CurAnim = SNAKEARM_ANIM_DESTROY;
        object->CurAction = SNAKEARM_ACTION_DESTROY;
        object->CurPhase = 0;
    }
}

/* snakearmRelatedObject_action0x4_80BC958(battle object in, unchanged) */
Next snakearmRelatedObject_action0x4_80BC958(void) {
    snakearm_related_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_action0x8_80BC976 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_snakearmRelatedObject_action0x8_80BC976(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_snakearmRelatedObject_action0x8_80BC976(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_snakearmRelatedObject_action0x8_80BC976(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

/* Frame-flags bit returned by sprite_getFrameParameters: the animation has reached its last frame. */
#define SNAKEARM_FRAME_ANIM_END_snakearmRelatedObject_action0x8_80BC976 0x80

/* Action of a snake-arm object: advance its sprite and destroy the object once the animation ends.
 * Nothing happens while the battle is paused or time is stopped.
 * Returns the object unchanged. */
u32 snakearm_destroy_when_anim_ends(BattleObject *object) {
    if (!call_battle_isPaused_snakearmRelatedObject_action0x8_80BC976()) {
        return (uintptr_t)object;
    }
    if (!call_battle_isTimeStop_snakearmRelatedObject_action0x8_80BC976()) {
        return (uintptr_t)object;
    }

    BattleObject *arm = object;

    /* the palette values the sprite update keeps when it skips are not used here */
    update_battle_object_sprite_UpdateBattleObjectSprite(arm, 0, 0);
    u32 frame_flags = call_sprite_getFrameParameters_snakearmRelatedObject_action0x8_80BC976((ObjectHeader *)arm);

    if (frame_flags & SNAKEARM_FRAME_ANIM_END_snakearmRelatedObject_action0x8_80BC976) {
        arm->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return (uintptr_t)object;
}

Next snakearmRelatedObject_action0x8_80BC976(void) {
    R5 = snakearm_destroy_when_anim_ends(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnSnakearmRelatedObject_t1_0x1c_80BC998 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { SNAKEARM_OBJECT_INDEX = 0x1C };

/* Spawn the snake arm object (type 1, index 0x1C) on a panel, as a child of `parent`.
 * The new object takes the parent's alliance and facing, and `extra_vars` as its ExtraVars.
 * Returns the new object's address, or 0 if none could be spawned.
 * `alliance_and_flip` receives the copied halfword and is left unchanged if the spawn fails. */
u32 spawn_snakearm_object(u32 panel_x, u32 panel_y, u32 extra_vars, u32 spawn_param, BattleObject *parent,
                          u32 *alliance_and_flip) {
    SpawnedBattleObject spawned = spawn_type1(SNAKEARM_OBJECT_INDEX, panel_x, panel_y, 0, spawn_param);

    if (spawned.object != 0) {
        BattleObject *object = spawned.object;

        object->RelatedObject1Ptr = parent;
        object->PanelX = panel_x;
        object->PanelY = panel_y;
        *alliance_and_flip = parent->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = *alliance_and_flip;
        object->ExtraWord60 = extra_vars;
    }
    return (uintptr_t)spawned.object;
}

Next spawnSnakearmRelatedObject_t1_0x1c_80BC998(void) {
    u32 alliance_or_panel_x = R0, panel_y = R1, extra_vars = R2, parent = R5;
    R0 = spawn_snakearm_object(alliance_or_panel_x, panel_y, extra_vars, R4, G(BattleObject, parent),
                               &alliance_or_panel_x);
    R1 = alliance_or_panel_x;
    R2 = panel_y;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── snakearmRelated_setAnim2CurAction8IfCurActionNot8_80BC9BE ── */

/* Choose addends that reproduce the requested carry and overflow flags. */
static SnakeArmActionResult snake_arm_action_result(u32 output_value, bool carry, bool overflow) {
    SnakeArmActionResult result;

    result.output_value = output_value;
    if (carry && overflow) {
        result.flag_lhs = INT32_MIN;
        result.flag_rhs = INT32_MIN;
    } else if (carry) {
        result.flag_lhs = UINT32_MAX;
        result.flag_rhs = 1;
    } else if (overflow) {
        result.flag_lhs = INT32_MAX;
        result.flag_rhs = 1;
    } else {
        result.flag_lhs = 0;
        result.flag_rhs = 0;
    }
    return result;
}

/* Start action 8 with animation 2 unless the arm is already in that action. */
SnakeArmActionResult snake_arm_start_action_8(BattleObject *object, u32 passthrough_value, bool carry, bool overflow) {
    enum { SNAKE_ARM_ANIM = 2, SNAKE_ARM_ACTION = 8 };
    u32 previous_action;

    if (object == NULL) {
        return snake_arm_action_result(passthrough_value, carry, overflow);
    }

    previous_action = object->CurAction;
    if (previous_action != SNAKE_ARM_ACTION) {
        object->CurAnim = SNAKE_ARM_ANIM;
        object->CurAction = SNAKE_ARM_ACTION;
    }

    /* Preserve the flags from comparing the previous action with action 8. */
    return snake_arm_action_result(SNAKE_ARM_ACTION, previous_action >= SNAKE_ARM_ACTION, false);
}

/* snakearmRelated_setAnim2CurAction8IfCurActionNot8_80BC9BE(r0 = object or null) -> r1 */
Next snakearmRelated_setAnim2CurAction8IfCurActionNot8_80BC9BE(void) {
    SnakeArmActionResult result = snake_arm_start_action_8(G(BattleObject, R0), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R1 = result.output_value;
    RETURN_TO_CALLER();
}

/* ── UpdateBattleObjectSpriteIfStatusPermits ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_UpdateBattleObjectSpriteIfStatusPermits(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_UpdateBattleObjectSpriteIfStatusPermits(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);

/* Status effects on the related object that freeze this object's sprite in place. */
#define SPRITE_HOLD_STATUS_FLAGS                                                                                       \
    (OBJECT_FLAGS_BUBBLED | OBJECT_FLAGS_DRAG | OBJECT_FLAGS_FROZEN | OBJECT_FLAGS_PARALYZED | OBJECT_FLAGS_FLINCHING)

/* Advance the object's sprite, unless the battle is paused, the related object
 * is held by a status effect, or time is stopped.
 * Returns 1 if the sprite was updated, 0 otherwise. */
u32 update_sprite_if_status_permits(BattleObject *object) {
    if (!call_battle_isPaused_UpdateBattleObjectSpriteIfStatusPermits()) {
        return 0;
    }

    BattleObject *related = object->RelatedObject1Ptr;
    CollisionData *collision = related->CollisionDataPtr;
    if (collision->ObjectFlags1 & SPRITE_HOLD_STATUS_FLAGS) {
        return 0;
    }

    if (!call_battle_isTimeStop_UpdateBattleObjectSpriteIfStatusPermits()) {
        return 0;
    }

    /* The two "kept" values only come back in the result, which is not used here. */
    update_battle_object_sprite_UpdateBattleObjectSprite(object, 0, 0);
    return 1;
}

/* UpdateBattleObjectSpriteIfStatusPermits(r5 = battle object) -> r0 = updated; r5 unchanged */
Next UpdateBattleObjectSpriteIfStatusPermits(void) {
    R0 = update_sprite_if_status_permits(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── GetRelatedObject1HP ── */
/* HP of the battle object linked as this object's first related object. */
u32 related_object1_hp(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    return related->HP;
}

/* GetRelatedObject1HP(r5 = battle object) -> r0 = related object's HP */
Next GetRelatedObject1HP(void) {
    R0 = related_object1_hp(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t1_0x1d_80BCA04 ── */
/* the handlers of off_80BCA18 (typed functions, called directly) */
void init_attached_effect(BattleObject *effect);
void sync_sprite_state_from_related(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Selectors of off_80BCA18 (a byte offset; the ROM words, in order: 0x080bca25, 0x080bca73, 0x08003459). */
/* Per-frame update of an attached battle effect: run the handler for its current state
 * (initialise, follow the related object's sprite state, or free the object).
 * CurState is a byte offset into the handler table. */
static void update_attached_effect(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_attached_effect(object);
        break;
    case CUR_STATE_UPDATE:
        sync_sprite_state_from_related(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2080b580) */
        break;
    }
}

/* t1_0x1d_80BCA04(r5 = battle object) */
Next t1_0x1d_80BCA04(void) {
    u32 saved_r5 = R5;
    update_attached_effect(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_initAttachedEffect ── */
u32 sprite_palette_of_object(ObjectHeader *object);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette_battle_initAttachedEffect(ObjectHeader *object) {
    return sprite_palette_of_object(object);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void sync_sprite_state_from_related(BattleObject *obj);

enum {
    EFFECT_SPRITE_LOAD_FLAGS = 0x80,
    EFFECT_SPRITE_CATEGORY = 4,
    EFFECT_SPRITE_INDEX = 0x13,
    EFFECT_ANIMATION = 5,
    EFFECT_PARENT_OFFSET_Y = 2,
    EFFECT_PARENT_OFFSET_Z = 0x18
};

/* Initialize an effect object attached to its related object: load its sprite,
 * borrow the parent's palette, place it just off the parent's position, start
 * its animation and move to the update state. */
void init_attached_effect(BattleObject *effect) {
    ObjectHeader *header = (ObjectHeader *)effect;

    load_object_sprite_sprite_load(EFFECT_SPRITE_LOAD_FLAGS, EFFECT_SPRITE_CATEGORY, EFFECT_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* use the same palette as the parent's sprite */
    u32 palette = call_sprite_getPalette_battle_initAttachedEffect((ObjectHeader *)effect->RelatedObject1Ptr);
    set_sprite_palette(palette, header);

    /* position relative to the parent */
    BattleObject *parent = effect->RelatedObject1Ptr;
    effect->XCoord = parent->XCoord;
    effect->Y16 = parent->Y16 + EFFECT_PARENT_OFFSET_Y;
    effect->Z16 = parent->Z16 + EFFECT_PARENT_OFFSET_Z;

    /* the halfword store sets both CurAnim and CurAnimCopy */
    effect->CurAnimAndCurAnimCopy = EFFECT_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, EFFECT_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    effect->ExtraWord60 = 0;
    effect->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* take over the parent's visual state */
    sync_sprite_state_from_related(effect);
}

/* battle_initAttachedEffect(r5 = effect object) */
Next battle_initAttachedEffect(void) {
    u32 saved = R7, saved_r5 = R5;
    init_attached_effect(G(BattleObject, R5));
    R7 = saved;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_syncSpriteStateFromRelated ── */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u16 get_sprite_color_shader(BattleObject *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
u32 sprite_palette_of(ObjectHeader *object);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ObjectFlip read_object_flip(BattleObject *obj);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
void update_drifting_object(BattleObject *object, u32 kept_palette_record, u32 kept_last_value);

/* Makes the object visible exactly when its related object is. */
void copy_visibility_of_related_object(BattleObject *object) {
    object->Flags = (object->Flags & ~OBJECT_FLAG_VISIBLE) | (object->RelatedObject1Ptr->Flags & OBJECT_FLAG_VISIBLE);
}

/* Copies how the related object looks: color shader, palette, mosaic, facing and transparency. Returns what
 * setting the transparency leaves, which some actions hand on to a spawn. */
SpriteAlphaResult_sprite_setAlpha copy_look_of_related_object(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    BattleObject *related = object->RelatedObject1Ptr;
    ObjectHeader *related_header = (ObjectHeader *)related;

    set_color_shader(get_sprite_color_shader(related), header);
    set_final_palette_sprite_setFinalPalette(header, sprite_palette_of(related_header));
    SpriteFlagMosaic mosaic = read_sprite_flag10_and_mosaic_high(related_header);
    apply_mosaic(mosaic.mosaic_high, mosaic.sprite_flag10, header);
    object->DirectionFlip = related->DirectionFlip;
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
    MosaicScalingResult scaling = get_mosaic_scaling_params(related_header);
    return sprite_set_alpha(scaling.scalingParam, scaling.spriteFlags, header);
}

/* Per-frame update of an effect attached to another object: copy its visibility and look, then drift away. */
void sync_sprite_state_from_related(BattleObject *object) {
    copy_visibility_of_related_object(object);
    SpriteAlphaResult_sprite_setAlpha alpha = copy_look_of_related_object(object);
    if (object->CurAction == 0) { /* the handler table has one entry */
        update_drifting_object(object, alpha.blendControl, alpha.blendBlock);
    }
}

/* battle_syncSpriteStateFromRelated(r5 = battle object) -> r4 = its related object */
Next battle_syncSpriteStateFromRelated(void) {
    R4 = (u32)(uintptr_t)G(BattleObject, R5)->RelatedObject1Ptr;
    sync_sprite_state_from_related(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_driftUpwardThenDestroy_80BCAD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_sub_80BCAD4(void) {
    return check_battle_over().result;
}

u32 update_object_sprite_unfrozen(BattleObject *object, u32 kept_palette_record, u32 kept_last_value);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80BCAD4(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Frames the object drifts before it is removed. */
#define DRIFT_LIFETIME 0x5A
/* Per-frame movement: horizontal step and rise. */
#define DRIFT_X_STEP 6
#define DRIFT_Z_STEP 4

/* Drift a battle object diagonally upward for DRIFT_LIFETIME frames, then destroy it.
 * It is also destroyed at once if the battle is over. Nothing moves while the
 * sprite update reports that it did not run. The two kept values are handed on
 * to the sprite update. */
void update_drifting_object(BattleObject *object, u32 kept_palette_record, u32 kept_last_value) {
    if (call_battle_isBattleOver_sub_80BCAD4() == 0) {
        if (update_object_sprite_unfrozen(object, kept_palette_record, kept_last_value) == 0) {
            return;
        }

        /* ExtraWord64 nonzero: drift forward; zero: drift backward. */
        u32 direction = call_object_getFrontDirection_sub_80BCAD4(object);
        if (object->ExtraWord64 == 0) {
            direction = 0 - direction;
        }

        object->X16 += DRIFT_X_STEP * direction;
        object->Z16 += DRIFT_Z_STEP;

        /* ExtraWord60 counts the frames spent drifting. */
        if (++object->ExtraWord60 != DRIFT_LIFETIME) {
            return;
        }
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_driftUpwardThenDestroy_80BCAD4(r5 = battle object) */
Next battleObject_driftUpwardThenDestroy_80BCAD4(void) {
    update_drifting_object(G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType1Index1DChild_80BCB12 ── */
enum {
    CHILD_OBJECT_INDEX_battleObject_spawnType1Index1DChild_80BCB12 =
        0x1D /* type 1 object index of the child spawned here */
};

SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn a type 1 battle object as a child of `parent`, at (x, y, z).
 * The child records its parent and x, takes the parent's alliance and facing, and gets
 * the pause-update flag set in its object header. Nothing more happens if no object slot is free.
 * Returns the parent. */
BattleObject *spawn_child_object_sub_80BCB12(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    SpawnedBattleObject spawned =
        spawn_type1(CHILD_OBJECT_INDEX_battleObject_spawnType1Index1DChild_80BCB12, x, y, z, params);

    if (spawned.object != NULL) {
        /* SpawnedBattleObject.object is still u32: this cast stays until spawn_type1 returns a BattleObject pointer */
        BattleObject *child = spawned.object;

        child->RelatedObject1Ptr = parent;
        child->ExtraWord64 = x;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->Flags |= OBJECT_FLAG_PAUSE_UPDATE;
    }
    return parent;
}

/* battleObject_spawnType1Index1DChild_80BCB12(r1 = x, r2 = y, r3 = z, r4 = params, r5 = parent object) -> r5 = parent object;
 * r6 and r7 are left as they were */
Next battleObject_spawnType1Index1DChild_80BCB12(void) {
    R5 = (u32)(uintptr_t)spawn_child_object_sub_80BCB12(R1, R2, R3, R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateObjectSpriteUnfrozen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battle_updateObjectSpriteUnfrozen(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_updateObjectSpriteUnfrozen(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);

/* Update the current battle object's sprite, but only while the battle is
 * neither paused nor in time stop. The two kept values are handed on to the
 * sprite update.
 * Returns 1 if the sprite was updated, 0 if it stayed frozen. */
u32 update_object_sprite_unfrozen(BattleObject *object, u32 kept_palette_record, u32 kept_last_value) {
    if (!call_battle_isPaused_battle_updateObjectSpriteUnfrozen()) {
        return 0;
    }
    if (!call_battle_isTimeStop_battle_updateObjectSpriteUnfrozen()) {
        return 0;
    }
    update_battle_object_sprite_UpdateBattleObjectSprite(object, kept_palette_record, kept_last_value);
    return 1;
}

/* battle_updateObjectSpriteUnfrozen(r5 = battle object) -> r0 = updated */
Next battle_updateObjectSpriteUnfrozen(void) {
    R0 = update_object_sprite_unfrozen(G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}
