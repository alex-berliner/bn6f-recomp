/*
 * battle/objects/air_spin.c
 * The AirSpin top, and an object with HP that flashes when hit.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── airspinObject_80D88E0 ── */
u32 airspin_init(BattleObject *object_addr);
void airspin_update_airspinObject_update_80D8988(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
u32 battle_time_stop_flag(void);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* AirSpin object tick: run the handler of the object's state (init / update / destroy),
 * then refresh the sprite unless time is stopped. */
static void airspin_tick(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        airspin_init(object);
        break;
    case CUR_STATE_UPDATE:
        airspin_update_airspinObject_update_80D8988(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }

    if (battle_time_stop_flag() == 0) {
        /* the pass-through values of the sprite update are not used by the caller */
        update_object_sprite_frame(object, 0, 0, 0);
    }
}

/* airspinObject_80D88E0(r4, r5, r6, r7, r8, r10) -> r5, r8, r9, r10, r11, r12 */
Next airspinObject_80D88E0(void) {
    u32 object_address = R5, saved_r4 = R4;
    airspin_tick(G(BattleObject, R5));
    R5 = object_address;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── airspinObject_init_80D8908 ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);
SpriteCollisionInit init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(u32 packed_anim,
                                                                                          u32 packed_collision,
                                                                                          BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void airspin_update_airspinObject_update_80D8988(BattleObject *object);

enum {
    PANEL_FLAG_SPIN_ALLOWED = 0x10,       /* the panel must have this flag */
    PANEL_FLAGS_SPIN_BLOCKED = 0x3800000, /* and none of these */
    FIZZLE_HEIGHT_OFFSET = 0x10 << 16,    /* 16.0 (16.16) above the object */
    FIZZLE_EFFECT_PARAMS = 0x14,
    AIRSPIN_SPRITE_ANIM = 0xC41,   /* packed sprite and animation */
    AIRSPIN_COLLISION = 0xE0F0300, /* packed collision setup */
    AIRSPIN_SPEED_X = 0x40000,     /* 4.0 (16.16) per frame */
    AIRSPIN_HP = 400,
    AIRSPIN_SOUND = 0x120
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_airspinObject_init_80D8908(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_airspinObject_init_80D8908(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
/* generated wrapper: clearEntryOfBattleStateBattleObjectList_800F656 calls its typed function clear_battle_object_list directly (C values, no guest registers) */
static inline void call_clearEntryOfBattleStateBattleObjectList_800F656_airspinObject_init_80D8908(u32 object) {
    u32 count;
    u32 lastEntry;
    clear_battle_object_list(object, &count, &lastEntry);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_airspinObject_init_80D8908(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 advance_one_panel_battle_stepToFrontPanel_80D8BBC(BattleObject *object);
/* generated wrapper: battle_stepToFrontPanel_80D8BBC calls its typed function advance_one_panel_battle_stepToFrontPanel_80D8BBC directly (C values, no guest registers) */
static inline u32 call_battle_stepToFrontPanel_80D8BBC(BattleObject *object) {
    return advance_one_panel_battle_stepToFrontPanel_80D8BBC(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_airspinObject_init_80D8908(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

/* airspinObject_init_80D8908: 080D8908-080D8986
 * Places the airspin object on its panel. If the panel allows it, the spin starts;
 * otherwise a fizzle effect is spawned and the object is freed. */

/* Blocked panel: spawn the fizzle effect at the stored position, then remove the object.
 * Returns the object's address. */
static u32 airspin_despawn(BattleObject *object) {
    /* Positions are full 32-bit (16.16) words. */
    u32 x = *(u32 *)&object->X;
    u32 y = *(u32 *)&object->YFraction;
    u32 height = *(u32 *)&object->Z + FIZZLE_HEIGHT_OFFSET;
    spawn_effect_object_0(x, y, height, FIZZLE_EFFECT_PARAMS);
    call_clearEntryOfBattleStateBattleObjectList_800F656_airspinObject_init_80D8908((uintptr_t)object);
    release_battle_object_memory(object);
    return (uintptr_t)object;
}

/* Usable panel: initialize the sprite and collision, then start the airspin and run its
 * first update. The three carried words are handed on to that update.
 * Returns the object's address. */
static u32 airspin_activate(BattleObject *object) {
    init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(AIRSPIN_SPRITE_ANIM, AIRSPIN_COLLISION,
                                                                          object);
    (object)->Flags |= OBJECT_FLAG_VISIBLE;

    /* Horizontal speed in the facing direction. */
    u32 direction = call_object_getFrontDirection_airspinObject_init_80D8908(object);
    object->XVelocity = direction * AIRSPIN_SPEED_X;
    object->Timer2 = BATTLE_OBJ_TIMER2_START_STEP;
    object->NameID = BATTLE_OBJECT_NAME_ID_AIRSPIN;
    object->HP = AIRSPIN_HP;
    object->MaxHP = AIRSPIN_HP;

    u32 sound_param = call_battle_stepToFrontPanel_80D8BBC(object);
    u32 palette = object->Param1 << 2;
    call_sprite_setPalette_airspinObject_init_80D8908(palette, (ObjectHeader *)object);

    /* The sound effect takes the value the front-panel step left behind. */
    play_sound_effect(AIRSPIN_SOUND, sound_param);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    airspin_update_airspinObject_update_80D8988(object);
    return (uintptr_t)object;
}

u32 airspin_init(BattleObject *object) {
    call_object_setCoordinatesFromPanels_airspinObject_init_80D8908(object);
    *(u32 *)&object->Z = 0; /* clear the whole 32-bit height */

    u32 panel = call_object_getPanelParameters_airspinObject_init_80D8908(object->PanelX, object->PanelY);
    if ((panel & PANEL_FLAG_SPIN_ALLOWED) != 0 && (panel & PANEL_FLAGS_SPIN_BLOCKED) == 0) {
        return airspin_activate(object);
    }
    return airspin_despawn(object);
}

Next airspinObject_init_80D8908(void) {
    u32 saved_r4 = R4;  /* r4 is preserved across the call */
    u32 return_lr = LR; /* lr is clobbered by the calls below */
    u32 object = airspin_init(G(BattleObject, R5));
    R5 = object;
    R4 = saved_r4;
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── airspinObject_update_80D8988 ── */
CollisionPanelsResult update_slide_movement(BattleObject *obj);
u32 phase_wait_then_advance(BattleObject *obj, BattleObject *obj_addr);
void repeat_action_phase(BattleObject *obj);
void timed_self_destruct_tick(BattleObject *obj, u32 *teardown_value);
u32 run_object_destroy_sub_80D8B52(BattleObject *obj);
DispatchDestroyResult dispatch_destroy_events(BattleObject *object);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 check_current_panel_solid(BattleObject *obj);
u32 get_object_flags2(BattleObject *object);
u32 battle_time_stop_flag(void);

enum {
    AIRSPIN_STOPPING_HITS = 0x0F800002, /* collision flags that destroy it */
    AIRSPIN_COUNTED_HIT = 0x800,        /* collision flag of a hit that Param2 counts */
    AIRSPIN_COUNTED_PANEL_HIT = 0x20,   /* a bit of HitSecondaryElements for the same */
    AIRSPIN_FORCED_END = 0x8000,        /* bit of the object's second flags that starts its last action */
    AIRSPIN_BREAK_EFFECT = 0,           /* effect parameters */
    AIRSPIN_FALL_EFFECT = 0x14,
};

/* CurAction values (byte offsets into the handler table) */
enum { AIRSPIN_SLIDE = 0, AIRSPIN_WAIT = 4, AIRSPIN_REPEAT = 8, AIRSPIN_RUN_OUT = 0xC, AIRSPIN_END = 0x10 };

/* Runs the handler of the current action and returns what it leaves as collision flags. Only the last action
 * runs during time stop, and only time stop keeps the flags. */
static u32 run_airspin_action(BattleObject *airspin) {
    u32 unused_detail;

    switch (airspin->CurAction) {
    case AIRSPIN_SLIDE:
        update_slide_movement(airspin);
        return 0;
    case AIRSPIN_WAIT:
        phase_wait_then_advance(airspin, airspin);
        return 0;
    case AIRSPIN_REPEAT:
        repeat_action_phase(airspin);
        return 0;
    case AIRSPIN_RUN_OUT:
        timed_self_destruct_tick(airspin, &unused_detail);
        return 0;
    case AIRSPIN_END:
        return run_object_destroy_sub_80D8B52(airspin);
    default: /* past the handler table */
        return 0;
    }
}

static void destroy_airspin(BattleObject *airspin) {
    dispatch_destroy_events(airspin);
    u32 unused_count, unused_entry;
    clear_battle_object_list((uintptr_t)airspin, &unused_count, &unused_entry);
    clear_collision_region_object_clearCollisionRegion(airspin);
    airspin->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    present_collision_data(airspin);
}

/* Per-frame update of an AirSpin: apply the hits it took and run its current action. It breaks when its HP
 * run out or after a stopping hit, and goes with another effect when its panel has no floor. */
void airspin_update_airspinObject_update_80D8988(BattleObject *airspin) {
    remove_collision_data_object_removeCollisionData(airspin);

    CollisionData *collision = airspin->CollisionDataPtr;
    if ((s32)basic_handle_battle_object_damage(0, 0, airspin).result < 0 ||
        (collision->FlagsFromCollision & AIRSPIN_STOPPING_HITS) != 0) {
        spawn_effect_object_0(airspin->XCoord, airspin->YCoord, airspin->ZCoord, AIRSPIN_BREAK_EFFECT);
        play_sound_effect(SOUND_HIT_BOMB_1, 0);
        destroy_airspin(airspin);
        return;
    }
    if ((collision->FlagsFromCollision & AIRSPIN_COUNTED_HIT) != 0 ||
        (collision->HitSecondaryElements & AIRSPIN_COUNTED_PANEL_HIT) != 0) {
        airspin->Param2++;
    }
    if (check_current_panel_solid(airspin) == 0) {
        spawn_effect_object_0(airspin->XCoord, airspin->YCoord, airspin->ZCoord, AIRSPIN_FALL_EFFECT);
        destroy_airspin(airspin);
        return;
    }

    if ((get_object_flags2(airspin) & AIRSPIN_FORCED_END) != 0 && airspin->CurAction != AIRSPIN_END) {
        airspin->CurAction = AIRSPIN_END;
        airspin->CurPhaseAndPhaseInitialized = 0;
        run_airspin_action(airspin);
    } else if (battle_time_stop_flag() == 0) {
        run_airspin_action(airspin);
    }
    present_collision_data(airspin);
}

/* airspinObject_update_80D8988(r5 = battle object) */
Next airspinObject_update_80D8988(void) {
    u32 saved_r4 = R4;
    airspin_update_airspinObject_update_80D8988(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_updateSlideMovement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_canSlideOntoPanel_typed(u32 object, u32 panelType);
/* generated wrapper: object_canSlideOntoPanel calls its typed function object_canSlideOntoPanel_typed directly (C values, no guest registers) */
static inline u32 call_object_canSlideOntoPanel(u32 object, u32 panelType) {
    return object_canSlideOntoPanel_typed(object, panelType);
}

u32 is_value_in_range(s32 value, s32 bound_a, s32 bound_b);
/* generated wrapper: IsR2BetweenR0AndR1 calls its typed function is_value_in_range directly (C values, no guest registers) */
static inline u32 call_IsR2BetweenR0AndR1_object_updateSlideMovement(u32 r0, u32 r1, u32 r2) {
    return is_value_in_range((s32)r2, (s32)r0, (s32)r1);
}

void step_to_front_panel(BattleObject *object);
/* generated wrapper: battle_stepToFrontPanel_80D8BBC calls its typed function step_to_front_panel directly (C values, no guest registers) */
static inline void call_sub_80D8BBC(BattleObject *object) {
    step_to_front_panel(object);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_updateSlideMovement(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

PanelXY_convertBattleObjectXYToPanelXY_800E24C convert_battle_object_to_panel_xy(const BattleObject *obj);
typedef struct {
    u32 panel_x;
    u32 panel_y;
} call_convertBattleObjectXYToPanelXY_800E24C_result_object_updateSlideMovement;
/* generated wrapper: convertBattleObjectXYToPanelXY_800E24C calls its typed function convert_battle_object_to_panel_xy directly (C values, no guest registers) */
static inline call_convertBattleObjectXYToPanelXY_800E24C_result_object_updateSlideMovement
call_convertBattleObjectXYToPanelXY_800E24C_object_updateSlideMovement(BattleObject *obj) {
    PanelXY_convertBattleObjectXYToPanelXY_800E24C result = convert_battle_object_to_panel_xy(obj);
    return (call_convertBattleObjectXYToPanelXY_800E24C_result_object_updateSlideMovement){result.panel_x,
                                                                                           result.panel_y};
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_object_updateSlideMovement(BattleObject *obj) {
    set_panels_from_object(obj);
}

/* Finish the slide: snap to the panel coordinates, update collision, reset the phase. */
static CollisionPanelsResult finish_slide(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_object_updateSlideMovement(obj);
    CollisionPanelsResult panels = update_collision_panels_object_updateCollisionPanels(obj);
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;

    return panels;
}

/* Commit the new X position, recompute the panels, refresh collision. */
static CollisionPanelsResult commit_slide(BattleObject *obj, u32 targetX) {
    obj->XCoord = targetX;
    call_object_setPanelsFromCoordinates_object_updateSlideMovement(obj);
    return update_collision_panels_object_updateCollisionPanels(obj);
}

/* Advance a sliding battle object by one frame. */
CollisionPanelsResult update_slide_movement(BattleObject *obj) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* Lazily mark the slide phase as initialized. */
    if (!obj->PhaseInitialized) {
        u32 futX = obj->FuturePanelX;
        u32 futY = obj->FuturePanelY;
        if (!call_object_canSlideOntoPanel(futX, futY)) {
            panels = finish_slide(obj);
            return panels;
        }
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Predict the next X position. */
    u32 targetX = obj->XVelocity + obj->XCoord;

    /* If the object is sliding across a panel boundary… */
    if (call_IsR2BetweenR0AndR1_object_updateSlideMovement(targetX, obj->XCoord, obj->ExtraWord60)) {
        call_sub_80D8BBC(obj);

        u32 futX = obj->FuturePanelX;
        u32 futY = obj->FuturePanelY;
        if (!call_object_canSlideOntoPanel(futX, futY)) {
            panels = finish_slide(obj);
            return panels;
        }

        /* Decrement the slide timer; stop when it expires. */
        s32 timer = obj->Timer2 - 1;
        obj->Timer2 = timer;
        if (timer <= 0) {
            panels = finish_slide(obj);
            return panels;
        }
    }

    /* Map the object's position to panel coordinates and decide whether it
     * has reached a new panel. */
    call_convertBattleObjectXYToPanelXY_800E24C_result_object_updateSlideMovement conv =
        call_convertBattleObjectXYToPanelXY_800E24C_object_updateSlideMovement(obj);
    u32 panelX = conv.panel_x;

    if (call_object_canSlideOntoPanel(conv.panel_x, conv.panel_y) && obj->PanelX != panelX) {
        panels = finish_slide(obj);
        return panels;
    }

    panels = commit_slide(obj, targetX);

    return panels;
}

/* object_updateSlideMovement (0x080d8a3c) */
Next object_updateSlideMovement(void) {
    u32 return_addr = LR;
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    CollisionPanelsResult panels = update_slide_movement(G(BattleObject, R5));
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R4 = saved_r4;
    R6 = saved_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_phaseWaitThenAdvance ── */
/* Set the object's extra-variable counter (callee; takes the object address). */
void set_object_extra_count(BattleObject *object);

/* Frames to wait before advancing; written to the timer on first entry. */
#define PHASE_WAIT_FRAMES 0xF
/* Value written to PhaseInitialized once the wait has been set up. */
/* Action the object switches to when the wait ends. */
#define ACTION_AFTER_WAIT 8

/* Counts the object's wait timer down once per call. When it runs out, runs the
 * end-of-wait setup and moves the object to its next action. The first call sets up the wait.
 * Returns the object's address unchanged. */
u32 phase_wait_then_advance(BattleObject *obj, BattleObject *obj_addr) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = PHASE_WAIT_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* The timer is read as an unsigned 16-bit value, decremented, and tested as a
     * signed value. The wait continues only while the result is still positive. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return (uintptr_t)obj_addr;
    }

    set_object_extra_count(obj_addr);
    obj->CurAction = ACTION_AFTER_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
    return (uintptr_t)obj_addr;
}

/* battle_phaseWaitThenAdvance: r5 -> r5 (the object address is returned unchanged) */
Next battle_phaseWaitThenAdvance(void) {
    R5 = phase_wait_then_advance(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_repeatActionPhase ── */
void spawn_panel_element_effect(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    REPEAT_SOUND_EFFECT = 0xC7, /* sound played with each repeat of the panel effect */
};

/* battle_repeatActionPhase — run one "repeat" phase of a battle object's action.
 *
 * On the first tick the phase is initialized (animation 1, timer 0). The phase
 * timer then counts down every tick; when it reaches zero it is reloaded from
 * the object's extra vars, the panel effect and the sound play again, and the
 * repeat counter in Param2 is decremented. Once the counter is used up, the
 * object advances to the wait-timer action with phase 0.
 *
 * Returns the panel effect spawn's result on a tick that spawns it, otherwise
 * the result passed in.
 */
void repeat_action_phase(BattleObject *obj) {
    /* First entry into this phase: set up animation and start the timer. */
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = 1;
        obj->Timer = 0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Tick the phase timer; while time remains, done for this frame. */
    u32 timer = (u32)obj->Timer - 1;
    obj->Timer = timer;
    if ((s32)timer > 0) {
        return;
    }

    /* Timer expired: reload it and replay the panel effect and sound. */
    obj->Timer = obj->ExtraWord64;
    spawn_panel_element_effect(obj);
    /* The spawn's typed result carries no sound parameter, so none is given. */
    play_sound_effect(REPEAT_SOUND_EFFECT, 0);

    /* Count down the number of repeats; keep repeating while any remain. */
    u32 repeats = (u32)obj->Param2 - 1;
    obj->Param2 = repeats;
    if ((s32)repeats > 0) {
        return;
    }

    /* Repeats exhausted: move on to the next action with phase 0. */
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_repeatActionPhase(r5 = battle object) */
Next battle_repeatActionPhase(void) {
    repeat_action_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_timedSelfDestructState ── */
/*
 * battle_timedSelfDestructState (0x080D8B18) — per-tick state handler for a
 * battle object that blows itself up after a short fuse.
 *
 * On the first tick of the state the object's current animation is blanked, an
 * effect is spawned at the object's coordinates and the fuse is lit. Every tick
 * then counts the fuse down; while it is still positive the tick ends there.
 * When it runs out the object is torn down: its destroy events are dispatched,
 * its entry is dropped from the battle-state object list, its collision region
 * is cleared, and it enters the CUR_STATE_DESTROY state.
 */

enum {
    SELF_DESTRUCT_EFFECT_PARAMS = 0x14 /* parameter word of the spawned effect object */
};

SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* teardown_value is written only when the object is torn down: it receives the
 * 0 that clearing the collision region leaves for the caller. */
void timed_self_destruct_tick(BattleObject *obj, u32 *teardown_value) {
    if (obj->PhaseInitialized == 0) {
        /* First tick of the state: blank the animation, spawn the effect and light the fuse. */
        obj->CurAnim = 0;

        *teardown_value =
            spawn_effect_object_0_report(obj->XCoord, obj->YCoord, obj->ZCoord, SELF_DESTRUCT_EFFECT_PARAMS)
                .list_head_or_slot_map;

        obj->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count the fuse down; a still-burning fuse ends the tick here. */
    s32 fuse = obj->Timer - 1;
    obj->Timer = fuse;
    if (fuse > 0) {
        return;
    }

    /* Fuse burnt out: tear the object down and mark it destroyed. */
    u32 list_count, list_last_entry;
    dispatch_destroy_events(obj);
    clear_battle_object_list((uintptr_t)obj, &list_count, &list_last_entry);
    clear_collision_region_object_clearCollisionRegion(obj);
    *teardown_value = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next battle_timedSelfDestructState(void) {
    u32 saved = R4;
    u32 object = R5;
    timed_self_destruct_tick(G(BattleObject, R5), &R1);
    R4 = saved;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── airspinObject_destroy_80D8B52 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_object_flags2(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_sub_80D8B52(BattleObject *object) {
    return get_object_flags2(object);
}

void build_spawn_attrs_from_object(u32 attrs, BattleObject *object);
/* generated wrapper: battle_buildSpawnAttrsFromObject calls its typed function build_spawn_attrs_from_object directly (C values, no guest registers) */
static inline void call_battle_buildSpawnAttrsFromObject_sub_80D8B52(u32 attrs, BattleObject *object) {
    build_spawn_attrs_from_object(attrs, object);
}

BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
/* generated wrapper: battle_dispatchDestroyEvents_802EF5C calls its typed function dispatch_destroy_events directly (C values, no guest registers) */
static inline void call_battle_dispatchDestroyEvents_802EF5C_sub_80D8B52(u32 dispatch_state) {
    dispatch_destroy_events(G(BattleObject, dispatch_state));
}

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* airspinObject_destroy_80D8B52: destroy a battle object once its destroy-blink has finished. */

#define DESTROY_EFFECT_KIND             0x14
#define DESTROY_EFFECT_NUDGE            (0xCu << 16)
#define DESTROY_SPAWN_ATTRS_sub_80D8B52 0xC

enum {
    DESTROY_WITHOUT_BLINK_FLAGS2 = 0x300000, /* object flags2 bits that skip the blink */
    DESTROY_BLINK_RUNNING_sub_80D8B52 = 0,
    DESTROY_BLINK_EXPIRED = 1
};

/* Spawns the destroy effect at the object's position, with the third
 * coordinate nudged up by DESTROY_EFFECT_NUDGE. */
static void spawn_destroy_effect_sub_80D8B52(BattleObject *obj) {
    u32 posX = obj->XCoord;
    u32 posY = obj->YCoord;
    u32 posZ = obj->ZCoord + DESTROY_EFFECT_NUDGE;
    spawn_effect_object_0(posX, posY, posZ, DESTROY_EFFECT_KIND);
}

/* Returns the blink step's flag mask while the object is still blinking, else 0. */
u32 run_object_destroy_sub_80D8B52(BattleObject *obj) {
    u32 flags = call_object_getFlag2_sub_80D8B52(obj);
    u32 listCount;
    u32 listLastEntry;

    if ((flags & DESTROY_WITHOUT_BLINK_FLAGS2) != 0) {
        /* Flagged objects use the spawn-attributes path instead of blinking. */
        call_battle_buildSpawnAttrsFromObject_sub_80D8B52(DESTROY_SPAWN_ATTRS_sub_80D8B52, obj);
    } else {
        BlinkResult_battle_objectDestroyBlinkStep blink = destroy_blink_step(flags, obj);

        if (blink.state == DESTROY_BLINK_RUNNING_sub_80D8B52) {
            /* Still blinking: nothing to do yet. */
            return blink.mask;
        }
        if (blink.state != DESTROY_BLINK_EXPIRED) {
            spawn_destroy_effect_sub_80D8B52(obj);
        }
    }

    /* Finish the destroy: notify listeners, drop the list entry and the
     * collision region, then mark the object as destroyed. */
    call_battle_dispatchDestroyEvents_802EF5C_sub_80D8B52((uintptr_t)obj);
    clear_battle_object_list((uintptr_t)obj, &listCount, &listLastEntry);
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

Next airspinObject_destroy_80D8B52(void) {
    /* The original pushes and pops r4; the callees can clobber r4 and r5, so restore them. */
    u32 savedR4 = R4;
    u32 object = R5;
    R1 = run_object_destroy_sub_80D8B52(G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject9BHeader10 ── */
enum {
    FIELD_OBJECT_SPAWN_INDEX = 0x9B,                        /* type-3 object that this function spawns */
    FIELD_OBJECT_SLOT_TYPE_battle_spawnObject9BHeader10 = 1 /* slot kind in the per-alliance object list */
};

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);

/* battle_spawnObject9BHeader10 (080D8B96): spawn object type 0x9B. If the spawn
 * returned null, the caller's panel X and element are handed back unchanged.
 * Otherwise initialize the object, let it update during time stop, and register
 * it as a field battle object for its alliance. */
SpawnInitResult_battle_spawnObject9BHeader10 spawn_object_9b_header10(u32 panel_x, u32 panel_y, u32 element,
                                                                      u32 spawn_z, u32 spawn_params,
                                                                      BattleObject *related_object,
                                                                      u32 damage_counter_disabler) {
    BattleObject *object = spawn_type3(FIELD_OBJECT_SPAWN_INDEX, panel_y, element, spawn_z, spawn_params).object;

    if (object == NULL) { /* spawn failed */
        return (SpawnInitResult_battle_spawnObject9BHeader10){panel_x, element};
    }

    basic_battle_object_initialize(object, panel_x, panel_y, element, related_object, damage_counter_disabler);

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    /* Register the object as a field battle object for its alliance. */
    struct BattleSlotResult slot =
        place_battle_object(object, object->Alliance, FIELD_OBJECT_SLOT_TYPE_battle_spawnObject9BHeader10);

    return (SpawnInitResult_battle_spawnObject9BHeader10){slot.address, slot.spare_value};
}

Next battle_spawnObject9BHeader10(void) {
    u32 saved_r5 = R5; /* the original pushes and pops it */
    SpawnInitResult_battle_spawnObject9BHeader10 res =
        spawn_object_9b_header10(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = res.field_address;
    R3 = res.element_or_slot_value;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_stepToFrontPanel_80D8BBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80D8BBC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);

/* Advance the object one panel in its facing direction: compute the next panel
 * X/Y, store them as the future coordinates, look up the pixel coordinates
 * for that panel, and stash the X pixel value in ExtraVars.
 * Returns the screen Y origin that the coordinate lookup added to the row offset. */
u32 advance_one_panel_battle_stepToFrontPanel_80D8BBC(BattleObject *object) {
    u32 facing = call_object_getFrontDirection_sub_80D8BBC(object);

    u32 futureX = facing + object->PanelX;
    u32 futureY = object->PanelY;

    object->FuturePanelX = futureX;
    object->FuturePanelY = futureY;

    PanelPos_object_getCoordinatesForPanels pixelPos = panel_to_screen_coords(futureX, futureY);
    object->ExtraWord60 = pixelPos.x;

    return pixelPos.y - pixelPos.yOffset;
}

void step_to_front_panel(BattleObject *object) {
    advance_one_panel_battle_stepToFrontPanel_80D8BBC(object);
}

/* battle_stepToFrontPanel_80D8BBC(r5 = object) -> r2 (the panel Y origin, as the coordinate lookup leaves it) */
Next battle_stepToFrontPanel_80D8BBC(void) {
    R2 = advance_one_panel_battle_stepToFrontPanel_80D8BBC(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelElementEffect ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_ELEMENT_REGION_PARAMS = 0x1205FF10,
    PANEL_ELEMENT_REGION_COLORS = 1,
    PANEL_ELEMENT_EFFECT = 0x43, /* effect parameter, with the side in the next byte */
    PANEL_ELEMENT_EFFECT_PARAM3 = 2
};

/* Hits the panel of the object with its element and shows an effect there. */
void spawn_panel_element_effect(BattleObject *object) {
    spawn_collision_region_impl(object->PanelX, object->PanelY, object->Element, 0, PANEL_ELEMENT_REGION_PARAMS, object,
                                object->DamageAndStaminaDamageCounterDisabler, PANEL_ELEMENT_REGION_COLORS);

    BattleObject *effect = spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord,
                                                 PANEL_ELEMENT_EFFECT | object->Alliance << 8);
    if (effect != NULL) {
        effect->Param3 += PANEL_ELEMENT_EFFECT_PARAM3;
    }
}

/* battle_spawnPanelElementEffect(r5 = battle object) */
Next battle_spawnPanelElementEffect(void) {
    spawn_panel_element_effect(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setObjectExtraVar1To10_80D8C06 ── */
enum { INITIAL_EXTRA_COUNT = 10 };

/* Initialize the battle object's extra counter. */
void set_object_extra_count(BattleObject *object) {
    object->ExtraWord64 = INITIAL_EXTRA_COUNT;
}

Next battle_setObjectExtraVar1To10_80D8C06(void) {
    set_object_extra_count(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_canSlideOntoPanel ── */
u32 get_panel_parameters(u32 object, u32 extra);

enum { PANEL_SLIDE_BLOCKING_MASK = 0x0F800000, PANEL_SLIDE_REQUIRED_FLAG = 0x10 };

/* Check whether the object can slide onto the panel it faces. */
u32 object_canSlideOntoPanel_typed(u32 object, u32 panelType) {
    u32 flags = get_panel_parameters(object, panelType);

    if (flags == 0) {
        return 0;
    }
    if (flags & PANEL_SLIDE_BLOCKING_MASK) {
        return 0;
    }
    if (!(flags & PANEL_SLIDE_REQUIRED_FLAG)) {
        return 0;
    }
    return 1;
}

Next object_canSlideOntoPanel(void) {
    R0 = object_canSlideOntoPanel_typed(R0, R1);
    RETURN_TO_CALLER();
}

/* ── t3_0x9c_80D8C5C ── */
/*
 * t3_0x9c_80D8C5C: Per-frame state dispatcher for a type-3 battle object. It runs one of three handlers chosen
 * by the object's current state: a custom handler, a generic frame update, or a generic destroy.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080D8C5C-080D8C7C THUMB, bn6f asm31.s:76823). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t3_0x9c_80D8C5C_typed) */
static Next L_t3_0x9c_80D8C5C(void) {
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
L_080D8C5C:;
    /* 080D8C5C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D8C5E: ldr r1, off_80D8C6C // =off_80D8C70 */
    r1 = A_off_80D8C70;
    /* 080D8C60: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080D8C62: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080D8C64: mov lr, pc */
    lr = 0x80D8C68;
    /* 080D8C66: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80D8C68, 0)) {
            RET_MISMATCH(0x80D8C68);
        }
    }
    /* 080D8C68: pop {pc} */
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
static u32 t3_0x9c_80D8C5C_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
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
    run(L_t3_0x9c_80D8C5C);
    LR = return_address;
    return R0;
}

/*
 * t3_0x9c_80D8C5C(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t3_0x9c_80D8C5C(void) {
    R0 = t3_0x9c_80D8C5C_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battleObject_initSpriteAndCollision_80D8C7C ── */
/*
 * battleObject_initSpriteAndCollision_80D8C7C: Proposed name: battleObject_initSpriteAndCollision_80D8C7C.
 * Initializes a type-3 battle object at spawn: loads its sprite and animation, places it on its panel, claims a
 * status list slot, creates and sets up its collision data, then moves the object to the update state. Frees
 * the object if collision data cannot be allocated.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080D8C7C-080D8CF0 THUMB, bn6f asm31.s:76843). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_initSpriteAndCollision_80D8C7C_typed) */
static Next L_battleObject_initSpriteAndCollision_80D8C7C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR;
L_080D8C7C:;
    /* 080D8C7C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D8C7E: mov r0, #0x80 */
    r0 = 0x80;
    /* 080D8C80: mov r1, #0x10 */
    r1 = 0x10;
    /* 080D8C82: mov r2, #0 */
    r2 = 0;
    /* 080D8C84: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5) LR = (u32)0x80D8C88 | 1u;
        CALL_LEAF(sprite_load, 0x80D8C88);
        SYNC_CHECK(0x80D8C88, R5);
        lr = LR;
        RET_ASSERT(0x80D8C88);
    }
    /* 080D8C88: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8C8C | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80D8C8C);
        SYNC_CHECK(0x80D8C8C, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80D8C8C);
    }
    /* 080D8C8C: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x80D8C90 | 1u;
        CALL_LEAF(sprite_noShadow, 0x80D8C90);
        SYNC_CHECK(0x80D8C90, R2, R5);
        lr = LR;
        RET_ASSERT(0x80D8C90);
    }
    /* 080D8C90: mov r0, #0 */
    r0 = 0;
    /* 080D8C92: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080D8C94: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 080D8C96: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5) LR = (u32)0x80D8C9A | 1u;
        CALL_LEAF(sprite_setAnimation, 0x80D8C9A);
        SYNC_CHECK(0x80D8C9A, R1, R2, R5);
        lr = LR;
        RET_ASSERT(0x80D8C9A);
    }
    /* 080D8C9A: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8C9E | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80D8C9E);
        SYNC_CHECK(0x80D8C9E, R5);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D8C9E);
    }
    /* 080D8C9E: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R3, R5) LR = (u32)0x80D8CA2 | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80D8CA2);
        SYNC_CHECK(0x80D8CA2, R3, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80D8CA2);
    }
    /* 080D8CA2: mov r0, #0 */
    r0 = 0;
    /* 080D8CA4: ldr r0, [r5,#oBattleObject_Z] */
    r0 = LD32(r5 + oBattleObject_Z);
    /* 080D8CA6: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D8CA8: mov r1, #2 */
    r1 = 2;
    /* 080D8CAA: orr r0, r1 */
    r0 = r0 | r1;
    /* 080D8CAC: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080D8CAE: mov r0, #0 */
    r0 = 0;
    /* 080D8CB0: strb r0, [r5,#oBattleObject_Element] */
    ST8(r5 + oBattleObject_Element, r0);
    /* 080D8CB2: mov r0, #0xcd */
    r0 = 0xCD;
    /* 080D8CB4: strh r0, [r5,#oBattleObject_NameID] */
    ST16(r5 + oBattleObject_NameID, r0);
    /* 080D8CB6: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R3, R5) LR = (u32)0x80D8CBA | 1u;
        CALL_LEAF(object_getFlip, 0x80D8CBA);
        SYNC_CHECK(0x80D8CBA, R2, R3, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D8CBA);
    }
    /* 080D8CBA: bl sprite_setFlip */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8CBE | 1u;
        CALL_LEAF(sprite_setFlip, 0x80D8CBE);
        SYNC_CHECK(0x80D8CBE, R5);
        lr = LR;
        RET_ASSERT(0x80D8CBE);
    }
    /* 080D8CBE: mov r0, #0 */
    r0 = 0;
    /* 080D8CC0: mov r1, #0 */
    r1 = 0;
    /* 080D8CC2: bl battle_statusListClaimSlot_801DC7C */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80D8CC6 | 1u;
        CALL_LEAF(battle_statusListClaimSlot_801DC7C, 0x80D8CC6);
        SYNC_CHECK(0x80D8CC6, R5);
        lr = LR;
        RET_ASSERT(0x80D8CC6);
    }
    /* 080D8CC6: bl object_createCollisionData */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8CCA | 1u;
        CALL_LEAF(object_createCollisionData, 0x80D8CCA);
        SYNC_CHECK(0x80D8CCA, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D8CCA);
    }
    /* 080D8CCA: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080D8CD4;
    }
    /* 080D8CCC: bne loc_80D8CD4 */
    /* 080D8CCE: bl object_freeMemory */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8CD2 | 1u;
        CALL_LEAF(object_freeMemory, 0x80D8CD2);
        SYNC_CHECK(0x80D8CD2, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D8CD2);
    }
    /* 080D8CD2: b locret_80D8CEE */
    goto L_080D8CEE;
L_080D8CD4:;
    /* 080D8CD4: mov r1, #0x29 */
    r1 = 0x29;
    /* 080D8CD6: mov r2, #0x14 */
    r2 = 0x14;
    /* 080D8CD8: mov r3, #3 */
    r3 = 3;
    /* 080D8CDA: bl object_setupCollisionData */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R5) LR = (u32)0x80D8CDE | 1u;
        CALL_LEAF(object_setupCollisionData, 0x80D8CDE);
        SYNC_CHECK(0x80D8CDE, R5);
        r1 = R1;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D8CDE);
    }
    /* 080D8CDE: bl object_presentCollisionData */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8CE2 | 1u;
        CALL_LEAF(object_presentCollisionData, 0x80D8CE2);
        SYNC_CHECK(0x80D8CE2, R5);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D8CE2);
    }
    /* 080D8CE2: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    /* 080D8CE4: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080D8CE6: mov r0, #0 */
    r0 = 0;
    /* 080D8CE8: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
    /* 080D8CEA: bl object_updateFrame */
    {
        LR = (u32)0x80D8CEE | 1u;
        CALL_LEAF(object_updateFrame, 0x80D8CEE);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80D8CEE);
    }
L_080D8CEE:;
    /* 080D8CEE: pop {pc} */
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
static u32 battleObject_initSpriteAndCollision_80D8C7C_typed(u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11,
                                                             u32 a12) {
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_battleObject_initSpriteAndCollision_80D8C7C);
    LR = return_address;
    return R0;
}

/*
 * battleObject_initSpriteAndCollision_80D8C7C(r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11,
 * r12 = a12) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battleObject_initSpriteAndCollision_80D8C7C(void) {
    R0 = battleObject_initSpriteAndCollision_80D8C7C_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── object_updateFrame ── */
/*
 * object_updateFrame: Per-frame update for a battle object: returns early (nullsub_10) if battle flag bit 0 is
 * clear; clears bit 0x02 and sets bit 0x04 of oObjectHeader_Flags, drops collision data, then if object_applyDamageAndFlash_80D8D7E(0)
 * >= 0 dispatches the CurAction jump table slot, object_updateSprite and object_presentCollisionData; otherwise
 * plays sound 0x6F, calls battle_endBattleForAlliance, clears collision region, and writes CUR_STATE_DESTROY.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080D8CF0-080D8D58 THUMB, bn6f asm31.s:76897). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_updateFrame_typed) */
static Next L_object_updateFrame(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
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
L_080D8CF0:;
    /* 080D8CF0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D8CF2: bl battle_getFlags */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8CF6 | 1u;
        CALL_LEAF(battle_getFlags, 0x80D8CF6);
        SYNC_CHECK(0x80D8CF6, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D8CF6);
    }
    /* 080D8CF6: mov r1, #1 */
    r1 = 1;
    /* 080D8CF8: tst r0, r1 */
    nz = r0 & r1;
    /* 080D8CFA: bne loc_80D8D02 */
    if (COND_NE) {
        goto L_080D8D02;
    }
    /* 080D8CFC: bl nullsub_10 */
    {
        SYNC_SNAP(R0, R1, R5) LR = (u32)0x80D8D00 | 1u;
        CALL_LEAF(nullsub_10, 0x80D8D00);
        SYNC_CHECK(0x80D8D00, R0, R1, R5);
        lr = LR;
        RET_ASSERT(0x80D8D00);
    }
    /* 080D8D00: b locret_80D8D4C */
    goto L_080D8D4C;
L_080D8D02:;
    /* 080D8D02: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D8D04: mov r1, #4 */
    r1 = 4;
    /* 080D8D06: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080D8D08: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080D8D0A: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D8D0C: mov r1, #2 */
    r1 = 2;
    /* 080D8D0E: orr r0, r1 */
    r0 = r0 | r1;
    /* 080D8D10: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080D8D12: bl object_removeCollisionData */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8D16 | 1u;
        CALL_LEAF(object_removeCollisionData, 0x80D8D16);
        SYNC_CHECK(0x80D8D16, R5);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8D16);
    }
    /* 080D8D16: bl battle_isBattleOver */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8D1A | 1u;
        CALL_LEAF(battle_isBattleOver, 0x80D8D1A);
        SYNC_CHECK(0x80D8D1A, R5);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x80D8D1A);
    }
    /* 080D8D1A: bne loc_80D8D26 */
    if (COND_NE) {
        goto L_080D8D26;
    }
    /* 080D8D1C: mov r0, #0 */
    r0 = 0;
    /* 080D8D1E: bl object_applyDamageAndFlash_80D8D7E */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80D8D22 | 1u;
        CALL_LEAF(object_applyDamageAndFlash_80D8D7E, 0x80D8D22);
        SYNC_CHECK(0x80D8D22, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8D22);
    }
    /* 080D8D22: tst r0, r0 */
    nz = r0 & r0;
    /* 080D8D24: blt loc_80D8D3A */
    if (COND_LT) {
        goto L_080D8D3A;
    }
L_080D8D26:;
    /* 080D8D26: ldr r1, off_80D8D50 // =off_80D8D54 */
    r1 = A_off_80D8D54;
    /* 080D8D28: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080D8D2A: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080D8D2C: mov lr, pc */
    lr = 0x80D8D30;
    /* 080D8D2E: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        cpu.nz = nz;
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
        if (__builtin_expect(cpu.ret != (u32)0x80D8D30, 0)) {
            RET_MISMATCH(0x80D8D30);
        }
    }
    /* 080D8D30: bl object_updateSprite */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8D34 | 1u;
        CALL_LEAF(object_updateSprite, 0x80D8D34);
        SYNC_CHECK(0x80D8D34, R5);
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8D34);
    }
    /* 080D8D34: bl object_presentCollisionData */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8D38 | 1u;
        CALL_LEAF(object_presentCollisionData, 0x80D8D38);
        SYNC_CHECK(0x80D8D38, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8D38);
    }
    /* 080D8D38: b locret_80D8D4C */
    goto L_080D8D4C;
L_080D8D3A:;
    /* 080D8D3A: mov r0, #0x6f */
    r0 = 0x6F;
    /* 080D8D3C: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x80D8D40 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80D8D40);
        SYNC_CHECK(0x80D8D40, R1, R5);
        lr = LR;
        RET_ASSERT(0x80D8D40);
    }
    /* 080D8D40: bl battle_endBattleForAlliance */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8D44 | 1u;
        CALL_LEAF(battle_endBattleForAlliance, 0x80D8D44);
        SYNC_CHECK(0x80D8D44, R5);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8D44);
    }
    /* 080D8D44: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8D48 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80D8D48);
        SYNC_CHECK(0x80D8D48, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80D8D48);
    }
    /* 080D8D48: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080D8D4A: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080D8D4C:;
    /* 080D8D4C: pop {pc} */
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
static u32 object_updateFrame_typed(u32 a4, u32 pointer, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12) {
    R4 = a4;
    R5 = pointer;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_object_updateFrame);
    LR = return_address;
    return R0;
}

/*
 * object_updateFrame(r4 = a4, r5 = pointer, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> r0.
 * The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_updateFrame(void) {
    R0 = object_updateFrame_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── nullsub_97 ── */
/*
 * nullsub_97: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080D8D58-080D8D5A THUMB, bn6f asm31.s:76949). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_97_typed) */
static Next L_nullsub_97(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_080D8D58:;
    /* 080D8D58: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_97_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_97);
    LR = return_address;
}

/*
 * nullsub_97() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_97(void) {
    nullsub_97_typed();
    return DONE;
}

/* ── battle_spawnType3Object9CWithHp_80D8D5A ── */
/*
 * battle_spawnType3Object9CWithHp_80D8D5A: Proposed name: battleObject_spawnAtPanelWithHp_80D8D5A. Spawns a type 3 battle object and sets
 * its panel position, HP, max HP and alliance, then marks it with flags 0x14.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080D8D5A-080D8D7E THUMB, bn6f asm31.s:76956). Contract: inputs r1 r2 r3 r4 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D8D5A_typed) */
static Next L_battle_spawnType3Object9CWithHp_80D8D5A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080D8D5A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D8D5C: push {r1-r5} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        ST32(a + 12, r4);
        ST32(a + 16, r5);
    }
    /* 080D8D5E: mov r0, #0x9c */
    r0 = 0x9C;
    /* 080D8D60: bl object_spawnType3 */
    {
        R0 = r0;
        SYNC_SNAP(R4) LR = (u32)0x80D8D64 | 1u;
        CALL_LEAF(object_spawnType3, 0x80D8D64);
        SYNC_CHECK(0x80D8D64, R4);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80D8D64);
    }
    /* 080D8D64: mov r0, r5 */
    r0 = ADDS(r5, 0);
    nz = r0;
    /* 080D8D66: pop {r1-r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r4 = LD32(a + 12);
        r5 = LD32(a + 16);
        SP = a + 20;
    }
    /* 080D8D68: beq locret_80D8D7C */
    if (COND_EQ) {
        goto L_080D8D7C;
    }
    /* 080D8D6A: strb r1, [r0,#oBattleObject_PanelX] */
    ST8(r0 + oBattleObject_PanelX, r1);
    /* 080D8D6C: strb r2, [r0,#oBattleObject_PanelY] */
    ST8(r0 + oBattleObject_PanelY, r2);
    /* 080D8D6E: strh r3, [r0,#oBattleObject_HP] */
    ST16(r0 + oBattleObject_HP, r3);
    /* 080D8D70: strh r3, [r0,#oBattleObject_MaxHP] */
    ST16(r0 + oBattleObject_MaxHP, r3);
    /* 080D8D72: strb r4, [r0,#oBattleObject_Alliance] */
    ST8(r0 + oBattleObject_Alliance, r4);
    /* 080D8D74: ldrb r1, [r0,#oObjectHeader_Flags] */
    r1 = LD8(r0);
    /* 080D8D76: mov r2, #0x14 */
    r2 = 0x14;
    /* 080D8D78: orr r1, r2 */
    r1 = r1 | r2;
    nz = r1;
    /* 080D8D7A: strb r1, [r0,#oObjectHeader_Flags] */
    ST8(r0, r1);
L_080D8D7C:;
    /* 080D8D7C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r4, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80D8D5A_typed(u32 a1, u32 a2, u32 a3, u32 a4) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    u32 return_address = LR;
    run(L_battle_spawnType3Object9CWithHp_80D8D5A);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnType3Object9CWithHp_80D8D5A(r1 = a1, r2 = a2, r3 = a3, r4 = a4) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_spawnType3Object9CWithHp_80D8D5A(void) {
    R0 = sub_80D8D5A_typed(R1, R2, R3, R4);
    return DONE;
}

/* ── object_applyDamageAndFlash_80D8D7E ── */
/*
 * object_applyDamageAndFlash_80D8D7E: Proposed name: battleObject_applyPanelDamageAndFlash_80D8D7E. Computes damage from the object's
 * panel and collision data, subtracts it from HP, and flashes the object white with a hit sound. It returns -1
 * when the object is defeated.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080D8D7E-080D8DEE THUMB, bn6f asm31.s:76980). Contract: inputs r0 r5 lr; outputs c v r0 r2 r3 r4 r5 r6 r7
 * r10.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D8D7E_typed) */
static Next L_object_applyDamageAndFlash_80D8D7E(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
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
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080D8D7E: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080D8D80: sub sp, sp, #0xc */
    SP = SP - 0xC;
    /* 080D8D82: str r0, [sp,#8] */
    ST32(SP + 8, r0);
    /* 080D8D84: mov r0, #0 */
    r0 = 0;
    /* 080D8D86: str r0, [sp,#4] */
    ST32(SP + 4, r0);
    /* 080D8D88: ldr r7, [r5,#oBattleObject_CollisionDataPtr] */
    r7 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080D8D8A: bl calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80D8D8E | 1u;
        CALL_LEAF(calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE, 0x80D8D8E);
        SYNC_CHECK(0x80D8D8E, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D8D8E);
    }
    /* 080D8D8E: mov r4, r0 */
    r4 = r0;
    /* 080D8D90: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080D8D92: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080D8D94: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80D8D98 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x80D8D98);
        SYNC_CHECK(0x80D8D98, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D8D98);
    }
    /* 080D8D98: ldrb r0, [r0,#oPanelData_Type] */
    r0 = LD8(r0 + oPanelData_Type);
    /* 080D8D9A: cmp r0, #5 */
    if (r0 != 5) {
        goto L_080D8DA2;
    }
    /* 080D8D9C: bne loc_80D8DA2 */
    /* 080D8D9E: add r4, #1 */
    r4 = r4 + 1;
    /* 080D8DA0: lsr r4, r4, #1 */
    r4 = (r4 >> 1);
L_080D8DA2:;
    /* 080D8DA2: mov r0, r4 */
    r0 = r4;
    /* 080D8DA4: str r0, [sp] */
    ST32(SP, r0);
    /* 080D8DA6: ldr r1, [sp,#8] */
    r1 = LD32(SP + 8);
    /* 080D8DA8: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_080D8DC0;
    }
    /* 080D8DAA: bne loc_80D8DC0 */
    /* 080D8DAC: ldrh r1, [r5,#oBattleObject_HP] */
    r1 = LD16(r5 + oBattleObject_HP);
    /* 080D8DAE: sub r1, r1, r0 */
    r1 = SUBS(r1, r0);
    nz = r1;
    /* 080D8DB0: strh r1, [r5,#oBattleObject_HP] */
    ST16(r5 + oBattleObject_HP, r1);
    /* 080D8DB2: bgt loc_80D8DC0 */
    if (COND_GT) {
        goto L_080D8DC0;
    }
    /* 080D8DB4: mov r0, #0 */
    r0 = 0;
    /* 080D8DB6: strh r0, [r5,#oBattleObject_HP] */
    ST16(r5 + oBattleObject_HP, r0);
    /* 080D8DB8: mov r0, #0 */
    r0 = 0;
    /* 080D8DBA: sub r0, #1 */
    r0 = SUBS(r0, 1);
    /* 080D8DBC: str r0, [sp,#4] */
    ST32(SP + 4, r0);
    /* 080D8DBE: b loc_80D8DE2 */
    goto L_080D8DE2;
L_080D8DC0:;
    /* 080D8DC0: bl sprite_clearFinalPalette */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80D8DC4 | 1u;
        CALL_LEAF(sprite_clearFinalPalette, 0x80D8DC4);
        SYNC_CHECK(0x80D8DC4, R4, R5, R7);
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8DC4);
    }
    /* 080D8DC4: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 080D8DC6: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080D8DE2;
    }
    /* 080D8DC8: beq loc_80D8DE2 */
    /* 080D8DCA: bl sprite_forceWhitePalette */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80D8DCE | 1u;
        CALL_LEAF(sprite_forceWhitePalette, 0x80D8DCE);
        SYNC_CHECK(0x80D8DCE, R4, R5, R7);
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8DCE);
    }
    /* 080D8DCE: ldr r0, [sp,#8] */
    r0 = LD32(SP + 8);
    /* 080D8DD0: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080D8DD8;
    }
    /* 080D8DD2: beq loc_80D8DD8 */
    /* 080D8DD4: mov r0, #1 */
    r0 = 1;
    /* 080D8DD6: b loc_80D8DE0 */
    goto L_080D8DE0;
L_080D8DD8:;
    /* 080D8DD8: mov r0, #SOUND_UNK_85 */
    r0 = SOUND_UNK_85;
    /* 080D8DDA: bl PlaySoundEffect */
    {
        R0 = r0;
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R1, R5) LR = (u32)0x80D8DDE | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80D8DDE);
        SYNC_CHECK(0x80D8DDE, R1, R5);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8DDE);
    }
    /* 080D8DDE: mov r0, #0 */
    r0 = 0;
