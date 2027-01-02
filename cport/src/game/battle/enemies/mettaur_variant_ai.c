/*
 * battle/enemies/mettaur_variant_ai.c
 * The AI of the special Mettaur that stands off the field, with a gauge and an end by timer.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_setPanelX7AndVersionParams_8116414 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    SPAWN_PANEL_X = 7,            /* panel column the object is put on */
    TIMER_STEP_NUMERATOR = 0x4000 /* divided by the version's timer limit */
};

/* Put the object on panel X 7, clear its timers, then load the
 * version-dependent timer limits from the tables.
 * Returns the last value loaded from the second table. */
static u32 object_init_timers(BattleObject *obj) {
    u32 limit, value;

    clear_collision_region_object_clearCollisionRegion(obj);
    obj->PanelX = SPAWN_PANEL_X;
    set_coordinates_from_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    obj->ExtraHalf60 = 0;
    obj->ExtraHalf62 = 0;

    limit = byte_811645C[obj->AIDataPtr->Version_16];
    obj->ExtraHalf62 = limit;
    obj->ExtraHalf66 = bios_divide(TIMER_STEP_NUMERATOR, limit).quotient;

    value = byte_8116468[obj->AIDataPtr->Version_16];
    obj->ExtraHalf64 = value;

    return value;
}

/* battle_setPanelX7AndVersionParams_8116414(r5 = object) */
Next battle_setPanelX7AndVersionParams_8116414(void) {
    R0 = object_init_timers(G(BattleObject, R5));
    R1 = A_byte_8116468;
    R2 = 0x64;
    SET_FLAGS_ADD(R2, 0);
    RETURN_TO_CALLER();
}

/* ── battle_objectClearFlagAndRestartAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_alliance_permission_flags(void);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A_battle_objectClearFlagAndRestartAction(void) {
    return read_alliance_permission_flags();
}

enum {
    STATE_UNK5C_RESTART = 0x02, /* bit of the battle state's unk5c that requests a restart */
    RESTART_ACTION = 1
};

/* Clear the object's visible flag bit, and if the battle state asks for it, restart the object at
 * action 1 from phase 0. */
