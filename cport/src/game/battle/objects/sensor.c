/*
 * battle/objects/sensor.c
 * The body of the Sensor chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xa6_80DA050 ── */
u32 hp_lantern_init(BattleObject *obj, u32 hit_context, u32 action_arg_2, u32 action_arg_3, u32 action_arg_4);
u32 hp_lantern_frame_update(ObjectHeader *object, u32 hit_context, u32 action_arg_2, u32 action_arg_3,
                            u32 action_arg_4);
void destroy_attack_object(BattleObject *object);

/* HP lantern battle object: run the handler for its current state
 * (init, per-frame update, or cleanup and destroy). Returns the object address
 * the handler leaves for the caller; destroying keeps the one passed in. */
static u32 update_hp_lantern(BattleObject *obj, u32 object_address, u32 hit_context, u32 action_arg_2, u32 action_arg_3,
                             u32 action_arg_4) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        return hp_lantern_init(obj, hit_context, action_arg_2, action_arg_3, action_arg_4);
    case CUR_STATE_UPDATE:
        return hp_lantern_frame_update((ObjectHeader *)obj, hit_context, action_arg_2, action_arg_3, action_arg_4);
    case CUR_STATE_DESTROY:
        destroy_attack_object(obj);
        break;
    default: /* no handler: outside the table */
        break;
    }
    return object_address;
}

