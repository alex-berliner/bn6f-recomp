/*
 * battle/ai/attack_steps_swords_and_cannons.c
 * Attack steps of bombs, swords, cannons and time-freeze chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_attackDispatchHitElement ── */

/* the handlers of off_80EB63C (typed functions, called directly) */
SpawnAllianceResult tiered_attack_step(BattleObject *object, AIAttackVars *attack, u32 *dataAddress, u32 *yLeft,
                                       u32 *zLeft, u32 *carriedDamage);
ExitAttackResult ai_attack_timer_tick_aiAttackTimerTick_80EB758(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                                u32 incoming_value);

/* Selectors of off_80EB63C (a byte offset; the ROM words, in order: 0x080eb645, 0x080eb759). */
enum {
    RUN_AI_TIERED_ATTACK_STEP = 0,
    RUN_AI_ATTACK_TIMER_TICK_80EB758 = 4,
};

/* Looks up the handler for this attack's attack step and runs it. The table is indexed
 * by the raw element byte, as the original's `ldr r1, [r1, r0]` does. */
static void dispatch_hit_element(AIAttackVars *attackVars, BattleObject *object, u32 yLeft, u32 *last_value,
                                 u32 *last_address) {
    u32 element = attackVars->AttackStep;
    *last_value =
        off_80EB63C[element / sizeof(*off_80EB63C)]; /* the original enters the handler with this in the register */
    switch (element) {
    case RUN_AI_TIERED_ATTACK_STEP: {
        u32 yLeft_out = yLeft;
        u32 carriedDamage = 0;
        *last_address =
            tiered_attack_step(object, attackVars, last_value, &yLeft_out, last_address, &carriedDamage).z_left;
        break;
    }
    case RUN_AI_ATTACK_TIMER_TICK_80EB758: {
        ExitAttackResult result = ai_attack_timer_tick_aiAttackTimerTick_80EB758(object, attackVars, *last_value);
        *last_value = result.ai_or_collision_data;
        *last_address = (*last_address & result.keep_mask) | result.ai_data;
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4640b5d0) */
        break;
    }
}

/* ai_attackDispatchHitElement: 080EB628-080EB644 THUMB
 * inputs: r3 r5 r6 r7 r10 lr; outputs: r1 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 */
Next ai_attackDispatchHitElement(void) {
    dispatch_hit_element(G(AIAttackVars, R7), G(BattleObject, R5), R2, &R1, &R3);
    RETURN_TO_CALLER();
}

/* ── ai_tieredAttackStep ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
SpawnedBattleObject spawn_linked_object_battle_spawnLinkedObject(u32 x, u32 y, u32 z, u32 params, BattleObject *related,
                                                                 u32 damage_disabler);
u32 spawn_object93_ahead_with_spare_value(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 caller_params,
                                          BattleObject *object, u32 damage, u32 *spare_value);
u32 sub_80CD886_body(u32 extraVar, u32 spawnX, u32 spawnY, u32 spawnZ, BattleObject *object, u32 damage);
void spawn_damage_at_panel(u32 x, u32 y, u32 z, BattleObject *object, u32 damage);
SpawnAllianceResult spawn_type7_at_object(BattleObject *object, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3,
                                          u32 spawn_extra);
SpawnedBattleObject spawn_child_object_sub_80CE44E(u32 x, u32 y, u32 z, u32 params, u32 damage, BattleObject *parent);
void pack_mirrored_panel_coord(u32 x, u32 y, u32 z, u32 request, BattleObject *owner, u32 damageWord);

enum {
    /* Attack variants grouped by their launch handlers. */
    VARIANT_LINKED_A = 0,
    VARIANT_LINKED_B = 1,
    VARIANT_LINKED_C = 2,
    VARIANT_OBJECT93_AHEAD = 3,
    VARIANT_LINKED_D = 4,
    VARIANT_LINKED_E = 5,
    VARIANT_THREE_PANELS_AHEAD = 6,
    VARIANT_DAMAGE_AHEAD = 7,
    VARIANT_TYPE7A_AHEAD = 8,
    VARIANT_CHILD_A = 9,
    VARIANT_LINKED_F = 10,
    VARIANT_LINKED_G = 11,
    VARIANT_CHILD_B = 12,
    VARIANT_CHILD_C = 13,
    VARIANT_MIRRORED_PANEL = 14,
    VARIANT_LINKED_H = 15,

    TIERED_ATTACK_ANIMATION = 6,
    TIERED_ATTACK_SOUND = 0xB2,
    TEMP_OBJECT_GROUP_SIZE = 3,
    RELEASE_STEP = 9,
    ATTACK_END_STEP = 21,
    RELEASE_FORWARD_DISTANCE = 4,
    RELEASE_HEIGHT = 48
};

/* Launch the selected attack and retain the launcher's final height value. */
static SpawnAllianceResult launch_tiered_attack(u32 variant, BattleObject *object, u32 boost, u32 x, u32 y, u32 z,
                                                u32 boostSteps, u32 damage, u32 *zLeft) {
    *zLeft = z;

    switch (variant) {
    case VARIANT_LINKED_A:
    case VARIANT_LINKED_B:
    case VARIANT_LINKED_C:
    case VARIANT_LINKED_D:
    case VARIANT_LINKED_E:
    case VARIANT_LINKED_F:
    case VARIANT_LINKED_G:
    case VARIANT_LINKED_H:
        *zLeft = spawn_linked_object_battle_spawnLinkedObject(x, y, z, boostSteps, object, damage).z_or_pool_end;
        break;

    case VARIANT_OBJECT93_AHEAD:
        spawn_object93_ahead_with_spare_value(x, y, z, boostSteps, object, damage, zLeft);
        break;

    case VARIANT_THREE_PANELS_AHEAD:
        *zLeft = sub_80CD886_body(boost, x, y, z, object, damage);
        break;

    case VARIANT_DAMAGE_AHEAD:
        spawn_damage_at_panel(x, y, z, object, damage);
        break;

    case VARIANT_TYPE7A_AHEAD:
        return spawn_type7_at_object(object, x, y, z, damage);

    case VARIANT_CHILD_A:
    case VARIANT_CHILD_B:
    case VARIANT_CHILD_C:
        *zLeft = spawn_child_object_sub_80CE44E(x, y, z, boostSteps, damage, object).z_or_pool_end;
        break;

    case VARIANT_MIRRORED_PANEL:
        pack_mirrored_panel_coord(x, y, z, boostSteps, object, damage);
        break;

    default:
        break; /* Outside the attack variant table. */
    }

    return (SpawnAllianceResult){0, 0, *zLeft, 0};
}

/* Advance the windup, release the attack, and finish the attack step.
 * Keep the last collision or AI data address and the spawn height result. */
SpawnAllianceResult tiered_attack_step(BattleObject *object, AIAttackVars *attack, u32 *dataAddress, u32 *yLeft,
                                       u32 *zLeft, u32 *carriedDamage) {
    u32 dataPtr = *dataAddress;

    if (attack->StepInitialized == 0) {
        /* Start the windup and create the temporary attack object. */
        set_object_animation_object_setAnimation(object, TIERED_ATTACK_ANIMATION);
        CounterResult counter_result = reset_counter_time(object, *zLeft);
        *zLeft = counter_result.collision_address;
        *yLeft = (uintptr_t)counter_result.ai_data;
        *dataAddress = counter_result.actor_type_or_mask;

        u32 variant = attack->AttackVariant;
        u32 tableOffset = variant * sizeof(*byte_80EB738);
        u32 attackType = byte_80EB738[variant];
        u32 modifier = 0;
        u32 spawnY = *yLeft;

        if (variant == VARIANT_LINKED_H) {
            modifier = TEMP_OBJECT_GROUP_SIZE;
        } else if (variant == VARIANT_MIRRORED_PANEL) {
            modifier = TEMP_OBJECT_GROUP_SIZE * attack->AttackBoost2;
            spawnY = TEMP_OBJECT_GROUP_SIZE;
        }
        modifier <<= 24;

        SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawned =
            spawn_linked_temp_attack(modifier, spawnY, *zLeft, attackType | modifier, object,
                                     (u32 *)&object->RelatedObject1Ptr, tableOffset, zLeft);

        play_sound_effect(TIERED_ATTACK_SOUND, spawned.header_flags_or_slot_mask);
        SetFlagResult flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        dataPtr = (uintptr_t)flagged.collisionData;

        attack->StepTimer = 0;
        attack->StepInitialized = AI_STEP_INITIALIZED;
    }

    SpawnAllianceResult launchResult = {0, 0, *zLeft, 0};

    if (attack->StepTimer == RELEASE_STEP) {
        /* Release the attack four units forward and 48 units above the user. */
        u32 variant = attack->AttackVariant;
        u32 direction = front_direction_of(object).facing_multiplier;
        u32 x = object->XCoord + (direction * RELEASE_FORWARD_DISTANCE << 16);
        u32 y = object->YCoord;
        u32 z = object->ZCoord + (RELEASE_HEIGHT << 16);
        u32 boostSteps = attack->BoostTimerAndStepIndexes;
        u32 damage = attack->DamageAndExtraDamage;
        u32 boost = attack->AttackBoost;

        *carriedDamage = damage + boost;
        launchResult = launch_tiered_attack(variant, object, boost, x, y, z, boostSteps, damage + boost, zLeft);

        /* Detach the temporary attack object. */
        object->RelatedObject1Ptr = NULL;
        AIData *ai = object->AIDataPtr;
        ai->TempAttackObjectPtr = NULL;
        dataPtr = (uintptr_t)ai;
    }

    u32 timer = attack->StepTimer + 1;
    attack->StepTimer = timer;
    if (timer >= ATTACK_END_STEP) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    *dataAddress = dataPtr;
    return launchResult;
}

Next ai_tieredAttackStep(void) {
    u32 saved4 = R4, object = R5, saved6 = R6, saved7 = R7, saved8 = R8;
    R3 = tiered_attack_step(G(BattleObject, object), G(AIAttackVars, R7), &R1, &R2, &R3, &R6).z_left;
    R4 = saved4;
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    R8 = saved8;
    RETURN_TO_CALLER();
}

/* ── aiAttackTimerTick_80EB758 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* keep mask of an ExitAttackResult that leaves the caller's values as they are */
#define KEEP_CALLER_VALUES 0xFFFFFFFF

