/*
 * battle/enemies/starfish_ai.c
 * The AI of the virus StarFish.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_attackStateDispatch_810F2EC ── */
/* AI attack-state dispatch (ai_attackStateDispatch_810F2EC).
 *
 * Reads the current attack-state byte from the AI attack vars and runs that
 * state's step handler. The byte is a byte offset into the handler table at
 * off_810F300 (one word per state). */

AttackStepResult_aiAttack_startAttackStep_810F310 ai_attack_step_sub_810F310(AIAttackVars *attackVars,
                                                                             BattleObject *battleObject,
                                                                             u32 previousCollisionAddress);
spawn_attack_result spawn_attack_object_aiAttack_spawnAttackObject_810F33C(BattleObject *battleObject,
                                                                           AIAttackVars *attackVars, u32 callerValueA,
                                                                           u32 callerValueB);
void tick_beast_attack_step(BattleObject *object, AIAttackVars *attackVars);
ExitDelayResult exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(BattleObject *r5,
                                                                                          u32 useAltExit,
                                                                                          AIAttackVars *attackVars);

enum { ATTACK_STATE_START = 0x0, ATTACK_STATE_SPAWN = 0x4, ATTACK_STATE_REPEAT = 0x8, ATTACK_STATE_EXIT = 0xC };

/* Read the attack state and run its step handler. The handler slot receives
 * the state's table entry first; the start and spawn steps then replace it
 * with their own result. */
static void dispatch_attack_state(BattleObject *battleObject, u32 objectAddress, AIAttackVars *attackVars,
                                  u32 previousCollisionAddress, u32 spawnValueA, u32 spawnValueB, u32 *handlerSlot) {
    u32 state = attackVars->AttackStep;
    spawn_attack_result spawn;

    *handlerSlot = off_810F300[state / sizeof(*off_810F300)];

    switch (state) {
    case ATTACK_STATE_START:
        *handlerSlot = ai_attack_step_sub_810F310(attackVars, battleObject, previousCollisionAddress).type_or_mask;
        break;
    case ATTACK_STATE_SPAWN:
        spawn =
            spawn_attack_object_aiAttack_spawnAttackObject_810F33C(battleObject, attackVars, spawnValueA, spawnValueB);
        *handlerSlot = spawn.step_value;
        break;
    case ATTACK_STATE_REPEAT:
        tick_beast_attack_step(battleObject, attackVars);
        break;
    case ATTACK_STATE_EXIT:
        exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(battleObject, 0, attackVars);
        break;
    default:
        /* not a state of this table */
        break;
    }
}

Next ai_attackStateDispatch_810F2EC(void) {
    dispatch_attack_state(G(BattleObject, R5), R5, G(AIAttackVars, R7), R3, R4, R6, &R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_startAttackStep_810F310 ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* Constants of the attack-start step. */
enum {
    /* counter time given to the object when the attack starts */
    ATTACK_START_COUNTER_TIME = 0x10,
    /* flag bit in the sprite frame's attribute flags that ends the wind-up */
    FRAME_PARAM_FLAG_MASK = 0x80,
};

/* What the attack-start step hands back to its caller. */

/* Attack-start step of the AI.
 * First call (attack element not set yet): mark the element as set, start the
 * counter and play anim 1.
 * Later calls: once the sprite frame has the flag set, play the settle anim and
 * write AI_ATTACK_STEP_START as one halfword at AttackStep, so the low byte goes
 * to AttackStep and the high byte to StepInitialized. */
AttackStepResult_aiAttack_startAttackStep_810F310 ai_attack_step_sub_810F310(AIAttackVars *attackVars,
                                                                             BattleObject *battleObject,
                                                                             u32 previousCollisionAddress) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = 1;
        CounterResult counter = set_counter_time(ATTACK_START_COUNTER_TIME, battleObject, previousCollisionAddress);
        battleObject->CurAnim = 1; /* anim: attack start */
        return (AttackStepResult_aiAttack_startAttackStep_810F310){counter.actor_type_or_mask,
                                                                   counter.collision_address};
    }

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)battleObject);
    if ((frame.attr_flags & FRAME_PARAM_FLAG_MASK) != 0) {
        battleObject->CurAnim = CUR_ANIM_SETTLE;
        attackVars->AttackStep = AI_ATTACK_STEP_START & 0xFF;
        attackVars->StepInitialized = AI_ATTACK_STEP_START >> 8;
    }
    return (AttackStepResult_aiAttack_startAttackStep_810F310){FRAME_PARAM_FLAG_MASK, (uintptr_t)frame.sprite};
}

