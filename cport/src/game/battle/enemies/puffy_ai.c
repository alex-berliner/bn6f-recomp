/*
 * battle/enemies/puffy_ai.c
 * The AI of the virus Puffy.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_aiAttackDispatch_810ED70 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battle_aiAttackDispatch_810ED70(void) {
    return check_battle_over().result;
}

/* Run the handler for the current attack step. The handler also receives the
 * step's table offset and its own address. */
static void call_attack_step(u32 step_offset, u32 handler, BattleObject *object, AIAttackVars *vars) {
    choose_ai_target_panel(step_offset, handler, 0, 0, object, vars);
}

/* Per-frame dispatch of an AI attack. The attack is abandoned if the word that
 * the PanelChooseCallback pointer refers to is set, battle_isBattleOver returns
 * nonzero, and the enemy search comes up empty. Otherwise the current attack
 * step runs. */
static void dispatch_ai_attack(BattleObject *object, AIAttackVars *attack_vars) {

    if (*attack_vars->PanelChooseWords != 0) {
        u32 battle_running = call_battle_isBattleOver_battle_aiAttackDispatch_810ED70();

        if (battle_running != 0) {
            u32 enemy_alliance = object->Alliance ^ 1;
            ClosestEnemy search = find_closest_enemy(enemy_alliance, object);

            if (search.object == NULL) {
                /* The original reads the HP of the missing enemy. The volatile
                 * pointer keeps that read in the compiled code. */
                BattleObject *volatile missing_enemy = search.object;

                if (missing_enemy->HP == 0) {
                    exit_attack_state_object_exitAttackState_801171C(object);
                    return;
                }
            }
        }
    }

    /* the step byte is a byte offset into the handler table */
    u32 step_offset = attack_vars->AttackStep;
    call_attack_step(step_offset, off_810EDAC[step_offset / sizeof(*off_810EDAC)], object, attack_vars);
}

/* battle_aiAttackDispatch_810ED70(r5 = battle object, r7 = AI attack vars) */
Next battle_aiAttackDispatch_810ED70(void) {
    dispatch_ai_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTrigger ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    WINDUP_FIRST_ANIM = 1,                       /* wind-up animation of the first sub-step */
    ANIMS_PER_SUB_STEP_ai_attackStepTrigger = 4, /* animation numbers between the wind-ups of two sub-steps */
    COUNTER_WINDOW_FRAMES = 30,
    FRAME_ATTACK_TRIGGER = 0x80 /* frame attribute bit that marks the attack's trigger frame */
};

/* Besides the attack state, the step hands two values back to its caller. */

/* Start the wind-up on the first call, then wait for the trigger frame to begin the attack. */
static void update_attack_step_trigger(BattleObject *object, AIAttackVars *attack, u32 previousAddress) {
    if (attack->StepInitialized == 0) {
        /* Start the windup animation and open the counter window. */
        attack->StepInitialized = 1;
        object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

        object->CurAnim = attack->SubStepIndex * ANIMS_PER_SUB_STEP_ai_attackStepTrigger + WINDUP_FIRST_ANIM;

        set_counter_time(COUNTER_WINDOW_FRAMES, object, previousAddress);
        attack->AttackStepIndex = 0;
        return;
    }

    /* Wait for the animation's trigger frame. */
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
    if (!(frame.attr_flags & FRAME_ATTACK_TRIGGER)) {
        return;
    }

    /* Select the attack parameters and advance to the next animation. */
    u32 index = attack->AttackBoost2 - 1u;
    attack->AiAttackParamWord = off_810EFB0[index];

    object->CurAnim++;
    attack->StepAndInitFlag = AI_ATTACK_STEP_START;
}

