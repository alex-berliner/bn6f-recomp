/*
 * battle/objects/rock_and_lance.c
 * A rock with 500 HP that blocks a panel, and the Lance.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x6e_80D2290 ── */
void battleObject_initObstacle(BattleObject *battleObj);
void runUpdateActionsAndCollisions(u32 update_id, BattleObject *obj, u32 action_data, u32 action_workspace,
                                   u32 action_flags, u32 object_ordinal);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of an obstacle: run the handler of its current state. */
static void run_object_state_handler_t3_0x6e_80D2290(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        battleObject_initObstacle(object);
        break;
    case CUR_STATE_UPDATE:
        runUpdateActionsAndCollisions(0, object, 0, 0, 0, 0);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* t3_0x6e_80D2290(r5 = battle object) */
Next t3_0x6e_80D2290(void) {
    run_object_state_handler_t3_0x6e_80D2290(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initObstacle_80D22B0 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 present_collision_data(BattleObject *battle_object);

enum {
    OBSTACLE_SPRITE_LOAD_FLAGS = 0x80,
    OBSTACLE_SPRITE_CATEGORY = 0x10,
    OBSTACLE_SPRITE_INDEX = 8,
    OBSTACLE_HP = 500,
    OBSTACLE_SELF_COLLISION_TYPE = 0xE,
    OBSTACLE_TARGET_COLLISION_TYPE = 0xF,
    OBSTACLE_HIT_MODIFIER = 3
};

/* Initialize a map obstacle: load its sprite, set its name, HP and lifetime,
 * create and present its collision data.  Frees the object if no collision slot is left. */
void battleObject_initObstacle(BattleObject *battleObj) {
    /* Load obstacle sprite tilemap */
    load_object_sprite_sprite_load(OBSTACLE_SPRITE_LOAD_FLAGS, OBSTACLE_SPRITE_CATEGORY, OBSTACLE_SPRITE_INDEX,
                                   (ObjectHeader *)battleObj);

    /* Reset animation to frame 0 and initialize display */
    battleObj->CurAnimAndCurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)battleObj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)battleObj);
    sprite_update_frame((ObjectHeader *)battleObj);
    set_sprite_shadow_flags((ObjectHeader *)battleObj);
    set_coordinates_from_panels(battleObj);

    /* Center on depth axis and lock to current panel */
    battleObj->ZCoord = 0;
    battleObj->FuturePanelXY = battleObj->PanelXY;

    /* Nudge rendering origin one pixel on Z and Y (tile-edge alignment) */
    battleObj->Z16--;
    battleObj->Y16--;

    /* Obstacle identity: name, HP and timed lifetime */
    battleObj->NameID = BATTLE_OBJECT_NAME_ID_OBSTACLE;
    battleObj->HP = OBSTACLE_HP;
    battleObj->MaxHP = OBSTACLE_HP;
    battleObj->Timer = BATTLE_OBJECT_TIMER_TIMED_LIFETIME;

    /* Allocate collision data */
    CollisionData *collision = create_collision_data(battleObj).data;
    if (collision == NULL) {
        /* Allocation failed: release the object */
        release_battle_object_memory(battleObj);
        return;
    }

    /* Set the collision types and hit modifier */
    setup_collision_data(collision, battleObj, battleObj, OBSTACLE_SELF_COLLISION_TYPE, OBSTACLE_TARGET_COLLISION_TYPE,
                         OBSTACLE_HIT_MODIFIER);

    /* Register the obstacle's collision with the scene */
    present_collision_data(battleObj);

    /* Obstacle transitions to its update state */
    battleObj->CurState = CUR_STATE_UPDATE;
}

