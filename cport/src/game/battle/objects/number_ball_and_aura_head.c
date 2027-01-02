/*
 * battle/objects/number_ball_and_aura_head.c
 * The hit of NumbrBl, the AuraHed head, and a falling object with HP.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x91_80D7278 ── */
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
void init_object_80D729C(BattleObject *object);
void update_destroy_on_hit(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of battle object type 3, #0x91: run the handler for the
 * current state (init, destroy-on-hit or destroy), then update the sprite,
 * respecting timestop. The caller values are only handed on to the handlers. */
static void update_type3_object_0x91(BattleObject *object, u32 callerValue, u32 callerGameState, u32 callerNaviStats,
                                     u32 callerCollisionData, u32 callerWordA, u32 callerWordB, u32 callerWordC) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        /* Sets up sprite and collision for this object. */
        init_object_80D729C(object);
        break;
    case CUR_STATE_UPDATE:
        update_destroy_on_hit(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        break; /* no handler: outside the state table */
    }

    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
}

Next t3_0x91_80D7278(void) {
    u32 objectAddr = R5;
    update_type3_object_0x91(G(BattleObject, R5), R4, R6, R7, R8, R9, R11, R12);
    R5 = objectAddr;
    RETURN_TO_CALLER();
}

/* ── battle_initForwardSpriteAndCollision_80D729C ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 present_collision_data(BattleObject *battle_object);
void update_destroy_on_hit(BattleObject *object);

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battle_initForwardSpriteAndCollision_80D729C = 0x80,
    OBJECT_SPRITE_CATEGORY_battle_initForwardSpriteAndCollision_80D729C = 0x10,
    OBJECT_SPRITE_INDEX_battle_initForwardSpriteAndCollision_80D729C = 0x46,
    START_ANIMATION_battle_initForwardSpriteAndCollision_80D729C = 0,
    FORWARD_PIXELS_PER_FRAME = 3,
    COLLISION_SELF_TYPE_TABLE = 4,
    COLLISION_TARGET_TYPE_TABLE = 5,
    COLLISION_HIT_MODIFIER_battle_initForwardSpriteAndCollision_80D729C = 3
};

/* Spawn setup for a battle object: load its sprite, set its horizontal velocity
 * from the facing direction and give it collision. The object frees itself if
 * no collision data slot is available.
 * The caller words are only handed on to the sprite unpacking and the
 * destroy-on-hit update. */
