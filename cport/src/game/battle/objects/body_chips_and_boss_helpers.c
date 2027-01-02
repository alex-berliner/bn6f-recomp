/*
 * battle/objects/body_chips_and_boss_helpers.c
 * The body change of the arm and dark chips, flying charge pieces, and helpers of EraseMan, Gregar and
 * CircusMan.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x84_80E9570 ── */
/* the handlers of off_80E9584 (typed functions, called directly) */
void object_timefreeze_begin(BattleObject *obj);
u32 run_custom_screen_transform_action(BattleObject *object, u32 caller_state, u32 caller_data);
u32 end_time_freeze(BattleObject *obj);
/* Run the current step of the time-freeze transformation sequence:
 * begin the time freeze, run the custom-screen transform, then end the freeze.
 * CurState is a byte offset into the handler table (0, 4, 8). */
static u32 run_timefreeze_transform_state(BattleObject *object, u32 caller_state, u32 caller_data) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(object);
        return (uintptr_t)object;
    case CUR_STATE_UPDATE:
        return run_custom_screen_transform_action(object, caller_state, caller_data);
    case CUR_STATE_DESTROY:
        return end_time_freeze(object);
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4903b500) */
        return (uintptr_t)object;
    }
}

/* t4_0x84_80E9570(r5 = battle object) */
Next t4_0x84_80E9570(void) {
    R5 = run_timefreeze_transform_state(G(BattleObject, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── object_customScreenTransformRunAction ── */
/* the handlers of off_80E95A4 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
BeastOutTransformResult run_beast_out_transform_step(BattleObject *object, u32 object_address, u32 sound_param,
                                                     u32 caller_value, u32 caller_state, u32 caller_data);
u32 undim_battle_object(BattleObject *object);

/* Values of CurAction: byte offsets into the handler table off_80E95A4. */
enum {
    ACTION_DIM_SCREEN_object_customScreenTransformRunAction = 0,
    ACTION_DRAW_CHIP_NAME_object_customScreenTransformRunAction = 4,
    ACTION_BEAST_OUT_TRANSFORM = 8,
    ACTION_UNDIM_SCREEN_object_customScreenTransformRunAction = 12,
};

/* Custom-screen transformation sequence: run the handler for the object's current action
 * (dim screen, draw chip name, Beast Out transform, undim screen).
 * Returns the object's address, or what the undim handler gives back for it. */
u32 run_custom_screen_transform_action(BattleObject *object, u32 caller_state, u32 caller_data) {
    switch (object->CurAction) {
    case ACTION_DIM_SCREEN_object_customScreenTransformRunAction:
        update_dim_screen(object);
        return (uintptr_t)object;
    case ACTION_DRAW_CHIP_NAME_object_customScreenTransformRunAction:
        chip_name_dispatch(object);
        return (uintptr_t)object;
    case ACTION_BEAST_OUT_TRANSFORM:
        run_beast_out_transform_step(object, (uintptr_t)object, 0, 0, caller_state, caller_data);
        return (uintptr_t)object;
    case ACTION_UNDIM_SCREEN_object_customScreenTransformRunAction:
        return undim_battle_object(object);
    default: /* not an action of the handler table */
        return (uintptr_t)object;
    }
}

/* object_customScreenTransformRunAction(r5 = battle object) */
Next object_customScreenTransformRunAction(void) {
    R5 = run_custom_screen_transform_action(G(BattleObject, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTransformRunAction ── */
BeastOutTransformResult beast_out_transform_action(BattleObject *obj, u32 r2, u32 r4, u32 r6, u32 r7);
NaviFormResult update_navi_form(BattleObject *obj);
void arm_effect_tick(BattleObject *obj, u32 sound_param);
void clear_related_flag_and_end_action(BattleObject *obj);

/* Steps of the Beast Out transformation, as byte offsets into the step handler table */
enum { STEP_TRANSFORM_ANIMATION = 0, STEP_UPDATE_NAVI_FORM = 4, STEP_ARM_EFFECT = 8, STEP_END_ACTION = 12 };

/* Run the current step of the Beast Out transformation, chosen by the action object's Param1.
 * Returns what the transform animation step leaves behind; the other steps keep the object's
 * address and the caller's words as they were.
 * The caller's value, state and data words are only handed on to the transform animation step. */
BeastOutTransformResult run_beast_out_transform_step(BattleObject *object, u32 object_address, u32 sound_param,
                                                     u32 caller_value, u32 caller_state, u32 caller_data) {
    /* same order as the transform step's results: value, object address, state, data */
    BeastOutTransformResult unchanged = {caller_value, object_address, caller_state, caller_data};

    switch (object->Param1 << 2) {
    case STEP_TRANSFORM_ANIMATION:
        return beast_out_transform_action(object, sound_param, caller_value, caller_state, caller_data);
    case STEP_UPDATE_NAVI_FORM:
        update_navi_form(object);
        break;
    case STEP_ARM_EFFECT:
        arm_effect_tick(object, sound_param);
        break;
    case STEP_END_ACTION:
        clear_related_flag_and_end_action(object);
        break;
    default: /* past the end of the handler table: never selected */
        break;
    }
    return unchanged;
}

/* battle_beastOutTransformRunAction(the battle object) */
Next battle_beastOutTransformRunAction(void) {
    u32 saved_r4 = R4;
    R5 = run_beast_out_transform_step(G(BattleObject, R5), R5, R2, R4, R6, R7).r5;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTransformAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
typedef struct {
    u32 x;
    u32 y;
} call_getBattleArmPositionMaybe_8018810_result_battle_beastOutTransformAction;
/* generated wrapper: getBattleArmPositionMaybe_8018810 calls its typed function get_battle_arm_position directly (C values, no guest registers) */
static inline call_getBattleArmPositionMaybe_8018810_result_battle_beastOutTransformAction
call_getBattleArmPositionMaybe_8018810_battle_beastOutTransformAction(u32 r0, u32 pose, u32 facing_a, u32 facing_b) {
    ArmPosition_getBattleArmPositionMaybe_8018810 result = get_battle_arm_position((s32)r0, pose, facing_a, facing_b);
    return (call_getBattleArmPositionMaybe_8018810_result_battle_beastOutTransformAction){result.x, result.y};
}

typedef struct {
    u32 sound_param;
} call_spawn_t1_0x0_EffectObject_result_battle_beastOutTransformAction;
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline call_spawn_t1_0x0_EffectObject_result_battle_beastOutTransformAction
call_spawn_t1_0x0_EffectObject_battle_beastOutTransformAction(u32 r1, u32 r2, u32 r3, u32 r4) {
    SpawnedBattleObject result = spawn_type4(0, r1, r2, r3, r4);
    return (call_spawn_t1_0x0_EffectObject_result_battle_beastOutTransformAction){result.neighbor_or_slot_mask};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_beastOutTransformAction(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 compute_beast_damage_cap(BattleObject *battle_object);

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
/* generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject calls its typed function set_navi_stats_byte_for_object directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_beastOutTransformAction(
    u32 offset, u32 value, BattleObject *battle_object) {
    set_navi_stats_byte_for_object(battle_object, offset, (u8)value);
}

NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline Rec_begin_beast_out_stats *call_GetBattleNaviStatsAddr(u32 navi_index) {
    return G(Rec_begin_beast_out_stats, navi_stats_addr(navi_index).entry_address);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_battle_beastOutTransformAction(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

u32 no_custom_plus_status(void);
/* generated wrapper: battle_IsNoCustomPlusActive_80107C0 calls its typed function no_custom_plus_status directly (C values, no guest registers) */
static inline u32 call_battle_IsNoCustomPlusActive_80107C0(void) {
    return no_custom_plus_status();
}

u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);

enum {
    BEAST_OUT_EFFECT_PARAMS = 0x5A, /* effect spawned at the navi's arm */
    BEAST_OUT_ROAR_SFX = 0x119,
    BEAST_OUT_CUE_TIMER = 0x1C, /* timer value at which the second cue plays */
    BEAST_OUT_MIN_DAMAGE_CAP = 5,
    NAVI_STAT_BUSTER_ATTACK = 1,
    NAVI_STAT_BUSTER_RAPID = 2,
    NAVI_STAT_BUSTER_CHARGE = 3,
    NAVI_STAT_SLOT_07 = 7,
    NAVI_STAT_CUSTOM_SIZE = 0xA,
    NAVI_STAT_PHASE_MARK = 0x63,
    BEAST_OUT_BUSTER_LEVEL = 4,
    BEAST_OUT_CUSTOM_SIZE = 8,
    NAVI_STAT_SLOT_07_UNSET = 0xFF,
    BEAST_OUT_SLOT_07_DEFAULT = 0x3B,
    BEAST_OUT_OBJECT_FLAGS = 0x40030,
    BEAST_OUT_SELF_COLLISION_ARG = 0x10,
    BEAST_OUT_TARGET_COLLISION_ARG = 2
};

/* Main path, taken once when CurPhase is 0: roar effect and sound, then the
 * beast-out stat boosts. Returns the collision update's result. */
static u32 begin_beast_out(BattleObject *obj) {
    BattleObject *related;
    u32 x, y, z;
    u32 arm_x, arm_y;
    call_getBattleArmPositionMaybe_8018810_result_battle_beastOutTransformAction arm;
    call_spawn_t1_0x0_EffectObject_result_battle_beastOutTransformAction spawn;
    s32 damage_cap;
    u8 phase_mark;
    Rec_begin_beast_out_stats *stats;
    u32 no_custom;

    obj->CurPhase = 1;
    obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;

    related = obj->RelatedObject1Ptr;
    x = related->XCoord;
    y = related->YCoord;
    z = related->ZCoord;

    /* Beast arm position, from the related object's name and this object's alliance/facing */
    arm = call_getBattleArmPositionMaybe_8018810_battle_beastOutTransformAction(related->NameID, 0, obj->Alliance,
                                                                                obj->DirectionFlip);
    arm_x = arm.x << 16;
    arm_y = arm.y << 16;

    /* Spawn the transform effect at the arm, then play the roar with the parameter the spawn leaves */
    spawn =
        call_spawn_t1_0x0_EffectObject_battle_beastOutTransformAction(x + arm_x, y, z + arm_y, BEAST_OUT_EFFECT_PARAMS);
    call_PlaySoundEffect_battle_beastOutTransformAction(BEAST_OUT_ROAR_SFX, spawn.sound_param);

    /* The original reloads the related object here */
    related = obj->RelatedObject1Ptr;
    damage_cap = compute_beast_damage_cap(related);
    if (damage_cap < BEAST_OUT_MIN_DAMAGE_CAP) {
        /* Shortfall against the cap is added to the buster attack */
        u32 shortfall = BEAST_OUT_MIN_DAMAGE_CAP - damage_cap;
        u32 attack = get_alliance_navi_stats_byte(related, NAVI_STAT_BUSTER_ATTACK);
        call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_beastOutTransformAction(
            NAVI_STAT_BUSTER_ATTACK, attack + shortfall, related);
    }

    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_beastOutTransformAction(
        NAVI_STAT_BUSTER_RAPID, BEAST_OUT_BUSTER_LEVEL, related);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_beastOutTransformAction(
        NAVI_STAT_BUSTER_CHARGE, BEAST_OUT_BUSTER_LEVEL, related);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_beastOutTransformAction(NAVI_STAT_CUSTOM_SIZE,
                                                                                        BEAST_OUT_CUSTOM_SIZE, related);

    /* A nonzero phase mark is moved past the current battle phase once the phase reaches it */
    phase_mark = get_alliance_navi_stats_byte(related, NAVI_STAT_PHASE_MARK);
    if (phase_mark != 0) {
        u8 phase = eToolkit.BattleStatePtr->BattlePhase;
        if (phase >= phase_mark) {
            call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_beastOutTransformAction(NAVI_STAT_PHASE_MARK,
                                                                                                phase + 1, related);
        }
    }

    /* Stat 7 at 0xFF means unset: give it the default and mirror it into the navi stats block */
    if (get_alliance_navi_stats_byte(related, NAVI_STAT_SLOT_07) == NAVI_STAT_SLOT_07_UNSET) {
        call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_beastOutTransformAction(
            NAVI_STAT_SLOT_07, BEAST_OUT_SLOT_07_DEFAULT, related);
        stats = call_GetBattleNaviStatsAddr(related->Alliance);
        stats->unk_07 = BEAST_OUT_SLOT_07_DEFAULT;
    }

    call_object_setFlag1_battle_beastOutTransformAction(BEAST_OUT_OBJECT_FLAGS, related);

    stats = call_GetBattleNaviStatsAddr(related->Alliance);
    stats->unk_1B = 1;
    stats->unk_1C = 1;
    stats->unk_1D = 1;

    no_custom = call_battle_IsNoCustomPlusActive_80107C0();
    return update_collision_data(related, no_custom, BEAST_OUT_SELF_COLLISION_ARG, BEAST_OUT_TARGET_COLLISION_ARG);
}

/* Timer step shared by both paths: cue at the cue time, count down, and when it
 * runs out, reset the action and phase. */
static void tick_beast_out_timer(BattleObject *obj, u32 sound_param) {
    if (obj->Timer == BEAST_OUT_CUE_TIMER) {
        call_PlaySoundEffect_battle_beastOutTransformAction(SOUND_LOG_IN_77, sound_param);
    }

    if (obj->Timer-- == 0) {
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* Beast Out action step. The three kept words are handed back to the caller unchanged,
 * together with the object's address. */
BeastOutTransformResult beast_out_transform_action(BattleObject *obj, u32 sound_param, u32 kept_first, u32 kept_second,
                                                   u32 kept_third) {
    /* A fresh start only happens in phase 0; otherwise the sound parameter is the entry value */
    if (obj->CurPhase == 0) {
        sound_param = begin_beast_out(obj);
    }

    tick_beast_out_timer(obj, sound_param);
    return (BeastOutTransformResult){kept_first, (uintptr_t)obj, kept_second, kept_third};
}

/* battle_beastOutTransformAction(r2 = sound parameter, r5 = object, r10 = toolkit) */
Next battle_beastOutTransformAction(void) {
    BeastOutTransformResult res = beast_out_transform_action(G(BattleObject, R5), R2, R4, R6, R7);
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_updateNaviForm ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 sound_param;
} call_spawn_t1_0x0_EffectObject_result_battle_updateNaviForm;
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline call_spawn_t1_0x0_EffectObject_result_battle_updateNaviForm
call_spawn_t1_0x0_EffectObject_battle_updateNaviForm(u32 r1, u32 r2, u32 r3, u32 r4) {
    SpawnedBattleObject result = spawn_type4(0, r1, r2, r3, r4);
    return (call_spawn_t1_0x0_EffectObject_result_battle_updateNaviForm){result.neighbor_or_slot_mask};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_updateNaviForm(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
/* generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject calls its typed function set_navi_stats_byte_for_object directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_updateNaviForm(
    u32 offset, u32 value, BattleObject *battle_object) {
    set_navi_stats_byte_for_object(battle_object, offset, (u8)value);
}

NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline Rec_begin_navi_form_navi_stats *call_GetBattleNaviStatsAddr_battle_updateNaviForm(u32 navi_index) {
    return G(Rec_begin_navi_form_navi_stats, navi_stats_addr(navi_index).entry_address);
}

u32 set_related_object1_attack_power(u8 power, BattleObject *battle_object);
/* generated wrapper: battle_setRelatedObject1AttackPower calls its typed function set_related_object1_attack_power directly (C values, no guest registers) */
static inline void call_battle_setRelatedObject1AttackPower(u32 power, BattleObject *battle_object) {
    set_related_object1_attack_power((u8)power, battle_object);
}

/* Navi-form state, one tick per call. */

enum {
    NAVI_FORM_FLASH_EFFECT = 0x5B, /* effect spawned at the related object */
    NAVI_FORM_SOUND = 0x143,       /* sound played when the form change starts */
    NAVI_STATS_FORM_OFFSET = 5     /* NaviStats byte holding the navi's form */
};

/* First tick of the form change: switch to phase 1, start the timer, spawn the
 * effect, play the sound, and apply the form to the navi's stats. */
static void begin_navi_form(BattleObject *obj) {
    obj->CurPhase = 1;
    obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;

    BattleObject *related = obj->RelatedObject1Ptr;
    u32 x = related->XCoord;
    u32 y = related->YCoord;
    call_spawn_t1_0x0_EffectObject_result_battle_updateNaviForm flash =
        call_spawn_t1_0x0_EffectObject_battle_updateNaviForm(x, y, 0, NAVI_FORM_FLASH_EFFECT);
    call_PlaySoundEffect_battle_updateNaviForm(NAVI_FORM_SOUND, flash.sound_param);

    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_updateNaviForm(NAVI_STATS_FORM_OFFSET, obj->Param2,
                                                                               obj);

    u32 alliance = obj->Alliance;
    Rec_begin_navi_form_navi_stats *navi_stats = call_GetBattleNaviStatsAddr_battle_updateNaviForm(alliance);
    u8 form = obj->Param2;
    navi_stats->unk_05 = form;
    call_battle_setRelatedObject1AttackPower(form, obj);
}

/* Count the timer down. When it runs out, move the action on and end the phase. */
static NaviFormResult tick_navi_form_timer(BattleObject *obj) {
    u32 old = obj->Timer;
    u32 decremented = old - 1;
    obj->Timer = decremented;

    if (old != 0) {
        /* timer value, then the two operands of the countdown's flags */
        NaviFormResult counting = {decremented, old, -1};
        return counting;
    }

    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
    NaviFormResult expired = {0, 0, 0};
    return expired;
}

NaviFormResult update_navi_form(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        begin_navi_form(obj);
    }
    return tick_navi_form_timer(obj);
}

/* The original pushes and pops r4, so r4 is restored on the way out. */
Next battle_updateNaviForm(void) {
    u32 saved_r4 = R4;
    update_navi_form(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_armEffectAndSetNaviStatsByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
/* generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject calls its typed function set_navi_stats_byte_for_object directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte_AllianceFromBattleObject_object_armEffectAndSetNaviStatsByte(
    u32 offset, u32 value, BattleObject *battle_object) {
    set_navi_stats_byte_for_object(battle_object, offset, (u8)value);
}

NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline Rec_arm_effect_tick_navi_stats *call_GetBattleNaviStatsAddr_object_armEffectAndSetNaviStatsByte(
    u32 navi_index) {
    return G(Rec_arm_effect_tick_navi_stats, navi_stats_addr(navi_index).entry_address);
}

u32 set_related_object1_attack_power(u8 power, BattleObject *battle_object);
/* generated wrapper: battle_setRelatedObject1AttackPower calls its typed function set_related_object1_attack_power directly (C values, no guest registers) */
static inline u32 call_battle_setRelatedObject1AttackPower_object_armEffectAndSetNaviStatsByte(
    u32 power, BattleObject *battle_object) {
    return set_related_object1_attack_power((u8)power, battle_object);
}

ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* object_armEffectAndSetNaviStatsByte: 080E9714-080E9784 THUMB, bn6f asm31.s:115402 */

enum {
    ARM_EFFECT_START_TIMER = 0x3C,   /* timer value set when the effect arms */
    ARM_EFFECT_SOUND_TIMER = 0x28,   /* timer value at which the log-in sound plays */
    ARM_EFFECT_NEXT_ACTION = 0x0C,   /* CurAction set when the timer runs out */
    ARM_EFFECT_OBJECT_PARAMS = 0x5C, /* low part of the spawned effect's parameter word */
    ARM_EFFECT_ARM_POSE = 0,         /* pose used to look up the arm attachment offset */
    ARM_EFFECT_NAVI_STATS_OFFSET = 5 /* NaviStats byte that receives Param2 */
};

void arm_effect_tick(BattleObject *obj, u32 sound_param) {
    /* First run: arm the effect and spawn it. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        obj->Timer = ARM_EFFECT_START_TIMER;

        BattleObject *related = obj->RelatedObject1Ptr;
        /* The related object's position is read before the arm offset lookup. */
        u32 related_x = related->XCoord;
        u32 related_y = related->YCoord;
        u32 related_z = related->ZCoord;

        ArmPosition_getBattleArmPositionMaybe_8018810 arm =
            get_battle_arm_position(related->NameID, ARM_EFFECT_ARM_POSE, obj->Alliance, obj->DirectionFlip);

        u32 x_offset = arm.x << 16;
        /* Shifting the already-shifted value leaves 0 in 32 bits; kept as the original computes it. */
        u32 z_offset = x_offset << 16;

        u32 effect_params = ARM_EFFECT_OBJECT_PARAMS | (obj->Param3 << 16);
        spawn_effect_object_0(related_x + x_offset, related_y, related_z + z_offset, effect_params);

        call_SetBattleNaviStatsByte_AllianceFromBattleObject_object_armEffectAndSetNaviStatsByte(
            ARM_EFFECT_NAVI_STATS_OFFSET, obj->Param2, obj);

        /* Store the param into the navi stats block. */
        Rec_arm_effect_tick_navi_stats *navi_stats =
            call_GetBattleNaviStatsAddr_object_armEffectAndSetNaviStatsByte(obj->Alliance);
        u8 attack_power = obj->Param2;
        navi_stats->unk_05 = attack_power;
        /* The sound call below receives what this call returns on the first run. */
        sound_param = call_battle_setRelatedObject1AttackPower_object_armEffectAndSetNaviStatsByte(attack_power, obj);
    }

    /* Shared tail: play the sound on one tick, then count the timer down. */
    if (obj->Timer == ARM_EFFECT_SOUND_TIMER) {
        play_sound_effect(SOUND_LOG_IN_77, sound_param);
    }

    if (obj->Timer-- == 0) {
        /* Timer ran out: advance to the next action and reset the phase. */
        obj->CurAction = ARM_EFFECT_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next object_armEffectAndSetNaviStatsByte(void) {
    u32 entry_r4 = R4; /* the original pops r4 back to its entry value */
    u32 object = R5;   /* the original leaves the object register as it was */
    arm_effect_tick(G(BattleObject, R5), R2);
    R4 = entry_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_clearRelatedFlagAndEndAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object);
/* generated wrapper: SetAIData_Unk_44_Flag calls its typed function set_ai_data_flags directly (C values, no guest registers) */
static inline void call_SetAIData_Unk_44_Flag(u32 flag_bits, BattleObject *battle_object) {
    set_ai_data_flags(flag_bits, battle_object);
}

/* AI data flag (field Unk_44) passed to SetAIData_Unk_44_Flag for the related object.
 * This is the word the original loads from byte_80E97E4. */
#define RELATED_OBJECT_AI_FLAG 0x20000000

/* Call SetAIData_Unk_44_Flag on the related object, then switch this battle object to action 0xC,
 * starting at its first phase. */
void clear_related_flag_and_end_action(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;
    call_SetAIData_Unk_44_Flag(RELATED_OBJECT_AI_FLAG, related);

    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    /* clears both CurPhase and PhaseInitialized */
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next ai_clearRelatedFlagAndEndAction(void) {
    u32 obj = R5;
    clear_related_flag_and_end_action(G(BattleObject, obj));
    R5 = obj; /* the callee wrapper pointed r5 at the related object */
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Obj84_80E979C ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_OBJECT_INDEX_sub_80E979C = 0x84 /* type-4 object that this function spawns */
};

/* Spawn a type-4 object (0x84) on the given panel as a child of `parent`,
 * on the same side and facing the same way, carrying the given damage and chip ID.
 * spawnZ and spawnParams are only handed through to the spawner. */
SpawnChildResult_sub_80E979C spawn_child_object_sub_80E979C(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *parent, u32 damage,
                                                            u32 chipId) {
    BattleObject *object = spawn_type4(SPAWNED_OBJECT_INDEX_sub_80E979C, panelY, element, spawnZ, spawnParams).object;
    SpawnChildResult_sub_80E979C result = {object, element, parent};

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return result;
}

/* battle_spawnType4Obj84_80E979C(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = new object */
Next battle_spawnType4Obj84_80E979C(void) {
    SpawnChildResult_sub_80E979C result =
        spawn_child_object_sub_80E979C(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = (u32)(uintptr_t)result.object;
    R3 = result.element;
    R5 = (u32)(uintptr_t)result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_setRelatedObject1AttackPower ── */
/* B-button ids, named for how setting the attack power treats them. */
enum {
    B_BUTTON_RESET_FIRST = 3,  /* cleared to none */
    B_BUTTON_RESET_SECOND = 4, /* cleared to none */
    B_BUTTON_TO_BE_REMAPPED = 0x2C,
    B_BUTTON_REMAP_TARGET = 0x2B /* replaces the remapped id */
};

/* Pointer to the AI data of the battle object's related object 1. */
static AIData *related1_ai_data(BattleObject *battle_object) {
    BattleObject *related = battle_object->RelatedObject1Ptr;
    return related->AIDataPtr;
}

/* Write the B-button id into the related object 1's AI data. */
static void set_related1_b_button(BattleObject *battle_object, u8 button) {
    related1_ai_data(battle_object)->BButton = button;
}

/* Store the attack power, then normalize the B button.
 * The two reset ids are cleared to 0; the id to be remapped is replaced by its target.
 * Returns 0 after a reset, else the remap target id (whether or not a remap happened). */
u32 set_related_object1_attack_power(u8 power, BattleObject *battle_object) {
    AIData *ai_data = related1_ai_data(battle_object);
    ai_data->BPwrAtk = power;
    u8 button = ai_data->BButton;

    if (button == B_BUTTON_RESET_FIRST || button == B_BUTTON_RESET_SECOND) {
        set_related1_b_button(battle_object, 0);
        return 0;
    }
    if (button == B_BUTTON_TO_BE_REMAPPED) {
        set_related1_b_button(battle_object, B_BUTTON_REMAP_TARGET);
    }
    return B_BUTTON_REMAP_TARGET;
}

/* battle_setRelatedObject1AttackPower(r1 = attack power, r5 = battle object) -> r2 */
Next battle_setRelatedObject1AttackPower(void) {
    R2 = set_related_object1_attack_power((u8)R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t4_0x87_80E97F0 ── */
/* the handlers of off_80E9804 (typed functions, called directly) */
FlyInitResult init_fly_to_player(BattleObject *object);
void run_object_action_or_despawn(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Dispatch the battle object's current state to its handler. The handler
 * table at A_off_80E9804 is indexed by the state byte as a byte offset.
 * The handler returns straight to our caller, so the caller's return
 * address is kept across the call. */

/* Selectors of off_80E9804 (a byte offset; the ROM words, in order: 0x080e9811, 0x080e98df, 0x08003459). */
static void run_object_state_handler_t4_0x87_80E97F0(
    Rec_run_object_state_handler_t4_0x87_80E97F0_battle_object *battle_object) {
    u32 cur_state = battle_object->CurState;
    switch (cur_state) {
    case CUR_STATE_INITIALIZE:
        init_fly_to_player((BattleObject *)battle_object);
        break;
    case CUR_STATE_UPDATE:
        run_object_action_or_despawn((BattleObject *)battle_object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory((BattleObject *)battle_object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf724b500) */
        break;
    }
}

Next t4_0x87_80E97F0(void) {
    u32 saved_r4 = R4;
    u32 caller_lr = LR;
    run_object_state_handler_t4_0x87_80E97F0(G(Rec_run_object_state_handler_t4_0x87_80E97F0_battle_object, R5));
    LR = caller_lr;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── initFlyToPlayer ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
FindPlayerResult find_player_actor(u32 alliance);
u32 flip_direction(u32 a, u32 b);

enum {
    FLY_SPRITE_LOAD_FLAGS_initFlyToPlayer = 0x80,
    SPRITE_VARIANT_WITH_SCRIPT_PARAM = 2, /* Param1 value whose sprite also takes a script parameter */
    TARGET_X_OFFSET = 0x14,               /* horizontal distance kept from the player's position */
    FLY_FRAMES = 9,
    TARGET_HEIGHT = 0x10 << 16 /* 16.16 fixed point */
};

/* Result of init_fly_to_player: the values the adapter must leave in r0, r1 and the flags. */

/* Set up the object to fly to its target player over 9 frames.
 * Its sprite comes from a table entry chosen by Param1. */
FlyInitResult init_fly_to_player(BattleObject *object) {
    FlyInitResult result;
    ObjectHeader *header = (ObjectHeader *)object;

    update_object_panels(object);

    /* Load the sprite from the table entry selected by Param1: category in the low byte, index in the high byte. */
    u16 spriteEntry = byte_80E98C0[object->Param1];
    load_object_sprite_sprite_load(FLY_SPRITE_LOAD_FLAGS_initFlyToPlayer, spriteEntry & 0xFF, spriteEntry >> 8, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Play the animation from Param3 and remember it in both animation fields. */
    u8 anim = object->Param3;
    object->CurAnim = anim;
    object->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    /* Palette from Param4, then copy the object's current flip onto the sprite. */
    set_sprite_palette(object->Param4, header);
    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    if (object->Param1 == SPRITE_VARIANT_WITH_SCRIPT_PARAM) {
        store_script_param(header, object->ExtraWord68);
    }

    /* Find the target player and start from its position. */
    BattleObject *player = find_player_actor(object->Param2).actor;
    object->RelatedObject1Ptr = player;
    object->ExtraWord60 = player->XCoord;
    object->ExtraWord64 = player->YCoord;

    /* Offset the stored X by 20 units per facing step, in 16.16 fixed point. */
    u32 facing = flip_direction(player->Alliance, player->DirectionFlip);
    u32 offsetX = (facing * TARGET_X_OFFSET) << 16;
    u32 targetX = object->ExtraWord60 + offsetX;
    object->ExtraWord60 = targetX;

    /* Horizontal and vertical velocity: distance to the target spread over the flight. */
    u32 xDistance = targetX - object->XCoord;
    object->Timer = FLY_FRAMES;
    object->XVelocity = bios_divide(xDistance, FLY_FRAMES).quotient;

    u32 yDistance = object->ExtraWord64 - object->YCoord;
    object->YVelocity = bios_divide(yDistance, FLY_FRAMES).quotient;

    /* Vertical velocity toward the target height over the flight. */
    u32 zTarget = TARGET_HEIGHT;
    u32 zValue = object->ZCoord;
    object->ZVelocity = bios_divide(zTarget - zValue, FLY_FRAMES).quotient;

    /* Show the object and enter the update state. */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    result.state = CUR_STATE_UPDATE;
    result.flagMask = OBJECT_FLAG_VISIBLE;
    result.zTarget = zTarget;
    result.zValue = zValue;
    return result;
}

/* initFlyToPlayer: r5 = object -> r0 = CUR_STATE_UPDATE, r1 = 2, flags from the last SUBS and MOV. */
Next initFlyToPlayer(void) {
    FlyInitResult result = init_fly_to_player(G(BattleObject, R5));
    R0 = result.state;
    R1 = result.flagMask;
    SET_FLAGS_CMP(result.zTarget, result.zValue);
    SET_FLAGS_NZ(result.state);
    RETURN_TO_CALLER();
}

/* ── object_runActionOrDespawn ── */
BattleOverResult check_battle_over(void);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void charge_step_object_update(BattleObject *obj);

enum {
    /* CurAction is the byte offset of the handler in the action table */
    ACTION_CHARGE_STEP_UPDATE = 0,
    /* how far above the object the despawn effect appears (added to the Z coordinate) */
    DESPAWN_EFFECT_Z_RAISE = 0x100000,
    /* parameter word of the effect object spawned on despawn */
    DESPAWN_EFFECT_PARAMS = 0x12
};

/* Spawns the despawn effect slightly above the object and marks the object for destruction. */
static void despawn_object(BattleObject *object) {
    u32 effect_x = object->XCoord;
    u32 effect_y = object->YCoord;
    u32 effect_z = object->ZCoord + DESPAWN_EFFECT_Z_RAISE;

    spawn_effect_object_0(effect_x, effect_y, effect_z, DESPAWN_EFFECT_PARAMS);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Runs the object's current action, unless the battle check returns nonzero or the object's
 * panel is not valid, in which case the object is despawned. */
void run_object_action_or_despawn(BattleObject *object) {
    if (check_battle_over().result != 0) {
        despawn_object(object);
        return;
    }
    if (check_current_panel(object).resultX == 0) {
        despawn_object(object);
        return;
    }
    switch (object->CurAction) {
    case ACTION_CHARGE_STEP_UPDATE:
        charge_step_object_update(object);
        break;
    default: /* past the end of the action table: not a valid action */
        break;
    }
}

Next object_runActionOrDespawn(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    run_object_action_or_despawn(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_chargeStepObjectUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_chargeStepObjectUpdate(BattleObject *obj) {
    set_panels_from_object(obj);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline void call_sprite_update_battle_chargeStepObjectUpdate(ObjectHeader *header) {
    sprite_update_frame(header);
}

enum {
    RELATED_ACTION_CHARGE_SHOT = 0x58, /* action of the related object during which the timer runs */
    CHARGE_SHOT_MAX_STEPS = 8
};

/* The part of the AI data that logs the charge-shot steps, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x6C];
    u8 StepData[CHARGE_SHOT_MAX_STEPS]; /* per step: parameter | (animation << 4) */
} ChargeShotStepLog;

/* battle_chargeStepObjectUpdate: 080E991C-080E996E THUMB, bn6f asm31.s:117138
 * Moves the charge-shot object by its velocities, updates its panel position,
 * and while the related object's action is the charge shot counts down the timer.
 * When the timer runs out and fewer than the maximum number of steps are logged,
 * it advances the charge-shot step, records the step's data and destroys the object.
 * Finishes with sprite_update, whose flags and result registers the caller sees. */

/* Advance the charge-shot step counter and record this step's data in the AI block. */
static void advance_charge_shot_step(BattleObject *obj, BattleObject *related) {
    AIData *ai = related->AIDataPtr;
    s32 step = ai->ChargeShotStepIndex;

    if (step >= CHARGE_SHOT_MAX_STEPS) {
        return;
    }

    ai->ChargeShotStepIndex = step + 1;

    /* Store the object's parameter and animation index for this step. */
    u8 param = obj->Param1;
    u8 anim = obj->CurAnim;
    ChargeShotStepLog *log = (ChargeShotStepLog *)ai;
    log->StepData[step] = param | (anim << 4);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

void charge_step_object_update(BattleObject *obj) {
    /* Apply velocity to position (X, Y, Z). */
    obj->XCoord = obj->XCoord + obj->XVelocity;
    obj->YCoord = obj->YCoord + obj->YVelocity;
    obj->ZCoord = obj->ZCoord + obj->ZVelocity;

    call_object_setPanelsFromCoordinates_battle_chargeStepObjectUpdate(obj);

    BattleObject *related = obj->RelatedObject1Ptr;

    /* Only the charge-shot action runs the step logic. */
    if (related->CurAction == RELATED_ACTION_CHARGE_SHOT) {
        s32 timer = obj->Timer - 1;
        obj->Timer = timer;

        /* The timer is still running while it stays positive. */
        if (timer <= 0) {
            advance_charge_shot_step(obj, related);
        }
    }

    /* sprite_update's flags and results are the ones the original returns with. */
    call_sprite_update_battle_chargeStepObjectUpdate((ObjectHeader *)obj);
}

/* battle_chargeStepObjectUpdate: inputs r5 (object), lr; outputs flags and r0-r3 from sprite_update. */
Next battle_chargeStepObjectUpdate(void) {
    charge_step_object_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Obj87WithWord_80E996E ── */
enum {
    INHERITING_OBJECT_INDEX = 0x87, /* type 4 object that takes over the parent's alliance and facing */
};

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawns type 4 object 0x87. If that succeeds, the new object takes the parent's
 * alliance and direction-flip halfword, stores extraValue in its extra variables,
 * and has the 0x14 header flag bits cleared. */
void spawn_type87_inherit(u32 extraValue, BattleObject *parent, u32 x, u32 y, u32 z, u32 params) {
    BattleObject *object = spawn_type4(INHERITING_OBJECT_INDEX, x, y, z, params).object;
    if (object == NULL) {
        return;
    }

    /* Copy the extra value and alliance/direction flip from the parent. */
    object->ExtraWord68 = extraValue;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    object->Flags &= ~(OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);
}

Next battle_spawnType4Obj87WithWord_80E996E(void) {
    u32 saved_r5 = R5; /* the original pushes and pops it */
    spawn_type87_inherit(R0, G(BattleObject, R5), R1, R2, R3, R4);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── t4_0x88_80E9994 ── */
/* the handlers of off_80E99A8 (typed functions, called directly) */
u32 start_40_frame_wait(BattleObject *object);
ObjectUpdateResult_battle_objectUpdate update_battle_object_battle_objectUpdate(BattleObject *object, u32 extra_arg);
void free_battle_object_object_freeMemoryWrapper_8016C9C(BattleObject *object);
/* Run this battle object's handler for its current state:
 * battle_wait40FramesInit, battle_objectUpdate or object_freeMemoryWrapper_8016C9C.
 * CurState is a byte offset into the table of handler pointers. */
static void run_object_state_t4_0x88_80E9994(BattleObject *object, BattleObject *object_addr, u32 extra_arg) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        start_40_frame_wait(object);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_battle_objectUpdate(object, extra_arg);
        break;
    case CUR_STATE_DESTROY:
        free_battle_object_object_freeMemoryWrapper_8016C9C(object_addr);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2028b500) */
        break;
    }
}

/* t4_0x88_80E9994(r5 = battle object); registers and flags are left as the handler sets them */
Next t4_0x88_80E9994(void) {
    run_object_state_t4_0x88_80E9994(G(BattleObject, R5), G(BattleObject, R5), R8);
    RETURN_TO_CALLER();
}

/* ── battle_wait40FramesInit ── */
/* Start a 40-frame wait on a battle object: arm its timer and move it to the update state (this also
 * resets the action, phase and phase-initialized bytes). */
u32 start_40_frame_wait(BattleObject *object) {
    u32 state = CUR_STATE_UPDATE;

    object->Timer = BATTLE_OBJECT_TIMER_FORTY_FRAME_WAIT;
    object->CurStateActionPhaseAndPhaseInitialized = state;
    return state;
}

Next battle_wait40FramesInit(void) {
    start_40_frame_wait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* status: the battle-over value; aux1 and aux3 are spare outputs the caller ignores */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battle_objectUpdate(void) {
    return check_battle_over().result;
}

/* value: the time-stop value */
u32 battle_time_stop_flag(void);
typedef struct {
    u32 value;
    bool zeroFlag;
    bool negativeFlag;
} call_battle_isTimeStop_result_battle_objectUpdate;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battle_objectUpdate call_battle_isTimeStop_battle_objectUpdate(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battle_objectUpdate){result, result == 0, (s32)result < 0};
}

RepeatTimerResult repeat_action_timer_update(BattleObject *object, u32 r8);

/* Value of the N flag when set: the sign bit of a 32-bit result. */
#define NEGATIVE_FLAG_VALUE 0x80000000u

/* Other files call this directly, so it is not static. */
u32 value_with_nz(bool n, bool z) {
    if (z) {
        return 0;
    }
    if (n) {
        return NEGATIVE_FLAG_VALUE;
    }
    return 1;
}

/* Per-frame update of a battle object: destroy it once the battle is over,
 * otherwise advance its action timer unless time is stopped. */
ObjectUpdateResult_battle_objectUpdate update_battle_object_battle_objectUpdate(BattleObject *object, u32 extra_arg) {
    ObjectUpdateResult_battle_objectUpdate result;

    if (call_battle_isBattleOver_battle_objectUpdate() != 0) {
        /* Sets the state to "destroy" and clears action, phase and phase-initialized. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        result.resultValue = CUR_STATE_DESTROY;
        result.flagsValue = CUR_STATE_DESTROY;
        return result;
    }

    call_battle_isTimeStop_result_battle_objectUpdate timeStop = call_battle_isTimeStop_battle_objectUpdate();
    /* Time stop is active when the Z flag of the call is clear. */
    if (!timeStop.zeroFlag) {
        result.resultValue = timeStop.value;
        result.flagsValue = value_with_nz(timeStop.negativeFlag, timeStop.zeroFlag);
        return result;
    }

    RepeatTimerResult timer;
    timer = repeat_action_timer_update(object, extra_arg);
    result.resultValue = timer.flags_or_timer;
    /* Callers do not branch on the flags after a timer update. */
    result.flagsValue = timer.flags_or_timer;
    return result;
}

/* battle_objectUpdate: the battle object is the object address input; the extra input is passed through */
Next battle_objectUpdate(void) {
    update_battle_object_battle_objectUpdate(G(BattleObject, R5), R8);
    RETURN_TO_CALLER();
}

/* ── object_repeatActionTimerUpdate ── */
u32 object_read_flags(BattleObject *object);
void attack_random_panels_in_three_rows(BattleObject *object);

/* Related-object flags that freeze the repeat timer. */
#define REPEAT_TIMER_HOLD_FLAGS 0xA000

/* Tick the object's repeat timer unless its related object holds it. When it runs out,
 * attack random panels in three rows and reload the timer according to Param1.
 * The result carries the last value handled (related flags, ticked timer or reload time),
 * then the hold mask or the reload table's address, then the object. */
RepeatTimerResult repeat_action_timer_update(BattleObject *object, u32 attack_arg) {
    u32 flags = object_read_flags(object->RelatedObject1Ptr);

    if ((flags & REPEAT_TIMER_HOLD_FLAGS) != 0) {
        return (RepeatTimerResult){flags, REPEAT_TIMER_HOLD_FLAGS, (uintptr_t)object};
    }

    s32 ticked = object->Timer - 1;
    object->Timer = ticked;

    if (ticked > 0) {
        return (RepeatTimerResult){ticked, REPEAT_TIMER_HOLD_FLAGS, (uintptr_t)object};
    }

    attack_random_panels_in_three_rows(object);

    /* higher Param1 reloads with fewer frames */
    u32 reload_frames = off_80E9A0C[object->Param1];
    object->Timer = reload_frames;

    return (RepeatTimerResult){reload_frames, A_off_80E9A0C, (uintptr_t)object};
}

/* object_repeatActionTimerUpdate(r5 = battle object, r8) */
Next object_repeatActionTimerUpdate(void) {
    RepeatTimerResult result = repeat_action_timer_update(G(BattleObject, R5), R8);
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Obj88Child_80E9A1C ── */
/* Type-4 object ID spawned by this function */
#define SPAWNED_OBJECT_ID_sub_80E9A1C 0x88

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn a type-4 object as a child of `parent`. The new object gets the given
 * element and damage word, and shares the parent's alliance and facing.
 * x, element (also the spawner's y), z and params are passed through to the spawner.
 * The result holds the new object (or NULL), then `firstValue` (replaced by the
 * parent's alliance and facing when the spawn succeeds), x, element and the parent. */
SpawnChildResult_sub_80E9A1C spawn_child_object_sub_80E9A1C(u32 firstValue, u32 x, u32 element, u32 z, u32 params,
                                                            BattleObject *parent, u32 damage) {
    BattleObject *child = spawn_type4(SPAWNED_OBJECT_ID_sub_80E9A1C, x, element, z, params).object;
    u32 allianceOrFirstValue = firstValue;

    if (child != NULL) {
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        allianceOrFirstValue = parent->AllianceAndDirectionFlip;
        child->AllianceAndDirectionFlip = allianceOrFirstValue;
    }
    return (SpawnChildResult_sub_80E9A1C){child, allianceOrFirstValue, x, element, (uintptr_t)parent};
}

Next battle_spawnType4Obj88Child_80E9A1C(void) {
    SpawnChildResult_sub_80E9A1C result = spawn_child_object_sub_80E9A1C(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R3 = result.r3;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_objectAttackRandomPanelsInThreeRows ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
PositiveRngResult step_positive_rng(void);
void spawn_panel_object_0x65(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *owner,
                             u32 damage, u32 *last_offset);

u32 collect_row_panels_ignoring_column(u32 ignoredColumn, u32 row, u32 requiredFlags, u32 forbiddenFlags,
                                       u8 *panelList);

enum {
    FIRST_ROW = 1,
    LAST_ROW = 3,
    ROW_PANEL_LIST_SIZE = 16,
    PANEL_COLUMN_BITS = 7,   /* of a listed panel; the row is in the high half */
    ATTACK_DELAY_STEP = 0x14 /* frames between two attacks */
};

/* Choose the panel to attack in a row; 0 when there is none. The column of the previous attack is only taken
 * when it is the only one left. */
static u32 pick_attack_column(u32 row, u32 previous_column, const Rec_byte_80E9ACC *filter) {
    u8 panels[ROW_PANEL_LIST_SIZE];
    u32 count = collect_row_panels_ignoring_column(previous_column, row, filter->unk_00, filter->unk_04, panels);
    if (count != 0) {
        return panels[step_positive_rng().value % count] & PANEL_COLUMN_BITS;
    }
    bool previous_is_left = check_panel_flags(previous_column, row, filter->unk_00, filter->unk_04).result != 0;
    return previous_is_left ? previous_column : 0;
}

/* Attack one random panel in each of the three rows. The attacks start one after the other, in a shuffled order. */
void attack_random_panels_in_three_rows(BattleObject *object) {
    u8 delay_order[LAST_ROW];
    for (u32 i = 0; i < LAST_ROW; i++) {
        delay_order[i] = LAST_ROW - 1 - i;
    }
    shuffle_byte_list_ShuffleByteList_PrimaryRNG(delay_order, LAST_ROW, LAST_ROW);

    const Rec_byte_80E9ACC *filter = &byte_80E9ACC[object->Alliance];
    u32 column = 0;
    for (u32 row = FIRST_ROW; row <= LAST_ROW; row++) {
        column = pick_attack_column(row, column, filter);
        if (column == 0) {
            continue;
        }
        u32 delay = (delay_order[row - FIRST_ROW] * ATTACK_DELAY_STEP) << 8;
        u32 last_offset;
        spawn_panel_object_0x65(column, row, object->Element, delay, object->Param1 | delay, object,
                                object->DamageAndStaminaDamageCounterDisabler, &last_offset);
    }
}

/* battle_objectAttackRandomPanelsInThreeRows(r5 = attacking object) */
Next battle_objectAttackRandomPanelsInThreeRows(void) {
    attack_random_panels_in_three_rows(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t4_0x89_80E9AF0 ── */
/* the handlers of off_80E9B08 (typed functions, called directly) */
void setup_enemy_sprite_battle_initArmAttachedSprite_80E9B14(BattleObject *obj);
void sync_to_related_arm_position(BattleObject *object);
void free_battle_object_object_freeMemoryWrapper_8016C9C(BattleObject *object);
u32 tick_battle_object_sprite_anim(BattleObject *obj);

/* Per-frame update of battle object type 4, index 0x89: run its current state
 * (setup, follow the related object's arm position, or free itself), then
 * advance its sprite animation. */
static void update_arm_attached_object(BattleObject *object) {
    /* CurState is a byte offset into the table of handler pointers */
    u32 state = object->CurState;

    /* State handler jump table */
    switch (state) {
    case CUR_STATE_INITIALIZE:
        setup_enemy_sprite_battle_initArmAttachedSprite_80E9B14(object);
        break;
    case CUR_STATE_UPDATE:
        sync_to_related_arm_position(object);
        break;
    case CUR_STATE_DESTROY:
        free_battle_object_object_freeMemoryWrapper_8016C9C(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2114b510) */
        break;
    }
    tick_battle_object_sprite_anim(object);
}

/* t4_0x89_80E9AF0(r5 = battle object); r5 is left as it was on entry */
Next t4_0x89_80E9AF0(void) {
    u32 object = R5;
    update_arm_attached_object(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initArmAttachedSprite_80E9B14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline u32 call_sprite_load_sub_80E9B14(u32 flags2, u32 category, u32 index, ObjectHeader *r5) {
    load_object_sprite_sprite_load(flags2, category, index, (ObjectHeader *)(r5));
    return (u32)(uintptr_t)((ObjectHeader *)(r5));
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sub_80E9B14(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80E9B14(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 enemy_ai_class(BattleObject *battleObject);
/* generated wrapper: battle_getEnemyAiClass calls its typed function enemy_ai_class directly (C values, no guest registers) */
static inline u32 call_battle_getEnemyAiClass(BattleObject *battleObject) {
    return enemy_ai_class(battleObject);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80E9B14(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline u32 call_sprite_update_sub_80E9B14(ObjectHeader *header) {
    sprite_update_frame(header);
    return (u32)(uintptr_t)header;
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80E9B14(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80E9B14(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void sync_to_related_arm_position(BattleObject *object);
/* generated wrapper: object_syncToRelatedArmPosition calls its typed function sync_to_related_arm_position directly (C values, no guest registers) */
static inline void call_object_syncToRelatedArmPosition(BattleObject *r5) {
    sync_to_related_arm_position(r5);
}

enum { ARM_SPRITE_LOAD_FLAGS = 0x80, ARM_SPRITE_CATEGORY = 0x14, ARM_SPRITE_INDEX = 0x1C };

/* Initialize the visible, shadowless sprite attached to the enemy's arm. */
void setup_enemy_sprite_battle_initArmAttachedSprite_80E9B14(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    call_sprite_load_sub_80E9B14(ARM_SPRITE_LOAD_FLAGS, ARM_SPRITE_CATEGORY, ARM_SPRITE_INDEX, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_sub_80E9B14((ObjectHeader *)obj);
    call_sprite_noShadow_sub_80E9B14(header);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Select the initial animation from the related enemy's AI class. */
    u32 aiClass = call_battle_getEnemyAiClass(obj);
    obj->CurAnim = aiClass;
    obj->CurAnimCopy = aiClass;
    call_sprite_setAnimation_sub_80E9B14(aiClass, header);

    /* Update the first frame and apply the object's facing. */
    call_sprite_loadAnimationData_sub_80E9B14((ObjectHeader *)obj);
    call_sprite_update_sub_80E9B14((ObjectHeader *)obj);
    u32 flip = call_object_getFlip_sub_80E9B14(obj);
    call_sprite_setFlip_sub_80E9B14(flip, (uintptr_t)obj);

    /* Enter the update state and position the sprite on the parent's arm. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    call_object_syncToRelatedArmPosition(obj);
}

/* battle_initArmAttachedSprite_80E9B14: r5 = object. */
Next battle_initArmAttachedSprite_80E9B14(void) {
    setup_enemy_sprite_battle_initArmAttachedSprite_80E9B14(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_syncToRelatedArmPosition ── */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
u32 object_read_flags(BattleObject *object);

enum {
    ARM_SHIELD_ARM_POSE = 0x21,
    ARM_SHIELD_FIXED_POINT = 16,
    ARM_SHIELD_OFFSET = 0x60000, /* added to y and z, 16.16 */
};
#define ARM_SHIELD_OWNER_FLAG 0x10000u /* flag of the owner that keeps this object alive */

/* Keeps an object at the arm of its owner, with the scale, the blending and the visibility of the owner. It ends
 * when the word that ExtraWord60 points to is clear or when the owner has lost its flag. */
void sync_to_related_arm_position(BattleObject *object) {
    BattleObject *owner = object->RelatedObject1Ptr;
    ObjectHeader *owner_header = (ObjectHeader *)owner;
    ObjectHeader *header = (ObjectHeader *)object;

    ArmPosition_getBattleArmPositionMaybe_8018810 arm =
        get_battle_arm_position(owner->NameID, ARM_SHIELD_ARM_POSE, owner->Alliance, owner->DirectionFlip);
    object->XCoord = owner->XCoord + (arm.x << ARM_SHIELD_FIXED_POINT);
    object->YCoord = owner->YCoord + ARM_SHIELD_OFFSET;
    object->ZCoord = owner->ZCoord + (arm.y << ARM_SHIELD_FIXED_POINT) + ARM_SHIELD_OFFSET;

    SpriteFlagMosaic mosaic = read_sprite_flag10_and_mosaic_high(owner_header);
    apply_mosaic(mosaic.mosaic_high, mosaic.sprite_flag10, header);
    MosaicScalingResult scaling = get_mosaic_scaling_params(owner_header);
    sprite_set_alpha(scaling.scalingParam, scaling.spriteFlags, header);
    update_object_panels(object);

    object->Flags = (object->Flags & ~OBJECT_FLAG_VISIBLE) | (owner->Flags & OBJECT_FLAG_VISIBLE);
    if (*object->ExtraWords60 != 0 && (object_read_flags(owner) & ARM_SHIELD_OWNER_FLAG) != 0) {
        return;
    }

    /* destroyed: the word belongs to whoever spawned the object */
    *object->ExtraWords60 = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* object_syncToRelatedArmPosition(r5 = battle object) */
Next object_syncToRelatedArmPosition(void) {
    u32 object = R5;
    sync_to_related_arm_position(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedType4 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

#define LINKED_TYPE4_OBJECT_INDEX 0x89

/* Spawn the type-4 battle object 0x89 and link it to `parent`: it takes the parent's
 * alliance and facing, remembers the parent and the caller's slot, and is stored in that slot.
 * The position and parameters are passed through to the spawner. Returns what the spawner left. */
SpawnedBattleObject spawn_linked_type4(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 *slot) {
    SpawnedBattleObject spawned = spawn_type4(LINKED_TYPE4_OBJECT_INDEX, x, y, z, params);

    if (spawned.object != NULL) {
        /* The spawner's result type holds the new object's address as a number. */
        BattleObject *child = spawned.object;

        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->RelatedObject1Ptr = parent;
        child->ExtraWord60 = (uintptr_t)slot;
        *slot = (uintptr_t)spawned.object;
        child->Flags |= OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }

    return spawned;
}

/* battle_spawnLinkedType4(r1-r4 = spawn arguments, r5 = parent object, r7 = slot for the child) */
Next battle_spawnLinkedType4(void) {
    u32 parent = R5;
    SpawnedBattleObject spawned = spawn_linked_type4(R1, R2, R3, R4, G(BattleObject, parent), G(u32, R7));
    R3 = spawned.z_or_pool_end;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── setWordAt8To8_80E9C00 ── */
/*
 * setWordAt8To8_80E9C00: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E9C00-080E9C06
 * THUMB, bn6f asm31.s:117560). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E9C00_typed) */
static Next L_setWordAt8To8_80E9C00(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080E9C00: mov r1, #8 */
    r1 = 8;
    /* 080E9C02: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
    /* 080E9C04: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80E9C00_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setWordAt8To8_80E9C00);
    LR = return_address;
}

/*
 * setWordAt8To8_80E9C00(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setWordAt8To8_80E9C00(void) {
    sub_80E9C00_typed(R0);
    return DONE;
}

/* ── battle_getEnemyAiClass ── */
EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);

/* Per-enemy actor record, layout as this function uses it. */

/* Enemy AI class of a battle object. The enemy's name ID gives an actor
 * record {version, actor_type, ai_index}. actor_type selects one of three
 * class tables, and ai_index selects the class byte within that table. */
u32 enemy_ai_class(BattleObject *battleObject) {
    BattleObject *relatedObject = battleObject->RelatedObject1Ptr;
    u16 enemyNameId = relatedObject->NameID;
    u32 tableOffset;
    EnemyActorRecord *recordAddress = get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemyNameId, &tableOffset);
    /* the lookup gives the record's address only as a number, so it is still converted with G() */
    EnemyActorRecord *actorRecord = recordAddress;

    u32 aiIndex = actorRecord->aiIndex;
    u32 actorType = actorRecord->actorType;
    u8 *classTable = off_80E9C24[actorType];
    return classTable[aiIndex];
}

/* battle_getEnemyAiClass(r5 = battle object) -> r0 */
Next battle_getEnemyAiClass(void) {
    R0 = enemy_ai_class(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t4_0x8a_80E9C88 ── */
/*
 * t4_0x8a_80E9C88: Object state dispatcher: first clears its future panel position and sets a timer from its
 * parameter, then runs an update state, then frees itself.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E9C88-080E9CA8
 * THUMB, bn6f asm31.s:117607). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v
 * r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x8a_80E9C88_typed) */
static Next L_t4_0x8a_80E9C88(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E9C88:;
    /* 080E9C88: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E9C8A: ldr r1, off_80E9C98 // =off_80E9C9C */
    r1 = A_off_80E9C9C;
    /* 080E9C8C: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E9C8E: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E9C90: mov lr, pc */
    lr = 0x80E9C94;
    /* 080E9C92: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E9C94, 0)) {
            RET_MISMATCH(0x80E9C94);
        }
    }
    /* 080E9C94: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t4_0x8a_80E9C88_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t4_0x8a_80E9C88);
    LR = return_address;
    return R0;
}

/*
 * t4_0x8a_80E9C88(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t4_0x8a_80E9C88(void) {
    R0 = t4_0x8a_80E9C88_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_clearFuturePanelAndSetTimer ── */
/*
 * object_clearFuturePanelAndSetTimer: Battle-object state handler that clears oBattleObject_FuturePanelX/Y to
 * 0, reloads the Timer halfword from oBattleObject_Param1, and transitions the object to CUR_STATE_UPDATE.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E9CA8-080E9CBA
 * THUMB, bn6f asm31.s:117628). Contract: inputs r5 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_clearFuturePanelAndSetTimer_typed) */
static Next L_object_clearFuturePanelAndSetTimer(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, nz = cpu.nz;
L_080E9CA8:;
    /* 080E9CA8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E9CAA: mov r0, #0 */
    r0 = 0;
    /* 080E9CAC: strb r0, [r5,#oBattleObject_FuturePanelX] */
    ST8(r5 + oBattleObject_FuturePanelX, r0);
    /* 080E9CAE: strb r0, [r5,#oBattleObject_FuturePanelY] */
    ST8(r5 + oBattleObject_FuturePanelY, r0);
    /* 080E9CB0: ldrb r0, [r5,#oBattleObject_Param1] */
    r0 = LD8(r5 + oBattleObject_Param1);
    /* 080E9CB2: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E9CB4: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    nz = r0;
    /* 080E9CB6: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080E9CB8: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_clearFuturePanelAndSetTimer_typed(u32 battle_object_pointer) {
    R5 = battle_object_pointer;
    u32 return_address = LR;
    run(L_object_clearFuturePanelAndSetTimer);
    LR = return_address;
    return R0;
}

/*
 * object_clearFuturePanelAndSetTimer(r5 = battle_object_pointer) -> r0. The other results its contract lists
 * (nz) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next object_clearFuturePanelAndSetTimer(void) {
    R0 = object_clearFuturePanelAndSetTimer_typed(R5);
    return DONE;
}

/* ── battleObject_tickTimedStateOrDestroy_80E9CBA ── */
/*
 * battleObject_tickTimedStateOrDestroy_80E9CBA: Proposed name: battleObject_tickTimedStateOrDestroy_80E9CBA.
 * Each frame, if battle_isBattleOver returns nonzero, it sets the destroy state. Otherwise, if
 * battle_isTimeStop is zero, it runs the timed panel-target update battle_repeatPanelAttackUntilTimerEnds_80E9CD6. If time stop is active it does
 * nothing.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E9CBA-080E9CD6
 * THUMB, bn6f asm31.s:117643). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_tickTimedStateOrDestroy_80E9CBA_typed) */
static Next L_battleObject_tickTimedStateOrDestroy_80E9CBA(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E9CBA:;
    /* 080E9CBA: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E9CBC: bl battle_isBattleOver */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E9CC0 | 1u;
        CALL_LEAF(battle_isBattleOver, 0x80E9CC0);
        SYNC_CHECK(0x80E9CC0, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E9CC0);
    }
    /* 080E9CC0: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E9CD0;
    }
    /* 080E9CC2: bne loc_80E9CD0 */
    /* 080E9CC4: bl battle_isTimeStop */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E9CC8 | 1u;
        CALL_LEAF(battle_isTimeStop, 0x80E9CC8);
        SYNC_CHECK(0x80E9CC8, R5);
        r0 = R0;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x80E9CC8);
    }
    /* 080E9CC8: bne locret_80E9CD4 */
    if (COND_NE) {
        goto L_080E9CD4;
    }
    /* 080E9CCA: bl battle_repeatPanelAttackUntilTimerEnds_80E9CD6 */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E9CCE | 1u;
        CALL_LEAF(battle_repeatPanelAttackUntilTimerEnds_80E9CD6, 0x80E9CCE);
        SYNC_CHECK(0x80E9CCE, R5);
        r0 = R0;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E9CCE);
    }
    /* 080E9CCE: b locret_80E9CD4 */
    goto L_080E9CD4;
L_080E9CD0:;
    /* 080E9CD0: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080E9CD2: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080E9CD4:;
    /* 080E9CD4: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_tickTimedStateOrDestroy_80E9CBA_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_tickTimedStateOrDestroy_80E9CBA);
    LR = return_address;
    return R0;
}

/*
 * battleObject_tickTimedStateOrDestroy_80E9CBA(r5 = a5) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battleObject_tickTimedStateOrDestroy_80E9CBA(void) {
    R0 = battleObject_tickTimedStateOrDestroy_80E9CBA_typed(R5);
    return DONE;
}

/* ── battle_repeatPanelAttackUntilTimerEnds_80E9CD6 ── */
/*
 * battle_repeatPanelAttackUntilTimerEnds_80E9CD6: Proposed name: battleObject_runPanelTargetCountdown_80E9CD6. On its first frame, picks a target
 * panel and sets a countdown from the parameter; on later frames it counts down and removes the object when the
 * main timer runs out.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E9CD6-080E9D0C
 * THUMB, bn6f asm31.s:117662). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E9CD6_typed) */
static Next L_battle_repeatPanelAttackUntilTimerEnds_80E9CD6(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E9CD6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E9CD8: ldrb r0, [r5,#oBattleObject_CurPhase] */
    r0 = LD8(r5 + oBattleObject_CurPhase);
    /* 080E9CDA: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E9CF0;
    }
    /* 080E9CDC: bne loc_80E9CF0 */
    /* 080E9CDE: mov r1, #4 */
    r1 = 4;
    /* 080E9CE0: strb r1, [r5,#oBattleObject_CurPhase] */
    ST8(r5 + oBattleObject_CurPhase, r1);
    /* 080E9CE2: bl battle_spawnAttackOnTargetOrRandomPanel_80E9D2A */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E9CE6 | 1u;
        CALL_LEAF(battle_spawnAttackOnTargetOrRandomPanel_80E9D2A, 0x80E9CE6);
        SYNC_CHECK(0x80E9CE6, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E9CE6);
    }
    /* 080E9CE6: strb r0, [r5,#oBattleObject_FuturePanelX] */
    ST8(r5 + oBattleObject_FuturePanelX, r0);
    /* 080E9CE8: strb r1, [r5,#oBattleObject_FuturePanelY] */
    ST8(r5 + oBattleObject_FuturePanelY, r1);
    /* 080E9CEA: ldrb r0, [r5,#oBattleObject_Param2] */
    r0 = LD8(r5 + oBattleObject_Param2);
    /* 080E9CEC: strh r0, [r5,#oBattleObject_Timer2] */
    ST16(r5 + oBattleObject_Timer2, r0);
    /* 080E9CEE: b locret_80E9D0A */
    goto L_080E9D0A;
L_080E9CF0:;
    /* 080E9CF0: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E9CF2: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E9CF4: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E9CF6: ble loc_80E9D06 */
    if (COND_LE) {
        goto L_080E9D06;
    }
    /* 080E9CF8: ldrh r0, [r5,#oBattleObject_Timer2] */
    r0 = LD16(r5 + oBattleObject_Timer2);
    /* 080E9CFA: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E9CFC: strh r0, [r5,#oBattleObject_Timer2] */
    ST16(r5 + oBattleObject_Timer2, r0);
    /* 080E9CFE: bgt locret_80E9D0A */
    if (COND_GT) {
        goto L_080E9D0A;
    }
    /* 080E9D00: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E9D02: strb r0, [r5,#oBattleObject_CurPhase] */
    ST8(r5 + oBattleObject_CurPhase, r0);
    /* 080E9D04: b locret_80E9D0A */
    goto L_080E9D0A;
L_080E9D06:;
    /* 080E9D06: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080E9D08: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080E9D0A:;
    /* 080E9D0A: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E9CD6_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_repeatPanelAttackUntilTimerEnds_80E9CD6);
    LR = return_address;
    return R0;
}

/*
 * battle_repeatPanelAttackUntilTimerEnds_80E9CD6(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_repeatPanelAttackUntilTimerEnds_80E9CD6(void) {
    R0 = sub_80E9CD6_typed(R5);
    return DONE;
}

/* ── battle_spawnType8ACopyOwnerAttrs ── */
/*
 * battle_spawnType8ACopyOwnerAttrs: Spawns battle object type 0x8A for an AI attack and copies the attacker's
 * element, owner link, damage/counter fields, and alliance into it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E9D0C-080E9D2A
 * THUMB, bn6f asm31.s:117700). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs nz c v r1 r2 r3 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_spawnType8ACopyOwnerAttrs_typed) */
static Next L_battle_spawnType8ACopyOwnerAttrs(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E9D0C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E9D0E: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080E9D10: mov r0, #0x8a */
    r0 = 0x8A;
    /* 080E9D12: bl object_spawnType4 */
    {
        R0 = r0;
        SYNC_SNAP(R6, R7) LR = (u32)0x80E9D16 | 1u;
        CALL_LEAF(object_spawnType4, 0x80E9D16);
        SYNC_CHECK(0x80E9D16, R6, R7);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E9D16);
    }
    /* 080E9D16: mov r0, r5 */
    r0 = ADDS(r5, 0);
    nz = r0;
    /* 080E9D18: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080E9D1A: beq locret_80E9D28 */
    if (COND_EQ) {
        goto L_080E9D28;
    }
    /* 080E9D1C: strb r3, [r0,#oBattleObject_Element] */
    ST8(r0 + oBattleObject_Element, r3);
    /* 080E9D1E: str r5, [r0,#oBattleObject_RelatedObject1Ptr] */
    ST32(r0 + oBattleObject_RelatedObject1Ptr, r5);
    /* 080E9D20: str r6, [r0,#oBattleObject_DamageAndStaminaDamageCounterDisabler] */
    ST32(r0 + oBattleObject_DamageAndStaminaDamageCounterDisabler, r6);
    /* 080E9D22: str r7, [r0,#oBattleObject_ExtraVars] */
    ST32(r0 + oBattleObject_ExtraVars, r7);
    /* 080E9D24: ldrh r1, [r5,#oBattleObject_AllianceAndDirectionFlip] */
    r1 = LD16(r5 + oBattleObject_AllianceAndDirectionFlip);
    /* 080E9D26: strh r1, [r0,#oBattleObject_AllianceAndDirectionFlip] */
    ST16(r0 + oBattleObject_AllianceAndDirectionFlip, r1);
L_080E9D28:;
    /* 080E9D28: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void battle_spawnType8ACopyOwnerAttrs_typed(u32 element_attr_byte, u32 a1, u32 spawn_params,
                                                   u32 extra_spawn_param, u32 a4, u32 source_battle_object,
                                                   u32 damage_field_value, u32 extra_vars_value) {
    R0 = element_attr_byte;
    R1 = a1;
    R2 = spawn_params;
    R3 = extra_spawn_param;
    R4 = a4;
    R5 = source_battle_object;
    R6 = damage_field_value;
    R7 = extra_vars_value;
    u32 return_address = LR;
    run(L_battle_spawnType8ACopyOwnerAttrs);
    LR = return_address;
}

/*
 * battle_spawnType8ACopyOwnerAttrs(r0 = element_attr_byte, r1 = a1, r2 = spawn_params, r3 = extra_spawn_param,
 * r4 = a4, r5 = source_battle_object, r6 = damage_field_value, r7 = extra_vars_value) -> nothing. The other
 * results its contract lists (nz c v r1 r2 r3 r5 lr) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnType8ACopyOwnerAttrs(void) {
    battle_spawnType8ACopyOwnerAttrs_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── battle_spawnAttackOnTargetOrRandomPanel_80E9D2A ── */
/*
 * battle_spawnAttackOnTargetOrRandomPanel_80E9D2A: Proposed name: battleObject_spawnAttackOnRandomPanel_80E9D2A. Scans the panel grid for panels
 * that match the owner's alliance rules, picks one at random, and spawns an attack object on it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E9D2A-080E9DF0
 * THUMB, bn6f asm31.s:117721). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E9D2A_typed) */
static Next L_battle_spawnAttackOnTargetOrRandomPanel_80E9D2A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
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
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
    /* 080E9D2A: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E9D2C: sub sp, sp, #0x20 */
    SP = SP - 0x20;
    /* 080E9D2E: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080E9D30: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 080E9D32: ldr r1, off_80E9DDC // =byte_80E9DE0 */
    r1 = A_byte_80E9DE0;
    /* 080E9D34: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080E9D36: ldr r0, [r1] */
    r0 = LD32(r1);
    /* 080E9D38: ldr r1, [r1,#4] */
    r1 = LD32(r1 + 4);
    /* 080E9D3A: str r0, [sp] */
    ST32(SP, r0);
    /* 080E9D3C: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 080E9D3E: ldr r1, [r5,#oBattleObject_ExtraVars] */
    r1 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080E9D40: ldrb r0, [r1,#0x12] */
    r0 = LD8(r1 + 0x12);
    /* 080E9D42: ldrb r1, [r1,#0x13] */
    r1 = LD8(r1 + 0x13);
    /* 080E9D44: ldr r2, [sp] */
    r2 = LD32(SP);
    /* 080E9D46: ldr r3, [sp,#4] */
    r3 = LD32(SP + 4);
    /* 080E9D48: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080E9D4A: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E9D4E | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x80E9D4E);
        SYNC_CHECK(0x80E9D4E, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E9D4E);
    }
    /* 080E9D4E: tst r0, r0 */
    nz = r0 & r0;
    /* 080E9D50: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080E9D52: beq loc_80E9D60 */
    if (COND_EQ) {
        goto L_080E9D60;
    }
    /* 080E9D54: ldrb r2, [r5,#oBattleObject_FuturePanelX] */
    r2 = LD8(r5 + oBattleObject_FuturePanelX);
    /* 080E9D56: ldrb r3, [r5,#oBattleObject_FuturePanelY] */
    r3 = LD8(r5 + oBattleObject_FuturePanelY);
    /* 080E9D58: cmp r0, r2 */
    if (r0 != r2) {
        goto L_080E9DB2;
    }
    /* 080E9D5A: bne loc_80E9DB2 */
    /* 080E9D5C: cmp r1, r3 */
    if (r1 != r3) {
        goto L_080E9DB2;
    }
    /* 080E9D5E: bne loc_80E9DB2 */
L_080E9D60:;
    /* 080E9D60: mov r7, #0 */
    r7 = 0;
    /* 080E9D62: mov r4, #1 */
    r4 = 1;
L_080E9D64:;
    /* 080E9D64: mov r6, #1 */
    r6 = 1;
L_080E9D66:;
    /* 080E9D66: mov r0, r4 */
    r0 = r4;
    /* 080E9D68: mov r1, r6 */
    r1 = r6;
    /* 080E9D6A: ldrb r2, [r5,#oBattleObject_FuturePanelX] */
    r2 = LD8(r5 + oBattleObject_FuturePanelX);
    /* 080E9D6C: ldrb r3, [r5,#oBattleObject_FuturePanelY] */
    r3 = LD8(r5 + oBattleObject_FuturePanelY);
    /* 080E9D6E: cmp r0, r2 */
    if (r0 != r2) {
        goto L_080E9D76;
    }
    /* 080E9D70: bne loc_80E9D76 */
    /* 080E9D72: cmp r1, r3 */
    if (r1 == r3) {
        goto L_080E9D90;
    }
    /* 080E9D74: beq loc_80E9D90 */
L_080E9D76:;
    /* 080E9D76: ldr r2, [sp] */
    r2 = LD32(SP);
    /* 080E9D78: ldr r3, [sp,#4] */
    r3 = LD32(SP + 4);
    /* 080E9D7A: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080E9D7C: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E9D80 | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x80E9D80);
        SYNC_CHECK(0x80E9D80, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E9D80);
    }
    /* 080E9D80: tst r0, r0 */
    nz = r0 & r0;
    /* 080E9D82: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080E9D84: beq loc_80E9D90 */
    if (COND_EQ) {
        goto L_080E9D90;
    }
    /* 080E9D86: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 080E9D88: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E9D8A: add r1, sp, #8 */
    r1 = SP + 8;
    /* 080E9D8C: strb r0, [r1,r7] */
    ST8(r1 + r7, r0);
    /* 080E9D8E: add r7, #1 */
    r7 = r7 + 1;
L_080E9D90:;
    /* 080E9D90: add r6, #1 */
    r6 = r6 + 1;
    /* 080E9D92: cmp r6, #3 */
    if ((s32)r6 <= (s32)3) {
        goto L_080E9D66;
    }
    /* 080E9D94: ble loc_80E9D66 */
    /* 080E9D96: add r4, #1 */
    r4 = r4 + 1;
    /* 080E9D98: cmp r4, #6 */
    nz = SUBS(r4, 6);
    /* 080E9D9A: ble loc_80E9D64 */
    if (COND_LE) {
        goto L_080E9D64;
    }
    /* 080E9D9C: tst r7, r7 */
    if ((r7 & r7) == 0) {
        goto L_080E9DD4;
    }
    /* 080E9D9E: beq loc_80E9DD4 */
    /* 080E9DA0: bl GetPositiveSignedRNG */
    {
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80E9DA4 | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x80E9DA4);
        SYNC_CHECK(0x80E9DA4, R4, R5, R6);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E9DA4);
    }
    /* 080E9DA4: mov r1, r7 */
    r1 = r7;
    /* 080E9DA6: svc 6 */
    SWI(6);
    /* 080E9DA8: add r0, sp, #8 */
    r0 = SP + 8;
    /* 080E9DAA: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 080E9DAC: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 080E9DAE: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 080E9DB0: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
L_080E9DB2:;
    /* 080E9DB2: ldrb r2, [r5,#oBattleObject_Element] */
    r2 = LD8(r5 + oBattleObject_Element);
    /* 080E9DB4: ldrb r4, [r5,#oBattleObject_Param3] */
    r4 = LD8(r5 + oBattleObject_Param3);
    /* 080E9DB6: mov r3, #0 */
    r3 = 0;
    /* 080E9DB8: lsl r3, r3, #8 */
    r3 = (r3 << 8);
    /* 080E9DBA: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E9DBC: mov r3, #0 */
    r3 = 0;
    /* 080E9DBE: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080E9DC0: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E9DC2: ldrb r3, [r5,#oBattleObject_Param4] */
    r3 = LD8(r5 + oBattleObject_Param4);
    /* 080E9DC4: lsl r3, r3, #0x18 */
    r3 = (r3 << 24);
    /* 080E9DC6: orr r4, r3 */
    r4 = r4 | r3;
    /* 080E9DC8: ldr r6, [r5,#oBattleObject_DamageAndStaminaDamageCounterDisabler] */
    r6 = LD32(r5 + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    /* 080E9DCA: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080E9DCC: bl object_spawnAttackObject */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5, R7) LR = (u32)0x80E9DD0 | 1u;
        CALL_LEAF(object_spawnAttackObject, 0x80E9DD0);
        SYNC_CHECK(0x80E9DD0, R5, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E9DD0);
    }
    /* 080E9DD0: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080E9DD2: b loc_80E9DD6 */
    goto L_080E9DD6;
L_080E9DD4:;
    /* 080E9DD4: mov r0, #0 */
    r0 = 0;
    nz = r0;
L_080E9DD6:;
    /* 080E9DD6: add sp, sp, #0x20 */
    SP = SP + 0x20;
    /* 080E9DD8: pop {r4,r6,r7,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E9D2A_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_spawnAttackOnTargetOrRandomPanel_80E9D2A);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnAttackOnTargetOrRandomPanel_80E9D2A(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnAttackOnTargetOrRandomPanel_80E9D2A(void) {
    R0 = sub_80E9D2A_typed(R5);
    return DONE;
}

/* ── t4_0x8b_80E9DF0 ── */
/* the handlers of off_80E9E04 (typed functions, called directly) */
void object_timefreeze_begin(BattleObject *obj);
u32 dispatch_cur_action_object_dispatchCurAction(BattleObject *object, u32 currentObject);
u32 end_time_freeze(BattleObject *obj);
/* Run the current step of this object's time-freeze sequence: begin, dispatch
 * the current action, or end. CurState is a byte offset into the handler table
 * (0, 4 or 8). */
static u32 run_timefreeze_state_t4_0x8b_80E9DF0(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(object);
        return (uintptr_t)object;
    case CUR_STATE_UPDATE:
        return dispatch_cur_action_object_dispatchCurAction(object, (uintptr_t)object);
    case CUR_STATE_DESTROY:
        return end_time_freeze(object);
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4903b500) */
        return (uintptr_t)object;
    }
}

/* t4_0x8b_80E9DF0(r5 = battle object) */
Next t4_0x8b_80E9DF0(void) {
    R5 = run_timefreeze_state_t4_0x8b_80E9DF0(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_dispatchCurAction ── */
u32 object_run_phase(BattleObject *obj);
u32 tick_timed_dim_effect_spawn(BattleObject *obj);

/* CurAction is a byte offset into the original two-entry handler table. */
enum { ACTION_SHAKE_SOUND_COUNTDOWN = 0, ACTION_TIMED_DIM_EFFECT_SPAWN = 4 };

/* Run the handler for the battle object's current action and return the value
 * the handler leaves as the current object. */
u32 dispatch_cur_action_object_dispatchCurAction(BattleObject *object, u32 currentObject) {
    switch (object->CurAction) {
    case ACTION_SHAKE_SOUND_COUNTDOWN:
        currentObject = object_run_phase(object);
        break;
    case ACTION_TIMED_DIM_EFFECT_SPAWN:
        currentObject = tick_timed_dim_effect_spawn(object);
        break;
    default:
        /* outside the handler table: not a valid action */
        break;
    }
    return currentObject;
}

/* object_dispatchCurAction(r5 = battle object) -> r5 */
Next object_dispatchCurAction(void) {
    u32 object = R5, saved_r4 = R4;

    R5 = dispatch_cur_action_object_dispatchCurAction(G(BattleObject, object), object);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_runMatchedShakeSoundCountdown_80E9E2C ── */
/* Prototypes of the game functions called here. */
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Timing, sound ids and state values of this object's countdown step. */
enum {
    START_SOUND = 0xAB + 0xFF,   /* sound effect 0x1AA */
    WARNING_SOUND = 0x15 + 0xFF, /* sound effect 0x114 */
    COUNTDOWN_FRAMES = 0x2E,
    COUNTDOWN_WARNING_FRAME = 0x15, /* timer value that triggers the warning sound */
    SHAKE_STRENGTH = 3,
    SHAKE_FRAMES = 0x1E,
    RELATED_ANIM_ACTIVE = 0x0F,
    ACTION_AFTER_COUNTDOWN_object_runMatchedShakeSoundCountdown_80E9E2C = 4 /* CurAction once the timer runs out */
};

/* True when the two bytes in the object's extra vars match its Param1/Param2. */
static bool extra_vars_match_params(BattleObject *obj) {
    BattleObject *extra = obj->ExtraObject60;
    u8 extra0 = extra->PanelX;
    u8 extra1 = extra->PanelY;
    return extra0 == obj->Param1 && extra1 == obj->Param2;
}

/* One tick of the countdown step. The related object's sprite is advanced
 * through time stop on every tick that keeps the object alive.
 *
 * First tick: on a parameter match, animate the related object, shake the
 * camera, play the start sound and arm the timer. Otherwise the object switches
 * to its destroy state.
 *
 * Later ticks: count the timer down, play the warning sound at
 * COUNTDOWN_WARNING_FRAME, and when the timer runs out move the object to its
 * next action.
 *
 * palette_record, carry and overflow are handed on to the sprite update on
 * later ticks. Returns the object. */
static u32 run_countdown_phase(BattleObject *obj, u32 palette_record, bool carry, bool overflow) {
    bool first_tick = obj->PhaseInitialized == 0;
    u32 last_value = 0; /* only handed back by the sprite update, never used here */

    if (first_tick) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        if (!extra_vars_match_params(obj)) {
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return (uintptr_t)obj;
        }
        /* the sprite update is handed the matched params and the flags of an equal compare */
        palette_record = obj->Param1;
        last_value = obj->Param2;
        carry = true;
        overflow = false;
    }

    BattleObject *related = obj->RelatedObject1Ptr;
    if (first_tick) {
        related->CurAnim = RELATED_ANIM_ACTIVE;
    }
    SpriteTimestopOutcome sprite = advance_sprite_timestop((ObjectHeader *)related, (ObjectHeader *)related, related,
                                                           palette_record, last_value, carry, overflow);

    if (first_tick) {
        u32 shake = camera_initShakeEffect(SHAKE_STRENGTH, SHAKE_FRAMES);
        play_sound_effect(START_SOUND, shake);
        obj->Timer = COUNTDOWN_FRAMES;
        return (uintptr_t)obj;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining == COUNTDOWN_WARNING_FRAME) {
        play_sound_effect(WARNING_SOUND, sprite.palette_record);
    } else if (remaining <= 0) {
        obj->CurAction = ACTION_AFTER_COUNTDOWN_object_runMatchedShakeSoundCountdown_80E9E2C;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return (uintptr_t)obj;
}

/* Entry for C callers, which have no values to hand on to the sprite update. */
u32 object_run_phase(BattleObject *obj) {
    return run_countdown_phase(obj, 0, false, false);
}

Next object_runMatchedShakeSoundCountdown_80E9E2C(void) {
    R5 = run_countdown_phase(G(BattleObject, R5), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimedDimEffectSpawn_80E9EA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
typedef struct {
    u32 detail;
    bool z;
    bool n;
} call_object_updateSpriteTimestop_result_battleObject_tickTimedDimEffectSpawn_80E9EA0;
/* generated wrapper: object_updateSpriteTimestop calls its typed function update_sprite_timestop_object_updateSpriteTimestop directly (C values, no guest registers) */
static inline call_object_updateSpriteTimestop_result_battleObject_tickTimedDimEffectSpawn_80E9EA0
call_object_updateSpriteTimestop_battleObject_tickTimedDimEffectSpawn_80E9EA0(u32 r5) {
    TimestopResult result = update_sprite_timestop_object_updateSpriteTimestop(G(ObjectHeader, r5), G(ObjectHeader, r5),
                                                                               G(BattleObject, r5));
    return (call_object_updateSpriteTimestop_result_battleObject_tickTimedDimEffectSpawn_80E9EA0){
        result.detail, result.nz_source == 0, (s32)result.nz_source < 0};
}

CompareOperands_battle_dpadHoldCountdownTick dpad_hold_countdown_tick(BattleObject *obj);
/* generated wrapper: battle_dpadHoldCountdownTick calls its typed function dpad_hold_countdown_tick directly (C values, no guest registers) */
static inline void call_battle_dpadHoldCountdownTick(u32 obj) {
    dpad_hold_countdown_tick(G(BattleObject, obj));
}

void spawn_dim_region_from_params(BattleObject *obj, BattleObject *object_addr);
void spawn_jittered_effect_at_panel(BattleObject *object);
void spawn_param_dim_region(BattleObject *obj, BattleObject *obj_addr);

enum {
    EFFECT_SPAWN_INTERVAL_MASK = 7 /* effects spawn when the timer is a multiple of 8 */
};

/* battleObject_tickTimedDimEffectSpawn_80E9EA0 (0x080E9EA0): timed dim-effect object.
 * First tick: start the countdown and timestop the related sprite.
 * Later ticks: count down, spawn dim effects every 8 ticks, and when the countdown
 * runs out, spawn the final region and mark the object for destruction.
 * Returns the object's address. */
u32 tick_timed_dim_effect_spawn(BattleObject *obj) {
    u32 object_addr = (uintptr_t)obj;

    if (obj->PhaseInitialized == 0) {
        /* First tick: enter the countdown phase and timestop the related sprite. */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->Timer2 = 0;
        obj->ExtraWord64 = 0;

        BattleObject *related = obj->RelatedObject1Ptr;
        related->CurAnim = CUR_ANIM_COUNTDOWN;
        call_object_updateSpriteTimestop_battleObject_tickTimedDimEffectSpawn_80E9EA0((uintptr_t)related);

        obj->Timer = obj->ExtraWord68;
        return object_addr;
    }

    /* Countdown phase: the countdown is over when the timer was already 0. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining < 0) {
        /* Spawn the final region and mark the object for destruction. */
        spawn_param_dim_region(obj, obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return object_addr;
    }

    /* Still counting down: keep the sprite timestopped and tick the D-pad escape. */
    call_object_updateSpriteTimestop_battleObject_tickTimedDimEffectSpawn_80E9EA0((uintptr_t)obj->RelatedObject1Ptr);
    call_battle_dpadHoldCountdownTick(object_addr);

    /* Spawn effects only on every 8th tick. */
    if ((obj->Timer & EFFECT_SPAWN_INTERVAL_MASK) == 0) {
        spawn_dim_region_from_params(obj, obj);
        spawn_jittered_effect_at_panel(obj);
    }
    return object_addr;
}

Next battleObject_tickTimedDimEffectSpawn_80E9EA0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    u32 object_addr = tick_timed_dim_effect_spawn(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object_addr;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_spawnType4Obj8BWithParent_80E9EFA ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Type-4 battle object spawned by this routine. */
enum { SPAWNED_OBJECT_INDEX_sub_80E9EFA = 0x8B };

/* Spawn battle object 0x8B at (x, y, z) as a child of `parent` and set it up.
 * The child takes the parent's alliance and facing.
 * Returns the new object, or 0 if none could be spawned. */
u32 spawn_child_object_8b(u32 extraVar0, u32 x, u32 y, u32 z, u32 spawnParam, BattleObject *parent, u32 damage,
                          u32 chipId) {
    /* The first three arguments also serve as the child's settings. */
    u32 extraVar8 = x;
    u8 element = y;
    SpawnedBattleObject spawned = spawn_type4(SPAWNED_OBJECT_INDEX_sub_80E9EFA, x, y, z, spawnParam);

    if (spawned.object == NULL) {
        return 0;
    }

    BattleObject *child = spawned.object;
    child->ExtraWord60 = extraVar0;
    child->ExtraWord68 = extraVar8;
    child->Element = element;
    child->RelatedObject1Ptr = parent;
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    child->DamageAndStaminaDamageCounterDisabler = damage;
    child->ChipIDAndZ16Save = chipId;
    return (uintptr_t)spawned.object;
}

/* object_spawnType4Obj8BWithParent_80E9EFA(r0 = extra var, r1-r3 = spawn x/y/z, r4 = spawn param, r5 = parent,
 *             r6 = damage, r7 = chip ID) -> r0 = new object or 0 */
Next object_spawnType4Obj8BWithParent_80E9EFA(void) {
    u32 parent = R5;
    R0 = spawn_child_object_8b(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, R7);
    R5 = parent; /* the spawn call leaves the new object in r5; give the caller its own back */
    RETURN_TO_CALLER();
}

/* ── battle_dpadHoldCountdownTick ── */
/* Operands of the compare that sets the flags on the path taken. */

/* Held D-pad bits: Right 0x10, Left 0x20, Up 0x40, Down 0x80. */
#define DPAD_HOLD_BITS 0xF0

enum {
    HOLD_WINDOW_FRAMES = 30,    /* length of one mashing window */
    ESCAPE_PRESS_COUNT = 3,     /* counted D-pad frames needed in a window */
    TRAP_ESCAPE_CUT_FRAMES = 20 /* trap time removed by a successful window */
};

/* Counts the trapped navi's D-pad input and, at the end of each window with enough
 * of it, shortens the trap. Returns the operands of the last compare on the taken path. */
CompareOperands_battle_dpadHoldCountdownTick dpad_hold_countdown_tick(BattleObject *obj) {
    BattleObject *navi = obj->ExtraObject60;
    u32 joypad = navi->AIDataPtr->JoypadPressed;
    u32 windowFrames;
    u32 pressCount;
    CompareOperands_battle_dpadHoldCountdownTick last;

    /* Count this frame if a D-pad direction is pressed. */
    if ((joypad & DPAD_HOLD_BITS) != 0) {
        obj->ExtraWord64++;
    }

    /* Advance the window timer. Stop here until the window is over. */
    windowFrames = obj->Timer2 + 1;
    obj->Timer2 = windowFrames;
    if (windowFrames < HOLD_WINDOW_FRAMES) {
        return (CompareOperands_battle_dpadHoldCountdownTick){windowFrames, HOLD_WINDOW_FRAMES};
    }

    pressCount = obj->ExtraWord64;
    if ((s32)pressCount < ESCAPE_PRESS_COUNT) {
        last = (CompareOperands_battle_dpadHoldCountdownTick){pressCount, ESCAPE_PRESS_COUNT};
    } else {
        /* Mashed enough: cut the trap's remaining time unless it is already low. */
        u32 timer = obj->Timer;
        if (timer <= TRAP_ESCAPE_CUT_FRAMES) {
            return (CompareOperands_battle_dpadHoldCountdownTick){timer, TRAP_ESCAPE_CUT_FRAMES};
        }
        obj->Timer = timer - TRAP_ESCAPE_CUT_FRAMES;
        last = (CompareOperands_battle_dpadHoldCountdownTick){timer, TRAP_ESCAPE_CUT_FRAMES};
    }

    /* Start a new window. */
    obj->Timer2 = 0;
    obj->ExtraWord64 = 0;
    return last;
}

/* battle_dpadHoldCountdownTick (0x080e9f1c): inputs r5; outputs c v. */
Next battle_dpadHoldCountdownTick(void) {
    CompareOperands_battle_dpadHoldCountdownTick cmp = dpad_hold_countdown_tick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnParamDimRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline void call_object_spawnDimmingCollisionRegion_spawnParamDimRegion(u32 spawn_arg0, u32 spawn_arg1,
                                                                               u32 spawn_arg2, u32 spawn_arg3,
                                                                               u32 spawn_arg4, BattleObject *spawn_arg5,
                                                                               u32 spawn_arg6, u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
}

/* Config word passed to the collision-region spawn as its fourth argument. */
enum { DIMMING_REGION_SPAWN_CONFIG = 0x0B05FF01 };

/* spawnParamDimRegion: 080E9F64-080E9F9C THUMB, bn6f asm31.s:116579.
 * Spawns a dimming collision region for the battle object. The region
 * parameters come from a 4-byte table indexed by Param3. The spawn call's
 * results are not used here. */
void spawn_param_dim_region(BattleObject *obj, BattleObject *obj_addr) {
    u32 table_index = obj->Param3 << 2;
    u32 table_value = byte_80E9F8C[table_index / sizeof(*byte_80E9F8C)];
    u32 param1 = obj->Param1;
    u32 param2 = obj->Param2;
    u32 element = obj->Element;
    u32 stamina_disabler = obj->StaminaDamageCounterDisabler << 16;

    call_object_spawnDimmingCollisionRegion_spawnParamDimRegion(param1, param2, element, 0, DIMMING_REGION_SPAWN_CONFIG,
                                                                obj_addr, stamina_disabler, table_value);
}

Next spawnParamDimRegion(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_param_dim_region(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnDimRegionFromParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline void call_object_spawnDimmingCollisionRegion(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2,
                                                           u32 spawn_arg3, u32 spawn_arg4, BattleObject *spawn_arg5,
                                                           u32 spawn_arg6, u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
}

/* Fixed settings word handed to the dimming collision region in r4. */
#define DIM_REGION_SETTINGS 0x0B05FF01

/* Spawn a dimming collision region for the battle object `obj` (guest address
 * `object_addr`), taking its two parameter bytes, element and damage from the
 * object itself. */
void spawn_dim_region_from_params(BattleObject *obj, BattleObject *object_addr) {
    u32 param1 = obj->Param1;
    u32 param2 = obj->Param2;
    u32 element = obj->Element;
    u32 damage = obj->Damage;

    call_object_spawnDimmingCollisionRegion(param1, param2, element, 0, DIM_REGION_SETTINGS, object_addr, damage, 0);
}

/* battle_spawnDimRegionFromParams(battle object in R5) */
Next battle_spawnDimRegionFromParams(void) {
    /* r4, r6 and r7 carry arguments to the callee but must come back unchanged. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_dim_region_from_params(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── spawn_jitteredEffectAtPanel ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
PositiveRngResult step_positive_rng(void);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

#define JITTER_X_MASK      0x1F     /* up to 31 pixels left or right */
#define JITTER_Z_MASK      0x0F     /* up to 15 pixels up or down */
#define EFFECT_BASE_HEIGHT 0x140000 /* 20 pixels, 16.16 fixed point */
#define EFFECT_YZ_OFFSET   0x100000 /* 16 pixels, added to both Y and Z */
#define JITTERED_EFFECT_ID 0x21

/* Random whole-pixel offset (16.16 fixed point) with a magnitude of at most `mask`.
 * The lowest bit of the same roll picks the sign: set is positive, clear is negative. */
static u32 random_jitter(u32 mask) {
    u32 roll = step_positive_rng().value;
    u32 offset = (roll & mask) << 16;

    if (!(roll & 1)) {
        offset = -offset;
    }
    return offset;
}

/* Spawn an effect over the panel given by the object's two parameters,
 * randomly shifted sideways and in height. */
void spawn_jittered_effect_at_panel(BattleObject *object) {
    u32 panelX = object->Param1;
    u32 panelY = object->Param2;
    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(panelX, panelY);

    u32 x = coords.x + random_jitter(JITTER_X_MASK);
    u32 z = EFFECT_BASE_HEIGHT + random_jitter(JITTER_Z_MASK);

    spawn_effect_object_0(x, coords.y + EFFECT_YZ_OFFSET, z + EFFECT_YZ_OFFSET, JITTERED_EFFECT_ID);
}

/* spawn_jitteredEffectAtPanel(r5 = battle object) */
Next spawn_jitteredEffectAtPanel(void) {
    u32 savedR4 = R4; /* the caller's r4 and object pointer are kept across the spawn */
    u32 savedR5 = R5;
    spawn_jittered_effect_at_panel(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── t4_0x8c_80EA010 ── */
u32 set_state_update_phase(BattleObject *object, BattleObject *object_addr);
void dispatch_phase_update(BattleObject *object);
void free_object_clearing_external_byte(BattleObject *object);

/* Run this battle object's handler for its current state: set up the update phase,
 * dispatch the phase update, or free the object.
 * Returns the object value the handler leaves for the caller; only the set-up
 * handler supplies a new one. */
static u32 update_object_by_state_t4_0x8c_80EA010(BattleObject *object, u32 object_value) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        return set_state_update_phase(object, object);
    case CUR_STATE_UPDATE:
        dispatch_phase_update(object);
        break;
    case CUR_STATE_DESTROY:
        free_object_clearing_external_byte(object);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
    return object_value;
}

/* t4_0x8c_80EA010(r5 = battle object) */
Next t4_0x8c_80EA010(void) {
    R5 = update_object_by_state_t4_0x8c_80EA010(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_setStateUpdatePhase ── */
/* Runs the battle object's phase update (defined elsewhere). */
void dispatch_phase_update(BattleObject *object_addr);

/* Switch the battle object to its update state, then run the phase update right away.
 * The word write sets CurState and also resets CurAction, CurPhase and PhaseInitialized.
 * Returns the object address, which the phase update leaves in place. */
u32 set_state_update_phase(BattleObject *object, BattleObject *object_addr) {
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    dispatch_phase_update(object_addr);
    return (uintptr_t)object_addr;
}

/* battle_setStateUpdatePhase(r5 = battle object) -> r5 */
Next battle_setStateUpdatePhase(void) {
    R5 = set_state_update_phase(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPhaseUpdate ── */
u32 spawn_attack_and_wait(BattleObject *battle_object);
void battle_phase_targeted_attack(BattleObject *obj);
void update_timed_self_destruct_object_updateTimedSelfDestruct(BattleObject *obj);

/* CurPhase is a byte offset into the phase handler table. */
enum { PHASE_SPAWN_ATTACK = 0, PHASE_TARGETED_ATTACK = 4, PHASE_SELF_DESTRUCT = 8 };

/* Run this frame's update for the object's current phase. */
void dispatch_phase_update(BattleObject *object) {
    switch (object->CurPhase) {
    case PHASE_SPAWN_ATTACK:
        spawn_attack_and_wait(object);
        break;
    case PHASE_TARGETED_ATTACK:
        battle_phase_targeted_attack(object);
        break;
    case PHASE_SELF_DESTRUCT:
        update_timed_self_destruct_object_updateTimedSelfDestruct(object);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* battle_dispatchPhaseUpdate(r5 = battle object) */
Next battle_dispatchPhaseUpdate(void) {
    u32 object = R5;
    dispatch_phase_update(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAttackAndWait ── */
FrontDirection front_direction_of(BattleObject *obj);
BattleObject *spawn_object_ca(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg, u32 params, BattleObject *parent,
                              u32 damage_counter_disabler);

enum {
    FIXED_SPAWN_COLUMN_BASE = 4, /* column is this minus the alliance when Param1 is set */
    ATTACK_SPAWN_PANEL_Y = 4     /* panel row argument of the spawned attack */
};

/* Column argument for the spawned attack: when Param1 is 0 it is the object's
 * front direction plus its panel column, otherwise 4 - Alliance. */
static u32 attack_spawn_column(BattleObject *object, u32 param1) {
    if (param1 == 0) {
        u32 front = front_direction_of(object).facing_multiplier;
        return front + object->PanelX;
    }
    return FIXED_SPAWN_COLUMN_BASE - object->Alliance;
}

/* Fire the attack once (PhaseInitialized == 0), then count the wait timer down.
 * When the timer runs out, advance the object to phase 4.
 * Returns the address of the object, as handed back by the spawn. */
u32 spawn_attack_and_wait(BattleObject *battle_object) {
    BattleObject *object = battle_object;

    if (object->PhaseInitialized == 0) {
        u32 param1 = object->Param1;
        u32 column = attack_spawn_column(object, param1);
        u32 element = object->Element;
        /* halfword read starting at Param1 */
        u32 params = *(u16 *)&object->Param1 << 8;
        u32 damage_disabler = object->DamageAndStaminaDamageCounterDisabler;

        object = spawn_object_ca(column, ATTACK_SPAWN_PANEL_Y, element, 0, params, object, damage_disabler);
        object->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count down. Stop when the timer is still positive, else enter phase 4. */
    s32 timer = object->Timer - 1;
    object->Timer = timer;
    if (timer <= 0) {
        object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    }
    return (uintptr_t)object;
}

Next battle_spawnAttackAndWait(void) {
    /* The original keeps the object pointer and its saved registers across the calls. */
    u32 object = R5;
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    spawn_attack_and_wait(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_phaseTargetedAttackSetup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_phaseTargetedAttackSetup(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

BattleObject *spawn_object_ca(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg, u32 params, BattleObject *parent,
                              u32 damage_counter_disabler);
/* generated wrapper: battle_spawnAttackObject_80DE960 calls its typed function spawn_object_ca directly (C values, no guest registers) */
static inline void call_battle_spawnAttackObject_80DE960(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg,
                                                         u32 params, BattleObject *parent,
                                                         u32 damage_counter_disabler) {
    spawn_object_ca(panel_x, panel_y, element, spawn_arg, params, parent, damage_counter_disabler);
}

enum {
    TARGET_PANELS_AHEAD = 2,        /* how far in front of the object the attack is aimed */
    TARGET_COLUMN_BASE = 5,         /* target column for alliance 0 */
    TARGET_COLUMN_ALLIANCE_STEP = 3 /* columns the target moves back per alliance */
};

/* Targeted attack setup: the attack object is aimed at a panel column. Param1 == 0
 * means a panel in front of the object, offset from its own column; otherwise
 * it is the opposing column derived from the alliance. */
static u32 targeted_attack_panel_index(BattleObject *obj) {
    u8 param1 = obj->Param1;
    if (param1 == 0) {
        u32 facing = call_object_getFrontDirection_battle_phaseTargetedAttackSetup(obj);
        u32 panelX = obj->PanelX;
        return facing * TARGET_PANELS_AHEAD + panelX;
    }
    u32 alliance = obj->Alliance;
    return TARGET_COLUMN_BASE - alliance * TARGET_COLUMN_ALLIANCE_STEP;
}

/* Spawn the attack object at the given panel. The spawn parameter is the 16 bits
 * starting at Param1, shifted up a byte, plus 1. The callee leaves the object
 * pointer unchanged. */
static void targeted_attack_spawn(BattleObject *obj, u32 panelIndex) {
    u32 element = obj->Element;
    u32 params = *(const u16 *)&obj->Param1;
    u32 spawnParam = (params << 8) + 1;
    u32 disabler = obj->DamageAndStaminaDamageCounterDisabler;
    call_battle_spawnAttackObject_80DE960(panelIndex, 0, element, 0, spawnParam, obj, disabler);
}

void battle_phase_targeted_attack(BattleObject *obj) {
    /* First frame of this phase: spawn the attack and start the 20-tick wind-up. */
    if (obj->PhaseInitialized == 0) {
        targeted_attack_spawn(obj, targeted_attack_panel_index(obj));
        obj->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count down the wind-up. The timer is a 16-bit field, so the stored value
     * wraps. Advance the phase when the decremented value is zero or negative. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer <= 0) {
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
    }
}

/* The original pushes and pops r4 and r6, so the callee's argument registers
 * must be restored before returning. */
Next battle_phaseTargetedAttackSetup(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    battle_phase_targeted_attack(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── object_updateTimedSelfDestruct ── */
enum {
    SELF_DESTRUCT_FRAMES = 10, /* lifetime of the object, in frames */
};

/* Arm the self-destruct timer on the first call, then count it down each frame.
 * When it runs out, switch the object to its destroy state. */
void update_timed_self_destruct_object_updateTimedSelfDestruct(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = SELF_DESTRUCT_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* signed result: a timer already at 0 also expires */
    s32 framesLeft = obj->Timer - 1;
    obj->Timer = framesLeft;

    if (framesLeft <= 0) {
        /* writes state, action, phase and phase-initialized in one word */
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* object_updateTimedSelfDestruct(r5 = battle object) */
Next object_updateTimedSelfDestruct(void) {
    update_timed_self_destruct_object_updateTimedSelfDestruct(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeClearingExternalByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_freeClearingExternalByte(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Clear the byte outside the object that the object's extra word points to, then free the object.
 * (The original also compares Param1 with 0, but never uses the result.) */
void free_object_clearing_external_byte(BattleObject *object) {
    u8 *external_byte = object->ExtraBytes64;

    *external_byte = 0;
    call_object_freeMemory_object_freeClearingExternalByte(object);
}

/* object_freeClearingExternalByte(r5 = battle object) */
Next object_freeClearingExternalByte(void) {
    free_object_clearing_external_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnType4Obj8CAtPanel_80EA11C ── */
/* Object index of the type 4 object this function spawns. */
enum { PANEL_OBJECT_TYPE4_INDEX_object_spawnType4Obj8CAtPanel_80EA11C = 0x8C };

/* Address range of the cartridge ROM, where the console ignores writes. */
enum { CARTRIDGE_ROM_START = 0x08000000, CARTRIDGE_ROM_END = 0x0E000000 };

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

SpawnedPanelObjectResult spawn_and_init_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                               BattleObject *source, u32 damage_word, u8 *caller_table) {
    SpawnedPanelObjectResult out = {panel_x, element, source};

    /* The spawn position arguments are the panel Y and the element, as in the original. */
    BattleObject *obj = spawn_type4(PANEL_OBJECT_TYPE4_INDEX_object_spawnType4Obj8CAtPanel_80EA11C, panel_y, element,
                                    spawn_z, spawn_params)
                            .object;
    if (obj == NULL) {
        return out;
    }

    obj->PanelX = panel_x;
    obj->DirectionAngle = panel_x;
    obj->PanelY = panel_y;
    obj->MoveSubState = panel_y;
    obj->Element = element;
    obj->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
    obj->DamageAndStaminaDamageCounterDisabler = damage_word;
    obj->RelatedObject1Ptr = source;

    if (obj->Param1 == 0) {
        out.panel_x_or_param_set = 0;
        return out;
    }

    u32 table_address = (uintptr_t)caller_table;
    obj->ExtraWord64 = table_address;
    if (table_address < CARTRIDGE_ROM_START || table_address >= CARTRIDGE_ROM_END) {
        *caller_table = 1;
    }
    out.panel_x_or_param_set = 1;
    return out;
}

/* object_spawnType4Obj8CAtPanel_80EA11C(r0 = panel x, r1 = panel y, r2 = element, r3, r4, r5 = source object, r6, r7) */
Next object_spawnType4Obj8CAtPanel_80EA11C(void) {
    SpawnedPanelObjectResult out = spawn_and_init_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u8, R7));
    R1 = out.panel_x_or_param_set;
    R3 = out.element;
    R5 = (u32)(uintptr_t)out.source;
    RETURN_TO_CALLER();
}
