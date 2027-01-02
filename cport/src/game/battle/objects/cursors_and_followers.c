/*
 * battle/objects/cursors_and_followers.c
 * The Gunner sight and sprites that follow an ElecMan, EraseMan or TomahawkMan object.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x30_80E3B70 ── */
/* Per-frame update of a BattleObject: run the handler for its current state
 * (initialize, run its action, or free its slot), then tick its sprite.
 * The handler table is indexed by the state as a byte offset. */

void battleObject_initSpriteAndSound(BattleObject *obj);
u32 update_object_position_and_run_action(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* object_address is the address of object. Returns the address of the object
 * whose sprite is to be updated next: the run handler may hand back another one. */
static u32 run_battle_object_state_handler(BattleObject *object, u32 object_address) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        battleObject_initSpriteAndSound(object);
        break;
    case CUR_STATE_UPDATE:
        object_address = update_object_position_and_run_action(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        break; /* no handler in the table for any other state */
    }

    return object_address;
}

/* t4_0x30_80E3B70 — BattleObject per-frame state dispatch + sprite update */
Next t4_0x30_80E3B70(void) {
    R5 = run_battle_object_state_handler(G(BattleObject, R5), R5);
    /* The sprite is always refreshed, for the object the handler left current. */
    update_object_sprite_object_updateSprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initFromRelatedObject_init_80E3B94 ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
enum {
    THROWN_SPRITE_LOAD_FLAGS = 0x80,
    THROWN_SPRITE_CATEGORY = 0x10,
    THROWN_SPRITE_INDEX = 0x27,
    THROW_DISTANCE = 0x280000, /* one panel width, 16.16 fixed point */
    THROW_SOUND = 0x10E
};

/* Set up a freshly spawned battle object: place its sprite, start its idle animation, and give it a horizontal
 * speed (the first extra word) in the direction it faces. The object that spawned it gets its address. */
void battleObject_initSpriteAndSound(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    set_coordinates_from_panels(obj);
    *obj->ExtraHalfwords64 = obj->PanelXY;

    load_object_sprite_sprite_load(THROWN_SPRITE_LOAD_FLAGS, THROWN_SPRITE_CATEGORY, THROWN_SPRITE_INDEX, header);
    obj->CurAnim = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(0, header);

    u32 speed = obj->ExtraWord60;
    obj->XVelocity = front_direction_of(obj).facing_multiplier * speed;
    obj->Timer2 = THROW_DISTANCE / (s32)speed; /* frames the flight takes */
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* the related "object" is a variable of the thrower that holds a pointer to this object */
    BattleObject **thrown_object = (BattleObject **)obj->RelatedObject1Ptr;
    *thrown_object = obj;
    play_sound_effect(THROW_SOUND, 0);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initFromRelatedObject_init_80E3B94(r5 = battle object) */
Next battleObject_initFromRelatedObject_init_80E3B94(void) {
    battleObject_initSpriteAndSound(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdatePosAndRunAction_80E3BEA ── */
PanelMarkResult mark_panel_hit(u32 x, u32 y, BattleObject *obj);
void battle_walk_step(BattleObject *obj);
u32 tick_trigger_timer(BattleObject *obj, u32 sound_r2);

/* CurAction values: byte offsets into the action handler table. */
enum { ACTION_WALK_STEP = 0, ACTION_TRIGGER_TIMER = 4 };

/* Marks the panel under the object and the one an X velocity step ahead, then
 * runs the handler that matches its current action. Returns the object address
 * as the handler leaves it. */
u32 update_object_position_and_run_action(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;

    mark_panel_hit(x, y, object);

    /* Second panel check: X advanced by the velocity, same Y. */
    PanelMarkResult ahead = mark_panel_hit(x + object->XVelocity, y, object);

    u32 object_address = (uintptr_t)object;

    switch (object->CurAction) {
    case ACTION_WALK_STEP:
        battle_walk_step(object);
        break;
    case ACTION_TRIGGER_TIMER:
        /* The timer handler takes the alliance left by the second panel check. */
        object_address = tick_trigger_timer(object, ahead.alliance);
        break;
    default:
        break; /* outside the handler table: not a valid action */
    }

    return object_address;
}

Next battle_objectUpdatePosAndRunAction_80E3BEA(void) {
    R5 = update_object_position_and_run_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_walkOneStepBounce_80E3C14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline u32 call_object_isCurrentPanelValid_sub_80E3C14(BattleObject *battleObject) {
    return check_current_panel(battleObject).resultX;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result call_GetAllianceDependentPanelParamArgs(
    u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result){result.param, result.args};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_sub_80E3C14(BattleObject *obj) {
    set_panels_from_object(obj);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

/* Walk-step AI tick: validate panel, probe ahead, advance or bounce. */
void battle_walk_step(BattleObject *obj) {
    /* Check whether the object is standing on a valid panel */
    if (call_object_isCurrentPanelValid_sub_80E3C14(obj) == 0) {
        /* Invalid: clear the related object's whole header word, destroy self */
        u32 *related_header = (u32 *)obj->RelatedObject1Ptr;
        *related_header = 0;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Related object must still be alive */
    const u32 *related_header = (const u32 *)obj->RelatedObject1Ptr;
    if (*related_header == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Phase 0: begin a new walk step; otherwise we are mid-walk */
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        obj->Timer = obj->Timer2;

        /* A set extra word triggers a special action instead of walking */
        if (obj->ExtraWord68 != 0) {
            obj->CurAction = CUR_ACTION_WAIT_ANIM;
            obj->CurPhaseAndPhaseInitialized = 0;
            return;
        }

        /* Target the panel one step ahead in the X-velocity direction */
        s32 velocity = obj->XVelocity;
        s32 step = (velocity < 0) ? -1 : 1;
        u32 next_x = obj->PanelX + step;
        u32 next_y = obj->PanelY;

        call_GetAllianceDependentPanelParamArgs_result args =
            call_GetAllianceDependentPanelParamArgs(A_byte_80E3CB4, obj);

        if (call_object_checkPanelParameters(next_x, next_y, args.param, args.args) == 0) {
            /* The panel ahead fails the check */
            if (obj->Param2 != 0) {
                return;
            }

            /* Bounce: reverse horizontal velocity, restart the step */
            obj->XVelocity = -obj->XVelocity;
            obj->CurPhase = 0;
            return;
        }
    }

    /* Movement: advance X by velocity and recompute panel position */
    obj->XCoord += obj->XVelocity;
    call_object_setPanelsFromCoordinates_sub_80E3C14(obj);

    /* Report the panel coordinates to the halfword the object points at */
    u16 *panel_xy_out = obj->ExtraHalfwords64;
    *panel_xy_out = obj->PanelXY;

    /* Count down the walk timer; while positive the walk continues next frame */
    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    /* Timer expired: snap coordinates to panel, end walk phase */
    call_object_setCoordinatesFromPanels(obj);
    obj->CurPhase = 0;
}

/* battleObject_walkOneStepBounce_80E3C14(r5 = obj) -> preserved r5 */
Next battleObject_walkOneStepBounce_80E3C14(void) {
    battle_walk_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_timerTriggerRelatedObject ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    TRIGGER_START_SOUND = 0xBD, /* sound played when the trigger timer starts */
};

/* Advance a battle object's trigger timer. On the first run (phase 0) the object
 * switches to its active phase, starts the trigger sound and loads Param1 into the
 * timer. When the timer runs out, the related object is flagged and this object
 * moves to its destroy state. Returns the object's address. */
u32 tick_trigger_timer(BattleObject *obj, u32 sound_param) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        obj->CurAnim = 1;
        play_sound_effect(TRIGGER_START_SOUND, sound_param);
        obj->Timer = obj->Param1;
    }

    /* Count down. The original branches on signed GT after the subtraction,
     * so the test is "new timer > 0". */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return (uintptr_t)obj;
    }

    /* Timer expired: activate the related object (one word write over its whole
     * header) and switch this object to destroy. */
    *(u32 *)obj->RelatedObject1Ptr = 1;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return (uintptr_t)obj;
}

/* battle_timerTriggerRelatedObject: r5 = object, r2 passed through -> r5 */
Next battle_timerTriggerRelatedObject(void) {
    R5 = tick_trigger_timer(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelObjectAt_80E3CF2 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_OBJECT_SPAWN_INDEX = 0x30, /* type-4 object index spawned here */
};

/* Spawn a type-4 object (index 0x30). If it succeeded, place the object on the panel
 * (panel_x, panel_y), copy the alliance and direction flip from the source object, set its
 * extra vars and related object, and clear one of its header flags.
 * The result holds, in order: the new object (0 if none was spawned); the new header flags
 * when spawned, otherwise panel_x; extra_vars; and the source object. */
SpawnPanelObjectResult spawn_panel_object_sub_80E3CF2(u32 panel_x, u32 panel_y, u32 extra_vars, u32 spawn_z,
                                                      u32 spawn_params, BattleObject *source, u32 extra_word,
                                                      BattleObject *related) {
    SpawnedBattleObject spawned = spawn_type4(PANEL_OBJECT_SPAWN_INDEX, panel_y, extra_vars, spawn_z, spawn_params);

    if (spawned.object == NULL) {
        return (SpawnPanelObjectResult){0, panel_x, extra_vars, (uintptr_t)source};
    }

    BattleObject *object = spawned.object;

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
    object->ExtraWord60 = extra_vars;
    object->ExtraWord64 = extra_word;
    object->RelatedObject1Ptr = related;

    u32 flags = object->Flags & ~OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = flags;

    return (SpawnPanelObjectResult){(uintptr_t)spawned.object, flags, extra_vars, (uintptr_t)source};
}

Next battleObject_spawnPanelObjectAt_80E3CF2(void) {
    SpawnPanelObjectResult res =
        spawn_panel_object_sub_80E3CF2(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(BattleObject, R7));
    R0 = res.object_address;
    R1 = res.panel_x_or_flags;
    R5 = res.source;
    RETURN_TO_CALLER();
}

/* ── battle_objectCheckPanelSideAndMark_80E3D1A ── */
/* Bits of the panel parameter word tested against the object's side */
enum { PANEL_PARAM_PLAYER_SIDE_BIT = 0x4000000, PANEL_PARAM_ENEMY_SIDE_BIT = 0x8000000 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 column;
    u32 row;
} call_convertXYToPanelXY_800E258_result;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result call_convertXYToPanelXY_800E258(u32 r0, u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result){result.column, result.row};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_sub_80E3D1A(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Typed core of battle_objectCheckPanelSideAndMark_80E3D1A. Looks up the parameter word of the panel under the
 * position (x, y). If the bit for the object's side is set, the object's ExtraWord68 is set to 1.
 * Returns x and y unchanged, plus the object's alliance byte. */
PanelMarkResult mark_panel_hit(u32 x, u32 y, BattleObject *obj) {
    /* Convert the XY position to panel coordinates, then look up that panel's parameters. */
    call_convertXYToPanelXY_800E258_result panel = call_convertXYToPanelXY_800E258(x, y);
    u32 panelParams = call_object_getPanelParameters_sub_80E3D1A(panel.column, panel.row);

    /* Alliance 0 is the player side; any other value is the enemy side. */
    u32 alliance = obj->Alliance;
    u32 sideBit = (alliance == 0) ? PANEL_PARAM_PLAYER_SIDE_BIT : PANEL_PARAM_ENEMY_SIDE_BIT;

    if (panelParams & sideBit) {
        obj->ExtraWord68 = 1;
    }

    PanelMarkResult result = {x, y, alliance};
    return result;
}

/* battle_objectCheckPanelSideAndMark_80E3D1A: inputs r0 = x, r1 = y, r5 = object; outputs r0 r1 (unchanged),
 * r2 = object alliance byte. */
Next battle_objectCheckPanelSideAndMark_80E3D1A(void) {
    PanelMarkResult result = mark_panel_hit(R0, R1, G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.alliance;
    RETURN_TO_CALLER();
}

/* ── t4_0x31_80E3D68 ── */
/* the handlers of off_80E3D84 (typed functions, called directly) */
RunStateCarry setup_battle_object_sprite(BattleObject *object);
RunStateCarry run_object_state_battle_objectRunState(BattleObject *object, u32 follow_arg);
UnscalableResult release_battle_object_memory(BattleObject *obj);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Runs the object's state handler, then advances its sprite animation unless bit 0 of its HP is set. */
static void run_object_state_t4_0x31_80E3D68(BattleObject *obj, u32 palette_record, u32 frame_data) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        setup_battle_object_sprite(obj);
        break;
    case CUR_STATE_UPDATE:
        run_object_state_battle_objectRunState(obj, 0);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }

    if ((obj->HP & 1) == 0) {
        update_object_sprite_frame(obj, palette_record, frame_data, 0);
    }
}

/* Thin adapter. */
Next t4_0x31_80E3D68(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    run_object_state_t4_0x31_80E3D68(G(BattleObject, R5), R2, R3);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndUpdateState_80E3D90 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
RunStateCarry run_object_state_battle_objectRunState(BattleObject *object, u32 follow_arg);

enum {
    SPRITE_LOAD_FLAGS_battleObject_initSpriteAndUpdateState_80E3D90 =
        0x80 /* first argument of the sprite load for this object */
};

/* Set up the sprite for a battle object from its 4-byte record in the table, indexed by Param1.
 * Record: [0] sprite category, [1] sprite index, [2] animation, [3] palette base.
 * Then run the object's state update and return its carry result. */
RunStateCarry setup_battle_object_sprite(BattleObject *object) {
    const Rec_byte_80E3D44 *record = &byte_80E3D44[object->Param1];
    ObjectHeader *header = (ObjectHeader *)object;
    u32 anim;
    SpriteFlipResult flip;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_initSpriteAndUpdateState_80E3D90, record->unk_00,
                                   record->unk_01, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    anim = record->unk_02;
    object->CurAnim = anim;
    object->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);

    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_palette(record->unk_03 + object->Param3, header);

    flip = set_sprite_flip_sprite_setFlip(object->Param2, (uintptr_t)object);

    /* Mark the sprite as set up, clear HP, and enter the update state. */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->HP = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return run_object_state_battle_objectRunState(object, flip.flip);
}

/* battleObject_initSpriteAndUpdateState_80E3D90: r5 = battle object. The carry comes from the state update.
 * The original pops r7 back to its entry value, so restore it here. */
Next battleObject_initSpriteAndUpdateState_80E3D90(void) {
    u32 entry_r5 = R5;
    u32 entry_r7 = R7;
    cpu.c = 0;
    RunStateCarry result = setup_battle_object_sprite(G(BattleObject, R5));
    cpu.c = result.carry | (result.from_handler & CARRY_FLAG());
    R7 = entry_r7;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_objectRunState ── */
/* battle_objectRunState (080E3DE0): run the state handler selected by Param1, then copy the related
 * object's flag bit 0x02 into this object's header flags. */

/* Handler numbers in Param1, in the order of the game's handler table. */
enum {
    HANDLER_EMPTY_FIRST = 0,
    HANDLER_EMPTY_SECOND = 1,
    HANDLER_EMPTY_THIRD,
    HANDLER_FOLLOW_THEN_DESTROY,
    HANDLER_COUNTDOWN_THEN_DESTROY,
    HANDLER_KILL,
    HANDLER_MIRROR_OWNER,
    HANDLER_FOLLOW_UNLESS_ACTION_ENDED,
    HANDLER_WAIT_ON_RELATED
};

/* The carry the dispatcher hands back: either a value known here, or the one the handler left behind. */

void sub_80E3E34_typed(void);
u32 sub_80E3E38_typed(u32 a2, u32 a5);
u32 countdown_object(BattleObject *obj);
bool kill_object(BattleObject *obj, bool carry);
void mirror_owner_state(BattleObject *object);
void sync_with_related_object_sub_80E3F2A(BattleObject *obj);
bool waitOnRelatedThenDestroy(BattleObject *self, bool carry);

RunStateCarry run_object_state_battle_objectRunState(BattleObject *object, u32 follow_arg) {
    /* Carry is clear when a handler starts, and stays clear if the handler does not touch it. */
    RunStateCarry result = {false, false};

    switch (object->Param1) {
    case HANDLER_EMPTY_FIRST:
    case HANDLER_EMPTY_SECOND:
    case HANDLER_EMPTY_THIRD:
        sub_80E3E34_typed();
        break;
    case HANDLER_FOLLOW_THEN_DESTROY:
        sub_80E3E38_typed(follow_arg, (uintptr_t)object);
        result.from_handler = true;
        break;
    case HANDLER_COUNTDOWN_THEN_DESTROY:
        /* Carry is set unless the timer was already zero. */
        result.carry = countdown_object(object) != 0;
        break;
    case HANDLER_KILL:
        result.carry = kill_object(object, false);
        break;
    case HANDLER_MIRROR_OWNER:
        /* Leaves carry clear: an offset from an object in RAM never wraps. */
        mirror_owner_state(object);
        break;
    case HANDLER_FOLLOW_UNLESS_ACTION_ENDED:
        /* Leaves carry clear, for the same reason. */
        sync_with_related_object_sub_80E3F2A(object);
        break;
    case HANDLER_WAIT_ON_RELATED:
        result.carry = waitOnRelatedThenDestroy(object, false);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }

    /* Re-read after the handler runs, since it may have changed these fields. */
    BattleObject *related = object->RelatedObject1Ptr;
    u32 own_flags = object->Flags & ~OBJECT_FLAG_VISIBLE;
    u32 related_bit = related->Flags & OBJECT_FLAG_VISIBLE;
    object->Flags = own_flags | related_bit;

    return result;
}

/* battle_objectRunState: r5 = battle object */
Next battle_objectRunState(void) {
    u32 saved_r5 = R5;
    cpu.c = 0;
    RunStateCarry result = run_object_state_battle_objectRunState(G(BattleObject, R5), R2);
    cpu.c = result.carry | (result.from_handler & CARRY_FLAG());
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_emptyHandler_80E3E34 ── */
/*
 * battleObject_emptyHandler_80E3E34: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E3E34-080E3E38 THUMB, bn6f asm31.s:102925). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E3E34_typed) */
static Next L_battleObject_emptyHandler_80E3E34(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_080E3E34:;
    /* 080E3E34: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E3E36: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
void sub_80E3E34_typed(void) {
    u32 return_address = LR;
    run(L_battleObject_emptyHandler_80E3E34);
    LR = return_address;
}

/*
 * battleObject_emptyHandler_80E3E34() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_emptyHandler_80E3E34(void) {
    sub_80E3E34_typed();
    return DONE;
}

/* ── battleObject_followRelatedThenDestroy_80E3E38 ── */
/*
 * battleObject_followRelatedThenDestroy_80E3E38: Proposed name: battleObject_tickAttachedSlideIn_80E3E38. Slides an attached battle object into
 * place beside its related object with a sound effect, then removes it when its frame animation ends
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E3E38-080E3EB4 THUMB, bn6f asm31.s:102933). Contract: inputs r2 r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E3E38_typed) */
static Next L_battleObject_followRelatedThenDestroy_80E3E38(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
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
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E3E38:;
    /* 080E3E38: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E3E3A: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E3E3C: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E3E4E;
    }
    /* 080E3E3E: bne loc_80E3E4E */
    /* 080E3E40: mov r0, #1 */
    r0 = 1;
    /* 080E3E42: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E3E44: mov r0, #0 */
    r0 = 0;
    /* 080E3E46: strh r0, [r5,#oBattleObject_Timer2] */
    ST16(r5 + oBattleObject_Timer2, r0);
    /* 080E3E48: mov r0, #0xa0 */
    r0 = 0xA0;
    /* 080E3E4A: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R3, R5) LR = (u32)0x80E3E4E | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80E3E4E);
        SYNC_CHECK(0x80E3E4E, R1, R2, R3, R5);
        lr = LR;
        RET_ASSERT(0x80E3E4E);
    }
L_080E3E4E:;
    /* 080E3E4E: cmp r0, #1 */
    if (r0 != 1) {
        goto L_080E3E9C;
    }
    /* 080E3E50: bne loc_80E3E9C */
    /* 080E3E52: ldr r3, [r5,#oBattleObject_RelatedObject1Ptr] */
    r3 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E3E54: tst r3, r3 */
    if ((r3 & r3) == 0) {
        goto L_080E3E6E;
    }
    /* 080E3E56: beq loc_80E3E6E */
    /* 080E3E58: mov r2, #0x10 */
    r2 = 0x10;
    /* 080E3E5A: ldrb r0, [r5,#oBattleObject_Param2] */
    r0 = LD8(r5 + oBattleObject_Param2);
    /* 080E3E5C: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E3E62;
    }
    /* 080E3E5E: beq loc_80E3E62 */
    /* 080E3E60: neg r2, r2 */
    r2 = 0 - r2;
L_080E3E62:;
    /* 080E3E62: lsl r2, r2, #0x10 */
    r2 = (r2 << 16);
    /* 080E3E64: ldr r0, [r3,#oBattleObject_X] */
    r0 = LD32(r3 + oBattleObject_X);
    /* 080E3E66: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 080E3E68: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080E3E6A: ldr r0, [r3,#oBattleObject_YFraction] */
    r0 = LD32(r3 + oBattleObject_YFraction);
    /* 080E3E6C: str r0, [r5,#oBattleObject_YFraction] */
    ST32(r5 + oBattleObject_YFraction, r0);
L_080E3E6E:;
    /* 080E3E6E: ldrh r0, [r5,#oBattleObject_Timer2] */
    r0 = LD16(r5 + oBattleObject_Timer2);
    /* 080E3E70: cmp r0, #4 */
    nz = SUBS(r0, 4);
    /* 080E3E72: beq loc_80E3E8A */
    if (COND_EQ) {
        goto L_080E3E8A;
    }
    /* 080E3E74: ldr r1, off_80E3EAC // =dword_80E3EB0 */
    r1 = A_dword_80E3EB0;
    /* 080E3E76: ldrsb r2, [r1,r0] */
    r2 = LDS8(r1 + r0);
    /* 080E3E78: ldrb r3, [r5,#oBattleObject_Param2] */
    r3 = LD8(r5 + oBattleObject_Param2);
    /* 080E3E7A: tst r3, r3 */
    if ((r3 & r3) != 0) {
        goto L_080E3E80;
    }
    /* 080E3E7C: bne loc_80E3E80 */
    /* 080E3E7E: neg r2, r2 */
    r2 = 0 - r2;
L_080E3E80:;
    /* 080E3E80: ldrh r1, [r5,#oBattleObject_X16] */
    r1 = LD16(r5 + oBattleObject_X16);
    /* 080E3E82: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 080E3E84: strh r1, [r5,#oBattleObject_X16] */
    ST16(r5 + oBattleObject_X16, r1);
    /* 080E3E86: add r0, #1 */
    r0 = ADDS(r0, 1);
    /* 080E3E88: strh r0, [r5,#oBattleObject_Timer2] */
    ST16(r5 + oBattleObject_Timer2, r0);
L_080E3E8A:;
    /* 080E3E8A: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E3E8C: ldr r0, [r0,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r0 + oBattleObject_RelatedObject1Ptr);
    /* 080E3E8E: tst r0, r0 */
    nz = r0 & r0;
    /* 080E3E90: bne locret_80E3EAA */
    if (COND_NE) {
        goto L_080E3EAA;
    }
    /* 080E3E92: mov r0, #3 */
    r0 = 3;
    /* 080E3E94: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080E3E96: mov r0, #2 */
    r0 = 2;
    nz = r0;
    /* 080E3E98: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E3E9A: b locret_80E3EAA */
    goto L_080E3EAA;
L_080E3E9C:;
    /* 080E3E9C: bl sprite_getFrameParameters */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E3EA0 | 1u;
        CALL_LEAF(sprite_getFrameParameters, 0x80E3EA0);
        SYNC_CHECK(0x80E3EA0, R5);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E3EA0);
    }
    /* 080E3EA0: mov r1, #0x80 */
    r1 = 0x80;
    /* 080E3EA2: tst r0, r1 */
    nz = r0 & r1;
    /* 080E3EA4: beq locret_80E3EAA */
    if (COND_EQ) {
        goto L_080E3EAA;
    }
    /* 080E3EA6: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080E3EA8: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080E3EAA:;
    /* 080E3EAA: pop {pc} */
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
 * r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
u32 sub_80E3E38_typed(u32 a2, u32 a5) {
    R2 = a2;
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_followRelatedThenDestroy_80E3E38);
    LR = return_address;
    return R0;
}

/*
 * battleObject_followRelatedThenDestroy_80E3E38(r2 = a2, r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_followRelatedThenDestroy_80E3E38(void) {
    R0 = sub_80E3E38_typed(R2, R5);
    return DONE;
}

/* ── battleObject_countdownSwitchAnimThenDestroy_80E3EB4 ── */
/* Countdown for a battle object's end-of-action phase. */

enum {
    ANIM_SWITCH_TIMER = 0x37 /* below this timer value the object shows animation 1 */
};

/* Returns the timer value from before this tick. */
u32 countdown_object(BattleObject *obj) {
    /* First entry into this action: start waiting with a one-second timer. */
    if (obj->CurAction == 0) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
    }

    /* Late in the countdown, switch to animation 1. */
    if (obj->Timer < ANIM_SWITCH_TIMER) {
        obj->CurAnim = 1;
    }

    /* Tick the timer down. When it reaches zero or below, move the object to CUR_STATE_DESTROY. */
    u32 timerBefore = obj->Timer;
    s32 timerAfter = timerBefore - 1;
    obj->Timer = timerAfter;

    if (timerAfter <= 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return timerBefore;
}

Next battleObject_countdownSwitchAnimThenDestroy_80E3EB4(void) {
    u32 timerBefore = countdown_object(G(BattleObject, R5));
    SET_FLAGS_CMP(timerBefore, 1);
    RETURN_TO_CALLER();
}

/* ── battle_killObject ── */
u32 battle_time_stop_flag(void);
enum { RELATED_ACTION_BLOCKS_DESTROY = 0xB };

/* Kill a battle object: drop its HP to 0 and switch it to the destroy state, unless the related object is in the
 * action that blocks this. While time is stopped the object is only left at 1 HP.
 * Returns the carry: not below the blocking action, or `carry` as it was during a time stop. */
bool kill_object(BattleObject *obj, bool carry) {
    obj->HP = 1;
    if (battle_time_stop_flag() != 0) {
        return carry;
    }
    obj->HP = 0;
    u32 related_action = obj->RelatedObject1Ptr->CurAction;
    if (related_action != RELATED_ACTION_BLOCKS_DESTROY) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return related_action >= RELATED_ACTION_BLOCKS_DESTROY;
}

/* battle_killObject(r5 = battle object) -> carry */
Next battle_killObject(void) {
    cpu.c = kill_object(G(BattleObject, R5), cpu.c);
    RETURN_TO_CALLER();
}

/* ── object_mirrorOwnerState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_object_mirrorOwnerState(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

enum {
    OWNER_ACTION_SPARES_MIRROR = 0xD, /* owner action during which this object is not destroyed */
};

/* Keep this sub-object in sync with its owner. Its HP is 1 while time is stopped.
 * Otherwise its HP is cleared and it is destroyed, unless the owner is in the sparing action.
 * In both cases it then takes the owner's position. */
void mirror_owner_state(BattleObject *object) {
    object->HP = 1;

    if (call_battle_isTimeStop_object_mirrorOwnerState()) {
        object->HP = 0;
        if (object->RelatedObject1Ptr->CurAction != OWNER_ACTION_SPARES_MIRROR) {
            object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        }
    }

    /* The owner pointer is read again here. All three coordinates are loaded before any is stored. */
    BattleObject *owner = object->RelatedObject1Ptr;
    u32 x = owner->XCoord;
    u32 y = owner->YCoord;
    u32 z = owner->ZCoord;
    object->XCoord = x;
    object->YCoord = y;
    object->ZCoord = z;
}

/* object_mirrorOwnerState: r5 = object. r4 is restored by the original's pop, so it is not written
 * here. */
Next object_mirrorOwnerState(void) {
    mirror_owner_state(G(BattleObject, R5));
    SET_FLAGS_ADD(0x34, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_followRelatedUnlessActionEnded_80E3F2A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_sub_80E3F2A(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

enum {
    /* Action of the related object during which this object is not destroyed. The shared
     * step-toward name is not used: nothing here shows the related object moving. */
    RELATED_ACTION_SPARES_OBJECT = 0xA
};

/* Set this object's HP from the time-stop state, then take the related object's position
 * and visibility. */
void sync_with_related_object_sub_80E3F2A(BattleObject *obj) {
    BattleObject *related;

    /* HP stays 1 while time is stopped. */
    obj->HP = 1;

    if (call_battle_isTimeStop_sub_80E3F2A()) {
        /* Time is not stopped: clear HP and destroy unless the related
         * object is in the sparing action. */
        obj->HP = 0;
        related = obj->RelatedObject1Ptr;
        if (related->CurAction != RELATED_ACTION_SPARES_OBJECT) {
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        }
    }

    /* Copy the related object's full-width position. All three coordinates are read
     * before any is written. */
    related = obj->RelatedObject1Ptr;
    u32 x = related->XCoord;
    u32 y = related->YCoord;
    u32 z = related->ZCoord;
    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;

    /* Keep this object's flags, but take the visible flag from the related object. */
    related = obj->RelatedObject1Ptr;
    obj->Flags = (obj->Flags & ~OBJECT_FLAG_VISIBLE) | (related->Flags & OBJECT_FLAG_VISIBLE);
}

/* r4 is restored by the original's pop. */
Next battleObject_followRelatedUnlessActionEnded_80E3F2A(void) {
    sync_with_related_object_sub_80E3F2A(G(BattleObject, R5));
    SET_FLAGS_ADD(0x34, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_waitOnRelatedThenDestroy_80E3F6C ── */
u32 battle_time_stop_flag(void);

/* Stay alive with 0 HP only while the related object is in its follow-owner action and the wait
 * timer is running; then destroy this object. Does nothing further while time is stopped.
 * Returns the carry flag the caller sees: unchanged during time stop, else that of the last
 * compare or timer decrement. */
bool waitOnRelatedThenDestroy(BattleObject *self, bool carry) {
    /* Keep HP at 1 while waiting; start the wait timer if no action is set yet. */
    self->HP = 1;
    if (self->CurAction == 0) {
        self->CurAction = CUR_ACTION_WAIT_ANIM;
        self->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    }

    if (battle_time_stop_flag() != 0) {
        return carry;
    }

    self->HP = 0;
    u32 relatedAction = self->RelatedObject1Ptr->CurAction;

    if (relatedAction != CUR_ACTION_FOLLOW_OWNER) {
        /* The related object left that action: destroy this object now. */
        self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return relatedAction >= CUR_ACTION_FOLLOW_OWNER;
    }

    /* Count the wait timer down. */
    u16 timer = self->Timer;
    self->Timer = timer - 1;
    if (timer <= 1) {
        /* Timer ran out: destroy this object. */
        self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return timer >= 1; /* no borrow from the decrement */
}

Next battleObject_waitOnRelatedThenDestroy_80E3F6C(void) {
    cpu.c = waitOnRelatedThenDestroy(G(BattleObject, R5), CARRY_FLAG());
    RETURN_TO_CALLER();
}

/* ── object_addWords40And44To34And38_80E3FA2 ── */
/*
 * object_addWords40And44To34And38_80E3FA2: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E3FA2-080E3FB4
 * THUMB, bn6f asm31.s:103166). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E3FA2_typed) */
static Next L_object_addWords40And44To34And38_80E3FA2(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 080E3FA2: ldr r0, [r5,#0x40] */
    r0 = LD32(r5 + 0x40);
    /* 080E3FA4: ldr r1, [r5,#0x34] */
    r1 = LD32(r5 + 0x34);
    /* 080E3FA6: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080E3FA8: str r0, [r5,#0x34] */
    ST32(r5 + 0x34, r0);
    /* 080E3FAA: ldr r0, [r5,#0x44] */
    r0 = LD32(r5 + 0x44);
    /* 080E3FAC: ldr r1, [r5,#0x38] */
    r1 = LD32(r5 + 0x38);
    /* 080E3FAE: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080E3FB0: str r1, [r5,#0x38] */
    ST32(r5 + 0x38, r1);
    /* 080E3FB2: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80E3FA2_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_object_addWords40And44To34And38_80E3FA2);
    LR = return_address;
}

/*
 * object_addWords40And44To34And38_80E3FA2(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_addWords40And44To34And38_80E3FA2(void) {
    sub_80E3FA2_typed(R5);
    return DONE;
}

/* ── battle_spawnLinkedObject31 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Type of the type-4 battle object this spawns */
enum { LINKED_OBJECT_31_ID = 0x31 };

/* What spawning a linked object yields: the spawner's results and the object it is linked to */

/* Spawn type-4 object #0x31 and link it back to the object that created it.
 * The position and parameters are passed through to the spawner. */
LinkedObject31Spawn spawn_and_link_object31(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type4(LINKED_OBJECT_31_ID, x, y, z, params);
    BattleObject *object = spawned.object;

    object->RelatedObject1Ptr = parent;
    return (LinkedObject31Spawn){spawned, parent};
}

/* Spawn the linked object and return it. */
u32 spawn_linked_object31(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    return (uintptr_t)(spawn_and_link_object31(x, y, z, params, parent).spawned.object);
}

/* battle_spawnLinkedObject31(r1-r4 = spawn arguments, r5 = parent object) -> r0 = new object */
Next battle_spawnLinkedObject31(void) {
    LinkedObject31Spawn linked = spawn_and_link_object31(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)linked.spawned.object;
    R2 = linked.spawned.neighbor_or_slot_mask;
    R3 = linked.spawned.z_or_pool_end;
    R5 = (u32)(uintptr_t)linked.parent;
    RETURN_TO_CALLER();
}

/* ── object_setDestroyState_80E3FC4 ── */
/* State word of the object (offset 8): current state byte plus the action and
 * phase bytes after it, so writing the whole word also resets those to zero. */
#define OBJECT_STATE_DESTROY 8

/* Switch the object to its destroy state. */
u32 set_object_destroy_state(BattleObject *object) {
    u32 state = OBJECT_STATE_DESTROY;

    object->CurStateActionPhaseAndPhaseInitialized = state;
    return state;
}

Next object_setDestroyState_80E3FC4(void) {
    set_object_destroy_state(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── t4_0x32_80E3FD0 ── */
/* the handlers of off_80E3FF0 (typed functions, called directly) */
u32 spawn_init_battle_object_sprite(BattleObject *object);
void sync_with_related_sprite(BattleObject *obj);
void free_battle_object_object_freeMemoryWrapper_8016C9C(BattleObject *object);
BattlePauseQuery query_battle_paused(void);
void step_paused_sprite(BattleObject *obj);

/* Runs the object's state handler (init, update or free), then steps its
 * sprite unless the battle is paused. */
static void update_battle_object_t4_0x32_80E3FD0(BattleObject *obj) {
    /* the state byte is used directly as the byte offset into the handler table */
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        spawn_init_battle_object_sprite(obj);
        break;
    case CUR_STATE_UPDATE:
        sync_with_related_sprite(obj);
        break;
    case CUR_STATE_DESTROY:
        free_battle_object_object_freeMemoryWrapper_8016C9C(obj);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }

    if (query_battle_paused().paused == 0) {
        /* the sprite step's leftover values are not used here, so it gets none to carry through */
        step_paused_sprite(obj);
    }
}

Next t4_0x32_80E3FD0(void) {
    u32 object = R5;
    update_battle_object_t4_0x32_80E3FD0(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── spawn_initBattleObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_spawn_initBattleObjectSprite(BattleObject *obj) {
    set_panels_from_object(obj);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_spawn_initBattleObjectSprite(u32 flags2, u32 category, u32 index,
                                                                 ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_spawn_initBattleObjectSprite(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_spawn_initBattleObjectSprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_spawn_initBattleObjectSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_spawn_initBattleObjectSprite(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_spawn_initBattleObjectSprite(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_spawn_initBattleObjectSprite(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

enum {
    SPAWN_SPRITE_LOAD_FLAGS = 0x80,
    SPAWN_SPRITE_CATEGORY = 0x10,
    SPAWN_SPRITE_INDEX = 0x2A,
    SPAWN_SPRITE_ANIMATION = 6,
    SPAWN_SPRITE_PALETTE = 0
};

/* Set up a freshly spawned battle object's sprite: panels, sprite load,
 * shadow off, flags and animation, then palette and flip.
 * Returns the object unchanged. */
u32 spawn_init_battle_object_sprite(BattleObject *object) {
    call_object_setPanelsFromCoordinates_spawn_initBattleObjectSprite(object);
    call_sprite_load_spawn_initBattleObjectSprite(SPAWN_SPRITE_LOAD_FLAGS, SPAWN_SPRITE_CATEGORY, SPAWN_SPRITE_INDEX,
                                                  (ObjectHeader *)object);
    call_sprite_loadAnimationData_spawn_initBattleObjectSprite((ObjectHeader *)object);
    call_sprite_noShadow_spawn_initBattleObjectSprite((ObjectHeader *)object);

    /* Show the object's sprite */
    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start on the spawn animation */
    object->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_ATTACK;
    call_sprite_setAnimation_spawn_initBattleObjectSprite(SPAWN_SPRITE_ANIMATION, (ObjectHeader *)object);
    call_sprite_loadAnimationData_spawn_initBattleObjectSprite((ObjectHeader *)object);

    /* Set the palette, then match the object's current flip */
    call_sprite_setPalette_spawn_initBattleObjectSprite(SPAWN_SPRITE_PALETTE, (ObjectHeader *)object);
    {
        u32 flip = call_object_getFlip_spawn_initBattleObjectSprite(object);
        call_sprite_setFlip_spawn_initBattleObjectSprite(flip, (uintptr_t)object);
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)object;
}

/* spawn_initBattleObjectSprite: r5 = object, result r5 */
Next spawn_initBattleObjectSprite(void) {
    R5 = spawn_init_battle_object_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80E403E ── */
u16 get_sprite_color_shader(BattleObject *object);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
BattleOverResult check_battle_over(void);

/* This object's own actions, as far as this function acts on them. */
enum { ACTION_RESTART_ANIM = 1, ACTION_END = 2 };

/* Take over the related object's position. */
static void copy_related_position_sub_80E403E(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;
    /* All three coordinates are read before any of them is written. */
    u32 x = related->XCoord;
    u32 y = related->YCoord;
    u32 z = related->ZCoord;
    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;
}

/* Mirror the related object's header flags onto this object. */
static void mirror_header_flags(BattleObject *obj) {
    obj->Flags = obj->RelatedObject1Ptr->Flags;
}

/* Refresh this object's sprite with the related sprite's shader, palette, mosaic and alpha. */
static void refresh_sprite_from_related(BattleObject *obj) {
    u32 shader = get_sprite_color_shader(obj->RelatedObject1Ptr);
    set_color_shader(shader, (ObjectHeader *)obj);

    u32 palette = sprite_palette_of((ObjectHeader *)obj->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette((ObjectHeader *)obj, palette);

    SpriteFlagMosaic mosaic = read_sprite_flag10_and_mosaic_high((ObjectHeader *)obj->RelatedObject1Ptr);
    apply_mosaic(mosaic.mosaic_high, mosaic.sprite_flag10, (ObjectHeader *)obj);

    MosaicScalingResult scaling = get_mosaic_scaling_params((ObjectHeader *)obj->RelatedObject1Ptr);
    sprite_set_alpha(scaling.scalingParam, scaling.spriteFlags, (ObjectHeader *)obj);
}

/* True when the related object's action equals the entry in the table
 * selected by this object's Param1. */
static bool related_action_matches(BattleObject *obj) {
    u32 related_action = obj->RelatedObject1Ptr->CurAction;
    u32 expected = byte_80E40C0[obj->Param1];
    return related_action == expected;
}

/* Clear the extra-vars word if present, then move the object to the destroy state. */
static void destroy_object(BattleObject *obj) {
    if (obj->ExtraWord60 != 0) {

        *obj->ExtraWords60 = 0;
    }
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame sync with the related sprite object. Ends the object when
 * battle_isBattleOver returns nonzero, the related action no longer matches, or
 * its own action asks for the end. */
void sync_with_related_sprite(BattleObject *obj) {
    copy_related_position_sub_80E403E(obj);
    mirror_header_flags(obj);
    refresh_sprite_from_related(obj);

    bool battle_check_set = check_battle_over().result != 0;
    if (!battle_check_set && related_action_matches(obj)) {
        u32 cur_action = obj->CurAction;
        if (cur_action == ACTION_RESTART_ANIM) {
            /* switch to the charge-hold animation and return to idle */
            obj->CurAnim = CUR_ANIM_CHARGE_HOLD;
            obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
            obj->CurAction = 0;
            return;
        }
        if (cur_action != ACTION_END) {
            return;
        }
    }
    destroy_object(obj);
}

Next sub_80E403E(void) {
    sync_with_related_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedChildAtOwnerPos_80E40C2 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn a type-4 object and, if it succeeds, link it to the owner object: copy the owner's position
 * and alliance/direction into the child, point the child back at the owner, and make the child and
 * the caller's slot remember each other. */
enum { SPAWN_TYPE_LINKED_CHILD = 0x32 };

u32 spawn_linked_child_battleObject_spawnLinkedChildAtOwnerPos_80E40C2(u32 x, u32 y, u32 z, u32 params,
                                                                       BattleObject *owner, u16 *child_slot) {
    SpawnedBattleObject spawned = spawn_type4(SPAWN_TYPE_LINKED_CHILD, x, y, z, params);
    BattleObject *child = spawned.object;

    if (child == NULL) {
        return spawned.list_head_or_slot_map;
    }

    child->XCoord = owner->XCoord;
    child->YCoord = owner->YCoord;
    child->ZCoord = owner->ZCoord;
    child->RelatedObject1Ptr = owner;
    child->ExtraWord60 = (uintptr_t)child_slot;
    /* the slot takes the whole child address, a 32-bit store */
    *(u32 *)child_slot = (uintptr_t)child;

    /* Read after the store above, same order as the original. */
    {
        u16 alliance = owner->AllianceAndDirectionFlip;
        child->AllianceAndDirectionFlip = alliance;
        return alliance;
    }
}

/* Returns r5 as it was on entry. */
Next battleObject_spawnLinkedChildAtOwnerPos_80E40C2(void) {
    u32 owner = R5;
    spawn_linked_child_battleObject_spawnLinkedChildAtOwnerPos_80E40C2(R1, R2, R3, R4, G(BattleObject, owner),
                                                                       G(u16, R6));
    R5 = owner;
    RETURN_TO_CALLER();
}
