/*
 * battle/actor_actions.c
 * Runs the current action or attack of an actor, its panel reservation and its sprite update.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_eventuallyRunsAIAttack_801AF44 ── */
BattlePauseQuery query_battle_paused(void);
void spawn_hit_effect_at_arm(BattleObject *object);
ArmHitEffectRegs battle_spawnArmHitEffect(u32 caller_value, BattleObject *obj, u32 passthrough_a, u32 passthrough_b);
void resolve_counter_hit(BattleObject *obj, u32 *sound_param);
void mark_wind_box_ready(BattleObject *battle_object);
void apply_damage_to_player(BattleObject *player, CollisionData *collision);
void battleObject_clearCollisionIfHitAction(BattleObject *battleObject, const CollisionData *collision,
                                            u32 *collision_state);
u32 object_read_flags(BattleObject *object);
u32 get_object_flags2(BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
u32 attack_rush_forward(BattleObject *self);
u32 battle_time_stop_flag(void);
AIDataFlags read_ai_data_flags(BattleObject *battle_object);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
ClearPwrAtkResult clear_pwr_atk_fields(BattleObject *battleObj);
HitClearState clear_hit_state(BattleObject *object);
u32 reset_collision_state_battleObject_resetCollisionState_801A2B0(BattleObject *object);
u32 clear_flags_and_reset_status_timer(BattleObject *battleObject);
void dispatch_ai_handler_by_type(BattleObject *battle_object, BattleObject *obj, u32 *rowMagnitude);
u32 battle_object_postAction4CheckClearFlags(BattleObject *obj, BattleObject *object_ref, u32 *object_out,
                                             u32 *leftover_value);
CheckObjectAction6Result check_object_action6_flag(BattleObject *object, u32 hitClearResult);
void handle_flashing_invis_tick(BattleObject *object);
u32 tick_status_effect_timers(u32 spawn_z, u32 spawn_params, BattleObject *obj);
BattleObject *tick_collision_timer(BattleObject *object);
void update_player_anger_state(BattleObject *battle_obj);
void nullsub_6_body(void);
void tick_poison_hp_loss(BattleObject *object);
void decrement_alliance_timer(BattleObject *battle_object);
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
void update_anger_tint(BattleObject *battle_object);
u32 apply_state_sprite_color_shader(BattleObject *battle_object);
void pulse_object_color_shader(BattleObject *obj);
u32 tint_sprite_for_status(BattleObject *object);
u32 apply_tint_if_flag16(BattleObject *object);
void blind_visual_handled_here(BattleObject *obj);
EmotionShaderResult apply_emotion_shader_if_counter_ready(BattleObject *object, u32 mood);
u32 battle_applyDimmerShader(u32 passed_through, BattleObject *object);
void run_ai_action(u32 *action_handlers, BattleObject *object, u32 sound_param, u32 spawn_z);
void ai_player_use_chip_action(u32 context, BattleObject *player);
void battle_ai_dispatchQueuedAttacks(BattleObject *object, u32 sound_param, u32 caller_value);

enum {
    /* object flags */
    PLAYER_FLAG_DEFEATED = 0x100,
    PLAYER_FLAG_SLIDING = 0x1000,
    PLAYER_FLAG_PUSHED = 0x100000,
    /* object flags 2: what this frame's collisions asked for */
    PLAYER_ASK_DEFEAT = 0x1,
    PLAYER_ASK_HEAVY_HIT = 0x2,
    PLAYER_ASK_FLINCH = 0x4,
    PLAYER_ASK_SLIDE = 0x10,
    PLAYER_ASK_PUSH = 0x100,
    PLAYER_HOLD_HIT_CLEAR = 0x4000,
    /* AI flags (word 0x48) of a move that is running */
    PLAYER_RUNNING_MOVES = 0x32000, /* the three that nothing interrupts */
    PLAYER_RUNNING_CHANGE_BACK = 0x2000,
    PLAYER_RUNNING_MOVE_30 = 0x10000,
    PLAYER_RUNNING_RUSH = 0x40000,
    /* AI flags (word 0x44) that ask for one */
    PLAYER_ASKED_CHANGE_BACK = 0x8000000,
    PLAYER_ASKED_MOVE_30 = 0x40000000,
    PLAYER_ASKED_RUSH = 0x80000000,
    /* actions */
    PLAYER_ACTION_DEFEAT = 2,
    PLAYER_ACTION_FLINCH = 3,
    PLAYER_ACTION_MOVE_30 = 0x30,
    PLAYER_ACTION_CHANGE_BACK = 0x4C,
    /* the navis that rush forward */
    RUSHING_NAVI_FIRST = 0x1AC,
    RUSHING_NAVI_LAST = 0x1C1
};

/* The offset in the collision data that the hit check reads last; it stays behind for the action of a running move. */
enum { COLLISION_FLAGS_2_OFFSET = 0x90 };

/* What the frame goes on with after the hits and the status effects. */
typedef enum {
    PLAYER_FRAME_DONE,
    PLAYER_FRAME_SHOW_THEN_ACT,
    PLAYER_FRAME_GO_ON_WITH_MOVE,
    PLAYER_FRAME_START_MOVE
} PlayerFrameStep;

/* A hit interrupts the action; it goes on from PendingStateAction afterwards. */
static void interrupt_by_push(BattleObject *object) {
    clear_object_flags2(PLAYER_ASK_PUSH, object);
    if (object->PendingStateAction == 0) {
        object->PendingStateAction = object->CurStateActionPhaseAndPhaseInitialized;
    }
    clear_pwr_atk_fields(object);
    clear_hit_state(object);
    reset_collision_state_battleObject_resetCollisionState_801A2B0(object);
    u32 asked = get_object_flags2(object);
    if (!(asked & PLAYER_HOLD_HIT_CLEAR) &&
        ((asked & PLAYER_ASK_HEAVY_HIT) || object->CurAction != CUR_ACTION_WAIT_ANIM)) {
        clear_flags_and_reset_status_timer(object);
    }
    clear_object_flags2(PLAYER_HOLD_HIT_CLEAR, object);
    object->CurAction = CUR_ACTION_HIT_REACTION;
    object->CurPhase = 0;
    object->MoveSubState = 0;
}

/* A hit that lets the object flinch. */
static void flinch_from_hit(BattleObject *object) {
    u32 unused_object, unused_value = 0;
    clear_object_flags2(PLAYER_ASK_FLINCH, object);
    clear_pwr_atk_fields(object);
    u32 cleared = battle_object_postAction4CheckClearFlags(object, object, &unused_object, &unused_value);
    cleared |= check_object_action6_flag(object, 0).state;
    if (cleared == 0 || (cleared & PLAYER_ASK_HEAVY_HIT)) {
        set_attack_zero(PLAYER_ACTION_FLINCH, object);
    }
    clear_object_flags2(PLAYER_HOLD_HIT_CLEAR, object);
}

/* Start the move that was asked for, if any. */
static PlayerFrameStep start_asked_move(BattleObject *object) {
    u32 asked = read_ai_data_flags(object).flags;
    if (asked & PLAYER_ASKED_CHANGE_BACK) {
        clear_ai_data_flags_ClearAIData_Unk_44_Flag(PLAYER_ASKED_CHANGE_BACK, object);
        set_ai_data_flag_bits(PLAYER_RUNNING_CHANGE_BACK, object);
        set_attack_zero(PLAYER_ACTION_CHANGE_BACK, object);
        return PLAYER_FRAME_START_MOVE;
    }
    if (asked & PLAYER_ASKED_MOVE_30) {
        clear_ai_data_flags_ClearAIData_Unk_44_Flag(PLAYER_ASKED_MOVE_30, object);
        set_ai_data_flag_bits(PLAYER_RUNNING_MOVE_30, object);
        set_attack_zero(PLAYER_ACTION_MOVE_30, object);
        return PLAYER_FRAME_START_MOVE;
    }
    if (asked & PLAYER_ASKED_RUSH) {
        clear_ai_data_flags_ClearAIData_Unk_44_Flag(PLAYER_ASKED_RUSH, object);
        if (object->NameID >= RUSHING_NAVI_FIRST && object->NameID <= RUSHING_NAVI_LAST) {
            set_ai_data_flag_bits(PLAYER_RUNNING_RUSH, object);
            exit_attack_state_object_exitAttackState(object);
            attack_rush_forward(object);
            return PLAYER_FRAME_DONE;
        }
    }
    return PLAYER_FRAME_SHOW_THEN_ACT;
}

/* The hits and the status effects of this frame. */
static PlayerFrameStep process_object_state(BattleObject *object, u32 spawn_params) {
    /* during a pause only an object without an action goes on */
    if (query_battle_paused().paused && object->CurAction != 0) {
        return PLAYER_FRAME_SHOW_THEN_ACT;
    }
    CollisionData *collision = object->CollisionDataPtr;
    u32 unused_sound_param = 0, unused_state = 0;
    spawn_hit_effect_at_arm(object);
    battle_spawnArmHitEffect(0, object, 0, 0);
    resolve_counter_hit(object, &unused_sound_param);
    mark_wind_box_ready(object);
    apply_damage_to_player(object, collision);
    battleObject_clearCollisionIfHitAction(object, collision, &unused_state);
    if (object_read_flags(object) & PLAYER_FLAG_DEFEATED) {
        return PLAYER_FRAME_SHOW_THEN_ACT;
    }
    if (get_object_flags2(object) & PLAYER_ASK_DEFEAT) {
        clear_object_flags2(PLAYER_ASK_DEFEAT, object);
        object_set_flag1(PLAYER_FLAG_DEFEATED, object);
        set_attack_zero(PLAYER_ACTION_DEFEAT, object);
        return PLAYER_FRAME_SHOW_THEN_ACT;
    }
    u32 running = read_ai_data_flags_GetAIDataUnk0x48Flag(object).flags;
    if (running & PLAYER_RUNNING_MOVES) {
        return PLAYER_FRAME_GO_ON_WITH_MOVE;
    }
    if ((running & PLAYER_RUNNING_RUSH) && attack_rush_forward(object) != 0) {
        return PLAYER_FRAME_DONE;
    }
    if (battle_time_stop_flag()) {
        return PLAYER_FRAME_SHOW_THEN_ACT;
    }

    object->PreventAnim = 0;
    PlayerFrameStep move = start_asked_move(object);
    if (move != PLAYER_FRAME_SHOW_THEN_ACT) {
        return move;
    }
    if (get_object_flags2(object) & PLAYER_ASK_PUSH) {
        interrupt_by_push(object);
        return PLAYER_FRAME_SHOW_THEN_ACT;
    }
    if (object_read_flags(object) & PLAYER_FLAG_PUSHED) {
        object->CurAction = CUR_ACTION_HIT_REACTION;
        return PLAYER_FRAME_SHOW_THEN_ACT;
    }

    object->MoveSubState = 0;
    u32 slides = get_object_flags2(object) & PLAYER_ASK_SLIDE;
    clear_object_flags2(slides, object);
    if (slides || (object_read_flags(object) & PLAYER_FLAG_SLIDING)) {
        u32 unused_rows = 0;
        dispatch_ai_handler_by_type(object, object, &unused_rows);
    } else {
        object->AIType = 0;
    }
    if (get_object_flags2(object) & PLAYER_ASK_FLINCH) {
        flinch_from_hit(object);
    }
    handle_flashing_invis_tick(object);
    tick_status_effect_timers(0, spawn_params, object);
    tick_collision_timer(object);
    update_player_anger_state(object);
    nullsub_6_body();
    tick_poison_hp_loss(object);
    decrement_alliance_timer(object);
    return PLAYER_FRAME_SHOW_THEN_ACT;
}

typedef struct {
    u32 sound_param;
    u32 spawn_z;
} ActionLeftovers;

/* Tint the sprite by the states of the object. Returns what this leaves for the action: the value that its sound calls are
 * handed (a defeated navi that fades out gets it as the height of a picture) and the start height of what it spawns. */
static ActionLeftovers show_object_states(BattleObject *object) {
    zero_color_shader_slot((ObjectHeader *)object, (uintptr_t)object);
    u32 flags_2 = clear_object_flags2(PLAYER_HOLD_HIT_CLEAR, object).flags;
    update_anger_tint(object);
    apply_state_sprite_color_shader(object);
    pulse_object_color_shader(object);
    tint_sprite_for_status(object);
    apply_tint_if_flag16(object);
    blind_visual_handled_here(object);
    EmotionShaderResult emotion = apply_emotion_shader_if_counter_ready(object, flags_2);
    return (ActionLeftovers){emotion.mood, battle_applyDimmerShader(emotion.leftover, object)};
}

/* One frame of a player's object, or of an enemy navi: hits, status effects and tint, then its action. The handlers of
 * the actions below 16 are in action_handlers. */
void update_ai_object(u32 *action_handlers, BattleObject *object, u32 spawn_params) {
    ActionLeftovers left = {0, (uintptr_t)object->AIDataPtr};
    PlayerFrameStep step = process_object_state(object, spawn_params);
    if (step == PLAYER_FRAME_DONE) {
        return;
    }
    if (step == PLAYER_FRAME_GO_ON_WITH_MOVE) {
        left.sound_param = COLLISION_FLAGS_2_OFFSET;
    } else if (step == PLAYER_FRAME_SHOW_THEN_ACT) {
        left = show_object_states(object);
        if (!(object_read_flags(object) & PLAYER_FLAG_DEFEATED)) {
            if (query_battle_paused().paused && object->CurAction != 0) {
                battle_ai_dispatchQueuedAttacks(object, left.sound_param, spawn_params);
                return;
            }
            if (battle_time_stop_flag()) {
                ai_player_use_chip_action(spawn_params, object);
                return;
            }
        }
    }
    run_ai_action(action_handlers, object, left.sound_param, left.spawn_z);
}

Next ai_eventuallyRunsAIAttack_801AF44(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    update_ai_object(G(u32, R0), G(BattleObject, object), R4);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_801B1C4 ── */
BattlePauseQuery query_battle_paused(void);
u32 get_object_flags2(BattleObject *object);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
u32 object_read_flags(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
void spawn_hit_effect_at_arm(BattleObject *object);
ArmHitEffectRegs battle_spawnArmHitEffect(u32 caller_value, BattleObject *obj, u32 passthrough_a, u32 passthrough_b);
void resolve_counter_hit(BattleObject *obj, u32 *sound_param);
void battleObject_clearCollisionIfHitAction(BattleObject *battleObject, const CollisionData *collision,
                                            u32 *collision_state);
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_flashing_invis_timer(BattleObject *battle_object);
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);
u32 battleObject_killIfBubbleFlag(BattleObject *object);
u32 apply_collision_mood(BattleObject *object, u32 leftover);
u32 battle_time_stop_flag(void);
HitClearState clear_hit_state(BattleObject *object);
u32 reset_collision_state_battleObject_resetCollisionState_801A2B0(BattleObject *object);
u32 battle_object_postAction4CheckClearFlags(BattleObject *obj, BattleObject *object_ref, u32 *object_out,
                                             u32 *leftover_value);
void dispatch_ai_handler_by_type(BattleObject *battle_object, BattleObject *obj, u32 *rowMagnitude);
u32 tick_status_effect_timers(u32 spawn_z, u32 spawn_params, BattleObject *obj);
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
u32 apply_state_sprite_color_shader(BattleObject *battle_object);
void pulse_object_color_shader(BattleObject *obj);
u32 tint_sprite_for_status(BattleObject *object);
u32 apply_tint_if_flag16(BattleObject *object);
void blind_visual_handled_here(BattleObject *obj);
EmotionShaderResult apply_emotion_shader_if_counter_ready(BattleObject *object, u32 mood);
void run_ai_action(u32 *action_handlers, BattleObject *object, u32 sound_param, u32 spawn_z);
WobbleResult step_battle_object_wobble(BattleObject *obj, u32 z_in);

enum {
    /* object flags */
    VIRUS_FLAG_DEFEATED = 0x100,
    VIRUS_FLAG_FLASHING = 0x200,
    VIRUS_FLAG_SLIDING = 0x1000,
    VIRUS_FLAG_PUSHED = 0x100000,
    /* object flags 2: what this frame's collisions asked for */
    VIRUS_ASK_DEFEAT = 0x1,
    VIRUS_ASK_SLIDE = 0x10,
    VIRUS_ASK_PUSH = 0x100,
    VIRUS_HOLD_HIT_CLEAR = 0x4000
};

/* The damage of this frame. Returns whether the object is out of HP. */
static bool take_collision_damage(BattleObject *object, CollisionData *collision) {
    u32 damage = collision->FinalDamage;
    if (damage != 0) {
        u32 sound_param = force_white_palette_sprite_forceWhitePalette((ObjectHeader *)object).mask;
        play_sound_effect(SOUND_HIT_6D, sound_param);
        clear_flashing_invis_timer(object);
        if (subtract_object_hp(object, damage).new_hp == 0) {
            return true;
        }
    }
    subtract_object_hp(object, collision->PanelDamage6);
    battleObject_killIfBubbleFlag(object);
    return object->HP == 0;
}

/* The defeat of an object is an action of its own, from its first phase. */
static void enter_defeat_action(BattleObject *object) {
    object->CurAction = CUR_ACTION_ENTER;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* A hit interrupts the action; it goes on from PendingStateAction afterwards. */
static void interrupt_virus_by_push(BattleObject *object) {
    u32 unused_object, unused_value = 0;
    clear_object_flags2(VIRUS_ASK_PUSH, object);
    clear_hit_state(object);
    reset_collision_state_battleObject_resetCollisionState_801A2B0(object);
    battle_object_postAction4CheckClearFlags(object, object, &unused_object, &unused_value);
    if (object->PendingStateAction == 0) {
        object->PendingStateAction = object->CurStateActionPhaseAndPhaseInitialized;
    }
    object->CurAction = CUR_ACTION_HIT_REACTION;
    object->CurPhase = 0;
    object->MoveSubState = 0;
}

/* The hits and the status effects of this frame. */
static void process_collision(BattleObject *object, u32 spawn_params) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 unused_sound_param = 0, unused_state = 0;
    spawn_hit_effect_at_arm(object);
    battle_spawnArmHitEffect(0, object, 0, 0);
    resolve_counter_hit(object, &unused_sound_param);
    battleObject_clearCollisionIfHitAction(object, collision, &unused_state);
    if (take_collision_damage(object, collision)) {
        object_setFlag2_update(VIRUS_ASK_DEFEAT, object);
    }
    apply_collision_mood(object, 0);
    if (object_read_flags(object) & VIRUS_FLAG_DEFEATED) {
        return;
    }
    if (get_object_flags2(object) & VIRUS_ASK_DEFEAT) {
        clear_object_flags2(VIRUS_ASK_DEFEAT, object);
        object_set_flag1(VIRUS_FLAG_DEFEATED, object);
        enter_defeat_action(object);
        return;
    }
    if (battle_time_stop_flag()) {
        return;
    }

    object->PreventAnim = 0;
    if (get_object_flags2(object) & VIRUS_ASK_PUSH) {
        interrupt_virus_by_push(object);
        return;
    }
    if (object_read_flags(object) & VIRUS_FLAG_PUSHED) {
        object->CurAction = CUR_ACTION_HIT_REACTION;
        return;
    }

    object->MoveSubState = 0;
    u32 slides = get_object_flags2(object) & VIRUS_ASK_SLIDE;
    clear_object_flags2(slides, object);
    if (slides || (object_read_flags(object) & VIRUS_FLAG_SLIDING)) {
        u32 unused_rows = 0;
        dispatch_ai_handler_by_type(object, object, &unused_rows);
    } else {
        object->AIType = 0;
    }

    if (collision->FlashingInvisTimer != 0 && --collision->FlashingInvisTimer != 0) {
        object_set_flag1(VIRUS_FLAG_FLASHING, object);
    } else {
        clear_object_flags(OBJECT_FLAGS_FLASHING | OBJECT_FLAGS_INVIS, object);
    }
    tick_status_effect_timers(0, spawn_params, object);
}

/* One frame of a virus: its hits and status effects, the tint of its sprite, then its action; while time stands still it
 * only shakes. During a pause an object with an action is left alone unless it is defeated. The handlers of the actions
 * below 16 are in action_handlers. */
void update_virus_object(u32 *action_handlers, BattleObject *object, u32 spawn_params) {
    bool paused = query_battle_paused().paused != 0;
    if (paused && (get_object_flags2(object) & OBJECT_FLAGS_2_DO_UPDATE_COLLISION_PANELS)) {
        update_collision_panels_object_updateCollisionPanels(object);
        clear_object_flags2(OBJECT_FLAGS_2_DO_UPDATE_COLLISION_PANELS, object);
    }
    if (!paused || object->CurAction == 0) {
        process_collision(object, spawn_params);
    } else if (!(object_read_flags(object) & (OBJECT_FLAGS_UNK_30 | OBJECT_FLAGS_DEAD))) {
        if (!(get_object_flags2(object) & OBJECT_FLAGS_2_UNK_BIT_15)) {
            return;
        }
        clear_object_flags2(OBJECT_FLAGS_2_UNK_BIT_15, object);
        object_set_flag1(OBJECT_FLAGS_UNK_30 | OBJECT_FLAGS_DEAD, object);
        enter_defeat_action(object);
    }

    zero_color_shader_slot((ObjectHeader *)object, (uintptr_t)object);
    /* the original leaves these flags for the action: the picture of a virus that fades out gets them as its height */
    u32 leftover = clear_object_flags2(VIRUS_HOLD_HIT_CLEAR, object).flags;
    apply_state_sprite_color_shader(object);
    pulse_object_color_shader(object);
    tint_sprite_for_status(object);
    apply_tint_if_flag16(object);
    blind_visual_handled_here(object);
    EmotionShaderResult emotion = apply_emotion_shader_if_counter_ready(object, leftover);
    if ((object_read_flags(object) & VIRUS_FLAG_DEFEATED) || !battle_time_stop_flag()) {
        run_ai_action(action_handlers, object, emotion.mood, emotion.leftover);
    } else {
        step_battle_object_wobble(object, 0);
    }
}

Next battle_801B1C4(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    update_virus_object(G(u32, R0), G(BattleObject, object), R4);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchActionHandler_801B394 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
} call_sprite_forceWhitePalette_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battleObject_dispatchActionHandler_801B394
call_sprite_forceWhitePalette_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battleObject_dispatchActionHandler_801B394){R1, R2, R3};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_dispatchActionHandler_801B394
call_PlaySoundEffect_battleObject_dispatchActionHandler_801B394(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_dispatchActionHandler_801B394){R2, R3, R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r1, r4;
    bool c, v;
} call_object_subtractHP_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_battleObject_dispatchActionHandler_801B394
call_object_subtractHP_battleObject_dispatchActionHandler_801B394(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_battleObject_dispatchActionHandler_801B394){R1, R4, CARRY_FLAG(),
                                                                                      OVERFLOW_FLAG()};
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct {
    u32 r2;
} call_object_setFlag2_result;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result call_object_setFlag2_battleObject_dispatchActionHandler_801B394(u32 r0,
                                                                                                          u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result){R2};
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct {
    u32 r1, r2;
} call_object_clearFlag2_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battleObject_dispatchActionHandler_801B394
call_object_clearFlag2_battleObject_dispatchActionHandler_801B394(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battleObject_dispatchActionHandler_801B394){R1, R2};
}

