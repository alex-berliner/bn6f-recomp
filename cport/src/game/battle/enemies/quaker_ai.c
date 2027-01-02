/*
 * battle/enemies/quaker_ai.c
 * The AI of the virus Quaker.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_aiAttackDispatch_810BFB8 ── */
/* battle_aiAttackDispatch_810BFB8: 0810BFB8-0810BFE0 THUMB.
 * Runs one frame of the AI attack step selected by the attack's AttackStep,
 * which is used as a byte offset into the table of step routines. */

u32 begin_panel_jump(BattleObject *object, AIAttackVars *attack);
void ai_attack_tick_sub_810C05C(AIAttackVars *vars);
CollisionPanelsResult ai_attack_jump_step(BattleObject *obj, AIAttackVars *ai, u32 *left_value);
u32 beastsp_execute_attack_step(u32 sound_param, BattleObject *obj, AIAttackVars *vars);
ExitDelayResult exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(BattleObject *r5,
                                                                                          u32 useAltExit,
                                                                                          AIAttackVars *attackVars);

/* Byte offsets of the step routines in the table. */
enum {
    STEP_PANEL_JUMP = 0x0,
    STEP_COUNTDOWN_battle_aiAttackDispatch_810BFB8 = 0x4,
    STEP_JUMP_ARC_battle_aiAttackDispatch_810BFB8 = 0x8,
    STEP_BEASTSP_STRIKE = 0xC,
    STEP_EXIT_DELAY = 0x10
};

/* `stepValue` receives the routine's table entry, then whatever value the
 * routine hands back in its place. */
static void run_attack_dispatch(BattleObject *obj, u32 objectAddress, AIAttackVars *attackVars, u32 soundParam,
                                u32 *stepValue) {
    u8 step = attackVars->AttackStep;

    *stepValue = off_810BFCC[step / sizeof(*off_810BFCC)];

    switch (step) {
    case STEP_PANEL_JUMP:
        *stepValue = begin_panel_jump(obj, attackVars);
        break;
    case STEP_COUNTDOWN_battle_aiAttackDispatch_810BFB8:
        ai_attack_tick_sub_810C05C(attackVars);
        break;
    case STEP_JUMP_ARC_battle_aiAttackDispatch_810BFB8: {
        CollisionPanelsResult panels = ai_attack_jump_step(obj, attackVars, stepValue);
        *stepValue = (*stepValue & ~panels.done_mask) | panels.delta_y;
        break;
    }
    case STEP_BEASTSP_STRIKE:
        *stepValue = beastsp_execute_attack_step(soundParam, obj, attackVars);
        break;
    case STEP_EXIT_DELAY:
        exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(obj, 0, attackVars);
        break;
    default:
        /* past the end of the table: out of domain */
        break;
    }
}

/* The step routines may overwrite the return address and saved registers, so
 * they are kept here for the original caller. */
