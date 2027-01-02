/*
 * battle/chips/double_hero.c
 * The DblHero program advance with its two navis.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── dblHeroObject_t1_0x1f_80BCD14 ── */
/* the handlers of off_80BCD2C (typed functions, called directly) */
void init_double_hero_sprite(BattleObject *self);
void run_object_action_sub_80BCE4C(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 attack_y, u32 attack_z);
UnscalableResult release_battle_object_memory(BattleObject *obj);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of the DblHero object: run the handler for its current state
 * (init sprite, run the current action, or free memory), then update its sprite.
 * What the actions spawn takes its coordinates from leftovers of the caller. */
static void update_dbl_hero_object(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 attack_y, u32 attack_z) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_double_hero_sprite(object);
        break;
    case CUR_STATE_UPDATE:
        run_object_action_sub_80BCE4C(object, spawn_y, spawn_z, attack_y, attack_z);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: the handler table has only these three entries */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* dblHeroObject_t1_0x1f_80BCD14(r5 = battle object) */
Next dblHeroObject_t1_0x1f_80BCD14(void) {
    u32 object = R5;
    update_dbl_hero_object(G(BattleObject, R5), R2, R3, R8, R9);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initDblHeroSprite ── */
ActorSprite sprite_of_actor(u32 name_id, BattleObject *stats_owner);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
FrontDirection front_direction_of(BattleObject *obj);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
NaviPaletteLookup look_up_navi_palette(BattleObject *battle_obj, u32 last_operand);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
SpawnHelperRest run_spawn_helper(u32 group, u32 kind, u32 spawn_arg, BattleObject *owner);
CleanupResult cleanup_battle_object(BattleObject *object_addr, u32 skipMask, BattleObject *callerR5);
DblHeroSpawn spawn_dbl_hero(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *parent,
                            u32 damage_word, u8 *extra_vars);
void run_object_action_sub_80BCE4C(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 attack_y, u32 attack_z);

enum {
    DBL_HERO_LEAD = 0, /* Param1: the caller's double, which spawns the partner */
    DBL_HERO_PARTNER = 1,
    DBL_HERO_PARTNER_NAME_ID = 0x1AB,
    DBL_HERO_PARTNER_CATEGORY = 8,
    DBL_HERO_PARTNER_SPRITE = 0xB,
    DBL_HERO_SPRITE_FLAGS = 0x80,
    DBL_HERO_SPAWN_PARAMS = 1,
};

/* Give the object its name and sprite: the partner has its own, the lead takes the caller's. */
static void load_dbl_hero_sprite(BattleObject *self) {
    BattleObject *parent = self->RelatedObject1Ptr;
    ObjectHeader *header = (ObjectHeader *)self;
    ActorSprite sprite = {DBL_HERO_PARTNER_CATEGORY, DBL_HERO_PARTNER_SPRITE};
    if (self->Param1 == DBL_HERO_PARTNER) {
        self->NameID = DBL_HERO_PARTNER_NAME_ID;
    } else {
        self->NameIDAndChip = parent->NameIDAndChip;
        sprite = sprite_of_actor(self->NameID, parent);
    }
    load_object_sprite_sprite_load(DBL_HERO_SPRITE_FLAGS, sprite.category, sprite.index, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    self->CurAnim = 0;
    self->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* so that animation 0 starts afresh */
    self->Flags |= OBJECT_FLAG_VISIBLE;
}

/* Stand at this object's offset from the parent, mirrored by the facing direction. */
static void place_beside_parent(BattleObject *self) {
    const Rec_dword_80BCE44 *offset = &dword_80BCE44[self->Param1];
    BattleObject *parent = self->RelatedObject1Ptr;
    s32 front = front_direction_of(self).facing_multiplier;
    self->XCoord = parent->XCoord + ((offset->unk_00 * front) << 16);
    self->YCoord = parent->YCoord + (offset->unk_01 << 16);
    self->ZCoord = parent->ZCoord;
    u32 row_magnitude;
    update_object_panels_with_row_magnitude(self, &row_magnitude);
    self->ZCoord = 0;
}

/* Set up one of the two objects of Double Hero next to the object that used the chip, then run its first update. The
 * lead also spawns the partner, and each keeps the other's address in ExtraWord70. */
void init_double_hero_sprite(BattleObject *self) {
    BattleObject *parent = self->RelatedObject1Ptr;
    self->AIDataPtr = parent->AIDataPtr;
    load_dbl_hero_sprite(self);
    place_beside_parent(self);
    if (self->Param1 != DBL_HERO_PARTNER) {
        set_sprite_palette(look_up_navi_palette(parent, 0).choice.palette, (ObjectHeader *)self);
    }
    set_sprite_flip_sprite_setFlip(read_object_flip(self).flipped, (uintptr_t)self);

    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(self->NameID);
    run_spawn_helper(actor.actor_type, actor.ai_index, 1, self);
    CleanupResult cleanup = cleanup_battle_object(parent, 0, self);
    if (self->Param1 == DBL_HERO_LEAD) {
        /* the partner's height is what the cleanup left: the original sets none */
        BattleObject *partner =
            spawn_dbl_hero(self->PanelX, self->PanelY, self->Element, cleanup.flagValue, DBL_HERO_SPAWN_PARAMS, parent,
                           self->DamageAndStaminaDamageCounterDisabler, NULL)
                .object;
        partner->ExtraWord70 = (uintptr_t)self;
        self->ExtraWord70 = (uintptr_t)partner;
    }

    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    run_object_action_sub_80BCE4C(self, 0, 0, 0, 0);
}

/* battle_initDblHeroSprite(r5 = battle object) */
Next battle_initDblHeroSprite(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    init_double_hero_sprite(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurActionHandler_80BCE4C ── */
void update_arm_charge_action(BattleObject *obj);
void follow_linked_state(BattleObject *object);
void run_buster_attack_phase(BattleObject *object, u32 sound_arg, u32 spawn_arg, u32 attack_y, u32 attack_z);
void update_blink_out(BattleObject *battle_object, ObjectHeader *object_header, BattleObject *battle_object_addr,
                      u32 sound_param);
void dispatch_battle_phase_battle_phaseDispatch(BattleObject *battle_object, u32 spawn_y, u32 spawn_z);
void timed_despawn_update(BattleObject *object);

/* CurAction values (byte offsets into the two handler tables) */
enum {
    HERO_LEAD_FOLLOW_PARTNER = 0, /* Param1 is 0 */
    HERO_LEAD_ATTACK = 8,
    HERO_PARTNER_BLINK_OUT = 0, /* Param1 is not 0 */
    HERO_PARTNER_STRIKE = 8,
    HERO_PARTNER_LEAVE = 0xC,
    HERO_CHARGE = 4, /* both */
};

/* Runs the current action of one of the two objects of Double Hero; Param1 tells which one it is. Some actions
 * spawn an attack and hand on the spawn values, which are leftovers of the caller. */
void run_object_action_sub_80BCE4C(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 attack_y, u32 attack_z) {
    if (object->CurAction == HERO_CHARGE) {
        update_arm_charge_action(object);
        return;
    }
    if (object->Param1 == 0) {
        switch (object->CurAction) {
        case HERO_LEAD_FOLLOW_PARTNER:
            follow_linked_state(object);
            break;
        case HERO_LEAD_ATTACK:
            run_buster_attack_phase(object, 0, 0, attack_y, attack_z);
            break;
        default: /* past the handler table */
            break;
        }
        return;
    }
    switch (object->CurAction) {
    case HERO_PARTNER_BLINK_OUT:
        update_blink_out(object, (ObjectHeader *)object, object, 0);
        break;
    case HERO_PARTNER_STRIKE:
        dispatch_battle_phase_battle_phaseDispatch(object, spawn_y, spawn_z);
        break;
    case HERO_PARTNER_LEAVE:
        timed_despawn_update(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_dispatchCurActionHandler_80BCE4C(r5 = battle object) */
Next battleObject_dispatchCurActionHandler_80BCE4C(void) {
    run_object_action_sub_80BCE4C(G(BattleObject, R5), R2, R3, R8, R9);
    RETURN_TO_CALLER();
}

/* ── battleObject_setActionFromLinkedByte9_80BCE90 ── */
void update_arm_charge_action(BattleObject *obj);

/* Actions of the linked object, and the actions of this one that answer them. */
enum {
    LINKED_ACTION_CHARGE = 4,
    LINKED_ACTION_END = 0xC,
    OWN_ACTION_CHARGE = 4,
    OWN_ACTION_AFTER_LINKED = 8,
    PHASE_AFTER_LINKED = 8
};

/* Follow the linked object: when it charges, start the charge action and run it at once;
 * when it ends, go on to the next action. Its other actions change nothing. */
void follow_linked_state(BattleObject *object) {
    switch (object->ExtraObject70->CurAction) {
    case LINKED_ACTION_CHARGE:
        object->CurAction = OWN_ACTION_CHARGE;
        update_arm_charge_action(object);
        break;
    case LINKED_ACTION_END:
        object->CurAction = OWN_ACTION_AFTER_LINKED;
        object->CurPhaseAndPhaseInitialized = PHASE_AFTER_LINKED;
        break;
    default:
        break;
    }
}

/* battleObject_setActionFromLinkedByte9_80BCE90(r5 = battle object) */
Next battleObject_setActionFromLinkedByte9_80BCE90(void) {
    u32 entry_r4 = R4;
    follow_linked_state(G(BattleObject, R5));
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_runArmChargeReleaseAction_80BCEB2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
typedef struct {
    u32 x;
    u32 y;
} call_getBattleArmPositionMaybe_8018810_result_sub_80BCEB2;
/* generated wrapper: getBattleArmPositionMaybe_8018810 calls its typed function get_battle_arm_position directly (C values, no guest registers) */
static inline call_getBattleArmPositionMaybe_8018810_result_sub_80BCEB2
call_getBattleArmPositionMaybe_8018810_sub_80BCEB2(u32 r0, u32 pose, u32 facing_a, u32 facing_b) {
    ArmPosition_getBattleArmPositionMaybe_8018810 result = get_battle_arm_position((s32)r0, pose, facing_a, facing_b);
    return (call_getBattleArmPositionMaybe_8018810_result_sub_80BCEB2){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80BCEB2(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    ARM_EFFECT_CHARGE = 0x4E,  /* effect shown while charging at the arm */
    ARM_EFFECT_RELEASE = 0x4F, /* effect shown shortly before the action ends */
    ARM_EFFECT_CHARGE_TIME = 0x28,
    ARM_EFFECT_RELEASE_TIME = 0x14,
    ARM_ACTION_DURATION = 0x3C,
    ARM_ACTION_RELEASE_AT = 0x14, /* frames left when the release effect appears */
    NEXT_ACTION_STEP = 4          /* CurAction advances by one table entry */
};

/* Spawn an effect object at the object's arm position, give it a lifetime and play its sound. */
static void spawn_arm_effect_sub_80BCEB2(BattleObject *obj, u32 effect_id, u32 lifetime, u32 sound) {
    call_getBattleArmPositionMaybe_8018810_result_sub_80BCEB2 arm =
        call_getBattleArmPositionMaybe_8018810_sub_80BCEB2(obj->NameID, 0, obj->Alliance, obj->DirectionFlip);

    /* arm offsets are whole pixels; object coordinates are 16.16 fixed point */
    u32 z = obj->ZCoord + (arm.y << 16);
    u32 x = obj->XCoord + (arm.x << 16);
    u32 y = obj->YCoord;

    BattleObject *effect = spawn_effect_object_0(x, y, z, effect_id);
    effect->Timer = lifetime;

    /* the sound parameter is the Y coordinate that was passed to the spawn */
    call_PlaySoundEffect_sub_80BCEB2(sound, y);
}

/* Timed arm action: charge effect at the start, release effect near the end,
 * then move the object on to its next action. */
void update_arm_charge_action(BattleObject *obj) {
    u32 timer;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = 0;
        spawn_arm_effect_sub_80BCEB2(obj, ARM_EFFECT_CHARGE, ARM_EFFECT_CHARGE_TIME, SOUND_BUSTER_CHARGE);
        obj->Timer = ARM_ACTION_DURATION;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Timer == ARM_ACTION_RELEASE_AT) {
        spawn_arm_effect_sub_80BCEB2(obj, ARM_EFFECT_RELEASE, ARM_EFFECT_RELEASE_TIME, SOUND_UNK_72);
    }

    timer = obj->Timer;
    obj->Timer = timer - 1;

    if (timer > 1) {
        return;
    }

    /* time is up: clear the extra variables and advance to the next action */
    obj->ExtraWord64 = 0;
    obj->ExtraWord6c = 0;
    obj->CurAction += NEXT_ACTION_STEP;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_runArmChargeReleaseAction_80BCEB2(r5 = battle object) */
Next battleObject_runArmChargeReleaseAction_80BCEB2(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    update_arm_charge_action(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseHandler_80BCF3A ── */
u32 phase_wait_then_goto4(BattleObject *object);
void buster_shot_phase(BattleObject *object, u32 sound_param, u32 attack_y, u32 attack_z);
u32 spawn_replacement_enemy(BattleObject *self, u32 r4);

/* Values of CurPhase: byte offsets of the phase handlers */
enum {
    PHASE_WAIT_battleObject_dispatchCurPhaseHandler_80BCF3A = 0,
    PHASE_BUSTER_SHOT = 4,
    PHASE_SPAWN_REPLACEMENT = 8,
};

/* Run the battle object's current phase. sound_arg, attack_y and attack_z are handed on
 * to the buster shot phase, and spawn_arg to the replacement enemy phase. */
void run_buster_attack_phase(BattleObject *object, u32 sound_arg, u32 spawn_arg, u32 attack_y, u32 attack_z) {
    switch (object->CurPhase) {
    case PHASE_WAIT_battleObject_dispatchCurPhaseHandler_80BCF3A:
        phase_wait_then_goto4(object);
        break;
    case PHASE_BUSTER_SHOT:
        buster_shot_phase(object, sound_arg, attack_y, attack_z);
        break;
    case PHASE_SPAWN_REPLACEMENT:
        spawn_replacement_enemy(object, spawn_arg);
        break;
    default:
        break; /* no handler: out of domain */
    }
}

/* battleObject_dispatchCurPhaseHandler_80BCF3A(r5 = battle object); outputs are those of the phase handler */
Next battleObject_dispatchCurPhaseHandler_80BCF3A(void) {
    run_buster_attack_phase(G(BattleObject, R5), R2, R4, R8, R9);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseWaitThenGoto4 ── */
/* Result of one tick: the value the handler returns (the remaining timer, or the
 * teardown phase number once the phase changes), and the timer value before the
 * decrement (the carry and overflow flags come from `timerBefore - 1`). */

/* Wait in the current phase, then move the object on to phase 4.
 * The timer is cleared when the phase starts, so the first decrement takes it
 * below zero and the phase changes on that same call. */
u32 phase_wait_then_goto4(BattleObject *object) {
    u32 result;
    s32 remaining;

    if (object->PhaseInitialized == 0) {
        object->Timer = 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result = object->Timer;
    remaining = result - 1;
    object->Timer = remaining;

    if (remaining <= 0) {
        object->Timer2 = BATTLE_OBJ_TIMER2_WAIT_DELAY;
        /* Phase 4, with its "initialized" byte cleared. */
        object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    }
    return result;
}

Next battle_objectPhaseWaitThenGoto4(void) {
    u32 result = phase_wait_then_goto4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_busterShotAttackPhase ── */
void reset_battle_object_phase(BattleObject *battle_object);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
EndAnimFlags end_object_current_anim(BattleObject *object, bool carry, bool overflow);
u32 spawn_effect_on_random_enemy_panel(BattleObject *object);
u32 spawn_temp_attack_from_actor_state(u32 *resultSlot, u32 attackParam, BattleObject *actor, u32 spawnY, u32 spawnZ);
void spawn_three_dimming_regions(BattleObject *obj);

enum {
    BUSTER_SHOT_FRAMES = 0xF,
    BUSTER_SHOT_NEXT_PHASE = 8, /* also clears the phase-initialized flag */
    BUSTER_SHOT_ATTACK_PARAMS = 0x10005
};

/* Start one shot: firing animation and sound, then the attack objects and their effects. ATTACK_Y and ATTACK_Z
 * are for the attack objects, SOUND_PARAM goes with the sound. */
static void start_buster_shot(BattleObject *object, u32 sound_param, u32 attack_y, u32 attack_z) {
    object->CurAnim = CUR_ANIM_DIM_ATTACK;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* the animation restarts */
    object->Timer = BUSTER_SHOT_FRAMES;
    play_sound_effect(SOUND_BUSTER_6A, sound_param);
    reset_battle_object_phase(object->ExtraObject64);
    u32 attack_x = spawn_temp_attack_from_actor_state(&object->ExtraWord64, 1, object, attack_y, attack_z);
    BattleObject *old_attack = object->ExtraObject6c;
    reset_battle_object_phase(old_attack);
    if (old_attack != NULL) {
        attack_x = PHASE_NOT_INITIALIZED;
    }
    spawn_linked_temp_attack(attack_x, attack_y, attack_z, BUSTER_SHOT_ATTACK_PARAMS, object, &object->ExtraWord6c,
                             (uintptr_t)old_attack, &attack_z);
    end_object_current_anim(object->RelatedObject2Ptr, false, false);
    spawn_three_dimming_regions(object);
    spawn_effect_on_random_enemy_panel(object);
    object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Buster shot attack phase: fire, add hit effects partway through, and repeat while shots remain (Timer2); then go on
 * to the next phase. */
void buster_shot_phase(BattleObject *object, u32 sound_param, u32 attack_y, u32 attack_z) {
    if (object->PhaseInitialized == 0) {
        start_buster_shot(object, sound_param, attack_y, attack_z);
    }
    if (object->Timer == BATTLE_OBJECT_TIMER_ACTION_WAIT || object->Timer == BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY) {
        spawn_effect_on_random_enemy_panel(object);
    }
    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }
    s32 shots_left = object->Timer2 - 1;
    object->Timer2 = shots_left;
    if (shots_left > 0) {
        object->PhaseInitialized = 0; /* fire again on the next frame */
    } else {
        object->CurPhaseAndPhaseInitialized = BUSTER_SHOT_NEXT_PHASE;
    }
}

/* battle_busterShotAttackPhase(r5 = battle object, r2, r8, r9) */
Next battle_busterShotAttackPhase(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    buster_shot_phase(G(BattleObject, R5), R2, R8, R9);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnReplacementEnemyFromRelated ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_battle_spawnReplacementEnemyFromRelated(
    BattleObject *battle_object) {
    reset_battle_object_phase(battle_object);
}

ObjectPanelUpdate update_object_panels(BattleObject *obj);

VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_battle_spawnReplacementEnemyFromRelated;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_spawnReplacementEnemyFromRelated
call_unpackVerActorTyAndAIIdx_800F29C_battle_spawnReplacementEnemyFromRelated(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_spawnReplacementEnemyFromRelated){result.actor_type,
                                                                                                  result.ai_index};
}

void teardown_run(u32 kind, u32 slot, u32 entry_r5);

KillResult kill_object_with_dependents(BattleObject *obj);

/* Controller object that replaces a defeated enemy. Setup: once the watched object reaches the destroy
 * state, take over the related enemy's position and start a half-second timer. When the timer runs out:
 * tear down the related enemy, destroy this controller, kill the enemy, and clear the caller's
 * "pending" byte if one was given. The spawn argument is handed back unchanged. */
u32 spawn_replacement_enemy(BattleObject *self, u32 spawn_arg) {
    if (self->PhaseInitialized == 0) {
        BattleObject *watched = self->ExtraObject70;
        if (watched->CurState != CUR_STATE_DESTROY) {
            return spawn_arg;
        }

        self->CurAnim = 0;
        call_battle_resetObjectPhaseCounter_80B8E58_battle_spawnReplacementEnemyFromRelated(self->ExtraObject64);
        call_battle_resetObjectPhaseCounter_80B8E58_battle_spawnReplacementEnemyFromRelated(self->ExtraObject6c);

        /* copy the related object's three position words */
        BattleObject *related = self->RelatedObject1Ptr;
        u32 x = related->XCoord;
        u32 y = related->YCoord;
        u32 z = related->ZCoord;
        self->XCoord = x;
        self->YCoord = y;
        self->ZCoord = z;

        update_object_panels(self);

        self->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        self->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 remaining = self->Timer - 1;
    self->Timer = remaining;
    if ((s32)remaining >= 0) {
        return spawn_arg;
    }

    /* remove the old enemy */
    BattleObject *old_enemy = self->RelatedObject1Ptr;
    call_unpackVerActorTyAndAIIdx_800F29C_result_battle_spawnReplacementEnemyFromRelated actor =
        call_unpackVerActorTyAndAIIdx_800F29C_battle_spawnReplacementEnemyFromRelated(old_enemy->NameID);
    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)self);

    /* destroy this controller, then the old enemy and its dependents */
    self->Flags &= ~OBJECT_FLAG_VISIBLE;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    kill_object_with_dependents(self->RelatedObject1Ptr);

    u8 *pending_flag = self->ExtraBytes60;
    if (pending_flag != 0) {
        *pending_flag = 0;
    }

    return spawn_arg;
}

/* battle_spawnReplacementEnemyFromRelated(r5 = controller object) */
Next battle_spawnReplacementEnemyFromRelated(void) {
    u32 object = R5;
    R4 = spawn_replacement_enemy(G(BattleObject, object), R4);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseAndUpdateShader_80BD064 ── */
void blink_out_phase_battle_phaseBlinkOut(BattleObject *obj, u32 sound_param);
void wait_then_check_panel_solid(BattleObject *object);
DirectionAngleShader set_shader_from_direction_angle(BattleObject *object, ObjectHeader *object_addr);

/* Phases of this object, as byte offsets into the phase handler table. */
enum { PHASE_BLINK_OUT = 0, PHASE_WAIT_AND_CHECK_PANEL = 4 };

/* Run the object's current phase (blink out, then wait 30 frames and check that the panel
 * is solid), then update the sprite's shader from its direction angle. */
void update_blink_out(BattleObject *battle_object, ObjectHeader *object_header, BattleObject *battle_object_addr,
                      u32 sound_param) {
    switch (battle_object->CurPhase) {
    case PHASE_BLINK_OUT:
        blink_out_phase_battle_phaseBlinkOut(battle_object, sound_param);
        break;
    case PHASE_WAIT_AND_CHECK_PANEL:
        wait_then_check_panel_solid(battle_object_addr);
        break;
    default:
        break; /* past the handler table: not a valid phase */
    }

    set_shader_from_direction_angle(battle_object, object_header);
}

/* battleObject_tickPhaseAndUpdateShader_80BD064(r5 = battle object, r2 = blink out sound parameter) */
Next battleObject_tickPhaseAndUpdateShader_80BD064(void) {
    update_blink_out(G(BattleObject, R5), G(ObjectHeader, R5), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_phaseBlinkOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_battle_phaseBlinkOut(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    BLINK_START_ANGLE = 0x1F, /* initial fade-out countdown */
    BLINK_ANGLE_STEP = 2,
    BLINK_SHADER_WHITE = 0x7FFF,
    BLINK_SOUND_battle_phaseBlinkOut = 0x94,
    BLINK_NEXT_PHASE_battle_phaseBlinkOut = 4 /* written to CurPhase, clearing PhaseInitialized */
};

/* Battle object phase: turn the sprite white, then flicker it every other frame
 * while counting DirectionAngle down; once it runs out, move to the next phase. */
void blink_out_phase_battle_phaseBlinkOut(BattleObject *obj, u32 sound_param) {
    if (obj->PhaseInitialized == 0) {
        call_sprite_setColorShader_battle_phaseBlinkOut(BLINK_SHADER_WHITE, (ObjectHeader *)obj);
        obj->DirectionAngle = BLINK_START_ANGLE;
        play_sound_effect(BLINK_SOUND_battle_phaseBlinkOut, sound_param);
        obj->Timer = 0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;

        return;
    }

    /* show the sprite, then hide it again on odd frames */
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    u32 timer = obj->Timer + 1;
    obj->Timer = timer;
    if (timer & 1) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    s32 remaining = obj->DirectionAngle - BLINK_ANGLE_STEP;
    obj->DirectionAngle = remaining;

    if (remaining <= 0) {
        /* blink finished: leave the sprite visible and advance the phase */
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->DirectionAngle = 0;
        obj->CurPhaseAndPhaseInitialized = BLINK_NEXT_PHASE_battle_phaseBlinkOut;
    }
}

/* battle_phaseBlinkOut(r5 = battle object, r2 = passed on to PlaySoundEffect) */
Next battle_phaseBlinkOut(void) {
    blink_out_phase_battle_phaseBlinkOut(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_wait30ThenCheckPanelSolid ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_current_panel_solid(BattleObject *obj);
/* generated wrapper: object_isCurrentPanelSolid calls its typed function check_current_panel_solid directly (C values, no guest registers) */
static inline u32 call_object_isCurrentPanelSolid_object_wait30ThenCheckPanelSolid(BattleObject *obj) {
    return check_current_panel_solid(obj);
}

enum { PANEL_WAIT_FRAMES = 30, PANEL_WAIT_ACTION_SOLID = 4, PANEL_WAIT_ACTION_NOT_SOLID = 0xC };

/* Wait 30 frames, then pick the object's next action by whether its panel is solid. */
void wait_then_check_panel_solid(BattleObject *obj) {
    /* first frame: start the countdown */
    if (obj->PhaseInitialized == 0) {
        obj->Timer = PANEL_WAIT_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        return;
    }

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    bool panel_solid = call_object_isCurrentPanelSolid_object_wait30ThenCheckPanelSolid(obj) != 0;
    obj->CurAction = panel_solid ? PANEL_WAIT_ACTION_SOLID : PANEL_WAIT_ACTION_NOT_SOLID;
    /* the new action starts from its first phase, uninitialized */
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* object_wait30ThenCheckPanelSolid(r5 = battle object) */
Next object_wait30ThenCheckPanelSolid(void) {
    wait_then_check_panel_solid(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseDispatch ── */
/* the handlers of off_80BD128 (typed functions, called directly) */
u32 tick_phase4_delay(BattleObject *battleObject);
void strike_random_enemy_panels(BattleObject *obj, u32 spawn_x, u32 spawn_y, u32 spawn_z);
WaitResult_battle_objectWait30Frames object_wait_30_frames(BattleObject *object);
/* Selectors of off_80BD128 (a byte offset; the ROM words, in order: 0x080bd135, 0x080bd157, 0x080bd1b9). */
enum {
    RUN_BATTLE_INIT_PHASE4_DELAY = 0,
    RUN_BATTLE_PHASE_STRIKE_RANDOM_ENEMY_PANELS = 4,
    RUN_BATTLE_OBJECT_WAIT30_FRAMES = 8,
};

/* Run the handler for the battle object's current phase:
 * initial delay, striking random enemy panels, or the 30-frame wait. */
void dispatch_battle_phase_battle_phaseDispatch(BattleObject *battle_object, u32 spawn_y, u32 spawn_z) {
    /* CurPhase is already a byte offset into the word table (0, 4, 8). */
    u32 phase = battle_object->CurPhase;
    /* Phase handler jump table (the header has no typed array for it) */

    switch (phase) {
    case RUN_BATTLE_INIT_PHASE4_DELAY:
        tick_phase4_delay(battle_object);
        break;
    case RUN_BATTLE_PHASE_STRIKE_RANDOM_ENEMY_PANELS:
        /* strike_random_enemy_panels takes the handler's address, which the original leaves in its register */
        strike_random_enemy_panels(battle_object,
                                   off_80BD128[RUN_BATTLE_PHASE_STRIKE_RANDOM_ENEMY_PANELS / sizeof(*off_80BD128)],
                                   spawn_y, spawn_z);
        break;
    case RUN_BATTLE_OBJECT_WAIT30_FRAMES:
        object_wait_30_frames(battle_object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battle_phaseDispatch(battle object) */
Next battle_phaseDispatch(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    dispatch_battle_phase_battle_phaseDispatch(G(BattleObject, R5), R2, R3);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initPhase4Delay ── */

/* Phase delay of a battle object: wait out the Timer, then arm Timer2 and
 * move on to the teardown phase (with its "initialized" byte cleared). */
u32 tick_phase4_delay(BattleObject *battleObject) {
    u32 result;
    u32 timerAfterTick;

    /* First frame of this phase: set up the countdown. */
    if (battleObject->PhaseInitialized == 0) {
        battleObject->Timer = 0;
        battleObject->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result = battleObject->Timer;
    timerAfterTick = result - 1;
    battleObject->Timer = timerAfterTick;

    if ((s32)timerAfterTick <= 0) {
        battleObject->Timer2 = BATTLE_OBJ_TIMER2_WAIT_DELAY;
        /* Halfword write: CurPhase = teardown phase, PhaseInitialized = 0. */
        battleObject->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    }
    return result;
}

/* battle_initPhase4Delay(battle object in R5) */
Next battle_initPhase4Delay(void) {
    u32 result = tick_phase4_delay(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseStrikeRandomEnemyPanels ── */
void reset_battle_object_phase(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 spawn_effect_on_random_enemy_panel(BattleObject *object);

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);

enum {
    STRIKE_ANIM = 5,
    STRIKE_SPAWN_PARAMS = 0x10B03, /* parameters of the temporary attack object */
    STRIKE_SOUND = 0xB0,
    STRIKE_DURATION = 15, /* frames per volley */
    STRIKE_SECOND_HIT_TIME = 10,
    STRIKE_THIRD_HIT_TIME = 5,
    STRIKE_NEXT_PHASE = 8
};

/* Attack phase: each volley hits a random enemy panel three times (at timer 15, 10 and 5).
 * Timer2 counts the volleys left; when it runs out the object moves to the next phase.
 * The spawn coordinates are only passed through to the attack object spawn. */
void strike_random_enemy_panels(BattleObject *obj, u32 spawn_x, u32 spawn_y, u32 spawn_z) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = STRIKE_ANIM;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* differs from CurAnim, so the animation restarts */

        BattleObject *linked_object = obj->ExtraObject64;
        reset_battle_object_phase(linked_object);
        u32 attack_x = linked_object != NULL ? PHASE_NOT_INITIALIZED : spawn_x;
        /* the spawn stores its result back over the linked object */
        u32 sound_param = spawn_temp_attack(attack_x, spawn_y, spawn_z, STRIKE_SPAWN_PARAMS, obj, &obj->ExtraWord64,
                                            (uintptr_t)linked_object)
                              .header_flags_or_slot_mask;
        play_sound_effect(STRIKE_SOUND, sound_param);

        obj->Timer = STRIKE_DURATION;
        spawn_effect_on_random_enemy_panel(obj);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Timer == STRIKE_SECOND_HIT_TIME) {
        spawn_effect_on_random_enemy_panel(obj);
    }
    if (obj->Timer == STRIKE_THIRD_HIT_TIME) {
        spawn_effect_on_random_enemy_panel(obj);
    }

    if (obj->Timer-- > 1) {
        return;
    }

    if (obj->Timer2-- > 1) {
        /* start another volley next frame */
        obj->PhaseInitialized = 0;
    } else {
        obj->CurPhaseAndPhaseInitialized = STRIKE_NEXT_PHASE;
    }
}

/* battle_phaseStrikeRandomEnemyPanels(r1, r2, r3 = attack spawn coordinates, r5 = battle object) */
Next battle_phaseStrikeRandomEnemyPanels(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    strike_random_enemy_panels(G(BattleObject, R5), R1, R2, R3);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectWait30Frames ── */
enum {
    WAIT_FRAMES_battle_objectWait30Frames = 30,
    NEXT_ACTION = 0xC,
};

/* Wait 30 frames, then move the battle object on to its next action.
 * The first call starts the timer; every call (including the first) ticks it once. */
WaitResult_battle_objectWait30Frames object_wait_30_frames(BattleObject *object) {
    WaitResult_battle_objectWait30Frames result;

    if (object->PhaseInitialized == 0) {
        object->Timer = WAIT_FRAMES_battle_objectWait30Frames;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.timerBefore = object->Timer;
    result.remainingFrames = result.timerBefore - 1;
    object->Timer = result.remainingFrames;

    if ((s32)result.remainingFrames < 0) {
        /* Time is up: switch action and reset the phase state. */
        object->CurAction = NEXT_ACTION;
        result.remainingFrames = 0;
        object->CurPhaseAndPhaseInitialized = result.remainingFrames;
    }
    return result;
}

Next battle_objectWait30Frames(void) {
    WaitResult_battle_objectWait30Frames result = object_wait_30_frames(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_timedDespawnUpdate ── */
void reset_battle_object_phase(BattleObject *battle_object);

/* Keep a battle object alive for a short countdown, then hide it and switch it to the
 * destroy state. */
void timed_despawn_update(BattleObject *object) {
    /* First frame: pick the animation and start the countdown. */
    if (object->PhaseInitialized == 0) {
        object->CurAnim = CUR_ANIM_DESPAWN;
        /* The second argument is only handed back by the reset, and nothing here uses it. */

        reset_battle_object_phase(object->ExtraObject64);
        object->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Expired (the countdown went below zero). */
    if (object->Timer-- == 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE; /* object header flag cleared when the timer runs out */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

Next battle_timedDespawnUpdate(void) {
    timed_despawn_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnDblHeroObject_80BD20A ── */
enum {
    DBL_HERO_OBJ_INDEX = 0x1F,
    OBJECT_FLAG_10 = 0x10,
};

/* Spawn the DblHero object (type 1) for `parent`: place it on the given panel, give it
 * an element, a damage word and extra vars, and copy the parent's alliance/facing and name ID.
 * The spawner gets panel_y, element and z unchanged as its x, y and z.
 * Returns the object (or NULL) with the two other values the routine leaves behind:
 * panel_y and element, the first replaced by the header flags when an object was spawned. */
DblHeroSpawn spawn_dbl_hero(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *parent,
                            u32 damage_word, u8 *extra_vars) {
    SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

    BattleObject *object = spawn_type1(DBL_HERO_OBJ_INDEX, panel_y, element, z, params).object;
    DblHeroSpawn result = {object, panel_y, element};

    if (object == NULL) {
        return result;
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage_word;
    object->RelatedObject1Ptr = parent;
    object->ExtraWord60 = (uintptr_t)extra_vars;

    /* If the caller supplied extra vars, mark their first byte. */
    if (extra_vars != NULL) {
        *extra_vars = 1;
    }

    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->NameID = parent->NameID;

    u32 flags = (object)->Flags | OBJECT_FLAG_10;
    (object)->Flags = flags;

    result.panel_y_or_header_flags = flags;
    return result;
}

/* spawnDblHeroObject_80BD20A(r0 = panel X, r1 = panel Y, r2 = element, r3 = z,
 * r4 = params, r5 = parent object, r6 = damage word, r7 = extra vars) -> r0 = object or 0 */
Next spawnDblHeroObject_80BD20A(void) {
    u32 parent = R5;
    DblHeroSpawn spawn = spawn_dbl_hero(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(u8, R7));
    R0 = (u32)(uintptr_t)spawn.object;
    R2 = spawn.panel_y_or_header_flags;
    R3 = spawn.r3;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnThreeDimmingCollisionRegions ── */
FrontEdgeResult find_front_edge_panel(u32 panelY, BattleObject *object);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

/* Base value for each region's spawn parameter; the front-edge search's distance value is added to it. */
#define DIMMING_REGION_PARAMS_BASE 0x405FF00u

enum {
    FIRST_PANEL_ROW_battle_spawnThreeDimmingCollisionRegions = 1,
    LAST_PANEL_ROW_battle_spawnThreeDimmingCollisionRegions = 3,
    DIMMING_REGION_LAST_ARG = 3 /* fixed final argument of the region spawner */
};

/* Spawn a dimming collision region for each of the three panel rows. Each one takes
 * its placement from the front-edge panel search and the object's element and damage word. */
void spawn_three_dimming_regions(BattleObject *obj) {
    for (s32 panel_row = FIRST_PANEL_ROW_battle_spawnThreeDimmingCollisionRegions;
         panel_row <= LAST_PANEL_ROW_battle_spawnThreeDimmingCollisionRegions; panel_row++) {
        FrontEdgeResult front_edge = find_front_edge_panel(panel_row, obj);
        u32 spawn_params = DIMMING_REGION_PARAMS_BASE + front_edge.tableValue;

        spawn_dimming_region(front_edge.panelX, panel_row, obj->Element, 0, spawn_params, obj,
                             obj->DamageAndStaminaDamageCounterDisabler, DIMMING_REGION_LAST_ARG);
    }
}

/* battle_spawnThreeDimmingCollisionRegions(r5 = battle object); r4-r7 are preserved */
Next battle_spawnThreeDimmingCollisionRegions(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_three_dimming_regions(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_findFrontEdgePanel_80BD278 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);

typedef struct {
    PanelData *panel;
    u32 leftover;
} call_object_getPanelDataOffset_result_sub_80BD278;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_sub_80BD278 call_object_getPanelDataOffset_sub_80BD278(u32 r0,
                                                                                                           u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result_sub_80BD278){G(PanelData, ((u32)(uintptr_t)result.panelData)),
                                                               result.checkedIndex};
}

enum { COLUMN_PAST_RIGHT_EDGE = 7, COLUMN_PAST_LEFT_EDGE = 0 };

/* Starting one panel ahead of the object, walk forward in row panelY while the panels are
 * valid and belong to the object's side. Returns the column where the walk stopped, plus a
 * byte from byte_80BD2CC chosen by that column's distance from the far end of the field. */
FrontEdgeResult find_front_edge_panel(u32 panelY, BattleObject *object) {
    s32 direction = front_direction_of(object).facing_multiplier;
    u32 panelX = direction + object->PanelX;

    while (panel_on_grid(panelX, panelY).valid != 0) {
        PanelData *panelData = call_object_getPanelDataOffset_sub_80BD278(panelX, panelY).panel;
        if (panelData->Alliance != object->Alliance) {
            break;
        }
        panelX += direction;
    }

    /* The far end is just past the field on the side the object faces. */
    u32 endColumn = direction > 0 ? COLUMN_PAST_RIGHT_EDGE : COLUMN_PAST_LEFT_EDGE;
    s32 distance = endColumn - panelX;
    if (distance < 0) {
        distance = -distance;
    }

    FrontEdgeResult result;
    result.panelX = panelX;
    result.tableValue = byte_80BD2CC[distance];
    return result;
}

/* battleObject_findFrontEdgePanel_80BD278(r1 = panelY, r5 = battle object) -> r0 = panelX, r1 = panelY, r2 = table value */
Next battleObject_findFrontEdgePanel_80BD278(void) {
    u32 panelY = R1;
    FrontEdgeResult result = find_front_edge_panel(panelY, G(BattleObject, R5));
    R0 = result.panelX;
    R1 = panelY;
    R2 = result.tableValue;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectOnRandomEnemyPanel ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
PositiveRngResult step_positive_rng(void);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ObjectFlip read_object_flip(BattleObject *obj);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_ROWS = 3,
    PANEL_LIST_SIZE = 28, /* room for the candidate list in the original's stack frame */
    PANEL_X_MASK = 7,     /* column bits of a packed panel entry */
    EFFECT_DEFAULT = 0x21,
    EFFECT_ALTERNATE = 0x16, /* used when the spawner's Param1 is nonzero */
};

/* List the panels not owned by the object's side, scanning column by column from the
 * one in front of it until leaving the field. Each entry is packed as x | (y << 4).
 * Returns the number of panels listed. */
static u32 collect_enemy_panels_ahead(BattleObject *object, u8 *panels) {
    u32 count = 0;
    u32 direction = front_direction_of(object).facing_multiplier;
    u32 x = object->PanelX + direction;

    for (;; x += direction) {
        for (u32 y = 1; y <= PANEL_ROWS; y++) {
            if (!panel_on_grid(x, y).valid) {
                return count;
            }

            PanelData *panel = panel_data_lookup(x, y).panelData;
            if (panel->Alliance != object->Alliance) {
                panels[count++] = x | (y << 4);
            }
        }
    }
}

/* Spawn a visual effect on a randomly chosen enemy panel ahead of the object.
 * Returns the screen x coordinate the effect was spawned at. */
u32 spawn_effect_on_random_enemy_panel(BattleObject *object) {
    u8 panels[PANEL_LIST_SIZE] = {0};
    u32 count = collect_enemy_panels_ahead(object, panels);

    u32 random = step_positive_rng().value;
    u32 chosen = panels[bios_divide(random, count).remainder];
    u32 panel_x = chosen & PANEL_X_MASK;
    u32 panel_y = chosen >> 4;
    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(panel_x, panel_y);

    u32 flip = read_object_flip(object).flipped;
    u32 effect = EFFECT_DEFAULT;
    if (object->Param1 != 0) {
        effect = EFFECT_ALTERNATE;
    }

    /* z = 0; effect id with the object's flip in the second byte */
    spawn_effect_object_0(pos.x, pos.y, 0, effect + (flip << 8));
    return pos.x;
}

/* battle_spawnEffectOnRandomEnemyPanel(r5 = battle object); r4 and r5 are preserved */
Next battle_spawnEffectOnRandomEnemyPanel(void) {
    u32 object = R5;
    u32 saved_r4 = R4;
    R1 = spawn_effect_on_random_enemy_panel(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sprite_setShaderFromDirectionAngle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_sprite_setShaderFromDirectionAngle(u32 color_shader,
                                                                                 ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* One step in each of the red, green and blue channels of a BGR555 colour. */
#define GREY_BGR555_STEP 0x421

/* Tint the object's sprite with a grey shader whose brightness comes from the
 * object's DirectionAngle byte (the same level in all three colour channels). */
DirectionAngleShader set_shader_from_direction_angle(BattleObject *object, ObjectHeader *object_addr) {
    DirectionAngleShader shader;

    shader.level = object->DirectionAngle;
    shader.color = shader.level * GREY_BGR555_STEP;
    call_sprite_setColorShader_sprite_setShaderFromDirectionAngle(shader.color, object_addr);
    return shader;
}

Next sprite_setShaderFromDirectionAngle(void) {
    DirectionAngleShader shader = set_shader_from_direction_angle(G(BattleObject, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}
