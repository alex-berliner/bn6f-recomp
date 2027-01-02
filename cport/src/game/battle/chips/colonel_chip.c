/*
 * battle/chips/colonel_chip.c
 * The Colonel chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x1_80B8210 ── */
/* the handlers of off_80B8220 (typed functions, called directly) */
void init_sprite_and_spawn(BattleObject *obj);
void update_object_battleObject_runActionAndSprite_80B829C(BattleObject *object, u32 spawn_arg2, u32 spawn_arg3);
void clear_link_flag_and_free_object(BattleObject *object);
/* Run the battle object's current state: init sprite and spawn, battleObject_runActionAndSprite_80B829C,
 * or battleObject_clearLinkFlagAndFree_80B843C. CurState is a byte offset into the handler table. */
static void run_object_state(BattleObject *object, u32 spawn_arg2, u32 spawn_arg3) {
    u32 stateOffset = object->CurState;

    switch (stateOffset) {
    case CUR_STATE_INITIALIZE:
        init_sprite_and_spawn(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_battleObject_runActionAndSprite_80B829C(object, spawn_arg2, spawn_arg3);
        break;
    case CUR_STATE_DESTROY:
        clear_link_flag_and_free_object(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x080b8220) */
        break;
    }
}

/* t1_0x1_80B8210(r5 = battle object); outputs are whatever the state handler leaves */
Next t1_0x1_80B8210(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    run_object_state(G(BattleObject, R5), R2, R3);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_objInitSpriteAndSpawn ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent);

enum {
    OBJECT_SPRITE_CATEGORY_battle_objInitSpriteAndSpawn = 8,
    OBJECT_SPRITE_INDEX_battle_objInitSpriteAndSpawn = 0x12,
    OBJECT_SPRITE_LOAD_FLAGS_battle_objInitSpriteAndSpawn = 0x80,
    OBJECT_COLOR_SHADER = 0x7FFF,
    COMPANION_SECOND_EXTRA_VAR = 0xFF,
    COMPANION_SPAWN_PARAMS = 0x0D011208
};

/* Set up the sprite of a newly created battle object, spawn its companion type-1 object and
 * move the object to its update state. The three caller values are only handed on to the
 * temporary sprite decompression. */
void init_sprite_and_spawn(BattleObject *obj) {
    /* Load the sprite with its shadow and start on its first animation */
    sprite_decompress_temp(OBJECT_SPRITE_CATEGORY_battle_objInitSpriteAndSpawn,
                           OBJECT_SPRITE_INDEX_battle_objInitSpriteAndSpawn);
    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battle_objInitSpriteAndSpawn,
                                   OBJECT_SPRITE_CATEGORY_battle_objInitSpriteAndSpawn,
                                   OBJECT_SPRITE_INDEX_battle_objInitSpriteAndSpawn, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);

    /* Place it on the ground of its panel, with the matching facing */
    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* Palette is chosen by the object's first parameter */
    u32 palette = byte_80B8294[obj->Param1];
    set_sprite_palette(palette, (ObjectHeader *)obj);
    set_color_shader(OBJECT_COLOR_SHADER, (ObjectHeader *)obj);

    /* The companion's X argument is the palette table address, left over from the lookup */
    ChildSpawn companion = spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(
        A_byte_80B8294, 0, COMPANION_SECOND_EXTRA_VAR, COMPANION_SPAWN_PARAMS, obj);
    obj->ExtraWord60 = (uintptr_t)companion.object;

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battle_objInitSpriteAndSpawn(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    init_sprite_and_spawn(G(BattleObject, R5));
    R4 = saved_r4; /* the spawn code changes it */
    R5 = object;   /* likewise */
    RETURN_TO_CALLER();
}

/* ── battleObject_runActionAndSprite_80B829C ── */
/* the handlers of off_80B82B4 (typed functions, called directly) */
void dispatch_object_phase_object_dispatchPhase(BattleObject *object, u32 sound_param);
void run_attack_phase(BattleObject *obj, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object_address,
                      u32 *link_slot_address, u32 caller_spawn_params, u32 caller_link_slot);
void update_departing_object(BattleObject *object);
/* the sprite and shader updates that follow the handler */
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);
void apply_timer_gray_shader(BattleObject *object, ObjectHeader *object_addr);

