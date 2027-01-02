/*
 * battle/objects/bombs_and_mines.c
 * A falling object with HP, TimeBom, the hidden Mine and the trap chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x4a_80CD4EC ── */
void init_object_sub_80CD50C(BattleObject *obj, u32 r8);
void battle_object_frame_update_battle_objectFrameUpdate(u32 r4, BattleObject *obj, u32 r8, u32 r9, u32 r11, u32 r12);
void destroy_battle_object_object_destroy(BattleObject *battle_object);

/* Run the handler for the object's current state: set it up, update it for
 * this frame, or destroy it. The other arguments are handed on unchanged to
 * the handlers that take them. */
static void run_object_state_handler_t3_0x4a_80CD4EC(BattleObject *battle_object, u32 update_value, u32 context_a,
                                                     u32 context_b, u32 context_c, u32 context_d) {
    switch (battle_object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sub_80CD50C(battle_object, context_a);
        break;
    case CUR_STATE_UPDATE:
        battle_object_frame_update_battle_objectFrameUpdate(update_value, battle_object, context_a, context_b,
                                                            context_c, context_d);
        break;
    case CUR_STATE_DESTROY:
        destroy_battle_object_object_destroy(battle_object);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

/* t3_0x4a_80CD4EC(r5 = battle object) */
Next t3_0x4a_80CD4EC(void) {
    u32 kept_r9 = R9, kept_r11 = R11;
    run_object_state_handler_t3_0x4a_80CD4EC(G(BattleObject, R5), R4, R8, R9, R11, R12);
    R9 = kept_r9, R11 = kept_r11;
    RETURN_TO_CALLER();
}

/* ── battle_t3x4aInit_80CD50C ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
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
void battle_object_frame_update_battle_objectFrameUpdate(u32 update_value, BattleObject *obj, u32 context_a,
                                                         u32 context_b, u32 context_c, u32 context_d);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

enum {
    SPRITE_LOAD_FLAGS_battle_t3x4aInit_80CD50C = 0x80,
    SPRITE_CATEGORY_battle_t3x4aInit_80CD50C = 0x0C,
    SPRITE_INDEX_battle_t3x4aInit_80CD50C = 0x24,
    NAME_ID_THIS_OBJECT = 0xD5,
    APPROACH_SPEED = 0x2C000,
    OBJECT_HP = 0x64,
    OBJECT_LIFETIME_FRAMES = 0x1770,
    COLLISION_SELF_TYPE_battle_t3x4aInit_80CD50C = 0x4F,
    COLLISION_TARGET_TYPE_battle_t3x4aInit_80CD50C = 0x0F,
    COLLISION_HIT_MODIFIER_battle_t3x4aInit_80CD50C = 3,
    COLLISION_SELF_DAMAGE = 0x64,
    COLLISION_STAMINA_DISABLER = 0x1E,
    COLLISION_HIT_EFFECT_battle_t3x4aInit_80CD50C = 0x0A
};

#define APPROACH_ACCELERATION 0xFFFFD800

/* Run the destroy events and drop the object from the battle state's object list. */
static void detach_from_battle(BattleObject *obj) {
    u32 checked_battle_flag = 0;
    u32 list_count;
    u32 last_entry;

    dispatch_destroy_events_with_checked_battle_flag(obj, &checked_battle_flag);
    clear_battle_object_list((uintptr_t)obj, &list_count, &last_entry);
}

/* Initialise the object: set up its sprite, then either aim it at its target panel
 * (and destroy it at once if it is already there) or give it HP/collision data and
 * start its update state. Returns the object. */
static BattleObject *init_object_and_report(BattleObject *obj, u32 update_value, u32 context_a, u32 context_b,
                                            u32 context_c, u32 context_d) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battle_t3x4aInit_80CD50C, SPRITE_CATEGORY_battle_t3x4aInit_80CD50C,
                                   SPRITE_INDEX_battle_t3x4aInit_80CD50C, header);
    obj->CurAnimAndCurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    obj->NameID = NAME_ID_THIS_OBJECT;

    if (obj->Param1 == 0) {
        u32 panel_x = obj->Param3;
        obj->FuturePanelX = panel_x;
        u32 panel_y = obj->Param4;
        obj->FuturePanelY = panel_y;

        PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(panel_x, panel_y);

        /* Aim at the target panel */
        u32 current_x = obj->XCoord;
        u32 current_y = obj->YCoord;
        u32 angle = calc_angle(target.y - current_y, target.x - current_x).angle;
        obj->DirectionAngle = angle;

        PolarVector velocity = polar_vector(angle, APPROACH_SPEED);
        obj->XVelocity = velocity.cosOut;
        obj->YVelocity = velocity.negSinOut;

        /* The current height is read from the position, as a speed is given. */
        TargetApproach approach = calc_target_approach((Rec_calc_target_approach_position *)&obj->XCoord, target.x,
                                                       target.y, 0, APPROACH_SPEED, APPROACH_ACCELERATION, 0);
        obj->ZVelocity = approach.zVelocity;
        obj->Timer = approach.frames;
        update_value = approach.speed;

        if (approach.frames == 0) {
            /* Already at the target: snap to the panel and destroy. */
            PanelPos_object_getCoordinatesForPanels destination = panel_to_screen_coords(obj->Param3, obj->Param4);
            obj->XCoord = destination.x;
            obj->YCoord = destination.y;
            obj->ZCoord = 0;

            detach_from_battle(obj);
            destroy_and_report_slot_release(obj);
            return obj;
        }
    }

    obj->HP = OBJECT_HP;
    obj->MaxHP = OBJECT_HP;
    obj->Timer = OBJECT_LIFETIME_FRAMES;

    CollisionAlloc created = create_collision_data(obj);
    if (created.data == NULL) {
        /* Out of collision slots: destroy and free the object. */
        detach_from_battle(obj);
        release_battle_object_memory(obj);
        return obj;
    }

    u32 frozen_self_flags = COLLISION_TARGET_TYPE_battle_t3x4aInit_80CD50C;
    setup_collision_data_reporting_frozen_flags(created.data, obj, obj, COLLISION_SELF_TYPE_battle_t3x4aInit_80CD50C,
                                                COLLISION_TARGET_TYPE_battle_t3x4aInit_80CD50C,
                                                COLLISION_HIT_MODIFIER_battle_t3x4aInit_80CD50C, &frozen_self_flags);
    CollisionData *collision = obj->CollisionDataPtr;
    collision->SelfDamage = COLLISION_SELF_DAMAGE;
    collision->StaminaDamageCounterDisabler = COLLISION_STAMINA_DISABLER;

    clear_collision_region_object_clearCollisionRegion(obj);
    set_collision_hit_effect(obj, COLLISION_HIT_EFFECT_battle_t3x4aInit_80CD50C);
    present_collision_data(obj);

    obj->CurState = CUR_STATE_UPDATE;
    battle_object_frame_update_battle_objectFrameUpdate(update_value, obj, context_a, context_b, context_c, context_d);
    return obj;
}

/* Initialise the object for a caller that supplies only the first frame-update context. */
void init_object_sub_80CD50C(BattleObject *obj, u32 context_a) {
    init_object_and_report(obj, 0, context_a, 0, 0, 0);
}

/* battle_t3x4aInit_80CD50C(r5 = object, r4, r8, r9, r11, r12) -> r5 */
Next battle_t3x4aInit_80CD50C(void) {
    u32 kept_r9 = R9, kept_r11 = R11;
    R5 = (u32)(uintptr_t)init_object_and_report(G(BattleObject, R5), R4, R8, R9, R11, R12);
    R9 = kept_r9, R11 = kept_r11;
    RETURN_TO_CALLER();
}