L_080D8DE0:;
    /* 080D8DE0: str r0, [sp,#4] */
    ST32(SP + 4, r0);
L_080D8DE2:;
    /* 080D8DE2: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 080D8DE4: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080D8DE8;
    }
    /* 080D8DE6: beq loc_80D8DE8 */
L_080D8DE8:;
    /* 080D8DE8: ldr r0, [sp,#4] */
    r0 = LD32(SP + 4);
    /* 080D8DEA: add sp, sp, #0xc */
    SP = SP + 0xC;
    /* 080D8DEC: pop {r4,pc} */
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
 * r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80D8D7E_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_object_applyDamageAndFlash_80D8D7E);
    LR = return_address;
    return R0;
}

/*
 * object_applyDamageAndFlash_80D8D7E(r0 = a0, r5 = a5) -> r0. The other results its contract lists (c v r2 r3 r4 r5 r6 r7 r10) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next object_applyDamageAndFlash_80D8D7E(void) {
    R0 = sub_80D8D7E_typed(R0, R5);
    return DONE;
}

/* ── battle_endBattleForAlliance ── */
/*
 * battle_endBattleForAlliance: Ends the current battle from a battle object's side, marking its alliance slot
 * as finished and setting the battle-over condition.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080D8DEE-080D8E10 THUMB, bn6f asm31.s:77045). Contract: inputs r5 r10 lr; outputs c v r2.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_endBattleForAlliance_typed) */