void init_object_80D729C(BattleObject *obj) {
    sprite_decompress_temp(OBJECT_SPRITE_CATEGORY_battle_initForwardSpriteAndCollision_80D729C,
                           OBJECT_SPRITE_INDEX_battle_initForwardSpriteAndCollision_80D729C);

    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battle_initForwardSpriteAndCollision_80D729C,
                                   OBJECT_SPRITE_CATEGORY_battle_initForwardSpriteAndCollision_80D729C,
                                   OBJECT_SPRITE_INDEX_battle_initForwardSpriteAndCollision_80D729C,
                                   (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* start the animation; the mismatched copy marks it as newly changed */
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    obj->CurAnim = START_ANIMATION_battle_initForwardSpriteAndCollision_80D729C;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj,
                                             START_ANIMATION_battle_initForwardSpriteAndCollision_80D729C);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    sprite_update_frame((ObjectHeader *)obj);

    set_coordinates_from_panels(obj);

    /* move toward the front at a fixed speed (16.16 fixed point) */
    u32 direction = front_direction_of(obj).facing_multiplier;
    obj->XVelocity = (direction * FORWARD_PIXELS_PER_FRAME) << 16;

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    u32 frozen_self_flags = COLLISION_TARGET_TYPE_TABLE;
    setup_collision_data_reporting_frozen_flags(
        collision, obj, obj, COLLISION_SELF_TYPE_TABLE, COLLISION_TARGET_TYPE_TABLE,
        COLLISION_HIT_MODIFIER_battle_initForwardSpriteAndCollision_80D729C, &frozen_self_flags);
    present_collision_data(obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    /* presenting the collision leaves the new collision data for the update */
    update_destroy_on_hit(obj);
}

/* battle_initForwardSpriteAndCollision_80D729C(r5 = battle object) */
Next battle_initForwardSpriteAndCollision_80D729C(void) {
    u32 object = R5;
    init_object_80D729C(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_updateDestroyOnHit ── */
SfxDelayResult tick_sfx_delay(BattleObject *obj, u32 sfx_param);
WaitFramesResult step_wait_frames(BattleObject *obj, u32 *shadow_mask);
u32 move_x_and_destroy_offscreen(BattleObject *obj_addr, BattleObject *obj);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* CurAction values (byte offsets into the handler table) */
enum { CHARGER_SOUND_AND_WAIT = 0, CHARGER_WAIT = 4, CHARGER_RUN = 8 };

/* Runs the current action. Returns the collision flags that the original hands on: what the action leaves in
 * the register, which is its own table word when it leaves the register alone. */
static u32 run_charger_action(BattleObject *object) {
    u32 flags = off_80D734C[object->CurAction / sizeof(*off_80D734C)];
    switch (object->CurAction) {
    case CHARGER_SOUND_AND_WAIT:
        tick_sfx_delay(object, 0);
        break;
    case CHARGER_WAIT:
        step_wait_frames(object, &flags);
        break;
    case CHARGER_RUN:
        flags = move_x_and_destroy_offscreen(object, object);
        break;
    default: /* past the handler table */
        break;
    }
    return flags;
}

/* Per-frame update of an object that charges ahead: take its collision off the panels, run its current action
 * and put the collision back. Any hit destroys it, with an effect and a sound. */
void update_destroy_on_hit(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (object->CollisionDataPtr->FlagsFromCollision == 0) {
        run_charger_action(object);
        present_collision_data(object);
        return;
    }
    spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord, 0);
    play_sound_effect(SOUND_UNK_85, 0);
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* object_updateDestroyOnHit(r5 = battle object) */
Next object_updateDestroyOnHit(void) {
    update_destroy_on_hit(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objPlaySfxDelay ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_objPlaySfxDelay(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SFX_OBJ_DELAY = 0x13 + 0xFF, /* sound effect played when the delay starts */
    SFX_DELAY_FRAMES = 0xE,      /* initial timer value */
    SFX_DELAY_NEXT_ACTION = 4
};

/* Play a sound effect, wait for the timer to run out, then move the battle object
 * on to its next action. sfx_param is passed through to PlaySoundEffect. */
SfxDelayResult tick_sfx_delay(BattleObject *obj, u32 sfx_param) {
    SfxDelayResult result;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = SFX_DELAY_FRAMES;
        call_PlaySoundEffect_battle_objPlaySfxDelay(SFX_OBJ_DELAY, sfx_param);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.timer_before = obj->Timer;
    result.timer_after = result.timer_before - 1;
    obj->Timer = result.timer_after;

    if ((s32)result.timer_after < 0) {
        /* Delay over: switch action and restart its phase state. */
        obj->CurAction = SFX_DELAY_NEXT_ACTION;
        result.timer_after = 0;
        obj->CurPhaseAndPhaseInitialized = result.timer_after;
    }
    return result;
}

Next battle_objPlaySfxDelay(void) {
    SfxDelayResult result = tick_sfx_delay(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_waitFramesActionEnd ── */
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);

enum {
    WAIT_FRAMES_ANIM = 1, /* animation shown while the object waits */
};

/* Hold the object for its Param2 frames, then end the current action.
 * The first call switches to the waiting animation, shows the shadow and loads the timer.
 * When the timer runs out, the object moves to action 8 with its phase reset.
 * shadow_mask receives the mask left by turning the shadow on; later calls leave it unchanged.
 * Returns the frame count before and after this step. */
WaitFramesResult step_wait_frames(BattleObject *obj, u32 *shadow_mask) {
    WaitFramesResult result;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = WAIT_FRAMES_ANIM;
        *shadow_mask = set_sprite_shadow_flags((ObjectHeader *)obj).mask;
        obj->Timer = obj->Param2;
        /* PhaseInitialized value once the countdown is loaded */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.timer_before = obj->Timer;
    result.new_timer = result.timer_before - 1;
    obj->Timer = result.new_timer;

    if ((s32)result.new_timer < 0) {
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
        result.new_timer = 0;
    }
    return result;
}

/* object_waitFramesActionEnd: battle object in, shadow mask out when the wait starts */
Next object_waitFramesActionEnd(void) {
    u32 shadow_mask = R1;
    step_wait_frames(G(BattleObject, R5), &shadow_mask);
    R1 = shadow_mask;
    RETURN_TO_CALLER();
}

/* ── battle_stepForwardUntilOffEdge_80D73AC ── */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Off-field limit: whole-pixel X must stay within -0x96..+0x96 of the field centre. */
#define OFFSCREEN_X_LIMIT 0x96
#define OFFSCREEN_X_RANGE (OFFSCREEN_X_LIMIT * 2)

/* Advance a horizontally moving object by one frame; destroy it once it leaves the field.
 * Returns the width of the allowed X range while the object stays on the field, else 0. */
u32 move_x_and_destroy_offscreen(BattleObject *obj_addr, BattleObject *obj) {
    /* The position is a whole 16.16 fixed-point word starting at X, which the header declares as u16. */
    u32 *x_fixed = (u32 *)&obj->X;

    *x_fixed += obj->XVelocity;
    set_panels_from_object(obj_addr);
    update_collision_panels_object_updateCollisionPanels(obj_addr);

    /* Bias the pixel part so one unsigned compare checks both sides. */
    u32 biasedX = ((s32)*x_fixed >> 16) + OFFSCREEN_X_LIMIT;
    u32 range = OFFSCREEN_X_RANGE;
    u32 result = range;

    if (biasedX > range) {
        clear_collision_region_object_clearCollisionRegion(obj_addr);
        result = 0;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return result;
}

Next battle_stepForwardUntilOffEdge_80D73AC(void) {
    u32 return_addr = LR;
    u32 kept_first = R4;
    u32 kept_second = R6;
    R1 = move_x_and_destroy_offscreen(G(BattleObject, R5), G(BattleObject, R5));
    R4 = kept_first;
    R6 = kept_second;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectId91 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_OBJECT_INDEX_battle_spawnObjectId91 = 0x91,
};

/* Spawn type-3 object 0x91 on panel (panelX, panelY) with the given element and
 * damage, taking its alliance and facing from `parent`. Returns the parent's
 * address. */
u32 spawn_object_91(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                    u32 damage) {
    SpawnedBattleObject spawned =
        spawn_type3(SPAWNED_OBJECT_INDEX_battle_spawnObjectId91, panelY, element, spawnZ, spawnParams);
    BattleObject *object = spawned.object;

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return (uintptr_t)parent;
}

Next battle_spawnObjectId91(void) {
    R5 = spawn_object_91(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── t3_0x92_80D7400 ── */
/* the handlers of off_80D7414 (typed functions, called directly) */
void init_projectile_attack(BattleObject *self);
void update_with_hit_shake(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Run one frame of a projectile attack object. CurState is a byte offset into
 * the handler table: init, update (with hit shake), destroy. */
static void run_projectile_attack(BattleObject *obj) {
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_projectile_attack(obj);
        break;
    case CUR_STATE_UPDATE:
        update_with_hit_shake(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf736b510) */
        break;
    }
}

/* t3_0x92_80D7400(r5 = battle object) */
Next t3_0x92_80D7400(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    run_projectile_attack(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_initProjectileAttack ── */
void set_coordinates_from_panels(BattleObject *battleObject);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
SpriteCollisionInit init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(u32 packed_anim,
                                                                                          u32 packed_collision,
                                                                                          BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
FrontDirection front_direction_of(BattleObject *obj);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_with_hit_shake(BattleObject *obj);

enum {
    PROJECTILE_SPRITE_ARGS = 0x1040403,
    PROJECTILE_COLLISION_ARGS = 0x6050300,  /* used when Param3 is nonzero */
    PROJECTILE_COLLISION_PLAIN = 0x6050100, /* used when Param3 is zero */
    PROJECTILE_HIT_EFFECT = 0xA,
    PROJECTILE_SOUND_battle_initProjectileAttack = 0x120,
    PROJECTILE_PUFF_EFFECT = 0x14,
    PROJECTILE_PUFF_Z_OFFSET = 0x100000,
    PROJECTILE_DEFAULT_PANELS = 3,
    PROJECTILE_HEAD_START_FRAMES = 2, /* frames of travel applied at launch */
    OPPOSING_EDGE_COLUMN = 7,         /* target column for alliance 0 */
    PANEL_WIDTH_FIXED = 0x280000      /* 40 pixels in 16.16 */
};

/* Set up a newly spawned projectile attack object and run its first update.
 * If it spawned off the field, or its sprite/collision could not be set up,
 * leave a puff effect and free the object instead. */
void init_projectile_attack(BattleObject *self) {
    bool ready = false;

    set_coordinates_from_panels(self);
    if (check_current_panel(self).resultX != 0) {
        u32 collision_args = PROJECTILE_COLLISION_ARGS;
        if (self->Param3 == 0) {
            collision_args = PROJECTILE_COLLISION_PLAIN;
        }
        ready = init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(PROJECTILE_SPRITE_ARGS,
                                                                                      collision_args, self)
                    .created != 0;
    }

    if (!ready) {
        u32 x = self->XCoord;
        u32 y = self->YCoord;
        u32 z = self->ZCoord;
        spawn_effect_object_0(x, y, z + PROJECTILE_PUFF_Z_OFFSET, PROJECTILE_PUFF_EFFECT);
        release_battle_object_memory(self);
        return;
    }

    self->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_palette(self->Param1, (ObjectHeader *)self);

    /* Param2 selects the speed; the X velocity points the way the object faces. */
    u32 direction = front_direction_of(self).facing_multiplier;
    u32 speed = byte_80D74D4[self->Param2];
    self->YVelocity = speed;
    u32 x_velocity = speed * direction;
    self->XVelocity = x_velocity;
    self->XCoord += x_velocity * PROJECTILE_HEAD_START_FRAMES;

    set_collision_hit_effect(self, PROJECTILE_HIT_EFFECT);

    /* Travel distance in panels: fixed, or (with Param4) up to a column
     * determined by the alliance. */
    u32 panels = PROJECTILE_DEFAULT_PANELS;
    if (self->Param4 != 0) {
        u32 target_column = (self->Alliance ^ 1) * OPPOSING_EDGE_COLUMN;
        panels = target_column - self->PanelX;
        if ((s32)panels < 0) {
            panels = -panels;
        }
    }

    /* Timer = frames needed to cover that distance. */
    u32 divisor = self->YVelocity;
    u32 distance = PANEL_WIDTH_FIXED * panels - divisor * PROJECTILE_HEAD_START_FRAMES;
    BiosDivision travel = bios_divide(distance, divisor);
    self->Timer = travel.quotient + 1;

    present_collision_data(self);
    play_sound_effect(PROJECTILE_SOUND_battle_initProjectileAttack, panels);

    self->CurState = CUR_STATE_UPDATE;
    update_with_hit_shake(self);
}

/* battle_initProjectileAttack(r5 = projectile object); other outputs are left by the callees */
Next battle_initProjectileAttack(void) {
    u32 object_address = R5;
    u32 update_context = R4;
    init_projectile_attack(G(BattleObject, R5));
    R4 = update_context;
    R5 = object_address;
    RETURN_TO_CALLER();
}

/* ── object_updateWithHitShake ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
void step_move_x_timer(BattleObject *object);
void tick_despawn_timer_battle_tickDespawnTimer(BattleObject *obj);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
highlight_result highlight_panel(u32 column, u32 row);
u32 present_collision_data(BattleObject *battle_object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

enum {
    RAMMER_RECOIL_DISTANCE = 40 << 16, /* the first hit holds it for this distance at its Y speed, 16.16 */
    RAMMER_EXTRA_FRAMES = 2,
    RAMMER_SHAKE_MAGNITUDE = 1,
    RAMMER_SHAKE_FRAMES = 30,
    RAMMER_OWN_REGION = 1, /* region it claims again once it has left the panel of its last hit */
};

/* CurAction values (byte offsets into the handler table) */
enum { RAMMER_MOVE = 0, RAMMER_DESPAWN = 4 };

/* A hit takes the collision region away until the object leaves this panel (kept in ExtraWord60). The first
 * hit (noted in ExtraWord64) also sets the timer and shakes the camera. */
static void react_to_rammer_hit(BattleObject *object) {
    object->ExtraWord60 = object->PanelXY;
    clear_collision_region_object_clearCollisionRegion(object);
    if (object->ExtraWord64 == 0) {
        object->TimerAndTimer2 = bios_divide(RAMMER_RECOIL_DISTANCE, object->YVelocity).quotient + RAMMER_EXTRA_FRAMES;
        camera_initShakeEffect(RAMMER_SHAKE_MAGNITUDE, RAMMER_SHAKE_FRAMES);
        object->ExtraWord64 = 1;
    }
}

/* Per-frame update of a ramming object: take its collision off the panels, react to a hit, run its current
 * action, highlight its panel, advance its sprite and put the collision back. */
void update_with_hit_shake(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        react_to_rammer_hit(object);
    }

    switch (object->CurAction) {
    case RAMMER_MOVE:
        step_move_x_timer(object);
        break;
    case RAMMER_DESPAWN:
        tick_despawn_timer_battle_tickDespawnTimer(object);
        break;
    default: /* past the handler table */
        break;
    }

    bool region_lost = object->CollisionDataPtr->Region == 0 && object->CurAction != RAMMER_DESPAWN &&
                       object->CurState != CUR_STATE_DESTROY;
    if (!region_lost || object->PanelXY != object->ExtraWord60) {
        if (region_lost) {
            set_collision_region_object_setCollisionRegion(object, RAMMER_OWN_REGION);
        }
        highlight_panel(object->PanelX, object->PanelY);
    }
    update_object_sprite_object_updateSprite(object);
    present_collision_data(object);
}

/* object_updateWithHitShake(r5 = battle object) */
Next object_updateWithHitShake(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    update_with_hit_shake(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepMoveXTimer ── */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Timer reload and next action once the horizontal movement has run out. */
enum { MOVE_X_RELOAD_TIMER = 0x1E, MOVE_X_NEXT_ACTION = 4 };

/* Move the object horizontally by its X velocity for one frame, then count its timer down. When the
 * timer runs out, reload it, remove the object's collision region and switch to the next action,
 * starting at its first phase. */
void step_move_x_timer(BattleObject *object) {
    /* The X position is a full 32-bit value starting at the X member. */
    u32 *position_x = (u32 *)&object->X;
    *position_x += object->XVelocity;

    set_panels_from_object(object);
    update_collision_panels_object_updateCollisionPanels(object);

    if (--object->Timer == 0) {
        object->Timer = MOVE_X_RELOAD_TIMER;
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurAction = MOVE_X_NEXT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battle_stepMoveXTimer(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    step_move_x_timer(G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_tickDespawnTimer ── */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);

enum {
    DESPAWN_BLINK_PHASE = 0x02 /* timer bit that selects the visible half of the blink */
};

/* Blink the object while its despawn timer counts down.  It is destroyed when
 * the timer reaches zero, or at once if it is not on a valid panel. */
void tick_despawn_timer_battle_tickDespawnTimer(BattleObject *obj) {
    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(obj);

    if (panel.resultX != 0) {
        /* Hide the sprite, then show it again during the visible half of the blink. */
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        if (obj->Timer & DESPAWN_BLINK_PHASE) {
            obj->Flags |= OBJECT_FLAG_VISIBLE;
        }

        if (--obj->Timer != 0) {
            return;
        }
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_tickDespawnTimer(r5 = battle object) */
Next battle_tickDespawnTimer(void) {
    tick_despawn_timer_battle_tickDespawnTimer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3AndInit_80D75D4 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);

enum { SPAWNED_OBJECT_ID_sub_80D75D4 = 0x92 };

/* Spawn type-3 battle object #0x92 and, if a slot was free, give it its basic
 * battle setup (panel position and element) with the caller's object as parent. */
void spawn_object_92(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                     u32 damageCounterDisabler) {
    SpawnedBattleObject spawned = spawn_type3(SPAWNED_OBJECT_ID_sub_80D75D4, panelY, element, spawnZ, spawnParams);

    if (spawned.object != 0) {

        basic_battle_object_initialize(spawned.object, panelX, panelY, element, parent, damageCounterDisabler);
    }
}

Next battleObject_spawnType3AndInit_80D75D4(void) {
    u32 element = R2;
    u32 parent = R5;
    spawn_object_92(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t3_0x93_80D75FC ── */
void init_static_actor(BattleObject *obj, u32 r8);
void update_static_actor(u32 r4, ObjectHeader *r5, u32 r8, u32 r9, u32 r11, u32 r12);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Run the handler for the static actor's current state.
 * The extra values are handed through to the init and update handlers.
 * Returns the object address, or what the destroy handler leaves in its place. */
static u32 run_static_actor_state(BattleObject *object, u32 object_address, u32 update_value, u32 handler_value_a,
                                  u32 handler_value_b, u32 handler_value_c, u32 handler_value_d) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_static_actor(object, handler_value_a);
        break;
    case CUR_STATE_UPDATE:
        update_static_actor(update_value, (ObjectHeader *)object, handler_value_a, handler_value_b, handler_value_c,
                            handler_value_d);
        break;
    case CUR_STATE_DESTROY: /* static actor state destroy */
        return release_battle_object_object_genericDestroy(object);
    default:
        break; /* past the handler table: not a valid state */
    }
    return object_address;
}

/* t3_0x93_80D75FC(r5 = battle object) */
Next t3_0x93_80D75FC(void) {
    u32 kept_r9 = R9, kept_r11 = R11;
    R5 = run_static_actor_state(G(BattleObject, R5), R5, R4, R8, R9, R11, R12);
    R9 = kept_r9, R11 = kept_r11;
    RETURN_TO_CALLER();
}

/* ── battleObject_initStaticActor_80D761C ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
AngleResult calc_angle(u32 first, u32 second);
PolarVector polar_vector(u32 angleIndex, u32 scale);
TargetApproach calc_target_approach(Rec_calc_target_approach_position *position, u32 targetX, u32 targetY, u32 targetZ,
                                    u32 speed, u32 accel, u32 currentY);
CollisionAlloc create_collision_data(BattleObject *object);
DispatchDestroyResult dispatch_destroy_events_with_checked_battle_flag(BattleObject *dispatch_state,
                                                                       u32 *checked_battle_flag);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);
void update_static_actor(u32 update_value, ObjectHeader *header, u32 context_a, u32 context_b, u32 context_c,
                         u32 context_d);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

#define STATIC_ACTOR_SPRITE_LOAD_FLAGS                              0x80
#define STATIC_ACTOR_SPRITE_CATEGORY                                4
#define STATIC_ACTOR_SPRITE_INDEX                                   0xD
#define STATIC_ACTOR_PALETTE_STRIDE                                 3 /* palettes per variant */
#define STATIC_ACTOR_NAME_ID                                        0xEB
#define STATIC_ACTOR_MAX_HP                                         0xFA0
#define STATIC_ACTOR_LIFETIME                                       0xB4
#define STATIC_ACTOR_SPEED                                          0x2C000
#define STATIC_ACTOR_GRAVITY                                        0xFFFFD800u
#define DAMAGE_DOUBLE_FLAG                                          0x8000
#define DAMAGE_PRESERVED_BITS                                       0x7000
#define DAMAGE_VALUE_MASK                                           0xFFF
#define SELF_COLLISION_TYPE_battleObject_initStaticActor_80D761C    0x4F
#define TARGET_COLLISION_TYPE_battleObject_initStaticActor_80D761C  0xF
#define COLLISION_HIT_MODIFIER_battleObject_initStaticActor_80D761C 3
#define STAMINA_COUNTER_DISABLE_VALUE                               0x1E
#define STATIC_ACTOR_HIT_EFFECT                                     0xA
#define STATUS_SLOT_REQUEST                                         (-0x10)
#define STATUS_SLOT_KIND                                            3

/* Initialise a static actor (a projectile-like object that flies to a target panel).
 * If it has no flight time it snaps to the target and is destroyed; otherwise it gets
 * HP and collision data, enters its update state and runs its first update.
 * The context values are handed on to that update. */
static void init_and_update_static_actor(BattleObject *obj, u32 context_b, u32 context_c, u32 context_d) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Sprite setup */
    load_object_sprite_sprite_load(STATIC_ACTOR_SPRITE_LOAD_FLAGS, STATIC_ACTOR_SPRITE_CATEGORY,
                                   STATIC_ACTOR_SPRITE_INDEX, header);
    obj->CurAnimAndCurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0); /* animation: the first one */
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);
    set_sprite_palette(obj->Param1 * STATIC_ACTOR_PALETTE_STRIDE, header);

    obj->NameID = STATIC_ACTOR_NAME_ID;

    /* Target panel from parameters */
    u32 panelX = obj->Param3;
    obj->FuturePanelX = panelX;
    u32 panelY = obj->Param4;
    obj->FuturePanelY = panelY;
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(panelX, panelY);

    /* Direction and horizontal velocity toward the target */
    Rec_calc_target_approach_position *position = (Rec_calc_target_approach_position *)&obj->XCoord;
    u32 currentX = position->unk_00;
    u32 currentY = position->unk_04;
    u32 deltaX = target.x - currentX;
    u32 deltaY = target.y - currentY;
    u32 angle = calc_angle(deltaY, deltaX).angle;
    obj->DirectionAngle = angle;
    PolarVector velocity = polar_vector(angle, STATIC_ACTOR_SPEED);
    obj->XVelocity = velocity.cosOut;
    obj->YVelocity = velocity.negSinOut;

    /* Vertical velocity and flight time */
    TargetApproach approach =
        calc_target_approach(position, target.x, target.y, 0, STATIC_ACTOR_SPEED, STATIC_ACTOR_GRAVITY, currentY);
    obj->ZVelocity = approach.zVelocity;
    obj->Timer = approach.frames;

    u32 checkedBattleFlag = 0;
    u32 listCount;
    u32 listLastEntry;

    if (approach.frames == 0) {
        /* No flight time: snap to the target position and destroy */
        PanelPos_object_getCoordinatesForPanels landing = panel_to_screen_coords(obj->Param3, obj->Param4);
        position->unk_00 = landing.x;
        position->unk_04 = landing.y;
        position->unk_08 = 0;
        dispatch_destroy_events_with_checked_battle_flag(obj, &checkedBattleFlag);
        clear_battle_object_list((uintptr_t)obj, &listCount, &listLastEntry);
        destroy_and_report_slot_release(obj);
        return;
    }

    /* Double the damage value if the flag is set */
    u32 damage = obj->Damage;
    if (damage & DAMAGE_DOUBLE_FLAG) {
        damage = ((damage & DAMAGE_VALUE_MASK) << 1) | (damage & DAMAGE_PRESERVED_BITS);
        obj->Damage = damage;
    }

    /* Hit points */
    u32 hp = STATIC_ACTOR_MAX_HP;
    obj->MaxHP = hp;
    hp -= obj->Damage & DAMAGE_VALUE_MASK;
    obj->HP = hp;
    obj->ExtraWord6c = hp;
    obj->Timer = STATIC_ACTOR_LIFETIME;

    CollisionAlloc created = create_collision_data(obj);
    if (created.data == NULL) {
        /* Could not allocate collision data: destroy and free */
        dispatch_destroy_events_with_checked_battle_flag(obj, &checkedBattleFlag);
        clear_battle_object_list((uintptr_t)obj, &listCount, &listLastEntry);
        release_battle_object_memory(obj);
        return;
    }

    u32 frozenSelfFlags = TARGET_COLLISION_TYPE_battleObject_initStaticActor_80D761C;
    setup_collision_data_reporting_frozen_flags(
        created.data, obj, obj, SELF_COLLISION_TYPE_battleObject_initStaticActor_80D761C,
        TARGET_COLLISION_TYPE_battleObject_initStaticActor_80D761C,
        COLLISION_HIT_MODIFIER_battleObject_initStaticActor_80D761C, &frozenSelfFlags);

    CollisionData *collision = obj->CollisionDataPtr;
    u32 variant = obj->Param1;
    collision->SelfDamage = dword_80D7748[variant];
    collision->StaminaDamageCounterDisabler = STAMINA_COUNTER_DISABLE_VALUE;

    clear_collision_region_object_clearCollisionRegion(obj);
    set_collision_hit_effect(obj, STATIC_ACTOR_HIT_EFFECT);
    present_collision_data(obj);

    claim_status_slot(STATUS_SLOT_REQUEST, STATUS_SLOT_KIND, obj);

    obj->CurState = CUR_STATE_UPDATE;
    /* The first context value of the update is the presented collision data. */
    update_static_actor(approach.speed, header, (uintptr_t)collision, context_b, context_c, context_d);
}

/* Entry for the object's state dispatcher. Its context value is replaced by the
 * collision data before the first update reads it. */
void init_static_actor(BattleObject *obj, u32 context_a) {
    (void)context_a;
    init_and_update_static_actor(obj, 0, 0, 0);
}

/* battleObject_initStaticActor_80D761C(r5 = object, r9, r11, r12) */
Next battleObject_initStaticActor_80D761C(void) {
    u32 kept_r9 = R9, kept_r11 = R11;
    init_and_update_static_actor(G(BattleObject, R5), R9, R11, R12);
    R9 = kept_r9, R11 = kept_r11;
    RETURN_TO_CALLER();
}

/* ── battle_updateStaticActor ── */
void finish_collision_hit_reaction(u32 entry_r4, BattleObject *object);
void spawn_collision_effect(BattleObject *object);
void count_down_object_timer(BattleObject *object);
void run_cur_action_state(u32 *actionTable, u32 r2, u32 r3, u32 r4, BattleObject *obj, u32 r8, u32 r9, u32 r11,
                          u32 r12);
void commit_static_actor_damage(BattleObject *actor);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
u32 present_collision_data(BattleObject *battle_object);

enum { STATIC_ACTOR_MIN_HP = 0xBB9, STATIC_ACTOR_DAMAGE_MASK = 0xFFF };

/* Per-frame update of a static actor (an object that stays put and has its HP managed by the game). */
void update_static_actor(u32 update_value, ObjectHeader *header, u32 context_a, u32 context_b, u32 context_c,
                         u32 context_d) {
    BattleObject *actor = (BattleObject *)header;

    header->Flags |= OBJECT_FLAG_VISIBLE;

    finish_collision_hit_reaction(update_value, actor);
    spawn_collision_effect(actor);
    count_down_object_timer(actor);

    /* Run the current action state through the static actor state table (a ROM table known by its address) */
    run_cur_action_state(static_actor_handlers, 0, 0, update_value, actor, context_a, context_b, context_c, context_d);

    /* Static actors never drop below the minimum HP */
    if (actor->HP <= STATIC_ACTOR_MIN_HP) {
        actor->HP = STATIC_ACTOR_MIN_HP;
    }

    commit_static_actor_damage(actor);

    /* If the actor tracks damage in its extra vars, derive HP from max HP minus damage */
    if (actor->ExtraWord64 != 0) {
        u32 hp = actor->MaxHP - (actor->Damage & STATIC_ACTOR_DAMAGE_MASK);
        actor->HP = hp;
        actor->ExtraWord6c = hp;
    }

    update_object_sprite_frame(actor, 0, 0, 0);
    present_collision_data(actor);
}

/* battle_updateStaticActor(r4, r5 = object, r8, r9, r11, r12) */
Next battle_updateStaticActor(void) {
    u32 kept_r4 = R4, kept_r6 = R6, kept_r7 = R7, kept_r9 = R9, kept_r11 = R11, kept_lr = LR;
    update_static_actor(R4, G(ObjectHeader, R5), R8, R9, R11, R12);
    R4 = kept_r4, R6 = kept_r6, R7 = kept_r7, R9 = kept_r9, R11 = kept_r11, LR = kept_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickFallToPanelOrDestroy_80D77D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80D77D4;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80D77D4 call_object_getCoordinatesForPanels_sub_80D77D4(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80D77D4){result.x, result.y};
}

u32 check_current_panel_solid(BattleObject *obj);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_sub_80D77D4;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_sub_80D77D4 call_PlaySoundEffect_sub_80D77D4(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_sub_80D77D4){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_sub_80D77D4(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_80D77D4(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80D77D4(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: battle_spawnType4Object14_80E1D7A calls its typed function spawn_type4_object directly (C values, no guest registers) */
static inline void call_sub_80E1D7A_sub_80D77D4(u32 x, u32 y, u32 z, u32 params) {
    spawn_type4_object(x, y, z, params);
}

u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);
/* generated wrapper: battle_statusListReleaseSlot_801DD34 calls its typed function release_matching_slot directly (C values, no guest registers) */
static inline void call_battle_statusListReleaseSlot_801DD34_sub_80D77D4(u32 target) {
    u32 slot;
    u32 remaining;
    release_matching_slot(target, &slot, &remaining);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_80D77D4(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
/* generated wrapper: clearEntryOfBattleStateBattleObjectList_800F656 calls its typed function clear_battle_object_list directly (C values, no guest registers) */
static inline void call_clearEntryOfBattleStateBattleObjectList_800F656_sub_80D77D4(u32 object) {
    u32 count;
    u32 lastEntry;
    clear_battle_object_list(object, &count, &lastEntry);
}

DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);

enum {
    GRAVITY = 0x2800, /* downward pull on Z velocity per frame */
    SFX_LAND = 0xC0,
    LANDING_SOUND_PARAM = 0,
    LANDING_SHAKE_MAGNITUDE_battleObject_tickFallToPanelOrDestroy_80D77D4 = 1,
    LANDING_SHAKE_FRAMES_battleObject_tickFallToPanelOrDestroy_80D77D4 = 15,
    LANDED_COLLISION_REGION_battleObject_tickFallToPanelOrDestroy_80D77D4 = 1,
    ACTION_LANDED_battleObject_tickFallToPanelOrDestroy_80D77D4 = 9
};

/* Update a thrown object: fly in an arc until the timer runs out or it reaches the ground,
 * then snap to the target panel. On a solid panel it lands (sound, screen shake, collision
 * on); on a hole it is destroyed. */
static void update_falling_object_sub_80D77D4(BattleObject *obj) {
    if (--obj->Timer != 0) {
        u32 x_velocity = obj->XVelocity;
        u32 y_velocity = obj->YVelocity;
        u32 z_velocity = obj->ZVelocity - GRAVITY;
        obj->ZVelocity = z_velocity;

        u32 x = obj->XCoord + x_velocity;
        u32 y = obj->YCoord + y_velocity;
        s32 z = obj->ZCoord + z_velocity;
        if (z > 0) {
            /* still airborne */
            obj->XCoord = x;
            obj->YCoord = y;
            obj->ZCoord = z;
            return;
        }
    }

    /* Touch down: move the object and its collision onto the target panel */
    u32 panel_x = obj->Param3;
    u32 panel_y = obj->Param4;
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    CollisionData *collision = obj->CollisionDataPtr;
    collision->PanelX = panel_x;
    collision->PanelY = panel_y;

    call_object_getCoordinatesForPanels_result_sub_80D77D4 coords =
        call_object_getCoordinatesForPanels_sub_80D77D4(panel_x, panel_y);
    obj->XCoord = coords.x;
    obj->YCoord = coords.y;
    obj->ZCoord = 0;

    if (check_current_panel_solid(obj) != 0) {
        call_PlaySoundEffect_sub_80D77D4(SFX_LAND, LANDING_SOUND_PARAM);
        call_camera_initShakeEffect_80302a8_sub_80D77D4(
            LANDING_SHAKE_MAGNITUDE_battleObject_tickFallToPanelOrDestroy_80D77D4,
            LANDING_SHAKE_FRAMES_battleObject_tickFallToPanelOrDestroy_80D77D4);
        call_object_setCollisionRegion_sub_80D77D4(
            LANDED_COLLISION_REGION_battleObject_tickFallToPanelOrDestroy_80D77D4, obj);

        obj->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        obj->CurAction = ACTION_LANDED_battleObject_tickFallToPanelOrDestroy_80D77D4;
        obj->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    /* Fell onto a hole: release everything and destroy the object */
    call_object_setCoordinatesFromPanels_sub_80D77D4(obj);
    call_sub_80E1D7A_sub_80D77D4(obj->XCoord, obj->YCoord, 0, 0);
    call_battle_statusListReleaseSlot_801DD34_sub_80D77D4((uintptr_t)obj);
    call_object_clearCollisionRegion_sub_80D77D4(obj);
    call_clearEntryOfBattleStateBattleObjectList_800F656_sub_80D77D4((uintptr_t)obj);
    dispatch_destroy_events(obj);
    obj->CurState = CUR_STATE_DESTROY;
}

/* battleObject_tickFallToPanelOrDestroy_80D77D4(r5 = battle object) */
Next battleObject_tickFallToPanelOrDestroy_80D77D4(void) {
    update_falling_object_sub_80D77D4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_noop_80D7878 ── */
/* battle_noop_80D7878: empty stub. It does nothing in game terms and returns at once. */
static void do_nothing(void) {
}

Next battle_noop_80D7878(void) {
    do_nothing();
    RETURN_TO_CALLER();
}

/* ── battle_releaseStatusSlotThenDestroyOrRunPhase_80D787C ── */
BattleOverResult check_battle_over(void);
u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);
DestroyFlags_battle_runObjectDestroy run_object_destroy_battle_runObjectDestroy(BattleObject *object, bool carry,
                                                                                bool overflow);
RunPhaseHandlerResult run_object_phase_object_runPhaseHandler(BattleObject *object, u32 objectAddress,
                                                              u32 chipAttackInput);

/* Per-frame update of a battle object that holds a status-list slot: release the slot, then
 * destroy the object if battle_isBattleOver returns nonzero or its second extra-variable word
 * is zero; otherwise run its phase handler.
 * The release status, released slot and battle state are stored before either of those runs,
 * because the code further down picks them up. */
static void update_or_destroy_object(BattleObject *object, BattleObject *objectAddress, u32 *releaseStatus,
                                     u32 *releasedSlot, u32 *battleStateAddress, bool carry, bool overflow) {
    u32 slotsRemaining;
    release_matching_slot((uintptr_t)objectAddress, releasedSlot, &slotsRemaining);
    *releaseStatus = 1;

    BattleOverResult battle = check_battle_over();
    *battleStateAddress = (uintptr_t)battle.battleState;

    if (battle.result != 0 || object->ExtraWord64 == 0) {
        run_object_destroy_battle_runObjectDestroy(objectAddress, carry, overflow);
    } else {
        /* the phase handler's chip attack input is the slot left by the release */
        run_object_phase_object_runPhaseHandler(object, (uintptr_t)objectAddress, *releasedSlot);
    }
}

/* battle_releaseStatusSlotThenDestroyOrRunPhase_80D787C(r5 = battle object) */
Next battle_releaseStatusSlotThenDestroyOrRunPhase_80D787C(void) {
    update_or_destroy_object(G(BattleObject, R5), G(BattleObject, R5), &R1, &R2, &R3, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_runObjectDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_runObjectDestroy(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

u32 get_object_flags2(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_battle_runObjectDestroy(BattleObject *object) {
    return get_object_flags2(object);
}

void spawn_with_object_attrs(u32 attrs, BattleObject *object);
/* generated wrapper: battle_buildSpawnAttrsFromObject calls its typed function spawn_with_object_attrs directly (C values, no guest registers) */
static inline void call_battle_buildSpawnAttrsFromObject_battle_runObjectDestroy(u32 attrs, BattleObject *object) {
    spawn_with_object_attrs(attrs, object);
}

BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
/* generated wrapper: battle_objectDestroyBlinkStep calls its typed function destroy_blink_step directly (C values, no guest registers) */
static inline u32 call_battle_objectDestroyBlinkStep_battle_runObjectDestroy(u32 status, BattleObject *object) {
    return destroy_blink_step(status, object).state;
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_runObjectDestroy(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline u32 call_battle_isTimeStop_battle_runObjectDestroy(void) {
    return battle_time_stop_flag();
}

DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
/* generated wrapper: battle_dispatchDestroyEvents_802EF5C calls its typed function dispatch_destroy_events directly (C values, no guest registers) */
static inline void call_battle_dispatchDestroyEvents_802EF5C_battle_runObjectDestroy(u32 dispatch_state) {
    dispatch_destroy_events(G(BattleObject, dispatch_state));
}

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
/* generated wrapper: clearEntryOfBattleStateBattleObjectList_800F656 calls its typed function clear_battle_object_list directly (C values, no guest registers) */
static inline void call_clearEntryOfBattleStateBattleObjectList_800F656_battle_runObjectDestroy(u32 object) {
    u32 count;
    u32 lastEntry;
    clear_battle_object_list(object, &count, &lastEntry);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battle_runObjectDestroy(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);
typedef struct {
    bool z;
    bool n;
    bool c;
    bool v;
} call_battle_statusListReleaseSlot_801DD34_result;
/* generated wrapper: battle_statusListReleaseSlot_801DD34 calls its typed function release_matching_slot directly (C values, no guest registers) */
static inline call_battle_statusListReleaseSlot_801DD34_result call_battle_statusListReleaseSlot_801DD34(u32 target) {
    u32 slot;
    u32 remaining;
    u32 result = release_matching_slot(target, &slot, &remaining);
    return (call_battle_statusListReleaseSlot_801DD34_result){result == 0, (s32)result < 0, true, false};
}

#define FLAG2_SPECIAL_DESTROY_battle_runObjectDestroy 0x8000
#define FLAG2_ATTR_BURST_battle_runObjectDestroy      0x300000
#define NEGATIVE_FLAGS_VALUE_battle_runObjectDestroy  0x80000000u

enum {
    ATTR_BURST_SPAWN_ATTRS_battle_runObjectDestroy = 0xA,
    BLINK_END_EFFECT_battle_runObjectDestroy = 0x14,
    BLINK_END_EFFECT_Z_RAISE_battle_runObjectDestroy = 0xC0000
};

/* Spawn a destruction effect at the object's position, raised by zOffset.
 * Returns the Y coordinate the effect was spawned at. */
static u32 spawn_effect_battle_runObjectDestroy(BattleObject *object, u32 zOffset, u32 effect) {
    /* the position is three consecutive words: X, Y, Z */
    const u32 *position = (const u32 *)&object->X;
    u32 x = *position++;
    u32 y = *position++;
    u32 z = *position;
    spawn_effect_object_0(x, y, z + zOffset, effect);
    return y;
}

/* Take the object out of battle: destroy events, object list, panel reservation and status slot. */
static DestroyFlags_battle_runObjectDestroy remove_object_battle_runObjectDestroy(BattleObject *object) {
    call_battle_dispatchDestroyEvents_802EF5C_battle_runObjectDestroy((uintptr_t)object);
    call_clearEntryOfBattleStateBattleObjectList_800F656_battle_runObjectDestroy((uintptr_t)object);

    u32 panelX = object->FuturePanelX;
    u32 panelY = object->FuturePanelY;
    call_object_removePanelReserve_battle_runObjectDestroy(panelX, panelY, (uintptr_t)object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    call_battle_statusListReleaseSlot_801DD34_result slot =
        call_battle_statusListReleaseSlot_801DD34((uintptr_t)object);

    u32 nzValue = slot.n ? NEGATIVE_FLAGS_VALUE_battle_runObjectDestroy : (slot.z ? 0 : 1);
    return (DestroyFlags_battle_runObjectDestroy){nzValue, slot.c, slot.v};
}

/* Run one frame of a battle object's destruction. carry and overflow are the flags on entry. */
DestroyFlags_battle_runObjectDestroy run_object_destroy_battle_runObjectDestroy(BattleObject *object, bool carry,
                                                                                bool overflow) {
    call_object_clearCollisionRegion_battle_runObjectDestroy(object);
    u32 flags2 = call_object_getFlag2_battle_runObjectDestroy(object);

    if (flags2 & FLAG2_SPECIAL_DESTROY_battle_runObjectDestroy) {
        if (flags2 & FLAG2_ATTR_BURST_battle_runObjectDestroy) {
            call_battle_buildSpawnAttrsFromObject_battle_runObjectDestroy(
                ATTR_BURST_SPAWN_ATTRS_battle_runObjectDestroy, object);
        } else {
            u32 blink = call_battle_objectDestroyBlinkStep_battle_runObjectDestroy(flags2, object);
            if (blink == 0) {
                /* still blinking: flags of comparing the blink result with zero */
                return (DestroyFlags_battle_runObjectDestroy){0, true, false};
            }
            if (blink != 1) {
                spawn_effect_battle_runObjectDestroy(object, BLINK_END_EFFECT_Z_RAISE_battle_runObjectDestroy,
                                                     BLINK_END_EFFECT_battle_runObjectDestroy);
            }
        }
    } else {
        bool exploded = false;

        /* first frame: hide the object, and explode at once if it has no HP left */
        if (object->PhaseInitialized == 0) {
            object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
            object->Flags &= ~OBJECT_FLAG_VISIBLE;

            if (object->HP == 0) {
                u32 spawnY = spawn_effect_battle_runObjectDestroy(object, 0, 0);
                /* the sound's second argument is the effect's Y coordinate */
                call_PlaySoundEffect_battle_runObjectDestroy(SOUND_HIT_BOMB_1, spawnY);
                exploded = true;
            }
        }

        /* otherwise removal waits for time stop to end */
        if (!exploded) {
            u32 timeStop = call_battle_isTimeStop_battle_runObjectDestroy();
            if (timeStop != 0) {
                return (DestroyFlags_battle_runObjectDestroy){timeStop, carry, overflow};
            }
        }
    }

    return remove_object_battle_runObjectDestroy(object);
}

/* battle_runObjectDestroy(r5 = battle object) -> nz c v */
Next battle_runObjectDestroy(void) {
    u32 object = R5;
    DestroyFlags_battle_runObjectDestroy r =
        run_object_destroy_battle_runObjectDestroy(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── object_runPhaseHandler ── */
u32 battle_time_stop_flag(void);
void vanish_from_field(BattleObject *obj);
void init_recoverable_phase(BattleObject *object);
ChipPanelAttackResult update_chip_panel_attack(BattleObject *obj, u32 r2);
DestroyObjectResult destroy_object_and_free_panel(BattleObject *object, u32 object_addr);

#define TIMER_RAN_FLAG 0x20       /* ORed into the object's Timer halfword on every run */
#define KEEP_ALL_BITS  0xFFFFFFFF /* mask that leaves a value as it is */

/* CurPhase is a byte offset into the game's table of phase handlers. */
enum {
    HANDLER_VANISH_FROM_FIELD = 0,
    HANDLER_INIT_RECOVERABLE = 4,
    HANDLER_CHIP_PANEL_ATTACK = 8,
    HANDLER_DESTROY_AND_FREE_PANEL = 12
};

/* Run the battle object's current phase handler (skipped during time stop), then set
 * bit 0x20 of its timer halfword. */
RunPhaseHandlerResult run_object_phase_object_runPhaseHandler(BattleObject *object, u32 objectAddress,
                                                              u32 chipAttackInput) {
    RunPhaseHandlerResult result = {0, KEEP_ALL_BITS, 0, 0, true, false, false};

    if (!battle_time_stop_flag()) {
        switch (object->CurPhase) {
        case HANDLER_VANISH_FROM_FIELD:
            vanish_from_field(object);
            break;
        case HANDLER_INIT_RECOVERABLE:
            init_recoverable_phase(object);
            break;
        case HANDLER_CHIP_PANEL_ATTACK: {
            ChipPanelAttackResult attack = update_chip_panel_attack(object, chipAttackInput);
            u32 lhs = attack.carryLhs;
            u32 rhs = attack.carryRhs;
            result.keepsFlags = false;
            result.carry = lhs >= rhs;
            result.overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
            break;
        }
        case HANDLER_DESTROY_AND_FREE_PANEL: {
            DestroyObjectResult destroyed = destroy_object_and_free_panel(object, objectAddress);
            result.keptPanelBits = 0;
            result.tableSlot = destroyed.table_slot;
            result.slotsRemaining = destroyed.slots_remaining;
            /* flags of comparing the release status with zero: no borrow, no overflow */
            result.keepsFlags = false;
            result.carry = true;
            break;
        }
        default:
            break; /* past the end of the handler table: out of domain */
        }
    }

    u32 timer = object->Timer | TIMER_RAN_FLAG;
    object->Timer = timer;
    result.timer = timer;
    return result;
}

/* object_runPhaseHandler(r5 = battle object) -> r0 = new timer, r1 = 0x20, nz of r0 */
Next object_runPhaseHandler(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    RunPhaseHandlerResult result = run_object_phase_object_runPhaseHandler(G(BattleObject, R5), R5, R2);
    R0 = result.timer, R1 = TIMER_RAN_FLAG;
    R2 = (R2 & result.keptPanelBits) | result.tableSlot, R3 = (R3 & result.keptPanelBits) | result.slotsRemaining;
    SET_FLAGS_NZ(R0);
    cpu.c = result.carry | (result.keepsFlags & CARRY_FLAG()),
    cpu.v = result.overflow | (result.keepsFlags & OVERFLOW_FLAG());
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_objectVanishFromField ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);

#define SOUND_VANISH         0x184
#define VANISH_EFFECT_PARAMS 0x10D04 /* fifth parameter of the spawned effect object */
#define PHASE_VANISHED       4

/* Take a battle object off the field: drop its collision, fire its destroy
 * events, play the vanish sound, spawn the vanish effect, remove it from the
 * battle's object list and reserve the panel it was heading to. */
void vanish_from_field(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);

    CollisionData *collision = obj->CollisionDataPtr;
    collision->ObjectFlags1 = 0;

    dispatch_destroy_events(obj);
    /* The second argument is only queued: the queued m4a_SongNumStart never reads it. */
    play_sound_effect(SOUND_VANISH, 0);

    SpawnOwnedResult effect = spawn_owned_object54(0, 0, 0, 0, VANISH_EFFECT_PARAMS, obj);
    obj->ExtraWord68 = (uintptr_t)effect.object;

    u32 list_count;
    u32 list_last_entry;
    clear_battle_object_list((uintptr_t)obj, &list_count, &list_last_entry);

    u32 panel_x = obj->FuturePanelX;
    u32 panel_y = obj->FuturePanelY;
    reserve_panel(panel_x, panel_y, (ObjectHeader *)obj);

    /* sets the phase and clears the phase-initialized byte */
    obj->CurPhaseAndPhaseInitialized = PHASE_VANISHED;
}

Next battle_objectVanishFromField(void) {
    u32 saved_r4 = R4; /* the original keeps r4 across the call */
    vanish_from_field(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObjectInitRecoverablePhase ── */
enum {
    RECOVERABLE_ANIM = 5,
    RECOVERABLE_LINKED_STATE = 9,
    RECOVERABLE_TIMER = 0x20,
    RECOVERABLE_PHASE = 8,
};

/* Switch animation, update the linked state and start the recoverable phase. */
void init_recoverable_phase(BattleObject *object) {
    object->CurAnim = RECOVERABLE_ANIM;

    BattleObject *linked_data = object->ExtraObject68;
    linked_data->CurAnim = RECOVERABLE_LINKED_STATE;

    object->Timer2 = RECOVERABLE_TIMER;
    /* Selecting the phase also clears its initialization byte. */
    object->CurPhaseAndPhaseInitialized = RECOVERABLE_PHASE;
}

Next battleObjectInitRecoverablePhase(void) {
    init_recoverable_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateChipPanelAttackObject ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result);
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    ATTACK_REGION_ELEMENT = 2,
    ATTACK_REGION_SPAWN_FLAGS = 0x405FF10,
    ATTACK_REGION_COLORS = 3,
    ATTACK_PANEL_EFFECT = 0x32,
    ATTACK_PANEL_EFFECT_SPEC = 0x10,
    SOUND_CHIP_PANEL_ATTACK = 0x185,
    HIGHLIGHT_BLINK_BIT_battle_updateChipPanelAttackObject = 4,
    ATTACK_HIGHLIGHT_LIST = 0x10,
    HIGHLIGHT_DONE_VALUE = 0x7F /* what highlighting the panel list leaves as its result */
};

/* Per-frame update of a chip's panel attack object: strike the panel when the countdown
 * reaches 8, play a sound at 20, end the attack when it runs out, and flash the panel. */
ChipPanelAttackResult update_chip_panel_attack(BattleObject *obj, u32 soundParam) {
    if (obj->Timer2 == BATTLE_OBJ_TIMER2_CHIP_PANEL_CHECK) {
        /* Hit the panel with a collision region and spawn the panel effects. */
        spawn_collision_region_impl(obj->PanelX, obj->PanelY, ATTACK_REGION_ELEMENT, 0, ATTACK_REGION_SPAWN_FLAGS, obj,
                                    obj->DamageAndStaminaDamageCounterDisabler, ATTACK_REGION_COLORS);

        u32 panelX = obj->PanelX;
        u32 panelY = obj->PanelY;
        u32 side = obj->Alliance ^ obj->DirectionFlip;
        PanelEffectsResult effects;
        spawn_panel_effects(panelX, panelY, ATTACK_PANEL_EFFECT, ATTACK_PANEL_EFFECT_SPEC, side, 0, &effects);
        soundParam = effects.effectOrRequired;

        set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(obj->ExtraObject68, effects.panelY);
    }

    if (obj->Timer2 == BATTLE_OBJ_TIMER2_CHIP_PANEL_CHECK_LATE) {
        play_sound_effect(SOUND_CHIP_PANEL_ATTACK, soundParam);
    }

    s32 timeLeft = obj->Timer2 - 1;
    obj->Timer2 = timeLeft;
    if (timeLeft < 0) {
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
    }

    /* Highlight the target panel while bit 2 of the timer is clear (blinking). */
    u32 timer = obj->Timer;
    if (timer & HIGHLIGHT_BLINK_BIT_battle_updateChipPanelAttackObject) {
        return (ChipPanelAttackResult){timer >> 3, timer >> 3, 0, 0};
    }

    highlight_panels_in_list(obj->PanelX, obj->PanelY, ATTACK_HIGHLIGHT_LIST, 0);
    return (ChipPanelAttackResult){HIGHLIGHT_DONE_VALUE, 0, 0, 0};
}

Next battle_updateChipPanelAttackObject(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7; /* the callees' arguments overwrite these */
    ChipPanelAttackResult result = update_chip_panel_attack(G(BattleObject, R5), R2);
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_releaseFuturePanelHideAndSetDestroy_80D7A0E ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);

/* Results of releasing the object's status-list slot */

/* Retire a battle object: release the panel it reserved for its next move, hide it
 * and switch it to the destroy state, then release its status-list slot. */
DestroyObjectResult destroy_object_and_free_panel(BattleObject *object, u32 object_addr) {
    u32 future_x = object->FuturePanelX;
    u32 future_y = object->FuturePanelY;
    remove_panel_reserve(future_x, future_y, object_addr);

    u8 flags = object->Flags;
    object->Flags = flags & ~OBJECT_FLAG_VISIBLE;

    /* One word write: sets the state and resets action, phase and phase-initialized */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    DestroyObjectResult result;
    result.release_status = release_matching_slot(object_addr, &result.table_slot, &result.slots_remaining);
    return result;
}

/* battle_releaseFuturePanelHideAndSetDestroy_80D7A0E: battle object in; the slot release's table position, remaining count and flags out */
Next battle_releaseFuturePanelHideAndSetDestroy_80D7A0E(void) {
    DestroyObjectResult result = destroy_object_and_free_panel(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_commitStaticActorDamage ── */
enum {
    STATIC_ACTOR_ACTION_COMMITTED = 2, /* CurAction once the damage has been committed */
    STATIC_ACTOR_MAX_HITS = 3,         /* HP-changing hits that force the commit */
    STATIC_ACTOR_DAMAGE_FLAGS = 0x7000 /* bits of the Damage halfword that are kept */
};

/* Count a hit if the actor collided with something and its HP differs from the
 * last recorded value. Returns true once enough such hits have been counted. */
static bool count_static_actor_hit(BattleObject *actor) {
    CollisionData *collision = actor->CollisionDataPtr;
    if (collision->FlagsFromCollision == 0) {
        return false;
    }

    u32 previousHp = actor->ExtraWord6c;
    u32 hp = actor->HP;
    actor->ExtraWord6c = hp;
    if (previousHp == hp) {
        return false;
    }

    u32 hitCount = actor->ExtraWord60 + 1;
    actor->ExtraWord60 = hitCount;
    return (s32)hitCount >= STATIC_ACTOR_MAX_HITS;
}

/* Once the actor's timer reaches 1, or it has taken enough hits, set its Damage
 * to all the HP it has lost and move it to the committed action. */
void commit_static_actor_damage(BattleObject *actor) {
    if (actor->CurAction == STATIC_ACTOR_ACTION_COMMITTED) {
        return;
    }

    if (actor->Timer != 1) {
        /* ExtraVars+4 marks that the damage was already committed */
        if (actor->ExtraWord64 != 0) {
            return;
        }
        if (!count_static_actor_hit(actor)) {
            return;
        }
    }

    actor->ExtraWord64 = 1;

    u32 hp = actor->HP;
    u32 lostHp = actor->MaxHP - hp;
    u32 damageFlags = actor->Damage & STATIC_ACTOR_DAMAGE_FLAGS;
    actor->Damage = lostHp | damageFlags;

    actor->CurAction = STATIC_ACTOR_ACTION_COMMITTED;
    actor->CurPhaseAndPhaseInitialized = 0;
}

/* battle_commitStaticActorDamage(r5 = battle object) */
Next battle_commitStaticActorDamage(void) {
    commit_static_actor_damage(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectType93 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);

enum {
    FIELD_OBJECT_SPAWN_INDEX_battle_spawnObjectType93 = 0x93, /* type-3 object spawned here */
    FIELD_OBJECT_SLOT_TYPE_battle_spawnObjectType93 = 1       /* slot type in the battle state's object list */
};

/* Spawn the object for `parent`. It gets the damage word and the parent's alliance and facing,
 * and is registered as a field object. `spare_value` receives the last spare word of the spawn
 * or of the registration. */
SpawnType93Result spawn_field_object(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 damage,
                                     u32 *spare_value) {
    SpawnType93Result result;
    SpawnedBattleObject spawned = spawn_type3(FIELD_OBJECT_SPAWN_INDEX_battle_spawnObjectType93, x, y, z, params);

    result.object = spawned.object;
    result.parent = (uintptr_t)parent;
    *spare_value = spawned.z_or_pool_end;

    if (result.object == NULL) {
        return result;
    }

    result.object->DamageAndStaminaDamageCounterDisabler = damage;

    u32 alliance_and_flip = parent->AllianceAndDirectionFlip;
    result.object->AllianceAndDirectionFlip = alliance_and_flip;

    struct BattleSlotResult slot =
        place_battle_object(result.object, alliance_and_flip, FIELD_OBJECT_SLOT_TYPE_battle_spawnObjectType93);
    *spare_value = slot.spare_value;

    return result;
}

/* The same spawn for C callers, which do not use the slot's spare value. */
SpawnType93Result spawn_object_type93(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 damage) {
    u32 spare_value;
    return spawn_field_object(x, y, z, params, parent, damage, &spare_value);
}

Next battle_spawnObjectType93(void) {
    u32 spare_value;
    SpawnType93Result result = spawn_field_object(R1, R2, R3, R4, G(BattleObject, R5), R6, &spare_value);
    R3 = spare_value;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAttackThreePanelsForward_80D7A96 ── */
FrontDirection front_direction_of(BattleObject *obj);
SpawnType93Result spawn_field_object(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 damage,
                                     u32 *spare_value);

/* How many panels ahead of the object the spawn is placed. */
#define SPAWN_PANELS_AHEAD 3

/* Spawn a type 93 battle object three panels in front of `object`.
 * The target panel (PanelXY) goes in the upper halfword of the spawn parameters,
 * ORed with the caller's low halfword. The other spawn arguments are passed
 * straight through. Returns the caller's spawn parameters unchanged.
 * spare_value is set from the last spawn_object_type93 call; it stays as it is when there is none. */
u32 spawn_object93_ahead_with_spare_value(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 caller_params,
                                          BattleObject *object, u32 damage, u32 *spare_value) {
    /* Front direction is the X step the object faces; adding it to PanelXY moves along X. */
    u32 front_direction = front_direction_of(object).facing_multiplier;
    u32 x_offset = front_direction * SPAWN_PANELS_AHEAD;
    u32 target_panel = object->PanelXY + x_offset;

    spawn_field_object(spawn_arg1, spawn_arg2, spawn_arg3, (target_panel << 16) | caller_params, object, damage,
                       spare_value);
    return caller_params;
}

/* The same for callers that do not need spare_value. */
u32 spawn_object93_ahead(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 caller_params, BattleObject *object,
                         u32 damage) {
    u32 spare_value = 0;
    return spawn_object93_ahead_with_spare_value(spawn_arg1, spawn_arg2, spawn_arg3, caller_params, object, damage,
                                                 &spare_value);
}

/* battle_spawnAttackThreePanelsForward_80D7A96: spawns the three-panels-ahead attack object. */
Next battle_spawnAttackThreePanelsForward_80D7A96(void) {
    u32 object = R5;
    R4 = spawn_object93_ahead_with_spare_value(R1, R2, R3, R4, G(BattleObject, object), R6, &R3);
    R5 = object;
    RETURN_TO_CALLER();
}