typedef struct {
    u32 r1, r2;
} call_object_setFlag1_result;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result call_object_setFlag1_battleObject_dispatchActionHandler_801B394(u32 r0,
                                                                                                          u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result){R1, R2};
}

typedef struct {
    u32 r1, r4, r5, r8, r9, r10, r11, r12;
} call_battle_runAnimHandler_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: battle_runAnimHandler has no typed C interface yet */
static inline call_battle_runAnimHandler_result_battleObject_dispatchActionHandler_801B394
call_battle_runAnimHandler_battleObject_dispatchActionHandler_801B394(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7,
                                                                      u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runAnimHandler);
    call_battle_runAnimHandler_result_battleObject_dispatchActionHandler_801B394 result = {R1, R4,  R5,  R8,
                                                                                           R9, R10, R11, R12};
    return result;
}

/* register form: generated wrapper: object_stepAnim has no typed C interface yet */
static inline void call_object_stepAnim_battleObject_dispatchActionHandler_801B394(u32 r2, u32 r3, u32 r4, u32 r5,
                                                                                   u32 r6, u32 r7, u32 r9, u32 r11,
                                                                                   u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_stepAnim);
}

typedef struct {
    u32 r1;
    bool z, n;
} call_battle_isTimeStop_result;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result call_battle_isTimeStop_battleObject_dispatchActionHandler_801B394(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: battle_shakeRenderCoords has no typed C interface yet */
static inline void call_battle_shakeRenderCoords_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shakeRenderCoords);
}

typedef struct {
    u32 r3;
    bool c, v;
} call_sprite_zeroColorShader_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_battleObject_dispatchActionHandler_801B394
call_sprite_zeroColorShader_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_battleObject_dispatchActionHandler_801B394){R3, CARRY_FLAG(),
                                                                                           OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r4;
    BattleObject *r5;
    u32 r6;
    bool v;
} call_hideSummonsWhenBlind_80181F6_result_battleObject_dispatchActionHandler_801B394;
/* register form: generated wrapper: hideSummonsWhenBlind_80181F6 has no typed C interface yet */
static inline call_hideSummonsWhenBlind_80181F6_result_battleObject_dispatchActionHandler_801B394
call_hideSummonsWhenBlind_80181F6_battleObject_dispatchActionHandler_801B394(u32 r5) {
    R5 = r5;
    GUEST_CALL(hideSummonsWhenBlind_80181F6);
    return (call_hideSummonsWhenBlind_80181F6_result_battleObject_dispatchActionHandler_801B394){
        R2, R4, G(BattleObject, R5), R6, OVERFLOW_FLAG()};
}

/* register form: Action handlers receive the collision and AI pointers in
 * callee-saved registers, which the dispatcher's caller expects restored. */
static void call_battle_action(u32 handler, u32 table, u32 offset, u32 collision, u32 ai) {
    R0 = handler;
    R1 = table;
    R6 = collision;
    R7 = ai;
    SET_FLAGS_NZ(offset);
    GUEST_CALL_ADDR(handler);
}

/* register form: the game functions called below inherit the collision and AI
 * pointers in r6/r7 without taking them as arguments, and may leave r6 as it is
 * for the action handler to read. */
static void hold_battle_pointers(u32 collision, u32 ai) {
    R6 = collision;
    R7 = ai;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py).
 * Returns what the last callee left in r1: some callers hand it to present_collision_data(). */
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    /* the guest calls below take these registers from here */
    R2 = arg2;
    R4 = arg4;
    R5 = (u32)(uintptr_t)object;
    const u32 invulnerable = 1u << OBJECT_FLAGS_INVULNERABLE;
    CollisionData *collision = object->CollisionDataPtr;
    AIData *ai = object->AIDataPtr;
    hold_battle_pointers((uintptr_t)collision, (uintptr_t)ai);
    u16 damage = collision->FinalDamage;
    bool defeated = false;

    /* Flash white and apply pending collision damage. */
    if (damage != 0) {
        call_sprite_forceWhitePalette_result_battleObject_dispatchActionHandler_801B394 flash =
            call_sprite_forceWhitePalette_battleObject_dispatchActionHandler_801B394((uintptr_t)object);
        call_PlaySoundEffect_result_battleObject_dispatchActionHandler_801B394 sound =
            call_PlaySoundEffect_battleObject_dispatchActionHandler_801B394(SOUND_UNK_85, flash.r2);
        call_object_subtractHP_result_battleObject_dispatchActionHandler_801B394 hp =
            call_object_subtractHP_battleObject_dispatchActionHandler_801B394(damage, (uintptr_t)object);

        arg2 = sound.r2;
        arg3 = flash.r3;
        arg4 = hp.r4;
        defeated = hp.r1 == 0;
    }

    if (!defeated) {
        if (collision->FlagsFromCollision & 0x0C800002) {
            object->HP = 0;
            defeated = true;
        } else {
            defeated =
                (call_object_getFlag2_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 0x8000) != 0 ||
                object->HP == 0;
        }
    }

    if (defeated) {
        arg2 = call_object_setFlag2_battleObject_dispatchActionHandler_801B394(1, (uintptr_t)object).r2;
    }

    if (!(call_object_getFlag_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & invulnerable)) {
        if (call_object_getFlag2_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 1) {
            /* Begin the defeat action at its first phase. */
            call_object_clearFlag2_battleObject_dispatchActionHandler_801B394(1, (uintptr_t)object);
            call_object_setFlag1_battleObject_dispatchActionHandler_801B394(invulnerable, (uintptr_t)object);
            object->CurAction = CUR_ACTION_ENTER;
            object->CurPhaseAndPhaseInitialized = 0;
        } else {
            /* Some status effects replace normal action processing. */
            bool runHandler =
                (call_object_getFlag2_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 0xC00) != 0;
            if (runHandler) {
                object->PreventAnim = 0;
            }

            if (runHandler ||
                (call_object_getFlag_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & A_LCDControl)) {
                call_battle_runAnimHandler_battleObject_dispatchActionHandler_801B394(
                    arg2, arg3, arg4, (uintptr_t)object, (uintptr_t)collision, (uintptr_t)ai, arg9, arg11, arg12);
                R6 = saved_r6;
                R7 = saved_r7;
                return R1;
            }

            bool stepAnim =
                (call_object_getFlag2_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 0x3000) != 0;
            if (stepAnim) {
                object->PreventAnim = 0;
            }

            if (stepAnim ||
                (call_object_getFlag_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 0x30000000)) {
                call_object_stepAnim_battleObject_dispatchActionHandler_801B394(
                    arg2, arg3, arg4, (uintptr_t)object, (uintptr_t)collision, (uintptr_t)ai, arg9, arg11, arg12);
                R6 = saved_r6;
                R7 = saved_r7;
                return R1;
            }

            if (!call_battle_isTimeStop_battleObject_dispatchActionHandler_801B394().z) {
                if (object->CurAction != 0) {
                    call_battle_shakeRenderCoords_battleObject_dispatchActionHandler_801B394((uintptr_t)object);
                    R6 = saved_r6;
                    R7 = saved_r7;
                    return R1;
                }
            } else {
                object->PreventAnim = 0;

                if (call_object_getFlag2_battleObject_dispatchActionHandler_801B394((uintptr_t)object) & 0x100) {
                    call_object_clearFlag2_battleObject_dispatchActionHandler_801B394(0x100, (uintptr_t)object);

                    /* Save the interrupted action unless one is already pending. */
                    if (object->PendingStateAction == 0) {
                        u32 state = object->CurStateActionPhaseAndPhaseInitialized;
                        object->PendingStateAction = state;
                    }

                    object->CurAction = CUR_ACTION_HIT_REACTION;
                    object->CurPhase = 0;
                    object->MoveSubState = 0;
                } else if (call_object_getFlag_battleObject_dispatchActionHandler_801B394((uintptr_t)object) &
                           (1u << 20)) {
                    object->CurAction = CUR_ACTION_HIT_REACTION;
                } else {
                    object->MoveSubState = 0;
                }
            }
        }
    }

    call_sprite_zeroColorShader_battleObject_dispatchActionHandler_801B394((uintptr_t)object);
    call_hideSummonsWhenBlind_80181F6_result_battleObject_dispatchActionHandler_801B394 visibility =
        call_hideSummonsWhenBlind_80181F6_battleObject_dispatchActionHandler_801B394((uintptr_t)object);

    u32 offset = (u32)visibility.r5->CurAction * 4u;
    u32 handler = LD32(table + offset);
    call_battle_action(handler, table, offset, visibility.r6, (uintptr_t)ai);
    R6 = saved_r6;
    R7 = saved_r7;
    return R1;
}

