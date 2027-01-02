/*
 * battle/objects/risky_honey_and_air_raid.c
 * The attack objects of RskyHny, AirRaid and the aqua spiral.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── riskyHoneyObject_80D30D0 ── */
void risky_honey_init(BattleObject *object);
void update_risky_honey(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame routine of the Risky Honey object: run its current state
 * (init, update or destroy), then update its sprite.
 * The last four arguments are handed on to the paused sprite update. */
static void risky_honey_object_main(BattleObject *obj, bool carry, bool overflow) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        risky_honey_init(obj);
        break;
    case CUR_STATE_UPDATE:
        update_risky_honey(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }

    step_paused_sprite(obj);
}

/* riskyHoneyObject_80D30D0(r5 = battle object) */
Next riskyHoneyObject_80D30D0(void) {
    u32 object = R5, saved_r4 = R4;
    risky_honey_object_main(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_init_80D30F4 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 present_collision_data(BattleObject *battle_object);
FrontDirection front_direction_of(BattleObject *obj);

enum {
    HONEY_PACKED_ANIM = 0x1001031,
    HONEY_PACKED_COLLISION = 0x4050100,
    HONEY_EFFECT_ID = 0x14,           /* effect spawned when setup fails */
    HONEY_EFFECT_Z_OFFSET = 0x100000, /* height of that effect above the object */
    HONEY_FLIGHT_DISTANCE = 0x280000,
    HONEY_HIT_EFFECT = 4,
    HONEY_LIFETIME_INDEX = 3 /* entries from a variant's speed to its second value */
};

/* Set up a RiskyHoney attack object: sprite, collision, palette, speed and lifetime.
 * If the sprite/collision setup fails, spawn an effect above it and free the object. */
void risky_honey_init(BattleObject *object) {
    set_coordinates_from_panels(object);

    if (battle_object_init_body(HONEY_PACKED_ANIM, HONEY_PACKED_COLLISION, object) == 0) {
        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z = object->ZCoord;

        spawn_effect_object_0(x, y, z + HONEY_EFFECT_Z_OFFSET, HONEY_EFFECT_ID);
        release_battle_object_memory(object);
        return;
    }

    object->Flags |= OBJECT_FLAG_VISIBLE;
    set_collision_hit_effect(object, HONEY_HIT_EFFECT);
    set_sprite_palette(object->Param1, (ObjectHeader *)object);

    /* Per-variant data: the speed, and a second value further along the same table */
    u32 variant = object->Param1;
    object->ExtraWord60 = byte_80D3164[variant];
    u32 secondIndex = variant + HONEY_LIFETIME_INDEX;
    object->ExtraWord64 = byte_80D3164[secondIndex];

    present_collision_data(object);

    /* Fly forward; the timer is the number of frames needed to cover the distance at that speed, in either direction */
    u32 direction = front_direction_of(object).facing_multiplier;
    u32 speed = object->ExtraWord60;
    object->XVelocity = direction * speed;
    object->Timer2 = bios_divide(HONEY_FLIGHT_DISTANCE, speed).quotient;

    object->CurState = CUR_STATE_UPDATE;
}

/* riskyHoneyObject_init_80D30F4(r5 = object) */
Next riskyHoneyObject_init_80D30F4(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    risky_honey_init(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_80D317C ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
CollisionPanelsResult honey_update_flight(BattleObject *obj, u32 *clearedRegion);
void update_risky_honey_phase(BattleObject *object, u32 *follow_result);
u32 risky_honey_phase8_update(BattleObject *obj);

/* Collision flags that destroy the object outright. */
#define HONEY_DESTROY_HIT_FLAGS 0xF3800000
/* Collision flags that knock the object into the hit action. */
#define HONEY_REACT_HIT_FLAGS 0x0C000000

enum {
    /* Actions are byte offsets into the handler table. */
    HONEY_ACTION_FLIGHT = 0,
    HONEY_ACTION_HIT = 4,
    HONEY_ACTION_VANISH = 8,
    /* Battle flag bit of time stop; handed to the collision presentation while time is stopped. */
    TIME_STOP_BATTLE_FLAG_riskyHoneyObject_update_80D317C = 0x4
};

/* Drop the object out of its collision region and mark it for destruction. */
static void destroy_honey(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame update of the RiskyHoney object: handle hits, run the current
 * action (unless time is stopped), then present the collision data. */
void update_risky_honey(BattleObject *obj) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    if (check_battle_over().result != 0) {
        destroy_honey(obj);
        return;
    }
    if (check_current_panel(obj).resultX == 0) {
        destroy_honey(obj);
        return;
    }

    CollisionData *collision = obj->CollisionDataPtr;
    u32 hitFlags = collision->FlagsFromCollision;
    if (hitFlags != 0) {
        if (hitFlags & HONEY_DESTROY_HIT_FLAGS) {
            destroy_honey(obj);
            return;
        }

        if (hitFlags & HONEY_REACT_HIT_FLAGS) {
            clear_collision_region_object_clearCollisionRegion(obj);
            if (obj->CurAction != HONEY_ACTION_HIT) {
                obj->CurAction = HONEY_ACTION_HIT;
                obj->CurPhaseAndPhaseInitialized = 0;
            }
        }
    }

    /* The value handed to the collision presentation depends on what ran last. */
    u32 presentFlags = TIME_STOP_BATTLE_FLAG_riskyHoneyObject_update_80D317C;
    if (battle_time_stop_flag() == 0) {
        switch (obj->CurAction) {
        case HONEY_ACTION_FLIGHT: {
            u32 clearedRegion = off_80D31E0[0];
            CollisionPanelsResult panels = honey_update_flight(obj, &clearedRegion);
            presentFlags = (clearedRegion & ~panels.done_mask) | panels.delta_y;
            break;
        }
        case HONEY_ACTION_HIT:
            presentFlags = jt_80D3254[0];
            update_risky_honey_phase(obj, &presentFlags);
            break;
        case HONEY_ACTION_VANISH:
            presentFlags = risky_honey_phase8_update(obj);
            break;
        default:
            break; /* no handler: the action is always one of the three above */
        }
    }

    present_collision_data(obj);
}

Next riskyHoneyObject_update_80D317C(void) {
    u32 savedR4 = R4, saved_r6 = R6, savedR7 = R7, savedLr = LR;
    update_risky_honey(G(BattleObject, R5));
    R4 = savedR4, R7 = savedR7, LR = savedLr, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_0x0_80D31EC ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_riskyHoneyObject_update_0x0_80D31EC(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 risky_honey_update_state0(BattleObject *obj, BattleObject *object_addr);
/* generated wrapper: riskyHoneyObject_update_0x0_sub_80D3326 calls its typed function risky_honey_update_state0 directly (C values, no guest registers) */
static inline void call_riskyHoneyObject_update_0x0_sub_80D3326(BattleObject *obj) {
    risky_honey_update_state0(obj, obj);
}

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum { PHASE_START_LEG = 0, PHASE_FLYING = 1 };

/* Fly the honey one frame along its velocity; destroy it once it is off the field.
 * Each time the flight timer runs out, the phase resets so a new leg is set up.
 * When the honey is destroyed, clearedRegion receives the emptied collision region (0). */
CollisionPanelsResult honey_update_flight(BattleObject *obj, u32 *clearedRegion) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    if (check_current_panel(obj).resultX == 0) {
        /* Left the field: drop the hitbox and move to the destroy state. */
        clear_collision_region_object_clearCollisionRegion(obj);
        *clearedRegion = 0;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        obj->CurAction = CUR_ACTION_ENTER;
        return panels;
    }

    if (obj->CurPhase == PHASE_START_LEG) {
        /* Start a new leg of the flight. */
        obj->CurPhase = PHASE_FLYING;
        call_riskyHoneyObject_update_0x0_sub_80D3326(obj);
        obj->Timer = obj->Timer2;
        call_object_setCoordinatesFromPanels_riskyHoneyObject_update_0x0_80D31EC(obj);
    }

    obj->XCoord += obj->XVelocity;
    obj->YCoord += obj->YVelocity;
    set_panels_from_object(obj);
    panels = update_collision_panels_object_updateCollisionPanels(obj);

    /* The leg ends when the timer counts down to zero (or was already there). */
    if (obj->Timer-- <= 1) {
        obj->CurPhase = PHASE_START_LEG;
    }

    return panels;
}

Next riskyHoneyObject_update_0x0_80D31EC(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = honey_update_flight(G(BattleObject, R5), &R1);
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_0x4_80D3240 ── */
u32 find_target_and_follow(BattleObject *obj);
u32 risky_honey_follow_and_tick(BattleObject *obj);

/* Phases of the Risky Honey object; CurPhase holds them as byte offsets. */
enum { PHASE_FIND_TARGET = 0, PHASE_FOLLOW_TARGET = 4 };

/* Run the update routine for the Risky Honey object's current phase.
 * follow_result receives the follow phase's result; the setup phase leaves it alone. */
void update_risky_honey_phase(BattleObject *object, u32 *follow_result) {
    switch (object->CurPhase) {
    case PHASE_FIND_TARGET:
        *follow_result = find_target_and_follow(object);
        break;
    case PHASE_FOLLOW_TARGET:
        *follow_result = risky_honey_follow_and_tick(object);
        break;
    default:
        break; /* no other phase exists */
    }
}

/* riskyHoneyObject_update_0x4_80D3240(r5 = battle object) -> r1 = the phase handler's */
Next riskyHoneyObject_update_0x4_80D3240(void) {
    R1 = jt_80D3254[0]; /* the setup handler is entered with its own address here */
    update_risky_honey_phase(G(BattleObject, R5), &R1);
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_0x4_0x0_80D325C ── */
PanelActorSearch find_actor_with_collision_on_panel(u32 panel_x, u32 panel_y, u32 alliance);
u32 risky_honey_follow_and_tick(BattleObject *obj);

/* Look for an actor with collision on the object's panel and remember it, then
 * move on to the next phase and run its update in the same frame.
 * Returns what the next phase's update returns. */
u32 find_target_and_follow(BattleObject *obj) {
    PanelActorSearch found = find_actor_with_collision_on_panel(obj->PanelX, obj->PanelY, obj->Alliance);

    obj->ExtraWord68 = (uintptr_t)found.actor;
    obj->Timer2 = BATTLE_OBJ_TIMER2_CHECK_STEP;
    /* phase 4, with its "initialized" byte cleared */
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;

    return risky_honey_follow_and_tick(obj);
}

void risky_honey_find_target(BattleObject *obj) {
    find_target_and_follow(obj);
}

/* riskyHoneyObject_update_0x4_0x0_80D325C(r5 = battle object) -> r1 */
Next riskyHoneyObject_update_0x4_0x0_80D325C(void) {
    R1 = find_target_and_follow(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_0x4_0x4_80D3278 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_riskyHoneyObject_update_0x4_0x4_80D3278(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_riskyHoneyObject_update_0x4_0x4_80D3278(
    BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_riskyHoneyObject_update_0x4_0x4_80D3278(u32 region,
                                                                                         BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* Follow the linked object's panel (if there is one) and tick the attack's timers:
 * every 5 frames, re-arm the collision region, or destroy the object once Timer2 runs out. */
u32 risky_honey_follow_and_tick(BattleObject *obj) {
    u32 result;
    BattleObject *linkedObj;
    u32 timer;
    u32 timer2;

    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = 1;
        obj->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
    }

    /* Stay on the same panel as the linked object */
    linkedObj = obj->ExtraObject68;
    result = (uintptr_t)linkedObj;
    if (linkedObj != 0) {
        u32 panelX = linkedObj->PanelX;
        u32 panelY = linkedObj->PanelY;

        obj->PanelX = panelX;
        obj->PanelY = panelY;
        call_object_setCoordinatesFromPanels_riskyHoneyObject_update_0x4_0x4_80D3278(obj);
        result = update_collision_panels_object_updateCollisionPanels(obj).delta_y;
    }

    timer = obj->Timer;
    obj->Timer = timer - 1;
    if ((s32)(timer - 1) > 0) {
        return result;
    }

    timer2 = obj->Timer2;
    obj->Timer2 = timer2 - 1;

    if ((s32)(timer2 - 1) > 0) {
        /* More periods left: set the collision region and restart the 5-frame timer */
        result = call_object_setCollisionRegion_riskyHoneyObject_update_0x4_0x4_80D3278(1, obj);
        obj->PhaseInitialized = 0;
    } else {
        /* Expired: remove the collision region and destroy the object */
        result = call_object_clearCollisionRegion_riskyHoneyObject_update_0x4_0x4_80D3278(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return result;
}

Next riskyHoneyObject_update_0x4_0x4_80D3278(void) {
    u32 result = risky_honey_follow_and_tick(G(BattleObject, R5));
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_0x8_80D32C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_riskyHoneyObject_update_0x8_80D32C4(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

enum {
    TIMER_BLINK_BIT = 0x2 /* timer bit that selects the visible frames of the blink */
};

/* Risky Honey object, phase 0x8. On first run, clear its collision region and arm a 10-frame timer.
 * The object blinks: it is visible only on frames where the timer's blink bit is set.
 * When the timer runs out, the object moves to the destroy state.
 * Returns the visible flag mask. */
u32 risky_honey_phase8_update(BattleObject *obj) {
    u8 flags;

    /* First frame in this phase: clear the collision region and start the timer. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        call_object_clearCollisionRegion_riskyHoneyObject_update_0x8_80D32C4(obj);
        obj->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;
    }

    /* Show the object, then hide it again on frames where the timer's blink bit is off. */
    flags = obj->Flags | OBJECT_FLAG_VISIBLE;
    if ((obj->Timer & TIMER_BLINK_BIT) == 0) {
        flags &= ~OBJECT_FLAG_VISIBLE;
    }
    obj->Flags = flags;

    /* Count the timer down; when it expires, switch the object to its destroy state. */
    if (--obj->Timer == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return OBJECT_FLAG_VISIBLE;
}

Next riskyHoneyObject_update_0x8_80D32C4(void) {
    u32 res = risky_honey_phase8_update(G(BattleObject, R5));
    R1 = res;
    RETURN_TO_CALLER();
}

/* ── spawnRiskyHoneyObject_80D32FE ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { RISKY_HONEY_OBJECT_ID = 0x74, RISKY_HONEY_HEADER_FLAG = 0x10 };

/* Spawn the Risky Honey object at the given panel, owned by `parent`.
 * It takes the parent's alliance and facing, and the given damage word.
 * spawn_z and spawn_params are only passed through to the spawner.
 * Returns the header flag bit if an object was spawned, else panel_y unchanged. */
u32 spawn_risky_honey(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                      u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(RISKY_HONEY_OBJECT_ID, panel_y, element, spawn_z, spawn_params);

    if (spawned.object == NULL) { /* no free object slot */
        return panel_y;
    }

    BattleObject *honey = spawned.object;

    honey->PanelX = panel_x;
    honey->PanelY = panel_y;
    honey->Element = element;
    honey->DamageAndStaminaDamageCounterDisabler = damage;
    honey->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    honey->RelatedObject1Ptr = parent;
    honey->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return RISKY_HONEY_HEADER_FLAG;
}

/* spawnRiskyHoneyObject_80D32FE(r0 = panel X, r1 = panel Y, r2 = element, r3, r4,
 *                               r5 = parent object, r6 = damage) -> r2, r3, r5 */
Next spawnRiskyHoneyObject_80D32FE(void) {
    u32 element = R2;
    BattleObject *parent = G(BattleObject, R5);
    R2 = spawn_risky_honey(R0, R1, element, R3, R4, parent, R6);
    R3 = element;
    R5 = (u32)(uintptr_t)parent;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_0x0_sub_80D3326 ── */
HoneyTarget find_risky_honey_target(BattleObject *obj);
void honey_turn_at_target_row(s32 targetColumn, s32 targetRow, BattleObject *obj);
void risky_honey_turn_at_column(BattleObject *obj_addr, u32 turnPanelX, s32 targetPanelY);
u32 update_risky_honey_facing(BattleObject *object, BattleObject *object_addr);

/* One frame of the Risky Honey object's first update state: pick a target panel, then
 * run the step for a hive that is standing still or one that has horizontal speed.
 * Returns the object's address as left by the final facing update. */
u32 risky_honey_update_state0(BattleObject *obj, BattleObject *object_addr) {
    HoneyTarget target = find_risky_honey_target(obj);

    if (obj->XVelocity == 0) {
        honey_turn_at_target_row(target.column, target.row, obj);
    } else {
        risky_honey_turn_at_column(obj, target.column, target.row);
    }

    return update_risky_honey_facing(obj, object_addr);
}

/* The object stays the caller's current object after the update. */
Next riskyHoneyObject_update_0x0_sub_80D3326(void) {
    u32 object = R5;
    risky_honey_update_state0(G(BattleObject, R5), G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_0x0_sub_80D3342 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_riskyHoneyObject_update_0x0_sub_80D3342(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

typedef struct {
    u32 panelX, panelY, columnStep;
    BattleObject *object;
} call_sub_80D3374_result;
NearestPanelResult find_nearest_panel_in_columns(u32 column, u32 columnStep, BattleObject *object);
/* generated wrapper: battle_findNearestPanelInColumns_80D3374 calls its typed function find_nearest_panel_in_columns directly (C values, no guest registers) */
static inline call_sub_80D3374_result call_sub_80D3374(u32 r0, u32 r4, BattleObject *r5) {
    NearestPanelResult result = find_nearest_panel_in_columns(r0, r4, r5);
    return (call_sub_80D3374_result){result.panelX, result.panelY, r4, r5};
}

enum {
    RIGHT_OFFBOARD_COLUMN = 7, /* column just past the right edge of the field */
    FALLBACK_ROW = 2
};

/* Search for a target panel from the related object's column, first toward the
 * front and then the other way. A non-zero hit is returned as it came back.
 * If neither direction finds anything, return the fallback pair: the column past
 * the opposing side's edge (7 for alliance 0, 0 for alliance 1) and row 2. */
HoneyTarget find_risky_honey_target(BattleObject *obj) {
    u32 front_step = call_object_getFrontDirection_riskyHoneyObject_update_0x0_sub_80D3342(obj);
    u32 column = obj->RelatedObject1Ptr->PanelX;

    call_sub_80D3374_result search = call_sub_80D3374(column + front_step, front_step, obj);

    if (search.panelX == 0) {
        u32 back_step = -search.columnStep;

        obj = search.object;
        column = obj->RelatedObject1Ptr->PanelX;
        search = call_sub_80D3374(column, back_step, obj);

        if (search.panelX == 0) {
            u32 opposing_side = search.object->Alliance ^ 1;
            return (HoneyTarget){opposing_side * RIGHT_OFFBOARD_COLUMN, FALLBACK_ROW};
        }
    }

    return (HoneyTarget){search.panelX, search.panelY};
}

/* riskyHoneyObject_update_0x0_sub_80D3342(r5 = object) -> r0, r1; r4 is preserved */
Next riskyHoneyObject_update_0x0_sub_80D3342(void) {
    u32 saved_r4 = R4; /* the battle_findNearestPanelInColumns_80D3374 calls use r4 for the search step */
    HoneyTarget target = find_risky_honey_target(G(BattleObject, R5));
    R0 = target.column;
    R1 = target.row;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_findNearestPanelInColumns_80D3374 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_sub_80D3374;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_80D3374
call_GetAllianceDependentPanelParamArgs_sub_80D3374(u32 *table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(table, object);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_80D3374){result.param, result.args};
}

PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 param2, u32 param3);
typedef struct {
    u32 count;
    u32 last_row_value;
} call_object_getPanelsInColumnFiltered_result_sub_80D3374;
/* generated wrapper: object_getPanelsInColumnFiltered calls its typed function scan_panel_column directly (C values, no guest registers) */
static inline call_object_getPanelsInColumnFiltered_result_sub_80D3374
call_object_getPanelsInColumnFiltered_sub_80D3374(u32 object, u32 param2, u32 param3, u8 *panel_id_list) {
    PanelColumnScan result = scan_panel_column(object, panel_id_list, param2, param3);
    return (call_object_getPanelsInColumnFiltered_result_sub_80D3374){result.count, result.last_row_value};
}

enum {
    FIRST_PANEL_COLUMN_battle_findNearestPanelInColumns_80D3374 = 1,
    LAST_PANEL_COLUMN_battle_findNearestPanelInColumns_80D3374 = 6,
    PANEL_LIST_SIZE_battle_findNearestPanelInColumns_80D3374 =
        4, /* up to three panels of a column and the terminator */
    PANEL_X_MASK_battle_findNearestPanelInColumns_80D3374 = 7
};

static u32 row_distance(u32 rowA, u32 rowB) {
    s32 diff = rowA - rowB;
    return diff < 0 ? -diff : diff;
}

/* Starting at `column`, step by `columnStep` until a column holds a panel passing the
 * alliance-dependent filter. In that column, pick the panel whose row is closest to the
 * object's row (ties go to the smaller row). Panels are packed as (y << 4) | x. */
NearestPanelResult find_nearest_panel_in_columns(u32 column, u32 columnStep, BattleObject *object) {
    NearestPanelResult result;
    u8 panelList[PANEL_LIST_SIZE_battle_findNearestPanelInColumns_80D3374];
    u32 count;
    u32 index;
    u32 objectY;
    u32 best;

    for (;;) {
        /* the filter table is ROM data at label off_80D33F4: one entry per alliance */
        call_GetAllianceDependentPanelParamArgs_result_sub_80D3374 filter =
            call_GetAllianceDependentPanelParamArgs_sub_80D3374(off_80D33F4, object);
        call_object_getPanelsInColumnFiltered_result_sub_80D3374 found =
            call_object_getPanelsInColumnFiltered_sub_80D3374(column, filter.param, filter.args, panelList);

        count = found.count;
        if (count != 0) {
            break;
        }

        column += columnStep;
        if (column < FIRST_PANEL_COLUMN_battle_findNearestPanelInColumns_80D3374 ||
            column > LAST_PANEL_COLUMN_battle_findNearestPanelInColumns_80D3374) {
            /* ran off the field; the second result stays as the last search left it */
            result.panelX = 0;
            result.panelY = found.last_row_value;
            return result;
        }
    }

    panelList[count] = 0; /* terminate the list */

    objectY = object->PanelY;
    best = panelList[0];
    for (index = 1; panelList[index] != 0; index++) {
        u32 panel = panelList[index];
        u32 panelY = panel >> 4;
        bool closer = true;

        if (panelY != objectY) {
            u32 distance = row_distance(panelY, objectY);
            u32 bestDistance = row_distance(best >> 4, objectY);

            closer = distance < bestDistance || (distance == bestDistance && panelY < (best >> 4));
        }
        if (closer) {
            best = panelList[index];
        }
    }

    result.panelX = best & PANEL_X_MASK_battle_findNearestPanelInColumns_80D3374;
    result.panelY = best >> 4;
    return result;
}

/* battle_findNearestPanelInColumns_80D3374(r0 = start column, r4 = column step, r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_findNearestPanelInColumns_80D3374(void) {
    NearestPanelResult result = find_nearest_panel_in_columns(R0, R4, G(BattleObject, R5));
    R0 = result.panelX;
    R1 = result.panelY;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_0x0_sub_80D3404 ── */
u32 inc_param3_cycle_counter(BattleObject *object);

enum {
    TURN_CYCLE_LIMIT = 2 /* the honey turns only while the cycle counter was below this */
};

/* Once the honey has reached the target row in its direction of travel, step the
 * cycle counter; while its previous value is below the limit, turn the honey toward
 * the target column: sweep sideways if that column differs from its own, or bounce
 * back vertically if it matches. */
void honey_turn_at_target_row(s32 targetColumn, s32 targetRow, BattleObject *obj) {
    s32 row = obj->PanelY;

    /* Moving up: negate both rows so "not yet there" is the same comparison. */
    if ((s32)obj->YVelocity < 0) {
        targetRow = 0 - targetRow;
        row = -row;
    }
    if (targetRow > row) {
        return;
    }

    s32 previousCount = inc_param3_cycle_counter(obj);
    if (previousCount >= TURN_CYCLE_LIMIT) {
        return;
    }

    s32 panelX = obj->PanelX;

    if (targetColumn == panelX) {
        obj->YVelocity = 0 - obj->YVelocity;
    } else {
        u32 direction = targetColumn > panelX ? 1 : -1;
        obj->XVelocity = obj->ExtraWord60 * direction;
        obj->YVelocity = 0;
    }
}

/* riskyHoneyObject_update_0x0_sub_80D3404(r0 = target column, r1 = target row, r5 = battle object) */
Next riskyHoneyObject_update_0x0_sub_80D3404(void) {
    honey_turn_at_target_row((s32)R0, (s32)R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_0x0_sub_80D343C ── */
u32 inc_param3_cycle_counter(BattleObject *object);

enum {
    MAX_PREVIOUS_TURN_COUNT = 2, /* no turn once the counter had reached this value */
};

/* Turn the Risky Honey object once it has reached the turning column in its
 * direction of travel. On the target row it bounces back horizontally.
 * Otherwise it stops moving sideways and heads up or down towards that row. */
void risky_honey_turn_at_column(BattleObject *obj, u32 turnPanelX, s32 targetPanelY) {
    u32 panelX = obj->PanelX;

    /* Mirror both columns when moving left, so one comparison covers both directions. */
    if ((s32)obj->XVelocity < 0) {
        turnPanelX = -turnPanelX;
        panelX = -panelX;
    }
    if ((s32)turnPanelX > (s32)panelX) {
        return; /* not there yet */
    }

    if ((s32)inc_param3_cycle_counter(obj) >= MAX_PREVIOUS_TURN_COUNT) {
        return; /* no turn this time */
    }

    s32 panelY = obj->PanelY;

    if (targetPanelY == panelY) {
        obj->XVelocity = -obj->XVelocity;
    } else {
        u32 direction = targetPanelY > panelY ? 1 : -1;
        u32 speed = obj->ExtraWord64;

        obj->YVelocity = speed * direction;
        obj->XVelocity = 0;
    }
}

/* riskyHoneyObject_update_0x0_sub_80D343C(r0 = turning column, r1 = target row, r5 = object) */
Next riskyHoneyObject_update_0x0_sub_80D343C(void) {
    risky_honey_turn_at_column(G(BattleObject, R5), R0, R1);
    RETURN_TO_CALLER();
}

/* ── riskyHoneyObject_update_0x0_sub_80D3474 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_riskyHoneyObject_update_0x0_sub_80D3474(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

void refresh_sprite_and_arm(BattleObject *object);
/* generated wrapper: battleObject_refreshSpriteAndArm_800F2C6 calls its typed function refresh_sprite_and_arm directly (C values, no guest registers) */
static inline u32 call_battleObject_refreshSpriteAndArm_800F2C6_riskyHoneyObject_update_0x0_sub_80D3474(
    BattleObject *object) {
    refresh_sprite_and_arm(object);
    return (u32)(uintptr_t)object;
}

/* While the honey object is moving horizontally, flip it when its X velocity
 * points the opposite way to its enemy direction, then refresh its sprite.
 * A stationary object is left untouched. Returns the object's address, unchanged. */
u32 update_risky_honey_facing(BattleObject *object, BattleObject *object_addr) {
    s32 enemy_direction = call_object_getEnemyDirection_riskyHoneyObject_update_0x0_sub_80D3474(object_addr);
    s32 x_velocity = object->XVelocity;

    if (x_velocity == 0) {
        return (uintptr_t)object_addr;
    }

    bool flipped = (enemy_direction < 0) != (x_velocity < 0);
    object->DirectionFlip = flipped;
    return call_battleObject_refreshSpriteAndArm_800F2C6_riskyHoneyObject_update_0x0_sub_80D3474(object_addr);
}

/* riskyHoneyObject_update_0x0_sub_80D3474(battle object in R5) */
Next riskyHoneyObject_update_0x0_sub_80D3474(void) {
    R5 = update_risky_honey_facing(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_incParam3CycleCounter ── */
/* Advance the object's Param3 cycle counter by one (stored as a byte).
 * Returns the counter's value from before the increment; callers branch on
 * how it compares with 2. */
u32 inc_param3_cycle_counter(BattleObject *object) {
    u32 previous = object->Param3;
    object->Param3 = previous + 1;
    return previous;
}

/* object_incParam3CycleCounter(r5 = battle object) -> flags of (old counter - 2).
 * r0-r3 are left as the caller had them. */
Next object_incParam3CycleCounter(void) {
    u32 previous = inc_param3_cycle_counter(G(BattleObject, R5));
    SET_FLAGS_CMP(previous, 2);
    RETURN_TO_CALLER();
}

/* ── t3_0x75_80D34CC ── */
/* the handlers of off_80D34E0 (typed functions, called directly) */
u32 init_enemy_variant(BattleObject *self, u32 linked_params, u32 action_arg_b, u32 action_arg_c, u32 action_arg_d);
u32 update_battle_object_battle_objectUpdateSetFlag2(u32 collision_target, ObjectHeader *object_addr,
                                                     ObjectHeader *header, u32 action_arg_b, u32 action_arg_c,
                                                     u32 action_arg_d);
void step_signal_related_then_destroy(BattleObject *object);
/* Per-frame update of battle object type 3, index 0x75: run the handler for its
 * current state (init, update, destroy). CurState is a byte offset into the
 * table of handler pointers. */
static u32 update_object_by_state(BattleObject *object, u32 linked_params, u32 action_arg_b, u32 action_arg_c,
                                  u32 action_arg_d) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        return init_enemy_variant(object, linked_params, action_arg_b, action_arg_c, action_arg_d);
    case CUR_STATE_UPDATE:
        return update_battle_object_battle_objectUpdateSetFlag2(
            linked_params, (ObjectHeader *)object, (ObjectHeader *)object, action_arg_b, action_arg_c, action_arg_d);
    case CUR_STATE_DESTROY:
        step_signal_related_then_destroy(object);
        return (uintptr_t)object;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x6ce8b500) */
        return (uintptr_t)object;
    }
}

/* t3_0x75_80D34CC(r5 = battle object) */
Next t3_0x75_80D34CC(void) {
    R5 = update_object_by_state(G(BattleObject, R5), R4, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_stepSignalRelatedThenDestroy ── */
void reset_battle_object_phase_sub_80B8A0A(BattleObject *object);
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Signal the two linked objects that this one is going away, then destroy it:
 * the related object moves to phase 8, and the object held in the extra word
 * gets its destroy state set (8 written at its state field). */
void step_signal_related_then_destroy(BattleObject *object) {
    reset_battle_object_phase_sub_80B8A0A(object->RelatedObject1Ptr);

    /* read only after the first call, as it may touch this object;
     * the callee's returned value is not used, so its previous value is 0 */
    set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(object->ExtraObject6c, 0);

    release_battle_object_object_genericDestroy(object);
}

/* battle_stepSignalRelatedThenDestroy(r5 = battle object) */
Next battle_stepSignalRelatedThenDestroy(void) {
    step_signal_related_then_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initEnemyVariant ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 present_collision_data(BattleObject *battle_object);
LinkedSpawnResult_battle_spawnLinkedType1Obj3 spawn_linked_type1_obj3(u32 x, u32 y, u32 extraVars, u32 params,
                                                                      BattleObject *parent);
u32 update_battle_object_battle_objectUpdateSetFlag2(u32 collision_target, ObjectHeader *object_addr,
                                                     ObjectHeader *header, u32 action_arg_b, u32 action_arg_c,
                                                     u32 action_arg_d);

enum {
    ENEMY_VARIANT_SPRITE_LOAD_FLAGS = 0x80,
    ENEMY_VARIANT_SPRITE_CATEGORY = 4,
    ENEMY_VARIANT_SPRITE_INDEX = 0x18,
    ENEMY_VARIANT_NAME_ID = 0xE7,
    ENEMY_COLLISION_SELF_TYPE = 0x13,
    ENEMY_COLLISION_TARGET_TYPE = 0x14,
    ENEMY_COLLISION_HIT_MODIFIER = 3
};

/* Set up a newly spawned enemy object. Its Param1 picks the variant, which
 * decides its HP, palette and starting timer. If no collision data can be
 * allocated, the object is freed instead.
 * The linked params and action arguments are only handed on to the callees.
 * Returns the object the caller is left working on. */
u32 init_enemy_variant(BattleObject *self, u32 linked_params, u32 action_arg_b, u32 action_arg_c, u32 action_arg_d) {
    ObjectHeader *header = (ObjectHeader *)self;

    self->Flags |= OBJECT_FLAG_VISIBLE;

    /* load the sprite and start its first animation */
    load_object_sprite_sprite_load(ENEMY_VARIANT_SPRITE_LOAD_FLAGS, ENEMY_VARIANT_SPRITE_CATEGORY,
                                   ENEMY_VARIANT_SPRITE_INDEX, header);
    set_sprite_shadow_flags(header);
    self->CurAnimAndCurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    u32 flip = read_object_flip(self).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)self);

    /* place it on its panel */
    set_coordinates_from_panels(self);
    self->ZCoord = 0;
    self->FuturePanelXY = self->PanelXY;

    /* apply the variant's stats */
    self->NameID = ENEMY_VARIANT_NAME_ID;
    const Rec_byte_80D34C0 *stats = &byte_80D34C0[self->Param1];
    self->ExtraWord60 = (uintptr_t)stats;
    u16 hp = stats->unk_03;
    self->HP = hp;
    self->MaxHP = hp;
    self->Timer = stats->unk_00 << 1;
    set_sprite_palette(stats->unk_02, header);

    CollisionData *collision = create_collision_data(self).data;
    if (collision == NULL) {
        release_battle_object_memory(self);
        return (uintptr_t)self;
    }

    u32 frozen_self_flags = ENEMY_COLLISION_TARGET_TYPE;
    CollisionSetupResult setup = setup_collision_data_reporting_frozen_flags(
        collision, self, self, ENEMY_COLLISION_SELF_TYPE, ENEMY_COLLISION_TARGET_TYPE, ENEMY_COLLISION_HIT_MODIFIER,
        &frozen_self_flags);
    present_collision_data(self);

    /* attach the linked object, then switch to the update state */
    LinkedSpawnResult_battle_spawnLinkedType1Obj3 linked =
        spawn_linked_type1_obj3(setup.status_arg, frozen_self_flags, 0, linked_params, self);
    self->RelatedObject1Ptr = linked.obj;
    self->CurState = CUR_STATE_UPDATE;

    /* run the first update, with the new collision data as its first action argument */
    return update_battle_object_battle_objectUpdateSetFlag2(linked_params, header, header, action_arg_b, action_arg_c,
                                                            action_arg_d);
}

/* battle_initEnemyVariant(r5 = battle object) -> r5; other registers are left by the last callee */
Next battle_initEnemyVariant(void) {
    u32 saved_r7 = R7;
    R5 = init_enemy_variant(G(BattleObject, R5), R4, R9, R11, R12);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateSetFlag2 ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void finish_collision_hit_reaction(u32 entry_r4, BattleObject *object);
void count_down_object_timer(BattleObject *object);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);

/* Per-frame update of a battle object: show it, process hits and its timer, run the handler
 * for its current action, then update its sprite and collision data.
 * Returns the object's address so the caller can write it back. */
u32 update_battle_object_battle_objectUpdateSetFlag2(u32 collision_target, ObjectHeader *object_addr,
                                                     ObjectHeader *header, u32 action_arg_b, u32 action_arg_c,
                                                     u32 action_arg_d) {
    header->Flags |= OBJECT_FLAG_VISIBLE;

    clear_final_palette(object_addr);

    BattleObject *object = (BattleObject *)object_addr;
    finish_collision_hit_reaction(collision_target, object);
    count_down_object_timer(object);

    /* run the object's current action from the handler table; the two zeros are
     * scratch arguments that carry nothing for the handlers */
    dispatch_battle_action(A_off_80D35B8, 0, 0, collision_target, object, action_arg_b, action_arg_c, action_arg_d);

    update_object_sprite_object_updateSprite(object);
    present_collision_data(object);

    return (uintptr_t)object_addr;
}

Next battle_objectUpdateSetFlag2(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_lr = LR;
    R5 = update_battle_object_battle_objectUpdateSetFlag2(R4, G(ObjectHeader, R5), G(ObjectHeader, R5), R9, R11, R12);
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_setAnim0PlaySound94GotoAction8_80D35E0 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 battle_time_stop_flag(void);
SoundQueueFlags set_anim1_play_sound_goto_phase4(BattleObject *obj, u32 sound_param);
u32 rise_z_until_timer(BattleObject *object);

enum {
    DELAY_WAIT_SOUND = 0x94,
    PHASE_START_RISE = 0,
    PHASE_RISE = 4,
    TIME_STOP_MASK = 4,
    RISE_Z_STEP_battleObject_setAnim0PlaySound94GotoAction8_80D35E0 = 0xA000
};

typedef struct {
    u32 value;
    u32 phase_data;
} ObjectPhaseTickResult;

/* Stop the animation, start the 10-frame wait and reset the action phase. */
static u32 start_object_action(volatile Rec_start_object_action_object *object, u32 sound_param) {
    object->CurAnim = 0;
    object->CurAnim = 0;
    object->Timer2 = BATTLE_OBJ_TIMER2_WAIT_DELAY;
    play_sound_effect(DELAY_WAIT_SOUND, sound_param);
    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

/* Freeze the object during time stop. Otherwise advance its rising animation. */
static ObjectPhaseTickResult object_phase_tick(BattleObject *object, u32 sound_param) {
    u32 time_stop = battle_time_stop_flag();
    if (time_stop != 0) {
        return (ObjectPhaseTickResult){time_stop, TIME_STOP_MASK};
    }

    u32 phase = object->CurPhase;
    ObjectPhaseTickResult result = {phase, 0};

    switch (phase) {
    case PHASE_START_RISE:
        result.phase_data = jt_80D3618[PHASE_START_RISE];
        set_anim1_play_sound_goto_phase4(object, sound_param);
        result.value = PHASE_RISE;
        break;

    case PHASE_RISE:
        result.value = rise_z_until_timer(object) - 1;
        result.phase_data = RISE_Z_STEP_battleObject_setAnim0PlaySound94GotoAction8_80D35E0;
        break;

    default:
        /* No handler exists beyond the two rising phases. */
        break;
    }

    return result;
}

Next battleObject_setAnim0PlaySound94GotoAction8_80D35E0(void) {
    R0 = start_object_action(G(Rec_start_object_action_object, R5), R2);
    RETURN_TO_CALLER();
}

Next loc_80D35FE(void) {
    ObjectPhaseTickResult result = object_phase_tick(G(BattleObject, R5), R2);
    R0 = result.value;
    R1 = result.phase_data;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_setAnim1PlaySoundA9GotoPhase4 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ANIM_PHASE4 = 1,
    PHASE4_TIMER = 0x1E,        /* 30 frames */
    SOUND_PHASE4 = 0xAA + 0xFF, /* sound effect 0x1A9 */
    NEXT_PHASE = 4
};

/* Switch the battle object to animation 1, start a 30-frame timer, play sound 0x1A9 and move on to
 * phase 4 (with the phase not yet initialized). */
SoundQueueFlags set_anim1_play_sound_goto_phase4(BattleObject *obj, u32 sound_param) {
    obj->CurAnim = ANIM_PHASE4;
    obj->Timer2 = PHASE4_TIMER;

    SoundQueueFlags sound_flags = play_sound_effect(SOUND_PHASE4, sound_param);

    obj->CurPhaseAndPhaseInitialized = NEXT_PHASE;
    return sound_flags;
}

/* Adapter: the battle object comes in as the object pointer, the sound parameter is passed through to
 * the sound call. The result is the new phase. */
Next battle_setAnim1PlaySoundA9GotoPhase4(void) {
    SoundQueueFlags flags = set_anim1_play_sound_goto_phase4(G(BattleObject, R5), R2);
    R0 = NEXT_PHASE;
    RETURN_TO_CALLER();
}

/* ── battle_objectRiseZUntilTimer ── */
#define RISE_Z_STEP      0xA000 /* height gained per frame */
#define RISE_DONE_ACTION 9      /* action entered once the rise is over */

/* Raise the object by one step and count down its rise timer. When the timer
 * runs out, switch to the next action, starting from its first phase.
 * Returns the timer value from before this frame's countdown.
 * The header types Z as u16, but the game keeps height as a 32-bit value
 * (the carry goes into the next halfword), so it is updated through a u32 view. */
u32 rise_z_until_timer(BattleObject *object) {
    *(u32 *)&object->Z += RISE_Z_STEP;

    u32 timer = object->Timer2;
    object->Timer2 = timer - 1;

    if (timer == 1) {
        object->CurAction = RISE_DONE_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return timer;
}

/* battle_objectRiseZUntilTimer(the battle object) -> r0 = timer left, r1 = rise step */
Next battle_objectRiseZUntilTimer(void) {
    u32 timer = rise_z_until_timer(G(BattleObject, R5));
    R0 = timer - 1;
    R1 = RISE_Z_STEP;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickCurPhaseUnlessTimeStop_80D3654 ── */
u32 battle_time_stop_flag(void);
SpawnOwnedResult begin_phase_with_owned_object(BattleObject *obj);
void update_panel_list_spawner(BattleObject *obj);

/* CurPhase values (byte offsets into the handler table) */
enum { PANEL_LIST_BEGIN = 0, PANEL_LIST_SPAWN = 4 };

/* Runs the current phase of an object that attacks a list of panels, except during time stop. */
static void update_object_phase_sub_80D3654(BattleObject *object) {
    if (battle_time_stop_flag() != 0) {
        return;
    }
    switch (object->CurPhase) {
    case PANEL_LIST_BEGIN:
        begin_phase_with_owned_object(object);
        break;
    case PANEL_LIST_SPAWN:
        update_panel_list_spawner(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_tickCurPhaseUnlessTimeStop_80D3654(r5 = battle object) */
Next battleObject_tickCurPhaseUnlessTimeStop_80D3654(void) {
    update_object_phase_sub_80D3654(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setAnim2SpawnObject54GotoPhase4_80D3678 ── */
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);

enum {
    PHASE_AFTER_SPAWN = 4,
    COMPANION_SPAWN_ARG4 = 0x12810 /* fifth spawn argument used for this companion object */
};

/* Set up the object's next attack phase: switch to animation 2, load its timer
 * from the parameter block, spawn the companion object it owns, and advance to
 * phase 4. Returns the spawn's results. */
SpawnOwnedResult begin_phase_with_owned_object(BattleObject *obj) {
    obj->CurAnim = CUR_ANIM_SETTLE;

    /* the first extra word points to a parameter block; its second byte is the duration */
    Rec_begin_phase_with_owned_object_params *params = obj->OwnedObjectParams;
    obj->Timer2 = params->unk_01;
    obj->ExtraWord64 = 1;

    /* keep the spawned object's address for later phases */
    SpawnOwnedResult spawned = spawn_owned_object54(0, 0, 1, 0, COMPANION_SPAWN_ARG4, obj);
    obj->ExtraWord6c = (uintptr_t)spawned.object;

    /* also clears the "phase initialized" byte */
    obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_SPAWN;
    return spawned;
}

Next battleObject_setAnim2SpawnObject54GotoPhase4_80D3678(void) {
    u32 saved_r4 = R4; /* the caller's value must survive the spawn */
    SpawnOwnedResult spawned = begin_phase_with_owned_object(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPanelSpawner_80D369E ── */
BattleOverResult check_battle_over(void);
void spawn_object_from_panel_list(BattleObject *object);

enum {
    PANEL_SPAWN_INTERVAL = 10,  /* frames between two spawns */
    PANEL_SPAWNER_FINISHED = 2, /* CurAction once the battle has ended */
};

/* Every PANEL_SPAWN_INTERVAL frames (ExtraWord64), spawn the next object from the panel list while spawns remain
 * (Timer2). Once the battle is over, move on to the finishing action. */
void update_panel_list_spawner(BattleObject *obj) {
    if (check_battle_over().result != 0) {
        obj->CurAction = PANEL_SPAWNER_FINISHED;
        obj->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    obj->ExtraWord64--;
    if (obj->ExtraWord64 != 0 || obj->Timer2 == 0) {
        return;
    }
    obj->Timer2--;
    spawn_object_from_panel_list(obj);
    obj->ExtraWord64 = PANEL_SPAWN_INTERVAL;
}

/* battleObject_tickPanelSpawner_80D369E(r5 = spawner object) */
Next battleObject_tickPanelSpawner_80D369E(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_panel_list_spawner(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectRunDestroyStep_80D36CE ── */
u32 get_object_flags2(BattleObject *object);
void spawn_with_object_attrs(u32 attrs, BattleObject *object);
BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

/* Object flag 2 bits that choose how the object is destroyed. */
#define DESTROY_FLAG2_NOT_BOMB 0x8000
#define DESTROY_FLAG2_NO_BLINK 0x300000

enum {
    BOMB_EXPLOSION_HEIGHT = 0x14 << 16, /* how far above the object the bomb explosion appears */
    BOMB_EXPLOSION_PARAMS = 0,
    BLINK_EFFECT_HEIGHT = 0xC << 16, /* how far above the object the post-blink effect appears */
    BLINK_EFFECT_PARAMS = 0x14,
    NO_BLINK_SPAWN_ATTRS = 6,     /* base attributes of the spawn that replaces blinking */
    BLINK_RUNNING = 0,            /* blink step: the timer has not expired */
    BLINK_FINISHED = 1,           /* blink step: the timer expired, no effect needed */
    DESTROYED_CLEARED_FLAG = 0x02 /* object header flag cleared on removal */
};

/* Spawn an effect object at the object's position, raised by zOffset. */
static void spawn_effect_above(BattleObject *object, u32 zOffset, u32 effect) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    spawn_effect_object_0(x, y, z + zOffset, effect);
}

/* Run the destroy state of a battle object: show its explosion or blink it out,
 * then remove it from the battle once that is done. */
static u32 destroy_object_step(u32 soundArg, BattleObject *object) {
    u32 result;
    RemovePanelReserveResult panel;
    u32 flags2 = get_object_flags2(object);
    u32 listCount;
    u32 listLastEntry;
    bool carry;
    bool overflow;

    if (!(flags2 & DESTROY_FLAG2_NOT_BOMB)) {
        /* bomb hit: sound and explosion */
        play_sound_effect(SOUND_HIT_BOMB_1, soundArg);
        spawn_effect_above(object, BOMB_EXPLOSION_HEIGHT, BOMB_EXPLOSION_PARAMS);
    } else if (flags2 & DESTROY_FLAG2_NO_BLINK) {
        spawn_with_object_attrs(NO_BLINK_SPAWN_ATTRS, object);
    } else {
        BlinkResult_battle_objectDestroyBlinkStep blink = destroy_blink_step(flags2, object);

        if (blink.state == BLINK_RUNNING) {
            /* still blinking: flags are those of comparing the 0 with 0 */
            result = blink.mask;
            return result;
        }
        if (blink.state != BLINK_FINISHED) {
            spawn_effect_above(object, BLINK_EFFECT_HEIGHT, BLINK_EFFECT_PARAMS);
        }
    }

    /* take the object out of the battle */
    dispatch_destroy_events(object);
    clear_battle_object_list((uintptr_t)object, &listCount, &listLastEntry);
    clear_collision_region_object_clearCollisionRegion(object);
    panel = remove_panel_reserve(object->FuturePanelX, object->FuturePanelY, (uintptr_t)object);

    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    result = DESTROYED_CLEARED_FLAG;

    /* Pick compare operands that give exactly that. (C clear with V set cannot come out of a compare
     * with N clear.). */
    carry = panel.cmp_a >= panel.cmp_b;
    overflow = (((panel.cmp_a ^ panel.cmp_b) & (panel.cmp_a ^ (panel.cmp_a - panel.cmp_b))) >> 31) != 0;
    if (!carry) {
    } else if (overflow) {
    }
    return result;
}

/* battle_objectRunDestroyStep_80D36CE(r2 = sound argument, r5 = object) */
Next battle_objectRunDestroyStep_80D36CE(void) {
    u32 object = R5, saved_r7 = R7;
    u32 result = destroy_object_step(R2, G(BattleObject, R5));
    R5 = object, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectWithAlliance ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);

/* Battle object type index spawned by this routine (type-3 object list). */
#define SPAWNED_OBJECT_INDEX 0x75
/* Bit set in the new object's header flags. */
#define SPAWNED_OBJECT_FLAG 0x10

/* Spawn battle object 0x75 on panel (panel_x, panel_y), give it the parent's alliance and facing, and
 * register it as a field object. panel_y, arg2, arg3 and arg4 are also handed to the spawner as they
 * are. damage is the damage word stored in the new object.
 * The result holds panel_x, panel_y and arg2 as given if nothing was spawned, else what the field
 * registration returned; the parent comes back in both cases. */
SpawnWithAllianceResult spawn_object_with_alliance(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, u32 arg4,
                                                   BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(SPAWNED_OBJECT_INDEX, panel_y, arg2, arg3, arg4);
    if (spawned.object == NULL) {
        return (SpawnWithAllianceResult){panel_x, panel_y, arg2, parent};
    }

    BattleObject *object = spawned.object;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->PanelX = panel_x;
    object->PanelY = panel_y;

    /* alliance (low byte) and direction flip (high byte) are copied together */
    u32 alliance_and_flip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = alliance_and_flip;

    (object)->Flags |= SPAWNED_OBJECT_FLAG;

    struct BattleSlotResult field = place_battle_object(spawned.object, alliance_and_flip & 0xFF, 1);
    return (SpawnWithAllianceResult){field.address, field.displaced_object, field.spare_value, parent};
}

Next battle_spawnObjectWithAlliance(void) {
    SpawnWithAllianceResult result = spawn_object_with_alliance(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = (u32)(uintptr_t)result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectFromPanelList ── */
u32 count_front_column_panels(BattleObject *object, u8 *panelList);
PositiveRngResult step_positive_rng(void);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
RelativePanelResult pick_random_relative_panel(u32 panel_x, u32 panel_y, u32 set_params, u32 clear_params,
                                               const s8 *offsets, u32 alliance, u32 *last_word);
SpawnAttackResult_battleObject_spawnAttackAtPanel_80C5F2C spawn_type3_object_9(u32 panelX, u32 panelY, u32 element,
                                                                               u32 spawnArg3, u32 spawnArg4,
                                                                               BattleObject *parent, u32 damage);

enum {
    COLUMN_LIST_MAX_PANELS = 16,
    COLUMN_LIST_COLUMN_MASK = 7, /* an entry: the column, and the row from bit 4 on */
    COLUMN_LIST_ROW_SHIFT = 4,
    COLUMN_RANDOM_MASK = 7, /* two of these eight values take a random panel near by instead */
    COLUMN_RANDOM_FIRST = 1,
    COLUMN_RANDOM_SECOND = 5,
    COLUMN_RANDOM_OFFSETS = 0xA, /* the list of offsets for it */
    COLUMN_ATTACK_PARAMS = 0x20600,
    COLUMN_OF_LAST_PANEL = 6,
};

/* What a random panel must have and must not have, for either side (0x080D37E4) */
static const u32 random_panel_filters[] = {0x00010020, 0, 0x00010000, 0x20};

/* Spawns an attack on the next panel of the front column, sometimes on a random one near by. If there is no such
 * panel it goes to the last column of the other side, in the row of the object. */
void spawn_object_from_panel_list(BattleObject *object) {
    u8 panels[COLUMN_LIST_MAX_PANELS];
    u32 column = object->Alliance != 0 ? 1 : COLUMN_OF_LAST_PANEL;
    u32 row = object->PanelY;
    s32 count = count_front_column_panels(object, panels);

    if (count != 0) {
        s32 index = object->ExtraWord68;
        if (index >= count) {
            index = 0;
        }
        object->ExtraWord68 = index + 1;
        column = panels[index] & COLUMN_LIST_COLUMN_MASK;
        row = panels[index] >> COLUMN_LIST_ROW_SHIFT;

        u32 roll = step_positive_rng().value & COLUMN_RANDOM_MASK;
        if (roll == COLUMN_RANDOM_FIRST || roll == COLUMN_RANDOM_SECOND) {
            PanelParamPair filter = get_alliance_dependent_panel_param_args(random_panel_filters, object);
            u32 left_word; /* not used */
            RelativePanelResult picked = pick_random_relative_panel(column, row, filter.param, filter.args,
                                                                    PanelOffsetListsPointerTable[COLUMN_RANDOM_OFFSETS],
                                                                    object->Alliance, &left_word);
            column = picked.panel_x;
            row = picked.panel_y;
        }
    }
    spawn_type3_object_9(column, row, 0, 0, COLUMN_ATTACK_PARAMS, object,
                         object->DamageAndStaminaDamageCounterDisabler);
}

/* battle_spawnObjectFromPanelList(r5 = battle object) */
Next battle_spawnObjectFromPanelList(void) {
    spawn_object_from_panel_list(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_countFrontColumnPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_countFrontColumnPanels(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_battle_countFrontColumnPanels;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_countFrontColumnPanels
call_GetAllianceDependentPanelParamArgs_battle_countFrontColumnPanels(u32 *table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(table, object);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_countFrontColumnPanels){result.param, result.args};
}

PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 param2, u32 param3);
/* generated wrapper: object_getPanelsInColumnFiltered calls its typed function scan_panel_column directly (C values, no guest registers) */
static inline u32 call_object_getPanelsInColumnFiltered_battle_countFrontColumnPanels(u32 object, u32 param2,
                                                                                      u32 param3, u8 *panel_id_list) {
    return scan_panel_column(object, panel_id_list, param2, param3).count;
}

#define LAST_PANEL_COLUMN 6

/* Count the panels matching the alliance-dependent filter in every column ahead of
 * the object, from the one right in front of it to the edge of the field.
 * Each column's matches are appended to panelList. */
u32 count_front_column_panels(BattleObject *object, u8 *panelList) {
    u32 direction = call_object_getFrontDirection_battle_countFrontColumnPanels(object); /* column step: +1 or -1 */
    u32 column = direction + object->PanelX;
    u32 total = 0;

    if (column == 0) {
        return total;
    }

    do {
        /* filter arguments for this object's side */
        call_GetAllianceDependentPanelParamArgs_result_battle_countFrontColumnPanels filter =
            call_GetAllianceDependentPanelParamArgs_battle_countFrontColumnPanels(off_80D3834, object);
        u32 found = call_object_getPanelsInColumnFiltered_battle_countFrontColumnPanels(column, filter.param,
                                                                                        filter.args, panelList);
        total += found;
        panelList = panelList + found;
        column += direction;
    } while (column != 0 && (s32)column <= LAST_PANEL_COLUMN);

    return total;
}

/* battle_countFrontColumnPanels(r5 = battle object, r7 = panel list) -> r0 = panel count */
Next battle_countFrontColumnPanels(void) {
    u8 *panelList = G(u8, R7);
    R0 = count_front_column_panels(G(BattleObject, R5), panelList);
    R7 = (u32)(uintptr_t)panelList; /* the caller keeps its list start; the column calls moved r7 */
    RETURN_TO_CALLER();
}

/* ── t3_0x76_80D385C ── */
void init_spawn_on_current_panel(BattleObject *obj, u32 r8);
void update_battle_tick(u32 r4, BattleObject *object, u32 r7, u32 r8);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Per-frame update of this battle object: run the handler for its current state
 * (initialize on the current panel, update, or destroy). The inherited values
 * come from the caller and are passed through to the handlers that use them.
 * Returns object_address, except after destruction, where it returns what the
 * destructor gives back. */
static u32 update_object_by_state_t3_0x76_80D385C(BattleObject *object, u32 object_address, u32 behavior_value,
                                                  u32 behavior_context, u32 collision_data) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_spawn_on_current_panel(object, collision_data);
        break;
    case CUR_STATE_UPDATE:
        update_battle_tick(behavior_value, object, behavior_context, collision_data);
        break;
    case CUR_STATE_DESTROY:
        return release_battle_object_object_genericDestroy(object);
    default:
        break; /* no handler past the end of the table */
    }
    return object_address;
}

/* t3_0x76_80D385C(r5 = battle object) -> r5 */
Next t3_0x76_80D385C(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = update_object_by_state_t3_0x76_80D385C(G(BattleObject, R5), R5, R4, R7, R8);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_initSpawnOnCurrentPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline u32 call_object_isCurrentPanelValid_object_initSpawnOnCurrentPanel(BattleObject *battleObject) {
    return check_current_panel(battleObject).resultX;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_object_initSpawnOnCurrentPanel(u32 flags2, u32 category, u32 index,
                                                                            ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_initSpawnOnCurrentPanel(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initSpawnOnCurrentPanel(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_object_initSpawnOnCurrentPanel(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_initSpawnOnCurrentPanel(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_initSpawnOnCurrentPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_object_initSpawnOnCurrentPanel(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_object_initSpawnOnCurrentPanel(BattleObject *object) {
    return create_collision_data(object).data;
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline void call_object_setupCollisionData_object_initSpawnOnCurrentPanel(CollisionData *r0, u32 table_self,
                                                                                 u32 table_target, u32 hit_modifier,
                                                                                 BattleObject *r5) {
    setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier);
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_object_initSpawnOnCurrentPanel(u32 hit_effect,
                                                                                    BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_object_initSpawnOnCurrentPanel(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

u32 present_collision_data(BattleObject *battle_object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

void update_battle_tick(u32 behavior_value, BattleObject *object, u32 behavior_context, u32 collision_data);

UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    SPAWN_SPRITE_LOAD_FLAGS_object_initSpawnOnCurrentPanel = 0x80,
    SPAWN_SPRITE_CATEGORY_object_initSpawnOnCurrentPanel = 0x10,
    SPAWN_SPRITE_INDEX_object_initSpawnOnCurrentPanel = 0x2E,
    SPAWN_X_OFFSET = 0x140000,  /* shift along the facing direction, 16.16 fixed point */
    SPAWN_COLLISION_SELF = 4,   /* collision type table entry for the object itself */
    SPAWN_COLLISION_TARGET = 5, /* collision type table entry for its targets */
    SPAWN_COLLISION_REGION_object_initSpawnOnCurrentPanel = 2,
    SPAWN_HIT_EFFECT = 0xFF,
    SPAWN_SOUND = 0xB8
};

/* First update of an object spawned on its current panel: load and place its sprite,
 * set up its collision, play the spawn sound and run its first battle tick.
 * The object is freed if the panel is invalid or no collision data can be created. */
static void spawn_on_current_panel(BattleObject *obj, u32 behavior_value, u32 behavior_context,
                                   u32 live_collision_data) {
    if (call_object_isCurrentPanelValid_object_initSpawnOnCurrentPanel(obj) == 0) {
        release_battle_object_memory(obj);
        return;
    }

    obj->Flags |= OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    /* sprite and starting animation */
    obj = call_sprite_load_object_initSpawnOnCurrentPanel(
        SPAWN_SPRITE_LOAD_FLAGS_object_initSpawnOnCurrentPanel, SPAWN_SPRITE_CATEGORY_object_initSpawnOnCurrentPanel,
        SPAWN_SPRITE_INDEX_object_initSpawnOnCurrentPanel, (ObjectHeader *)obj);
    call_sprite_noShadow_object_initSpawnOnCurrentPanel((ObjectHeader *)obj);
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_object_initSpawnOnCurrentPanel(0, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(call_object_getFlip_object_initSpawnOnCurrentPanel(obj), (uintptr_t)obj);

    /* position: on the panel, on the ground, shifted toward the front */
    call_object_setCoordinatesFromPanels_object_initSpawnOnCurrentPanel(obj);
    obj->ZCoord = 0;
    u32 front = call_object_getFrontDirection_object_initSpawnOnCurrentPanel(obj);
    obj->XCoord += front * SPAWN_X_OFFSET;
    call_sprite_setPalette_object_initSpawnOnCurrentPanel(0, (ObjectHeader *)obj);

    CollisionData *collision_data = call_object_createCollisionData_object_initSpawnOnCurrentPanel(obj);
    if (collision_data == NULL) {
        release_battle_object_memory(obj);
        return;
    }
    call_object_setupCollisionData_object_initSpawnOnCurrentPanel(collision_data, SPAWN_COLLISION_SELF,
                                                                  SPAWN_COLLISION_TARGET, 1, obj);
    call_object_setCollisionHitEffect_object_initSpawnOnCurrentPanel(SPAWN_HIT_EFFECT, obj);
    obj->Timer2 = obj->Param2;
    call_object_setCollisionRegion_object_initSpawnOnCurrentPanel(SPAWN_COLLISION_REGION_object_initSpawnOnCurrentPanel,
                                                                  obj);
    present_collision_data(obj);

    /* only the sound id is chosen here; no sound parameter is set up */
    play_sound_effect(SPAWN_SOUND, 0);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_battle_tick(behavior_value, obj, behavior_context, live_collision_data);
}

/* Entry for callers that hold only the object and the collision data. They supply no
 * behaviour value or context, so the first tick gets zero for both (assumes the
 * object's behaviour hook does not depend on them). */
void init_spawn_on_current_panel(BattleObject *obj, u32 live_collision_data) {
    spawn_on_current_panel(obj, 0, 0, live_collision_data);
}

/* object_initSpawnOnCurrentPanel(r4, r5 = object, r7, r8) */
Next object_initSpawnOnCurrentPanel(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 saved_r6 = R6;
    spawn_on_current_panel(G(BattleObject, R5), R4, R7, R8);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_updateBattleTick ── */
BattleOverResult check_battle_over(void);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void update_timed_hit_object(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);

struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
/* generated wrapper: object_updateSprite calls its typed function update_object_sprite_object_updateSprite directly (C values, no guest registers) */
static inline u32 call_object_updateSprite_object_updateBattleTick(BattleObject *obj) {
    return update_object_sprite_object_updateSprite(obj).next_collision_accumulator;
}

/* Per-frame battle tick of an object. While the battle is running it processes the object's
 * collision results and refreshes its sprite. Once the battle is over it hides the object,
 * releases its collision region and moves it to the destroy state.
 * The behavior value, behavior context and collision data handed in by callers are not read here. */
void update_battle_tick(u32 behavior_value, BattleObject *object, u32 behavior_context, u32 collision_data) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().lastByte != 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    CollisionData *collision = object->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    update_timed_hit_object(object);
    call_object_updateSprite_object_updateBattleTick(object);
    present_collision_data(object);
}

/* object_updateBattleTick(r5 = battle object) */
Next object_updateBattleTick(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    update_battle_tick(R4, G(BattleObject, R5), R7, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_timedObjectUpdate_80D3946 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_objectSetCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_80D3946(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_80D3946(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

enum { TIMED_HIT_ANIM_DELAY_FRAMES = 6, TIMED_HIT_COLLISION_REGION = 2 };

/* Advance the animation and periodically re-arm the object's collision region. */
void update_timed_hit_object(BattleObject *obj) {
    u32 timer = obj->Timer;

    if (timer == obj->Param1 - TIMED_HIT_ANIM_DELAY_FRAMES) {
        obj->CurAnim = 1;
    }

    if (obj->Timer == BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP) {
        obj->CurAnim = CUR_ANIM_SETTLE;
    }

    if (--obj->Timer == 0) {
        /* Remove the hit region before destroying the object. */
        call_object_clearCollisionRegion_sub_80D3946(obj);
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    s32 cooldown = obj->Timer2 - 1;
    obj->Timer2 = cooldown;

    if (cooldown <= 0) {
        obj->Timer2 = obj->Param2;
        call_object_setCollisionRegion_sub_80D3946(TIMED_HIT_COLLISION_REGION, obj);
    }
}

/* battle_timedObjectUpdate_80D3946(r5 = battle object) */
Next battle_timedObjectUpdate_80D3946(void) {
    update_timed_hit_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType3Object76AtPanel_80D398E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType3 calls its typed function spawn_type3 directly (C values, no guest registers) */
static inline BattleObject *call_object_spawnType3_sub_80D398E(u32 index, u32 x, u32 y, u32 z, u32 params) {
    return G(BattleObject, spawn_type3(index, x, y, z, params).object);
}

#define TYPE3_OBJECT_76 0x76

/* Spawn type-3 object 0x76 at a panel, with the given element and damage word,
 * on the same side as the parent object. Does nothing more if no slot is free.
 * spawnParam4 is passed through to the spawner. */
Spawn76Result spawn_object_76(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnParam4, BattleObject *parent,
                              u32 damage) {
    Spawn76Result result = {panelX, panelY, element};
    BattleObject *object = call_object_spawnType3_sub_80D398E(TYPE3_OBJECT_76, panelY, element, spawnArg3, spawnParam4);

    if (object != NULL) {
        object->Element = element;
        object->PanelX = panelX;
        object->PanelY = panelY;
        /* the timer starts at the value of the first spawn parameter */
        object->Timer = object->Param1;
        object->DamageAndStaminaDamageCounterDisabler = damage;

        u32 alliance = parent->Alliance;
        object->Alliance = alliance;
        result.owner_alliance = alliance;
    }
    return result;
}

/* battle_spawnType3Object76AtPanel_80D398E(r0 = panelX, r1 = panelY, r2 = element, r3, r4 = spawn params,
 *             r5 = parent object, r6 = damage) -> r1, r2, r3; r5 kept, r7 from the spawner */
Next battle_spawnType3Object76AtPanel_80D398E(void) {
    u32 parentAddr = R5;
    Spawn76Result result = spawn_object_76(R0, R1, R2, R3, R4, G(BattleObject, parentAddr), R6);
    R1 = result.owner_alliance;
    R2 = result.panelY;
    R3 = result.element;
    R5 = parentAddr; /* the spawner's return value is not kept in this register */
    RETURN_TO_CALLER();
}