/* Selectors of off_80B82B4 (a byte offset; the ROM words, in order: 0x080b82c5, 0x080b8377, 0x080b8407). */
enum {
    RUN_OBJECT_DISPATCH_PHASE = 0,
    RUN_BATTLE_OBJECT_DISPATCH_CUR_PHASE_HANDLER_80B8376 = 4,
    RUN_SUB_80B8406 = 8,
};

/* Per-frame update of a battle object: run its current action, then update its sprite
 * (respecting timestop) and finish with the gray shader driven by the object's effect timer. */
void update_object_battleObject_runActionAndSprite_80B829C(BattleObject *object, u32 spawn_arg2, u32 spawn_arg3) {
    /* CurAction is already a byte offset into the table of word-sized handlers:
     * object_dispatchPhase, battleObject_dispatchCurPhaseHandler_80B8376, sub_80B8406. */
    u32 action = object->CurAction;

    switch (action) {
    case RUN_OBJECT_DISPATCH_PHASE:
        dispatch_object_phase_object_dispatchPhase(object, 0);
        break;
    case RUN_BATTLE_OBJECT_DISPATCH_CUR_PHASE_HANDLER_80B8376:
        run_attack_phase(object, spawn_arg2, spawn_arg3, object, (u32 *)&object->RelatedObject1Ptr, 0, 0);
        break;
    case RUN_SUB_80B8406:
        update_departing_object(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x080b82b4) */
        break;
    }

    /* The sprite update's outcome is not used here. */
    advance_sprite_timestop((ObjectHeader *)object, (ObjectHeader *)object, object, spawn_arg2, spawn_arg3, false,
                            false);
    apply_timer_gray_shader(object, (ObjectHeader *)object);
}