/* aiAttackTimerTick_80EB758: counts down the attack's step timer. A fresh attack
 * (StepInitialized == 0) starts with a 5-step timer and StepInitialized set to 4. When
 * the timer drops below zero, the object leaves its attack state.
 * While the attack goes on, the result holds `incoming_value` and keeps everything
 * else the caller had. */
ExitAttackResult ai_attack_timer_tick_aiAttackTimerTick_80EB758(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                                u32 incoming_value) {
    /* value passed through, no carry, keep the caller's values, nothing to merge in */
    ExitAttackResult still_attacking = {incoming_value, 0, KEEP_CALLER_VALUES, 0, 0};
    s32 step_timer;

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Timer is a zero-extended halfword, so the signed result is negative only
     * when it was already 0 before the decrement. */
    step_timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = step_timer;

    if (step_timer < 0) {
        return exit_attack_state_object_exitAttackState(battle_object);
    }

    return still_attacking;
}

/* aiAttackTimerTick_80EB758: r5 r6 r7 -> (r1 r3 r6 r7 when the attack ends) */
Next aiAttackTimerTick_80EB758(void) {
    ExitAttackResult result =
        ai_attack_timer_tick_aiAttackTimerTick_80EB758(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runAttackSpawnState ── */
/* Attack-spawn state handlers, looked up by the attack's attack step. The table
 * at A_off_80EB788 is indexed by the raw element byte (not scaled), as the original does. */

/* the handlers of off_80EB788 (typed functions, called directly) */
CollisionPanelsResult update_illusion_spawn_state(BattleObject *object, AIAttackVars *attackVars);
u8 begin_attack_sequence(struct AIAttackVars *attack_vars);
u32 temp_attack_step(BattleObject *obj, AIAttackVars *attackVars, u32 *leftoverValue, u32 prevParam);
AttackStepOutcome_ai_attackStepOntoPanel run_attack_step_ai_attackStepOntoPanel(BattleObject *object,
                                                                                AIAttackVars *attackVars,
                                                                                CollisionPanelsResult *panels);
AttackWaitStep attack_wait_step(BattleObject *object, AIAttackVars *attack_vars, u32 ai_or_collision_data,
                                u32 ai_data_address);

/* Selectors of off_80EB788 (a byte offset; the ROM words, in order: 0x080eb79d, 0x080eb84d, 0x080eb863, 0x080ebb99, 0x080ebbe3). */
enum {
    RUN_AI_ATTACK_VARS_UPDATE_ILLUSION_SPAWN_STATE_80EB79C = 0,
    RUN_AI_ATTACK_BEGIN_ATTACK_SEQUENCE_80EB84C = 4,
    RUN_BATTLE_AI_SPAWN_TEMP_ATTACK_OBJECT_STEP_80EB862 = 8,
    RUN_AI_ATTACK_STEP_ONTO_PANEL = 12,
    RUN_AI_ATTACK_WAIT_FOR_OBJECT = 16,
};

/* Runs the spawn-state handler that matches this attack's attack step. */
static void run_attack_spawn_state(AIAttackVars *ai_vars, BattleObject *object, u32 held_r4, u32 held_r6,
                                   u32 *last_value, u32 *last_address) {
    u32 hit_element = ai_vars->AttackStep;
    /* Spawn-state handler table in ROM, indexed by the raw element byte */
    *last_value =
        off_80EB788[hit_element / sizeof(*off_80EB788)]; /* the original enters the handler with this in the register */
    switch (hit_element) {
    case RUN_AI_ATTACK_VARS_UPDATE_ILLUSION_SPAWN_STATE_80EB79C: {
        CollisionPanelsResult panels = update_illusion_spawn_state(object, ai_vars);
        *last_value = (*last_value & ~panels.done_mask) | panels.delta_y;
        *last_address = (*last_address & ~panels.done_mask) | panels.old_y;
        break;
    }
    case RUN_AI_ATTACK_BEGIN_ATTACK_SEQUENCE_80EB84C:
        *last_value = begin_attack_sequence(ai_vars);
        break;
    case RUN_BATTLE_AI_SPAWN_TEMP_ATTACK_OBJECT_STEP_80EB862:
        *last_address = temp_attack_step(object, ai_vars, last_value, *last_address);
        break;
    case RUN_AI_ATTACK_STEP_ONTO_PANEL: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        AttackStepOutcome_ai_attackStepOntoPanel res = run_attack_step_ai_attackStepOntoPanel(object, ai_vars, &panels);
        *last_address = (*last_address & ~panels.done_mask) | panels.old_y;
        *last_value = (*last_value & res.step.keepR1Mask) | (res.step.r1Value & ~res.step.keepR1Mask);
        *last_address = (*last_address & res.keepSpriteMask) | (uintptr_t)res.frameSprite;
        break;
    }
    case RUN_AI_ATTACK_WAIT_FOR_OBJECT:
        AttackWaitStep wait_step = attack_wait_step(object, ai_vars, *last_value, *last_address);
        *last_address = wait_step.ai_data;
        *last_value = wait_step.ai_or_collision_data;
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2004b550) */
        break;
    }
}

/* aiAttack_runAttackSpawnState: 080EB776-080EB79C THUMB, bn6f asm31.s:116729
 * Outputs are whatever the selected handler leaves behind; this adapter sets none itself. */
Next aiAttack_runAttackSpawnState(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    u32 saved_r4 = R4;
    run_attack_spawn_state(G(AIAttackVars, R7), G(BattleObject, R5), R4, R6, &R1, &R3);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttackVars_updateIllusionSpawnState_80EB79C ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
bool is_flag_mask_1040_clear(BattleObject *obj);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
PanelTwoAhead find_panel_two_ahead(BattleObject *object, u32 *checked_index);
illusion_spawn_result spawn_illusion_object(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 extra0,
                                            u32 extra1);
ArmRefreshResult refresh_tracked_arm_pos(BattleObject *object, u32 r1_in);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);

enum {
    NAVI_STAT_FORM_aiAttackVars_updateIllusionSpawnState_80EB79C = 0x2C, /* NaviStats byte checked before moving */
    FIRST_FORM_SKIPPING_CHECK = 0x0B, /* forms in this range skip the flag check and reservation */
    LAST_FORM_SKIPPING_CHECK = 0x18,
    MOVE_BLOCKING_OBJECT_FLAGS = 0x1040, /* the mask tested by the flag check */
    NO_DESTINATION_ANIMATION = 4,
    ILLUSION_PARAMS_LOW_BYTE = 0xFF,
    ILLUSION_EXTRA_VAR0 = 0xFFE0,
    ILLUSION_EXTRA_VAR1 = 0x01010014
};

