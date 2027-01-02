/*
 * battle/objects/circle_gun_and_elec_pulse.c
 * The attack objects of CircGun, a second one of DolThdr, and the one of ElcPuls.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x89_80D655C ── */
/* the handlers of off_80D6574 (typed functions, called directly) */
void init_object_drift(BattleObject *object);
void run_cur_action_update(BattleObject *object, u32 sound_param, u32 spawn_z);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of battle object type 3, #0x89 (a drifting object):
 * run the handler for its current state (init drift, run current action, or destroy),
 * then update its sprite, respecting timestop. */
static void update_drift_object(BattleObject *object, u32 palette_record, u32 last_value, bool carry, bool overflow) {
    /* CurState is a byte offset into the table of 4-byte handler pointers */
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_drift(object);
        break;
    case CUR_STATE_UPDATE:
        run_cur_action_update(object, palette_record, last_value);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2110b580) */
        break;
    }
    advance_sprite_timestop((ObjectHeader *)object, (ObjectHeader *)object, object, palette_record, last_value, carry,
                            overflow);
}

/* t3_0x89_80D655C(r5 = battle object); registers and flags are left as the sprite update leaves them */
Next t3_0x89_80D655C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    update_drift_object(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectDrift ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ObjectFlip read_object_flip(BattleObject *obj);
u32 snap_to_panel_raised(BattleObject *object, BattleObject *object_addr, u32 *object_addr_out);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
FrontDirection front_direction_of(BattleObject *obj);
void run_cur_action_update(BattleObject *object, u32 sound_param, u32 spawn_z);

enum {
    DRIFT_SPRITE_LOAD_FLAGS = 0x80,
    DRIFT_SPRITE_CATEGORY = 0x10,
    DRIFT_SPRITE_INDEX = 0x45,
    DRIFT_ANIM = 1,
    DRIFT_FRAMES = 360,
    DRIFT_NO_DIRECTION = 0xFF
};

/* Sets up an object that drifts backwards: sprite, place above its panel, palette (Param3) and velocity. Then runs
 * its first update. */
void init_object_drift(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    load_object_sprite_sprite_load(DRIFT_SPRITE_LOAD_FLAGS, DRIFT_SPRITE_CATEGORY, DRIFT_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    object->CurAnim = DRIFT_ANIM;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    set_sprite_animation_sprite_setAnimation(header, BATTLE_OBJ_ANIM_NONE);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    object->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    u32 left_object; /* not used */
    snap_to_panel_raised(object, object, &left_object);
    set_sprite_palette(object->Param3, header);
    object->XVelocity = 0 - front_direction_of(object).facing_multiplier;
    object->YVelocity = 1;
    object->Timer2 = DRIFT_FRAMES;
    object->DirectionAngle = DRIFT_NO_DIRECTION;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    run_cur_action_update(object, 0, 0);
}

/* battle_initObjectDrift(r5 = battle object) */
Next battle_initObjectDrift(void) {
    u32 saved_r4 = R4;
    init_object_drift(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_runCurActionUpdate ── */
void update_bouncing_attack(BattleObject *self, u32 soundParam, u32 spawnZ);
void wait_clear_related_and_destroy(BattleObject *battleObj);

/* Actions: byte offsets into the handler table */
enum { CIRC_GUN_ACTION_AIM = 0, CIRC_GUN_ACTION_WAIT_AND_DESTROY = 4 };

/* Run the handler of the object's current action. */
void run_cur_action_update(BattleObject *object, u32 sound_param, u32 spawn_z) {
    switch (object->CurAction) {
    case CIRC_GUN_ACTION_AIM:
        update_bouncing_attack(object, sound_param, spawn_z);
        break;
    case CIRC_GUN_ACTION_WAIT_AND_DESTROY:
        wait_clear_related_and_destroy(object);
        break;
    default: /* past the end of the table */
        break;
    }
}

/* object_runCurActionUpdate(r2, r3, r5 = battle object) */
Next object_runCurActionUpdate(void) {
    u32 saved_r4 = R4;
    run_cur_action_update(G(BattleObject, R5), R2, R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_circGunAimAndStep_80D65FC ── */
FindPlayerResult find_player_actor(u32 alliance);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void spawn_linked_type8A(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                         u32 damage, BattleObject *linkFlag);
void hop_to_next_panel_bouncing(BattleObject *obj);
u32 step_along_row(BattleObject *obj);

enum {
    NO_TRAIL = 0xFF,            /* DirectionAngle value while the trail has not started */
    TRIGGER_BUTTON = 1,         /* bit of TimeStopMirrorHeld that starts the trail early */
    PHASE_HOP_ALONG_COLUMN = 0, /* CurPhase is a byte offset into the movement handlers */
    PHASE_STEP_ALONG_ROW = 4,
    BOUNCE_SOUND = 0x10E,
    TRAIL_SPAWN_PARAM_BASE = 0x14
};

/* Move the bouncing attack. Each time it reaches a new panel, drop a linked object on the
 * panel it just left, for as many panels as DirectionAngle counts down. The trail starts
 * when Timer2 runs out or the owner's side presses the trigger button. */
void update_bouncing_attack(BattleObject *self, u32 soundParam, u32 spawnZ) {
    if (self->DirectionAngle == NO_TRAIL) {
        bool startTrail = self->Timer2-- == 0;

        if (!startTrail) {
            BattleObject *player = find_player_actor(self->Alliance).actor;
            if (player != NULL) {
                AIData *aiData = player->AIDataPtr;
                /* the button mask is also what the bounce sound call receives */
                soundParam = TRIGGER_BUTTON;
                startTrail = (aiData->TimeStopMirrorHeld & TRIGGER_BUTTON) != 0;
            }
        }
        if (startTrail) {
            self->DirectionAngle = self->Param2;
        }
    }

    u32 oldPanel = self->PanelXY;
    switch (self->CurPhase) {
    case PHASE_HOP_ALONG_COLUMN:
        hop_to_next_panel_bouncing(self);
        break;
    case PHASE_STEP_ALONG_ROW:
        step_along_row(self);
        break;
    default: /* no other movement phase exists */
        break;
    }

    if (self->PanelXY == oldPanel) {
        return;
    }

    if (self->DirectionAngle == NO_TRAIL) {
        /* no trail yet: just play the bounce sound */
        play_sound_effect(BOUNCE_SOUND, soundParam);
        return;
    }

    self->DirectionAngle--;

    /* spawn the trail object on the panel just left; each one gets its own flag byte */
    u32 spawnParams = (self->Param3 << 16) + (self->Param1 << 2) + TRAIL_SPAWN_PARAM_BASE;
    spawn_linked_type8A(oldPanel & 0xFF, oldPanel >> 8, self->Element, spawnZ, spawnParams, self,
                        self->DamageAndStaminaDamageCounterDisabler,
                        (BattleObject *)(&self->ExtraByte64 + self->ExtraWord60));

    self->ExtraWord60++;

    if (self->DirectionAngle == 0) {
        /* last panel done: hide the object and wait for the animation */
        self->Flags &= ~OBJECT_FLAG_VISIBLE;
        self->CurAction = CUR_ACTION_WAIT_ANIM;
        self->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObject_circGunAimAndStep_80D65FC(r5 = battle object) */
Next battleObject_circGunAimAndStep_80D65FC(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    update_bouncing_attack(G(BattleObject, R5), R2, R3);
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_hopToNextPanelBouncing ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_hopToNextPanelBouncing(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

u32 snap_to_panel_raised(BattleObject *object, BattleObject *object_addr, u32 *object_addr_out);
typedef struct {
    u32 height;
    bool c;
    bool v;
} call_object_snapToPanelRaised_result;
/* generated wrapper: object_snapToPanelRaised calls its typed function snap_to_panel_raised directly (C values, no guest registers) */
static inline call_object_snapToPanelRaised_result call_object_snapToPanelRaised(BattleObject *r5) {
    u32 object_addr;
    u32 result = snap_to_panel_raised(r5, r5, &object_addr);
    return (call_object_snapToPanelRaised_result){
        0x80000, (u32)result + (u32)0x80000 < (u32)result,
        ((~((u32)result ^ (u32)0x80000) & ((u32)result ^ ((u32)result + (u32)0x80000))) >> 31) != 0};
}

static const u32 HOP_SIGNED_MIN = 0x80000000u;
static const u32 HOP_SIGNED_MAX = 0x7FFFFFFFu;

/* Wait for the hop delay to expire, then try the next row in the current direction. */
void hop_to_next_panel_bouncing(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = obj->Param1;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    if ((s32)remaining >= 0) {
        return;
    }

    u32 row_step = obj->YVelocity;
    u32 row = obj->PanelY + row_step;
    u32 column = obj->PanelX;

    if (call_object_isValidPanel_battle_hopToNextPanelBouncing(column, row) != 0) {
        /* Land on the next panel and restart the hop delay. */
        obj->PanelX = column;
        obj->PanelY = row;
        call_object_snapToPanelRaised(obj);
        obj->PhaseInitialized = 0;

        /* Reproduce the carry and overflow from the height adjustment. */
        return;
    }

    /* Bounce off the field boundary and start the next phase immediately. */
    u32 old_step = obj->YVelocity;
    obj->YVelocity = 0u - old_step;
    obj->Timer = 0;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    obj->PhaseInitialized = 1;
}

Next battle_hopToNextPanelBouncing(void) {
    hop_to_next_panel_bouncing(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_stepColumnsAndTurn_80D66E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80D66E2(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

OtherAlliancePanels scan_column_panels(u32 panel_x, u32 alliance, u32 *checked_index);
/* generated wrapper: battle_countAdjacentPanelsOfOtherAlliance_800D5F0 calls its typed function count_column_panels_of_other_alliance directly (C values, no guest registers) */
static inline u32 call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(u32 panel_x, u32 alliance,
                                                                         u32 *checked_index) {
    return scan_column_panels(panel_x, alliance, checked_index).count;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_80D66E2(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

PanelColumnScan scan_panel_column_with_object_get_panel_data_offset_address(u32 object, u8 *panel_id_list,
                                                                            u32 wanted_set, u32 wanted_clear,
                                                                            u32 *object_get_panel_data_offset_address,
                                                                            u32 *checked_index_value);

u32 snap_to_panel_raised(BattleObject *object, BattleObject *object_addr, u32 *object_addr_out);
/* generated wrapper: object_snapToPanelRaised calls its typed function snap_to_panel_raised directly (C values, no guest registers) */
static inline void call_object_snapToPanelRaised_sub_80D66E2(BattleObject *r5) {
    u32 object_addr;
    snap_to_panel_raised(r5, r5, &object_addr);
}

enum {
    REVERSED_PHASE_INITIALIZED = 1,                              /* PhaseInitialized value left after turning around */
    PANEL_LIST_SIZE_battleObject_stepColumnsAndTurn_80D66E2 = 4, /* room for the IDs of the panels of one column */
    COLUMN_PANEL_COUNT = 3 /* every panel of the column passes the filter: blocked */
};

/* One frame of an object that steps column by column along its X velocity,
 * waiting Param1 frames between steps and turning around when it can't go on.
 * Returns the remaining wait while counting down, 0 after a step, and
 * REVERSED_PHASE_INITIALIZED after turning around.
 * checked_index is updated by the panel scans; it stays as it is when there is none. */
u32 step_along_row_with_checked_index(BattleObject *obj, u32 *checked_index) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = obj->Param1;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Wait until the step timer runs out */
    u32 timer = obj->Timer;
    obj->Timer = timer - 1;
    if (timer != 0) {
        return timer - 1;
    }

    u8 panel_list[PANEL_LIST_SIZE_battleObject_stepColumnsAndTurn_80D66E2];
    u32 target_x;
    u32 target_y;
    bool can_step = true;

    /* When moving against the front direction, the next column must also pass the
     * adjacent-panel check against the other alliance */
    u32 front = call_object_getFrontDirection_sub_80D66E2(obj);
    u32 velocity = obj->XVelocity;
    if (front != velocity) {
        u32 next_x = obj->PanelX + velocity;
        u32 alliance = obj->Alliance;
        can_step = call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(next_x, alliance, checked_index) != 0;
    }

    if (can_step) {
        target_x = obj->XVelocity + obj->PanelX;
        target_y = obj->PanelY;
        can_step = call_object_isValidPanel_sub_80D66E2(target_x, target_y) != 0;
    }

    if (can_step) {
        /* Per-alliance panel filter: a pair of words for each side */
        const Rec_byte_80D676C *filter = &byte_80D676C[obj->Alliance];
        u32 required = filter->unk_00;
        u32 forbidden = filter->unk_04;
        u32 panel_data_offset_address = required;
        *checked_index = forbidden;
        PanelColumnScan scan = scan_panel_column_with_object_get_panel_data_offset_address(
            target_x, panel_list, required, forbidden, &panel_data_offset_address, checked_index);
        can_step = scan.count != COLUMN_PANEL_COUNT;
    }

    u32 result;
    if (can_step) {
        /* Move onto the target panel and restart the wait */
        obj->PanelX = target_x;
        obj->PanelY = target_y;
        call_object_snapToPanelRaised_sub_80D66E2(obj);
        result = 0;
        obj->PhaseInitialized = result;
    } else {
        /* Blocked: reverse direction and go back to phase 0 */
        obj->XVelocity = 0 - obj->XVelocity;
        obj->Timer = 0;
        obj->CurPhase = 0;
        result = REVERSED_PHASE_INITIALIZED;
        obj->PhaseInitialized = result;
    }

    return result;
}

/* The same for callers that do not need checked_index. */
u32 step_along_row(BattleObject *obj) {
    u32 checked_index = 0;
    return step_along_row_with_checked_index(obj, &checked_index);
}

/* battleObject_stepColumnsAndTurn_80D66E2(r5 = battle object) -> r0 */
Next battleObject_stepColumnsAndTurn_80D66E2(void) {
    R0 = step_along_row_with_checked_index(G(BattleObject, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitClearRelatedAndDestroy ── */
/* ExtraVars of this battle object, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u32 HoldOff; /* nonzero holds off starting the wait */
} WaitClearExtraVars;

/* Wait 30 frames, then clear the related object's header flags and put this battle object
 * into its destroy state. A nonzero word in ExtraVars holds off starting the wait. */
void wait_clear_related_and_destroy(BattleObject *battleObj) {
    if (battleObj->PhaseInitialized == 0) {
        const WaitClearExtraVars *extraVars = (const WaitClearExtraVars *)battleObj->ExtraVars;
        if (extraVars->HoldOff != 0) {
            return;
        }
        battleObj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        battleObj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 framesLeft = battleObj->Timer - 1;
    battleObj->Timer = framesLeft;
    if (framesLeft < 0) {
        /* Time is up: remove the related object and destroy this one. */
        battleObj->RelatedObject1Ptr->Flags = 0;
        battleObj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_objectWaitClearRelatedAndDestroy(r5 = battle object) */
Next battle_objectWaitClearRelatedAndDestroy(void) {
    wait_clear_related_and_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType3Object89AtPanelAndSetByte_80D67A6 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_OBJECT_INDEX_battle_spawnType3Object89AtPanelAndSetByte_80D67A6 =
        0x89 /* type-3 object that this function spawns */
};

/* Spawn type-3 object 0x89 on behalf of `parent`, on the given panel with the given element and
 * damage. The new object keeps a pointer to `activeFlag`, and that byte is set to 1.
 * The x, y, z and params values are handed straight to the spawner. */
void spawn_type3_object_89(u32 panelX, u32 panelY, u32 element, u32 spawnX, u32 spawnY, u32 spawnZ, u32 spawnParams,
                           u32 damage, BattleObject *parent, BattleObject *activeFlag) {
    SpawnedBattleObject spawn = spawn_type3(SPAWNED_OBJECT_INDEX_battle_spawnType3Object89AtPanelAndSetByte_80D67A6,
                                            spawnX, spawnY, spawnZ, spawnParams);
    BattleObject *object = spawn.object;

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->RelatedObject1Ptr = activeFlag;
        activeFlag->Flags = 1;

        object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
}

/* battle_spawnType3Object89AtPanelAndSetByte_80D67A6(r0 = panel X, r1 = panel Y, r2 = element, r1-r4 = spawner arguments,
 * r5 = parent object, r6 = damage, r7 = active flag pointer) */
Next battle_spawnType3Object89AtPanelAndSetByte_80D67A6(void) {
    u32 parent = R5;
    spawn_type3_object_89(R0, R1, R2, R1, R2, R3, R4, R6, G(BattleObject, parent), G(BattleObject, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── object_snapToPanelRaised ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_snapToPanelRaised(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

/* Height an object is raised above its panel (16.16 fixed point: 8 pixels). */
#define PANEL_RAISE_HEIGHT 0x80000

/* Snap the object to its current panel, lifted off the floor: Z is set to the raise
 * height and Y is shifted by the same amount. Returns the panel's Y before the shift.
 * The object address is handed back through object_addr_out, as the original leaves it
 * in the same place for the caller.
 * Y and Z are 16.16 fixed-point values, so they are accessed as full 32-bit words
 * starting at the Y and Z members. */
u32 snap_to_panel_raised(BattleObject *object, BattleObject *object_addr, u32 *object_addr_out) {
    call_object_setCoordinatesFromPanels_object_snapToPanelRaised(object_addr);

    u32 *fixed_y = (u32 *)&object->YFraction;
    u32 *fixed_z = (u32 *)&object->Z;
    u32 panel_y = *fixed_y;
    *fixed_y = panel_y + PANEL_RAISE_HEIGHT;
    *fixed_z = PANEL_RAISE_HEIGHT;
    *object_addr_out = (uintptr_t)object_addr;
    return panel_y;
}

Next object_snapToPanelRaised(void) {
    u32 object_addr;
    u32 panel_y = snap_to_panel_raised(G(BattleObject, R5), G(BattleObject, R5), &object_addr);
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── t3_0x8a_80D67EC ── */
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
u32 init_object_and_update(u32 objectAddr, BattleObject *battleObj, ObjectHeader *header, u32 callerPreserved,
                           u32 updateArgA, u32 updateArgB, u32 updateArgC, u32 updateArgD);
void run_object_action_sub_80D685A(BattleObject *object);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Per-frame update of battle object type 3, #0x8A: dispatch on the current
 * state (init, update, destroy), then advance the sprite unless timestop
 * holds it. The init handler also takes values this function only passes on. */
static void update_t3_0x8a_object(BattleObject *object, ObjectHeader *header, u32 objectAddress, u32 callerPreserved,
                                  u32 updateArgA, u32 updateArgB, u32 updateArgC, u32 updateArgD) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_and_update(objectAddress, object, header, callerPreserved, updateArgA, updateArgB, updateArgC,
                               updateArgD);
        break;
    case CUR_STATE_UPDATE:
        run_object_action_sub_80D685A(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        /* no handler: outside the state table */
        break;
    }

    update_sprite_timestop_object_updateSpriteTimestop(header, header, object);
}

/* t3_0x8a_80D67EC(r5 = battle object) */
Next t3_0x8a_80D67EC(void) {
    u32 object = R5;
    update_t3_0x8a_object(G(BattleObject, R5), G(ObjectHeader, R5), R5, R7, R8, R9, R11, R12);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteRaisedOnPanel_80D6810 ── */
/* Names for the arguments of the first-frame setup. The meanings are
 * inferred from the calls they are passed to. */
enum {
    SPRITE_LOAD_FLAGS_battleObject_initSpriteRaisedOnPanel_80D6810 = 0x80, /* sprite_load: flags */
    SPRITE_LOAD_CATEGORY = 0x10,                                           /* sprite_load: sprite category */
    SPRITE_BATTLE_OBJECT = 0x45,   /* sprite_load: sprite index in the category */
    SFX_BATTLE_OBJECT_SPAWN = 0xBD /* spawn sound effect ID */
};

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 snap_to_panel_raised(BattleObject *object, BattleObject *object_addr, u32 *object_addr_out);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_object_action_sub_80D685A(BattleObject *object);

/* First-frame setup of a battle object: load its sprite, face it the right way,
 * place it on its panel, play the spawn sound, then switch to the update state
 * and run the first update immediately.
 *
 * objectAddr, battleObj and header are the same object, taken by the entry
 * point. The four update arguments are not used here. Returns callerPreserved
 * unchanged. */
u32 init_object_and_update(u32 objectAddr, BattleObject *battleObj, ObjectHeader *header, u32 callerPreserved,
                           u32 updateArgA, u32 updateArgB, u32 updateArgC, u32 updateArgD) {
    /* Load the sprite for this object */
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_initSpriteRaisedOnPanel_80D6810, SPRITE_LOAD_CATEGORY,
                                   SPRITE_BATTLE_OBJECT, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Start animation 1; the mismatched copy makes it restart */
    battleObj->CurAnim = 1;
    battleObj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    /* Make the object visible */
    header->Flags |= OBJECT_FLAG_VISIBLE;

    ObjectFlip flip = read_object_flip(battleObj);
    set_sprite_flip_sprite_setFlip(flip.flipped, objectAddr);

    u32 snappedObject;
    snap_to_panel_raised(battleObj, battleObj, &snappedObject);

    /* Param1 is the lifetime timer, Param3 the sprite palette */
    battleObj->Timer = battleObj->Param1;
    set_sprite_palette(battleObj->Param3, header);

    /* Play the spawn sound, passing the panel's pixel X (the whole part of the
     * object's X position) */
    play_sound_effect(SFX_BATTLE_OBJECT_SPAWN, battleObj->X >> 16);

    battleObj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    run_object_action_sub_80D685A(battleObj);

    return callerPreserved;
}

/* battleObject_initSpriteRaisedOnPanel_80D6810: object address in R5, caller's R7 preserved */
Next battleObject_initSpriteRaisedOnPanel_80D6810(void) {
    u32 result = init_object_and_update(R5, G(BattleObject, R5), G(ObjectHeader, R5), R7, R8, R9, R11, R12);
    R7 = result;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurActionHandler_80D685A ── */
void wait_timer_then_act4(BattleObject *obj, u32 *oldTimer);
FallIntoHoleResult fall_into_hole_destroy(BattleObject *self);

/* CurAction values: byte offsets of the two action handlers */
enum {
    ACTION_WAIT_TIMER = 0,
    ACTION_FALL_INTO_HOLE = 4,
};

/* Run the object's current action: wait for its timer to expire, or
 * destroy it (falling into a hole if it ended up on one). */
void run_object_action_sub_80D685A(BattleObject *object) {
    u32 oldTimer;

    switch (object->CurAction) {
    case ACTION_WAIT_TIMER:
        wait_timer_then_act4(object, &oldTimer);
        break;
    case ACTION_FALL_INTO_HOLE:
        fall_into_hole_destroy(object);
        break;
    default: /* no other action exists for this object */
        break;
    }
}

/* battleObject_dispatchCurActionHandler_80D685A(r5 = battle object) */
Next battleObject_dispatchCurActionHandler_80D685A(void) {
    run_object_action_sub_80D685A(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitTimerThenAct4 ── */
/* Count down the object's wait timer. Once it runs out (it was already 0), start animation 1 and move
 * on to action 4, resetting the phase. *oldTimer receives the timer value from before the countdown
 * (for the flags). */
void wait_timer_then_act4(BattleObject *obj, u32 *oldTimer) {
    u32 timer = obj->Timer;
    s32 remaining = timer - 1;

    *oldTimer = timer;
    obj->Timer = remaining;
    if (remaining >= 0) {
        return;
    }

    obj->CurAnim = 1;
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next battle_objectWaitTimerThenAct4(void) {
    u32 oldTimer;
    wait_timer_then_act4(G(BattleObject, R5), &oldTimer);
    RETURN_TO_CALLER();
}

/* ── object_fallIntoHoleDestroy ── */
u32 check_current_panel_solid(BattleObject *obj);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    /* collision region parameters: one set for Param3 == 0, one for any other Param3 */
    FALL_HOLE_REGION_PARAMS_BASE = 0x0A050001,
    FALL_HOLE_REGION_PARAMS_VARIANT = 0x2B050001,
    FALL_HOLE_EFFECT = 0x21,
    FALL_HOLE_SOUND = 0xB9
};

/* Destroy an object that is falling into a hole. If its current panel is solid,
 * it first leaves a dimming collision region and a visual effect behind. */
FallIntoHoleResult fall_into_hole_destroy(BattleObject *self) {
    FallIntoHoleResult result;

    if (check_current_panel_solid(self) != 0) {
        u32 variant = self->Param3;
        u32 regionParams = variant == 0 ? FALL_HOLE_REGION_PARAMS_BASE : FALL_HOLE_REGION_PARAMS_VARIANT;
        u32 regionExtra = byte_80D68D8[variant];

        spawn_dimming_region(self->PanelX, self->PanelY, self->Element, 0, regionParams, self,
                             self->DamageAndStaminaDamageCounterDisabler, regionExtra);

        /* spawn the effect at the object's position */
        u32 x = self->XCoord;
        u32 y = self->YCoord;
        u32 z = self->ZCoord;
        spawn_effect_object_0(x, y, z, FALL_HOLE_EFFECT);

        /* the sound's second parameter is the Y coordinate still at hand from the effect spawn */
        play_sound_effect(FALL_HOLE_SOUND, y);
    }

    /* deactivate the related object and move this one to the destroy state */
    result.clearedFlag = 0;
    self->RelatedObject1Ptr->Flags = result.clearedFlag;
    result.state = CUR_STATE_DESTROY;
    self->CurStateActionPhaseAndPhaseInitialized = result.state;
    return result;
}

/* object_fallIntoHoleDestroy(r5 = battle object) */
Next object_fallIntoHoleDestroy(void) {
    FallIntoHoleResult result = fall_into_hole_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedType8AObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    T3_INDEX_LINKED_OBJECT = 0x8A, /* type 3 object index spawned here */
};

/* Spawn a type 3 object (index 0x8A) on a panel, belonging to the parent's side.
 * The object keeps a pointer to a "linked" byte, which is set to 1 here.
 * panelY, element, spawnZ and spawnParams are passed through to the spawn. */
void spawn_linked_type8A(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                         u32 damage, BattleObject *linkFlag) {
    SpawnedBattleObject spawned = spawn_type3(T3_INDEX_LINKED_OBJECT, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        return;
    }

    BattleObject *object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->Alliance = parent->Alliance;

    object->RelatedObject1Ptr = linkFlag;
    linkFlag->Flags = 1;

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

/* battle_spawnLinkedType8AObject(r0 = panel X, r1 = panel Y, r2 = element, r3, r4,
 * r5 = parent object, r6 = damage, r7 = link flag pointer) */
Next battle_spawnLinkedType8AObject(void) {
    u32 parent = R5;
    spawn_linked_type8A(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(BattleObject, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t3_0x8b_80D6924 ── */
void spawn_table_hazard(BattleObject *object);
void hit_countdown_tick(BattleObject *object, u32 collision_flags);
void destroy_with_related_object(BattleObject *object);

/* Runs the handler for the state of battle object type 3, index 0x8B: set up the hazard, count its hits
 * down, or destroy it. */
static void run_object_state_t3_0x8b(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        spawn_table_hazard(object);
        break;
    case CUR_STATE_UPDATE:
        /* the handler's own table word goes on as the collision flags */
        hit_countdown_tick(object, off_80D6938[state / sizeof(*off_80D6938)]);
        break;
    case CUR_STATE_DESTROY:
        destroy_with_related_object(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* t3_0x8b_80D6924(r5 = battle object) */
Next t3_0x8b_80D6924(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    run_object_state_t3_0x8b(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedAndDestroy_80D6944 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_sub_80D6944(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy this object, first clearing the header of its first related object
 * (which frees that object's slot too). */
void destroy_with_related_object(BattleObject *object) {
    ObjectHeader *related_header = (ObjectHeader *)object->RelatedObject1Ptr;

    /* clear all of the header (flags, index, sprite offset, list index) at once */
    *related_header = (ObjectHeader){0};
    call_object_genericDestroy_sub_80D6944(object);
}

/* battleObject_clearRelatedAndDestroy_80D6944(r5 = battle object); r5 is left as object_genericDestroy leaves it */
Next battleObject_clearRelatedAndDestroy_80D6944(void) {
    destroy_with_related_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnTableHazard ── */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_collision_status_effect(u8 status, BattleObject *object);
PackedParamResult set_collision_packed_param(BattleObject *object, u32 low, u32 high);
u32 present_collision_data(BattleObject *battle_object);
void hit_countdown_tick(BattleObject *object, u32 collision_flags);

/* Sets up a hazard from its table entry (chosen by Param1): place it on its panel, give it collision data
 * and run its first hit countdown tick. Off the field, or without free collision data, it is freed. */
void spawn_table_hazard(BattleObject *object) {
    const Rec_byte_80D6914 *params = &byte_80D6914[object->Param1];
    CollisionData *collision = NULL;

    object->ExtraWord60 = (uintptr_t)params;
    if (check_current_panel(object).resultX != 0) {
        set_coordinates_from_panels(object);
        collision = create_collision_data(object).data;
    }
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }
    setup_collision_data(collision, object, object, params->unk_00, params->unk_01, params->unk_04);

    /* the region, or the packed bug parameter when there is one, goes on as the collision flags */
    u32 collision_flags = params->unk_03;
    collision->Region = collision_flags;
    set_collision_hit_effect(object, params->unk_02);
    if (params->unk_05 != 0) {
        set_collision_status_effect(params->unk_05, object);
    }
    if (params->unk_06 != 0) {
        collision_flags = set_collision_packed_param(object, params->unk_06, params->unk_07).packed;
    }

    /* point the related object's first word back at this one */
    u32 *back_reference = (u32 *)object->RelatedObject1Ptr;
    *back_reference = (uintptr_t)object;

    present_collision_data(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    hit_countdown_tick(object, collision_flags);
}

/* object_spawnTableHazard(r5 = battle object) */
Next object_spawnTableHazard(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    spawn_table_hazard(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_hitCountdownTick ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_hitCountdownTick(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Per-frame update of a short-lived hit object.
 * It removes its collision data and spawns its collision effect. While nothing has been hit
 * and its timer has time left, it presents its collision data again for the next frame.
 * Otherwise it releases its collision region and enters the destroy state. */
void hit_countdown_tick(BattleObject *object, u32 collision_flags) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (object->CollisionDataPtr->FlagsFromCollision == 0) {
        /* nothing hit yet: tick the timer (signed test on the decremented value) */
        s32 time_left = object->Timer - 1;
        object->Timer = time_left;
        if (time_left > 0) {
            present_collision_data(object);
            return;
        }
    }

    call_object_clearCollisionRegion_object_hitCountdownTick(object);
    /* also zeroes the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* object_hitCountdownTick(r1, r5 = object) */
Next object_hitCountdownTick(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_lr = LR;
    hit_countdown_tick(G(BattleObject, R5), R1);
    R4 = saved_r4;
    R6 = saved_r6;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType3Object8BAtPanel_80D69E2 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWN_ID_80D69E2 0x8B

/* Spawn type-3 battle object 0x8B at a panel, facing and allied like its parent.
 * Returns the new object, or NULL if no object slot was free. */
BattleObject *spawn_object_8b(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                              u32 damage, BattleObject *relatedObject) {
    /* the spawner is given the panel Y and element as its first two position arguments;
     * the panel X is only stored in the new object */
    SpawnedBattleObject spawned = spawn_type3(SPAWN_ID_80D69E2, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        return NULL;
    }

    BattleObject *object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->RelatedObject1Ptr = relatedObject;
    return object;
}

/* battle_spawnType3Object8BAtPanel_80D69E2(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = related object) -> r0 = new object or 0 */
Next battle_spawnType3Object8BAtPanel_80D69E2(void) {
    BattleObject *parent = G(BattleObject, R5);
    R0 = (u32)(uintptr_t)spawn_object_8b(R0, R1, R2, R3, R4, parent, R6, G(BattleObject, R7));
    R5 = (u32)(uintptr_t)parent; /* the object's initializer may move r5; the caller keeps its own */
    RETURN_TO_CALLER();
}

/* ── battle_spawnType3Object8BAndSetFlag10_80D6A02 ── */
/*
 * battle_spawnType3Object8BAndSetFlag10_80D6A02: Proposed name: battleObject_spawnAtPanelAndMarkFlag_80D6A02. Spawns a battle object at a panel
 * through its callee, and if the spawn succeeds, sets flag bit 0x10 in the new object's first byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D6A02-080D6A20
 * THUMB, bn6f asm31.s:71981). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D6A02_typed) */
static Next L_battle_spawnType3Object8BAndSetFlag10_80D6A02(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 080D6A02: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D6A04: bl battle_spawnType3Object8BAtPanel_80D69E2 */
    {
        LR = (u32)0x80D6A08 | 1u;
        CALL_LEAF(battle_spawnType3Object8BAtPanel_80D69E2, 0x80D6A08);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D6A08);
    }
    /* 080D6A08: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080D6A14;
    }
    /* 080D6A0A: beq locret_80D6A14 */
    /* 080D6A0C: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080D6A0E: mov r2, #0x10 */
    r2 = 0x10;
    /* 080D6A10: orr r1, r2 */
    r1 = r1 | r2;
    /* 080D6A12: strb r1, [r0] */
    ST8(r0, r1);
L_080D6A14:;
    /* 080D6A14: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80D6A02_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_spawnType3Object8BAndSetFlag10_80D6A02);
    LR = return_address;
}

/*
 * battle_spawnType3Object8BAndSetFlag10_80D6A02(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnType3Object8BAndSetFlag10_80D6A02(void) {
    sub_80D6A02_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── t3_0x8c_80D6A20 ── */
void snake_arm_spawn(BattleObject *obj, u32 saved_r4, u32 r8);
void snakearm_hitUpdate_logic(u32 r4, BattleObject *r5, CollisionData *r7, u32 r8);
u32 release_battle_object_object_genericDestroy(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Snake-arm battle object tick: run the handler for the current state, then
 * the common sprite update.
 *
 * The two inherited values and the collision data are whatever the caller of
 * this tick holds; they are only handed on to the state handlers. */
static void snake_arm_update(BattleObject *object, u32 inherited_value, CollisionData *collision,
                             u32 inherited_collision) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        snake_arm_spawn(object, inherited_value, inherited_collision);
        break;
    case CUR_STATE_UPDATE:
        snakearm_hitUpdate_logic(inherited_value, object, collision, inherited_collision);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        /* not a state of this object: outside the handler table */
        break;
    }

    update_object_sprite_object_updateSprite(object);
}

/* t3_0x8c_80D6A20(r4 r5 r7 r8 r10 lr) -> r5 r8 r9 r10 r11 r12 */
Next t3_0x8c_80D6A20(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    snake_arm_update(G(BattleObject, R5), R4, G(CollisionData, R7), R8);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_snakeArmSpawn_80D6A44 ── */
u32 present_collision_data(BattleObject *battle_object);
void snakearm_hitUpdate_logic(u32 object_loop_counter, BattleObject *object, CollisionData *collision,
                              u32 last_collision_data);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_battleObject_snakeArmSpawn_80D6A44(u32 flags2, u32 category, u32 index,
                                                                       ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_snakeArmSpawn_80D6A44(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_snakeArmSpawn_80D6A44(u32 animationIndex,
                                                                               ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_snakeArmSpawn_80D6A44(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_snakeArmSpawn_80D6A44(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_snakeArmSpawn_80D6A44(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battleObject_snakeArmSpawn_80D6A44(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_snakeArmSpawn_80D6A44(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battleObject_snakeArmSpawn_80D6A44(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
typedef struct {
    u32 x;
    u32 y;
} call_getBattleArmPositionMaybe_8018810_result;
/* generated wrapper: getBattleArmPositionMaybe_8018810 calls its typed function get_battle_arm_position directly (C values, no guest registers) */
static inline call_getBattleArmPositionMaybe_8018810_result call_getBattleArmPositionMaybe_8018810(u32 r0, u32 pose,
                                                                                                   u32 facing_a,
                                                                                                   u32 facing_b) {
    ArmPosition_getBattleArmPositionMaybe_8018810 result = get_battle_arm_position((s32)r0, pose, facing_a, facing_b);
    return (call_getBattleArmPositionMaybe_8018810_result){result.x, result.y};
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battleObject_snakeArmSpawn_80D6A44(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_battleObject_snakeArmSpawn_80D6A44(BattleObject *obj) {
    release_battle_object_memory(obj);
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline void call_object_setupCollisionData_battleObject_snakeArmSpawn_80D6A44(CollisionData *r0, u32 table_self,
                                                                                     u32 table_target, u32 hit_modifier,
                                                                                     BattleObject *r5) {
    setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier);
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_battleObject_snakeArmSpawn_80D6A44(u32 hit_effect,
                                                                                        BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 set_collision_status_effect(u8 status, BattleObject *object);
/* generated wrapper: object_setCollisionStatusEffect1 calls its typed function set_collision_status_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionStatusEffect1_battleObject_snakeArmSpawn_80D6A44(u32 status,
                                                                                            BattleObject *object) {
    set_collision_status_effect((u8)status, object);
}

PackedParamResult set_collision_packed_param(BattleObject *object, u32 low, u32 high);
/* generated wrapper: battle_collisionSetPackedParam calls its typed function set_collision_packed_param directly (C values, no guest registers) */
static inline u32 call_battle_collisionSetPackedParam(u32 low, u32 high, BattleObject *object) {
    return set_collision_packed_param(object, low, high).packed;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_snakeArmSpawn_80D6A44(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SNAKE_ARM_SPRITE_FLAGS = 0x80,
    SNAKE_ARM_SPRITE_CATEGORY_battleObject_snakeArmSpawn_80D6A44 = 0x10,
    SNAKE_ARM_SPRITE_INDEX_battleObject_snakeArmSpawn_80D6A44 = 0x40,
    SNAKE_ARM_BEHIND_PANEL_PIXELS = 0x28,
    SNAKE_ARM_ATTACH_SLOT = 0x1C,
    SNAKE_ARM_SELF_COLLISION_TYPE_battleObject_snakeArmSpawn_80D6A44 = 0xB,
    SNAKE_ARM_TARGET_COLLISION_TYPE_battleObject_snakeArmSpawn_80D6A44 = 5,
    SNAKE_ARM_COLLISION_REGION = 0x15,
    SNAKE_ARM_HIT_EFFECT_battleObject_snakeArmSpawn_80D6A44 = 0xFF,
    SNAKE_ARM_FIRST_EXTRA_PARAM_VARIANT = 2,
    SNAKE_ARM_ALTERNATE_PARAM_VARIANT = 3,
    SNAKE_ARM_EXTRA_PARAM_LOW = 0x18,
    SNAKE_ARM_EXTRA_PARAM_HIGH = 1,
    SNAKE_ARM_ALTERNATE_PARAM_LOW = 0xF6,
    SNAKE_ARM_ALTERNATE_PARAM_HIGH = 0,
    SNAKE_ARM_SOUND = 0xF3
};

/* Spawn state of the Snake Arm battle object: set up its sprite, place it at
 * the owner's arm, create its hitbox, then run the first update.
 * The loop counter and the last collision data go on to that update. */
void snake_arm_spawn(BattleObject *obj, u32 object_loop_counter, u32 last_collision_data) {
    /* sprite */
    call_sprite_load_battleObject_snakeArmSpawn_80D6A44(
        SNAKE_ARM_SPRITE_FLAGS, SNAKE_ARM_SPRITE_CATEGORY_battleObject_snakeArmSpawn_80D6A44,
        SNAKE_ARM_SPRITE_INDEX_battleObject_snakeArmSpawn_80D6A44, (ObjectHeader *)obj);
    call_sprite_noShadow_battleObject_snakeArmSpawn_80D6A44((ObjectHeader *)obj);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_battleObject_snakeArmSpawn_80D6A44(0, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battleObject_snakeArmSpawn_80D6A44((ObjectHeader *)obj);
    u32 palette = dword_80D6B24[obj->Param4];
    call_sprite_setPalette_battleObject_snakeArmSpawn_80D6A44(palette, (ObjectHeader *)obj);
    u32 flip = call_object_getFlip_battleObject_snakeArmSpawn_80D6A44(obj);
    call_sprite_setFlip_battleObject_snakeArmSpawn_80D6A44(flip, (uintptr_t)obj);

    obj->Timer = obj->Param3;

    /* position: a fixed distance behind the panel, then offset to the owner's arm */
    call_object_setCoordinatesFromPanels_battleObject_snakeArmSpawn_80D6A44(obj);
    u32 front = call_object_getFrontDirection_battleObject_snakeArmSpawn_80D6A44(obj);
    obj->X16 = obj->X16 - SNAKE_ARM_BEHIND_PANEL_PIXELS * front;

    BattleObject *owner = obj->RelatedObject1Ptr;
    u32 owner_name = owner->NameID;
    u32 alliance = obj->Alliance;
    u32 direction_flip = obj->DirectionFlip;
    call_getBattleArmPositionMaybe_8018810_result arm =
        call_getBattleArmPositionMaybe_8018810(owner_name, SNAKE_ARM_ATTACH_SLOT, alliance, direction_flip);
    obj->XCoord = obj->XCoord + (arm.x << 16);
    obj->ZCoord = obj->ZCoord + (arm.y << 16);

    /* hitbox: give up on the object if none is available */
    CollisionData *collision = call_object_createCollisionData_battleObject_snakeArmSpawn_80D6A44(obj);
    if (collision == NULL) {
        call_object_freeMemory_battleObject_snakeArmSpawn_80D6A44(obj);
        return;
    }
    call_object_setupCollisionData_battleObject_snakeArmSpawn_80D6A44(
        collision, SNAKE_ARM_SELF_COLLISION_TYPE_battleObject_snakeArmSpawn_80D6A44,
        SNAKE_ARM_TARGET_COLLISION_TYPE_battleObject_snakeArmSpawn_80D6A44, obj->Param1, obj);
    collision->Region = SNAKE_ARM_COLLISION_REGION;
    call_object_setCollisionHitEffect_battleObject_snakeArmSpawn_80D6A44(
        SNAKE_ARM_HIT_EFFECT_battleObject_snakeArmSpawn_80D6A44, obj);

    CollisionData *collision_data = obj->CollisionDataPtr;
    if (collision_data->StatusEffectBase == 0) {
        call_object_setCollisionStatusEffect1_battleObject_snakeArmSpawn_80D6A44(obj->Param2, obj);
    }

    /* variants 2 and up add an extra collision parameter; without one the
     * refresh gets the region value left from the hitbox setup */
    u32 variant = obj->Param4;
    if (variant == SNAKE_ARM_ALTERNATE_PARAM_VARIANT) {
        call_battle_collisionSetPackedParam(SNAKE_ARM_ALTERNATE_PARAM_LOW, SNAKE_ARM_ALTERNATE_PARAM_HIGH, obj);
    } else if (variant >= SNAKE_ARM_FIRST_EXTRA_PARAM_VARIANT) {
        call_battle_collisionSetPackedParam(SNAKE_ARM_EXTRA_PARAM_LOW, SNAKE_ARM_EXTRA_PARAM_HIGH, obj);
    }

    present_collision_data(obj);
    call_PlaySoundEffect_battleObject_snakeArmSpawn_80D6A44(SNAKE_ARM_SOUND, 0);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    snakearm_hitUpdate_logic(object_loop_counter, obj, collision, last_collision_data);
}

/* battleObject_snakeArmSpawn_80D6A44(r5 = battle object, r4, r8) */
Next battleObject_snakeArmSpawn_80D6A44(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    snake_arm_spawn(G(BattleObject, R5), R4, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── snakearm_hitUpdate ── */
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
void highlight_current_collision_panels(BattleObject *object);

enum {
    LINKED_PART_COUNT = 3,    /* objects linked to the Snake-arm hit object */
    LINKED_PART_END_TIMER = 1 /* timer given to each linked object when the hit object is destroyed */
};

/* A battle object with its linked objects, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x64];
    BattleObject *LinkedParts[LINKED_PART_COUNT];
} SnakeArmHitRecord;

/*
 * Update the Snake-arm hit object: refresh its collision data each frame until
 * the timer expires or the battle ends, then destroy it and cut short the
 * timers of its linked objects.
 */
void snakearm_hitUpdate_logic(u32 inherited_value, BattleObject *object, CollisionData *collision,
                              u32 inherited_collision) {
    /* Drop the previous frame's collision data */
    remove_collision_data_object_removeCollisionData(object);

    /* Spawn the hit effect for the last collision */
    spawn_collision_effect(object);

    /* If the battle already ended, skip straight to destruction */
    BattleOverResult battle = check_battle_over();

    if (battle.result == 0) { /* battle still running */

        /* Clear the region only when a collision is currently registered */
        if (object->CollisionDataPtr->FlagsFromCollision != 0) {
            clear_collision_region_object_clearCollisionRegion(object);
        }

        s32 timer = object->Timer - 1;
        object->Timer = timer;

        if (timer > 0) {
            /* Still active: present the collision again and highlight its panels */
            present_collision_data(object);
            highlight_current_collision_panels(object);
            return;
        }
    }

    /* Destroy: clear the collision region and end the linked objects */
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    SnakeArmHitRecord *hit = (SnakeArmHitRecord *)object;
    for (int i = 0; i < LINKED_PART_COUNT; i++) {
        BattleObject *part = hit->LinkedParts[i];
        if (part != NULL) {
            part->Timer = LINKED_PART_END_TIMER;
        }
    }
}

/* snakearm_hitUpdate(r4, r5, r7, r8) -> r8 */
Next snakearm_hitUpdate(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    snakearm_hitUpdate_logic(R4, G(BattleObject, R5), G(CollisionData, R7), R8);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedType3Object ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { LINKED_TYPE3_OBJECT_INDEX = 0x8C };

/* The new object (0 if none), and the value left behind: the element, or the linked object's
 * alliance/direction flags once they have been copied. */

/* Spawn a type-3 object (type 0x8C), link it to `linked` and publish it in `object_slot`.
 * On failure nothing is written. */
LinkedType3Spawn spawn_linked_type3_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                           u32 damage, BattleObject *linked, u32 *object_slot) {
    SpawnedBattleObject spawned = spawn_type3(LINKED_TYPE3_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);
    LinkedType3Spawn out = {(uintptr_t)spawned.object, element};

    if (spawned.object == NULL) {
        return out;
    }

    BattleObject *obj = spawned.object;

    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    obj->Element = element;
    obj->DamageAndStaminaDamageCounterDisabler = damage;

    /* Copy the alliance/direction flags from the linked object. */
    out.element_or_flip = linked->AllianceAndDirectionFlip;
    obj->AllianceAndDirectionFlip = out.element_or_flip;

    obj->RelatedObject1Ptr = linked;
    /* Publish the new object through the caller's slot, and remember the slot in the object. */
    *object_slot = (uintptr_t)spawned.object;
    obj->ExtraWord60 = (uintptr_t)object_slot;
    return out;
}

Next battle_spawnLinkedType3Object(void) {
    u32 panel_x = R0, panel_y = R1, element = R2, linked = R5;
    LinkedType3Spawn res =
        spawn_linked_type3_object(panel_x, panel_y, element, R3, R4, R6, G(BattleObject, linked), G(u32, R7));
    R0 = res.object;
    R1 = panel_x;
    R3 = res.element_or_flip;
    R5 = linked;
    RETURN_TO_CALLER();
}

/* ── battle_spawnFlaggedType3Object ── */
/*
 * battle_spawnFlaggedType3Object: Spawns a battle type-3 object (kind 0x8c) via battle_spawnLinkedType3Object
 * and sets flag bit 0x10 in its first byte, returning null if the spawn failed.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D6B9C-080D6BB0
 * THUMB, bn6f asm31.s:72201). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_spawnFlaggedType3Object_typed) */
static Next L_battle_spawnFlaggedType3Object(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 080D6B9C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D6B9E: bl battle_spawnLinkedType3Object */
    {
        LR = (u32)0x80D6BA2 | 1u;
        CALL_LEAF(battle_spawnLinkedType3Object, 0x80D6BA2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D6BA2);
    }
    /* 080D6BA2: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080D6BAE;
    }
    /* 080D6BA4: beq locret_80D6BAE */
    /* 080D6BA6: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080D6BA8: mov r2, #0x10 */
    r2 = 0x10;
    /* 080D6BAA: orr r1, r2 */
    r1 = r1 | r2;
    /* 080D6BAC: strb r1, [r0] */
    ST8(r0, r1);
L_080D6BAE:;
    /* 080D6BAE: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void battle_spawnFlaggedType3Object_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_spawnFlaggedType3Object);
    LR = return_address;
}

/*
 * battle_spawnFlaggedType3Object(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) ->
 * nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnFlaggedType3Object(void) {
    battle_spawnFlaggedType3Object_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── loadFieldsFromR5_80D6BB0 ── */
/*
 * loadFieldsFromR5_80D6BB0: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D6BB0-080D6BC2
 * THUMB, bn6f asm31.s:72217). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D6BB0_typed) */
static Next L_loadFieldsFromR5_80D6BB0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 080D6BB0: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080D6BB2: mov r7, #0x64 */
    r7 = 0x64;
    /* 080D6BB4: add r7, r7, r5 */
    r7 = r7 + r5;
    /* 080D6BB6: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 080D6BB8: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 080D6BBA: ldrb r2, [r5,#0xe] */
    r2 = LD8(r5 + 0xE);
    /* 080D6BBC: ldr r3, [r5,#0x3c] */
    r3 = LD32(r5 + 0x3C);
    /* 080D6BBE: mov r6, #0 */
    r6 = 0;
    /* 080D6BC0: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80D6BB0_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_loadFieldsFromR5_80D6BB0);
    LR = return_address;
}

/*
 * loadFieldsFromR5_80D6BB0(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next loadFieldsFromR5_80D6BB0(void) {
    sub_80D6BB0_typed(R5);
    return DONE;
}

/* ── battleObject_spawnAndSetHalfword20_80D6BC2 ── */
/*
 * battleObject_spawnAndSetHalfword20_80D6BC2: Proposed name: battleObject_copyFieldToLinkedObject_80D6BC2. Looks up a related object and, if
 * one is found, copies a byte field from the current battle object into it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D6BC2-080D6BD4
 * THUMB, bn6f asm31.s:72232). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D6BC2_typed) */
static Next L_battleObject_spawnAndSetHalfword20_80D6BC2(void) {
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
    /* 080D6BC2: push {r0-r3,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r3);
        ST32(a + 16, lr);
    }
    /* 080D6BC4: bl battle_spawnType3Object8BAtPanel_80D69E2 */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D6BC8 | 1u;
        CALL_LEAF(battle_spawnType3Object8BAtPanel_80D69E2, 0x80D6BC8);
        SYNC_CHECK(0x80D6BC8, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D6BC8);
    }
    /* 080D6BC8: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080D6BD0;
    }
    /* 080D6BCA: beq locret_80D6BD0 */
    /* 080D6BCC: ldrb r1, [r5,#6] */
    r1 = LD8(r5 + 6);
    /* 080D6BCE: strh r1, [r0,#0x20] */
    ST16(r0 + 0x20, r1);
L_080D6BD0:;
    /* 080D6BD0: pop {r0-r3,pc} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        r3 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80D6BC2_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_battleObject_spawnAndSetHalfword20_80D6BC2);
    LR = return_address;
}

/*
 * battleObject_spawnAndSetHalfword20_80D6BC2(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_spawnAndSetHalfword20_80D6BC2(void) {
    sub_80D6BC2_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}