/* battleObject_runActionAndSprite_80B829C(r5 = battle object) */
Next battleObject_runActionAndSprite_80B829C(void) {
    u32 object = R5, saved_r4 = R4, saved_r7 = R7;
    update_object_battleObject_runActionAndSprite_80B829C(G(BattleObject, object), R2, R3);
    R5 = object;
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_dispatchPhase ── */
/* the handlers of off_80B82D8 (typed functions, called directly) */
void blink_out_phase(BattleObject *obj, u32 sound_param);
void wait_then_choose_action_by_panel(BattleObject *obj);
/* Selectors of off_80B82D8 (a byte offset; the ROM words, in order: 0x080b82e1, 0x080b8339). */
enum {
    RUN_BATTLE_BLINK_OUT_PHASE = 0,
    RUN_OBJECT_WAIT_THEN_CHOOSE_ACTION_BY_PANEL_80B8338 = 4,
};

/* Run the handler for the battle object's current phase.
 * CurPhase is a byte offset into the handler table:
 * 0 = battle_blinkOutPhase, 4 = object_waitThenChooseActionByPanel_80B8338. */
void dispatch_object_phase_object_dispatchPhase(BattleObject *object, u32 sound_param) {
    u8 phase = object->CurPhase;

    switch (phase) {
    case RUN_BATTLE_BLINK_OUT_PHASE:
        blink_out_phase(object, sound_param);
        break;
    case RUN_OBJECT_WAIT_THEN_CHOOSE_ACTION_BY_PANEL_80B8338:
        wait_then_choose_action_by_panel(object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* object_dispatchPhase(r5 = battle object); outputs are those of the phase handler */
Next object_dispatchPhase(void) {
    dispatch_object_phase_object_dispatchPhase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_blinkOutPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_blinkOutPhase;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_blinkOutPhase call_PlaySoundEffect_battle_blinkOutPhase(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_blinkOutPhase){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum { BLINK_COUNTDOWN_START = 0x1F, BLINK_COUNTDOWN_STEP = 2, BLINK_SOUND = 0x94, BLINK_NEXT_PHASE = 4 };

/* Battle object phase: flicker the sprite every other frame while a countdown runs,
 * then leave it visible and move on to the next phase. */
void blink_out_phase(BattleObject *obj, u32 sound_param) {
    u32 countdown;

    if (obj->PhaseInitialized == 0) {
        /* First frame: show the sprite, start the countdown and play the sound. */
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->WobbleOrEffectTimer = BLINK_COUNTDOWN_START;

        call_PlaySoundEffect_battle_blinkOutPhase(BLINK_SOUND, sound_param);

        obj->Timer = 0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    /* Visible on even frames, hidden on odd frames. */
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    if (++obj->Timer & 1) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    countdown = obj->WobbleOrEffectTimer;
    obj->WobbleOrEffectTimer = countdown - BLINK_COUNTDOWN_STEP;
    if (countdown > BLINK_COUNTDOWN_STEP) {
        return;
    }

    /* Countdown over: leave the sprite visible and advance the phase. */
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->WobbleOrEffectTimer = 0;
    obj->CurPhaseAndPhaseInitialized = BLINK_NEXT_PHASE;
}

Next battle_blinkOutPhase(void) {
    blink_out_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_waitThenChooseActionByPanel_80B8338 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_waitThenChooseActionByPanel_80B8338(u32 object, u32 aux,
                                                                                              u32 wanted_set,
                                                                                              u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum {
    CHOOSE_WAIT_FRAMES = 30,
    CHOOSE_PANEL_REQUIRED_FLAGS = 0x10,
    CHOOSE_PANEL_FORBIDDEN_FLAGS = 0,
    CHOOSE_ACTION_PANEL_MATCHES = 4,
    CHOOSE_ACTION_PANEL_DIFFERS = 8
};

/* Wait 30 frames, then pick the battle object's next action based on the panel it stands on. */
void wait_then_choose_action_by_panel(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = CHOOSE_WAIT_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return;
    }

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    bool panel_matches = call_object_checkPanelParameters_object_waitThenChooseActionByPanel_80B8338(
                             panel_x, panel_y, CHOOSE_PANEL_REQUIRED_FLAGS, CHOOSE_PANEL_FORBIDDEN_FLAGS) != 0;

    obj->CurAction = panel_matches ? CHOOSE_ACTION_PANEL_MATCHES : CHOOSE_ACTION_PANEL_DIFFERS;
    /* restart the phase state for the new action */
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* object_waitThenChooseActionByPanel_80B8338(r5 = battle object) */
Next object_waitThenChooseActionByPanel_80B8338(void) {
    wait_then_choose_action_by_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseHandler_80B8376 ── */
AdvanceToPhase4Result advance_to_phase4_spawn_attack(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3,
                                                     BattleObject *object, BattleObject *object_address,
                                                     u32 *link_slot_address, u32 caller_spawn_params,
                                                     u32 caller_link_slot);
void update_timed_attack_battleObject_runTimedAttackAction_80B83C0(BattleObject *obj, u32 spawn_arg2);

/* CurPhase values: byte offsets into the handler table off_80B8388. */
enum { PHASE_OFFSET_WINDUP = 0, PHASE_OFFSET_TIMED_ATTACK = 4 };

/* Run the handler for the object's current attack phase. The windup handler is
 * also given its own code address, taken from the table, as its first spawn
 * argument; the other values are passed through to the handlers. */
void run_attack_phase(BattleObject *obj, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object_address,
                      u32 *link_slot_address, u32 caller_spawn_params, u32 caller_link_slot) {
    u32 phase = obj->CurPhase;
    u32 handler = off_80B8388[phase / sizeof(*off_80B8388)];

    switch (phase) {
    case PHASE_OFFSET_WINDUP:
        advance_to_phase4_spawn_attack(handler, spawn_arg2, spawn_arg3, obj, object_address, link_slot_address,
                                       caller_spawn_params, caller_link_slot);
        break;
    case PHASE_OFFSET_TIMED_ATTACK:
        update_timed_attack_battleObject_runTimedAttackAction_80B83C0(obj, spawn_arg2);
        break;
    default: /* past the table: out of domain */
        break;
    }
}

/* battleObject_dispatchCurPhaseHandler_80B8376(r5 = battle object) */
Next battleObject_dispatchCurPhaseHandler_80B8376(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    run_attack_phase(G(BattleObject, R5), R2, R3, G(BattleObject, R5), G(u32, R5 + oBattleObject_RelatedObject1Ptr), R4,
                     R7);
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_advanceToPhase4SpawnAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
typedef struct {
    u32 spawned_object;
    bool z;
    bool n;
    bool c;
    bool v;
} call_spawn_t1_0x5_tempAttackObject_80B8E30_result_object_advanceToPhase4SpawnAttack;
/* generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 calls its typed function spawn_temp_attack directly (C values, no guest registers) */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_object_advanceToPhase4SpawnAttack
call_spawn_t1_0x5_tempAttackObject_80B8E30_object_advanceToPhase4SpawnAttack(u32 orig_r0, u32 x, u32 y, u32 z,
                                                                             u32 params, BattleObject *related_obj,
                                                                             u32 *result_addr) {
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 result =
        spawn_temp_attack(x, y, z, params, related_obj, result_addr, orig_r0);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_object_advanceToPhase4SpawnAttack){
        (u32)(uintptr_t)result.object, result.nz_value == 0, (s32)result.nz_value < 0, result.c_flag != 0, false};
}

#define ATTACK_WINDUP_FRAMES   0x28
#define ATTACK_SPAWN_PARAMS    0x11C1F /* dword_80B85C8 */
#define TEMP_ATTACK_SPAWN_KIND 4       /* first argument of the temporary attack spawn */
#define WORD_SIGN_BIT          0x80000000
#define WORD_MAX_POSITIVE      0x7FFFFFFF

/* Pick the operands of an addition whose carry and overflow are as given. */
static void encode_carry_overflow_object_advanceToPhase4SpawnAttack(AdvanceToPhase4Result *result, bool carry,
                                                                    bool overflow) {
    if (carry && overflow) {
        result->carryAddA = WORD_SIGN_BIT;
        result->carryAddB = WORD_SIGN_BIT;
    } else if (carry) {
        result->carryAddA = -1;
        result->carryAddB = 1;
    } else if (overflow) {
        result->carryAddA = WORD_MAX_POSITIVE;
        result->carryAddB = 1;
    } else {
        result->carryAddA = 0;
        result->carryAddB = 0;
    }
}

/* Wind up the attack (animation 6) for 40 frames. When the timer runs out,
 * switch to animation 5, advance to phase 4 and spawn the attack object. */
AdvanceToPhase4Result advance_to_phase4_spawn_attack(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3,
                                                     BattleObject *object, BattleObject *object_address,
                                                     u32 *link_slot_address, u32 caller_spawn_params,
                                                     u32 caller_link_slot) {
    AdvanceToPhase4Result result;
    result.caller_spawn_params = caller_spawn_params;
    result.caller_link_slot = caller_link_slot;

    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = 1;
        object->Timer = ATTACK_WINDUP_FRAMES;
    }

    object->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;

    u32 oldTimer = object->Timer;
    u32 timer = oldTimer - 1;
    object->Timer = timer;

    if ((s32)timer > 0) {
        /* still winding up: flags are those of the timer decrement */
        result.value = timer;
        result.nzValue = timer;
        encode_carry_overflow_object_advanceToPhase4SpawnAttack(&result, oldTimer >= 1, false);
        return result;
    }

    object->CurAnim = CUR_ANIM_ATTACK_START;
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;

    call_spawn_t1_0x5_tempAttackObject_80B8E30_result_object_advanceToPhase4SpawnAttack spawn =
        call_spawn_t1_0x5_tempAttackObject_80B8E30_object_advanceToPhase4SpawnAttack(
            TEMP_ATTACK_SPAWN_KIND, spawn_arg1, spawn_arg2, spawn_arg3, ATTACK_SPAWN_PARAMS, object_address,
            link_slot_address);

    result.value = spawn.spawned_object;
    result.nzValue = spawn.z ? 0 : (spawn.n ? WORD_SIGN_BIT : 1);
    encode_carry_overflow_object_advanceToPhase4SpawnAttack(&result, spawn.c, spawn.v);
    return result;
}

/* object_advanceToPhase4SpawnAttack(r5 = battle object); r1-r3 are forwarded to the spawn */
Next object_advanceToPhase4SpawnAttack(void) {
    AdvanceToPhase4Result result =
        advance_to_phase4_spawn_attack(R1, R2, R3, G(BattleObject, R5), G(BattleObject, R5), G(u32, R5 + 0x4C), R4, R7);
    R4 = result.caller_spawn_params;
    R7 = result.caller_link_slot;
    RETURN_TO_CALLER();
}

/* ── battleObject_runTimedAttackAction_80B83C0 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
void spawn_forward_dimming_attack(BattleObject *object);
void spawn_dimming_attack(BattleObject *obj);

enum {
    ATTACK_START_SFX = 0xC7,
    ATTACK_DURATION_FRAMES = 0x28, /* frames this action lasts */
    ATTACK_IMPACT_TIME = 0x20,     /* timer value at which the effect triggers */
    IMPACT_SHAKE_MAGNITUDE = 3,
    IMPACT_SHAKE_FRAMES = 0x23,
    NEXT_ACTION_80B83C0 = 8
};

/* Timed battle object action: play a sound on the first frame, trigger the effect
 * (variant chosen by Param3) with a screen shake partway through, then move on
 * to the next action when the timer runs out. */
void update_timed_attack_battleObject_runTimedAttackAction_80B83C0(BattleObject *obj, u32 sound_param) {
    if (obj->PhaseInitialized == 0) {
        play_sound_effect(ATTACK_START_SFX, sound_param);
        obj->Timer = ATTACK_DURATION_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Timer == ATTACK_IMPACT_TIME) {
        if (obj->Param3 == 0) {
            spawn_forward_dimming_attack(obj);
        } else {
            spawn_dimming_attack(obj);
        }
        camera_initShakeEffect(IMPACT_SHAKE_MAGNITUDE, IMPACT_SHAKE_FRAMES);
    }

    if (obj->Timer-- <= 1) {
        obj->CurAction = NEXT_ACTION_80B83C0;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battleObject_runTimedAttackAction_80B83C0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_timed_attack_battleObject_runTimedAttackAction_80B83C0(G(BattleObject, R5), R2);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80B8406 ── */
u32 battle_setObjectStateActionPhase8_impl(BattleObject *object);

enum {
    DEPART_ANIM = 4,
    DEPART_TICKS = 5,
    DEPART_PHASE_COUNTDOWN = 4,
};

/* Final action of a battle object: start an animation, wait for its timer,
 * then hide the object, advance the object in ExtraVars and destroy itself. */
void update_departing_object(BattleObject *object) {
    if (object->CurPhase == 0) {
        /* first tick: set up the animation and the countdown */
        object->RelatedObject1Ptr = NULL;
        object->CurAnimAndCurAnimCopy = DEPART_ANIM;
        object->Timer = DEPART_TICKS;
        object->CurPhase = DEPART_PHASE_COUNTDOWN;
        return;
    }

    s32 remaining = object->Timer - 1;
    object->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    object->Flags &= ~OBJECT_FLAG_VISIBLE; /* object header flag dropped when the timer ends */
    battle_setObjectStateActionPhase8_impl(object->ExtraObject60);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* sub_80B8406(r5 = battle object) */
Next sub_80B8406(void) {
    update_departing_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearLinkFlagAndFree_80B843C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80B843C(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Remove a battle object: first clear the flag its linked owner uses to track it
 * (the byte that the second extra-variable word points to), then release the
 * object's memory slot. */
void clear_link_flag_and_free_object(BattleObject *object) {
    /* pointer field ExtraWord64 is still u32: the header must type it as u8 *
     * before this G() can go (it is the only source of the flag's address) */
    u8 *linkedFlag = object->ExtraBytes64;

    *linkedFlag = 0;
    call_object_freeMemory_sub_80B843C(object);
}

/* battleObject_clearLinkFlagAndFree_80B843C(r5 = battle object); registers and flags are left as object_freeMemory sets them */
Next battleObject_clearLinkFlagAndFree_80B843C(void) {
    clear_link_flag_and_free_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_applyGrayShaderFromTimer_80B844A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_sub_80B844A(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* One step in each of the red, green and blue 5-bit fields of a BGR555 colour. */
#define GRAY_STEP 0x421

/* Shade the object's sprite with a grey whose intensity is its effect timer. The object pointer reads
 * the timer; the address is what the shader call takes to find the object's sprite block. */
void apply_timer_gray_shader(BattleObject *object, ObjectHeader *object_addr) {
    u32 intensity = object->WobbleOrEffectTimer;

    call_sprite_setColorShader_sub_80B844A(intensity * GRAY_STEP, object_addr);
}

/* Adapter: passes the battle object and its address, writes back the shade intensity. */
Next battleObject_applyGrayShaderFromTimer_80B844A(void) {
    apply_timer_gray_shader(G(BattleObject, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_findPanelColumnForward ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);

enum {
    PANELS_PER_COLUMN = 3,
    FORWARD_PANEL_ROW = 2 /* the row that goes with the column: the middle one */
};

/* Starting just in front of the object, walk columns in its facing direction
 * until one has all 3 panels passing its alliance's panel filter.
 * Returns that column's X. */
u32 find_panel_column_forward(BattleObject *object) {
    u8 panels[PANELS_PER_COLUMN];
    u32 direction = front_direction_of(object).facing_multiplier;
    u32 column = object->PanelX + direction;
    PanelParamPair filter = get_alliance_dependent_panel_param_args(forward_column_filters, object);

    while (scan_panel_column(column, panels, filter.param, filter.args).count < PANELS_PER_COLUMN) {
        column += direction;
    }
    return column;
}

/* battle_findPanelColumnForward(r5 = battle object) -> r0 = column X, r1 = row */
Next battle_findPanelColumnForward(void) {
    R0 = find_panel_column_forward(G(BattleObject, R5));
    R1 = FORWARD_PANEL_ROW;
    RETURN_TO_CALLER();
}

/* ── battleObject_findTargetPanelAhead_80B84A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80B84A4(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* object_getPanelParameters: returns the status flags word of the panel at the
 * given coordinates, or 0 if they are off the field. */
u32 get_panel_parameters(u32 object, u32 extra);

/* Furthest column index the forward search will test. */
#define LAST_SEARCH_PANEL_X 6
/* Distance ahead of the object used when no panel in the row matches. */
#define FALLBACK_PANEL_DISTANCE 3

/* Find the first panel in front of the object, in its own row, whose parameters
 * match the mask for its alliance. If the search runs off the field without a
 * match, aim 3 panels in front of the object instead. */
TargetPanel_battleObject_findTargetPanelAhead_80B84A4 find_target_panel_ahead(BattleObject *object) {
    u32 direction = call_object_getFrontDirection_sub_80B84A4(object);
    u32 x = object->PanelX + direction;
    u32 y = object->PanelY;
    u32 alliance = object->Alliance;
    u32 panelMask = byte_80B84E4[alliance];

    do {
        if (get_panel_parameters(x, y) & panelMask) {
            return (TargetPanel_battleObject_findTargetPanelAhead_80B84A4){x, y};
        }
        x += direction;
    } while (x != 0 && (s32)x <= LAST_SEARCH_PANEL_X);

    x = object->PanelX + direction * FALLBACK_PANEL_DISTANCE;
    return (TargetPanel_battleObject_findTargetPanelAhead_80B84A4){x, y};
}

/* battleObject_findTargetPanelAhead_80B84A4(battle object in) -> target panel X and Y
 * The panel lookup clobbers the fourth argument register, so its value is saved and restored here. */
Next battleObject_findTargetPanelAhead_80B84A4(void) {
    u32 savedR3 = R3;
    TargetPanel_battleObject_findTargetPanelAhead_80B84A4 target = find_target_panel_ahead(G(BattleObject, R5));
    R0 = target.x;
    R1 = target.y;
    R3 = savedR3;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedType1Child_80B84EC ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn type 1 battle object #1 on behalf of `parent`. The new object takes the
 * given panel and element and the parent's alliance/facing, keeps the address of
 * `spawnedFlag`, and that byte is set to 1. Nothing is written if the spawn fails.
 * Returns the new object, or 0. */
BattleObject *spawn_linked_object_sub_80B84EC(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                              BattleObject *parent, u32 damage, u8 *spawnedFlag) {
    SpawnedBattleObject spawned = spawn_type1(1, panelY, element, z, params);

    if (spawned.object != NULL) {
        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->RelatedObject1Ptr = parent;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ExtraWord64 = (uintptr_t)spawnedFlag;
        *spawnedFlag = 1;
    }
    return spawned.object;
}

/* battleObject_spawnLinkedType1Child_80B84EC(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = params,
 *             r5 = parent object, r6 = damage, r7 = spawned-flag pointer)
 *             -> r0 = new object or 0 */
Next battleObject_spawnLinkedType1Child_80B84EC(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_linked_object_sub_80B84EC(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u8, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnForwardDimmingAttack_80B8512 ── */
u32 find_panel_column_forward(BattleObject *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
DimmingRegionSpawn spawn_and_flag_region(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                         BattleObject *template_obj, u32 damage, u32 region_colors);
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);

enum {
    FIELD_COLUMN_SPAN = 5,  /* from the first column to the last */
    FORWARD_ATTACK_ROW = 2, /* the row that goes with battle_findPanelColumnForward's column */
    FORWARD_REGION_Z = 0x100000,
    FORWARD_REGION_PARAMS_battleObject_spawnForwardDimmingAttack_80B8512 = 0x705FF29,
    FORWARD_REGION_COLORS = 3, /* the extra object gets these too */
    FORWARD_EFFECT = 0x38,
    FORWARD_EXTRA_OBJECT_PARAMS = 0x11400
};

/* Unless the object already stands in the far column of the opposing side, spawn a dimming collision region at the
 * column found ahead of it, an effect one panel further and the object that goes with it. */
void spawn_forward_dimming_attack(BattleObject *object) {
    if ((object->Alliance ^ 1) * FIELD_COLUMN_SPAN + 1 == object->PanelX) {
        return;
    }
    u32 column = find_panel_column_forward(object);
    spawn_and_flag_region(column, FORWARD_ATTACK_ROW, 0, FORWARD_REGION_Z,
                          FORWARD_REGION_PARAMS_battleObject_spawnForwardDimmingAttack_80B8512, object,
                          object->DamageAndStaminaDamageCounterDisabler, FORWARD_REGION_COLORS);
    PanelPos_object_getCoordinatesForPanels position =
        panel_to_screen_coords(column + front_direction_of(object).facing_multiplier, FORWARD_ATTACK_ROW);
    SpawnedBattleObject effect = spawn_type4(0, position.x, position.y, 0, (object->Alliance << 8) | FORWARD_EFFECT);
    /* No position is meant here: the original passes what the effect's spawn left in the registers. */
    spawn_with_extra_vars(effect.list_head_or_slot_map, effect.neighbor_or_slot_mask, effect.z_or_pool_end,
                          FORWARD_EXTRA_OBJECT_PARAMS, FORWARD_REGION_COLORS);
}

/* battleObject_spawnForwardDimmingAttack_80B8512(r5 = battle object) */
Next battleObject_spawnForwardDimmingAttack_80B8512(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_forward_dimming_attack(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnDimmingAttackAtTarget_80B8564 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TargetPanel_battleObject_findTargetPanelAhead_80B84A4 find_target_panel_ahead(BattleObject *object);
typedef struct {
    u32 x;
    u32 y;
} call_sub_80B84A4_result;
/* generated wrapper: battleObject_findTargetPanelAhead_80B84A4 calls its typed function find_target_panel_ahead directly (C values, no guest registers) */
static inline call_sub_80B84A4_result call_sub_80B84A4(BattleObject *object) {
    TargetPanel_battleObject_findTargetPanelAhead_80B84A4 result = find_target_panel_ahead(object);
    return (call_sub_80B84A4_result){result.x, result.y};
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80B8564;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80B8564 call_object_getCoordinatesForPanels_sub_80B8564(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80B8564){result.x, result.y};
}

typedef struct {
    u32 positionX;
    u32 positionY;
    u32 positionZ;
} call_spawn_t1_0x0_EffectObject_result_sub_80B8564;
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline call_spawn_t1_0x0_EffectObject_result_sub_80B8564 call_spawn_t1_0x0_EffectObject_sub_80B8564(u32 r1,
                                                                                                           u32 r2,
                                                                                                           u32 r3,
                                                                                                           u32 r4) {
    SpawnedBattleObject result = spawn_type4(0, r1, r2, r3, r4);
    return (call_spawn_t1_0x0_EffectObject_result_sub_80B8564){result.list_head_or_slot_map,
                                                               result.neighbor_or_slot_mask, result.z_or_pool_end};
}

SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);
/* generated wrapper: battle_spawnExtraVarsObject calls its typed function spawn_with_extra_vars directly (C values, no guest registers) */
static inline void call_battle_spawnExtraVarsObject_sub_80B8564(u32 r1, u32 r2, u32 r3, u32 r4, u32 r7) {
    spawn_with_extra_vars(r1, r2, r3, r4, r7);
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

enum {
    FIRST_PANEL_COLUMN = 1,
    FAR_COLUMN_DISTANCE = 5, /* columns between the two sides' far columns */
    REGION_ELEMENT = 0,
    REGION_HALF_WORD_ARG = 0x100000,
    REGION_PARAMS_FIRST = 0x705FF0B,
    REGION_PARAMS_SECOND = 0x705FF01,
    DIMMING_ATTACK_VARIANT = 3, /* given to both regions and the extra-vars object */
    EFFECT_Z = 0xC0000,         /* height of the spawned effects */
    DIMMING_EFFECT_ID_battle_spawnDimmingAttackAtTarget_80B8564 =
        0x36, /* low byte of the effect parameter; alliance goes above it */
    EXTRA_VARS_PARAM = 0x12800
};

/* Spawn the two dimming collision regions, a pair of effects and the extra-vars object at the target
 * panel. Nothing happens if the object already stands in the far column of the opposing side. */
void spawn_dimming_attack(BattleObject *obj) {
    u32 farColumn = (obj->Alliance ^ 1) * FAR_COLUMN_DISTANCE + FIRST_PANEL_COLUMN;
    if (farColumn == obj->PanelX) {
        return;
    }

    call_sub_80B84A4_result panel = call_sub_80B84A4(obj);
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    /* two collision regions on the same panel, differing only in their parameters */
    spawn_dimming_region(panel.x, panel.y, REGION_ELEMENT, REGION_HALF_WORD_ARG, REGION_PARAMS_FIRST, obj, damage,
                         DIMMING_ATTACK_VARIANT);
    spawn_dimming_region(panel.x, panel.y, REGION_ELEMENT, REGION_HALF_WORD_ARG, REGION_PARAMS_SECOND, obj, damage,
                         DIMMING_ATTACK_VARIANT);

    call_object_getCoordinatesForPanels_result_sub_80B8564 coords =
        call_object_getCoordinatesForPanels_sub_80B8564(panel.x, panel.y);

    /* two effects at the same position, with consecutive parameters */
    u32 effectParam = (obj->Alliance << 8) | DIMMING_EFFECT_ID_battle_spawnDimmingAttackAtTarget_80B8564;
    call_spawn_t1_0x0_EffectObject_sub_80B8564(coords.x, coords.y, EFFECT_Z, effectParam);
    call_spawn_t1_0x0_EffectObject_result_sub_80B8564 effect =
        call_spawn_t1_0x0_EffectObject_sub_80B8564(coords.x, coords.y, EFFECT_Z, effectParam + 1);

    /* the extra-vars object takes its position from what the second effect spawn left */
    call_battle_spawnExtraVarsObject_sub_80B8564(effect.positionX, effect.positionY, effect.positionZ, EXTRA_VARS_PARAM,
                                                 DIMMING_ATTACK_VARIANT);
}

Next battle_spawnDimmingAttackAtTarget_80B8564(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    spawn_dimming_attack(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}