/* ── battle_objectFrameUpdate ── */
void finish_collision_hit_reaction(u32 entry_r4, BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 start_object_deletion(BattleObject *object, u32 previous_collision);
void count_down_object_timer(BattleObject *object);
void update_battle_object_battle_updateObjectHitsAndAction_801B750(u32 *table_base, BattleObject *obj, u32 r2, u32 r3,
                                                                   u32 r4, u32 r8, u32 r9, u32 r11, u32 r12);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
u32 present_collision_data(BattleObject *battle_object);

/* Per-frame update shared by battle objects: mark the object, finish the hit
 * reaction, spawn the collision effect, start deletion if needed, tick the timer
 * (only when Param1 is 0), run the state handler table, update the sprite and
 * present the collision data. */
#define A_BATTLE_OBJECT_STATE_TABLE A_off_80CD62C

void battle_object_frame_update_battle_objectFrameUpdate(u32 update_value, BattleObject *obj, u32 context_a,
                                                         u32 context_b, u32 context_c, u32 context_d) {
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    finish_collision_hit_reaction(update_value, obj);
    spawn_collision_effect(obj);
    /* the returned collision is not used here, so there is no previous one to keep */
    start_object_deletion(obj, 0);

    /* Param1 == 0: run the object's timer countdown */
    if (obj->Param1 == 0) {
        count_down_object_timer(obj);
    }

    /* Run the object's state handler through the dispatch table */
    update_battle_object_battle_updateObjectHitsAndAction_801B750(battle_object_state_handlers, obj, 0, 0, update_value,
                                                                  context_a, context_b, context_c, context_d);

    update_object_sprite_frame(obj, 0, 0, 0);

    present_collision_data(obj);
}

/* battle_objectFrameUpdate(r4, r5 = object, r8, r9, r11, r12) */
Next battle_objectFrameUpdate(void) {
    u32 kept_r9 = R9, kept_r11 = R11;
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    battle_object_frame_update_battle_objectFrameUpdate(R4, G(BattleObject, R5), R8, R9, R11, R12);
    R4 = saved_r4;
    R6 = saved_r6;
    R9 = kept_r9, R11 = kept_r11;
    RETURN_TO_CALLER();
}

/* ── battle_updateFallingToPanel ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_updateFallingToPanel;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_updateFallingToPanel
call_object_getCoordinatesForPanels_battle_updateFallingToPanel(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_updateFallingToPanel){result.x, result.y};
}

u32 check_current_panel_solid(BattleObject *obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
void set_coordinates_from_panels(BattleObject *battleObject);
SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);

/* Falling-to-panel update. Each frame the object moves by its velocity under gravity.
 * When its timer runs out, or it drops below the panel height, it lands on its panel.
 * A solid panel shakes the screen and returns the object to idle; an empty panel
 * destroys it. */

enum {
    FALL_GRAVITY_battle_updateFallingToPanel = 0x2800, /* subtracted from the Z velocity every airborne frame */
    LANDING_SOUND_battle_updateFallingToPanel = 0xC0,  /* sound effect played on hitting a solid panel */
    LANDING_SHAKE_MAGNITUDE_battle_updateFallingToPanel = 1,
    LANDING_SHAKE_FRAMES_battle_updateFallingToPanel = 0xF,
    LANDED_COLLISION_REGION_battle_updateFallingToPanel = 1
};

/* Restores the collision region and switches the object to its idle action. */
static void settle_in_place(BattleObject *obj) {
    set_collision_region_object_setCollisionRegion(obj, LANDED_COLLISION_REGION_battle_updateFallingToPanel);
    obj->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    obj->CurAction = CUR_ACTION_TIMER_WAIT_ADVANCE;
    obj->CurPhaseAndPhaseInitialized = 0;
}

static void update_falling_to_panel(BattleObject *obj) {
    /* Already marked as landed: only settle. */
    if (obj->Param1 != 0) {
        settle_in_place(obj);
        return;
    }

    if (--obj->Timer != 0) {
        /* Still airborne: apply gravity to the Z velocity, then move by the velocity. */
        u32 velocity_x = obj->XVelocity;
        u32 velocity_y = obj->YVelocity;
        u32 velocity_z = obj->ZVelocity - FALL_GRAVITY_battle_updateFallingToPanel;
        obj->ZVelocity = velocity_z;

        u32 new_x = obj->XCoord + velocity_x;
        u32 new_y = obj->YCoord + velocity_y;
        s32 new_z = obj->ZCoord + velocity_z;

        if (new_z > 0) {
            obj->XCoord = new_x;
            obj->YCoord = new_y;
            obj->ZCoord = new_z;
            return;
        }
    }

    /* Landed: snap to the target panel. */
    u32 panel_x = obj->Param3;
    u32 panel_y = obj->Param4;
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    CollisionData *collision = obj->CollisionDataPtr;
    collision->PanelX = panel_x;
    collision->PanelY = panel_y;

    call_object_getCoordinatesForPanels_result_battle_updateFallingToPanel coords =
        call_object_getCoordinatesForPanels_battle_updateFallingToPanel(panel_x, panel_y);
    u32 landed_height = 0;
    obj->XCoord = coords.x;
    obj->YCoord = coords.y;
    obj->ZCoord = landed_height;

    if (check_current_panel_solid(obj) != 0) {
        /* Solid panel: impact sound and screen shake, then settle in place.
         * The sound's extra parameter is the zero landing height. */
        play_sound_effect(LANDING_SOUND_battle_updateFallingToPanel, landed_height);
        camera_initShakeEffect(LANDING_SHAKE_MAGNITUDE_battle_updateFallingToPanel,
                               LANDING_SHAKE_FRAMES_battle_updateFallingToPanel);
        settle_in_place(obj);
        return;
    }

    /* Empty panel: the object falls through and is destroyed. */
    u32 list_count;
    u32 list_last_entry;

    set_coordinates_from_panels(obj);
    spawn_type4_object(obj->XCoord, obj->YCoord, 0, 0);
    clear_collision_region_object_clearCollisionRegion(obj);
    clear_battle_object_list((uintptr_t)obj, &list_count, &list_last_entry);
    dispatch_destroy_events(obj);
    obj->CurState = CUR_STATE_DESTROY;
}

/* battle_updateFallingToPanel: per-frame update of the falling object. */
Next battle_updateFallingToPanel(void) {
    update_falling_to_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_nop_80CD6FC ── */
/* Empty hook: the original only saves and restores its return address. */
static void sub_80CD6FC_nop(void) {
}

/* battleObject_nop_80CD6FC() */
Next battleObject_nop_80CD6FC(void) {
    sub_80CD6FC_nop();
    RETURN_TO_CALLER();
}

/* ── battleObject_runDestroyState_80CD700 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 get_object_flags2(BattleObject *object_addr);
void spawn_with_object_attrs(u32 attrs, BattleObject *object);
BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 battle_time_stop_flag(void);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

enum {
    FLAG2_DESTROY_NOW = 0x8000,       /* object flag 2: destroy without the normal death effect */
    FLAG2_DESTROY_SPECIAL = 0x300000, /* object flag 2: spawn attributes are built from the object */
    BLINK_RUNNING_battleObject_runDestroyState_80CD700 = 0, /* blink step: the object is still blinking */
    BLINK_EXPIRED = 1,                                      /* blink step: the blink timer ran out */
    BLINK_SKIP_EFFECT_HEIGHT = 0xC0000,                     /* how far above the object the effect appears */
    BLINK_SKIP_EFFECT_PARAMS = 0x14                         /* effect for an object that does not blink */
};

/* Final cleanup: fire destroy events, drop the object from the battle list, release its panel
 * reservation and switch it to the destroy state. Returns the new state word. */
static u32 finish_destroy_sub_80CD700(BattleObject *obj) {
    u32 count;
    u32 last_entry;

    dispatch_destroy_events(obj);
    clear_battle_object_list((uintptr_t)obj, &count, &last_entry);
    remove_panel_reserve(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return CUR_STATE_DESTROY;
}

/* Death sequence of a battle object. */
static void update_object_destroy(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    u32 flags = get_object_flags2(obj);

    if (flags & FLAG2_DESTROY_NOW) {
        if (flags & FLAG2_DESTROY_SPECIAL) {
            spawn_with_object_attrs(1, obj);
        } else {
            u32 step = destroy_blink_step(flags, obj).state;
            if (step == BLINK_RUNNING_battleObject_runDestroyState_80CD700) {
                return;
            }
            if (step != BLINK_EXPIRED) {
                u32 x = obj->XCoord;
                u32 y = obj->YCoord;
                u32 z = obj->ZCoord;
                spawn_effect_object_0(x, y, z + BLINK_SKIP_EFFECT_HEIGHT, BLINK_SKIP_EFFECT_PARAMS);
            }
        }
        finish_destroy_sub_80CD700(obj);
        return;
    }

    /* first frame of an ordinary death */
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;

        if (obj->HP == 0) {
            u32 x = obj->XCoord;
            u32 y = obj->YCoord;
            u32 z = obj->ZCoord;
            spawn_effect_object_0(x, y, z, 0);

            if (obj->ExtraWord60 == 0) {
                /* the sound parameter is the Y coordinate last handed to the effect spawn */
                play_sound_effect(SOUND_HIT_BOMB_1, y);
                finish_destroy_sub_80CD700(obj);
                return;
            }
        }
    }

    /* hold the object until time stop is over */
    u32 time_stopped = battle_time_stop_flag();
    if (time_stopped != 0) {
        return;
    }
    finish_destroy_sub_80CD700(obj);
}

Next battleObject_runDestroyState_80CD700(void) {
    u32 object = R5;
    u32 saved_r7 = R7;
    update_object_destroy(G(BattleObject, R5));
    R5 = object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_destroy ── */
void refresh_panel_collision(BattleObject *obj);

void free_collision_data(CollisionData *collisionData);

UnscalableResult release_battle_object_memory(BattleObject *obj);

/* object_destroy: 080CD78E-080CD7A0 THUMB, bn6f asm31.s:50549
 * Tears down a battle object: runs its cleanup, frees its collision data,
 * then frees the object's memory. */
void destroy_battle_object_object_destroy(BattleObject *battle_object) {
    refresh_panel_collision(battle_object);

    /* Read the collision pointer after the cleanup call, as the original does. */
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    free_collision_data(collision_data);

    release_battle_object_memory(battle_object);
}

/* object_destroy(r5 = battle object) */
Next object_destroy(void) {
    u32 kept_r5 = R5;
    u32 entryR4 = R4, entryR6 = R6, entryR7 = R7;
    destroy_battle_object_object_destroy(G(BattleObject, R5));
    R4 = entryR4;
    R6 = entryR6;
    R7 = entryR7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── battle_objectStartDeletion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_objectStartDeletion(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Begin deletion once the collision data indicates pending removal. */
u32 start_object_deletion(BattleObject *object, u32 previous_collision) {
    if (object->ExtraWord60 != 0) {
        return previous_collision;
    }

    CollisionData *collision = object->CollisionDataPtr;
    if (collision->PanelDamage2 == 0) {
        return (uintptr_t)collision;
    }

    /* Mark deletion in progress and release the collision region. */
    object->ExtraWord60 = 1;
    call_object_clearCollisionRegion_battle_objectStartDeletion(object);

    /* Clear the object's HP and reset its action and phase. */
    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->HP = 0;
    object->CurAction = CUR_ACTION_ENTER;
    object->CurPhaseAndPhaseInitialized = 0;

    return (uintptr_t)collision;
}

Next battle_objectStartDeletion(void) {
    start_object_deletion(G(BattleObject, R5), R7);
    RETURN_TO_CALLER();
}

/* ── battle_objectFlipAllianceSpawnRegionAndShake_80CD7D0 ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel;
} call_object_getPanelDataOffset_result_sub_80CD7D0;
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_sub_80CD7D0 call_object_getPanelDataOffset_sub_80CD7D0(u32 r0,
                                                                                                           u32 r1) {
    PanelDataLookup lookup = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_sub_80CD7D0){(PanelData *)lookup.panelData};
}

typedef struct {
    u32 patternArg;
    BattleObject *caller;
    u32 damage, regionColors;
} call_object_spawnCollisionRegion_result_sub_80CD7D0;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_sub_80CD7D0 call_object_spawnCollisionRegion_sub_80CD7D0(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_sub_80CD7D0){region.panel_y, region.template_object, r6, r7};
}

PatternSpawnResult spawn_pattern_object(u32 selector, u32 timer, u32 spawn_r2, u32 spawn_r3, u32 spawn_r4,
                                        BattleObject *caller);

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    REGION_ELEMENT = 1,
    REGION_COLORS = 3,
    PATTERN_TIMER_FRAMES = 2,
    PATTERN_SPAWN_ARG = 1,
    SHAKE_MAGNITUDE_battle_objectFlipAllianceSpawnRegionAndShake_80CD7D0 = 1,
    SHAKE_FRAMES_battle_objectFlipAllianceSpawnRegionAndShake_80CD7D0 = 60,
    REGION_SHAKE_SOUND = 0xC3,
};

/* Per-alliance collision parameter: word table at byte_80CD828, indexed by alliance. */

/* Body of battle_objectFlipAllianceSpawnRegionAndShake_80CD7D0. If the object has ExtraVars set, take its alliance from the
 * opposite of the panel it stands on, spawn its collision region and panel pattern object,
 * then start the screen shake and the sound effect. */
void refresh_panel_collision(BattleObject *obj) {
    if (obj->ExtraWord60 == 0) {
        return;
    }

    PanelData *panel = call_object_getPanelDataOffset_sub_80CD7D0(obj->PanelX, obj->PanelY).panel;
    u32 alliance = panel->Alliance ^ 1;
    obj->Alliance = alliance;

    u32 collisionParam = byte_80CD828[alliance];
    call_object_spawnCollisionRegion_result_sub_80CD7D0 region = call_object_spawnCollisionRegion_sub_80CD7D0(
        obj->PanelX, obj->PanelY, REGION_ELEMENT, obj->ZCoord, collisionParam, obj,
        obj->DamageAndStaminaDamageCounterDisabler, REGION_COLORS);

    spawn_pattern_object(collisionParam, PATTERN_TIMER_FRAMES, region.patternArg, 0, PATTERN_SPAWN_ARG, region.caller);

    u32 shake = camera_initShakeEffect(SHAKE_MAGNITUDE_battle_objectFlipAllianceSpawnRegionAndShake_80CD7D0,
                                       SHAKE_FRAMES_battle_objectFlipAllianceSpawnRegionAndShake_80CD7D0);
    play_sound_effect(REGION_SHAKE_SOUND, shake);
}

/* battle_objectFlipAllianceSpawnRegionAndShake_80CD7D0: r5 = battle object. The original pushes r4, r6, r7 on entry and pops
 * them on return, so they leave with their entry values; r5 is kept too. */
Next battle_objectFlipAllianceSpawnRegionAndShake_80CD7D0(void) {
    u32 entryR4 = R4, object = R5, entryR6 = R6, entryR7 = R7;
    refresh_panel_collision(G(BattleObject, object));
    R4 = entryR4;
    R5 = object;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3Index4A_80CD830 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);

/* battleObject_spawnType3Index4A_80CD830: spawn a type-3 battle object (index 0x4A). If that succeeds,
 * give it the caller's extra value and damage word, copy the source object's alliance, let it update
 * during time stop and insert it into the battle state's object list. */

enum {
    LINKED_OBJECT_TYPE3_INDEX_battleObject_spawnType3Index4A_80CD830 = 0x4A,
    LINKED_OBJECT_SLOT_TYPE = 1,
};

/* Returns the spare value of the slot insertion. */
static u32 link_spawned_object(BattleObject *object, const BattleObject *source, u32 extra_var, u32 damage) {
    u32 alliance;

    object->ExtraWord64 = extra_var;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    alliance = source->Alliance;
    object->Alliance = alliance;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    return place_battle_object(object, alliance, LINKED_OBJECT_SLOT_TYPE).spare_value;
}

/* Spawn the linked object with the damage word DAMAGE. Returns the spawner's z output, or the linked
 * object's spare value if one was spawned. */
u32 spawn_and_link_object_sub_80CD830(u32 extra_var, u32 x, u32 y, u32 z, u32 params, BattleObject *source,
                                      u32 damage) {
    SpawnedBattleObject spawned =
        spawn_type3(LINKED_OBJECT_TYPE3_INDEX_battleObject_spawnType3Index4A_80CD830, x, y, z, params);
    if (spawned.object == NULL) {
        return spawned.z_or_pool_end;
    }
    return link_spawned_object(spawned.object, source, extra_var, damage);
}

Next battleObject_spawnType3Index4A_80CD830(void) {
    u32 source = R5;
    R3 = spawn_and_link_object_sub_80CD830(R0, R1, R2, R3, R4, G(BattleObject, source), R6);
    R5 = source;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnAtPanelCoords_80CD858 ── */
/*
 * battleObject_spawnAtPanelCoords_80CD858: Proposed name: battleObject_spawnAtPanelCoords_80CD858. Spawns a
 * type 3 battle object and places it at the screen pixel position of the given battle panel (r0 column, r1
 * row), converted through object_getCoordinatesForPanels.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080CD858-080CD886 THUMB, bn6f asm31.s:50666). Contract: inputs r0 r1 r2 r3 r4 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_spawnAtPanelCoords_80CD858_typed) */
static Next L_battleObject_spawnAtPanelCoords_80CD858(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080CD858: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080CD85A: push {r0,r1,r3,r5,r6} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r3);
        ST32(a + 12, r5);
        ST32(a + 16, r6);
    }
    /* 080CD85C: mov r0, #0x4a */
    r0 = 0x4A;
    /* 080CD85E: bl object_spawnType3 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6) LR = (u32)0x80CD862 | 1u;
        CALL_LEAF(object_spawnType3, 0x80CD862);
        SYNC_CHECK(0x80CD862, R4, R6);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80CD862);
    }
    /* 080CD862: mov r4, r5 */
    r4 = r5;
    nz = r4;
    /* 080CD864: pop {r0,r1,r3,r5,r6} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        r6 = LD32(a + 16);
        SP = a + 20;
    }
    /* 080CD866: beq locret_80CD884 */
    if (COND_EQ) {
        goto L_080CD884;
    }
    /* 080CD868: strh r6, [r4,#0x2c] */
    ST16(r4 + 0x2C, r6);
    /* 080CD86A: strb r3, [r4,#0x16] */
    ST8(r4 + 0x16, r3);
    /* 080CD86C: ldrb r2, [r4] */
    r2 = LD8(r4);
    /* 080CD86E: mov r3, #0x10 */
    r3 = 0x10;
    /* 080CD870: orr r2, r3 */
    r2 = r2 | r3;
    /* 080CD872: strb r2, [r4] */
    ST8(r4, r2);
    /* 080CD874: strb r0, [r4,#0x12] */
    ST8(r4 + 0x12, r0);
    /* 080CD876: strb r1, [r4,#0x13] */
    ST8(r4 + 0x13, r1);
    /* 080CD878: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R4, R5, R6) LR = (u32)0x80CD87C | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x80CD87C);
        SYNC_CHECK(0x80CD87C, R3, R4, R5, R6);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80CD87C);
    }
    /* 080CD87C: str r0, [r4,#0x34] */
    ST32(r4 + 0x34, r0);
    /* 080CD87E: str r1, [r4,#0x38] */
    ST32(r4 + 0x38, r1);
    /* 080CD880: mov r0, #0 */
    r0 = 0;
    /* 080CD882: str r0, [r4,#0x3c] */
    ST32(r4 + 0x3C, r0);
L_080CD884:;
    /* 080CD884: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r6, and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_spawnAtPanelCoords_80CD858_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R6 = a6;
    u32 return_address = LR;
    run(L_battleObject_spawnAtPanelCoords_80CD858);
    LR = return_address;
}

/*
 * battleObject_spawnAtPanelCoords_80CD858(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r6 = a6) -> nothing. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_spawnAtPanelCoords_80CD858(void) {
    battleObject_spawnAtPanelCoords_80CD858_typed(R0, R1, R2, R3, R4, R6);
    return DONE;
}

/* ── battle_spawnThreePanelsAhead_80CD886 ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 spawn_and_link_object_sub_80CD830(u32 r0_in, u32 r1_in, u32 r2_in, u32 r3_in, u32 r4_in, BattleObject *source,
                                      u32 damage);

enum {
    SPAWN_COLUMNS_AHEAD_battle_spawnThreePanelsAhead_80CD886 = 3, /* distance in front of the spawning object */
};

/* Spawns a type 3 object (index 0x4A) aimed at the panel three columns ahead of the
 * battle object; that packed panel position is passed in the high halfword.
 * Returns spawn, from spawn_and_link_object_sub_80CD830(). */
u32 sub_80CD886_body(u32 extraVar, u32 spawnX, u32 spawnY, u32 spawnZ, BattleObject *object, u32 damage) {
    u32 columnOffset =
        front_direction_of(object).facing_multiplier * SPAWN_COLUMNS_AHEAD_battle_spawnThreePanelsAhead_80CD886;
    u32 panelXY = object->PanelXY;
    u32 packedPanel = (panelXY + columnOffset) << 16;

    return spawn_and_link_object_sub_80CD830(extraVar, spawnX, spawnY, spawnZ, packedPanel, object, damage);
}

/* battle_spawnThreePanelsAhead_80CD886(r0-r3 = spawn args, r5 = battle object, r6 = damage word) */
Next battle_spawnThreePanelsAhead_80CD886(void) {
    /* The original keeps the object, and pops r4 and r7 back from the stack on
     * return; the callees may leave different values in them, so restore the
     * entry values. */
    u32 entryR4 = R4;
    u32 object = R5;
    u32 entryR7 = R7;

    R3 = sub_80CD886_body(R0, R1, R2, R3, G(BattleObject, R5), R6);

    R4 = entryR4;
    R5 = object;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── t3_0x4b_80CD8EC ── */
void init_custom_object(BattleObject *object);
void tick_custom_object(BattleObject *object);
u32 destroy_with_related_link(BattleObject *object, u32 object_address);

/* Per-frame update of battle object type 3, index 0x4B: run the handler for the
 * object's current state (init, frame tick, destroy).
 * Returns the object address, or what the destroy handler returns in its place. */
static u32 update_object_state_t3_0x4b_80CD8EC(BattleObject *object, u32 object_address) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_custom_object(object);
        break;
    case CUR_STATE_UPDATE:
        tick_custom_object(object);
        break;
    case CUR_STATE_DESTROY:
        return destroy_with_related_link(object, object_address);
    default: /* past the handler table: out of domain */
        break;
    }
    return object_address;
}

/* t3_0x4b_80CD8EC(r5 = battle object) -> r5 */
Next t3_0x4b_80CD8EC(void) {
    u32 object_address = R5;
    R5 = update_object_state_t3_0x4b_80CD8EC(G(BattleObject, object_address), object_address);
    RETURN_TO_CALLER();
}

/* ── object_destroyRelatedLink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_object_destroyRelatedLink(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Free the object's first related object (if it has one) by zeroing its whole
 * header word, then destroy the object itself.
 * Returns the destroyed object's address, which the caller keeps using. */
u32 destroy_with_related_link(BattleObject *object, u32 object_address) {
    BattleObject *related = object->RelatedObject1Ptr;

    if (related != NULL) {
        *(u32 *)&related->ObjectHeader = 0; /* all four header bytes in one store */
    }

    call_object_genericDestroy_object_destroyRelatedLink(object);
    return object_address;
}

/* object_destroyRelatedLink(r5 = battle object) -> r5 = the same object */
Next object_destroyRelatedLink(void) {
    u32 object_address = R5;
    R5 = destroy_with_related_link(G(BattleObject, object_address), object_address);
    RETURN_TO_CALLER();
}

/* ── battle_initCustomObject_80CD91E ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void tick_custom_object(BattleObject *object);
void set_sprite_cur_frame_flag(ObjectHeader *object);

enum {
    CUSTOM_OBJECT_SPRITE_FLAGS = 0x80,
    CUSTOM_OBJECT_SPRITE_CATEGORY = 0xC,
    CUSTOM_OBJECT_SPRITE_INDEX = 0x23,
    CUSTOM_OBJECT_SOUND = 0x94,
    CUSTOM_OBJECT_HIT_MODIFIER = 3,
    CUSTOM_OBJECT_NAME = 0xD8, /* and the next one for the second kind */
    REFUSED_EFFECT_HEIGHT = 8 << 16,
    REFUSED_EFFECT_PARAMS = 0x14
};

/* If the object has a related object and its panel cannot take it: free the related object and leave an effect. */
static bool refuse_placement(BattleObject *object) {
    if (object->RelatedObject1Ptr == NULL) {
        return false;
    }
    PanelParamPair filter = get_alliance_dependent_panel_param_args(custom_object_panel_filters, object);
    if (check_panel_flags(object->PanelX, object->PanelY, filter.param, filter.args).result != 0) {
        return false;
    }
    *(u32 *)&object->RelatedObject1Ptr->ObjectHeader = 0; /* all four header bytes in one store */
    spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord + REFUSED_EFFECT_HEIGHT,
                          REFUSED_EFFECT_PARAMS);
    return true;
}