Next battleObject_dispatchActionHandler_801B394(void) {
    u32 savedCollision = R6;
    u32 savedAI = R7;
    R1 = dispatch_battle_action(R0, R2, R3, R4, G(BattleObject, R5), R9, R11, R12);
    R6 = savedCollision;
    R7 = savedAI;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickStateAndDispatchAction_801B4D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
} call_sprite_forceWhitePalette_result_sub_801B4D4;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_sub_801B4D4 call_sprite_forceWhitePalette_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_sub_801B4D4){R1, R2, R3};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_sub_801B4D4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_801B4D4 call_PlaySoundEffect_sub_801B4D4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_801B4D4){R2, R3, R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r1, r4;
    bool c, v;
} call_object_subtractHP_result_sub_801B4D4;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_sub_801B4D4 call_object_subtractHP_sub_801B4D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_sub_801B4D4){R1, R4, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct {
    u32 r2;
} call_object_setFlag2_result_sub_801B4D4;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_sub_801B4D4 call_object_setFlag2_sub_801B4D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_sub_801B4D4){R2};
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct {
    u32 r1, r2;
} call_object_clearFlag2_result_sub_801B4D4;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_sub_801B4D4 call_object_clearFlag2_sub_801B4D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_sub_801B4D4){R1, R2};
}

typedef struct {
    u32 r1, r2;
} call_object_setFlag1_result_sub_801B4D4;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_801B4D4 call_object_setFlag1_sub_801B4D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_801B4D4){R1, R2};
}

/* register form: generated wrapper: battle_runAnimHandler has no typed C interface yet */
static inline void call_battle_runAnimHandler_sub_801B4D4(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_runAnimHandler);
}

/* register form: generated wrapper: object_stepAnim has no typed C interface yet */
static inline void call_object_stepAnim_sub_801B4D4(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9,
                                                    u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_stepAnim);
}

typedef struct {
    u32 r1;
    bool z, n;
} call_battle_isTimeStop_result_sub_801B4D4;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_sub_801B4D4 call_battle_isTimeStop_sub_801B4D4(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_sub_801B4D4){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: battle_shakeRenderCoords has no typed C interface yet */
static inline void call_battle_shakeRenderCoords_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shakeRenderCoords);
}

typedef struct {
    u32 r3;
    bool c, v;
} call_sprite_zeroColorShader_result_sub_801B4D4;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_sub_801B4D4 call_sprite_zeroColorShader_sub_801B4D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_sub_801B4D4){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r4;
    BattleObject *r5;
    u32 r6;
    bool v;
} call_hideSummonsWhenBlind_80181F6_result_sub_801B4D4;
/* register form: generated wrapper: hideSummonsWhenBlind_80181F6 has no typed C interface yet */
static inline call_hideSummonsWhenBlind_80181F6_result_sub_801B4D4 call_hideSummonsWhenBlind_80181F6_sub_801B4D4(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(hideSummonsWhenBlind_80181F6);
    return (call_hideSummonsWhenBlind_80181F6_result_sub_801B4D4){R2, R4, G(BattleObject, R5), R6, OVERFLOW_FLAG()};
}

#define COLLISION_HIT_MASK 0x0C800002 /* collision results that raise flag2 bit 0 */

#define FLAG2_DELETION_PENDING  0x1
#define FLAG2_REACTION          0x100
#define FLAG2_NO_DELETION       0x8000
#define FLAG2_ANIM_HANDLER_MASK 0xC00
#define FLAG2_STEP_ANIM_MASK    0x3000

#define FLAG_SKIP_REACTIONS             0x100
#define FLAG_FORCE_ACTION_5_sub_801B4D4 0x100000
#define FLAG_STEP_ANIM_MASK             0x30000000

/* register form: the state handler is reached through a jump table and expects
 * the collision data in r6 and the AI data in r7. */
static void call_state_handler(u32 handler, u32 table, u32 collision, u32 aiData) {
    R0 = handler;
    R1 = table;
    R6 = collision;
    R7 = aiData;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of a battle object: apply pending damage, mark it for deletion,
 * handle reactions, then either only animate it or run the handler of its current
 * action from stateTable.
 * r2, r3, r4, r8, r9, r11 and r12 are carried along for the animation routines. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_object_state_battleObject_tickStateAndDispatchAction_801B4D4(u32 *stateTable, BattleObject *object, u32 r2,
                                                                         u32 r3, u32 r4, u32 r8, u32 r9, u32 r11,
                                                                         u32 r12) {
    /* the guest calls below take these registers from here */
    R4 = r4;
    R5 = (u32)(uintptr_t)object;
    CollisionData *collision = G(CollisionData, G(BattleObject, object)->CollisionDataPtr);
    AIData *aiData = G(AIData, G(BattleObject, object)->AIDataPtr);
    u32 damage = collision->FinalDamage;
    bool checkDeletion = true;
    bool markForDeletion = false;

    if (damage != 0) {
        /* flash white, play the hit sound and take the damage */
        call_sprite_forceWhitePalette_result_sub_801B4D4 flash =
            call_sprite_forceWhitePalette_sub_801B4D4((u32)(uintptr_t)object);
        call_PlaySoundEffect_result_sub_801B4D4 sound = call_PlaySoundEffect_sub_801B4D4(SOUND_UNK_85, flash.r2);
        r2 = sound.r2;
        r3 = sound.r3;
        r4 = sound.r4;

        call_object_subtractHP_result_sub_801B4D4 hp =
            call_object_subtractHP_sub_801B4D4(damage, (u32)(uintptr_t)object);
        r4 = hp.r4;
        if (hp.r1 == 0) {
            markForDeletion = true;
            checkDeletion = false;
        }
    }

    if (checkDeletion) {
        if (collision->FlagsFromCollision & COLLISION_HIT_MASK) {
            markForDeletion = true;
        } else if (call_object_getFlag2_sub_801B4D4((u32)(uintptr_t)object) & FLAG2_NO_DELETION) {
            markForDeletion = true;
        } else if (object->HP == 0) {
            markForDeletion = true;
        }
    }

    if (markForDeletion) {
        r2 = call_object_setFlag2_sub_801B4D4(FLAG2_DELETION_PENDING, (u32)(uintptr_t)object).r2;
    }

    if (!(call_object_getFlag_sub_801B4D4((u32)(uintptr_t)object) & FLAG_SKIP_REACTIONS)) {
        if (call_object_getFlag2_sub_801B4D4((u32)(uintptr_t)object) & FLAG2_DELETION_PENDING) {
            /* switch to action 2 and become invulnerable */
            call_object_clearFlag2_sub_801B4D4(FLAG2_DELETION_PENDING, (u32)(uintptr_t)object);
            call_object_setFlag1_sub_801B4D4(1 << OBJECT_FLAGS_INVULNERABLE, (u32)(uintptr_t)object);
            object->CurAction = CUR_ACTION_ENTER;
            object->CurPhaseAndPhaseInitialized = 0;
        } else {
            /* some flags only let the animation play this frame */
            bool runAnimHandler = false;
            bool stepAnim = false;

            if (call_object_getFlag2_sub_801B4D4((u32)(uintptr_t)object) & FLAG2_ANIM_HANDLER_MASK) {
                object->PreventAnim = 0;
                runAnimHandler = true;
            } else if (call_object_getFlag_sub_801B4D4((u32)(uintptr_t)object) &
                       A_LCDControl) { /* address used as a bit mask */
                runAnimHandler = true;
            }
            if (runAnimHandler) {
                call_battle_runAnimHandler_sub_801B4D4(r2, r3, r4, (u32)(uintptr_t)object, (uintptr_t)collision,
                                                       (uintptr_t)aiData);
                return;
            }

            if (call_object_getFlag2_sub_801B4D4((u32)(uintptr_t)object) & FLAG2_STEP_ANIM_MASK) {
                object->PreventAnim = 0;
                stepAnim = true;
            } else if (call_object_getFlag_sub_801B4D4((u32)(uintptr_t)object) & FLAG_STEP_ANIM_MASK) {
                stepAnim = true;
            }
            if (stepAnim) {
                call_object_stepAnim_sub_801B4D4(r2, r3, r4, (u32)(uintptr_t)object, (uintptr_t)collision,
                                                 (uintptr_t)aiData, r8, r9, r11, r12);
                return;
            }

            if (!call_battle_isTimeStop_sub_801B4D4().z) {
                /* time is stopped: objects past action 0 only shake */
                if (object->CurAction != 0) {
                    call_battle_shakeRenderCoords_sub_801B4D4((u32)(uintptr_t)object);
                    return;
                }
            } else {
                object->PreventAnim = 0;
                if (call_object_getFlag2_sub_801B4D4((u32)(uintptr_t)object) & FLAG2_REACTION) {
                    /* switch to action 5, remembering the interrupted state */
                    call_object_clearFlag2_sub_801B4D4(FLAG2_REACTION, (u32)(uintptr_t)object);
                    if (object->PendingStateAction == 0) {
                        object->PendingStateAction = object->CurStateActionPhaseAndPhaseInitialized;
                    }
                    object->CurAction = CUR_ACTION_HIT_REACTION;
                    object->CurPhase = 0;
                    object->MoveSubState = 0;
                } else if (call_object_getFlag_sub_801B4D4((u32)(uintptr_t)object) & FLAG_FORCE_ACTION_5_sub_801B4D4) {
                    object->CurAction = CUR_ACTION_HIT_REACTION;
                } else {
                    object->MoveSubState = 0;
                }
            }
        }
    }

    /* run the handler for the current action */
    call_sprite_zeroColorShader_sub_801B4D4((u32)(uintptr_t)object);
    object = call_hideSummonsWhenBlind_80181F6_sub_801B4D4((u32)(uintptr_t)object).r5;
    u32 action = object->CurAction;
    call_state_handler(stateTable[action], (u32)(uintptr_t)stateTable, (uintptr_t)collision, (uintptr_t)aiData);
}

/* battleObject_tickStateAndDispatchAction_801B4D4(r0 = action handler table, r5 = battle object) */
Next battleObject_tickStateAndDispatchAction_801B4D4(void) {
    u32 savedR6 = R6, savedR7 = R7;
    update_object_state_battleObject_tickStateAndDispatchAction_801B4D4(G(u32, R0), G(BattleObject, R5), R2, R3, R4, R8,
                                                                        R9, R11, R12);
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_updateAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
} call_sprite_forceWhitePalette_result_object_updateAction;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_object_updateAction
call_sprite_forceWhitePalette_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_object_updateAction){R1, R2, R3};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_object_updateAction;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_updateAction call_PlaySoundEffect_object_updateAction(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_updateAction){R2, R3, R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r1, r4;
    bool c, v;
} call_object_subtractHP_result_object_updateAction;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_object_updateAction call_object_subtractHP_object_updateAction(u32 r0,
                                                                                                           u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_object_updateAction){R1, R4, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct {
    u32 r2;
} call_object_setFlag2_result_object_updateAction;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_object_updateAction call_object_setFlag2_object_updateAction(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_object_updateAction){R2};
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct {
    u32 r1, r2;
} call_object_clearFlag2_result_object_updateAction;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_object_updateAction call_object_clearFlag2_object_updateAction(u32 r0,
                                                                                                           u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_object_updateAction){R1, R2};
}

typedef struct {
    u32 r1, r2;
} call_object_setFlag1_result_object_updateAction;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_object_updateAction call_object_setFlag1_object_updateAction(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_object_updateAction){R1, R2};
}

/* register form: generated wrapper: battle_runAnimHandler has no typed C interface yet */
static inline void call_battle_runAnimHandler_object_updateAction(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7,
                                                                  u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runAnimHandler);
}

/* register form: generated wrapper: object_stepAnim has no typed C interface yet */
static inline void call_object_stepAnim_object_updateAction(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8,
                                                            u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_stepAnim);
}

typedef struct {
    u32 r1;
    bool z, n;
} call_battle_isTimeStop_result_object_updateAction;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_object_updateAction call_battle_isTimeStop_object_updateAction(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_object_updateAction){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: battle_shakeRenderCoords has no typed C interface yet */
static inline void call_battle_shakeRenderCoords_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shakeRenderCoords);
}

typedef struct {
    u32 r3;
    bool c, v;
} call_sprite_zeroColorShader_result_object_updateAction;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_object_updateAction call_sprite_zeroColorShader_object_updateAction(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_object_updateAction){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: hideSummonsWhenBlind_80181F6 has no typed C interface yet */
static inline void call_hideSummonsWhenBlind_80181F6_object_updateAction(u32 r5) {
    R5 = r5;
    GUEST_CALL(hideSummonsWhenBlind_80181F6);
}

#define COLLISION_FLAGS_INSTANT_DELETE          0x800002
#define FLAG2_DELETE_NOW                        0x8000 /* object is deleted whatever its HP */
#define FLAG2_DELETED                           0x1
#define FLAG2_ANIM_HANDLER                      0xC00
#define FLAG2_STEP_ANIM_object_updateAction     0x3000
#define FLAG2_PENDING_STATE                     0x100
#define FLAG_SKIP_UPDATE                        0x100
#define FLAG_STEP_ANIM_object_updateAction      0x30000000
#define FLAG_FORCE_ACTION_5_object_updateAction (1 << 20)

/* Registers the animation routines take that this function only passes along. */
typedef struct {
    u32 r2, r3, r4, r8, r9, r11, r12;
} AnimRegs;

/* Call the object's handler for its current action (collision data in r6, AI data in r7). */
static void run_action_handler(u32 handler, u32 table, u32 collision,
                               u32 aiData) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table;
    R6 = collision;
    R7 = aiData;
    GUEST_CALL_ADDR(handler);
}

/* Apply this frame's damage and mark the object as deleted if that finished it off. */
static void apply_damage(BattleObject *obj, CollisionData *collision, AnimRegs *regs) {
    u32 damage = collision->FinalDamage;
    bool deleted = false;

    if (damage != 0) {
        call_sprite_forceWhitePalette_result_object_updateAction palette =
            call_sprite_forceWhitePalette_object_updateAction((uintptr_t)obj);
        call_PlaySoundEffect_result_object_updateAction sound =
            call_PlaySoundEffect_object_updateAction(SOUND_UNK_85, palette.r2);
        regs->r2 = sound.r2;
        regs->r3 = sound.r3;
        if (call_object_subtractHP_object_updateAction(damage, (uintptr_t)obj).r1 == 0) {
            deleted = true;
        }
    }

    if (!deleted) {
        if (collision->FlagsFromCollision & COLLISION_FLAGS_INSTANT_DELETE) {
            obj->HP = 0;
            deleted = true;
        } else if ((call_object_getFlag2_object_updateAction((uintptr_t)obj) & FLAG2_DELETE_NOW) || obj->HP == 0) {
            deleted = true;
        }
    }

    if (deleted) {
        regs->r2 = call_object_setFlag2_object_updateAction(FLAG2_DELETED, (uintptr_t)obj).r2;
    }
}

