/*
 * battle/objects/chip_starts_heal_and_barrier.c
 * Start of the Recov chips, two SpoutMan helpers, and the start of the barrier chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x2c_80E3728 ── */
/* Per-state dispatch of a time-freeze battle object. */

void object_timefreeze_begin(BattleObject *obj);
u32 dispatch_time_freeze_action_battleObject_dispatchTimeFreezeAction_80E3748(
    Rec_dispatch_time_freeze_action_battleObject_dispatchTimeFreezeAction_80E3748_battle_object *battle_object);
u32 end_time_freeze(BattleObject *obj);

/* Run the begin, update or end handler for the object's current state.
 * Returns the object address the handler leaves behind. */
static u32 run_state_handler_t4_0x2c_80E3728(BattleObject *battle_object, u32 object_address) {
    switch (battle_object->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(battle_object);
        break;
    case CUR_STATE_UPDATE:
        object_address = dispatch_time_freeze_action_battleObject_dispatchTimeFreezeAction_80E3748(
            (Rec_dispatch_time_freeze_action_battleObject_dispatchTimeFreezeAction_80E3748_battle_object *)
                battle_object);
        break;
    case CUR_STATE_DESTROY:
        object_address = end_time_freeze(battle_object);
        break;
    default:
        /* no handler: the state is past the table */
        break;
    }
    return object_address;
}

/* t4_0x2c_80E3728(r5 = battle object) */
Next t4_0x2c_80E3728(void) {
    R5 = run_state_handler_t4_0x2c_80E3728(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezeAction_80E3748 ── */
/* the handlers of off_80E375C (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void damage_linked_object_step(BattleObject *obj);
u32 undim_battle_object(BattleObject *object);
/* Time-freeze action dispatch, bn6f 080E3748.
 * oBattleObject_CurAction holds a byte offset into the handler table at
 * off_80E375C, so the index is used directly, not scaled by 4. */

/* Selectors of off_80E375C (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e376d, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_80E3748 = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_80E3748 = 4,
    RUN_BATTLE_DAMAGE_LINKED_OBJECT_STEP = 8,
    RUN_OBJECT_UNDIM_SCREEN_80E3748 = 12,
};

/* Runs the handler that matches the object's current time-freeze action. */
u32 dispatch_time_freeze_action_battleObject_dispatchTimeFreezeAction_80E3748(
    Rec_dispatch_time_freeze_action_battleObject_dispatchTimeFreezeAction_80E3748_battle_object *battle_object) {
    u32 action = battle_object->CurAction;
    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_80E3748:
        update_dim_screen((BattleObject *)battle_object);
        return (uintptr_t)battle_object;
    case RUN_OBJECT_DRAW_CHIP_NAME_80E3748:
        chip_name_dispatch((BattleObject *)battle_object);
        return (uintptr_t)battle_object;
    case RUN_BATTLE_DAMAGE_LINKED_OBJECT_STEP:
        damage_linked_object_step((BattleObject *)battle_object);
        return (uintptr_t)battle_object;
    case RUN_OBJECT_UNDIM_SCREEN_80E3748:
        return undim_battle_object((BattleObject *)battle_object);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b550) */
        return (uintptr_t)battle_object;
    }
}

