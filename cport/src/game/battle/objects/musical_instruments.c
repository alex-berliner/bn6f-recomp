/*
 * battle/objects/musical_instruments.c
 * The instruments of Fanfare, Discord, Timpani and Silence.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x78_80D4088 ── */
/* the handlers of off_80D409C (typed functions, called directly) */
u32 init_param_variant_object(BattleObject *obj, u32 collision_data, u32 handler_arg_b, u32 handler_arg_c,
                              u32 handler_arg_d);
u32 tick_battle_object_battle_objectPerFrameTick(u32 collision_data, ObjectHeader *object_addr, ObjectHeader *object,
                                                 u32 handler_arg_b, u32 handler_arg_c, u32 handler_arg_d);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Run one frame of this battle object by its current state.
 * CurState is a byte offset into the table: init, per-frame tick, destroy. */
static void update_battle_object_t3_0x78_80D4088(BattleObject *obj, u32 collision_data, u32 handler_arg_b,
                                                 u32 handler_arg_c, u32 handler_arg_d) {
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE: {
        init_param_variant_object(obj, collision_data, handler_arg_b, handler_arg_c, handler_arg_d);
        break;
    }
    case CUR_STATE_UPDATE:
        tick_battle_object_battle_objectPerFrameTick(collision_data, (ObjectHeader *)obj, (ObjectHeader *)obj,
                                                     handler_arg_b, handler_arg_c, handler_arg_d);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b500) */
        break;
    }
}

/* t3_0x78_80D4088(r5 = battle object) */
Next t3_0x78_80D4088(void) {
    update_battle_object_t3_0x78_80D4088(G(BattleObject, R5), R4, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── object_initParamVariant ── */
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
u32 tick_battle_object_battle_objectPerFrameTick(u32 collision_data, ObjectHeader *object_addr, ObjectHeader *object,
                                                 u32 handler_arg_b, u32 handler_arg_c, u32 handler_arg_d);

enum {
    SPRITE_LOAD_FLAGS_object_initParamVariant = 0x80,
    SPRITE_CATEGORY_object_initParamVariant = 4,
    SPRITE_INDEX_object_initParamVariant = 0xA,
    VARIANT_BASE_NAME_ID = 0xDD, /* name ID of variant 0; Param1 is added to it */
    VARIANT_LIFETIME_FRAMES = 0x960,
    SELF_COLLISION_TYPE_object_initParamVariant = 0x13,
    TARGET_COLLISION_TYPE_object_initParamVariant = 0x14,
    COLLISION_HIT_MODIFIER_object_initParamVariant = 3
};

/* Set up a battle object whose stats depend on its Param1 variant:
 * load and configure its sprite, place it on its panel, fill in name, HP,
 * timer and the variant info pointer, then create collision data.
 * If collision data cannot be allocated, the object is freed; otherwise
 * the object enters its update state and runs its first frame tick.
 * Returns the object address, or what the frame tick returns in its place. */
u32 init_param_variant_object(BattleObject *obj, u32 collision_data, u32 handler_arg_b, u32 handler_arg_c,
                              u32 handler_arg_d) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* Mark the object as initialized. */
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Sprite: load, shadow, animation 0, flip from alliance, position. */
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_object_initParamVariant, SPRITE_CATEGORY_object_initParamVariant,
                                   SPRITE_INDEX_object_initParamVariant, header);
    set_sprite_shadow_flags(header);
    obj->CurAnimAndCurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);
    set_coordinates_from_panels(obj);

    obj->ZCoord = 0;
    obj->FuturePanelXY = obj->PanelXY;

    /* Variant-dependent stats. */
    u32 variant = obj->Param1;
    obj->NameID = VARIANT_BASE_NAME_ID + variant;

    u32 hp = dword_80D4140[variant];
    obj->HP = hp;
    obj->MaxHP = hp;

    obj->Timer = VARIANT_LIFETIME_FRAMES;

    const Rec_byte_80D4078 *variant_info = &byte_80D4078[variant];
    obj->ExtraWord60 = (uintptr_t)variant_info;
    set_sprite_palette(variant_info->unk_02, header);

    /* Collision: without it the object cannot exist. */
    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return (uintptr_t)obj;
    }

    u32 frozen_self_flags = TARGET_COLLISION_TYPE_object_initParamVariant;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, SELF_COLLISION_TYPE_object_initParamVariant,
                                                TARGET_COLLISION_TYPE_object_initParamVariant,
                                                COLLISION_HIT_MODIFIER_object_initParamVariant, &frozen_self_flags);
    present_collision_data(obj);

    obj->CurState = CUR_STATE_UPDATE;
    return tick_battle_object_battle_objectPerFrameTick(collision_data, header, header, handler_arg_b, handler_arg_c,
                                                        handler_arg_d);
}