static void run_anim_handler(u32 obj, u32 collision, u32 aiData, const AnimRegs *regs) {
    call_battle_runAnimHandler_object_updateAction(regs->r2, regs->r3, regs->r4, obj, collision, aiData, regs->r8,
                                                   regs->r9, regs->r11, regs->r12);
}

static void step_anim(u32 obj, u32 collision, u32 aiData, const AnimRegs *regs) {
    call_object_stepAnim_object_updateAction(regs->r2, regs->r3, regs->r4, obj, collision, aiData, regs->r8, regs->r9,
                                             regs->r11, regs->r12);
}

/* Handle status effects for a live object.
 * Returns false if the action handler must not run this frame. */
static bool update_state(BattleObject *obj, u32 collision, u32 aiData, const AnimRegs *regs) {
    /* Some statuses only animate the object. */
    if (call_object_getFlag2_object_updateAction((uintptr_t)obj) & FLAG2_ANIM_HANDLER) {
        obj->PreventAnim = 0;
        run_anim_handler((uintptr_t)obj, collision, aiData, (AnimRegs *)regs);
        return false;
    }
    if (call_object_getFlag_object_updateAction((uintptr_t)obj) & A_LCDControl) {
        run_anim_handler((uintptr_t)obj, collision, aiData, (AnimRegs *)regs);
        return false;
    }
    if (call_object_getFlag2_object_updateAction((uintptr_t)obj) & FLAG2_STEP_ANIM_object_updateAction) {
        obj->PreventAnim = 0;
        step_anim((uintptr_t)obj, collision, aiData, (AnimRegs *)regs);
        return false;
    }
    if (call_object_getFlag_object_updateAction((uintptr_t)obj) & FLAG_STEP_ANIM_object_updateAction) {
        step_anim((uintptr_t)obj, collision, aiData, (AnimRegs *)regs);
        return false;
    }

    /* During time stop, objects in action 0 still run; others just shake. */
    if (!call_battle_isTimeStop_object_updateAction().z) {
        if (obj->CurAction == 0) {
            return true;
        }
        call_battle_shakeRenderCoords_object_updateAction((uintptr_t)obj);
        return false;
    }

    obj->PreventAnim = 0;
    if (call_object_getFlag2_object_updateAction((uintptr_t)obj) & FLAG2_PENDING_STATE) {
        call_object_clearFlag2_object_updateAction(FLAG2_PENDING_STATE, (uintptr_t)obj);
        /* Remember the interrupted state unless one is already pending. */
        if (obj->PendingStateAction == 0) {
            obj->PendingStateAction = obj->CurStateActionPhaseAndPhaseInitialized;
        }
        obj->CurAction = CUR_ACTION_HIT_REACTION;
        obj->CurPhase = 0;
        obj->MoveSubState = 0;
    } else if (call_object_getFlag_object_updateAction((uintptr_t)obj) & FLAG_FORCE_ACTION_5_object_updateAction) {
        obj->CurAction = CUR_ACTION_HIT_REACTION;
    } else {
        obj->MoveSubState = 0;
    }
    return true;
}

/* Per-frame update of a battle object: damage, deletion, status effects,
 * then the handler for its current action from actionTable. */
static void update_action(u32 *actionTable, BattleObject *obj, AnimRegs regs) {
    CollisionData *collision = obj->CollisionDataPtr;
    AIData *aiData = obj->AIDataPtr;

    apply_damage(obj, collision, &regs);

    if (!(call_object_getFlag_object_updateAction((uintptr_t)obj) & FLAG_SKIP_UPDATE)) {
        if (call_object_getFlag2_object_updateAction((uintptr_t)obj) & FLAG2_DELETED) {
            /* Switch to action 2, invulnerable from now on. */
            call_object_clearFlag2_object_updateAction(FLAG2_DELETED, (uintptr_t)obj);
            call_object_setFlag1_object_updateAction(1 << OBJECT_FLAGS_INVULNERABLE, (uintptr_t)obj);
            obj->CurAction = CUR_ACTION_ENTER;
            obj->CurPhaseAndPhaseInitialized = 0;
        } else if (!update_state(obj, (uintptr_t)collision, (uintptr_t)aiData, &regs)) {
            return;
        }
    }

    call_sprite_zeroColorShader_object_updateAction((uintptr_t)obj);
    call_hideSummonsWhenBlind_80181F6_object_updateAction((uintptr_t)obj);

    u32 action = obj->CurAction;
    run_action_handler(actionTable[action], (u32)(uintptr_t)actionTable, (uintptr_t)collision, (uintptr_t)aiData);
}

/* object_updateAction(r0 = action handler table, r5 = battle object) */
Next object_updateAction(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    update_action(G(u32, R0), G(BattleObject, R5), (AnimRegs){R2, R3, R4, R8, R9, R11, R12});
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_updateObjectHitsAndAction_801B750 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
} call_sprite_forceWhitePalette_result_sub_801B750;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_sub_801B750 call_sprite_forceWhitePalette_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_sub_801B750){R1, R2, R3};
}

typedef struct {
    u32 r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7, r10;
} call_PlaySoundEffect_result_sub_801B750;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_801B750 call_PlaySoundEffect_sub_801B750(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_801B750){R2, R3, R4, G(BattleObject, R5), R6, R7, R10};
}

typedef struct {
    u32 r1, r4;
    bool c, v;
} call_object_subtractHP_result_sub_801B750;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_sub_801B750 call_object_subtractHP_sub_801B750(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_sub_801B750){R1, R4, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct {
    u32 r2;
} call_object_setFlag2_result_sub_801B750;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_sub_801B750 call_object_setFlag2_sub_801B750(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_sub_801B750){R2};
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct {
    u32 r1, r2;
} call_object_clearFlag2_result_sub_801B750;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_sub_801B750 call_object_clearFlag2_sub_801B750(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_sub_801B750){R1, R2};
}

typedef struct {
    u32 r1, r2;
} call_object_setFlag1_result_sub_801B750;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_801B750 call_object_setFlag1_sub_801B750(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_801B750){R1, R2};
}

/* register form: generated wrapper: battle_runAnimHandler has no typed C interface yet */
static inline void call_battle_runAnimHandler_sub_801B750(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8,
                                                          u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runAnimHandler);
}

/* register form: generated wrapper: object_stepAnim has no typed C interface yet */
static inline void call_object_stepAnim_sub_801B750(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9,
                                                    u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_stepAnim);
}

typedef struct {
    bool z, n;
} call_battle_isTimeStop_result_sub_801B750;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_sub_801B750 call_battle_isTimeStop_sub_801B750(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_sub_801B750){ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: battle_shakeRenderCoords has no typed C interface yet */
static inline void call_battle_shakeRenderCoords_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shakeRenderCoords);
}

typedef struct {
    u32 r3;
    bool c, v;
} call_sprite_zeroColorShader_result_sub_801B750;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_sub_801B750 call_sprite_zeroColorShader_sub_801B750(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_sub_801B750){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r4;
    BattleObject *r5;
    u32 r6;
    bool v;
} call_hideSummonsWhenBlind_80181F6_result_sub_801B750;
/* register form: generated wrapper: hideSummonsWhenBlind_80181F6 has no typed C interface yet */
static inline call_hideSummonsWhenBlind_80181F6_result_sub_801B750 call_hideSummonsWhenBlind_80181F6_sub_801B750(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(hideSummonsWhenBlind_80181F6);
    return (call_hideSummonsWhenBlind_80181F6_result_sub_801B750){R2, R4, G(BattleObject, R5), R6, OVERFLOW_FLAG()};
}

/* battle_updateObjectHitsAndAction_801B750: per-frame update of one battle object's state machine.
 * Local names follow the guest registers they mirror (obj = r5, coll = r6,
 * ai = r7, r2..r4) so that every wrapper call sees the value the original
 * has in that register at that point. The adapter restores r4, r6 and r7,
 * which the original pops at exit. */

/* Hit check (801B778..801B794): true when flags2 should get bit 0 set.
 * Zeroes HP when the collision flags report a hit. */
static bool object_damage_check(BattleObject *obj, CollisionData *coll) {
    if ((coll->FlagsFromCollision & 0xC800002u) != 0) {
        obj->HP = 0;
        return true;
    }
    if ((call_object_getFlag2_sub_801B750((uintptr_t)obj) & 0x8000u) != 0) {
        return true;
    }
    return obj->HP == 0;
}

/* Calls the action handler at code address `handler` with r1 = the table it came from. */
static void call_action_handler_sub_801B750(
    u32 handler, u32 table_base) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table_base;
    GUEST_CALL_ADDR(handler);
}

/* Final branch (801B858): zero the color shader, hide summons when blind,
 * then run the handler for CurAction. hideSummons returns r5, which the
 * original uses for the CurAction load. */
static void run_current_action(u32 *table_base, u32 obj) {
    call_sprite_zeroColorShader_sub_801B750(obj);
    call_hideSummonsWhenBlind_80181F6_result_sub_801B750 hide = call_hideSummonsWhenBlind_80181F6_sub_801B750(obj);
    u32 action = hide.r5->CurAction;
    call_action_handler_sub_801B750(table_base[action], (uintptr_t)table_base);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void update_battle_object_inner(u32 *table_base, BattleObject *obj, u32 r2, u32 r3, u32 r4, u32 r8, u32 r9,
                                       u32 r11, u32 r12) {
    CollisionData *coll = G(CollisionData, G(BattleObject, obj)->CollisionDataPtr);
    u32 ai = (uintptr_t)obj->AIDataPtr;
    u32 damage = coll->FinalDamage;
    bool set_flag2;
    u32 flags1, flags2;

    /* The action handlers find the collision data in r6 and the AI data in r7. */
    R6 = (uintptr_t)coll;
    R7 = ai;

    /* Damage taken this frame: flash white, play the sound, subtract HP.
     * The callees return the registers they leave behind, which the
     * rest of the function uses. */
    if (damage != 0) {
        call_sprite_forceWhitePalette_result_sub_801B750 white =
            call_sprite_forceWhitePalette_sub_801B750((uintptr_t)obj);
        call_PlaySoundEffect_result_sub_801B750 snd = call_PlaySoundEffect_sub_801B750(SOUND_UNK_85, white.r2);
        r2 = snd.r2;
        r3 = snd.r3;
        r4 = snd.r4;
        obj = snd.r5;
        ai = snd.r7;

        call_object_subtractHP_result_sub_801B750 sub = call_object_subtractHP_sub_801B750(damage, (uintptr_t)obj);
        r4 = sub.r4;
        set_flag2 = (sub.r1 == 0) || object_damage_check(obj, coll);
    } else {
        set_flag2 = object_damage_check(obj, coll);
    }

    if (set_flag2) {
        r2 = call_object_setFlag2_sub_801B750(1, (uintptr_t)obj).r2;
    }

    /* Flag bit 8 set: run the current action directly. */
    flags1 = call_object_getFlag_sub_801B750((uintptr_t)obj);
    if ((flags1 & 0x100) != 0) {
        run_current_action(table_base, (uintptr_t)obj);
        return;
    }

    /* Flag bit 0 set: enter the invulnerable action (action 2). */
    flags2 = call_object_getFlag2_sub_801B750((uintptr_t)obj);
    if ((flags2 & 1) != 0) {
        call_object_clearFlag2_sub_801B750(1, (uintptr_t)obj);
        call_object_setFlag1_sub_801B750(1u << OBJECT_FLAGS_INVULNERABLE, (uintptr_t)obj);
        obj->CurAction = CUR_ACTION_ENTER;
        obj->CurPhaseAndPhaseInitialized = 0;
        run_current_action(table_base, (uintptr_t)obj);
        return;
    }

    /* Animation selection. */
    if ((flags2 & 0xC00) != 0) {
        obj->PreventAnim = 0;
        call_battle_runAnimHandler_sub_801B750(r2, r3, r4, (uintptr_t)obj, (uintptr_t)coll, ai, r8, r9, r11, r12);
        return;
    }
    if ((flags1 & A_LCDControl) != 0) {
        call_battle_runAnimHandler_sub_801B750(r2, r3, r4, (uintptr_t)obj, (uintptr_t)coll, ai, r8, r9, r11, r12);
        return;
    }
    if ((flags2 & 0x3000) != 0) {
        obj->PreventAnim = 0;
        call_object_stepAnim_sub_801B750(r2, r3, r4, (uintptr_t)obj, (uintptr_t)coll, ai, r8, r9, r11, r12);
        return;
    }
    if ((flags1 & 0x30000000) != 0) {
        call_object_stepAnim_sub_801B750(r2, r3, r4, (uintptr_t)obj, (uintptr_t)coll, ai, r8, r9, r11, r12);
        return;
    }

    /* Time running: shake the render coords instead of idling. */
    if (!call_battle_isTimeStop_sub_801B750().z) {
        call_battle_shakeRenderCoords_sub_801B750((uintptr_t)obj);
        return;
    }

    /* Idle path: clear PreventAnim and settle the object's action state. */
    obj->PreventAnim = 0;
    flags2 = call_object_getFlag2_sub_801B750((uintptr_t)obj);
    if ((flags2 & 0x100) != 0) {
        call_object_clearFlag2_sub_801B750(0x100, (uintptr_t)obj);
        if (obj->PendingStateAction == 0) {
            obj->PendingStateAction = obj->CurStateActionPhaseAndPhaseInitialized;
        }
        obj->CurAction = CUR_ACTION_HIT_REACTION;
        obj->CurPhase = 0;
        obj->MoveSubState = 0;
    } else if ((call_object_getFlag_sub_801B750((uintptr_t)obj) & (1u << 20)) != 0) {
        obj->CurAction = CUR_ACTION_HIT_REACTION;
    } else {
        obj->MoveSubState = 0;
    }
    run_current_action(table_base, (uintptr_t)obj);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_battle_object_battle_updateObjectHitsAndAction_801B750(u32 *table_base, BattleObject *obj, u32 r2, u32 r3,
                                                                   u32 r4, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 kept_r4 = R4;
    /* the guest calls below take these registers from here */
    R4 = r4;
    R5 = (u32)(uintptr_t)obj;
    update_battle_object_inner(table_base, obj, r2, r3, r4, r8, r9, r11, r12);
    R4 = kept_r4;
}

Next battle_updateObjectHitsAndAction_801B750(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    update_battle_object_battle_updateObjectHitsAndAction_801B750(G(u32, R0), G(BattleObject, R5), R2, R3, R4, R8, R9,
                                                                  R11, R12);
    /* The original pops r4, r6 and r7 at exit. */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurActionState_801B878 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
} call_sprite_forceWhitePalette_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battleObject_runCurActionState_801B878
call_sprite_forceWhitePalette_battleObject_runCurActionState_801B878(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battleObject_runCurActionState_801B878){R1, R2, R3};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_runCurActionState_801B878
call_PlaySoundEffect_battleObject_runCurActionState_801B878(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_runCurActionState_801B878){R2, R3, R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r1, r4;
    bool c, v;
} call_object_subtractHP_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_battleObject_runCurActionState_801B878
call_object_subtractHP_battleObject_runCurActionState_801B878(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_battleObject_runCurActionState_801B878){R1, R4, CARRY_FLAG(),
                                                                                  OVERFLOW_FLAG()};
}

/* register form: generated wrapper: object_getFlag2 has no typed C interface yet */
static inline u32 call_object_getFlag2_battleObject_runCurActionState_801B878(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag2);
    return R0;
}