/* battleObject_dispatchTimeFreezeAction_80E3748(r5 = battle object); the handler leaves the registers it sets. */
Next battleObject_dispatchTimeFreezeAction_80E3748(void) {
    R5 = dispatch_time_freeze_action_battleObject_dispatchTimeFreezeAction_80E3748(
        G(Rec_dispatch_time_freeze_action_battleObject_dispatchTimeFreezeAction_80E3748_battle_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_damageLinkedObjectStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_damageLinkedObjectStep;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_damageLinkedObjectStep
call_object_getCoordinatesForPanels_battle_damageLinkedObjectStep(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_damageLinkedObjectStep){result.x, result.y};
}

SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: battle_spawnType4Object14_80E1D7A calls its typed function spawn_type4_object directly (C values, no guest registers) */
static inline u32 call_sub_80E1D7A_battle_damageLinkedObjectStep(u32 x, u32 y, u32 z, u32 params) {
    return spawn_type4_object(x, y, z, params).neighbor_or_slot_mask;
}

SpawnAtPanelResult spawn_type4_at_panel(u32 panelX, u32 panelY, u32 spawnArg2, u32 relatedObject, u32 spawnArg4,
                                        BattleObject *parent);

/* battle_damageLinkedObjectStep (080E376C): on the first step, store the timer and
 * damage the linked object, spawn the hit effects on both sides of the panel, then
 * mark the effect as running. Once the effect clears Param2, end the action. */
#define LINKED_X_OFFSET (0x10u << 16) /* 16.16 fixed-point x offset of the two effect spawns */

enum {
    /* PhaseInitialized once the damage and effects have been started; the object is
     * not being removed here, it waits for the effect to finish. */
    PANEL_EFFECT_SPAWN_ARG = 6 /* last spawn argument of the panel effect */
};

void damage_linked_object_step(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;

        /* The linked object takes the damage. */
        subtract_object_hp(obj->RelatedObject1Ptr, obj->Damage);

        /* Look up the panel's screen position once. */
        call_object_getCoordinatesForPanels_result_battle_damageLinkedObjectStep coords =
            call_object_getCoordinatesForPanels_battle_damageLinkedObjectStep(obj->PanelX, obj->PanelY);
        u32 x = coords.x;
        u32 y = coords.y;

        /* Spawn one hit effect on each side of the panel. A value left by the second
         * spawn is handed on to the panel effect. */
        call_sub_80E1D7A_battle_damageLinkedObjectStep(x + LINKED_X_OFFSET, y, 0, 1);
        u32 panelEffectArg = call_sub_80E1D7A_battle_damageLinkedObjectStep(x - LINKED_X_OFFSET, y, 0, 1);

        /* Run the panel effect, giving it the address of Param2, and start the effect countdown. */
        spawn_type4_at_panel(obj->PanelX, obj->PanelY, panelEffectArg, (uintptr_t)&obj->Param2, PANEL_EFFECT_SPAWN_ARG,
                             obj);
        obj->Param2 = 1;
        /* PhaseInitialized once the damage and effects have been started */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Wait while the effect is running; when it clears Param2, end the action. */
    if (obj->Param2 != 0) {
        return;
    }
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* The original keeps the object pointer and pops r4, r6 and lr back from its stack
 * frame; the callees may clobber them, so the adapter restores their entry values. */
Next battle_damageLinkedObjectStep(void) {
    u32 entry_r4 = R4, object = R5, entry_r6 = R6, entry_lr = LR;
    damage_linked_object_step(G(BattleObject, object));
    R4 = entry_r4;
    R5 = object;
    R6 = entry_r6;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Obj2CAtPanel_80E37D2 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_OBJECT_TYPE4_INDEX = 0x2C /* index of the type 4 object spawned here */
};

/* Spawn the type 4 panel object. If it was created, place it on the given panel,
 * link it to the related object, take that object's alliance and store the damage
 * and chip ID words. Returns the new object (0 if none), with the element, the
 * related object and the damage word. */

SpawnRelatedResult_sub_80E37D2 spawn_related_object_sub_80E37D2(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                                u32 spawn_params, BattleObject *related, u32 damage,
                                                                u32 chip_id_word) {
    SpawnedBattleObject spawned = spawn_type4(PANEL_OBJECT_TYPE4_INDEX, panel_y, element, spawn_z, spawn_params);
    SpawnRelatedResult_sub_80E37D2 result = {(uintptr_t)spawned.object, element, related, damage};

    if (spawned.object == NULL) {
        return result;
    }

    BattleObject *object = spawned.object;
    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->RelatedObject1Ptr = related;
    object->Alliance = related->Alliance;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ChipIDAndZ16Save = chip_id_word;
    return result;
}

/* battle_spawnType4Obj2CAtPanel_80E37D2(r0 = panel X, r1 = panel Y, r2 = element, r3, r4, r5 = related object,
 * r6 = damage word, r7 = chip ID word)
 * -> r0 = new object or 0, r3 = element, r5 = related object, r6 = damage word */
Next battle_spawnType4Obj2CAtPanel_80E37D2(void) {
    SpawnRelatedResult_sub_80E37D2 result =
        spawn_related_object_sub_80E37D2(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = result.object;
    R3 = result.element;
    R5 = (u32)(uintptr_t)result.related;
    R6 = result.r6;
    RETURN_TO_CALLER();
}

/* ── t4_0x2d_80E37F4 ── */
void update_paused_object_sprite(BattleObject *obj_addr);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
u32 reinit_object_defaults(BattleObject *object);
void run_object_flag_state_machine(BattleObject *object);
void free_object_clearing_self_ref(BattleObject *object);

/* Run the current state, then update the sprite in the time-stop or paused mode.
 * Returns the address of the object. */
static u32 dispatch_object_state_and_update_sprite(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        reinit_object_defaults(obj);
        break;
    case CUR_STATE_UPDATE:
        run_object_flag_state_machine(obj);
        break;
    case CUR_STATE_DESTROY:
        free_object_clearing_self_ref(obj);
        break;
    default:
        break; /* no such state: the table has only three handlers */
    }

    if (obj->Param1 == BATTLE_OBJECT_PARAM1_MOVE) {
        update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)obj, (const ObjectHeader *)obj, obj);
    } else {
        update_paused_object_sprite(obj);
    }

    return (uintptr_t)obj;
}

/* Keep the address-based interface used by other game functions. */
u32 update_object_sprite(BattleObject *obj_addr) {
    return dispatch_object_state_and_update_sprite(obj_addr);
}

Next t4_0x2d_80E37F4(void) {
    R5 = dispatch_object_state_and_update_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_reinitObjectDefaults ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sprite_reinitObjectDefaults(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_reinitObjectDefaults(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_reinitObjectDefaults(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_reinitObjectDefaults(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sprite_reinitObjectDefaults(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sprite_reinitObjectDefaults(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* Arguments of the sprite load that picks an object's default sprite. */
enum { DEFAULT_SPRITE_LOAD_FLAGS = 0x80, DEFAULT_SPRITE_CATEGORY = 0x10, DEFAULT_SPRITE_INDEX = 0x1F };

/* Reset an object to its default sprite state: place it on its panel, zero Z,
 * load its sprite and animation data, hide the shadow, mark it visible, clear
 * the animation indices, then reset palette and flip and return it to the
 * state-update processing. Returns the object's address. */
u32 reinit_object_defaults(BattleObject *object) {
    u32 flip;

    call_object_setCoordinatesFromPanels_sprite_reinitObjectDefaults(object);
    object->Z16 = 0;

    load_object_sprite_sprite_load(DEFAULT_SPRITE_LOAD_FLAGS, DEFAULT_SPRITE_CATEGORY, DEFAULT_SPRITE_INDEX,
                                   (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    call_sprite_noShadow_sprite_reinitObjectDefaults((ObjectHeader *)object);

    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Reset the current animation index and its copy. */
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    call_sprite_setAnimation_sprite_reinitObjectDefaults(0, (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);

    call_sprite_setPalette_sprite_reinitObjectDefaults(0, (ObjectHeader *)object);
    flip = call_object_getFlip_sprite_reinitObjectDefaults(object);
    call_sprite_setFlip_sprite_reinitObjectDefaults(flip, (uintptr_t)object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)object;
}

Next sprite_reinitObjectDefaults(void) {
    R5 = reinit_object_defaults(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runObjectFlagStateMachine_80E386A ── */
u32 battle_time_stop_flag(void);
void wait_then_set_anim3_action4(BattleObject *obj);
void object_phase_init(BattleObject *obj);
void object_anim_swap(BattleObject *obj);
void play_anim3_then_destroy(BattleObject *obj);
void finish_battle_object_phase(BattleObject *obj);

/* CurAction values: byte offsets of the handlers in the action table. */
enum {
    STEP_WAIT_THEN_SET_ANIM3 = 0x0,
    STEP_PHASE_INIT = 0x4,
    STEP_ANIM_SWAP = 0x8,
    STEP_PLAY_ANIM3_THEN_DESTROY = 0xC,
    STEP_FINISH_PHASE = 0x10
};

/* Syncs the object's visible flag from its related object, then either runs the
 * current action's phase handler or marks the object for destruction when its
 * related object is no longer in the matching action. */
void run_object_flag_state_machine(BattleObject *object) {
    u8 param1 = object->Param1;
    BattleObject *related = object->RelatedObject1Ptr;

    /* Unless Param1 is 4, the related object must be in action 0x0B; otherwise destroy this object. */
    if (param1 != BATTLE_OBJECT_PARAM1_MOVE) {
        u8 relatedAction = related->CurAction;
        if (relatedAction != CUR_ACTION_FOLLOW_OWNER) {
            object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return;
        }
    }

    /* Copy the visible bit of the related object's header flags into this object's header flags. */
    {
        u8 ownFlags = object->Flags & ~OBJECT_FLAG_VISIBLE;
        u8 relatedFlags = related->Flags & OBJECT_FLAG_VISIBLE;
        object->Flags = ownFlags | relatedFlags;
    }

    /* Unless Param1 is 4, only continue while time is not stopped. */
    if (param1 != BATTLE_OBJECT_PARAM1_MOVE && battle_time_stop_flag() != 0) {
        return;
    }

    /* Run the handler for the current action. */
    switch (object->CurAction) {
    case STEP_WAIT_THEN_SET_ANIM3:
        wait_then_set_anim3_action4(object);
        break;
    case STEP_PHASE_INIT:
        object_phase_init(object);
        break;
    case STEP_ANIM_SWAP:
        object_anim_swap(object);
        break;
    case STEP_PLAY_ANIM3_THEN_DESTROY:
        play_anim3_then_destroy(object);
        break;
    case STEP_FINISH_PHASE:
        finish_battle_object_phase(object);
        break;
    default:
        break; /* past the action table: out of domain */
    }
}

Next battleObject_runObjectFlagStateMachine_80E386A(void) {
    run_object_flag_state_machine(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objWaitThenSetAnim3Action4 ── */
/* battle_objWaitThenSetAnim3Action4 (0x080E38C8): one step of a wait-then-animate state.
 * On the first step (CurPhase == 0) it enters phase 4 with a timer of 9. Each step
 * then counts the timer down. Once it drops to 0 or below, the object switches to
 * animation 3 and action 4, and its phase state is cleared. */
void wait_then_set_anim3_action4(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->Timer = BATTLE_OBJECT_TIMER_NINE_FRAME_WAIT;
    }

    /* Count down. The original compares the 32-bit result of (timer - 1) against 0,
     * so a signed 32-bit subtraction matches it exactly. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    /* Timer expired: switch to animation 3 / action 4 and reset the phase state. */
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_objWaitThenSetAnim3Action4: the battle object pointer arrives as the first argument. */
Next battle_objWaitThenSetAnim3Action4(void) {
    wait_then_set_anim3_action4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseInit ── */
/* battle_objectPhaseInit: when the object's phase is being initialized (flag == 1),
 * start its first animation and action and clear the phase counter. */
void object_phase_init(BattleObject *obj) {
    if (obj->PhaseInitialized != 1) {
        return;
    }
    obj->CurAnim = 1; /* animation: first of the phase */
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_objectPhaseInit(r5 = object) -> nothing; the original's push/pop of lr is
 * covered by RETURN_TO_CALLER. */
Next battle_objectPhaseInit(void) {
    object_phase_init(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_animSwap ── */
/* object_animSwap: 080E3904-080E3930 THUMB, bn6f asm31.s:98790
 * Battle object animation swap. The first call starts phase 4 with a timer of 0x1B.
 * Later calls count the timer down. When it runs out, the object switches to
 * animation 2 and action 0x0C, and its phase is reset to 0. */
#define ANIM_SWAP_START_TIMER 0x1B
#define ANIM_SWAP_PHASE_START 4
#define ANIM_SWAP_ANIM_START  1
#define ANIM_SWAP_ANIM_FINAL  2
#define ANIM_SWAP_ACTION_NEXT 0x0C

void object_anim_swap(BattleObject *obj) {
    u8 phase = obj->CurPhase;

    if (phase == 0) {
        /* First call: enter phase 4 and arm the timer. */
        obj->CurPhase = ANIM_SWAP_PHASE_START;
        obj->CurAnim = ANIM_SWAP_ANIM_START;
        obj->Timer = ANIM_SWAP_START_TIMER;
        return;
    }

    /* Count the timer down. The original branches on the 32-bit result of
     * the decrement, so the countdown uses signed arithmetic. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    /* Timer expired: move on to the next animation and action, then reset the phase. */
    obj->CurAnim = ANIM_SWAP_ANIM_FINAL;
    obj->CurAction = ANIM_SWAP_ACTION_NEXT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next object_animSwap(void) {
    object_anim_swap(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_statePlayAnim3ThenDestroy ── */
/* battle_statePlayAnim3ThenDestroy: battle-object state step.
 * If the object's phase-init byte is 2, switch it to the destroy state.
 * If it is 1, start animation 3 (action 0x10) and reset the phase counter.
 * Otherwise do nothing. */
void play_anim3_then_destroy(BattleObject *obj) {
    u8 phaseInit = obj->PhaseInitialized;

    if (phaseInit == BATTLE_OBJECT_PHASE_NEXT_STEP) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    } else if (phaseInit == 1) {
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        obj->CurAction = CUR_ACTION_PLAY_ANIM_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_statePlayAnim3ThenDestroy: r5 = battle object. Clobbers r0 and flags only. */
Next battle_statePlayAnim3ThenDestroy(void) {
    play_anim3_then_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_finishObjectPhase_80E3950 ── */
/* Advance a battle object past its current phase: when the phase has finished
 * initializing, move it to action 8 (phase done) and clear the phase counter
 * so the next phase starts fresh. Objects not yet initialized are left alone. */
void finish_battle_object_phase(BattleObject *obj) {
    if (obj->PhaseInitialized != 1) {
        return;
    }

    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_finishObjectPhase_80E3950(r5 = battle object) -> nothing */
Next battle_finishObjectPhase_80E3950(void) {
    finish_battle_object_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeClearingSelfRef ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_freeClearingSelfRef(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* object_freeClearingSelfRef: if the object's external back-reference slot points
 * at the object, clear that slot, then free the object. */
void free_object_clearing_self_ref(BattleObject *object) {
    u32 *back_ref = object->ExtraWords60;
    if (*back_ref == object) {
        *back_ref = 0;
    }
    call_object_freeMemory_object_freeClearingSelfRef(object);
}

/* object_freeClearingSelfRef(r5 = object) */
Next object_freeClearingSelfRef(void) {
    free_object_clearing_self_ref(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedPanelObject ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_PANEL_OBJECT_INDEX_battle_spawnLinkedPanelObject = 0x2D /* type-4 object spawned at the panel */
};

/* What the spawn hands back besides the linked object:
 *   spawn failed: the panel X and panel Y that were asked for
 *   spawn ok:     the timestop flag bit and the new object's header flags with that bit set */

/* Spawn a type-4 object at a panel and link it to linkedObj.
 * On failure (no object created) nothing is written to memory. */
PanelChildSpawn spawn_panel_child(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                  BattleObject *linkedObj, u32 *childSlot) {
    PanelChildSpawn result = {
        panelX, panelY,
        spawn_type4(LINKED_PANEL_OBJECT_INDEX_battle_spawnLinkedPanelObject, panelY, spawnY, spawnZ, spawnParams)};

    if (result.spawned.object == 0) {
        return result;
    }

    /* Place the new object and link it to the source object. */
    BattleObject *newObj = result.spawned.object; /* the spawn returns the object as a number */
    newObj->PanelX = panelX;
    newObj->PanelY = panelY;
    newObj->RelatedObject1Ptr = linkedObj;
    newObj->ExtraWord60 = (uintptr_t)childSlot;
    *childSlot = (uintptr_t)result.spawned.object;

    /* Copy alliance and direction-flip from the linked object. */
    newObj->AllianceAndDirectionFlip = linkedObj->AllianceAndDirectionFlip;

    /* Keep the new object updating during timestop. */
    u32 headerFlags = newObj->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    newObj->Flags = headerFlags;

    result.xOrFlagMask = OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    result.yOrHeaderFlags = headerFlags;
    return result;
}

/* battle_spawnLinkedPanelObject(r0 = panel X, r1 = panel Y, r2..r4 passed on, r5 = linked object,
 * r7 = slot that receives the new object) */
Next battle_spawnLinkedPanelObject(void) {
    u32 linkedObject = R5;
    PanelChildSpawn out = spawn_panel_child(R0, R1, R2, R3, R4, G(BattleObject, R5), G(u32, R7));
    R5 = linkedObject;
    RETURN_TO_CALLER();
}

/* ── t4_0x2e_80E39A0 ── */
/* the handlers of off_80E39C4 (typed functions, called directly) */
u32 battleObject_initBeastSp(BattleObject *obj);
void runBeastSpActionHandler(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* the sprite updates */
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

enum {
    /* CurState is a byte offset into the state handler table off_80E39C4. */

    /* Param3 value of an object whose sprite follows the time-stop rules. */
    SPRITE_MODE_TIMESTOP = 1,
};

/* Run the Beast Link SP object's current state, then advance its sprite. */
static void update_beast_sp_object(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        battleObject_initBeastSp(obj);
        break;
    case CUR_STATE_UPDATE:
        runBeastSpActionHandler(obj);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default: /* out of domain: the table has only these three entries */
        break;
    }

    /* Check the animation mode after the state handler has run. */
    if (obj->Param3 == SPRITE_MODE_TIMESTOP) {
        ObjectHeader *header = (ObjectHeader *)obj;
        update_sprite_timestop_object_updateSpriteTimestop(header, header, obj);
    } else {
        /* The entry values only feed results that nothing here reads. */
        step_paused_sprite(obj);
    }
}

Next t4_0x2e_80E39A0(void) {
    u32 object = R5;
    update_beast_sp_object(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastSp_80E39D0 ── */

enum {
    BEAST_SP_HEIGHT_NUDGE = 2, /* added to both Z and Y after placement */
    BEAST_SP_SPRITE_LOAD_FLAGS = 0x80,
    BEAST_SP_SPRITE_CATEGORY = 0x10,
    BEAST_SP_SPRITE_INDEX = 0x20
};

void set_coordinates_from_panels(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void runBeastSpActionHandler(BattleObject *obj);

/* Initialize a Beast Link SP battle object: position it, load its sprite and
 * animation, set the visible flag, configure flip, then run the per-frame
 * action handler. Returns the object's address. */
u32 battleObject_initBeastSp(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* Place the object on its panel, then set its height and nudge Y. */
    set_coordinates_from_panels(obj);
    obj->Z16 = 0;
    obj->Z16 += BEAST_SP_HEIGHT_NUDGE;
    obj->Y16 += BEAST_SP_HEIGHT_NUDGE;

    /* Load the Beast Link SP sprite. */
    load_object_sprite_sprite_load(BEAST_SP_SPRITE_LOAD_FLAGS, BEAST_SP_SPRITE_CATEGORY, BEAST_SP_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Make the object visible. */
    header->Flags |= OBJECT_FLAG_VISIBLE;

    /* Select an animation from the Param1-indexed table at word_80E3A30. */
    u8 anim = word_80E3A30[obj->Param1];
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;

    /* Apply animation, reload data, set palette to 0. */
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    /* Mirror the object's horizontal flip onto the sprite. */
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* Arm the update phase and run the per-frame state machine. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    runBeastSpActionHandler(obj);
    return (uintptr_t)obj;
}

Next battleObject_initBeastSp_80E39D0(void) {
    battleObject_initBeastSp(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runBeastSpActionHandler_80E3A32 ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void object_waitTimerThenDestroy_step(BattleObject *obj);

/* Byte offsets into the handler table, as held in CurAction. */
enum { ACTION_WAIT_THEN_DESTROY = 0 };

/* The action may run if the object has Param3 == 1, or if its related object
 * is in action 0xB. */
static bool beast_action_gate_open(BattleObject *obj) {
    if (obj->Param3 == 1) {
        return true;
    }
    BattleObject *relatedObj = obj->RelatedObject1Ptr;
    return relatedObj->CurAction == CUR_ACTION_FOLLOW_OWNER;
}

/* Beast-SP battle-object action dispatcher: destroys the object or runs the
 * handler for its current action. */
void runBeastSpActionHandler(BattleObject *obj) {
    /* Destroy the object if the battle check returns nonzero or the gate is closed. */
    if (check_battle_over().result != 0 || !beast_action_gate_open(obj)) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Unless Param3 is 1, wait while time is stopped. */
    if (obj->Param3 != 1 && battle_time_stop_flag() != 0) {
        return;
    }

    switch (obj->CurAction) {
    case ACTION_WAIT_THEN_DESTROY:
        object_waitTimerThenDestroy_step(obj);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

Next battleObject_runBeastSpActionHandler_80E3A32(void) {
    runBeastSpActionHandler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_waitTimerThenDestroy ── */
/* object_waitTimerThenDestroy: counts a battle object's timer down.
 * On the first call (CurPhase == 0) it enters the wait phase and loads the timer from Param2.
 * Each call decrements the timer. When the timer reaches zero or below,
 * the object switches to the DESTROY state. */
void object_waitTimerThenDestroy_step(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->Timer = obj->Param2;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining <= 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* Adapter: the battle object arrives in the object register. */
Next object_waitTimerThenDestroy(void) {
    object_waitTimerThenDestroy_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnAndPlacePanelObject_80E3A92 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_OBJECT_SPAWN_INDEX_battle_spawnAndPlacePanelObject_80E3A92 =
        0x2E /* type 4 battle object spawned by this helper */
};

/* Spawns a type 4 battle object for the given panel. If there was a free slot,
 * places it on the panel, links it to relatedObject, copies alliance and
 * direction flip from srcObj, and lets it update during time stop.
 * Always returns srcObj, which stays the caller's current object. */
u32 spawn_and_place_object(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams, BattleObject *srcObj,
                           BattleObject *relatedObject) {
    BattleObject *object = spawn_type4(PANEL_OBJECT_SPAWN_INDEX_battle_spawnAndPlacePanelObject_80E3A92, panelY, spawnY,
                                       spawnZ, spawnParams)
                               .object;

    if (object == NULL) {
        return (uintptr_t)srcObj;
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->RelatedObject1Ptr = relatedObject;
    object->AllianceAndDirectionFlip = srcObj->AllianceAndDirectionFlip;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    return (uintptr_t)srcObj;
}

/* battle_spawnAndPlacePanelObject_80E3A92(r0 = panelX, r1 = panelY, r2..r4 = spawn args,
 * r5 = srcObj, r7 = relatedObject) -> r5 */
Next battle_spawnAndPlacePanelObject_80E3A92(void) {
    R5 = spawn_and_place_object(R0, R1, R2, R3, R4, G(BattleObject, R5), G(BattleObject, R7));
    RETURN_TO_CALLER();
}

/* ── t4_0x2f_80E3AB8 ── */
/* Per-state dispatcher of a time-freeze battle object. CurState is a byte offset into the
 * original handler table, so the states step by 4. */
void object_timefreeze_begin(BattleObject *obj);
u32 tick_chip_name_sequence(BattleObject *obj, u32 obj_address, u32 spawn_value);
u32 end_time_freeze(BattleObject *obj);

/* Runs the step for the object's current state: start the time freeze, show the chip name,
 * or end the freeze. Returns the object address the step leaves behind. */
static u32 run_object_state_handler(BattleObject *battle_object, u32 object_address, u32 spawn_value) {
    switch (battle_object->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(battle_object);
        break;
    case CUR_STATE_UPDATE:
        return tick_chip_name_sequence(battle_object, object_address, spawn_value);
    case CUR_STATE_DESTROY:
        return end_time_freeze(battle_object);
    default:
        /* past the handler table: not a valid state */
        break;
    }
    return object_address;
}

/* t4_0x2f_80E3AB8: r5 = battle object */
Next t4_0x2f_80E3AB8(void) {
    R5 = run_object_state_handler(G(BattleObject, R5), R5, R2);
    RETURN_TO_CALLER();
}

/* ── object_tickChipNameSequence ── */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
u32 battle_object_tick_phase(u32 spawn_value, BattleObject *obj);
u32 undim_battle_object(BattleObject *object);

/* Steps of the chip-name sequence, as the object's CurAction holds them
 * (byte offsets into the original handler table). */
enum { STEP_DIM_SCREEN = 0, STEP_DRAW_CHIP_NAME = 4, STEP_BARRIER_TIMER = 8, STEP_UNDIM_SCREEN = 12 };

/* Advance the chip-name sequence of a battle object by one step, chosen by the
 * object's current action. Returns the object address as the step leaves it:
 * the barrier and undim steps give their own value, the others keep it. */
u32 tick_chip_name_sequence(BattleObject *obj, u32 obj_address, u32 spawn_value) {
    switch (obj->CurAction) {
    case STEP_DIM_SCREEN:
        update_dim_screen(obj);
        break;
    case STEP_DRAW_CHIP_NAME:
        chip_name_dispatch(obj);
        break;
    case STEP_BARRIER_TIMER:
        return battle_object_tick_phase(spawn_value, obj);
    case STEP_UNDIM_SCREEN:
        return undim_battle_object(obj);
    default: /* past the handler table: out of domain */
        break;
    }
    return obj_address;
}

/* object_tickChipNameSequence (0x080E3AD8) */
Next object_tickChipNameSequence(void) {
    R5 = tick_chip_name_sequence(G(BattleObject, R5), R5, R2);
    RETURN_TO_CALLER();
}

/* ── sub_80E3AFC ── */
InstalledBarrier install_barrier(u32 barrier_type, BattleObject *battle_object);
u32 set_target_field_to_8(Rec_set_target_field_to_8_target *target, u32 r1_unchanged);
SpawnChildResult_sub_80E0D98 spawn_linked_child_sub_80E0D98(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent,
                                                            u32 *owner_slot);

/* First-entry setup of a battle object's barrier phase, then count its timer down.
 * Returns the object pointer unchanged.
 * spawn_value is the caller's value that is handed on to the linked child spawn. */
u32 battle_object_tick_phase(u32 spawn_value, BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        u32 barrier_type = obj->Param1;
        BattleObject *related = obj->RelatedObject1Ptr;

        /* Install the barrier for this object's related object. */
        InstalledBarrier barrier = install_barrier(barrier_type, related);
        u32 barrier_counter = barrier.counter;

        /* Notify the subordinate object, if there is one. */
        AIData *ai_data = related->AIDataPtr;
        BattleObject *subordinate = ai_data->SubordinateObjectPtr;
        if (subordinate != NULL) {
            barrier_counter = set_target_field_to_8((Rec_set_target_field_to_8_target *)subordinate, barrier_counter);
        }

        /* Spawn the linked child; the AI data's subordinate slot is its owner slot. */
        spawn_linked_child_sub_80E0D98(barrier_counter, spawn_value, barrier.collision_data, barrier_type, related,
                                       (u32 *)&ai_data->SubordinateObjectPtr);

        /* Start the 60-frame timer and mark the phase as initialized. */
        obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count the timer down; when it runs out, advance the action and clear the phase. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer < 0) {
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
    }

    return (uintptr_t)obj;
}

/* sub_80E3AFC(r2 = caller state, r5 = battle object) -> r5
 * r4, r6 and r7 are saved on entry and restored before returning, as the original's push/pop does. */
Next sub_80E3AFC(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = battle_object_tick_phase(R2, G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Obj2FLinked_80E3B50 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_INDEX = 0x2F /* type 4 object index spawned here */
};

/* Spawn object type 0x2F and link it to the parent object: it takes the given element,
 * the parent's alliance, and the given damage and chip ID words.
 * Returns the new object, or 0 if none was spawned (no fields are written then). */
BattleObject *spawn_linked_object_sub_80E3B50(BattleObject *parent, u32 element, u32 x, u32 z, u32 params, u32 damage,
                                              u32 chip_id) {
    SpawnedBattleObject spawned = spawn_type4(LINKED_OBJECT_INDEX, x, element, z, params);
    if (spawned.object == NULL) {
        return NULL;
    }

    BattleObject *object = spawned.object;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->Alliance = parent->Alliance;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ChipIDAndZ16Save = chip_id;
    return spawned.object;
}

/* battle_spawnType4Obj2FLinked_80E3B50(r0..r4, r5 = parent, r6, r7) -> r0 = new object or 0, r3 = element, r5 = parent */
Next battle_spawnType4Obj2FLinked_80E3B50(void) {
    u32 parent = R5;
    u32 element = R2;
    R0 = (u32)(uintptr_t)spawn_linked_object_sub_80E3B50(G(BattleObject, parent), element, R1, R3, R4, R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}
