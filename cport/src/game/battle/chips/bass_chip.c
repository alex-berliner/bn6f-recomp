/*
 * battle/chips/bass_chip.c
 * The Bass chip and BassAnly.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── bassChipObject_80C3970 ── */
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
void init_object_sprite_and_spawn_companion(BattleObject *obj);
void run_cur_action_and_validate_panel(BattleObject *object);
void despawn_self_and_signal_related(BattleObject *self);

/* Per-frame update of Bass's chip object: run the handler for its current state
 * (init, run action, or despawn), then update its sprite, respecting timestop.
 * The carried values are not used here; they are handed on to the state handlers. */
static void update_bass_chip_object(BattleObject *object, u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d,
                                    u32 carried_e, u32 carried_f, u32 carried_g, u32 carried_h) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_and_spawn_companion(object);
        break;
    case CUR_STATE_UPDATE:
        run_cur_action_and_validate_panel(object);
        break;
    case CUR_STATE_DESTROY:
        despawn_self_and_signal_related(object);
        break;
    default: /* no handler for any other state */
        break;
    }

    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
}

/* bassChipObject_80C3970(r5 = battle object) */
Next bassChipObject_80C3970(void) {
    u32 object_addr = R5;
    update_bass_chip_object(G(BattleObject, R5), R2, R3, R4, R7, R8, R9, R11, R12);
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── battle_despawnSelfAndSignalRelated ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);

u32 battle_setObjectStateActionPhase8_impl(BattleObject *object);
/* generated wrapper: battle_setObjectStateActionPhase8 calls its typed function battle_setObjectStateActionPhase8_impl directly (C values, no guest registers) */
static inline void call_battle_setObjectStateActionPhase8(BattleObject *object) {
    battle_setObjectStateActionPhase8_impl(object);
}

enum {
    DESPAWN_EFFECT_PARAMS_battle_despawnSelfAndSignalRelated = 0x12, /* effect spawned where the object disappears */
    EFFECT_Z_OFFSET = 16 << 16                                       /* 16 pixels in 16.16 fixed point */
};

/* Remove a battle object: spawn an effect just above it, signal its related
 * object to move on, clear the byte its XVelocity field points to, and free it. */
void despawn_self_and_signal_related(BattleObject *self) {
    u32 x = self->XCoord;
    u32 y = self->YCoord;
    u32 z = self->ZCoord;
    spawn_effect_object_0(x, y, z + EFFECT_Z_OFFSET, DESPAWN_EFFECT_PARAMS_battle_despawnSelfAndSignalRelated);

    call_battle_setObjectStateActionPhase8(self->RelatedObject1Ptr);

    /* In this object the XVelocity field holds a pointer to a flag byte. */
    u8 *flag_ptr = self->XVelocityBytes;
    *flag_ptr = 0;

    release_battle_object_memory(self);
}