typedef struct {
    u32 r2;
} call_object_setFlag2_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_battleObject_runCurActionState_801B878
call_object_setFlag2_battleObject_runCurActionState_801B878(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_battleObject_runCurActionState_801B878){R2};
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_runCurActionState_801B878(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct {
    u32 r1, r2;
} call_object_clearFlag2_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battleObject_runCurActionState_801B878
call_object_clearFlag2_battleObject_runCurActionState_801B878(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battleObject_runCurActionState_801B878){R1, R2};
}

typedef struct {
    u32 r1, r2;
} call_object_setFlag1_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battleObject_runCurActionState_801B878
call_object_setFlag1_battleObject_runCurActionState_801B878(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battleObject_runCurActionState_801B878){R1, R2};
}

/* register form: generated wrapper: battle_runAnimHandler has no typed C interface yet */
static inline void call_battle_runAnimHandler(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_runAnimHandler);
}

/* register form: generated wrapper: object_stepAnim has no typed C interface yet */
static inline void call_object_stepAnim(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                        u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_stepAnim);
}

typedef struct {
    u32 r1;
    bool z, n;
} call_battle_isTimeStop_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_runCurActionState_801B878
call_battle_isTimeStop_battleObject_runCurActionState_801B878(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_runCurActionState_801B878){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: battle_shakeRenderCoords has no typed C interface yet */
static inline void call_battle_shakeRenderCoords(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_shakeRenderCoords);
}

typedef struct {
    u32 r3;
    bool c, v;
} call_sprite_zeroColorShader_result_battleObject_runCurActionState_801B878;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_battleObject_runCurActionState_801B878
call_sprite_zeroColorShader_battleObject_runCurActionState_801B878(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_battleObject_runCurActionState_801B878){R3, CARRY_FLAG(),
                                                                                       OVERFLOW_FLAG()};
}

/* register form: generated wrapper: hideSummonsWhenBlind_80181F6 has no typed C interface yet */
static inline void call_hideSummonsWhenBlind_80181F6(u32 r5) {
    R5 = r5;
    GUEST_CALL(hideSummonsWhenBlind_80181F6);
}

#define COLLISION_FLAGS_DELETE_MASK 0x0C800002 /* hit types that delete the object outright */
#define FLAG2_FORCE_DELETE          0x8000
#define FLAG2_START_ACTION_2        0x1
#define FLAG2_RUN_ANIM_HANDLER      0x0C00
#define FLAG2_STEP_ANIM             0x3000
#define FLAG2_START_ACTION_5        0x100
#define FLAG_SKIP_STATUS_CHECKS     0x100
#define FLAG_STEP_ANIM              0x30000000
#define FLAG_FORCE_ACTION_5         0x100000

/* Call the object's handler for its current action, through the action jump table. */
static void call_action_handler(u32 handler, u32 table, u32 collision,
                                u32 ai) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table;
    R6 = collision;
    R7 = ai;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of a battle object: apply pending damage, mark it for deletion if it died,
 * handle status flags, then run either an animation-only update or the current action's handler.
 * r2, r3, r4, r8, r9, r11, r12 are only carried along to the callees that take them. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void run_cur_action_state(u32 *actionTable, u32 r2, u32 r3, u32 r4, BattleObject *obj, u32 r8, u32 r9, u32 r11,
                          u32 r12) {
    /* the guest calls below take these registers from here */
    R4 = r4;
    R5 = (u32)(uintptr_t)obj;
    CollisionData *collision = obj->CollisionDataPtr;
    AIData *ai = obj->AIDataPtr;
    bool diedFromDamage = false;
    bool deleted;

    /* Apply damage taken this frame: flash white, play the hit sound, subtract HP. */
    u32 damage = collision->FinalDamage;
    if (damage != 0) {
        call_sprite_forceWhitePalette_result_battleObject_runCurActionState_801B878 palette =
            call_sprite_forceWhitePalette_battleObject_runCurActionState_801B878((uintptr_t)obj);
        call_PlaySoundEffect_result_battleObject_runCurActionState_801B878 sound =
            call_PlaySoundEffect_battleObject_runCurActionState_801B878(SOUND_UNK_85, palette.r2);
        call_object_subtractHP_result_battleObject_runCurActionState_801B878 hp =
            call_object_subtractHP_battleObject_runCurActionState_801B878(damage, (uintptr_t)obj);
        r2 = sound.r2;
        r3 = sound.r3;
        r4 = hp.r4;
        diedFromDamage = hp.r1 == 0;
    }

    /* Decide whether the object is to be deleted. */
    if (diedFromDamage) {
        deleted = true;
    } else if ((collision->FlagsFromCollision & COLLISION_FLAGS_DELETE_MASK) != 0 && obj->ExtraWord64 == 0) {
        obj->HP = 0;
        deleted = true;
    } else {
        deleted =
            (call_object_getFlag2_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG2_FORCE_DELETE) != 0 ||
            obj->HP == 0;
    }
    if (deleted) {
        r2 = call_object_setFlag2_battleObject_runCurActionState_801B878(1, (uintptr_t)obj).r2;
    }

    if ((call_object_getFlag_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG_SKIP_STATUS_CHECKS) == 0) {
        if ((call_object_getFlag2_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG2_START_ACTION_2) != 0) {
            /* switch to action 2, invulnerable */
            call_object_clearFlag2_battleObject_runCurActionState_801B878(FLAG2_START_ACTION_2, (uintptr_t)obj);
            r2 = call_object_setFlag1_battleObject_runCurActionState_801B878(1 << OBJECT_FLAGS_INVULNERABLE,
                                                                             (uintptr_t)obj)
                     .r2;
            obj->CurAction = CUR_ACTION_ENTER;
            obj->CurPhaseAndPhaseInitialized = 0;
        } else {
            /* statuses that only run the animation handler */
            bool runAnimHandler = false;
            if ((call_object_getFlag2_battleObject_runCurActionState_801B878((uintptr_t)obj) &
                 FLAG2_RUN_ANIM_HANDLER) != 0) {
                obj->PreventAnim = 0;
                runAnimHandler = true;
            } else if ((call_object_getFlag_battleObject_runCurActionState_801B878((uintptr_t)obj) & A_LCDControl) !=
                       0) { /* flag 0x04000000 */
                runAnimHandler = true;
            }
            if (runAnimHandler) {
                call_battle_runAnimHandler(r2, r3, r4, (uintptr_t)obj, (uintptr_t)collision, (uintptr_t)ai);
                return;
            }

            /* statuses that only step the animation */
            bool stepAnim = false;
            if ((call_object_getFlag2_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG2_STEP_ANIM) != 0) {
                obj->PreventAnim = 0;
                stepAnim = true;
            } else if ((call_object_getFlag_battleObject_runCurActionState_801B878((uintptr_t)obj) & FLAG_STEP_ANIM) !=
                       0) {
                stepAnim = true;
            }
            if (stepAnim) {
                call_object_stepAnim(r2, r3, r4, (uintptr_t)obj, (uintptr_t)collision, (uintptr_t)ai, r8, r9, r11, r12);
                return;
            }

            if (!call_battle_isTimeStop_battleObject_runCurActionState_801B878().z) {
                /* time is stopped: only objects in action 0 keep running their handler */
                if (obj->CurAction != 0) {
                    call_battle_shakeRenderCoords((uintptr_t)obj);
                    return;
                }
            } else {
                obj->PreventAnim = 0;
                if ((call_object_getFlag2_battleObject_runCurActionState_801B878((uintptr_t)obj) &
                     FLAG2_START_ACTION_5) != 0) {
                    /* switch to action 5, remembering what to resume */
                    r2 = call_object_clearFlag2_battleObject_runCurActionState_801B878(FLAG2_START_ACTION_5,
                                                                                       (uintptr_t)obj)
                             .r2;
                    if (obj->PendingStateAction == 0) {
                        obj->PendingStateAction = obj->CurStateActionPhaseAndPhaseInitialized;
                    }
                    obj->CurAction = CUR_ACTION_HIT_REACTION;
                    obj->CurPhase = 0;
                    obj->MoveSubState = 0;
                } else if ((call_object_getFlag_battleObject_runCurActionState_801B878((uintptr_t)obj) &
                            FLAG_FORCE_ACTION_5) != 0) {
                    obj->CurAction = CUR_ACTION_HIT_REACTION;
                } else {
                    obj->MoveSubState = 0;
                }
            }
        }
    }

    /* Run the handler for the current action. */
    call_sprite_zeroColorShader_battleObject_runCurActionState_801B878((uintptr_t)obj);
    call_hideSummonsWhenBlind_80181F6((uintptr_t)obj);
    u32 action = obj->CurAction;
    call_action_handler(actionTable[action], (u32)(uintptr_t)actionTable, (uintptr_t)collision, (uintptr_t)ai);
}

/* battleObject_runCurActionState_801B878(r0 = action jump table, r5 = battle object) */
Next battleObject_runCurActionState_801B878(void) {
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    run_cur_action_state(G(u32, R0), R2, R3, R4, G(BattleObject, R5), R8, R9, R11, R12);
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_killIfBubbleFlag_801B9BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_killIfBubbleFlag_801B9BC(BattleObject *object) {
    return object_read_flags(object);
}

enum {
    BUBBLE_SOURCE_BUBBLED_FLAG = 0x100 /* object flag: bubbled */
};

/* Kills the object (HP = 0) when its bubble source is bubbled,
 * but only while its AI data has IsUncountedActor == 1.
 * Returns the object pointer unchanged. */
u32 battleObject_killIfBubbleFlag(BattleObject *object) {
    AIData *aiData = object->AIDataPtr;
    if (aiData == NULL) {
        return (uintptr_t)object;
    }
    if (aiData->IsUncountedActor != 1) {
        return (uintptr_t)object;
    }
    BattleObject *bubbleSource = aiData->BubbleSourceObjectPtr;
    if (bubbleSource == NULL) {
        return (uintptr_t)object;
    }
    u32 flags = call_object_getFlag_battleObject_killIfBubbleFlag_801B9BC(bubbleSource);
    if ((flags & BUBBLE_SOURCE_BUBBLED_FLAG) == 0) {
        return (uintptr_t)object;
    }
    object->HP = 0;
    return (uintptr_t)object;
}

/* battleObject_killIfBubbleFlag_801B9BC(r5 = object) -> r5 */
Next battleObject_killIfBubbleFlag_801B9BC(void) {
    R5 = battleObject_killIfBubbleFlag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── RunAIAttack ── */
enum { PWR_ATK_RUNNING = 1 /* AIAttackVars.PwrAtkState */ };

/* Call the handler of an action with the object and its AI blocks in the registers that all handlers use. */
/* register form: the handlers of the callers' tables are called by their address and take their arguments in registers */
static void call_action_handler_RunAIAttack(u32 handler, u32 index, BattleObject *object, u32 sound_param,
                                            u32 spawn_z) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    AIDataBlocks *ai = (AIDataBlocks *)object->AIDataPtr;
    R0 = handler;
    R1 = index * sizeof(u32);
    R2 = sound_param;
    R3 = spawn_z;
    R4 = (uintptr_t)ai;
    R5 = (uintptr_t)object;
    R6 = (uintptr_t)&ai->State;
    R7 = (uintptr_t)&ai->AttackVars;
    SET_FLAGS_ADD(R1, 0);
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
}

/* Ask the panel chooser of an AI attack for the panel to act on: a function whose code address the attack keeps in
 * AIAttackVars.PanelChooseCallback. It gets the target object (or the caller's table entry) and two panel flag words, and
 * works for OBJECT with the attack's VARS. x is 0 when no panel fits. */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object,
                                       AIAttackVars *vars) { /* register form: calls through a guest code address */
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    R0 = target;
    R1 = chooser;
    R2 = requiredFlags;
    R3 = excludedFlags;
    R5 = (u32)(uintptr_t)object;
    R7 = (u32)(uintptr_t)vars;
    GUEST_CALL_ADDR(chooser);
    AiPanelPosition panel = {R0, R1};
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
    return panel;
}

/* choose_ai_target_panel() for an attack that hands its chooser one more value (its number in a repeated attack, the scratch
 * value, a list of targets): the chooser finds ARGUMENT in r1, r4 or r6. */
AiPanelPosition choose_ai_target_panel_with(
    u32 argument, u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags, BattleObject *object,
    AIAttackVars *vars) { /* register form: calls through a guest code address */
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    R0 = target;
    R1 = argument;
    R2 = requiredFlags;
    R3 = excludedFlags;
    R4 = argument;
    R5 = (u32)(uintptr_t)object;
    R6 = argument;
    R7 = (u32)(uintptr_t)vars;
    GUEST_CALL_ADDR(chooser);
    AiPanelPosition panel = {R0, R1};
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
    return panel;
}

/* Run the handler of an action from 16 on: all objects share these. */
void run_common_action(BattleObject *object, u32 sound_param, u32 spawn_z) {
    u32 index = object->CurAction - CUR_ACTION_PLAY_ANIM_WAIT;
    call_action_handler_RunAIAttack(AIAttackJumptable[index], index, object, sound_param, spawn_z);
}

void run_pwr_atk_step(BattleObject *object);

/* Run the handler of the object's action: the actions from 16 on are shared, the ones below have theirs in the table that
 * the caller gives. A running power attack takes the place of a shared action. The handlers receive the value for their
 * sound calls and a start height for what they spawn; most use neither. */
void run_ai_action(u32 *action_handlers, BattleObject *object, u32 sound_param, u32 spawn_z) {
    u32 action = object->CurAction;
    u32 pwr_atk_state = ((AIDataBlocks *)object->AIDataPtr)->AttackVars.PwrAtkState;
    if (action < CUR_ACTION_PLAY_ANIM_WAIT) {
        call_action_handler_RunAIAttack(action_handlers[action], action, object, sound_param, spawn_z);
    } else if (pwr_atk_state == PWR_ATK_RUNNING) {
        run_pwr_atk_step(object);
    } else {
        run_common_action(object, pwr_atk_state, spawn_z);
    }
}

Next RunAIAttack(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_ai_action(G(u32, R0), G(BattleObject, object), R2, R3);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── applyDamageToPlayer_801ba12 ── */
void add_total_damage_taken(BattleObject *battleObject, u32 damage);
u32 object_read_flags(BattleObject *object);
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
InvertResult battle_network_invert(u32 value);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);
AllianceAiResult battle_alliance_ai_check(BattleObject *battleObjectAddr);
AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object);
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
u32 apply_collision_mood(BattleObject *object, u32 leftover);

enum {
    OBJECT_FLAG_UNDERSHIRT = 0x40000, /* a hit leaves the last HP */
    OBJECT_FLAG2_DEFEATED = 1,
    AI_FLAG_DEFEATED = 0x08000000,
    ACTOR_TYPE_NAVI_applyDamageToPlayer_801ba12 = 2,
    SOUND_HURT = 0x6D,
    SOUND_HURT_OTHER_SIDE = 0x6B
};

/* The damage that the hit does: the undershirt keeps 1 HP, unless that was all there was. */
static u32 limit_damage_by_undershirt(BattleObject *player, u32 damage) {
    if (player->HP > 1 && (object_read_flags(player) & OBJECT_FLAG_UNDERSHIRT) && player->HP <= damage) {
        return player->HP - 1;
    }
    return damage;
}

/* A Navi on the other side of the network has a hurt sound of its own. */
static u32 pick_hurt_sound(const BattleObject *player) {
    if (unpack_ver_actor_type_and_ai_index(player->NameID).actor_type == ACTOR_TYPE_NAVI_applyDamageToPlayer_801ba12 &&
        battle_network_invert(player->Alliance).result == 0) {
        return SOUND_HURT_OTHER_SIDE;
    }
    return SOUND_HURT;
}

