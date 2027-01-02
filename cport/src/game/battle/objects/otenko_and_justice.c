/*
 * battle/objects/otenko_and_justice.c
 * The attack objects of Otenko and JustcOne, and a hit that follows its parent.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xad_80DB0E4 ── */
void init_battle_object_sub_80DB108(BattleObject *object, u32 r9, u32 r11, u32 r12);
u32 update_battle_object_80DB148(ObjectHeader *object, ObjectHeader *object_addr, u32 collision_context,
                                 u32 action_arg_a, u32 action_arg_b, u32 action_arg_c, u32 action_arg_d);
u32 release_battle_object_object_genericDestroy(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of type-3 battle object 0xAD: run the handler for its current
 * state (init, per-frame update or destroy), then update its sprite.
 * The other arguments are values the init and update handlers take from the caller. */
static void update_t3_0xad(BattleObject *object, u32 collision_context, u32 action_arg_a, u32 action_arg_b,
                           u32 action_arg_c, u32 action_arg_d) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_sub_80DB108(object, action_arg_b, action_arg_c, action_arg_d);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_80DB148((ObjectHeader *)object, (ObjectHeader *)object, collision_context, action_arg_a,
                                     action_arg_b, action_arg_c, action_arg_d);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        break; /* no such state: the table has only these three handlers */
    }

    update_object_sprite_object_updateSprite(object);
}

Next t3_0xad_80DB0E4(void) {
    u32 kept_r9 = R9, kept_r11 = R11;
    u32 object = R5, saved_r4 = R4;
    update_t3_0xad(G(BattleObject, R5), R4, R8, R9, R11, R12);
    R5 = object;
    R4 = saved_r4;
    R9 = kept_r9, R11 = kept_r11;
    RETURN_TO_CALLER();
}

/* ── battle_initT3Object0xADState_80DB108 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
u32 update_battle_object_80DB148(ObjectHeader *object, ObjectHeader *object_addr, u32 collision_context,
                                 u32 action_arg_a, u32 action_arg_b, u32 action_arg_c, u32 action_arg_d);

enum {
    SPRITE_ANIM_PACKED = 0x1000C00, /* packed sprite/animation word for the sprite setup */
    COLLISION_PACKED = 0x13140300,  /* packed collision setup word */
    LIFETIME_TIMER_FRAMES = 0x708,
    OBJECT_NAME_ID = 0xCF,
    INITIAL_HP = 100
};

/* Set up a newly spawned battle object: place it on its panel, create its sprite and
 * collision, fill in its starting fields, then switch it to the update state and run
 * its first update right away. Returns the object the update leaves current. */
static u32 init_and_update_object(BattleObject *object, u32 collision_context, u32 action_arg_b, u32 action_arg_c,
                                  u32 action_arg_d) {
    set_coordinates_from_panels(object);
    object->ZCoord = 0;

    battle_object_init_body(SPRITE_ANIM_PACKED, COLLISION_PACKED, object);
    present_collision_data(object);
    /* presenting the collision leaves the object's collision data current for the update */
    u32 collision_data = (uintptr_t)object->CollisionDataPtr;

    object->Timer = LIFETIME_TIMER_FRAMES;
    object->NameID = OBJECT_NAME_ID;
    object->HP = INITIAL_HP;
    object->MaxHP = INITIAL_HP;
    object->NameID = OBJECT_NAME_ID; /* the original stores the NameID twice */
    object->ExtraWord60 = BATTLE_OBJ_EXTRA_NO_OVERRIDE;
    object->ExtraWord68 = 0;
    object->ExtraWord64 = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return update_battle_object_80DB148((ObjectHeader *)object, (ObjectHeader *)object, collision_context,
                                        collision_data, action_arg_b, action_arg_c, action_arg_d);
}

/* Entry for other C code. The sprite setup arguments and the first action argument are not
 * needed (the collision data takes the latter's place). This interface carries no collision
 * context, so the first update gets 0 where the game passes on the caller's value. */
void init_battle_object_sub_80DB108(BattleObject *object, u32 action_arg_b, u32 action_arg_c, u32 action_arg_d) {
    init_and_update_object(object, 0, action_arg_b, action_arg_c, action_arg_d);
}

/* battle_initT3Object0xADState_80DB108(r5 = battle object) */
Next battle_initT3Object0xADState_80DB108(void) {
    u32 kept_r9 = R9, kept_r11 = R11;
    u32 collision_context = R4;
    R5 = init_and_update_object(G(BattleObject, R5), R4, R9, R11, R12);
    R4 = collision_context;
    R9 = kept_r9, R11 = kept_r11;
    RETURN_TO_CALLER();
}

/* ── battleObject_runPerFrameUpdate_80DB148 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
/* generated wrapper: sprite_clearFinalPalette calls its typed function clear_final_palette directly (C values, no guest registers) */
static inline void call_sprite_clearFinalPalette_sub_80DB148(ObjectHeader *header) {
    clear_final_palette(header);
}

typedef struct {
    u32 damage, collision_context, object_addr, scratch_a, scratch_b, toolkit_tmp;
    bool v;
} call_object_resolveCollisionHit_result;
/* register form: generated wrapper: object_resolveCollisionHit has no typed C interface yet */
static inline call_object_resolveCollisionHit_result call_object_resolveCollisionHit(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(object_resolveCollisionHit);
    return (call_object_resolveCollisionHit_result){R2, R4, R5, R6, R7, R10, OVERFLOW_FLAG()};
}

typedef struct {
    u32 timer_remaining;
    bool v;
} call_battle_objectTimerCountdown_result_sub_80DB148;
/* register form: generated wrapper: battle_objectTimerCountdown has no typed C interface yet */
static inline call_battle_objectTimerCountdown_result_sub_80DB148 call_battle_objectTimerCountdown_sub_80DB148(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_objectTimerCountdown);
    return (call_battle_objectTimerCountdown_result_sub_80DB148){R3, OVERFLOW_FLAG()};
}

