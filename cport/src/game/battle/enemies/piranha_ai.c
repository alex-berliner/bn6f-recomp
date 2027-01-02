/*
 * battle/enemies/piranha_ai.c
 * The AI of the virus Piranha.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_aiAttackVars_dispatch_810A3AC ── */
AttackStepResult_ai_attackStepAnim3LoopAdvance4 advance_attack_animation(BattleObject *object, AIAttackVars *attack,
                                                                         u32 actor_type_or_mask, u32 collision_address);
AttackStepResult_sub_810A3DC attack_step_sub_810A3DC(u32 spawn_context, BattleObject *actor, AIAttackVars *attack_vars);
CheckAttackAnimEndResult check_attack_anim_end(BattleObject *obj, ObjectHeader *obj_addr);
u32 set_attack_state(BattleObject *actor, AIAttackVars *vars);
void tick_attack_step_timer_sub_810A50C(BattleObject *battle_object, AIAttackVars *ai_vars);
AttackAnimLeftovers update_attack_animation_ai_attackAnimUpdate(BattleObject *object, AIAttackVars *attack_vars);
u32 update_attack_frame(BattleObject *battle_obj, AIAttackVars *ai_vars);

/* Steps of the attack: byte offsets into the handler table */
enum {
    STEP_BEGIN_AND_SPAWN = 0x0,
    STEP_SET_START_STATE = 0x4,
    STEP_UPDATE_ANIM = 0x8,
    STEP_LOOP_ANIM = 0xC,
    STEP_SPAWN_FRONT_HIT = 0x10,
    STEP_TICK_TIMER = 0x14,
    STEP_CHECK_ANIM_END = 0x18
};

/* Run the handler of the current attack step. Returns what it leaves, or its table entry if it leaves nothing. */
static u32 run_anim_attack_step(u32 spawn_context, BattleObject *actor, AIAttackVars *attack) {
    u32 step = attack->AttackStep;
    u32 handler = off_810A3C0[step / sizeof(*off_810A3C0)];
    switch (step) {
    case STEP_BEGIN_AND_SPAWN:
        return attack_step_sub_810A3DC(spawn_context, actor, attack).last_value;
    case STEP_SET_START_STATE:
        return set_attack_state(actor, attack);
    case STEP_UPDATE_ANIM:
        return update_attack_animation_ai_attackAnimUpdate(actor, attack).param_sum_or_ai_data;
    case STEP_LOOP_ANIM:
        return advance_attack_animation(actor, attack, handler, 0).actor_type_or_mask;
    case STEP_SPAWN_FRONT_HIT:
        return update_attack_frame(actor, attack);
    case STEP_TICK_TIMER:
        tick_attack_step_timer_sub_810A50C(actor, attack);
        break;
    case STEP_CHECK_ANIM_END:
        return check_attack_anim_end(actor, (ObjectHeader *)actor).status;
    default: /* past the end of the table */
        break;
    }
    return handler;
}