/* Take the damage of a hit, with its sound and white flash. Returns true if no HP is left. */
static bool take_hit(BattleObject *player, u32 damage) {
    add_total_damage_taken(player, damage);
    bool defeated = subtract_object_hp(player, limit_damage_by_undershirt(player, damage)).new_hp == 0;

    play_sound_effect(pick_hurt_sound(player), 0);
    if (!defeated) {
        force_white_palette_sprite_forceWhitePalette((ObjectHeader *)player);
    }
    return defeated;
}

/* Take the damage of this frame's hit and of the panel, and mark the player as defeated if no HP is left. */
void apply_damage_to_player(BattleObject *player, CollisionData *collision) {
    bool defeated = collision->FinalDamage != 0 && take_hit(player, collision->FinalDamage);

    if (!defeated) {
        subtract_object_hp(player, collision->PanelDamage6);
        defeated = player->HP == 0;
    }
    if (defeated) {
        if (battle_alliance_ai_check(player).activeAndFlagged) {
            set_ai_data_flags(AI_FLAG_DEFEATED, player);
        } else {
            object_setFlag2_update(OBJECT_FLAG2_DEFEATED, player);
        }
    }
    apply_collision_mood(player, 0);
}

/* applyDamageToPlayer_801ba12(r5 = player, r6 = collision data) */
Next applyDamageToPlayer_801ba12(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    apply_damage_to_player(G(BattleObject, R5), G(CollisionData, R6));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_object_postAction4CheckClearFlags_801BA92 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_object_flags2(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_battle_object_postAction4CheckClearFlags_801BA92(BattleObject *object) {
    return get_object_flags2(object);
}

u32 clear_flags_and_reset_status_timer(BattleObject *battleObject_addr);
/* generated wrapper: battle_object_clearFlagsAndCollisionCounter_801A284 calls its typed function clear_flags_and_reset_status_timer directly (C values, no guest registers) */
static inline u32 call_battle_object_clearFlagsAndCollisionCounter_801A284(BattleObject *battleObject_addr) {
    return clear_flags_and_reset_status_timer(battleObject_addr);
}

enum {
    OBJECT_FLAG2_HOLD_CLEAR = 1u << 14, /* while set, nothing is cleared */
    OBJECT_FLAG2_CLEAR_READY = 1u << 1  /* must be set for the clear to happen */
};

enum {
    POST_ACTION4_CHECKED_ACTION = 4 /* the only action during which the clear can happen */
};

enum { POST_ACTION4_NOT_IN_ACTION = 0, POST_ACTION4_NOT_CLEARED = 1, POST_ACTION4_CLEARED = 2 };

/* Post-action 4 check. Does nothing unless the object's current action is the checked one.
 * During that action, its flags and collision counter are cleared once the
 * ready flag is set and the hold flag is not.
 * object_ref is the address of obj, handed to the callees and back to the caller
 * through object_out. leftover_value is replaced only when the clear runs. */
u32 battle_object_postAction4CheckClearFlags(BattleObject *obj, BattleObject *object_ref, u32 *object_out,
                                             u32 *leftover_value) {
    *object_out = (uintptr_t)object_ref;

    if (obj->CurAction != POST_ACTION4_CHECKED_ACTION) {
        return POST_ACTION4_NOT_IN_ACTION;
    }

    if (call_object_getFlag2_battle_object_postAction4CheckClearFlags_801BA92(object_ref) & OBJECT_FLAG2_HOLD_CLEAR) {
        return POST_ACTION4_NOT_CLEARED;
    }

    if (!(call_object_getFlag2_battle_object_postAction4CheckClearFlags_801BA92(object_ref) &
          OBJECT_FLAG2_CLEAR_READY)) {
        return POST_ACTION4_NOT_CLEARED;
    }

    *leftover_value = call_battle_object_clearFlagsAndCollisionCounter_801A284(object_ref);
    return POST_ACTION4_CLEARED;
}

/* battle_object_postAction4CheckClearFlags_801BA92(r5 = object) -> r0, r3.
 * The original pops r4 on return, so r4 is left as it was on entry.
 * r3 changes only when the clear-flags call runs. */
Next battle_object_postAction4CheckClearFlags_801BA92(void) {
    u32 object;
    u32 leftover_value = R3;
    R0 = battle_object_postAction4CheckClearFlags(G(BattleObject, R5), G(BattleObject, R5), &object, &leftover_value);
    R5 = object;
    R3 = leftover_value;
    RETURN_TO_CALLER();
}

/* ── battle_checkObjectAction6Flag_801BABE ── */
u32 get_object_flags2(BattleObject *object);
u32 clear_hit_flags(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2(BattleObject *object) {
    return get_object_flags2(object);
}

enum {
    HIT_CLEAR_REQUIRED_ACTION = 6,
    ACTION6_CLEAR_HIT_MASK = 0x02,
    ACTION6_INACTIVE = 0,
    ACTION6_FLAG_CLEAR = 1,
    ACTION6_HIT_CLEARED = 2
};

/* Clear the object's hit state when action 6 has the required collision flag.
 * hitClearResult is what clearing the hit state returned, else the value passed in. */
CheckObjectAction6Result check_object_action6_flag(BattleObject *object, u32 hitClearResult) {
    CheckObjectAction6Result result = {ACTION6_INACTIVE, hitClearResult};

    if (object->CurAction != HIT_CLEAR_REQUIRED_ACTION) {
        return result;
    }

    u32 flags = call_object_getFlag2(object);
    if ((flags & ACTION6_CLEAR_HIT_MASK) == 0) {
        result.state = ACTION6_FLAG_CLEAR;
        return result;
    }

    result.hitClearResult = clear_hit_flags(object);
    result.state = ACTION6_HIT_CLEARED;
    return result;
}

Next battle_checkObjectAction6Flag_801BABE(void) {
    CheckObjectAction6Result result = check_object_action6_flag(G(BattleObject, R5), R3);
    R0 = result.state;
    R3 = result.hitClearResult;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearCollisionIfHitAction_801BADE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reset_collision_state_battleObject_resetCollisionState_801A2B0(BattleObject *object);
/* generated wrapper: battleObject_resetCollisionState_801A2B0 calls its typed function battleObject_resetCollisionState directly (C values, no guest registers) */
static inline void call_battleObject_resetCollisionState_801A2B0(BattleObject *object_addr, u32 *collision_state) {
    *collision_state = reset_collision_state_battleObject_resetCollisionState_801A2B0(object_addr);
}

/* The one current action in which a landed hit clears the object's collision state. */
#define ACTION_HIT_CLEAR 7

/* Clears collision state for a battle object whose current action is ACTION_HIT_CLEAR
 * when its collision data holds a non-zero final damage.
 * collision_state is set from the last battleObject_resetCollisionState call; it stays as it is when there is none. */
void battleObject_clearCollisionIfHitAction(BattleObject *battleObject, const CollisionData *collision,
                                            u32 *collision_state) {
    /* Only the one action triggers the reset. */
    if (battleObject->CurAction != ACTION_HIT_CLEAR) {
        return;
    }

    /* Nothing to clear unless some damage landed. */
    if (collision->FinalDamage == 0) {
        return;
    }

    call_battleObject_resetCollisionState_801A2B0(battleObject, collision_state);
}

Next battleObject_clearCollisionIfHitAction_801BADE(void) {
    battleObject_clearCollisionIfHitAction(G(BattleObject, R5), G(CollisionData, R6), &R2);
    RETURN_TO_CALLER();
}

/* ── object_reservePanel ── */
/* Flag bits, named by what they record. */
enum {
    PANEL_FLAG_RESERVED = 0x80,            /* panel has a reserver */
    OBJECT_FLAG_HAS_RESERVED_PANEL = 0x20, /* object has reserved a panel */
};

PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

/* A reservation attempt, along with what the panel lookup reported. */

/* Reserve the panel for an object. The panel must exist and have no reserver yet.
 * On success the panel records the object as its reserver and gets PANEL_FLAG_RESERVED,
 * and the object gets OBJECT_FLAG_HAS_RESERVED_PANEL.
 *
 * result: 1 if the panel was reserved, else 0.
 * object_flags: OBJECT_FLAG_HAS_RESERVED_PANEL when reserved, else the lookup's auxiliary value.
 * panel_flags_or_reserver: the panel's existing reserver when already reserved,
 *   PANEL_FLAG_RESERVED when reserved now, else (no panel) the address of the lookup's
 *   implementation. */
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    PanelDataLookup found = panel_data_lookup(panel_x, panel_y);
    ReservePanelAttempt attempt;
    PanelData *panel;
    BattleObject *reserver;

    attempt.checkedIndex = found.checkedIndex;
    attempt.flagLhs = found.flagLhs;
    attempt.flagRhs = found.flagRhs;
    attempt.reservation.result = 0;
    attempt.reservation.object_flags = found.auxValue;
    attempt.reservation.panel_flags_or_reserver = A__object_getPanelDataOffset + 1; /* Thumb code address */
    if (found.panelData == NULL) {                                                  /* no panel here */
        return attempt;
    }
    panel = found.panelData;

    reserver = panel->ReserverObjectPtr;
    attempt.reservation.panel_flags_or_reserver = (uintptr_t)reserver; /* the reserver's address as a value */
    if (reserver != NULL) {                                            /* already reserved by someone */
        return attempt;
    }

    panel->ReserverObjectPtr = (BattleObject *)object;
    panel->Flags |= PANEL_FLAG_RESERVED;
    object->Flags |= OBJECT_FLAG_HAS_RESERVED_PANEL;

    attempt.reservation.result = 1;
    attempt.reservation.object_flags = OBJECT_FLAG_HAS_RESERVED_PANEL;
    attempt.reservation.panel_flags_or_reserver = PANEL_FLAG_RESERVED;
    return attempt;
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    return reserve_panel_with_lookup(panel_x, panel_y, object).reservation;
}

/* object_reservePanel(x, y, object) -> 1 if reserved, else 0 */
Next object_reservePanel(void) {
    ReservePanelAttempt attempt = reserve_panel_with_lookup(R0, R1, G(ObjectHeader, R5));
    R0 = attempt.reservation.result;
    R1 = attempt.reservation.object_flags;
    R2 = attempt.reservation.panel_flags_or_reserver;
    R3 = attempt.checkedIndex;
    SET_FLAGS_ADD(attempt.flagLhs, attempt.flagRhs);
    RETURN_TO_CALLER();
}

/* ── object_removePanelReserve ── */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

/* object_removePanelReserve: clears the reservation on a panel if the given
 * object holds it. Returns 1 if released, else 0.
 *
 * Besides that answer, the result carries what the original leaves behind:
 *   - the panel flags after a release, the holding object on a mismatch, or
 *     the lookup's auxiliary value when there is no panel;
 *   - the reserved flag bit after a release, else the lookup routine's address;
 *   - compare operands for carry and overflow, which come from the lookup when
 *     there is no panel and from the holder compare otherwise.
 */

enum {
    PANEL_RESERVED_FLAG = 0x80 /* panel flag: an object has reserved the panel */
};

#define SIGNED_WORD_MIN 0x80000000u
#define SIGNED_WORD_MAX 0x7FFFFFFFu

/* Picks compare operands that give the wanted carry and overflow. Zero and
 * negative are set separately by the adapter. */
static void cmp_operands_for_cv(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry && !overflow) { /* 1 - 0: no borrow, no overflow */
        *lhs = 1;
        *rhs = 0;
    } else if (!carry && !overflow) { /* 0 - 1: borrow, no overflow */
        *lhs = 0;
        *rhs = 1;
    } else if (carry && overflow) { /* minimum - 1: no borrow, overflow */
        *lhs = SIGNED_WORD_MIN;
        *rhs = 1;
    } else { /* maximum - (-1): borrow, overflow */
        *lhs = SIGNED_WORD_MAX;
        *rhs = -1;
    }
}

RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver) {
    PanelDataLookup lookup = panel_data_lookup(gridX, gridY);
    RemovePanelReserveOutcome outcome;
    PanelData *panel = lookup.panelData;

    outcome.checkedIndex = lookup.checkedIndex;

    if (panel == NULL) {
        /* No panel here: carry and overflow are those of the lookup's add. */
        u32 sum = lookup.flagLhs + lookup.flagRhs;
        bool carry = sum < lookup.flagLhs;
        bool overflow = ((~(lookup.flagLhs ^ lookup.flagRhs) & (lookup.flagLhs ^ sum)) >> 31) != 0;

        outcome.result.released = 0;
        outcome.result.panel_flags_or_owner = lookup.auxValue;
        outcome.result.reserve_flag_or_lookup_address = A__object_getPanelDataOffset + 1;
        cmp_operands_for_cv(carry, overflow, &outcome.result.cmp_a, &outcome.result.cmp_b);
        return outcome;
    }

    u32 owner = (uintptr_t)panel->ReserverObjectPtr;
    if (owner != reserver) {
        /* Another object holds the panel. */
        outcome.result.released = 0;
        outcome.result.panel_flags_or_owner = owner;
        outcome.result.reserve_flag_or_lookup_address = A__object_getPanelDataOffset + 1;
        outcome.result.cmp_a = owner;
        outcome.result.cmp_b = reserver;
        return outcome;
    }

    /* Release the reservation and clear the reserved flag. */
    panel->ReserverObjectPtr = NULL;
    u32 flags = panel->Flags & ~PANEL_RESERVED_FLAG;
    panel->Flags = flags;

    outcome.result.released = 1;
    outcome.result.panel_flags_or_owner = flags;
    outcome.result.reserve_flag_or_lookup_address = PANEL_RESERVED_FLAG;
    outcome.result.cmp_a = owner; /* equal operands: carry set, no overflow */
    outcome.result.cmp_b = reserver;
    return outcome;
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver) {
    return release_panel_reservation(gridX, gridY, reserver).result;
}

/* object_removePanelReserve(r0 = grid x, r1 = grid y, r5 = reserving object) -> r0 */
Next object_removePanelReserve(void) {
    RemovePanelReserveOutcome outcome = release_panel_reservation(R0, R1, R5);
    R0 = outcome.result.released;
    R1 = outcome.result.panel_flags_or_owner;
    R2 = outcome.result.reserve_flag_or_lookup_address;
    R3 = outcome.checkedIndex;
    SET_FLAGS_CMP(outcome.result.cmp_a, outcome.result.cmp_b);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_getPanelDataField1C ── */
/*
 * object_getPanelDataField1C: Returns the word at offset 0x1C of the panel data for the given panel, or 0 if
 * there is none.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801BB6A-0801BB78
 * THUMB, bn6f asm00_2.s:27694). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_getPanelDataField1C_typed) */
static Next L_object_getPanelDataField1C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 0801BB6A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801BB6C: bl object_getPanelDataOffset */
    {
        LR = (u32)0x801BB70 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x801BB70);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801BB70);
    }
    /* 0801BB70: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0801BB76;
    }
    /* 0801BB72: beq locret_801BB76 */
    /* 0801BB74: ldr r0, [r0,#0x1c] */
    r0 = LD32(r0 + 0x1C);
L_0801BB76:;
    /* 0801BB76: pop {pc} */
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
 * and LR is kept as GUEST_CALL keeps it
 */
static void object_getPanelDataField1C_typed(u32 a0, u32 arguments_forwarded) {
    R0 = a0;
    R1 = arguments_forwarded;
    u32 return_address = LR;
    run(L_object_getPanelDataField1C);
    LR = return_address;
}

/*
 * object_getPanelDataField1C(r0 = a0, r1 = arguments_forwarded) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next object_getPanelDataField1C(void) {
    object_getPanelDataField1C_typed(R0, R1);
    return DONE;
}

/* ── RemoveBattleObjectPanelReserves ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel;
} call_object_getPanelDataOffset_result;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result){result.panelData};
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

/* Object header flag: only objects with this bit set are checked for panel reservations. */

