/*
 * battle/objects/wind_gusts.c
 * The gusts of Wind, Fan, WindRack and the enemy WindBox.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x48_80CCFDC ── */
void init_object_from_hp_table(BattleObject *object, u32 update_param, u32 update_work, u32 update_extra_a,
                               u32 update_extra_b);
void update_battle_object_battle_objectPerFrameUpdate(ObjectHeader *object, u32 update_param, u32 update_work,
                                                      u32 update_extra_a, u32 update_extra_b);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame entry of battle object type 3, index 0x48: run the handler for its current state
 * (initialize from the HP table, update, or destroy). The update values are handed on to the
 * initialization and update handlers. */
static void run_object_state_t3_0x48_80CCFDC(BattleObject *object, u32 update_param, u32 update_work,
                                             u32 update_extra_a, u32 update_extra_b) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_from_hp_table(object, update_param, update_work, update_extra_a, update_extra_b);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_battle_objectPerFrameUpdate((ObjectHeader *)object, update_param, update_work,
                                                         update_extra_a, update_extra_b);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* t3_0x48_80CCFDC(r5 = battle object); registers and flags are left as the handler sets them */
Next t3_0x48_80CCFDC(void) {
    run_object_state_t3_0x48_80CCFDC(G(BattleObject, R5), R4, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battleObject_initFromHPTableByParam1_80CCFFC ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 present_collision_data(BattleObject *battle_object);
void update_battle_object_battle_objectPerFrameUpdate(ObjectHeader *object, u32 update_param, u32 update_work,
                                                      u32 update_extra_a, u32 update_extra_b);

enum {
    HP_OBJECT_SPRITE_LOAD_FLAGS = 0x80, /* sprite load flags used for this object */
    HP_OBJECT_SPRITE_CATEGORY = 4,
    HP_OBJECT_SPRITE_INDEX = 9,
    HP_OBJECT_NAME_ID_BASE = 0xD6,         /* name ID of variant 0; Param1 is added */
    HP_OBJECT_LIFETIME_TIMER = 0x5A0,      /* starting value of the object's timer */
    HP_OBJECT_COLLISION_SELF_TYPE = 0x13,  /* collision-type table entry for itself */
    HP_OBJECT_COLLISION_TARGET_TYPE = 0x14 /* collision-type table entry for its targets */
};

/* Initialise a battle object whose HP comes from a per-variant table indexed by Param1:
 * set up its sprite, panel position, stats and collision data, then run its first update.
 * If no collision data can be allocated, the object is freed instead.
 * The update_* values are handed on unchanged to the per-frame update. */
void init_object_from_hp_table(BattleObject *object, u32 update_param, u32 update_work, u32 update_extra_a,
                               u32 update_extra_b) {
    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* sprite: load it, pick the variant's palette, start animation 0 facing the right way */
    load_object_sprite_sprite_load(HP_OBJECT_SPRITE_LOAD_FLAGS, HP_OBJECT_SPRITE_CATEGORY, HP_OBJECT_SPRITE_INDEX,
                                   (ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    set_sprite_palette(object->Param1, (ObjectHeader *)object);
    object->CurAnimAndCurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    sprite_update_frame((ObjectHeader *)object);
    ObjectFlip flip = read_object_flip(object);
    set_sprite_flip_sprite_setFlip(flip.flipped, (uintptr_t)object);

    /* position on the field */
    set_coordinates_from_panels(object);
    object->ZCoord = 0;
    object->FuturePanelXY = object->PanelXY;

    /* stats: one table entry per variant, which holds the HP */
    object->Element = 0;
    object->NameID = HP_OBJECT_NAME_ID_BASE + object->Param1;
    const Rec_byte_80CCFD4 *stats = &byte_80CCFD4[object->Param1];
    object->ExtraWord60 = (uintptr_t)stats;
    u16 hp = stats->unk_02;
    object->HP = hp;
    object->MaxHP = hp;
    object->Timer = HP_OBJECT_LIFETIME_TIMER;

    CollisionAlloc collision = create_collision_data(object);
    if (collision.data == NULL) {
        release_battle_object_memory(object);
        return;
    }
    u32 frozen_self_flags = HP_OBJECT_COLLISION_TARGET_TYPE;
    setup_collision_data_reporting_frozen_flags(collision.data, object, object, HP_OBJECT_COLLISION_SELF_TYPE,
                                                HP_OBJECT_COLLISION_TARGET_TYPE, 0, &frozen_self_flags);
    present_collision_data(object);

    object->CurState = CUR_STATE_UPDATE;
    /* the first update runs with the object's new collision data */
    update_battle_object_battle_objectPerFrameUpdate((ObjectHeader *)object, update_param, update_work, update_extra_a,
                                                     update_extra_b);
}

/* battleObject_initFromHPTableByParam1_80CCFFC(r5 = battle object)
 * The output registers and flags are the ones left by the last function called. */
Next battleObject_initFromHPTableByParam1_80CCFFC(void) {
    u32 saved_r7 = R7;
    init_object_from_hp_table(G(BattleObject, R5), R4, R9, R11, R12);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectPerFrameUpdate ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void finish_collision_hit_reaction(u32 entry_r4, BattleObject *object);
void count_down_object_timer(BattleObject *object);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
u32 present_collision_data(BattleObject *battle_object);

/* Per-frame update shared by this kind of battle object.
 *
 * Marks the object visible, resolves last frame's hit reaction and timers,
 * runs the handler for its current action, then updates its sprite and
 * publishes its collision data.
 *
 * The values after the object are only handed on to the hit reaction and the
 * action dispatcher. */
void update_battle_object_battle_objectPerFrameUpdate(ObjectHeader *object, u32 update_param, u32 update_work,
                                                      u32 update_extra_a, u32 update_extra_b) {
    BattleObject *battle_object = (BattleObject *)object;

    object->Flags |= OBJECT_FLAG_VISIBLE;

    clear_final_palette(object);
    finish_collision_hit_reaction(update_param, battle_object);
    count_down_object_timer(battle_object);

    /* Run the object's current action from its handler table. */
    dispatch_battle_action(A_off_80CD0B8, 0, 0, update_param, battle_object, update_work, update_extra_a,
                           update_extra_b);

    update_object_sprite_frame(battle_object, 0, 0, 0);
    present_collision_data(battle_object);
}

Next battle_objectPerFrameUpdate(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    update_battle_object_battle_objectPerFrameUpdate(G(ObjectHeader, R5), R4, R9, R11, R12);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80CD0E0 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ENTER_ACTION_SOUND = 0x94, /* sound effect played as the object enters the action */
    ACTION_TIMED = 8           /* action the object switches to */
};

/* Play the start sound, load the object's timer from the first byte of its
 * extra variables and move it to the timed action, starting at phase 0. */
static u8 *begin_timed_action(BattleObject *obj, u32 soundParam) {
    u8 *result;

    play_sound_effect(ENTER_ACTION_SOUND, soundParam);

    result = obj->ExtraBytes60;
    obj->Timer2 = *result;
    obj->CurAction = ACTION_TIMED;
    /* Clears both CurPhase and PhaseInitialized. */
    obj->CurPhaseAndPhaseInitialized = 0;

    return result;
}

Next sub_80CD0E0(void) {
    u8 *result = begin_timed_action(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_dispatchPhase2 ── */
RecordDropResult record_drop_and_advance_phase(BattleObject *object, u32 sound_param);
u32 wait_timer_then_advance_action(BattleObject *object);

/* CurPhase is a byte offset into the two-entry phase handler table. */
enum { PHASE_RECORD_DROP = 0, PHASE_WAIT_TIMER_object_dispatchPhase2 = 4 };

/* Run the battle object's current phase: record its drop first, then wait out the timer
 * before advancing its action. */
static void dispatch_object_phase2(BattleObject *object, u32 sound_param) {
    switch (object->CurPhase) {
    case PHASE_RECORD_DROP:
        record_drop_and_advance_phase(object, sound_param);
        break;
    case PHASE_WAIT_TIMER_object_dispatchPhase2:
        wait_timer_then_advance_action(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* object_dispatchPhase2(r5 = battle object, r2 = sound parameter for the drop phase) */
Next object_dispatchPhase2(void) {
    dispatch_object_phase2(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_recordDropAndAdvancePhase_80CD114 ── */
/* Value for CurPhase = 4 with PhaseInitialized cleared (written as one halfword). */
#define DROP_ENTRY_NEXT_PHASE 4

/* Sound effect played when a drop entry is recorded. The ID is named from its use
 * here; rename it once the sound effect table is identified. */
#define SOUND_EFFECT_DROP_ENTRY_RECORDED 0xAD

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SetDropEntryResult set_drop_entry(BattleObject *object, u32 alliance, u32 dropFlag);

/* Play sound effect 0xAD, register a drop entry for this battle object under its
 * alliance, then move the object on to phase 4. */
RecordDropResult record_drop_and_advance_phase(BattleObject *object, u32 sound_param) {
    RecordDropResult result;

    /* sound effect: drop entry recorded */
    play_sound_effect(SOUND_EFFECT_DROP_ENTRY_RECORDED, sound_param);
    result.drop_flag = 0;
    result.drop = set_drop_entry(object, object->Alliance, result.drop_flag);
    object->CurPhaseAndPhaseInitialized = DROP_ENTRY_NEXT_PHASE;
    result.phase = DROP_ENTRY_NEXT_PHASE;
    return result;
}

/* battleObject_recordDropAndAdvancePhase_80CD114(r5 = battle object, r2 = passed through to PlaySoundEffect) */
Next battleObject_recordDropAndAdvancePhase_80CD114(void) {
    RecordDropResult result = record_drop_and_advance_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_waitTimerThenAdvanceAction ── */
/* Count down the object's Timer2. When it expires, move the object on to
 * action 9 (starting at its first phase) with ExtraVars+0xC set to 3.
 * Returns the timer value from before this tick. */
u32 wait_timer_then_advance_action(BattleObject *object) {
    u32 timer = object->Timer2;

    object->Timer2 = timer - 1;
    if (timer == 1) {
        object->ExtraWord6c = BATTLE_OBJ_EXTRA_TIMER_WAIT;
        object->CurAction = CUR_ACTION_TIMER_WAIT_ADVANCE;
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return timer;
}

Next battle_waitTimerThenAdvanceAction(void) {
    u32 timer = wait_timer_then_advance_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectStepByPhase ── */
void step_battle_object_variant(BattleObject *object);
u32 tick_end_phase_wait(BattleObject *obj);

/* CurPhase is a byte offset into the phase handler table. */
enum {
    PHASE_STEP_VARIANT = 0,
    PHASE_WAIT_END = 4,
};

/* What the phase handler's step leaves behind: its value and the carry and overflow of its last compare or add. */
typedef struct {
    u32 value;
    bool carry;
    bool overflow;
} PhaseStepResult;

/* Run one step of a battle object according to its current phase.
 * The address of the chosen handler is stored through handler_address before the handler runs. */
static PhaseStepResult step_object_by_phase(BattleObject *object, u32 *handler_address) {
    u32 phase_offset = object->CurPhase;
    PhaseStepResult result = {phase_offset, false, false};
    u32 timer;

    *handler_address = off_80CD158[phase_offset / sizeof(*off_80CD158)]; /* ROM table of phase handlers */

    switch (phase_offset) {
    case PHASE_STEP_VARIANT:
        step_battle_object_variant(object);
        break;
    case PHASE_WAIT_END:
        /* flags of comparing the timer, as it was before this tick, with 1 */
        timer = tick_end_phase_wait(object);
        result.value = timer - 1;
        result.carry = timer >= 1;
        result.overflow = (((timer ^ 1) & (timer ^ (timer - 1))) >> 31) != 0;
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return result;
}

/* battle_objectStepByPhase(r5 = battle object); results are whatever the handler leaves */
Next battle_objectStepByPhase(void) {
    u32 saved4 = R4, saved6 = R6, saved7 = R7;
    PhaseStepResult result = step_object_by_phase(G(BattleObject, R5), &R1);
    R4 = saved4, R6 = saved6, R7 = saved7;
    R0 = result.value;
    SET_FLAGS_NZ(result.value);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_objectStepVariant ── */
Sub80CD26CPanel find_panel_in_front_of_closest_match(u32 row, BattleObject *obj, u32 *checked_index);
FarthestClearColumn scan_for_farthest_clear_column(BattleObject *object, u32 row, u32 *checked_index);
SpawnObject49Outcome spawn_object49(u32 panel_x, u32 panel_y, u32 alliance, u32 spawn_z, u32 spawn_params, u32 damage,
                                    u8 *spawned_flag, BattleObject *owner);

enum {
    SWEPT_ROW_COUNT = 3,
    VARIANT_IN_FRONT_OF_MATCH = 0 /* the spawn variant that looks for a matching panel; others take the farthest one */
};

/* When one of the two child slots is free, take the next row and spawn a child on a panel of it, if it has one. */
void step_battle_object_variant(BattleObject *object) {
    if (object->ExtraByte64 != 0 && object->ExtraByte65 != 0) {
        return;
    }
    /* Cycle through rows 3, 2, 1. */
    if (--object->ExtraWord6c == 0) {
        object->ExtraWord6c = SWEPT_ROW_COUNT;
    }
    u32 row = object->ExtraWord6c;
    u32 variant = object->VariantParams->unk_01;
    u32 checked_index = 0;
    u32 column = variant == VARIANT_IN_FRONT_OF_MATCH
                     ? find_panel_in_front_of_closest_match(row, object, &checked_index).x
                     : scan_for_farthest_clear_column(object, row, &checked_index).column;
    if (column == 0) {
        return;
    }
    /* the child's height is what the panel lookup leaves */
    spawn_object49(column, row, object->AllianceAndDirectionFlip, checked_index, variant, 0, object->ExtraBytes60,
                   object);
    object->Timer2 = BATTLE_OBJ_TIMER2_SPAWN_COLLISION;
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

/* battle_objectStepVariant(r5 = battle object) */
Next battle_objectStepVariant(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    step_battle_object_variant(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitTimer2EndPhase ── */
/* Count down the object's second timer; when it runs out, reset the current
 * phase (and its "initialized" byte) so the battle object leaves the wait.
 * Returns the timer value from before the tick. */
u32 tick_end_phase_wait(BattleObject *obj) {
    u32 timer = obj->Timer2;

    obj->Timer2 = timer - 1;
    if (timer == 1) {
        obj->CurPhaseAndPhaseInitialized = 0;
    }

    return timer;
}

/* battle_waitTimer2EndPhase(battle object) -> remaining time, flags of the countdown */
Next battle_waitTimer2EndPhase(void) {
    u32 timer = tick_end_phase_wait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_bombExplodeAndDestroy ── */
u32 get_object_flags2(BattleObject *object_addr);
void spawn_with_object_attrs(u32 attrs, BattleObject *object);
BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
u32 clear_drop_entry_by_id(u32 dropId);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

enum {
    BOMB_FLAG2_PLAIN_DESTROY = 0x8000, /* if clear: explode with a sound and effect */
    BOMB_FLAG2_SPAWN_ATTRS = 0x300000, /* spawn an object inheriting the bomb's attributes */
    BOMB_BLINK_STILL_RUNNING = 0,
    BOMB_BLINK_TIMER_EXPIRED = 1,
    BOMB_HIT_EFFECT_PARAMS = 0,
    BOMB_BLINK_EFFECT_PARAMS = 0x14,
    BOMB_BLINK_EFFECT_Z_RAISE = 0xC << 16
};

typedef struct {
    u32 state; /* also the value N/Z are taken from */
    u32 mask;
    u32 panelWord;    /* left by the panel release; the sound parameter while still blinking */
    u32 effectParams; /* parameters of the last effect spawned here */
    u32 compareLeft;  /* operands of the compare that yields the final C and V */
    u32 compareRight;
} BombDestroyResult;

/* Blow up a bomb object: show its explosion (depending on its status flags), then
 * remove it from the battle and switch it to the destroy state. */
static BombDestroyResult explode_and_destroy_bomb(u32 soundParam, u32 effectParams, BattleObject *bomb) {
    BombDestroyResult result;
    u32 flags;

    result.panelWord = soundParam;
    result.effectParams = effectParams;

    bomb->ExtraWord64 = 0;
    flags = get_object_flags2(bomb);

    if (!(flags & BOMB_FLAG2_PLAIN_DESTROY)) {
        /* Normal explosion: bomb hit sound and effect at the bomb's position */
        play_sound_effect(SOUND_HIT_BOMB_1, soundParam);
        result.effectParams = BOMB_HIT_EFFECT_PARAMS;
        spawn_effect_object_0(bomb->XCoord, bomb->YCoord, bomb->ZCoord, BOMB_HIT_EFFECT_PARAMS);
    } else if (flags & BOMB_FLAG2_SPAWN_ATTRS) {
        spawn_with_object_attrs(0, bomb);
    } else {
        BlinkResult_battle_objectDestroyBlinkStep step = destroy_blink_step(flags, bomb);

        if (step.state == BOMB_BLINK_STILL_RUNNING) { /* try again next frame */
            result.state = step.state;
            result.mask = step.mask;
            result.compareLeft = 0; /* equal operands: carry set, no overflow */
            result.compareRight = 0;
            return result;
        }

        if (step.state != BOMB_BLINK_TIMER_EXPIRED) {
            result.effectParams = BOMB_BLINK_EFFECT_PARAMS;
            spawn_effect_object_0(bomb->XCoord, bomb->YCoord, bomb->ZCoord + BOMB_BLINK_EFFECT_Z_RAISE,
                                  BOMB_BLINK_EFFECT_PARAMS);
        }
    }

    /* Take the bomb off the battlefield */
    u32 bombAddr = (uintptr_t)bomb;
    u32 listCount, listLastEntry;

    dispatch_destroy_events(bomb);
    clear_battle_object_list(bombAddr, &listCount, &listLastEntry);
    clear_drop_entry_by_id(bombAddr);
    clear_collision_region_object_clearCollisionRegion(bomb);

    u32 panelX = bomb->FuturePanelX;
    u32 panelY = bomb->FuturePanelY;
    RemovePanelReserveResult reserve = remove_panel_reserve(panelX, panelY, bombAddr);

    bomb->Flags &= ~OBJECT_FLAG_VISIBLE;
    bomb->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    result.state = CUR_STATE_DESTROY;
    result.mask = OBJECT_FLAG_VISIBLE;
    result.panelWord = reserve.reserve_flag_or_lookup_address;
    result.compareLeft = reserve.cmp_a;
    result.compareRight = reserve.cmp_b;
    return result;
}

/* battle_bombExplodeAndDestroy(r2, r5 = bomb object) -> r0, r1, r2, r4, flags */
Next battle_bombExplodeAndDestroy(void) {
    u32 object = R5, saved_r7 = R7;
    BombDestroyResult result = explode_and_destroy_bomb(R2, R4, G(BattleObject, R5));
    R0 = result.state, R1 = result.mask;
    R2 = result.panelWord, R4 = result.effectParams;
    R5 = object, R7 = saved_r7;
    SET_FLAGS_CMP(result.compareLeft, result.compareRight); /* C and V */
    SET_FLAGS_NZ(result.state);                             /* N and Z */
    RETURN_TO_CALLER();
}

/* ── battle_findFarthestClearPanelColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
PanelQuery query_panel(u32 panelX, u32 panelY);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_findFarthestClearPanelColumn(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Panel parameter bit that disqualifies a panel in this search. */
#define PANEL_NOT_CLEAR_FLAG 0x800000

/* Battle field columns: the first column is 1, the last is 6, and 7 is one past the right edge. */
#define FIELD_FIRST_COLUMN 1
#define FIELD_COLUMN_SPAN  5 /* distance from the first column to the last */
#define FIELD_END_COLUMN   7 /* first column past the right edge */

/* The column found (0 if none) and whether the scan left the field without finding one. */

/* Scan a row for the clear panel farthest ahead of the battle object: start at
 * the far end of the field (column 1 or 6) and walk back towards the object's
 * side. Returns column 0 if no panel in the row is clear.
 * checked_index is set from the last find_panel_parameters call; it stays as it is when there is none. */
FarthestClearColumn scan_for_farthest_clear_column(BattleObject *object, u32 row, u32 *checked_index) {
    u32 front_direction = call_object_getFrontDirection_battle_findFarthestClearPanelColumn(object); /* +1 or -1 */
    u32 facing = object->Alliance ^ object->DirectionFlip;
    u32 column = (facing ^ 1) * FIELD_COLUMN_SPAN + FIELD_FIRST_COLUMN;

    for (;;) {
        PanelQuery panel_query = query_panel(column, row);
        *checked_index = panel_query.checkedIndex;
        if ((panel_query.lookup.flags & PANEL_NOT_CLEAR_FLAG) == 0) {
            FarthestClearColumn found = {column, false};
            return found;
        }

        /* the next step would reach column 0 */
        if (column == front_direction) {
            break;
        }

        column -= front_direction;
        if ((s32)column >= FIELD_END_COLUMN) { /* ran off the right edge */
            break;
        }
    }

    FarthestClearColumn none = {0, true};
    return none;
}

/* battle_findFarthestClearPanelColumn(r1 = panel row, r5 = battle object)
 * -> r0 = column, or 0 if none; r1 = row */
Next battle_findFarthestClearPanelColumn(void) {
    u32 row = R1;
    FarthestClearColumn search = scan_for_farthest_clear_column(G(BattleObject, R5), row, &R3);
    R0 = search.column;
    R1 = row;
    /* a found panel keeps the lookup's carry and overflow; leaving the field sets carry and clears overflow */
    cpu.c = CARRY_FLAG() | search.left_field;
    cpu.v = OVERFLOW_FLAG() & !search.left_field;
    RETURN_TO_CALLER();
}

/* ── battleObject_findPanelInFrontOfMatch_80CD26C ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelSearchResult_object_getClosestPanelMatchingRowFiltered
find_closest_panel_object_getClosestPanelMatchingRowFiltered(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                                             u32 callerValueA, BattleObject *callerValueB);

PanelQuery query_panel(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_sub_80CD26C(u32 object, u32 extra, u32 *checked_index) {
    PanelQuery panel_query = query_panel(object, extra);
    *checked_index = panel_query.checkedIndex;
    return panel_query.lookup.flags;
}

/* Panel flag that rules out the panel in front of the found one */
#define SUB_80CD26C_PANEL_BLOCK_FLAG 0x800000

/* Find the closest panel matching the attacker's alliance filter, searching by row from `row`,
 * and step one panel from it in the attacker's front direction. Returns that panel's X (0 if the
 * panel has flag 0x800000) and its row.
 * checked_index is set from the last find_panel_parameters call. */
Sub80CD26CPanel find_panel_in_front_of_closest_match(u32 row, BattleObject *obj, u32 *checked_index) {
    u32 front_direction = front_direction_of(obj).facing_multiplier;

    u32 alliance = obj->Alliance;
    /* two filter words per alliance: required panel flags, forbidden panel flags */
    const Rec_byte_80CD2A4 *filter = &byte_80CD2A4[alliance];
    u32 search_side = alliance ^ obj->DirectionFlip;

    /* the search only hands its caller value back, and nothing here uses it */
    PanelSearchResult_object_getClosestPanelMatchingRowFiltered match =
        find_closest_panel_object_getClosestPanelMatchingRowFiltered(search_side, row, filter->unk_00, filter->unk_04,
                                                                     0, obj);

    Sub80CD26CPanel panel = {match.position + front_direction, match.filterArg1};

    if (call_object_getPanelParameters_sub_80CD26C(panel.x, panel.y, checked_index) & SUB_80CD26C_PANEL_BLOCK_FLAG) {
        panel.x = 0;
    }

    return panel;
}

/* battleObject_findPanelInFrontOfMatch_80CD26C(r1 = row, r5 = battle object) -> r0 = panel X or 0, r1 = row
 * r2, r3 and v are left as object_getPanelParameters returns them. */
Next battleObject_findPanelInFrontOfMatch_80CD26C(void) {
    u32 saved_row = R1;
    u32 saved_r4 = R4;
    R0 = find_panel_in_front_of_closest_match(saved_row, G(BattleObject, R5), &R3).x;
    R1 = saved_row;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnChipPanelObject ── */
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);
typedef struct {
    u32 address;
    u32 displaced_object;
    u32 spare_value;
} call_setFieldBattleObject_800F614_result_battle_spawnChipPanelObject;
/* generated wrapper: setFieldBattleObject_800F614 calls its typed function place_battle_object directly (C values, no guest registers) */
static inline call_setFieldBattleObject_800F614_result_battle_spawnChipPanelObject
call_setFieldBattleObject_800F614_battle_spawnChipPanelObject(u32 new_object, u32 alliance, u32 type) {
    struct BattleSlotResult result = place_battle_object(G(BattleObject, new_object), alliance, type);
    return (call_setFieldBattleObject_800F614_result_battle_spawnChipPanelObject){
        result.address, result.displaced_object, result.spare_value};
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define CHIP_PANEL_OBJECT_ID 0x48

/* Spawn the chip panel battle object (type 3) at a panel, set its damage word and
 * alliance/facing, and register it on the field. Does nothing more if no slot is free.
 * spawnParam3 and spawnParam4 are only forwarded to the spawn. The caller's current
 * object is handed back unchanged. */
BattleObject *spawn_chip_panel_object(u32 panelX, u32 panelY, u32 allianceAndFlip, u32 spawnParam3, u32 spawnParam4,
                                      u32 damageWord, BattleObject *callerR5) {
    SpawnedBattleObject spawned = spawn_type3(CHIP_PANEL_OBJECT_ID, panelY, allianceAndFlip, spawnParam3, spawnParam4);

    if (spawned.object == NULL) {
        return callerR5;
    }

    BattleObject *object = spawned.object;

    object->DamageAndStaminaDamageCounterDisabler = damageWord;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->AllianceAndDirectionFlip = allianceAndFlip;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    u32 alliance = allianceAndFlip & 0xFF;
    call_setFieldBattleObject_800F614_battle_spawnChipPanelObject((uintptr_t)spawned.object, alliance, 1);

    return callerR5;
}

/* battle_spawnChipPanelObject(r0 = panel X, r1 = panel Y, r2 = alliance and flip,
 *                             r3, r4 = spawn parameters, r6 = damage word) */
Next battle_spawnChipPanelObject(void) {
    BattleObject *result = spawn_chip_panel_object(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    R5 = (u32)(uintptr_t)result;
    RETURN_TO_CALLER();
}

/* ── t3_0x49_80CD2EC ── */
void init_snake_arm_head(BattleObject *object);
void snakearm_headStateHandler_impl(BattleObject *head);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of the head of the snake arm: run the handler of its current state, then advance its sprite. */
static void step_snake_arm_head(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_snake_arm_head(object);
        break;
    case CUR_STATE_UPDATE:
        snakearm_headStateHandler_impl(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x49_80CD2EC(r5 = battle object) */
Next t3_0x49_80CD2EC(void) {
    u32 saved_r5 = R5;
    step_snake_arm_head(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSnakeArmHead_80CD310 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 flip_direction(u32 a, u32 b);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 present_collision_data(BattleObject *battle_object);
void snakearm_headStateHandler_impl(BattleObject *r5);

enum {
    PARAM1_HIDDEN_FLAG = 0x80, /* head is not made visible */
    PARAM1_SIDE_MASK = 0x7F,   /* low bits of Param1 that flip the facing side */
    HEAD_SPRITE_LOAD_FLAGS = 0x80,
    HEAD_SPRITE_CATEGORY = 0x0C,
    HEAD_SPRITE_INDEX = 0x2E,
    HEAD_ELEMENT = 5,
    HEAD_SPEED = 0xA0000, /* horizontal speed in the facing direction */
    HEAD_SELF_COLLISION_TYPE = 0x1E,
    HEAD_TARGET_COLLISION_TYPE = 5,
    HEAD_HIT_MODIFIER_ODD = 4,
    HEAD_HIT_MODIFIER_EVEN = 8
};

/* Snake arm head setup. Loads the head sprite, sets its flip, palette and
 * coordinates, then builds its collision data and runs the head's state handler.
 * If no collision data is available, the object is freed instead.
 * The last two arguments are only handed on to the state handler. */
void init_snake_arm_head(BattleObject *object) {
    u32 flip_bits, alliance_side, direction, hit_modifier;
    CollisionData *collision;

    if ((object->Param1 & PARAM1_HIDDEN_FLAG) == 0) {
        object->Flags |= OBJECT_FLAG_VISIBLE;
    }

    /* Load the head sprite and set up its animation. */
    load_object_sprite_sprite_load(HEAD_SPRITE_LOAD_FLAGS, HEAD_SPRITE_CATEGORY, HEAD_SPRITE_INDEX,
                                   (ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    object->CurAnimAndCurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    sprite_update_frame((ObjectHeader *)object);

    /* Flip the sprite: the object's current flip XOR Param1. */
    flip_bits = (read_object_flip(object).flipped & PARAM1_SIDE_MASK) ^ object->Param1;
    set_sprite_flip_sprite_setFlip(flip_bits, (uintptr_t)object);

    object->Element = HEAD_ELEMENT;
    set_sprite_palette(object->Param1 + object->Param1, (ObjectHeader *)object);
    set_coordinates_from_panels(object);
    object->ZCoord = 0;

    /* Horizontal velocity points the way the head faces. */
    alliance_side = object->Alliance ^ (object->Param1 & PARAM1_SIDE_MASK);
    direction = flip_direction(alliance_side, object->DirectionFlip);
    object->XVelocity = direction * HEAD_SPEED;

    collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }

    hit_modifier = (object->Param1 & 1) ? HEAD_HIT_MODIFIER_ODD : HEAD_HIT_MODIFIER_EVEN;
    setup_collision_data(collision, object, object, HEAD_SELF_COLLISION_TYPE, HEAD_TARGET_COLLISION_TYPE, hit_modifier);
    collision->SelfDamage = 0;

    present_collision_data(object);
    object->CurState = CUR_STATE_UPDATE;

    /* The handler gets the head's own collision data, as left by presenting it. */
    snakearm_headStateHandler_impl(object);
}

/* battleObject_initSnakeArmHead_80CD310: thin adapter. The output registers are
 * left as the state handler (or, on the early exit, the caller) had them. */
Next battleObject_initSnakeArmHead_80CD310(void) {
    u32 saved_r5 = R5;
    init_snake_arm_head(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── snakearm_headStateHandler ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
BattleOverResult check_battle_over(void);
void object_stepXAndDestroyIfBlocked_impl(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);

static void end_snake_head(BattleObject *head) {
    clear_collision_region_object_clearCollisionRegion(head);
    head->Flags &= ~OBJECT_FLAG_VISIBLE;
    head->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame update of the head of SnakeArm: take its collision off the panels, move it and put the collision
 * back. It ends when it has hit something (if ExtraWord60 says so), when the byte that it shares with its
 * owner (ExtraBytes64) is cleared, or with the battle, which clears that byte. */
void snakearm_headStateHandler_impl(BattleObject *head) {
    remove_collision_data_object_removeCollisionData(head);

    bool ends_on_hit = head->ExtraWord60 != 0;
    if (ends_on_hit && head->CollisionDataPtr->FlagsFromCollision != 0) {
        end_snake_head(head);
        return;
    }
    u8 *alive = head->ExtraBytes64;
    if (alive != NULL && *alive == 0) {
        end_snake_head(head);
        return;
    }
    if (check_battle_over().result != 0) {
        if (alive != NULL) {
            *alive = 0;
        }
        end_snake_head(head);
        return;
    }
    if (head->CurAction == 0) { /* the handler table has one entry */
        object_stepXAndDestroyIfBlocked_impl(head);
    }
    /* the original hands on what its test of Param1 leaves */
    present_collision_data(head);
}

/* snakearm_headStateHandler(r5 = battle object) */
Next snakearm_headStateHandler(void) {
    snakearm_headStateHandler_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_stepXAndDestroyIfBlocked ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelXY_convertBattleObjectXYToPanelXY_800E24C convert_battle_object_to_panel_xy(const BattleObject *obj);
typedef struct {
    u32 panel_x;
    u32 panel_y;
} call_convertBattleObjectXYToPanelXY_800E24C_result_object_stepXAndDestroyIfBlocked;
/* generated wrapper: convertBattleObjectXYToPanelXY_800E24C calls its typed function convert_battle_object_to_panel_xy directly (C values, no guest registers) */
static inline call_convertBattleObjectXYToPanelXY_800E24C_result_object_stepXAndDestroyIfBlocked
call_convertBattleObjectXYToPanelXY_800E24C_object_stepXAndDestroyIfBlocked(BattleObject *obj) {
    PanelXY_convertBattleObjectXYToPanelXY_800E24C result = convert_battle_object_to_panel_xy(obj);
    return (call_convertBattleObjectXYToPanelXY_800E24C_result_object_stepXAndDestroyIfBlocked){result.panel_x,
                                                                                                result.panel_y};
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_object_stepXAndDestroyIfBlocked(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_stepXAndDestroyIfBlocked(u32 object, u32 aux, u32 wanted_set,
                                                                                   u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_stepXAndDestroyIfBlocked(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

enum {
    COLLISION_FLAG_COLLIDED = 0x800000, /* in FlagsFromCollision: the object has already hit something */
    PARAM1_SKIP_PANEL_CHECK = 0x80      /* in Param1: the object may cross any panel on the grid */
};

/* Clear the object's collision region, zero its extra-var byte, and mark it destroyed. */
static void destroy_object_object_stepXAndDestroyIfBlocked(BattleObject *obj) {
    call_object_clearCollisionRegion_object_stepXAndDestroyIfBlocked(obj);
    u8 *extraVars = obj->ExtraBytes64;
    if (extraVars) {
        *extraVars = 0;
    }
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Advance a battle object along the X axis.  If it has collided, or the panel it
 * reaches is off the grid or blocked for its alliance, destroy the object. */
void object_stepXAndDestroyIfBlocked_impl(BattleObject *obj) {
    /* An object that has already collided is destroyed without moving. */
    CollisionData *collData = obj->CollisionDataPtr;
    if (collData->FlagsFromCollision & COLLISION_FLAG_COLLIDED) {
        destroy_object_object_stepXAndDestroyIfBlocked(obj);
        return;
    }

    /* Move X by XVelocity. */
    u32 newX = obj->XCoord + obj->XVelocity;
    obj->XCoord = newX;

    /* Recompute the panel coordinates from the new world position. */
    call_convertBattleObjectXYToPanelXY_800E24C_result_object_stepXAndDestroyIfBlocked panel =
        call_convertBattleObjectXYToPanelXY_800E24C_object_stepXAndDestroyIfBlocked(obj);
    u32 panelX = panel.panel_x;
    u32 panelY = panel.panel_y;

    obj->PanelX = panelX;
    obj->PanelY = panelY;
    collData = obj->CollisionDataPtr;
    collData->PanelX = panelX;
    collData->PanelY = panelY;

    /* Destroy the object if the panel is out of bounds. */
    u32 valid = call_object_isValidPanel_object_stepXAndDestroyIfBlocked(panelX, panelY);
    if (!valid) {
        destroy_object_object_stepXAndDestroyIfBlocked(obj);
        return;
    }

    /* Some objects need no further panel checks. */
    if (obj->Param1 & PARAM1_SKIP_PANEL_CHECK) {
        return;
    }

    /* Look up the panel flags for the object's alliance in the two-entry table. */
    u32 alliance = obj->Alliance;
    const Rec_byte_80CD478 *panelRule = &byte_80CD478[alliance];
    u32 requiredFlags = panelRule->unk_00;
    u32 forbiddenFlags = panelRule->unk_04;

    u32 allowed =
        call_object_checkPanelParameters_object_stepXAndDestroyIfBlocked(panelX, panelY, requiredFlags, forbiddenFlags);
    if (!allowed) {
        destroy_object_object_stepXAndDestroyIfBlocked(obj);
    }
}

/* object_stepXAndDestroyIfBlocked(r5 = battle object) */
Next object_stepXAndDestroyIfBlocked(void) {
    object_stepXAndDestroyIfBlocked_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject49 ── */
/* Battle object spawn helper for object index 0x49 of type 3. */
enum { SPAWNED_OBJECT_INDEX_battle_spawnObject49 = 0x49 };

/* The new object plus the values handed back to the caller. */

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn object 0x49 and, if one was created, give it its panel, alliance, damage
 * and flag pointer. The flag byte, when there is one, is set to 1. */
SpawnObject49Outcome spawn_object49(u32 panel_x, u32 panel_y, u32 alliance, u32 spawn_z, u32 spawn_params, u32 damage,
                                    u8 *spawned_flag, BattleObject *owner) {
    SpawnObject49Outcome out;
    SpawnedBattleObject spawned =
        spawn_type3(SPAWNED_OBJECT_INDEX_battle_spawnObject49, panel_y, alliance, spawn_z, spawn_params);
    T4BattleObject *object = (T4BattleObject *)spawned.object;

    out.object = (uintptr_t)object;
    out.flag_value = panel_x;
    out.panel_y = panel_y;
    out.alliance = alliance;
    out.owner = owner;

    if (object == NULL) {
        return out;
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->AllianceAndDirectionFlip = alliance;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ExtraWord64 = (uintptr_t)spawned_flag;

    if (spawned_flag != NULL) {
        *spawned_flag = 1;
        out.flag_value = 1;
    }
    return out;
}

/* battle_spawnObject49 (0x080CD488): r0..r4, r6, r7 in; r1..r3 and r5 out. */
Next battle_spawnObject49(void) {
    SpawnObject49Outcome res = spawn_object49(R0, R1, R2, R3, R4, R6, G(u8, R7), G(BattleObject, R5));
    R1 = res.flag_value;
    R2 = res.panel_y;
    R3 = res.alliance;
    R5 = (u32)(uintptr_t)res.owner;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnBackColumnObjects_80CD4AC ── */
SpawnObject49Outcome spawn_object49(u32 panel_x, u32 panel_y, u32 alliance, u32 spawn_z, u32 spawn_params, u32 damage,
                                    u8 *spawned_flag, BattleObject *owner);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80CD4AC(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    FIRST_ROW = 1,
    LAST_ROW = 3,
    BACK_COLUMN_DISTANCE = 5, /* columns 1 and 6 are the two back columns */
    SPAWN_VARIANT = 1,
    SOUND_COLUMN_SPAWN = 0xAD,
    SHIFT_WIDTH_LIMIT = 32 /* shifting a word this far or further leaves nothing */
};

/* What the last spawn hands back to the caller. */
/* Spawn one object 49 on each panel of a back column of the field, then play a sound.
 * The column depends on the user's alliance and facing flip. */
BackColumnSpawnResult spawn_back_column_objects(BattleObject *user, u32 spawn_param) {
    u32 column_side = user->Alliance ^ user->DirectionFlip ^ 1;
    u32 panel_x = column_side * BACK_COLUMN_DISTANCE + 1;
    u32 panel_y = FIRST_ROW;
    SpawnObject49Outcome spawned;

    do {
        u32 alliance = user->Alliance;
        u32 flip = user->DirectionFlip;
        /* large shifts give 0, as the original's register shift does */
        u32 shifted_alliance = flip < SHIFT_WIDTH_LIMIT ? alliance << flip : 0;

        spawned = spawn_object49(panel_x, panel_y, shifted_alliance, spawn_param, SPAWN_VARIANT, 0, NULL, user);
        spawn_param = spawned.alliance; /* the next spawn takes the alliance the last one handed back */
        panel_y++;
    } while (panel_y <= LAST_ROW);

    call_PlaySoundEffect_sub_80CD4AC(SOUND_COLUMN_SPAWN, spawned.panel_y);
    return (BackColumnSpawnResult){spawned.flag_value, spawn_param};
}

/* battleObject_spawnBackColumnObjects_80CD4AC(spawn parameter = R3, user object = R5) -> last row, spawn parameter */
Next battleObject_spawnBackColumnObjects_80CD4AC(void) {
    u32 user = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;

    BackColumnSpawnResult result = spawn_back_column_objects(G(BattleObject, R5), R3);
    R1 = result.panel_y;
    R3 = result.spawn_param;
    R5 = user;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}
