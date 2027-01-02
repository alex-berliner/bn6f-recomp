/*
 * battle/chips/double_beast.c
 * The DblBeast chip with both beasts.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x33_80C1A10 ── */
/* the handlers of off_80C1A28 (typed functions, called directly) */
void init_enemy438(BattleObject *obj);
void run_current_action_battle_objectRunCurrentAction(BattleObject *object, u32 sound_param, bool carry, bool overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Selectors of off_80C1A28 (a byte offset; the ROM words, in order: 0x080c1a35, 0x080c1a7d, 0x08003459). */
/* Per-frame update of a battle object: run the handler for its current state
 * (init, run current action, or free memory), then update its sprite, honouring timestop.
 * The state byte is already a byte offset into the handler table (0, 4, 8). */
static void update_battle_object_t1_0x33_80C1A10(BattleObject *object, u32 palette_record, u32 last_value, bool carry,
                                                 bool overflow) {
    /* State handler table, indexed by the state byte offset */
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_enemy438(object);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_battle_objectRunCurrentAction(object, 0, false, false);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf000b500) */
        break;
    }
    advance_sprite_timestop((ObjectHeader *)object, (ObjectHeader *)object, object, palette_record, last_value, carry,
                            overflow);
}

/* t1_0x33_80C1A10(r5 = battle object) */
Next t1_0x33_80C1A10(void) {
    u32 saved_r4 = R4;
    update_battle_object_t1_0x33_80C1A10(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initEnemy438 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontAlignment align_to_related_object_front(BattleObject *obj);
/* generated wrapper: battle_alignToRelatedObjectFront calls its typed function align_to_related_object_front directly (C values, no guest registers) */
static inline void call_battle_alignToRelatedObjectFront_battle_initEnemy438(BattleObject *obj) {
    align_to_related_object_front(obj);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battle_initEnemy438(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_initEnemy438(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initEnemy438(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initEnemy438(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_initEnemy438(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_initEnemy438(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

enum {
    ENEMY438_SPRITE_LOAD_FLAGS = 0x80,
    ENEMY438_SPRITE_CATEGORY = 0,
    ENEMY438_SPRITE_INDEX = 0xB,
    ENEMY438_NAME_ID = 0x1B6
};

/* Set up enemy 438's battle object: line it up in front of its related object, load its sprite (no
 * shadow, animation 0, palette 0, facing its side) and move it to the update state. */
void init_enemy438(BattleObject *obj) {
    call_battle_alignToRelatedObjectFront_battle_initEnemy438(obj);

    load_object_sprite_sprite_load(ENEMY438_SPRITE_LOAD_FLAGS, ENEMY438_SPRITE_CATEGORY, ENEMY438_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battle_initEnemy438((ObjectHeader *)obj);
    call_sprite_noShadow_battle_initEnemy438((ObjectHeader *)obj);

    /* start on animation 0 */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_battle_initEnemy438(0, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battle_initEnemy438((ObjectHeader *)obj);

    call_sprite_setPalette_battle_initEnemy438(0, (ObjectHeader *)obj);
    u32 flip = call_object_getFlip_battle_initEnemy438(obj);
    call_sprite_setFlip_battle_initEnemy438(flip, (uintptr_t)obj);

    obj->NameID = ENEMY438_NAME_ID;
    obj->Param3 = 0;

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initEnemy438(r5 = battle object) */
Next battle_initEnemy438(void) {
    init_enemy438(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectRunCurrentAction ── */
void play_sfx_then_end(BattleObject *object, u32 sound_param);
void update_panel_count_wait(BattleObject *obj);
AttackUpdateResult_sub_80C1B2E update_attack_sub_80C1B2E(BattleObject *object);
WaitResult_sub_80C1BC8 wait_then_change_action_sub_80C1BC8(BattleObject *object, bool carry, bool overflow);
DashMoveResult enemy_dash_move_update(BattleObject *obj);
void wait_30_frames_then_action_18(BattleObject *obj, bool carry, bool overflow);
void update_dim_attack(BattleObject *object, u32 sound_param);
void delay_then_set_action_20(BattleObject *object);
SlamResult step_slam_attack(BattleObject *obj, u32 r1);
void despawn_object_object_stateDespawn(BattleObject *object);

/* Byte offsets into the action handler table, as stored in CurAction. */
enum {
    ACTION_PLAY_SFX_THEN_END = 0x0,
    ACTION_PANEL_COUNT_WAIT = 0x4,
    ACTION_PATTERN_PANEL_ATTACK = 0x8,
    ACTION_WAIT_THEN_NEXT = 0xC,
    ACTION_DASH_MOVE = 0x10,
    ACTION_WAIT_THEN_DIM_ATTACK = 0x14,
    ACTION_DIM_ATTACK = 0x18,
    ACTION_DELAY_THEN_SLAM = 0x1C,
    ACTION_SLAM_ATTACK = 0x20,
    ACTION_DESPAWN = 0x24
};

/* Run one frame of the battle object's current action.
 * CurAction is a byte offset into the handler table (a multiple of 4). */
void run_current_action_battle_objectRunCurrentAction(BattleObject *object, u32 sound_param, bool carry,
                                                      bool overflow) {
    u32 action = object->CurAction;
    u32 handler_address = off_80C1A90[action / sizeof(*off_80C1A90)];

    switch (action) {
    case ACTION_PLAY_SFX_THEN_END:
        play_sfx_then_end(object, sound_param);
        break;
    case ACTION_PANEL_COUNT_WAIT:
        update_panel_count_wait(object);
        break;
    case ACTION_PATTERN_PANEL_ATTACK:
        update_attack_sub_80C1B2E(object);
        break;
    case ACTION_WAIT_THEN_NEXT:
        wait_then_change_action_sub_80C1BC8(object, carry, overflow);
        break;
    case ACTION_DASH_MOVE:
        enemy_dash_move_update(object);
        break;
    case ACTION_WAIT_THEN_DIM_ATTACK:
        wait_30_frames_then_action_18(object, carry, overflow);
        break;
    case ACTION_DIM_ATTACK:
        update_dim_attack(object, sound_param);
        break;
    case ACTION_DELAY_THEN_SLAM:
        delay_then_set_action_20(object);
        break;
    case ACTION_SLAM_ATTACK:
        /* the slam step also receives its own table entry */
        step_slam_attack(object, handler_address);
        break;
    case ACTION_DESPAWN:
        despawn_object_object_stateDespawn(object);
        break;
    default:
        break; /* past the end of the table: not a valid action */
    }
}

/* battle_objectRunCurrentAction(r5 = battle object) */
Next battle_objectRunCurrentAction(void) {
    u32 saved_r4 = R4;
    run_current_action_battle_objectRunCurrentAction(G(BattleObject, R5), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_objectPhasePlaySfxThenEnd ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    PHASE_SFX = 0x94,                                       /* sound effect played when the phase starts */
    PHASE_WAIT_FRAMES_battle_objectPhasePlaySfxThenEnd = 3, /* frames to wait before the next action */
};

/* Object phase: on the first frame, switch to animation 3, make the object visible and play a sound.
 * Then count down 3 frames and move on to action 4. */
void play_sfx_then_end(BattleObject *object, u32 sound_param) {
    u32 timer;

    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
        object->Flags |= OBJECT_FLAG_VISIBLE;
        play_sound_effect(PHASE_SFX, sound_param);
        object->Timer = PHASE_WAIT_FRAMES_battle_objectPhasePlaySfxThenEnd;
        return;
    }

    timer = object->Timer;
    object->Timer = timer - 1;
    if (timer > 1) {
        return;
    }

    /* Time is up: next action, starting again from phase 0. */
    object->CurAction = CUR_ACTION_WAIT_ANIM;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* Battle object phase handler: passes the object and the sound argument on to the typed code. */
Next battle_objectPhasePlaySfxThenEnd(void) {
    play_sfx_then_end(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_panelCountWaitStep_80C1AEE ── */
void count_panels_for_alliance_side(BattleObject *obj);

enum { PANEL_COUNT_WAIT_FRAMES = 30 };

/* Battle object action: on the first frame, count the panels for the object's
 * side and start a 30-frame wait. When the wait ends, move on to action 8 if
 * any panels were counted (Param2), otherwise to action 0x24. */
void update_panel_count_wait(BattleObject *obj) {
    s32 frames_left;

    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = 0;
        count_panels_for_alliance_side(obj);
        obj->Param1 = 0;
        obj->Timer = PANEL_COUNT_WAIT_FRAMES;
        return;
    }

    frames_left = obj->Timer - 1;
    obj->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    if (obj->Param2 != 0) {
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
    } else {
        obj->CurAction = CUR_ACTION_PANEL_COUNT_WAIT;
    }
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_panelCountWaitStep_80C1AEE(r5 = battle object) */
Next battleObject_panelCountWaitStep_80C1AEE(void) {
    update_panel_count_wait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runPatternPanelAttackAction_80C1B2E ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void spawn_front_panel_effect_battle_spawnEffectOnFrontPanel(BattleObject *object, BattleObject *object_addr);
PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4(
    u32 pattern_id, BattleObject *obj);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
void reset_battle_object_phase(BattleObject *battle_object);
DimmingRegionResult spawn_front_dimming_region(u32 variant, BattleObject *obj);

enum {
    ATTACK_DURATION_sub_80C1B2E = 30,
    ATTACK_EFFECT_TIME = 18, /* timer value at which the front-panel effect appears */
    ATTACK_ANIM_sub_80C1B2E = 5,
    ATTACK_START_SOUND = 0xB0,
    ATTACK_NEXT_ACTION_sub_80C1B2E = 0xC,
    ATTACK_OBJECT_PARAMS = 0x10C03,
    ATTACK_OBJECT_GROUND_Z = 0,
    ATTACK_TARGET_PATTERN = 0,
    ATTACK_DIMMING_VARIANT = 0,
    ATTACK_NO_TARGET = 1 /* Param3 value: no panel was found */
};

/* Operands whose sum produces the wanted carry and overflow. */
#define SMALLEST_SIGNED  0x80000000u
#define LARGEST_SIGNED   0x7FFFFFFFu
#define LARGEST_UNSIGNED 0xFFFFFFFFu

static AttackUpdateResult_sub_80C1B2E make_result(u32 value, bool negative, bool zero, bool carry, bool overflow) {
    AttackUpdateResult_sub_80C1B2E result = {value};

    if (carry && overflow) {
        result.addA = SMALLEST_SIGNED;
        result.addB = SMALLEST_SIGNED;
    } else if (carry) {
        result.addA = LARGEST_UNSIGNED;
        result.addB = 1;
    } else if (overflow) {
        result.addA = LARGEST_SIGNED;
        result.addB = 1;
    } else {
        result.addA = 0;
        result.addB = 0;
    }

    if (zero) {
        result.nzValue = 0;
    } else if (negative) {
        result.nzValue = SMALLEST_SIGNED;
    } else {
        result.nzValue = 1;
    }

    return result;
}

/* Leave the attack: switch to the follow-up action and reset its phase. */
static AttackUpdateResult_sub_80C1B2E end_attack(BattleObject *object, bool carry) {
    object->Param3 = 0;
    object->CurAction = ATTACK_NEXT_ACTION_sub_80C1B2E;
    object->CurPhaseAndPhaseInitialized = 0;
    return make_result(0, false, true, carry, false);
}

/* First frame: pick a panel, move there, reserve it and spawn the attack object.
 * If no panel is found, Param3 is set so the action ends when the timer runs out. */
static AttackUpdateResult_sub_80C1B2E start_attack(BattleObject *object) {
    object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    object->Timer = ATTACK_DURATION_sub_80C1B2E;

    PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 target =
        pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4(ATTACK_TARGET_PATTERN, object);
    if (target.x == 0) {
        object->Param3 = ATTACK_NO_TARGET;
        return make_result(ATTACK_NO_TARGET, false, false, false, false);
    }

    object->DirectionFlip = target.tag;
    object->PanelX = target.x;
    object->PanelY = target.y;
    set_coordinates_from_panels(object);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    object->FuturePanelX = panelX;
    object->FuturePanelY = panelY;
    reserve_panel_result reserved = reserve_panel(panelX, panelY, (ObjectHeader *)object);

    object->CurAnim = ATTACK_ANIM_sub_80C1B2E;
    play_sound_effect(ATTACK_START_SOUND, reserved.panel_flags_or_reserver);

    /* The X and Y arguments are whatever the panel reservation left behind. */
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawned =
        spawn_temp_attack(reserved.object_flags, reserved.panel_flags_or_reserver, ATTACK_OBJECT_GROUND_Z,
                          ATTACK_OBJECT_PARAMS, object, &object->ExtraWord64, ATTACK_START_SOUND);

    return make_result((uintptr_t)spawned.object, (s32)spawned.nz_value < 0, spawned.nz_value == 0, spawned.c_flag,
                       false);
}

/* One frame of the attack. */
AttackUpdateResult_sub_80C1B2E update_attack_sub_80C1B2E(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        return start_attack(object);
    }

    s32 timer = object->Timer - 1;
    object->Timer = timer;

    /* No target was found: just wait out the timer. */
    if (object->Param3 != 0) {
        bool noBorrow = timer >= 0;
        if (timer > 0) {
            return make_result(timer, false, false, noBorrow, false);
        }
        return end_attack(object, noBorrow);
    }

    if (timer == ATTACK_EFFECT_TIME) {
        spawn_front_panel_effect_battle_spawnEffectOnFrontPanel(object, object);
        DimmingRegionResult dimming = spawn_front_dimming_region(ATTACK_DIMMING_VARIANT, object);
        return make_result((uintptr_t)dimming.region, (s32)dimming.cmp < 0, dimming.cmp == 0, true, false);
    }

    if (timer > 0) {
        return make_result(timer, false, false, true, false);
    }

    /* Attack finished */
    object->CurAnim = 0;
    reset_battle_object_phase(object->ExtraObject64);
    return end_attack(object, true);
}

Next battleObject_runPatternPanelAttackAction_80C1B2E(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    update_attack_sub_80C1B2E(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_waitFramesThenNextAction_80C1BC8 ── */
/* Number of frames the object waits before moving to its next action. */
#define WAIT_FRAMES_sub_80C1BC8 0x1E
/* PhaseInitialized value once the wait has been set up. */
/* CurAction the object switches to when the wait is over. */
#define ACTION_AFTER_WAIT_sub_80C1BC8 0x10
#define ADD_OPERAND_SIGN_BIT          0x80000000u
#define ADD_OPERAND_ALL_BUT_SIGN_BIT  0x7FFFFFFFu
#define ADD_OPERAND_ALL_ONES          0xFFFFFFFFu

static void set_carry_overflow_sub_80C1BC8(WaitResult_sub_80C1BC8 *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->flag_lhs = ADD_OPERAND_SIGN_BIT;
        result->flag_rhs = ADD_OPERAND_SIGN_BIT;
    } else if (carry) {
        result->flag_lhs = ADD_OPERAND_ALL_ONES;
        result->flag_rhs = 1;
    } else if (overflow) {
        result->flag_lhs = ADD_OPERAND_ALL_BUT_SIGN_BIT;
        result->flag_rhs = 1;
    } else {
        result->flag_lhs = 0;
        result->flag_rhs = 0;
    }
}

/* Battle object action: wait 30 frames, then switch to the next action.
 * The first call only starts the timer, and leaves carry and overflow as they were. */
WaitResult_sub_80C1BC8 wait_then_change_action_sub_80C1BC8(BattleObject *object, bool carry, bool overflow) {
    WaitResult_sub_80C1BC8 result;

    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->Timer = WAIT_FRAMES_sub_80C1BC8;
        result.value = WAIT_FRAMES_sub_80C1BC8;
        set_carry_overflow_sub_80C1BC8(&result, carry, overflow);
        return result;
    }

    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;

    /* Flags of the countdown: no borrow unless the timer was already 0; never overflows. */
    set_carry_overflow_sub_80C1BC8(&result, timer >= 1, false);

    if ((s32)remaining > 0) {
        result.value = remaining;
        return result;
    }

    /* Wait is over: start the next action from its first phase. */
    object->CurAction = ACTION_AFTER_WAIT_sub_80C1BC8;
    object->CurPhaseAndPhaseInitialized = 0;
    result.value = 0;
    return result;
}

/* battleObject_waitFramesThenNextAction_80C1BC8(battle object argument) */
Next battleObject_waitFramesThenNextAction_80C1BC8(void) {
    WaitResult_sub_80C1BC8 result =
        wait_then_change_action_sub_80C1BC8(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_enemyDashMoveUpdate ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4(
    u32 pattern_id, BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
DimmingRegionResult spawn_front_dimming_region(u32 variant, BattleObject *obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void reset_battle_object_phase(BattleObject *battle_object);
FrontAlignment align_to_related_object_front(BattleObject *obj);

enum {
    DASH_TARGET_PATTERN = 1,      /* panel pattern that picks the dash destination */
    DASH_ATTACK_Z = 0,            /* the dash attack is spawned at ground height */
    DASH_ATTACK_PARAMS = 0x10120, /* parameters of the attack object that goes with the dash */
    DASH_DIMMING_VARIANT = 1,     /* damage variant of the dimming region in front */
    DASH_SOUND = 0xF0
};

/* First tick: pick the destination panel, jump there and spawn the dash attack. */
static void dash_move_start(BattleObject *obj) {
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    remove_panel_reserve(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);

    PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 target =
        pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4(DASH_TARGET_PATTERN, obj);
    if (target.x == 0) {
        /* no panel to dash to: just line up in front of the related object */
        obj->Param3 = 1;
        align_to_related_object_front(obj);
        return;
    }

    /* move onto the target panel and reserve it */
    obj->DirectionFlip = target.tag;
    obj->PanelX = target.x;
    obj->PanelY = target.y;
    set_coordinates_from_panels(obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    obj->FuturePanelX = panelX;
    obj->FuturePanelY = panelY;
    reserve_panel_result reserved = reserve_panel(panelX, panelY, (ObjectHeader *)obj);

    obj->CurAnim = CUR_ANIM_DELAY;
    spawn_temp_attack(reserved.object_flags, reserved.panel_flags_or_reserver, DASH_ATTACK_Z, DASH_ATTACK_PARAMS, obj,
                      &obj->ExtraWord64, CUR_ANIM_DELAY);
    DimmingRegionResult region = spawn_front_dimming_region(DASH_DIMMING_VARIANT, obj);
    play_sound_effect(DASH_SOUND, region.aux2);

    obj->Timer2 = BATTLE_OBJ_TIMER2_WAIT_DELAY;
}

/* Leave the dash: go to the move-finish action, restarting its phases. */
static void dash_move_finish(BattleObject *obj) {
    obj->Param3 = 0;
    obj->CurAction = CUR_ACTION_MOVE_FINISH;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Per-frame update of an enemy's dash move. */
static void dash_move_update(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        dash_move_start(obj);
        return;
    }

    /* without a target panel, only the timer is waited out */
    bool hasNoTarget = obj->Param3 != 0;
    if (obj->Timer-- > 1) {
        /* still dashing: run the periodic effect each time its timer expires */
        if (!hasNoTarget && obj->Timer2-- <= 1) {
            obj->Timer2 = BATTLE_OBJ_TIMER2_WAIT_DELAY;
            spawn_front_dimming_region(DASH_DIMMING_VARIANT, obj);
        }
        return;
    }

    if (!hasNoTarget) {
        obj->CurAnim = 0;
        reset_battle_object_phase(obj->ExtraObject64);
    }
    dash_move_finish(obj);
}

/* Enemy dash move update for C callers; they make no use of the result. */
DashMoveResult enemy_dash_move_update(BattleObject *obj) {
    dash_move_update(obj);
    return (DashMoveResult){0};
}

/* battle_enemyDashMoveUpdate(r5 = battle object) */
Next battle_enemyDashMoveUpdate(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7; /* callees may change these; the original keeps them */
    dash_move_update(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_wait30FramesThenAction18 ── */

enum { WAIT_FRAMES_object_wait30FramesThenAction18 = 30, ACTION_AFTER_WAIT_object_wait30FramesThenAction18 = 0x18 };

/* First call: start a 30-frame timer. Later calls: count it down, and once it
 * runs out switch the object to action 0x18, restarting its phase. */
void wait_30_frames_then_action_18(BattleObject *obj, bool carry, bool overflow) {
    u32 timer;

    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->Timer = WAIT_FRAMES_object_wait30FramesThenAction18;
        return;
    }

    timer = obj->Timer;
    obj->Timer = timer - 1;

    if (timer <= 1) {
        obj->CurAction = ACTION_AFTER_WAIT_object_wait30FramesThenAction18;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next object_wait30FramesThenAction18(void) {
    wait_30_frames_then_action_18(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_runDimAttackStep_80C1CC4 ── */
FrontAlignment align_to_related_object_front(BattleObject *obj);
PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4(
    u32 pattern_id, BattleObject *obj);
void reset_battle_object_phase(BattleObject *battle_object);
SetField11Result set_entity_field_11_ff(BattleObject *entity, u32 currentValue);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
DimmingRegionResult_object_spawnDimmingRegionUpToBlockedPanel spawn_dimming_region_at_blocked_panel(
    BattleObject *object, u32 *lookup_routine_or_region_aux, u32 *panel_index_or_element);

enum {
    DIM_ATTACK_PANEL_PATTERN = 2,
    DIM_ATTACK_FIRST_PARAMS = 0x10B06, /* the two temporary attack objects */
    DIM_ATTACK_SECOND_PARAMS = 0x10005,
    DIM_ATTACK_SOUND = 0xB9
};

/* First frame: move to the target panel and launch the attack. Without a panel to go to, line up with the related
 * object and mark that in Param3. */
static void start_dim_attack(BattleObject *object) {
    object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    object->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    remove_panel_reserve(object->FuturePanelX, object->FuturePanelY, (uintptr_t)object);
    PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 target =
        pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4(DIM_ATTACK_PANEL_PATTERN, object);
    if (target.x == 0) {
        object->Param3 = 1;
        align_to_related_object_front(object);
        return;
    }
    object->DirectionFlip = target.tag;
    object->PanelX = target.x;
    object->PanelY = target.y;
    set_coordinates_from_panels(object);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
    object->FuturePanelX = object->PanelX;
    object->FuturePanelY = object->PanelY;
    ReservePanelAttempt reserve = reserve_panel_with_lookup(object->PanelX, object->PanelY, (ObjectHeader *)object);
    object->CurAnim = CUR_ANIM_DIM_ATTACK;

    /* the first attack object takes as its position what the dimming region ends with, the second one what the first
     * ends with */
    u32 attack_y = reserve.reservation.panel_flags_or_reserver;
    u32 attack_z = reserve.checkedIndex;
    DimmingRegionResult_object_spawnDimmingRegionUpToBlockedPanel region =
        spawn_dimming_region_at_blocked_panel(object, &attack_y, &attack_z);
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 first =
        spawn_linked_temp_attack(region.flags_or_row, attack_y, attack_z, DIM_ATTACK_FIRST_PARAMS, object,
                                 &object->ExtraWord64, region.region_or_column, &attack_z);
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 second = spawn_linked_temp_attack(
        first.active_flags_or_incoming_value, first.header_flags_or_slot_mask, attack_z, DIM_ATTACK_SECOND_PARAMS,
        object, &object->ExtraWord68, (uintptr_t)first.object, &attack_z);
    play_sound_effect(DIM_ATTACK_SOUND, second.header_flags_or_slot_mask);
    object->Timer2 = BATTLE_OBJ_TIMER2_CHECK_STEP;
}

/* Leave this action and restart its phases. */
static void finish_dim_attack(BattleObject *object) {
    object->Param3 = 0;
    object->CurAction = CUR_ACTION_ATTACK_END;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* Per-frame update of the attack: the dimming region and the attack objects are triggered again every few frames until
 * the time is up. SOUND_PARAM goes with the sound when no region could be spawned. */
void update_dim_attack(BattleObject *object, u32 sound_param) {
    if (object->PhaseInitialized == 0) {
        start_dim_attack(object);
        return;
    }
    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (object->Param3 != 0) {
        /* no target: only the timer runs */
        if (frames_left <= 0) {
            finish_dim_attack(object);
        }
        return;
    }
    if (frames_left <= 0) {
        object->CurAnim = 0;
        reset_battle_object_phase(object->ExtraObject64);
        reset_battle_object_phase(object->ExtraObject68);
        finish_dim_attack(object);
        return;
    }
    s32 repeat_frames = object->Timer2 - 1;
    object->Timer2 = repeat_frames;
    if (repeat_frames > 0) {
        return;
    }
    object->Timer2 = BATTLE_OBJ_TIMER2_CHECK_STEP;
    object->CurAnim = CUR_ANIM_DIM_ATTACK;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* the animation restarts */
    u32 panel_index = 0;
    spawn_dimming_region_at_blocked_panel(object, &sound_param, &panel_index);
    play_sound_effect(DIM_ATTACK_SOUND, sound_param);
    set_entity_field_11_ff(object->ExtraObject64, 0);
    set_entity_field_11_ff(object->ExtraObject68, 0);
}

/* battleObject_runDimAttackStep_80C1CC4(r5 = battle object) */
Next battleObject_runDimAttackStep_80C1CC4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_dim_attack(G(BattleObject, R5), R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_delayThenSetAction20 ── */
enum { DELAY_FRAMES = 0x1E, ACTION_AFTER_DELAY = 0x20 };

/* Wait DELAY_FRAMES frames, then move the battle object to its next action. */
void delay_then_set_action_20(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->Timer = DELAY_FRAMES;
        return;
    }

    s32 remaining = object->Timer - 1;
    object->Timer = remaining;
    if (remaining <= 0) {
        object->CurAction = ACTION_AFTER_DELAY;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_delayThenSetAction20(r5 = battle object) */
Next battle_delayThenSetAction20(void) {
    delay_then_set_action_20(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_stepSlamAttackUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_object_stepSlamAttackUpdate(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4(
    u32 pattern_id, BattleObject *obj);
typedef struct {
    u32 x;
    u32 y;
    u32 tag;
} call_sub_80C1EF4_result_object_stepSlamAttackUpdate;
/* generated wrapper: battleObject_pickPatternTargetPanel_80C1EF4 calls its typed function pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4 directly (C values, no guest registers) */
static inline call_sub_80C1EF4_result_object_stepSlamAttackUpdate call_sub_80C1EF4_object_stepSlamAttackUpdate(
    u32 pattern_id, BattleObject *obj) {
    PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 result =
        pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4(pattern_id, obj);
    return (call_sub_80C1EF4_result_object_stepSlamAttackUpdate){result.x, result.y, result.tag};
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_stepSlamAttackUpdate(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_object_stepSlamAttackUpdate(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_object_stepSlamAttackUpdate(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_object_stepSlamAttackUpdate(u32 panel_x, u32 panel_y,
                                                                        ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

DimmingRegionResult spawn_front_dimming_region(u32 variant, BattleObject *obj);
void spawn_effect_on_front_panel_battleObject_spawnFrontPanelEffect_80C2082(u32 variant, BattleObject *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_stepSlamAttackUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_object_stepSlamAttackUpdate(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

FrontAlignment align_to_related_object_front(BattleObject *obj);
typedef struct {
    u32 offsetX;
    u32 newX;
    bool z;
    bool n;
    bool c;
    bool v;
} call_battle_alignToRelatedObjectFront_result_object_stepSlamAttackUpdate;
/* generated wrapper: battle_alignToRelatedObjectFront calls its typed function align_to_related_object_front directly (C values, no guest registers) */
static inline call_battle_alignToRelatedObjectFront_result_object_stepSlamAttackUpdate
call_battle_alignToRelatedObjectFront_object_stepSlamAttackUpdate(BattleObject *obj) {
    FrontAlignment result = align_to_related_object_front(obj);
    return (call_battle_alignToRelatedObjectFront_result_object_stepSlamAttackUpdate){
        result.offsetX,
        result.newX,
        (u32)result.panelX + (u32)result.offsetX == 0,
        (s32)((u32)result.panelX + (u32)result.offsetX) < 0,
        (u32)result.panelX + (u32)result.offsetX < (u32)result.panelX,
        ((~((u32)result.panelX ^ (u32)result.offsetX) &
          ((u32)result.panelX ^ ((u32)result.panelX + (u32)result.offsetX))) >>
         31) != 0};
}

enum {
    SLAM_TIMER_FRAMES = 30,
    SLAM_IMPACT_TIME = 15, /* timer value at which the slam lands */
    SLAM_ANIM = 0xC,
    SLAM_NEXT_ACTION = 0x24,
    SLAM_SOUND_JUMP = 0xC7,
    SLAM_SOUND_IMPACT = 0x158,
    SLAM_TARGET_PATTERN = 3,
    SLAM_TAKEOFF_REGION_VARIANT = 3,
    SLAM_LANDING_REGION_VARIANT = 4,
    SLAM_TAKEOFF_EFFECT_VARIANT = 0,
    SLAM_LANDING_EFFECT_VARIANT = 1,
    SLAM_SHAKE_MAGNITUDE = 2,
    SLAM_SHAKE_EXTRA_FRAMES = 30, /* shake lasts this much longer than the slam timer */
};

/* First frame: leap to the target panel, or give up if there is none. */
static SlamResult start_slam_attack(BattleObject *obj) {
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    obj->Timer = SLAM_TIMER_FRAMES;
    call_object_removePanelReserve_object_stepSlamAttackUpdate(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);

    call_sub_80C1EF4_result_object_stepSlamAttackUpdate target =
        call_sub_80C1EF4_object_stepSlamAttackUpdate(SLAM_TARGET_PATTERN, obj);
    if (target.x == 0) {
        /* No panel to slam: remember that, and line up with the related object instead */
        obj->Param3 = 1;
        call_battle_alignToRelatedObjectFront_result_object_stepSlamAttackUpdate align =
            call_battle_alignToRelatedObjectFront_object_stepSlamAttackUpdate(obj);
        return (SlamResult){align.offsetX, align.newX};
    }

    /* Move to the target panel and reserve it */
    obj->DirectionFlip = target.tag;
    obj->PanelX = target.x;
    obj->PanelY = target.y;
    call_object_setCoordinatesFromPanels_object_stepSlamAttackUpdate(obj);
    call_sprite_setFlip_object_stepSlamAttackUpdate(call_object_getFlip_object_stepSlamAttackUpdate(obj),
                                                    (uintptr_t)obj);

    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    obj->FuturePanelX = panelX;
    obj->FuturePanelY = panelY;
    call_object_reservePanel_object_stepSlamAttackUpdate(panelX, panelY, (ObjectHeader *)obj);

    obj->CurAnim = SLAM_ANIM;
    spawn_front_dimming_region(SLAM_TAKEOFF_REGION_VARIANT, obj);
    spawn_effect_on_front_panel_battleObject_spawnFrontPanelEffect_80C2082(SLAM_TAKEOFF_EFFECT_VARIANT, obj);
    call_PlaySoundEffect_object_stepSlamAttackUpdate(SLAM_SOUND_JUMP, 0);

    u32 shakeFrames = obj->Timer + SLAM_SHAKE_EXTRA_FRAMES;
    call_camera_initShakeEffect_80302a8_object_stepSlamAttackUpdate(SLAM_SHAKE_MAGNITUDE, shakeFrames);
    return (SlamResult){SLAM_SHAKE_MAGNITUDE, shakeFrames};
}

/* Leave the slam and move the object on to its next action. */
static void end_slam_attack(BattleObject *obj) {
    obj->Param3 = 0;
    obj->CurAction = SLAM_NEXT_ACTION;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* One frame of the slam attack. */
SlamResult step_slam_attack(BattleObject *obj, u32 handler_address) {
    if (obj->PhaseInitialized == 0) {
        return start_slam_attack(obj);
    }

    bool noTarget = obj->Param3 != 0;
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (!noTarget && remaining == SLAM_IMPACT_TIME) {
        /* The slam lands: restart the animation, with sound and effect */
        obj->CurAnim = SLAM_ANIM;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
        DimmingRegionResult landing = spawn_front_dimming_region(SLAM_LANDING_REGION_VARIANT, obj);
        call_PlaySoundEffect_object_stepSlamAttackUpdate(SLAM_SOUND_IMPACT, landing.aux2);
        spawn_effect_on_front_panel_battleObject_spawnFrontPanelEffect_80C2082(SLAM_LANDING_EFFECT_VARIANT, obj);
        return (SlamResult){SLAM_LANDING_EFFECT_VARIANT, handler_address};
    }

    if (remaining > 0) {
        return (SlamResult){remaining, handler_address};
    }

    end_slam_attack(obj);
    return (SlamResult){0, handler_address};
}

/* object_stepSlamAttackUpdate(r5 = battle object) */
Next object_stepSlamAttackUpdate(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    step_slam_attack(G(BattleObject, R5), R1);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_stateDespawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
typedef struct {
    u32 value;
    bool c;
    bool v;
} call_object_removePanelReserve_result_object_stateDespawn;
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline call_object_removePanelReserve_result_object_stateDespawn
call_object_removePanelReserve_object_stateDespawn(u32 gridX, u32 gridY, u32 reserver) {
    RemovePanelReserveResult result = remove_panel_reserve(gridX, gridY, reserver);
    return (call_object_removePanelReserve_result_object_stateDespawn){
        result.panel_flags_or_owner, (u32)result.cmp_a >= (u32)result.cmp_b,
        ((((u32)result.cmp_a ^ (u32)result.cmp_b) & ((u32)result.cmp_a ^ ((u32)result.cmp_a - (u32)result.cmp_b))) >>
         31) != 0};
}

/* Despawn state of a battle object. First frame: release the panel the object reserved, switch to
 * animation 4 and start a 3-frame timer. Afterwards: count the timer down, and when it expires turn
 * off the object's collision and move it to the destroy state. */
void despawn_object_object_stateDespawn(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;

        u32 panel_x = object->FuturePanelX;
        u32 panel_y = object->FuturePanelY;
        call_object_removePanelReserve_object_stateDespawn(panel_x, panel_y, (uintptr_t)object);

        object->CurAnim = CUR_ANIM_DESPAWN;
        object->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;

        return;
    }

    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;

    if ((s32)remaining <= 0) {
        CollisionData *collision = object->CollisionDataPtr;
        collision->Enabled = 0;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* object_stateDespawn(r5 = battle object) */
Next object_stateDespawn(void) {
    despawn_object_object_stateDespawn(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj33WithElement ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    OBJ33_SPAWN_INDEX = 0x33, /* type 1 object spawned here */
};

/* Spawn type 1 object #0x33 on behalf of `parent`, with an element, taking over the
 * parent's alliance/facing and linking the given collision data.
 * Returns 1 if the object was spawned, else `fallback` unchanged. */
u32 spawn_obj33_with_element(u32 fallback, u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 extra_vars,
                             CollisionData *collision) {
    BattleObject *obj = spawn_type1(OBJ33_SPAWN_INDEX, x, y, z, params).object;

    if (obj == NULL) {
        return fallback;
    }

    /* the element is the same value that was passed to the spawner as y */
    obj->Element = y;
    obj->ExtraWord60 = extra_vars;
    obj->RelatedObject1Ptr = parent;
    obj->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    obj->CollisionDataPtr = collision;
    collision->Enabled = 1; /* first byte of the collision data */
    return 1;
}

/* battle_spawnObj33WithElement(r0 = fallback r1 result, r1 = x, r2 = y / element, r3 = z,
 * r4 = params, r5 = parent object) -> r1, r3 = element */
Next battle_spawnObj33WithElement(void) {
    u32 element = R2;
    u32 parent = R5;
    R1 = spawn_obj33_with_element(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(CollisionData, R7));
    R3 = element;
    R5 = parent; /* the spawner leaves the new object in r5 */
    RETURN_TO_CALLER();
}

/* ── battle_countPanelsForAllianceSide ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);

/* Collect the panels (other than the object's own) that match the panel flag for
 * the object's alliance side into the object's scratch area, and store how many
 * there are in Param2. */
void count_panels_for_alliance_side(BattleObject *obj) {
    u32 required_flags = off_80C1EEC[obj->Alliance];
    u8 *panel_list = &obj->ExtraByte6c;

    obj->Param2 = get_other_panels_filtered(required_flags, 0, obj, panel_list);
}

/* battle_countPanelsForAllianceSide(r5 = battle object); r7 is preserved. */
Next battle_countPanelsForAllianceSide(void) {
    u32 saved_r7 = R7;
    count_panels_for_alliance_side(G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_pickPatternTargetPanel_80C1EF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_sub_80C1EF4(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_sub_80C1EF4(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum {
    PATTERN_END = 0xFF, /* tag of the entry that ends a pattern */
    PATTERN_MAX_ENTRIES = 6,
    BASE_PANEL_X_MASK = 7 /* a base panel byte holds y in the high nibble, x in the low 3 bits */
};

/* One panel of an attack pattern, relative to a base panel; layout as this function uses it. */
typedef struct {
    u8 tag;
    s8 forward; /* columns towards the enemy side */
    s8 row;     /* rows down */
} PatternEntry;

/* Move Param1 on to the next base panel, wrapping after Param2 of them. */
static void advance_base_panel(BattleObject *obj, u32 slot,
                               PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 *pick) {
    u32 count = obj->Param2;

    slot++;
    if (slot >= count) {
        slot = 0;
    }
    obj->Param1 = slot;
    pick->scratch = count;
}

/* Starting at base panel Param1, find the first pattern panel that passes the panel check.
 * If none does, but the related object's panel was among those tried, pick that panel (tag 0). */
PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4(
    u32 pattern_id, BattleObject *obj) {
    PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 pick = {0, 0, 0, 0};
    const PatternEntry *pattern = (const PatternEntry *)off_80C1FE0[pattern_id];
    u32 direction = call_object_getEnemyDirection_sub_80C1EF4(obj);
    bool saw_target_panel = false;
    u32 slot = obj->Param1;
    u32 last_tag = 0;

    do {
        u32 step;
        for (step = 0; step < PATTERN_MAX_ENTRIES; step++) {
            const PatternEntry *entry = &pattern[step];
            u32 tag = entry->tag;
            u32 dx, dy, base, x, y;
            BattleObject *target;
            u32 target_x, target_y;

            if (tag == PATTERN_END) {
                /* the original is left holding the end entry's address and marker */
                last_tag = (uintptr_t)entry;
                pick.y = tag;
                break;
            }

            dx = entry->forward * direction;
            dy = entry->row;
            last_tag = tag;

            /* the object's list of base panels, one byte each */
            base = (&obj->ExtraByte6c)[slot];
            x = (base & BASE_PANEL_X_MASK) + dx;
            y = (base >> 4) + dy;

            if (call_object_checkPanelParameters_sub_80C1EF4(x, y, dword_80C1FF8, dword_80C1FFC) != 0) {
                pick.x = x;
                pick.y = y;
                pick.tag = tag;
                advance_base_panel(obj, slot, &pick);
                return pick;
            }

            target = obj->RelatedObject1Ptr;
            target_x = target->PanelX;
            target_y = target->PanelY;
            if (x == target_x && y == target_y) {
                saw_target_panel = true;
            }

            pick.y = y;
            pick.scratch = target_y;
        }
        slot++;
    } while (slot < obj->Param2);

    if (saw_target_panel) {
        BattleObject *target = obj->RelatedObject1Ptr;

        pick.x = target->PanelX;
        pick.y = target->PanelY;
        pick.tag = 0;
        advance_base_panel(obj, slot, &pick);
        return pick;
    }

    pick.x = 0;
    pick.tag = last_tag;
    return pick;
}

Next battleObject_pickPatternTargetPanel_80C1EF4(void) {
    PanelPick_battleObject_pickPatternTargetPanel_80C1EF4 pick =
        pick_target_panel_battleObject_pickPatternTargetPanel_80C1EF4(R0, G(BattleObject, R5));
    R0 = pick.x;
    R1 = pick.y;
    R2 = pick.tag;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnFrontDimmingRegion_80C2000 ── */
FrontDirection front_direction_of(BattleObject *obj);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

enum {
    DIMMING_REGION_HIT_MODIFIER = 3 /* last spawn argument used by this attack's region */
};

/* Spawn a dimming-attack collision region on the panel in front of the attacker.
 * `variant` selects the region's parameter word and base damage; the object's
 * ExtraVars word is added to the damage as a bonus.
 * Returns what the spawn call reports. */
DimmingRegionResult spawn_front_dimming_region(u32 variant, BattleObject *obj) {
    u32 regionParams = byte_80C202C[variant];
    u32 baseDamage = byte_80C2048[variant];
    u32 damage = baseDamage + obj->ExtraWord60;

    u32 frontPanelX = front_direction_of(obj).facing_multiplier;
    frontPanelX += obj->PanelX;

    return spawn_dimming_region(frontPanelX, obj->PanelY, obj->Element, 0, regionParams, obj, damage,
                                DIMMING_REGION_HIT_MODIFIER);
}

/* battleObject_spawnFrontDimmingRegion_80C2000(r0 = variant, r5 = battle object) */
Next battleObject_spawnFrontDimmingRegion_80C2000(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7; /* the spawn call may leave these changed */
    DimmingRegionResult result = spawn_front_dimming_region(R0, G(BattleObject, R5));
    R2 = result.aux2;
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_alignToRelatedObjectFront ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_alignToRelatedObjectFront(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_alignToRelatedObjectFront(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Horizontal distance from the panel's position to just in front of it (16.16 fixed point). */
#define FRONT_OFFSET_X (0xA << 16)

/* Move the object onto its related object's panel, at ground level, then shift
 * it toward the direction it is facing. */
FrontAlignment align_to_related_object_front(BattleObject *obj) {
    FrontAlignment result;
    BattleObject *related = obj->RelatedObject1Ptr;
    u8 panelX = related->PanelX;
    u8 panelY = related->PanelY;

    obj->PanelX = panelX;
    obj->PanelY = panelY;
    call_object_setCoordinatesFromPanels_battle_alignToRelatedObjectFront(obj);
    obj->ZCoord = 0;

    result.offsetX = call_object_getFrontDirection_battle_alignToRelatedObjectFront(obj) * FRONT_OFFSET_X;
    result.panelX = obj->XCoord;
    result.newX = result.panelX + result.offsetX;
    obj->XCoord = result.newX;
    return result;
}

Next battle_alignToRelatedObjectFront(void) {
    FrontAlignment result = align_to_related_object_front(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnFrontPanelEffect_80C2082 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80C2082(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80C2082(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Effect height 16.0 in 16.16 fixed point. */
#define EFFECT_HEIGHT_FIXED (16 << 16)

/* Spawn a visual effect over the panel directly in front of a battle object.
 * variant picks the effect from a byte table; the object's flip goes in the
 * second byte of the effect parameter. */
void spawn_effect_on_front_panel_battleObject_spawnFrontPanelEffect_80C2082(u32 variant, BattleObject *object) {
    u32 effectParam = dword_80C20B0[variant];
    u32 flip = call_object_getFlip_sub_80C2082(object);
    effectParam += flip << 8;

    u32 frontDirection = call_object_getFrontDirection_sub_80C2082(object);
    u32 panelX = frontDirection + object->PanelX;
    u32 panelY = object->PanelY;
    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(panelX, panelY);

    spawn_effect_object_0(pos.x, pos.y, EFFECT_HEIGHT_FIXED, effectParam);
}

/* battleObject_spawnFrontPanelEffect_80C2082(r0 = effect variant, r5 = battle object);
 * other registers and flags are left as the effect spawn returns them */
Next battleObject_spawnFrontPanelEffect_80C2082(void) {
    u32 callerR4 = R4;
    u32 callerR5 = R5;
    spawn_effect_on_front_panel_battleObject_spawnFrontPanelEffect_80C2082(R0, G(BattleObject, R5));
    R4 = callerR4; /* the caller's values are kept across the effect spawn */
    R5 = callerR5;
    RETURN_TO_CALLER();
}

/* ── object_spawnDimmingRegionUpToBlockedPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_spawnDimmingRegionUpToBlockedPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelQuery query_panel(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_object_spawnDimmingRegionUpToBlockedPanel(
    u32 object, u32 extra, u32 *object_get_panel_data_offset_address, u32 *checked_index) {
    *object_get_panel_data_offset_address = A__object_getPanelDataOffset + 1;
    PanelQuery panel_query = query_panel(object, extra);
    *checked_index = panel_query.checkedIndex;
    return panel_query.lookup.flags;
}

DimmingRegionSpawn spawn_and_flag_region(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                         BattleObject *template_obj, u32 damage, u32 region_colors);

/* Per-alliance masks of the panel parameter bits that stop the search */
#define BLOCKING_PANEL_MASKS byte_80C2108

enum {
    FIELD_FIRST_COLUMN = 1,
    FIELD_LAST_COLUMN = 6,
    DIMMING_REGION_SPAWN_Z = 0x100000,
    DIMMING_REGION_SPAWN_PARAMS = 0x4050501,
    DIMMING_REGION_BASE_DAMAGE = 5,
    DIMMING_REGION_COLORS = 3
};

/* Walk forward from the object's panel until reaching a panel that is blocked for its
 * alliance, then spawn a dimming collision region there. Nothing is spawned if the walk
 * leaves the field's columns first.
 * lookup_routine_or_region_aux and panel_index_or_element are set by each panel query and then
 * by the spawn; they stay as they are when neither happens. */
DimmingRegionResult_object_spawnDimmingRegionUpToBlockedPanel spawn_dimming_region_at_blocked_panel(
    BattleObject *object, u32 *lookup_routine_or_region_aux, u32 *panel_index_or_element) {
    u32 alliance = object->Alliance;
    u32 blocking_mask = BLOCKING_PANEL_MASKS[alliance];

    for (u32 distance = 1;; distance++) {
        u32 direction = call_object_getFrontDirection_object_spawnDimmingRegionUpToBlockedPanel(object);
        u32 panel_x = direction * distance + object->PanelX;
        u32 panel_y = object->PanelY;

        if (panel_x < FIELD_FIRST_COLUMN || panel_x > FIELD_LAST_COLUMN) {
            DimmingRegionResult_object_spawnDimmingRegionUpToBlockedPanel off_field = {panel_x, panel_y};
            return off_field;
        }

        if (call_object_getPanelParameters_object_spawnDimmingRegionUpToBlockedPanel(
                panel_x, panel_y, lookup_routine_or_region_aux, panel_index_or_element) &
            blocking_mask) {
            u32 element = object->Element;
            u32 damage = DIMMING_REGION_BASE_DAMAGE + object->ExtraWord60;
            DimmingRegionSpawn spawn =
                spawn_and_flag_region(panel_x, panel_y, element, DIMMING_REGION_SPAWN_Z, DIMMING_REGION_SPAWN_PARAMS,
                                      object, damage, DIMMING_REGION_COLORS);
            *lookup_routine_or_region_aux = spawn.region_result.aux2;
            *panel_index_or_element = spawn.element;
            DimmingRegionResult_object_spawnDimmingRegionUpToBlockedPanel spawned = {
                (uintptr_t)spawn.region_result.region, spawn.region_result.aux1};
            return spawned;
        }
    }
}

/* object_spawnDimmingRegionUpToBlockedPanel(r5 = battle object) -> r0, r1, r2, r3
 * (r4, r6, r7 are restored) */
Next object_spawnDimmingRegionUpToBlockedPanel(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    DimmingRegionResult_object_spawnDimmingRegionUpToBlockedPanel result =
        spawn_dimming_region_at_blocked_panel(G(BattleObject, R5), &R2, &R3);
    R0 = result.region_or_column;
    R1 = result.flags_or_row;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectOnFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_spawnEffectOnFrontPanel(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_spawnEffectOnFrontPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_spawnEffectOnFrontPanel;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_spawnEffectOnFrontPanel
call_object_getCoordinatesForPanels_battle_spawnEffectOnFrontPanel(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_spawnEffectOnFrontPanel){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

#define FRONT_EFFECT_ID     0x16
#define FRONT_EFFECT_HEIGHT 0x100000 /* 16.0 in 16.16 fixed point */

/* Spawn the effect above the panel directly ahead, matching the object's facing. */
void spawn_front_panel_effect_battle_spawnEffectOnFrontPanel(BattleObject *object, BattleObject *object_addr) {
    u32 flip = call_object_getFlip_battle_spawnEffectOnFrontPanel(object_addr);
    u32 params = FRONT_EFFECT_ID + (flip << 8);
    u32 direction = call_object_getFrontDirection_battle_spawnEffectOnFrontPanel(object_addr);
    u32 front_x = object->PanelX + direction;
    u32 panel_y = object->PanelY;

    call_object_getCoordinatesForPanels_result_battle_spawnEffectOnFrontPanel coords =
        call_object_getCoordinatesForPanels_battle_spawnEffectOnFrontPanel(front_x, panel_y);

    spawn_effect_object_0(coords.x, coords.y, FRONT_EFFECT_HEIGHT, params);
}

/* battle_spawnEffectOnFrontPanel(r5 = battle object); preserve the caller's r4 and r5. */
Next battle_spawnEffectOnFrontPanel(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    spawn_front_panel_effect_battle_spawnEffectOnFrontPanel(G(BattleObject, object), G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── t1_0x34_80C2138 ── */
/* the handlers of off_80C2150 (typed functions, called directly) */
void init_object_sprite_and_state(BattleObject *object);
void run_current_action_sub_80C21AC(BattleObject *obj, u32 sound_param, bool carry, bool overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of this battle object: run the handler for its current state
 * (init, main update or free), then advance its sprite, respecting timestop. */
static void update_battle_object_t1_0x34_80C2138(BattleObject *object, u32 palette_record, u32 last_value, bool carry,
                                                 bool overflow) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_and_state(object);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_sub_80C21AC(object, 0, false, false);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: the table has only these three handlers */
        break;
    }
    advance_sprite_timestop((ObjectHeader *)object, (ObjectHeader *)object, object, palette_record, last_value, carry,
                            overflow);
}

/* t1_0x34_80C2138(r5 = battle object) */
Next t1_0x34_80C2138(void) {
    u32 object = R5;
    update_battle_object_t1_0x34_80C2138(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initR5ObjectSpriteAndState ── */
/* Prototypes of the game functions this part calls. */
SnapResult snap_to_related_object_panel(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battle_initR5ObjectSpriteAndState = 0x80,
    OBJECT_SPRITE_CATEGORY_battle_initR5ObjectSpriteAndState = 0,
    OBJECT_SPRITE_INDEX_battle_initR5ObjectSpriteAndState = 0xC,
    OBJECT_SPAWN_HELPER_GROUP = 2,
    OBJECT_SPAWN_HELPER_KIND = 0x24,
    OBJECT_SPAWN_HELPER_ARG = 1,
    OBJECT_NAME_ID = 0x1B7
};

/* Set up a battle object's sprite and starting state: snap it to its related object's panel, load
 * its sprite without a shadow, start animation 0 with palette 0 and the object's facing, run its
 * spawn helper, then move it to the update state. */
void init_object_sprite_and_state(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    snap_to_related_object_panel(object);

    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battle_initR5ObjectSpriteAndState,
                                   OBJECT_SPRITE_CATEGORY_battle_initR5ObjectSpriteAndState,
                                   OBJECT_SPRITE_INDEX_battle_initR5ObjectSpriteAndState, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_palette(0, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    dispatch_spawn_helper(OBJECT_SPAWN_HELPER_GROUP, OBJECT_SPAWN_HELPER_KIND, OBJECT_SPAWN_HELPER_ARG, object);

    object->NameID = OBJECT_NAME_ID;
    object->Param3 = 0;
    /* Also resets the action, phase and phase-initialized bytes. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initR5ObjectSpriteAndState(r5 = battle object) */
Next battle_initR5ObjectSpriteAndState(void) {
    u32 object = R5;
    init_object_sprite_and_state(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurActionHandler_80C21AC ── */
void anim3_sound94_wait(BattleObject *obj, u32 sound_param);
void wait_then_pick_action(BattleObject *object);
ChargeSpawnResult charge_spawn_attack(BattleObject *self);
WaitResult_object_wait30FramesThenRestartPhase wait_30_frames_then_restart_phase(BattleObject *object, bool carry,
                                                                                 bool overflow);
SlideResult_battle_slideToPanelAction slide_to_panel_action(BattleObject *obj);
struct WaitResult_battle_objPhaseWait30FramesThenAction18 wait_then_change_action(BattleObject *obj, bool carry,
                                                                                  bool overflow);
AttackStepResult_sub_80C23F0 update_attack_action(BattleObject *obj, u32 r1);
DisappearResult object_state_disappear(BattleObject *obj);

/* CurAction values: byte offsets into the action handler table */
enum {
    ACTION_ANIM_SOUND_WAIT = 0x0,
    ACTION_PICK_BY_PANEL_COUNT = 0x4,
    ACTION_CHARGE_SPAWN_ATTACK = 0x8,
    ACTION_WAIT_THEN_RESTART_PHASE = 0xC,
    ACTION_SLIDE_TO_PANEL = 0x10,
    ACTION_WAIT_THEN_ACTION_18 = 0x14,
    ACTION_MOVE_AND_ATTACK = 0x18,
    ACTION_DISAPPEAR = 0x1C
};

/* Run the handler for the battle object's current action.
 * CurAction is a byte offset into the handler table (entries are 4 bytes apart).
 * The attack and disappear handlers also receive their own code address. */
void run_current_action_sub_80C21AC(BattleObject *obj, u32 sound_param, bool carry, bool overflow) {
    u32 action = obj->CurAction;
    u32 handler = off_80C21C0[action / sizeof(u32)];

    switch (action) {
    case ACTION_ANIM_SOUND_WAIT:
        anim3_sound94_wait(obj, sound_param);
        break;
    case ACTION_PICK_BY_PANEL_COUNT:
        wait_then_pick_action(obj);
        break;
    case ACTION_CHARGE_SPAWN_ATTACK:
        charge_spawn_attack(obj);
        break;
    case ACTION_WAIT_THEN_RESTART_PHASE:
        wait_30_frames_then_restart_phase(obj, carry, overflow);
        break;
    case ACTION_SLIDE_TO_PANEL:
        slide_to_panel_action(obj);
        break;
    case ACTION_WAIT_THEN_ACTION_18:
        wait_then_change_action(obj, carry, overflow);
        break;
    case ACTION_MOVE_AND_ATTACK:
        update_attack_action(obj, handler);
        break;
    case ACTION_DISAPPEAR:
        object_state_disappear(obj);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* battleObject_runCurActionHandler_80C21AC(battle object); outputs are whatever the action handler leaves */
Next battleObject_runCurActionHandler_80C21AC(void) {
    run_current_action_sub_80C21AC(G(BattleObject, R5), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_phaseAnim3Sound94Wait ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ANIM3_WAIT_SOUND = 0x94,
    ANIM3_WAIT_FRAMES = 3,
};

/* Attack phase: on the first tick, show animation 3 and play sound 0x94; then wait
 * out a 3-frame timer and switch the object to action 4. */
void anim3_sound94_wait(BattleObject *obj, u32 sound_param) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        obj->Flags |= OBJECT_FLAG_VISIBLE;

        play_sound_effect(ANIM3_WAIT_SOUND, sound_param);

        obj->Timer = ANIM3_WAIT_FRAMES;
        return;
    }

    /* Signed, so a timer already at zero also ends the phase. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining <= 0) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_phaseAnim3Sound94Wait(R5 = battle object, R2 = passed on to PlaySoundEffect) */
Next battle_phaseAnim3Sound94Wait(void) {
    anim3_sound94_wait(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitThenPickActionByPanelCount ── */
void count_panels_for_alliance(BattleObject *obj);

enum {
    WAIT_FRAMES_battle_objectWaitThenPickActionByPanelCount = 60,
    ACTION_PANELS_MATCHED = 8,
    ACTION_NO_PANELS_MATCHED = 0x1C
};

/* On entry, count the panels matching the object's alliance (the count goes into Param2) and
 * start the wait. Once the wait is over, pick the next action by whether any panel matched. */
void wait_then_pick_action(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->CurAnim = 0;
        count_panels_for_alliance(object);
        object->Param1 = 0;
        object->Timer = WAIT_FRAMES_battle_objectWaitThenPickActionByPanelCount;
        return;
    }

    /* signed, so a timer that was already 0 also counts as expired */
    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    if (object->Param2 != 0) {
        object->CurAction = ACTION_PANELS_MATCHED;
    } else {
        object->CurAction = ACTION_NO_PANELS_MATCHED;
    }
    object->CurPhaseAndPhaseInitialized = 0;
}

/* Entry point of the battle object phase handler. */
Next battle_objectWaitThenPickActionByPanelCount(void) {
    wait_then_pick_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseChargeSpawnAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AttackPick pick_attack_panel_battle_pickAttackPanel(u32 patternId, BattleObject *obj);
typedef struct {
    u32 x;
    u32 y;
    u32 kind;
    bool c;
    bool v;
} call_battle_pickAttackPanel_result;
/* generated wrapper: battle_pickAttackPanel calls its typed function pick_attack_panel_battle_pickAttackPanel directly (C values, no guest registers) */
static inline call_battle_pickAttackPanel_result call_battle_pickAttackPanel(u32 patternId, BattleObject *obj) {
    AttackPick result = pick_attack_panel_battle_pickAttackPanel(patternId, obj);
    return (call_battle_pickAttackPanel_result){result.x, result.y, result.kind, false, false};
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_phaseChargeSpawnAttack(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_phaseChargeSpawnAttack(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_phaseChargeSpawnAttack(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);

void spawn_effect_two_panels_ahead(BattleObject *object, BattleObject *objectAddr);
/* generated wrapper: battleObject_spawnEffectTwoPanelsAhead_80C26C8 calls its typed function spawn_effect_two_panels_ahead directly (C values, no guest registers) */
static inline void call_sub_80C26C8(BattleObject *r5) {
    spawn_effect_two_panels_ahead(r5, r5);
}

u32 spawn_front_dim_region(u32 kind, BattleObject *obj);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_phaseChargeSpawnAttack;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_phaseChargeSpawnAttack
call_PlaySoundEffect_battle_phaseChargeSpawnAttack(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_phaseChargeSpawnAttack){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_battle_phaseChargeSpawnAttack(
    BattleObject *battle_object) {
    reset_battle_object_phase(battle_object);
}

enum {
    ATTACK_OBJECT_PARAMS_battle_phaseChargeSpawnAttack = 0x10121, /* parameter word of the spawned attack object */
    CHARGE_ATTACK_SOUND = 0xB8                                    /* sound effect played when the charge starts */
};

/* operands of a comparison that leaves the overflow flag set */
#define CMP_MOST_NEGATIVE 0x80000000u
#define CMP_MOST_POSITIVE 0x7FFFFFFFu

/* Build a result whose C/V flags equal the given ones, by picking a comparison that produces them. */
static ChargeSpawnResult charge_result(u32 value, u32 nz_value, bool carry, bool overflow) {
    u32 cmp_a;
    u32 cmp_b;

    if (overflow) {
        cmp_a = carry ? CMP_MOST_NEGATIVE : CMP_MOST_POSITIVE;
        cmp_b = carry ? 1u : UINT32_MAX;
    } else {
        cmp_a = 0;
        cmp_b = carry ? 0u : 1u;
    }
    return (ChargeSpawnResult){value, nz_value, cmp_a, cmp_b};
}

/* Result of a path that ends with the C/V flags of a timer countdown (timer - 1). */
static ChargeSpawnResult countdown_result(u32 value, u32 old_timer) {
    return (ChargeSpawnResult){value, value, old_timer, 1};
}

/* First frame: warp to an attack panel, spawn the attack object and dim the front region.
 * If no panel is available, flag the attack to be skipped (Param3). */
static ChargeSpawnResult charge_spawn_start(BattleObject *self) {
    self->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    self->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;

    call_battle_pickAttackPanel_result panel = call_battle_pickAttackPanel(0, self);
    if (panel.x == 0) {
        self->Param3 = 1;
        return charge_result(1, 1, panel.c, panel.v);
    }

    /* move to the chosen panel and face the right way */
    self->DirectionFlip = panel.kind;
    self->PanelX = panel.x;
    self->PanelY = panel.y;
    call_object_setCoordinatesFromPanels_battle_phaseChargeSpawnAttack(self);
    call_sprite_setFlip_battle_phaseChargeSpawnAttack(call_object_getFlip_battle_phaseChargeSpawnAttack(self),
                                                      (uintptr_t)self);

    u32 panel_x = self->PanelX;
    u32 panel_y = self->PanelY;
    self->FuturePanelX = panel_x;
    self->FuturePanelY = panel_y;
    ReservePanelAttempt attempt = reserve_panel_with_lookup(panel_x, panel_y, (ObjectHeader *)self);

    self->CurAnim = CUR_ANIM_DELAY;
    /* the attack object's position arguments are the values the panel reservation produced */
    spawn_temp_attack(attempt.reservation.object_flags, attempt.reservation.panel_flags_or_reserver,
                      attempt.checkedIndex, ATTACK_OBJECT_PARAMS_battle_phaseChargeSpawnAttack, self,
                      &self->ExtraWord64, CUR_ANIM_DELAY);
    call_sub_80C26C8(self);

    u32 dim_region = spawn_front_dim_region(0, self);
    call_PlaySoundEffect_result_battle_phaseChargeSpawnAttack sound =
        call_PlaySoundEffect_battle_phaseChargeSpawnAttack(CHARGE_ATTACK_SOUND, dim_region);

    self->Timer2 = BATTLE_OBJ_TIMER2_START_STEP; /* frames until the next dim region */
    return charge_result(BATTLE_OBJ_TIMER2_START_STEP, BATTLE_OBJ_TIMER2_START_STEP, sound.c, sound.v);
}

/* Leave this phase: switch to action 0xC with the phase counters reset. */
static ChargeSpawnResult charge_spawn_finish(BattleObject *self, u32 old_timer) {
    self->Param3 = 0;
    self->CurAction = CUR_ACTION_WAIT_TIMER;
    self->CurPhaseAndPhaseInitialized = 0;
    return countdown_result(0, old_timer);
}

/* Charge-and-spawn attack phase: set up on the first frame, then count down the
 * phase timer while spawning a front dim region every 4 frames. */
ChargeSpawnResult charge_spawn_attack(BattleObject *self) {
    if (self->PhaseInitialized == 0) {
        return charge_spawn_start(self);
    }

    bool skipped = self->Param3 != 0;

    u32 timer = self->Timer;
    u32 time_left = timer - 1;
    self->Timer = time_left;

    if (skipped) {
        /* no attack was spawned: just wait out the timer */
        if ((s32)time_left > 0) {
            return countdown_result(time_left, timer);
        }
        return charge_spawn_finish(self, timer);
    }

    if ((s32)time_left <= 0) {
        self->CurAnim = 0;
        call_battle_resetObjectPhaseCounter_80B8E58_battle_phaseChargeSpawnAttack(self->ExtraObject64);
        return charge_spawn_finish(self, timer);
    }

    u32 dim_timer = self->Timer2;
    u32 dim_time_left = dim_timer - 1;
    self->Timer2 = dim_time_left;
    if ((s32)dim_time_left > 0) {
        return countdown_result(dim_time_left, dim_timer);
    }

    self->Timer2 = BATTLE_OBJ_TIMER2_START_STEP;
    spawn_front_dim_region(0, self);
    /* the phase handler's result is not looked at on this path */
    return charge_result(0, 0, false, false);
}

/* battle_phaseChargeSpawnAttack(r5 = battle object) */
Next battle_phaseChargeSpawnAttack(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* preserved across the callees */
    charge_spawn_attack(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_wait30FramesThenRestartPhase ── */
enum {
    WAIT_FRAMES_object_wait30FramesThenRestartPhase = 0x1E, /* 30 frames */
    ACTION_AFTER_WAIT_object_wait30FramesThenRestartPhase = 0x10
};

/* Operands for a comparison that sets V: the most negative and most positive
 * signed values, and all ones (the unsigned value of -1). */
#define CMP_INT32_MIN_object_wait30FramesThenRestartPhase 0x80000000u
#define CMP_INT32_MAX_object_wait30FramesThenRestartPhase 0x7FFFFFFFu
#define CMP_ALL_ONES_object_wait30FramesThenRestartPhase  0xFFFFFFFFu

/* Pick operands whose comparison reproduces the given carry and overflow. */
static void encode_carry_overflow_object_wait30FramesThenRestartPhase(
    WaitResult_object_wait30FramesThenRestartPhase *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmp_lhs = carry ? CMP_INT32_MIN_object_wait30FramesThenRestartPhase
                                : CMP_INT32_MAX_object_wait30FramesThenRestartPhase;
        result->cmp_rhs = carry ? 1u : CMP_ALL_ONES_object_wait30FramesThenRestartPhase;
    } else {
        result->cmp_lhs = 0;
        result->cmp_rhs = carry ? 0u : 1u;
    }
}

/* Wait 30 frames, then switch the object to its next action and restart the phase.
 * The first call only starts the timer, leaving carry and overflow as they were. */
WaitResult_object_wait30FramesThenRestartPhase wait_30_frames_then_restart_phase(BattleObject *object, bool carry,
                                                                                 bool overflow) {
    WaitResult_object_wait30FramesThenRestartPhase result;

    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->Timer = WAIT_FRAMES_object_wait30FramesThenRestartPhase;
        result.value = WAIT_FRAMES_object_wait30FramesThenRestartPhase;
        encode_carry_overflow_object_wait30FramesThenRestartPhase(&result, carry, overflow);
        return result;
    }

    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;

    result.cmp_lhs = timer;
    result.cmp_rhs = 1;
    result.value = remaining;

    if ((s32)remaining <= 0) {
        object->CurAction = ACTION_AFTER_WAIT_object_wait30FramesThenRestartPhase;
        object->CurPhaseAndPhaseInitialized = 0;
        result.value = 0;
    }
    return result;
}

Next object_wait30FramesThenRestartPhase(void) {
    WaitResult_object_wait30FramesThenRestartPhase result =
        wait_30_frames_then_restart_phase(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_slideToPanelAction ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void spawn_effect_in_front(u32 effectParams, BattleObject *object, BattleObject *objectAddr);
SnapResult snap_to_related_object_panel(BattleObject *obj);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
AttackPick pick_attack_panel_battle_pickAttackPanel(u32 patternId, BattleObject *obj);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
void reset_battle_object_phase(BattleObject *battle_object);
u32 spawn_front_dim_region(u32 kind, BattleObject *obj);

enum {
    SLIDE_ATTACK_SOUND = 0xB0,                                /* sound played when the object arrives on the panel */
    ATTACK_OBJECT_PARAMS_battle_slideToPanelAction = 0x10D03, /* parameters of the temporary attack object */
    DIM_TIMER_FRAMES = 0x12,                                  /* timer value at which the screen region is dimmed */
    FRONT_EFFECT_PARAMS_battle_slideToPanelAction = 0x17      /* parameters of the effect spawned in front */
};

/* operand values used to encode flags in a result */
#define FLAG_SIGN_BIT         0x80000000u
#define FLAG_LARGEST_POSITIVE 0x7FFFFFFFu
#define FLAG_ALL_ONES         0xFFFFFFFFu

/* Pack a result whose flags are given individually. */
static SlideResult_battle_slideToPanelAction slide_result_battle_slideToPanelAction(u32 value, bool zero, bool negative,
                                                                                    bool carry, bool overflow) {
    u32 flagsValue = zero ? 0 : (negative ? FLAG_SIGN_BIT : 1);
    u32 addendA;
    u32 addendB;

    /* pick a pair of addends that produces exactly this carry and overflow */
    if (carry && overflow) {
        addendA = FLAG_SIGN_BIT;
        addendB = FLAG_SIGN_BIT;
    } else if (carry) {
        addendA = FLAG_ALL_ONES;
        addendB = 1;
    } else if (overflow) {
        addendA = FLAG_LARGEST_POSITIVE;
        addendB = 1;
    } else {
        addendA = 0;
        addendB = 0;
    }
    return (SlideResult_battle_slideToPanelAction){value, flagsValue, addendA, addendB};
}

/* Pick a panel to attack from, jump there and spawn the attack's temporary object.
 * If there is no panel to pick, snap to the related object's panel and flag the failure. */
static SlideResult_battle_slideToPanelAction start_slide(BattleObject *obj) {
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    remove_panel_reserve(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);

    AttackPick target = pick_attack_panel_battle_pickAttackPanel(1, obj);
    if (target.x == 0) {
        obj->Param3 = 1;
        SnapResult snap = snap_to_related_object_panel(obj);
        u32 baseX = snap.baseX;
        u32 offsetX = snap.offsetX;
        u32 snappedX = baseX + offsetX;
        return slide_result_battle_slideToPanelAction(offsetX, snappedX == 0, (s32)snappedX < 0, snappedX < baseX,
                                                      ((~(baseX ^ offsetX) & (baseX ^ snappedX)) >> 31) != 0);
    }

    /* move to the chosen panel, facing the right way */
    obj->DirectionFlip = target.kind;
    obj->PanelX = target.x;
    obj->PanelY = target.y;
    set_coordinates_from_panels(obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* reserve the new panel */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    obj->FuturePanelX = panelX;
    obj->FuturePanelY = panelY;
    reserve_panel_result reserve = reserve_panel(panelX, panelY, (ObjectHeader *)obj);

    play_sound_effect(SLIDE_ATTACK_SOUND, reserve.panel_flags_or_reserver);
    obj->CurAnim = CUR_ANIM_ATTACK_START;
    /* the attack object starts at height 0; its x and y arguments are what the panel reservation left */
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn = spawn_temp_attack(
        reserve.object_flags, reserve.panel_flags_or_reserver, 0, ATTACK_OBJECT_PARAMS_battle_slideToPanelAction, obj,
        &obj->ExtraWord64, CUR_ANIM_ATTACK_START);
    return slide_result_battle_slideToPanelAction((uintptr_t)spawn.object, spawn.nz_value == 0, (s32)spawn.nz_value < 0,
                                                  spawn.c_flag != 0, false);
}

/* Leave this action: switch the object to action 0x14, starting at its first phase. */
static void end_slide(BattleObject *obj) {
    obj->Param3 = 0;
    obj->CurAction = CUR_ACTION_MOVE_FINISH;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Per-frame update of the "slide to a panel and attack" action. */
SlideResult_battle_slideToPanelAction slide_to_panel_action(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        return start_slide(obj);
    }

    if (obj->Param3 != 0) {
        /* no panel was found: just wait out the timer */
        u32 oldTimer = obj->Timer;
        u32 timer = oldTimer - 1;
        bool noBorrow = oldTimer >= 1;
        obj->Timer = timer;
        if ((s32)timer > 0) {
            return slide_result_battle_slideToPanelAction(timer, false, false, noBorrow, false);
        }

        end_slide(obj);
        return slide_result_battle_slideToPanelAction(0, true, false, noBorrow, false);
    }

    u32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == DIM_TIMER_FRAMES) {
        /* partway through: dim the screen region for the attack */
        spawn_effect_in_front(FRONT_EFFECT_PARAMS_battle_slideToPanelAction, obj, obj);
        spawn_front_dim_region(1, obj);
        return slide_result_battle_slideToPanelAction(1, false, false, false, false);
    }

    if ((s32)timer > 0) {
        return slide_result_battle_slideToPanelAction(timer, false, false, true, false);
    }

    /* time is up */
    obj->CurAnim = 0;
    reset_battle_object_phase(obj->ExtraObject64);
    end_slide(obj);
    return slide_result_battle_slideToPanelAction(0, true, false, true, false);
}

/* battle_slideToPanelAction(r5 = battle object) */
Next battle_slideToPanelAction(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    slide_to_panel_action(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_objPhaseWait30FramesThenAction18 ── */
enum { WAIT_PHASE_INITIALIZED = 4, WAIT_FRAMES = 30, ACTION_AFTER_WAIT = 0x18 };

/* Bit patterns used to build compare operands: the sign bit of a 32-bit value, the largest positive s32, and all 32 bits set */
#define U32_SIGN_BIT_battle_objPhaseWait30FramesThenAction18  0x80000000u
#define S32_MAX_VALUE_battle_objPhaseWait30FramesThenAction18 0x7FFFFFFFu
#define U32_ALL_BITS_battle_objPhaseWait30FramesThenAction18  0xFFFFFFFFu

/* Pick compare operands that reproduce the given carry and overflow flags. */
static struct WaitResult_battle_objPhaseWait30FramesThenAction18 keep_carry_overflow(u32 value, bool carry,
                                                                                     bool overflow) {
    struct WaitResult_battle_objPhaseWait30FramesThenAction18 result;

    result.value = value;
    if (overflow) {
        result.cmpLeft = carry ? U32_SIGN_BIT_battle_objPhaseWait30FramesThenAction18
                               : S32_MAX_VALUE_battle_objPhaseWait30FramesThenAction18;
        result.cmpRight = carry ? 1 : U32_ALL_BITS_battle_objPhaseWait30FramesThenAction18;
    } else {
        result.cmpLeft = carry ? 1 : 0;
        result.cmpRight = carry ? 0 : 1;
    }
    return result;
}

/* Object phase: wait 30 frames, then switch the object to action 0x18. */
struct WaitResult_battle_objPhaseWait30FramesThenAction18 wait_then_change_action(BattleObject *obj, bool carry,
                                                                                  bool overflow) {
    struct WaitResult_battle_objPhaseWait30FramesThenAction18 result;
    u32 timer;
    u32 remaining;

    /* First frame: start the timer. Carry and overflow are left untouched. */
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = WAIT_PHASE_INITIALIZED;
        obj->Timer = WAIT_FRAMES;
        return keep_carry_overflow(WAIT_FRAMES, carry, overflow);
    }

    /* Count down. */
    timer = obj->Timer;
    remaining = timer - 1;
    result.value = remaining;
    result.cmpLeft = timer;
    result.cmpRight = 1;
    obj->Timer = remaining;

    /* Time is up: change action and reset the phase. */
    if ((s32)remaining <= 0) {
        obj->CurAction = ACTION_AFTER_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
        result.value = 0;
    }
    return result;
}

Next battle_objPhaseWait30FramesThenAction18(void) {
    struct WaitResult_battle_objPhaseWait30FramesThenAction18 result =
        wait_then_change_action(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_moveToPanelAndAttack_80C23F0 ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
AttackPick pick_attack_panel_battle_pickAttackPanel(u32 patternId, BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
void reset_battle_object_phase(BattleObject *battle_object);
void spawn_effect_in_front(u32 effectParams, BattleObject *object, BattleObject *objectAddr);
u32 spawn_front_dim_region(u32 kind, BattleObject *obj);
SnapResult snap_to_related_object_panel(BattleObject *obj);

enum {
    ATTACK_PANEL_PATTERN = 2, /* offset table used to pick the panel to attack from */
    ATTACK_SOUND_battleObject_moveToPanelAndAttack_80C23F0 = 0xB0,
    TEMP_ATTACK_PARAMS_battleObject_moveToPanelAndAttack_80C23F0 = 0x10D03,
    FRONT_EFFECT_TIMER = 0x12, /* timer value at which the front effect and dimming appear */
    FRONT_EFFECT_PARAMS_battleObject_moveToPanelAndAttack_80C23F0 = 0x16,
    FRONT_DIM_REGION_KIND = 2,
};

/* Go back to the attack-end action, restarting its phase. */
static void end_attack_action(BattleObject *obj) {
    obj->Param3 = 0;
    obj->CurAction = CUR_ACTION_ATTACK_END;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* First frame: warp to an attack panel and spawn the attack object.
 * If no panel is available, flag the attack as failed (Param3) instead. */
static void start_attack_battleObject_moveToPanelAndAttack_80C23F0(BattleObject *obj) {
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;

    /* release the old reservation and choose where to attack from */
    remove_panel_reserve(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);
    AttackPick pick = pick_attack_panel_battle_pickAttackPanel(ATTACK_PANEL_PATTERN, obj);
    if (pick.x == 0) {
        obj->Param3 = 1;
        snap_to_related_object_panel(obj);
        return;
    }

    /* move there, face the right way and reserve the panel */
    obj->DirectionFlip = pick.kind;
    obj->PanelX = pick.x;
    obj->PanelY = pick.y;
    set_coordinates_from_panels(obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    obj->FuturePanelX = panel_x;
    obj->FuturePanelY = panel_y;
    ReservePanelAttempt reserve = reserve_panel_with_lookup(panel_x, panel_y, (ObjectHeader *)obj);

    play_sound_effect(ATTACK_SOUND_battleObject_moveToPanelAndAttack_80C23F0,
                      reserve.reservation.panel_flags_or_reserver);
    obj->CurAnim = CUR_ANIM_ATTACK_START;

    /* the spawn X, Y and height are what the panel reservation ends with */
    u32 pool_end;
    spawn_linked_temp_attack(reserve.reservation.object_flags, reserve.reservation.panel_flags_or_reserver,
                             reserve.checkedIndex, TEMP_ATTACK_PARAMS_battleObject_moveToPanelAndAttack_80C23F0, obj,
                             &obj->ExtraWord64, CUR_ANIM_ATTACK_START, &pool_end);
}

/* No panel was found: just wait out the timer, then leave the action. */
static void wait_failed_attack(BattleObject *obj) {
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer > 0) {
        return;
    }
    end_attack_action(obj);
}

/* Attack in progress: show the effect and dim the front region, finish when the timer runs out. */
static void run_attack(BattleObject *obj) {
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == FRONT_EFFECT_TIMER) {
        spawn_effect_in_front(FRONT_EFFECT_PARAMS_battleObject_moveToPanelAndAttack_80C23F0, obj, obj);
        spawn_front_dim_region(FRONT_DIM_REGION_KIND, obj);
        return;
    }
    if (timer > 0) {
        return;
    }
    obj->CurAnim = 0;
    reset_battle_object_phase(obj->ExtraObject64);
    end_attack_action(obj);
}

/* One frame of the attack action. */
static void step_attack_action(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        start_attack_battleObject_moveToPanelAndAttack_80C23F0(obj);
    } else if (obj->Param3 != 0) {
        wait_failed_attack(obj);
    } else {
        run_attack(obj);
    }
}

/* One frame of the attack action, as run by the action dispatcher. Nothing reads the result. */
AttackStepResult_sub_80C23F0 update_attack_action(BattleObject *obj, u32 r1) {
    step_attack_action(obj);
    return (AttackStepResult_sub_80C23F0){0};
}

/* battleObject_moveToPanelAndAttack_80C23F0(r5 = battle object); r4, r6 and r7 are kept. */
Next battleObject_moveToPanelAndAttack_80C23F0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    step_attack_action(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_stateDisappear ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void teardown_run(u32 kind, u32 slot, u32 entry_r5);

enum {
    DISAPPEAR_ANIM = 4,                           /* animation shown while disappearing */
    DISAPPEAR_FRAMES = 3,                         /* frames between releasing the panel and teardown */
    TEARDOWN_KIND_object_stateDisappear = 2,      /* which teardown sub-table to use */
    TEARDOWN_NAME_ID_object_stateDisappear = 0x24 /* which handler in that sub-table */
};

/* Object "disappear" state: release the reserved panel, wait a few frames,
 * then tear the object down and move it to the destroy state.
 * The second argument is not used, and no caller reads the returned struct. */
DisappearResult object_state_disappear(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        /* First frame: give up the panel reservation and start the countdown. */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        remove_panel_reserve(obj->FuturePanelX, obj->FuturePanelY, (uintptr_t)obj);
        obj->CurAnim = DISAPPEAR_ANIM;
        obj->Timer = DISAPPEAR_FRAMES;
        return (DisappearResult){0};
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return (DisappearResult){0};
    }

    /* Countdown over: run the teardown, disable collision and destroy. */
    teardown_run(TEARDOWN_KIND_object_stateDisappear, TEARDOWN_NAME_ID_object_stateDisappear, (uintptr_t)obj);
    obj->CollisionDataPtr->Enabled = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return (DisappearResult){0};
}

/* object_stateDisappear(r5 = battle object) */
Next object_stateDisappear(void) {
    u32 object = R5;
    object_state_disappear(G(BattleObject, R5));
    R5 = object; /* the teardown handler's register code must not change the object */
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnCollisionChild_80C24D2 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define COLLISION_OBJ_INDEX 0x34

/* Spawn type-1 object 0x34 at (x, y, z) for `parent`. The new object takes the parent's alliance and
 * facing, the given element and collision data, and the collision data is marked as in use. Returns 1
 * if the object was spawned. */
u32 spawn_child_with_collision(u32 first_arg, u32 x, u32 element, u32 y_arg, u32 z_arg, u32 params,
                               BattleObject *parent, u32 extra_vars, CollisionData *collision_data) {
    SpawnedBattleObject spawned = spawn_type1(COLLISION_OBJ_INDEX, x, y_arg, z_arg, params);
    if (spawned.object == NULL) {
        return first_arg;
    }

    BattleObject *child = spawned.object;
    child->Element = element;
    child->ExtraWord60 = extra_vars;
    child->RelatedObject1Ptr = parent;
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    child->CollisionDataPtr = collision_data;
    collision_data->Enabled = 1;
    return 1;
}

Next battleObject_spawnCollisionChild_80C24D2(void) {
    u32 first_arg = R0, x = R1, y = R2, parent = R5;
    spawn_child_with_collision(first_arg, x, y, y, R3, R4, G(BattleObject, parent), R6, G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_countPanelsForAlliance ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);

/* Count the panels (other than the object's own) that carry the panel flag of the
 * object's alliance. The panels are listed in the object's buffer and the count
 * is stored in Param2. */
void count_panels_for_alliance(BattleObject *obj) {
    u32 alliance = obj->Alliance;
    u32 required_flags = off_80C2510[alliance];

    u32 count = get_other_panels_filtered(required_flags, 0, obj, &obj->ExtraByte6c);

    obj->Param2 = count;
}

/* battle_countPanelsForAlliance(r5 = battle object) */
Next battle_countPanelsForAlliance(void) {
    count_panels_for_alliance(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_pickAttackPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_battle_pickAttackPanel(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_battle_pickAttackPanel(u32 object, u32 aux, u32 wanted_set,
                                                                          u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum {
    ATTACK_PATTERN_MAX_STEPS = 6,
    ATTACK_PATTERN_END = 0xFF,
    SPOT_X_MASK = 7, /* a remembered spot holds x in its low bits */
    SPOT_Y_SHIFT = 4 /* and y in its high nibble */
};

/* Pick the panel to attack. For each remembered spot (starting at Param1, up to Param2),
 * try the offsets of the attack pattern and take the first resulting panel that passes the
 * panel check. If none passes but one of them was the related object's panel, use that. */
AttackPick pick_attack_panel_battle_pickAttackPanel(u32 patternId, BattleObject *obj) {
    AttackPick pick = {0};
    AttackPatternStep *pattern = off_80C25E4[patternId];
    u32 enemyDirection = call_object_getEnemyDirection_battle_pickAttackPanel(obj);
    bool sawTargetPanel = false;
    bool found = false;
    s32 spotIndex = obj->Param1;

    do {
        u32 stepIndex;
        for (stepIndex = 0; stepIndex < ATTACK_PATTERN_MAX_STEPS; stepIndex++) {

            const AttackPatternStep *step = &pattern[stepIndex];
            u32 kind = step->kind;
            u32 dx, dy, spot, x, y, targetY;
            BattleObject *target;

            if (kind == ATTACK_PATTERN_END) {
                pick.y = kind;
                /* the original leaves the step's address here */
                pick.kind = (uintptr_t)pattern + stepIndex * sizeof(AttackPatternStep);
                break;
            }

            /* x offsets are mirrored to face the enemy */
            dx = step->dx * enemyDirection;
            dy = step->dy;
            spot = (&obj->ExtraByte6c)[spotIndex];
            x = (spot & SPOT_X_MASK) + dx;
            y = (spot >> SPOT_Y_SHIFT) + dy;

            if (call_object_checkPanelParameters_battle_pickAttackPanel(x, y, dword_80C25F8.unk_00,
                                                                        dword_80C25F8.unk_04) != 0) {
                pick.x = x;
                pick.y = y;
                pick.kind = kind;
                found = true;
                break;
            }

            target = obj->RelatedObject1Ptr;
            targetY = target->PanelY;
            if (x == target->PanelX && y == targetY) {
                sawTargetPanel = true;
            }

            pick.y = y;
            pick.kind = kind;
        }
        if (found) {
            break;
        }
        spotIndex++;
    } while (spotIndex < obj->Param2);

    if (!found) {
        BattleObject *target;

        if (!sawTargetPanel) {
            pick.x = 0;
            return pick;
        }

        target = obj->RelatedObject1Ptr;
        pick.x = target->PanelX;
        pick.y = target->PanelY;
        pick.kind = 0;
    }

    /* resume from the following spot next time, wrapping to the first */
    if (++spotIndex >= obj->Param2) {
        spotIndex = 0;
    }
    obj->Param1 = spotIndex;
    return pick;
}

Next battle_pickAttackPanel(void) {
    AttackPick pick = pick_attack_panel_battle_pickAttackPanel(R0, G(BattleObject, R5));
    R0 = pick.x;
    R1 = pick.y;
    R2 = pick.kind;
    RETURN_TO_CALLER();
}

/* ── battle_spawnFrontDimRegion ── */
FrontDirection front_direction_of(BattleObject *obj);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

/* Argument 7 of the dimming region spawn; the same for every kind. */
#define FRONT_DIM_REGION_PARAM7 3

/* Spawn a dimming collision region in front of the battle object `obj`.
 * `kind` selects how many panels ahead it lands and which attack values it uses.
 * Returns the second auxiliary value of the region spawn. */
u32 spawn_front_dim_region(u32 kind, BattleObject *obj) {
    /* front direction (toward the opponent) scaled by this kind's panel distance */
    u32 front = front_direction_of(obj).facing_multiplier;
    u32 distance = dword_80C2664[kind];
    u32 panel_x = front * distance + obj->PanelX;
    u32 panel_y = obj->PanelY;

    u32 element = obj->Element | byte_80C266C[kind];
    u32 hit_params = byte_80C2640[kind];
    /* the kind's base damage plus the value held in the object's ExtraVars */
    u32 damage = byte_80C2654[kind] + obj->ExtraWord60;

    DimmingRegionResult spawned =
        spawn_dimming_region(panel_x, panel_y, element, 0, hit_params, obj, damage, FRONT_DIM_REGION_PARAM7);
    return spawned.aux2;
}

/* battle_spawnFrontDimRegion(r0 = kind, r5 = battle object) -> r2 */
Next battle_spawnFrontDimRegion(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R2 = spawn_front_dim_region(R0, G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_snapToRelatedObjectPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_snapToRelatedObjectPanel(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_snapToRelatedObjectPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Half-step offset behind the related object, in 16.16 fixed point (10 pixels). */
#define SNAP_X_OFFSET 0xA0000u

/* Move the object onto its related object's panel, ground it (Z = 0), then
 * nudge its X by 10 pixels opposite to the direction it is facing. */
SnapResult snap_to_related_object_panel(BattleObject *obj) {
    SnapResult result;
    BattleObject *related = obj->RelatedObject1Ptr;
    u8 panelX = related->PanelX;
    u8 panelY = related->PanelY;
    u32 frontDirection;

    obj->PanelX = panelX;
    obj->PanelY = panelY;
    call_object_setCoordinatesFromPanels_battle_snapToRelatedObjectPanel(obj);
    obj->ZCoord = 0;

    frontDirection = call_object_getFrontDirection_battle_snapToRelatedObjectPanel(obj);
    result.offsetX = (0u - frontDirection) * SNAP_X_OFFSET;
    result.baseX = obj->XCoord;
    result.x = result.baseX + result.offsetX;
    obj->XCoord = result.x;
    return result;
}

Next battle_snapToRelatedObjectPanel(void) {
    SnapResult result = snap_to_related_object_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnEffectInFront_80C26A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80C26A0(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80C26A0(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80C26A0;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80C26A0 call_object_getCoordinatesForPanels_sub_80C26A0(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80C26A0){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Height above the panel in 16.16 fixed point. */
#define EFFECT_HEIGHT_sub_80C26A0 (0x10 << 16)

/* Spawn an effect one panel ahead, matching the object's facing. */
void spawn_effect_in_front(u32 effectParams, BattleObject *object, BattleObject *objectAddr) {
    u32 flip = call_object_getFlip_sub_80C26A0(objectAddr);
    effectParams += flip << 8;

    u32 direction = call_object_getFrontDirection_sub_80C26A0(objectAddr);
    u32 panelX = object->PanelX + direction;
    u32 panelY = object->PanelY;
    call_object_getCoordinatesForPanels_result_sub_80C26A0 coords =
        call_object_getCoordinatesForPanels_sub_80C26A0(panelX, panelY);

    spawn_effect_object_0(coords.x, coords.y, EFFECT_HEIGHT_sub_80C26A0, effectParams);
}

/* The caller's r4 and r5 survive the effect spawn. */
Next battleObject_spawnEffectInFront_80C26A0(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    spawn_effect_in_front(R0, G(BattleObject, R5), G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnEffectTwoPanelsAhead_80C26C8 ── */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80C26C8(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80C26C8;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80C26C8 call_object_getCoordinatesForPanels_sub_80C26C8(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80C26C8){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum { EFFECT_DISTANCE_PANELS = 2, TWO_PANELS_AHEAD_EFFECT_TYPE = 0x59 };

/* Spawn an effect two panels ahead and give it a half-second lifetime. */
void spawn_effect_two_panels_ahead(BattleObject *object, BattleObject *objectAddr) {
    u32 direction = call_object_getFrontDirection_sub_80C26C8(objectAddr);
    u32 panelX = object->PanelX + direction * EFFECT_DISTANCE_PANELS;
    u32 panelY = object->PanelY;

    call_object_getCoordinatesForPanels_result_sub_80C26C8 position =
        call_object_getCoordinatesForPanels_sub_80C26C8(panelX, panelY);

    BattleObject *effect = spawn_effect_object_0(position.x, position.y, 0, TWO_PANELS_AHEAD_EFFECT_TYPE);
    effect->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
}

Next battleObject_spawnEffectTwoPanelsAhead_80C26C8(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    spawn_effect_two_panels_ahead(G(BattleObject, R5), G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}