/* t3_0xa6_80DA050(r5 = battle object) */
Next t3_0xa6_80DA050(void) {
    R5 = update_hp_lantern(G(BattleObject, R5), R5, R4, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battleObject_cleanupAndDestroy_80DA070 ── */
BattleObject *clean_attack_sub_objects(BattleObject *object);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Tear down an attack object: first clean up the sub-objects its AI spawned,
 * then destroy the object itself. */
void destroy_attack_object(BattleObject *object) {
    BattleObject *cleaned_object = clean_attack_sub_objects(object);

    release_battle_object_object_genericDestroy(cleaned_object);
}

/* battleObject_cleanupAndDestroy_80DA070(r5 = attack object) */
Next battleObject_cleanupAndDestroy_80DA070(void) {
    u32 object = R5;
    destroy_attack_object(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_hpLanternInit_80DA07C ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 present_collision_data(BattleObject *battle_object);
u32 hp_lantern_frame_update(ObjectHeader *object, u32 hit_context, u32 action_arg_2, u32 action_arg_3,
                            u32 action_arg_4);

enum {
    HP_LANTERN_SPRITE_FLAGS = 0x80,
    HP_LANTERN_SPRITE_CATEGORY = 4,
    HP_LANTERN_SPRITE_INDEX = 5,
    HP_LANTERN_ANIM = 0x0A,
    HP_LANTERN_NAME_ID = 0xE4,
    HP_LANTERN_LIFETIME = 0x2D0,
    HP_LANTERN_SELF_COLLISION_TYPE = 0x13,
    HP_LANTERN_TARGET_COLLISION_TYPE = 0x14,
    HP_LANTERN_HIT_MODIFIER = 3
};

/* Set up a newly spawned HP lantern: sprite, panel position, HP and collision,
 * then run its first update frame. The object is freed if no collision data is available.
 * Returns the object the lantern's code is left working on. */
u32 hp_lantern_init(BattleObject *obj, u32 hit_context, u32 action_arg_2, u32 action_arg_3, u32 action_arg_4) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Sprite and animation */
    load_object_sprite_sprite_load(HP_LANTERN_SPRITE_FLAGS, HP_LANTERN_SPRITE_CATEGORY, HP_LANTERN_SPRITE_INDEX,
                                   header);
    set_sprite_shadow_flags(header);
    obj->CurAnimAndCurAnimCopy = HP_LANTERN_ANIM;
    set_sprite_animation_sprite_setAnimation(header, HP_LANTERN_ANIM);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* Place it on its panel */
    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;
    obj->FuturePanelXY = obj->PanelXY;

    /* Stats: Param2 is the HP, Param1 the palette */
    obj->NameID = HP_LANTERN_NAME_ID;
    u32 hp = obj->Param2;
    obj->HP = hp;
    obj->MaxHP = hp;
    obj->Timer = HP_LANTERN_LIFETIME;
    set_sprite_palette(obj->Param1, header);

    /* Per-row value looked up from the panel Y */
    u32 panel_row = obj->PanelY;
    obj->Param3 = dword_80DA104[panel_row];
    obj->ExtraWord78 = 0;

    CollisionAlloc collision = create_collision_data(obj);
    if (collision.data == NULL) {
        /* No free collision slot: give the object back */
        release_battle_object_memory(obj);
        return (uintptr_t)obj;
    }

    u32 frozen_self_flags = HP_LANTERN_TARGET_COLLISION_TYPE;
    setup_collision_data_reporting_frozen_flags(collision.data, obj, obj, HP_LANTERN_SELF_COLLISION_TYPE,
                                                HP_LANTERN_TARGET_COLLISION_TYPE, HP_LANTERN_HIT_MODIFIER,
                                                &frozen_self_flags);
    present_collision_data(obj);

    obj->CurState = CUR_STATE_UPDATE;
    /* The first update frame works on the lantern's own collision data */
    return hp_lantern_frame_update(header, hit_context, action_arg_2, action_arg_3, action_arg_4);
}

Next battleObject_hpLanternInit_80DA07C(void) {
    u32 saved_r7 = R7;
    R5 = hp_lantern_init(G(BattleObject, R5), R4, R9, R11, R12);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_hpLanternFrameUpdate ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void finish_collision_hit_reaction(u32 entry_r4, BattleObject *object);
void count_down_object_timer(BattleObject *object);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);

/* Per-frame update of an HP Lantern battle object: mark it visible, react to hits,
 * tick its timer, run the handler for its current action, then draw it and publish
 * its collision. Returns the object, which the caller sees. */
u32 hp_lantern_frame_update(ObjectHeader *object, u32 hit_context, u32 action_arg_2, u32 action_arg_3,
                            u32 action_arg_4) {
    BattleObject *lantern = (BattleObject *)object;

    object->Flags |= OBJECT_FLAG_VISIBLE;
    clear_final_palette(object);

    finish_collision_hit_reaction(hit_context, lantern);
    count_down_object_timer(lantern);

    /* Run the current action's handler from the lantern's table. The two calls
     * above return no values, so the second and third arguments are zero. */
    dispatch_battle_action(A_off_80DA134, 0, 0, hit_context, lantern, action_arg_2, action_arg_3, action_arg_4);

    update_object_sprite_object_updateSprite(lantern);
    present_collision_data(lantern);

    return (uintptr_t)object;
}

Next battleObject_hpLanternFrameUpdate(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = hp_lantern_frame_update(G(ObjectHeader, R5), R4, R9, R11, R12);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objStartAction8WithSfx ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CHIP_ACTION_TIMER_FRAMES = 10, /* delay loaded into Timer2 */
    CHIP_ACTION_SFX = 0x94,        /* sound played as the action starts */
    CHIP_ACTION = 8                /* battle object action entered here */
};

/* Switch a battle object into action 8 (from its first phase), with a sound effect.
 * sound_param is passed through to the sound engine; returns the flag operands of that call. */
static SoundQueueFlags start_action8_with_sfx(BattleObject *obj, u32 sound_param) {
    obj->Timer2 = CHIP_ACTION_TIMER_FRAMES;
    SoundQueueFlags sound_flags = play_sound_effect(CHIP_ACTION_SFX, sound_param);
    obj->CurAction = CHIP_ACTION;
    obj->CurPhaseAndPhaseInitialized = 0;
    return sound_flags;
}

Next battle_objStartAction8WithSfx(void) {
    SoundQueueFlags flags = start_action8_with_sfx(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseDispatch ── */
u32 battle_time_stop_flag(void);
u32 apply_pending_action_change(BattleObject *object, u32 *status);
u32 set_phase4_timer40(BattleObject *object);
WaitTimerResult_battle_waitTimerThenPhase8 wait_timer_then_phase8(BattleObject *obj);
AnimSwitchResult tick_anim_switch_timer(BattleObject *obj, u32 animTableAddr);
DelayedSpawnResult count_down_and_spawn(BattleObject *self, SpawnLeftovers_battle_delayedElementSpawn *leftovers);
HitInterruptResult handle_hit_interrupt(BattleObject *object, u32 hit_value);

/* CurPhase is a byte offset into the handler table */
enum {
    PHASE_START_TIMER = 0,
    PHASE_WAIT_TIMER_battle_objectPhaseDispatch = 4,
    PHASE_SWITCH_ANIM = 8,
    PHASE_DELAYED_SPAWN = 0xC,
    PHASE_HIT_INTERRUPT = 0x10,
    TIME_STOP_BATTLE_FLAG_battle_objectPhaseDispatch = 4 /* battle flags bit that the time-stop check tests */
};

/* Per-frame update of a battle object: unless time is stopped, apply any pending
 * action change and run the handler for the object's current phase. */
static void dispatch_object_phase(BattleObject *object, u32 panelInitArg, u32 spawnArg) {
    if (battle_time_stop_flag() != 0) {
        return;
    }

    /* the time-stop check leaves the flag bit it tested, which is handed on here */
    u32 status = TIME_STOP_BATTLE_FLAG_battle_objectPhaseDispatch;
    apply_pending_action_change(object, &status);

    u32 phaseOffset = object->CurPhase;
    u32 handler = off_80DA190[phaseOffset / sizeof(*off_80DA190)];

    switch (phaseOffset) {
    case PHASE_START_TIMER:
        set_phase4_timer40(object);
        break;
    case PHASE_WAIT_TIMER_battle_objectPhaseDispatch:
        wait_timer_then_phase8(object);
        break;
    case PHASE_SWITCH_ANIM:
        tick_anim_switch_timer(object, handler);
        break;
    case PHASE_DELAYED_SPAWN: {
        SpawnLeftovers_battle_delayedElementSpawn leftovers = {handler, panelInitArg, spawnArg};
        count_down_and_spawn(object, &leftovers);
        break;
    }
    case PHASE_HIT_INTERRUPT:
        handle_hit_interrupt(object, handler);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* battle_objectPhaseDispatch(r5 = battle object) */
Next battle_objectPhaseDispatch(void) {
    u32 object = R5;
    dispatch_object_phase(G(BattleObject, R5), R2, R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_setPhase4Timer40 ── */
/* Start phase 4 of the object's current action with a 40-frame timer.
 * Writing the halfword also clears PhaseInitialized, so phase 4 runs its setup.
 * Returns the phase value written (the adapter sets the flags from it). */
u32 set_phase4_timer40(BattleObject *object) {
    const u32 timer_frames = 40;
    const u32 phase = 4;

    object->Timer2 = timer_frames;
    object->CurPhaseAndPhaseInitialized = phase;
    return phase;
}

Next battle_setPhase4Timer40(void) {
    set_phase4_timer40(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitTimerThenPhase8 ── */
/* Phase value written when the wait ends: phase 8, not yet initialized */
#define NEXT_PHASE_AFTER_WAIT 8
/* Timer reload for the following phase, in frames */
#define NEXT_PHASE_TIMER 10

/* Count down Timer2; when it expires, reset the animation, reload the timer
 * and move the battle object on to phase 8. */
WaitTimerResult_battle_waitTimerThenPhase8 wait_timer_then_phase8(BattleObject *obj) {
    WaitTimerResult_battle_waitTimerThenPhase8 result;

    result.oldTimer = obj->Timer2;
    result.timerOrPhase = result.oldTimer - 1;
    obj->Timer2 = result.timerOrPhase;

    if (result.timerOrPhase == 0) {
        obj->CurAnim = 0;
        obj->Timer2 = NEXT_PHASE_TIMER;
        result.timerOrPhase = NEXT_PHASE_AFTER_WAIT;
        obj->CurPhaseAndPhaseInitialized = result.timerOrPhase;
    }
    return result;
}

/* Adapter: the battle object comes in as the pointer argument; the result
 * goes back in the output register, with the flags from the countdown. */
Next battle_waitTimerThenPhase8(void) {
    WaitTimerResult_battle_waitTimerThenPhase8 result = wait_timer_then_phase8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimer2AndSwitchAnim_80DA1C6 ── */
enum { ANIM_SWITCH_NEXT_PHASE = 0xC, ANIM_SWITCH_TIMER_FRAMES = 0xE };

/* Count down Timer2 and switch to the variant's animation when it expires.
 * Preserve the incoming table address while the timer is counting down. */
AnimSwitchResult tick_anim_switch_timer(BattleObject *obj, u32 animTableAddr) {
    u32 oldTimer = obj->Timer2;
    u32 timeLeft = oldTimer - 1;
    AnimSwitchResult result = {timeLeft, animTableAddr, oldTimer};

    obj->Timer2 = timeLeft;

    if (timeLeft == 0) {
        const u8 *animTable = dword_80DA1F4;
        u32 variant = obj->Param3;

        obj->CurAnim = animTable[variant];
        obj->Timer2 = ANIM_SWITCH_TIMER_FRAMES;
        /* Enter the next phase and clear PhaseInitialized. */
        obj->CurPhaseAndPhaseInitialized = ANIM_SWITCH_NEXT_PHASE;

        result.value = ANIM_SWITCH_NEXT_PHASE;
        result.animTableAddr = (uintptr_t)animTable;
    }

    return result;
}

Next battleObject_tickTimer2AndSwitchAnim_80DA1C6(void) {
    AnimSwitchResult result = tick_anim_switch_timer(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_delayedElementSpawn ── */
FrontDirection front_direction_of(BattleObject *obj);
SpawnObject9FResult spawn_object_9f(u32 panel_x, u32 panel_y, u32 element, u32 *owner_slot, u32 spawn_r4,
                                    BattleObject *parent, u32 damage);

enum {
    SPAWN_VARIANT_LINK_BIT = 0x100, /* set beside the variant in the spawned object's argument */
};

/* The three values left over by the spawn; they keep their old contents while the timer runs. */

/* Count down Timer2. When it expires, set the animation for this variant (Param3) and spawn
 * object 9F, using the element of this object, on the panel offset from it.
 * The result holds the value left behind and the compare that gives the final carry and overflow. */
DelayedSpawnResult count_down_and_spawn(BattleObject *self, SpawnLeftovers_battle_delayedElementSpawn *leftovers) {
    u32 oldTimer = self->Timer2;
    u32 timer = oldTimer - 1;

    self->Timer2 = timer;
    if (timer != 0) {
        DelayedSpawnResult waiting = {timer, oldTimer, 1};
        return waiting;
    }

    u32 variant = self->Param3;
    self->CurAnim = dword_80DA244[variant];

    /* Target panel: one column in the facing direction, with a per-variant row offset. */
    u32 panelX = front_direction_of(self).facing_multiplier + self->PanelX;
    u32 panelY = self->PanelY;
    u32 param = self->Param3;
    panelY += dword_80DA3E8[param];

    SpawnObject9FResult spawned =
        spawn_object_9f(panelX, panelY, self->Element, &self->ExtraWord60, param | SPAWN_VARIANT_LINK_BIT, self, 0);
    leftovers->out1 = spawned.out1;
    leftovers->out2 = spawned.out2;
    leftovers->out3 = spawned.out3;

    /* Advance to the next phase (this also resets "phase initialized"). */
    self->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_WAIT;

    /* Comparing 0 with 1 leaves carry and overflow clear, as the spawn does. */
    DelayedSpawnResult expired = {BATTLE_OBJ_PHASE_WAIT, 0, 1};
    return expired;
}

/* battle_delayedElementSpawn(r5 = battle object) */
Next battle_delayedElementSpawn(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    SpawnLeftovers_battle_delayedElementSpawn leftovers = {R1, R2, R3};
    DelayedSpawnResult result = count_down_and_spawn(G(BattleObject, R5), &leftovers);
    R0 = result.timer_or_next_phase, R1 = leftovers.out1, R2 = leftovers.out2, R3 = leftovers.out3;
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    SET_FLAGS_CMP(result.cmpLeft, result.cmpRight);
    SET_FLAGS_NZ(result.timer_or_next_phase);
    RETURN_TO_CALLER();
}

/* ── ai_handleHitInterrupt ── */
AttackHitClearResult clear_attack_hit_state8(Rec_clear_attack_hit_state8_attack *attack, u32 hitValue);

enum { CUR_ACTION_HIT_INTERRUPT = 9 };

/* Operand pairs whose addition leaves a given carry and overflow. */
#define ADDEND_CARRY_AND_OVERFLOW 0x80000000u
#define ADDEND_CARRY_ONLY         0xFFFFFFFFu
#define ADDEND_OVERFLOW_ONLY      0x40000000u

/* The AI's extra vars, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x66];
    u8 HitPending; /* a hit is waiting to interrupt */
} HitInterruptAiVars;

/* Choose two numbers whose addition produces the given carry and overflow. */
static void set_carry_overflow_ai_handleHitInterrupt(HitInterruptResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->addend_a = ADDEND_CARRY_AND_OVERFLOW;
        result->addend_b = ADDEND_CARRY_AND_OVERFLOW;
    } else if (carry) {
        result->addend_a = ADDEND_CARRY_ONLY;
        result->addend_b = 1;
    } else if (overflow) {
        result->addend_a = ADDEND_OVERFLOW_ONLY;
        result->addend_b = ADDEND_OVERFLOW_ONLY;
    } else {
        result->addend_a = 0;
        result->addend_b = 0;
    }
}

/* Pack the two values the function leaves behind with its carry and overflow. */
static HitInterruptResult make_result_ai_handleHitInterrupt(u32 value, u32 hit_value, bool carry, bool overflow) {
    HitInterruptResult result = {value, hit_value};
    set_carry_overflow_ai_handleHitInterrupt(&result, carry, overflow);
    return result;
}

/* If a hit is pending on this object, abort its current attack and move it
 * to the hit-interrupt action. The hit value is returned unchanged if there are no AI vars. */
HitInterruptResult handle_hit_interrupt(BattleObject *object, u32 hit_value) {
    HitInterruptAiVars *ai_vars_address = (HitInterruptAiVars *)object->ExtraBytes60;

    /* early exits end on a compare equal: carry set, no overflow */
    if (ai_vars_address == 0) {
        return make_result_ai_handleHitInterrupt((uintptr_t)ai_vars_address, hit_value, true, false);
    }

    HitInterruptAiVars *ai_vars = ai_vars_address;
    u8 hit_pending = ai_vars->HitPending;
    if (hit_pending == 0) {
        return make_result_ai_handleHitInterrupt((uintptr_t)ai_vars_address, hit_pending, true, false);
    }

    AttackHitClearResult cleared = clear_attack_hit_state8((Rec_clear_attack_hit_state8_attack *)ai_vars, hit_pending);
    object->CurAction = CUR_ACTION_HIT_INTERRUPT;
    object->CurPhaseAndPhaseInitialized = 0;

    /* carry and overflow stay as the clear left them: those of 0 - state */
    bool carry = cleared.state == 0;
    bool overflow = ((cleared.state & (0 - cleared.state)) >> 31) != 0;
    return make_result_ai_handleHitInterrupt(0, cleared.hitValue, carry, overflow);
}

Next ai_handleHitInterrupt(void) {
    HitInterruptResult result = handle_hit_interrupt(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_runPhaseStep ── */
u32 battle_time_stop_flag(void);
u32 apply_pending_action_change(BattleObject *object, u32 *status);
void start_front_panel_attack(BattleObject *obj, u32 soundParam);
BattleOverResult set_victory_action_if_battle_over(BattleObject *object);

/* CurPhase values (byte offsets into the handler table) */
enum { FRONT_ATTACK_HIT = 0, FRONT_ATTACK_END = 4 };

/* Runs the current phase, except during time stop and on the frame of a pending change of the action. */
static void run_phase_step(BattleObject *object) {
    if (battle_time_stop_flag() != 0) {
        return;
    }
    u32 status; /* not used */
    if (apply_pending_action_change(object, &status) != 0) {
        return;
    }
    switch (object->CurPhase) {
    case FRONT_ATTACK_HIT:
        start_front_panel_attack(object, 0);
        break;
    case FRONT_ATTACK_END:
        set_victory_action_if_battle_over(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_runPhaseStep(r5 = battle object) */
Next battle_runPhaseStep(void) {
    run_phase_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_hitFrontPanelTargetsPhase_80DA290 ── */
FrontDirection front_direction_of(BattleObject *obj);
HitPanel hit_next_target_on_front_panel(u32 column, u32 row, u32 columnStep, BattleObject *object, u32 rowStep,
                                        u32 *linkSlot);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { SWEEP_TIMER_FRAMES = 0x78, SWEEP_SOUND = 0x9B + 0xFF, SWEEP_NEXT_PHASE = 4 };

/* Start the attack: pick the animation for this variant, hit every target the front-panel search
 * finds, then play the sound and move to the next phase. */
void start_front_panel_attack(BattleObject *obj, u32 soundParam) {
    u32 variant = obj->Param3;
    obj->CurAnim = dword_80DA2D4[variant];

    u32 columnStep = front_direction_of(obj).facing_multiplier;
    u32 rowStep = dword_80DA3E8[obj->Param3];

    /* Each call hits the next target and returns column 0 once the panel is off the field.
     * The panel it returns feeds the next call; the object's link slot advances each time. */
    HitPanel panel = {obj->PanelX, obj->PanelY};
    u32 *linkSlot = &obj->ExtraWord64;
    do {
        panel = hit_next_target_on_front_panel(panel.column, panel.row, columnStep, obj, rowStep, linkSlot);
        linkSlot++;
    } while (panel.column != 0);

    obj->Timer = SWEEP_TIMER_FRAMES;
    play_sound_effect(SWEEP_SOUND, soundParam);

    /* Also resets the phase-initialized byte. */
    obj->CurPhaseAndPhaseInitialized = SWEEP_NEXT_PHASE;
}

/* battleObject_hitFrontPanelTargetsPhase_80DA290(r2 = sound parameter, r5 = battle object).
 * r4, r6 and r7 must come back unchanged, so they are saved and restored. */
Next battleObject_hitFrontPanelTargetsPhase_80DA290(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    start_front_panel_attack(G(BattleObject, R5), R2);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_setVictoryAction ── */
BattleOverResult check_battle_over(void);

/* CurAction value a battle object switches to for its victory state */
#define BATTLE_OBJECT_ACTION_VICTORY 2

/* If the battle-over check gives a nonzero result, move the object to its
 * victory action and restart that action's phase. The returned result is
 * always 0; the other fields are those of the check. */
BattleOverResult set_victory_action_if_battle_over(BattleObject *object) {
    BattleOverResult check = check_battle_over();

    if (check.result != 0) {
        object->CurAction = BATTLE_OBJECT_ACTION_VICTORY;
        /* clears both CurPhase and PhaseInitialized */
        object->CurPhaseAndPhaseInitialized = 0;
    }
    check.result = 0;
    return check;
}

Next battle_setVictoryAction(void) {
    BattleOverResult outcome = set_victory_action_if_battle_over(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_bombObjectUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_object_flags2(BattleObject *object_addr);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_battle_bombObjectUpdate(BattleObject *object_addr) {
    return get_object_flags2(object_addr);
}

void spawn_with_object_attrs(u32 attrs, BattleObject *object);

BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
typedef struct {
    u32 state;
    u32 mask;
} call_battle_objectDestroyBlinkStep_result_battle_bombObjectUpdate;
/* generated wrapper: battle_objectDestroyBlinkStep calls its typed function destroy_blink_step directly (C values, no guest registers) */
static inline call_battle_objectDestroyBlinkStep_result_battle_bombObjectUpdate
call_battle_objectDestroyBlinkStep_battle_bombObjectUpdate(u32 status, BattleObject *object) {
    BlinkResult_battle_objectDestroyBlinkStep result = destroy_blink_step(status, object);
    return (call_battle_objectDestroyBlinkStep_result_battle_bombObjectUpdate){result.state, result.mask};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

u32 blink_object(BattleObject *object);
typedef struct {
    u32 result;
    u32 value;
    bool c;
    bool v;
} call_sub_80DA3EC_result;
/* generated wrapper: battle_objectBlinkTimer_80DA3EC calls its typed function blink_object directly (C values, no guest registers) */
static inline call_sub_80DA3EC_result call_sub_80DA3EC(BattleObject *object) {
    u32 result = blink_object(object);
    return (call_sub_80DA3EC_result){result, 0x02, false, false};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
/* generated wrapper: battle_dispatchDestroyEvents_802EF5C calls its typed function dispatch_destroy_events directly (C values, no guest registers) */
static inline void call_battle_dispatchDestroyEvents_802EF5C_battle_bombObjectUpdate(u32 dispatch_state) {
    dispatch_destroy_events(G(BattleObject, dispatch_state));
}

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_bombObjectUpdate(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

enum {
    BOMB_FLAG_HIT = 0x8000,                             /* ObjectFlags2: the bomb was hit */
    BOMB_FLAG_HIT_NO_BLINK = 0x300000,                  /* ...and is removed without blinking out */
    BOMB_VISIBLE_BIT = 0x02,                            /* object header flag cleared on removal */
    BLINK_STEP_RUNNING = 0,                             /* destroy blink step: still blinking */
    BLINK_STEP_EXPIRED = 1,                             /* destroy blink step: blink timer ran out */
    NO_BLINK_SPAWN_ATTRS_battle_bombObjectUpdate = 0xD, /* spawn attributes when removed without blinking */
    NO_BLINK_EFFECT_RAISE_Z = 0xC0000,
    NO_BLINK_EFFECT_PARAMS = 0x14,
    HIT_EFFECT_RAISE_Z = 0x140000,
    HIT_EFFECT_PARAMS = 0
};

/* Bomb's extra variables, layout as this function uses it */
typedef struct {
    u8 pad_00[0x18];
    u32 FollowupActive; /* non-zero once the bomb has started blinking on its own */
} BombExtraVars;

typedef struct {
    u32 state;       /* 0 while the bomb lives on, CUR_STATE_DESTROY once removed */
    u32 headerBit;   /* header bit used by the last step */
    u32 panelWord;   /* left by releasing the panel, else the sound parameter */
    u32 spawnParams; /* parameters of the last effect, else unchanged */
    bool carry, overflow;
} BombUpdateResult;

/* Spawn an effect at the bomb's position, raised by zOffset */
static void spawn_bomb_effect(BattleObject *bomb, u32 zOffset, u32 params) {
    u32 x = bomb->XCoord;
    u32 y = bomb->YCoord;
    u32 z = bomb->ZCoord;

    spawn_effect_object_0(x, y, z + zOffset, params);
}

/* Take the bomb out of the battle: events, object list, collision and panel reservation */
static BombUpdateResult destroy_bomb(BattleObject *bomb, BombUpdateResult result) {
    u32 listCount, lastEntry;

    call_battle_dispatchDestroyEvents_802EF5C_battle_bombObjectUpdate((uintptr_t)bomb);
    clear_battle_object_list((uintptr_t)bomb, &listCount, &lastEntry);
    call_object_clearCollisionRegion_battle_bombObjectUpdate(bomb);

    u32 panelX = bomb->FuturePanelX;
    u32 panelY = bomb->FuturePanelY;
    RemovePanelReserveResult unreserve = remove_panel_reserve(panelX, panelY, (uintptr_t)bomb);

    bomb->Flags &= ~OBJECT_FLAG_VISIBLE;
    bomb->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    u32 lhs = unreserve.cmp_a;
    u32 rhs = unreserve.cmp_b;
    result.state = CUR_STATE_DESTROY;
    result.headerBit = BOMB_VISIBLE_BIT;
    result.panelWord = unreserve.reserve_flag_or_lookup_address;
    result.carry = lhs >= rhs;
    result.overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
    return result;
}

/* Per-frame update of a thrown bomb */
static BombUpdateResult update_bomb(BattleObject *bomb, u32 soundParam, u32 spawnParams) {
    BombUpdateResult result = {0, 0, soundParam, spawnParams, false, false};
    u32 flags = call_object_getFlag2_battle_bombObjectUpdate(bomb);

    if (flags & BOMB_FLAG_HIT) {
        if (flags & BOMB_FLAG_HIT_NO_BLINK) {
            spawn_with_object_attrs(NO_BLINK_SPAWN_ATTRS_battle_bombObjectUpdate, bomb);
        } else {
            call_battle_objectDestroyBlinkStep_result_battle_bombObjectUpdate blink =
                call_battle_objectDestroyBlinkStep_battle_bombObjectUpdate(flags, bomb);

            if (blink.state == BLINK_STEP_RUNNING) {
                result.headerBit = blink.mask;
                result.carry = true;
                return result;
            }
            if (blink.state != BLINK_STEP_EXPIRED) {
                spawn_bomb_effect(bomb, NO_BLINK_EFFECT_RAISE_Z, NO_BLINK_EFFECT_PARAMS);
                result.spawnParams = NO_BLINK_EFFECT_PARAMS;
            }
        }
        return destroy_bomb(bomb, result);
    }

    BombExtraVars *vars = (BombExtraVars *)bomb->ExtraVars;
    if (vars->FollowupActive == 0) {
        if (bomb->TimerAndTimer2 != 0) {
            /* timer still set: explode with a hit effect */
            play_sound_effect(SOUND_HIT_BOMB_1, soundParam);
            spawn_bomb_effect(bomb, HIT_EFFECT_RAISE_Z, HIT_EFFECT_PARAMS);
            result.spawnParams = HIT_EFFECT_PARAMS;
            return destroy_bomb(bomb, result);
        }
        vars->FollowupActive = 1;
    }

    call_sub_80DA3EC_result followup = call_sub_80DA3EC(bomb);
    if (followup.result == 0) {
        result.headerBit = followup.value;
        result.carry = followup.c;
        result.overflow = followup.v;
        return result;
    }
    return destroy_bomb(bomb, result);
}

/* battle_bombObjectUpdate(r5 = bomb object, r2 = passed on to PlaySoundEffect) */
Next battle_bombObjectUpdate(void) {
    u32 object = R5, saved_r7 = R7;
    BombUpdateResult result = update_bomb(G(BattleObject, object), R2, R4);
    R0 = result.state, R1 = result.headerBit;
    R2 = result.panelWord, R4 = result.spawnParams;
    R5 = object, R7 = saved_r7;
    SET_FLAGS_NZ(result.state);
    cpu.c = result.carry, cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickMoveSubStateWithCleanup_80DA37A ── */
BattleObject *clean_attack_sub_objects(BattleObject *object);
MoveSubStateResult run_move_substate(BattleObject *obj, u32 *collision_data, u32 *object_flags_battle_runMoveSubState);

/* Tick a battle object's move sub-state. When the sub-state is 0 (idle), mark the
 * cleanup flag in ExtraVars and clean up the object's attack sub-objects first. The
 * sub-state handler then always runs. */
static MoveSubStateResult tick_move_sub_state_with_cleanup(BattleObject *object, u32 *collision_data,
                                                           u32 *object_flags) {
    if (object->MoveSubState == 0) {
        object->ExtraWord7c = 1;
        object = clean_attack_sub_objects(object);
    }
    return run_move_substate(object, collision_data, object_flags);
}

/* battleObject_tickMoveSubStateWithCleanup_80DA37A: 080DA37A-080DA390 THUMB, bn6f asm31.s:80184
 * The results are those of the move sub-state handler. Where the handler keeps carry and
 * overflow, they are those of the idle check: carry set, overflow clear. */
Next battleObject_tickMoveSubStateWithCleanup_80DA37A(void) {
    u32 entry_r4 = R4, saved_r5 = R5;
    MoveSubStateResult result = tick_move_sub_state_with_cleanup(G(BattleObject, R5), &R1, &R2);
    cpu.c = result.carry | result.keeps_carry_overflow;
    cpu.v = result.overflow;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnChipEffectObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);

#define CHIP_EFFECT_OBJECT_INDEX 0xA6

enum {
    CHIP_EFFECT_SLOT_TYPE = 1 /* slot type the effect takes in the field's object list */
};

/* Spawn a battle chip's effect object (type 3, #0xA6) on behalf of `user`. The new object takes the
 * given panel, element and damage word, and the user's alliance and facing, and is then registered on
 * the field. */
void spawn_chip_effect_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *user, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(CHIP_EFFECT_OBJECT_INDEX, panelY, element, z, params);
    if (spawned.object == NULL) {
        return;
    }

    BattleObject *effect = spawned.object;

    effect->DamageAndStaminaDamageCounterDisabler = damage;
    effect->PanelX = panelX;
    effect->PanelY = panelY;
    effect->Element = element;

    u16 allianceAndFlip = user->AllianceAndDirectionFlip;
    effect->AllianceAndDirectionFlip = allianceAndFlip;

    effect->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    u32 alliance = allianceAndFlip & 0xFF;
    place_battle_object(spawned.object, alliance, CHIP_EFFECT_SLOT_TYPE);
}

Next battle_spawnChipEffectObject(void) {
    u32 user = R5;
    spawn_chip_effect_object(R0, R1, R2, R3, R4, G(BattleObject, user), R6);
    R5 = user; /* the spawner leaves the new object in r5 */
    RETURN_TO_CALLER();
}

/* ── battle_hitNextTargetOnFrontPanel ── */
LinkedSpawnResult_battle_spawnLinkedObjectA0 spawn_linked_object_a0(u32 panelX, u32 panelY, u32 element, u32 *linkSlot,
                                                                    u32 spawnArg, BattleObject *parent, u32 damageWord);

#define PANEL_COLUMNS_battle_hitNextTargetOnFrontPanel 6
#define PANEL_ROWS_battle_hitNextTargetOnFrontPanel    3

/* Step from (column, row) by the given offset and, if that panel is on the field,
 * spawn the linked hit object there with the attacker's element and damage.
 * A coordinate of 0 or past the last column/row counts as off the field. */
HitPanel hit_next_target_on_front_panel(u32 column, u32 row, u32 columnStep, BattleObject *object, u32 rowStep,
                                        u32 *linkSlot) {
    HitPanel panel;
    panel.column = column + columnStep;
    panel.row = row;

    if (panel.column == 0 || (s32)panel.column > PANEL_COLUMNS_battle_hitNextTargetOnFrontPanel) {
        panel.column = 0;
        return panel;
    }

    panel.row = row + rowStep;
    if (panel.row == 0 || (s32)panel.row > PANEL_ROWS_battle_hitNextTargetOnFrontPanel) {
        panel.column = 0;
        return panel;
    }

    spawn_linked_object_a0(panel.column, panel.row, object->Element, linkSlot, object->Param3, object,
                           object->DamageAndStaminaDamageCounterDisabler);
    return panel;
}

/* battle_hitNextTargetOnFrontPanel(r0 = column, r1 = row, r4 = column step, r5 = battle object,
 * r6 = row step, r7 = link slot for the spawned object) -> r0 = target column (0 if off the field), r1 = target row */
Next battle_hitNextTargetOnFrontPanel(void) {
    u32 columnStep = R4, rowStep = R6, linkSlotAddress = R7;
    HitPanel panel = hit_next_target_on_front_panel(R0, R1, columnStep, G(BattleObject, R5), rowStep, G(u32, R7));
    R0 = panel.column;
    R1 = panel.row;
    R4 = columnStep; /* the spawn may reuse these registers for its own work */
    R6 = rowStep;
    R7 = linkSlotAddress;
    RETURN_TO_CALLER();
}

/* ── battle_objectBlinkTimer_80DA3EC ── */
#define BLINK_TIMER_BIT 0x02 /* timer bit that selects shown/hidden (2 frames each) */
#define BLINK_DURATION  0x14 /* frames */

/* Blink the object for BLINK_DURATION frames, starting the timer on the first call.
 * Returns 1 once the timer has run out, else 0. */
u32 blink_object(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = 1;
        object->Timer = BLINK_DURATION;
    }

    /* show the sprite, then hide it again on the "off" frames */
    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;
    if ((object->Timer & BLINK_TIMER_BIT) == 0) {
        object->Flags = object->Flags & ~OBJECT_FLAG_VISIBLE;
    }

    s32 remaining = object->Timer - 1;
    object->Timer = remaining;
    return remaining <= 0;
}

/* battle_objectBlinkTimer_80DA3EC(r5 = battle object) -> r0 = finished */
Next battle_objectBlinkTimer_80DA3EC(void) {
    R0 = blink_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attackCleanSubObjects ── */
AttackHitClearResult clear_attack_hit_state8(Rec_clear_attack_hit_state8_attack *attack, u32 hitValue);
bool release_object_battle_releaseObject_80D9532(BattleObject *object);

enum {
    SUB_OBJECT_COUNT = 5 /* slots in the attack object's list of sub-objects */
};

/* Clean up an attack's helper objects: clear the hit state if ExtraVars is set,
 * then release every sub-object still listed. Returns the attack object. */
BattleObject *clean_attack_sub_objects(BattleObject *object) {
    if (object->ExtraObject60 != NULL) {
        /* The hit value only matters for a missing object, which is ruled out here */
        clear_attack_hit_state8((Rec_clear_attack_hit_state8_attack *)object->ExtraObject60, 0);
    }

    /* The sub-object pointers are consecutive words starting at this field */
    BattleObject **sub_objects = &object->ExtraObject64;
    for (int i = 0; i < SUB_OBJECT_COUNT; i++) {
        BattleObject *sub_object = sub_objects[i];
        if (sub_object != NULL) {
            release_object_battle_releaseObject_80D9532(sub_object);
        }
    }
    return object;
}

/* ai_attackCleanSubObjects(r5 = attack object) -> r5 */
Next ai_attackCleanSubObjects(void) {
    R5 = (u32)(uintptr_t)clean_attack_sub_objects(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectApplyPendingActionChange ── */
/* The object's extra vars, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    u32 PendingActionChange; /* nonzero while an action change is waiting */
} PendingActionExtraVars;

/* Action the object switches to when a pending change is applied. */
#define PENDING_CHANGE_ACTION 8

/* If an action change is pending on the object, consume it: switch to the new
 * action and restart its phase. Returns the pending word that was read.
 * *status is set to 0 when a change is applied and is otherwise left as it was. */
u32 apply_pending_action_change(BattleObject *object, u32 *status) {
    PendingActionExtraVars *vars = (PendingActionExtraVars *)object->ExtraVars;
    u32 pending = vars->PendingActionChange;

    if (pending != 0) {
        vars->PendingActionChange = 0;
        object->CurAction = PENDING_CHANGE_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
        *status = 0;
    }
    return pending;
}

Next battle_objectApplyPendingActionChange(void) {
    u32 scratch = R1;
    R0 = apply_pending_action_change(G(BattleObject, R5), &scratch);
    RETURN_TO_CALLER();
}