typedef struct {
    u32 action_scratch_a, object_addr, action_scratch_b, action_scratch_c, collision_arg_c, action_scratch_d,
        toolkit_tmp, action_scratch_e, action_scratch_f;
} call_object_updateAction_result;
/* register form: generated wrapper: object_updateAction has no typed C interface yet */
static inline call_object_updateAction_result call_object_updateAction(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r8,
                                                                       u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_updateAction);
    return (call_object_updateAction_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
typedef struct {
    u32 sprite_out_a;
    u32 object_addr;
} call_object_updateSprite_result_sub_80DB148;
/* generated wrapper: object_updateSprite calls its typed function update_object_sprite_object_updateSprite directly (C values, no guest registers) */
static inline call_object_updateSprite_result_sub_80DB148 call_object_updateSprite_sub_80DB148(u32 obj) {
    struct updateSprite_out result = update_object_sprite_object_updateSprite(G(BattleObject, obj));
    return (call_object_updateSprite_result_sub_80DB148){result.next_collision_accumulator, obj};
}

typedef struct {
    u32 handler_result, collision_data, present_scratch_a, present_scratch_b, present_scratch_c, object_addr,
        present_scratch_d, present_scratch_e, present_scratch_f;
    bool z, n, c, v;
} call_object_presentCollisionData_result_sub_80DB148;
/* register form: generated wrapper: object_presentCollisionData has no typed C interface yet */
static inline call_object_presentCollisionData_result_sub_80DB148 call_object_presentCollisionData_sub_80DB148(u32 r1,
                                                                                                               u32 r5,
                                                                                                               u32 r8) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_presentCollisionData);
    return (call_object_presentCollisionData_result_sub_80DB148){
        R0, R1, R2, R3, R4, R5, R6, R7, R8, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Header flag bit set every frame before the update: the object is shown. */

/* Per-frame update of a battle object: show it, resolve any hit it took, tick
 * its timer, run the handler for its current action (table off_80DB174), then
 * update its sprite and publish its collision data.
 * The collision and action arguments are only carried through to the callees.
 *
 * Returns the object address as the last callee left it. The countdown leaves
 * the address unchanged, but presentCollisionData runs after it and overwrites
 * the register, so the value returned here is that last one, which keeps the
 * final register state identical. battle_objectTimerCountdown still needs its
 * generated wrapper because its timer output is used by the action call. */
u32 update_battle_object_80DB148(ObjectHeader *object, ObjectHeader *object_addr, u32 collision_context,
                                 u32 action_arg_a, u32 action_arg_b, u32 action_arg_c, u32 action_arg_d) {
    object->Flags |= OBJECT_FLAG_VISIBLE;

    call_sprite_clearFinalPalette_sub_80DB148(object_addr);

    call_object_resolveCollisionHit_result hit =
        call_object_resolveCollisionHit(collision_context, (uintptr_t)object_addr);
    call_battle_objectTimerCountdown_result_sub_80DB148 timer =
        call_battle_objectTimerCountdown_sub_80DB148(hit.object_addr);
    call_object_updateAction_result action =
        call_object_updateAction(A_off_80DB174, hit.damage, timer.timer_remaining, hit.collision_context,
                                 hit.object_addr, action_arg_a, action_arg_b, action_arg_c, action_arg_d);

    call_object_updateSprite_result_sub_80DB148 sprite = call_object_updateSprite_sub_80DB148(action.object_addr);
    call_object_presentCollisionData_result_sub_80DB148 present =
        call_object_presentCollisionData_sub_80DB148(sprite.sprite_out_a, sprite.object_addr, action.collision_arg_c);

    return present.object_addr;
}

/* battleObject_runPerFrameUpdate_80DB148(r5 = battle object); registers and flags are left as the callees set them */
Next battleObject_runPerFrameUpdate_80DB148(void) {
    R5 = update_battle_object_80DB148(G(ObjectHeader, R5), G(ObjectHeader, R5), R4, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battleObject_checkPanelThenArm_80DB198 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    PANEL_REQUIRED_FLAGS = 0x10,       /* panel flags that must all be set */
    PANEL_FORBIDDEN_FLAGS = 0xF800000, /* panel flags that must all be clear */
    PANEL_ARM_SOUND = 0x94             /* sound effect played when the panel check passes */
};

typedef struct {
    bool carry;
    bool overflow;
} PanelArmResult;

/* On the first frame, check the object's panel: if the check fails, switch to action 2.
 * Otherwise play a sound and start a 5-frame timer. When the timer runs out,
 * set the collision region and switch to action 8.
 * The value passed in is returned unchanged on the path that does not replace it. */
static PanelArmResult update_panel_check_and_timer(BattleObject *self) {
    PanelArmResult result;
    u32 timer;

    if (self->PhaseInitialized == 0) {
        PanelCheckResult_object_checkPanelParameters panel =
            check_panel_flags(self->PanelX, self->PanelY, PANEL_REQUIRED_FLAGS, PANEL_FORBIDDEN_FLAGS);

        if (panel.result == 0) {
            self->CurAction = CUR_ACTION_ENTER;
            self->CurPhaseAndPhaseInitialized = 0;
            result.carry = panel.cmp_lhs >= panel.cmp_rhs;
            result.overflow =
                (((panel.cmp_lhs ^ panel.cmp_rhs) & (panel.cmp_lhs ^ (panel.cmp_lhs - panel.cmp_rhs))) >> 31) != 0;
            return result;
        }

        self->Timer2 = BATTLE_OBJ_TIMER2_CHECK_STEP;
        /* the sound request takes the panel check's extra result as its parameter */
        play_sound_effect(PANEL_ARM_SOUND, panel.panel_aux);
        self->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    timer = self->Timer2;
    self->Timer2 = timer - 1;

    /* Carry is set when the decrement did not borrow; a 16-bit value cannot overflow. */
    result.carry = timer >= 1;
    result.overflow = false;

    if (timer > 1) {
        return result;
    }

    set_collision_region_object_setCollisionRegion(self, 1);
    self->CurAction = CUR_ACTION_DELAY_WAIT;
    self->CurPhaseAndPhaseInitialized = 0;
    return result;
}

Next battleObject_checkPanelThenArm_80DB198(void) {
    PanelArmResult result = update_panel_check_and_timer(G(BattleObject, R5));
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_trackSelectedChipHold ── */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);

enum {
    HOLD_TICK_FRAMES = 5,        /* frames between hold samples */
    MAX_HOLD_TICKS = 50,         /* cap on samples of one unchanged selection */
    CHIP_FLAG_TRACK_HOLD = 0x02, /* chip measures how long it stays selected */
    HAND_SLOTS = 18
};

/* Chip data record; layout as this function uses it. */
typedef struct {
    u8 pad_00[9];
    u8 Flags;
} ChipHoldRecord;

/* One side's battle hand; layout as this function uses it. */
typedef struct {
    u8 SelectedSlot;
    u8 pad_01[0x19];
    u16 HoldCounts[HAND_SLOTS]; /* per hand slot */
    u8 ChipEntries[HAND_SLOTS]; /* per hand slot */
} HoldHandRecord;

/* The object's extra variables; layout as this function uses it. */
typedef struct {
    u32 LastSlot;
    u32 LastChipEntry;
    s32 HoldTicks; /* samples counted since the selection last changed */
} HoldTrackVars;

/* Every few frames, count one more hold tick for the selected hand slot, if its chip tracks holding. */
static void track_selected_chip_hold(BattleObject *obj, u32 saved_value, u32 saved_context) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = 1;
        obj->Timer2 = 0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Only act when the tick timer runs out */
    s32 timer = obj->Timer2 - 1;
    obj->Timer2 = timer;
    if (timer > 0) {
        return;
    }
    obj->Timer2 = HOLD_TICK_FRAMES;

    /* Only some chips track how long they are held; the lookup gets no address to preserve */
    u32 chip_id = select_chip_for_use(obj->RelatedObject1Ptr, saved_value, (Struct2035280 *)obj, saved_context, 0).chip;
    const ChipHoldRecord *chip_data = (const ChipHoldRecord *)chip_data_ptr_getChip8021DA8(chip_id).addr;
    if ((chip_data->Flags & CHIP_FLAG_TRACK_HOLD) == 0) {
        return;
    }

    HoldHandRecord *hand =
        (HoldHandRecord *)get_battle_hand_addr_getBattleHandAddr_8010018(obj->Alliance).entry_address;
    HoldTrackVars *vars = (HoldTrackVars *)obj->ExtraVars;

    /* Remember which slot and chip entry are selected now */
    u32 slot = hand->SelectedSlot;
    u32 last_slot = vars->LastSlot;
    vars->LastSlot = slot;
    u32 chip_entry = hand->ChipEntries[slot];
    u32 last_chip_entry = vars->LastChipEntry;
    vars->LastChipEntry = chip_entry;

    if (slot == last_slot && chip_entry == last_chip_entry) {
        if (vars->HoldTicks >= MAX_HOLD_TICKS) {
            return;
        }
    } else {
        vars->HoldTicks = 0; /* selection changed: restart the cap */
    }

    /* Count one more tick for this hand slot */
    hand->HoldCounts[slot]++;
    vars->HoldTicks++;
}

/* battle_trackSelectedChipHold(r5 = battle object; r4, r6 passed to the chip lookup) */
Next battle_trackSelectedChipHold(void) {
    u32 object = R5;
    track_selected_chip_hold(G(BattleObject, R5), R4, R6);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_finalizeObjectRemoval ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
u32 get_object_flags2(BattleObject *object_addr);
void spawn_with_object_attrs(u32 attrs, BattleObject *object);
BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

#define OBJECT_FLAG2_NO_BLINK 0x300000 /* these skip the blink-out sequence */

#define DESTROY_SPAWN_ATTRS    0xE
#define EFFECT_DELETE_ALIVE    0x14 /* effect when HP is left */
#define EFFECT_DELETE_NO_HP    2    /* explosion when HP is zero */
#define EFFECT_HEIGHT_ALIVE    (0xC << 16)
#define EFFECT_HEIGHT_NO_HP    (0x10 << 16)
#define SOUND_DELETE_EXPLOSION 0x90

enum {
    BLINK_RUNNING_battle_finalizeObjectRemoval = 0,  /* the blink-out timer has not expired yet */
    BLINK_FINISHED_battle_finalizeObjectRemoval = 1, /* the blink-out timer just expired */
};

/* Hide the object and switch it to its destroy state. */
static void mark_object_destroyed(BattleObject *object) {
    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Take a deleted object off the field, then play its deletion sequence.
 * While the blink-out is still running, the object is left as it is. */
static void finalize_object_removal(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    remove_panel_reserve(object->FuturePanelX, object->FuturePanelY, (uintptr_t)object);
    dispatch_destroy_events(object);

    u32 listCount;
    u32 lastListEntry;
    clear_battle_object_list((uintptr_t)object, &listCount, &lastListEntry);

    u32 flags2 = get_object_flags2(object);
    if (flags2 & OBJECT_FLAG2_NO_BLINK) {
        spawn_with_object_attrs(DESTROY_SPAWN_ATTRS, object);
        mark_object_destroyed(object);
        return;
    }

    BlinkResult_battle_objectDestroyBlinkStep blink = destroy_blink_step(flags2, object);
    if (blink.state == BLINK_RUNNING_battle_finalizeObjectRemoval) {
        return;
    }
    if (blink.state == BLINK_FINISHED_battle_finalizeObjectRemoval) {
        mark_object_destroyed(object);
        return;
    }

    u32 hp = object->HP;
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    if (hp != 0) {
        spawn_effect_object_0(x, y, z + EFFECT_HEIGHT_ALIVE, EFFECT_DELETE_ALIVE);
    } else {
        spawn_effect_object_0(x, y, z + EFFECT_HEIGHT_NO_HP, EFFECT_DELETE_NO_HP);
        /* the second sound argument is the Y position left over from the effect spawn */
        play_sound_effect(SOUND_DELETE_EXPLOSION, y);
    }
    mark_object_destroyed(object);
}

Next battle_finalizeObjectRemoval(void) {
    u32 saved_r4 = R4, saved_object = R5, saved_r7 = R7;
    finalize_object_removal(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_registerFieldObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);

#define FIELD_OBJECT_TYPE3_INDEX 0xAD

/* Spawn the type-3 battle object that stands for a field object, set it up on
 * panel (panelX, panelY) on behalf of `parent`, and record it in the field
 * object list for the parent's side. Nothing happens if no object slot is free. */
void register_field_object(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                           u32 damageCounterDisabler) {
    /* the spawner's first coordinate receives the panel row */
    SpawnedBattleObject spawned = spawn_type3(FIELD_OBJECT_TYPE3_INDEX, panelY, spawnY, spawnZ, spawnParams);

    if (spawned.object != 0) {

        BattleObject *object = spawned.object;

        basic_battle_object_initialize(object, panelX, panelY, 0, parent, damageCounterDisabler);
        object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

        place_battle_object(spawned.object, parent->Alliance, 0);
    }
}

Next battle_registerFieldObject(void) {
    u32 parent = R5;
    register_field_object(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent; /* spawning leaves the new object in r5; the caller keeps its own */
    RETURN_TO_CALLER();
}

/* ── t3_0xae_80DB304 ── */
/* the handlers of off_80DB318 (typed functions, called directly) */
void init_launched_object(BattleObject *obj);
void update_bomb_object(BattleObject *bomb);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Run this battle object's handler for its current state:
 * initialize as launched, update, or destroy. */
static void run_object_state_t3_0xae_80DB304(BattleObject *obj) {
    /* CurState is already a byte offset into the pointer table (0, 4, 8) */
    u32 stateOffset = obj->CurState;
    /* State handler pointer table */

    switch (stateOffset) {
    case CUR_STATE_INITIALIZE:
        init_launched_object(obj);
        break;
    case CUR_STATE_UPDATE:
        update_bomb_object(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b580) */
        break;
    }
}

/* t3_0xae_80DB304(battle object in r5); registers and flags are left as the handler sets them */
Next t3_0xae_80DB304(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    run_object_state_t3_0xae_80DB304(G(BattleObject, R5));
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_initLaunchedState ── */
FrontDirection front_direction_of(BattleObject *obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);

#define LAUNCH_SPRITE_ID        0xC62
#define LAUNCH_COLLISION_PARAMS 0x15050300
#define LAUNCH_SOUND            0xC4
#define LAUNCH_HIT_EFFECT       0xA
#define LAUNCH_SPEED            0x100000  /* initial X and Z speed */
#define LAUNCH_DISTANCE         0x1000000 /* start offset behind the panel and height */
#define LAUNCH_DURATION         0x10

/* Set up a launched object: give it a sprite and collision, start it high up and behind its panel,
 * send it forwards and upwards, and move it on to the update state. */
void init_launched_object(BattleObject *obj) {
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    battle_object_init_body(LAUNCH_SPRITE_ID, LAUNCH_COLLISION_PARAMS, obj);
    set_coordinates_from_panels(obj);

    u32 direction = front_direction_of(obj).facing_multiplier; /* +1 or -1 */
    obj->XVelocity = direction * LAUNCH_SPEED;
    obj->ZVelocity = LAUNCH_SPEED;
    obj->XCoord -= direction * LAUNCH_DISTANCE;
    obj->ZCoord = LAUNCH_DISTANCE;
    obj->Timer = LAUNCH_DURATION;

    /* The original passes a leftover of the coordinate calculation as the sound parameter; 0 stands for it. */
    play_sound_effect(LAUNCH_SOUND, 0);
    set_collision_hit_effect(obj, LAUNCH_HIT_EFFECT);
    clear_collision_region_object_clearCollisionRegion(obj);

    obj->CurState = CUR_STATE_UPDATE;
}

/* battleObject_initLaunchedState(r5 = battle object); r7 is saved across the calls */
Next battleObject_initLaunchedState(void) {
    u32 saved_r7 = R7;
    init_launched_object(G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runLaunchedFrameUpdate_80DB376 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
u32 present_collision_data(BattleObject *battle_object);
void update_bomb_battle_bombUpdate(BattleObject *bomb);
void update_vanish_and_destroy(BattleObject *obj);

/* Byte offsets into the bomb's action handler table, as CurAction holds them. */
enum { BOMB_ACTION_FLIGHT = 0, BOMB_ACTION_VANISH_AND_DESTROY = 4 };

/* Per-frame update of a bomb battle object: drop its collision data, spawn any
 * hit effect, run the current action (flight, or vanish and destroy), then
 * update the sprite and present the collision data again. */
void update_bomb_object(BattleObject *bomb) {
    remove_collision_data_object_removeCollisionData(bomb);
    spawn_collision_effect(bomb);

    switch (bomb->CurAction) {
    case BOMB_ACTION_FLIGHT:
        update_bomb_battle_bombUpdate(bomb);
        break;
    case BOMB_ACTION_VANISH_AND_DESTROY:
        update_vanish_and_destroy(bomb);
        break;
    default:
        /* past the end of the handler table: not a valid action */
        break;
    }

    /* The palette record, frame data and carry/overflow word are only handed
     * back by the sprite update, and nothing here reads them. */
    update_object_sprite_frame(bomb, 0, 0, 0);
    present_collision_data(bomb);
}

/* battleObject_runLaunchedFrameUpdate_80DB376(r5 = bomb object) */
Next battleObject_runLaunchedFrameUpdate_80DB376(void) {
    u32 object = R5;
    update_bomb_object(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_bombUpdate ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void crack_panels_with_offset_pattern(u32 panelX, u32 panelY, u32 patternIndex);
u32 spawn_area_blast(BattleObject *obj);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

/* Panel flags that make a landing bomb explode (otherwise it just disappears). */
#define BOMB_EXPLODE_PANEL_FLAGS 0x0F800010
#define BOMB_HIT_EFFECT          5
#define BOMB_CRACK_PATTERN       0xF
#define BOMB_NEXT_ACTION         4

/* Fly the thrown bomb until its timer expires, then land it: on a suitable panel it explodes (effect,
 * sound, cracked panel, hit region). */
void update_bomb_battle_bombUpdate(BattleObject *bomb) {
    if (--bomb->Timer != 0) {
        /* still in the air: advance along the arc */
        u32 xVelocity = bomb->XVelocity;
        bomb->XCoord += xVelocity;

        u32 zVelocity = bomb->ZVelocity;
        bomb->ZCoord -= zVelocity;
        return;
    }

    /* landed: snap to the target panel, on the ground */
    set_coordinates_from_panels(bomb);
    bomb->ZCoord = 0;

    PanelLookup_object_getPanelParameters panel = find_panel_parameters(bomb->PanelX, bomb->PanelY);

    if (panel.flags & BOMB_EXPLODE_PANEL_FLAGS) {
        u32 y = bomb->YCoord;
        spawn_effect_object_0(bomb->XCoord, y, bomb->ZCoord, BOMB_HIT_EFFECT);
        play_sound_effect(SOUND_HIT_BOMB_1, y);
        crack_panels_with_offset_pattern(bomb->PanelX, bomb->PanelY, BOMB_CRACK_PATTERN);
        spawn_area_blast(bomb);
        set_collision_region_object_setCollisionRegion(bomb, 1);
    }

    bomb->CurAction = BOMB_NEXT_ACTION;
    bomb->CurPhaseAndPhaseInitialized = 0;
}

/* battle_bombUpdate(r5 = bomb object) */
Next battle_bombUpdate(void) {
    u32 object = R5, saved_r6 = R6, saved_r7 = R7;
    update_bomb_battle_bombUpdate(G(BattleObject, R5));
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_updateVanishAndDestroy ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 check_current_panel_solid(BattleObject *obj);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum { VANISH_FRAMES = 0x1E, VANISH_EFFECT_PARAMS_object_updateVanishAndDestroy = 0x14, BLINK_HIDDEN_TIMER_BIT = 2 };

/* Remove the object's collision and switch it to the destroy state. */
static void destroy_vanished_object(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Drop the collision region of an object that something has collided with. */
static void clear_collision_if_touched(BattleObject *obj) {
    if (obj->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
    }
}

/* Blink a vanishing object until its timer runs out, then destroy it. An object over a non-solid panel
 * is replaced by an effect and destroyed at once. */
void update_vanish_and_destroy(BattleObject *obj) {
    bool panel_is_solid;
    s32 time_left;

    clear_collision_if_touched(obj);
    panel_is_solid = check_current_panel_solid(obj) != 0;

    if (!panel_is_solid) {
        /* Spawn the effect at the object's X/Y/Z position */
        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord,
                              VANISH_EFFECT_PARAMS_object_updateVanishAndDestroy);
        destroy_vanished_object(obj);
        return;
    }

    if (obj->PhaseInitialized == 0) {
        obj->Timer = VANISH_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Blink: visible for two frames, hidden for two frames */
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    if (obj->Timer & BLINK_HIDDEN_TIMER_BIT) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left > 0) {
        return;
    }

    destroy_vanished_object(obj);
}

/* object_updateVanishAndDestroy(r5 = battle object) */
Next object_updateVanishAndDestroy(void) {
    u32 object = R5;
    update_vanish_and_destroy(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initObjAE ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize_battle_initObjAE(BattleObject *object, u32 panelX, u32 panelY,
                                                                    u32 element, BattleObject *relatedObject,
                                                                    u32 damageCounterDisabler) {
    return basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object ID of the type-3 battle object this function creates. */
#define OBJECT_ID_AE 0xAE

/* Spawn battle object 0xAE and, if that succeeded, give it its basic battle setup. */
InitObjAEResult init_obj_ae(u32 panelX, u32 panelY, u32 initArg, u32 spawnArg, u32 spawnParam,
                            BattleObject *callerObject, u32 damageCounterDisabler) {
    InitObjAEResult result;
    SpawnedBattleObject spawned = spawn_type3(OBJECT_ID_AE, panelY, initArg, spawnArg, spawnParam);

    result.object = spawned.object;
    result.initResult = panelX;
    result.initArg = initArg;
    result.callerObject = (uintptr_t)callerObject;

    if (result.object != NULL) {
        result.initResult = call_BasicBattleObjectInitialize_battle_initObjAE(result.object, panelX, panelY, initArg,
                                                                              callerObject, damageCounterDisabler);
    }
    return result;
}

/* battle_initObjAE: panel X, panel Y and the remaining arguments in; the new object out in the first register. */
Next battle_initObjAE(void) {
    InitObjAEResult result = init_obj_ae(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = result.initResult;
    R3 = result.initArg;
    R5 = result.callerObject;
    RETURN_TO_CALLER();
}

/* ── object_crackPanelsWithOffsetPattern ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CrackPanelResult_object_crackPanelDup1 crack_panel_object_crackPanelDup1(u32 x, u32 y);
/* generated wrapper: object_crackPanelDup1 calls its typed function crack_panel_object_crackPanelDup1 directly (C values, no guest registers) */
static inline void call_object_crackPanelDup1(u32 x, u32 y) {
    crack_panel_object_crackPanelDup1(x, y);
}

enum {
    OFFSET_LIST_END = 0x7F /* dx value that ends a pattern list */
};

/* One entry of a panel pattern list, layout as this function uses it. */
typedef struct {
    s8 dx;
    s8 dy;
} PanelOffset;

/* Crack every panel of a pattern placed relative to (panelX, panelY).
 * The pattern is a list of signed (dx, dy) byte pairs, ended by dx = OFFSET_LIST_END. */
void crack_panels_with_offset_pattern(u32 panelX, u32 panelY, u32 patternIndex) {
    const PanelOffset *offset = (const PanelOffset *)PanelOffsetListsPointerTable[patternIndex];

    for (;;) {
        s32 dx = offset->dx;
        s32 dy = offset->dy;

        if (dx == OFFSET_LIST_END) {
            break;
        }
        call_object_crackPanelDup1(panelX + dx, panelY + dy);
        offset++;
    }
}

/* object_crackPanelsWithOffsetPattern(r0 = panel X, r1 = panel Y, r3 = pattern index) */
Next object_crackPanelsWithOffsetPattern(void) {
    crack_panels_with_offset_pattern(R0, R1, R3);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjAEByFacing_80DB4B4 ── */
InitObjAEResult init_obj_ae(u32 panelX, u32 panelY, u32 initArg, u32 spawnArg, u32 spawnParam,
                            BattleObject *callerObject, u32 damage);

enum {
    UNMIRRORED_PANEL_COLUMN = 5,
    MIRRORED_COLUMN_SHIFT = 3,
    MIDDLE_PANEL_ROW = 2,
    EFFECT_INIT_ARG = 0x10,
};

/* Spawn an 0xAE battle object for `obj` in the middle panel row. The column
 * depends on which way the object faces: UNMIRRORED_PANEL_COLUMN when its
 * alliance and direction flip agree, MIRRORED_COLUMN_SHIFT columns to the left
 * when they differ. spawn_arg, spawn_param and damage are the caller's values,
 * passed straight through to the initializer. */
InitObjAEResult spawn_facing_effect(u32 spawn_arg, u32 spawn_param, BattleObject *obj, u32 damage) {
    u32 mirrored = obj->Alliance ^ obj->DirectionFlip;
    u32 panel_column = UNMIRRORED_PANEL_COLUMN - MIRRORED_COLUMN_SHIFT * mirrored;

    return init_obj_ae(panel_column, MIDDLE_PANEL_ROW, EFFECT_INIT_ARG, spawn_arg, spawn_param, obj, damage);
}

/* Adapter for battle_spawnObjAEByFacing_80DB4B4: the battle object's address is
 * unchanged for the caller; the other outputs are those of battle_initObjAE. */
Next battle_spawnObjAEByFacing_80DB4B4(void) {
    u32 object = R5;
    InitObjAEResult result = spawn_facing_effect(R3, R4, G(BattleObject, object), R6);
    R1 = result.initResult;
    R3 = result.initArg;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_bombSpawnBlastArea_80DB4CE ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

#define DAMAGE_WORD_UPPER_BITS 0xFFFFF000

enum {
    BLAST_SHAKE_MAGNITUDE = 3,
    BLAST_SHAKE_FRAMES = 45,
    BLAST_DAMAGE = 100,
    BLAST_REGION_A_PARAMS = 0x405FF0A,
    BLAST_REGION_B_PARAMS = 0x405FF0C,
    BLAST_REGION_HIT_PARAM = 3,
    BLAST_PANEL_COUNT = 9
};

/* Shake the screen, place two collision regions on the object's panel, then spawn an
 * effect on each panel of the 3x3 area listed in byte_80DB540 ((dx, dy) signed byte
 * pairs, dx mirrored by the facing direction).
 * Returns the number of panels processed (the final loop counter). */
u32 spawn_area_blast(BattleObject *obj) {
    u32 damage;
    u32 i;

    camera_initShakeEffect(BLAST_SHAKE_MAGNITUDE, BLAST_SHAKE_FRAMES);

    /* Both regions deal the blast damage, keeping the upper bits of the object's damage word */
    damage = (obj->DamageAndStaminaDamageCounterDisabler & DAMAGE_WORD_UPPER_BITS) + BLAST_DAMAGE;
    spawn_dimming_region(obj->PanelX, obj->PanelY, 0, 0, BLAST_REGION_A_PARAMS, obj, damage, BLAST_REGION_HIT_PARAM);

    damage = (obj->DamageAndStaminaDamageCounterDisabler & DAMAGE_WORD_UPPER_BITS) + BLAST_DAMAGE;
    spawn_dimming_region(obj->PanelX, obj->PanelY, 0, 0, BLAST_REGION_B_PARAMS, obj, damage, BLAST_REGION_HIT_PARAM);

    for (i = 0; i < BLAST_PANEL_COUNT; i++) {
        const Rec_byte_80DB540 *offset = &byte_80DB540[i];
        u32 front = front_direction_of(obj).facing_multiplier;
        u32 panelX = obj->PanelX + offset->unk_00 * front;
        s32 dy = offset->unk_01;
        u32 panelY = obj->PanelY + dy;
        PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(panelX, panelY);

        spawn_effect_object_0(coords.x, coords.y, 0, 0);
    }

    return i;
}

/* battle_bombSpawnBlastArea_80DB4CE(r5 = battle object); r4 to r7 keep their entry values */
Next battle_bombSpawnBlastArea_80DB4CE(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    spawn_area_blast(G(BattleObject, R5));
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── t3_0xaf_80DB570 ── */
/* the handlers of jt_80DB584 (typed functions, called directly) */
ObjectInitResult_sub_80DB590 init_object_with_collision(BattleObject *object, u32 inherited_context);
void update_linked_attack_object(BattleObject *obj, u32 r7, u32 r8);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Per-frame update of battle object type 3 #0xAF: run the handler for its current state
 * (battleObject_initCollisionAndUpdate_80DB590, sub_80DB5E8, or object_genericDestroy). */
static u32 update_t3_0xaf(BattleObject *obj, u32 inherited_context) {
    /* CurState is already a byte offset into the handler table (0, 4, 8). */
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        return init_object_with_collision(obj, inherited_context).object;
    case CUR_STATE_UPDATE:
        update_linked_attack_object(obj, 0, inherited_context);
        return (uintptr_t)obj;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        return (uintptr_t)obj;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf73eb580) */
        return (uintptr_t)obj;
    }
}

/* t3_0xaf_80DB570(the battle object); the other registers pass through to the state handler */
Next t3_0xaf_80DB570(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = update_t3_0xaf(G(BattleObject, R5), R8);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_initCollisionAndUpdate_80DB590 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_sub_80DB590(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline void call_object_setupCollisionData_sub_80DB590(CollisionData *r0, u32 table_self, u32 table_target,
                                                              u32 hit_modifier, BattleObject *r5) {
    setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier);
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_sub_80DB590(u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

void place_in_front_of_related_object(BattleObject *obj);
/* generated wrapper: battleObject_placeRelativeToParent_80DB684 calls its typed function place_in_front_of_related_object directly (C values, no guest registers) */
static inline void call_sub_80DB684(BattleObject *obj) {
    place_in_front_of_related_object(obj);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80DB590(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
void update_linked_attack_object(BattleObject *obj, u32 collision_data_addr, u32 inherited_context);

enum {
    COLLISION_SELF_TYPE_battleObject_initCollisionAndUpdate_80DB590 =
        6, /* collision-type table entry for the object itself */
    COLLISION_TARGET_TYPE_battleObject_initCollisionAndUpdate_80DB590 =
        5,                   /* collision-type table entry for what it can hit */
    HIT_MODIFIER_NORMAL = 1, /* hit modifier of the normal variant */
    HIT_MODIFIER_VARIANT = 3 /* hit modifier when Param2 is set */
};

/* Init state of a battle object: create and set up its collision data, place it
 * on its panel, then switch to the update state and run the first update.
 * The object is freed if no collision data is available.
 * Returns the object's slot, along with the inherited context value it was given. */
ObjectInitResult_sub_80DB590 init_object_with_collision(BattleObject *object, u32 inherited_context) {
    ObjectInitResult_sub_80DB590 result = {(uintptr_t)object, inherited_context};

    CollisionData *collision_data = call_object_createCollisionData_sub_80DB590(object);
    if (collision_data == NULL) {
        release_battle_object_memory(object);
        return result;
    }

    /* Param2 selects the variant of this object */
    u32 hit_modifier = object->Param2 != 0 ? HIT_MODIFIER_VARIANT : HIT_MODIFIER_NORMAL;
    call_object_setupCollisionData_sub_80DB590(
        collision_data, COLLISION_SELF_TYPE_battleObject_initCollisionAndUpdate_80DB590,
        COLLISION_TARGET_TYPE_battleObject_initCollisionAndUpdate_80DB590, hit_modifier, object);

    u32 hit_effect = object->Param2 != 0 ? 1 : 0;
    call_object_setCollisionHitEffect_sub_80DB590(hit_effect, object);

    call_sub_80DB684(object);
    call_object_setCoordinatesFromPanels_sub_80DB590(object);
    update_collision_panels_object_updateCollisionPanels(object);
    present_collision_data(object);

    /* The non-zero variant raises a flag word that the object points to */
    if (object->Param2 != 0) {
        u32 *raised_flag = object->ExtraWords64;
        *raised_flag = 1;
    }

    /* Also resets the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* Presenting the collision leaves this object's collision data as the current
     * one, which the first update takes along with the object's own pointer to it */
    update_linked_attack_object(object, (uintptr_t)collision_data, (uintptr_t)collision_data);
    return result;
}

/* battleObject_initCollisionAndUpdate_80DB590(object, inherited context) -> object, inherited context */
Next battleObject_initCollisionAndUpdate_80DB590(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    ObjectInitResult_sub_80DB590 result = init_object_with_collision(G(BattleObject, R5), R8);
    R5 = result.object;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80DB5E8 ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_80DB5E8(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_80DB5E8(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

void place_in_front_of_related_object(BattleObject *obj);
/* generated wrapper: battleObject_placeRelativeToParent_80DB684 calls its typed function place_in_front_of_related_object directly (C values, no guest registers) */
static inline void call_sub_80DB684_sub_80DB5E8(BattleObject *obj) {
    place_in_front_of_related_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_80DB5E8(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

typedef struct {
    u32 panel_valid;
    u32 collision_flags;
} call_object_isCurrentPanelValid_result_sub_80DB5E8;
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline call_object_isCurrentPanelValid_result_sub_80DB5E8 call_object_isCurrentPanelValid_sub_80DB5E8(
    BattleObject *battleObject) {
    call_object_isValidPanel_result_object_isCurrentPanelValid result = check_current_panel(battleObject);
    return (call_object_isCurrentPanelValid_result_sub_80DB5E8){result.resultX, result.resultY};
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80DB5E8(BattleObject *obj) {
    release_battle_object_memory(obj);
}

void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
u32 present_collision_data(BattleObject *battle_object);
void free_collision_data(CollisionData *collisionData);

enum {
    PARENT_ACTION_DEFAULT = 0x1A, /* parent's action that keeps a Param2 == 0 object going */
    PARENT_ACTION_VARIANT = 0x56  /* the same for a Param2 != 0 object */
};

/* Update step for an attack object tied to a parent object.
 * While the parent stays in the matching action, the object keeps its collision on the
 * current panel. Otherwise (or once it is used up) it is destroyed. */
void update_linked_attack_object(BattleObject *obj, u32 removal_context, u32 presentation_context) {
    CollisionData *collision = obj->CollisionDataPtr;

    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    /* the parent's action that keeps this object going */
    u32 parent_action;
    if (collision->Region == 0 && obj->ExtraWord60 != obj->PanelXY) {
        /* no region set and not on the remembered panel: set region 1 */
        parent_action = 1;
        call_object_setCollisionRegion_sub_80DB5E8(parent_action, obj);
    } else {
        parent_action = obj->Param2 != 0 ? PARENT_ACTION_VARIANT : PARENT_ACTION_DEFAULT;
    }

    BattleObject *parent = obj->RelatedObject1Ptr;
    if (parent_action == parent->CurAction) {
        bool keep_going = true;

        if (collision->FlagsFromCollision != 0) {
            /* it hit something: remember the panel; only the Param2 == 0 variant carries on */
            call_object_clearCollisionRegion_sub_80DB5E8(obj);
            obj->ExtraWord60 = obj->PanelXY;
            keep_going = obj->Param2 == 0;
        }

        if (keep_going) {
            call_sub_80DB684_sub_80DB5E8(obj);
            u32 row_magnitude = 0;
            update_object_panels_with_row_magnitude(obj, &row_magnitude);
            call_object_updateCollisionPanels_sub_80DB5E8(obj);
            call_object_isCurrentPanelValid_result_sub_80DB5E8 panel = call_object_isCurrentPanelValid_sub_80DB5E8(obj);
            if (panel.panel_valid != 0) {
                present_collision_data(obj);
                return;
            }
        }
    }

    /* destroy the object, clearing the owner's reference for the Param2 variant */
    if (obj->Param2 != 0) {
        *(u32 *)obj->ExtraWord64 = 0;
    }

    call_object_clearCollisionRegion_sub_80DB5E8(obj);
    free_collision_data(obj->CollisionDataPtr);
    call_object_freeMemory_sub_80DB5E8(obj);
}

/* sub_80DB5E8(r5 = battle object, r7, r8) */
Next sub_80DB5E8(void) {
    u32 saved_r4 = R4; /* callees that run register code may change r4 and r6 */
    u32 saved_r6 = R6;
    update_linked_attack_object(G(BattleObject, R5), R7, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType3AFChild_80DB666 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Type 3 object index of the object spawned here */
#define SPAWNED_OBJECT_INDEX_sub_80DB666 0xAF

/* Spawn a type 3 object as a child of `parent`, giving it the requested element,
 * damage and counter disabler, extra word, and the parent's alliance and facing.
 * Does nothing more if no object slot is free. */
SpawnChildResult_sub_80DB666 spawn_child_object_sub_80DB666(u32 x, u32 element, u32 z, u32 spawn_param,
                                                            BattleObject *parent, u32 damage_and_disabler,
                                                            u32 extra_word) {
    SpawnedBattleObject spawn = spawn_type3(SPAWNED_OBJECT_INDEX_sub_80DB666, x, element, z, spawn_param);
    BattleObject *child = spawn.object; /* NULL if the spawn failed */
    /* what the spawner left, replaced by the parent's alliance and flip on success */
    u32 list_head_or_alliance = spawn.list_head_or_slot_map;

    if (child != NULL) {
        child->Element = element;
        child->DamageAndStaminaDamageCounterDisabler = damage_and_disabler;
        list_head_or_alliance = parent->AllianceAndDirectionFlip;
        child->AllianceAndDirectionFlip = list_head_or_alliance;
        child->RelatedObject1Ptr = parent;
        child->ExtraWord64 = extra_word;
    }
    return (SpawnChildResult_sub_80DB666){list_head_or_alliance, element, (uintptr_t)parent};
}

/* battle_spawnType3AFChild_80DB666(r1 = x, r2 = element, r3 = z, r4 = spawn parameter, r5 = parent object,
 * r6 = damage and counter disabler, r7 = extra word) -> r1, r3 = element, r5 = parent; r7 is unchanged */
Next battle_spawnType3AFChild_80DB666(void) {
    SpawnChildResult_sub_80DB666 result = spawn_child_object_sub_80DB666(R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R1 = result.allianceOrListHead;
    R3 = result.element;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_placeRelativeToParent_80DB684 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80DB684(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Horizontal distance per unit of Param1 (16.16 fixed point: 58 pixels) */
#define FRONT_OFFSET_STEP 0x3A0000

/* Place the object Param1 steps in front of its related object, on the same row. */
void place_in_front_of_related_object(BattleObject *obj) {
    u32 direction = call_object_getFrontDirection_sub_80DB684(obj);
    u32 distance = (u32)obj->Param1 * FRONT_OFFSET_STEP;
    BattleObject *related = obj->RelatedObject1Ptr;

    obj->XCoord = direction * distance + related->XCoord;
    obj->YCoord = related->YCoord;
}

/* battleObject_placeRelativeToParent_80DB684(r5 = battle object) */
Next battleObject_placeRelativeToParent_80DB684(void) {
    place_in_front_of_related_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