/* The battle field's playable panels are numbered from 1. */
#define LAST_PANEL_X 7
#define LAST_PANEL_Y 4

/* Release every panel on the battle field that is reserved by this object. */
void remove_battle_object_panel_reserves(ObjectHeader *object) {
    if (!(object->Flags & OBJECT_FLAG_UNK_20)) {
        return;
    }

    for (u32 y = LAST_PANEL_Y; y != 0; y--) {
        for (u32 x = LAST_PANEL_X; x != 0; x--) {
            PanelData *panel = call_object_getPanelDataOffset(x, y).panel;

            if (panel != 0 && (uintptr_t)panel->ReserverObjectPtr == (uintptr_t)object) {
                call_object_removePanelReserve(x, y, (uintptr_t)object);
            }
        }
    }
}

/* RemoveBattleObjectPanelReserves(r5 = battle object); r6 and r7 are left unchanged */
Next RemoveBattleObjectPanelReserves(void) {
    remove_battle_object_panel_reserves(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateSprite ── */
BattlePauseQuery query_battle_paused(void);
u32 battle_time_stop_flag(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    OBJFLAG_UPDATE_ENABLE = 0x01,
    OBJFLAG_NO_SPRITE_TICK = 0x08,
    OBJFLAG_SKIP_TIMESTOP = 0x10,
    BATTLE_TIME_STOP_MASK = 0x04
};

/* SpriteUpdateResult layout with names for the frame and palette data. */
typedef struct {
    u32 resource_offset;
    u32 palette_row;
    u32 palette_record;
    u32 frame_data;
    u32 carry_overflow;
} SpriteFrameData;

/* Tick the sprite unless the battle or the object's flags prevent updates. */
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow) {
    ObjectSpriteUpdate update = {
        .palette_record = palette_record, .frame_data = frame_data, .carry_overflow = carry_overflow};

    BattlePauseQuery pause = query_battle_paused();
    if (pause.paused != 0) {
        update.result = (struct updateSprite_out){pause.paused, (uintptr_t)pause.game_state, pause.paused};
        return update;
    }

    u8 flags = obj->Flags;
    if ((flags & OBJECT_FLAG_ACTIVE) == 0) {
        update.result = (struct updateSprite_out){flags, OBJFLAG_UPDATE_ENABLE, flags & OBJECT_FLAG_ACTIVE};
        return update;
    }

    if (flags & OBJECT_FLAG_STOP_SPRITE_UPDATE) {
        update.result =
            (struct updateSprite_out){flags, OBJFLAG_NO_SPRITE_TICK, flags & OBJECT_FLAG_STOP_SPRITE_UPDATE};
        return update;
    }

    u32 time_stop_mask = OBJFLAG_SKIP_TIMESTOP;
    if ((flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP) == 0) {
        u32 stopped = battle_time_stop_flag();
        time_stop_mask = BATTLE_TIME_STOP_MASK;
        if (stopped != 0) {
            update.result = (struct updateSprite_out){stopped, time_stop_mask, stopped};
            return update;
        }
    }

    /* With collision data linked, PreventAnim freezes the sprite. */
    if (obj->CollisionDataPtr != 0) {
        u8 prevent_anim = obj->PreventAnim;
        if (prevent_anim != 0) {
            update.result = (struct updateSprite_out){prevent_anim, time_stop_mask, prevent_anim};
            return update;
        }
    }

    ObjectHeader *header = (ObjectHeader *)obj;

    /* Reload the animation only when its index changes. */
    u8 animation = obj->CurAnim;
    if (animation != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation(header, animation);
        load_sprite_animation_data_sprite_loadAnimationData(header);
        obj->CurAnimCopy = obj->CurAnim;
    }

    /* Advance the sprite and collect the resulting frame and palette data. */
    SpriteUpdateResult result = sprite_update_frame(header);
    SpriteFrameData frame;
    __builtin_memcpy(&frame, &result, sizeof(frame));

    update.result = (struct updateSprite_out){frame.resource_offset, frame.palette_row, frame.palette_row};
    update.palette_record = frame.palette_record;
    update.frame_data = frame.frame_data;
    update.carry_overflow = frame.carry_overflow;
    return update;
}

struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj) {
    return update_object_sprite_frame(obj, 0, 0, 0).result;
}

Next object_updateSprite(void) {
    ObjectSpriteUpdate update = update_object_sprite_frame(
        G(BattleObject, R5), R2, R3, ((u32)CARRY_FLAG() << 31) | ((u32)(CARRY_FLAG() != OVERFLOW_FLAG()) << 30));
    R0 = update.result.r0;
    R1 = update.result.next_collision_accumulator;
    R2 = update.palette_record;
    R3 = update.frame_data;
    SET_FLAGS_ADD(update.carry_overflow, update.carry_overflow);
    SET_FLAGS_NZ(update.result.zn_operand);
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteTimestop ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
BattlePauseQuery query_battle_paused(void);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* object_updateSpriteTimestop (0801BBF4): advance a battle object's sprite unless the
 * battle is paused or the object's header flags say to skip it.
 * The object must be active and must not have the skip bit (bit 3) set. */
#define HEADER_FLAG_SKIP 0x08 /* bit 3 */

/* What one update hands back: the public result, plus the values and carry/overflow
 * flags that only the entry point passes on. */

/* The palette record, last value, carry and overflow passed in are returned unchanged
 * when the sprite is not advanced. */
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow) {
    /* Battle paused: the result is the pause check's. */
    BattlePauseQuery query = query_battle_paused();
    if (query.paused != 0) {
        return (SpriteTimestopOutcome){
            {query.paused, (uintptr_t)query.game_state, query.paused}, palette_record, last_value, carry, overflow};
    }

    /* Header flags: the result is the flag byte, the tested mask and the outcome of the bit test. */
    u32 headerFlags = header->Flags;
    if ((headerFlags & OBJECT_FLAG_ACTIVE) == 0) {
        return (SpriteTimestopOutcome){{headerFlags, OBJECT_FLAG_ACTIVE, headerFlags & OBJECT_FLAG_ACTIVE},
                                       palette_record,
                                       last_value,
                                       carry,
                                       overflow};
    }
    if (headerFlags & OBJECT_FLAG_STOP_SPRITE_UPDATE) {
        return (SpriteTimestopOutcome){{headerFlags, HEADER_FLAG_SKIP, headerFlags & OBJECT_FLAG_STOP_SPRITE_UPDATE},
                                       palette_record,
                                       last_value,
                                       carry,
                                       overflow};
    }

    /* Switch animation if the requested one differs from the one on screen. */
    u8 anim = obj->CurAnim;
    if (anim != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation(objectAddr, anim);
        load_sprite_animation_data_sprite_loadAnimationData(objectAddr);
        obj->CurAnimCopy = obj->CurAnim;
    }

    /* Advance the sprite. Its values and flags are the result of this path:
     * carry and overflow are those of adding carry_overflow to itself. */
    SpriteUpdateResult update = sprite_update_frame(objectAddr);
    u32 addend = update.carry_overflow;
    return (SpriteTimestopOutcome){{update.sub_frame_offset, update.palette_row, update.palette_row},
                                   update.palette_record,
                                   update.last_sub_frame,
                                   (addend >> 31) != 0,
                                   ((addend ^ (addend + addend)) >> 31) != 0};
}

TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj) {
    return advance_sprite_timestop(objectAddr, header, obj, 0, 0, false, false).timestop;
}