static void clear_flag_and_restart_action(BattleObject *object) {
    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    if (call_battle_getStateUnk5c_800139A_battle_objectClearFlagAndRestartAction() & STATE_UNK5C_RESTART) {
        object->CurAction = RESTART_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* Adapter: passes the battle object argument in and returns the cleared mask. */
Next battle_objectClearFlagAndRestartAction(void) {
    clear_flag_and_restart_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_destroyActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 remove_actor_from_battle(BattleObject *battle_object);
RemoveActorScan remove_alive_actor(u32 actor_id);
/* generated wrapper: relatedToIsBattleOver_800A11C calls its typed function remove_actor_from_battle directly (C values, no guest registers) */
static inline void call_relatedToIsBattleOver_800A11C_battle_destroyActor(BattleObject *actor_addr) {
    remove_actor_from_battle(actor_addr);
}

/* Take a defeated actor out of the battle: run the battle-over bookkeeping, drop it
 * from the list of living actors and switch the object to its destroy state. */
static void destroy_battle_actor(BattleObject *actor) {
    call_relatedToIsBattleOver_800A11C_battle_destroyActor(actor);
    remove_alive_actor((uintptr_t)actor);

    /* One word write: sets the state to "destroy" and resets action, phase and
     * phase-initialized to 0. */
    actor->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next battle_destroyActor(void) {
    destroy_battle_actor(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runAiStateScriptAndGauge ── */
BattleOverResult check_battle_over(void);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
void update_attack_timer(AIData *aiData, BattleObject *battleObject, AIState *aiState);
SetCustGaugeResult set_cust_gauge(u32 requested);

enum { SCRIPT_TIMER_ATTACK = 0 }; /* the only entry of off_81164E8 (ai_timerAttackSelect) */

/* The enemy's turn, while the battle goes on and the closest opponent is alive. */
static void run_timer_attack_script(BattleObject *object) {
    if (check_battle_over().result != 0) {
        return;
    }
    const BattleObject *opponent = find_closest_enemy(object->Alliance ^ 1, object).object;
    if (opponent == NULL || opponent->HP == 0) {
        return;
    }
    AIData *ai_data = object->AIDataPtr;
    AIState *ai_state = &((AIDataStateRecord *)ai_data)->State;
    if (ai_state->ScriptId == SCRIPT_TIMER_ATTACK) { /* the table has no other script */
        update_attack_timer(ai_data, object, ai_state);
    }
}

/* One frame of an enemy that has no body of its own: run its script, keep it hidden, and show its timer on the custom
 * gauge. */
static void run_ai_state_script_and_gauge(BattleObject *object) {
    run_timer_attack_script(object);
    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    set_cust_gauge(object->ExtraHalf60 * object->ExtraHalf66); /* the timer, and the gauge for each frame of it */
}

Next battle_runAiStateScriptAndGauge(void) {
    run_ai_state_script_and_gauge(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_timerAttackSelect ── */
void pick_random_attack(AIData *aiData, BattleObject *battleObject);

/* Battle AI step: pick a random attack when the countdown starts, then count it down. */
void update_attack_timer(AIData *aiData, BattleObject *battleObject, AIState *aiState) {
    /* Pick a new attack at the start of each countdown. */
    if (aiState->SubState == 0) {
        aiState->SubState = 1;
        aiState->Timer = battleObject->ExtraHalf64;
        pick_random_attack(aiData, battleObject);
    }

    /* The selection frame counts as the first tick. */
    if (--aiState->Timer == 0) {
        aiState->SubState = 0;
    }
}

Next ai_timerAttackSelect(void) {
    u32 savedState = R6;
    update_attack_timer(G(AIData, R4), G(BattleObject, R5), G(AIState, R6));
    R6 = savedState;
    RETURN_TO_CALLER();
}

/* ── ai_randomAttackPick ── */
enum {
    ATTACK_ROLL_MASK = 0xF /* both attack tables have 16 weighted entries */
};

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PositiveRngResult step_positive_rng(void);
void spawn_sub_object(u32 kind, u32 variant, u32 param, u32 spawn_params, BattleObject *parent);

/* If an enemy can be found, pick a random attack and spawn its sub-object aimed at that enemy.
 * `spawnedAt` receives the enemy handed to the sub-object; it is left alone when there is none. */
static void spawn_random_attack(AIData *aiData, BattleObject *battleObject, u32 *spawnedAt) {
    u32 enemyAlliance = battleObject->Alliance ^ 1;
    BattleObject *target = find_closest_enemy(enemyAlliance, battleObject).object;
    if (target == NULL) {
        return;
    }

    /* Pick an attack from the version-specific weighted table. */
    u8 version = aiData->Version_16;
    u8 *attackTable = off_8116554[version];
    u32 attackRoll = step_positive_rng().value & ATTACK_ROLL_MASK;
    u8 attack = attackTable[attackRoll];

    /* Roll independently for the attack variant. */
    u32 variantRoll = step_positive_rng().value & ATTACK_ROLL_MASK;
    u8 variant = byte_8116594[variantRoll];

    spawn_sub_object(attack, variant, (uintptr_t)target, (uintptr_t)aiData, battleObject);
    *spawnedAt = (uintptr_t)target;
}

/* Entry for C callers, which do not need to know which enemy was chosen. */
void pick_random_attack(AIData *aiData, BattleObject *battleObject) {
    u32 unusedTarget;
    spawn_random_attack(aiData, battleObject, &unusedTarget);
}

Next ai_randomAttackPick(void) {
    u32 object = R5;
    spawn_random_attack(G(AIData, R4), G(BattleObject, object), &R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objectKillWhenCounterElapsed ── */
/* Kill the battle object once its counter reaches the time limit. */
u16 kill_when_counter_elapsed(BattleObject *object) {
    u16 counter = object->ExtraHalf60;
    u16 limit = object->ExtraHalf62;

    if (counter >= limit) {
        object->HP = 0;
    }

    return limit;
}

Next battle_objectKillWhenCounterElapsed(void) {
    R1 = kill_when_counter_elapsed(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
