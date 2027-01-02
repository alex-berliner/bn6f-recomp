/*
 * battle/objects/corn_shot_and_vulcan.c
 * The CornSht pieces, a repeated hit on one panel, and the spread of Vulcan and Spreadr.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── cornfiestaRelatedObject_80C6580 ── */
void spawn_panel_collision_object(BattleObject *self);
void object_hit_react(BattleObject *object, const u32 *blast_tick_slot, u32 *dispatch_value, u32 *collision_slot);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of a Cornfiesta-related object: run the handler for its
 * current state (spawn panel collision, react to hits, or destroy).
 * The three slots are handed on to the hit reaction. */
static void update_cornfiesta_object_cornfiestaRelatedObject_80C6580(BattleObject *object, const u32 *blast_tick_slot,
                                                                     u32 *dispatch_value, u32 *collision_slot) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        spawn_panel_collision_object(object);
        break;
    case CUR_STATE_UPDATE:
        object_hit_react(object, blast_tick_slot, dispatch_value, collision_slot);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* cornfiestaRelatedObject_80C6580(r5 = battle object); results are whatever the
 * state handler leaves behind. */
Next cornfiestaRelatedObject_80C6580(void) {
    u32 saved_r4 = R4;
    update_cornfiesta_object_cornfiestaRelatedObject_80C6580(G(BattleObject, R5), &R2, &R1, &R7);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelCollisionObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_spawnPanelCollisionObject(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_spawnPanelCollisionObject(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battle_spawnPanelCollisionObject(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
typedef struct {
    u32 value;
    u32 mask_or_addr;
    bool z;
    bool n;
    bool c;
    bool v;
} call_object_freeMemory_result_battle_spawnPanelCollisionObject;
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline call_object_freeMemory_result_battle_spawnPanelCollisionObject
call_object_freeMemory_battle_spawnPanelCollisionObject(BattleObject *obj) {
    UnscalableResult result = release_battle_object_memory(obj);
    return (call_object_freeMemory_result_battle_spawnPanelCollisionObject){
        result.value,
        result.mask_or_addr,
        (u32)result.flags_a + (u32)result.flags_b == 0,
        (s32)((u32)result.flags_a + (u32)result.flags_b) < 0,
        (u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a,
        ((~((u32)result.flags_a ^ (u32)result.flags_b) &
          ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >>
         31) != 0};
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline void call_object_setupCollisionData_battle_spawnPanelCollisionObject(CollisionData *r0, u32 table_self,
                                                                                   u32 table_target, u32 hit_modifier,
                                                                                   BattleObject *r5) {
    setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier);
}

u32 present_collision_data(BattleObject *battle_object);

PanelRegion update_object_panel_region(BattleObject *object);
/* generated wrapper: battle_collectFrontPanelRegion_80C673A calls its typed function update_object_panel_region directly (C values, no guest registers) */
static inline void call_sub_80C673A_battle_spawnPanelCollisionObject(BattleObject *object) {
    update_object_panel_region(object);
}

/* A pair of operands whose addition produces a given set of condition flags. */

enum {
    PANEL_COLLISION_SELF_TYPE = 0x3D, /* collision-type table entry for the object itself */
    PANEL_COLLISION_TARGET_TYPE = 5,  /* collision-type table entry for what it hits */
    PANEL_COLLISION_PARAM2 = 2        /* Param2 value set at spawn */
};

/* Initialise a panel collision object: place it on its panel and give it
 * collision data. The object is freed if no collision data is available.
 * Param1 != 0 switches it to action 4; unless Param1 is 0xFF, battle_collectFrontPanelRegion_80C673A also runs. */
void spawn_panel_collision_object(BattleObject *self) {
    call_object_setCoordinatesFromPanels_battle_spawnPanelCollisionObject(self);
    self->XVelocity = call_object_getFrontDirection_battle_spawnPanelCollisionObject(self);

    CollisionData *created = call_object_createCollisionData_battle_spawnPanelCollisionObject(self);
    if (created == 0) {
        call_object_freeMemory_battle_spawnPanelCollisionObject(self);
        return;
    }

    call_object_setupCollisionData_battle_spawnPanelCollisionObject(created, PANEL_COLLISION_SELF_TYPE,
                                                                    PANEL_COLLISION_TARGET_TYPE, 0, self);

    CollisionData *collision = self->CollisionDataPtr;
    collision->PrimaryElement = 0;
    present_collision_data(self);

    self->Param2 = PANEL_COLLISION_PARAM2;
    self->Timer2 = BATTLE_OBJ_TIMER2_SPAWN_COLLISION;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    u32 param1 = self->Param1;
    if (param1 == 0) {
        return;
    }

    self->CurAction = CUR_ACTION_WAIT_ANIM;
    if (param1 == BATTLE_OBJECT_PARAM1_NONE) {
        return;
    }

    call_sub_80C673A_battle_spawnPanelCollisionObject(self);
}

/* battle_spawnPanelCollisionObject(r5 = object) */
Next battle_spawnPanelCollisionObject(void) {
    u32 saved_r4 = R4; /* the original preserves r4 and r7 across its callees */
    u32 saved_r7 = R7;
    u32 saved_lr = LR;
    spawn_panel_collision_object(G(BattleObject, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_objectHitReact ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
PanelRegion update_object_panel_region(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 present_collision_data(BattleObject *battle_object);
panel_step_result step_object_panel_x(BattleObject *object, BattleObject *object_addr);
void bomb_break_panel_exec_phase(BattleObject *obj, u32 blast_tick_arg, u32 *dispatch_value);

/* CurAction is a byte offset into the handler table at off_80C6648 */
enum {
    HIT_ACTION_ADVANCE_PANEL = 0, /* move across panels */
    HIT_ACTION_BREAK_PANEL = 4,   /* the bomb's panel-breaking phase, entered on a hit */
};

/* Process this frame's hits on a battle object, then run its current action.
 * Once the battle is over the object is destroyed instead.
 * The blast tick, dispatch value and collision slots are shared with the action
 * handler and what it calls, so they are read and written in place. */
void object_hit_react(BattleObject *object, const u32 *blast_tick_slot, u32 *dispatch_value, u32 *collision_slot) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    CollisionData *collision = object->CollisionDataPtr;
    *collision_slot = (uintptr_t)collision;
    if (collision->FlagsFromCollision != 0) {
        if (object->CurAction == HIT_ACTION_BREAK_PANEL) {
            /* already reacting: just drop the collision region */
            clear_collision_region_object_clearCollisionRegion(object);
        } else {
            update_object_panel_region(object);
            object->CurAction = HIT_ACTION_BREAK_PANEL;
            object->CurPhaseAndPhaseInitialized = 0;
        }
    }

    if (check_battle_over().result == 0) {
        /* what the action handler leaves in the dispatch value goes to the collision update */
        switch (object->CurAction) {
        case HIT_ACTION_ADVANCE_PANEL:
            *dispatch_value = step_object_panel_x(object, object).secondary;
            break;
        case HIT_ACTION_BREAK_PANEL:
            /* starts as the handler's table entry; the phase handler may replace it */
            *dispatch_value = off_80C6648[1];
            bomb_break_panel_exec_phase(object, *blast_tick_slot, dispatch_value);
            break;
        default: /* no such entry in the handler table */
            break;
        }

        present_collision_data(object);
        return;
    }

    /* battle over: remove the object */
    clear_collision_region_object_clearCollisionRegion(object);
    object->Flags &= ~OBJECT_FLAG_VISIBLE; /* object header flag cleared when the object is destroyed */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_objectHitReact(r5 = battle object); r7 is preserved */
Next battle_objectHitReact(void) {
    u32 saved_r7 = R7, saved_r4 = R4;
    u32 return_addr = LR;
    object_hit_react(G(BattleObject, R5), &R2, &R1, &R7);
    R7 = saved_r7;
    LR = return_addr;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_advancePanelXStep_80C6650 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80C6650(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_80C6650(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Header flag cleared when the object moves off the field. */
enum { OBJECT_FLAG_OFF_FIELD_CLEARED = 0x02 };

/* Values the step leaves behind for its caller. */

/* Advance the object by its X velocity (counted in whole panels), refresh its
 * position and collision panels, and destroy it if the new panel is invalid. */
panel_step_result step_object_panel_x(BattleObject *object, BattleObject *object_addr) {
    object->PanelX += object->XVelocity;

    call_object_setCoordinatesFromPanels_sub_80C6650(object_addr);
    update_collision_panels_object_updateCollisionPanels(object_addr);

    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(object_addr);
    if (panel.resultX != 0) {
        return (panel_step_result){panel.resultY, (uintptr_t)object_addr};
    }

    /* Off the field: drop the collision region, clear header flag OFF_FIELD_CLEARED
     * and switch to the destroy state. */
    call_object_clearCollisionRegion_sub_80C6650(object_addr);

    object->Flags &= ~OBJECT_FLAG_VISIBLE; /* Header flag cleared when the object moves off the field */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    return (panel_step_result){OBJECT_FLAG_OFF_FIELD_CLEARED, (uintptr_t)object_addr};
}

/* battleObject_advancePanelXStep_80C6650(r5 = battle object) */
Next battleObject_advancePanelXStep_80C6650(void) {
    u32 return_addr = LR, caller_r4 = R4, caller_r6 = R6;
    panel_step_result result = step_object_panel_x(G(BattleObject, R5), G(BattleObject, R5));
    R1 = result.secondary;
    R5 = result.battle_object;
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_bombBreakPanelExecPhase ── */
void bomb_break_panel_phase(BattleObject *bomb);
u32 bomb_blast_tick(u32 r2, BattleObject *obj);

/* Byte offsets of the bomb's phase handlers, as stored in CurPhase. */
enum { PHASE_BREAK_PANEL = 0, PHASE_BLAST_TICK = 4 };

/* The blast tick plays its hit sound every 8 ticks. */
enum { BLAST_SOUND_TICK_MASK = 7 };

/* Run the current phase of a panel-breaking bomb: break the panel under it,
 * then tick the blast. *dispatch_value holds the phase handler's address, as
 * loaded from the handler table; the blast tick replaces it with its result. */
void bomb_break_panel_exec_phase(BattleObject *obj, u32 blast_tick_arg, u32 *dispatch_value) {
    u32 phase = obj->CurPhase;

    *dispatch_value = off_80C6690[phase / sizeof(*off_80C6690)]; /* Table of phase handler addresses */

    switch (phase) {
    case PHASE_BREAK_PANEL:
        bomb_break_panel_phase(obj);
        break;
    case PHASE_BLAST_TICK:
        *dispatch_value = BLAST_SOUND_TICK_MASK;
        *dispatch_value = bomb_blast_tick(blast_tick_arg, obj);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

/* battle_bombBreakPanelExecPhase(r5 = battle object); results are the phase handler's */
Next battle_bombBreakPanelExecPhase(void) {
    bomb_break_panel_exec_phase(G(BattleObject, R5), R2, &R1);
    RETURN_TO_CALLER();
}

/* ── battle_bombBreakPanelPhase ── */
u32 get_panel_parameters(u32 panelX, u32 panelY);
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);
u32 refresh_collision_reapply_element(BattleObject *object, BattleObject *object_addr);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    BREAKER_BOMB_PANEL_SOLID = 0x10, /* panel parameter bit */
    BREAKER_BOMB_PANEL_TYPE = 6,     /* panel type that the bomb leaves behind */
    BREAKER_BOMB_REGION = 1,
    BREAKER_BOMB_EFFECT = 0x23, /* effect parameter */
    BREAKER_BOMB_BLAST_FRAMES = 12,
    BREAKER_BOMB_NEXT_PHASE = 4,
};

/* The bomb goes off: change its panel (once, noted in ExtraWord6c), give it its collision, show the blast with
 * its sound and go on to the next phase. */
void bomb_break_panel_phase(BattleObject *bomb) {
    if (bomb->ExtraWord6c == 0) {
        bomb->ExtraWord6c = 1;
        if ((get_panel_parameters(bomb->PanelX, bomb->PanelY) & BREAKER_BOMB_PANEL_SOLID) != 0) {
            set_panel_type_object_setPanelType(bomb->PanelX, bomb->PanelY, BREAKER_BOMB_PANEL_TYPE);
        }
    }
    refresh_collision_reapply_element(bomb, bomb);
    set_collision_region_object_setCollisionRegion(bomb, BREAKER_BOMB_REGION);
    spawn_effect_object_0(bomb->XCoord, bomb->YCoord, bomb->ZCoord, BREAKER_BOMB_EFFECT);
    play_sound_effect(SOUND_HIT_BOMB_1, 0);
    bomb->Timer = BREAKER_BOMB_BLAST_FRAMES;
    bomb->CurPhaseAndPhaseInitialized = BREAKER_BOMB_NEXT_PHASE;
}

/* battle_bombBreakPanelPhase(r5 = battle object) */
Next battle_bombBreakPanelPhase(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    bomb_break_panel_phase(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_bombBlastTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_bombBlastTick(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 apply_queued_damage_entries(BattleObject *object, u32 last_result);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_object_bombBlastTick(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

enum {
    HIT_SOUND_INTERVAL_MASK = 7 /* the hit sound plays when these frame counter bits are clear */
};

/* One frame of a bomb's blast. A hit sound plays every 8 frames, and the queued
 * damage is applied when Timer2 runs out. When Timer runs out, the blast either
 * restarts its phase (Param2 counts the repeats left) or is destroyed. */
u32 bomb_blast_tick(u32 sound_param, BattleObject *obj) {
    /* the sound interval mask is the result unless a later call replaces it */
    u32 result = HIT_SOUND_INTERVAL_MASK;

    u32 frame = obj->ExtraWord68++;
    if ((frame & HIT_SOUND_INTERVAL_MASK) == 0) {
        call_PlaySoundEffect_object_bombBlastTick(SOUND_HIT_BOMB_1, sound_param);
    }

    if (--obj->Timer2 == 0) {
        result = apply_queued_damage_entries(obj, result);
    }

    if (obj->Timer-- == 0) {
        if (--obj->Param2 != 0) {
            /* start the blast phase over */
            obj->CurPhaseAndPhaseInitialized = 0;
        } else {
            result = call_object_clearCollisionRegion_object_bombBlastTick(obj);
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        }
    }

    return result;
}

Next object_bombBlastTick(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = bomb_blast_tick(R2, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_refreshCollisionReapplyElement ── */
/* Fixed hit parameters for the collision refresh: the callee's hit_modifier_base, self_table_arg and target_table_arg. */
enum {
    FIXED_HIT_MODIFIER_BASE = 1,
    FIXED_SELF_TABLE_ARG = 4,
    FIXED_TARGET_TABLE_ARG = 5,
};

u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 battle_object_set_element(BattleObject *object, u32 element);

/* Refresh the battle object's collision record with the fixed hit parameters, then write its
 * stored element back into the collision data. Returns the object address unchanged. */
u32 refresh_collision_reapply_element(BattleObject *object, BattleObject *object_addr) {
    update_collision_data(object_addr, FIXED_HIT_MODIFIER_BASE, FIXED_SELF_TABLE_ARG, FIXED_TARGET_TABLE_ARG);
    battle_object_set_element(object_addr, object->Element);
    return (uintptr_t)object_addr;
}

/* battle_refreshCollisionReapplyElement(battle object) -> the object address (unchanged) */
Next battle_refreshCollisionReapplyElement(void) {
    R5 = refresh_collision_reapply_element(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_collectFrontPanelRegion_80C673A ── */
enum {
    FRONT_PANEL_SHAPE = 4, /* panel region shape collected around the panel in front */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80C673A(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_sub_80C673A;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_80C673A
call_GetAllianceDependentPanelParamArgs_sub_80C673A(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_80C673A){result.param, result.args};
}

PanelRegion get_panel_region(u32 x, u32 y, u32 required_flags, u32 forbidden_flags, u32 shape, u32 alliance,
                             u8 *out_list);

/* Collects the panels of the shape around the panel one step in front of the object that pass
 * its alliance's panel filter. The list goes to the object at +0x64 and the number of panels
 * to ExtraVars. */
PanelRegion update_object_panel_region(BattleObject *object) {
    /* Target panel: the front direction offset by the object's panel X, and its panel Y. */
    u32 front = call_object_getFrontDirection_sub_80C673A(object);
    u32 panel_x = front + object->PanelX;
    u32 panel_y = object->PanelY;

    /* Panel filter for the object's alliance. */
    call_GetAllianceDependentPanelParamArgs_result_sub_80C673A filter =
        call_GetAllianceDependentPanelParamArgs_sub_80C673A(A_off_80C6764, object);

    /* Alliance and direction flip combined give the side the shape is mirrored for. */
    u32 alliance_flip = object->Alliance ^ object->DirectionFlip;
    PanelRegion region = get_panel_region(panel_x, panel_y, filter.param, filter.args, FRONT_PANEL_SHAPE, alliance_flip,
                                          &object->ExtraByte64);

    object->ExtraWord60 = region.count;
    return region;
}

/* Entry point. The flags are set as object_getPanelRegion leaves them. */
Next battle_collectFrontPanelRegion_80C673A(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    PanelRegion region = update_object_panel_region(G(BattleObject, R5));
    R0 = region.count, R1 = region.r1_left;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_applyQueuedDamageEntries ── */
u32 find_object_type_on_panel(u32 panel_x, u32 panel_y);
SpawnedObject_battleObject_spawnType3Child_80C67D8 spawn_type3_object_10(u32 x, u32 y, u32 z, u32 spawn_arg,
                                                                         u32 spawn_params, BattleObject *parent,
                                                                         u32 damage_counter_disabler);

/* A queued damage entry is one byte: panel X in bits 0-2, panel Y in bits 4-7. */
enum { ENTRY_PANEL_X_MASK = 7, ENTRY_PANEL_Y_SHIFT = 4 };

/* Apply the object's queued damage entries, last one first. ExtraWord60 holds the
 * number of entries, and the entries are bytes starting at ExtraByte64. An entry
 * spawns a child object only if the panel lookup returns nonzero (it returns 0
 * when a type-3 object 0x10 already stands on the panel).
 * Returns the last entry's panel Y, or the spawn's init result if that entry
 * spawned; with no entries, returns last_result unchanged. */
u32 apply_queued_damage_entries(BattleObject *object, u32 last_result) {
    u32 remaining = object->ExtraWord60;

    while (remaining != 0) {
        remaining--;

        u32 entry = (&object->ExtraByte64)[remaining];
        u32 panel_x = entry & ENTRY_PANEL_X_MASK;
        u32 panel_y = entry >> ENTRY_PANEL_Y_SHIFT;

        u32 spawn_x = find_object_type_on_panel(panel_x, panel_y);
        last_result = panel_y;
        if (spawn_x != 0) {
            u32 element = object->Element;
            u32 spawn_params = object->Param1 + 1;
            u32 damage = object->DamageAndStaminaDamageCounterDisabler;

            last_result = spawn_type3_object_10(spawn_x, panel_y, element, 0, spawn_params, object, damage).init_result;
        }
    }

    return last_result;
}

/* battle_applyQueuedDamageEntries(r5 = battle object)
 * r4, r5, r6 and r7 come back as they were on entry. */
Next battle_applyQueuedDamageEntries(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = apply_queued_damage_entries(G(BattleObject, R5), R1);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_findObjectTypeOnPanel ── */
/* Walks the battle object list looking for the object of type 3 (low nibble of Type) with Index 0x10
 * standing on panel (panel_x, panel_y). Returns 0 if found, else panel_x unchanged. */

enum {
    OBJECT_TYPE_MASK = 0xF, /* low nibble of Type */
    SEARCHED_OBJECT_TYPE = 3,
    SEARCHED_OBJECT_INDEX = 0x10
};

u32 find_object_type_on_panel(u32 panel_x, u32 panel_y) {
    BattleObjectsLinkedListSentinel *node = &eBattleObjectsLinkedListStart;

    for (;;) {
        node = node->Next;                               /* advance to the next object in the list */
        if (node == &eBattleObjectsLinkedListSentinel) { /* end of list: no match */
            return panel_x;
        }

        BattleObject *obj = (BattleObject *)(node + 1); /* the object follows its list node header */
        u32 type = obj->Type & OBJECT_TYPE_MASK;

        if (type == SEARCHED_OBJECT_TYPE && obj->Index == SEARCHED_OBJECT_INDEX && panel_x == obj->PanelX &&
            panel_y == obj->PanelY) {
            return 0; /* found the object on this panel */
        }
    }
}

Next battle_findObjectTypeOnPanel(void) {
    u32 res = find_object_type_on_panel(R0, R1);
    R0 = res;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3Child_80C67D8 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize_sub_80C67D8(BattleObject *object, u32 panelX, u32 panelY,
                                                               u32 element, BattleObject *relatedObject,
                                                               u32 damageCounterDisabler) {
    return basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

enum { SPAWNED_OBJECT_INDEX_sub_80C67D8 = 0x10 };

/* What the spawner leaves behind: the new object, the init result (or x if
 * nothing ran the initializer), and the position and parent passed through. */

/* Spawn type-3 battle object 0x10 at (x, y, z) and, if a slot was free,
 * initialise it from the spawning object (parent). */
SpawnedObject_battleObject_spawnType3Child_80C67D8 spawn_type3_object_10(u32 x, u32 y, u32 z, u32 spawn_arg,
                                                                         u32 spawn_params, BattleObject *parent,
                                                                         u32 damage_counter_disabler) {
    SpawnedBattleObject spawn = spawn_type3(SPAWNED_OBJECT_INDEX_sub_80C67D8, y, z, spawn_arg, spawn_params);
    SpawnedObject_battleObject_spawnType3Child_80C67D8 result;

    result.object = spawn.object;
    result.init_result = x; /* stays x if nothing was spawned */
    result.y = y;
    result.z = z;
    result.parent = (uintptr_t)parent;

    if (result.object != 0) {
        result.init_result =
            call_BasicBattleObjectInitialize_sub_80C67D8(result.object, x, y, z, parent, damage_counter_disabler);
    }
    return result;
}

/* battleObject_spawnType3Child_80C67D8(r0 = x, r1 = y, r2 = z, r3, r4 = spawn params, r5 = parent,
 * r6 = damage counter disabler) -> r0 = new object */
Next battleObject_spawnType3Child_80C67D8(void) {
    SpawnedObject_battleObject_spawnType3Child_80C67D8 spawned =
        spawn_type3_object_10(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R0 = (u32)(uintptr_t)spawned.object;
    R1 = spawned.init_result;
    R2 = spawned.y;
    R3 = spawned.z;
    R5 = spawned.parent;
    RETURN_TO_CALLER();
}

/* ── t3_0x11_80C67F8 ── */
void init_timed_collision_spawner(BattleObject *object_addr, BattleObject *object);
SpawnerResult update_timed_collision_spawner(BattleObject *obj, BattleObject *obj_addr);
u32 release_battle_object_object_genericDestroy(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of the timed collision spawner: run the handler for its
 * current state, then update its sprite. */
static void update_object_t3_0x11_80C67F8(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_timed_collision_spawner(object, object);
        break;
    case CUR_STATE_UPDATE:
        update_timed_collision_spawner(object, object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        /* the handler table has only these three states */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x11_80C67F8(r5 = battle object); the object pointer is kept. */
Next t3_0x11_80C67F8(void) {
    u32 object = R5;
    update_object_t3_0x11_80C67F8(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initTimedCollisionSpawner_80C681C ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnerResult update_timed_collision_spawner(BattleObject *obj, BattleObject *obj_addr);

#define SPAWNER_SPRITE_LOAD_FLAGS 0x80
#define SPAWNER_SPRITE_CATEGORY   0x14
#define SPAWNER_SPRITE_INDEX      0x12
#define SPAWNER_SPAWN_SOUND       0xBB

/* Initialize a timed collision spawner object: set up its sprite (without a shadow),
 * place it on its panel, play its sound, switch to the update state and run the
 * first update right away. */
void init_timed_collision_spawner(BattleObject *object_addr, BattleObject *object) {
    load_object_sprite_sprite_load(SPAWNER_SPRITE_LOAD_FLAGS, SPAWNER_SPRITE_CATEGORY, SPAWNER_SPRITE_INDEX,
                                   (ObjectHeader *)object_addr);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object_addr);
    set_sprite_no_shadow((ObjectHeader *)object_addr);

    object->Flags |= OBJECT_FLAG_VISIBLE;

    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* forces the animation to be (re)loaded */

    set_coordinates_from_panels(object_addr);
    /* the sound call's second argument is the same value as the sprite index */
    play_sound_effect(SPAWNER_SPAWN_SOUND, SPAWNER_SPRITE_INDEX);

    /* also resets the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* first update */
    update_timed_collision_spawner(object_addr, object_addr);
}

/* battleObject_initTimedCollisionSpawner_80C681C(r5 = object) */
Next battleObject_initTimedCollisionSpawner_80C681C(void) {
    init_timed_collision_spawner(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateTimedCollisionSpawner ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 out_1, out_2, out_3, out_4, out_5, out_6, out_7;
} call_object_spawnCollisionRegion_result_battle_updateTimedCollisionSpawner;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_updateTimedCollisionSpawner
call_object_spawnCollisionRegion_battle_updateTimedCollisionSpawner(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                    BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_updateTimedCollisionSpawner){
        region.panel_x, region.panel_y, region.element, r4, (u32)(uintptr_t)region.template_object, r6, r7};
}

#define SPAWNER_PHASE_SPAWNING  0
#define SPAWNER_PHASE_LINGERING 4
#define SPAWNER_SPAWN_INTERVAL  7 /* frames between collision regions */
#define SPAWNER_SPAWN_COUNT     3
#define SPAWNER_LINGER_FRAMES   0x14 /* wait after the last region before despawning */
#define SPAWNER_REGION_PARAMS   0x0A05FF01

/* the handler's return value, plus what the last flag-setting instructions saw */

static SpawnerResult spawner_result(u32 value, u32 cmp_lhs, u32 cmp_rhs, u32 nz_value) {
    SpawnerResult result;
    result.value = value;
    result.cmp_lhs = cmp_lhs;
    result.cmp_rhs = cmp_rhs;
    result.nz_value = nz_value;
    return result;
}

/* Wait out the linger timer, then mark the spawner object for destruction. */
static SpawnerResult linger_then_destroy(BattleObject *obj) {
    u32 timer = obj->Timer;
    u32 remaining = timer - 1;

    obj->Timer = remaining;
    if (timer > 1) {
        return spawner_result(remaining, timer, 1, remaining);
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return spawner_result(CUR_STATE_DESTROY, timer, 1, CUR_STATE_DESTROY);
}

/* Spawns three collision regions on the object's panel, one every 7 frames,
 * then lingers for a while and destroys itself. obj_addr is the object's
 * guest address, passed on to the spawned region. */
SpawnerResult update_timed_collision_spawner(BattleObject *obj, BattleObject *obj_addr) {
    u32 timer, damage, spawn_index, region_type, panel_x, panel_y, element, spawned;

    if (obj->CurPhase != SPAWNER_PHASE_SPAWNING) {
        return linger_then_destroy(obj);
    }

    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* count down to the next region */
    timer = obj->Timer;
    obj->Timer = timer - 1;
    if (timer > 1) {
        return spawner_result(timer - 1, timer, 1, timer - 1);
    }
    obj->Timer = SPAWNER_SPAWN_INTERVAL;

    damage = obj->DamageAndStaminaDamageCounterDisabler;
    spawn_index = obj->Timer2;
    region_type = dword_80C68AC[spawn_index]; /* per-spawn table entry */
    panel_x = obj->PanelX;
    panel_y = obj->PanelY;
    element = obj->Element;
    call_object_spawnCollisionRegion_battle_updateTimedCollisionSpawner(
        panel_x, panel_y, element, 0, SPAWNER_REGION_PARAMS, obj_addr, damage, region_type);

    spawned = obj->Timer2 + 1;
    obj->Timer2 = spawned;
    if (spawned < SPAWNER_SPAWN_COUNT) {
        return spawner_result(spawned, spawned, SPAWNER_SPAWN_COUNT, spawned - SPAWNER_SPAWN_COUNT);
    }

    /* last region spawned: start lingering (counts its first frame right away) */
    obj->CurPhaseAndPhaseInitialized = SPAWNER_PHASE_LINGERING;
    obj->Timer = SPAWNER_LINGER_FRAMES;
    return linger_then_destroy(obj);
}

/* battle_updateTimedCollisionSpawner: the battle object is the one passed in */
Next battle_updateTimedCollisionSpawner(void) {
    SpawnerResult result = update_timed_collision_spawner(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnType17PanelHit ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    T3_OBJECT_PANEL_HIT = 0x11 /* type-3 battle object index of the panel hit */
};

/* Spawn the panel hit battle object on a panel, owned by `parent`.
 * The new object takes the parent's alliance, the given element and damage word, and keeps a
 * pointer back to the parent.
 * Returns the parent's alliance if the object was spawned, otherwise panelX (no free object
 * slot). */
u32 spawn_panel_hit(u32 panelX, u32 panelY, u32 element, u32 z, u32 spawnParams, BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(T3_OBJECT_PANEL_HIT, panelY, element, z, spawnParams);
    BattleObject *hit;
    u32 alliance;

    if (spawned.object == NULL) {
        return panelX;
    }

    hit = spawned.object;
    hit->PanelX = panelX;
    hit->PanelY = panelY;
    hit->Element = element;
    alliance = parent->Alliance;
    hit->Alliance = alliance;
    hit->DamageAndStaminaDamageCounterDisabler = damage;
    hit->RelatedObject1Ptr = parent;
    return alliance;
}

/* object_spawnType17PanelHit(r0 = panel X, r1 = panel Y, r2 = element, r3, r4,
 * r5 = parent object, r6 = damage) -> r1, r5 = parent object */
Next object_spawnType17PanelHit(void) {
    u32 parent = R5;
    R1 = spawn_panel_hit(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent; /* the parent object stays in r5 for the caller */
    RETURN_TO_CALLER();
}

/* ── t3_0x12_80C6946 ── */
/* t3_0x12_80C6946: dispatch the battle object's current state handler.
 * CurState is a byte offset into the three-entry handler table (init, step
 * tick, destroy), and the matching handler is called with the object. */

void init_battle_object_on_panel(BattleObject *obj);
void battle_object_step_tick(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

static void run_state_handler_t3_0x12_80C6946(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_on_panel(obj);
        break;
    case CUR_STATE_UPDATE:
        battle_object_step_tick(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        /* no handler past the end of the table */
        break;
    }
}

/* t3_0x12_80C6946(the battle object in the object register) */
Next t3_0x12_80C6946(void) {
    u32 saved_r7 = R7;
    run_state_handler_t3_0x12_80C6946(G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectInitSpawnCollision_80C6964 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
FrontDirection front_direction_of(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 present_collision_data(BattleObject *battle_object);

enum {
    TYPE_RECORD_SIZE = 6,             /* bytes per variant in the type record table */
    SPAWN_SELF_COLLISION_TYPE = 0x3D, /* index of the object's own collision type flags */
    SPAWN_TARGET_COLLISION_TYPE = 5,  /* index of the collision type flags it targets */
    SPAWN_HIT_MODIFIER = 0
};

/* Places a battle object on its panel, sets its facing and collision data, and
 * presents that collision data. If no collision data could be created, frees
 * the object's memory instead. */
void init_battle_object_on_panel(BattleObject *obj) {
    /* Convert the panel position to screen coordinates. */
    u32 panel_column = obj->PanelX;
    u32 panel_row = obj->PanelY;
    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(panel_column, panel_row);
    obj->XCoord = coords.x;
    obj->YCoord = coords.y;

    /* Point the extra vars at this variant's type record. */
    u32 variant = obj->Param1;
    obj->ExtraWord60 = A_byte_80C68D4 + variant * TYPE_RECORD_SIZE;

    /* Face the object in its default direction. */
    obj->XVelocity = front_direction_of(obj).facing_multiplier;

    /* Allocate collision data; free the object if that fails. */
    CollisionData *created = create_collision_data(obj).data;
    if (created == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    /* Set up the collision data, clear its primary element, and present it. */
    setup_collision_data(created, obj, obj, SPAWN_SELF_COLLISION_TYPE, SPAWN_TARGET_COLLISION_TYPE, SPAWN_HIT_MODIFIER);
    CollisionData *collision_data = obj->CollisionDataPtr;
    collision_data->PrimaryElement = 0;
    present_collision_data(obj);

    /* Hand the object over to the update state. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_objectInitSpawnCollision_80C6964(r5 = object) */
Next battle_objectInitSpawnCollision_80C6964(void) {
    u32 saved_r4 = R4;
    init_battle_object_on_panel(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_object_stepTick_80C69AC ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 object_read_flags(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 battle_stepObjectXByVelocityAndDestroyIfInvalidPanel(BattleObject *object);
void run_despawn_phase(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

enum { FLYING_SHOT_LANDED = 0x100 }; /* object flag: it has hit something */

/* CurAction values (byte offsets into the handler table) */
enum { FLYING_SHOT_FLY = 0, FLYING_SHOT_DESPAWN = 4 };

/* Per-frame update of a flying shot: take its collision off the panels, run its current action and put the
 * collision back. Its first hit switches it to the action that takes it away. */
void battle_object_step_tick(BattleObject *shot) {
    remove_collision_data_object_removeCollisionData(shot);
    spawn_collision_effect(shot);

    if (shot->CollisionDataPtr->FlagsFromCollision != 0 && (object_read_flags(shot) & FLYING_SHOT_LANDED) == 0) {
        object_set_flag1(FLYING_SHOT_LANDED, shot);
        shot->CurAction = FLYING_SHOT_DESPAWN;
        shot->CurPhaseAndPhaseInitialized = 0;
    }

    switch (shot->CurAction) {
    case FLYING_SHOT_FLY:
        battle_stepObjectXByVelocityAndDestroyIfInvalidPanel(shot);
        break;
    case FLYING_SHOT_DESPAWN:
        run_despawn_phase(shot);
        break;
    default: /* past the handler table */
        break;
    }
    present_collision_data(shot);
}

/* battle_object_stepTick_80C69AC(r5 = battle object) */
Next battle_object_stepTick_80C69AC(void) {
    u32 saved_r7 = R7;
    battle_object_step_tick(G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepObjectXByVelocityAndDestroyIfInvalidPanel_80C6A08 ── */
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    RESULT_OBJECT_DESTROYED = 2 /* step result: the object was destroyed */
};

/* Advance a battle object along X by its velocity, in panel units. If the panel it lands on
 * is no longer valid, clear its collision region, drop its solid flag, and switch it to the
 * destroy state. Returns the panel check's second value when the object survives, or
 * RESULT_OBJECT_DESTROYED when it is destroyed. */
u32 battle_stepObjectXByVelocityAndDestroyIfInvalidPanel(BattleObject *object) {
    /* Only the low byte of the new panel X is stored. */
    object->PanelX += object->XVelocity;

    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);

    call_object_isValidPanel_result_object_isCurrentPanelValid check = check_current_panel(object);
    if (check.resultX != 0) {
        return check.resultY; /* panel still valid: keep the object alive */
    }

    /* Panel invalid: remove the object from collision, drop its solid flag, and destroy it. */
    clear_collision_region_object_clearCollisionRegion(object);
    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return RESULT_OBJECT_DESTROYED;
}

/* battle_stepObjectXByVelocityAndDestroyIfInvalidPanel_80C6A08(r5 = object) -> r1 */
Next battle_stepObjectXByVelocityAndDestroyIfInvalidPanel_80C6A08(void) {
    u32 return_addr = LR, saved_r4 = R4, saved_r6 = R6;
    R1 = battle_stepObjectXByVelocityAndDestroyIfInvalidPanel(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_object_dispatchPhaseHandler_80C6A34 ── */
void battle_object_destroy(BattleObject *object);
void object_destroySpawnEffectAndDespawn_body(BattleObject *obj);

/* Phases: byte offsets into the handler table */
enum { DESPAWN_PHASE_WITH_EFFECT = 0, DESPAWN_PHASE_DESTROY = 4 };

/* Run the handler of the object's current phase. */
void run_despawn_phase(BattleObject *object) {
    switch (object->CurPhase) {
    case DESPAWN_PHASE_WITH_EFFECT:
        object_destroySpawnEffectAndDespawn_body(object);
        break;
    case DESPAWN_PHASE_DESTROY:
        battle_object_destroy(object);
        break;
    default: /* past the end of the table */
        break;
    }
}

/* battle_object_dispatchPhaseHandler_80C6A34(r5 = battle object) */
Next battle_object_dispatchPhaseHandler_80C6A34(void) {
    run_despawn_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_destroySpawnEffectAndDespawn ── */
void refresh_object_collision_battle_refreshObjectCollisionFromExtraVars_80C6AB8(BattleObject *object);
ObjectFlip read_object_flip(BattleObject *obj);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
PanelEffectsResult panel_effects_values(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Param1: kinds whose effect appears at the object itself instead of on the panels */
enum {
    HITBOX_KIND_0C = 0xC,
    HITBOX_KIND_0E = 0xE,
    HITBOX_KIND_10 = 0x10,
    HITBOX_KIND_11 = 0x11,
    HITBOX_KIND_12 = 0x12,
};
enum { HITBOX_NEXT_PHASE = 4 };

static bool hitbox_effect_is_at_object(u32 kind) {
    return kind == HITBOX_KIND_0C || kind == HITBOX_KIND_0E || kind == HITBOX_KIND_10 || kind == HITBOX_KIND_11 ||
           kind == HITBOX_KIND_12;
}

/* Lets a hitbox take effect, as its parameters say: set up its collision with the region, show the effect, play
 * the sound (if it has one) and go on to the next phase. */
void object_destroySpawnEffectAndDespawn_body(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    const Rec_object_destroySpawnEffectAndDespawn_body_extra *params =
        (const Rec_object_destroySpawnEffectAndDespawn_body_extra *)object->CollisionRefreshParams;

    refresh_object_collision_battle_refreshObjectCollisionFromExtraVars_80C6AB8(object);
    collision->Region = params->unk_00;
    if (hitbox_effect_is_at_object(object->Param1)) {
        u32 flipped = read_object_flip(object).flipped;
        spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord, (flipped << 8) + params->unk_02);
    } else {
        panel_effects_values(collision->PanelX, collision->PanelY, params->unk_02, params->unk_00, object->Alliance,
                             object->ZCoord);
    }
    if (params->unk_04 != 0) {
        play_sound_effect(params->unk_04, 0);
    }
    object->CurPhaseAndPhaseInitialized = HITBOX_NEXT_PHASE;
}

/* object_destroySpawnEffectAndDespawn(r5 = battle object) */
Next object_destroySpawnEffectAndDespawn(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    object_destroySpawnEffectAndDespawn_body(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_object_destroy_80C6AAC ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Retire a battle object: release its collision region, then mark its state as destroyed. */
void battle_object_destroy(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_object_destroy_80C6AAC(r5 = object) -> r1 (0, as object_clearCollisionRegion leaves it) */
Next battle_object_destroy_80C6AAC(void) {
    battle_object_destroy(G(BattleObject, R5));
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── battle_refreshObjectCollisionFromExtraVars_80C6AB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
/* generated wrapper: object_updateCollisionData calls its typed function update_collision_data directly (C values, no guest registers) */
static inline void call_object_updateCollisionData(u32 self_table_arg, u32 target_table_arg, u32 hit_modifier_base,
                                                   BattleObject *obj) {
    update_collision_data(obj, hit_modifier_base, self_table_arg, target_table_arg);
}

u32 battle_object_set_element(BattleObject *object_addr, u32 element);
/* generated wrapper: battleObject_setElement_8019F8C calls its typed function battle_object_set_element directly (C values, no guest registers) */
static inline void call_battleObject_setElement_8019F8C(u32 element, BattleObject *object_addr) {
    battle_object_set_element(object_addr, element);
}

u32 set_collision_status_effect(u8 status, BattleObject *object);
/* generated wrapper: object_setCollisionStatusEffect1 calls its typed function set_collision_status_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionStatusEffect1_battle_refreshObjectCollisionFromExtraVars_80C6AB8(
    u32 status, BattleObject *object) {
    set_collision_status_effect((u8)status, object);
}

/* Collision type table arguments this object uses for itself and for its targets. */
enum {
    SELF_COLLISION_TYPE_battle_refreshObjectCollisionFromExtraVars_80C6AB8 = 4,
    TARGET_COLLISION_TYPE_battle_refreshObjectCollisionFromExtraVars_80C6AB8 = 5
};

/* Refresh an object's collision from its ExtraVars: set up collision data with
 * the ExtraVars hit modifier, re-apply the element, then apply the status-effect
 * collision if ExtraVars names one. */
void refresh_object_collision_battle_refreshObjectCollisionFromExtraVars_80C6AB8(BattleObject *object) {
    Rec_refresh_object_collision_battle_refreshObjectCollisionFromExtraVars_80C6AB8_extraVars *extraVars =
        object->CollisionRefreshParams;
    u8 hitModifier = extraVars->unk_01;
    call_object_updateCollisionData(SELF_COLLISION_TYPE_battle_refreshObjectCollisionFromExtraVars_80C6AB8,
                                    TARGET_COLLISION_TYPE_battle_refreshObjectCollisionFromExtraVars_80C6AB8,
                                    hitModifier, object);

    u8 element = object->Element;
    call_battleObject_setElement_8019F8C(element, object);

    /* Reload ExtraVars: the calls above may have changed the object. */

    extraVars = object->CollisionRefreshParams;
    u8 statusEffect = extraVars->unk_03;
    if (statusEffect != 0) {
        call_object_setCollisionStatusEffect1_battle_refreshObjectCollisionFromExtraVars_80C6AB8(statusEffect, object);
    }
}

/* battle_refreshObjectCollisionFromExtraVars_80C6AB8(r5 = object) */
Next battle_refreshObjectCollisionFromExtraVars_80C6AB8(void) {
    refresh_object_collision_battle_refreshObjectCollisionFromExtraVars_80C6AB8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawn_t3_0x12_80C6ADA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType3 calls its typed function spawn_type3 directly (C values, no guest registers) */
static inline BattleObject *call_object_spawnType3_spawn_t3_0x12_80C6ADA(u32 index, u32 x, u32 y, u32 z, u32 params) {
    return G(BattleObject, spawn_type3(index, x, y, z, params).object);
}

u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                                   BattleObject *relatedObject, u32 damageCounterDisabler) {
    return basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

/* spawn_t3_0x12_80C6ADA (080C6ADA): spawn a type-3 object with ID 0x12, then
 * initialize it with BasicBattleObjectInitialize if the spawn returned a
 * nonzero handle.
 *
 * The original saves its first three arguments and restores them after the
 * spawn, so the outputs carry the entry values back, whatever the spawn
 * returned. */

#define OBJECT_SPAWN_TYPE3_ID 0x12

SpawnT3Result spawn_t3_then_init(u32 owner_obj, u32 spawn_a, u32 spawn_b, u32 arg3, u32 arg4, BattleObject *init_arg,
                                 u32 damage) {
    BattleObject *spawned =
        call_object_spawnType3_spawn_t3_0x12_80C6ADA(OBJECT_SPAWN_TYPE3_ID, spawn_a, spawn_b, arg3, arg4);

    /* Values restored from the saved arguments, which the spawn does not change. */
    SpawnT3Result out;
    out.out_first = owner_obj;
    out.out_second = spawn_a;
    out.out_third = spawn_b;
    out.out_init_arg = (uintptr_t)init_arg;

    /* Zero handle means nothing was spawned, so skip the initialization. */
    if (spawned != 0) {
        /* Initialize the new object: handle first, then the saved arguments,
         * then the extra value the spawn returned. */
        u32 init = call_BasicBattleObjectInitialize(spawned, owner_obj, spawn_a, spawn_b, init_arg, damage);
        /* Only the first result is visible through the wrapper; the other
         * outputs keep the values set above. */
        out.out_first = init;
    }
    return out;
}

/* spawn_t3_0x12_80C6ADA: six arguments in, five results out */
Next spawn_t3_0x12_80C6ADA(void) {
    SpawnT3Result out = spawn_t3_then_init(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = out.out_first;
    R2 = out.out_second;
    R3 = out.out_third;
    R5 = out.out_init_arg;
    RETURN_TO_CALLER();
}
