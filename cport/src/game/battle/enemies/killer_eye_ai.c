/*
 * battle/enemies/killer_eye_ai.c
 * The AI of the virus KillrEye.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_attackUpdateHitDispatch ── */
BattleOverResult check_battle_over(void);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
u32 object_read_flags(BattleObject *object);
AttackHitClearResult clear_attack_hit_state8(Rec_clear_attack_hit_state8_attack *attack, u32 hitValue);
bool free_attack_aux_objects(BattleObject *battleObject);
AttackStepResult_sub_810B8EC ai_attack_step_sub_810B8EC(u32 r1, AIData *ai_data, BattleObject *obj,
                                                        AIAttackVars *attack);
u32 tick_diagonal_sweep_attack(u32 result, u32 sound_param, AIData *ai_data, BattleObject *object,
                               AIAttackVars *attack);
u32 ai_attack_anim_cycle(BattleObject *battle_obj, AIAttackVars *ai_vars);
void exit_attack_state_after_delay(AIAttackVars *attack, bool keep_animation, BattleObject *object);

enum {
    EXTRA_VAR_ABORT_REQUEST = 28, /* extra-variable byte: nonzero ends the attack at once */
    OBJ_FLAG_ATTACK_BIT = 0x40,   /* cleared when the attack is cut short */
    OBJ_FLAGS_INTERRUPT = 0xA000  /* either one sends the attack to HIT_STATE_ANIM_CYCLE */
};

/* AttackStep is used as a byte offset into the handler table at off_810B8DC. */
enum {
    HIT_STATE_FRONT_PANEL_STRIKE = 0,
    HIT_STATE_DIAGONAL_SWEEP = 4,
    HIT_STATE_ANIM_CYCLE = 8,
    HIT_STATE_DELAYED_EXIT = 12
};

/* The value the dispatch leaves for its caller, in the form the front-panel strike step returns it. */
typedef AttackStepResult_sub_810B8EC HitUpdateResult;

/* Per-frame update of an AI attack: honour an abort request, divert to the
 * animation-cycle state if the object was interrupted, then run the handler
 * for the current state. Does nothing when the battle-over check is nonzero. */
static HitUpdateResult update_attack_hit_state(u32 sound_param, AIData *ai_data, BattleObject *obj,
                                               AIAttackVars *vars) {
    BattleOverResult battle_check = check_battle_over();
    if (battle_check.result != 0) {
        return (HitUpdateResult){battle_check.lastByte};
    }

    if (obj->ExtraVars[EXTRA_VAR_ABORT_REQUEST] != 0) {
        obj->ExtraVars[EXTRA_VAR_ABORT_REQUEST] = 0;
        clear_object_flags(OBJ_FLAG_ATTACK_BIT, obj);
        ExitAttackResult exit_result = exit_attack_state_object_exitAttackState(obj);
        return (HitUpdateResult){exit_result.ai_or_collision_data};
    }

    if ((object_read_flags(obj) & OBJ_FLAGS_INTERRUPT) != 0 && vars->StepAndInitFlag != HIT_STATE_ANIM_CYCLE) {
        clear_attack_hit_state8((Rec_clear_attack_hit_state8_attack *)obj->ExtraBytes64, HIT_STATE_ANIM_CYCLE);
        free_attack_aux_objects(obj);

        obj->CurAnim = 1;
        vars->StepAndInitFlag = HIT_STATE_ANIM_CYCLE;
        sound_param = clear_object_flags(OBJ_FLAG_ATTACK_BIT, obj).flags;
        vars->StepInitialized = 0;
    }

    u32 state = vars->AttackStep;
    u32 handler_address = off_810B8DC[state / sizeof(*off_810B8DC)];

    switch (state) {
    case HIT_STATE_FRONT_PANEL_STRIKE:
        return ai_attack_step_sub_810B8EC(handler_address, ai_data, obj, vars);
    case HIT_STATE_DIAGONAL_SWEEP:
        return (HitUpdateResult){tick_diagonal_sweep_attack(handler_address, sound_param, ai_data, obj, vars)};
    case HIT_STATE_ANIM_CYCLE:
        return (HitUpdateResult){ai_attack_anim_cycle(obj, vars)};
    case HIT_STATE_DELAYED_EXIT:
        exit_attack_state_after_delay(vars, true, obj);
        break;
    default: /* past the table: out of domain */
        break;
    }
    return (HitUpdateResult){handler_address};
}

/* ai_attackUpdateHitDispatch(r4 = AI data, r5 = battle object, r7 = AI attack vars) */
Next ai_attackUpdateHitDispatch(void) {
    u32 object = R5, saved_r7 = R7;
    R1 = update_attack_hit_state(R2, G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7)).r1;
    R5 = object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackFrontPanelStrikeStep_810B8EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline void call_object_setCounterTime_sub_810B8EC(u32 value, BattleObject *obj) {
    set_counter_time(value, obj, 0);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_810B8EC(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

attack_hit_front_panel_result attack_hit_front_panel(BattleObject *object, AIAttackVars *attackVars);
u32 active_attack_target_byte(BattleObject *object);
AttackHitClearResult clear_attack_hit_state8(Rec_clear_attack_hit_state8_attack *attack, u32 hitValue);
void set_anim_from_attack_boost_battle_setAnimFromAttackBoost(BattleObject *object, AIAttackVars *attack_vars);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);
void set_anim_from_attack_boost(AIAttackVars *attack_vars, BattleObject *battle_object);

enum {
    PHASE_WINDUP = 0,                                                 /* waiting to hit the front panel */
    PHASE_STRIKE = 1,                                                 /* the hit is out, watching for a target */
    STRIKE_COUNTER_TIME_ai_attackFrontPanelStrikeStep_810B8EC = 0x10, /* counter time set when the hit starts */
    STRIKE_ATTACK_STEP_ANIM = 4,                                      /* attack step written when a target is active */
    STRIKE_OBJECT_FLAG = 0x40                                         /* object flag cleared when the attack ends */
};

/* One step of the AI front-panel strike, with its phase kept in StepInitialized.
 * Wind-up: wait for the step timer, then hit the front panel.
 * Strike: with no active target, count down and end the attack when the timer
 * runs out. With a target, end the hit, change animation and restart the phases.
 * The returned value is step_value unless the step produces a new one. */
AttackStepResult_sub_810B8EC ai_attack_step_sub_810B8EC(u32 step_value, AIData *ai_data, BattleObject *obj,
                                                        AIAttackVars *attack) {
    if (attack->StepInitialized == PHASE_WINDUP) {
        if (--attack->StepTimer == 0) {
            attack_hit_front_panel_result hit;

            attack->StepInitialized = PHASE_STRIKE;
            attack->StepTimer = byte_810BBE0[ai_data->Version_16];

            call_object_setCounterTime_sub_810B8EC(STRIKE_COUNTER_TIME_ai_attackFrontPanelStrikeStep_810B8EC, obj);
            hit = attack_hit_front_panel(obj, attack);
            /* keep the spawned attack object for the following steps */
            hit.object->ExtraWord64 = hit.spawnedObject;
            step_value = offsetof(BattleObject, ExtraWord64);
        }
    } else {
        step_value = active_attack_target_byte(obj);

        if (step_value == 0) {
            if (--attack->StepTimer == 0) {
                clear_attack_hit_state8((Rec_clear_attack_hit_state8_attack *)obj->ExtraBytes64, step_value);
                set_anim_from_attack_boost_battle_setAnimFromAttackBoost(obj, attack);

                attack->StepTimer = 0;
                call_object_clearFlag_sub_810B8EC(STRIKE_OBJECT_FLAG, obj);

                step_value = exit_attack_state_object_exitAttackState_801171C(obj).ai_or_collision_data;
            }
        } else {
            u32 version;

            clear_attack_hit_state8((Rec_clear_attack_hit_state8_attack *)obj->ExtraBytes64, step_value);
            set_anim_from_attack_boost(attack, obj);

            version = ai_data->Version_16;
            step_value = version;
            attack->StepTimer = byte_810BBE8[version];
            attack->StepAndInitFlag = STRIKE_ATTACK_STEP_ANIM;
            attack->StepInitialized = PHASE_WINDUP;
        }
    }

    return (AttackStepResult_sub_810B8EC){step_value};
}

/* ai_attackFrontPanelStrikeStep_810B8EC: AI attack step. Inputs r1 (pass-through), r4, r5, r7; outputs r1 and r5. */
Next ai_attackFrontPanelStrikeStep_810B8EC(void) {
    u32 aiData = R4, object = R5, savedScratch = R6;
    R1 = ai_attack_step_sub_810B8EC(R1, G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7)).r1;
    R4 = aiData;
    R5 = object;
    R6 = savedScratch;
    RETURN_TO_CALLER();
}