static Next L_battle_endBattleForAlliance(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r10 = R10, lr = LR, c = cpu.c, v = cpu.v;
    /* 080D8DEE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D8DF0: mov r2, r10 */
    r2 = r10;
    /* 080D8DF2: ldr r2, [r2,#oToolkit_BattleStatePtr] */
    r2 = LD32(r2 + oToolkit_BattleStatePtr);
    /* 080D8DF4: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080D8DF6: add r1, #4 */
    r1 = ADDS(r1, 4);
    /* 080D8DF8: mov r0, #0 */
    r0 = 0;
    /* 080D8DFA: strb r0, [r2,r1] */
    ST8(r2 + r1, r0);
    /* 080D8DFC: mov r1, #1 */
    r1 = 1;
    /* 080D8DFE: strb r1, [r2,#oBattleState_BattleOverConditionFlag] */
    ST8(r2 + oBattleState_BattleOverConditionFlag, r1);
    /* 080D8E00: mov r0, #8 */
    r0 = 8;
    /* 080D8E02: bl battle_setFlags */
    {
        R0 = r0;
        SYNC_SNAP(R5, R10) LR = (u32)0x80D8E06 | 1u;
        CALL_LEAF(battle_setFlags, 0x80D8E06);
        SYNC_CHECK(0x80D8E06, R5, R10);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80D8E06);
    }
    /* 080D8E06: pop {pc} */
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
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_endBattleForAlliance_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_endBattleForAlliance);
    LR = return_address;
}

/*
 * battle_endBattleForAlliance(r5 = battle_object) -> nothing. The other results its contract lists (c v r2)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_endBattleForAlliance(void) {
    battle_endBattleForAlliance_typed(R5);
    return DONE;
}