/* Load the sprite, the name and the HP of the object. */
static void setup_custom_object(BattleObject *object, const CustomObjectParams *params) {
    ObjectHeader *header = (ObjectHeader *)object;
    object->Flags |= OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(CUSTOM_OBJECT_SPRITE_FLAGS, CUSTOM_OBJECT_SPRITE_CATEGORY,
                                   CUSTOM_OBJECT_SPRITE_INDEX, header);
    object->CurAnim = params->animation;
    object->CurAnimCopy = params->animation;
    set_sprite_animation_sprite_setAnimation(header, params->animation);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    set_sprite_cur_frame_flag(header);
    object->ZCoord = 0;
    object->FuturePanelXY = object->PanelXY;
    play_sound_effect(CUSTOM_OBJECT_SOUND, 0);
    object->NameID = object->Param1 == 1 ? CUSTOM_OBJECT_NAME + 1 : CUSTOM_OBJECT_NAME;
    object->HP = params->hp;
    object->MaxHP = params->hp;
}

/* Initialize an object that a chip puts on a panel: check its panel, load its sprite, HP and collision and run its
 * first update. It is freed if the panel cannot take it or if there is no free collision data. */
void init_custom_object(BattleObject *object) {
    set_coordinates_from_panels(object);
    const CustomObjectParams *params = (const CustomObjectParams *)object->ExtraBytes60;
    if (refuse_placement(object)) {
        release_battle_object_memory(object);
        return;
    }
    setup_custom_object(object, params);
    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }
    setup_collision_data(collision, object, object, params->self_collision, params->target_collision,
                         CUSTOM_OBJECT_HIT_MODIFIER);
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);
    object->CurState = CUR_STATE_UPDATE;
    tick_custom_object(object);
}

/* battle_initCustomObject_80CD91E(r5 = battle object) */
Next battle_initCustomObject_80CD91E(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_custom_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_customObjectFrameTick ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
BattleOverResult check_battle_over(void);
void finish_hit_reaction(u32 *hit_sound_param, BattleObject *object);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);

/* Per-frame tick of an object of the custom-object family: clear the palette flash, take its HP once the battle is
 * over, resolve its hit reaction, run the handler of its current action, then update its sprite and collision data. */
void tick_custom_object(BattleObject *object) {
    clear_final_palette((ObjectHeader *)object);
    if (check_battle_over().result != 0) {
        object->HP = 0;
    }
    u32 hit_sound_param = 0;
    finish_hit_reaction(&hit_sound_param, object);
    dispatch_battle_action(A_off_80CD9F4, hit_sound_param, 0, 0, object, 0, 0, 0);
    update_object_sprite_object_updateSprite(object);
    present_collision_data(object);
}

