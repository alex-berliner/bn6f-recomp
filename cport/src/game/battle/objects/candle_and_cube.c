/*
 * battle/objects/candle_and_cube.c
 * The HntdCndl flame and a metal cube.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x97_80D825C ── */
/* the handlers of off_80D8274 (typed functions, called directly) */
void init_panel_object_sub_80D8280(BattleObject *obj);
void handle_hit_state(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x97_80D825C(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of attack object type 0x97: run the handler for its current state
 * (battle_initType3Object97_80D8280, hit-state handling or generic destroy), then update its sprite
 * with the pause-aware routine. Returns the object address the sprite update leaves behind. */
static u32 update_attack_object_0x97(BattleObject *object, BattleObject *object_addr) {
    /* CurState is used directly as a byte offset into the handler table. */
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_panel_object_sub_80D8280(object);
        break;
    case CUR_STATE_UPDATE:
        handle_hit_state(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ca8b500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x97_80D825C(
        object_addr); /* the state handlers keep the object in place */
}

/* t3_0x97_80D825C(r5 = object) -> r5 */
Next t3_0x97_80D825C(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = update_attack_object_0x97(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_initType3Object97_80D8280 ── */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
UnscalableResult release_battle_object_memory(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);

#define PANEL_FLAG_SOLID_BIT 0x10 /* panel parameter bit that lets the object exist here */

enum {
    PANEL_OBJECT_SPRITE_LOAD_FLAGS_battle_initType3Object97_80D8280 = 0x80,
    PANEL_OBJECT_SPRITE_CATEGORY_battle_initType3Object97_80D8280 = 0x10,
    PANEL_OBJECT_SPRITE_INDEX_battle_initType3Object97_80D8280 = 2,
    PANEL_OBJECT_COLLISION_SELF_TYPE_battle_initType3Object97_80D8280 = 0xA,
    PANEL_OBJECT_COLLISION_TARGET_TYPE_battle_initType3Object97_80D8280 = 5,
    PANEL_OBJECT_COLLISION_HIT_MODIFIER_battle_initType3Object97_80D8280 = 3
};

/* Zero the object's extra-vars link (and the word it points to), then free the object. */
static void release_object_sub_80D8280(BattleObject *obj) {
    u32 *extraVars = obj->ExtraWords60;

    if (extraVars != 0) {
        *extraVars = 0;
        obj->ExtraWord60 = 0;
    }
    release_battle_object_memory(obj);
}

/* Initialize state of a panel-bound battle object: load its sprite and set up its collision.
 * The object is freed if its panel lacks bit 0x10 or no collision data can be allocated. */
void init_panel_object_sub_80D8280(BattleObject *obj) {
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;

    if (!(find_panel_parameters(panelX, panelY).flags & PANEL_FLAG_SOLID_BIT)) {
        release_object_sub_80D8280(obj);
        return;
    }

    set_coordinates_from_panels(obj);
    obj->Z16 = 0;

    load_object_sprite_sprite_load(PANEL_OBJECT_SPRITE_LOAD_FLAGS_battle_initType3Object97_80D8280,
                                   PANEL_OBJECT_SPRITE_CATEGORY_battle_initType3Object97_80D8280,
                                   PANEL_OBJECT_SPRITE_INDEX_battle_initType3Object97_80D8280, (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == 0) {
        release_object_sub_80D8280(obj);
        return;
    }

    setup_collision_data(collision, obj, obj, PANEL_OBJECT_COLLISION_SELF_TYPE_battle_initType3Object97_80D8280,
                         PANEL_OBJECT_COLLISION_TARGET_TYPE_battle_initType3Object97_80D8280,
                         PANEL_OBJECT_COLLISION_HIT_MODIFIER_battle_initType3Object97_80D8280);
    set_collision_hit_effect(obj, 1);
    present_collision_data(obj);

    /* Move on to the update state, resetting action, phase and phase-initialized. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initType3Object97_80D8280(r5 = battle object); r5 and r8 are left as the callees leave them */
Next battle_initType3Object97_80D8280(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_panel_object_sub_80D8280(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_hitStateHandler ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 wait_5_frames_then_action_4(BattleObject *obj, u32 incomingValue);
u32 wait_then_despawn(BattleObject *object, BattleObject *object_addr, u32 carry_value);
u32 despawn_and_destroy(BattleObject *obj, u32 unchanged_value);

/* Byte offsets into the table of hit-state action handlers. */
enum { HIT_ACTION_WAIT_THEN_NEXT = 0, HIT_ACTION_WAIT_THEN_DESPAWN = 4, HIT_ACTION_DESPAWN_AND_DESTROY = 8 };

/* Drop the object's collision region, release its extra vars and send it to the destroy state. */
static void destroy_hit_object_object_hitStateHandler(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);

    u32 *extra_vars = object->ExtraWords60;
    if (extra_vars != NULL) {
        *extra_vars = 0;
        object->ExtraWord60 = 0;
    }
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame handler for a battle object in its hit state. */
void handle_hit_state(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        destroy_hit_object_object_hitStateHandler(object);
        return;
    }

    /* Anything recorded as having collided with the object destroys it. */
    CollisionData *collision = object->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        destroy_hit_object_object_hitStateHandler(object);
        return;
    }

    if (battle_time_stop_flag() != 0) {
        return;
    }

    /* CurAction is a byte offset into the table of action handlers. */
    u32 action = object->CurAction;
    u32 handler_address = off_80D8370[action / sizeof(*off_80D8370)];

    /* Each handler is entered with its own address as the incoming value; what it
     * returns is what the collision presentation receives. */
    switch (action) {
    case HIT_ACTION_WAIT_THEN_NEXT:
        wait_5_frames_then_action_4(object, handler_address);
        break;
    case HIT_ACTION_WAIT_THEN_DESPAWN:
        wait_then_despawn(object, object, handler_address);
        break;
    case HIT_ACTION_DESPAWN_AND_DESTROY:
        despawn_and_destroy(object, handler_address);
        break;
    default:
        break; /* past the table: out of domain */
    }
    present_collision_data(object);
}

Next object_hitStateHandler(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    handle_hit_state(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectWait5FramesThenAction4 ── */
/* Action id returned on the frame the 5-frame wait starts (see the summary: CurAction 4). */
enum { WAIT_SETUP_ACTION_ID = 4 };

/* Hold the object for 5 frames, then switch it to action 4.
 * Returns WAIT_SETUP_ACTION_ID on the frame the wait is set up. Otherwise returns incomingValue
 * unchanged, so the caller's previous result passes through. */
u32 wait_5_frames_then_action_4(BattleObject *obj, u32 incomingValue) {
    if (obj->CurPhase == 0) {
        /* first frame: start the timer (any nonzero phase means "waiting") */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
        return WAIT_SETUP_ACTION_ID;
    }

    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;

    if (timeLeft <= 0) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        /* reset phase and its initialized flag together */
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return incomingValue;
}

/* Adapter: battle object in, result out. */
Next battle_objectWait5FramesThenAction4(void) {
    R1 = wait_5_frames_then_action_4(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitThenDespawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battle_objectWaitThenDespawn(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

/* Object phase while the wait timer runs. */
enum { PHASE_WAITING_battle_objectWaitThenDespawn = 4 };

/* Wait for Param2 frames, then remove the object's collision and move it to action 8.
 * Returns PHASE_WAITING_battle_objectWaitThenDespawn when the wait is set up, the collision clear's result when it
 * expires, and carry_value unchanged while still waiting. */
u32 wait_then_despawn(BattleObject *object, BattleObject *object_addr, u32 carry_value) {
    if (object->CurPhase == 0) {
        /* First frame: start the animation and load the wait timer */
        object->CurPhase = PHASE_WAITING_battle_objectWaitThenDespawn;
        object->CurAnim = 1;
        object->Timer = object->Param2;
        return PHASE_WAITING_battle_objectWaitThenDespawn;
    }

    s32 time_left = object->Timer - 1;
    object->Timer = time_left;
    if (time_left > 0) {
        return carry_value;
    }

    u32 cleared_value = call_object_clearCollisionRegion_battle_objectWaitThenDespawn(object_addr);
    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;
    return cleared_value;
}

/* battle_objectWaitThenDespawn(r5 = battle object) -> r1 */
Next battle_objectWaitThenDespawn(void) {
    R1 = wait_then_despawn(G(BattleObject, R5), G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── object_despawnAndDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_object_despawnAndDestroy(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

/* Despawn an object in two stages, then switch it to the destroy state.
 * First call: change animation, stop colliding and start a short timer.
 * Later calls: count the timer down; when it expires, release the extra vars
 * and enter CUR_STATE_DESTROY.
 * Returns the collision clear's result on the first call, unchanged_value while
 * the timer is still running, and 0 once the object is destroyed. */
u32 despawn_and_destroy(BattleObject *obj, u32 unchanged_value) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_SETTLE;
        u32 clear_result = call_object_clearCollisionRegion_object_despawnAndDestroy(obj);
        obj->Timer = BATTLE_OBJECT_TIMER_BRIEF_WAIT;
        return clear_result;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return unchanged_value;
    }

    /* Clear the first word of the extra vars block and drop the pointer to it */
    u32 *extra_vars = obj->ExtraWords60;
    if (extra_vars != 0) {
        *extra_vars = 0;
        obj->ExtraWord60 = 0;
    }

    /* Writes the state byte and zeroes action, phase and phase-initialized */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

/* object_despawnAndDestroy(r5 = battle object) -> r1 */
Next object_despawnAndDestroy(void) {
    R1 = despawn_and_destroy(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_spawnType3Object97AtPanel_80D8400 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    /* Type-3 object spawned by this function. */
    SPAWNED_OBJECT_INDEX_sub_80D8400 = 0x97,
    /* Object header flag bit set on every newly spawned instance. */
    SPAWNED_OBJECT_FLAG_sub_80D8400 = 0x10
};

/* Spawn type-3 object 0x97 at the given panel, on the parent's side and facing.
 * `slot` is the owner's pointer to the object: it receives the new object, and the object
 * remembers the slot's address so the link can be traced back.
 * Returns the header flag bit if spawned, else panelX unchanged. */
u32 spawn_linked_object_sub_80D8400(u32 panelX, u32 panelY, u32 element, u32 *slot, u32 spawnParam,
                                    BattleObject *parent, u32 damage) {
    /* The spawner is given panel Y, element and the slot address in its three position arguments. */
    BattleObject *object =
        spawn_type3(SPAWNED_OBJECT_INDEX_sub_80D8400, panelY, element, (uintptr_t)slot, spawnParam).object;

    if (object == NULL) {
        return panelX;
    }

    object->ExtraWord60 = (uintptr_t)slot;
    *slot = (uintptr_t)object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    return SPAWNED_OBJECT_FLAG_sub_80D8400;
}

/* battle_spawnType3Object97AtPanel_80D8400(r0 = panel X, r1 = panel Y, r2 = element, r3 = object pointer slot,
 *             r4 = spawn parameter, r5 = parent object, r6 = damage) -> r1; r5 is kept */
Next battle_spawnType3Object97AtPanel_80D8400(void) {
    BattleObject *parent = G(BattleObject, R5);
    R1 = spawn_linked_object_sub_80D8400(R0, R1, R2, G(u32, R3), R4, parent, R6);
    R5 = (u32)(uintptr_t)parent; /* r5 ends as the parent object, as on entry */
    RETURN_TO_CALLER();
}

/* ── ai_freeExtraSlot ── */
/* Battle object fields used here */
#define FREE_SLOT_ACTION 8 /* action that releases the object's extra slot */

/* Switch the object to its "free extra slot" action, starting from the first phase.
 * Does nothing if it is already in that action, so its progress is not restarted.
 * Returns the action the object had on entry. */
u32 start_free_extra_slot(BattleObject *object) {
    u32 previous_action = object->CurAction;

    if (previous_action != FREE_SLOT_ACTION) {
        object->CurAction = FREE_SLOT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return previous_action;
}

/* ai_freeExtraSlot(battle object) */
Next ai_freeExtraSlot(void) {
    u32 previous_action = start_free_extra_slot(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── t3_0x98_80D8444 ── */
void battleObject_initializeInvulnerable(BattleObject *object);
void battleObject_respawn(u32 dispatchArg2, u32 dispatchArg3, u32 hitParam, BattleObject *object, u32 ctx9, u32 ctx11,
                          u32 ctx12);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of an object that cannot be destroyed: run the handler of its current state. */
static void battle_object_state_dispatch(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        battleObject_initializeInvulnerable(object);
        break;
    case CUR_STATE_UPDATE:
        battleObject_respawn(0, 0, 0, object, 0, 0, 0);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* t3_0x98_80D8444(r5 = battle object) */
Next t3_0x98_80D8444(void) {
    battle_object_state_dispatch(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initializeInvulnerable_80D8464 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initializeInvulnerable_80D8464(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_battleObject_initializeInvulnerable_80D8464(u32 flags2, u32 category,
                                                                                         u32 index,
                                                                                         ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initializeInvulnerable_80D8464(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initializeInvulnerable_80D8464(u32 animationIndex,
                                                                                        ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_initializeInvulnerable_80D8464(u32 palette,
                                                                                      ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battleObject_initializeInvulnerable_80D8464(
    BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_battleObject_initializeInvulnerable_80D8464(
    CollisionData *r0, u32 table_self, u32 table_target, u32 hit_modifier, BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 present_collision_data(BattleObject *battle_object);

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

enum {
    INVULNERABLE_SPRITE_LOAD_FLAGS = 0x80,
    INVULNERABLE_SPRITE_CATEGORY = 0x10,
    INVULNERABLE_SPRITE_INDEX = 0,
    INVULNERABLE_SPRITE_PALETTE = 0,
    INVULNERABLE_HP = 1,
    INVULNERABLE_SELF_COLLISION_TYPE = 0xE,
    INVULNERABLE_TARGET_COLLISION_TYPE = 0xF,
    INVULNERABLE_HIT_MODIFIER = 3
};

/* battleObject_initializeInvulnerable (080D8464): set up a battle object as an
 * invulnerable, non-shadowed sprite with its collision data. If collision data
 * can't be created, free the object's memory instead. */
void battleObject_initializeInvulnerable(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    call_object_setCoordinatesFromPanels_battleObject_initializeInvulnerable_80D8464(object);

    /* Clear Z and copy the current panel position to the future position. */
    object->Z16 = 0;
    object->FuturePanelXY = object->PanelXY;

    call_sprite_load_battleObject_initializeInvulnerable_80D8464(
        INVULNERABLE_SPRITE_LOAD_FLAGS, INVULNERABLE_SPRITE_CATEGORY, INVULNERABLE_SPRITE_INDEX, header);
    call_sprite_noShadow_battleObject_initializeInvulnerable_80D8464(header);

    /* Make the sprite visible and start its animation. */
    header->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_INVULNERABLE;
    call_sprite_setAnimation_battleObject_initializeInvulnerable_80D8464(BATTLE_OBJ_ANIM_INVULNERABLE, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    call_sprite_setPalette_battleObject_initializeInvulnerable_80D8464(INVULNERABLE_SPRITE_PALETTE, header);

    /* Lower Z and Y by one pixel, then set name ID and HP. */
    object->Z16--;
    object->Y16--;
    object->NameID = BATTLE_OBJECT_NAME_ID_INVULNERABLE;
    object->HP = INVULNERABLE_HP;
    object->MaxHP = INVULNERABLE_HP;

    CollisionData *collision = call_object_createCollisionData_battleObject_initializeInvulnerable_80D8464(object);
    if (collision == 0) {
        /* No collision data was created: release the object's memory and stop. */
        release_battle_object_memory(object);
        return;
    }

    /* Set up and present the collision data, then mark the object invulnerable. */
    call_object_setupCollisionData_battleObject_initializeInvulnerable_80D8464(
        collision, INVULNERABLE_SELF_COLLISION_TYPE, INVULNERABLE_TARGET_COLLISION_TYPE, INVULNERABLE_HIT_MODIFIER,
        object);
    present_collision_data(object);
    call_object_setFlag1(OBJECT_FLAGS_INVULNERABLE, object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initializeInvulnerable_80D8464: no arguments are returned in registers.
 * The object register is unchanged; the other outputs are as the last callee left them. */
Next battleObject_initializeInvulnerable_80D8464(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    battleObject_initializeInvulnerable(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_respawn_80D84DE ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void object_applyCollisionHit(u32 savedR4, BattleObject *obj);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
u32 present_collision_data(BattleObject *battle_object);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Revive a battle object: set its header flag, clear its final palette, apply the
 * pending collision hit, reset HP to 1, then run its action handler dispatch,
 * collision presentation and timestop sprite update. */
void battleObject_respawn(u32 dispatchArg2, u32 dispatchArg3, u32 hitParam, BattleObject *object, u32 ctx9, u32 ctx11,
                          u32 ctx12) {
    ObjectHeader *header = (ObjectHeader *)object;

    header->Flags |= OBJECT_FLAG_VISIBLE;

    clear_final_palette(header);
    object_applyCollisionHit(hitParam, object);

    /* The object comes back with 1 HP. */
    object->HP = 1;

    /* The per-action handlers for this kind of object. */
    dispatch_battle_action(A_off_80D8508, dispatchArg2, dispatchArg3, hitParam, object, ctx9, ctx11, ctx12);

    present_collision_data(object);
    update_sprite_timestop_object_updateSpriteTimestop(header, header, object);
}

/* battleObject_respawn_80D84DE: thin adapter over the typed function above. */
Next battleObject_respawn_80D84DE(void) {
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    battleObject_respawn(R2, R3, R4, G(BattleObject, R5), R9, R11, R12);
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_80D852C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_sub_80D852C(void) {
    return battle_get_flags();
}

void nullsub_10_body(void);
/* generated wrapper: nullsub_10 calls its typed function nullsub_10_body directly (C values, no guest registers) */
static inline void call_nullsub_10_sub_80D852C(void) {
    nullsub_10_body();
}

/* Results of update_battle_object_action. */
enum {
    ACTIVATE_RESULT_SKIPPED = 1, /* battle flag test failed; object untouched */
    ACTIVATE_RESULT_UPDATED = 2, /* object was switched to acting */
};

/* Activates a battle object placed by a custom "open" effect. When the battle
 * allows objects to act, clears the waiting bit, sets the visible bit, and starts
 * action 8 with phase 0. Otherwise only runs the empty stub.
 * Returns the result code. */
static u32 update_battle_object_action(BattleObject *obj) {
    if ((call_battle_getFlags_sub_80D852C() & 1) == 0) {
        call_nullsub_10_sub_80D852C();
        return ACTIVATE_RESULT_SKIPPED;
    }

    obj->Flags &= ~OBJECT_FLAG_PAUSE_UPDATE;
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
    return ACTIVATE_RESULT_UPDATED;
}

/* sub_80D852C(battle object) -> result */
Next sub_80D852C(void) {
    R1 = update_battle_object_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80D8558 ── */
/* sub_80D8558: 080D8558-080D855C THUMB
 * push {lr} / pop {pc}: a bare return. It saves LR on the stack and pops it straight back
 * into PC, so the routine transfers control to its caller and changes no registers or flags.
 * The return itself is done by RETURN_TO_CALLER() in the adapter. The stack round-trip has
 * no visible effect and is not reproduced. */
static void return_to_caller_unchanged(void) {
    /* Nothing to do: the caller's LR is already the return address. */
}

/* sub_80D8558(lr = return address) -> (none) */
Next sub_80D8558(void) {
    return_to_caller_unchanged();
    RETURN_TO_CALLER();
}

/* ── battleObject_destroyWithEffects_80D855C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
/* generated wrapper: battle_dispatchDestroyEvents_802EF5C calls its typed function dispatch_destroy_events directly (C values, no guest registers) */
static inline void call_battle_dispatchDestroyEvents_802EF5C_sub_80D855C(u32 dispatch_state) {
    dispatch_destroy_events(G(BattleObject, dispatch_state));
}

u32 get_object_flags2(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_sub_80D855C(BattleObject *object) {
    return get_object_flags2(object);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void spawn_with_object_attrs(u32 attrs, BattleObject *object);
BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
u32 spawn_type4_object38(u32 arg1, u32 arg2, u32 arg3, u32 arg4);

enum {
    DESTROY_FLAG_BLINK_OR_SPAWN = 0x8000, /* object flag2: use a special destroy sequence */
    DESTROY_FLAG_SPAWN_ATTRS = 0x300000,  /* ...of the kind that spawns from the object's attributes */
    DESTROY_SPAWN_ATTRS_battleObject_destroyWithEffects_80D855C = 0xB, /* starting attributes of that spawn */
    DEBRIS_SCATTER_MASK = 0xF,                                         /* range of the random jitter of the debris */
    NO_BLINK_EFFECT = 0x14, /* effect shown when the object does not blink out */
    NO_BLINK_EFFECT_HEIGHT = 0xC0000,
    EXPLOSION_EFFECT_battleObject_destroyWithEffects_80D855C = 1,
    EXPLOSION_EFFECT_HEIGHT = 0x100000
};

/* Spawn one type-4 object 0x38 at a randomly jittered spot around the object.
 * Only X and Z are jittered; Y stays the object's own. */
static void spawn_scattered_debris(BattleObject *obj) {
    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord;
    /* Y is only carried through the jitter call */
    VarianceResult pos = add_random_variance_to_two_coords(x, z, DEBRIS_SCATTER_MASK, y, 0, 0, 0);

    spawn_type4_object38(pos.x, pos.kept_a, pos.y, 0);
}

/* Spawn an effect object at the battle object's position, raised by zOffset. */
static void spawn_effect_above_battleObject_destroyWithEffects_80D855C(BattleObject *obj, u32 zOffset, u32 effect) {
    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord;

    spawn_effect_object_0(x, y, z + zOffset, effect);
}

/* Destroy-state update of a battle object: release its collision and panel reservation,
 * play its destruction effect, and once that is done switch it to the destroy state.
 * Returns the blink step's flag mask while the object is still blinking, else 0. */
static u32 update_object_destruction(BattleObject *obj) {
    u32 *extraVars;
    u32 flags;

    call_battle_dispatchDestroyEvents_802EF5C_sub_80D855C((uintptr_t)obj);
    clear_collision_region_object_clearCollisionRegion(obj);
    remove_panel_reserve(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);

    extraVars = obj->ExtraWords60;
    if (extraVars != NULL) {
        *extraVars = 0;
    }

    flags = call_object_getFlag2_sub_80D855C(obj);
    if (flags & DESTROY_FLAG_BLINK_OR_SPAWN) {
        if (flags & DESTROY_FLAG_SPAWN_ATTRS) {
            spawn_with_object_attrs(DESTROY_SPAWN_ATTRS_battleObject_destroyWithEffects_80D855C, obj);
        } else {
            BlinkResult_battle_objectDestroyBlinkStep blink = destroy_blink_step(flags, obj);

            if (blink.state == 0) { /* still blinking */
                return blink.mask;
            }

            if (blink.state != 1) { /* not a finished blink: the object does not blink */
                spawn_effect_above_battleObject_destroyWithEffects_80D855C(obj, NO_BLINK_EFFECT_HEIGHT,
                                                                           NO_BLINK_EFFECT);
            }
        }
    } else {
        /* two pieces of scattered debris, then the main explosion effect */
        spawn_scattered_debris(obj);
        spawn_scattered_debris(obj);
        spawn_effect_above_battleObject_destroyWithEffects_80D855C(
            obj, EXPLOSION_EFFECT_HEIGHT, EXPLOSION_EFFECT_battleObject_destroyWithEffects_80D855C);
    }

    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

/* battleObject_destroyWithEffects_80D855C(r5 = battle object) -> r1; r4 to r7 are preserved */
Next battleObject_destroyWithEffects_80D855C(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    u32 returnAddr = LR;
    R1 = update_object_destruction(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R7 = savedR7;
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── spawnBattleObject_Type98_80D85F0 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_OBJECT_INDEX_spawnBattleObject_Type98_80D85F0 = 0x98, /* type 3 object that this spawner creates */
    SPAWNED_OBJECT_HEADER_FLAGS = 0x14                            /* header flag bits set on the new object */
};

/* Spawn this battle object and, when a slot was free, give it its panel position, element,
 * alliance, damage word and extra word, and set its header flags.
 * The spawn takes the panel row, element and the next two values as its position and parameters.
 * The caller's object is handed back unchanged. */
battle_spawn_result spawn_battle_object_sub_80D85F0(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 alliance,
                                                    u32 caller_object, u32 damage, u32 extra_word) {
    battle_spawn_result result;
    SpawnedBattleObject spawned =
        spawn_type3(SPAWNED_OBJECT_INDEX_spawnBattleObject_Type98_80D85F0, panel_y, element, spawn_z, alliance);

    result.object = (uintptr_t)spawned.object;
    result.saved_r5 = caller_object;

    if (spawned.object == NULL) {
        return result;
    }

    {
        BattleObject *object = spawned.object;

        object->PanelX = panel_x;
        object->PanelY = panel_y;
        object->Element = element;
        object->Alliance = alliance;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ExtraWord60 = extra_word;

        (object)->Flags |= SPAWNED_OBJECT_HEADER_FLAGS;
    }

    return result;
}

/* spawnBattleObject_Type98_80D85F0(r0 = panel x, r1 = panel y, r2 = element, r3, r4 = alliance,
 * r6 = damage, r7 = extra word, r5 preserved) -> r0 = object */
Next spawnBattleObject_Type98_80D85F0(void) {
    battle_spawn_result spawned = spawn_battle_object_sub_80D85F0(R0, R1, R2, R3, R4, R5, R6, R7);
    R0 = spawned.object;
    R5 = spawned.saved_r5;
    RETURN_TO_CALLER();
}