Next ai_attackStepTrigger(void) {
    update_attack_step_trigger(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_fireNextShot_810EE04 ── */
PanelPick_aiAttack_pickTargetPanel_810EEDE pick_panel_target_aiAttack_pickTargetPanel_810EEDE(BattleObject *object);
AttackStepOffset random_attack_step_offset(BattleObject *obj, AIAttackVars *attack);
call_object_spawnType3_result_sub_80C59F6 spawn_copy_of_object(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                                               BattleObject *sourceObj, u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { SFX_ATTACK_SHOT = 0x186, SHOT_FRAMES = 14, SHOT_ATTACK_STEP = 8 };

/* The parameters of a shot, in one word. */
typedef union {
    struct {
        u8 Cycles;
        u8 Kind;
        u8 PanelX; /* the target */
        u8 PanelY;
    };
    u32 word;
} ShotParams;

/* Fire one shot at the target panel. Its kind is the next byte of the attack's list. */
static void fire_next_shot(BattleObject *self, AIAttackVars *vars) {
    PanelPick_aiAttack_pickTargetPanel_810EEDE target = pick_panel_target_aiAttack_pickTargetPanel_810EEDE(self);
    const u8 *kinds = (const u8 *)vars->AiAttackParams;
    ShotParams params;

    vars->AiAttackParams = (u32 *)(kinds + 1);
    params.Cycles = vars->TimerOrCycles;
    params.Kind = *kinds;
    params.PanelX = target.panel_x;
    params.PanelY = target.panel_y;

    AttackStepOffset start = random_attack_step_offset(self, vars);
    call_object_spawnType3_result_sub_80C59F6 shot =
        spawn_copy_of_object(start.x, start.y, start.dyShifted, params.word, self, vars->DamageAndExtraDamage);
    play_sound_effect(SFX_ATTACK_SHOT, shot.third);

    vars->StepTimer = SHOT_FRAMES;
    vars->StepAndInitFlag = SHOT_ATTACK_STEP;
}

/* aiAttack_fireNextShot_810EE04(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_fireNextShot_810EE04(void) {
    fire_next_shot(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepTimer_810EE3E ── */
/* AI attack step timer (bn6f aiAttack_tickStepTimer_810EE3E). */

ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

enum {
    ATTACK_STATE_WHILE_BOOSTS_REMAIN = 4, /* written to the start of the attack vars while boosts are left */
    ANIMS_PER_SUB_STEP = 4                /* animation index spacing between sub-steps */
};

/* Counts the step timer down and returns while it is still running.
 * Once it has run out, one attack boost is spent. While boosts remain, the
 * halfword at the start of the attack vars is set for the next round. When the
 * last one is used, the object's animation is chosen from the sub-step index
 * and its attack state is exited.
 * `unexited` is returned as it is unless the attack state is exited, in which
 * case the exit routine's result replaces it. */
static ExitAttackResult tick_attack_step(BattleObject *battleObject, AIAttackVars *attackVars,
                                         ExitAttackResult unexited) {
    if (attackVars->StepTimer-- != 0) {
        return unexited; /* step still running */
    }

    if (--attackVars->AttackBoost2 != 0) { /* boosts not used up yet */
        attackVars->StepAndInitFlag = ATTACK_STATE_WHILE_BOOSTS_REMAIN;
        return unexited;
    }

    battleObject->CurAnim = attackVars->SubStepIndex * ANIMS_PER_SUB_STEP;
    return exit_attack_state_object_exitAttackState_801171C(battleObject);
}

/* aiAttack_tickStepTimer_810EE3E: r5 = battle object, r7 = attack vars. */
Next aiAttack_tickStepTimer_810EE3E(void) {
    ExitAttackResult result = tick_attack_step(G(BattleObject, R5), G(AIAttackVars, R7),
                                               (ExitAttackResult){.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF});
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepAttackAnimation_810EE64 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

enum {
    FRAME_FLAG_ANIM_END_aiAttack_stepAttackAnimation_810EE64 =
        0x80,                   /* frame attribute bit that ends the attack animation */
    ANIM_FIRST_BOOST_ONE = 3,   /* first-frame animation when the attack boost is 1 */
    ANIM_FIRST_BOOST_OTHER = 7, /* first-frame animation for any other attack boost */
    END_ANIMS_PER_BOOST = 4     /* spacing of the closing animations between boost values */
};

/* Attack-animation step. First call of an attack: mark the element as set and pick anim 3 or 7. Later
 * calls: once the sprite frame has the end bit, switch to the boost anim and exit the attack state.
 * frameSprite receives the address of the sprite whose frame was read; it is filled before the attack
 * state is exited, so that leaving the state has the last word on it. */
static void step_attack_animation(BattleObject *object, AIAttackVars *attackVars, u32 *frameSprite) {
    if (attackVars->AttackStep == 0) {
        attackVars->AttackStep = 1;
        u8 boost = attackVars->AttackBoost2;
        object->CurAnim = boost == 1 ? ANIM_FIRST_BOOST_ONE : ANIM_FIRST_BOOST_OTHER;
        return;
    }

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
    *frameSprite = (uintptr_t)frame.sprite;
    if ((frame.attr_flags & FRAME_FLAG_ANIM_END_aiAttack_stepAttackAnimation_810EE64) == 0) {
        return;
    }

    object->CurAnim = attackVars->AttackBoost2 * END_ANIMS_PER_BOOST;

    exit_attack_state_object_exitAttackState_801171C(object);
}

Next aiAttack_stepAttackAnimation_810EE64(void) {
    step_attack_animation(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickTargetPanel_810EEDE ── */
u32 object_read_flags(BattleObject *object_addr);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PositiveRngResult step_positive_rng(void);

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_sub_810EEDE;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_810EEDE
call_GetAllianceDependentPanelParamArgs_sub_810EEDE(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_810EEDE){result.param, result.args};
}

PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* aiAttack_pickTargetPanel_810EEDE: 0810EEDE-0810EF40 THUMB, bn6f asm32.s:2729
 * Picks a target panel (column and row) for a battle object's attack.
 *   Mask clear: the panel of the closest enemy object (opposite alliance).
 *   Mask set:   draw an RNG value (its result is unused), fetch the panel
 *               parameters for the object's alliance, then pick a random
 *               other panel that matches them.
 */

/* Object flag bits that switch from targeting the closest enemy to a random panel. */
#define OBJ_FLAG_RANDOM_PANEL_MASK 0xA000u

PanelPick_aiAttack_pickTargetPanel_810EEDE pick_panel_target_aiAttack_pickTargetPanel_810EEDE(BattleObject *object) {
    PanelPick_aiAttack_pickTargetPanel_810EEDE pick;
    u32 flags = object_read_flags(object);

    if ((flags & OBJ_FLAG_RANDOM_PANEL_MASK) == 0) {
        /* Closest enemy object of the opposite alliance; take the panel it stands on. */
        u32 enemy_alliance = object->Alliance ^ 1;
        BattleObject *enemy = find_closest_enemy(enemy_alliance, object).object;
        pick.panel_y = enemy->PanelY;
        pick.panel_x = enemy->PanelX;
        return pick;
    }

    /* The original draws a masked RNG value and compares it, but the same
     * parameter table (byte_810EF28) is used whatever the outcome. The draw
     * cannot change the result, yet it advances the RNG, so it stays. */
    step_positive_rng();

    call_GetAllianceDependentPanelParamArgs_result_sub_810EEDE panel_params =
        call_GetAllianceDependentPanelParamArgs_sub_810EEDE(A_byte_810EF28, object);

    PanelPick_sub_8015C94 placed = pick_random_other_panel_sub_8015C94(panel_params.param, panel_params.args, object);
    pick.panel_x = placed.panel_x;
    pick.panel_y = placed.panel_y;
    return pick;
}

/* aiAttack_pickTargetPanel_810EEDE: input r5 (battle object), outputs r0 (panel column) and r1 (panel row). */
Next aiAttack_pickTargetPanel_810EEDE(void) {
    PanelPick_aiAttack_pickTargetPanel_810EEDE pick =
        pick_panel_target_aiAttack_pickTargetPanel_810EEDE(G(BattleObject, R5));
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickRandomStepOffset_810EF40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_810EF40(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PositiveRngResult step_positive_rng(void);

enum {
    STEP_PAIR_MASK = 0xE,   /* RNG bits giving the byte offset of one of 8 (x, y) pairs */
    STEP_ROW_SIZE_SHIFT = 4 /* each sub-step has a 16-byte row of pairs in the table */
};

/* Picks a random attack step from the table, keyed by the low bits of the RNG
 * and the attack's SubStepIndex. The step's x component is scaled by the
 * object's facing direction. */
AttackStepOffset random_attack_step_offset(BattleObject *obj, AIAttackVars *attack) {
    u32 facing = call_object_getFrontDirection_sub_810EF40(obj);
    u32 random = step_positive_rng().value;

    u32 pairOffset = (random & STEP_PAIR_MASK) + (attack->SubStepIndex << STEP_ROW_SIZE_SHIFT);
    s32 stepX = byte_810EF74[pairOffset];
    s32 stepY = byte_810EF74[pairOffset + 1];

    AttackStepOffset out;
    out.x = obj->XCoord + ((stepX * facing) << 16);
    out.y = obj->YCoord;
    out.dyShifted = stepY << 16;
    return out;
}

/* aiAttack_pickRandomStepOffset_810EF40(r5 = object, r7 = attack vars) -> r1 = x, r2 = y, r3 = dy << 16 */
Next aiAttack_pickRandomStepOffset_810EF40(void) {
    AttackStepOffset step = random_attack_step_offset(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = step.x;
    R2 = step.y;
    R3 = step.dyShifted;
    RETURN_TO_CALLER();
}

/* ── battle_calcPredecessorSlotBonus_810F040 ── */
/* battle_calcPredecessorSlotBonus_810F040: snapshots the battle object's HP, counts allied slot objects
 * of a certain kind range whose list index is below ours, and writes a bonus
 * (0x14 per match) into the object. */

enum {
    ALLIANCE_SLOT_COUNT = 4,     /* battle-state slot entries per alliance */
    BONUS_PER_PREDECESSOR = 0x14 /* bonus for each matching ally earlier in the list */
};

/* The object's extra variables; layout as this function uses it. */
typedef struct {
    u8 unk_00[8];
    u32 HpSnapshot;
} PredecessorBonusExtraVars;

static void count_battle_targets(BattleObject *object_ptr) {
    /* Save HP into the object's extra variables. */
    PredecessorBonusExtraVars *extra_vars = (PredecessorBonusExtraVars *)object_ptr->ExtraVars;
    extra_vars->HpSnapshot = object_ptr->HP;

    /* The battle state holds one table of object pointers per alliance, at a byte offset given by off_810F088. */
    u32 alliance = object_ptr->Alliance;
    u32 table_offset = off_810F088[alliance];
    BattleObject **slots = (BattleObject **)((u8 *)eToolkit.BattleStatePtr + table_offset);

    u32 list_index = object_ptr->ListIndex;
    u32 count = 0;

    /* Count the slot objects whose kind is in the target range
     * and whose list index is strictly less than ours. */
    for (u32 i = 0; i < ALLIANCE_SLOT_COUNT; i++) {
        BattleObject *entry = slots[i];
        if (entry) {
            u32 kind = entry->NameID;
            if (kind >= BATTLE_OBJECT_NAME_ID_TARGET_RANGE_FIRST && kind <= BATTLE_OBJECT_NAME_ID_TARGET_RANGE_LAST) {
                u32 entry_index = entry->ListIndex;
                if (list_index > entry_index) {
                    count++;
                }
            }
        }
    }

    /* Store the bonus in the object. */
    u32 bonus = BONUS_PER_PREDECESSOR * count;
    object_ptr->ExtraHalf6c = bonus;
}

Next battle_calcPredecessorSlotBonus_810F040(void) {
    count_battle_targets(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_markCrackedOrElementHit_810F090 ── */
/* battleObject_markCrackedOrElementHit_810F090: 0810F090-0810F0C0 THUMB, bn6f asm32.s:2908
 *
 * Sums the five 16-bit hit counters stored in the object's collision data
 * (the panel damage counters 1 to 5). If the sum is non-zero and the
 * object's ExtraVars is not 2, it sets the flag at ExtraVars+4 to 1.
 * Returns the sum. */
u32 battleObject_markCrackedOrElementHit(BattleObject *battleObject) {
    CollisionData *collision = battleObject->CollisionDataPtr;

    u32 hitSum = collision->PanelDamage1;
    hitSum += collision->PanelDamage2;
    hitSum += collision->PanelDamage3;
    hitSum += collision->PanelDamage4;
    hitSum += collision->PanelDamage5;

    if (hitSum != 0) {
        u32 extraVars = battleObject->ExtraWord60;
        if (extraVars != BATTLE_OBJ_EXTRA_ATTACK_STEP) {
            /* The "cracked/hit" flag word sits 4 bytes into ExtraVars.
             * No bn6f field is named at this offset, so the 4 stays a plain number. */
            u32 *hitFlagAddress = &battleObject->ExtraWord64;
            *hitFlagAddress = 1;
        }
    }

    return hitSum;
}

/* Thin adapter: the battle object arrives in R5, the hit sum goes out in R1. */
Next battleObject_markCrackedOrElementHit_810F090(void) {
    R1 = battleObject_markCrackedOrElementHit(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiBeastOutTickDispatch_810F0C0 ── */
/* the handlers of off_810F0D4 (typed functions, called directly) */
BattleObject *beast_out_tick(AIData *aiData, BattleObject *object, AIState *aiState, AIAttackVars *attackVars);
/* Selectors of off_810F0D4 (a byte offset; the ROM words, in order: 0x0810f0d9). */
enum {
    RUN_BATTLE_AI_BEAST_OUT_TICK_810F0D8 = 0,
};

/* Run this frame's handler for the AI state's current script.
 * The script id is a byte offset into the handler table, whose only entry is
 * the Beast Out tick (battle_aiBeastOutTick_810F0D8). */
static u32 run_ai_script_sub_810F0C0(AIState *ai_state, AIData *aiData, BattleObject *object,
                                     AIAttackVars *attackVars) {
    u32 script_id = ai_state->ScriptId;

    switch (script_id) {
    case RUN_BATTLE_AI_BEAST_OUT_TICK_810F0D8:
        return (uintptr_t)beast_out_tick(aiData, object, ai_state, attackVars);
    default: /* out of domain: byte offset 4 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x6e68b500) */
        return (uintptr_t)object;
    }
}

/* battle_aiBeastOutTickDispatch_810F0C0(r6 = AI state); the output registers are whatever the handler leaves */
Next battle_aiBeastOutTickDispatch_810F0C0(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = run_ai_script_sub_810F0C0(G(AIState, R6), G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_aiBeastOutTick_810F0D8 ── */
bool ai_try_chip_attack(BattleObject *object, AIAttackVars *attack_vars, u32 *last_value);
u32 set_attack_zero(u32 attack, BattleObject *object);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
u32 ai_version_slot(AIData *aiData, BattleObject *object);

BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battle_aiBeastOutTick_810F0D8(void) {
    return check_battle_over().result;
}

enum {
    ATTACK_MOVE = 9,                                       /* normal movement pattern */
    ATTACK_SPECIAL_battle_aiBeastOutTick_810F0D8 = 0xA,    /* damaging special attack */
    ATTACK_FOLLOW_UP = 0xB,                                /* answer to a pending follow-up flag */
    TURNS_BEFORE_SPECIAL_battle_aiBeastOutTick_810F0D8 = 3 /* turns counted before the special attack is tried */
};

/* One AI decision tick during Beast Out. Returns the object. */
BattleObject *beast_out_tick(AIData *aiData, BattleObject *object, AIState *aiState, AIAttackVars *attackVars) {
    /* A pending follow-up takes priority over chip attacks. */
    if (object->ExtraWord64 != 0) {
        object->ExtraWord64 = 0;
        u32 followUpCount = object->ExtraWord60 + 1;
        object->ExtraWord60 = followUpCount;
        attackVars->AttackBoost2 = followUpCount;
        set_attack_zero(ATTACK_FOLLOW_UP, object);
        return object;
    }

    u32 last_value;
    if (ai_try_chip_attack(object, attackVars, &last_value)) {
        return object;
    }

    /* Wait for the cooldown timer to run out. */
    s32 cooldown = object->ExtraHalf6c - 1;
    object->ExtraHalf6c = cooldown;
    if (cooldown > 0) {
        return object;
    }
    object->ExtraHalf6c = 0;

    /* Every fourth turn, try the special attack against a living enemy. */
    u32 turn = aiState->TurnCounter;
    aiState->TurnCounter = turn + 1;
    if (turn >= TURNS_BEFORE_SPECIAL_battle_aiBeastOutTick_810F0D8) {
        aiState->TurnCounter = 0;
        if (call_battle_isBattleOver_battle_aiBeastOutTick_810F0D8() == 0) {
            u32 enemyAlliance = object->Alliance ^ 1;
            BattleObject *enemy = find_closest_enemy(enemyAlliance, object).object;

            if (enemy != NULL && enemy->HP != 0) {
                u32 version = aiData->Version_16;
                u32 damage = byte_810F18C[version];
                attackVars->Damage = damage;
                attackVars->ExtraDamage = damage;

                u32 slot = ai_version_slot(aiData, object);
                attackVars->AttackBoost2 = byte_810F192[slot];
                attackVars->TimerOrCycles = aiData->Version_16;
                attackVars->SubStepIndex = object->ExtraWord60;
                attackVars->PanelChooseCallback = (uintptr_t)&object->ExtraWord64;
                set_attack_zero(ATTACK_SPECIAL_battle_aiBeastOutTick_810F0D8, object);
                return object;
            }
        }
    }

    /* Use the normal movement pattern between special attacks. */
    u32 slot = ai_version_slot(aiData, object);
    attackVars->StepTimer = byte_810F1A4[slot];
    attackVars->TargetObjectPtr = NULL;
    attackVars->PanelChooseCallback = A_get_battleObjectExtraVar1 + 1;
    set_attack_zero(ATTACK_MOVE, object);
    return object;
}

/* register form: A callee leaves a guest stack address in r3, so the
 * original four-byte saved-LR slot must remain reserved during calls. */
Next battle_aiBeastOutTick_810F0D8(void) {
    u32 aiData = R4, aiState = R6;
    SP -= 4;
    BattleObject *object =
        beast_out_tick(G(AIData, aiData), G(BattleObject, R5), G(AIState, aiState), G(AIAttackVars, R7));
    SP += 4;
    R4 = aiData;
    R5 = (u32)(uintptr_t)object;
    R6 = aiState;
    RETURN_TO_CALLER();
}

/* ── battle_aiTryChipAttack_0810F1B6 ── */
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
u32 battle_get_chip_use_frame_counter(void);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);
void decrement_chip_held_and_clear_chip(BattleObject *object);

enum { TRY_CHIP_ID_MASK = 0x1FF, TRY_CHIP_MIN_FRAMES = 300 };

/* Use the object's selected chip if it has one and the chip frame counter has reached 300 frames.
 * Returns whether it did. last_value receives the last thing looked at: the chip's use frames, the frame
 * limit, or the value the attack was cleared with. */
bool ai_try_chip_attack(BattleObject *object, AIAttackVars *attack_vars, u32 *last_value) {
    ChipSelection_battle_getSelectedChipForUse_800ED90 selected =
        select_chip_for_use(object, 0, (Struct2035280 *)object, 0, (uintptr_t)attack_vars);
    *last_value = selected.chip_stat;
    if (selected.chips_held == 0) {
        return false;
    }

    *last_value = TRY_CHIP_MIN_FRAMES;
    if ((s32)battle_get_chip_use_frame_counter() < TRY_CHIP_MIN_FRAMES) {
        return false;
    }

    ChipParamsResult params = write_chip_params(selected.chip & TRY_CHIP_ID_MASK, object, attack_vars, true);
    *last_value = set_object_attack(object, params.chipByteB, 0).targetClearValue;
    decrement_chip_held_and_clear_chip(object);
    return true;
}

/* battle_aiTryChipAttack_0810F1B6(r5 = battle object, r7 = attack vars) -> r0 = chip used, r1 */
Next battle_aiTryChipAttack_0810F1B6(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R0 = ai_try_chip_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_getVersionSlotIndex_810F1E6 ── */
enum { AI_VERSION_SLOTS_PER_EXTRA_VAR = 6 };

/* Each extra var selects a group of AI version slots. */
u32 ai_version_slot(AIData *aiData, BattleObject *object) {
    u32 extraVars = object->ExtraWord60;
    u32 version = aiData->Version_16;
    return version + extraVars * AI_VERSION_SLOTS_PER_EXTRA_VAR;
}

Next ai_getVersionSlotIndex_810F1E6(void) {
    R0 = ai_version_slot(G(AIData, R4), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── get_battleObjectExtraVar1 ── */
/* Read one 32-bit extra variable slot of a battle object.
 * battle_object: the battle object.
 * slot: index of the 32-bit slot in the ExtraVars array.
 * Returns the 32-bit value stored in that slot. */
static u32 battle_object_extra_var(BattleObject *battle_object, u32 slot) {
    return ((u32 *)battle_object->ExtraVars)[slot];
}

/* get_battleObjectExtraVar1(r5 = battle object) -> r0
 * Returns the second extra variable slot (index 1) of the battle object. */
Next get_battleObjectExtraVar1(void) {
    R0 = battle_object_extra_var(G(BattleObject, R5), 1);
    RETURN_TO_CALLER();
}