/* battle_despawnSelfAndSignalRelated(r5 = self) */
Next battle_despawnSelfAndSignalRelated(void) {
    u32 object = R5;
    despawn_self_and_signal_related(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectSpriteAndSpawnCompanion ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_cur_action_and_validate_panel(BattleObject *object);

enum {
    SPRITE_LOAD_FLAGS_battle_initObjectSpriteAndSpawnCompanion = 0x80,
    OBJECT_SPRITE_CATEGORY_battle_initObjectSpriteAndSpawnCompanion = 8,
    OBJECT_SPRITE_INDEX_battle_initObjectSpriteAndSpawnCompanion = 0x13,
    SPAWN_COMPANION_PARAMS = 0x14011308,
    COMPANION_HEADER_FLAG = 0x04,
    SOUND_SPAWN = 0x94,
    SPAWN_STATE_TIMER = 0x64
};

/* First-frame setup of a battle object: load its sprite (with shadow), place it on
 * its panel, spawn the companion object, play the spawn sound, then switch to the
 * update state and run the first update right away. */
void init_object_sprite_and_spawn_companion(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    sprite_decompress_temp(OBJECT_SPRITE_CATEGORY_battle_initObjectSpriteAndSpawnCompanion,
                           OBJECT_SPRITE_INDEX_battle_initObjectSpriteAndSpawnCompanion);
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battle_initObjectSpriteAndSpawnCompanion,
                                   OBJECT_SPRITE_CATEGORY_battle_initObjectSpriteAndSpawnCompanion,
                                   OBJECT_SPRITE_INDEX_battle_initObjectSpriteAndSpawnCompanion, header);
    set_sprite_shadow_flags(header);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    ObjectFlip flip = read_object_flip(obj);
    set_sprite_flip_sprite_setFlip(flip.flipped, (uintptr_t)obj);

    set_coordinates_from_panels(obj);
    u32 panel_pixel_y = obj->YCoord;
    obj->ZCoord = 0;

    ChildSpawn companion =
        spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(panel_pixel_y, 0, 0, SPAWN_COMPANION_PARAMS, obj);
    obj->RelatedObject1Ptr = companion.object;

    /* The spawner hands back the header flag it set, or zero if nothing spawned. */
    u32 spawn_flag = companion.object != NULL ? COMPANION_HEADER_FLAG : 0;
    play_sound_effect(SOUND_SPAWN, spawn_flag);

    obj->Timer = SPAWN_STATE_TIMER;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    run_cur_action_and_validate_panel(obj);
}

/* battle_initObjectSpriteAndSpawnCompanion(r5 = battle object) */
Next battle_initObjectSpriteAndSpawnCompanion(void) {
    init_object_sprite_and_spawn_companion(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runCurActionAndValidatePanel ── */
RiseResult_battle_updateRiseWhileTimerEndsAction update_rise_while_timer_ends(BattleObject *object);
void dispatch_bass_chip_phase(BattleObject *object, ObjectHeader *object_addr, u32 extra_vars_addr);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);

/* CurAction values (byte offsets into the handler table) */
enum { BASS_RISE = 0, BASS_ATTACK = 4 };

/* Per-frame update: run the current action, then destroy the object if it is not on a valid panel. */
void run_cur_action_and_validate_panel(BattleObject *object) {
    switch (object->CurAction) {
    case BASS_RISE:
        update_rise_while_timer_ends(object);
        break;
    case BASS_ATTACK:
        dispatch_bass_chip_phase(object, (ObjectHeader *)object, (uintptr_t)&object->ExtraWord60);
        break;
    default: /* past the handler table */
        break;
    }
    if (check_current_panel(object).resultX == 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_runCurActionAndValidatePanel(r5 = battle object) */
Next battle_runCurActionAndValidatePanel(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    run_cur_action_and_validate_panel(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_updateRiseWhileTimerEndsAction ── */
enum {
    RISE_START_TIMER = 0x50, /* the object rises once the timer is down to this */
    RISE_Z_STEP = 0x8000,    /* height gained per frame */
    RISE_NEXT_ACTION = 4
};

/* Count down the object's timer, lifting it during the last frames.
 * When the timer runs out, switch to the next action and restart its phase. */
RiseResult_battle_updateRiseWhileTimerEndsAction update_rise_while_timer_ends(BattleObject *object) {
    RiseResult_battle_updateRiseWhileTimerEndsAction result;

    /* Lift the object while the timer is in its last frames. */
    if (object->Timer <= RISE_START_TIMER) {
        object->ZCoord = object->ZCoord + RISE_Z_STEP;
    }

    /* Count the timer down by one frame. */
    result.old_timer = object->Timer;
    result.remaining_timer = result.old_timer - 1;
    object->Timer = result.remaining_timer;

    /* When the timer has run out, move to the next action and restart its phase. */
    if (result.old_timer == 0) {
        object->CurAction = RISE_NEXT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
        result.remaining_timer = 0;
    }
    return result;
}

/* battle_updateRiseWhileTimerEndsAction(r5 = battle object) */
Next battle_updateRiseWhileTimerEndsAction(void) {
    RiseResult_battle_updateRiseWhileTimerEndsAction result = update_rise_while_timer_ends(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_bassChipObjectPhaseDispatch ── */
void bass_chip_ev_anim_end_check(BattleObject *obj, ObjectHeader *obj_addr, u32 extra_vars_addr);
u32 bass_chip_object_attack_phase(BattleObject *object);
WaitResult_object_updateWaitThenDestroy update_wait_then_destroy(BattleObject *object);

/* CurPhase values: byte offsets into the original's handler table */
enum { PHASE_ANIM_END_CHECK = 0, PHASE_ATTACK = 4, PHASE_WAIT_THEN_DESTROY = 8 };

/* Run the Bass chip object's current phase: wait for the animation event,
 * attack, then wait and destroy the object. */
void dispatch_bass_chip_phase(BattleObject *object, ObjectHeader *object_addr, u32 extra_vars_addr) {
    switch (object->CurPhase) {
    case PHASE_ANIM_END_CHECK:
        bass_chip_ev_anim_end_check(object, object_addr, extra_vars_addr);
        break;
    case PHASE_ATTACK:
        bass_chip_object_attack_phase(object);
        break;
    case PHASE_WAIT_THEN_DESTROY:
        update_wait_then_destroy(object);
        break;
    default:
        /* no such phase: past the end of the handler table */
        break;
    }
}

/* battle_bassChipObjectPhaseDispatch(r5 = battle object); r4, r6 and r7 are handed back unchanged */
Next battle_bassChipObjectPhaseDispatch(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    dispatch_bass_chip_phase(G(BattleObject, R5), G(ObjectHeader, R5), R5 + oBattleObject_ExtraVars);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_bassChipEvAnimEndCheck ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battle_bassChipEvAnimEndCheck(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline u32 call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
    return size;
}

enum {
    BASS_ANIM_CHIP_EV_START = 0x0A,
    BASS_ANIM_CHIP_EV_NEXT = 0x0C,
    FRAME_FLAG_ANIM_END_battle_bassChipEvAnimEndCheck = 0x80,
    BASS_CHIP_EV_NEXT_TIMER = 24,
    BASS_CHIP_EV_NEXT_PHASE = 4 /* phase 4, not yet initialized */
};

/* Bass chip event phase: play the start animation and wait for it to end.
 * Then switch to the next animation, set its timer, clear the object's
 * extra variables and advance to the next phase. */
void bass_chip_ev_anim_end_check(BattleObject *obj, ObjectHeader *obj_addr, u32 extra_vars_addr) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = 1;
        obj->CurAnim = BASS_ANIM_CHIP_EV_START;
    }

    u32 frame_attributes = call_sprite_getFrameParameters_battle_bassChipEvAnimEndCheck(obj_addr);
    if ((frame_attributes & FRAME_FLAG_ANIM_END_battle_bassChipEvAnimEndCheck) == 0) {
        /* animation still playing */
        return;
    }

    obj->CurAnim = BASS_ANIM_CHIP_EV_NEXT;
    obj->Timer2 = BASS_CHIP_EV_NEXT_TIMER;
    call_ZeroFillByHalfword(extra_vars_addr, BASS_CHIP_EV_UNK_PANEL_COUNTS_SIZE);
    obj->CurPhaseAndPhaseInitialized = BASS_CHIP_EV_NEXT_PHASE;
}

Next battle_bassChipEvAnimEndCheck(void) {
    bass_chip_ev_anim_end_check(G(BattleObject, R5), G(ObjectHeader, R5), R5 + oBattleObject_ExtraVars);
    RETURN_TO_CALLER();
}

/* ── bassChipObject_80C3ACA ── */
PanelCountdown decrement_panel_counts(BattleObject *object);
void bass_attack_random_panel(BattleObject *bass);

enum {
    BASS_NEXT_PHASE = 8,   /* CurPhase = 8, with PhaseInitialized cleared */
    BASS_VOLLEY_DELAY = 8, /* frames between volleys */
    BASS_FINISH_DELAY = 12 /* Timer value handed to the next phase */
};

/* Bass chip object attack phase: every few frames run two attack steps, and move
 * on to the next phase once all volleys (Timer2) are used up.
 * The panel countdown's leftovers are stored before the attack steps, which may
 * overwrite them.
 * Returns the counted-down frame timer, or BASS_NEXT_PHASE when the phase has
 * just been changed. */
static u32 run_attack_phase_bassChipObject_80C3ACA(BattleObject *object, u32 *lastDecrement, u32 *panelCounts,
                                                   u32 *endIndex) {
    PanelCountdown countdown = decrement_panel_counts(object);
    *lastDecrement = countdown.last_decrement;
    *panelCounts = countdown.counts;
    *endIndex = countdown.end_index;

    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = 1;

        /* two attack steps per volley */
        bass_attack_random_panel(object);
        bass_attack_random_panel(object);

        if (--object->Timer2 == 0) {
            object->Timer = BASS_FINISH_DELAY;
            object->CurPhaseAndPhaseInitialized = BASS_NEXT_PHASE;
            return BASS_NEXT_PHASE;
        }
        object->Timer = BASS_VOLLEY_DELAY;
    }

    /* wait out the delay, then allow the next volley */
    u32 framesLeft = object->Timer - 1;
    object->Timer = framesLeft;
    if (framesLeft == 0) {
        object->PhaseInitialized = 0;
    }
    return framesLeft;
}

u32 bass_chip_object_attack_phase(BattleObject *object) {
    u32 lastDecrement, panelCounts, endIndex;
    return run_attack_phase_bassChipObject_80C3ACA(object, &lastDecrement, &panelCounts, &endIndex);
}

/* bassChipObject_80C3ACA(r5 = battle object) */
Next bassChipObject_80C3ACA(void) {
    u32 kept_r5 = R5, saved4 = R4, saved6 = R6, saved7 = R7;
    run_attack_phase_bassChipObject_80C3ACA(G(BattleObject, R5), &R1, &R2, &R3);
    R4 = saved4;
    R6 = saved6;
    R7 = saved7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── object_updateWaitThenDestroy ── */

/* Count the object's timer down by one frame. Returns the value before the decrement. */
static u32 count_down_timer(BattleObject *object_addr) {
    BattleObject *object = object_addr;
    u32 timer = object->Timer;

    object->Timer = timer - 1;
    return timer;
}

/* Wait out the object's timer, switch to animation 0 for another 0x1E frames,
 * then put the object into its destroy state.
 * value is the remaining time while waiting, or CUR_STATE_DESTROY once done. */
WaitResult_object_updateWaitThenDestroy update_wait_then_destroy(BattleObject *object) {
    WaitResult_object_updateWaitThenDestroy result;

    if (object->PhaseInitialized == 0) {
        /* first wait */
        result.timerBefore = count_down_timer(object);
        result.value = result.timerBefore - 1;
        if (result.value != 0) {
            return result;
        }

        /* first wait is over: set up the second one, which starts this same frame */
        object->PhaseInitialized = 1;
        object->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        object->CurAnim = 0;
    }

    /* second wait */
    result.timerBefore = count_down_timer(object);
    result.value = result.timerBefore - 1;
    if (result.value == 0) {
        /* also clears the action, phase and phase-initialized bytes */
        result.value = CUR_STATE_DESTROY;
        object->CurStateActionPhaseAndPhaseInitialized = result.value;
    }
    return result;
}

Next object_updateWaitThenDestroy(void) {
    WaitResult_object_updateWaitThenDestroy result = update_wait_then_destroy(G(BattleObject, R5));

    RETURN_TO_CALLER();
}

/* ── spawnBassChipObject_80C3B30 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    BASS_CHIP_OBJECT_INDEX = 0x4F, /* type-1 battle object spawned for the Bass chip */
};

/* Spawn the Bass chip's type-1 battle object and set it up from its parent.
 * damage is the damage/stamina word, and activeFlag points to a byte that is set
 * to 1 once the object exists (the pointer is also stored in the object).
 * Returns the new object, or 0 if none could be spawned. */
BattleObject *spawn_bass_chip_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, const BattleObject *parent,
                                     u32 damage, u8 *activeFlag) {
    /* panelY and element ride along in the spawn's x and y slots */
    SpawnedBattleObject spawned = spawn_type1(BASS_CHIP_OBJECT_INDEX, panelY, element, z, params);

    if (spawned.object != NULL) {
        /* pointer field object is still u32: SpawnedBattleObject needs it typed as BattleObject * */
        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->XVelocity = (uintptr_t)activeFlag;
        *activeFlag = 1;
    }
    return spawned.object;
}

/* spawnBassChipObject_80C3B30(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = params,
 * r5 = parent object, r6 = damage word, r7 = active-flag pointer) -> r0 = new object or 0 */
Next spawnBassChipObject_80C3B30(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_bass_chip_object(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(u8, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── bassChipObject_80C3B54 ── */
u32 find_bass_target_columns(BattleObject *bass);
PositiveRngResult step_positive_rng(void);
PanelParamArgs get_alliance_panel_params(const PanelParamArgs *table, BattleObject *object);
BassPanelPick pick_bass_chip_panel(u32 wantedFlags, u32 unwantedFlags, BattleObject *object, u32 y);
void spawn_summon_with_flag(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6);
void spawn_front_effect_0x57(BattleObject *object);

#define BASS_PANEL_COLUMNS    6
#define BASS_PANEL_MARK_VALUE 22      /* stored in the chosen panel's counter */
#define BASS_ANY_PANEL_PARAM  0x10000 /* panel filter that accepts any valid panel */
#define BASS_SUMMON_PARAMS    0x1001400

enum {
    BASS_PICK_ROLL_MASK = 7,     /* the roll is one of 8 values */
    BASS_FIRST_FILTERED_ROLL = 3 /* rolls from here up try the filtered pick first */
};

/* Pick a random panel for Bass's attack and spawn it there.
 * 5 times out of 8 the pick first uses the alliance-dependent panel filter. The other
 * times, or if that filter matches no panel, any valid panel may be picked. */
void bass_attack_random_panel(BattleObject *bass) {
    if (find_bass_target_columns(bass) == 0) {
        return;
    }

    u32 panel_x = 0;
    u32 panel_y = BASS_PICK_ROLL_MASK; /* value the first pick is handed as y */
    u32 roll = step_positive_rng().value & BASS_PICK_ROLL_MASK;
    if (roll >= BASS_FIRST_FILTERED_ROLL) {
        PanelParamArgs filter = get_alliance_panel_params(off_80C3BB0, bass);
        BassPanelPick pick = pick_bass_chip_panel(filter.first, filter.second, bass, panel_y);
        panel_x = pick.x;
        panel_y = pick.y;
    }
    if (panel_x == 0) {
        BassPanelPick pick = pick_bass_chip_panel(BASS_ANY_PANEL_PARAM, 0, bass, panel_y);
        panel_x = pick.x;
        panel_y = pick.y;
    }
    if (panel_x == 0) {
        return;
    }

    /* Panel coordinates start at 1 */
    u32 panel_index = (panel_y - 1) * BASS_PANEL_COLUMNS + panel_x - 1;
    bass->ExtraVars[BASS_CHIP_EV_UNK_PANEL_COUNTS + panel_index] = BASS_PANEL_MARK_VALUE;

    u32 damage = bass->DamageAndStaminaDamageCounterDisabler;
    spawn_summon_with_flag(panel_x, panel_y, 0, 0, BASS_SUMMON_PARAMS, bass, damage);
    spawn_front_effect_0x57(bass);
}

/* bassChipObject_80C3B54(r5 = Bass chip object); r4, r6 and r7 are preserved */
Next bassChipObject_80C3B54(void) {
    u32 kept_r5 = R5;
    u32 r4 = R4, r6 = R6, r7 = R7;
    bass_attack_random_panel(G(BattleObject, R5));
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── bassChipObject_somePanelLoop_80C3BC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_bassChipObject_somePanelLoop_80C3BC0(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

PositiveRngResult step_positive_rng(void);
typedef struct {
    u32 value;
    u32 seed_shl1;
} call_GetPositiveSignedRNG_result_bassChipObject_somePanelLoop_80C3BC0;
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline call_GetPositiveSignedRNG_result_bassChipObject_somePanelLoop_80C3BC0
call_GetPositiveSignedRNG_bassChipObject_somePanelLoop_80C3BC0(void) {
    PositiveRngResult result = step_positive_rng();
    return (call_GetPositiveSignedRNG_result_bassChipObject_somePanelLoop_80C3BC0){result.value, result.seed_shl1};
}

/* Panel grid of the Bass chip: rows 1..PANEL_ROWS_bassChipObject_somePanelLoop_80C3BC0, columns 1..PANEL_COLUMNS_bassChipObject_somePanelLoop_80C3BC0.
 * A candidate panel is packed into one byte as (row << PANEL_Y_SHIFT) | column. */
enum {
    PANEL_ROWS_bassChipObject_somePanelLoop_80C3BC0 = 3,
    PANEL_COLUMNS_bassChipObject_somePanelLoop_80C3BC0 = 6,
    PANEL_CANDIDATE_MAX = 0x18,                              /* room for every panel of the grid */
    PANEL_X_MASK_bassChipObject_somePanelLoop_80C3BC0 = 0x7, /* column bits of a packed candidate */
    PANEL_Y_SHIFT = 4                                        /* row bits of a packed candidate start here */
};

/* Result of picking a panel: x/y are the chosen panel (x = 0 if none qualified). */

/* Pick a random panel from the Bass chip object's desired columns (a zero-terminated list).
 * A panel qualifies if it has all of wantedFlags, none of unwantedFlags, and its entry in the
 * object's per-panel count table is zero.
 * y is only changed if at least one column was scanned or a panel was picked. */
BassPanelPick pick_bass_chip_panel(u32 wantedFlags, u32 unwantedFlags, BattleObject *object, u32 y) {
    u8 candidates[PANEL_CANDIDATE_MAX];
    u32 candidateCount = 0;
    u32 columnIndex;
    u32 x;
    BassPanelPick pick;

    /* walk the desired columns until the zero terminator */
    for (columnIndex = 0; (x = object->ExtraVars[BASS_CHIP_DESIRED_COLUMNS + columnIndex]) != 0; columnIndex++) {
        /* y is used as the row counter; it ends at 0 after a scan, as the original leaves it */
        for (y = PANEL_ROWS_bassChipObject_somePanelLoop_80C3BC0; y != 0; y--) {
            u32 params = call_object_getPanelParameters_bassChipObject_somePanelLoop_80C3BC0(x, y);
            u32 tableIndex;

            if ((params & unwantedFlags) != 0 || (params & wantedFlags) != wantedFlags) {
                continue;
            }

            /* u8 table[PANEL_ROWS_bassChipObject_somePanelLoop_80C3BC0][PANEL_COLUMNS_bassChipObject_somePanelLoop_80C3BC0], indexed [row - 1][column - 1] */
            tableIndex = (y - 1) * PANEL_COLUMNS_bassChipObject_somePanelLoop_80C3BC0 + (x - 1);
            if (object->ExtraVars[BASS_CHIP_EV_UNK_PANEL_COUNTS + tableIndex] != 0) {
                continue;
            }

            candidates[candidateCount] = (y << PANEL_Y_SHIFT) | x;
            candidateCount++;
        }
    }

    if (candidateCount == 0) {
        pick.x = 0;
        pick.y = y;
        pick.scratch2 = wantedFlags;
        pick.scratch3 = unwantedFlags;
    } else {
        call_GetPositiveSignedRNG_result_bassChipObject_somePanelLoop_80C3BC0 rng =
            call_GetPositiveSignedRNG_bassChipObject_somePanelLoop_80C3BC0();
        u32 panel = candidates[rng.value % candidateCount];

        pick.x = panel & PANEL_X_MASK_bassChipObject_somePanelLoop_80C3BC0;
        pick.y = panel >> PANEL_Y_SHIFT;
        pick.scratch2 = rng.seed_shl1;
        pick.scratch3 = rng.value / candidateCount; /* quotient left by the BIOS divide */
    }
    return pick;
}

/* bassChipObject_somePanelLoop_80C3BC0(r2 = wanted flags, r3 = unwanted flags, r5 = object)
 *   -> r0 = panel x (0 if none), r1 = panel y */
Next bassChipObject_somePanelLoop_80C3BC0(void) {
    u32 savedR7 = R7; /* the RNG call changes r7; the original restores it on return */
    BassPanelPick pick = pick_bass_chip_panel(R2, R3, G(BattleObject, R5), R1);
    R0 = pick.x;
    R1 = pick.y;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── bassChipObject_findColumnsInFrontOfBassOr3x3WithOpposingAlliance_80C3C2C ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelParamArgs get_alliance_panel_params(const PanelParamArgs *table, BattleObject *object);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);

enum {
    BASS_FIRST_COLUMN_RIGHT = 3, /* start no further back than this, facing right */
    BASS_FIRST_COLUMN_LEFT = 4,  /* and facing left */
    BASS_FIELD_COLUMN_SPAN = 5,  /* columns between the two edges of the field */
    BASS_COLUMN_PANELS = 3
};

/* Collect the panel columns, from near Bass towards the far edge, that hold a panel of the
 * opposing side. The 0-terminated list goes into ExtraVars (BASS_CHIP_DESIRED_COLUMNS).
 * Returns the first column found (0 if none). */
u32 find_bass_target_columns(BattleObject *bass) {
    u8 *columns = &bass->ExtraVars[BASS_CHIP_DESIRED_COLUMNS];
    u32 column = bass->PanelX;
    bool faces_left = (bass->Alliance ^ bass->DirectionFlip) != 0;
    u32 far_column = faces_left ? 1 : BASS_FIELD_COLUMN_SPAN + 1;
    u32 found = 0;

    if (!faces_left && column < BASS_FIRST_COLUMN_RIGHT) {
        column = BASS_FIRST_COLUMN_RIGHT;
    } else if (faces_left && column > BASS_FIRST_COLUMN_LEFT) {
        column = BASS_FIRST_COLUMN_LEFT;
    }

    while (column != far_column) {
        u8 panels[BASS_COLUMN_PANELS];

        column += front_direction_of(bass).facing_multiplier;
        PanelParamArgs filter = get_alliance_panel_params(bass_target_panel_filters, bass);
        if (scan_panel_column(column, panels, filter.first, filter.second).count != 0) {
            columns[found] = column;
            found++;
        }
    }
    columns[found] = 0;
    return columns[0];
}

/* bassChipObject_findColumnsInFrontOfBassOr3x3WithOpposingAlliance(r5 = Bass chip object) -> r0 = first column */
Next bassChipObject_findColumnsInFrontOfBassOr3x3WithOpposingAlliance_80C3C2C(void) {
    R0 = find_bass_target_columns(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnFrontEffect0x57_80C3CA0 ── */
FrontDirection front_direction_of(BattleObject *obj);
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    FRONT_EFFECT_DISTANCE = 0x14 << 16, /* fixed-point distance toward the object's front */
    FRONT_EFFECT_HEIGHT_battleObject_spawnFrontEffect0x57_80C3CA0 = 0x22 << 16, /* fixed-point raise above the object */
    FRONT_EFFECT_VARIANCE_MASK = 0xF,                                           /* range of the random jitter */
    FRONT_EFFECT_ID_battleObject_spawnFrontEffect0x57_80C3CA0 =
        0x57 /* effect: the one spawned in front of the object */
};

/* Spawn effect 0x57 in front of the battle object.
 * The spawn point is the object's position moved toward its front and raised,
 * with a random variance applied to x and z.
 * The effect takes the object's alliance/direction-flip so it faces the same way. */
void spawn_front_effect_0x57(BattleObject *object) {
    /* Horizontal offset toward the side the object faces (direction is +1/-1) */
    u32 frontOffset = FRONT_EFFECT_DISTANCE * front_direction_of(object).facing_multiplier;

    /* The object's fixed-point position */
    u32 x = object->XCoord + frontOffset;
    u32 y = object->YCoord;
    u32 z = object->ZCoord + FRONT_EFFECT_HEIGHT_battleObject_spawnFrontEffect0x57_80C3CA0;

    /* Jitter x and z; y and the front offset are only carried through, the last two carried values are unused */
    VarianceResult position = add_random_variance_to_two_coords(x, z, FRONT_EFFECT_VARIANCE_MASK, y, frontOffset, 0, 0);

    /* Effect parameter: (alliance ^ directionFlip) in byte 1, effect id in byte 0 */
    u32 alliance = object->Alliance;
    u32 directionFlip = object->DirectionFlip;
    u32 effectParam = ((alliance ^ directionFlip) << 8) + FRONT_EFFECT_ID_battleObject_spawnFrontEffect0x57_80C3CA0;

    spawn_effect_object_0(position.x, y, position.y, effectParam);
}

/* battleObject_spawnFrontEffect0x57_80C3CA0(r5 = battle object).
 * r4 is restored, as the original's push/pop does. r5 is put back too: the spawn
 * leaves it changed, while the original keeps the battle object there. */
Next battleObject_spawnFrontEffect0x57_80C3CA0(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    spawn_front_effect_0x57(G(BattleObject, object));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── bassChipObject_decrementUnkPanelCounts_80C3CD0 ── */
/* What the countdown loop leaves behind for the caller. */

/* Tick down each of Bass's per-panel counters by one, stopping at zero.
 * The counters are bytes in the chip object's ExtraVars, walked from last to first. */
PanelCountdown decrement_panel_counts(BattleObject *object) {
    PanelCountdown result;
    u8 *counts = &object->ExtraVars[0];
    s32 i = BASS_CHIP_EV_UNK_PANEL_COUNTS_LAST_ENTRY;
    u32 decremented;

    do {
        u32 count = counts[i];
        decremented = count - 1;
        if (count != 0) {
            counts[i] = decremented;
        }
        i--;
    } while (i >= 0);

    result.last_decrement = decremented;
    result.counts = (uintptr_t)counts;
    result.end_index = i;
    return result;
}

Next bassChipObject_decrementUnkPanelCounts_80C3CD0(void) {
    PanelCountdown result = decrement_panel_counts(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t1_0x50_80C3CE8 ── */
void init_state_load_and_spawn(BattleObject *obj);
void update_object_while_on_valid_panel(BattleObject *object);
void despawn_with_effect_and_free(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of this battle object: run the handler for its current state
 * (load and spawn, update, or despawn), then advance its sprite, honouring timestop.
 * The values after the object are not used here; they are handed on to the handlers. */
static void update_battle_object_t1_0x50_80C3CE8(BattleObject *object, u32 work_addr, u32 work_value, u32 caller_value,
                                                 u32 other_object, u32 collision_data, u32 caller_addr,
                                                 u32 spawn_context, u32 caller_bits) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_state_load_and_spawn(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_while_on_valid_panel(object);
        break;
    case CUR_STATE_DESTROY:
        despawn_with_effect_and_free(object);
        break;
    default:
        break; /* no other state exists in the handler table */
    }

    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
}

/* t1_0x50_80C3CE8(r5 = battle object) */
Next t1_0x50_80C3CE8(void) {
    u32 object = R5;
    update_battle_object_t1_0x50_80C3CE8(G(BattleObject, R5), R2, R3, R4, R7, R8, R9, R11, R12);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objectDespawnSpawnEffectAndFree ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 battle_setObjectStateActionPhase8_impl(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    DESPAWN_EFFECT_PARAMS = 0x12,              /* parameters of the effect spawned as the object vanishes */
    DESPAWN_EFFECT_HEIGHT_OFFSET = 0x10 << 16, /* 16.0 units in 16.16 fixed point */
};

/* Spawn the despawn effect slightly above the object, advance its related object
 * to action phase 8, clear the flag byte it points to, then free the object. */
void despawn_with_effect_and_free(BattleObject *obj) {
    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord;

    spawn_effect_object_0(x, y, z + DESPAWN_EFFECT_HEIGHT_OFFSET, DESPAWN_EFFECT_PARAMS);

    battle_setObjectStateActionPhase8_impl(obj->RelatedObject1Ptr);

    /* for this object, the XVelocity field holds a pointer to a flag byte */
    u8 *flag_ptr = obj->XVelocityBytes;
    *flag_ptr = 0;

    release_battle_object_memory(obj);
}

/* battle_objectDespawnSpawnEffectAndFree(r5 = battle object) */
Next battle_objectDespawnSpawnEffectAndFree(void) {
    u32 object = R5;
    despawn_with_effect_and_free(G(BattleObject, object));
    R5 = object; /* spawning the effect can leave another object here */
    RETURN_TO_CALLER();
}

/* ── battle_objectInitStateLoadAndSpawn ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_object_while_on_valid_panel(BattleObject *object);

enum {
    OBJECT_SPRITE_CATEGORY_battle_objectInitStateLoadAndSpawn = 8,
    OBJECT_SPRITE_INDEX_battle_objectInitStateLoadAndSpawn = 0x13,
    OBJECT_SPRITE_LOAD_FLAGS_battle_objectInitStateLoadAndSpawn = 0x80,
    COMPANION_SPAWN_PARAMS_battle_objectInitStateLoadAndSpawn = 0x14011308,
    COMPANION_HEADER_FLAG_battle_objectInitStateLoadAndSpawn = 0x04, /* header flag the spawn sets on the companion */
    OBJECT_SPAWN_SOUND = 0x94
};

/* Set up a freshly spawned battle object: load its sprite, place it on its panel,
 * spawn its companion type-1 object, play the spawn sound, then run the first
 * update. */
void init_state_load_and_spawn(BattleObject *obj) {
    sprite_decompress_temp(OBJECT_SPRITE_CATEGORY_battle_objectInitStateLoadAndSpawn,
                           OBJECT_SPRITE_INDEX_battle_objectInitStateLoadAndSpawn);

    /* load the sprite with a shadow */
    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battle_objectInitStateLoadAndSpawn,
                                   OBJECT_SPRITE_CATEGORY_battle_objectInitStateLoadAndSpawn,
                                   OBJECT_SPRITE_INDEX_battle_objectInitStateLoadAndSpawn, (ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* start on animation 0, palette 0, facing the object's side */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* place it on its panel, at ground height */
    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;

    /* the companion's x argument is the pixel Y that placing the object just computed */
    ChildSpawn spawned = spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(
        obj->YCoord, 0, 0, COMPANION_SPAWN_PARAMS_battle_objectInitStateLoadAndSpawn, obj);
    obj->RelatedObject1Ptr = spawned.object;

    /* what the spawn leaves behind: the flag it set, or zero if nothing spawned */
    u32 spawn_mark = spawned.object != NULL ? COMPANION_HEADER_FLAG_battle_objectInitStateLoadAndSpawn : 0;
    play_sound_effect(OBJECT_SPAWN_SOUND, spawn_mark);

    /* switch to the update state for the spawn delay and run it right away */
    obj->Timer = BATTLE_OBJECT_TIMER_INIT_SPAWN_DELAY;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_object_while_on_valid_panel(obj);
}

/* battle_objectInitStateLoadAndSpawn(r5 = battle object); all output registers and
 * flags are those left by the final update call. */
Next battle_objectInitStateLoadAndSpawn(void) {
    init_state_load_and_spawn(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runActionAndDestroyIfOffPanel_80C3D9C ── */
TimerWaitStep step_wait_timer(BattleObject *object);
void battle_run_phase_handler(BattleObject *object, ObjectHeader *objectAddr);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);

/* CurAction values (byte offsets into the handler table) */
enum { PANEL_ATTACKER_WAIT = 0, PANEL_ATTACKER_ATTACK = 4 };

/* Per-frame update: run the current action, then destroy the object if it is not on a valid panel. */
void update_object_while_on_valid_panel(BattleObject *object) {
    switch (object->CurAction) {
    case PANEL_ATTACKER_WAIT:
        step_wait_timer(object);
        break;
    case PANEL_ATTACKER_ATTACK:
        battle_run_phase_handler(object, (ObjectHeader *)object);
        break;
    default: /* past the handler table */
        break;
    }
    if (check_current_panel(object).resultX == 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battleObject_runActionAndDestroyIfOffPanel_80C3D9C(r5 = battle object) */
Next battleObject_runActionAndDestroyIfOffPanel_80C3D9C(void) {
    update_object_while_on_valid_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_timerWaitStep ── */
#define TIMER_EXPIRED_ACTION 4

/* Count down one frame. Once the timer runs past zero, start the next
 * action with a fresh phase, leaving the decremented timer in the object. */
TimerWaitStep step_wait_timer(BattleObject *object) {
    TimerWaitStep step;

    step.timerBefore = object->Timer;
    step.timerAfter = step.timerBefore - 1;
    object->Timer = step.timerAfter;

    if ((s32)step.timerAfter < 0) {
        object->CurAction = TIMER_EXPIRED_ACTION;
        step.timerAfter = 0;
        object->CurPhaseAndPhaseInitialized = 0;
    }

    return step;
}

/* battle_timerWaitStep(battle object) -> timer value, flags */
Next battle_timerWaitStep(void) {
    TimerWaitStep step = step_wait_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_callPhaseHandler ── */
void wait_anim8_then_next(BattleObject *obj, ObjectHeader *objAddr);
TimerTick_battleObject_tickTimerAdvancePhase_80C3E2E tick_phase_timer_battleObject_tickTimerAdvancePhase_80C3E2E(
    BattleObject *object);
void tick_attack_timer_aiAttack_tickTimerFireOwnPanel_80C3E46(BattleObject *obj);
void decrement_timer_and_destroy_on_expire(BattleObject *object, u32 *old_timer);

/* CurPhase values: byte offsets into the original's table of phase handlers. */
enum {
    PHASE_WAIT_ANIM_battle_callPhaseHandler = 0,
    PHASE_TICK_TIMER = 4,
    PHASE_FIRE_OWN_PANEL = 8,
    PHASE_EXPIRE = 0xC
};

/* Run the handler for the battle object's current phase:
 * wait for animation, tick the phase timer, attack own panel, then count down and destroy. */
void battle_run_phase_handler(BattleObject *object, ObjectHeader *objectAddr) {
    switch (object->CurPhase) {
    case PHASE_WAIT_ANIM_battle_callPhaseHandler:
        wait_anim8_then_next(object, objectAddr);
        break;
    case PHASE_TICK_TIMER:
        tick_phase_timer_battleObject_tickTimerAdvancePhase_80C3E2E(object);
        break;
    case PHASE_FIRE_OWN_PANEL:
        tick_attack_timer_aiAttack_tickTimerFireOwnPanel_80C3E46(object);
        break;
    case PHASE_EXPIRE: {
        u32 oldTimer;
        decrement_timer_and_destroy_on_expire(object, &oldTimer);
        break;
    }
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* battle_callPhaseHandler(r5 = battle object); r4, r6 and r7 are kept for the caller. */
Next battle_callPhaseHandler(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    battle_run_phase_handler(G(BattleObject, R5), G(ObjectHeader, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_phaseWaitAnim8ThenNext ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 frameFlags;
    u32 soundParam;
} call_sprite_getFrameParameters_result_battle_phaseWaitAnim8ThenNext;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_battle_phaseWaitAnim8ThenNext
call_sprite_getFrameParameters_battle_phaseWaitAnim8ThenNext(ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result_battle_phaseWaitAnim8ThenNext){result.attr_flags, result.anim_index};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_phaseWaitAnim8ThenNext(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Frame-parameter bit that marks the end of the current animation. */
#define WAIT_ANIM_FINISHED_FLAG 0x80

/* Sound effect played when the wait animation finishes. */
#define SOUND_EFFECT_WAIT_ANIM_DONE 0xFD

/* Battle phase: play animation 8 and wait for it to finish. Then switch to
 * animation 0xD (CUR_ANIM_NEXT_STEP), play a sound, set a 30-frame timer and
 * move to phase 4. objAddr is the guest address of obj, which the sprite
 * call needs. */
void wait_anim8_then_next(BattleObject *obj, ObjectHeader *objAddr) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = 1;
        obj->CurAnim = CUR_ANIM_READY;
    }

    call_sprite_getFrameParameters_result_battle_phaseWaitAnim8ThenNext frame =
        call_sprite_getFrameParameters_battle_phaseWaitAnim8ThenNext(objAddr);
    if ((frame.frameFlags & WAIT_ANIM_FINISHED_FLAG) == 0) {
        return;
    }

    obj->CurAnim = CUR_ANIM_NEXT_STEP;
    call_PlaySoundEffect_battle_phaseWaitAnim8ThenNext(SOUND_EFFECT_WAIT_ANIM_DONE, frame.soundParam);
    obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    /* Next phase 4; the high byte clears PhaseInitialized. */
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

Next battle_phaseWaitAnim8ThenNext(void) {
    wait_anim8_then_next(G(BattleObject, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimerAdvancePhase_80C3E2E ── */
enum {
    EXPIRED_ANIM = 9,          /* animation to switch to when the countdown ends */
    EXPIRED_TIMER = 0x78,      /* countdown for the next phase */
    NEXT_PHASE_sub_80C3E2E = 8 /* phase to enter (also resets "phase initialized") */
};

/* Count down the object's timer. Once it runs out, change animation,
 * restart the timer and move on to the next phase. */
TimerTick_battleObject_tickTimerAdvancePhase_80C3E2E tick_phase_timer_battleObject_tickTimerAdvancePhase_80C3E2E(
    BattleObject *object) {
    TimerTick_battleObject_tickTimerAdvancePhase_80C3E2E tick;
    u32 new_timer;

    tick.old_timer = object->Timer;
    new_timer = tick.old_timer - 1;
    object->Timer = new_timer;
    tick.returned_value = new_timer;

    if ((s32)new_timer < 0) {
        object->CurAnim = EXPIRED_ANIM;
        object->Timer = EXPIRED_TIMER;
        tick.returned_value = NEXT_PHASE_sub_80C3E2E;
        object->CurPhaseAndPhaseInitialized = tick.returned_value;
    }
    return tick;
}

Next battleObject_tickTimerAdvancePhase_80C3E2E(void) {
    TimerTick_battleObject_tickTimerAdvancePhase_80C3E2E tick =
        tick_phase_timer_battleObject_tickTimerAdvancePhase_80C3E2E(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickTimerFireOwnPanel_80C3E46 ── */
ObjectHeader *attack_own_panel(u32 side, BattleObject *object, BattleObject *object_addr);

/* Timer values at which the attack fires, and the phase length once the timer ends. */
enum { FIRST_SHOT_TIME = 0x69, SECOND_SHOT_TIME = 0x55, THIRD_SHOT_TIME = 0x41, FOURTH_SHOT_TIME = 0x2D };

/* The attack's timer ticks down; at four points it fires on the object's own panel, alternating side 0/1.
 * The original compares what the attack call leaves behind with the later checkpoints; that leftover is
 * taken never to equal one, so at most one shot is fired per tick. */
void tick_attack_timer_aiAttack_tickTimerFireOwnPanel_80C3E46(BattleObject *obj) {
    switch (obj->Timer) {
    case FIRST_SHOT_TIME:
    case THIRD_SHOT_TIME:
        attack_own_panel(0, obj, obj);
        break;
    case SECOND_SHOT_TIME:
    case FOURTH_SHOT_TIME:
        attack_own_panel(1, obj, obj);
        break;
    default:
        break;
    }

    u32 timer = obj->Timer;
    u32 newTimer = timer - 1;
    obj->Timer = newTimer;

    if ((s32)newTimer < 0) {
        /* Time is up: reset the animation and move on to the action phase. */
        obj->CurAnim = 0;
        obj->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
    }
}

Next aiAttack_tickTimerFireOwnPanel_80C3E46(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    tick_attack_timer_aiAttack_tickTimerFireOwnPanel_80C3E46(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_decrementTimerAndDestroyOnExpire ── */
/* Count down the object's timer; once it runs past zero, put the object in the destroy state (which
 * also resets its action, phase and phase-initialized bytes). *old_timer receives the timer value
 * before the decrement, which decides the carry flag. */
void decrement_timer_and_destroy_on_expire(BattleObject *object, u32 *old_timer) {
    u32 timer = object->Timer;
    u32 remaining = timer - 1;

    *old_timer = timer;
    object->Timer = remaining;

    if ((s32)remaining >= 0) {
        return;
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next battle_decrementTimerAndDestroyOnExpire(void) {
    u32 old_timer;
    decrement_timer_and_destroy_on_expire(G(BattleObject, R5), &old_timer);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType1Child50_80C3E98 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { SPAWNED_OBJECT_INDEX_sub_80C3E98 = 0x50 };

/* Spawn type-1 battle object 0x50 for `parent`, placing it on a panel with the
 * given element and damage word, and with the parent's alliance and facing. Once
 * the object exists, the byte at `spawnedFlag` is set to 1 (the object also keeps
 * that address). Returns the new object, or NULL if none could be spawned. */
BattleObject *spawn_type1_object_50(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damage, u8 *spawnedFlag) {
    BattleObject *object = spawn_type1(SPAWNED_OBJECT_INDEX_sub_80C3E98, panelY, element, spawnZ, spawnParams).object;

    if (object == NULL) {
        return object;
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->XVelocity = (uintptr_t)spawnedFlag;
    *spawnedFlag = 1;

    return object;
}

/* battleObject_spawnType1Child50_80C3E98(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = params,
 *             r5 = parent object, r6 = damage, r7 = flag byte pointer) -> r0 = object */
Next battleObject_spawnType1Child50_80C3E98(void) {
    u32 parent = R5;
    BattleObject *object = spawn_type1_object_50(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(u8, R7));
    R0 = (uintptr_t)object;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── aiAttack_fireAttackOnOwnPanel_80C3EBC ── */
ObjectHeader *spawn_object_with_flag10(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg, u32 spawn_params,
                                       BattleObject *related_object, u32 damage_and_stamina);

/* Attack parameter word: 0x02:direction:0x03, with the direction byte chosen by the side. */
enum {
    OWN_PANEL_DIRECTION_SCALE = 2, /* side 0 gives -1 (0xFF), side 1 gives +1: side * 2 - 1 */
    OWN_PANEL_DIRECTION_BIAS = 1,
    ATTACK_PARAM_HEADER = 0x02, /* top byte of the attack parameter word */
    ATTACK_PARAM_TRAILER = 0x03 /* bottom byte of the attack parameter word */
};

/* Place the object's attack on the panel it is standing on and return the spawned object.
 * `side` selects the direction byte of the attack parameters: 0 gives -1 (0xFF), 1 gives +1.
 * `object_addr` is the object's guest address, which the spawn takes as the related object. */
ObjectHeader *attack_own_panel(u32 side, BattleObject *object, BattleObject *object_addr) {
    u32 direction = (side * OWN_PANEL_DIRECTION_SCALE - OWN_PANEL_DIRECTION_BIAS) & 0xFF;
    u32 params = (ATTACK_PARAM_HEADER << 16) + (direction << 8) + ATTACK_PARAM_TRAILER;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;

    return spawn_object_with_flag10(panel_x, panel_y, 0, 0, params, object_addr, damage);
}

/* aiAttack_fireAttackOnOwnPanel_80C3EBC(r0 = side, r5 = battle object) -> r0 = spawned object */
Next aiAttack_fireAttackOnOwnPanel_80C3EBC(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    ObjectHeader *spawned = attack_own_panel(R0, G(BattleObject, R5), G(BattleObject, R5));
    R0 = (u32)(uintptr_t)spawned;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