/* object_updateSpriteTimestop(r5 = obj) -> r0 r1 r2 r3 nz c v */
Next object_updateSpriteTimestop(void) {
    SpriteTimestopOutcome result = advance_sprite_timestop(G(ObjectHeader, R5), G(ObjectHeader, R5),
                                                           G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.timestop.status, R1 = result.timestop.detail;
    R2 = result.palette_record, R3 = result.last_value;
    SET_FLAGS_NZ(result.timestop.nz_source);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickSpriteAnim_801BC24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24
call_battle_isPaused_battleObject_tickSpriteAnim_801BC24(void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24){(u32)(uintptr_t)result.game_state,
                                                                             result.paused == 0};
}

u32 battle_time_stop_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24
call_battle_isTimeStop_battleObject_tickSpriteAnim_801BC24(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24){4, result == 0};
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_tickSpriteAnim_801BC24(u32 animationIndex,
                                                                                ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_battleObject_tickSpriteAnim_801BC24(ObjectHeader *object) {
    return load_sprite_animation_data_sprite_loadAnimationData(object).palette_row;
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline u32 call_sprite_update(ObjectHeader *header) {
    return sprite_update_frame(header).palette_row;
}

#define OBJ_FLAG_HIDDEN 0x08 /* this bit set: the object is not animated */

/* Advance a battle object's sprite animation for this frame, unless the battle
 * is paused, the object is inactive or hidden, or time is stopped for an object
 * that does not ignore it.
 * Returns the flag bit that rejected the object, or else the value handed back
 * by the last game function called. */
u32 tick_battle_object_sprite_anim(BattleObject *obj) {
    call_battle_isPaused_result_battleObject_tickSpriteAnim_801BC24 paused =
        call_battle_isPaused_battleObject_tickSpriteAnim_801BC24();
    if (!paused.z) {
        return paused.value;
    }

    u8 flags = obj->Flags;
    if (!(flags & OBJECT_FLAG_ACTIVE)) {
        return OBJECT_FLAG_ACTIVE;
    }
    if (flags & OBJECT_FLAG_STOP_SPRITE_UPDATE) {
        return OBJ_FLAG_HIDDEN;
    }

    if (!(flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP)) { /* object keeps animating during time stop */
        call_battle_isTimeStop_result_battleObject_tickSpriteAnim_801BC24 timeStop =
            call_battle_isTimeStop_battleObject_tickSpriteAnim_801BC24();
        if (!timeStop.z) {
            return timeStop.value;
        }
    }

    u8 anim = obj->CurAnim;
    if (anim != obj->CurAnimCopy) {
        /* The animation changed: load the new one and remember it. */
        call_sprite_setAnimation_battleObject_tickSpriteAnim_801BC24(anim, (ObjectHeader *)obj);
        u32 loaded = call_sprite_loadAnimationData_battleObject_tickSpriteAnim_801BC24((ObjectHeader *)obj);
        obj->CurAnimCopy = obj->CurAnim;
        return loaded;
    }

    /* Same animation: advance it. */
    return call_sprite_update((ObjectHeader *)obj);
}

/* battleObject_tickSpriteAnim_801BC24(r5 = battle object) -> r1 */
Next battleObject_tickSpriteAnim_801BC24(void) {
    R1 = tick_battle_object_sprite_anim(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── UpdateBattleObjectSprite ── */
u32 battle_time_stop_flag(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    TIME_STOP_BATTLE_FLAG = 4, /* battle flags bit 2: a time stop is freezing the battle */
};

/* UpdateBattleObjectSprite: advance one battle object's sprite for this frame.
 *
 * The update is skipped when the object is inactive, has sprite updates disabled,
 * is caught by an active time stop (unless flagged to keep updating through it),
 * or has collision data with its animation locked (PreventAnim set). A changed
 * CurAnim is applied and cached in CurAnimCopy before the sprite is advanced.
 *
 * The result has the layout of sprite_update's. When the update is skipped, it
 * carries the last flag mask tested as the palette row, and the two values passed
 * in unchanged. */
SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value) {
    u8 flags = obj->Flags;

    if (!(flags & OBJECT_FLAG_ACTIVE)) {
        return (SpriteUpdateResult){0, OBJECT_FLAG_ACTIVE, kept_palette_record, kept_last_value, 0};
    }
    if (flags & OBJECT_FLAG_STOP_SPRITE_UPDATE) {
        return (SpriteUpdateResult){0, OBJECT_FLAG_STOP_SPRITE_UPDATE, kept_palette_record, kept_last_value, 0};
    }

    /* The last mask tested, which callers can still see if the update is skipped. */
    u32 tested_mask = OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    if (!(flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP)) {
        u32 battle_flags = battle_time_stop_flag();
        tested_mask = TIME_STOP_BATTLE_FLAG;
        if (battle_flags & TIME_STOP_BATTLE_FLAG) {
            return (SpriteUpdateResult){0, tested_mask, kept_palette_record, kept_last_value, 0};
        }
    }

    /* Objects with collision data and a locked animation do not animate. */
    if (obj->CollisionDataPtr != 0 && obj->PreventAnim != 0) {
        return (SpriteUpdateResult){0, tested_mask, kept_palette_record, kept_last_value, 0};
    }

    /* Apply a newly chosen animation, then advance the sprite one frame. */
    ObjectHeader *header = (ObjectHeader *)obj;
    u8 cur_anim = obj->CurAnim;
    if (cur_anim != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation(header, cur_anim);
        load_sprite_animation_data_sprite_loadAnimationData(header);
        /* re-read CurAnim: the animation calls may have changed it */
        obj->CurAnimCopy = obj->CurAnim;
    }
    return sprite_update_frame(header);
}

/* UpdateBattleObjectSprite(r5 = battle object) -> r1, r2, r3 */
Next UpdateBattleObjectSprite(void) {
    SpriteUpdateResult result = update_battle_object_sprite_UpdateBattleObjectSprite(G(BattleObject, R5), R2, R3);
    R1 = result.palette_row;
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_updateSpritePaused ── */

u32 battle_time_stop_flag(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    TIME_STOP_BATTLE_FLAG_object_updateSpritePaused = 0x4 /* battle flags bit 2: a time-stop holds the battle */
};

/* Step the sprite of a battle object whose logic is paused: adopt a newly selected
 * animation, then advance the sprite one frame. Inactive objects, and the whole
 * battle while a time-stop is active, leave memory untouched. */
void step_paused_sprite(BattleObject *obj) {
    if (!(obj->Flags & OBJECT_FLAG_ACTIVE) ||
        (battle_time_stop_flag() & TIME_STOP_BATTLE_FLAG_object_updateSpritePaused)) {
        return;
    }

    u8 anim = obj->CurAnim;
    if (anim != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, anim);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
        /* re-read CurAnim, as the original does: the animation calls may adjust it */
        obj->CurAnimCopy = obj->CurAnim;
    }

    sprite_update_frame((ObjectHeader *)obj);
}

void update_paused_object_sprite(BattleObject *obj) {
    step_paused_sprite(obj);
}

Next object_updateSpritePaused(void) {
    step_paused_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteAnimIfChanged_801BCD0 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* battleObject_updateSpriteAnimIfChanged_801BCD0: 0801BCD0-0801BCF4 THUMB, bn6f asm00_2.s:27348
 *
 * If the object's header flag bit 3 is set, skip the animation work. Otherwise, when the
 * current animation differs from the last one applied, load the new animation, remember it,
 * and then update the sprite.
 */

#define OBJECT_FLAG_SKIP_ANIM 0x08       /* header flag bit: skip the animation update */
#define ADDEND_CARRY_BIT      (1u << 31) /* x + x carries out when this bit of x is set */
#define ADDEND_SIGN_BIT       (1u << 30) /* this bit of x becomes the sign of x + x */

/* what the sprite update reports, member for member the layout of SpriteUpdateResult */
typedef struct {
    u32 resourceOffset; /* sub-frame resource offset */
    u32 paletteRow;     /* palette row index, also the source of N and Z */
    u32 paletteRecord;  /* address of the palette record */
    u32 lastValue;      /* last value the sprite update leaves */
    u32 carryAddend;    /* x such that x + x gives the C and V it leaves */
} SpriteFrameInfo;

/* obj and objAddr are the same object: obj for its fields, objAddr for the sprite calls.
 * The palette record, last value, carry and overflow passed in are kept when skipping. */
SpriteAnimRefresh refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(
    BattleObject *obj, ObjectHeader *objAddr, u32 paletteRecord, u32 lastUpdateValue, bool carry, bool overflow) {
    SpriteAnimRefresh res;
    u8 objFlags = obj->Flags;

    /* Skip path: the flag test left a nonzero result, and C and V stay as they were. */
    if (objFlags & OBJECT_FLAG_STOP_SPRITE_UPDATE) {
        res.update.firstValue = objFlags;
        res.update.secondValue = OBJECT_FLAG_SKIP_ANIM;
        res.update.flagResult = OBJECT_FLAG_SKIP_ANIM;
        res.paletteRecord = paletteRecord;
        res.lastUpdateValue = lastUpdateValue;
        res.carryAddend = (carry ? ADDEND_CARRY_BIT : 0) | (carry != overflow ? ADDEND_SIGN_BIT : 0);
        return res;
    }

    /* Apply the new animation only when it differs from the last one applied. */
    u8 curAnim = obj->CurAnim;
    u8 curAnimCopy = obj->CurAnimCopy;
    if (curAnim != curAnimCopy) {
        set_sprite_animation_sprite_setAnimation(objAddr, curAnim);
        load_sprite_animation_data_sprite_loadAnimationData(objAddr);
        obj->CurAnimCopy = obj->CurAnim;
    }

    SpriteUpdateResult frame;
    frame = sprite_update_frame(objAddr);
    res.update.firstValue = frame.sub_frame_offset;
    res.update.secondValue = frame.palette_row;
    res.update.flagResult = frame.palette_row;
    res.paletteRecord = frame.palette_record;
    res.lastUpdateValue = frame.last_sub_frame;
    res.carryAddend = frame.carry_overflow;
    return res;
}

AnimUpdateResult battleObject_updateSpriteAnimIfChanged(BattleObject *obj, ObjectHeader *objAddr) {
    return refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(obj, objAddr, 0, 0, false, false)
        .update;
}

/* battleObject_updateSpriteAnimIfChanged_801BCD0(r5 = object) -> r0 r1 r2 r3 nz c v */
Next battleObject_updateSpriteAnimIfChanged_801BCD0(void) {
    SpriteAnimRefresh res = refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(
        G(BattleObject, R5), G(ObjectHeader, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = res.update.firstValue;
    R1 = res.update.secondValue;
    R2 = res.paletteRecord;
    R3 = res.lastUpdateValue;
    SET_FLAGS_ADD(res.carryAddend, res.carryAddend);
    SET_FLAGS_NZ(res.update.flagResult);
    RETURN_TO_CALLER();
}

/* ── battleObject_animationAndSpriteUpdate_801BCF4 ── */
BattlePauseQuery query_battle_paused(void);
u32 battle_time_stop_flag(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Per-frame sprite update for one battle object: load a new animation if the
 * object's current one changed, then advance the sprite. Skipped while the
 * battle is paused or time is stopped (unless the object's flags exempt it),
 * for objects without an animated sprite or with updates frozen, and for
 * collidable objects whose current animation is locked. */
void battle_object_update_sprite_battleObject_animationAndSpriteUpdate_801BCF4(BattleObject *obj) {
    if (query_battle_paused().paused != 0) {
        return;
    }

    u8 flags = obj->Flags;
    if (!(flags & OBJECT_FLAG_ACTIVE)) {
        return;
    }
    if (flags & OBJECT_FLAG_STOP_SPRITE_UPDATE) {
        return;
    }
    if (!(flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP) && /* set: keeps animating while time is stopped */
        battle_time_stop_flag() != 0) {                  /* set: keeps animating while time is stopped */
        return;
    }

    /* Only objects with collision data can lock their animation. */
    if (obj->CollisionDataPtr != 0 && obj->PreventAnim != 0) {
        return;
    }

    ObjectHeader *header = (ObjectHeader *)obj;
    u8 anim = obj->CurAnim;
    if (anim != obj->CurAnimCopy) {
        set_sprite_animation_sprite_setAnimation(header, anim);
        load_sprite_animation_data_sprite_loadAnimationData(header);
        /* Re-read CurAnim: the sprite calls may have touched it. */
        obj->CurAnimCopy = obj->CurAnim;
    }

    sprite_update_frame(header);
}

/* battleObject_animationAndSpriteUpdate_801BCF4(r5 = battle object) -> r5 (unchanged) */
Next battleObject_animationAndSpriteUpdate_801BCF4(void) {
    u32 object = R5;
    battle_object_update_sprite_battleObject_animationAndSpriteUpdate_801BCF4(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelEffects_801BD3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_object_getAllianceDirection(u32 alliance) {
    u32 result = alliance_direction_offset(alliance);
    return 0u - result;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum {
    PANEL_LIST_END = 0x7F,        /* terminator of a panel offset list */
    PANEL_SPEC_ALL_PANELS = 0x80, /* spec bit 7: scan the whole field by panel flags */
    PANEL_SPEC_INDEX = 0x7F,      /* spec bits 0-6: offset list or flag filter index */
    PANEL_OFFSET_PAIR_BYTES = 2,  /* one list entry: signed dx, then signed dy */
    FIELD_COLUMNS = 6,
    FIELD_ROWS = 3
};

/* Spawn an effect object at the screen position of a panel. */
static void spawn_effect_on_panel(u32 panelX, u32 panelY, u32 spawnArg, u32 effect) {
    call_object_getCoordinatesForPanels_result pos = call_object_getCoordinatesForPanels(panelX, panelY);
    spawn_effect_object_0(pos.x, pos.y, spawnArg, effect);
}

/* Spawn `effect` on a set of panels chosen by `spec`:
 *  - bit 7 clear, index 0: nothing;
 *  - bit 7 clear: each valid panel of an offset list around (panelX, panelY),
 *    with X offsets mirrored to the object's alliance;
 *  - bit 7 set: every panel of the field that passes a panel flag filter. */
void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result) {
    u32 direction = call_object_getAllianceDirection(object);
    u32 index = spec & PANEL_SPEC_INDEX;

    result->panelY = panelY;
    result->effectOrRequired = effect;

    if (!(spec & PANEL_SPEC_ALL_PANELS)) {
        u32 offset = 0;

        if (index != 0) {
            /* list of signed (dx, dy) pairs */
            s8 *list = PanelOffsetListsPointerTable[index];
            s32 dx;

            while ((dx = list[offset]) != PANEL_LIST_END) {
                u32 x = panelX + dx * direction;
                u32 y = panelY + list[offset + 1];
                offset += PANEL_OFFSET_PAIR_BYTES;

                if (call_object_isValidPanel(x, y) != 0) {
                    spawn_effect_on_panel(x, y, listSpawnArg, effect);
                }
            }
        }
        result->specOrForbidden = offset;
    } else {
        /* 8-byte filter entry: required and forbidden panel flags */
        const Rec_byte_8019C34 *filter = &byte_8019C34[index];
        u32 required = filter->unk_00;
        u32 forbidden = filter->unk_04;
        u32 x, y;

        for (y = FIELD_ROWS; y != 0; y--) {
            for (x = FIELD_COLUMNS; x != 0; x--) {
                if (call_object_checkPanelParameters(x, y, required, forbidden) != 0) {
                    spawn_effect_on_panel(x, y, 0, effect);
                }
            }
        }
        result->panelY = 0;
        result->effectOrRequired = required;
        result->specOrForbidden = forbidden;
    }
}

/* Spawn the panel effects and return the values left for the caller. */
PanelEffectsResult panel_effects_values(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg) {
    PanelEffectsResult result;
    spawn_panel_effects(panelX, panelY, effect, spec, object, listSpawnArg, &result);
    return result;
}

/* battleObject_spawnPanelEffects_801BD3C(r0 = panel X, r1 = panel Y, r2 = effect, r3 = panel spec,
 *             r4 = object, r7 = spawn argument for list effects) */
Next battleObject_spawnPanelEffects_801BD3C(void) {
    u32 object = R4, caller_r5 = R5; /* spawning can change these; the caller gets them back */
    PanelEffectsResult result = panel_effects_values(R0, R1, R2, R3, object, R7);
    R1 = result.panelY;
    R2 = result.effectOrRequired;
    R3 = result.specOrForbidden;
    R4 = object;
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── AddRandomVarianceToTwoCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

/* Jitter two coordinates by a random amount whose range is set by mask.
 * The RNG value is ANDed with mask (low half for x, high half for y), and
 * half of mask is subtracted, so each offset lies in [-(mask>>1), mask-(mask>>1)].
 * Each offset is shifted into the high 16 bits before it is added.
 * The four kept values are passed in and returned unchanged, because the
 * GetRNG call may leave the caller's values modified. */

VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d) {
    u32 rng = call_GetRNG();
    u32 half = mask >> 1;

    VarianceResult out;
    out.x = x + ((((rng & mask) - half)) << 16);
    out.y = y + ((((((rng >> 16) & mask) - half)) << 16));
    out.kept_a = kept_a;
    out.kept_b = kept_b;
    out.kept_c = kept_c;
    out.kept_d = kept_d;
    return out;
}

/* AddRandomVarianceToTwoCoords: r0 = mask, r1 = x, r3 = y -> r1 = x', r3 = y' */
Next AddRandomVarianceToTwoCoords(void) {
    VarianceResult v = add_random_variance_to_two_coords(R1, R3, R0, R2, R4, R6, R7);
    R1 = v.x;
    R2 = v.kept_a;
    R3 = v.y;
    R4 = v.kept_b;
    R6 = v.kept_c;
    R7 = v.kept_d;
    RETURN_TO_CALLER();
}

/* ── calc8DirBitmaskTowardsPoint_801BE04 ── */
/* Direction bits of the 8-way mask: one bit per step along each axis. */
static const u32 DIR_PLUS_X_BIT = 0x08;
static const u32 DIR_MINUS_X_BIT = 0x04;
static const u32 DIR_PLUS_Y_BIT = 0x02;
static const u32 DIR_MINUS_Y_BIT = 0x01;

/* Direction helper: compares one axis and returns the bit for "greater",
 * the bit for "less", or 0 when equal. Signed, like the original's bgt/blt. */
static u32 axis_direction_bits(s32 from, s32 to, u32 greaterBit, u32 lessBit) {
    if (from > to) {
        return greaterBit;
    }
    if (from < to) {
        return lessBit;
    }
    return 0;
}

/* Returns an 8-direction bitmask pointing from (fromX, fromY) toward (toX, toY).
 * Bits combine for diagonals. */
u32 calc8DirBitmaskTowardsPoint(s32 fromX, s32 fromY, s32 toX, s32 toY) {
    u32 horizontalBits = axis_direction_bits(fromX, toX, DIR_PLUS_X_BIT, DIR_MINUS_X_BIT);
    u32 verticalBits = axis_direction_bits(fromY, toY, DIR_PLUS_Y_BIT, DIR_MINUS_Y_BIT);
    return horizontalBits | verticalBits;
}

/* calc8DirBitmaskTowardsPoint_801BE04(r0 = fromX, r1 = fromY, r2 = toX, r3 = toY) -> r0 */
Next calc8DirBitmaskTowardsPoint_801BE04(void) {
    R0 = calc8DirBitmaskTowardsPoint((s32)R0, (s32)R1, (s32)R2, (s32)R3);
    RETURN_TO_CALLER();
}

/* ── nullsub_10 ── */
/* nullsub_10 (0801BE28): empty routine. The original is just "mov pc, lr",
 * so it leaves every register and flag unchanged and returns to the caller. */
void nullsub_10_body(void) {
    /* Nothing to do. */
}

/* nullsub_10: no inputs, no outputs. */
Next nullsub_10(void) {
    nullsub_10_body();
    RETURN_TO_CALLER();
}

/* ── battle_setupObjectSpriteAnim ── */
/*
 * battle_setupObjectSpriteAnim: Loads a sprite and its animation data onto the battle object in r5 from a
 * packed word argument, then applies the shadow flag and current facing flip.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801BE2A-0801BE70 THUMB, bn6f asm00_2.s:28169). Contract: inputs r0 r5 lr; outputs v r2 r3 r4 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setupObjectSpriteAnim_typed) */
static Next L_battle_setupObjectSpriteAnim(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r6 = R6, r7 = R7, lr = LR, c = cpu.c;
    /* 0801BE2A: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0801BE2C: mov r6, r0 */
    r6 = r0;
    /* 0801BE2E: mov r0, #0x80 */
    r0 = 0x80;
    /* 0801BE30: lsl r1, r6, #0x10 */
    r1 = (r6 << 16);
    /* 0801BE32: lsr r1, r1, #0x18 */
    r1 = (r1 >> 24);
    /* 0801BE34: lsl r2, r6, #0x18 */
    r2 = (r6 << 24);
    /* 0801BE36: lsr r2, r2, #0x18 */
    r2 = (r2 >> 24);
    /* 0801BE38: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x801BE3C | 1u;
        CALL_LEAF(sprite_load, 0x801BE3C);
        SYNC_CHECK(0x801BE3C, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x801BE3C);
    }
    /* 0801BE3C: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x801BE40 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x801BE40);
        SYNC_CHECK(0x801BE40, R5, R6, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801BE40);
    }
    /* 0801BE40: lsr r0, r6, #0x18 */
    r0 = (r6 >> 24);
    /* 0801BE42: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0801BE4C;
    }
    /* 0801BE44: beq loc_801BE4C */
    /* 0801BE46: bl sprite_hasShadow */
    {
        SYNC_SNAP(R2, R5, R6, R7) LR = (u32)0x801BE4A | 1u;
        CALL_LEAF(sprite_hasShadow, 0x801BE4A);
        SYNC_CHECK(0x801BE4A, R2, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x801BE4A);
    }
    /* 0801BE4A: b loc_801BE50 */
    goto L_0801BE50;
L_0801BE4C:;
    /* 0801BE4C: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R5, R6, R7) LR = (u32)0x801BE50 | 1u;
        CALL_LEAF(sprite_noShadow, 0x801BE50);
        SYNC_CHECK(0x801BE50, R2, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x801BE50);
    }
L_0801BE50:;
    /* 0801BE50: lsl r0, r6, #8 */
    r0 = (r6 << 8);
    /* 0801BE52: lsr r0, r0, #0x18 */
    {
        u32 t = (r0 >> 24);
        c = ((r0 >> 23) & 1);
        r0 = t;
    }
    /* 0801BE54: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 0801BE56: mov r0, #0xff */
    r0 = 0xFF;
    /* 0801BE58: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 0801BE5A: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R5, R6, R7) LR = (u32)0x801BE5E | 1u;
        CALL_LEAF(object_getFlip, 0x801BE5E);
        SYNC_CHECK(0x801BE5E, R2, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801BE5E);
    }
    /* 0801BE5E: bl sprite_setFlip */
    {
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x801BE62 | 1u;
        CALL_LEAF(sprite_setFlip, 0x801BE62);
        SYNC_CHECK(0x801BE62, R5, R6, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801BE62);
    }
    /* 0801BE62: mov r0, #1 */
    r0 = 1;
    /* 0801BE64: pop {r6,r7,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_setupObjectSpriteAnim_typed(u32 packed_byte0, u32 a5) {
    R0 = packed_byte0;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_setupObjectSpriteAnim);
    LR = return_address;
}

/*
 * battle_setupObjectSpriteAnim(r0 = packed_byte0, r5 = a5) -> nothing. The other results its contract lists (v
 * r2 r3 r4 r5 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_setupObjectSpriteAnim(void) {
    battle_setupObjectSpriteAnim_typed(R0, R5);
    return DONE;
}