/* ── ai_attackDiagonalSweepStep_810B964 ── */
PanelSweepExit ai_attack_diagonal_panel_sweep(AIData *aiData, BattleObject *object, AIAttackVars *vars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

void set_anim_from_attack_boost_battle_setAnimFromAttackBoost(BattleObject *object, AIAttackVars *attack_vars);
/* generated wrapper: battle_setAnimFromAttackBoost calls its typed function set_anim_from_attack_boost_battle_setAnimFromAttackBoost directly (C values, no guest registers) */
static inline BattleObject *call_battle_setAnimFromAttackBoost_sub_810B964(BattleObject *object,
                                                                           AIAttackVars *attack_vars) {
    set_anim_from_attack_boost_battle_setAnimFromAttackBoost(object, attack_vars);
    return object;
}

bool free_attack_aux_objects(BattleObject *battleObject);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

enum {
    SFX_DIAGONAL_SWEEP = 0x19A,
    SWEEP_RECOVER_FRAMES = 0x78,
    ATTACK_END_CLEAR_FLAGS = 0x40, /* ObjectFlags1 bit dropped when the attack ends */
    ATTACK_END_ATTACK_STEP_ai_attackDiagonalSweepStep_810B964 = 0xC
};

/* Diagonal-sweep attack timing (ai_attackDiagonalPanelSweep wind-up, then the attack animation).
 * sound_param is the value the sweep sound is queued with.
 * Returns the sweep's exit panel row if it swept, the object's collision data if the attack
 * ended, else the value passed in. */
u32 tick_diagonal_sweep_attack(u32 result, u32 sound_param, AIData *ai_data, BattleObject *object,
                               AIAttackVars *attack) {
    /* Wind-up: until the sweep has happened (StepInitialized == 0), count down, then sweep. */
    if (attack->StepInitialized == 0) {
        if (--attack->StepTimer != 0) {
            return result;
        }

        PanelSweepExit sweep = ai_attack_diagonal_panel_sweep(ai_data, object, attack);
        result = sweep.panel_y;
        play_sound_effect(SFX_DIAGONAL_SWEEP, sound_param);

        attack->StepTimer = SWEEP_RECOVER_FRAMES;
        attack->StepInitialized = 1;
    }

    /* Attack stage: count down; when it runs out, play the attack animation, free the aux
     * objects, clear the flag, and arm the attack step. */
    if (--attack->StepTimer != 0) {
        return result;
    }

    attack->StepTimer = attack->AttackDuration;

    BattleObject *anim = call_battle_setAnimFromAttackBoost_sub_810B964(object, attack);
    free_attack_aux_objects(anim);
    ObjectFlagsResult cleared = clear_object_flags(ATTACK_END_CLEAR_FLAGS, anim);
    attack->StepAndInitFlag = ATTACK_END_ATTACK_STEP_ai_attackDiagonalSweepStep_810B964;
    return cleared.collision_data;
}

Next ai_attackDiagonalSweepStep_810B964(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    R1 = tick_diagonal_sweep_attack(R1, R2, G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = entryR4, R5 = entryR5, R6 = entryR6, R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackAnimCycle ── */
u32 object_read_flags(BattleObject *object);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
PanelRefreshResult refresh_battle_object_panel(BattleObject *battleObj, AIAttackVars *attackVars);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* ai_attackAnimCycle (0810B9AA): one step of the AI attack-animation cycle. */

#define ATTACK_FLAG_MASK     0xA000u /* object flags that keep the animation cycle running */
#define FRAME_FLAG_MASK      0x80u   /* sprite frame attribute that triggers the next animation */
#define ATTACK_ELEMENT_COUNT 4       /* the element index wraps back to 0 after 4 */

/* Returns the animation it set, the frame attribute mask when the frame is not flagged,
 * or the data pointer value handed back by the attack-state exit. */
u32 ai_attack_anim_cycle(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    if ((object_read_flags(battle_obj) & ATTACK_FLAG_MASK) == 0) {
        /* No attack flag: reset the element and leave the attack state. */
        ai_vars->StepInitialized = 0;
        refresh_battle_object_panel(battle_obj, ai_vars);
        return exit_attack_state_object_exitAttackState_801171C(battle_obj).ai_or_collision_data;
    }

    u32 frame_attributes = read_sprite_frame_params((ObjectHeader *)battle_obj).attr_flags;
    if ((frame_attributes & FRAME_FLAG_MASK) == 0) {
        return FRAME_FLAG_MASK;
    }

    /* Frame flagged: play the animation for the current element, then advance the element. */
    u32 element = ai_vars->StepInitialized;
    u32 anim = dword_810B9E8[element];
    battle_obj->CurAnim = anim;

    u32 next_element = element + 1;
    if (next_element == ATTACK_ELEMENT_COUNT) {
        next_element = 0;
    }
    ai_vars->StepInitialized = next_element;

    return anim;
}

Next ai_attackAnimCycle(void) {
    R1 = ai_attack_anim_cycle(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_pickAttackAnim ── */
/* ai_pickAttackAnim: 0810B9EC-0810BA28
 * Looks up the attack animation for the object's current index in the
 * attack-animation table. If the table entry is not the "keep" marker, it
 * becomes the object's current animation. Then the boost index is copied into
 * byte 0x63 of the object. The original preserves r4-r7 and returns no value. */
enum {
    ANIM_KEEP_CURRENT = 0xFF /* table entry: leave the current animation as it is */
};

void pick_attack_anim(BattleObject *battleObj, AIAttackVars *attackVars) {
    u32 animIndex = battleObj->ExtraByte63;
    u32 boost = attackVars->AttackBoost2;
    u8 *animList = off_810BA10[animIndex];
    u32 anim = animList[boost];
    if (anim != ANIM_KEEP_CURRENT) {
        battleObj->CurAnim = anim;
    }
    /* Re-read the boost index: the store above may have overwritten it. */
    battleObj->ExtraByte63 = attackVars->AttackBoost2;
}

/* ai_pickAttackAnim(r5 = battle object, r7 = attack vars) */
Next ai_pickAttackAnim(void) {
    pick_attack_anim(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_setAnimFromAttackBoost ── */
#define ATTACK_BOOST_KEEP_ANIM 0xFF /* table entry: leave the animation as it is */

/* Pick the battle object's animation from the attack's boost level. */
void set_anim_from_attack_boost_battle_setAnimFromAttackBoost(BattleObject *object, AIAttackVars *attack_vars) {
    u8 boost = attack_vars->AttackBoost2;
    u8 anim = dword_810BA3C[boost];

    if (anim != ATTACK_BOOST_KEEP_ANIM) {
        object->CurAnim = anim;
    }
}

/* battle_setAnimFromAttackBoost(r5 = battle object, r7 = AI attack vars) */
Next battle_setAnimFromAttackBoost(void) {
    set_anim_from_attack_boost_battle_setAnimFromAttackBoost(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_setAnimFromAiAttackVar ── */
#define NO_ANIM_CHANGE 0xFF

/* Set the battle object's animation according to the attack's second boost value.
 * The table at dword_810BA54 maps that value to an animation number;
 * an entry of 0xFF means the current animation is kept. */
void set_anim_from_attack_boost(AIAttackVars *attack_vars, BattleObject *battle_object) {
    u8 boost = attack_vars->AttackBoost2;
    u8 anim = dword_810BA54[boost]; /* Boost-to-animation lookup table */

    if (anim != NO_ANIM_CHANGE) {
        battle_object->CurAnim = anim;
    }
}

/* battle_setAnimFromAiAttackVar(r5 = battle object, r7 = AI attack vars) */
Next battle_setAnimFromAiAttackVar(void) {
    set_anim_from_attack_boost(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attackHitFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackHitFrontPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnObject9FResult spawn_object_9f(u32 panel_x, u32 panel_y, u32 element, u32 *owner_slot, u32 spawn_r4,
                                    BattleObject *parent, u32 damage);
typedef struct {
    u32 spawnedObject;
    u32 spawnedInfo;
} call_battle_spawnObject9F_result;
/* generated wrapper: battle_spawnObject9F calls its typed function spawn_object_9f directly (C values, no guest registers) */
static inline call_battle_spawnObject9F_result call_battle_spawnObject9F(u32 panel_x, u32 panel_y, u32 element,
                                                                         u32 *owner_slot, u32 spawn_r4,
                                                                         BattleObject *parent, u32 damage) {
    SpawnObject9FResult result = spawn_object_9f(panel_x, panel_y, element, owner_slot, spawn_r4, parent, damage);
    return (call_battle_spawnObject9F_result){result.object, result.out3};
}

/* Result of attack_hit_front_panel: the spawned object's two words, and the battle object (unchanged). */

/* Spawns a hit object on the panel in front of the attacking object.
 * The panel offset from the table at A_dword_810BA90 is indexed by AttackBoost2
 * and read as signed bytes. Damage (low half) and extra damage (high half) are
 * packed into one word and passed to the spawn call. */
attack_hit_front_panel_result attack_hit_front_panel(BattleObject *object, AIAttackVars *attackVars) {
    u32 damageWord = attackVars->Damage | (attackVars->ExtraDamage << 16);

    /* Start from the panel in front of the object, then offset by its panel position. */
    u32 frontDirection = call_object_getFrontDirection_ai_attackHitFrontPanel(object);
    u32 panelX = frontDirection + object->PanelX;

    u32 attackBoost2 = attackVars->AttackBoost2;
    u32 panelY = dword_810BA90[attackBoost2] + object->PanelY;

    u32 element = object->Element;

    /* Spawn the hit object; the link offset points into the battle object. */
    call_battle_spawnObject9F_result spawn =
        call_battle_spawnObject9F(panelX, panelY, element, &object->ExtraWord64, attackBoost2, object, damageWord);

    attack_hit_front_panel_result result;
    result.spawnedObject = spawn.spawnedObject;
    result.spawnedInfo = spawn.spawnedInfo;
    result.object = object;
    return result;
}

/* ai_attackHitFrontPanel: battle object and attack vars in, spawned object and info out.
 * The spawn call's wrapper overwrites two scratch registers, so save them first and
 * restore them before returning, as the original's push/pop does. */
Next ai_attackHitFrontPanel(void) {
    u32 savedScratchA = R4, savedScratchB = R6;
    attack_hit_front_panel_result result = attack_hit_front_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.spawnedObject;
    R5 = (u32)(uintptr_t)result.object;
    R4 = savedScratchA;
    R6 = savedScratchB;
    RETURN_TO_CALLER();
}

/* ── ai_hasActiveAttackTarget ── */

/* Check whether the object has an attack target that is still active.
 * Returns the record's active byte, or 0 if the object has no target record. */
u32 active_attack_target_byte(BattleObject *object) {
    Rec_active_attack_target_byte_target *target = (Rec_active_attack_target_byte_target *)object->ExtraBytes64;
    if (target == 0) {
        return 0;
    }
    return target->unk_66;
}

/* ai_hasActiveAttackTarget(r5 = battle object) -> Z clear if there is an active target; r1 = active byte */
Next ai_hasActiveAttackTarget(void) {
    R1 = active_attack_target_byte(G(BattleObject, R5));
    SET_FLAGS_NZ(R1 != 0);
    RETURN_TO_CALLER();
}

/* ── ai_attackDiagonalPanelSweep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackDiagonalPanelSweep(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

LinkedSpawnResult_battle_spawnLinkedObjectA0 spawn_linked_object_a0(u32 panelX, u32 panelY, u32 element, u32 *linkSlot,
                                                                    u32 spawnArg, BattleObject *parent, u32 damageWord);

/* Diagonal panel sweep (AI attack).
 * Spawns a hit object on each panel along a diagonal, stepping the sweep one panel
 * at a time until it leaves the field (rows 0 and 4 are off the 3-row battlefield)
 * or reaches the alliance's edge column. */

enum {
    SWEEP_COLUMN_VAR = 29,    /* extra variable: current panel column */
    SWEEP_ROW_VAR = 30,       /* extra variable: current panel row */
    SWEEP_HIT_COUNT_VAR = 31, /* extra variable: hit objects spawned so far */
    ROW_BELOW_FIELD = 4,      /* first row past the bottom of the field */
    HIT_DELAY_PER_PANEL = 3   /* added to the spawn argument's delay byte for each panel */
};

PanelSweepExit ai_attack_diagonal_panel_sweep(AIData *aiData, BattleObject *object, AIAttackVars *vars) {
    /* Latch the attack's timing and damage into the attacker's vars. */
    vars->TimerOrCycles = aiData->Version_16;
    u32 damage = vars->Damage;
    u32 extraDamage = vars->ExtraDamage;
    object->ExtraWord80 = damage | (extraDamage << 16);
    /* The hit objects are linked into consecutive word slots of the attacker. */
    object->ExtraWords84 = &object->ExtraWord68;
    object->ExtraVars[SWEEP_HIT_COUNT_VAR] = 0;

    /* Start the sweep on the panel in front of the attacker. */
    u32 frontDir = call_object_getFrontDirection_ai_attackDiagonalPanelSweep(object);
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    s32 rowStep = dword_810BB58[vars->AttackBoost2];
    object->ExtraVars[SWEEP_COLUMN_VAR] = frontDir + panelX;
    object->ExtraVars[SWEEP_ROW_VAR] = panelY + rowStep;

    for (;;) {
        u32 column = object->ExtraVars[SWEEP_COLUMN_VAR];
        u32 row = object->ExtraVars[SWEEP_ROW_VAR];

        /* Off the top or bottom of the battlefield: stop. */
        if (row == 0 || row == ROW_BELOW_FIELD) {
            return (PanelSweepExit){row, (uintptr_t)object, (uintptr_t)vars};
        }

        /* Reached this alliance's edge column: stop. */
        u32 edgeColumn = dword_810BB60[object->Alliance];
        if (column == edgeColumn) {
            return (PanelSweepExit){row, (uintptr_t)object, (uintptr_t)vars};
        }

        /* Spawn a hit object on this panel. */
        u32 element = object->Element;
        u32 *linkSlot = object->ExtraWords84;
        u32 hitCount = object->ExtraVars[SWEEP_HIT_COUNT_VAR];
        u32 boost = vars->AttackBoost2;
        u32 timer = vars->TimerOrCycles;
        u32 spawnArg = boost | ((HIT_DELAY_PER_PANEL * hitCount) << 8) | (timer << 16);
        u32 damageWord = object->ExtraWord80;

        spawn_linked_object_a0(column, row, element, linkSlot, spawnArg, object, damageWord);

        /* Advance the link slot and move the sweep to the next panel. */
        object->ExtraWords84++;

        u32 columnStep = call_object_getFrontDirection_ai_attackDiagonalPanelSweep(object);
        object->ExtraVars[SWEEP_COLUMN_VAR] += columnStep;

        s32 nextRowStep = dword_810BB58[vars->AttackBoost2];
        object->ExtraVars[SWEEP_ROW_VAR] += nextRowStep;

        object->ExtraVars[SWEEP_HIT_COUNT_VAR]++;
    }
}

/* Thin adapter. The spawner call clobbers r4 and r6, which the original preserves,
 * so they are saved on entry and restored before returning. The statements are
 * grouped with the comma operator to stay within the adapter's statement limit. */
Next ai_attackDiagonalPanelSweep(void) {
    u32 entryR4 = R4, entryR6 = R6;
    PanelSweepExit sweep = ai_attack_diagonal_panel_sweep(G(AIData, entryR4), G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = sweep.panel_y, R5 = sweep.object, R7 = sweep.vars;
    R4 = entryR4, R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── ai_attackFreeAuxObjects ── */
bool release_object_battle_releaseObject_80D9532(BattleObject *object);

enum {
    AUX_OBJECT_COUNT = 5,
};

/* ExtraVars of an attacking object, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    BattleObject *AuxObjects[AUX_OBJECT_COUNT];
} AttackAuxExtraVars;

/* Release the five auxiliary objects belonging to this attack.
 * Returns the last release's result: true if that slot held no object. */
bool free_attack_aux_objects(BattleObject *battleObject) {
    AttackAuxExtraVars *extraVars = (AttackAuxExtraVars *)battleObject->ExtraVars;
    bool wasNull = false;

    for (u32 slot = 0; slot < AUX_OBJECT_COUNT; slot++) {
        wasNull = release_object_battle_releaseObject_80D9532(extraVars->AuxObjects[slot]);
    }
    return wasNull;
}

Next ai_attackFreeAuxObjects(void) {
    bool wasNull = free_attack_aux_objects(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attackCleanupAndRunAI ── */
AttackHitClearResult clear_attack_hit_state8(Rec_clear_attack_hit_state8_attack *attack, u32 hitValue);
bool free_attack_aux_objects(BattleObject *battleObject);
AiInitResult battleObject_initAndRunAI(BattleObject *obj, u32 aiData, u32 attackVars, u32 collisionData);

enum {
    AI_RUN_GATE_FLAG = 0x800 /* object flag that the standard AI runner tests last */
};

/* ai_attackCleanupAndRunAI: 0810BBF6-0810BC10 THUMB, bn6f asm31.s:190625
 *
 * If the object's phase is not yet initialized, clear its attack hit state and
 * free the attack's auxiliary objects first, then run the object's AI. The AI
 * call always runs. */
static AiInitResult attack_cleanup_and_run_ai(BattleObject *object, u32 aiData, u32 attackVars, u32 collisionData,
                                              u32 hitValue) {
    if (object->PhaseInitialized == 0) {

        clear_attack_hit_state8((Rec_clear_attack_hit_state8_attack *)object->ExtraObject64, hitValue);
        free_attack_aux_objects(object);
    }

    return battleObject_initAndRunAI(object, aiData, attackVars, collisionData);
}

/* ai_attackCleanupAndRunAI(r4, r5, r7, r8; r10 = toolkit) -> r1, r5 */
Next ai_attackCleanupAndRunAI(void) {
    AiInitResult result = attack_cleanup_and_run_ai(G(BattleObject, R5), R4, R7, R8, R1);
    R1 = AI_RUN_GATE_FLAG;
    R5 = (u32)(uintptr_t)result.objectAddr;
    RETURN_TO_CALLER();
}

/* ── ai_attackCleanupPhase ── */
AttackHitClearResult clear_attack_hit_state8(Rec_clear_attack_hit_state8_attack *attack, u32 hitValue);
bool free_attack_aux_objects(BattleObject *battleObject);
PendingCommitResult commit_pending_state(u32 ai_data, BattleObject *object, u32 ai_state, u32 collision_data,
                                         bool overflow);

enum {
    /* object flag the pending-state commit waits on; its result is tested against it */
    CLEANUP_COMMIT_HOLD_FLAG = 0x10000
};

/* Cleanup phase of an attack AI: on the first frame of the phase, clear the
 * attack's hit state and free its auxiliary objects; then commit any pending
 * object state every frame. Returns the commit's result. */
static PendingCommitResult attack_cleanup_phase(u32 aiData, BattleObject *obj, u32 attackState, u32 collisionData) {
    if (obj->PhaseInitialized == 0) {
        /* the hit value only comes back in the result, which is not used here */
        clear_attack_hit_state8((Rec_clear_attack_hit_state8_attack *)obj->ExtraBytes64, 0);
        free_attack_aux_objects(obj);
    }
    return commit_pending_state(aiData, obj, attackState, collisionData, false);
}

Next ai_attackCleanupPhase(void) {
    PendingCommitResult result = attack_cleanup_phase(R4, G(BattleObject, R5), R7, R8);
    R1 = CLEANUP_COMMIT_HOLD_FLAG;
    u32 overflow_operand = (u32)result.overflow << 30;
    RETURN_TO_CALLER();
}

/* ── ai_attackInitClearHitAndAux ── */
AttackHitClearResult clear_attack_hit_state8(Rec_clear_attack_hit_state8_attack *attack, u32 hitValue);
bool free_attack_aux_objects(BattleObject *battleObject);
HoverBobResult hover_bob_update(BattleObject *object, u32 attack_vars, u32 collision_address);

/* Run one frame of an attack's hover-bob. On the first frame of the phase,
 * first clear the attack's hit state and free its auxiliary objects. */
static HoverBobResult attack_init_clear_hit_and_aux(BattleObject *object, u32 hit_value, u32 attack_vars,
                                                    u32 collision_address) {
    if (object->PhaseInitialized == 0) {
        clear_attack_hit_state8((Rec_clear_attack_hit_state8_attack *)object->ExtraWords64, hit_value);
        free_attack_aux_objects(object);
    }

    return hover_bob_update(object, attack_vars, collision_address);
}

/* ai_attackInitClearHitAndAux(r5 = battle object, r7, r8) */
Next ai_attackInitClearHitAndAux(void) {
    u32 saved_r4 = R4;
    HoverBobResult result = attack_init_clear_hit_and_aux(G(BattleObject, R5), R1, R7, R8);
    R1 = result.collision_flags;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_tryUseChipAction_810BC44 ── */
BattleOverResult check_battle_over(void);
u32 object_read_flags(BattleObject *object);
chip_attack_result battle_tryStartChipAttack(BattleObject *object, AIAttackVars *attack_vars);
u32 wait_then_script4(AIData *ai_data, AIState *ai_state);
u32 ai_startAttack_body(u32 obj, AIState *state, AIAttackVars *attackVars);
KillrEyeStepOutcome killr_eye_step(BattleObject *object, u8 *ai_script_id, AIAttackVars *attack_vars);

/* Battle AI: one step of the chip-use decision for the current object. */

enum {
    OBJ_ANIM_CHIP_ATTACK = 1,       /* CurAnim set when the flagged object enters the attack script */
    OBJ_FLAGS_SCRIPT_PATH = 0xA000, /* object flags that route to the attack script */

    /* handler table off_810BC94, indexed by the script id as a byte offset */
    STEP_WAIT_THEN_SCRIPT4 = 0,
    STEP_START_ATTACK_battle_tryUseChipAction_810BC44 = 4,
    STEP_KILLR_EYE = 8
};

/* object_address is the current object's address as the attack starter takes and returns it.
 * last_value receives the last detail value the step leaves for the caller. */
static void try_use_chip_action(BattleObject *obj, AIData *ai_data, AIState *ai, AIAttackVars *attack_vars,
                                u32 *object_address, u32 *last_value) {
    /* Nothing to do while the battle check returns nonzero. */
    BattleOverResult battle = check_battle_over();
    if (battle.result != 0) {
        *last_value = battle.lastByte;
        return;
    }

    /* Clear the pending byte if it is set. */
    u8 *pending = (u8 *)&obj->ExtraWord7c;
    if (*pending != 0) {
        *pending = 0;
    }

    if ((object_read_flags(obj) & OBJ_FLAGS_SCRIPT_PATH) != 0) {
        /* Flagged object: switch to the killrEye script unless already on it. */
        if (ai->ScriptId != AI_SCRIPT_ATTACK) {
            obj->CurAnim = OBJ_ANIM_CHIP_ATTACK;
            ai->ScriptId = AI_SCRIPT_ATTACK;
            *(u16 *)&obj->ExtraWord88 = 0;
        }
    } else {
        /* Otherwise try to start a chip attack; stop if it reports nonzero. */
        chip_attack_result attack = battle_tryStartChipAttack(obj, attack_vars);
        if (attack.started != 0) {
            *last_value = attack.chip_stat_or_min_frames;
            return;
        }
    }

    /* Run the handler for the current script id (reloaded, since it may have changed). */
    u32 script_id = ai->ScriptId;
    *last_value = off_810BC94[script_id / sizeof(*off_810BC94)];
    switch (script_id) {
    case STEP_WAIT_THEN_SCRIPT4:
        *last_value = wait_then_script4(ai_data, ai);
        break;
    case STEP_START_ATTACK_battle_tryUseChipAction_810BC44:
        *object_address = ai_startAttack_body(*object_address, ai, attack_vars);
        break;
    case STEP_KILLR_EYE: {
        KillrEyeStepOutcome outcome = killr_eye_step(obj, &ai->ScriptId, attack_vars);
        *last_value = outcome.detail;
        break;
    }
    default: /* past the handler table: out of domain */
        break;
    }
}

Next battle_tryUseChipAction_810BC44(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r5 = R5, saved_r7 = R7;
    try_use_chip_action(G(BattleObject, R5), G(AIData, R4), G(AIState, R6), G(AIAttackVars, R7), &R5, &R1);
    R4 = saved_r4;
    R6 = saved_r6;
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_waitThenScript4 ── */
/* ai_waitThenScript4 — AI state handler that counts a delay, then hands control
 * to script 4. r4 = AI data (holds the version byte selecting the delay table),
 * r6 = AI state (timer + script id).
 *
 * Each call increments the state's timer. Once the timer reaches the per-version
 * threshold from byte_810BBD8, the timer is reset to 0 and the AI's script id is
 * set to 4. r1 always carries the threshold value on return (the original never
 * rewrites it after the table load); flags and r0/r2 are clobbered freely. */
u32 wait_then_script4(AIData *ai_data, AIState *ai_state) {
    u32 timer = ai_state->Timer + 1;
    ai_state->Timer = timer;

    u32 threshold = byte_810BBD8[ai_data->Version_16];

    if ((s32)timer >= (s32)threshold) {
        ai_state->Timer = 0;
        ai_state->ScriptId = AI_SCRIPT_WAIT;
    }
    return threshold;
}

Next ai_waitThenScript4(void) {
    R1 = wait_then_script4(G(AIData, R4), G(AIState, R6));
    RETURN_TO_CALLER();
}

/* ── ai_startAttack ── */
bool object_can_move(BattleObject *object);
u32 sweep_target_col(BattleObject *obj);
void remap_attack_column(BattleObject *object);
void pick_attack_anim(BattleObject *battleObj, AIAttackVars *attackVars);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    ENEMY_ATTACK_ACTION = 10 /* battle object action that carries out the attack */
};

typedef struct {
    u32 object;
    u32 blockingFlags; /* immobile flag mask if the object can't move, else 0 */
} StartAttackResult;

/* If the object can move, set up its attack: read each attack variable from a
 * per-version table, then set the target column, the attack animation and the
 * attack action. The script id is cleared whether or not the object can move. */
static StartAttackResult start_attack_ai_startAttack(BattleObject *object, AIState *state, AIAttackVars *attackVars) {
    StartAttackResult result = {(uintptr_t)object, OBJECT_IMMOBILE_FLAGS};

    if (object_can_move(object)) {
        u32 version = object->AIDataPtr->Version_16;

        attackVars->AttackDuration = byte_810BBF0[version];
        attackVars->Damage = byte_810BBC8[version];
        attackVars->ExtraDamage = byte_810BBD0[version];

        attackVars->AttackBoost2 = sweep_target_col(object);
        remap_attack_column(object);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        pick_attack_anim(object, attackVars);

        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
        set_attack_zero(ENEMY_ATTACK_ACTION, object);
        result.blockingFlags = 0;
    }

    state->ScriptId = 0;
    return result;
}

/* ai_startAttack: start an enemy attack. Returns the object. */
u32 ai_startAttack_body(u32 obj, AIState *state, AIAttackVars *attackVars) {
    return start_attack_ai_startAttack((BattleObject *)(uintptr_t)obj, state, attackVars).object;
}

Next ai_startAttack(void) {
    StartAttackResult result = start_attack_ai_startAttack(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R1 = result.blockingFlags;
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── ai_killrEyeStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_killrEyeStep(BattleObject *object) {
    return object_read_flags(object);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
PanelRefreshResult refresh_battle_object_panel(BattleObject *battleObj, AIAttackVars *attackVars);

enum {
    EYE_EXPOSED_FLAGS = 0xA000,    /* object flags: the eye is exposed */
    FRAME_ATTR_ADVANCE_EYE = 0x80, /* frame attribute bit: step to the next eye animation */
    EYE_CYCLE_STEPS = 4,           /* entries in the eye animation cycle */
    PANEL_REFRESH_LEFTOVER = 0x62  /* value the panel refresh leaves for the caller */
};

/* What the step leaves for its caller. */

/* ai_killrEyeStep (0810BCFC): killer-eye AI step.
 * While the eye is exposed, a frame with the advance bit set shows the next animation of the
 * 4-entry cycle (wrapping to 0). Otherwise the cycle restarts, the panel pick is refreshed
 * and the AI script id is cleared. */
KillrEyeStepOutcome killr_eye_step(BattleObject *object, u8 *ai_script_id, AIAttackVars *attack_vars) {
    KillrEyeStepOutcome outcome;
    u16 *cycle_step = (u16 *)&object->ExtraWord88;

    if ((call_object_getFlag_ai_killrEyeStep(object) & EYE_EXPOSED_FLAGS) == 0) {
        *cycle_step = 0;
        PanelRefreshResult refresh = refresh_battle_object_panel(object, attack_vars);
        *ai_script_id = 0;

        outcome.detail = PANEL_REFRESH_LEFTOVER;
        /* zero result; carry only if the picked panel row is 0 */
        outcome.flag_lhs = refresh.panelY == 0;
        return outcome;
    }

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);

    if ((frame.attr_flags & FRAME_ATTR_ADVANCE_EYE) == 0) {
        outcome.detail = FRAME_ATTR_ADVANCE_EYE;
        /* zero result with carry set */
        outcome.flag_lhs = 1;
        return outcome;
    }

    /* Show the animation for this step of the cycle, then move on to the next step. */
    u32 step = *cycle_step;
    u32 anim = byte_810BD3C[step];
    object->CurAnim = anim;

    u32 next_step = step + 1;
    /* flags of comparing the new step with the cycle length */
    outcome.flag_lhs = next_step;
    if (next_step == EYE_CYCLE_STEPS) {
        next_step = 0;
    }
    *cycle_step = next_step;

    outcome.detail = offsetof(BattleObject, ExtraWord88);
    return outcome;
}

Next ai_killrEyeStep(void) {
    KillrEyeStepOutcome outcome = killr_eye_step(G(BattleObject, R5), G(u8, R6), G(AIAttackVars, R7));
    R1 = outcome.detail;
    RETURN_TO_CALLER();
}

/* ── battle_objectIsOffStoredPanel ── */

/* Check whether a battle object has moved away from its stored panel. */
StoredPanelCheck check_off_stored_panel(Rec_check_off_stored_panel_object *object) {
    StoredPanelCheck check;
    u32 panel_x;

    check.stored_x = object->unk_60;
    check.stored_y = object->unk_61;
    panel_x = object->PanelX;
    check.panel_y = object->PanelY;
    check.is_off_panel = panel_x != check.stored_x || check.panel_y != check.stored_y;
    return check;
}

Next battle_objectIsOffStoredPanel(void) {
    StoredPanelCheck check = check_off_stored_panel(G(Rec_check_off_stored_panel_object, R5));
    R0 = check.is_off_panel;
    R1 = check.panel_y;
    SET_FLAGS_ADD(R0, 0); /* the final `mov r0, r4` also clears C and V */
    RETURN_TO_CALLER();
}

/* ── ai_remapAttackColumnByRow ── */

/* Rewrites the object's attack column through the ROM table for its panel row.
 * The table at A_off_810BD7C holds one pointer per row (rows 1..3); each points
 * to a byte map from the current column to the remapped column. */
void remap_attack_column(BattleObject *object) {
    u32 column = object->ExtraByte62;
    u32 row = object->PanelY - 1u;
    u8 *columnMap = off_810BD7C[row];
    object->ExtraByte62 = columnMap[column];
}

/* ai_remapAttackColumnByRow: r5 = battle object. Clobbers only r0-r2, flags, and the
 * saved-register area, which the original restores, so nothing is returned in registers. */
Next ai_remapAttackColumnByRow(void) {
    remap_attack_column(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_getSweepTargetCol ── */

/* Looks up the sweep target column for a battle object. The row table is chosen by the
 * object's panel row minus one; the subtraction wraps in 32 bits, as in the original.
 * Returns the byte of that row table at the object's sweep index. */
u32 sweep_target_col(BattleObject *obj) {
    u32 sweep_index = obj->ExtraByte62;
    u32 panel_row = obj->PanelY;
    u32 row_offset = (panel_row - 1) << 2;
    u8 *row_table = off_810BDAC[row_offset / sizeof(*off_810BDAC)];
    return row_table[sweep_index];
}

/* ai_getSweepTargetCol(r5 = battle object) -> r0. r4-r7 are preserved, as in the original. */
Next ai_getSweepTargetCol(void) {
    R0 = sweep_target_col(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tryStartChipAttack_810BDC4 ── */
u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    return battle_get_chip_use_frame_counter();
}

void decrement_chip_held_and_clear_chip(BattleObject *object_addr);
/* generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 calls its typed function decrement_chip_held_and_clear_chip directly (C values, no guest registers) */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322(BattleObject *object_addr) {
    decrement_chip_held_and_clear_chip(object_addr);
}

ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 entry_r4,
                                                                       Struct2035280 *entry_r5, u32 entry_r6,
                                                                       u32 entry_r7);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
u32 set_attack_zero(u32 attack, BattleObject *object);

/* Low 9 bits of the selected-chip value form the chip code sent to the attack writer. */
#define CHIP_CODE_MASK 0x1FF

/* Chip-use frame counter below which a chip attack is not yet permitted. */
#define CHIP_ATTACK_STATE_THRESHOLD 0x12C

/*
 * Result of the chip-attack attempt:
 *   started:    1 if the attack started, else 0.
 *   chip_stat_or_min_frames: what the last step reached left behind: the lookup's value, the frame
 *               threshold, or the cleared attack slot value once the attack started.
 *   chip_valid: the lookup's validity value, zero when no usable chip was found.
 */

/* Attempt to begin a chip attack for the currently selected chip. */
chip_attack_result battle_tryStartChipAttack(BattleObject *object, AIAttackVars *attack_vars) {
    /* Look up the chip selected for use by this battle object. The second argument is only
     * handed back by the lookup and is not used here. */
    ChipSelection_battle_getSelectedChipForUse_800ED90 selection =
        select_chip_for_use(object, 0, (Struct2035280 *)object, 0, (uintptr_t)attack_vars);

    /* The validity value is zero when no usable chip was found. */
    if (selection.chips_held == 0) {
        return (chip_attack_result){0, selection.chip_stat};
    }

    /* Mask the full chip value down to the 9-bit chip code. */
    u32 chip_code = selection.chip & CHIP_CODE_MASK;

    /* The chip-use frame counter must have passed the selection window. */
    s32 frames = call_battle_getStateUnk40_800A704();
    if (frames < CHIP_ATTACK_STATE_THRESHOLD) {
        return (chip_attack_result){0, CHIP_ATTACK_STATE_THRESHOLD};
    }

    /* Write the chip's attack parameters into the attack variables, counting the use. */
    ChipParamsResult params = write_chip_params(chip_code, object, attack_vars, true);

    /* Put the object into the action given by the chip data. */
    set_attack_zero(params.chipByteB, object);

    /* Consume one held copy of the chip and clear the selection slot. */
    call_battleObject_decrementChipHeldAndClearChip_800F322(object);

    /* The attack slot value of zero is what remains from setting the action. */
    return (chip_attack_result){1, 0};
}

/*
 * battle_tryStartChipAttack_810BDC4(R5, R7) -> R0, R1
 * R4 and R6 are preserved.
 */
Next battle_tryStartChipAttack_810BDC4(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    chip_attack_result res = battle_tryStartChipAttack(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.started;
    R1 = res.chip_stat_or_min_frames;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_killrEyeRefreshPanelPick_810BDF4 ── */
RngStep advance_rng_GetRNG(void);

enum {
    ROW_CHOICE_MASK = 3 /* each panel row offers four candidate values */
};

/* Pick one of four candidate values for a panel row (rows 1..3 index a table of row pointers). */
static u32 pick_random_panel_sub_810BDF4(u32 panelY, u32 rngValue) {
    /* The table is typed as u32; each entry is the address of one row's candidate bytes. */
    u8 *rowChoices = off_810BE5C[panelY - 1];
    return rowChoices[rngValue & ROW_CHOICE_MASK];
}

/* Copy the panel position, roll a random pick for its row, clear the current animation
 * and reset the AI step timer. */
PanelRefreshResult refresh_battle_object_panel(BattleObject *battleObj, AIAttackVars *attackVars) {
    battleObj->ExtraByte63 = 1; /* the panel copies are valid */
    battleObj->ExtraByte60 = battleObj->PanelX;
    battleObj->ExtraByte61 = battleObj->PanelY;

    RngStep rng = advance_rng_GetRNG();
    /* Re-read the panel row after the call, as the original does. */
    u32 panelY = battleObj->PanelY;
    battleObj->ExtraByte62 = pick_random_panel_sub_810BDF4(panelY, rng.result);
    battleObj->CurAnim = 0;
    attackVars->StepTimer = 0;
    return (PanelRefreshResult){panelY, rng.signBit};
}

/* ai_killrEyeRefreshPanelPick_810BDF4: r5 = battle object, r7 = AI attack vars. */
Next ai_killrEyeRefreshPanelPick_810BDF4(void) {
    PanelRefreshResult refresh = refresh_battle_object_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = 0x62; /* offset of the random pick in the battle object */
    /* C = (panelY == 0) and V = 0, matching the original's LSL carry and SUB overflow. */
    RETURN_TO_CALLER();
}

/* ── battle_assignPanelAttack_810BE2A ── */
RngStep advance_rng_GetRNG(void);

/* battle_assignPanelAttack_810BE2A: 0810BE2A-0810BE74 THUMB, bn6f asm31.s:183015 */

enum {
    ATTACK_CHOICE_MASK = 3 /* each panel row offers four attack values */
};

typedef struct {
    u32 attack; /* the attack value picked for the object */
    u32 row;    /* table row used: panel row - 1 */
} PanelAttackPick;

/* Mark the object's action as active, cache its panel position and pick a
 * random attack value from the table row that belongs to its panel row. */
static PanelAttackPick panel_attack_lookup(BattleObject *obj) {
    PanelAttackPick pick;

    obj->ExtraByte63 = 1;

    u8 panel_x = obj->PanelX;
    u8 panel_y = obj->PanelY;
    obj->ExtraByte60 = panel_x;
    obj->ExtraByte61 = panel_y;

    RngStep rng = advance_rng_GetRNG();
    u32 choice = rng.result & ATTACK_CHOICE_MASK;

    pick.row = obj->PanelY - 1;
    const u8 *row_values = off_810BE5C[pick.row];
    pick.attack = row_values[choice];
    obj->ExtraByte62 = pick.attack;

    return pick;
}

Next battle_assignPanelAttack_810BE2A(void) {
    PanelAttackPick pick = panel_attack_lookup(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateInitOnce ── */
AttackHitClearResult clear_attack_hit_state8(Rec_clear_attack_hit_state8_attack *attack, u32 hitValue);
bool free_attack_aux_objects(BattleObject *battleObject);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* battle_objectUpdateInitOnce: run a battle object's once-per-spawn initialisation
 * (when its CurPhase is still 0: clear its attack hit state and release its aux
 * objects), then hand the object on to the phase dispatcher. */
static void update_object_init_once(BattleObject *object, u32 hitValue, u32 handlerValue, u32 handlerContext) {
    /* First update of this object: reset its attack state before dispatching. */
    if (object->CurPhase == 0) {
        clear_attack_hit_state8((Rec_clear_attack_hit_state8_attack *)object->ExtraBytes64, hitValue);
        free_attack_aux_objects(object);
    }

    update_object_dispatch_phase(object, handlerValue, handlerContext);
}

/* battle_objectUpdateInitOnce: object update entry (r5 = object, r1-r3 = values handed to the callees) */
Next battle_objectUpdateInitOnce(void) {
    u32 saved_r5 = R5;
    update_object_init_once(G(BattleObject, R5), R1, R2, R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_killrEyeAttackFinish ── */
void dispatch_move_phase(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data);
StoredPanelCheck check_off_stored_panel(Rec_check_off_stored_panel_object *object);
PanelRefreshResult refresh_battle_object_panel(BattleObject *battleObj, AIAttackVars *attackVars);
AttackHitClearResult clear_attack_hit_state8(Rec_clear_attack_hit_state8_attack *attack, u32 hitValue);
bool free_attack_aux_objects(BattleObject *battleObject);

/* ai_killrEyeAttackFinish, 0810BE8E-0810BFB8 (THUMB): finishes the Killr Eye attack.
 * If the object is still on its stored panel, nothing else happens. Otherwise the
 * next attack is picked, the attack's hit state is cleared, the auxiliary objects
 * are freed, and the object's attack-finished byte is set to 1. */

enum {
    PANEL_PICK_LEFTOVER_VALUE = 0x62, /* value the panel pick step hands on to the hit clear */
    EXTRAVAR_ATTACK_FINISHED = 28,    /* index of the attack-finished byte in the object's extra variables */
    FINISH_FLAG_FIELD = 0x7C          /* position of that byte in the object, handed back to the caller */
};

typedef struct {
    bool carry;
    bool overflow;
} KillrEyeFinishFlags;

/* status: panel check result, or 1 once the attack is finished
 * detail: panel row, or the position of the finished byte
 * pickTable: stored column, or the table used by the panel pick
 * pickDetail: stored row, or the random seed's sign bit from the panel pick */
static KillrEyeFinishFlags killr_eye_attack_finish(BattleObject *object, AIAttackVars *attackVars, u32 aiData,
                                                   u32 attackVarsAddress, u32 collisionData, u32 *status, u32 *detail,
                                                   u32 *pickTable, u32 *pickDetail) {
    KillrEyeFinishFlags out;

    dispatch_move_phase(object, aiData, attackVarsAddress, collisionData);
    StoredPanelCheck panel = check_off_stored_panel((Rec_check_off_stored_panel_object *)object);

    if (panel.is_off_panel == 0) {
        /* Still on the stored panel: nothing to do, the panel check's results stand. */
        *status = panel.is_off_panel;
        *detail = panel.panel_y;
        *pickTable = panel.stored_x;
        *pickDetail = panel.stored_y;
        out.carry = false;
        out.overflow = false;
        return out;
    }

    /* Pick the next attack, then clear the hit state and free the auxiliary objects. */
    PanelRefreshResult refresh = refresh_battle_object_panel(object, attackVars);
    clear_attack_hit_state8((Rec_clear_attack_hit_state8_attack *)object->ExtraBytes64, PANEL_PICK_LEFTOVER_VALUE);
    bool wasNull = free_attack_aux_objects(object);

    object->ExtraVars[EXTRAVAR_ATTACK_FINISHED] = 1;

    *status = 1;
    *detail = FINISH_FLAG_FIELD;
    *pickTable = A_off_810BE5C;
    *pickDetail = refresh.rngSignBit;
    out.carry = wasNull;
    out.overflow = false;
    return out;
}

Next ai_killrEyeAttackFinish(void) {
    u32 saved_r5 = R5;
    u32 return_lr = LR; /* the callees may overwrite LR, so keep the caller's return address */
    KillrEyeFinishFlags done =
        killr_eye_attack_finish(G(BattleObject, R5), G(AIAttackVars, R7), R4, R7, R8, &R0, &R1, &R2, &R3);
    cpu.c = done.carry;
    cpu.v = done.overflow;
    LR = return_lr;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}