/* Entry point: initialize the variant object; registers and flags are left as
 * by the final callee (object_freeMemory or battle_objectPerFrameTick). */
Next object_initParamVariant(void) {
    R5 = init_param_variant_object(G(BattleObject, R5), R4, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_objectPerFrameTick ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void finish_collision_hit_reaction(u32 entry_r4, BattleObject *object);
void count_down_object_timer(BattleObject *object);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
u32 present_collision_data(BattleObject *battle_object);

/* One frame of a battle object: upkeep (palette, hit reaction, timers), then
 * its current action handler, then sprite and collision presentation.
 * Returns the object's address. */
u32 tick_battle_object_battle_objectPerFrameTick(u32 collision_data, ObjectHeader *object_addr, ObjectHeader *object,
                                                 u32 handler_arg_b, u32 handler_arg_c, u32 handler_arg_d) {
    /* Header flag bit set on every object that ticks this frame. */
    object->Flags |= OBJECT_FLAG_VISIBLE;

    clear_final_palette(object_addr);

    BattleObject *battle_object = (BattleObject *)object_addr;
    finish_collision_hit_reaction(collision_data, battle_object);
    count_down_object_timer(battle_object);

    /* The handler is picked from the table of per-action routines.
     * The two steps above hand no values on to it. */
    dispatch_battle_action(A_off_80D4170, 0, 0, collision_data, battle_object, handler_arg_b, handler_arg_c,
                           handler_arg_d);

    /* No palette record, frame data or carry/overflow state to carry over. */
    update_object_sprite_frame(battle_object, 0, 0, 0);

    present_collision_data(battle_object);

    return (uintptr_t)object_addr;
}

Next battle_objectPerFrameTick(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_lr = LR;
    R5 = tick_battle_object_battle_objectPerFrameTick(R4, G(ObjectHeader, R5), G(ObjectHeader, R5), R9, R11, R12);
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_enterAction8WithSound_80D4198 ── */
/* Sound effect played when a battle object enters action 8. The ID is not
 * identified yet, so the constant is named by its use, not by what the sound is. */
enum { OBJECT_ACTION_8_START_SOUND = 0x94 };

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Switch the object into action 8: reset its animation, start a 10-frame timer and play the action 8
 * sound effect. sound_param is handed straight to the sound effect player. */
static SoundQueueFlags start_action_8(BattleObject *object, u32 sound_param) {
    /* the original clears the animation twice */
    object->CurAnim = 0;
    object->CurAnim = 0;
    object->Timer2 = BATTLE_OBJ_TIMER2_WAIT_DELAY;

    SoundQueueFlags sound_flags = play_sound_effect(OBJECT_ACTION_8_START_SOUND, sound_param);

    object->CurAction = CUR_ACTION_DELAY_WAIT;
    /* clears both the phase and its "initialized" byte */
    object->CurPhaseAndPhaseInitialized = 0;
    return sound_flags;
}

/* battleObject_enterAction8WithSound_80D4198(battle object, sound_param passed to the sound effect player) */
Next battleObject_enterAction8WithSound_80D4198(void) {
    SoundQueueFlags sound_flags = start_action_8(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_runPhaseDispatcher ── */
u32 battle_time_stop_flag(void);
void start_object_phase_4(BattleObject *object);
u32 wait_timer2_then_set_action9(BattleObject *object);

/* CurPhase values (byte offsets into the handler table) */
enum { ANIM_PHASE_START = 0, ANIM_PHASE_WAIT = 4 };

/* Runs the current phase, except during time stop: start the animation, then wait. */
static void run_phase_dispatcher(BattleObject *object) {
    if (battle_time_stop_flag() != 0) {
        return;
    }
    switch (object->CurPhase) {
    case ANIM_PHASE_START:
        start_object_phase_4(object);
        break;
    case ANIM_PHASE_WAIT:
        wait_timer2_then_set_action9(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* object_runPhaseDispatcher(r5 = battle object) */
Next object_runPhaseDispatcher(void) {
    run_phase_dispatcher(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beginTimedPhaseAnim3_80D41D8 ── */
enum { SUB_80D41D8_ANIM = 3, SUB_80D41D8_FRAMES = 30, SUB_80D41D8_NEXT_PHASE = 4 };

/* Switch the battle object to animation 3, set its secondary timer to 30 frames and advance it to
 * phase 4. The halfword store also clears the "phase initialized" byte, so the new phase runs its
 * setup. */
void start_object_phase_4(BattleObject *object) {
    object->CurAnim = SUB_80D41D8_ANIM;
    object->Timer2 = SUB_80D41D8_FRAMES;
    object->CurPhaseAndPhaseInitialized = SUB_80D41D8_NEXT_PHASE;
}

Next battleObject_beginTimedPhaseAnim3_80D41D8(void) {
    start_object_phase_4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_waitTimer2ThenSetAction9 ── */
/* The action number the object switches to when its second timer runs out. */
#define ACTION_AFTER_TIMER2 9

/* Count down the object's Timer2; when it reaches zero, move on to action 9
 * and restart that action's phase state.
 * Returns the timer value from before the countdown. */
u32 wait_timer2_then_set_action9(BattleObject *object) {
    u32 timer = object->Timer2;

    object->Timer2 = timer - 1;
    if (timer == 1) {
        object->CurAction = ACTION_AFTER_TIMER2;
        /* clears both CurPhase and PhaseInitialized */
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return timer;
}

/* object_waitTimer2ThenSetAction9(battle object) -> new timer, flags of timer - 1 */
Next object_waitTimer2ThenSetAction9(void) {
    u32 old_timer = wait_timer2_then_set_action9(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseUnlessTimeStop_80D41FC ── */
u32 battle_time_stop_flag(void);
u32 start_timed_phase(BattleObject *obj);
void update_periodic_attack(BattleObject *object);
void begin_timed_wait(BattleObject *obj);
void count_down_then_advance_action(BattleObject *obj);

/* CurPhase values (byte offsets into the handler table) */
enum { TIMED_ATTACK_START = 0, TIMED_ATTACK_HIT = 4, TIMED_ATTACK_SET_WAIT = 8, TIMED_ATTACK_WAIT = 0xC };

/* Runs the current phase of a timed attack, except during time stop. */
static void update_object_phase_unless_time_stop(BattleObject *object) {
    if (battle_time_stop_flag() != 0) {
        return;
    }
    switch (object->CurPhase) {
    case TIMED_ATTACK_START:
        start_timed_phase(object);
        break;
    case TIMED_ATTACK_HIT:
        update_periodic_attack(object);
        break;
    case TIMED_ATTACK_SET_WAIT:
        begin_timed_wait(object);
        break;
    case TIMED_ATTACK_WAIT:
        count_down_then_advance_action(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_dispatchPhaseUnlessTimeStop_80D41FC(r5 = battle object) */
Next battleObject_dispatchPhaseUnlessTimeStop_80D41FC(void) {
    update_object_phase_unless_time_stop(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_startTimedPhase_80D4228 ── */
enum {
    SUB_80D4228_ANIM = 4,
    SUB_80D4228_NEXT_PHASE = 4, /* phase 4, with "phase initialized" cleared */
    TICKS_PER_DURATION_UNIT = 2 /* the parameter byte holds half the phase duration */
};

/* Start the object's next phase: switch animation, load the phase timer from the
 * object's parameter data and set two state words.
 * Returns the phase value written. */
u32 start_timed_phase(BattleObject *obj) {
    u8 *params;
    u32 duration;

    obj->CurAnim = SUB_80D4228_ANIM;

    /* the first ExtraVars word points to the parameters; byte 0 is half the duration */
    params = obj->ExtraBytes60;
    duration = *params * TICKS_PER_DURATION_UNIT;
    obj->Timer2 = duration;

    obj->ExtraWord64 = 1;
    obj->ExtraWord68 = 1;

    obj->CurPhaseAndPhaseInitialized = SUB_80D4228_NEXT_PHASE;
    return SUB_80D4228_NEXT_PHASE;
}

/* battleObject_startTimedPhase_80D4228(r5 = battle object) -> r0, flags nz and c */
/* register form: C must be cleared while V stays untouched. SET_FLAGS_NZ leaves C
 * alone, and SET_FLAGS_ADD/CMP also overwrite V, so C is written directly. */
Next battleObject_startTimedPhase_80D4228(void) {
    R0 = start_timed_phase(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    cpu.c = 0; /* doubling a byte never carries */
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimedHitSequence_80D4242 ── */
void grant_alliance_invulnerability(BattleObject *obj);
CollisionRegionResult spawn_collision_region_for_object(BattleObject *object, u32 damage, u32 region_colors);
void spawn_collision_hit_region(BattleObject *object);
CollisionRegionResult spawn_panel_collision_region(BattleObject *object, u32 damage, u32 region_colors);
BattleOverResult check_battle_over(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Param1: the kind of the attack */
enum { TIMED_HIT_INVULNERABILITY = 0, TIMED_HIT_OWN_PANEL = 1, TIMED_HIT_REGION = 2, TIMED_HIT_PANELS = 3 };
enum { TIMED_HIT_END_PHASE = 8 };

/* The parameters that ExtraWord60 points to: intervals in frames */
typedef struct {
    u8 unk_00;
    u8 spawn_interval;
    u8 unk_02;
    u8 sound_interval;
} TimedHitParams;

/* Damage and colours of the regions */
enum {
    OWN_PANEL_HIT_DAMAGE = 0,
    OWN_PANEL_HIT_COLORS = 0x2300,
    PANELS_HIT_DAMAGE = 0,
    PANELS_HIT_COLORS = 0x3300,
};

/* The sound of each kind (0x080D42A8) */
static const u16 timed_hit_sounds[] = {0xA8, 0xA9, 0xAA, 0xAB};

static void spawn_timed_hit(BattleObject *object) {
    switch (object->Param1) {
    case TIMED_HIT_INVULNERABILITY:
        grant_alliance_invulnerability(object);
        break;
    case TIMED_HIT_OWN_PANEL:
        spawn_collision_region_for_object(object, OWN_PANEL_HIT_DAMAGE, OWN_PANEL_HIT_COLORS);
        break;
    case TIMED_HIT_REGION:
        spawn_collision_hit_region(object);
        break;
    case TIMED_HIT_PANELS:
        spawn_panel_collision_region(object, PANELS_HIT_DAMAGE, PANELS_HIT_COLORS);
        break;
    default: /* past the handler table */
        break;
    }
}

/* One frame of a periodic attack: play its sound and spawn its hit at their own intervals. It ends with its
 * lifetime (Timer2) or with the battle. */
void update_periodic_attack(BattleObject *object) {
    if (check_battle_over().result == 0) {
        const TimedHitParams *params = (const TimedHitParams *)object->CollisionRefreshParams;
        if (--object->ExtraWord68 == 0) {
            object->ExtraWord68 = params->sound_interval;
            play_sound_effect(timed_hit_sounds[object->Param1], 0);
        }
        if (--object->ExtraWord64 == 0) {
            object->ExtraWord64 = params->spawn_interval;
            spawn_timed_hit(object);
        }
        if (--object->Timer2 != 0) {
            return;
        }
    }
    object->CurPhaseAndPhaseInitialized = TIMED_HIT_END_PHASE;
}

/* battleObject_tickTimedHitSequence_80D4242(r5 = battle object) */
Next battleObject_tickTimedHitSequence_80D4242(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_periodic_attack(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_setTimerFromParamTable_80D42B0 ── */
/* Phase entered once the timer has been set; stored together with a cleared
 * "phase initialized" byte. */
#define PHASE_TIMED_WAIT 0x0C

/* Reset the object to animation 0, pick its wait duration from the table indexed by Param1, and switch
 * it to the timed phase. */
void begin_timed_wait(BattleObject *obj) {
    obj->CurAnim = 0;

    u8 variant = obj->Param1;
    /* Wait duration table in ROM, indexed by Param1 */
    obj->Timer2 = dword_80D42C8[variant];

    obj->CurPhaseAndPhaseInitialized = PHASE_TIMED_WAIT;
}

Next battleObject_setTimerFromParamTable_80D42B0(void) {
    begin_timed_wait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitBattleOverThenAdvanceAction ── */
BattleOverResult check_battle_over(void);

enum { ACTION_AFTER_BATTLE_WAIT = 8 };

/* While the battle is not over, count down the object's Timer2. When it reaches zero, start the next action. */
void count_down_then_advance_action(BattleObject *obj) {
    if (check_battle_over().result != 0) {
        return;
    }
    obj->Timer2--;
    if (obj->Timer2 == 0) {
        obj->CurAction = ACTION_AFTER_BATTLE_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_waitBattleOverThenAdvanceAction(r5 = battle object) */
Next battle_waitBattleOverThenAdvanceAction(void) {
    count_down_then_advance_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runDestroyStep_80D42E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_object_flags2(BattleObject *object_addr);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_sub_80D42E8(BattleObject *object_addr) {
    return get_object_flags2(object_addr);
}

void spawn_with_object_attrs(u32 attrs, BattleObject *object);

BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
typedef struct {
    u32 state;
    u32 mask;
} call_battle_objectDestroyBlinkStep_result_sub_80D42E8;
/* generated wrapper: battle_objectDestroyBlinkStep calls its typed function destroy_blink_step directly (C values, no guest registers) */
static inline call_battle_objectDestroyBlinkStep_result_sub_80D42E8 call_battle_objectDestroyBlinkStep_sub_80D42E8(
    u32 status, BattleObject *object) {
    BlinkResult_battle_objectDestroyBlinkStep result = destroy_blink_step(status, object);
    return (call_battle_objectDestroyBlinkStep_result_sub_80D42E8){result.state, result.mask};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: spawn_t1_0x0_EffectObject calls its typed function spawn_effect_object_0 directly (C values, no guest registers) */
static inline void call_spawn_t1_0x0_EffectObject_sub_80D42E8(u32 x, u32 y, u32 z, u32 params) {
    spawn_effect_object_0(x, y, z, params);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80D42E8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
/* generated wrapper: battle_dispatchDestroyEvents_802EF5C calls its typed function dispatch_destroy_events directly (C values, no guest registers) */
static inline void call_battle_dispatchDestroyEvents_802EF5C_sub_80D42E8(u32 dispatch_state) {
    dispatch_destroy_events(G(BattleObject, dispatch_state));
}

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
/* generated wrapper: clearEntryOfBattleStateBattleObjectList_800F656 calls its typed function clear_battle_object_list directly (C values, no guest registers) */
static inline void call_clearEntryOfBattleStateBattleObjectList_800F656_sub_80D42E8(u32 object) {
    u32 count;
    u32 lastEntry;
    clear_battle_object_list(object, &count, &lastEntry);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_80D42E8(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
typedef struct {
    bool c;
    bool v;
} call_object_removePanelReserve_result_sub_80D42E8;
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline call_object_removePanelReserve_result_sub_80D42E8 call_object_removePanelReserve_sub_80D42E8(
    u32 gridX, u32 gridY, u32 reserver) {
    RemovePanelReserveResult result = remove_panel_reserve(gridX, gridY, reserver);
    return (call_object_removePanelReserve_result_sub_80D42E8){
        (u32)result.cmp_a >= (u32)result.cmp_b,
        ((((u32)result.cmp_a ^ (u32)result.cmp_b) & ((u32)result.cmp_a ^ ((u32)result.cmp_a - (u32)result.cmp_b))) >>
         31) != 0};
}

enum {
    FLAG2_BLINK_OR_ATTRS = 0x8000,                               /* set: no plain bomb explosion on destruction */
    FLAG2_SPAWN_FROM_OBJECT = 0x300000,                          /* set: effect built from the object itself */
    BLINK_STILL_RUNNING_battleObject_runDestroyStep_80D42E8 = 0, /* blink step: the object is still blinking */
    BLINK_TIMER_EXPIRED = 1,                                     /* blink step: the blink animation has just ended */
    EXPLOSION_Z_OFFSET_battleObject_runDestroyStep_80D42E8 = 0x14
                                                             << 16, /* height of the bomb explosion above the object */
    EXPLOSION_EFFECT_battleObject_runDestroyStep_80D42E8 = 0,       /* effect parameters of the bomb explosion */
    NO_BLINK_Z_OFFSET = 0xC << 16, /* height of the effect for an object that does not blink */
    NO_BLINK_EFFECT_battleObject_runDestroyStep_80D42E8 =
        0x14,              /* effect parameters for an object that does not blink */
    OBJECT_SPAWN_ATTRS = 7 /* base spawn parameters of the effect built from the object */
};

/* Spawn an effect object at the object's position, raised or lowered by z_offset. */
static void spawn_effect_at_object_sub_80D42E8(BattleObject *object, u32 z_offset, u32 effect) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;
    call_spawn_t1_0x0_EffectObject_sub_80D42E8(x, y, z + z_offset, effect);
}

/* One step of destroying a battle object: show its destruction effect, then
 * remove it from the battle. While the blink animation is still running,
 * nothing else happens. */
static void destroy_object_step_sub_80D42E8(BattleObject *object, u32 sound_param) {
    u32 flags2 = call_object_getFlag2_sub_80D42E8(object);

    if (!(flags2 & FLAG2_BLINK_OR_ATTRS)) {
        /* Plain explosion */
        call_PlaySoundEffect_sub_80D42E8(SOUND_HIT_BOMB_1, sound_param);
        spawn_effect_at_object_sub_80D42E8(object, EXPLOSION_Z_OFFSET_battleObject_runDestroyStep_80D42E8,
                                           EXPLOSION_EFFECT_battleObject_runDestroyStep_80D42E8);
    } else if (flags2 & FLAG2_SPAWN_FROM_OBJECT) {
        spawn_with_object_attrs(OBJECT_SPAWN_ATTRS, object);
    } else {
        call_battle_objectDestroyBlinkStep_result_sub_80D42E8 blink =
            call_battle_objectDestroyBlinkStep_sub_80D42E8(flags2, object);
        if (blink.state == BLINK_STILL_RUNNING_battleObject_runDestroyStep_80D42E8) {
            return;
        }
        if (blink.state != BLINK_TIMER_EXPIRED) {
            spawn_effect_at_object_sub_80D42E8(object, NO_BLINK_Z_OFFSET,
                                               NO_BLINK_EFFECT_battleObject_runDestroyStep_80D42E8);
        }
    }

    /* Remove the object from the battle */
    call_battle_dispatchDestroyEvents_802EF5C_sub_80D42E8((uintptr_t)object);
    call_clearEntryOfBattleStateBattleObjectList_800F656_sub_80D42E8((uintptr_t)object);
    call_object_clearCollisionRegion_sub_80D42E8(object);

    u32 panel_x = object->FuturePanelX;
    u32 panel_y = object->FuturePanelY;
    call_object_removePanelReserve_sub_80D42E8(panel_x, panel_y, (uintptr_t)object);

    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_runDestroyStep_80D42E8(r5 = battle object, r2 = passed on to the sound effect) */
Next battleObject_runDestroyStep_80D42E8(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    destroy_object_step_sub_80D42E8(G(BattleObject, R5), R2);
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_grantAllianceInvulnerability ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames);

enum {
    ACTORS_PER_ALLIANCE_battle_grantAllianceInvulnerability = 4,
    NAVI_STAT_TRANSFORMATION = 0x2C,
    TRANSFORMATION_EXEMPT_FIRST = 0x17,
    TRANSFORMATION_EXEMPT_SECOND = 0x18,
    GRANTED_INVULNERABLE_FRAMES = 4
};

/* BattleState layout as this function uses it: one row of living actors per alliance. */
typedef struct {
    u8 pad_00[oBattleState_AliveBattleActors];
    BattleObject *AliveBattleActors[][ACTORS_PER_ALLIANCE_battle_grantAllianceInvulnerability];
} BattleActorTable;

/* Give every living actor on this object's alliance a few frames of invulnerability,
 * except navis in either of the two exempt transformations. */
void grant_alliance_invulnerability(BattleObject *obj) {
    u32 alliance = obj->Alliance;
    BattleActorTable *table = (BattleActorTable *)eToolkit.BattleStatePtr;
    BattleObject **actor_row = table->AliveBattleActors[alliance];

    for (s32 i = 0; i < ACTORS_PER_ALLIANCE_battle_grantAllianceInvulnerability; i++) {
        BattleObject *actor = actor_row[i];
        if (actor == NULL) {
            continue;
        }

        u8 transformation = get_alliance_navi_stats_byte(actor, NAVI_STAT_TRANSFORMATION);
        if (transformation == TRANSFORMATION_EXEMPT_FIRST || transformation == TRANSFORMATION_EXEMPT_SECOND) {
            continue;
        }

        set_invulnerable_time_object_setInvulnerableTime(actor, GRANTED_INVULNERABLE_FRAMES);
    }
}

/* battle_grantAllianceInvulnerability(r5 = battle object) */
Next battle_grantAllianceInvulnerability(void) {
    u32 battle_object = R5;
    u32 saved_r6 = R6;
    grant_alliance_invulnerability(G(BattleObject, battle_object));
    R5 = battle_object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnCollisionAtOwnPanel_80D4392 ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    OWN_PANEL_REGION_ELEMENT = 5,      /* element argument of the region spawned here */
    OWN_PANEL_REGION_PARAM_A = 0,      /* first extra value the spawn stores in the region */
    OWN_PANEL_REGION_PARAM_B = 0x2300, /* second extra value the spawn stores in the region */
};

/* Spawn the collision region for a battle object: the region's table entry depends
 * on the object's alliance, and it is placed at the object's panel position.
 * The object also serves as the template for the spawned region. */
CollisionRegionResult spawn_collision_region_for_object(BattleObject *object, u32 damage, u32 region_colors) {
    u32 alliance = object->Alliance;
    u32 region_entry = byte_80D43B8[alliance];
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;

    return spawn_collision_region_impl(panel_x, panel_y, OWN_PANEL_REGION_ELEMENT, 0, region_entry, object, damage,
                                       region_colors);
}

/* battleObject_spawnCollisionAtOwnPanel_80D4392(r5 = battle object, lr) -> spawns the region; passes on what the spawn leaves.
 * The spawn still reads its two extra values from registers, so they are loaded here. */
Next battleObject_spawnCollisionAtOwnPanel_80D4392(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    R6 = OWN_PANEL_REGION_PARAM_A, R7 = OWN_PANEL_REGION_PARAM_B;
    CollisionRegionResult res = spawn_collision_region_for_object(G(BattleObject, R5), R6, R7);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnCollisionHitRegion ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);

enum {
    HIT_REGION_ELEMENT = 5,
    HIT_REGION_UNUSED_ARG = 0,
    HIT_REGION_PACKED_ARGS = 0x3205FF83,
    HIT_REGION_NO_DAMAGE = 0,
    HIT_REGION_COLORS = 0x4300,

    HIT_SHAKE_MAGNITUDE = 2,
    HIT_SHAKE_DURATION = 4
};

/* Spawn a collision region on the panel the battle object stands on, then shake the camera. */
void spawn_collision_hit_region(BattleObject *object) {
    spawn_collision_region_impl(object->PanelX, object->PanelY, HIT_REGION_ELEMENT, HIT_REGION_UNUSED_ARG,
                                HIT_REGION_PACKED_ARGS, object, HIT_REGION_NO_DAMAGE, HIT_REGION_COLORS);
    camera_initShakeEffect(HIT_SHAKE_MAGNITUDE, HIT_SHAKE_DURATION);
}

/* battle_spawnCollisionHitRegion: the battle object is the argument in the object slot */
Next battle_spawnCollisionHitRegion(void) {
    spawn_collision_hit_region(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelCollisionRegion ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* battle_spawnPanelCollisionRegion: 080D43E8-080D4408 THUMB, bn6f asm31.s:66453
 * Spawns a collision region over the battle object's current panel, with a
 * fixed element, color bytes, damage and hit parameters; the object is the
 * region's template. */

enum {
    PANEL_REGION_ELEMENT = 5,
    PANEL_REGION_COLOR_BYTES = 0x3205FF80,
    PANEL_REGION_DAMAGE = 0,
    PANEL_REGION_HIT_PARAMS = 0x3300
};

CollisionRegionResult spawn_panel_collision_region(BattleObject *object, u32 damage, u32 region_colors) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;

    return spawn_collision_region_impl(panel_x, panel_y, PANEL_REGION_ELEMENT, 0, PANEL_REGION_COLOR_BYTES, object,
                                       damage, region_colors);
}

Next battle_spawnPanelCollisionRegion(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, return_address = LR;
    /* the spawn also takes the color bytes, damage and hit parameters in registers */
    R4 = PANEL_REGION_COLOR_BYTES, R6 = PANEL_REGION_DAMAGE, R7 = PANEL_REGION_HIT_PARAMS;
    CollisionRegionResult spawn = spawn_panel_collision_region(G(BattleObject, R5), R6, R7);
    R1 = spawn.panel_x, R2 = spawn.panel_y, R3 = spawn.element;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_spawnFieldObject78 ── */
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);
typedef struct {
    u32 address;
    u32 displaced_object;
    u32 spare_value;
} call_setFieldBattleObject_800F614_result_battle_spawnFieldObject78;
/* generated wrapper: setFieldBattleObject_800F614 calls its typed function place_battle_object directly (C values, no guest registers) */
static inline call_setFieldBattleObject_800F614_result_battle_spawnFieldObject78
call_setFieldBattleObject_800F614_battle_spawnFieldObject78(u32 new_object, u32 alliance, u32 type) {
    struct BattleSlotResult result = place_battle_object(G(BattleObject, new_object), alliance, type);
    return (call_setFieldBattleObject_800F614_result_battle_spawnFieldObject78){result.address, result.displaced_object,
                                                                                result.spare_value};
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { FIELD_OBJECT_78_INDEX = 0x78, FIELD_OBJECT_SLOT_TYPE = 1 };

/* Spawn type-3 battle object #0x78 on a panel, give it the parent's alliance and facing, and register
 * it as a field object for that alliance. Returns the parent. */
BattleObject *spawn_field_object_78(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(FIELD_OBJECT_78_INDEX, panelY, spawnY, spawnZ, spawnParams);
    if (spawned.object == NULL) {
        return parent;
    }

    /* SpawnedBattleObject declares the new object's address as a number */
    BattleObject *object = spawned.object;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->PanelX = panelX;
    object->PanelY = panelY;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;
    (object)->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    u32 alliance = allianceAndFlip & 0xFF;
    call_setFieldBattleObject_800F614_battle_spawnFieldObject78((uintptr_t)spawned.object, alliance,
                                                                FIELD_OBJECT_SLOT_TYPE);

    return parent;
}

Next battle_spawnFieldObject78(void) {
    BattleObject *result = spawn_field_object_78(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = (u32)(uintptr_t)result;
    RETURN_TO_CALLER();
}
