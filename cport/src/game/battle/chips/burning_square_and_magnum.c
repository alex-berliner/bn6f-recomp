/*
 * battle/chips/burning_square_and_magnum.c
 * The falling attacks of the BurnSqr and Magnum chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x13_80BAF50 ── */
/* the handlers of off_80BAF68 (typed functions, called directly) */
void init_object_from_related_object(BattleObject *object);
void update_object_phase_battle_objectPhaseUpdate(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Per-frame update of a battle object: run the handler for its current state
 * (init, update or free), then advance its sprite. */
static void update_object_by_state(BattleObject *object, u32 palette_record, u32 frame_data, u32 carry_overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_from_related_object(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_phase_battle_objectPhaseUpdate(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: the handler table has only these three entries */
        break;
    }
    update_object_sprite_frame(object, palette_record, frame_data, carry_overflow);
}

/* t1_0x13_80BAF50(r5 = battle object) */
Next t1_0x13_80BAF50(void) {
    u32 saved_r4 = R4;
    update_object_by_state(G(BattleObject, R5), R2, R3,
                           ((u32)CARRY_FLAG() << 31) | ((u32)(CARRY_FLAG() != OVERFLOW_FLAG()) << 30));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectFromRelatedObject ── */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
NaviPaletteLookup look_up_navi_palette(BattleObject *battle_obj, u32 last_operand);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
SpawnHelperRest run_spawn_helper(u32 group, u32 kind, u32 spawn_arg, BattleObject *owner);
CleanupResult cleanup_battle_object(BattleObject *object_addr, u32 skipMask, BattleObject *callerR5);
void update_object_phase_battle_objectPhaseUpdate(BattleObject *object);

enum {
    COPIED_ACTOR_NAVI = 2,    /* actor type whose sprite depends on the navi stats */
    COPIED_NAVI_CLASS = 0x29, /* navi stats that pick the sprite */
    COPIED_NAVI_VARIANT = 0x2C,
    COPIED_SPRITE_FLAGS = 0x80,
    COPIED_KEEP_MASK = 0xF /* what the cleanup of the source object leaves alone */
};

/* Pick the sprite (category and index) of the actor NAME_ID. A navi's comes from the stats of STATS_OWNER's side. */
ActorSprite sprite_of_actor(u32 name_id, BattleObject *stats_owner) {
    ActorSprite sprite;
    if (unpack_ver_actor_type_and_ai_index(name_id).actor_type == COPIED_ACTOR_NAVI) {
        u32 variant = read_alliance_navi_stat(stats_owner, COPIED_NAVI_VARIANT).value;
        u32 navi_class = read_alliance_navi_stat(stats_owner, COPIED_NAVI_CLASS).value;
        sprite.index = chip_class_lookup(navi_class, variant, &sprite.category);
    } else {
        ArmPositionValues record = lookup_arm_position(name_id, 0);
        sprite.category = record.x;
        sprite.index = record.y;
    }
    return sprite;
}

/* Make OBJECT a visual copy of its related object: the same sprite, place, palette and facing. The related object is
 * cleaned up; the copy is ready for its first update. */
void become_copy_of_related_object(BattleObject *object) {
    BattleObject *source = object->RelatedObject1Ptr;
    ObjectHeader *header = (ObjectHeader *)object;
    ActorSprite sprite = sprite_of_actor(source->NameID, source);
    load_object_sprite_sprite_load(COPIED_SPRITE_FLAGS, sprite.category, sprite.index, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* so that animation 0 starts afresh */
    object->Flags |= OBJECT_FLAG_VISIBLE;

    object->XCoord = source->XCoord;
    object->YCoord = source->YCoord;
    object->ZCoord = source->ZCoord;
    u32 row_magnitude;
    update_object_panels_with_row_magnitude(object, &row_magnitude);

    set_sprite_palette(look_up_navi_palette(source, 0).choice.palette, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(source->NameID);
    run_spawn_helper(actor.actor_type, actor.ai_index, 1, object);
    cleanup_battle_object(source, COPIED_KEEP_MASK, object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* Set up a battle object as a visual copy of its related object, then run its first update. */
void init_object_from_related_object(BattleObject *object) {
    become_copy_of_related_object(object);
    update_object_phase_battle_objectPhaseUpdate(object);
}

/* battle_initObjectFromRelatedObject(r5 = object) */
Next battle_initObjectFromRelatedObject(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    init_object_from_related_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseUpdate ── */
BlindLookup look_up_blinded_player(u32 alliance, bool carry, u32 *player_side);
void start_attack_phase(BattleObject *obj);
void update_mirror_timers(BattleObject *object, u32 soundParam);
WindupResult_battle_stepVerticalPanelAttackWindup step_vertical_panel_attack_windup(BattleObject *obj, u32 panel_value);
void tick_spawn_timer(BattleObject *self);

enum {

    /* CurPhase values: byte offsets of the phase handlers */
    PHASE_CURSOR_START = 0,
    PHASE_CURSOR_MOVE = 4,
    PHASE_PANEL_WINDUP = 8,
    PHASE_DELAYED_REMOVAL = 12
};

/* Per-frame phase update of a battle object: show it, hide it again when the
 * opposing player is blinded, then run the handler for its current phase.
 * panel_value is used by the panel windup phase; sound_param goes to the cursor
 * movement phase unless the player lookup replaces it. */
static void run_object_phase_battle_objectPhaseUpdate(BattleObject *object, u32 panel_value, u32 sound_param) {
    /* object header flag held while the player lookup does not report a blinded opponent */
    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* the lookup's result is 0 when the opposing alliance has a blinded player;
     * its carry flag is not used here */
    if (look_up_blinded_player(object->Alliance, false, &sound_param).result == 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    switch (object->CurPhase) {
    case PHASE_CURSOR_START:
        start_attack_phase(object);
        break;
    case PHASE_CURSOR_MOVE:
        update_mirror_timers(object, sound_param);
        break;
    case PHASE_PANEL_WINDUP:
        step_vertical_panel_attack_windup(object, panel_value);
        break;
    case PHASE_DELAYED_REMOVAL:
        tick_spawn_timer(object);
        break;
    default:
        /* not a phase of this object */
        break;
    }
}

/* Phase update for callers that have no panel value or sound parameter to hand on. */
void update_object_phase_battle_objectPhaseUpdate(BattleObject *object) {
    run_object_phase_battle_objectPhaseUpdate(object, 0, 0);
}

/* battle_objectPhaseUpdate(R5 = battle object, R3 = panel value, R2 = sound parameter);
 * the saved register R4 and the object register are preserved. */
Next battle_objectPhaseUpdate(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    run_object_phase_battle_objectPhaseUpdate(G(BattleObject, R5), R3, R2);
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_startCursorPhase_80BB048 ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 spawn_panel_corner_effects(BattleObject *obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_mirror_timers(BattleObject *object, u32 soundParam);

#define SOUND_80BB048 0x10E

enum {
    /* The byte table holds one byte per alliance for the first value, then one per alliance for the second. */
    SECOND_VALUE_TABLE_OFFSET = 2
};

/* Set up the object's attack variables according to its alliance, play the
 * attack sound, start the timers and move on to phase 4. */
void start_attack_phase(BattleObject *obj) {
    /* The direction is not used afterwards, but the original still asks for it. */
    front_direction_of(obj);

    u32 alliance = obj->Alliance;
    u32 first_value = dword_80BB094[alliance];
    obj->ExtraWord6c = first_value;
    obj->ExtraWord74 = first_value;
    u32 second_value = dword_80BB094[alliance + SECOND_VALUE_TABLE_OFFSET];
    obj->ExtraWord70 = second_value;
    obj->ExtraWord78 = 1;

    /* What the corner effects leave behind is passed on as the sound parameter. */
    u32 sound_param = spawn_panel_corner_effects(obj);
    play_sound_effect(SOUND_80BB048, sound_param);

    obj->Timer2 = BATTLE_OBJ_TIMER2_ATTACK_WAIT;
    obj->Timer = BATTLE_OBJECT_TIMER_ATTACK_START_WAIT;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN; /* phase 4, not yet initialized */

    update_mirror_timers(obj, sound_param);
}

/* battleObject_startCursorPhase_80BB048(r5 = battle object) */
Next battleObject_startCursorPhase_80BB048(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 saved_r6 = R6;
    start_attack_phase(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_mirrorTimerStateUpdate ── */
u32 update_object_phase_ho_80BB170(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

#define MIRROR_FLASH_PERIOD 6            /* frames between mirror flashes */
#define MIRROR_SOUND_FLASH  (0xF + 0xFF) /* played on each flash */
#define MIRROR_SOUND_END    0xBD         /* played when the mirror ends */
#define MIRROR_PHASE_END    8
#define MIRROR_HELD_MASK    1

/* Tick the mirror's lifetime and flash timers. The mirror ends when its
 * lifetime runs out, or when its owner's "mirror held" bit is set.
 * The sound parameter is handed to the sound effects; after a flash it is
 * the value returned by the flash update. */
void update_mirror_timers(BattleObject *object, u32 soundParam) {
    if (--object->Timer2 != 0) {
        if (--object->Timer == 0) {
            object->Timer = MIRROR_FLASH_PERIOD;
            soundParam = update_object_phase_ho_80BB170(object);
            play_sound_effect(MIRROR_SOUND_FLASH, soundParam);
        }

        BattleObject *owner = object->RelatedObject1Ptr;
        if ((owner->AIDataPtr->TimeStopMirrorHeld & MIRROR_HELD_MASK) == 0) {
            return;
        }
    }

    /* End the mirror */
    play_sound_effect(MIRROR_SOUND_END, soundParam);
    object->CurPhaseAndPhaseInitialized = MIRROR_PHASE_END;
}

/* battle_mirrorTimerStateUpdate(r5 = battle object) */
Next battle_mirrorTimerStateUpdate(void) {
    u32 caller_r4 = R4;
    u32 object_address = R5;
    update_mirror_timers(G(BattleObject, object_address), R2);
    R4 = caller_r4;
    R5 = object_address;
    RETURN_TO_CALLER();
}

/* ── battle_stepVerticalPanelAttackWindup ── */
/* Windup of the two-panel vertical attack: the timer counts down from 0x10 while the target
 * panels flash; when it runs out the attack starts and the object moves to the next phase. */
enum {
    WINDUP_FRAMES = 0x10,
    WINDUP_SWING_FRAME = 4,  /* timer value at which the swing animation starts */
    WINDUP_SWING_ANIM = 0xC, /* animation: panel attack swing */
    RECOVERY_FRAMES = 0x3C,
    NEXT_PHASE_ATTACK_LAUNCHED = 0xC /* CurPhase after the launch; PhaseInitialized = 0 */
};

PanelListRegs highlight_two_vertical_panels(BattleObject *object, u32 keptValue);
void break_2x2_panels(BattleObject *obj, u32 r3);

WindupResult_battle_stepVerticalPanelAttackWindup step_vertical_panel_attack_windup(BattleObject *obj,
                                                                                    u32 panel_value) {
    /* nothing is read from the result of this step */
    WindupResult_battle_stepVerticalPanelAttackWindup result = {0};
    PanelListRegs highlight;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = WINDUP_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED; /* PhaseInitialized once the windup timer is set */
    }

    highlight = highlight_two_vertical_panels(obj, panel_value);
    obj->Timer2--;

    if (obj->Timer == WINDUP_SWING_FRAME) {
        obj->CurAnim = WINDUP_SWING_ANIM;
    }

    if (obj->Timer-- != 0) {
        return result;
    }

    /* windup over: launch the attack */
    break_2x2_panels(obj, highlight.direction);
    obj->Timer = RECOVERY_FRAMES;
    obj->CurPhaseAndPhaseInitialized = NEXT_PHASE_ATTACK_LAUNCHED;
    return result;
}

Next battle_stepVerticalPanelAttackWindup(void) {
    u32 kept_r4 = R4;
    u32 kept_r6 = R6;
    step_vertical_panel_attack_windup(G(BattleObject, R5), R3);
    R4 = kept_r4;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEnemyFromRelatedAfterTimer ── */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
void teardown_run(u32 kind, u32 slot, u32 entry_r5);
KillResult kill_object_with_dependents(BattleObject *obj);

/* Count down the object's timer. Once it runs out, tear down the related object,
 * hide this object and put it into its destroy state, kill the related object
 * with its dependents and clear the byte that its ExtraVars points to. */
void tick_spawn_timer(BattleObject *self) {
    if (self->Timer-- != 0) {
        return;
    }

    BattleObject *related = self->RelatedObject1Ptr;
    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(related->NameID);
    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)self);

    self->Flags &= ~OBJECT_FLAG_VISIBLE;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    kill_object_with_dependents(self->RelatedObject1Ptr);

    *self->ExtraBytes60 = 0;
}

/* battle_spawnEnemyFromRelatedAfterTimer(r5 = battle object) */
Next battle_spawnEnemyFromRelatedAfterTimer(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    tick_spawn_timer(G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType13LinkedCopy ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define LINKED_COPY_OBJ_IDX 0x13
#define LINKED_COPY_FLAG    0x10 /* header flag set on every linked copy */

/* Spawn a type-13 battle object tied to `parent` on panel (panelX, panelY). spawnZ and spawnParams go
 * straight to the spawner. copyAlivePtr is a byte owned by the caller, set to 1 once the copy exists. */
LinkedCopyRegs spawn_linked_copy_battle_spawnType13LinkedCopy(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                              u32 spawnParams, BattleObject *parent, u32 damage,
                                                              u8 *copyAlivePtr_addr) {
    SpawnedBattleObject spawned = spawn_type1(LINKED_COPY_OBJ_IDX, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        return (LinkedCopyRegs){panelX, panelY, element};
    }

    BattleObject *copy = spawned.object;

    copy->PanelX = panelX;
    copy->PanelY = panelY;
    copy->Element = element;
    copy->DamageAndStaminaDamageCounterDisabler = damage;
    copy->RelatedObject1Ptr = parent;
    copy->ExtraWord60 = (uintptr_t)copyAlivePtr_addr;
    *copyAlivePtr_addr = 1;

    /* Inherit the parent's side, facing and identity. */
    copy->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    copy->NameID = parent->NameID;

    u32 flags = copy->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    copy->Flags = flags;

    return (LinkedCopyRegs){LINKED_COPY_FLAG, flags, element};
}

/* battle_spawnType13LinkedCopy(r0 = panel X, r1 = panel Y, r2 = element, r3 = z,
 *     r4 = spawn params, r5 = parent, r6 = damage, r7 = alive-byte pointer) */
Next battle_spawnType13LinkedCopy(void) {
    u32 parent = R5;
    LinkedCopyRegs regs =
        spawn_linked_copy_battle_spawnType13LinkedCopy(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(u8, R7));
    R5 = parent; /* the spawner leaves the new object here; keep the caller's */
    RETURN_TO_CALLER();
}

/* ── ho_80BB170 ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 spawn_panel_corner_effects(BattleObject *obj);
void set_phase_initialized_state(BattleObject *object);
CountdownResult_battle_objectCountdownPhaseAdvance countdown_phase_advance(BattleObject *object, u32 *extraVars,
                                                                           u32 step);
void set_object_phase_0c(BattleObject *object);
PhaseTimerResult_battle_objectAdvanceTimer advance_phase_timer(BattleObject *object, u32 *extraVars, u32 step);

/* Byte offsets of the phase handlers, as stored in the object's phase byte. */
enum { PHASE_SETUP = 0, PHASE_COUNTDOWN_ho_80BB170 = 4, PHASE_TIMER_SETUP = 8, PHASE_TIMER = 0xC };

/* Run the handler for the object's current phase. The countdown and timer phases
 * advance by the given step. */
static void run_phase_handler_ho_80BB170(BattleObject *object, u32 step) {
    switch (object->PhaseInitialized) {
    case PHASE_SETUP:
        set_phase_initialized_state(object);
        break;
    case PHASE_COUNTDOWN_ho_80BB170:
        countdown_phase_advance(object, (u32 *)&object->ExtraVars, step);
        break;
    case PHASE_TIMER_SETUP:
        set_object_phase_0c(object);
        break;
    case PHASE_TIMER:
        advance_phase_timer(object, (u32 *)&object->ExtraVars, step);
        break;
    default: /* no handler for any other phase offset */
        break;
    }
}

/* Per-frame update of a battle object: run the handler for its current phase, using
 * its facing direction as the step, then spawn the panel rectangle corner effects.
 * Returns what the effect spawner leaves behind. */
u32 update_object_phase_ho_80BB170(BattleObject *object) {
    u32 frontDirection = front_direction_of(object).facing_multiplier;

    run_phase_handler_ho_80BB170(object, frontDirection);
    return spawn_panel_corner_effects(object);
}

/* ho_80BB170(r5 = battle object) -> r2 */
Next ho_80BB170(void) {
    u32 caller_r4 = R4;
    u32 object = R5;
    R2 = update_object_phase_ho_80BB170(G(BattleObject, object));
    R4 = caller_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sub_80BB19C ── */
/* Set the object's ExtraVars word at +0x18 to 2 and its PhaseInitialized byte to 4. */
void set_phase_initialized_state(BattleObject *object) {
    const u32 extra_value = 2;
    const u32 phase_value = 4;

    object->ExtraWord78 = extra_value;
    object->PhaseInitialized = phase_value;
}

Next sub_80BB19C(void) {
    set_phase_initialized_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectCountdownPhaseAdvance ── */
enum {
    COUNTDOWN_TRIGGER_WORD = 4,
    COUNTDOWN_COUNTER_WORD = 5,
};

/* Advance the object's phase when its countdown reaches the trigger. */
CountdownResult_battle_objectCountdownPhaseAdvance countdown_phase_advance(BattleObject *object, u32 *extraVars,
                                                                           u32 step) {
    CountdownResult_battle_objectCountdownPhaseAdvance result;

    result.counter = (extraVars[COUNTDOWN_COUNTER_WORD] -= step);
    result.trigger = extraVars[COUNTDOWN_TRIGGER_WORD];

    if (result.counter == result.trigger) {
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_COUNTDOWN;
    }

    return result;
}

Next battle_objectCountdownPhaseAdvance(void) {
    CountdownResult_battle_objectCountdownPhaseAdvance result =
        countdown_phase_advance(G(BattleObject, R5), G(u32, R5 + oBattleObject_ExtraVars), R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_setPhaseInitStateAlt_80BB1BA ── */
/* Set extra var 0x18 to 1 and put the battle object's PhaseInitialized byte at 0xC. */
void set_object_phase_0c(BattleObject *object) {
    const u32 phaseValue = 0xC;

    object->ExtraWord78 = 1;
    object->PhaseInitialized = phaseValue;
}

Next battleObject_setPhaseInitStateAlt_80BB1BA(void) {
    set_object_phase_0c(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectAdvanceTimer ── */

/* Word indices in the object's extra variables. */
enum { PHASE_DURATION_WORD = 3, PHASE_TIMER_WORD = 5 };

/* Clear PhaseInitialized only when the timer exactly reaches its duration. */
PhaseTimerResult_battle_objectAdvanceTimer advance_phase_timer(BattleObject *object, u32 *extraVars, u32 step) {
    PhaseTimerResult_battle_objectAdvanceTimer result;

    result.elapsed = (extraVars[PHASE_TIMER_WORD] += step);
    result.duration = extraVars[PHASE_DURATION_WORD];

    if (result.elapsed == result.duration) {
        object->PhaseInitialized = 0;
    }

    return result;
}

Next battle_objectAdvanceTimer(void) {
    PhaseTimerResult_battle_objectAdvanceTimer timer =
        advance_phase_timer(G(BattleObject, R5), G(u32, R5 + oBattleObject_ExtraVars), R6);
    RETURN_TO_CALLER();
}

/* ── battle_highlightTwoVerticalPanels ── */
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    HIGHLIGHT_BLINK_MASK = 4, /* Timer2 bit that hides the highlight while set */
    HIGHLIGHT_PANEL_LIST = 2  /* panel-offset list used for each of the two panels */
};

/* Highlight the panel at the object's stored position and the one below it
 * (Y + 1). The highlight blinks: it is skipped while the blink bit of Timer2 is set.
 * Returns what the lower panel's highlight call returns. When skipped, the last
 * member of the result is the caller's value, passed through unchanged. */
PanelListRegs highlight_two_vertical_panels(BattleObject *object, u32 keptValue) {
    u32 panelX, panelY, alliance;

    if (object->Timer2 & HIGHLIGHT_BLINK_MASK) {
        PanelListRegs skipped = {0, 0, keptValue};
        return skipped;
    }

    panelX = object->ExtraWord74;
    panelY = object->ExtraWord78;
    alliance = object->Alliance;
    highlight_panels_in_list(panelX, panelY, HIGHLIGHT_PANEL_LIST, alliance);

    /* read the position again for the lower panel */
    panelX = object->ExtraWord74;
    panelY = object->ExtraWord78 + 1;
    alliance = object->Alliance;
    return highlight_panels_in_list(panelX, panelY, HIGHLIGHT_PANEL_LIST, alliance);
}

/* battle_highlightTwoVerticalPanels(r5 = battle object) -> r3
 * r3 is what the last highlight call leaves, or the caller's value when skipped. */
Next battle_highlightTwoVerticalPanels(void) {
    R3 = highlight_two_vertical_panels(G(BattleObject, R5), R3).direction;
    RETURN_TO_CALLER();
}

/* ── battleObject_breakPanel2x2Block_80BB1FE ── */
FrontDirection front_direction_of(BattleObject *obj);
BreakPanelArgs check_break_panel(u32 panel_x, u32 panel_y, u32 element, u32 spawn_param, u32 spawn_extra,
                                 BattleObject *spawner, u32 damage);

enum { BLOCK_BREAK_ELEMENT = 1, BLOCK_BREAK_SPAWN_EXTRA = 0x1E04 };

/* Check the starting panel, then move forward, down and back to cover the 2x2 block. */
void break_2x2_panels(BattleObject *obj, u32 spawn_param) {
    u32 front = front_direction_of(obj).facing_multiplier;
    u32 panel_x = obj->ExtraWord74;
    u32 panel_y = obj->ExtraWord78;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    check_break_panel(panel_x, panel_y, BLOCK_BREAK_ELEMENT, spawn_param, BLOCK_BREAK_SPAWN_EXTRA, obj, damage);

    panel_x += front;
    check_break_panel(panel_x, panel_y, BLOCK_BREAK_ELEMENT, spawn_param, BLOCK_BREAK_SPAWN_EXTRA, obj, damage);

    ++panel_y;
    check_break_panel(panel_x, panel_y, BLOCK_BREAK_ELEMENT, spawn_param, BLOCK_BREAK_SPAWN_EXTRA, obj, damage);

    panel_x -= front;
    check_break_panel(panel_x, panel_y, BLOCK_BREAK_ELEMENT, spawn_param, BLOCK_BREAK_SPAWN_EXTRA, obj, damage);
}

Next battleObject_breakPanel2x2Block_80BB1FE(void) {
    u32 savedR3 = R3, savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    break_2x2_panels(G(BattleObject, R5), R3);
    R3 = savedR3;
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_checkBreakPanelAtPanel ── */
/* Bit of the panel parameters that must be set for the break to be attempted */
#define PANEL_PARAM_BREAK_FLAG 0x10

/* Returns the status flags word of the panel at the given coordinates, or 0 if they are off the field */
u32 get_panel_parameters(u32 object, u32 extra);

SpawnType3ChildResult spawn_type3_child(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                        BattleObject *parent, u32 damage);

/* The caller's arguments, which are handed back untouched */

/* If the panel at (panel_x, panel_y) has the break flag, spawn the type 3 object 0x26
 * on it, with the given element and damage and the spawner as its parent. */
BreakPanelArgs check_break_panel(u32 panel_x, u32 panel_y, u32 element, u32 spawn_param, u32 spawn_extra,
                                 BattleObject *spawner, u32 damage) {
    BreakPanelArgs args = {panel_x, panel_y, element, spawn_param};
    u32 panel_params = get_panel_parameters(panel_x, panel_y);

    if (panel_params & PANEL_PARAM_BREAK_FLAG) {
        spawn_type3_child(panel_x, panel_y, element, spawn_param, spawn_extra, spawner, damage);
    }

    return args;
}

/* Entry point: panel X and Y, plus the arguments passed on to the spawn call */
Next object_checkBreakPanelAtPanel(void) {
    u32 spawner = R5;
    BreakPanelArgs args = check_break_panel(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R0 = args.panel_x;
    R1 = args.panel_y;
    R2 = args.spawn_arg2;
    R3 = args.spawn_arg3;
    R5 = spawner;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelRectCornerEffects_80BB23E ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_short_effect(u32 x, u32 y, u32 z, u32 spawnParams);

/* Size of the rectangle outlined by the effects, in 16.16 fixed point. */
enum { EFFECT_SPREAD_X = 0x280000, EFFECT_SPREAD_Y = 0x180000, CORNER_EFFECT_SPAWN_PARAMS = 0x48 };

/* Spawn four short effects at the corners of a rectangle that starts on the
 * object's stored target panel and extends toward the side it is facing.
 * Returns the screen Y of the far edge, where the last two effects are placed. */
u32 spawn_panel_corner_effects(BattleObject *obj) {
    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 panelX = obj->ExtraWord74;
    u32 panelY = obj->ExtraWord78;
    PanelPos_object_getCoordinatesForPanels corner = panel_to_screen_coords(panelX, panelY);
    u32 x = corner.x;
    u32 y = corner.y;

    spawn_short_effect(x, y, 0, CORNER_EFFECT_SPAWN_PARAMS);

    /* Step forward. */
    x += EFFECT_SPREAD_X * direction;
    spawn_short_effect(x, y, 0, CORNER_EFFECT_SPAWN_PARAMS);

    /* Step sideways. */
    y += EFFECT_SPREAD_Y;
    spawn_short_effect(x, y, 0, CORNER_EFFECT_SPAWN_PARAMS);

    /* Step back. */
    x -= EFFECT_SPREAD_X * direction;
    spawn_short_effect(x, y, 0, CORNER_EFFECT_SPAWN_PARAMS);

    return y;
}

/* battleObject_spawnPanelRectCornerEffects_80BB23E(r5 = battle object) */
Next battleObject_spawnPanelRectCornerEffects_80BB23E(void) {
    u32 caller_r4 = R4;
    u32 object = R5;
    R2 = spawn_panel_corner_effects(G(BattleObject, object));
    R4 = caller_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnShortEffectTimer6 ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum { SHORT_EFFECT_FRAMES = 6 };

/* Spawn a type-0 battle effect with a six-frame lifetime.
 * Returns the effect, or NULL if it could not be spawned. */
BattleObject *spawn_short_effect(u32 x, u32 y, u32 z, u32 spawnParams) {
    BattleObject *effect = spawn_effect_object_0(x, y, z, spawnParams);

    if (effect != NULL) {
        effect->Timer = SHORT_EFFECT_FRAMES;
    }
    return effect;
}

Next battle_spawnShortEffectTimer6(void) {
    u32 x = R1, y = R2, z = R3, object = R5;
    R0 = (u32)(uintptr_t)spawn_short_effect(x, y, z, R4);
    R1 = x;
    R2 = y;
    R3 = z;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── t1_0x14_80BB2A0 ── */
void init_from_related_object(BattleObject *object);
void update_player_linked_object(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of a battle object (type 1, index 0x14): run the handler for its
 * current state (init, update or free), then advance its sprite. */
static void update_battle_object_t1_0x14_80BB2A0(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_from_related_object(object);
        break;
    case CUR_STATE_UPDATE:
        update_player_linked_object(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* no other state exists in the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t1_0x14_80BB2A0(r5 = battle object) */
Next t1_0x14_80BB2A0(void) {
    u32 object_address = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_battle_object_t1_0x14_80BB2A0(G(BattleObject, R5));
    R5 = object_address;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_initLinkedSpriteAndPanels_80BB2C4 ── */
void become_copy_of_related_object(BattleObject *object);
void update_player_linked_object(BattleObject *object);

/* Set up an object that stands in for the object it belongs to, as a visual copy of it, then run its first update. */
void init_from_related_object(BattleObject *object) {
    become_copy_of_related_object(object);
    update_player_linked_object(object);
}

/* battleObject_initLinkedSpriteAndPanels_80BB2C4(r5 = object) */
Next battleObject_initLinkedSpriteAndPanels_80BB2C4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    init_from_related_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runLinkedPhaseUpdate_80BB35C ── */
u32 find_player_by_alliance(u32 alliance);
void begin_panel_attack_wait(BattleObject *object);
void periodic_sound_wait(BattleObject *object);
FieldBreakWindupResult update_field_break_windup(BattleObject *obj, u32 sound_param);
void decrement_and_despawn_on_expiry(BattleObject *object);

/* Object header flag: the sprite is drawn. */

enum {
    /* CurPhase values: byte offsets into the handler table. */
    PHASE_BEGIN_ATTACK_WAIT = 0,
    PHASE_PERIODIC_SOUND_WAIT = 4,
    PHASE_FIELD_BREAK_WINDUP = 8,
    PHASE_DESPAWN_ON_EXPIRY = 12,
    /* For a handler argument that this update gives no value of its own. */
    NO_ARGUMENT = 0
};

/* Per-frame update of a battle object: show it only while its side's player
 * exists, then run the handler for its current phase. */
void update_player_linked_object(BattleObject *object) {
    object->Flags |= OBJECT_FLAG_VISIBLE;

    if (find_player_by_alliance(object->Alliance) == 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    u32 phase = object->CurPhase;

    switch (phase) {
    case PHASE_BEGIN_ATTACK_WAIT:
        begin_panel_attack_wait(object);
        break;
    case PHASE_PERIODIC_SOUND_WAIT:
        periodic_sound_wait(object);
        break;
    case PHASE_FIELD_BREAK_WINDUP:
        update_field_break_windup(object, NO_ARGUMENT);
        break;
    case PHASE_DESPAWN_ON_EXPIRY:
        decrement_and_despawn_on_expiry(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* Adapter for the battle object passed in the R5 register. */
Next battleObject_runLinkedPhaseUpdate_80BB35C(void) {
    u32 caller_preserved = R4, saved_r6 = R6, saved_r7 = R7;
    u32 object_address = R5;
    update_player_linked_object(G(BattleObject, R5));
    R4 = caller_preserved;
    R5 = object_address;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_beginPanelAttackWait_80BB398 ── */
OtherAlliancePanels count_column_panels_of_other_alliance(u32 panel_x, u32 alliance);
/* generated wrapper: battle_countAdjacentPanelsOfOtherAlliance_800D5F0 calls its typed function count_column_panels_of_other_alliance directly (C values, no guest registers) */
static inline u32 call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(u32 panel_x, u32 alliance) {
    return count_column_panels_of_other_alliance(panel_x, alliance).count;
}

FrontDirection front_direction_of(BattleObject *obj);
u32 draw_panel_area_markers(u32 markerParams, u32 markerTimer, BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void periodic_sound_wait(BattleObject *object);

enum {
    ATTACK_MARKER_PARAMS = 0x49,   /* what the panel area markers look like */
    ATTACK_MARKER_FRAMES = 0xC,    /* marker timer */
    ATTACK_WAIT_SOUND = 0xF + 0xFF /* sound effect played as the wait starts */
};

/* Set up the attack's wait phase: find the column where the effect starts, mark the
 * panel area, play the sound, and enter phase 4.
 * The search begins at the alliance's starting column and steps backwards (against the
 * front direction) while the column still counts adjacent panels of the other alliance.
 * It then steps forward one column. */
void begin_panel_attack_wait(BattleObject *object) {
    u32 direction = front_direction_of(object).facing_multiplier;

    object->ExtraWord78 = BATTLE_OBJ_EXTRA_ATTACK_STEP;

    u32 column = byte_80BB3F4[object->Alliance];
    object->ExtraWord6c = column;

    while (call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(column, object->Alliance) != 0) {
        column -= direction;
    }
    column += direction;
    object->ExtraWord70 = column;
    object->ExtraWord74 = column;

    u32 marker_result = draw_panel_area_markers(ATTACK_MARKER_PARAMS, ATTACK_MARKER_FRAMES, object);
    play_sound_effect(ATTACK_WAIT_SOUND, marker_result);

    object->Timer2 = BATTLE_OBJ_TIMER2_ATTACK_WAIT;
    object->Timer = BATTLE_OBJECT_TIMER_TWELVE_FRAME_WAIT;
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;

    /* run the first frame of the wait right away */
    periodic_sound_wait(object);
}

/* battleObject_beginPanelAttackWait_80BB398(r5 = battle object) */
Next battleObject_beginPanelAttackWait_80BB398(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 saved_r6 = R6, saved_r7 = R7;
    begin_panel_attack_wait(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_phasePeriodicSoundWait ── */
u32 update_phase_and_draw_markers(BattleObject *object);

enum { PERIODIC_SOUND_INTERVAL = 0xC, PERIODIC_SOUND = 0x10E, FIELD_BREAK_WINDUP_PHASE = 8 };

/* Battle object phase: wait for Timer2 frames, and every few frames draw the markers again and play a sound. The wait
 * also ends when the owner holds the mirrored A button. */
void periodic_sound_wait(BattleObject *object) {
    bool wait_over = --object->Timer2 == 0;
    if (!wait_over) {
        if (--object->Timer == 0) {
            object->Timer = PERIODIC_SOUND_INTERVAL;
            u32 marker_y = update_phase_and_draw_markers(object);
            play_sound_effect(PERIODIC_SOUND, marker_y); /* the original queues the marker position with it */
        }
        wait_over = (object->RelatedObject1Ptr->AIDataPtr->TimeStopMirrorHeld & 1) != 0;
    }
    if (wait_over) {
        object->ExtraWord7c = object->PhaseInitialized;
        object->CurPhaseAndPhaseInitialized = FIELD_BREAK_WINDUP_PHASE;
    }
}

/* battle_phasePeriodicSoundWait(r5 = battle object) */
Next battle_phasePeriodicSoundWait(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    periodic_sound_wait(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickFieldBreakWindup_80BB42E ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void field_break_attack(BattleObject *attacker, u32 r2);

enum {
    BREAK_WINDUP_FRAMES = 0x10,
    BREAK_ANIM_AT_FRAME = 4,
    BREAK_WINDUP_ANIM = 0xC,   /* animation: field break windup */
    BREAK_SOUND_EFFECT = 0xB4, /* sound effect: field break */
    BREAK_NEXT_DELAY = 0x3C,
    BREAK_NEXT_PHASE = 0xC /* phase: after field break */
};

/* result_value is the last value computed; cmp_a and cmp_b are a pair of compare operands. */

/* Wind-up before a field-breaking attack: switch animation near the end of the countdown,
 * then play the sound, break the field and move the object on to its next phase. */
FieldBreakWindupResult update_field_break_windup(BattleObject *obj, u32 sound_param) {
    FieldBreakWindupResult result;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = BREAK_WINDUP_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    obj->Timer2--;

    if (obj->Timer == BREAK_ANIM_AT_FRAME) {
        obj->CurAnim = BREAK_WINDUP_ANIM;
    }

    u32 timer = obj->Timer;
    obj->Timer = timer - 1;

    if (timer != 0) {
        /* still counting down: the operands are those of the timer decrement */
        result.result_value = timer - 1;
        result.cmp_a = timer;
        result.cmp_b = 1;
        return result;
    }

    play_sound_effect(BREAK_SOUND_EFFECT, sound_param);
    field_break_attack(obj, sound_param);

    obj->Timer = BREAK_NEXT_DELAY;
    obj->CurPhaseAndPhaseInitialized = BREAK_NEXT_PHASE;

    result.result_value = BREAK_NEXT_PHASE;
    result.cmp_a = BREAK_NEXT_PHASE;
    result.cmp_b = 0;
    return result;
}

/* battleObject_tickFieldBreakWindup_80BB42E(r2 = sound parameter, r5 = battle object) */
Next battleObject_tickFieldBreakWindup_80BB42E(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    update_field_break_windup(G(BattleObject, R5), R2);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_decrementAndDespawnObjectOnTimerExpiry ── */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
void teardown_run(u32 kind, u32 slot, u32 entry_r5);
KillResult kill_object_with_dependents(BattleObject *obj);

/* Count down the object's timer. Once it drops below zero, tear down the related
 * actor, put this object into its destroy state and clear the flag byte its
 * ExtraVars points to. */
void decrement_and_despawn_on_expiry(BattleObject *object) {
    s32 timer = object->Timer - 1;
    object->Timer = timer;

    if (timer >= 0) {
        /* Still running. */
        return;
    }

    BattleObject *related = object->RelatedObject1Ptr;
    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(related->NameID);
    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)object);

    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    kill_object_with_dependents(object->RelatedObject1Ptr);

    *object->ExtraBytes60 = 0;
}

/* battle_decrementAndDespawnObjectOnTimerExpiry(r5 = object) */
Next battle_decrementAndDespawnObjectOnTimerExpiry(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    decrement_and_despawn_on_expiry(G(BattleObject, object));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedType14 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_INDEX_battle_spawnLinkedType14 = 0x14, /* type 1 object that this function spawns */
};

/* Register results of battle_spawnLinkedType14. */

/* Spawn battle object type 1, index 0x14, linked to `parent`. panelX, panelY and element are placed on
 * the new object. */
SpawnLinkedType14Result spawn_linked_type14(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                            BattleObject *parent, u32 damage, u8 *extraVars_addr) {
    SpawnedBattleObject spawned = spawn_type1(LINKED_OBJECT_INDEX_battle_spawnLinkedType14, panelY, element, z, params);
    BattleObject *child;
    u8 headerFlags;

    if (spawned.object == NULL) {
        return (SpawnLinkedType14Result){panelX, panelY, element};
    }

    /* the spawner hands the new object over as a u32 address */
    child = spawned.object;

    child->PanelX = panelX;
    child->PanelY = panelY;
    child->Element = element;
    child->DamageAndStaminaDamageCounterDisabler = damage;
    child->RelatedObject1Ptr = parent;
    child->ExtraWord60 = (uintptr_t)extraVars_addr;
    *extraVars_addr = 1;

    /* The child takes on its parent's side, facing and name. */
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    child->NameID = parent->NameID;

    headerFlags = child->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    child->Flags = headerFlags;

    return (SpawnLinkedType14Result){panelX, OBJECT_FLAG_UPDATE_DURING_TIMESTOP, headerFlags};
}

Next battle_spawnLinkedType14(void) {
    u32 parent = R5;
    SpawnLinkedType14Result result = spawn_linked_type14(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(u8, R7));
    R5 = parent; /* the spawn call may leave the new object in r5; keep the caller's */
    RETURN_TO_CALLER();
}

/* ── battleObject_runPhaseAndDrawMarkers_80BB4CE ── */
StepResult_battleObject_runPhaseAndDrawMarkers_80BB4CE step_toward_target(BattleObject *obj, u32 step);
FrontDirection front_direction_of(BattleObject *obj);
void advance_phase_counter(BattleObject *obj);
u32 draw_panel_area_markers(u32 markerParams, u32 markerTimer, BattleObject *object);

enum { AREA_MARKER_PARAMS = 0x49, AREA_MARKER_FRAMES = 12 };

/* PhaseInitialized values (byte offsets into the handler table) */
enum { AREA_STEP_TO_TARGET = 0, AREA_COUNT = 4 };

/* Runs the current phase of an area attack, then marks the panels it threatens. Returns the screen Y position
 * of the last marker. */
u32 update_phase_and_draw_markers(BattleObject *object) {
    switch (object->PhaseInitialized) {
    case AREA_STEP_TO_TARGET:
        step_toward_target(object, front_direction_of(object).facing_multiplier);
        break;
    case AREA_COUNT:
        advance_phase_counter(object);
        break;
    default: /* past the handler table */
        break;
    }
    return draw_panel_area_markers(AREA_MARKER_PARAMS, AREA_MARKER_FRAMES, object);
}

/* battleObject_runPhaseAndDrawMarkers_80BB4CE(r5 = battle object) -> r2 */
Next battleObject_runPhaseAndDrawMarkers_80BB4CE(void) {
    R2 = update_phase_and_draw_markers(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_stepValueTowardTarget_80BB4F8 ── */
/* Battle object phase state entered once a stepped value turns around. */
#define PHASE_AFTER_TURN_AROUND 4

/* Advance the object's stepped value by `step`. Once it has reached the target,
 * back it off by one step instead, mark that it turned around and move on to
 * phase state PHASE_AFTER_TURN_AROUND. */
StepResult_battleObject_runPhaseAndDrawMarkers_80BB4CE step_toward_target(BattleObject *obj, u32 step) {
    u32 position = obj->ExtraWord74;
    u32 target = obj->ExtraWord6c;
    StepResult_battleObject_runPhaseAndDrawMarkers_80BB4CE result;

    if (target == position) {
        /* Backing off is target - step: C is "no borrow", V is signed overflow. */
        u32 stepped_back = target - step;
        bool carry = target >= step;
        bool overflow = (((target ^ step) & (target ^ stepped_back)) >> 31) != 0;

        obj->ExtraWord74 = stepped_back;
        obj->ExtraWord78 = 1;
        obj->PhaseInitialized = PHASE_AFTER_TURN_AROUND;

        result.result_value = PHASE_AFTER_TURN_AROUND;
        result.result_position = position;
        result.nz_value = PHASE_AFTER_TURN_AROUND;
        result.carry = carry;
        result.overflow = overflow;
    } else {
        /* Advancing is position + step: C is the unsigned carry out, V is signed overflow. */
        u32 next = position + step;
        bool carry = next < position;
        bool overflow = (((position ^ next) & (step ^ next)) >> 31) != 0;

        obj->ExtraWord74 = next;

        result.result_value = target;
        result.result_position = next;
        result.nz_value = next;
        result.carry = carry;
        result.overflow = overflow;
    }
    return result;
}

Next battleObject_stepValueTowardTarget_80BB4F8(void) {
    StepResult_battleObject_runPhaseAndDrawMarkers_80BB4CE result = step_toward_target(G(BattleObject, R5), R6);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepCounterUpTo3_80BB514 ── */
/* battleObject_stepCounterUpTo3_80BB514: advances the battle object's phase counter (ExtraVars+0x18). While the counter is below
 * the limit it counts up. Once it reaches the limit it drops back to the restart value, copies
 * ExtraVars+0x10 to +0x14, and clears PhaseInitialized. */

enum {
    PHASE_COUNTER_LIMIT = 3,  /* count at which the phase is finished */
    PHASE_COUNTER_RESTART = 2 /* count to fall back to after finishing */
};

void advance_phase_counter(BattleObject *obj) {
    u32 counter = obj->ExtraWord78;

    if ((s32)counter >= PHASE_COUNTER_LIMIT) {
        /* Phase finished: drop the counter back and clear the initialized flag. */
        obj->ExtraWord74 = obj->ExtraWord70;
        obj->ExtraWord78 = PHASE_COUNTER_RESTART;
        obj->PhaseInitialized = 0;
    } else {
        /* Still in progress: count up. */
        counter += 1;
        obj->ExtraWord78 = counter;
    }
}

Next battleObject_stepCounterUpTo3_80BB514(void) {
    advance_phase_counter(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_fieldBreakAttack ── */
FrontDirection front_direction_of(BattleObject *obj);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
PanelChange break_panel_object_breakPanel_dup2(u32 panel_x, u32 panel_y);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);

typedef struct {
    u32 sound_param;
} call_spawn_t1_0x0_EffectObject_result_battle_fieldBreakAttack;
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline call_spawn_t1_0x0_EffectObject_result_battle_fieldBreakAttack
call_spawn_t1_0x0_EffectObject_battle_fieldBreakAttack(u32 r1, u32 r2, u32 r3, u32 r4) {
    SpawnedBattleObject result = spawn_type4(0, r1, r2, r3, r4);
    return (call_spawn_t1_0x0_EffectObject_result_battle_fieldBreakAttack){result.neighbor_or_slot_mask};
}

enum {
    PANEL_LIST_END = 0x7F,
    BREAK_PATTERN_NORMAL = 4,
    BREAK_PATTERN_ALT = 0x1D,
    FIELD_BREAK_REGION_SETTINGS = 0x0A050601, /* hit settings of each panel's collision region */
    FIELD_BREAK_REGION_KIND = 3,              /* last argument of the region spawn */
    SOUND_FIELD_BREAK = 0x10F,
    FIELD_BREAK_SHAKE_FRAMES = 30
};

/* One entry of a panel offset list, relative to the attack's panel; layout as this function uses it. */
typedef struct {
    s8 column;
    s8 row;
} FieldBreakPanelOffset;

/* Field break attack: for every panel in the attack's offset list, spawn a hit region,
 * break the panel and show an effect on it. Then play the sound and shake the camera.
 * sound_param goes to the sound effect (it keeps the caller's value if the list is empty). */
void field_break_attack(BattleObject *attacker, u32 sound_param) {
    front_direction_of(attacker); /* result is not used */

    u32 pattern = BREAK_PATTERN_NORMAL;
    if (attacker->ExtraWord7c != 0) {
        pattern = BREAK_PATTERN_ALT;
    }

    const FieldBreakPanelOffset *offset = (const FieldBreakPanelOffset *)PanelOffsetListsPointerTable[pattern];

    for (; offset->column != PANEL_LIST_END; offset++) {
        u32 panel_x = offset->column + attacker->ExtraWord74;
        u32 panel_y = offset->row + attacker->ExtraWord78;

        u32 element = attacker->Element;
        u32 damage = attacker->DamageAndStaminaDamageCounterDisabler;
        spawn_dimming_region(panel_x, panel_y, element, 0, FIELD_BREAK_REGION_SETTINGS, attacker, damage,
                             FIELD_BREAK_REGION_KIND);

        break_panel_object_breakPanel_dup2(panel_x, panel_y);

        PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(panel_x, panel_y);
        sound_param = call_spawn_t1_0x0_EffectObject_battle_fieldBreakAttack(coords.x, coords.y, 0, 0).sound_param;
    }

    play_sound_effect(SOUND_FIELD_BREAK, sound_param);
    camera_initShakeEffect(1, FIELD_BREAK_SHAKE_FRAMES);
}

/* battle_fieldBreakAttack(r5 = attacking object, r2); r4, r6 and r7 are preserved */
Next battle_fieldBreakAttack(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    field_break_attack(G(BattleObject, R5), R2);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_drawPanelAreaMarkers ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
void spawn_timed_effect(u32 x, u32 y, u32 z, u32 params, u32 timer);

/* distances between neighbouring markers on screen, in 16.16 fixed point */
enum {
    PANEL_HEIGHT = 0x180000,     /* 24px */
    TWO_PANEL_HEIGHT = 0x300000, /* from the panel above the centre to the one below */
    PANEL_WIDTH = 0x280000,      /* 40px */
    TWO_PANEL_WIDTH = 0x500000   /* from the panel left of the centre to the one right */
};

/* Draw the markers for an object's target panel area: one on the centre panel and one on each
 * of two neighbouring panels.
 * markerParams/markerTimer are handed on unchanged to every marker effect.
 * Returns the screen Y position of the last marker. */
u32 draw_panel_area_markers(u32 markerParams, u32 markerTimer, BattleObject *object) {
    u32 panelColumn = object->ExtraWord74;
    u32 panelRow = object->ExtraWord78;
    PanelPos_object_getCoordinatesForPanels center = panel_to_screen_coords(panelColumn, panelRow);
    u32 x = center.x;
    u32 y = center.y;

    spawn_timed_effect(x, y, 0, markerParams, markerTimer);

    if (object->PhaseInitialized == 0) {
        /* Vertical neighbours: one panel above, then one below the centre. */
        y -= PANEL_HEIGHT;
        spawn_timed_effect(x, y, 0, markerParams, markerTimer);
        y += TWO_PANEL_HEIGHT;
        spawn_timed_effect(x, y, 0, markerParams, markerTimer);
    } else {
        /* Horizontal neighbours: one panel left, then one right of the centre. */
        x -= PANEL_WIDTH;
        spawn_timed_effect(x, y, 0, markerParams, markerTimer);
        x += TWO_PANEL_WIDTH;
        spawn_timed_effect(x, y, 0, markerParams, markerTimer);
    }

    return y;
}

/* battle_drawPanelAreaMarkers(r0, r1 = marker effect parameters and timer, r5 = battle object)
 * -> r2 = Y of the last marker; r4, r5 and r7 are the caller's again. */
Next battle_drawPanelAreaMarkers(void) {
    u32 callerR4 = R4;
    u32 object = R5;
    u32 callerR7 = R7;
    R2 = draw_panel_area_markers(R0, R1, G(BattleObject, object));
    R4 = callerR4;
    R5 = object;
    R7 = callerR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnTimedEffect_80BB5DC ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Spawn a type-4 effect object (effect type 0) and, if one was allocated, set its timer. */
void spawn_timed_effect(u32 x, u32 y, u32 z, u32 params, u32 timer) {
    BattleObject *effect = spawn_effect_object_0(x, y, z, params);

    if (effect != NULL) { /* NULL means no object was allocated */
        effect->Timer = timer;
    }
}

/* battleObject_spawnTimedEffect_80BB5DC(position x, y, z, effect parameters, timer); the position is preserved for the caller. */
Next battleObject_spawnTimedEffect_80BB5DC(void) {
    u32 x = R1, y = R2, z = R3, object = R5;
    spawn_timed_effect(x, y, z, R4, R7);
    R1 = x;
    R2 = y;
    R3 = z;
    R5 = object;
    RETURN_TO_CALLER();
}