Next battle_aiAttackDispatch_810BFB8(void) {
    u32 returnAddress = LR;
    u32 callerR4 = R4;
    u32 callerR6 = R6;
    run_attack_dispatch(G(BattleObject, R5), R5, G(AIAttackVars, R7), R2, &R1);
    R4 = callerR4;
    R6 = callerR6;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── ai_attackPanelJumpInit_810BFE0 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

/* A panel in 16.16 fixed point pixels, and the frames in which a hit on the jumping object counts as a counter */
enum { JUMP_PANEL_WIDTH = 40 << 16, JUMP_PANEL_HEIGHT = 24 << 16, JUMP_COUNTER_FRAMES = 10 };

/* Start a jump of AttackBoost2 frames to the panel that the attack's panel chooser picks, or in place when it finds none. An
 * object that cannot move leaves the attack state.
 * Returns the word that object_presentCollisionData later stores as the object's accumulated collision flags: it stores whatever
 * the attack step left in r1. */
u32 begin_panel_jump(BattleObject *object, AIAttackVars *attack) {
    if (!object_can_move(object)) {
        attack->AttackSucceeded = 0;
        return exit_attack_state_object_exitAttackState(object).ai_or_collision_data;
    }

    AiPanelPosition panel =
        choose_ai_target_panel((uintptr_t)attack->TargetObjectPtr, attack->PanelChooseCallback, 0, 0, object, attack);
    if (panel.x == 0) {
        panel.x = object->PanelX;
        panel.y = object->PanelY;
    }
    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
    set_counter_time(JUMP_COUNTER_FRAMES, object, 0);

    u32 frames = attack->AttackBoost2;
    object->XVelocity = bios_divide((object->FuturePanelX - object->PanelX) * JUMP_PANEL_WIDTH, frames).quotient;
    object->YVelocity = bios_divide((object->FuturePanelY - object->PanelY) * JUMP_PANEL_HEIGHT, frames).quotient;
    /* The rise ends halfway through the jump. */
    object->ZVelocity = attack->ScratchVarWord;
    BiosDivision fall = bios_divide(attack->ScratchVarWord, frames >> 1);
    attack->Unk_40 = fall.quotient;
    object->CurAnim = 1;
    attack->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
    attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    return fall.remainder;
}

Next ai_attackPanelJumpInit_810BFE0(void) {
    R1 = begin_panel_jump(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackCountdownTick_810C05C ── */
/* Tick the AI attack countdown for one attack-vars struct.
 * StepTimer counts down each tick. While it stays non-negative after the
 * decrement nothing else happens. Once it goes negative, the timer is reloaded
 * from AttackBoost2 (the attack's repeat interval) and the step is stored as a
 * half-word over AttackStep (low byte) and StepInitialized (high byte), marking
 * the attack as ready to fire.
 * The test is signed on the full-width result: a stored 0 decrements below
 * zero and fires, while a stored 0xFFFF decrements to a positive value and
 * does not. */
void ai_attack_tick_sub_810C05C(AIAttackVars *vars) {
    s32 countdown = vars->StepTimer - 1;

    vars->StepTimer = countdown;
    if (countdown >= 0) {
        return;
    }

    vars->StepTimer = vars->AttackBoost2;
    /* Same bytes, same order, as the original half-word store */
    vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP & 0xFF;
    vars->StepInitialized = AI_ATTACK_STEP_NEXT_STEP >> 8;
}

/* battle_aiAttackCountdownTick_810C05C: the register holding the AI attack vars
 * is passed in. Nothing is returned; the result register and flags are clobbered. */
Next battle_aiAttackCountdownTick_810C05C(void) {
    ai_attack_tick_sub_810C05C(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackJumpStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_ai_attackJumpStep(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_ai_attackJumpStep(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_attackJumpStep(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);

enum {
    LANDING_HEIGHT = 0x10 << 16 /* below this Z the object has its collision region */
};

/* Advance the jumping object along its velocity, manage its collision region
 * while airborne or landed, and finalize the hop when the timer expires.
 * left_value receives the scratch value the step leaves behind: the landing
 * height, or what a later load or callee puts there. */
CollisionPanelsResult ai_attack_jump_step(BattleObject *obj, AIAttackVars *ai, u32 *left_value) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* Integrate velocity into position on each axis. */
    u32 xv = obj->XVelocity;
    u32 new_x = obj->XCoord + xv;
    obj->XCoord = new_x;

    u32 yv = obj->YVelocity;
    u32 new_y = obj->YCoord + yv;
    obj->YCoord = new_y;

    u32 zv = obj->ZVelocity;
    u32 new_z = obj->ZCoord + zv;
    obj->ZCoord = new_z;

    /* Damp vertical velocity by the AI hop deceleration value. */
    u32 zdamp = ai->Unk_40;
    obj->ZVelocity = zv - zdamp;

    CollisionData *collision = obj->CollisionDataPtr;
    u32 region = collision->Region;

    *left_value = LANDING_HEIGHT;

    if ((s32)new_z < LANDING_HEIGHT) {
        /* Below the landing height: activate collision if not yet set. */
        if (region == 0) {
            call_object_setCollisionRegion_ai_attackJumpStep(1, obj);
            obj->PanelX = obj->FuturePanelX;
            u32 panel_y = obj->FuturePanelY;
            obj->PanelY = panel_y;
            *left_value = panel_y;
            /* the panel update leaves its own scratch value behind */
            panels = update_collision_panels_object_updateCollisionPanels(obj);
            *left_value = (*left_value & ~panels.done_mask) | panels.delta_y;
        }
    } else {
        /* At/above the landing height: deactivate collision if active. */
        if (region != 0) {
            *left_value = call_object_clearCollisionRegion_ai_attackJumpStep(obj);
        }
    }

    /* Decrement the hop step timer. */
    u32 timer = ai->StepTimer;
    u32 next_timer = timer - 1;
    ai->StepTimer = next_timer;

    if ((s32)next_timer < 0) {
        /* Hop complete: snap to destination panel and enter landing state. */
        u32 fx = obj->FuturePanelX;
        u32 fy = obj->FuturePanelY;
        obj->PanelX = fx;
        obj->PanelY = fy;
        *left_value = fy;

        call_object_removePanelReserve_ai_attackJumpStep(fx, fy, (uintptr_t)obj);
        /* the coordinate update leaves its own scratch value behind */
        set_coordinates_from_panels(obj);
        *left_value = obj->YCoord;

        obj->ZCoord = 0;
        ai->StepTimer = 0;
        obj->CurAnim = CUR_ANIM_SETTLE;
        ai->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }

    return panels;
}

/* ai_attackJumpStep(r5 = obj, r7 = ai) -> r1 */
Next ai_attackJumpStep(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = ai_attack_jump_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── beastsp_executeAttackStep_810C0E4 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnKind16Result spawn_basic_object_kind_16(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler);
void spawn_collision_region_for_object_battle_spawnCollisionRegionAtObjectPanel_810C14A(BattleObject *object,
                                                                                        u32 damage, u32 region_colors);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_beastsp_executeAttackStep_810C0E4(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_beastsp_executeAttackStep_810C0E4(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_beastsp_executeAttackStep_810C0E4(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_beastsp_executeAttackStep_810C0E4(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum {
    BEASTSP_HIT_FRAME = 2,             /* step timer value on which the attack fires */
    BEASTSP_HIT_SOUND = 0xC0,          /* sound effect played when the attack fires */
    BEASTSP_SHAKE_MAGNITUDE = 2,       /* camera shake strength of the hit */
    BEASTSP_REGION_KIND_WORD = 0x4600, /* kind word of the extra collision region */
    BEASTSP_SPRITE_FRAME_END = 0x80,   /* sprite frame flag: the attack animation is over */
    BEASTSP_CLEARED_OBJECT_FLAG = 0x40 /* object flag dropped when the attack ends */
};

/* Beast-spirit attack step. The step timer ticks each frame; when it reaches the hit frame
 * the step fires: play the sound, shake the camera, and spawn the hit object on the panel
 * in front of the attacker. Once the sprite reports the attack finished, the object stops
 * animating, starts moving, and the next step is armed.
 * Returns the frame-end mask, or what setting the moving flag returns when the attack ends. */
u32 beastsp_execute_attack_step(u32 sound_param, BattleObject *obj, AIAttackVars *vars) {
    u32 timer = vars->StepTimer + 1;
    vars->StepTimer = timer;

    if (timer == BEASTSP_HIT_FRAME) {
        play_sound_effect(BEASTSP_HIT_SOUND, sound_param);

        u32 shake_duration = vars->TimerOrCycles;
        if (shake_duration != 0) {
            u32 shake = call_camera_initShakeEffect_80302a8_beastsp_executeAttackStep_810C0E4(BEASTSP_SHAKE_MAGNITUDE,
                                                                                              shake_duration);

            /* Spawn position: the panel in front of the attacker */
            u32 front = call_object_getFrontDirection_beastsp_executeAttackStep_810C0E4(obj);
            u32 spawn_x = front + obj->PanelX;
            u32 spawn_y = obj->PanelY;
            u32 attack_variant = vars->AttackVariant;
            u32 damage = vars->DamageAndExtraDamage;

            spawn_basic_object_kind_16(spawn_x, spawn_y, shake, 0, attack_variant, obj, damage);

            /* Optional collision region for attacks that have a sub-step */
            if (vars->SubStepIndex != 0) {
                spawn_collision_region_for_object_battle_spawnCollisionRegionAtObjectPanel_810C14A(
                    obj, 0, BEASTSP_REGION_KIND_WORD);
            }
        }
    }

    /* Runs on every frame, whether or not the step fired */
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);
    if ((frame.attr_flags & BEASTSP_SPRITE_FRAME_END) == 0) {
        return BEASTSP_SPRITE_FRAME_END;
    }

    /* Attack finished: stop the animation, start moving, and arm the next step */
    obj->CurAnim = 0;
    call_object_clearFlag_beastsp_executeAttackStep_810C0E4(BEASTSP_CLEARED_OBJECT_FLAG, obj);
    u32 moving = call_object_setFlag1_beastsp_executeAttackStep_810C0E4(1 << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    vars->AttackSucceeded = 1;
    vars->StepTimer = vars->AttackDuration;
    vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    return moving;
}

Next beastsp_executeAttackStep_810C0E4(void) {
    /* The original saves and restores these two, so keep their entry values across the callees. */
    u32 entry_r4 = R4, entry_r6 = R6;
    R1 = beastsp_execute_attack_step(R2, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = entry_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnCollisionRegionAtObjectPanel_810C14A ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    COLLISION_REGION_ELEMENT = 5,
    COLLISION_REGION_COLOR_BYTES_battle_spawnCollisionRegionAtObjectPanel_810C14A = 0x3205FF83,
    COLLISION_REGION_KIND_WORD = 0x4600,
};

/* Spawn the standard collision region at a battle object's current panel.
 * The object also serves as the template for the region's alliance and
 * direction flip. */
void spawn_collision_region_for_object_battle_spawnCollisionRegionAtObjectPanel_810C14A(BattleObject *object,
                                                                                        u32 damage, u32 region_colors) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;

    spawn_collision_region_impl(panelX, panelY, COLLISION_REGION_ELEMENT, 0,
                                COLLISION_REGION_COLOR_BYTES_battle_spawnCollisionRegionAtObjectPanel_810C14A, object,
                                damage, region_colors);
}

/* battle_spawnCollisionRegionAtObjectPanel_810C14A(r5 = object); r4 to r7 unchanged.
 * The spawn also takes the color bytes, a zero word and the kind word from r4, r6 and r7. */
Next battle_spawnCollisionRegionAtObjectPanel_810C14A(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    R4 = COLLISION_REGION_COLOR_BYTES_battle_spawnCollisionRegionAtObjectPanel_810C14A, R6 = 0,
    R7 = COLLISION_REGION_KIND_WORD;
    spawn_collision_region_for_object_battle_spawnCollisionRegionAtObjectPanel_810C14A(G(BattleObject, R5), R6, R7);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchBeastOutScript ── */
void begin_random_attack(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
BeastOutSetup setup_beast_out_attack(AIData *aiData, BattleObject *attacker, AIAttackVars *attackVars);

/* Script ids are byte offsets into the Beast Out handler table. */
enum {
    SCRIPT_RANDOM_ATTACK = 0,   /* attack after a random delay */
    SCRIPT_BEAST_OUT_ATTACK = 4 /* Beast Out chip attack, else set up an attack */
};

/* Mask that leaves every bit of the second handler result as it is. */
#define KEEP_ALL_BITS_ai_dispatchBeastOutScript 0xFFFFFFFF

/* Run the current step of the Beast Out AI script.
 * The result carries the acting object, and which bits of the second handler
 * result are kept or replaced by what the chip attempt left. */
static BeastOutSetup dispatch_beast_out_script(AIData *aiData, BattleObject *attacker, AIState *aiState,
                                               AIAttackVars *attackVars) {
    BeastOutSetup result = {attacker, KEEP_ALL_BITS_ai_dispatchBeastOutScript, 0};

    switch (aiState->ScriptId) {
    case SCRIPT_RANDOM_ATTACK:
        begin_random_attack(attacker, aiState, attackVars);
        break;
    case SCRIPT_BEAST_OUT_ATTACK:
        result = setup_beast_out_attack(aiData, attacker, attackVars);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return result;
}

/* ai_dispatchBeastOutScript(r4 = AI data, r5 = acting object, r6 = AI state, r7 = attack vars) */
Next ai_dispatchBeastOutScript(void) {
    u32 entryR4 = R4, entryR6 = R6;
    BeastOutSetup result =
        dispatch_beast_out_script(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R1 = (R1 & result.keptMask) | result.chipLeftover;
    R5 = (u32)(uintptr_t)result.actor;
    R4 = entryR4, R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── ai_quaker_startAttackWithRandomTimer_810C1F4 ── */
PositiveRngResult step_positive_rng(void);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    QUAKER_ATTACK_ACTION = 9,   /* action state Quaker's attack runs in */
    STEP_TIMER_MIN_FRAMES = 30, /* shortest delay of the attack */
    STEP_TIMER_INCREMENT = 10,  /* frames added per random step */
    STEP_TIMER_RANDOM_MASK = 7  /* random steps range from 0 to 7 */
};

/* Start an attack with a random step timer. Step timer = 30 + 10 * (random 0..7), stored in the attack
 * vars. Attack 9 is started on the object, then the AI script is set to wait. */
void begin_random_attack(BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    PositiveRngResult rng = step_positive_rng();

    attack_vars->StepTimer = STEP_TIMER_MIN_FRAMES + STEP_TIMER_INCREMENT * (rng.value & STEP_TIMER_RANDOM_MASK);

    set_attack_zero(QUAKER_ATTACK_ACTION, object);

    ai_state->ScriptId = AI_SCRIPT_WAIT;
}

Next ai_quaker_startAttackWithRandomTimer_810C1F4(void) {
    begin_random_attack(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_initBeastOutAttack ── */
BeastOutResult_battleObject_tryBeastOutChipAttack_810C282 try_beast_out_chip_attack(BattleObject *object,
                                                                                    u32 selectionContext);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
u32 object_read_flags(BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    BEAST_OUT_ATTACK_ACTION = 0xA,      /* action the attacker is put into */
    RANDOM_PANEL_OBJECT_FLAGS = 0xA000, /* object flags that force a random panel */
    RANDOM_PANEL_ATTACK_BOOST = 0x50    /* boost used when those flags are set */
};

/* Use the held chip if possible; otherwise set up this AI version's Beast Out attack. */
BeastOutSetup setup_beast_out_attack(AIData *aiData, BattleObject *attacker, AIAttackVars *attackVars) {
    BeastOutResult_battleObject_tryBeastOutChipAttack_810C282 chip =
        try_beast_out_chip_attack(attacker, (uintptr_t)aiData);
    BeastOutSetup setup;

    setup.actor = (BattleObject *)chip.actorObject;
    if (chip.started != 0) {
        setup.keptMask = 0;
        setup.chipLeftover = chip.r1Left;
        return setup;
    }
    setup.keptMask = -1;
    setup.chipLeftover = 0;
    attacker = setup.actor;

    /* Load the default Beast Out attack parameters for this AI version. */
    u8 version = aiData->Version_16;
    attackVars->AttackVariant = byte_810C1D2[version];
    attackVars->AttackBoost2 = byte_810C1BA[version];
    attackVars->TimerOrCycles = byte_810C1C6[version];
    attackVars->SubStepIndex = byte_810C1CC[version];
    attackVars->AttackDuration = byte_810C1C0[version];
    attackVars->Damage = byte_810C1B4[version];
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;
    attackVars->ScratchVarWord = byte_810C19C[version];

    /* Aim near the closest enemy's row when a target is available. */
    u32 enemyAlliance = attacker->Alliance ^ 1;
    BattleObject *target = find_closest_enemy(enemyAlliance, attacker).object;
    if (target != NULL) {
        attackVars->TargetObjectPtr = target;
        attackVars->PanelChooseCallback = A_battle_pickRandomPanelNearRow_810C2B2 + 1;
    } else {
        attackVars->PanelChooseCallback = A_battle_pickRandomAllianceFilteredPanel_8015C48 + 1;
    }

    /* These status flags override the boost and force random panel selection. */
    if (object_read_flags(attacker) & RANDOM_PANEL_OBJECT_FLAGS) {
        /* halfword store: covers the boost and the byte after it */
        *(u16 *)&attackVars->AttackBoost2 = RANDOM_PANEL_ATTACK_BOOST;
        attackVars->PanelChooseCallback = A_battle_pickRandomAllianceFilteredPanel_8015C48 + 1;
    }

    set_attack_zero(BEAST_OUT_ATTACK_ACTION, attacker);
    return setup;
}

Next ai_initBeastOutAttack(void) {
    u32 entryR4 = R4, entryR6 = R6;
    SP -= 4; /* the saved return address's slot: callees leave stack addresses behind */
    BeastOutSetup setup = setup_beast_out_attack(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    SP += 4;
    R1 = (R1 & setup.keptMask) | setup.chipLeftover;
    R5 = (u32)(uintptr_t)setup.actor;
    R4 = entryR4, R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_tryBeastOutChipAttack_810C282 ── */
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
u32 battle_get_chip_use_frame_counter(void);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
u32 set_attack_zero(u32 attack, BattleObject *object);
void decrement_chip_held_and_clear_chip(BattleObject *object_addr);

enum {
    /* Chip id is the low 9 bits of the selected chip word. */
    BEAST_OUT_CHIP_ID_MASK = 0x1FF,
    /* The chip use frame counter must be at least this (signed) to beast out. */
    BEAST_OUT_MIN_FRAMES = 0x12C,
    /* Where the attack variables sit inside an object's AI data. */
    BEAST_OUT_ATTACK_VARS_OFFSET = 0xA0
};

/* Beast out the object's selected chip if it holds one and the frame counter is high enough.
 * Returns whether the attack was started, the object, and the second value left for the caller:
 * the chip's use frames, or the required frame count when the counter is still too low. */
static BeastOutResult_battleObject_tryBeastOutChipAttack_810C282 beast_out_with_selected_chip(
    BattleObject *object, AIAttackVars *attackVars) {
    Struct2035280 *actorObject = (Struct2035280 *)object;
    /* The lookup only saves and restores its second argument, so there is nothing to hand it. */
    ChipSelection_battle_getSelectedChipForUse_800ED90 selected =
        select_chip_for_use(object, 0, actorObject, 0, (uintptr_t)attackVars);
    if (selected.chips_held == 0) {
        return (BeastOutResult_battleObject_tryBeastOutChipAttack_810C282){0, actorObject, selected.chip_stat};
    }

    u32 chipId = selected.chip & BEAST_OUT_CHIP_ID_MASK;
    if ((s32)battle_get_chip_use_frame_counter() < BEAST_OUT_MIN_FRAMES) {
        return (BeastOutResult_battleObject_tryBeastOutChipAttack_810C282){0, actorObject, BEAST_OUT_MIN_FRAMES};
    }

    /* Load the chip into the attack variables, start its attack and use it up. */
    ChipParamsResult params = write_chip_params(chipId, object, attackVars, true);
    set_attack_zero(params.chipByteB, object);
    decrement_chip_held_and_clear_chip(object);
    return (BeastOutResult_battleObject_tryBeastOutChipAttack_810C282){1, actorObject, selected.chip_stat};
}

BeastOutResult_battleObject_tryBeastOutChipAttack_810C282 try_beast_out_chip_attack(BattleObject *object,
                                                                                    u32 selectionContext) {
    (void)selectionContext;
    return beast_out_with_selected_chip(object,
                                        (AIAttackVars *)((u8 *)object->AIDataPtr + BEAST_OUT_ATTACK_VARS_OFFSET));
}

/* battleObject_tryBeastOutChipAttack_810C282: object = battle object, attack variables -> result */
Next battleObject_tryBeastOutChipAttack_810C282(void) {
    /* The original pops the saved values back to their entry values on return. */
    u32 entryR4 = R4, entryR6 = R6;
    BeastOutResult_battleObject_tryBeastOutChipAttack_810C282 result =
        beast_out_with_selected_chip(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.started;
    R1 = result.r1Left;
    R5 = (u32)(uintptr_t)result.actorObject;
    R4 = entryR4;
    R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelNearRow_810C2B2 ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
u32 get_panels_in_row_filtered(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out, u32 *second_result);
PickedPanel_sub_8015C48 pickRandomPanel(BattleObject *object);
PositiveRngResult step_positive_rng(void);

enum {
    NEAR_ROW_LIST_SIZE = 0x18,
    LISTED_PANEL_Y_SHIFT = 4, /* a listed panel: y in the high four bits, x in the low three */
    LISTED_PANEL_X_MASK = 7
};

/* List the free panels of a row for this object. Returns how many there are. */
static u32 list_near_row_panels(u32 row, BattleObject *object, u8 *panels) {
    u32 second_result;
    PanelParamPair flags = get_alliance_dependent_panel_param_args(near_row_panel_flags, object);
    return get_panels_in_row_filtered(row, flags.param, flags.args, panels, &second_result);
}

/* Pick a random free panel in the target's row, or else in the rows above and below it, or else anywhere. */
static PickedPanel_sub_8015C48 pick_random_panel_near_row(const BattleObject *target, BattleObject *object) {
    u8 panels[NEAR_ROW_LIST_SIZE];
    u32 row = target->PanelY;
    u32 count = list_near_row_panels(row, object, panels);
    if (count == 0) {
        count = list_near_row_panels(row - 1, object, panels);
        count += list_near_row_panels(row + 1, object, panels + count);
        if (count == 0) {
            return pickRandomPanel(object);
        }
    }
    u32 panel = panels[step_positive_rng().value % count];
    return (PickedPanel_sub_8015C48){.x = panel & LISTED_PANEL_X_MASK, .y = panel >> LISTED_PANEL_Y_SHIFT};
}

/* battle_pickRandomPanelNearRow_810C2B2(r0 = target, r5 = battle object) -> r0 = x, r1 = y */
Next battle_pickRandomPanelNearRow_810C2B2(void) {
    PickedPanel_sub_8015C48 picked = pick_random_panel_near_row(G(BattleObject, R0), G(BattleObject, R5));
    R0 = picked.x;
    R1 = picked.y;
    RETURN_TO_CALLER();
}