/* done_mask value: both panel results replace the earlier values entirely */
#define ALL_RESULT_BITS 0xFFFFFFFF

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_aiAttackVars_updateIllusionSpawnState_80EB79C(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

void run_name_id_hook(void);
/* generated wrapper: battleObject_runEmptyNameHook_800F2AA calls its typed function run_name_id_hook directly (C values, no guest registers) */
static inline void call_battleObject_runEmptyNameHook_800F2AA(void) {
    run_name_id_hook();
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttackVars_updateIllusionSpawnState_80EB79C(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline CollisionPanelsResult call_object_updateCollisionPanels_aiAttackVars_updateIllusionSpawnState_80EB79C(
    BattleObject *object) {
    return update_collision_panels_object_updateCollisionPanels(object);
}

void refresh_sprite_and_arm(BattleObject *object);
/* generated wrapper: battleObject_refreshSpriteAndArm_800F2C6 calls its typed function refresh_sprite_and_arm directly (C values, no guest registers) */
static inline void call_battleObject_refreshSpriteAndArm_800F2C6_aiAttackVars_updateIllusionSpawnState_80EB79C(
    BattleObject *object) {
    refresh_sprite_and_arm(object);
}

typedef struct {
    u32 deltaY, oldY;
} call_battleRefreshTrackedObjectArmPos_result_aiAttackVars_updateIllusionSpawnState_80EB79C;
/* generated wrapper: battleRefreshTrackedObjectArmPos_801DBD4 calls its typed function refresh_tracked_arm_pos directly (C values, no guest registers) */
static inline call_battleRefreshTrackedObjectArmPos_result_aiAttackVars_updateIllusionSpawnState_80EB79C
call_battleRefreshTrackedObjectArmPos_801DBD4_aiAttackVars_updateIllusionSpawnState_80EB79C(BattleObject *object,
                                                                                            u32 deltaY) {
    ArmRefreshResult refreshed = refresh_tracked_arm_pos(object, deltaY);
    return (call_battleRefreshTrackedObjectArmPos_result_aiAttackVars_updateIllusionSpawnState_80EB79C){
        refreshed.arm_y, refreshed.table_offset};
}

typedef struct {
    u32 deltaY;
    u32 oldY;
    CollisionPanelsResult panels;
} IllusionSpawnOutcome;

/* Leave an illusion at the current position and move two panels ahead. */
static IllusionSpawnOutcome spawn_illusion_and_warp(BattleObject *object, AIAttackVars *attackVars, u32 deltaY,
                                                    u32 oldY) {
    IllusionSpawnOutcome outcome;
    outcome.deltaY = deltaY;
    outcome.oldY = oldY;
    outcome.panels = PANELS_NOT_UPDATED;

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
    if (!attackVars->AttackBoost2) {
        return outcome;
    }

    if (!attackVars->IsInvincible) {
        u8 form = get_alliance_navi_stats_byte(object, NAVI_STAT_FORM_aiAttackVars_updateIllusionSpawnState_80EB79C);

        if (form < FIRST_FORM_SKIPPING_CHECK || form > LAST_FORM_SKIPPING_CHECK) {
            if (!is_flag_mask_1040_clear(object)) {
                outcome.deltaY = MOVE_BLOCKING_OBJECT_FLAGS;
                return outcome;
            }

            /* Prevent sliding and reserve the current panel. */
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            u8 panelX = object->PanelX;
            object->FuturePanelX = panelX;
            u8 panelY = object->PanelY;
            object->FuturePanelY = panelY;
            reserve_panel_with_lookup(panelX, panelY, (ObjectHeader *)object);
        }
    }

    attackVars->AiAttackParamWord = 0;
    PanelTwoAhead destination = find_panel_two_ahead(object, &outcome.oldY);
    outcome.deltaY = destination.panel_y;

    if (!destination.panel_x) {
        /* No destination available. Switch to the fallback animation. */
        attackVars->AiAttackParamWord = 0;
        outcome.deltaY = set_object_animation_object_setAnimation(object, NO_DESTINATION_ANIMATION).nameId;
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    } else {
        /* Spawn the illusion before moving the battle object. */
        u32 flip = call_object_getFlip_aiAttackVars_updateIllusionSpawnState_80EB79C(object);
        call_battleObject_runEmptyNameHook_800F2AA();
        u32 illusionParams = (flip << 24) | ILLUSION_PARAMS_LOW_BYTE;
        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z = object->ZCoord;
        illusion_spawn_result spawned =
            spawn_illusion_object(x, y, z, illusionParams, object, ILLUSION_EXTRA_VAR0, ILLUSION_EXTRA_VAR1);
        outcome.oldY = spawned.z_or_pool_end;

        object->PanelX = destination.panel_x;
        object->PanelY = destination.panel_y;
        call_object_setCoordinatesFromPanels_aiAttackVars_updateIllusionSpawnState_80EB79C(object);
        CollisionPanelsResult updated =
            call_object_updateCollisionPanels_aiAttackVars_updateIllusionSpawnState_80EB79C(object);
        outcome.deltaY = (outcome.deltaY & ~updated.done_mask) | updated.delta_y;
        outcome.oldY = (outcome.oldY & ~updated.done_mask) | updated.old_y;

        /* Turn around if the move requested a direction change. */
        if (attackVars->AiAttackParamWord == 1) {
            u8 direction = object->DirectionFlip;
            object->DirectionFlip = direction ^ 1;
            call_battleObject_refreshSpriteAndArm_800F2C6_aiAttackVars_updateIllusionSpawnState_80EB79C(object);
            call_battleRefreshTrackedObjectArmPos_result_aiAttackVars_updateIllusionSpawnState_80EB79C arm =
                call_battleRefreshTrackedObjectArmPos_801DBD4_aiAttackVars_updateIllusionSpawnState_80EB79C(
                    object, outcome.deltaY);
            outcome.deltaY = arm.deltaY;
            outcome.oldY = arm.oldY;
        }
    }

    outcome.panels.done_mask = ALL_RESULT_BITS;
    outcome.panels.delta_y = outcome.deltaY;
    outcome.panels.old_y = outcome.oldY;
    return outcome;
}

CollisionPanelsResult update_illusion_spawn_state(BattleObject *object, AIAttackVars *attackVars) {
    return spawn_illusion_and_warp(object, attackVars, 0, 0).panels;
}

Next aiAttackVars_updateIllusionSpawnState_80EB79C(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    IllusionSpawnOutcome outcome = spawn_illusion_and_warp(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = outcome.deltaY;
    R3 = outcome.oldY;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_BeginAttackSequence_80EB84C ── */
/* Constants of the AI attack sequence setup. */
enum {
    AI_TIER_LONG_CHARGE = 0xB, /* AI difficulty tier that gets the longer charge */
    CHARGE_CYCLES_LONG = 2,    /* charge length for that tier */
    CHARGE_CYCLES_SHORT = 1,   /* charge length for every other tier */
    ATTACK_STEP_DEFAULT = 8    /* element id 8: default attack step of the sequence */
};

/* Begin an AI attack sequence: pick the charge length from the AI difficulty tier,
 * reset the scratch variable, and set the attack step to 8.
 * Returns the difficulty tier (the original leaves r1 holding the loaded byte). */
u8 begin_attack_sequence(struct AIAttackVars *attack_vars) {
    u8 difficulty_tier = attack_vars->AttackVariant;
    u16 charge_cycles = (difficulty_tier == AI_TIER_LONG_CHARGE) ? CHARGE_CYCLES_LONG : CHARGE_CYCLES_SHORT;

    attack_vars->ChargeCycles = charge_cycles;

    /* clears the 32-bit scratch pair at 0x30 (ScratchVar and the halfword after it) */
    attack_vars->ScratchVar = 0;
    attack_vars->Unk_32 = 0;

    /* sets the attack step byte and clears the step-initialized flag byte after it */
    attack_vars->AttackStep = ATTACK_STEP_DEFAULT;
    attack_vars->StepInitialized = 0;

    return difficulty_tier;
}

/* aiAttack_BeginAttackSequence_80EB84C: r7 = attack vars -> r1 = difficulty tier */
Next aiAttack_BeginAttackSequence_80EB84C(void) {
    R1 = begin_attack_sequence(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleAi_spawnTempAttackObjectStep_80EB862 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
/* generated wrapper: object_setAnimation calls its typed function set_object_animation_object_setAnimation directly (C values, no guest registers) */
static inline void call_object_setAnimation_battleAi_spawnTempAttackObjectStep_80EB862(u32 animation,
                                                                                       BattleObject *object) {
    set_object_animation_object_setAnimation(object, animation);
}

AiDispatchRegs run_ai_handler_battle_RunObjectActorEndHandler_8011450(BattleObject *object);
typedef struct {
    u32 dispatchValue, soundParam;
} call_battle_RunObjectActorEndHandler_8011450_result;
/* generated wrapper: battle_RunObjectActorEndHandler_8011450 calls its typed function run_ai_handler_battle_RunObjectActorEndHandler_8011450 directly (C values, no guest registers) */
static inline call_battle_RunObjectActorEndHandler_8011450_result call_battle_RunObjectActorEndHandler_8011450(
    BattleObject *object) {
    AiDispatchRegs result = run_ai_handler_battle_RunObjectActorEndHandler_8011450(object);
    return (call_battle_RunObjectActorEndHandler_8011450_result){result.ai_index, result.ai_data_address};
}

DefaultCounterResult set_object_default_counter_time(BattleObject *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleAi_spawnTempAttackObjectStep_80EB862(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

AiMatchResult battle_getSpecialActorSlotIfAiMatches(BattleObject *object);
typedef struct {
    u32 slot;
    u32 version;
} call_battle_getSpecialActorSlotIfAiMatches_80EBB78_result;
/* generated wrapper: battle_getSpecialActorSlotIfAiMatches_80EBB78 calls its typed function battle_getSpecialActorSlotIfAiMatches directly (C values, no guest registers) */
static inline call_battle_getSpecialActorSlotIfAiMatches_80EBB78_result
call_battle_getSpecialActorSlotIfAiMatches_80EBB78(BattleObject *object) {
    AiMatchResult result = battle_getSpecialActorSlotIfAiMatches(object);
    return (call_battle_getSpecialActorSlotIfAiMatches_80EBB78_result){result.slot, result.version};
}

NaviIdResult resolve_navi_id_from_actor(BattleObject *battleObj);
/* generated wrapper: battle_getNaviIdFromActor calls its typed function resolve_navi_id_from_actor directly (C values, no guest registers) */
static inline u32 call_battle_getNaviIdFromActor(BattleObject *battleObj) {
    return resolve_navi_id_from_actor(battleObj).naviId;
}

AttackTierResult ai_attack_tier(BattleObject *battle_obj, AIAttackVars *attack_vars);
typedef struct {
    u32 value;
    u32 ai_index;
} call_aiAttack_lookupTierAttackValue_80EBB34_result;
/* generated wrapper: aiAttack_lookupTierAttackValue_80EBB34 calls its typed function ai_attack_tier directly (C values, no guest registers) */
static inline call_aiAttack_lookupTierAttackValue_80EBB34_result call_aiAttack_lookupTierAttackValue_80EBB34(
    BattleObject *battle_obj, AIAttackVars *attack_vars) {
    AttackTierResult result = ai_attack_tier(battle_obj, attack_vars);
    return (call_aiAttack_lookupTierAttackValue_80EBB34_result){result.value, result.ai_index};
}

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_battleAi_spawnTempAttackObjectStep_80EB862(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battleAi_spawnTempAttackObjectStep_80EB862(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void nullsub_12_body(void);
/* generated wrapper: nullsub_12 calls its typed function nullsub_12_body directly (C values, no guest registers) */
static inline void call_nullsub_12(void) {
    nullsub_12_body();
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleAi_spawnTempAttackObjectStep_80EB862(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

void run_name_id_hook(void);

illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);
typedef struct {
    u32 headerFlagsOrSlotMap;
    u32 zOrPoolEnd;
} call_spawnIllusionObject_80E33FA_result_battleAi_spawnTempAttackObjectStep_80EB862;
/* generated wrapper: spawnIllusionObject_80E33FA calls its typed function spawn_illusion_object directly (C values, no guest registers) */
static inline call_spawnIllusionObject_80E33FA_result_battleAi_spawnTempAttackObjectStep_80EB862
call_spawnIllusionObject_80E33FA_battleAi_spawnTempAttackObjectStep_80EB862(u32 x, u32 y, u32 z, u32 params,
                                                                            BattleObject *parent, u32 tint,
                                                                            u32 settings) {
    illusion_spawn_result result = spawn_illusion_object(x, y, z, params, parent, tint, settings);
    return (call_spawnIllusionObject_80E33FA_result_battleAi_spawnTempAttackObjectStep_80EB862){
        result.header_flags_or_slot_map, result.z_or_pool_end};
}

SpawnPos get_spawn_table_pos(u32 index);

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);

SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

enum {
    ATTACK_ANIMATION = 5,
    LAUNCH_SOUND = 0xB0,
    ALTERNATE_LAUNCH_SOUND = 0xCE,
    ALTERNATE_SOUND_VARIANT_FIRST = 5,
    ALTERNATE_SOUND_VARIANT_SECOND = 6,
    ALTERNATE_SOUND_VARIANT_THIRD = 0xB,
    TEMP_ATTACK_START_TIMER = 0x15,
    TEMP_ATTACK_ILLUSION_TIME = 0x10,
    TEMP_ATTACK_HIT_TIME = 0x0C,
    ATTACK_VARIANT_COUNT = 16,
    TIER_EXTRA_COLLISION = 0x0A,
    EXTRA_REGION_PARAMS = 0x705FF01,
    FIRST_NUMBERED_EFFECT_VARIANT = 0x0C,
    LAST_NUMBERED_EFFECT_VARIANT = 0x0F,
    HIT_EFFECT_Z = 16 << 16,
    ILLUSION_ANIMATION = 5,
    ILLUSION_PARAM_LOW_BYTE = 0xFF,
    ILLUSION_TINT = 0xFFE0,
    FIRST_ILLUSION_SETTINGS = 0x101001E,
    SECOND_ILLUSION_SETTINGS = 0x1E,
    /* halfword written over the hit element and the attack element */
    NEXT_HIT_ELEMENT_WITH_ILLUSIONS = 0x0C,
    NEXT_HIT_ELEMENT_NORMAL = 0x10
};

/* Per-tier 32-bit collision parameters (byte_80EBA18). */
static u32 tier_collision_params(u32 tier) {
    return byte_80EBA18[tier];
}

/* First frame of the attack: animation, sound, spawn the temp attack object,
 * start the step timer. Returns the step's leftover parameter. */
static u32 start_temp_attack(BattleObject *obj, AIAttackVars *vars, u32 spawnZ, u32 *leftoverValue) {
    call_object_setAnimation_battleAi_spawnTempAttackObjectStep_80EB862(ATTACK_ANIMATION, obj);
    call_battle_RunObjectActorEndHandler_8011450_result endHandler = call_battle_RunObjectActorEndHandler_8011450(obj);
    set_object_default_counter_time(obj);

    /* Some difficulty tiers use a different launch sound. */
    u32 tier = vars->AttackVariant;
    u32 sound = (tier == ALTERNATE_SOUND_VARIANT_FIRST || tier == ALTERNATE_SOUND_VARIANT_THIRD ||
                 tier == ALTERNATE_SOUND_VARIANT_SECOND)
                    ? ALTERNATE_LAUNCH_SOUND
                    : LAUNCH_SOUND;
    call_PlaySoundEffect_battleAi_spawnTempAttackObjectStep_80EB862(sound, endHandler.soundParam);

    /* Spawn parameter: (actorSlot << 16 | naviId) << 8 + tier attack value */
    call_battle_getSpecialActorSlotIfAiMatches_80EBB78_result slot =
        call_battle_getSpecialActorSlotIfAiMatches_80EBB78(obj);
    u32 spawnParam = slot.slot << 16;
    spawnParam += call_battle_getNaviIdFromActor(obj);
    spawnParam <<= 8;
    call_aiAttack_lookupTierAttackValue_80EBB34_result tierAttack =
        call_aiAttack_lookupTierAttackValue_80EBB34(obj, vars);
    spawnParam += tierAttack.value;
    /* the spawned object is stored in the attacker's related-object slot */
    spawn_temp_attack(tierAttack.ai_index, slot.version, spawnZ, spawnParam, obj, (u32 *)&obj->RelatedObject1Ptr,
                      tierAttack.value);

    call_object_setFlag1_battleAi_spawnTempAttackObjectStep_80EB862(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
    vars->StepTimer = TEMP_ATTACK_START_TIMER;

    /* Target panel computed for a (no-op) debug hook. */
    call_object_getFrontDirection_battleAi_spawnTempAttackObjectStep_80EB862(obj);
    *leftoverValue = obj->PanelY;
    u32 leftoverParam = tier_collision_params(vars->AttackVariant);
    call_nullsub_12();

    vars->StepInitialized = AI_STEP_INITIALIZED;
    return leftoverParam;
}

/* Spawn the two illusion afterimages of the attacker. Returns the step's leftover parameter. */
static u32 spawn_attack_illusions(BattleObject *attacker, AIAttackVars *vars, u32 *leftoverValue) {
    u32 flip = call_object_getFlip_battleAi_spawnTempAttackObjectStep_80EB862(attacker);
    run_name_id_hook();
    u32 param = (((flip << 8) + ILLUSION_ANIMATION) << 16) + ILLUSION_PARAM_LOW_BYTE;
    call_spawnIllusionObject_80E33FA_battleAi_spawnTempAttackObjectStep_80EB862(
        attacker->XCoord, attacker->YCoord, attacker->ZCoord, param, attacker, ILLUSION_TINT, FIRST_ILLUSION_SETTINGS);

    flip = call_object_getFlip_battleAi_spawnTempAttackObjectStep_80EB862(attacker);
    param = flip << 8;
    param += call_battle_getNaviIdFromActor(attacker);
    param <<= 8;
    call_aiAttack_lookupTierAttackValue_80EBB34_result tierAttack =
        call_aiAttack_lookupTierAttackValue_80EBB34(attacker, vars);
    SpawnPos spawnPos = get_spawn_table_pos(tierAttack.value);
    param = ((param + spawnPos.y) << 8) + spawnPos.x;
    call_spawnIllusionObject_80E33FA_result_battleAi_spawnTempAttackObjectStep_80EB862 illusion =
        call_spawnIllusionObject_80E33FA_battleAi_spawnTempAttackObjectStep_80EB862(
            attacker->XCoord, attacker->YCoord, attacker->ZCoord, param, attacker, ILLUSION_TINT,
            SECOND_ILLUSION_SETTINGS);
    *leftoverValue = illusion.headerFlagsOrSlotMap;
    return illusion.zOrPoolEnd;
}

/* Hit frame: spawn the damage region(s) in front of the attacker and the hit effect.
 * The leftover value is the one the effect spawn leaves, so it is not set here.
 * Returns the step's leftover parameter. */
static u32 spawn_attack_hit(BattleObject *obj, AIAttackVars *attackVars, u32 *leftoverValue) {
    u32 tier = attackVars->AttackVariant;
    /* the region colour table follows the collision parameter table in ROM */
    u32 regionColors = byte_80EBA18[ATTACK_VARIANT_COUNT + tier];

    u32 panelX = call_object_getFrontDirection_battleAi_spawnTempAttackObjectStep_80EB862(obj) + obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 tierIdx = attackVars->AttackVariant;
    u32 params = tier_collision_params(tierIdx);
    u32 element = attackVars->HitElementFlags;
    /* the base damage is read as a full word, together with the halfword after it */
    u32 damage = *(u32 *)&attackVars->Damage + attackVars->AttackBoost;

    spawn_collision_region_impl(panelX, panelY, element, 0, params, obj, damage, regionColors);

    /* One tier gets a second, differently shaped region. */
    if (attackVars->AttackVariant == TIER_EXTRA_COLLISION) {
        spawn_collision_region_impl(panelX, panelY, attackVars->HitElementFlags, 0, EXTRA_REGION_PARAMS, obj, damage,
                                    regionColors);
    }

    /* Hit effect: flip << 8 | effect id, plus a number for the numbered variants */
    u32 flip = call_object_getFlip_battleAi_spawnTempAttackObjectStep_80EB862(obj);
    u32 effect = (flip << 8) + byte_80EBAD8[tierIdx];
    if (tierIdx >= FIRST_NUMBERED_EFFECT_VARIANT && tierIdx <= LAST_NUMBERED_EFFECT_VARIANT) {
        effect |= (tierIdx - (FIRST_NUMBERED_EFFECT_VARIANT - 1)) << 16;
    }

    PanelPos_object_getCoordinatesForPanels screenPos = panel_to_screen_coords(panelX, panelY);
    *leftoverValue = spawn_effect_object_0_report(screenPos.x, screenPos.y, HIT_EFFECT_Z, effect).list_head_or_slot_map;
    return HIT_EFFECT_Z;
}

/* One frame of the attack step. leftoverValue is only written on the paths where this
 * step produces it; the return value is the leftover parameter. */
u32 temp_attack_step(BattleObject *obj, AIAttackVars *attackVars, u32 *leftoverValue, u32 prevParam) {
    u32 leftoverParam = prevParam;

    if (attackVars->StepInitialized == 0) {
        leftoverParam = start_temp_attack(obj, attackVars, prevParam, leftoverValue);
    }

    if (attackVars->StepTimer == TEMP_ATTACK_ILLUSION_TIME && attackVars->AttackBoost2 != 0) {
        leftoverParam = spawn_attack_illusions(obj, attackVars, leftoverValue);
    }

    if (attackVars->StepTimer == TEMP_ATTACK_HIT_TIME) {
        leftoverParam = spawn_attack_hit(obj, attackVars, leftoverValue);
    }

    /* Count down the step timer; when it runs out, finish one charge cycle. */
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer >= 0) {
        return leftoverParam;
    }

    s32 cycles = attackVars->ChargeCycles - 1;
    attackVars->ChargeCycles = cycles;
    if (cycles > 0) {
        /* More cycles left: drop the temp object and restart the attack. */
        obj->RelatedObject1Ptr = NULL;
        AIData *aiData = obj->AIDataPtr;
        aiData->TempAttackObjectPtr = NULL;
        attackVars->StepInitialized = 0;
        *leftoverValue = (uintptr_t)aiData;
    } else {
        u32 boost2 = attackVars->AttackBoost2;
        /* one halfword store: sets the hit element and clears the step-initialized flag */
        *(u16 *)&attackVars->AttackStep = boost2 != 0 ? NEXT_HIT_ELEMENT_WITH_ILLUSIONS : NEXT_HIT_ELEMENT_NORMAL;
        *leftoverValue = boost2;
    }
    return leftoverParam;
}

/* battleAi_spawnTempAttackObjectStep_80EB862(r5 = object, r7 = AI attack vars) -> r1, r3, r5
 * The original pushes/pops r4, r6, r7, r8 and keeps r5, so they are restored after the callees. */
Next battleAi_spawnTempAttackObjectStep_80EB862(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8;
    R3 = temp_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1, R3);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8;
    RETURN_TO_CALLER();
}

/* ── battle_getNaviIdFromActor ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

enum {
    ACTOR_TYPE_INDEXED_NAVI = 1, /* actor type whose AI index is the navi id */
    INDEXED_NAVI_COUNT = 0xD,    /* AI indices below this are valid navi ids for that type */

    AI_INDEX_REMAPPED = 0x13, /* player-type AI index that uses another navi id */
    NAVI_ID_FOR_REMAPPED_INDEX = 0xE,

    NAVI_STAT_FORM_battle_getNaviIdFromActor = 0x2C, /* navi stats byte: the side's current form */
    BATTLE_NAVI_STATS_ADDRESS = 0x203CE00,           /* start of the battle navi stats, left by the stats lookup */

    FORM_FIRST_BEAST = 0xB, /* forms below this are not beast forms */
    FORM_BEAST_OUT_FALZAR = 0xC,
    FORM_LAST_GREGAR_CROSS_BEAST = 0x11,
    FORM_BEAST_OVER_GREGAR = 0x17,

    NAVI_ID_BEAST_GREGAR = 0xC,
    NAVI_ID_BEAST_FALZAR = 0xD
};

/* Maps the form of the object's side to a navi id.
 * Forms that are not beast forms give no navi (0). */
static u32 navi_id_for_form(u8 form) {
    if (form < FORM_FIRST_BEAST) {
        return 0;
    }
    if (form == FORM_BEAST_OUT_FALZAR) {
        return NAVI_ID_BEAST_FALZAR;
    }
    if (form == FORM_BEAST_OVER_GREGAR || form <= FORM_LAST_GREGAR_CROSS_BEAST) {
        return NAVI_ID_BEAST_GREGAR;
    }
    return NAVI_ID_BEAST_FALZAR;
}

/* Works out which navi a battle object should use, from its AI data.
 * Actor type 1 uses the AI index directly when it is below 13.
 * Actor type 2 uses the AI index (0x13 maps to 0xE), except index 0,
 * which is resolved from the form in the side's navi stats. Any other
 * actor type gives no navi.
 * The second result is the AI index (after remapping), or the battle navi
 * stats address when the stats were looked up. */
NaviIdResult resolve_navi_id_from_actor(BattleObject *battleObj) {
    AIData *aiData = battleObj->AIDataPtr;
    u32 actorType = aiData->ActorType;
    u32 aiIndex = aiData->AIIndex;
    u32 naviId = 0;
    u32 secondResult = aiIndex;

    if (actorType == ACTOR_TYPE_INDEXED_NAVI) {
        if (aiIndex < INDEXED_NAVI_COUNT) {
            naviId = aiIndex;
        }
    } else if (actorType == ACTOR_TYPE_PLAYER) {
        if (aiIndex == 0) {
            u8 form = get_alliance_navi_stats_byte(battleObj, NAVI_STAT_FORM_battle_getNaviIdFromActor);

            secondResult = BATTLE_NAVI_STATS_ADDRESS;
            naviId = navi_id_for_form(form);
        } else {
            if (aiIndex == AI_INDEX_REMAPPED) {
                secondResult = NAVI_ID_FOR_REMAPPED_INDEX;
            }
            naviId = secondResult;
        }
    }

    return (NaviIdResult){naviId, secondResult};
}

/* battle_getNaviIdFromActor: 080EBAE8-080EBB34 THUMB, bn6f asm31.s:117088
 * inputs: r5 (battle object); outputs: r0 (navi id), r1; r4 and r7 are restored by the original. */
Next battle_getNaviIdFromActor(void) {
    NaviIdResult res = resolve_navi_id_from_actor(G(BattleObject, R5));
    R0 = res.naviId;
    R1 = res.ai_index_or_stats_address;
    RETURN_TO_CALLER();
}

/* ── aiAttack_lookupTierAttackValue_80EBB34 ── */
/* Result of ai_attack_tier: the attack value from the tier table (r0) and the
 * AI index read from the AI data (r1). */

/* Looks up the attack value for the AI's difficulty tier in the table at
 * byte_80EBB64. Every branch on the actor type and AI index in the original
 * ends at the same return, so those checks cannot change the result. Their
 * loads have no side effects and are dropped; only the AI index is still
 * read, because the caller receives it in r1. */
AttackTierResult ai_attack_tier(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    AttackTierResult res;
    u8 tier = attack_vars->AttackVariant;
    AIData *ai_data = battle_obj->AIDataPtr;

    res.ai_index = ai_data->AIIndex;
    res.value = byte_80EBB64[tier];
    return res;
}

/* aiAttack_lookupTierAttackValue_80EBB34(r5 = battle object, r7 = AI attack vars) -> r0 = attack value, r1 = AI index.
 * r4 and r7 are restored by the original's pop, so they are not written here. */
Next aiAttack_lookupTierAttackValue_80EBB34(void) {
    AttackTierResult res = ai_attack_tier(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.value;
    R1 = res.ai_index;
    RETURN_TO_CALLER();
}

/* ── battle_getSpecialActorSlotIfAiMatches_80EBB78 ── */
enum { SPECIAL_ACTOR_TYPE = 1, SPECIAL_ACTOR_AI_INDEX = 0x12, SPECIAL_ACTOR_AI_VERSION = 4, SPECIAL_ACTOR_SLOT = 0xC };

/* Return the special actor's slot on a match and the AI version in all cases. */
AiMatchResult battle_getSpecialActorSlotIfAiMatches(BattleObject *object) {
    AIData *aiData = object->AIDataPtr;
    u32 actorType = aiData->ActorType;
    u32 aiIndex = aiData->AIIndex;
    u32 version = aiData->Version_16;
    AiMatchResult result;

    result.version = version;
    result.slot = 0;
    if (actorType == SPECIAL_ACTOR_TYPE && aiIndex == SPECIAL_ACTOR_AI_INDEX && version == SPECIAL_ACTOR_AI_VERSION) {
        result.slot = SPECIAL_ACTOR_SLOT;
    }

    return result;
}

Next battle_getSpecialActorSlotIfAiMatches_80EBB78(void) {
    AiMatchResult match = battle_getSpecialActorSlotIfAiMatches(G(BattleObject, R5));
    R0 = match.slot;
    R2 = match.version;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepOntoPanel ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
void refresh_sprite_and_arm(BattleObject *object);
ArmRefreshResult refresh_tracked_arm_pos(BattleObject *object, u32 r1_in);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);

enum {
    NAVI_STAT_FORM = 0x2C,               /* NaviStats byte: the side's current form */
    BATTLE_NAVI_STATS_ADDR = 0x0203CE00, /* battle NaviStats table, left behind by the stat lookup */
    BEAST_FORM_FIRST = 0x0B,
    BEAST_FORM_LAST = 0x18,
    FRAME_FLAG_IMPACT = 0x80, /* animation frame flag: the step happens now */
    AI_PARAM_TURN_AROUND = 1
};

/* What the step leaves for its caller, plus the frame's sprite data when that was the last thing read. */

/* Arm the attack step; the values left by the callees stay as they are. */
static AttackStepOutcome_ai_attackStepOntoPanel finish_hit_element(AIAttackVars *attackVars) {
    AttackStepOutcome_ai_attackStepOntoPanel outcome;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    outcome.step.keepR1Mask = -1;
    outcome.step.r1Value = 0;
    outcome.keepSpriteMask = -1;
    outcome.frameSprite = NULL;
    return outcome;
}

/* Beast forms only set the attack step. Otherwise, on the impact frame, the object turns (when the
 * AI param asks for it), steps onto its future panel and sets the attack step. */
AttackStepOutcome_ai_attackStepOntoPanel run_attack_step_ai_attackStepOntoPanel(BattleObject *object,
                                                                                AIAttackVars *attackVars,
                                                                                CollisionPanelsResult *panels) {
    u8 form = get_alliance_navi_stats_byte(object, NAVI_STAT_FORM);

    if (form >= BEAST_FORM_FIRST && form <= BEAST_FORM_LAST) {
        AttackStepOutcome_ai_attackStepOntoPanel outcome = finish_hit_element(attackVars);
        outcome.step.keepR1Mask = 0;
        outcome.step.r1Value = BATTLE_NAVI_STATS_ADDR;
        return outcome;
    }

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
    if ((frame.attr_flags & FRAME_FLAG_IMPACT) == 0) {
        /* Not the impact frame yet: nothing moves. */
        AttackStepOutcome_ai_attackStepOntoPanel outcome;
        outcome.step.keepR1Mask = 0;
        outcome.step.r1Value = FRAME_FLAG_IMPACT;
        outcome.keepSpriteMask = 0;
        outcome.frameSprite = frame.sprite;
        return outcome;
    }

    /* Turn the object around and refresh its sprite and arm. */
    if (attackVars->AiAttackParamWord == AI_PARAM_TURN_AROUND) {
        object->DirectionFlip ^= 1;
        refresh_sprite_and_arm(object);
        refresh_tracked_arm_pos(object, frame.anim_index);
    }

    /* Step onto the future panel. */
    u8 panelX = object->FuturePanelX;
    u8 panelY = object->FuturePanelY;
    object->PanelX = panelX;
    object->PanelY = panelY;
    remove_panel_reserve(panelX, panelY, (uintptr_t)object);
    *panels = update_collision_panels_object_updateCollisionPanels(object);
    set_coordinates_from_panels(object);
    AttackStepOutcome_ai_attackStepOntoPanel outcome = finish_hit_element(attackVars);
    outcome.step.keepR1Mask = 0;
    outcome.step.r1Value = object->YCoord;
    return outcome;
}

/* ai_attackStepOntoPanel: r5 = battle object, r7 = AI attack vars. */
Next ai_attackStepOntoPanel(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 savedR4 = R4, savedR6 = R6, returnAddr = LR;
    AttackStepOutcome_ai_attackStepOntoPanel res =
        run_attack_step_ai_attackStepOntoPanel(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = savedR4, R6 = savedR6;
    LR = returnAddr;
    R1 = (R1 & res.step.keepR1Mask) | (res.step.r1Value & ~res.step.keepR1Mask);
    R3 = (R3 & res.keepSpriteMask) | (u32)(uintptr_t)res.frameSprite;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitForObject ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    ATTACK_WAIT_CLEARED_OBJECT_FLAG = 0x40 /* object flag cleared when the wait starts */
};

/* What one run of the wait step leaves behind. */

/* Counts down the attack's step timer. When it runs out, detaches the attack object and
 * leaves the attack state. */
AttackWaitStep attack_wait_step(BattleObject *object, AIAttackVars *attack_vars, u32 ai_or_collision_data,
                                u32 ai_data_address) {
    if (attack_vars->StepInitialized == 0) {
        /* First call of this attack: clear the object flag, arm the timer, advance the element. */
        ai_or_collision_data = clear_object_flags(ATTACK_WAIT_CLEARED_OBJECT_FLAG, object).collision_data;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    u32 timer_before = attack_vars->StepTimer;
    u32 timer_after = timer_before - 1;
    attack_vars->StepTimer = timer_after;

    if (timer_before != 0) {
        /* Timer still running: the subtraction did not borrow. */
        return (AttackWaitStep){timer_after, true, ai_or_collision_data, ai_data_address};
    }

    /* Timer expired: clear the object's links to the attack and leave the attack state. */
    object->RelatedObject1Ptr = NULL;
    object->AIDataPtr->TempAttackObjectPtr = NULL;
    ExitAttackResult exit = exit_attack_state_object_exitAttackState(object);
    return (AttackWaitStep){0, exit.carry != 0, exit.ai_or_collision_data,
                            (ai_data_address & exit.keep_mask) | exit.ai_data};
}

/* Result of ai_attackWaitForObject's typed body. */
AttackWaitResult_ai_attackWaitForObject attack_wait_for_object(BattleObject *object, AIAttackVars *attack_vars) {
    AttackWaitStep step = attack_wait_step(object, attack_vars, 0, 0);
    return (AttackWaitResult_ai_attackWaitForObject){
        step.value,
        .nz_operand = step.value != 0,
        .cmp_a = step.carry,
        .cmp_b = !step.carry,
    };
}

/* Entered at the shared epilogue: the body has nothing left to do here, only the pop. */
static void resume_at_wait_epilogue(void) {
    /* No work: the caller's return address is popped by the adapter. */
}

Next ai_attackWaitForObject(void) {
    AttackWaitStep step = attack_wait_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = step.ai_or_collision_data;
    R3 = step.ai_data;
    RETURN_TO_CALLER();
}

Next locret_80EBC0C(void) {
    resume_at_wait_epilogue();
    RETURN_POP_FRAME(0);
}

/* ── aiAttack_dispatchStateHandler_80EBC0E ── */
/* aiAttack_dispatchStateHandler_80EBC0E: run the state handler for this attack's
 * attack step. The handler is picked from a two-entry jump table by the hit
 * element byte, which is a byte offset into the table. */

void charge_then_fire_step(BattleObject *obj, AIAttackVars *vars, u32 incomingSoundArg, u32 *last_value,
                           u32 *last_address);
WindupTickResult windup_tick(u32 r1, u32 r3, BattleObject *battleObject, AIAttackVars *attackVars);

enum { HANDLER_CHARGE_THEN_FIRE = 0, HANDLER_WINDUP_TICK = 4 };

/* Look up the handler for this attack's attack step and run it. The handler's address and the
 * incoming battle value live in the two slots: the handler that runs may
 * replace them, so they are updated in place. */
static void dispatch_attack_state(BattleObject *obj, AIAttackVars *attackVars, u32 incomingSoundArg, u32 *handlerSlot,
                                  u32 *battleSlot) {
    u8 hitElement = attackVars->AttackStep;
    u32 handler = off_80EBC20[hitElement / sizeof(*off_80EBC20)];

    *handlerSlot = handler;
    switch (hitElement) {
    case HANDLER_CHARGE_THEN_FIRE:
        charge_then_fire_step(obj, attackVars, incomingSoundArg, handlerSlot, battleSlot);
        break;
    case HANDLER_WINDUP_TICK: {
        WindupTickResult tick = windup_tick(handler, *battleSlot, obj, attackVars);
        *handlerSlot = tick.name_id;
        *battleSlot = tick.ai_data_value;
        break;
    }
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* aiAttack_dispatchStateHandler_80EBC0E(r7 = attack vars) */
Next aiAttack_dispatchStateHandler_80EBC0E(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    dispatch_attack_state(G(BattleObject, R5), G(AIAttackVars, R7), R2, &R1, &R3);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleAi_chargeThenFireAttackStep_80EBC28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ai_index_flag(BattleObject *battle_object);
/* generated wrapper: battle_getAiIndexFlag_80EBD68 calls its typed function get_ai_index_flag directly (C values, no guest registers) */
static inline u32 call_battle_getAiIndexFlag_80EBD68(BattleObject *battle_object) {
    return get_ai_index_flag(battle_object);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleAi_chargeThenFireAttackStep_80EBC28(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

void run_name_id_hook(void);
/* generated wrapper: battleObject_runEmptyNameHook_800F2AA calls its typed function run_name_id_hook directly (C values, no guest registers) */
static inline void call_battleObject_runEmptyNameHook_800F2AA_battleAi_chargeThenFireAttackStep_80EBC28(void) {
    run_name_id_hook();
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleAi_chargeThenFireAttackStep_80EBC28(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
SpawnPos get_spawn_table_pos(u32 index);
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
illusion_spawn_result spawn_illusion_object(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 extra0,
                                            u32 extra1);
FrontDirection front_direction_of(BattleObject *obj);
SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE spawn_and_init_type3(u32 panel_x, u32 panel_y, u32 element,
                                                                            u32 spawn_z, u32 spawn_params,
                                                                            BattleObject *related_object,
                                                                            u32 damage_counter_disabler);

enum {
    CHARGE_ANIMATION = 8,
    CHARGE_FLASH_TIME = 8,
    FIRE_TIME = 0xF,
    STEP_END_TIME = 0x1D,
    CHARGE_FLASH_MIN_TIER = 4,
    FIRE_SOUND = 0xAE,

    FLASH_SPRITE = 0x8318,
    FLASH_PARAMS_ARM = 0x1E,
    FLASH_PARAMS_BODY = 0x101001E,
    ARM_FLASH_POSE = 7,
    BODY_FLASH_ANIMATION = 8,
    BODY_FLASH_LOW_BYTE = 0xFF,

    ATTACK_SPAWN_HEIGHT = 0x18 << 16
};

/* What the last spawn or flag update of the tick produced. */
typedef struct {
    u32 flagsOrInitResult;
    u32 poolEndOrElement;
} ChargeFireResult;

/* First tick: start the charge pose and spawn the temporary attack object. */
static void start_charge(BattleObject *obj, AIAttackVars *vars, ChargeFireResult *result) {
    set_object_animation_object_setAnimation(obj, CHARGE_ANIMATION);
    CounterResult counter = reset_counter_time(obj, result->poolEndOrElement);
    vars->StepTimer = 0;

    u32 aiFlag = call_battle_getAiIndexFlag_80EBD68(obj) << 8;
    u32 tier = vars->AttackVariant;
    u32 spawnParam = byte_80EBD2C[tier] + aiFlag;
    u32 poolEnd = counter.collision_address;
    /* the spawned object's pointer is stored in the user's related-object slot */
    spawn_linked_temp_attack(tier, A_byte_80EBD2C, counter.collision_address, spawnParam, obj,
                             (u32 *)&obj->RelatedObject1Ptr, aiFlag, &poolEnd);

    SetFlagResult flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
    vars->StepInitialized = AI_STEP_INITIALIZED;

    result->flagsOrInitResult = (uintptr_t)flagged.collisionData;
    result->poolEndOrElement = poolEnd;
}

/* High-tier AIs show two flash effects while charging: one at the arm and one
 * on the body. Returns what the body flash spawn produced. */
static illusion_spawn_result spawn_charge_flashes(BattleObject *obj, const AIAttackVars *vars) {
    /* arm flash: packed flip and spawn-table position */
    u32 flip = call_object_getFlip_battleAi_chargeThenFireAttackStep_80EBC28(obj);
    u32 tier = vars->AttackVariant;
    SpawnPos tablePos = get_spawn_table_pos(byte_80EBD2C[tier]);
    u32 armParam = (((flip << 16) + tablePos.y) << 8) + tablePos.x;

    ArmPosition_getBattleArmPositionMaybe_8018810 arm =
        get_battle_arm_position(obj->NameID, ARM_FLASH_POSE, obj->Alliance, obj->DirectionFlip);
    u32 x = obj->XCoord + (arm.x << 16);
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord + (arm.y << 16);
    spawn_illusion_object(x, y, z, armParam, obj, FLASH_SPRITE, FLASH_PARAMS_ARM);

    /* body flash */
    flip = call_object_getFlip_battleAi_chargeThenFireAttackStep_80EBC28(obj);
    call_battleObject_runEmptyNameHook_800F2AA_battleAi_chargeThenFireAttackStep_80EBC28();
    u32 bodyParam = (((flip << 8) + BODY_FLASH_ANIMATION) << 16) + BODY_FLASH_LOW_BYTE;
    return spawn_illusion_object(obj->XCoord, obj->YCoord, obj->ZCoord, bodyParam, obj, FLASH_SPRITE,
                                 FLASH_PARAMS_BODY);
}

/* Play the firing sound and spawn the attack on the panel in front of the user. */
static void fire_attack(BattleObject *obj, const AIAttackVars *vars, u32 soundArg, ChargeFireResult *result) {
    call_PlaySoundEffect_battleAi_chargeThenFireAttackStep_80EBC28(FIRE_SOUND, soundArg);

    u32 panelX = front_direction_of(obj).facing_multiplier + obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 tier = vars->AttackVariant;
    u32 attackType = byte_80EBD34[tier];
    u32 boost = vars->AttackBoost;
    /* the damage word spans both the base and the extra damage halves */
    u32 damage = (vars->Damage | (vars->ExtraDamage << 16)) + boost;
    SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE attack =
        spawn_and_init_type3(panelX, panelY, boost, ATTACK_SPAWN_HEIGHT, attackType, obj, damage);

    result->flagsOrInitResult = attack.init_result;
    result->poolEndOrElement = boost;
}

/* One tick of the "charge, then fire" attack step. */
static ChargeFireResult run_charge_then_fire_step(BattleObject *obj, AIAttackVars *vars, u32 incomingSoundArg,
                                                  u32 incomingFlags, u32 incomingPoolEnd) {
    ChargeFireResult result = {incomingFlags, incomingPoolEnd};

    if (vars->StepInitialized == 0) {
        start_charge(obj, vars, &result);
        return result;
    }

    u32 soundArg = incomingSoundArg;
    if (vars->StepTimer == CHARGE_FLASH_TIME && vars->AttackVariant >= CHARGE_FLASH_MIN_TIER) {
        illusion_spawn_result flash = spawn_charge_flashes(obj, vars);
        result.flagsOrInitResult = flash.header_flags_or_slot_map;
        result.poolEndOrElement = flash.z_or_pool_end;
        soundArg = flash.pause_flag_or_slot_mask;
    }

    if (vars->StepTimer == FIRE_TIME) {
        fire_attack(obj, vars, soundArg, &result);
    }

    u32 timer = vars->StepTimer + 1;
    vars->StepTimer = timer;
    if (timer == STEP_END_TIME) {
        /* move on to step 4 and clear the phase (one halfword in the original) */
        vars->AttackStep = AI_ATTACK_STEP_START;
        vars->StepInitialized = 0;
    }
    return result;
}

/* One tick of the "charge, then fire" attack step. last_value and last_address receive what the
 * last spawn or flag update of the tick produced. */
void charge_then_fire_step(BattleObject *obj, AIAttackVars *vars, u32 incomingSoundArg, u32 *last_value,
                           u32 *last_address) {
    ChargeFireResult result = run_charge_then_fire_step(obj, vars, incomingSoundArg, *last_value, *last_address);
    *last_value = result.flagsOrInitResult;
    *last_address = result.poolEndOrElement;
}

/* battleAi_chargeThenFireAttackStep_80EBC28(r5 = battle object, r7 = AI attack vars)
 * r4, r6 and r7 are preserved for the caller. */
Next battleAi_chargeThenFireAttackStep_80EBC28(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    charge_then_fire_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, &R1, &R3);
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_windupTick_80EBD3C ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* aiAttack_windupTick: one tick of an AI attack's windup.
 * On the first tick (StepInitialized == 0), clear the temp attack object links,
 * play the windup animation, and arm the windup timer and attack element.
 * Each tick then counts the timer down; when it goes negative, the attack
 * state is exited. The two leftover values are returned unchanged unless a
 * callee sets them. */

enum {
    WINDUP_ANIMATION = 7,
    WINDUP_TIMER_START = 3,
};

WindupTickResult windup_tick(u32 name_id, u32 ai_data_value, BattleObject *battleObject, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        /* First tick: clear the attack object links and start the animation. */
        battleObject->RelatedObject1Ptr = NULL;
        AIData *aiData = battleObject->AIDataPtr;
        aiData->TempAttackObjectPtr = NULL;
        name_id = set_object_animation_object_setAnimation(battleObject, WINDUP_ANIMATION).nameId;
        attackVars->StepTimer = WINDUP_TIMER_START;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the timer down. Exit when the result is negative (timer was 0). */
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer < 0) {
        /* The exit result's first word is the leftover value that replaces the name id. */
        ExitAttackResult exited = exit_attack_state_object_exitAttackState(battleObject);
        name_id = exited.ai_or_collision_data;
        ai_data_value = (ai_data_value & exited.keep_mask) | exited.ai_data;
    }
    return (WindupTickResult){name_id, ai_data_value};
}

/* aiAttack_windupTick_80EBD3C(r5 = battle object, r6, r7 = attack vars) -> r1 r3 */
Next aiAttack_windupTick_80EBD3C(void) {
    WindupTickResult res = windup_tick(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = res.name_id;
    R3 = res.ai_data_value;
    RETURN_TO_CALLER();
}

/* ── battle_getAiIndexFlag_80EBD68 ── */
/* Returns the AI index flag for a battle object: 0 unless its AI data has
 * ActorType 2, in which case it is the byte from the flag table indexed by
 * the AI index. */
u32 get_ai_index_flag(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u8 actor_type = ai_data->ActorType;

    if (actor_type != ACTOR_TYPE_PLAYER) {
        return 0;
    }

    u8 ai_index = ai_data->AIIndex;
    return off_80EBD80[ai_index];
}

/* battle_getAiIndexFlag_80EBD68(r5 = battle object) -> r0 */
Next battle_getAiIndexFlag_80EBD68(void) {
    R0 = get_ai_index_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_runChipAttackState ── */
SpawnResult spawn_battle_object_sub_80E07E0(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                            BattleObject *related, u32 damage, u32 chip_data);
SpawnChipResult spawn_chip_attack_object_battle_spawnChipAttackObjectKind5D(u32 panelX, u32 panelY, u32 element,
                                                                            u32 spawnZ, u32 spawnParams,
                                                                            BattleObject *relatedObj,
                                                                            u32 damageAndCounterDisabler,
                                                                            u32 chipIdAndZ16Save);
u32 sub_80E2F24_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
BattleObject *spawn_child_effect_80E2566(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                         BattleObject *parent, u32 damage, u32 chipId);
BattleObject *spawn_linked_object_sub_80E3B50(BattleObject *parent, u32 element, u32 x, u32 z, u32 params, u32 damage,
                                              u32 chip_id);
BattleObject *spawn_chip_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                       BattleObject *parent, u32 damage, u32 chipId);
BattleObject *spawn_panel_object_sub_80E46B6(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *related, u32 damage, u32 chipId);
BattleObject *spawn_panel_linked_effect(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                        BattleObject *parent, u32 damage, u32 chipId);
BattleObject *spawn_chip_object_battle_spawnChipObject(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                       BattleObject *relatedObj, u32 damageAndDisabler, u32 chipIdAndZ);
BattleObject *spawn_obj74_from_related(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                       BattleObject *related, u32 damage, u32 chipId);
SpawnedChild spawn_child_object_battle_spawnType4Object27WithParent_80E3242(u32 panelX, u32 panelY, u32 element,
                                                                            u32 spawnArg3, u32 spawnArg4,
                                                                            BattleObject *parent, u32 damage,
                                                                            u32 chipId);
BattleObject *spawn_child_object_sub_80E349E(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                             BattleObject *parent, u32 damage, u32 chip_id);
BattleObject *spawn_child_object_sub_80E59C6(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *parent, u32 damage, u32 chipId);
SpawnChildResult_sub_80E5F78 spawn_child_object_sub_80E5F78(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *parent, u32 damage,
                                                            u32 chipId);
BattleObject *spawn_linked_panel_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                        BattleObject *related, u32 damageWord, u32 chipIdWord);
BattleObject *spawn_chip_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                                u32 damage, u32 chipId);
BattleObject *spawn_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                  BattleObject *parent, u32 damage, u32 chipId);
BattleObject *spawn_child_object_33(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damage, u32 chipId);
BattleObject *spawn_type5f_object(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *related,
                                  u32 damage_and_disabler, u32 chip_id_and_z_save);
BattleObject *spawn_child_attack_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                        u32 damage, u32 chipId);
BattleObject *spawn_battle_trap(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                                u32 damage, u32 chipId);
LinkedCopySpawn spawn_linked_copy_battle_spawnType4LinkedCopy_80E7008(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                                      u32 spawnParams, BattleObject *parent, u32 damage,
                                                                      u32 chipId);
BattleObject *spawn_type4_for_parent(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                     u32 damage, u32 chipId);
SpawnObject59Result spawn_object59(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                   BattleObject *parent, u32 damage, u32 chipId);
SpawnObj5bResult spawn_obj5b_with_chip_fields(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                              BattleObject *owner, u32 damage, u32 chipId);
BattleObject *spawn_attached_object_battle_spawnType4Object1COnPanel_80E24B8(u32 panelX, u32 panelY, u32 element,
                                                                             BattleObject *parent, u32 damage,
                                                                             u32 chipId, u32 spawnX, u32 spawnY,
                                                                             u32 spawnZ, u32 spawnParams);
BattleObject *spawn_attached_object_sub_80E49A2(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                BattleObject *parent, u32 damage, u32 chipId);
BattleObject *init_type50_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                 BattleObject *related_obj, u32 damage_word, u32 chip_id_word);
BattleObject *spawn_panel_linked_child_battleObject_spawnPanelLinkedChild_80E7CA8(u32 panelX, u32 panelY, u32 element,
                                                                                  u32 spawnZ, u32 spawnParams,
                                                                                  BattleObject *parent, u32 damage,
                                                                                  u32 chipId);
SpawnedBattleChip spawn_battle_chip(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                    u32 damage, u32 chipId);
BattleObject *spawn_dbl_hero_setup(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                   BattleObject *related, u32 damage_counter_disabler, u32 chip_id_and_z_save);
u32 sub_80E81B4_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
BattleObject *spawn_type76_with_fields(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                       BattleObject *parent, u32 damage, u32 chipId);
u32 spawnSunMoonObject_80E8ADC_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
BattleObject *spawn_and_link_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                    BattleObject *parent, u32 damage_word, u32 chip_id_word);
BattleObject *spawn_type4_attack(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                                 u32 damage, u32 chipId);
SpawnChildResult_sub_80E979C spawn_child_object_sub_80E979C(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *parent, u32 damage,
                                                            u32 chipId);
u32 spawn_objectKind7eFromSource_typed(u32 panelx, u32 panely, u32 element, u32 a3, u32 th_spawn_wrapper,
                                       u32 source_battle_object, u32 damage_stamina_disabler, u32 chip_id);
u32 sub_80E2F24_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
u32 sub_80E81B4_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
u32 spawnSunMoonObject_80E8ADC_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
u32 byte_203CF00_entry_offset(u32 index);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum { FIRST_NAVI_CHIP_ID = 0x170 /* chips from this one on queue their object as kind 1 */ };

/* Indexes into off_802CCB4 (the ROM words, in order: battleObject_spawnChildInheritingPanel_80E07E0, battle_spawnChipAttackObjectKind5D, battle_spawnType4Obj23WithPanelAndElement_80E2F24, battleObject_spawnType4Id1DOnPanel_80E2566, battle_spawnType4Obj2FLinked_80E3B50, battle_spawnChipAttackObjectKind20, battle_spawnType4_0x37Object_80E46B6, battleObject_spawnPanelLinkedEffect_80E7464, battle_spawnChipObject, battle_spawnObj74InitFromRelated, battle_spawnType4Object27WithParent_80E3242, battleObject_spawnPanelChildObject_80E349E, battleObject_spawnType4Index45Child_80E59C6, battleObject_spawnLinkedPanelChild_80E5F78, battle_spawnType4Object52OnPanel_80E67E6, object_spawnChipObject, battleObject_spawnType4Id34_80E4288, battle_spawnType4Object33FromParent_80E4164, battle_spawnType5FObject, battleObject_spawnChildAttack_80E7600, spawnBattleTrapMaybe_80E353E, battle_spawnType4LinkedCopy_80E7008, battle_spawnType4Init, battle_spawnObject59, battle_spawnObj5bWithChipFields, battle_spawnType4Object1COnPanel_80E24B8, battle_spawnType4Obj3BAtPanel_80E49A2, object_spawnType50Init, battleObject_spawnPanelLinkedChild_80E7CA8, object_spawnBattleChip, spawnDblHeroSetupObject_80E8058, battle_spawnType4Object6CAtPanel_80E81B4, object_spawnType76WithFields, spawnSunMoonObject_80E8ADC, none, none, battle_spawnType4Object7CFromParent_80E91B8, battle_spawnType4Obj7F_80E943E, battle_spawnType4Obj84_80E979C, none, none, spawn_objectKind7eFromSource) */
enum {
    CHIP_ROUTINE_SPAWN_CHILD_INHERITING_PANEL = 0x0,
    CHIP_ROUTINE_SPAWN_CHIP_ATTACK_OBJECT_KIND5_D = 0x1,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJ23_WITH_PANEL_AND_ELEMENT = 0x2,
    CHIP_ROUTINE_SPAWN_TYPE4_ID1_D_ON_PANEL = 0x3,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJ2_F_LINKED = 0x4,
    CHIP_ROUTINE_SPAWN_CHIP_ATTACK_OBJECT_KIND20 = 0x5,
    CHIP_ROUTINE_SPAWN_TYPE4_0X37_OBJECT = 0x6,
    CHIP_ROUTINE_SPAWN_PANEL_LINKED_EFFECT = 0x7,
    CHIP_ROUTINE_SPAWN_CHIP_OBJECT = 0x8,
    CHIP_ROUTINE_SPAWN_OBJ74_INIT_FROM_RELATED = 0x9,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJECT27_WITH_PARENT = 0xA,
    CHIP_ROUTINE_SPAWN_PANEL_CHILD_OBJECT = 0xB,
    CHIP_ROUTINE_SPAWN_TYPE4_INDEX45_CHILD = 0xC,
    CHIP_ROUTINE_SPAWN_LINKED_PANEL_CHILD = 0xD,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJECT52_ON_PANEL = 0xE,
    CHIP_ROUTINE_SPAWN_CHIP_OBJECT_spawnChipObject = 0xF,
    CHIP_ROUTINE_SPAWN_TYPE4_ID34 = 0x10,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJECT33_FROM_PARENT = 0x11,
    CHIP_ROUTINE_SPAWN_TYPE5_F_OBJECT = 0x12,
    CHIP_ROUTINE_SPAWN_CHILD_ATTACK = 0x13,
    CHIP_ROUTINE_SPAWN_BATTLE_TRAP = 0x14,
    CHIP_ROUTINE_SPAWN_TYPE4_LINKED_COPY = 0x15,
    CHIP_ROUTINE_SPAWN_TYPE4_INIT = 0x16,
    CHIP_ROUTINE_SPAWN_OBJECT59 = 0x17,
    CHIP_ROUTINE_SPAWN_OBJ5B_WITH_CHIP_FIELDS = 0x18,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJECT1_C_ON_PANEL = 0x19,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJ3_B_AT_PANEL = 0x1A,
    CHIP_ROUTINE_SPAWN_TYPE50_INIT = 0x1B,
    CHIP_ROUTINE_SPAWN_PANEL_LINKED_CHILD = 0x1C,
    CHIP_ROUTINE_SPAWN_BATTLE_CHIP = 0x1D,
    CHIP_ROUTINE_SPAWN_DBL_HERO_SETUP_OBJECT = 0x1E,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJECT6_C_AT_PANEL = 0x1F,
    CHIP_ROUTINE_SPAWN_TYPE76_WITH_FIELDS = 0x20,
    CHIP_ROUTINE_SPAWN_SUN_MOON_OBJECT = 0x21,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJECT7_C_FROM_PARENT = 0x24,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJ7_F = 0x25,
    CHIP_ROUTINE_SPAWN_TYPE4_OBJ84 = 0x26,
    CHIP_ROUTINE_SPAWN_OBJECT_KIND7E_FROM_SOURCE = 0x29
};

/* Spawn the object that carries out a chip, by the chip's routine number (off_802CCB4). Returns the object's address, 0 when
 * there is none. */
static u32 spawn_chip_attack(u32 routine, BattleObject *object, u32 element, u32 params, u32 damage, u32 chip_word) {
    u32 x = object->PanelX;
    u32 y = object->PanelY;
    u32 z = off_802CCB4[routine]; /* the original leaves the routine's address as the height */
    u32 spawned = 0;
    switch (routine) {
    case CHIP_ROUTINE_SPAWN_CHILD_INHERITING_PANEL:
        spawned = spawn_battle_object_sub_80E07E0(x, y, element, z, params, object, damage, chip_word).object;
        break;
    case CHIP_ROUTINE_SPAWN_CHIP_ATTACK_OBJECT_KIND5_D:
        spawned = spawn_chip_attack_object_battle_spawnChipAttackObjectKind5D(x, y, element, z, params, object, damage,
                                                                              chip_word)
                      .object;
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJ23_WITH_PANEL_AND_ELEMENT:
        spawned = sub_80E2F24_typed(x, y, element, z, params, (uintptr_t)object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_ID1_D_ON_PANEL:
        spawned = (uintptr_t)spawn_child_effect_80E2566(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJ2_F_LINKED:
        spawned = (uintptr_t)spawn_linked_object_sub_80E3B50(object, element, y, z, params, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_CHIP_ATTACK_OBJECT_KIND20:
        spawned = (uintptr_t)spawn_chip_attack_object(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_0X37_OBJECT:
        spawned = (uintptr_t)spawn_panel_object_sub_80E46B6(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_PANEL_LINKED_EFFECT:
        spawned = (uintptr_t)spawn_panel_linked_effect(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_CHIP_OBJECT:
        spawned =
            (uintptr_t)spawn_chip_object_battle_spawnChipObject(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_OBJ74_INIT_FROM_RELATED:
        spawned = (uintptr_t)spawn_obj74_from_related(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJECT27_WITH_PARENT:
        spawned = (uintptr_t)spawn_child_object_battle_spawnType4Object27WithParent_80E3242(x, y, element, z, params,
                                                                                            object, damage, chip_word)
                      .object;
        break;
    case CHIP_ROUTINE_SPAWN_PANEL_CHILD_OBJECT:
        spawned = (uintptr_t)spawn_child_object_sub_80E349E(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_INDEX45_CHILD:
        spawned = (uintptr_t)spawn_child_object_sub_80E59C6(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_LINKED_PANEL_CHILD:
        spawned = spawn_child_object_sub_80E5F78(x, y, element, z, params, object, damage, chip_word).object;
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJECT52_ON_PANEL:
        spawned = (uintptr_t)spawn_linked_panel_object(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_CHIP_OBJECT_spawnChipObject:
        spawned = (uintptr_t)spawn_chip_object(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_ID34:
        spawned = (uintptr_t)spawn_attack_object(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJECT33_FROM_PARENT:
        spawned = (uintptr_t)spawn_child_object_33(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE5_F_OBJECT:
        spawned = (uintptr_t)spawn_type5f_object(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_CHILD_ATTACK:
        spawned = (uintptr_t)spawn_child_attack_object(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_BATTLE_TRAP:
        spawned = (uintptr_t)spawn_battle_trap(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_LINKED_COPY:
        spawned =
            spawn_linked_copy_battle_spawnType4LinkedCopy_80E7008(x, y, element, z, params, object, damage, chip_word)
                .object;
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_INIT:
        spawned = (uintptr_t)spawn_type4_for_parent(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_OBJECT59:
        spawned = spawn_object59(x, y, element, z, params, object, damage, chip_word).object;
        break;
    case CHIP_ROUTINE_SPAWN_OBJ5B_WITH_CHIP_FIELDS:
        spawned = spawn_obj5b_with_chip_fields(x, y, element, z, params, object, damage, chip_word).object;
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJECT1_C_ON_PANEL:
        spawned = (uintptr_t)spawn_attached_object_battle_spawnType4Object1COnPanel_80E24B8(
            x, y, element, object, damage, chip_word, y, element, z, params);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJ3_B_AT_PANEL:
        spawned = (uintptr_t)spawn_attached_object_sub_80E49A2(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE50_INIT:
        spawned = (uintptr_t)init_type50_object(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_PANEL_LINKED_CHILD:
        spawned = (uintptr_t)spawn_panel_linked_child_battleObject_spawnPanelLinkedChild_80E7CA8(
            x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_BATTLE_CHIP:
        spawned = spawn_battle_chip(x, y, element, z, params, object, damage, chip_word).object;
        break;
    case CHIP_ROUTINE_SPAWN_DBL_HERO_SETUP_OBJECT:
        spawned = (uintptr_t)spawn_dbl_hero_setup(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJECT6_C_AT_PANEL:
        spawned = sub_80E81B4_typed(x, y, element, z, params, (uintptr_t)object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE76_WITH_FIELDS:
        spawned = (uintptr_t)spawn_type76_with_fields(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_SUN_MOON_OBJECT:
        spawned = spawnSunMoonObject_80E8ADC_typed(x, y, element, z, params, (uintptr_t)object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJECT7_C_FROM_PARENT:
        spawned = (uintptr_t)spawn_and_link_object(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJ7_F:
        spawned = (uintptr_t)spawn_type4_attack(x, y, element, z, params, object, damage, chip_word);
        break;
    case CHIP_ROUTINE_SPAWN_TYPE4_OBJ84:
        spawned = (uintptr_t)spawn_child_object_sub_80E979C(x, y, element, z, params, object, damage, chip_word).object;
        break;
    case CHIP_ROUTINE_SPAWN_OBJECT_KIND7E_FROM_SOURCE:
        spawned = spawn_objectKind7eFromSource_typed(x, y, element, z, params, (uintptr_t)object, damage, chip_word);
        break;
    default:
        break; /* no routine */
    }
    return spawned;
}

/* One frame of a chip attack that is an object of its own: spawn the object on the first frame, and queue it unless the
 * side's chip record already has one waiting; leave the attack on the next frame. */
static void run_chip_attack_state(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        exit_attack_state_object_exitAttackState(object);
        return;
    }
    u32 chip_word = attack->ChipID + (attack->AttackBoost << 16);
    u32 spawned = spawn_chip_attack(attack->AttackVariant, object, attack->HitElementFlags,
                                    attack->BoostTimerAndStepIndexes, attack->DamageAndExtraDamage, chip_word);
    const Rec_run_chip_attack_state_entry *record =
        (const Rec_run_chip_attack_state_entry *)((u8 *)byte_203CF00 + byte_203CF00_entry_offset(object->Alliance));
    if (record->unk_08 == 0) {
        queue_effect_with_head(object->Alliance, attack->ChipID >= FIRST_NAVI_CHIP_ID, spawned, (uintptr_t)object);
    }
    attack->StepInitialized = 1;
}

Next ai_runChipAttackState(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_chip_attack_state(G(BattleObject, object), G(AIAttackVars, saved_r7));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}