/* battleObject_initObstacle_80D22B0(r5 = battle object) */
Next battleObject_initObstacle_80D22B0(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    battleObject_initObstacle(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateActionsAndCollisions_80D2320 ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void object_applyCollisionHit(u32 savedR4, BattleObject *obj);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
u32 present_collision_data(BattleObject *battle_object);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* One battle object's per-frame update: mark the object as visible, release
 * its final palette entry, resolve hits against it, run its current action
 * state handler, publish its collision data, then animate its sprite under
 * the time-stop rules. */
void runUpdateActionsAndCollisions(u32 update_id, BattleObject *obj, u32 action_data, u32 action_workspace,
                                   u32 action_flags, u32 object_ordinal) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Give back the object's final palette slot for this frame. */
    SpritePaletteInfo palette = clear_final_palette(header);
    u32 palette_type_address = (uintptr_t)obj + palette.shifted;

    /* Resolve incoming hits/collisions against this object. */
    object_applyCollisionHit(update_id, obj);

    /* Run the handler for the object's current action state, selected through
     * the state handler jump table at jt_80D2348. */
    dispatch_battle_action(A_jt_80D2348, action_data, palette_type_address, update_id, obj, action_workspace,
                           action_flags, object_ordinal);

    /* Publish this object's collision data for the frame... */
    present_collision_data(obj);

    /* ...and update its sprite, frozen while time stop is active. Only its
     * memory effects matter here, not the values it hands back. */
    advance_sprite_timestop(header, header, obj, action_data, palette_type_address, false, false);
}

/* battleObject_runUpdateActionsAndCollisions_80D2320
 *   (r2, r4, r5 = battle object, r8, r9, r11, r12) */
Next battleObject_runUpdateActionsAndCollisions_80D2320(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    runUpdateActionsAndCollisions(R4, G(BattleObject, R5), R2, R9, R11, R12);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearActiveOnDeletionState_80D236C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags_battleObject_clearActiveOnDeletionState_80D236C(void) {
    return battle_get_flags();
}

void nullsub_10_body(void);
/* generated wrapper: nullsub_10 calls its typed function nullsub_10_body directly (C values, no guest registers) */
static inline void call_nullsub_10(void) {
    nullsub_10_body();
}

/* Object flag bits changed when a battle object is deleted. */
enum {
    DELETION_RESULT_CLEARED = 2,
};

/* Battle object deletion: if the battle is active (flag bit 0 set), clear the object's
 * "active" bit, set the OBJECT_FLAG_VISIBLE bit, force CurAction = 8, and reset the current phase.
 * If the battle is not active, run the null notifier and leave everything alone.
 * Returns DELETION_RESULT_CLEARED on the clearing path, 1 otherwise. */
static u32 clear_active_on_deletion(BattleObject *object) {
    u32 battle_flags = call_battle_getFlags_battleObject_clearActiveOnDeletionState_80D236C();

    if (!(battle_flags & 1)) {
        call_nullsub_10();
        return 1;
    }

    object->Flags &= ~OBJECT_FLAG_PAUSE_UPDATE; /* Object flag bits changed when a battle object is deleted */
    object->Flags |= OBJECT_FLAG_VISIBLE;

    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;
    return DELETION_RESULT_CLEARED;
}

/* battleObject_clearActiveOnDeletionState_80D236C: the battle object is the input,
 * the result is written to the output register. */
Next battleObject_clearActiveOnDeletionState_80D236C(void) {
    R1 = clear_active_on_deletion(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── stub_noOp_80D2398 ── */
/* stub_noOp_80D2398 is an empty stub: its whole body is "push {lr}; pop {pc}",
 * which simply returns to the caller without touching any state. */

static void sub_80D2398_body(u32 return_address) {
    /* Nothing to do; lr flows through unchanged to the return. */
    (void)return_address;
}

Next stub_noOp_80D2398(void) {
    sub_80D2398_body(LR);
    RETURN_TO_CALLER();
}

/* ── battle_beginDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
/* generated wrapper: battle_dispatchDestroyEvents_802EF5C calls its typed function dispatch_destroy_events directly (C values, no guest registers) */
static inline void call_battle_dispatchDestroyEvents_802EF5C_battle_beginDestroy(u32 dispatch_state) {
    dispatch_destroy_events(G(BattleObject, dispatch_state));
}

u32 get_object_flags2(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_battle_beginDestroy(BattleObject *object) {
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

#define OBJECT_FLAG_HAS_DEATH_ANIM   0x8000
#define OBJECT_FLAG_SPAWN_ATTRS_ANIM 0x300000

enum {
    DEATH_ANIM_SPAWN_ATTRS = 5,     /* spawn attributes of the object-shaped death effect */
    DEATH_BURST_EFFECT = 0x14,      /* effect spawned once the blink step does not apply */
    DEATH_BURST_HEIGHT = 0xC << 16, /* 16.16 height above the object */
    FINAL_EXPLOSION_EFFECT = 1,     /* large effect after the scattered explosions */
    FINAL_EXPLOSION_HEIGHT = 0x10 << 16,
    EXPLOSION_JITTER_MASK = 0xF /* random range of the scattered explosions */
};

typedef struct {
    u32 state;      /* new state, or 0 while still blinking */
    u32 blink_mask; /* flag mask from the blink step while blinking, else 0 */
    bool carry, overflow;
} BeginDestroyResult;

/* Spawn a small explosion at a randomly jittered position around the object. */
static void spawn_jittered_explosion(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    /* X and Z are jittered, Y is carried through unchanged */
    VarianceResult jittered = add_random_variance_to_two_coords(x, z, EXPLOSION_JITTER_MASK, y, 0, 0, 0);
    spawn_type4_object38(jittered.x, jittered.kept_a, jittered.y, 0);
}

/* Start destroying a battle object: release its panel and collision, play the
 * death effect for its kind, and switch it to the destroy state. */
static BeginDestroyResult begin_destroy(BattleObject *object) {
    call_battle_dispatchDestroyEvents_802EF5C_battle_beginDestroy((uintptr_t)object);
    clear_collision_region_object_clearCollisionRegion(object);
    RemovePanelReserveResult panel;
    panel = remove_panel_reserve(object->FuturePanelX, object->FuturePanelY, (uintptr_t)object);

    u32 *extraVars = object->ExtraWords60;
    if (extraVars != 0) {
        *extraVars = 0;
    }

    u32 flags = call_object_getFlag2_battle_beginDestroy(object);

    BeginDestroyResult result;
    result.blink_mask = 0;

    if (flags & OBJECT_FLAG_HAS_DEATH_ANIM) {
        if (flags & OBJECT_FLAG_SPAWN_ATTRS_ANIM) {

            spawn_with_object_attrs(DEATH_ANIM_SPAWN_ATTRS, object);
            /* carry and overflow remain those of the panel release */
            u32 a = panel.cmp_a;
            u32 b = panel.cmp_b;
            result.carry = a >= b;
            result.overflow = (((a ^ b) & (a ^ (a - b))) >> 31) != 0;
        } else {
            BlinkResult_battle_objectDestroyBlinkStep blink = destroy_blink_step(flags, object);
            if (blink.state == 0) { /* still blinking */
                result.state = 0;
                result.blink_mask = blink.mask;
                result.carry = true;
                result.overflow = false;
                return result;
            }

            if (blink.state == 1) { /* blink timer expired */
                result.carry = true;
                result.overflow = false;
            } else {
                u32 x = object->XCoord;
                u32 y = object->YCoord;
                u32 z = object->ZCoord;
                /* set before the spawn, which may replace them */
                spawn_effect_object_0(x, y, z + DEATH_BURST_HEIGHT, DEATH_BURST_EFFECT);
                result.carry = false;
                result.overflow = false;
            }
        }
    } else {
        /* two scattered explosions, then one large effect above the object */
        spawn_jittered_explosion(object);
        spawn_jittered_explosion(object);

        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z = object->ZCoord;
        /* set before the spawn, which may replace them */
        spawn_effect_object_0(x, y, z + FINAL_EXPLOSION_HEIGHT, FINAL_EXPLOSION_EFFECT);
        result.carry = false;
        result.overflow = false;
    }

    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    result.state = CUR_STATE_DESTROY;
    return result;
}

/* battle_beginDestroy(r5 = battle object) -> r0, r1, flags; r4, r5 and r7 are preserved */
Next battle_beginDestroy(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7, returnAddr = LR;
    BeginDestroyResult result = begin_destroy(G(BattleObject, R5));
    R0 = result.state, R1 = result.blink_mask;
    R4 = savedR4, R5 = savedR5, R7 = savedR7, LR = returnAddr;
    SET_FLAGS_NZ(result.state);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_spawnRockObject_80D2430 ── */
/* Spawn a type-3 battle object; returns the new object in .object, or 0. */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    ROCK_OBJECT_INDEX = 0x6E /* type-3 object index of the rock */
};

/* Spawn the rock object and fill in its panel position, damage word, element,
 * alliance and extra vars. Returns the new object, or 0 if the spawn failed
 * (nothing is written then).
 * The spawn call gets panel_y, element, spawn_z and alliance as its position and parameters.
 * FIXED BUG (docs/ORIGINAL_BUGS.md, 4): the rock's bits are added to its own flags. The original reads the old flags
 * through the panel X value used as an address.
 * The new object's address is only available as a number from the spawn result,
 * so the G() conversion stays until that field has a pointer type. */
u32 spawn_panel_object_sub_80D2430(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 alliance, u32 damage,
                                   u32 extra_vars) {
    SpawnedBattleObject spawned = spawn_type3(ROCK_OBJECT_INDEX, panel_y, element, spawn_z, alliance);
    BattleObject *rock;

    if (spawned.object == NULL) {
        return 0;
    }

    rock = spawned.object;

    rock->PanelX = panel_x;
    rock->PanelY = panel_y;
    rock->DamageAndStaminaDamageCounterDisabler = damage;
    rock->Element = element;
    rock->Alliance = alliance;
    rock->ExtraWord60 = extra_vars;
    rock->Flags = rock->Flags | OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    return (uintptr_t)spawned.object;
}

/* battle_spawnRockObject_80D2430(r0, r1, r2, r3, r4, r6, r7) -> r0 = new object (0 on failure), r5 restored, r7 unchanged */
Next battle_spawnRockObject_80D2430(void) {
    u32 saved_r5 = R5;
    R0 = spawn_panel_object_sub_80D2430(R0, R1, R2, R3, R4, R6, R7);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── t3_0x6f_80D2460 ── */
/* the handlers of jt_80D2474 (typed functions, called directly) */
void init_appear_or_entry_from_side(BattleObject *object);
void run_current_action_battle_runObjectAction_80D24F0(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* t3_0x6f_80D2460 -- battle-object state dispatcher.
 *
 * Reads the object's current state byte (object pointer arrives in r5) and
 * calls the matching handler through a small jump table:
 *   state 0 -> battleObject_initAppearOrEntryFromSide_80D2480
 *   state 4 -> battle_runObjectAction_80D24F0
 *   state 8 -> object_genericDestroy
 * The table is indexed with the raw byte value (the original's
 * `ldr r1, [r1,r0]` uses it as an unscaled byte offset), so valid states are
 * spaced 4 apart. The handler receives the object in r5 (and the state byte
 * in r0) and leaves its results for the caller in r5 and r8-r12.
 */

/* Look up the handler for the object's current state and run it. */
static void dispatch_object_state(BattleObject *obj) {
    u32 state = obj->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_appear_or_entry_from_side(obj);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_battle_runObjectAction_80D24F0(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b500) */
        break;
    }
}

/* t3_0x6f_80D2460(r5 = battle object) */
Next t3_0x6f_80D2460(void) {
    dispatch_object_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initAppearOrEntryFromSide_80D2480 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_current_action_battle_runObjectAction_80D24F0(BattleObject *obj);

enum {
    ENTRY_SPRITE_LOAD_FLAGS_battleObject_initAppearOrEntryFromSide_80D2480 = 0x80,
    ENTRY_SPRITE_CATEGORY_battleObject_initAppearOrEntryFromSide_80D2480 = 0xC,
    ENTRY_SPRITE_INDEX_battleObject_initAppearOrEntryFromSide_80D2480 = 0x44,
    ENTRY_START_OFFSET_PIXELS = 0x40,
    ENTRY_SLIDE_SPEED = 8 << 16, /* 16.16 fixed point */
    APPEAR_SOUND_EFFECT = 0xB0
};

/* Set up a battle object that slides in from the side, then run its current action. */
void init_appear_or_entry_from_side(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Load the entry sprite and start it at animation 0 */
    load_object_sprite_sprite_load(ENTRY_SPRITE_LOAD_FLAGS_battleObject_initAppearOrEntryFromSide_80D2480,
                                   ENTRY_SPRITE_CATEGORY_battleObject_initAppearOrEntryFromSide_80D2480,
                                   ENTRY_SPRITE_INDEX_battleObject_initAppearOrEntryFromSide_80D2480, header);
    object->CurAnimAndCurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* Mirror the sprite relative to the object's facing for the side-entry pose */
    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip ^ 1, (uintptr_t)object);

    /* Start from the panel position, shifted along X toward the front direction */
    set_coordinates_from_panels(object);
    u32 facing = front_direction_of(object).facing_multiplier;
    object->X16 += ENTRY_START_OFFSET_PIXELS * facing;

    /* Slide horizontally against the front direction */
    object->XVelocity = -facing * ENTRY_SLIDE_SPEED;

    /* Recompute the panel from the shifted coordinates */
    u32 height = update_object_panels(object).z;

    object->Timer = BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP;

    /* Alternate palette when Param1 is set */
    u32 palette = object->Param1 != 0;
    set_sprite_palette(palette, header);

    /* The sound call's second argument is the object's Z position */
    play_sound_effect(APPEAR_SOUND_EFFECT, height);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    run_current_action_battle_runObjectAction_80D24F0(object);
}

/* battleObject_initAppearOrEntryFromSide_80D2480(r5) -> r5 r8 r9 r10 r11 r12 */
Next battleObject_initAppearOrEntryFromSide_80D2480(void) {
    init_appear_or_entry_from_side(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runObjectAction_80D24F0 ── */
/* battle_runObjectAction_80D24F0: show a battle object and run the handler
 * for its current action. */

void battle_object_advance(BattleObject *obj);
void update_object_timer(BattleObject *object);

/* CurAction is a byte offset into the handler table, so it steps by 4. */
enum { ACTION_STEP_ADVANCE = 0, ACTION_UPDATE_TIMER = 4 };

/* Set the object's visible flag, then run the handler selected by its
 * current action, which does the rest of the work for this tick. */
void run_current_action_battle_runObjectAction_80D24F0(BattleObject *obj) {
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    switch (obj->CurAction) {
    case ACTION_STEP_ADVANCE:
        battle_object_advance(obj);
        break;
    case ACTION_UPDATE_TIMER:
        update_object_timer(obj);
        break;
    default:
        break; /* past the handler table: does not occur */
    }
}

/* battle_runObjectAction_80D24F0(r5 = object) */
Next battle_runObjectAction_80D24F0(void) {
    run_current_action_battle_runObjectAction_80D24F0(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObj_stepAdvance_80D2514 ── */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    STEP_ADVANCE_HIT_TIME = 2, /* frames left when the collision region appears */
    STEP_ADVANCE_REGION_PARAMS = 0x4040401,
    STEP_ADVANCE_REGION_COLORS = 0x51,
    STEP_ADVANCE_NEXT_TIMER = 0x14,
    STEP_ADVANCE_NEXT_ACTION = 4
};

/* Move the object by its X velocity, keep its panel up to date, hit that panel
 * near the end of the timer, and start the next action when the timer runs out. */
void battle_object_advance(BattleObject *obj) {
    obj->XCoord += obj->XVelocity;
    PanelPosition_convertXYToPanelXY_800E258 panel = position_to_panel(obj->XCoord, obj->YCoord);
    obj->PanelX = panel.column;
    obj->PanelY = panel.row;

    if (obj->Timer == STEP_ADVANCE_HIT_TIME) {
        spawn_collision_region_impl(obj->PanelX, obj->PanelY, obj->Element, obj->ZCoord, STEP_ADVANCE_REGION_PARAMS,
                                    obj, obj->DamageAndStaminaDamageCounterDisabler, STEP_ADVANCE_REGION_COLORS);
    }

    obj->Timer--;
    if (obj->Timer == 0) {
        obj->Timer = STEP_ADVANCE_NEXT_TIMER;
        obj->CurAction = STEP_ADVANCE_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObj_stepAdvance_80D2514(r5 = battle object) */
Next battleObj_stepAdvance_80D2514(void) {
    battle_object_advance(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateTimerState ── */
/* Bit 1 of the object header Flags. */
enum {
    HEADER_FLAG_BIT1_object_updateTimerState = 1u << 1,
    TIMER_WINDOW_BIT = 1u << 1, /* bit 1 of the remaining timer count: flag is left alone */
};

/* object_updateTimerState: count down the object's timer.
 * When it reaches zero, the object is marked for destruction. Otherwise bit 1 of the
 * header flags is cleared unless the remaining count has bit 1 set. */
static void clear_header_flag_bit1(ObjectHeader *header) {
    header->Flags &= ~HEADER_FLAG_BIT1_object_updateTimerState;
}

void update_object_timer(BattleObject *object) {
    /* Count the 16-bit timer down by one. Wraps from 0 to 0xFFFF. */
    u16 remaining = object->Timer - 1;
    object->Timer = remaining;

    if (remaining == 0) {
        /* Timer expired: clear the flag and move the object to its destroy state. */
        clear_header_flag_bit1((ObjectHeader *)object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Bit 1 of the remaining count set: leave the flag alone. */
    if (remaining & TIMER_WINDOW_BIT) {
        return;
    }

    clear_header_flag_bit1((ObjectHeader *)object);
}

/* object_updateTimerState(r5 = object) */
Next object_updateTimerState(void) {
    update_object_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType6FAndInitObject_80D2580 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);

/* Object type spawned by this part. */
enum { SPAWNED_OBJECT_TYPE_6F = 0x6F };

/* Spawn a type 3 battle object with index 0x6F at the given coordinates and,
 * unless the spawn failed, fill in its base battle-object fields: panel
 * position, element, related object and damage counter disabler.
 * Returns the initializer's result, or panel_x if the spawn failed. */
static u32 spawn_and_initialize_sub_80D2580(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 spawn_params,
                                            BattleObject *related_object, u32 damage_counter_disabler) {
    SpawnedBattleObject spawn = spawn_type3(SPAWNED_OBJECT_TYPE_6F, panel_y, element, z, spawn_params);

    if (spawn.object == NULL) {
        return panel_x;
    }
    return basic_battle_object_initialize(spawn.object, panel_x, panel_y, element, related_object,
                                          damage_counter_disabler);
}

/* The entry point other files call. The spawn parameters, related object and
 * damage counter disabler are handed back unchanged.
 */
SpawnType3InitResult spawn_type3_and_initialize(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 spawn_params,
                                                BattleObject *related_object_addr, u32 damage_counter_disabler) {
    SpawnType3InitResult out;
    out.init_result = spawn_and_initialize_sub_80D2580(panel_x, panel_y, element, z, spawn_params, related_object_addr,
                                                       damage_counter_disabler);
    out.spawn_aux = spawn_params;
    out.unchanged_arg = (uintptr_t)related_object_addr;
    out.spawn_ctx = damage_counter_disabler;
    return out;
}

/* battle_spawnType6FAndInitObject_80D2580(r0-r6 = arguments) -> r1 r4 r5 r6 */
Next battle_spawnType6FAndInitObject_80D2580(void) {
    u32 spawn_params = R4;
    u32 related_object = R5;
    u32 damage_counter_disabler = R6;
    R1 = spawn_and_initialize_sub_80D2580(R0, R1, R2, R3, spawn_params, G(BattleObject, related_object),
                                          damage_counter_disabler);
    R4 = spawn_params;
    R5 = related_object;
    R6 = damage_counter_disabler;
    RETURN_TO_CALLER();
}

/* ── battle_spawnMirrorTriplet_80D2596 ── */
/* Mirror triplet: three spawn slots (1..3) share one base computed from the parent object. */
enum { MIRROR_TRIPLET_SLOTS = 3, MIRROR_SLOT_STRIDE = 5, MIRROR_SLOT_BASE_BIAS = 6 };

SpawnType3InitResult spawn_type3_and_initialize(u32 first_arg, u32 second_arg, u32 third_arg, u32 fourth_arg,
                                                u32 fifth_arg, BattleObject *sixth_arg, u32 damage_counter_disabler);

/* Slot base from the parent object: negated (alliance XOR direction flip),
 * scaled by the slot stride, plus the base bias. */
static u32 mirror_slot_base(BattleObject *parent) {
    u32 alliance = parent->Alliance;
    u32 flip = parent->DirectionFlip;
    return -(alliance ^ flip) * MIRROR_SLOT_STRIDE + MIRROR_SLOT_BASE_BIAS;
}

/* Run the shared slot spawn for slots 1..3. Only the slot number differs
 * between the spawns. Returns the last spawn's result. */
u32 process_battle_object_slots(BattleObject *parent, BattleObject *parent_addr, u32 arg_a, u32 arg_b, u32 aux,
                                u32 damage_counter_disabler) {
    u32 base = mirror_slot_base(parent);
    u32 init_result = 0;

    for (u32 slot = 1; slot <= MIRROR_TRIPLET_SLOTS; slot++) {
        init_result =
            spawn_type3_and_initialize(base, slot, arg_a, arg_b, aux, parent_addr, damage_counter_disabler).init_result;
    }

    return init_result;
}

/* battle_spawnMirrorTriplet_80D2596(r2, r3, r4, r5=battle_obj, r6) -> r1; preserves r2 to r6 */
Next battle_spawnMirrorTriplet_80D2596(void) {
    /* The spawns may change these registers, which the original leaves as they were. */
    u32 save_r2 = R2, save_r3 = R3, save_r5 = R5, save_r6 = R6;
    R1 = process_battle_object_slots(G(BattleObject, save_r5), G(BattleObject, save_r5), save_r2, save_r3, R4, R6);
    R2 = save_r2;
    R3 = save_r3;
    R5 = save_r5;
    R6 = save_r6;
    RETURN_TO_CALLER();
}