/* battle_aiAttackVars_dispatch_810A3AC(r4, r5 = battle object, r7 = attack vars) -> r1 */
Next battle_aiAttackVars_dispatch_810A3AC(void) {
    R1 = run_anim_attack_step(R4, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810A3DC ── */
NonzeroParamSum find_actors_with_nonzero_param_0x68(BattleObject *search_context);
Type42SourceLinkResult spawn_linked_object42(u32 panelX, u32 panelY, u32 extraVar, u32 spawnZ, u32 spawnParams,
                                             u32 linkedWord, BattleObject *sourceObj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ANIM_FRAME_FLAG_SPAWN = 0x80,    /* frame attribute bit that releases the hit object */
    HIT_OBJECT_SPAWN_Z = 0x10 << 16, /* spawn height, 16.16 fixed point */
    HIT_OBJECT_SPAWN_SOUND = 0x183   /* sound effect played with the spawn */
};

typedef struct {
    u32 count, param_sum;
} call_battle_countActorsWithParamAt0x68_810A534_result;
/* generated wrapper: battle_countActorsWithParamAt0x68_810A534 calls its typed function find_actors_with_nonzero_param_0x68 directly (C values, no guest registers) */
static inline call_battle_countActorsWithParamAt0x68_810A534_result call_battle_countActorsWithParamAt0x68_810A534(
    BattleObject *object) {
    NonzeroParamSum result = find_actors_with_nonzero_param_0x68(object);
    return (call_battle_countActorsWithParamAt0x68_810A534_result){result.count, result.sum};
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 attr_flags;
    u32 value;
} call_sprite_getFrameParameters_result_sub_810A3DC;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_sub_810A3DC call_sprite_getFrameParameters_sub_810A3DC(
    ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result_sub_810A3DC){result.attr_flags, (u32)(uintptr_t)result.sprite};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_810A3DC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Results the AI attack routine hands back to its caller. */

/* Attack state 0: count the matching actors and pick the next animation. */
static AttackStepResult_sub_810A3DC attack_begin(BattleObject *actor, AIAttackVars *attack_vars) {
    call_battle_countActorsWithParamAt0x68_810A534_result scan = call_battle_countActorsWithParamAt0x68_810A534(actor);

    /* The scan's parameter sum is handed on to the caller. */
    AttackStepResult_sub_810A3DC out = {scan.param_sum};

    if (scan.count != 0) {
        /* Matching actors found: start the attack animation and timers. */
        actor->CurAnim = CUR_ANIM_ANIM_WAIT;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    } else {
        /* Nothing found: advance the attack element and idle animation. */
        attack_vars->StepInitialized = 1;
        actor->CurAnim = 1;
    }

    out.actor = (uintptr_t)actor;
    return out;
}

/* Attack state 1: wait for the frame flag, then spawn the linked object and
 * play the sound effect. spawn_context is passed through to the spawn call. */
static AttackStepResult_sub_810A3DC attack_frame(u32 spawn_context, BattleObject *actor, AIAttackVars *attack_vars) {
    call_sprite_getFrameParameters_result_sub_810A3DC frame =
        call_sprite_getFrameParameters_sub_810A3DC((ObjectHeader *)actor);

    if ((frame.attr_flags & ANIM_FRAME_FLAG_SPAWN) == 0) {
        /* Frame flag not set yet: the caller gets the tested bit back. */
        AttackStepResult_sub_810A3DC waiting = {ANIM_FRAME_FLAG_SPAWN};
        waiting.actor = (uintptr_t)actor;
        return waiting;
    }

    actor->CurAnim = CUR_ANIM_SETTLE;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;

    /* Spawn position: panel plus the facing direction. */
    u32 front = call_object_getFrontDirection_sub_810A3DC(actor);
    u32 spawn_x = front + actor->PanelX;
    u32 spawn_y = actor->PanelY;
    u32 scratch = attack_vars->ScratchVarWord;
    Type42SourceLinkResult spawn = spawn_linked_object42(spawn_x, spawn_y, scratch, HIT_OBJECT_SPAWN_Z, spawn_context,
                                                         (uintptr_t)&actor->ExtraWord60, actor);

    play_sound_effect(HIT_OBJECT_SPAWN_SOUND, spawn.panelYOrFlagBit);

    AttackStepResult_sub_810A3DC spawned = {spawn.panelXOrFlags};
    spawned.actor = (uintptr_t)actor;
    return spawned;
}

/* Choose the attack state from the element byte in the AI attack vars. */
AttackStepResult_sub_810A3DC attack_step_sub_810A3DC(u32 spawn_context, BattleObject *actor,
                                                     AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        return attack_begin(actor, attack_vars);
    }
    return attack_frame(spawn_context, actor, attack_vars);
}

/* sub_810A3DC(r4 = spawn context, r5 = battle object, r7 = attack vars) -> r1, r5
 * r7 is preserved across the call (the original pops it), so the value it had on
 * entry is written back after the callees have run. */
Next sub_810A3DC(void) {
    u32 entry_r7 = R7;
    AttackStepResult_sub_810A3DC out = attack_step_sub_810A3DC(R4, G(BattleObject, R5), G(AIAttackVars, entry_r7));
    R1 = out.last_value;
    R5 = out.actor;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_setStartOfAttackState_810A438 ── */
/* wrapper of the actor scan: the same results under names for what they hold */
NonzeroParamSum find_actors_with_nonzero_param_0x68(BattleObject *search_context);

typedef struct {
    u32 matchCount, paramSum;
} call_battle_countActorsWithParamAt0x68_810A534_result_sub_810A438;
static inline call_battle_countActorsWithParamAt0x68_810A534_result_sub_810A438
call_battle_countActorsWithParamAt0x68_810A534_sub_810A438(BattleObject *searcher) {
    NonzeroParamSum result = find_actors_with_nonzero_param_0x68(searcher);
    return (call_battle_countActorsWithParamAt0x68_810A534_result_sub_810A438){result.count, result.sum};
}

/* Start-of-attack state of a battle actor: picks the animation, step timer and attack step.
 * Returns the sum of the parameters found by the actor scan. */

enum {
    ANIM_ATTACK_START = 3,
    ACTORS_FOUND_STEP_TIMER = 0x14,
    ACTORS_FOUND_ATTACK_STEP = 0x0C,
    NO_EXTRA_VARS_ATTACK_STEP = 0x08,
};

u32 set_attack_state(BattleObject *actor, AIAttackVars *vars) {
    call_battle_countActorsWithParamAt0x68_810A534_result_sub_810A438 found =
        call_battle_countActorsWithParamAt0x68_810A534_sub_810A438(actor);

    /* Start with the long timer when matching actors are present. */
    if (found.matchCount != 0) {
        actor->CurAnim = ANIM_ATTACK_START;
        vars->StepTimer = ACTORS_FOUND_STEP_TIMER;
        vars->StepAndInitFlag = ACTORS_FOUND_ATTACK_STEP;
    }

    /* Without extra variables, use the stored attack duration. */
    if (actor->ExtraWord60 == 0) {
        actor->CurAnim = ANIM_ATTACK_START;
        vars->StepTimer = vars->AttackDuration;
        vars->StepAndInitFlag = NO_EXTRA_VARS_ATTACK_STEP;
    }

    return found.paramSum;
}

Next aiAttack_setStartOfAttackState_810A438(void) {
    R1 = set_attack_state(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackAnimUpdate ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
NonzeroParamSum find_actors_with_nonzero_param_0x68(BattleObject *search_context);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* generated wrappers of the game functions it calls (tools/abi/gen.py); they call the typed functions
 * and give names to the members of the shared result types that this part uses */
typedef struct {
    u32 count, param_sum, scratch;
} call_battle_countActorsWithParamAt0x68_810A534_result_ai_attackAnimUpdate;
static inline call_battle_countActorsWithParamAt0x68_810A534_result_ai_attackAnimUpdate
call_battle_countActorsWithParamAt0x68_810A534_ai_attackAnimUpdate(BattleObject *object) {
    NonzeroParamSum result = find_actors_with_nonzero_param_0x68(object);
    return (call_battle_countActorsWithParamAt0x68_810A534_result_ai_attackAnimUpdate){result.count, result.sum,
                                                                                       ACTORS_SEARCHED_PER_SIDE};
}

typedef struct {
    u32 ai_data_or_leftover, keep_mask, ai_data;
} call_object_exitAttackState_result_ai_attackAnimUpdate;
static inline call_object_exitAttackState_result_ai_attackAnimUpdate call_object_exitAttackState_ai_attackAnimUpdate(
    BattleObject *object) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState(object);
    return (call_object_exitAttackState_result_ai_attackAnimUpdate){result.ai_or_collision_data, result.keep_mask,
                                                                    result.ai_data};
}

enum {
    SPRITE_FRAME_ANIMATION_END = 0x80, /* frame attribute: the animation has finished */
};

/* Values the handler leaves behind for its caller. */

AttackAnimLeftovers update_attack_animation_ai_attackAnimUpdate(BattleObject *object, AIAttackVars *attack_vars) {
    /* Return to idle when the attack animation finishes. */
    if (object->CurAnim == CUR_ANIM_ANIM_WAIT &&
        (read_sprite_frame_params((ObjectHeader *)object).attr_flags & SPRITE_FRAME_ANIMATION_END)) {
        object->CurAnim = 0;
    }

    call_battle_countActorsWithParamAt0x68_810A534_result_ai_attackAnimUpdate actors =
        call_battle_countActorsWithParamAt0x68_810A534_ai_attackAnimUpdate(object);
    AttackAnimLeftovers leftovers = {actors.param_sum, actors.scratch};

    /* Keep the attack active while matching actors remain. */
    if (actors.count != 0) {
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        return leftovers;
    }

    /* Exit the attack state when the countdown expires. */
    if (--attack_vars->StepTimer == 0) {
        call_object_exitAttackState_result_ai_attackAnimUpdate exit_result =
            call_object_exitAttackState_ai_attackAnimUpdate(object);
        leftovers.param_sum_or_ai_data = exit_result.ai_data_or_leftover;
        leftovers.scratch = (leftovers.scratch & exit_result.keep_mask) | exit_result.ai_data;
    }
    return leftovers;
}

Next ai_attackAnimUpdate(void) {
    AttackAnimLeftovers leftovers =
        update_attack_animation_ai_attackAnimUpdate(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = leftovers.param_sum_or_ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepAnim3LoopAdvance4 ── */
enum {
    FRAME_FLAG_ANIM_END_ai_attackStepAnim3LoopAdvance4 = 0x80, /* frame attribute: last frame of the animation */
    ATTACK_COUNTER_FRAMES = 30                                 /* length of the counter window */
};

/* What the step leaves behind for its caller. */

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

AttackStepResult_ai_attackStepAnim3LoopAdvance4 advance_attack_animation(BattleObject *object, AIAttackVars *attack,
                                                                         u32 actor_type_or_mask,
                                                                         u32 collision_address) {
    AttackStepResult_ai_attackStepAnim3LoopAdvance4 result = {actor_type_or_mask, collision_address};

    /* Return to idle when animation 3 finishes. */
    if (object->CurAnim == CUR_ANIM_ANIM_WAIT) {
        struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
        result.actor_type_or_mask = FRAME_FLAG_ANIM_END_ai_attackStepAnim3LoopAdvance4;
        result.collision_address = (uintptr_t)frame.sprite;
        if (frame.attr_flags & FRAME_FLAG_ANIM_END_ai_attackStepAnim3LoopAdvance4) {
            object->CurAnim = 0;
        }
    }

    if (--attack->StepTimer != 0) {
        return result;
    }

    /* Clear attack state and open the counter window for animation 4. */
    object->ExtraWord60 = 0;
    object->ExtraWord64 = 0;
    CounterResult counter = set_counter_time(ATTACK_COUNTER_FRAMES, object, result.collision_address);
    object->CurAnim = CUR_ANIM_DESPAWN;
    attack->StepAndInitFlag = AI_ATTACK_STEP_MOVE;

    result.actor_type_or_mask = counter.actor_type_or_mask;
    result.collision_address = counter.collision_address;
    return result;
}

Next ai_attackStepAnim3LoopAdvance4(void) {
    AttackStepResult_ai_attackStepAnim3LoopAdvance4 result =
        advance_attack_animation(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.actor_type_or_mask;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnFrontHitOnFrame_810A4D0 ── */
FrontDirection front_direction_of(BattleObject *obj);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
PlaceObjectRegs place_type51_object(u32 panel_x, u32 panel_y, u32 extra_word, u32 spawn_z, u32 spawn_params,
                                    BattleObject *caller, u32 damage_word);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    FRAME_ATTR_SPAWN_HIT = 0x80,   /* animation frame attribute bit: the attack hits on this frame */
    HIT_SPAWN_HEIGHT = 0x18 << 16, /* height at which the hit object is spawned */
    HIT_SPAWN_PARAMS = 0,
    ATTACK_HIT_SOUND = 0xAF
};

/* On the animation frame flagged for it, spawn the attack's hit object in front of the battle object,
 * play its sound and move the attack on to its countdown step.
 * Returns the frame attribute mask if this is not that frame, else the value the object spawn hands back. */
u32 update_attack_frame(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)battle_obj);

    if ((frame.attr_flags & FRAME_ATTR_SPAWN_HIT) == 0) {
        return FRAME_ATTR_SPAWN_HIT;
    }

    u32 facing = front_direction_of(battle_obj).facing_multiplier;
    u32 panel_x = battle_obj->PanelX;
    u32 panel_y = battle_obj->PanelY;
    u32 attack_param = ai_vars->AiAttackParamWord;
    u32 damage = ai_vars->DamageAndExtraDamage;

    /* Spawn the attack at the panel in front of the object. */
    PlaceObjectRegs hit = place_type51_object(facing + panel_x, panel_y, attack_param, HIT_SPAWN_HEIGHT,
                                              HIT_SPAWN_PARAMS, battle_obj, damage);

    play_sound_effect(ATTACK_HIT_SOUND, hit.panel_y);

    /* Reset the extra timer, set the attack animation, and load the AI timers. */
    battle_obj->ExtraWord68 = 0;
    battle_obj->CurAnim = CUR_ANIM_ATTACK_START;
    ai_vars->StepTimer = ai_vars->AttackDuration;
    ai_vars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;

    return hit.panel_x_or_flip;
}

/* aiAttack_spawnFrontHitOnFrame_810A4D0: 0810A4D0-0810A50C THUMB, bn6f asm31.s:183618
 * inputs: r5 r7 lr; outputs: r1 r5 r10; clobbers: nz c v r0 r2 r4 r6 lr r3 */
Next aiAttack_spawnFrontHitOnFrame_810A4D0(void) {
    R1 = update_attack_frame(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepTimerAndEnd_810A50C ── */
/* Count down the attack's step timer. When it reaches zero, set the battle
 * object's animation to the step-wait animation and set the attack's hit
 * element to AI_ATTACK_STEP_HIT. The original did this with one 16-bit store
 * at the start of the attack vars, which covers AttackStep (low byte) and
 * StepInitialized (high byte), so both fields are written here, low byte first. */
void tick_attack_step_timer_sub_810A50C(BattleObject *battle_object, AIAttackVars *ai_vars) {
    if (--ai_vars->StepTimer != 0) {
        return;
    }
    battle_object->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
    ai_vars->AttackStep = AI_ATTACK_STEP_HIT;
    ai_vars->StepInitialized = 0;
}

/* aiAttack_tickStepTimerAndEnd_810A50C(r5 = battle object, r7 = AI attack vars); r0, flags clobbered. */
Next aiAttack_tickStepTimerAndEnd_810A50C(void) {
    tick_attack_step_timer_sub_810A50C(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_checkAttackAnimEnd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 frame_flags;
    u32 frame_attr;
} call_sprite_getFrameParameters_result_battle_checkAttackAnimEnd;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_battle_checkAttackAnimEnd
call_sprite_getFrameParameters_battle_checkAttackAnimEnd(ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result_battle_checkAttackAnimEnd){result.attr_flags,
                                                                             (u32)(uintptr_t)result.sprite};
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
typedef struct {
    u32 status;
    u32 detail_keep_mask;
    u32 detail_ai_data;
} call_object_exitAttackState_result_battle_checkAttackAnimEnd;
/* wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline call_object_exitAttackState_result_battle_checkAttackAnimEnd
call_object_exitAttackState_battle_checkAttackAnimEnd(BattleObject *object) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState(object);
    return (call_object_exitAttackState_result_battle_checkAttackAnimEnd){result.ai_or_collision_data, result.keep_mask,
                                                                          result.ai_data};
}

/* battle_checkAttackAnimEnd: 0810A51E-0810A534 THUMB, bn6f asm31.s:183667
 *
 * Checks the current frame's parameters. If the animation-end bit (0x80) is
 * set, clears the object's current animation and exits the attack state.
 * Returns status and detail: while the animation is still running, status is
 * the end bit and detail comes from the frame parameters; once it has ended,
 * both reflect what leaving the attack state produced. The two exit arguments
 * are not used.
 */

#define FRAME_ANIM_END 0x80u

CheckAttackAnimEndResult check_attack_anim_end(BattleObject *obj, ObjectHeader *obj_addr) {
    CheckAttackAnimEndResult out;
    call_sprite_getFrameParameters_result_battle_checkAttackAnimEnd frame =
        call_sprite_getFrameParameters_battle_checkAttackAnimEnd(obj_addr);

    if (!(frame.frame_flags & FRAME_ANIM_END)) {
        out.status = FRAME_ANIM_END;
        out.detail = frame.frame_attr;
        return out;
    }

    /* Animation has ended: clear the current animation and leave the attack state. */
    obj->CurAnim = 0;
    call_object_exitAttackState_result_battle_checkAttackAnimEnd exited =
        call_object_exitAttackState_battle_checkAttackAnimEnd(obj);
    out.status = exited.status;
    /* The exit either keeps the frame's value or replaces it with the AI data pointer. */
    out.detail = (frame.frame_attr & exited.detail_keep_mask) | exited.detail_ai_data;
    return out;
}

Next battle_checkAttackAnimEnd(void) {
    CheckAttackAnimEndResult res = check_attack_anim_end(G(BattleObject, R5), G(ObjectHeader, R5));
    R1 = res.status;
    RETURN_TO_CALLER();
}

/* ── battle_countActorsWithParamAt0x68_810A534 ── */
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);

enum {
    COUNTED_PARAM_OFFSET = 0x68, /* the value of an actor that is tested and added up */
    COUNTED_FIRST_NAME_ID = 7,
    COUNTED_LAST_NAME_ID = 12
};

/* Count the actors of one enemy family whose value at 0x68 is not zero, and add those values up. */
NonzeroParamSum find_actors_with_nonzero_param_0x68(BattleObject *object) {
    return find_nonzero_params(COUNTED_PARAM_OFFSET, COUNTED_FIRST_NAME_ID, COUNTED_LAST_NAME_ID, object);
}

/* battle_countActorsWithParamAt0x68_810A534(r5 = battle object) -> r0 = count, r1 = sum */
Next battle_countActorsWithParamAt0x68_810A534(void) {
    NonzeroParamSum result = find_actors_with_nonzero_param_0x68(G(BattleObject, R5));
    R0 = result.count;
    R1 = result.sum;
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateClearExtraVarsThenDispatch ── */
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* Clear the first two extra-variable words while the object is in phase 0, then run
 * the per-frame phase dispatcher. */
static void clear_extra_vars_then_dispatch(BattleObject *object, u32 byte_mask, u32 collision_data) {
    if (object->CurPhase == 0) {
        object->ExtraWord60 = 0;
        object->ExtraWord64 = 0;
    }
    update_object_dispatch_phase(object, byte_mask, collision_data);
}

/* battle_objectUpdateClearExtraVarsThenDispatch: 0810A5C2. Takes the object, a byte mask and
 * its collision data; the outputs are whatever the dispatcher leaves. */
Next battle_objectUpdateClearExtraVarsThenDispatch(void) {
    u32 saved_r5 = R5;
    clear_extra_vars_then_dispatch(G(BattleObject, R5), R2, R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseStepInitExtraVars_810A5D6 ── */
AiInitResult battleObject_initAndRunAI(BattleObject *obj, u32 aiData, u32 attackVars, u32 collisionData);

enum {
    /* object flag tested by the init-and-run-AI handler; it leaves this mask behind */
    OBJECT_FLAG_GATE_BIT = 0x800
};

/* One step of a battle object's per-phase AI. On the first entry into the phase
 * the object's two extra phase variables are cleared; then the shared
 * init-and-run-AI handler runs for the object. */
static AiInitResult object_phase_step(BattleObject *obj, u32 aiData, u32 attackVars, u32 collisionData) {
    /* First entry into this phase: reset the object's extra variables. */
    if (obj->PhaseInitialized == 0) {
        obj->ExtraWord60 = 0;
        obj->ExtraWord64 = 0;
    }

    return battleObject_initAndRunAI(obj, aiData, attackVars, collisionData);
}

/* battle_objectPhaseStepInitExtraVars_810A5D6(r4 = AI data, r5 = object, r7 = attack variables,
 * r8 = collision data) */
Next battle_objectPhaseStepInitExtraVars_810A5D6(void) {
    AiInitResult res = object_phase_step(G(BattleObject, R5), R4, R7, R8);
    R1 = OBJECT_FLAG_GATE_BIT;
    R5 = (u32)(uintptr_t)res.objectAddr;
    RETURN_TO_CALLER();
}

/* ── ai_actorStepTryAttackOrScript ── */
MoveToPanelResult ai_setup_targeting_attack(BattleObject *self, AIState *state, AIAttackVars *attack_vars);
void choose_ai_attack(BattleObject *obj, AIState *ai_state, AIAttackVars *attack_vars, const u8 *turn_pattern,
                      const u8 *attack_pattern, u32 *skip_value);
void set_versioned_attack(AIData *aiData, BattleObject *object, AIState *aiState, AIAttackVars *attackVars);
UseChipResultView use_selected_chip_if_ready(BattleObject *object, AIAttackVars *attack_vars);

/* Script ids of the actor: byte offsets into the script handler table */
enum { ACTOR_SCRIPT_TARGETING_ATTACK = 0, ACTOR_SCRIPT_ATTACK_CYCLE = 4, ACTOR_SCRIPT_VERSIONED_ATTACK = 8 };

/* AI actor step: use the selected chip if it is ready, or else run the actor's current attack script. LAST_VALUE gets
 * the chip's selection info, or the script's table entry, which the attack cycle may replace. */
static void ai_actor_step_try_attack_or_script(AIData *ai_data, BattleObject *object, AIState *ai_state,
                                               AIAttackVars *attack_vars, u32 *last_value) {
    UseChipResultView chip = use_selected_chip_if_ready(object, attack_vars);
    if (chip.used != 0) {
        *last_value = chip.selection_info;
        return;
    }
    u32 script = ai_state->ScriptId;
    *last_value = off_810A604[script / sizeof(*off_810A604)];
    switch (script) {
    case ACTOR_SCRIPT_TARGETING_ATTACK:
        ai_setup_targeting_attack(object, ai_state, attack_vars);
        break;
    case ACTOR_SCRIPT_ATTACK_CYCLE:
        choose_ai_attack(object, ai_state, attack_vars, attack_cycle_turns, attack_cycle_attacks, last_value);
        break;
    case ACTOR_SCRIPT_VERSIONED_ATTACK:
        set_versioned_attack(ai_data, object, ai_state, attack_vars);
        break;
    default: /* past the end of the table */
        break;
    }
}

/* ai_actorStepTryAttackOrScript(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) -> r1 */
Next ai_actorStepTryAttackOrScript(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    ai_actor_step_try_attack_or_script(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── sub_810A610 ── */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
u32 set_attack_zero(u32 attack, BattleObject *object);
MoveToPanelResult genericAI_movementRelated(BattleObject *object, AIAttackVars *vars);

/* Parameters of the attack this AI sets up. */
enum {
    PIRANHA_ATTACK_ACTION = 0x0A,
    PIRANHA_ATTACK_VARIANT = 2,
    PIRANHA_ATTACK_BOOST = 0x14,
    PIRANHA_ATTACK_TIMER = 0x15,
    PIRANHA_ATTACK_SCRATCH = 3,
    PIRANHA_ATTACK_PARAM = 3
};

/* Arms an AI enemy-targeting attack: finds the closest enemy battle object, stores it and
 * the attack parameters into the AI attack vars, sets up the attack, runs the movement
 * logic, then sets the AI state's script id to wait. */
MoveToPanelResult ai_setup_targeting_attack(BattleObject *self, AIState *state, AIAttackVars *attack_vars) {
    u32 enemy_alliance = self->Alliance ^ 1;
    ClosestEnemy enemy = find_closest_enemy(enemy_alliance, self);

    attack_vars->TargetObjectPtr = enemy.object;
    attack_vars->PanelChooseCallback = A_aiPiranha_pickRandomValidPanel_810A724 + 1;
    attack_vars->AttackDuration = 1;
    attack_vars->AttackVariant = PIRANHA_ATTACK_VARIANT;
    attack_vars->AttackBoost2 = PIRANHA_ATTACK_BOOST;
    attack_vars->TimerOrCycles = PIRANHA_ATTACK_TIMER;
    attack_vars->ScratchVarWord = PIRANHA_ATTACK_SCRATCH;
    attack_vars->AiAttackParamWord = PIRANHA_ATTACK_PARAM;

    set_attack_zero(PIRANHA_ATTACK_ACTION, self);

    MoveToPanelResult left = genericAI_movementRelated(self, attack_vars);

    state->ScriptId = AI_SCRIPT_WAIT;
    return left;
}

Next sub_810A610(void) {
    u32 saved_lr = LR;
    MoveToPanelResult left = ai_setup_targeting_attack(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R1 = left.value, R3 = left.panelIndexOrAiData;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackCycle_810A648 ── */
u32 object_read_flags(BattleObject *object_addr);
PositiveRngResult step_positive_rng(void);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    FLAG_USES_ATTACK_PATTERN = 1 << 15, /* object flag: follow the three-step attack pattern */
    FLAG_USES_TURN_PATTERN = 1 << 13,   /* object flag: follow the two-step turn pattern */
    ATTACK_PATTERN_LENGTH = 3,
    TURN_PATTERN_LENGTH = 2,
    PATTERN_ATTACK = 0,     /* pattern entry: always attack */
    PATTERN_SKIP = 1,       /* pattern entry: always skip; any other entry is left to chance */
    RANDOM_SKIP_ODDS = 3,   /* a chance entry skips one time in this many */
    CYCLE_ATTACK_ACTION = 9 /* action state the object enters to attack */
};

/* Advance the object's AI attack pattern and either start the next attack or skip the turn.
 * skip_value is written only when the turn is skipped: the pattern's address for a fixed skip,
 * the zero remainder for a random one, the last tested flag mask without a pattern. When
 * attacking, what object_setAttack0 leaves behind stays in place. */
void choose_ai_attack(BattleObject *obj, AIState *ai_state, AIAttackVars *attack_vars, const u8 *turn_pattern,
                      const u8 *attack_pattern, u32 *skip_value) {
    u32 flags = object_read_flags(obj);
    bool skip = false;

    if (flags & FLAG_USES_ATTACK_PATTERN) {
        u8 step = ai_state->AttackCounter;
        u8 next_step = step + 1;
        if (next_step >= ATTACK_PATTERN_LENGTH) {
            next_step = 0;
        }
        ai_state->AttackCounter = next_step;

        /* the entry is the one for the step before advancing */
        u8 entry = attack_pattern[step];
        if (entry == PATTERN_SKIP) {
            *skip_value = A_byte_810A6BA;
            skip = true;
        } else if (entry != PATTERN_ATTACK && bios_divide(step_positive_rng().value, RANDOM_SKIP_ODDS).remainder == 0) {
            *skip_value = 0;
            skip = true;
        }
    } else if (flags & FLAG_USES_TURN_PATTERN) {
        u8 step = ai_state->TurnCounter;
        u8 next_step = step + 1;
        if (next_step >= TURN_PATTERN_LENGTH) {
            next_step = 0;
        }
        ai_state->TurnCounter = next_step;

        u8 entry = turn_pattern[step];
        if (entry == PATTERN_SKIP) {
            *skip_value = A_byte_810A6B8;
            skip = true;
        } else if (entry != PATTERN_ATTACK && bios_divide(step_positive_rng().value, RANDOM_SKIP_ODDS).remainder == 0) {
            *skip_value = 0;
            skip = true;
        }
    } else {
        /* no pattern: skip */
        *skip_value = FLAG_USES_TURN_PATTERN;
        skip = true;
    }

    if (skip) {
        ai_state->ScriptId = AI_SCRIPT_ATTACK;
        return;
    }

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_CHOOSE_CYCLE;
    set_attack_zero(CYCLE_ATTACK_ACTION, obj);
    ai_state->ScriptId = 0;
}

/* battle_aiAttackCycle_810A648(r5 = obj, r6 = ai_state, r7 = attack_vars) -> r1 */
Next battle_aiAttackCycle_810A648(void) {
    choose_ai_attack(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), G(const u8, A_byte_810A6B8),
                     G(const u8, A_byte_810A6BA), &R1);
    RETURN_TO_CALLER();
}

/* ── ai_setVersionedAttack ── */
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    VERSIONED_ATTACK = 0x0B /* attack that object_setAttack0 puts the object into */
};

/* ai_setVersionedAttack: fill this AI's attack vars from the per-version tables,
 * start the attack on the object, then clear the AI's script id. */
void set_versioned_attack(AIData *aiData, BattleObject *object, AIState *aiState, AIAttackVars *attackVars) {
    u32 version = aiData->Version_16;

    /* Per-version tuning values (byte tables). */
    attackVars->AttackDuration = byte_810A5BC[version];
    attackVars->AttackBoost2 = byte_810A5B6[version];
    attackVars->Damage = byte_810A5B0[version];
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;

    /* Per-version 32-bit entries, indexed by version * 4. */
    u32 offset = version << 2;
    attackVars->ScratchVarWord = byte_810A580[offset / sizeof(*byte_810A580)];
    attackVars->AiAttackParamWord = byte_810A598[offset / sizeof(*byte_810A598)];

    /* Launch the attack on the object. */
    set_attack_zero(VERSIONED_ATTACK, object);

    /* Reset the AI's script id. */
    aiState->ScriptId = 0;
}

/* sub at 0x0810A6C0: r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars.
 * The r1 output is what object_setAttack0 leaves behind. */
Next ai_setVersionedAttack(void) {
    set_versioned_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_useSelectedChipIfReady_810A6F4 ── */
u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_useSelectedChipIfReady_810A6F4(void) {
    return battle_get_chip_use_frame_counter();
}

void decrement_chip_held_and_clear_chip(BattleObject *object_addr);
/* generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 calls its typed function decrement_chip_held_and_clear_chip directly (C values, no guest registers) */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322_battle_useSelectedChipIfReady_810A6F4(
    BattleObject *object_addr) {
    decrement_chip_held_and_clear_chip(object_addr);
}

ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    CHIP_USE_MIN_FRAMES = 0x12C, /* frame counter value needed before a chip can be used (signed compare) */
    CHIP_ID_MASK = 0x1FF         /* the chip id is the low 9 bits of the selection */
};

/* What one attempt to use the selected chip leaves for the caller. */

/* Uses the object's selected chip if there is one and the battle has run long enough:
 * writes the chip's attack parameters, starts the attack and takes the chip out of the hand. */
UseChipResultView use_selected_chip_if_ready(BattleObject *object, AIAttackVars *attack_vars) {
    /* The second argument is only handed back by the selection and is not used here. */
    ChipSelection_battle_getSelectedChipForUse_800ED90 selection =
        select_chip_for_use(object, 0, (Struct2035280 *)object, 0, (uintptr_t)attack_vars);

    /* No chip selected. */
    if (selection.chips_held == 0) {
        return (UseChipResultView){0, selection.chip_stat, selection.chips_held};
    }

    u32 chip_id = selection.chip & CHIP_ID_MASK;

    /* Too early in the battle to use it. */
    if ((s32)call_battle_getStateUnk40_800A704_battle_useSelectedChipIfReady_810A6F4() < CHIP_USE_MIN_FRAMES) {
        return (UseChipResultView){0, CHIP_USE_MIN_FRAMES, selection.chips_held};
    }

    ChipParamsResult params = write_chip_params(chip_id, object, attack_vars, true);
    set_attack_zero(params.chipByteB, object);
    call_battleObject_decrementChipHeldAndClearChip_800F322_battle_useSelectedChipIfReady_810A6F4(object);
    return (UseChipResultView){1, selection.chip_stat, selection.chips_held};
}

/* battle_useSelectedChipIfReady_810A6F4(r5 = object, r7 = attack vars) -> r0, r1, r3 */
Next battle_useSelectedChipIfReady_810A6F4(void) {
    u32 kept_value = R4, kept_scratch = R6;
    UseChipResultView res = use_selected_chip_if_ready(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.used;
    R1 = res.selection_info;
    R3 = res.has_chip;
    R4 = kept_value;
    R6 = kept_scratch;
    RETURN_TO_CALLER();
}

/* ── aiPiranha_pickRandomValidPanel_810A724 ── */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
u32 get_unoccupied_row_mask(BattleObject *battleObj);

/* List the panels of the object's column in the rows that nobody occupies. Returns how many there are. */
static u32 list_unoccupied_row_panels(BattleObject *object, PanelParamPair flags, u8 *panels) {
    u32 count = 0;
    u32 free_rows = get_unoccupied_row_mask(object);
    for (u32 row = 1; row <= PANEL_PICK_ROWS; row++, free_rows >>= 1) {
        if ((free_rows & 1) != 0 && check_panel_flags(object->PanelX, row, flags.param, flags.args).result != 0) {
            panels[count++] = object->PanelX | (row << LISTED_PANEL_ROW_SHIFT);
        }
    }
    return count;
}

/* Choose the row that a Piranha moves to in its own column: a random row that nobody occupies, else the target's
 * row, else any row that passes the flags. If none does, it stays where it is. */
static PickedPanelWithValue pick_row_to_swim_to(BattleObject *target, BattleObject *object, u8 *panels) {
    PanelParamPair flags = get_alliance_dependent_panel_param_args(piranha_panel_filters, object);
    u32 column = object->PanelX;

    u32 count = list_unoccupied_row_panels(object, flags, panels);
    if (count == 0) {
        if (check_panel_flags(column, target->PanelY, flags.param, flags.args).result != 0) {
            return (PickedPanelWithValue){column, target->PanelY, 0};
        }
        count = scan_panel_column(column, panels, flags.param, flags.args).count;
        if (count == 0) {
            return (PickedPanelWithValue){column, object->PanelY, 0};
        }
    }
    return pick_listed_panel(panels, count);
}

/* aiPiranha_pickRandomValidPanel_810A724(r0 = target, r5 = battle object) -> r0 = column, r1 = row, r3
 * The object's own panel is reserved while the panel is chosen, so that it is not listed. */
static PickedPanelWithValue pick_piranha_panel(BattleObject *target, BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];

    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);
    PickedPanelWithValue pick = pick_row_to_swim_to(target, object, panels);
    pick.last_value = release_panel_reservation(object->PanelX, object->PanelY, (uintptr_t)object).checkedIndex;
    return pick;
}

Next aiPiranha_pickRandomValidPanel_810A724(void) {
    PickedPanelWithValue pick = pick_piranha_panel(G(BattleObject, R0), G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── battle_getUnoccupiedRowMask ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex);
typedef struct {
    u32 enemyCount;
    u32 rowMask;
    u32 searcher;
    u32 enemyList;
} call_object_getEnemyByNameRange_result_battle_getUnoccupiedRowMask;
/* generated wrapper: object_getEnemyByNameRange calls its typed function collect_enemies_in_name_range directly (C values, no guest registers) */
static inline call_object_getEnemyByNameRange_result_battle_getUnoccupiedRowMask
call_object_getEnemyByNameRange_battle_getUnoccupiedRowMask(BattleObject **outList, u32 r1, u32 r2, u32 actorSetIndex,
                                                            u32 r4, u32 r5, u32 r7) {
    u32 result = collect_enemies_in_name_range(outList, (s32)r1, (s32)r2, actorSetIndex);
    return (call_object_getEnemyByNameRange_result_battle_getUnoccupiedRowMask){result, r4, r5, r7};
}

enum {
    ALL_ROWS_MASK = 7,      /* one bit for each of the three panel rows */
    SEARCH_NAME_ID_MIN = 7, /* range of name IDs the enemy search collects */
    SEARCH_NAME_ID_MAX = 12,
    ACTION_MOVING_TO_PANEL = 0xA, /* the unit is on its way to its future panel */
    ROW_MASK_BITS = 32            /* width of the row mask */
};

/* Bit for a panel row (rows count from 1). The shift amount is the low byte of (row - 1),
 * and amounts past the width of the mask give no bit. */
static u32 row_bit(u8 panelRow) {
    u32 shift = (u8)(panelRow - 1);
    if (shift >= ROW_MASK_BITS) {
        return 0;
    }
    return 1u << shift;
}

enum { ENEMY_LIST_WORDS = 4 }; /* room the original keeps for the enemy list */

/* Builds the mask of panel rows with no enemy in the name range: starts with all rows
 * and clears the row of every enemy found. enemies receives the search's list. */
u32 get_unoccupied_row_mask(BattleObject *battleObj) {
    u32 enemies_space[ENEMY_LIST_WORDS];
    BattleObject **enemies = (BattleObject **)enemies_space;
    u32 alliance = battleObj->Alliance;
    call_object_getEnemyByNameRange_result_battle_getUnoccupiedRowMask found =
        call_object_getEnemyByNameRange_battle_getUnoccupiedRowMask(enemies, SEARCH_NAME_ID_MIN, SEARCH_NAME_ID_MAX,
                                                                    alliance, ALL_ROWS_MASK, (uintptr_t)battleObj,
                                                                    (uintptr_t)enemies);

    u32 mask = found.rowMask;
    s32 count = found.enemyCount;

    for (s32 i = 0; i < count; i++) {
        BattleObject *unit = enemies[i];
        u8 panelY = unit->PanelY;
        u8 curAction = unit->CurAction;

        /* An enemy that is mid-move occupies its destination row instead. */
        if (curAction == ACTION_MOVING_TO_PANEL) {
            panelY = unit->FuturePanelY;
        }

        mask &= ~row_bit(panelY);
    }

    return mask;
}

Next battle_getUnoccupiedRowMask(void) {
    /* register form: the 16-byte scratch buffer for the enemy list lives on the stack,
     * and its guest address is passed to the callee */
    u32 mask = get_unoccupied_row_mask(G(BattleObject, R5));
    R0 = mask;
    RETURN_TO_CALLER();
}