Next aiAttack_startAttackStep_810F310(void) {
    AttackStepResult_aiAttack_startAttackStep_810F310 result =
        ai_attack_step_sub_810F310(G(AIAttackVars, R7), G(BattleObject, R5), R3);
    R1 = result.type_or_mask;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnAttackObject_810F33C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_810F33C(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnAttachedResult spawn_attached_object_spawn_battleObjectAttached(u32 panel_packed, u32 extra_a, u32 extra_b,
                                                                     u32 extra_c, u32 spawn_params,
                                                                     BattleObject *parent, u32 counter_disabler,
                                                                     u32 extra_word);
typedef struct {
    u32 value;
    u32 value2;
    u32 value3;
} call_spawn_battleObjectAttached_result;
/* generated wrapper: spawn_battleObjectAttached calls its typed function spawn_attached_object_spawn_battleObjectAttached directly (C values, no guest registers) */
static inline call_spawn_battleObjectAttached_result call_spawn_battleObjectAttached(
    u32 panel_packed, u32 extra_a, u32 extra_b, u32 extra_c, u32 spawn_params, BattleObject *parent,
    u32 counter_disabler, u32 extra_word) {
    SpawnAttachedResult result = spawn_attached_object_spawn_battleObjectAttached(
        panel_packed, extra_a, extra_b, extra_c, spawn_params, parent, counter_disabler, extra_word);
    return (call_spawn_battleObjectAttached_result){result.r1, result.r3, result.r5};
}

/* aiAttack_spawnAttackObject_810F33C: reset the attack's step counters, find the first free slot in
 * the attack's parameter list, and spawn the attached battle object for the
 * current panel. The two caller values are handed back as they came in. */

spawn_attack_result spawn_attack_object_aiAttack_spawnAttackObject_810F33C(BattleObject *battleObject,
                                                                           AIAttackVars *attackVars, u32 callerValueA,
                                                                           u32 callerValueB) {
    /* Reset the step counters. */
    attackVars->StepTimer = attackVars->SubStepIndex;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    /* Spawn position: panel column plus front direction, row shifted into bits 4-7. */
    u32 frontDirection = call_object_getFrontDirection_sub_810F33C(battleObject);
    u32 panelX = battleObject->PanelX;
    u32 panelY = battleObject->PanelY;
    u32 spawnPosition = (frontDirection + panelX) | (panelY << 4);

    /* Walk the zero-terminated list of parameter pointers. */
    const u32 *paramSlot = attackVars->AiAttackParams;
    while (*paramSlot != 0) {
        paramSlot++;
    }

    /* Gather the remaining spawn arguments in the original load order. */
    u32 scratchPointerOrPanel = attackVars->ScratchPointerOrPanel;
    u32 scratchVar = attackVars->ScratchVarWord;
    u32 timerOrCycles = attackVars->TimerOrCycles;
    u32 panelParamFlags2 = attackVars->PanelParamFlags2;
    u32 spawnFlags = timerOrCycles | (panelParamFlags2 << 8);
    u32 damage = attackVars->DamageAndExtraDamage;
    u32 chooseCallback = attackVars->PanelChooseCallback;

    call_spawn_battleObjectAttached_result spawned =
        call_spawn_battleObjectAttached(spawnPosition, scratchPointerOrPanel, scratchVar, (uintptr_t)paramSlot,
                                        spawnFlags, battleObject, damage, chooseCallback);

    /* The spawn call's three results, the caller's two saved values and the attack vars address. */
    spawn_attack_result result = {
        spawned.value, spawned.value2, callerValueA, spawned.value3, callerValueB, (uintptr_t)attackVars,
    };
    return result;
}

/* aiAttack_spawnAttackObject_810F33C: inputs r5 (battle object), r7 (attack vars). r5 keeps the battle
 * object it came in with, so it is not written back. */
Next aiAttack_spawnAttackObject_810F33C(void) {
    spawn_attack_result result =
        spawn_attack_object_aiAttack_spawnAttackObject_810F33C(G(BattleObject, R5), G(AIAttackVars, R7), R4, R6);
    R1 = result.step_value;
    RETURN_TO_CALLER();
}

/* ── ai_beastAttackStepTick ── */
/* This attack uses the intro step value for recovery after the final hit. */
enum { BEAST_ATTACK_STEP_RECOVERY = 0xC };

void tick_beast_attack_step(BattleObject *object, AIAttackVars *attackVars) {
    if (attackVars->StepTimer-- != 0) {
        return;
    }

    /* Each step change also clears StepInitialized in the same halfword store. */
    if (--attackVars->AttackBoost2 != 0) {
        u16 nextStep = AI_ATTACK_STEP_START;
        __builtin_memcpy(attackVars, &nextStep, sizeof(nextStep));
        return;
    }

    /* Reset the animation and start the recovery delay. */
    attackVars->StepTimer = attackVars->AttackDuration;
    object->CurAnim = 0;
    u16 recoveryStep = BEAST_ATTACK_STEP_RECOVERY;
    __builtin_memcpy(attackVars, &recoveryStep, sizeof(recoveryStep));
}

Next ai_beastAttackStepTick(void) {
    tick_beast_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj71Extra ── */
Type4Obj71Spawn spawn_type4_obj71(u32 x, u32 y, u32 z, u32 params, BattleObject *caller_object);

/* Spawns a type-4 obj71 and stores it in the caller battle object at ExtraVars+8. */
static void spawn_obj71_extra(u32 x, u32 y, u32 z, u32 params, BattleObject *caller_object) {
    Type4Obj71Spawn spawn = spawn_type4_obj71(x, y, z, params, caller_object);
    spawn.parent->ExtraWord68 = (uintptr_t)spawn.spawned.object;
}

/* Thin adapter. The caller object and the return address are the same on exit as on entry. */
Next battle_spawnObj71Extra(void) {
    u32 caller_object = R5;
    u32 return_addr = LR;
    spawn_obj71_extra(R1, R2, R3, R4, G(BattleObject, R5));
    R5 = caller_object;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateFreeOwnedPtrs ── */
BattleObject *clear_object_counter_24(BattleObject *battle_object, BattleObject *preserved_value);
void free_battle_object_slot_if_zero(u32 object);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

enum {
    PHASE_RELEASE_OWNED = 0, /* the phase in which the owned objects are released */
    TIMED_OBJECT_COUNT = 3
};

/* The object's extra variables, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u32 SlotObject;                                 /* handed to the slot free routine */
    BattleObject *TimedObjects[TIMED_OBJECT_COUNT]; /* each has its timer cleared if set */
} OwnedObjects;

/* Clears the timer of an owned object if there is one.
 * Returns the owner as the timer clear leaves it. */
static BattleObject *clear_owned_timer_if_set(BattleObject *owner, BattleObject *owned) {
    if (owned == NULL) {
        return owner;
    }
    return clear_object_counter_24(owned, owner);
}

/* Releases what an object owns while it is in phase 0, then runs the phase dispatcher.
 * The other values are only handed on to the dispatcher. */
static void battle_objectUpdateFreeOwnedPtrs_body(u32 passed_value, u32 battle_state, BattleObject *obj) {
    if (obj->CurPhase == PHASE_RELEASE_OWNED) {
        OwnedObjects *owned = (OwnedObjects *)obj->ExtraVars;

        obj = clear_owned_timer_if_set(obj, owned->TimedObjects[0]);
        owned = (OwnedObjects *)obj->ExtraVars;
        obj = clear_owned_timer_if_set(obj, owned->TimedObjects[1]);
        owned = (OwnedObjects *)obj->ExtraVars;
        obj = clear_owned_timer_if_set(obj, owned->TimedObjects[TIMED_OBJECT_COUNT - 1]);
        owned = (OwnedObjects *)obj->ExtraVars;

        free_battle_object_slot_if_zero(owned->SlotObject);
    }
    update_object_dispatch_phase(obj, passed_value, battle_state);
}

/* 0810F402: push {lr} ... pop {pc}; outputs come from the dispatcher call. */
Next battle_objectUpdateFreeOwnedPtrs(void) {
    u32 object = R5;
    battle_objectUpdateFreeOwnedPtrs_body(R2, R3, G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchStateScript ── */
u32 setup_attack0_ai(AIData *aidata, BattleObject *obj, AIAttackVars *aivars, u32 *r3_out);

/* Byte offsets into the state script handler table. */
enum { STATE_SCRIPT_ATTACK0 = 0 };

/* The values the state script handler leaves for the dispatcher's caller. */
typedef struct {
    u32 setupValue;
    u32 extraValue;
} StateScriptResult;

/* Run the AI state handler selected by the object's script ID. */
static StateScriptResult dispatch_ai_state_script(AIState *aiState, AIData *aiData, BattleObject *obj,
                                                  AIAttackVars *attackVars) {
    StateScriptResult result = {0, 0};

    /* The script ID is a byte offset into the handler table. */
    switch (aiState->ScriptId) {
    case STATE_SCRIPT_ATTACK0:
        result.setupValue = setup_attack0_ai(aiData, obj, attackVars, &result.extraValue);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return result;
}

Next ai_dispatchStateScript(void) {
    u32 savedAiData = R4, savedAiState = R6, returnAddress = LR;
    StateScriptResult result =
        dispatch_ai_state_script(G(AIState, R6), G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedAiData;
    R6 = savedAiState;
    LR = returnAddress;
    R1 = result.setupValue;
    RETURN_TO_CALLER();
}

/* ── battle_setupAIAttack0_810F44C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_810F44C(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    ATTACK0_FLAG_SINGLE_BOOST = 0x8000,  /* object flag: the attack gets a boost of only 1 */
    ATTACK0_FLAG_LONG_DURATION = 0x2000, /* object flag: the attack lasts longer */
    ATTACK0_DURATION = 0x78,
    ATTACK0_DURATION_EXTENSION = 0x3C,
    ATTACK0_PANEL_CHOICES = 4, /* length of the panel-choice rotation */
    ATTACK0_ACTION = 0x0A      /* action the object is put into */
};

/* battle_setupAIAttack0_810F44C: Set up the attack-0 AI context for a battle object.
 * Only proceeds when the object's rotation counter is 0 and below the per-version
 * cap. Copies timer/damage fields from per-version tables, rotates the panel-choice
 * counter, adjusts the duration based on object flags, then starts the attack.
 * Returns the rotation counter on early exit, otherwise the result of starting
 * the attack.
 * *table_position gets the version on early exit, otherwise the version's
 * word-table offset. */
u32 setup_attack0_ai(AIData *aidata, BattleObject *obj, AIAttackVars *aivars, u32 *table_position) {
    u32 version = aidata->Version_16;
    u32 cap = byte_810F3EC[version];
    u32 counter = obj->ExtraWord60;

    *table_position = version;

    /* Fire only when the rotation counter is 0 and within the cap. */
    if (counter >= cap) {
        return counter;
    }
    if (counter != 0) {
        return counter;
    }

    aivars->AttackBoost2 = cap - counter;

    if (call_object_getFlag_sub_810F44C(obj) & ATTACK0_FLAG_SINGLE_BOOST) {
        aivars->AttackBoost2 = 1;
    }

    /* Load per-version fields into the AI attack vars. */
    aivars->TimerOrCycles = byte_810F3E6[version];
    /* halfword write: covers the sub-step index and the byte after it */
    *(u16 *)&aivars->SubStepIndex = byte_810F3F2[version];
    aivars->Damage = byte_810F3E0[version];
    aivars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;

    u32 word_offset = version << 2;
    *table_position = word_offset;
    aivars->ScratchVarWord = byte_810F3C8[word_offset / sizeof(*byte_810F3C8)];

    /* Address of the object's AI parameter block. */
    aivars->AiAttackParamWord = (uintptr_t)&obj->ExtraWord6c;

    /* Copy and rotate the panel-choice counter. */
    u32 cycle = obj->ExtraWord64;
    aivars->PanelParamFlags2 = cycle;
    obj->ExtraWord64 = (cycle + 1) & (ATTACK0_PANEL_CHOICES - 1);

    aivars->ScratchPointerOrPanel = obj->ExtraWord68;

    /* Attack duration, extended for objects with the long-duration flag. */
    u32 duration = ATTACK0_DURATION;
    if (call_object_getFlag_sub_810F44C(obj) & ATTACK0_FLAG_LONG_DURATION) {
        duration += ATTACK0_DURATION_EXTENSION;
    }
    aivars->AttackDuration = duration;

    /* Address of the object's rotation counter block, used to choose panels. */
    aivars->PanelChooseCallback = (uintptr_t)&obj->ExtraWord60;

    return set_attack_zero(ATTACK0_ACTION, obj);
}

Next battle_setupAIAttack0_810F44C(void) {
    u32 table_position;
    R1 = setup_attack0_ai(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7), &table_position);
    RETURN_TO_CALLER();
}
