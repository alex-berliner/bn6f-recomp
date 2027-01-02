/*
 * battle/objects/golem_fist_and_yoyo.c
 * The attack objects of GolmHit, the enemy Piranha and the YoYo chip.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x50_80CE530 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
u32 init_fast_lunge(BattleObject *objAddr);
void finish_and_despawn_battle_object(BattleObject *obj, u32 r4, u32 r7, u32 r8);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Type-3 battle object, state 0x50 (fast-lunge attack): run the handler for the
 * object's state, then refresh its sprite.
 * The inherited values are only handed on to the handlers. The result is the
 * object address the handler leaves for the caller. */
static u32 update_fast_lunge(BattleObject *obj, u32 objectAddress, u32 inheritedValue, u32 inheritedAddress,
                             u32 inheritedCollision) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        objectAddress = init_fast_lunge(obj);
        break;
    case CUR_STATE_UPDATE:
        finish_and_despawn_battle_object(obj, inheritedValue, inheritedAddress, inheritedCollision);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        break; /* the table has only these three states */
    }

    update_object_sprite_object_updateSprite(obj);
    return objectAddress;
}

Next t3_0x50_80CE530(void) {
    R5 = update_fast_lunge(G(BattleObject, R5), R5, R4, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_initFastLunge_80CE554 ── */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void finish_and_despawn_battle_object(BattleObject *obj, u32 r4, u32 r7, u32 r8);

enum {
    LUNGE_SPRITE_LOAD_FLAGS = 0x80,
    LUNGE_SPRITE_CATEGORY = 0x10,
    LUNGE_SPRITE_INDEX = 0x17,
    PALETTES_PER_VARIANT = 4,
    FAST_LUNGE_SPEED = 0xC0000, /* per frame, both toward the front and in height */
    FAST_LUNGE_FRAMES = 0xC,
    FAST_LUNGE_Z_OFFSET = 0x40000, /* extra start height */
    LUNGE_SELF_COLLISION_TYPE = 0xA,
    LUNGE_TARGET_COLLISION_TYPE = 5,
    LUNGE_HIT_MODIFIER = 3,
    LUNGE_HIT_EFFECT = 2,
    LUNGE_ANIM = 4,
    SFX_FAST_LUNGE = 0xB3
};

/* Initialise a fast-lunge battle object: the object starts offset backwards
 * (X and Z) and flies toward the front for 12 frames, then runs its first
 * update with its own new collision data. If the current panel is invalid or no
 * collision data can be created, the object is freed instead. The two carried
 * values are handed on to the first update.
 * Returns the object's address. */
static u32 start_fast_lunge(BattleObject *obj, u32 carriedParam, u32 carriedScratch) {
    if (check_current_panel(obj).resultX != 0) {
        load_object_sprite_sprite_load(LUNGE_SPRITE_LOAD_FLAGS, LUNGE_SPRITE_CATEGORY, LUNGE_SPRITE_INDEX,
                                       (ObjectHeader *)obj);
        set_sprite_no_shadow((ObjectHeader *)obj);

        obj->Flags |= OBJECT_FLAG_VISIBLE;

        /* palette chosen by Param1 */
        set_sprite_palette(obj->Param1 * PALETTES_PER_VARIANT, (ObjectHeader *)obj);
        set_coordinates_from_panels(obj);

        u32 xVelocity = FAST_LUNGE_SPEED * front_direction_of(obj).facing_multiplier;
        obj->XVelocity = xVelocity;
        obj->Timer = FAST_LUNGE_FRAMES;

        /* start position: back up by velocity * frames.
         * bn6f declares X as u16, but the original reads and writes it as 32 bits,
         * so this goes through a u32 view of the same field to keep the width and
         * the upper half. */
        u32 *positionX = (u32 *)&obj->X;
        *positionX -= xVelocity * FAST_LUNGE_FRAMES;

        obj->ZVelocity = FAST_LUNGE_SPEED;
        /* Z is also a 32-bit store (bn6f declares it u16): same width handling as X */
        *(u32 *)&obj->Z = FAST_LUNGE_SPEED * FAST_LUNGE_FRAMES + FAST_LUNGE_Z_OFFSET;

        set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

        CollisionData *collision = create_collision_data(obj).data;
        if (collision != NULL) {
            setup_collision_data(collision, obj, obj, LUNGE_SELF_COLLISION_TYPE, LUNGE_TARGET_COLLISION_TYPE,
                                 LUNGE_HIT_MODIFIER);
            set_collision_hit_effect(obj, LUNGE_HIT_EFFECT);
            clear_collision_region_object_clearCollisionRegion(obj);
            present_collision_data(obj);

            obj->CurAnim = LUNGE_ANIM;
            obj->CurAnimCopy = LUNGE_ANIM;
            set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, LUNGE_ANIM);

            AnimLoadResult animData = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
            play_sound_effect(SFX_FAST_LUNGE, animData.sum);

            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
            /* presenting the collision left this object's collision data as the carried collision */
            finish_and_despawn_battle_object(obj, carriedParam, carriedScratch, (uintptr_t)collision);
            return (uintptr_t)obj;
        }
    }
    release_battle_object_memory(obj);
    return (uintptr_t)obj;
}

/* Fast-lunge init for callers that have only the object and an inherited
 * collision word. That word is not needed: the first update gets the object's
 * own collision data. The two other carried values are 0. */
u32 init_fast_lunge(BattleObject *objAddr) {
    return start_fast_lunge(objAddr, 0, 0);
}

/* battleObject_initFastLunge_80CE554(object = R5, carried values = R4, R7); R4 preserved */
Next battleObject_initFastLunge_80CE554(void) {
    u32 savedR4 = R4;
    R5 = start_fast_lunge(G(BattleObject, R5), R4, R7);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleObject_finishAndDespawn_80CE5F0 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 airborne_fall_step(BattleObject *obj);
u32 crack_panel_blink_out(BattleObject *obj, u32 sound_param, u32 leftover);

enum {
    /* byte offsets of the action handlers in off_80CE644 */
    ACTION_AIRBORNE_FALL = 0,
    ACTION_CRACK_PANEL_BLINK_OUT = 4,
    /* parameter word of the effect spawned when the object is removed */
    DESPAWN_EFFECT_PARAMS = 0x14
};

/* Finish a battle object that is being removed: clear its collision, then either
 * spawn its removal effect (non-zero battle check), present it (time stopped), or run
 * its action handler and present it. Despawns the object when the handler is skipped. */

/* Clear the visible flag and collision region, then mark the object as destroyed. */
static void despawn_battle_object(BattleObject *obj) {
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* The three values after the object are accepted for the callers; nothing here reads them. */
void finish_and_despawn_battle_object(BattleObject *obj, u32 caller_value, u32 caller_pointer,
                                      u32 caller_collision_data) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    /* Non-zero battle check: spawn the effect at the object's coordinates, then despawn. */
    if (check_battle_over().result != 0) {
        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, DESPAWN_EFFECT_PARAMS);
        despawn_battle_object(obj);
        return;
    }

    /* Time stopped: present the object without running its action. */
    if (battle_time_stop_flag() != 0) {
        present_collision_data(obj);
        return;
    }

    /* Collision flags set: skip the action and despawn. */
    if (obj->CollisionDataPtr->FlagsFromCollision != 0) {
        despawn_battle_object(obj);
        return;
    }

    /* Run the action handler for the current action, then present the object. */
    u32 action = obj->CurAction;
    u32 collision_flags = off_80CE644[action / sizeof(*off_80CE644)];
    switch (action) {
    case ACTION_AIRBORNE_FALL:
        collision_flags = airborne_fall_step(obj);
        break;
    case ACTION_CRACK_PANEL_BLINK_OUT:
        /* no sound parameter is set up here; the handler gets its own address as the leftover value */
        collision_flags = crack_panel_blink_out(obj, 0, collision_flags);
        break;
    default: /* past the end of the handler table: does not happen */
        break;
    }
    present_collision_data(obj);
}

Next battleObject_finishAndDespawn_80CE5F0(void) {
    u32 object = R5;
    finish_and_despawn_battle_object(G(BattleObject, R5), R4, R7, R8);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_updateAirborneFall ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_updateAirborneFall(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_object_updateAirborneFall(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_object_updateAirborneFall(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

enum {
    LANDING_Z_COORD = 0x40000, /* height the object is set to on touchdown */
    TIMER_HIGHLIGHT_BIT = 0x4  /* panel is highlighted while this timer bit is set */
};

/* object_updateAirborneFall (0x080CE64C): one frame of the airborne-fall action.
 * Moves the object by its velocities and counts down its timer. When the timer
 * runs out the object lands. While timer bit 2 is set the panel under it is
 * highlighted. Returns the Z velocity, or the result of the last collision
 * region or highlight call. */
u32 airborne_fall_step(BattleObject *obj) {
    u32 x_velocity, x, z_velocity, z, result;
    u16 old_timer;
    u32 panel_x, panel_y;

    /* Integrate horizontal position and fall. */
    x_velocity = obj->XVelocity;
    x = obj->XCoord;
    obj->XCoord = x + x_velocity;

    z_velocity = obj->ZVelocity;
    z = obj->ZCoord;
    obj->ZCoord = z - z_velocity;

    result = z_velocity;

    /* Count the timer down; it has run out when it was already zero. */
    old_timer = obj->Timer;
    obj->Timer = old_timer - 1;

    if (old_timer == 0) {
        /* Landed: snap to the landing height and settle onto the panel. */
        obj->ZCoord = LANDING_Z_COORD;
        call_object_setCoordinatesFromPanels_object_updateAirborneFall(obj);
        update_collision_panels_object_updateCollisionPanels(obj);
        result = call_object_setCollisionRegion_object_updateAirborneFall(1, obj);
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }

    /* The timer is read again, since the calls above may have changed it. */
    if (obj->Timer & TIMER_HIGHLIGHT_BIT) {
        panel_x = obj->PanelX;
        panel_y = obj->PanelY;
        result = call_object_highlightPanel_object_updateAirborneFall(panel_x, panel_y);
    }

    return result;
}

Next object_updateAirborneFall(void) {
    u32 return_addr = LR;
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R1 = airborne_fall_step(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_crackPanelBlinkOutHandler ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 crack_panel_unless_flagged(u32 panel, u32 arg);

enum {
    CRACK_BLINK_OUT_SOUND = 0x1D0,                       /* sound effect played as the blink-out starts */
    BLINK_TIMER_BIT_battle_crackPanelBlinkOutHandler = 2 /* the object is shown while this timer bit is set */
};

/* Battle handler for a panel-crack object blinking out.
 *
 * First tick (CurPhase == 0): enter the blink-out phase -- clear the object's
 * collision region, start a 12-tick countdown, play the crack sound and, when
 * Param2 is set, crack the panel at the object's panel X/Y.
 *
 * While the countdown reads 8 or less, the visible flag mirrors timer bit 1
 * (the blink).  Every tick decrements the timer; once it counts down from 0 the
 * object is moved to CUR_STATE_DESTROY.
 *
 * The returned value is the blink bit once the blink block ran; otherwise, on
 * the first tick, what the last callee left (0 after clearing the collision
 * region, or the panel crack's result); otherwise the value passed in. */
u32 crack_panel_blink_out(BattleObject *obj, u32 sound_param, u32 leftover) {
    /* First tick: set up the blink-out phase. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        clear_collision_region_object_clearCollisionRegion(obj);
        leftover = 0;
        obj->Timer = BATTLE_OBJECT_TIMER_TWELVE_FRAME_WAIT;
        play_sound_effect(CRACK_BLINK_OUT_SOUND, sound_param);
        if (obj->Param2 != 0) {
            leftover = crack_panel_unless_flagged(obj->PanelX, obj->PanelY);
        }
    }

    u32 timer = obj->Timer;

    /* Blink: below the threshold, the visible flag follows the timer bit. */
    if (timer <= BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        leftover = BLINK_TIMER_BIT_battle_crackPanelBlinkOutHandler;
        if ((timer & BLINK_TIMER_BIT_battle_crackPanelBlinkOutHandler) != 0) {
            obj->Flags |= OBJECT_FLAG_VISIBLE;
        }
    }

    /* Count down; the object is destroyed once the timer expires.  The timer
     * is a plain 16-bit counter: it expires only when it was exactly 0. */
    obj->Timer = timer - 1;
    if (timer == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return leftover;
}

/* battle_crackPanelBlinkOutHandler(r2 = sound argument, r5 = battle object)
 * -> r1 (r5, r10 unchanged). */
Next battle_crackPanelBlinkOutHandler(void) {
    R1 = crack_panel_blink_out(G(BattleObject, R5), R2, R1);
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelObjectFromSource_80CE6E6 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn type 0x50 object for a panel, then copy the panel fields and the source's facing into it.
 * Besides the spawn, hands back the panel X (or the copied alliance/direction), the element and the source object. */
#define SPAWN_TYPE3_PANEL_KIND 0x50

PanelSpawnResult_sub_80CE6E6 spawn_panel_object_sub_80CE6E6(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                            u32 spawn_params, BattleObject *source,
                                                            u32 damage_disabler) {
    /* Without a spawn, this stays the panel X. */
    u32 alliance_or_panel_x = panel_x;

    SpawnedBattleObject spawn = spawn_type3(SPAWN_TYPE3_PANEL_KIND, panel_y, element, spawn_z, spawn_params);

    if (spawn.object != NULL) {
        BattleObject *spawned = spawn.object;

        spawned->PanelX = panel_x;
        spawned->PanelY = panel_y;
        spawned->Element = element;
        alliance_or_panel_x = source->AllianceAndDirectionFlip;
        spawned->AllianceAndDirectionFlip = alliance_or_panel_x;
        spawned->DamageAndStaminaDamageCounterDisabler = damage_disabler;
    }

    PanelSpawnResult_sub_80CE6E6 result = {alliance_or_panel_x, element, (uintptr_t)source};
    return result;
}

Next battle_spawnPanelObjectFromSource_80CE6E6(void) {
    PanelSpawnResult_sub_80CE6E6 out = spawn_panel_object_sub_80CE6E6(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── t3_0x51_80CE70C ── */
/* the handlers of off_80CE724 (typed functions, called directly) */
void initSnakeArm(BattleObject *object);
void destroy_step(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x51_80CE70C(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* t3_0x51_80CE70C: per-frame tick for battle object type 0x51.
 *
 * The object's CurState byte selects a handler from the jump table at
 * off_80CE724 (the original indexes the word table with the unscaled state
 * byte). The handler runs with the state in the first argument slot and its
 * own address in the second, then the standard paused-aware sprite update
 * runs for the object. The battle toolkit is read directly by
 * object_updateSpritePaused, so nothing is handed down for it. */

/* Runs the state handler and the sprite update. Returns the object address
 * as the sprite update leaves it. */
static u32 t3_0x51_tick(BattleObject *object, BattleObject *object_addr) {
    u32 state = object->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        initSnakeArm(object);
        break;
    case CUR_STATE_UPDATE:
        destroy_step(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf73fb510) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x51_80CE70C(object_addr);
}

Next t3_0x51_80CE70C(void) {
    u32 saved_r4 = R4;
    R5 = t3_0x51_tick(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSnakeArm_80CE730 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 present_collision_data(BattleObject *battle_object);
FrontDirection front_direction_of(BattleObject *obj);

enum {
    SNAKE_ARM_PACKED_ANIM = 0x70402,        /* sprite/animation selection for sprite init */
    SNAKE_ARM_PACKED_COLLISION = 0x4050300, /* collision setup for sprite init */
    SNAKE_ARM_HIT_EFFECT = 2,               /* hit effect stored in the collision data */
    ABORT_EFFECT_Z_OFFSET = 0x100000,       /* how far above the arm the abort effect appears */
    ABORT_EFFECT_PARAMS = 0x14              /* parameter word of the abort effect object */
};

/* Initialize the Snake Arm battle object: place it on its panel and load its
 * sprite and collision. If loading fails, spawn a small effect at its position
 * and free the object. Otherwise show it, set up its collision, give it its
 * horizontal velocity and switch it to the per-frame update state. */
void initSnakeArm(BattleObject *object) {
    set_coordinates_from_panels(object);

    if (battle_object_init_body(SNAKE_ARM_PACKED_ANIM, SNAKE_ARM_PACKED_COLLISION, object) == 0) {
        spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord + ABORT_EFFECT_Z_OFFSET,
                              ABORT_EFFECT_PARAMS);
        release_battle_object_memory(object);
        return;
    }

    object->Flags |= OBJECT_FLAG_VISIBLE;

    set_collision_hit_effect(object, SNAKE_ARM_HIT_EFFECT);
    set_sprite_palette(0, (ObjectHeader *)object);

    present_collision_data(object);

    /* X velocity: the stored speed, pointed the way the object faces */
    u32 facing = front_direction_of(object).facing_multiplier;
    object->XVelocity = facing * object->ExtraWord60;

    object->CurState = CUR_STATE_UPDATE;
}

Next battleObject_initSnakeArm_80CE730(void) {
    /* both are kept across the call: the callees' inner code can change them */
    u32 saved_r4 = R4;
    u32 object = R5;
    initSnakeArm(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_destroyStep_80CE782 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 present_collision_data(BattleObject *battle_object);
HighlightRegionLeftovers highlight_collision_region(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
CollisionPanelsResult battle_object_step_or_destroy(BattleObject *object, u32 *leftover);

enum {
    /* Collision flags that destroy the object. */
    DESTROY_COLLISION_FLAGS = 0xF800000,
    /* Per-action routine, as the byte offset into off_80CE7C0. */
    ACTION_STEP_X_VELOCITY = 0
};

/* Clears the object's collision region and marks it as destroyed. */
static void finish_destroy(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame destroy step of a battle object. If the battle-over check returns
 * zero and none of the destroying collision flags are set, the object's action
 * routine runs and its collision data is presented and highlighted. Otherwise
 * the region is cleared and the object is marked as destroyed. */
void destroy_step(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        finish_destroy(object);
        return;
    }

    CollisionData *collisionData = object->CollisionDataPtr;
    u32 flags = collisionData->FlagsFromCollision;
    if ((flags & DESTROY_COLLISION_FLAGS) != 0) {
        finish_destroy(object);
        return;
    }

    u32 action = object->CurAction;
    /* The routine's table word goes on to the presenter unless the routine replaces it. */
    u32 presentValue = off_80CE7C0[action / sizeof(*off_80CE7C0)];
    switch (action) {
    case ACTION_STEP_X_VELOCITY:
        battle_object_step_or_destroy(object, &presentValue);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }

    present_collision_data(object);
    highlight_collision_region(object);
}

Next object_destroyStep_80CE782(void) {
    u32 savedR4 = R4, saved_r6 = R6, savedR7 = R7, returnAddress = LR;
    destroy_step(G(BattleObject, R5));
    R4 = savedR4, R7 = savedR7, LR = returnAddress, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepXVelocityOrDestroy_80CE7C4 ── */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Step a battle object along its X velocity while it stands on a valid panel.
 * Otherwise clear its collision region and mark it for destruction.
 * `leftover` receives the value the caller finds afterwards: 0 when the object is
 * destroyed, else the panel row, which the collision panel update may replace. */
CollisionPanelsResult battle_object_step_or_destroy(BattleObject *object, u32 *leftover) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    if (check_current_panel(object).resultX == 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        *leftover = 0;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        object->CurAction = CUR_ACTION_ENTER;
        return panels;
    }

    /* The X position moves as a full 32-bit word starting at the X member,
     * which the header types as only 16 bits wide. */
    *(u32 *)&object->X += object->XVelocity;

    /* The row must be in place before the collision update runs. */
    *leftover = update_object_panels(object).panel.row;
    panels = update_collision_panels_object_updateCollisionPanels(object);

    return panels;
}

/* battleObject_stepXVelocityOrDestroy_80CE7C4(r5 = battle object) -> r1, r5 (unchanged) */
Next battleObject_stepXVelocityOrDestroy_80CE7C4(void) {
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    u32 return_addr = LR;
    CollisionPanelsResult panels = battle_object_step_or_destroy(G(BattleObject, R5), &R1);
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_placeType51FromCaller_80CE7EE ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PLACED_OBJECT_SPAWN_INDEX = 0x51, /* which type-3 battle object this places */
    PLACED_OBJECT_ELEMENT = 2,        /* element given to the placed object */
};

/* Spawn a type-0x51 object. If the spawn succeeded, copy the caller's panel
 * position, extra value, damage word and alliance/direction flip into the new
 * object. The result holds the panel position, extra value and caller object;
 * on success the first is replaced by the flip and the third by the element. */
PlaceObjectRegs place_type51_object(u32 panel_x, u32 panel_y, u32 extra_word, u32 spawn_z, u32 spawn_params,
                                    BattleObject *caller, u32 damage_word) {
    SpawnedBattleObject spawned = spawn_type3(PLACED_OBJECT_SPAWN_INDEX, panel_y, extra_word, spawn_z, spawn_params);

    if (spawned.object == NULL) {
        return (PlaceObjectRegs){panel_x, panel_y, extra_word, (uintptr_t)caller};
    }

    BattleObject *new_obj = spawned.object;

    new_obj->ExtraWord60 = extra_word;
    new_obj->PanelX = panel_x;
    new_obj->PanelY = panel_y;
    new_obj->Element = PLACED_OBJECT_ELEMENT;
    new_obj->DamageAndStaminaDamageCounterDisabler = damage_word;

    /* Copy the alliance/direction flip from the caller's object. */
    u32 flip = caller->AllianceAndDirectionFlip;
    new_obj->AllianceAndDirectionFlip = flip;
    return (PlaceObjectRegs){flip, panel_y, PLACED_OBJECT_ELEMENT, (uintptr_t)caller};
}

Next battleObject_placeType51FromCaller_80CE7EE(void) {
    PlaceObjectRegs out = place_type51_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = out.panel_x_or_flip;
    R2 = out.panel_y;
    R5 = out.caller;
    RETURN_TO_CALLER();
}

/* ── t3_0x52_80CE81C ── */
/* the handlers of off_80CE830 (typed functions, called directly) */
void spawn_forward_dash(BattleObject *object);
void tick_battle_object_battle_objectFrameTick(BattleObject *object, u32 object_address);
void unlink_extra_list_and_free(BattleObject *object);
/* Per-frame update of the forward-dash battle object. CurState is a byte offset
 * into the handler table: spawn the dash, tick its frames, then unlink and free it. */
static void update_forward_dash(BattleObject *obj) {
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        spawn_forward_dash(obj);
        break;
    case CUR_STATE_UPDATE:
        tick_battle_object_battle_objectFrameTick(obj, (uintptr_t)obj);
        break;
    case CUR_STATE_DESTROY:
        unlink_extra_list_and_free(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b500) */
        break;
    }
}

/* t3_0x52_80CE81C(r5 = battle object) */
Next t3_0x52_80CE81C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7, saved_r6 = R6;
    update_forward_dash(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectSpawnForwardDash ── */
UnscalableResult release_battle_object_memory(BattleObject *obj);

void set_coordinates_from_panels(BattleObject *battleObject_addr);

FrontDirection front_direction_of(BattleObject *obj);

u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);

u32 present_collision_data(BattleObject *battle_object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

#define DASH_SPRITE_PARAMS    0x01000C0Bu
#define DASH_COLLISION_PARAMS 0x07050100u
#define DASH_SPEED            0x50000u /* 16.16 fixed point: 5 pixels per frame */
#define DASH_SOUND            0x120

/* Set up a newly spawned forward-dash object: give it a sprite and collision,
 * place it on its panel, send it toward the front and play its sound.
 * If the sprite/collision setup fails, the object is freed instead. */
void spawn_forward_dash(BattleObject *object) {
    object->Flags |= OBJECT_FLAG_VISIBLE;

    if (battle_object_init_body(DASH_SPRITE_PARAMS, DASH_COLLISION_PARAMS, object) == 0) {
        release_battle_object_memory(object);
        return;
    }

    set_coordinates_from_panels(object);
    u32 direction = front_direction_of(object).facing_multiplier;
    object->XVelocity = direction * DASH_SPEED;

    /* the collision call takes the dash speed as its flags argument */
    present_collision_data(object);
    /* the sound call's flag result is not used here, so its extra parameter is 0 */
    play_sound_effect(DASH_SOUND, 0);

    object->CurState = CUR_STATE_UPDATE;
}

/* battle_objectSpawnForwardDash(r5 = object) */
Next battle_objectSpawnForwardDash(void) {
    u32 object = R5;
    u32 saved_r4 = R4;
    spawn_forward_dash(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objectFrameTick ── */
/* Typed callees. */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
PanelHighlight highlight_panel_with_lookup(u32 column, u32 row, u32 lookupRoutine, u32 checkedIndex);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
u32 present_collision_data(BattleObject *battle_object);
u32 dispatch_phase_update_object_dispatchPhaseUpdate(BattleObject *object, u32 object_address);
void update_phased_object(BattleObject *object);
void run_object_phase_sub_80CEA0A(BattleObject *object);

enum {
    /* CurAction values: byte offsets into the action handler table */
    ACTION_PHASE_UPDATE = 0,
    ACTION_TIMED_PHASE = 4,
    ACTION_RUN_PHASE = 8,
};

/* One frame of a battle object: refresh its collision, run its current action (frozen during
 * time stop), highlight the panel it attacks, animate its sprite and re-present its collision. */
void tick_battle_object_battle_objectFrameTick(BattleObject *object, u32 object_address) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    /* Something touched the object this frame: remember it and clear its collision region */
    CollisionData *collision = object->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        object->ExtraWord68 = 1;
        clear_collision_region_object_clearCollisionRegion(object);
    }

    if (battle_time_stop_flag() == 0) {
        switch (object->CurAction) {
        case ACTION_PHASE_UPDATE:
            dispatch_phase_update_object_dispatchPhaseUpdate(object, object_address);
            break;
        case ACTION_TIMED_PHASE:
            update_phased_object(object);
            break;
        case ACTION_RUN_PHASE:
            run_object_phase_sub_80CEA0A(object);
            break;
        default:
            break; /* no such action in the table */
        }
    }

    u32 panel_lookup = 0;
    u32 panel_index = 0;
    collision = object->CollisionDataPtr;
    if (collision->Region != 0) {
        PanelHighlight panel = highlight_panel_with_lookup(object->PanelX, object->PanelY, panel_lookup, panel_index);
        panel_lookup = panel.lookupRoutine;
        panel_index = panel.checkedIndex;
    }

    if (battle_time_stop_flag() == 0) {
        update_object_sprite_frame(object, panel_lookup, panel_index, 0);
    }
    present_collision_data(object);
}

/* battle_objectFrameTick(r5 = battle object); r7 is preserved for the caller */
Next battle_objectFrameTick(void) {
    u32 saved_r7 = R7, saved_r4 = R4, saved_r6 = R6;
    u32 object_address = R5;
    tick_battle_object_battle_objectFrameTick(G(BattleObject, R5), object_address);
    R5 = object_address;
    R7 = saved_r7;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_dispatchPhaseUpdate ── */
u32 begin_object_phase(BattleObject *obj);
void panel_slide_movement_step(BattleObject *obj);

/* CurPhase is a byte offset into the two-entry phase handler table. */
enum { PHASE_BEGIN = 0, PHASE_PANEL_SLIDE = 4 };

/* Per-frame update of a battle object: run the handler for its current phase.
 * Returns the object's address as the handler leaves it. */
u32 dispatch_phase_update_object_dispatchPhaseUpdate(BattleObject *object, u32 object_address) {
    switch (object->CurPhase) {
    case PHASE_BEGIN:
        return begin_object_phase(object);
    case PHASE_PANEL_SLIDE:
        panel_slide_movement_step(object);
        break;
    default:
        /* no handler: a phase past the table is out of domain */
        break;
    }
    return object_address;
}

/* object_dispatchPhaseUpdate(r5 = battle object) -> r5 */
Next object_dispatchPhaseUpdate(void) {
    R5 = dispatch_phase_update_object_dispatchPhaseUpdate(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_initTimerOrSetAction4_80CE8F4 ── */
void restore_panel_positions(BattleObject *object, u32 r2, u32 r5);

/* Set up the object's next phase (timer 8, phase 4), remembering Param3 in the extra variables.
 * If Param2 is nonzero and the third extra variable is set, switch to action 4 instead;
 * when Param2 is 1, the related object's panel positions are also restored.
 * Returns the object's address. */
u32 begin_object_phase(BattleObject *obj) {
    obj->Timer = BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP;
    obj->ExtraWord60 = obj->Param3;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;

    if (obj->Param2 == 0) {
        return (uintptr_t)obj;
    }
    if (obj->ExtraWord68 == 0) {
        return (uintptr_t)obj;
    }

    u32 param3 = obj->Param3;
    u32 savedParam3 = obj->ExtraWord60;
    obj->ExtraWord6c = param3 - savedParam3;
    obj->ExtraWord70 = 1;

    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;

    if (obj->Param2 == 1) {
        restore_panel_positions(obj->RelatedObject1Ptr, 0, (uintptr_t)obj);
    }
    return (uintptr_t)obj;
}

/* battle_initTimerOrSetAction4_80CE8F4(r5 = battle object) -> r5 */
Next battle_initTimerOrSetAction4_80CE8F4(void) {
    R5 = begin_object_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_panelSlideMovementStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_panelSlideMovementStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline u32 call_convertXYToPanelXY_800E258_object_panelSlideMovementStep(u32 r0, u32 r1) {
    return position_to_panel((s32)r0, (s32)r1).column;
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_object_panelSlideMovementStep(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

void restore_panel_positions(BattleObject *object, u32 r2, u32 r5);
/* generated wrapper: object_restorePanelPositions calls its typed function restore_panel_positions directly (C values, no guest registers) */
static inline void call_object_restorePanelPositions(BattleObject *object, u32 r2, u32 r5) {
    restore_panel_positions(object, r2, r5);
}

/* Frames each panel-to-panel step of the slide lasts. */
#define SLIDE_STEP_FRAMES 8

/* End the slide: either release the related object's panel positions
 * (Param2 == 1), or switch this object to action 4. */
static void finish_panel_slide(BattleObject *obj) {
    obj->ExtraWord70 = 1;

    if (obj->Param2 == 1) {
        /* Param3 minus the steps still left = steps actually travelled */
        u32 steps_taken = obj->Param3 - obj->ExtraWord60;
        call_object_restorePanelPositions(obj->RelatedObject1Ptr, steps_taken, (uintptr_t)obj);
    } else {
        u32 steps_taken = obj->Param3 - obj->ExtraWord60;
        obj->ExtraWord6c = steps_taken;
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* Between step boundaries: advance along X and, on entering a new panel,
 * move the object's panel position and collision region with it. */
static void slide_toward_next_panel(BattleObject *obj) {
    u32 x = obj->XCoord;
    u32 velocity = obj->XVelocity;
    x += velocity;
    obj->XCoord = x;

    u32 panel_x = call_convertXYToPanelXY_800E258_object_panelSlideMovementStep(x, velocity);
    if (panel_x != obj->PanelX) {
        obj->PanelX = panel_x;
        CollisionData *collision = obj->CollisionDataPtr;
        collision->PanelX = panel_x;
        call_object_setCollisionRegion_object_panelSlideMovementStep(1, obj);
    }
}

/* One frame of an object sliding across panels. */
void panel_slide_movement_step(BattleObject *obj) {
    u32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer != 0) {
        slide_toward_next_panel(obj);
        return;
    }

    /* A step is complete: snap to the panel and count it off */
    call_object_setCoordinatesFromPanels_object_panelSlideMovementStep(obj);
    s32 steps_before = obj->ExtraWord60;
    obj->ExtraWord60 = steps_before - 1;

    if (steps_before <= 1 || (obj->Param2 != 0 && obj->ExtraWord68 != 0)) {
        finish_panel_slide(obj);
        return;
    }

    obj->Timer = SLIDE_STEP_FRAMES;
}

/* object_panelSlideMovementStep(r5 = battle object) */
Next object_panelSlideMovementStep(void) {
    panel_slide_movement_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimedPhaseTick_80CE9A4 ── */
void reset_object_to_appearing_phase(BattleObject *object);
void tick_timed_collision(BattleObject *obj);

enum {
    UPDATE_SKIP_REQUESTED = 2, /* skip this frame's update */
    UPDATE_SKIP_DONE = 1,      /* the skipped frame has been taken */

    /* CurPhase is a byte offset into the original handler table */
    PHASE_APPEARING = 0,
    PHASE_TIMED_COLLISION = 4
};

/* Per-frame update of a battle object.
 * If a skipped frame is requested, mark it as taken and do nothing else.
 * Otherwise run the handler for the current phase. */
void update_phased_object(BattleObject *object) {
    if (object->ExtraWord68 == UPDATE_SKIP_REQUESTED) {
        object->ExtraWord68 = UPDATE_SKIP_DONE;
        return;
    }

    switch (object->CurPhase) {
    case PHASE_APPEARING:
        reset_object_to_appearing_phase(object);
        break;
    case PHASE_TIMED_COLLISION:
        tick_timed_collision(object);
        break;
    default:
        break; /* out of domain: the table has only two entries */
    }
}

/* battleObject_dispatchTimedPhaseTick_80CE9A4(r5 = battle object) */
Next battleObject_dispatchTimedPhaseTick_80CE9A4(void) {
    update_phased_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleResetObjectToAppearingPhase ── */
enum {
    APPEARING_PHASE_TIMER = 8,
    APPEARING_PHASE = 4 /* CurPhase = 4, PhaseInitialized = 0 */
};

/* Send a battle object back to its appearing phase: restart its timer,
 * reload ExtraVars from Param4 and mark the new phase as not yet initialized. */
void reset_object_to_appearing_phase(BattleObject *object) {
    object->Timer = APPEARING_PHASE_TIMER;
    object->ExtraWord60 = object->Param4;
    object->CurPhaseAndPhaseInitialized = APPEARING_PHASE;
}

/* battleResetObjectToAppearingPhase(r5 = battle object) */
Next battleResetObjectToAppearingPhase(void) {
    reset_object_to_appearing_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objTimedCollisionTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_objTimedCollisionTick(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* Frames between collision pulses, and the action entered once they run out. */
#define COLLISION_PULSE_INTERVAL 8
#define COLLISION_DONE_ACTION    8

/* Count down the object's timer. Each time it expires, re-arm collision region 1 and
 * use up one pulse (counted in ExtraVars). After the last pulse, switch to action 8
 * and reverse the object's horizontal velocity. */
void tick_timed_collision(BattleObject *obj) {
    u32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer != 0) {
        return;
    }

    call_object_setCollisionRegion_battle_objTimedCollisionTick(1, obj);

    if (--obj->ExtraWord60 != 0) {
        obj->Timer = COLLISION_PULSE_INTERVAL;
        return;
    }

    obj->CurAction = COLLISION_DONE_ACTION;
    /* clears both the phase and its "initialized" byte */
    obj->CurPhaseAndPhaseInitialized = 0;
    obj->XVelocity = 0 - obj->XVelocity;
}

/* battle_objTimedCollisionTick(r5 = battle object) */
Next battle_objTimedCollisionTick(void) {
    tick_timed_collision(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runPhaseHandler_80CEA0A ── */
/* the handlers of off_80CEA1C (typed functions, called directly) */
void set_phase4_reveal_vars_or_destroy(BattleObject *obj);
void move_across_panels_then_destroy(BattleObject *obj);
/* Selectors of off_80CEA1C (a byte offset; the ROM words, in order: 0x080cea25, 0x080cea43). */
enum {
    RUN_BATTLE_SET_PHASE4_REVEAL_EXTRA_VARS_OR_DESTROY = 0,
    RUN_BATTLE_MOVE_ACROSS_PANELS_THEN_DESTROY = 4,
};

/* Run the battle object's current phase: 0: battle_setPhase4RevealExtraVarsOrDestroy 4:
 * battle_moveAcrossPanelsThenDestroy CurPhase is stored as a byte offset into the handler table. */
void run_object_phase_sub_80CEA0A(BattleObject *object) {
    u32 phaseOffset = object->CurPhase;

    switch (phaseOffset) {
    case RUN_BATTLE_SET_PHASE4_REVEAL_EXTRA_VARS_OR_DESTROY:
        set_phase4_reveal_vars_or_destroy(object);
        break;
    case RUN_BATTLE_MOVE_ACROSS_PANELS_THEN_DESTROY:
        move_across_panels_then_destroy(object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2008b500) */
        break;
    }
}

/* battleObject_runPhaseHandler_80CEA0A(r5 = battle object) */
Next battleObject_runPhaseHandler_80CEA0A(void) {
    run_object_phase_sub_80CEA0A(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setPhase4RevealExtraVarsOrDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_setPhase4RevealExtraVarsOrDestroy(
    BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Start phase 4 of the reveal: wait 8 frames, taking the extra var queued at
 * ExtraVars+0xC as the current one. If that value is zero there is nothing
 * left to reveal, so the object is destroyed and its collision region cleared. */
void set_phase4_reveal_vars_or_destroy(BattleObject *obj) {
    u32 next_value;

    obj->Timer = BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP;

    next_value = obj->ExtraWord6c;
    obj->ExtraWord60 = next_value;

    /* phase 4, not yet initialized */
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;

    if (obj->ExtraWord60 == 0) {
        /* overwrites state, action and phase in one word */
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        call_object_clearCollisionRegion_battle_setPhase4RevealExtraVarsOrDestroy(obj);
    }
}

/* battle_setPhase4RevealExtraVarsOrDestroy(r5 = battle object) */
Next battle_setPhase4RevealExtraVarsOrDestroy(void) {
    set_phase4_reveal_vars_or_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_moveAcrossPanelsThenDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_moveAcrossPanelsThenDestroy(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline u32 call_convertXYToPanelXY_800E258_battle_moveAcrossPanelsThenDestroy(u32 r0, u32 r1) {
    return position_to_panel((s32)r0, (s32)r1).column;
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_moveAcrossPanelsThenDestroy(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_moveAcrossPanelsThenDestroy(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Slide a battle object horizontally, one panel per timer period.
 * oBattleObject_ExtraVars counts the periods left; when it runs out the object is destroyed. */
void move_across_panels_then_destroy(BattleObject *obj) {
    u32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == 0) {
        /* Period over: realign to the panel and count it off. */
        call_object_setCoordinatesFromPanels_battle_moveAcrossPanelsThenDestroy(obj);

        s32 panelsLeft = obj->ExtraWord60;
        obj->ExtraWord60 = panelsLeft - 1;

        if (panelsLeft <= 1) {
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            call_object_clearCollisionRegion_battle_moveAcrossPanelsThenDestroy(obj);
        } else {
            obj->Timer = BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP;
        }
        return;
    }

    /* Still moving: advance X and check whether a new panel was entered. */
    u32 velocityX = obj->XVelocity;
    u32 x = obj->XCoord + velocityX;
    obj->XCoord = x;

    /* The original leaves the X velocity in r1, where the Y coordinate would go. */
    u32 panelX = call_convertXYToPanelXY_800E258_battle_moveAcrossPanelsThenDestroy(x, velocityX);
    if (panelX != obj->PanelX) {
        obj->PanelX = panelX;
        CollisionData *collision = obj->CollisionDataPtr;
        collision->PanelX = panelX;
        call_object_setCollisionRegion_battle_moveAcrossPanelsThenDestroy(1, obj);
    }
}

/* battle_moveAcrossPanelsThenDestroy(r5 = battle object) */
Next battle_moveAcrossPanelsThenDestroy(void) {
    move_across_panels_then_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_unlinkExtraListAndFree ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void free_collision_data(CollisionData *collisionData);
/* generated wrapper: object_freeCollisionData calls its typed function free_collision_data directly (C values, no guest registers) */
static inline void call_object_freeCollisionData_object_unlinkExtraListAndFree(u32 collisionData) {
    free_collision_data(G(CollisionData, collisionData));
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_unlinkExtraListAndFree(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Free an object that may be the head of an "extra" object list.
 * ExtraVars+4 holds the address of that list's head pointer: if the head is
 * this object, the head is cleared. Then the object's collision data and the
 * object itself are freed. */
void unlink_extra_list_and_free(BattleObject *object) {
    u32 *list_head_ptr = object->ExtraWords64;

    if (*list_head_ptr == object) {
        *list_head_ptr = 0;
    }

    call_object_freeCollisionData_object_unlinkExtraListAndFree((uintptr_t)object->CollisionDataPtr);
    /* r5 on return is whatever object_freeMemory leaves there */
    call_object_freeMemory_object_unlinkExtraListAndFree(object);
}

/* object_unlinkExtraListAndFree(r5 = object) */
Next object_unlinkExtraListAndFree(void) {
    unlink_extra_list_and_free(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType52 ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define BATTLE_OBJECT_TYPE52 0x52

/* Spawn a type-3 battle object of kind 0x52, initialize it with its panel,
 * element and owner, store `extraWord` in its extra variables and let it keep
 * updating during time stop. The result holds the object (or 0), then the panel
 * X (replaced by the new header flags after a spawn), the element and the owner. */
SpawnType52Result spawn_battle_type52(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *owner,
                                      u32 damageCounterDisabler, u32 extraWord) {
    SpawnedBattleObject spawned = spawn_type3(BATTLE_OBJECT_TYPE52, panelY, element, z, params);
    u32 panelXOrFlags = panelX;

    if (spawned.object != NULL) {

        BattleObject *object = spawned.object;
        u8 flags;

        basic_battle_object_initialize(object, panelX, panelY, element, owner, damageCounterDisabler);
        object->ExtraWord64 = extraWord;

        flags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        object->Flags = flags;
        panelXOrFlags = flags;
    }
    return (SpawnType52Result){(uintptr_t)spawned.object, panelXOrFlags, element, (uintptr_t)owner};
}

/* battle_spawnType52(r0, r1, r2 = object parameters, r3, r4 = spawn arguments,
 *                    r5, r6, r7) -> r0 = object or 0 */
Next battle_spawnType52(void) {
    SpawnType52Result result = spawn_battle_type52(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = result.object;
    R1 = result.flags_or_panel_x;
    R3 = result.element;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── object_setPanelPosition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_setPanelPosition(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

/* Fields of the repositioned battle object (the disassembly uses raw offsets). */
enum { PANELPOS_ACTION = 4 };

/* Snap `target` to the coordinates of its panel and switch it to action 4,
 * handing it two action arguments. A null target is left alone.
 * When the target is the calling object itself, the first argument is forced to 1.
 * Returns the first argument as actually used. */
u32 set_panel_position(BattleObject *target, u32 arg0, u32 arg1, u32 caller) {
    if (caller == target) {
        arg0 = 1;
    }

    if (target != 0) {
        call_object_setCoordinatesFromPanels_object_setPanelPosition(target);
        target->ExtraWord68 = arg0;
        target->ExtraWord6c = arg1;
        target->ExtraWord70 = 1;
        target->CurAction = PANELPOS_ACTION;
        target->CurPhaseAndPhaseInitialized = 0;
    }
    return arg0;
}

/* object_setPanelPosition(r0 = target, r1 = arg0, r2 = arg1, r5 = caller) -> r1 */
Next object_setPanelPosition(void) {
    u32 arg1 = R2, saved_r4 = R4, caller = R5;
    R1 = set_panel_position(G(BattleObject, R0), R1, arg1, caller);
    R2 = arg1; /* r2, r4 and r5 come back unchanged */
    R4 = saved_r4;
    R5 = caller;
    RETURN_TO_CALLER();
}

/* ── get_nullSafeField70 ── */
/*
 * get_nullSafeField70: Null-safe getter: returns the word at offset 0x70 of the struct pointed to by r0, or 0
 * if the pointer is null.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080CEAEE-080CEB00
 * THUMB, bn6f asm31.s:53372). Contract: inputs r0 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is get_nullSafeField70_typed) */
static Next L_get_nullSafeField70(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 080CEAEE: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080CEAF4;
    }
    /* 080CEAF0: beq locret_80CEAF4 */
    /* 080CEAF2: ldr r0, [r0,#0x70] */
    r0 = LD32(r0 + 0x70);
L_080CEAF4:;
    /* 080CEAF4: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 get_nullSafeField70_typed(u32 struct_pointer) {
    R0 = struct_pointer;
    u32 return_address = LR;
    run(L_get_nullSafeField70);
    LR = return_address;
    return R0;
}

/*
 * get_nullSafeField70(r0 = struct_pointer) -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next get_nullSafeField70(void) {
    R0 = get_nullSafeField70_typed(R0);
    return DONE;
}
