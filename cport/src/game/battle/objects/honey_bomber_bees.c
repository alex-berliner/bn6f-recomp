/*
 * battle/objects/honey_bomber_bees.c
 * The attack object of the enemy HonyBmbr, with 50 HP.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x6c_80D1C20 ── */
void init_hp50_enemy(BattleObject *obj);
void collision_state_logic(BattleObject *object);
void release_object_and_related(BattleObject *self);
void step_paused_sprite(BattleObject *obj);

/* State tick for a battle object: run the handler for the object's current
 * state, then step its sprite for the case where its logic is paused.
 * The three extra values are only passed on to the init handler. */
static void state_tick(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_hp50_enemy(object);
        break;
    case CUR_STATE_UPDATE:
        collision_state_logic(object);
        break;
    case CUR_STATE_DESTROY:
        release_object_and_related(object);
        break;
    default:
        /* not a state of this object: past the end of the handler table */
        break;
    }

    /* the leftover inputs only feed results that this tick's callers do not use */
    step_paused_sprite(object);
}

Next t3_0x6c_80D1C20(void) {
    u32 object = R5, saved_r4 = R4;
    state_tick(G(BattleObject, object));
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_releaseRelatedAndDestroy_80D1C44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void destroy_battle_object_object_genericDestroy(BattleObject *battleObject);
/* generated wrapper: object_genericDestroy calls its typed function destroy_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_sub_80D1C44(BattleObject *battleObject) {
    destroy_battle_object_object_genericDestroy(battleObject);
}

/* Release this object's related object (drop its refcount), clear the word
 * that the extra variable slot points to, and run the generic object
 * destructor on this object. */
void release_object_and_related(BattleObject *self) {
    /* Drop one reference on the related object: the whole header word is decremented */
    u32 *related_header = (u32 *)self->RelatedObject1Ptr;
    --*related_header;

    /* Clear the word referenced by the extra variable slot */
    *(u32 *)self->ExtraBytes68 = 0;

    call_object_genericDestroy_sub_80D1C44(self);
}

/* object_releaseRelatedAndDestroy_80D1C44(r5 = object) -> r5 (unchanged) */
Next object_releaseRelatedAndDestroy_80D1C44(void) {
    release_object_and_related(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_stateInitHp50Enemy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_stateInitHp50Enemy(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 present_collision_data(BattleObject *battle_object);
FrontDirection front_direction_of(BattleObject *obj);

/* Per-variant tables indexed by Param1 (6 entries each, 0x18 bytes apart):
 * horizontal speed, then a second per-variant value kept in ExtraWord64. */
#define HP50_SPEED_TABLE        byte_80D1CE4
#define HP50_SECOND_TABLE_BYTES 0x18

enum {
    HP50_SPRITE_ANIM = 0x1001031,      /* packed sprite/animation argument */
    HP50_SPRITE_COLLISION = 0xC0D0000, /* packed collision argument */
    HP50_HP = 50,
    HP50_TRAVEL_DISTANCE = 0x280000,
    HP50_HIT_EFFECT = 4,
    VANISH_EFFECT_PARAMS_battleObject_stateInitHp50Enemy = 0x14,   /* effect spawned when setup fails */
    VANISH_EFFECT_RAISE_battleObject_stateInitHp50Enemy = 0x100000 /* height of that effect above the object */
};

/* The record in RelatedObject1Ptr, layout as this function uses it: a word counting its objects. */
typedef struct {
    u32 ObjectCount;
} SpawnerRecord;

/* Init state of a 50 HP enemy object: set up sprite/collision, or, if that
 * fails, spawn a vanish effect at its position and free it. */
void init_hp50_enemy(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_battleObject_stateInitHp50Enemy(obj);

    if (battle_object_init_body(HP50_SPRITE_ANIM, HP50_SPRITE_COLLISION, obj) == 0) {
        /* Could not set up: spawn the effect at our position (raised) and free ourselves */
        u32 x = obj->XCoord;
        u32 y = obj->YCoord;
        u32 z = obj->ZCoord;
        spawn_effect_object_0(x, y, z + VANISH_EFFECT_RAISE_battleObject_stateInitHp50Enemy,
                              VANISH_EFFECT_PARAMS_battleObject_stateInitHp50Enemy);
        release_battle_object_memory(obj);
        return;
    }

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    set_collision_hit_effect(obj, HP50_HIT_EFFECT);

    obj->HP = HP50_HP;
    obj->MaxHP = HP50_HP;

    set_sprite_palette(obj->Param1, (ObjectHeader *)obj);

    /* Per-variant parameters */
    u32 index = obj->Param1 << 2;
    obj->ExtraWord60 = HP50_SPEED_TABLE[index / sizeof(*HP50_SPEED_TABLE)];
    index += HP50_SECOND_TABLE_BYTES;
    obj->ExtraWord64 = HP50_SPEED_TABLE[index / sizeof(*HP50_SPEED_TABLE)];

    present_collision_data(obj);

    /* Move forward at the variant's speed */
    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 speed = obj->ExtraWord60;
    obj->XVelocity = direction * speed;

    /* Timer = frames needed to cover the travel distance */
    obj->Timer2 = bios_divide(HP50_TRAVEL_DISTANCE, speed).quotient;

    /* Count ourselves in the related record */
    SpawnerRecord *spawner = (SpawnerRecord *)obj->RelatedObject1Ptr;
    spawner->ObjectCount++;

    /* Register ourselves in the slot pointed to by ExtraWord68 */
    *(BattleObject **)obj->ExtraWords68 = obj; /* pointer field ExtraWord68 is still u32 */

    obj->CurState = CUR_STATE_UPDATE;
}

/* battleObject_stateInitHp50Enemy(r5 = object); r4 is saved/restored as the original's push/pop */
Next battleObject_stateInitHp50Enemy(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    init_hp50_enemy(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_runCollisionState_80D1D14 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
HighlightRegionLeftovers highlight_collision_region(BattleObject *object);
struct move_step_result_object_updateMoveStep update_move_step(BattleObject *obj);
u32 sub_80D1DEE_dispatch(BattleObject *obj);
BlinkOutResult blink_out_update(BattleObject *obj, BattleObject *object_addr);

enum {
    DESTROYING_COLLISION_FLAGS = 0x3800000,
    BODY_HIT_COLLISION_FLAGS = 0xC000000,
    TIME_STOP_BATTLE_FLAG_object_runCollisionState_80D1D14 = 4,
    STEP_MOVE = 0,
    STEP_BLINK_OUT = 8
};

/* Remove the object from its collision region and enter the destroy state. */
static void destroy_object_object_runCollisionState_80D1D14(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Run the current action unless time is stopped.
 * Return the collision flags for this frame's collision refresh. */
static u32 run_collision_action(BattleObject *object) {
    u32 present_flags = 0;

    if (battle_time_stop_flag() != 0) {
        return TIME_STOP_BATTLE_FLAG_object_runCollisionState_80D1D14;
    }

    switch (object->CurAction) {
    case STEP_MOVE: {
        struct move_step_result_object_updateMoveStep step = update_move_step(object);

        /* The first member of the movement result holds the collision flags. */
        present_flags = *(u32 *)&step;
        break;
    }
    case CUR_ACTION_WAIT_ANIM:
        present_flags = sub_80D1DEE_dispatch(object);
        break;
    case STEP_BLINK_OUT:
        present_flags = blink_out_update(object, object).flag_bit;
        break;
    default:
        /* Actions outside the handler table are out of domain. */
        break;
    }

    return present_flags;
}

/* Advance one collision-state tick and refresh the affected panels. */
void collision_state_logic(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        destroy_object_object_runCollisionState_80D1D14(object);
        return;
    }

    if (check_current_panel(object).resultX == 0) {
        destroy_object_object_runCollisionState_80D1D14(object);
        return;
    }

    CollisionData *collision = object->CollisionDataPtr;
    u32 hit_flags = collision->FlagsFromCollision;

    if (hit_flags != 0) {
        if (collision->PanelDamage2 != 0 || (hit_flags & DESTROYING_COLLISION_FLAGS)) {
            destroy_object_object_runCollisionState_80D1D14(object);
            return;
        }

        /* A body hit starts the attack animation unless it is already running. */
        if (hit_flags & BODY_HIT_COLLISION_FLAGS) {
            clear_collision_region_object_clearCollisionRegion(object);

            if (object->CurAction != CUR_ACTION_WAIT_ANIM) {
                object->CurAction = CUR_ACTION_WAIT_ANIM;
                object->CurPhaseAndPhaseInitialized = 0;
            }
        }
    }

    run_collision_action(object);
    present_collision_data(object);
    highlight_collision_region(object);
}

Next object_runCollisionState_80D1D14(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    collision_state_logic(G(BattleObject, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_updateMoveStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline u32 call_object_isCurrentPanelValid_object_updateMoveStep(BattleObject *battleObject) {
    return check_current_panel(battleObject).resultX;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_object_updateMoveStep(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

BattleObject *step_object_by_velocity(BattleObject *object);
/* generated wrapper: object_stepUpdateByVelocity calls its typed function step_object_by_velocity directly (C values, no guest registers) */
static inline BattleObject *call_object_stepUpdateByVelocity(BattleObject *object) {
    BattleObject *result = step_object_by_velocity(object);
    return result;
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_updateMoveStep(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

ObjectPanelUpdate update_object_panels(BattleObject *obj);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Advance one step of a moving object: validate its panel, integrate velocity,
 * recalculate occupied panels and collision.  If the panel check fails the
 * object is destroyed instead. */
struct move_step_result_object_updateMoveStep update_move_step(BattleObject *obj) {
    /* Is the object still on a walkable panel? */
    u32 valid = call_object_isCurrentPanelValid_object_updateMoveStep(obj);
    if (valid == 0) {
        /* Invalid: tear down collision and switch to the destroyed state. */
        u32 cleared = call_object_clearCollisionRegion_object_updateMoveStep(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        obj->CurAction = CUR_ACTION_ENTER;
        struct move_step_result_object_updateMoveStep res = {cleared, (uintptr_t)obj};
        return res;
    }

    /* On the first frame of a move, record the starting panel and initialise
     * the velocity step. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        u32 start_panel = obj->PanelX | (obj->PanelY << 4);
        obj->ExtraWord78 = start_panel;
        obj = call_object_stepUpdateByVelocity(obj);
        obj->Timer = obj->Timer2;
        call_object_setCoordinatesFromPanels_object_updateMoveStep(obj);
    }

    /* Integrate velocity into the 16.16 sub-pixel position. */
    obj->XCoord = obj->XCoord + obj->XVelocity;
    obj->YCoord = obj->YCoord + obj->YVelocity;

    /* Re-derive the grid panels from the new coordinates and refresh collision. */
    update_object_panels(obj);
    u32 coll = update_collision_panels_object_updateCollisionPanels(obj).delta_y;

    /* Tick down the move timer; when it expires, reset the phase so the
     * object can begin its next move. */
    s32 timer_after = obj->Timer - 1;
    obj->Timer = timer_after;
    if (timer_after <= 0) {
        obj->CurPhase = 0;
    }

    struct move_step_result_object_updateMoveStep res = {coll, (uintptr_t)obj};
    return res;
}

/* object_updateMoveStep(r5 = object, r10) -> r1, r5 (the object, left as it was) */
Next object_updateMoveStep(void) {
    struct move_step_result_object_updateMoveStep res = update_move_step(G(BattleObject, R5));
    R1 = res.collision_flags;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectPhaseHandler_80D1DEE ── */
u32 dragged_object_check_target_panel(BattleObject *obj);
u32 battle_objectDraggedPhaseHandler_impl(BattleObject *obj);

/* CurPhase values: byte offsets into the original two-entry handler table */
enum { PHASE_CHECK_TARGET_PANEL = 0, PHASE_DRAGGED = 4 };

/* Battle object phase dispatcher: runs the handler for the object's CurPhase
 * and returns that handler's result. */
u32 sub_80D1DEE_dispatch(BattleObject *obj) {
    u32 result = 0;

    switch (obj->CurPhase) {
    case PHASE_CHECK_TARGET_PANEL:
        result = dragged_object_check_target_panel(obj);
        break;
    case PHASE_DRAGGED:
        result = battle_objectDraggedPhaseHandler_impl(obj);
        break;
    default: /* past the handler table: does not occur */
        break;
    }
    return result;
}

/* battle_dispatchObjectPhaseHandler_80D1DEE(r5 = battle object) -> r1 */
Next battle_dispatchObjectPhaseHandler_80D1DEE(void) {
    R1 = sub_80D1DEE_dispatch(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_draggedObjectCheckTargetPanel ── */
PanelActorSearch find_actor_with_collision_on_panel(u32 panel_x, u32 panel_y, u32 alliance);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_objectDraggedPhaseHandler_impl(BattleObject *obj);

/* battle_draggedObjectCheckTargetPanel (080D1E08): look up the actor on the dragged
 * object's target panel. If one is found, start the dragged phase handler; otherwise
 * clear the object's collision region and mark it for destruction.
 * Returns the phase handler's result, or 0 when the object is destroyed. */
u32 dragged_object_check_target_panel(BattleObject *obj) {
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 alliance = obj->Alliance;

    PanelActorSearch search = find_actor_with_collision_on_panel(panel_x, panel_y, alliance);
    u32 found_actor = (uintptr_t)search.actor;
    obj->ExtraWord74 = found_actor;

    if (found_actor != 0) {
        /* Target panel is occupied: continue into the dragged phase. */
        obj->Timer2 = BATTLE_OBJ_TIMER2_CHECK_STEP;
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
        return battle_objectDraggedPhaseHandler_impl(obj);
    }

    /* Nothing on the panel: drop the collision region and destroy the object. */
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

Next battle_draggedObjectCheckTargetPanel(void) {
    u32 object = R5;
    R1 = dragged_object_check_target_panel(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objectDraggedPhaseHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_objectDraggedPhaseHandler(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battle_objectDraggedPhaseHandler(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_battle_objectDraggedPhaseHandler(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* Handle one phase tick of a dragged battle object:
 * - Initialize phase state on first tick (5-frame countdown).
 * - If a drag target is attached, copy its panel coords and refresh
 *   collision panels.
 * - Run two nested countdown timers: main (Timer) and secondary (Timer2).
 * - On timer expiry either re-arm the collision region or destroy the object.
 * Returns the result of the last collision call, or 0 if none was made. */
u32 battle_objectDraggedPhaseHandler_impl(BattleObject *obj) {
    /* First tick: mark initialized, load 5-frame primary timer. */
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = 1;
        obj->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
    }

    u32 collisionResult = 0;
    BattleObject *dragTargetAddr = obj->ExtraObject74;

    if (dragTargetAddr != 0) {
        BattleObject *dragTarget = dragTargetAddr;
        u8 panelX = dragTarget->PanelX;
        u8 panelY = dragTarget->PanelY;
        obj->PanelX = panelX;
        obj->PanelY = panelY;
        call_object_setCoordinatesFromPanels_battle_objectDraggedPhaseHandler(obj);
        collisionResult = update_collision_panels_object_updateCollisionPanels(obj).delta_y;
    }

    /* Count down the primary 16-bit timer; the signed result decides expiry. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return collisionResult;
    }

    /* Primary expired: count down the secondary timer. */
    s32 timer2 = obj->Timer2 - 1;
    obj->Timer2 = timer2;

    if (timer2 > 0) {
        /* Re-enable collision region and reset phase for next cycle. */
        collisionResult = call_object_setCollisionRegion_battle_objectDraggedPhaseHandler(1, obj);
        obj->PhaseInitialized = 0;
    } else {
        /* Both timers expired: tear down collision, mark destroyed. */
        collisionResult = call_object_clearCollisionRegion_battle_objectDraggedPhaseHandler(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return collisionResult;
}

/* battle_objectDraggedPhaseHandler(r5 = battle object ptr) -> r1 */
Next battle_objectDraggedPhaseHandler(void) {
    R1 = battle_objectDraggedPhaseHandler_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_blinkOutUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_blinkOutUpdate(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Object flag bit that marks the object as blinking out. */
static const u32 OBJECT_FLAG_BLINKING = 2u;

/* Blink-out update for a battle object (runs while the object is disappearing).
 *
 * Entry state: obj->CurPhase == 0 means this is the first tick, so the object
 * stops colliding and gets a 10-frame blink timer.  Every tick it keeps the
 * object visible on the object layer, clears the blinking flag on frames where
 * the timer's brief-wait bit is clear (the visible frames of the blink), counts
 * the timer down, and switches the object to the destroy state once it reaches
 * zero.
 *
 * The result carries the blink flag bit, and the old timer value from which the
 * adapter sets the condition flags (old_timer - 1 compared with zero). */

BlinkOutResult blink_out_update(BattleObject *obj, BattleObject *object_addr) {
    BlinkOutResult out;

    /* First tick: start the blink, drop the collision region, arm the timer. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        call_object_clearCollisionRegion_object_blinkOutUpdate(object_addr);
        obj->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;
    }

    /* Keep the object flagged visible for the object layer while it blinks. */
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Hide the sprite only on frames where timer bit 1 is set:
     * on the visible frames clear the blinking flag again. */
    if ((obj->Timer & BATTLE_OBJECT_TIMER_BRIEF_WAIT) == 0) {
        obj->Flags &= ~OBJECT_FLAG_BLINKING;
    }

    /* Count the blink timer down; at zero the object destroys itself. */
    out.old_timer = obj->Timer;
    u32 timer = out.old_timer - 1;
    obj->Timer = timer;
    if (timer == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    out.flag_bit = OBJECT_FLAG_BLINKING;
    return out;
}

/* object_blinkOutUpdate(r5 = object) -> r1 */
Next object_blinkOutUpdate(void) {
    BlinkOutResult res = blink_out_update(G(BattleObject, R5), G(BattleObject, R5));
    R1 = res.flag_bit;
    RETURN_TO_CALLER();
}

/* ── battle_spawnInitializedObject6c_80D1EB8 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    OBJECT6C_SPAWN_INDEX = 0x6C, /* which type-3 battle object to spawn */
    ATTACK_OBJECT_ELEMENT = 4    /* element given to the spawned object */
};

/* Spawn a type-3 battle object and initialize it from the caller's values and
 * the source object, whose alliance and facing it inherits.
 *
 * The three values handed back besides the source object depend on the path:
 *   - spawn failed:    panel X, panel Y and the first extra word, as passed in
 *   - spawn succeeded: the new header flags, the flag bit that was set and the
 *                      element that was stored */
SpawnBattleObjectResult spawn_battle_object_battle_spawnInitializedObject6c_80D1EB8(u32 panelX, u32 panelY,
                                                                                    u32 extraWord68, u32 extraWord6c,
                                                                                    u32 spawnParams,
                                                                                    BattleObject *sourceObj, u32 damage,
                                                                                    BattleObject *relatedObj) {
    SpawnBattleObjectResult out = {panelX, panelY, extraWord68, (uintptr_t)sourceObj};

    SpawnedBattleObject spawn = spawn_type3(OBJECT6C_SPAWN_INDEX, panelY, extraWord68, 0, spawnParams);
    if (spawn.object == NULL) {
        return out; /* no free slot: nothing to initialize */
    }

    BattleObject *obj = spawn.object;
    obj->PanelX = panelX;
    obj->PanelY = panelY;
    obj->ExtraWord68 = extraWord68;
    obj->ExtraWord6c = extraWord6c;
    obj->DamageAndStaminaDamageCounterDisabler = damage;
    obj->Element = ATTACK_OBJECT_ELEMENT;
    obj->AllianceAndDirectionFlip = sourceObj->AllianceAndDirectionFlip;
    obj->RelatedObject1Ptr = relatedObj;

    /* Keep the new object updating during time stop. */
    ObjectHeader *header = (ObjectHeader *)obj;
    u32 flags = header->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    header->Flags = flags;

    out.out_r1 = flags;
    out.out_r2 = OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    out.out_r3 = ATTACK_OBJECT_ELEMENT;
    return out;
}

/* battle_spawnInitializedObject6c_80D1EB8: spawn an initialized battle object. inputs r0-r7. */
Next battle_spawnInitializedObject6c_80D1EB8(void) {
    SpawnBattleObjectResult out = spawn_battle_object_battle_spawnInitializedObject6c_80D1EB8(
        R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(BattleObject, R7));
    R1 = out.out_r1;
    R2 = out.out_r2;
    R5 = out.out_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_setAction8AndResetPhase_80D1EE8 ── */
/* Enter the delay-wait action and reset its phase and initialization flag. */
void reset_hp_gauge_state(BattleObject *obj) {
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next battleObject_setAction8AndResetPhase_80D1EE8(void) {
    reset_hp_gauge_state(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── object_stepUpdateByVelocity ── */
struct EnemyInfo get_enemy_info(BattleObject *battle_obj);
void bounce_at_target_row(BattleObject *object, u32 targetPanelY, s32 targetColumn);
void step_redirect_toward_target_panel(u32 step, u32 callerY, BattleObject *obj);
void update_direction_flip(BattleObject *object);

/* Advance one battle object by its velocity.
 *
 * The enemy-target list is advanced first and gives the target's grid column
 * and row. A battle object with no X velocity bounces at its target column;
 * otherwise it steers toward the target panel. The direction-flip update then
 * finishes the step. */
BattleObject *step_object_by_velocity(BattleObject *object) {
    struct EnemyInfo target = get_enemy_info(object);

    if (object->XVelocity == 0) {
        bounce_at_target_row(object, target.target_row, target.target_column);
    } else {
        step_redirect_toward_target_panel(target.target_column, target.target_row, object);
    }

    update_direction_flip(object);
    return object;
}

Next object_stepUpdateByVelocity(void) {
    R5 = (u32)(uintptr_t)step_object_by_velocity(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceEnemyTargetList_80D1F0E ── */
/* battleObject_advanceEnemyTargetList_80D1F0E: take the current target from a battle object's preset enemy
 * list (moving on one entry when allowed), or find the closest enemy when the list is unused or exhausted.
 * Returns the target's panel coordinates, or the two parts of its packed coordinate word. */

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);

enum {
    TARGET_LIST_UNUSED = 0,        /* Param2: always search for the closest enemy */
    TARGET_LIST_NO_ADVANCE = 1,    /* Param2: never move past an empty entry */
    TARGET_LIST_PACKED_COORDS = 2, /* Param2: the target's coordinates may come packed */
    PACKED_LOW_PART_MASK = 0x7
};

struct EnemyInfo get_enemy_info(BattleObject *battle_obj) {
    u32 list_mode = battle_obj->Param2;
    BattleObject *target = NULL;

    if (list_mode != TARGET_LIST_UNUSED && battle_obj->ExtraWord6c != 0) {
        BattleObject **list = battle_obj->ExtraObjects6c; /* pointer field ExtraWord6c is still u32 */

        target = *list;
        if (target == NULL) {
            if (list_mode != TARGET_LIST_NO_ADVANCE && battle_obj->ExtraWord70 == 0) {
                /* advance to the next entry in the list */
                list++;
                battle_obj->ExtraWord6c = (uintptr_t)list;
                target = *list;
                if (target != NULL) {
                    battle_obj->ExtraWord70 = 1;
                }
            }
            if (target == NULL) {
                battle_obj->ExtraWord6c = 0;
            }
        }
    }

    if (target == NULL) {
        /* no list entry: search the opposing side */
        target = find_closest_enemy(battle_obj->Alliance ^ 1, battle_obj).object;
        list_mode = TARGET_LIST_UNUSED;
    }

    if (list_mode == TARGET_LIST_PACKED_COORDS && battle_obj->ExtraWord70 == 0) {
        u32 packed = target->ExtraWord78;
        return (struct EnemyInfo){packed & PACKED_LOW_PART_MASK, packed >> 4};
    }

    return (struct EnemyInfo){target->PanelX, target->PanelY};
}

/* battleObject_advanceEnemyTargetList_80D1F0E(r5 = battle object) -> r0, r1 (r5 preserved) */
Next battleObject_advanceEnemyTargetList_80D1F0E(void) {
    struct EnemyInfo info = get_enemy_info(G(BattleObject, R5));
    R0 = info.target_column;
    R1 = info.target_row;
    RETURN_TO_CALLER();
}

/* ── object_bounceAtTargetColumn ── */
u32 advance_param3_counter(BattleObject *obj);

enum {
    MAX_BOUNCES = 2 /* no more bounces once the Param3 counter has reached this */
};

/* When the object has reached panel row `targetPanelY` (moving in its Y direction) and still has a
 * bounce left, bounce it: either turn sideways toward column `targetColumn`, or reverse vertically
 * if the object is already in that column. */
void bounce_at_target_row(BattleObject *object, u32 targetPanelY, s32 targetColumn) {
    u32 target = targetPanelY;
    u32 current = object->PanelY;

    /* Mirror both rows when moving up, so one comparison covers both directions. */
    if ((s32)object->YVelocity < 0) {
        target = 0 - target;
        current = 0 - current;
    }
    if ((s32)target > (s32)current) {
        return; /* not there yet */
    }

    u32 previousBounces = advance_param3_counter(object);
    if ((s32)previousBounces >= MAX_BOUNCES) {
        return;
    }

    s32 panelX = object->PanelX;

    if (targetColumn == panelX) {
        /* Same column: reverse the vertical movement. */
        object->YVelocity = 0 - object->YVelocity;
    } else {
        /* Head sideways toward that column; the speed is kept in ExtraVars. */
        u32 direction = targetColumn > panelX ? 1 : -1;
        object->XVelocity = object->ExtraWord60 * direction;
        object->YVelocity = 0;
    }
}

/* object_bounceAtTargetColumn(r0 = target column, r1 = target panel row, r5 = battle object) */
Next object_bounceAtTargetColumn(void) {
    bounce_at_target_row(G(BattleObject, R5), R1, R0);
    RETURN_TO_CALLER();
}

/* ── object_stepRedirectTowardTargetPanel ── */
u32 advance_param3_counter(BattleObject *obj);

enum {
    REDIRECT_LIMIT = 2, /* no further redirect once the Param3 counter has reached this */
};

/* Redirect an object's step toward the panel it is heading for.
 *
 * step         movement the object still has to make this frame
 * targetRow    row of the panel being aimed at
 * obj          battle object whose velocity fields are updated
 *
 * Behaviour:
 *  - While the object moves left (XVelocity < 0) both the step and the
 *    panel X are mirrored so the distance check works either way.
 *  - If the step still reaches past the target column, keep walking
 *    unchanged.
 *  - Otherwise count this redirect attempt; if the count had already
 *    reached the limit, stop here.
 *  - Already on the target row: simply reverse the X velocity.
 *  - Otherwise: throw the movement into Y toward the target row (sign
 *    from the row comparison, magnitude from ExtraWord64) and halt the
 *    X movement.
 */
void step_redirect_toward_target_panel(u32 step, u32 targetRow, BattleObject *obj) {
    s32 panel_x = obj->PanelX;
    s32 x_velocity = obj->XVelocity;

    if (x_velocity < 0) {
        step = 0u - step;
        panel_x = -panel_x;
    }

    /* Still short of the target column: keep the current velocity. */
    if ((s32)step > panel_x) {
        return;
    }

    if ((s32)advance_param3_counter(obj) >= REDIRECT_LIMIT) {
        return;
    }

    s32 target_row = targetRow;
    s32 panel_row = obj->PanelY;

    if (target_row == panel_row) {
        /* Already on the target row: turn around in place. */
        obj->XVelocity = 0u - obj->XVelocity;
        return;
    }

    s32 y_dir;
    if (target_row > panel_row) {
        y_dir = 1;
    } else {
        y_dir = -1;
    }

    obj->YVelocity = obj->ExtraWord64 * y_dir;
    obj->XVelocity = 0;
}

/* inputs: r0 r1 r5 lr; outputs: none; r1 preserved (never written here) */
Next object_stepRedirectTowardTargetPanel(void) {
    step_redirect_toward_target_panel(R0, R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateDirectionFlip ── */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
void refresh_sprite_and_arm(BattleObject *object);

/* battleObject_updateDirectionFlip (0x080D1FD8)
 * Sets DirectionFlip from the side the object is facing: while it moves, from the
 * enemy direction versus its X velocity; while it stands still, toward the closest
 * enemy's panel column (no change if both share a column). Then refreshes the sprite and arm. */
void update_direction_flip(BattleObject *object) {
    u32 enemy_direction = get_alliance_direction_object_getEnemyDirection(object).direction;
    u32 x_velocity = object->XVelocity;
    u32 flip;

    if (x_velocity != 0) {
        /* Moving: flip when the enemy direction and the velocity point opposite ways. */
        flip = (enemy_direction >> 31) != (x_velocity >> 31);
    } else {
        /* Standing still: face the closest enemy in the other alliance. */
        u32 alliance = object->Alliance;
        BattleObject *enemy = find_closest_enemy(alliance ^ 1, object).object;
        u32 enemy_panel_x = enemy->PanelX;
        u32 panel_x = object->PanelX;

        if (panel_x == enemy_panel_x) {
            return; /* Same column: leave the flip state and sprite alone. */
        }
        flip = panel_x < enemy_panel_x;
    }

    object->DirectionFlip = flip;
    refresh_sprite_and_arm(object);
}

Next battleObject_updateDirectionFlip(void) {
    update_direction_flip(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickParam3Counter_80D200C ── */
/* Advance the battle object's Param3 step counter by one and return the value it had before. */
u32 advance_param3_counter(BattleObject *obj) {
    u32 previous = obj->Param3;

    obj->Param3 = previous + 1;
    return previous;
}

/* battleObject_tickParam3Counter_80D200C(battle object) -> flags of (old Param3 - 2); the other registers are left unchanged */
Next battleObject_tickParam3Counter_80D200C(void) {
    u32 previous = advance_param3_counter(G(BattleObject, R5));
    SET_FLAGS_CMP(previous, 2);
    RETURN_TO_CALLER();
}