/* battle_customObjectFrameTick(r5 = battle object) */
Next battle_customObjectFrameTick(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    tick_custom_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stateCheckPanelDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 attr_flags;
    bool c;
    bool v;
} call_sprite_getFrameParameters_result_battle_stateCheckPanelDestroy;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_battle_stateCheckPanelDestroy
call_sprite_getFrameParameters_battle_stateCheckPanelDestroy(ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result_battle_stateCheckPanelDestroy){result.attr_flags, true, false};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: spawn_t1_0x0_EffectObject calls its typed function spawn_effect_object_0 directly (C values, no guest registers) */
static inline void call_spawn_t1_0x0_EffectObject_battle_stateCheckPanelDestroy(u32 x, u32 y, u32 z, u32 params) {
    spawn_effect_object_0(x, y, z, params);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battle_stateCheckPanelDestroy(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_stateCheckPanelDestroy(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
/* generated wrapper: battle_dispatchDestroyEvents_802EF5C calls its typed function dispatch_destroy_events directly (C values, no guest registers) */
static inline void call_battle_dispatchDestroyEvents_802EF5C_battle_stateCheckPanelDestroy(u32 dispatch_state) {
    dispatch_destroy_events(G(BattleObject, dispatch_state));
}

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
typedef struct {
    u32 value;
    bool c;
    bool v;
} call_clearEntryOfBattleStateBattleObjectList_800F656_result_battle_stateCheckPanelDestroy;
/* generated wrapper: clearEntryOfBattleStateBattleObjectList_800F656 calls its typed function clear_battle_object_list directly (C values, no guest registers) */
static inline call_clearEntryOfBattleStateBattleObjectList_800F656_result_battle_stateCheckPanelDestroy
call_clearEntryOfBattleStateBattleObjectList_800F656_battle_stateCheckPanelDestroy(u32 object) {
    u32 count;
    u32 lastEntry;
    clear_battle_object_list(object, &count, &lastEntry);
    return (call_clearEntryOfBattleStateBattleObjectList_800F656_result_battle_stateCheckPanelDestroy){
        count, (u32)count >= (u32)6, ((((u32)count ^ (u32)6) & ((u32)count ^ ((u32)count - (u32)6))) >> 31) != 0};
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_stateCheckPanelDestroy(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);

enum {
    /* Flags of the animation frame, as returned by sprite_getFrameParameters. */
    FRAME_FLAG_LAST = 0x80,

    /* Flags of the extra vars. */
    DESTROY_FLAG_START_AT_PHASE = 0x01, /* start the delay wait at a later phase */
    PANEL_FLAG_ALT_REQUIREMENTS = 0x02, /* use the second set of panel requirements */

    /* Panel flags the panel under the object must have and must not have. */
    PANEL_REQUIRED_FLAGS_battle_stateCheckPanelDestroy = 0x10010,
    PANEL_FORBIDDEN_FLAGS_battle_stateCheckPanelDestroy = 0xF880080,
    PANEL_REQUIRED_FLAGS_ALT = 0x10010,
    PANEL_FORBIDDEN_FLAGS_ALT = 0x3880080,

    DESTROY_EFFECT_HEIGHT_PIXELS = 8,
    DESTROY_EFFECT_PARAMS_battle_stateCheckPanelDestroy = 0x14,
    DELAY_WAIT_LATE_PHASE = 8
};

/* Once the current animation reaches its last frame, check the panel under the
 * object. If the panel no longer qualifies, spawn an effect and destroy the
 * object. Otherwise move it on to the delay wait action. */
static void check_panel_destroy(BattleObject *obj) {
    call_sprite_getFrameParameters_result_battle_stateCheckPanelDestroy frame =
        call_sprite_getFrameParameters_battle_stateCheckPanelDestroy((ObjectHeader *)obj);

    if ((frame.attr_flags & FRAME_FLAG_LAST) == 0) {
        return;
    }

    u32 required = PANEL_REQUIRED_FLAGS_battle_stateCheckPanelDestroy;
    u32 forbidden = PANEL_FORBIDDEN_FLAGS_battle_stateCheckPanelDestroy;
    if (obj->PanelDestroy->Flags & PANEL_FLAG_ALT_REQUIREMENTS) {
        required = PANEL_REQUIRED_FLAGS_ALT;
        forbidden = PANEL_FORBIDDEN_FLAGS_ALT;
    }

    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    if (call_object_checkPanelParameters(panelX, panelY, required, forbidden) == 0) {
        /* Spawn the effect slightly above the object's position (16.16 coordinates). */
        u32 x = obj->XCoord;
        u32 y = obj->YCoord;
        u32 z = obj->ZCoord;
        call_spawn_t1_0x0_EffectObject_battle_stateCheckPanelDestroy(
            x, y, z + (DESTROY_EFFECT_HEIGHT_PIXELS << 16), DESTROY_EFFECT_PARAMS_battle_stateCheckPanelDestroy);

        u32 futureX = obj->FuturePanelX;
        u32 futureY = obj->FuturePanelY;
        call_object_removePanelReserve_battle_stateCheckPanelDestroy(futureX, futureY, (uintptr_t)obj);
        call_object_clearCollisionRegion_battle_stateCheckPanelDestroy(obj);
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        call_battle_dispatchDestroyEvents_802EF5C_battle_stateCheckPanelDestroy((uintptr_t)obj);
        call_clearEntryOfBattleStateBattleObjectList_800F656_battle_stateCheckPanelDestroy((uintptr_t)obj);

        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    obj->CurAnim = obj->PanelDestroy->Anim;
    obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
    call_object_setCollisionRegion_battle_stateCheckPanelDestroy(1, obj);
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;

    if (obj->Param1 > 1) {
        u32 futureX = obj->FuturePanelX;
        u32 futureY = obj->FuturePanelY;
        reserve_panel(futureX, futureY, (ObjectHeader *)obj);
    }
    if (obj->PanelDestroy->Flags & DESTROY_FLAG_START_AT_PHASE) {
        obj->CurPhase = DELAY_WAIT_LATE_PHASE;
        obj->Timer = BATTLE_OBJECT_TIMER_FIFTEEN_FRAME_WAIT;
    }
}

/* battle_stateCheckPanelDestroy(r5 = battle object) */
Next battle_stateCheckPanelDestroy(void) {
    u32 saved_r5 = R5;
    check_panel_destroy(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseHandler_80CDAD8 ── */
/* the handlers of off_80CDAEC (typed functions, called directly) */
TimerTickResult_battleObject_tickPhaseTimerToPhase4_80CDAFC
tick_phase_timer_battleObject_tickPhaseTimerToPhase4_80CDAFC(BattleObject *obj, u32 sound_param, u32 *sprite_addr);
WaitPhase8Step wait_phase8_step(BattleObject *obj, u32 soundArg, u32 spriteAddr);
u32 tick_phase_timer_sub_80CDB50(BattleObject *obj, u32 kept_value, u32 sound_param);
u32 wait_then_pick_action_battleObject_tickWaitTimerPickAction_80CDB80(BattleObject *object, u32 *testedBit);
/* Selectors of off_80CDAEC (a byte offset; the ROM words, in order: 0x080cdafd, 0x080cdb2d, 0x080cdb51, 0x080cdb81). */
enum {
    RUN_BATTLE_OBJECT_TICK_PHASE_TIMER_TO_PHASE4_80CDAFC = 0,
    RUN_OBJECT_TIMER_WAIT_ADVANCE_PHASE8 = 4,
    RUN_BATTLE_OBJECT_TICK_PHASE_TIMER_TO_PHASE_C_80CDB50 = 8,
    RUN_BATTLE_OBJECT_TICK_WAIT_TIMER_PICK_ACTION_80CDB80 = 12,
};

/* Run the handler for the object's current phase. CurPhase is a byte offset
 * into the handler table (0, 4, 8 or 12). The handler's registers and flags
 * pass straight through to the caller. */
static void run_current_phase(BattleObject *object) {
    u32 phaseOffset = object->CurPhase;

    switch (phaseOffset) {
    case RUN_BATTLE_OBJECT_TICK_PHASE_TIMER_TO_PHASE4_80CDAFC: {
        u32 sprite_addr = 0;
        tick_phase_timer_battleObject_tickPhaseTimerToPhase4_80CDAFC(object, 0, &sprite_addr);
        break;
    }
    case RUN_OBJECT_TIMER_WAIT_ADVANCE_PHASE8:
        wait_phase8_step(object, 0, 0);
        break;
    case RUN_BATTLE_OBJECT_TICK_PHASE_TIMER_TO_PHASE_C_80CDB50:
        tick_phase_timer_sub_80CDB50(object, 0, 0);
        break;
    case RUN_BATTLE_OBJECT_TICK_WAIT_TIMER_PICK_ACTION_80CDB80: {
        u32 left_r1 = 0;
        wait_then_pick_action_battleObject_tickWaitTimerPickAction_80CDB80(object, &left_r1);
        break;
    }
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x8c28b500) */
        break;
    }
}

/* battleObject_dispatchCurPhaseHandler_80CDAD8(r5 = battle object) */
Next battleObject_dispatchCurPhaseHandler_80CDAD8(void) {
    run_current_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseTimerToPhase4_80CDAFC ── */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

/* Only c and v are read by the caller. */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_sub_80CDAFC;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_sub_80CDAFC call_PlaySoundEffect_sub_80CDAFC(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_sub_80CDAFC){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

#define DELAY_FRAMES_sub_80CDAFC  0x3C
#define DELAY_SPRITE_SCRIPT_PARAM 0x34000000
#define DELAY_SOUND               0xC1
#define NEXT_PHASE_sub_80CDAFC    4

/* Compare operands that leave V set (signed overflow) and C clear, or the reverse. */
#define CMP_OPERAND_INT_MIN (1u << 31)       /* 0x80000000 */
#define CMP_OPERAND_INT_MAX ((1u << 31) - 1) /* 0x7FFFFFFF */
/* Compare operand that is -1 as an unsigned 32-bit value. */
#define CMP_OPERAND_ALL_ONES 0xFFFFFFFFu

/* Count down the object's timer. When it runs out, update the sprite, restart the
 * timer, play a sound and move the object to phase 4. sprite_addr receives the
 * address of the updated sprite, and is left alone while the timer is running. */
TimerTickResult_battleObject_tickPhaseTimerToPhase4_80CDAFC
tick_phase_timer_battleObject_tickPhaseTimerToPhase4_80CDAFC(BattleObject *obj, u32 sound_param, u32 *sprite_addr) {
    TimerTickResult_battleObject_tickPhaseTimerToPhase4_80CDAFC result;
    u32 timer = obj->Timer;

    /* (The original also tests Timer == 0x3C and Param1 here, but both outcomes
     * continue at the same instruction.) */
    obj->Timer = timer - 1;
    if (timer != 1) {
        result.timer_or_phase = timer - 1;
        result.cmp_a = timer;
        result.cmp_b = 1;
        return result;
    }

    SpriteSlot sprite = store_script_param((ObjectHeader *)obj, DELAY_SPRITE_SCRIPT_PARAM);
    *sprite_addr = sprite.sprite_addr;
    obj->Timer = DELAY_FRAMES_sub_80CDAFC;
    call_PlaySoundEffect_result_sub_80CDAFC sound = call_PlaySoundEffect_sub_80CDAFC(DELAY_SOUND, sound_param);
    obj->CurPhase = NEXT_PHASE_sub_80CDAFC;

    result.timer_or_phase = NEXT_PHASE_sub_80CDAFC;
    if (sound.c) {
        result.cmp_a = sound.v ? CMP_OPERAND_INT_MIN : 1;
        result.cmp_b = sound.v ? 1 : 0;
    } else {
        result.cmp_a = sound.v ? CMP_OPERAND_INT_MAX : 0;
        result.cmp_b = sound.v ? CMP_OPERAND_ALL_ONES : 1;
    }
    return result;
}

Next battleObject_tickPhaseTimerToPhase4_80CDAFC(void) {
    u32 sprite_addr = R3;
    TimerTickResult_battleObject_tickPhaseTimerToPhase4_80CDAFC result =
        tick_phase_timer_battleObject_tickPhaseTimerToPhase4_80CDAFC(G(BattleObject, R5), R2, &sprite_addr);
    RETURN_TO_CALLER();
}

/* ── object_timerWaitAdvancePhase8 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_object_timerWaitAdvancePhase8;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_object_timerWaitAdvancePhase8
call_PlaySoundEffect_object_timerWaitAdvancePhase8(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_object_timerWaitAdvancePhase8){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

/* Timer expired: sprite value, restart length and the sound that marks the transition */
#define WAIT_SPRITE_UNK2C 0x2C000000
#define NEXT_WAIT_FRAMES  0x3C
#define PHASE8_SOUND      0xC1
#define PHASE_8           8

/* Outcome of one frame of the wait */

/* Count the object's timer down one frame. When it reaches zero, update the sprite,
 * restart the timer, play a sound and move the object to phase 8. */
WaitPhase8Step wait_phase8_step(BattleObject *obj, u32 soundArg, u32 spriteAddr) {
    WaitPhase8Step step;
    u32 timer = obj->Timer;
    u32 framesLeft = timer - 1;

    obj->Timer = framesLeft;
    if (framesLeft != 0) {
        /* still waiting: carry and overflow are those of the decrement */
        step.value = framesLeft;
        step.spriteAddr = spriteAddr;
        step.carry = timer != 0;
        step.overflow = false; /* a halfword minus one never overflows */
        return step;
    }

    SpriteSlot slot = store_script_param((ObjectHeader *)obj, WAIT_SPRITE_UNK2C);
    obj->Timer = NEXT_WAIT_FRAMES;
    call_PlaySoundEffect_result_object_timerWaitAdvancePhase8 sound =
        call_PlaySoundEffect_object_timerWaitAdvancePhase8(PHASE8_SOUND, soundArg);
    obj->CurPhase = PHASE_8;

    /* carry and overflow stay as the sound call left them */
    step.value = PHASE_8;
    step.spriteAddr = slot.sprite_addr;
    step.carry = sound.c;
    step.overflow = sound.v;
    return step;
}

/* object_timerWaitAdvancePhase8(sound argument, battle object) -> value, sprite address, nz, c, v */
Next object_timerWaitAdvancePhase8(void) {
    WaitPhase8Step step = wait_phase8_step(G(BattleObject, R5), R2, R3);
    cpu.c = step.carry;
    cpu.v = step.overflow;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseTimerToPhaseC_80CDB50 ── */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SPRITE_SCRIPT_PARAM = 0x1C000000, /* stored in the sprite when the countdown ends */
    NEXT_PHASE_FRAMES = 30,           /* timer reload for the next phase */
    PHASE_AFTER_COUNTDOWN = 0x0C,     /* CurPhase value of the next phase */
    EXTRA_FLAG_SILENT = 1,            /* ExtraVars byte 4: suppresses the sound */
    PHASE_CHANGE_SOUND = 0xC2
};

/* Count down the object's timer. When it runs out, update the sprite, restart
 * the timer, play a sound (unless silenced) and move to the next phase.
 * Returns kept_value while the timer is running, else the silent-flag mask. */
u32 tick_phase_timer_sub_80CDB50(BattleObject *obj, u32 kept_value, u32 sound_param) {
    if (--obj->Timer != 0) {
        return kept_value;
    }

    store_script_param((ObjectHeader *)obj, SPRITE_SCRIPT_PARAM);
    obj->Timer = NEXT_PHASE_FRAMES;

    Rec_tick_phase_timer_sub_80CDB50_extra_vars *extra_vars = obj->PhaseTimerParams;
    if (!(extra_vars->unk_04 & EXTRA_FLAG_SILENT)) {
        play_sound_effect(PHASE_CHANGE_SOUND, sound_param);
    }

    obj->CurPhase = PHASE_AFTER_COUNTDOWN;
    return EXTRA_FLAG_SILENT;
}

/* battleObject_tickPhaseTimerToPhaseC_80CDB50(r5 = battle object, r2 = passed on to PlaySoundEffect) */
Next battleObject_tickPhaseTimerToPhaseC_80CDB50(void) {
    tick_phase_timer_sub_80CDB50(G(BattleObject, R5), R1, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickWaitTimerPickAction_80CDB80 ── */
enum {
    TIMER_EXPIRY_STEP = 1,      /* the wait timer counts down by one per tick */
    EXTRA_VARS_SKIP_STRIKE = 1, /* bit of the extra-vars flags: move on without striking */
};

/* layout as this function uses it: the record the object's extra word points to */
typedef struct {
    u8 pad_00[4];
    u8 Flags;
} WaitTimerExtraVars;

void strike_panel(BattleObject *obj);

/* Count down the object's timer. When it runs out, either switch to the timer-wait-advance action
 * (if the skip-strike flag is set in its extra vars), or strike the panel and switch to the enter action.
 * The new action starts at phase 0, uninitialized.
 * Returns the remaining time while waiting, else 0. Once the timer has run out, *testedBit holds the
 * flag bit that was tested, unless the panel strike replaces it. */
u32 wait_then_pick_action_battleObject_tickWaitTimerPickAction_80CDB80(BattleObject *object, u32 *testedBit) {
    u32 timer = object->Timer - TIMER_EXPIRY_STEP;

    object->Timer = timer;
    if (timer != 0) {
        return timer;
    }

    WaitTimerExtraVars *extraVars = (WaitTimerExtraVars *)object->ExtraBytes60;
    u8 extraFlags = extraVars->Flags;

    *testedBit = EXTRA_VARS_SKIP_STRIKE;
    if (extraFlags & EXTRA_VARS_SKIP_STRIKE) {
        object->CurAction = CUR_ACTION_TIMER_WAIT_ADVANCE;
    } else {
        strike_panel(object);
        object->CurAction = CUR_ACTION_ENTER;
    }

    object->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

Next battleObject_tickWaitTimerPickAction_80CDB80(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    wait_then_pick_action_battleObject_tickWaitTimerPickAction_80CDB80(G(BattleObject, R5), &R1);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_updateSpawnBlink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_updateSpawnBlink(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Spawn blink: when the object is in its first phase, start the blink timer.
 * Each frame, copy bit 1 of the timer into bit 1 of the object's header flags,
 * count the timer down, and when it runs out move the object on to its next action. */

#define SPAWN_BLINK_START_PHASE 1
#define SPAWN_BLINK_START_TIME  8
#define SPAWN_BLINK_NEXT_ACTION 2
#define SPAWN_BLINK_FLAG_BIT    0x02 /* bit 1 of the header flags, also the scratch mask */

static u32 update_spawn_blink(BattleObject *obj) {
    u32 res;
    u32 timer_before;
    u32 timer_after;
    u32 flags;

    /* First frame of the spawn phase: start the blink and clear the collision region. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = SPAWN_BLINK_START_PHASE;
        call_object_clearCollisionRegion_object_updateSpawnBlink(obj);
        obj->Timer = SPAWN_BLINK_START_TIME;
    }

    /* Mirror bit 1 of the timer into bit 1 of the header flags. */
    timer_before = obj->Timer;
    flags = obj->Flags;
    flags = (flags & ~SPAWN_BLINK_FLAG_BIT) | (timer_before & SPAWN_BLINK_FLAG_BIT);
    obj->Flags = flags;

    /* Count the blink timer down; when it reaches zero, advance the object's action. */
    timer_after = timer_before - 1;
    obj->Timer = timer_after;
    if (timer_after == 0) {
        obj->CurAction = SPAWN_BLINK_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }

    res = SPAWN_BLINK_FLAG_BIT;
    return res;
}

Next object_updateSpawnBlink(void) {
    u32 res = update_spawn_blink(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runDestroySequence_80CDBE8 ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 get_object_flags2(BattleObject *object_addr);
u32 battle_time_stop_flag(void);
void strike_panel(BattleObject *obj);
void spawn_with_object_attrs(u32 attrs, BattleObject *object);
BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);

enum {
    DESTROY_FLAG2_SPECIAL_DEATH = 0x8000,  /* object has a non-default death */
    DESTROY_FLAG2_SPAWN_EFFECT = 0x300000, /* death effect built from the object itself */
    DESTROY_STRIKE_ON_DEATH = 1,           /* extra-vars bit: the death strikes the panel */
    DESTROY_BLINK_RUNNING = 0,
    DESTROY_BLINK_DONE = 1,
    DEATH_EFFECT_ATTRS = 2, /* spawn attributes of the object-built effect */
    EXPLOSION_EFFECT_PARAMS = 0,
    FINAL_EFFECT_PARAMS = 0x14,
    FINAL_EFFECT_Z_OFFSET = 0xC0000 /* height of the final effect above the object */
};

/* Spawn an effect object at the object's position, raised by zOffset */
static void spawn_effect_at_object_sub_80CDBE8(BattleObject *object, u32 zOffset, u32 effect) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    spawn_effect_object_0(x, y, z + zOffset, effect);
}

/* Hide the object, fire its destroy events, unlist it and enter the destroy state */
static void finish_destroy_sub_80CDBE8(BattleObject *object) {
    u8 headerFlags = object->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 listCount, lastEntry;

    object->Flags = headerFlags;
    dispatch_destroy_events(object);
    clear_battle_object_list((uintptr_t)object, &listCount, &lastEntry);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Default death: bomb-hit sound and explosion effect */
static void explode_and_destroy(BattleObject *object, u32 soundParam) {
    play_sound_effect(SOUND_HIT_BOMB_1, soundParam);
    spawn_effect_at_object_sub_80CDBE8(object, 0, EXPLOSION_EFFECT_PARAMS);
    finish_destroy_sub_80CDBE8(object);
}

/* Run one frame of a battle object's death sequence */
static void update_object_destroy_sub_80CDBE8(BattleObject *object) {
    RemovePanelReserveResult reserve =
        remove_panel_reserve(object->FuturePanelX, object->FuturePanelY, (uintptr_t)object);
    clear_collision_region_object_clearCollisionRegion(object);

    if (!(get_object_flags2(object) & DESTROY_FLAG2_SPECIAL_DEATH)) {
        if (object->HP != 0) {
            explode_and_destroy(object, reserve.reserve_flag_or_lookup_address);
            return;
        }
        DestroySequenceParams *extraVars = object->DestroySequence;
        if (extraVars->DeathFlags & DESTROY_STRIKE_ON_DEATH) {
            /* wait while time is stopped */
            if (battle_time_stop_flag() != 0) {
                return;
            }
            strike_panel(object);
            finish_destroy_sub_80CDBE8(object);
            return;
        }
    }

    u32 flags2 = get_object_flags2(object);
    if (!(flags2 & DESTROY_FLAG2_SPECIAL_DEATH)) {
        explode_and_destroy(object, reserve.reserve_flag_or_lookup_address);
        return;
    }

    if (flags2 & DESTROY_FLAG2_SPAWN_EFFECT) {
        spawn_with_object_attrs(DEATH_EFFECT_ATTRS, object);
        finish_destroy_sub_80CDBE8(object);
        return;
    }

    /* blink out, then leave a final effect above the object */
    u32 blink = destroy_blink_step(flags2, object).state;
    if (blink == DESTROY_BLINK_RUNNING) {
        return;
    }
    if (blink != DESTROY_BLINK_DONE) {
        spawn_effect_at_object_sub_80CDBE8(object, FINAL_EFFECT_Z_OFFSET, FINAL_EFFECT_PARAMS);
    }
    finish_destroy_sub_80CDBE8(object);
}

Next battleObject_runDestroySequence_80CDBE8(void) {
    u32 object = R5, savedR6 = R6, savedR7 = R7;
    update_object_destroy_sub_80CDBE8(G(BattleObject, object));
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPairedVariantObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);
typedef struct {
    u32 address;
    u32 displaced_object;
    u32 spare_value;
} call_setFieldBattleObject_800F614_result_battle_spawnPairedVariantObject;
/* generated wrapper: setFieldBattleObject_800F614 calls its typed function place_battle_object directly (C values, no guest registers) */
static inline call_setFieldBattleObject_800F614_result_battle_spawnPairedVariantObject
call_setFieldBattleObject_800F614_battle_spawnPairedVariantObject(BattleObject *new_object, u32 alliance, u32 type) {
    struct BattleSlotResult result = place_battle_object(new_object, alliance, type);
    return (call_setFieldBattleObject_800F614_result_battle_spawnPairedVariantObject){
        result.address, result.displaced_object, result.spare_value};
}

enum {
    PAIRED_VARIANT_OBJECT_ID = 0x4B /* type 3 object index */
};

/* Spawn the type 3 object 0x4B on a panel and register it as a field object.
 * `variant` is the spawn's parameter word; the object's Param1 picks its data record.
 * When Param1 is above 1, the object and the slot at `linkSlot` are pointed at each other.
 * `callerValue` is handed back unchanged whether or not anything spawned. */
u32 spawn_paired_variant_object(u32 panelX, u32 panelY, u32 alliance, u32 spawnArg3, u32 variant, u32 damage,
                                BattleObject *linkSlot, u32 callerValue) {
    SpawnedBattleObject spawned = spawn_type3(PAIRED_VARIANT_OBJECT_ID, panelY, alliance, spawnArg3, variant);
    if (spawned.object == NULL) {
        return callerValue;
    }

    BattleObject *object = spawned.object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Alliance = alliance;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    const Rec_byte_80CD8AC *variantData = &byte_80CD8AC[object->Param1];
    object->ExtraWord60 = (uintptr_t)variantData;

    if (object->Param1 > 1) {
        object->RelatedObject1Ptr = linkSlot;
        /* the slot's first word holds the object */
        *(BattleObject **)linkSlot = object;
    }

    (object)->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    call_setFieldBattleObject_800F614_battle_spawnPairedVariantObject(object, object->Alliance, variantData->unk_05);

    return callerValue;
}

Next battle_spawnPairedVariantObject(void) {
    u32 callerValue = spawn_paired_variant_object(R0, R1, R2, R3, R4, R6, G(BattleObject, R7), R5);
    R5 = callerValue;
    RETURN_TO_CALLER();
}

/* ── battleObject_panelStrikeFlipAndImpact_80CDCBC ── */
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
PatternSpawnResult spawn_pattern_object(u32 selector, u32 timer, u32 spawn_y, u32 spawn_z, u32 spawn_params,
                                        BattleObject *caller);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    STRIKE_REGION_COLORS = 3,
    STRIKE_IMPACT_TIMER = 2,
    STRIKE_IMPACT_PARAMS = 1,
    STRIKE_SHAKE_MAGNITUDE = 1,
    STRIKE_SHAKE_FRAMES = 0x1E,
    STRIKE_SOUND = 0xC3,
    STRONG_STRIKE_PARAM1 = 1, /* the variant that shakes harder */
    STRONG_STRIKE_SHAKE_MAGNITUDE = 3,
    STRONG_STRIKE_SHAKE_FRAMES = 0x3C
};

/* Panel-strike attack: flip the object to the side opposite the panel's owner, spawn its hit
 * region and impact effect on that panel, then shake the screen and play the impact sound.
 * Does nothing once the battle is over. */
void strike_panel(BattleObject *obj) {
    if (check_battle_over().result != 0) {
        return;
    }

    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->Alliance = panel_data_lookup(obj->PanelX, obj->PanelY).panelData->Alliance ^ 1;

    u32 hit_params = panel_strike_region_params[obj->Alliance];
    CollisionRegionResult region =
        spawn_collision_region_impl(obj->PanelX, obj->PanelY, obj->Element, obj->ZCoord, hit_params, obj,
                                    obj->DamageAndStaminaDamageCounterDisabler, STRIKE_REGION_COLORS);
    spawn_pattern_object(hit_params, STRIKE_IMPACT_TIMER, region.panel_y, 0, STRIKE_IMPACT_PARAMS, obj);

    camera_initShakeEffect(STRIKE_SHAKE_MAGNITUDE, STRIKE_SHAKE_FRAMES);
    play_sound_effect(STRIKE_SOUND, 0);
    if (obj->Param1 == STRONG_STRIKE_PARAM1) {
        camera_initShakeEffect(STRONG_STRIKE_SHAKE_MAGNITUDE, STRONG_STRIKE_SHAKE_FRAMES);
    }
}

/* battleObject_panelStrikeFlipAndImpact_80CDCBC(r5 = battle object) */
Next battleObject_panelStrikeFlipAndImpact_80CDCBC(void) {
    strike_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x4c_80CDD44 ── */
void init_object_on_random_panel(BattleObject *object, u32 *old_collision);
BattleObject *tick_object_object_tick(u32 ai_data, BattleObject *object, u32 attack_vars, u32 collision_data,
                                      u32 *collision_flags, u32 *palette_record, const u32 *frame_data);
void explode_and_free_object(BattleObject *object, u32 soundArg);

/* Per-frame update of a hopping object with 1 HP: run the handler of its current state (a byte offset into the
 * handler table). Its update also takes the AI data, attack variables and collision data of the caller. */
static void update_by_state(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data) {
    /* what the handlers leave behind; not used */
    u32 left_first = 0, left_second = 0, left_third = 0;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_on_random_panel(object, &left_first);
        break;
    case CUR_STATE_UPDATE:
        tick_object_object_tick(ai_data, object, attack_vars, collision_data, &left_first, &left_second, &left_third);
        break;
    case CUR_STATE_DESTROY:
        explode_and_free_object(object, 0);
        break;
    default: /* past the handler table */
        break;
    }
}

/* t3_0x4c_80CDD44(r5 = battle object) */
Next t3_0x4c_80CDD44(void) {
    u32 object = R5;
    update_by_state(G(BattleObject, R5), R4, R7, R8);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initOnRandomPanel_80CDD64 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
void set_sprite_cur_frame_flag(ObjectHeader *object);
PickedPanel_battle_pickRandomPanelFiltered pick_random_panel_filtered(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
BattleObject *tick_object_object_tick(u32 ai_data, BattleObject *object, u32 attack_vars, u32 collision_data,
                                      u32 *collision_flags, u32 *palette_record, const u32 *frame_data);

enum {
    PANEL_HOPPER_SPRITE_LOAD_FLAGS = 0x80,
    PANEL_HOPPER_SPRITE_CATEGORY = 0xC,
    PANEL_HOPPER_SPRITE_INDEX = 0x22,
    PANEL_HOPPER_HOP_FRAMES = 60, /* start of Timer2 */
    PANEL_HOPPER_PARAM3 = 2,
    PANEL_HOPPER_SELF_TYPE = 0x33, /* collision types of itself and its targets */
    PANEL_HOPPER_TARGET_TYPE = 0x2A,
    PANEL_HOPPER_HIT_MODIFIER = 3,
};

/* Sets up an object with 1 HP on a random panel and runs its first update. Without a free panel or free
 * collision data it frees itself. The collision data it had before, if any, learns the panel too;
 * old_collision receives its address. */
void init_object_on_random_panel(BattleObject *object, u32 *old_collision) {
    ObjectHeader *header = (ObjectHeader *)object;
    CollisionData *collision = NULL;

    object->Flags |= OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(PANEL_HOPPER_SPRITE_LOAD_FLAGS, PANEL_HOPPER_SPRITE_CATEGORY,
                                   PANEL_HOPPER_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_cur_frame_flag(header);

    object->NameID = BATTLE_OBJECT_NAME_ID_RANDOM_PANEL;
    object->Timer = BATTLE_OBJECT_TIMER_TIMED_LIFETIME;
    object->Timer2 = PANEL_HOPPER_HOP_FRAMES;
    object->Param3 = PANEL_HOPPER_PARAM3;
    object->HP = 1;
    object->MaxHP = 1;

    PickedPanel_battle_pickRandomPanelFiltered panel = pick_random_panel_filtered(object);
    if (panel.x != 0) {
        object->PanelX = panel.x;
        object->PanelY = panel.y;
        CollisionData *previous = object->CollisionDataPtr;
        *old_collision = (uintptr_t)previous;
        if (previous != NULL) { /* the original writes through NULL (docs/ORIGINAL_BUGS.md, 60) */
            previous->PanelX = panel.x;
            previous->PanelY = panel.y;
        }
        set_coordinates_from_panels(object);
        object->ZCoord = 0;
        object->ExtraWord78 = 0;
        collision = create_collision_data(object).data;
    }
    if (collision == NULL) {
        u32 unused_count, unused_entry;
        clear_battle_object_list((uintptr_t)object, &unused_count, &unused_entry);
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
        release_battle_object_memory(object);
        return;
    }

    setup_collision_data(collision, object, object, PANEL_HOPPER_SELF_TYPE, PANEL_HOPPER_TARGET_TYPE,
                         PANEL_HOPPER_HIT_MODIFIER);
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* nothing is handed on to the first update */
    u32 first_flags = 0, first_palette = 0, first_frame = 0;
    tick_object_object_tick(0, object, 0, 0, &first_flags, &first_palette, &first_frame);
}

/* battleObject_initOnRandomPanel_80CDD64(r5 = battle object) -> r7 */
Next battleObject_initOnRandomPanel_80CDD64(void) {
    init_object_on_random_panel(G(BattleObject, R5), &R7);
    RETURN_TO_CALLER();
}

/* ── object_tick ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void finish_collision_hit_reaction(u32 entry_r4, BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
void step_move_along_panel_route(BattleObject *object, u32 *leftover_mask, const u32 *sound_param);
u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object);
void start_destroy_state(BattleObject *obj);
void dispatch_ai_by_type_and_index(u32 ai_data, BattleObject *battle_object, u32 attack_vars, u32 collision_data);
AiInitResult battleObject_initAndRunAI(BattleObject *obj, u32 aiData, u32 attackVars, u32 collisionData);
MoveSubStateResult run_move_substate(BattleObject *obj, u32 *collision_data, u32 *object_flags_battle_runMoveSubState);
PendingCommitResult commit_pending_state(u32 ai_data, BattleObject *object, u32 ai_state, u32 collision_data,
                                         bool overflow);
HoverBobResult hover_bob_update(BattleObject *object, u32 attack_vars, u32 collision_address);
u32 reset_action_if_interrupted(BattleObject *object);

/* Values of the object's CurAction, in the order of the handler table. */
enum {
    ACTION_MOVE_ALONG_ROUTE = 0,
    ACTION_RESET_STATE = 1,
    ACTION_START_DESTROY_object_tick = 2,
    ACTION_RUN_AI = 3,
    ACTION_INIT_AND_RUN_AI = 4,
    ACTION_MOVE_SUBSTATE = 5,
    ACTION_PENDING_COMMIT = 6,
    ACTION_HOVER_BOB = 7,
    ACTION_RESET_IF_INTERRUPTED = 8
};

/* Object flag bits that some action handlers hand on to the collision display step. */
enum { AI_GATE_OBJECT_FLAG = 0x10, COMMIT_HOLD_OBJECT_FLAG = 0x10 };

/* Per-frame update of a battle object: reset its palette effect, resolve hit reactions,
 * run the handler for its current action, then show collision results and update the sprite.
 * The collision flags, palette record and frame data are live values that the steps hand
 * on to each other. Returns the object that was shown. */
BattleObject *tick_object_object_tick(u32 ai_data, BattleObject *object, u32 attack_vars, u32 collision_data,
                                      u32 *collision_flags, u32 *palette_record, const u32 *frame_data) {
    clear_final_palette((ObjectHeader *)object);
    finish_collision_hit_reaction(ai_data, object);

    u8 action = object->CurAction;
    /* The handler's address is also the starting value of the collision flags. */
    *collision_flags = off_80CDE20[action];

    switch (action) {
    case ACTION_MOVE_ALONG_ROUTE:
        step_move_along_panel_route(object, collision_flags, palette_record);
        break;
    case ACTION_RESET_STATE:
        reset_object_action_state_battle_ResetObjectActionState_80165B8(object);
        break;
    case ACTION_START_DESTROY_object_tick:
        start_destroy_state(object);
        *collision_flags = OBJECT_FLAG_VISIBLE;
        break;
    case ACTION_RUN_AI:
        dispatch_ai_by_type_and_index(ai_data, object, attack_vars, collision_data);
        break;
    case ACTION_INIT_AND_RUN_AI:
        object = battleObject_initAndRunAI(object, ai_data, attack_vars, collision_data).objectAddr;
        *collision_flags = AI_GATE_OBJECT_FLAG;
        break;
    case ACTION_MOVE_SUBSTATE:
        run_move_substate(object, collision_flags, palette_record);
        break;
    case ACTION_PENDING_COMMIT:
        commit_pending_state(ai_data, object, attack_vars, collision_data, false);
        *collision_flags = COMMIT_HOLD_OBJECT_FLAG;
        break;
    case ACTION_HOVER_BOB:
        *collision_flags = hover_bob_update(object, attack_vars, collision_data).collision_flags;
        break;
    case ACTION_RESET_IF_INTERRUPTED:
        *collision_flags = reset_action_if_interrupted(object);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    present_collision_data(object);
    update_object_sprite_frame(object, *palette_record, *frame_data, 0);
    return object;
}

/* object_tick(r4, r5 = battle object, r7, r8) -> r5 = battle object; r1, r2, r3 are passed on live */
Next object_tick(void) {
    BattleObject *object = tick_object_object_tick(R4, G(BattleObject, R5), R7, R8, &R1, &R2, &R3);
    R5 = (u32)(uintptr_t)object;
    RETURN_TO_CALLER();
}

/* ── battle_objectStartDestroyState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_objectStartDestroyState(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
/* generated wrapper: clearEntryOfBattleStateBattleObjectList_800F656 calls its typed function clear_battle_object_list directly (C values, no guest registers) */
static inline void call_clearEntryOfBattleStateBattleObjectList_800F656_battle_objectStartDestroyState(u32 object) {
    u32 count;
    u32 lastEntry;
    clear_battle_object_list(object, &count, &lastEntry);
}

/* Bit of the object header flags that is cleared when destruction starts (visibility). */
#define DESTROY_HIDDEN_FLAG 0x02

/* Move a battle object into its destroy state: drop its collision region and
 * panel reservation, fire its destroy events, take it off the battle object
 * list, then hide it and reset its state machine to "destroy". */
void start_destroy_state(BattleObject *obj) {
    call_object_clearCollisionRegion_battle_objectStartDestroyState(obj);

    u32 panelX = obj->FuturePanelX;
    u32 panelY = obj->FuturePanelY;
    remove_panel_reserve(panelX, panelY, (uintptr_t)obj);

    dispatch_destroy_events(obj);
    call_clearEntryOfBattleStateBattleObjectList_800F656_battle_objectStartDestroyState((uintptr_t)obj);

    /* The header view of the same object: only its Flags are touched here. */
    ObjectHeader *header = (ObjectHeader *)obj;
    /* Bit of the object header flags that is cleared when destruction starts (visibility) */
    header->Flags &= ~OBJECT_FLAG_VISIBLE;

    /* One word write: sets the state and clears action, phase and phase-initialized. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_objectStartDestroyState(r5 = battle object) */
Next battle_objectStartDestroyState(void) {
    u32 saved_r5 = R5;
    start_destroy_state(G(BattleObject, R5));
    R1 = DESTROY_HIDDEN_FLAG;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_stepMoveAlongPanelRoute ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_object_stepMoveAlongPanelRoute(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

void set_coordinates_from_panels(BattleObject *battleObject);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    FRAMES_PER_STEP = 2,
    ROUTE_END_ACTION = 8,       /* follow-up action once the route is done */
    ROUTE_COLLISION_REGION = 1, /* collision region restored at the end of the route */
    ROUTE_PANEL_X_MASK = 7,     /* route entry: one byte per panel, 0xYX */
    SFX_ROUTE_STEP = 0x113
};

/* Every second frame, move the object to the next panel of its route (wrapping around).
 * Once the step count runs out, restore collision, hide the object and switch to the follow-up action.
 * The route list is in the object's extra variables. */
void step_move_along_panel_route(BattleObject *object, u32 *leftover_mask, const u32 *sound_param) {
    /* still waiting for the next step */
    if (--object->Param3 != 0) {
        return;
    }
    object->Param3 = FRAMES_PER_STEP;

    if (--object->Timer2 == 0) {
        /* route finished */
        call_object_setCollisionRegion_object_stepMoveAlongPanelRoute(ROUTE_COLLISION_REGION, object);

        object->Flags &= ~OBJECT_FLAG_VISIBLE;
        object->CurAction = ROUTE_END_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;

        /* the original hands the cleared flag bit back to its caller */
        *leftover_mask = OBJECT_FLAG_VISIBLE;
        return;
    }

    /* advance the route index, looping back to the start at the end */
    u32 route_index = object->ExtraWord78 + 1;
    if (object->ExtraWord74 <= route_index) {
        route_index = 0;
    }
    object->ExtraWord78 = route_index;

    u32 panel = object->ExtraVars[route_index];
    u32 panel_x = panel & ROUTE_PANEL_X_MASK;
    u32 panel_y = panel >> 4;
    object->PanelX = panel_x;
    object->PanelY = panel_y;

    CollisionData *collision = object->CollisionDataPtr;
    collision->PanelX = panel_x;
    collision->PanelY = panel_y;

    set_coordinates_from_panels(object);
    *leftover_mask = object->YCoord;
    play_sound_effect(SFX_ROUTE_STEP, *sound_param);
}

Next object_stepMoveAlongPanelRoute(void) {
    step_move_along_panel_route(G(BattleObject, R5), &R1, &R2);
    RETURN_TO_CALLER();
}

/* ── object_resetActionIfInterrupted ── */
u32 check_current_panel_solid(BattleObject *obj);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Action number the object is sent back to when its current one is interrupted. */
#define INTERRUPTED_ACTION 2

/* Reset the object's action if it has no HP left, something collided with it, its panel is not
 * solid, or the battle is still running.
 * Returns the last byte the battle-over check tested if the action was left alone, else 0. */
u32 reset_action_if_interrupted(BattleObject *object) {
    if (object->HP != 0) {
        CollisionData *collision = object->CollisionDataPtr;

        if (collision->FlagsFromCollision == 0 && check_current_panel_solid(object) != 0) {
            BattleOverResult battle = check_battle_over();

            if (battle.result == 0) {
                return battle.lastByte; /* the battle is over: keep the current action */
            }
        }
    }

    clear_collision_region_object_clearCollisionRegion(object);
    object->CurAction = INTERRUPTED_ACTION;
    object->CurPhaseAndPhaseInitialized = 0; /* restart from the first phase */
    return 0;
}

Next object_resetActionIfInterrupted(void) {
    R1 = reset_action_if_interrupted(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_explodeAndFree ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_explodeAndFree(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: spawn_t1_0x0_EffectObject calls its typed function spawn_effect_object_0 directly (C values, no guest registers) */
static inline void call_spawn_t1_0x0_EffectObject_object_explodeAndFree(u32 x, u32 y, u32 z, u32 params) {
    spawn_effect_object_0(x, y, z, params);
}

void free_collision_data(CollisionData *collisionData);

UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Effect type given to spawn_t1_0x0_EffectObject for this explosion. */
#define EXPLOSION_EFFECT_PARAM 0x47

/* Blow up a battle object: play the bomb sound, spawn an explosion where the
 * object stands, then release its collision data and its object slot.
 * soundArg is passed on to PlaySoundEffect as its second argument. */
void explode_and_free_object(BattleObject *object, u32 soundArg) {
    u32 x, y, z;

    call_PlaySoundEffect_object_explodeAndFree(SOUND_HIT_BOMB_1, soundArg);

    x = object->XCoord;
    y = object->YCoord;
    z = object->ZCoord;
    call_spawn_t1_0x0_EffectObject_object_explodeAndFree(x, y, z, EXPLOSION_EFFECT_PARAM);

    free_collision_data(object->CollisionDataPtr);

    release_battle_object_memory(object);
}

/* object_explodeAndFree(r5 = battle object, r2 = passed on to PlaySoundEffect) */
Next object_explodeAndFree(void) {
    u32 object = R5;
    explode_and_free_object(G(BattleObject, object), R2);
    R5 = object; /* the caller keeps its object address; a callee can leave it changed */
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelFiltered ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);

enum {
    PANEL_SHUFFLE_SWAPS = 0x14,                      /* random swaps made to shuffle the candidate list */
    PANEL_X_MASK_battle_pickRandomPanelFiltered = 7, /* a listed panel is packed as (y << 4) | x */
    PANEL_Y_SHIFT_battle_pickRandomPanelFiltered = 4
};

/* Pick a random panel (other than the object's current one) that passes the
 * panel filter for the object's alliance. Returns (0, 0) if none qualifies. */
PickedPanel_battle_pickRandomPanelFiltered pick_random_panel_filtered(BattleObject *obj) {
    PickedPanel_battle_pickRandomPanelFiltered picked = {0, 0};

    /* two words of panel filter flags per alliance */
    const Rec_byte_80CDF50 *filter = &byte_80CDF50[obj->Alliance];
    u32 required = filter->unk_00;
    u32 forbidden = filter->unk_04;

    /* the candidate list is built in the object's extra variables */
    u8 *candidates = &obj->ExtraByte60;
    u32 candidate_count = get_other_panels_filtered(required, forbidden, obj, candidates);
    if (candidate_count == 0) {
        return picked;
    }

    obj->ExtraWord74 = candidate_count;

    /* shuffle the candidates, then take the first one */
    shuffle_byte_list_ShuffleByteList_PrimaryRNG(candidates, candidate_count, PANEL_SHUFFLE_SWAPS);
    u32 panel = candidates[0];

    picked.x = panel & PANEL_X_MASK_battle_pickRandomPanelFiltered;
    picked.y = panel >> PANEL_Y_SHIFT_battle_pickRandomPanelFiltered;
    return picked;
}

/* battle_pickRandomPanelFiltered(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_pickRandomPanelFiltered(void) {
    u32 saved_r4 = R4, saved_r7 = R7; /* the calls may overwrite these; the original restores them */
    PickedPanel_battle_pickRandomPanelFiltered picked = pick_random_panel_filtered(G(BattleObject, R5));
    R0 = picked.x;
    R1 = picked.y;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnFieldObject4c_80CDF60 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);
/* generated wrapper: setFieldBattleObject_800F614 calls its typed function place_battle_object directly (C values, no guest registers) */
static inline u32 call_setFieldBattleObject_800F614_sub_80CDF60(u32 new_object, u32 alliance, u32 type) {
    return place_battle_object(G(BattleObject, new_object), alliance, type).address;
}

enum {
    SPAWN_TYPE3_ID_sub_80CDF60 = 0x4C, /* type-3 object spawned here */
};

/* Spawn type-3 object 0x4C, give it its alliance and damage word, and register it
 * as a field battle object. Nothing more happens if the spawn fails. */
void spawn_field_object_4c(u32 alliance, u32 x, u32 y, u32 z, u32 params, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(SPAWN_TYPE3_ID_sub_80CDF60, x, y, z, params);

    if (spawned.object == NULL) {
        return;
    }

    BattleObject *object = spawned.object;

    object->Alliance = alliance;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    call_setFieldBattleObject_800F614_sub_80CDF60((uintptr_t)spawned.object, alliance, 0);
}

Next battleObject_spawnFieldObject4c_80CDF60(void) {
    u32 saved_r5 = R5; /* the caller's r5 is kept across the spawn */
    spawn_field_object_4c(R0, R1, R2, R3, R4, R6);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── t3_0x4d_80CDF84 ── */
void init_object_at_panel_1x1(BattleObject *object);
void object_update_or_destroy(BattleObject *object, u32 spawn_params);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Run one frame of battle object type 3, index 0x4D: place it on panel (1, 1), then update it or
 * destroy it, according to its current state. */
static void run_object_state_t3_0x4d_80CDF84(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_at_panel_1x1(object);
        break;
    case CUR_STATE_UPDATE:
        object_update_or_destroy(object, 0);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* t3_0x4d_80CDF84(r5 = battle object) */
Next t3_0x4d_80CDF84(void) {
    run_object_state_t3_0x4d_80CDF84(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initAtPanel1x1 ── */
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
void object_update_or_destroy(BattleObject *object, u32 spawn_params);

enum {
    SELF_COLLISION_TYPE_object_initAtPanel1x1 = 0,
    TARGET_COLLISION_TYPE_object_initAtPanel1x1 = 0x18,
    HIT_MODIFIER = 0,
    PANEL_OBJECT_COLLISION_REGION = 0x80,
    INITIAL_COLLISION_FLAG = 0x1000000
};

/* Places a battle object on panel (1, 1), gives it collision data and runs its first update. Without free
 * collision data the object is freed. */
void init_object_at_panel_1x1(BattleObject *object) {
    object->PanelX = 1;
    object->PanelY = 1;

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }

    u32 frozen_self_flags = TARGET_COLLISION_TYPE_object_initAtPanel1x1;
    setup_collision_data_reporting_frozen_flags(collision, object, object, SELF_COLLISION_TYPE_object_initAtPanel1x1,
                                                TARGET_COLLISION_TYPE_object_initAtPanel1x1, HIT_MODIFIER,
                                                &frozen_self_flags);
    set_collision_region_object_setCollisionRegion(object, PANEL_OBJECT_COLLISION_REGION);
    object_set_flag1(INITIAL_COLLISION_FLAG, object);
    present_collision_data(object);

    /* ExtraVars: the address of the second panel damage, and a word that is 0 during the first update */
    object->ExtraWord60 = (uintptr_t)&collision->PanelDamage2;
    object->ExtraWord64 = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    object_update_or_destroy(object, 0);
    object->ExtraWord64 = 1;
}

/* object_initAtPanel1x1(r5 = battle object) */
Next object_initAtPanel1x1(void) {
    init_object_at_panel_1x1(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateOrDestroy ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 destroy_if_any_slot_set(BattleObject *object, u32 spawn_params);
u32 destroy_object_with_effect(BattleObject *object, u32 spawn_params);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_impact_slot(u32 slotIndex, u32 unlinked);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void free_collision_data(CollisionData *collisionData);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* CurAction values (byte offsets into the handler table) */
enum { PANEL_OBJECT_WAIT_FOR_SLOT = 0, PANEL_OBJECT_DESTROY_WITH_EFFECT = 4 };

/* Per-frame update of the object on panel (1, 1). While it is still active and the battle is running,
 * run its current action and refresh its collision data. Otherwise release its collision data and free
 * it; if the battle ended first, its side also gives up its impact slot. */
void object_update_or_destroy(BattleObject *object, u32 spawn_params) {
    remove_collision_data_object_removeCollisionData(object);

    if (object->Param2 == 0) {
        if (check_battle_over().result == 0) {
            switch (object->CurAction) {
            case PANEL_OBJECT_WAIT_FOR_SLOT:
                destroy_if_any_slot_set(object, spawn_params);
                break;
            case PANEL_OBJECT_DESTROY_WITH_EFFECT:
                destroy_object_with_effect(object, spawn_params);
                break;
            default: /* past the handler table */
                break;
            }
            present_collision_data(object);
            return;
        }
        clear_impact_slot(object->Alliance, 0);
    }

    clear_collision_region_object_clearCollisionRegion(object);
    free_collision_data(object->CollisionDataPtr);
    release_battle_object_memory(object);
}

Next object_updateOrDestroy(void) {
    object_update_or_destroy(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battleObject_destroyIfExtraSlotSet_80CE034 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 destroy_object_with_effect(BattleObject *object, u32 spawn_params);

enum { FIRST_SLOT = 1, SLOT_COUNT = 4 };

/* Check the four halfword slots behind the object's ExtraVars. If any is set,
 * remember which one (1-4) in Param1, drop the collision region, switch to the
 * wait-for-animation action and destroy the object with an effect.
 * Returns the collision flags to present; without a slot they are the table word of this handler, as in the original. */
u32 destroy_if_any_slot_set(BattleObject *object, u32 spawn_params) {
    const u16 *slots = (u16 *)object->ExtraBytes60;
    u32 slot;

    for (slot = FIRST_SLOT; slot <= SLOT_COUNT; slot++) {
        if (slots[slot - FIRST_SLOT] != 0) {
            object->Param1 = slot;
            clear_collision_region_object_clearCollisionRegion(object);
            object->CurAction = CUR_ACTION_WAIT_ANIM;
            object->CurPhaseAndPhaseInitialized = 0;
            return destroy_object_with_effect(object, spawn_params);
        }
    }
    return off_80CE02C[0];
}

/* battleObject_destroyIfExtraSlotSet_80CE034(r5 = battle object) -> r1 */
Next battleObject_destroyIfExtraSlotSet_80CE034(void) {
    u32 kept_r5 = R5;
    R1 = destroy_if_any_slot_set(G(BattleObject, R5), R4);
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── battle_destroyObjectWithEffect ── */
u32 battle_time_stop_flag(void);
void clear_panels_of_alliance(BattleObject *object, u32 *countOrSound, u32 *zeroOrListHead, u32 *excludedOrEffectZ);
u32 spawn_with_parent_identity(u32 x, u32 element, u32 z, u32 params, BattleObject *parent, u32 damage,
                               u32 chip_id_and_z);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);
u32 clear_impact_slot(u32 slotIndex, u32 unlinked);

enum { OWNER_EFFECT_KIND = 1 };

/* Destroys the object. With ExtraWord64 set it first clears the panels of its side and leaves its identity to a new
 * object of its owner; that waits for the end of a time stop.
 * Returns the collision flags to present: the bit of time stop while it waits. */
u32 destroy_object_with_effect(BattleObject *object, u32 spawn_params) {
    if (object->ExtraWord64 != 0) {
        if (battle_time_stop_flag() != 0) {
            return BATTLE_FLAG_TIME_STOP; /* try again on a later frame */
        }
        u32 left_count, spawn_x, spawn_z; /* the new object takes its place from what this leaves behind */
        clear_panels_of_alliance(object, &left_count, &spawn_x, &spawn_z);

        BattleObject *owner = object->RelatedObject1Ptr;
        u32 effect =
            spawn_with_parent_identity(spawn_x, object->Param1, spawn_z, spawn_params, owner,
                                       object->DamageAndStaminaDamageCounterDisabler, object->ChipIDAndZ16Save);
        queue_effect_with_head(owner->Alliance, OWNER_EFFECT_KIND, effect, (uintptr_t)owner);
    }
    clear_impact_slot(object->Alliance, 0);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

/* battle_destroyObjectWithEffect(r5 = battle object) -> r1 */
Next battle_destroyObjectWithEffect(void) {
    u32 saved_r4 = R4;
    R1 = destroy_object_with_effect(G(BattleObject, R5), R4);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_clearPanelsOfAlliance ── */
u32 get_panels_filtered_object_getPanelsFiltered(u32 required, u32 excluded, u8 *list);
SpawnedBattleObject spawn_panel_effect_report(u32 panelX, u32 panelY);

enum {
    PANEL_X_MASK_battle_clearPanelsOfAlliance = 7, /* packed panel byte: X in the low bits */
    PANEL_Y_SHIFT_battle_clearPanelsOfAlliance = 4 /* packed panel byte: Y in the high nibble */
};

enum { PANEL_LIST_SIZE_battle_clearPanelsOfAlliance = 0x38 }; /* bytes the original keeps on the stack for it */

enum { PANEL_EFFECT_SOUND = 0xA5 };

/* Fetch the panels matching the filter for the object's alliance and spawn the panel effect (with sound)
 * on each of them, last to first. panelList receives one packed byte per matching panel.
 * The three out-values follow the original's leftovers: the match count, zero and the excluded flags after
 * the search, then the sound id and what spawning the last effect leaves. */
void clear_panels_of_alliance(BattleObject *object, u32 *countOrSound, u32 *zeroOrListHead, u32 *excludedOrEffectZ) {
    _Alignas(u32) u8 panelList[PANEL_LIST_SIZE_battle_clearPanelsOfAlliance];
    /* Two filter words per alliance. */
    const Rec_byte_80CE0DC *filter = &byte_80CE0DC[object->Alliance];
    u32 requiredFlags = filter->unk_00;
    u32 forbiddenFlags = filter->unk_04;
    s32 index = get_panels_filtered_object_getPanelsFiltered(requiredFlags, forbiddenFlags, panelList);

    *countOrSound = index;
    *zeroOrListHead = 0;
    *excludedOrEffectZ = forbiddenFlags;

    while (--index >= 0) {
        u32 panel = panelList[index];
        u32 panelX = panel & PANEL_X_MASK_battle_clearPanelsOfAlliance;
        u32 panelY = panel >> PANEL_Y_SHIFT_battle_clearPanelsOfAlliance;
        SpawnedBattleObject effect = spawn_panel_effect_report(panelX, panelY);
        *zeroOrListHead = effect.list_head_or_slot_map;
        *excludedOrEffectZ = effect.z_or_pool_end;
        *countOrSound = PANEL_EFFECT_SOUND;
    }
}

/* battle_clearPanelsOfAlliance(r5 = battle object); r0, r1 and r3 are left as the last callee set them */
/* register form: the panel list is a stack buffer on the guest stack */
Next battle_clearPanelsOfAlliance(void) {
    u32 savedR4 = R4; /* 0x10 of saved registers + 0x28 for the panel list */
    clear_panels_of_alliance(G(BattleObject, R5), &R0, &R1, &R3);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnRelatedObject4d_80CE0EC ── */
enum {
    RELATED_OBJECT_TYPE3_INDEX = 0x4D /* type 3 object spawned here */
};

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn type 3 object 0x4D on behalf of `parent`. The new object remembers `related`,
 * takes the parent's alliance and the given damage word and chip ID, and is
 * flagged to keep updating during time stop. */
SpawnObject4DResult spawn_object_4d(BattleObject *related, u32 x, u32 y, u32 z, u32 params, BattleObject *parent,
                                    u32 damage, u32 chip_id) {
    BattleObject *object = spawn_type3(RELATED_OBJECT_TYPE3_INDEX, x, y, z, params).object;
    SpawnObject4DResult result;

    result.object = (uintptr_t)object;
    result.parent = (uintptr_t)parent;

    if (object == NULL) {
        return result;
    }

    object->RelatedObject1Ptr = related;
    object->Element = 0;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->Alliance = parent->Alliance;
    object->ChipIDAndZ16Save = chip_id;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return result;
}

/* battleObject_spawnRelatedObject4d_80CE0EC(r0 = related object, r1-r4 = spawn arguments, r5 = parent object,
 *             r6 = damage word, r7 = chip ID) -> r0 = new object or 0 */
Next battleObject_spawnRelatedObject4d_80CE0EC(void) {
    SpawnObject4DResult result = spawn_object_4d(G(BattleObject, R0), R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = result.object;
    R5 = result.parent;
    RETURN_TO_CALLER();
}
