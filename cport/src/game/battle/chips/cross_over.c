/*
 * battle/chips/cross_over.c
 * The CrosOver program advance.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x21_80BDBA4 ── */
/* the handlers of off_80BDBBC (typed functions, called directly) */
void init_object_and_dispatch(BattleObject *obj);
void dispatch_action_phase(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 attack_y, u32 attack_z);
void free_object_and_clear_extra_vars(BattleObject *object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Per-frame update of a type-1 battle object (index 0x21): run its current state
 * (init battleObject_setupActorFromRelated_80BDBC8, action-phase dispatch, or free), then update its sprite.
 * The values after the object are handed on to the action phase and to the sprite update. */
static void update_object_t1_0x21(BattleObject *object, u32 collision_data_addr, u32 setup_address, u32 palette_record,
                                  u32 frame_data, u32 carry_overflow) {
    /* State handler jump table, indexed by the state's byte offset */
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_and_dispatch(object);
        break;
    case CUR_STATE_UPDATE:
        dispatch_action_phase(object, palette_record, frame_data, collision_data_addr, setup_address);
        break;
    case CUR_STATE_DESTROY:
        free_object_and_clear_extra_vars(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7928b5d0) */
        break;
    }
    update_object_sprite_frame(object, palette_record, frame_data, carry_overflow);
}

/* t1_0x21_80BDBA4(r5 = battle object) */
Next t1_0x21_80BDBA4(void) {
    update_object_t1_0x21(G(BattleObject, R5), R8, R9, R2, R3,
                          ((u32)CARRY_FLAG() << 31) | ((u32)(CARRY_FLAG() != OVERFLOW_FLAG()) << 30));
    RETURN_TO_CALLER();
}

/* ── battleObject_setupActorFromRelated_80BDBC8 ── */
ActorSprite sprite_of_actor(u32 name_id, BattleObject *stats_owner);
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
CleanupResult cleanup_battle_object(BattleObject *object_addr, u32 skipMask, BattleObject *callerR5);
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
SpawnHelperRest run_spawn_helper(u32 group, u32 kind, u32 spawn_arg, BattleObject *owner);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
PlacementPanel find_placement_panel_ahead(BattleObject *object);
SpawnType21Result spawn_type1_object_21(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                        u32 damage, u8 *spawnedFlag);
void dispatch_action_phase(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 attack_y, u32 attack_z);

enum {
    DUO_NAME_ID_MEGAMAN = 0x1A0, /* also stands for the names up to the next one */
    DUO_NAME_ID_LAST_NAVI = 0x1AB,
    DUO_KEEP_MASK = 0xF, /* what the cleanup of the related object leaves alone */
    DUO_PARTNER_SPRITE_CATEGORY = 0xC,
    DUO_PARTNER_SPRITE_INDEX = 0xF,
    DUO_SPRITE_FLAGS = 0x80,
    DUO_NAVI_VARIANT = 0x2C, /* navi stat that picks the palette */
    DUO_PARTNER_PARAMS = 1,
};

/* Take the name and AI data of the related object and pick the sprite to show. The names of the player's navis all
 * become MegaMan's and get sprite 0/0; ExtraWord70 says whether the object looks like the related one. */
static ActorSprite take_related_identity(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;
    bool looks_like_related = related->NameID == DUO_NAME_ID_MEGAMAN || related->NameID > DUO_NAME_ID_LAST_NAVI;
    obj->NameID = looks_like_related ? related->NameID : DUO_NAME_ID_MEGAMAN;
    obj->AIDataPtr = related->AIDataPtr;
    obj->ExtraWord70 = looks_like_related;
    cleanup_battle_object(related, DUO_KEEP_MASK, obj);
    return looks_like_related ? sprite_of_actor(obj->NameID, related) : (ActorSprite){0, 0};
}

static void load_duo_sprite(BattleObject *obj, ActorSprite sprite) {
    ObjectHeader *header = (ObjectHeader *)obj;
    load_object_sprite_sprite_load(DUO_SPRITE_FLAGS, sprite.category, sprite.index, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);
    obj->CurAnim = 0;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* so that animation 0 starts afresh */
}

/* Look for a panel ahead to stand on. If there is one, spawn the partner for it; each of the two keeps the other's
 * address in ExtraWord64. */
static void spawn_duo_partner(BattleObject *obj) {
    obj->ExtraWord64 = 0;
    PlacementPanel panel = find_placement_panel_ahead(obj);
    obj->FuturePanelX = panel.stopColumn;
    obj->FuturePanelY = panel.stopRow;
    if (panel.column == 0) {
        return;
    }
    BattleObject *partner =
        spawn_type1_object_21(panel.column, panel.row, obj->Element, panel.stopRow, DUO_PARTNER_PARAMS,
                              obj->RelatedObject1Ptr, obj->DamageAndStaminaDamageCounterDisabler, NULL)
            .object;
    partner->ExtraWord64 = (uintptr_t)obj;
    obj->ExtraWord64 = (uintptr_t)partner;
    partner->FuturePanelXY = obj->FuturePanelXY;
    partner->DirectionFlip = 1;
}

/* Set up one of two objects that attack together, then run its first action. The lead (Param1 is 0) is built from its
 * related object and spawns the partner, which has a sprite of its own. */
void init_object_and_dispatch(BattleObject *obj) {
    bool is_lead = obj->Param1 == 0;
    ActorSprite sprite = {DUO_PARTNER_SPRITE_CATEGORY, DUO_PARTNER_SPRITE_INDEX};
    if (is_lead) {
        sprite = take_related_identity(obj);
    } else {
        sprite_decompress_temp(DUO_PARTNER_SPRITE_CATEGORY, DUO_PARTNER_SPRITE_INDEX);
    }
    load_duo_sprite(obj, sprite);

    set_coordinates_from_panels(obj);
    if (is_lead) {
        BattleObject *related = obj->RelatedObject1Ptr;
        obj->XCoord = related->XCoord;
        obj->YCoord = related->YCoord;
        obj->ZCoord = related->ZCoord;
        u32 row_magnitude;
        update_object_panels_with_row_magnitude(obj, &row_magnitude);
    }
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    if (is_lead) {
        VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(obj->NameID);
        run_spawn_helper(actor.actor_type, actor.ai_index, 1, obj);
        u32 variant = get_navi_stats_byte_GetBattleNaviStatsByte(obj->Alliance, DUO_NAVI_VARIANT);
        set_sprite_palette(naviPaletteIndexTable_80203EA[variant], (ObjectHeader *)obj);
        spawn_duo_partner(obj);
    }

    obj->Param4 = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    dispatch_action_phase(obj, 0, 0, 0, 0);
}

/* battleObject_setupActorFromRelated_80BDBC8(r5 = battle object) */
Next battleObject_setupActorFromRelated_80BDBC8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_object_and_dispatch(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActionPhase ── */
PhaseWaitResult_battle_phasePlaySoundAndWait play_sound_and_wait(BattleObject *object, u32 sound_param);
void advance_when_linked_object_done(BattleObject *object);
void run_current_phase_sub_80BDD88(BattleObject *object, SpawnPosition position, SpawnPosition actor_position);
void run_current_phase_sub_80BDEC0(BattleObject *object, u32 bossAttackArg);
WaitPhaseResult wait_phase_play_sound_and_advance(BattleObject *obj, u32 sound_arg);
void dispatch_by_phase(BattleObject *object, u32 spawn_y, u32 spawn_z);
void run_object_phase_sub_80BE22E(BattleObject *object, u32 soundArg);

/* CurAction values (byte offsets into the two handler tables) */
enum {
    DUO_LEAD_START = 0, /* Param1 is 0 */
    DUO_LEAD_FOLLOW_PARTNER = 4,
    DUO_LEAD_ATTACK = 8,
    DUO_LEAD_END = 0xC,
    DUO_PARTNER_START = 0, /* Param1 is not 0 */
    DUO_PARTNER_ATTACK = 4,
    DUO_PARTNER_END = 8,
};

/* Runs the current action of one of two objects that attack together; Param1 tells which one it is. Some
 * actions spawn an attack and hand on the spawn values, which are leftovers of the caller. */
void dispatch_action_phase(BattleObject *object, u32 spawn_y, u32 spawn_z, u32 attack_y, u32 attack_z) {
    if (object->Param1 == 0) {
        switch (object->CurAction) {
        case DUO_LEAD_START:
            play_sound_and_wait(object, 0);
            break;
        case DUO_LEAD_FOLLOW_PARTNER:
            advance_when_linked_object_done(object);
            break;
        case DUO_LEAD_ATTACK: {
            SpawnPosition position = {0, spawn_y, spawn_z};
            SpawnPosition attack_position = {0, attack_y, attack_z};
            run_current_phase_sub_80BDD88(object, position, attack_position);
            break;
        }
        case DUO_LEAD_END:
            run_current_phase_sub_80BDEC0(object, 0);
            break;
        default: /* past the handler table */
            break;
        }
        return;
    }
    switch (object->CurAction) {
    case DUO_PARTNER_START:
        wait_phase_play_sound_and_advance(object, 0);
        break;
    case DUO_PARTNER_ATTACK:
        dispatch_by_phase(object, spawn_y, spawn_z);
        break;
    case DUO_PARTNER_END:
        run_object_phase_sub_80BE22E(object, 0);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_dispatchActionPhase(r5 = battle object) */
Next battle_dispatchActionPhase(void) {
    u32 saved_r4 = R4;
    dispatch_action_phase(G(BattleObject, R5), R2, R3, R8, R9);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_phasePlaySoundAndWait ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

static const u32 U32_SIGN_BIT_battle_phasePlaySoundAndWait = 0x80000000u;
static const u32 S32_MAX_AS_U32 = 0x7FFFFFFFu;

enum {
    ACTION_ENTRY_BYTES = 4,          /* distance from one action entry to the next */
    PHASE_STARTED_RESULT = 4,        /* result reported on the frame the phase starts */
    PHASE_START_SOUND_EFFECT = 0x94, /* sound played on the frame the phase starts */
};

static PhaseWaitResult_battle_phasePlaySoundAndWait phase_wait_result(u32 value, bool carry, bool overflow) {
    PhaseWaitResult_battle_phasePlaySoundAndWait result;

    result.value = value;
    if (overflow) {
        result.carry_a = carry ? U32_SIGN_BIT_battle_phasePlaySoundAndWait : S32_MAX_AS_U32;
        result.carry_b = carry ? U32_SIGN_BIT_battle_phasePlaySoundAndWait : 1u;
    } else {
        result.carry_a = carry ? ~0u : 0u; /* all ones */
        result.carry_b = carry ? 1u : 0u;
    }
    return result;
}

/* Battle phase: play sound 0x94, hold for 60 frames, then advance to the next action. */
PhaseWaitResult_battle_phasePlaySoundAndWait play_sound_and_wait(BattleObject *object, u32 sound_param) {
    if (object->PhaseInitialized == 0) {
        /* First frame: start the sound, the timer and the animation. */
        SoundQueueFlags sound = play_sound_effect(PHASE_START_SOUND_EFFECT, sound_param);

        object->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        /* Carry and overflow stay as the sound request left them. */
        return (PhaseWaitResult_battle_phasePlaySoundAndWait){PHASE_STARTED_RESULT, sound.lhs, sound.rhs};
    }

    u32 timer = object->Timer - 1;
    object->Timer = timer;
    if ((s32)timer > 0) {
        return phase_wait_result(timer, true, false); /* still waiting: no borrow */
    }

    /* Time is up: next action, starting again at its first phase. */
    object->CurAction += ACTION_ENTRY_BYTES;
    object->CurPhaseAndPhaseInitialized = 0;
    return phase_wait_result(0, false, false);
}

/* battle_phasePlaySoundAndWait(r5 = battle object, r2 = passed to PlaySoundEffect) */
Next battle_phasePlaySoundAndWait(void) {
    PhaseWaitResult_battle_phasePlaySoundAndWait result = play_sound_and_wait(G(BattleObject, R5), R2);
    R0 = result.value;
    SET_FLAGS_ADD(result.carry_a, result.carry_b);
    SET_FLAGS_NZ(result.value);
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceWhenLinkedObjectDone_80BDD70 ── */
enum {
    LINKED_ACTION_FINISHED = 4, /* linked object's action that releases this one */
    ACTION_AFTER_LINKED_OBJECT = 8
};

/* Move this object to its next action once its linked object is gone or has reached its finishing action. */
void advance_when_linked_object_done(BattleObject *object) {
    const BattleObject *linked = object->ExtraObject64;

    if (linked != NULL && linked->CurAction != LINKED_ACTION_FINISHED) {
        return; /* still busy: keep waiting */
    }

    object->CurAction = ACTION_AFTER_LINKED_OBJECT;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_advanceWhenLinkedObjectDone_80BDD70(r5 = battle object) */
Next battleObject_advanceWhenLinkedObjectDone_80BDD70(void) {
    advance_when_linked_object_done(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseTableEntry_80BDD88 ── */
u32 update_countdown_phase(BattleObject *object);
void enemy_shoot_projectile_phase(BattleObject *object, SpawnPosition position, SpawnPosition actor_position);
SelfDestructResult_battle_objectTimedSelfDestructPhase timed_self_destruct_phase(BattleObject *obj);

/* CurPhase values: byte offsets into the phase handler table. */
enum { PHASE_COUNTDOWN = 0, PHASE_SHOOT_PROJECTILE = 4, PHASE_TIMED_SELF_DESTRUCT = 8 };

/* Dispatch on the battle object's current phase. The two positions are for the attack
 * objects of the shooting phase. */
void run_current_phase_sub_80BDD88(BattleObject *object, SpawnPosition position, SpawnPosition actor_position) {
    u32 phase = object->CurPhase;

    switch (phase) {
    case PHASE_COUNTDOWN:
        update_countdown_phase(object);
        break;
    case PHASE_SHOOT_PROJECTILE:
        /* the original leaves the address of the handler where the X goes */
        position.x = off_80BDD9C[phase / sizeof(*off_80BDD9C)];
        enemy_shoot_projectile_phase(object, position, actor_position);
        break;
    case PHASE_TIMED_SELF_DESTRUCT:
        timed_self_destruct_phase(object);
        break;
    default: /* past the table: not a valid phase */
        break;
    }
}

/* battleObject_dispatchPhaseTableEntry_80BDD88(r5 = battle object) */
Next battleObject_dispatchPhaseTableEntry_80BDD88(void) {
    u32 saved_r4 = R4;
    run_current_phase_sub_80BDD88(G(BattleObject, R5), (SpawnPosition){0, R2, R3}, (SpawnPosition){0, R8, R9});
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseTimer_80BDDA8 ── */
#define NEXT_PHASE_TIMER2      0xC
#define NEXT_PHASE_sub_80BDDA8 4

/* Count down this battle object's phase timer; when it runs out, set Timer2 and
 * switch to the next phase. */
u32 update_countdown_phase(BattleObject *object) {
    u32 result;
    u32 frames_left;

    /* First frame of the phase: reset the timer. The phase-initialized value
     * is the same number the original stores in this byte. */
    if (object->PhaseInitialized == 0) {
        object->Timer = 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result = object->Timer;
    frames_left = result - 1;
    object->Timer = frames_left;

    if ((s32)frames_left <= 0) {
        object->Timer2 = NEXT_PHASE_TIMER2;
        /* Also clears PhaseInitialized, so the next phase sets itself up. */
        object->CurPhaseAndPhaseInitialized = NEXT_PHASE_sub_80BDDA8;
    }
    return result;
}

Next battleObject_tickPhaseTimer_80BDDA8(void) {
    u32 result = update_countdown_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_enemyShootProjectilePhase ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 spawn_temp_attack_from_actor_state(u32 *resultSlot, u32 attackParam, BattleObject *actor, u32 spawnY, u32 spawnZ);
void reset_battle_object_phase(BattleObject *battle_object);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
EndAnimResult end_anim_and_refresh(BattleObject *object, u32 secondValue, u32 paletteRecord, u32 lastUpdateValue,
                                   bool carry, bool overflow);
SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE spawn_and_init_type3(u32 panel_x, u32 panel_y, u32 element,
                                                                            u32 spawn_z, u32 spawn_params,
                                                                            BattleObject *related_object,
                                                                            u32 damage_counter_disabler);

enum {
    SHOOT_TICKS = 10,
    SHOOT_PHASE_DONE = 8, /* the next phase, not yet initialized */
    SHOOT_PLAIN_ATTACK_PARAMS = 0x10006,
    SHOOT_ATTACK_PARAMS = 0x10005,
    SHOOT_PROJECTILE_Z = 0x100000,
    SHOOT_PROJECTILE_PARAMS = 0x1D,
    SHOOT_PROJECTILE_DAMAGE = 0x83001E
};

/* First tick: start the shooting animation, spawn the two temporary attack objects and the projectile.
 * The two positions are for the attack objects: ACTOR_POSITION for one that is built from the actor's state. */
static void fire_enemy_projectile(BattleObject *object, SpawnPosition position, SpawnPosition actor_position) {
    object->CurAnim = CUR_ANIM_DIM_ATTACK;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    object->Timer = SHOOT_TICKS;
    play_sound_effect(SOUND_BUSTER_6A, position.y);
    BattleObject *previous = object->ExtraObject68;
    reset_battle_object_phase(previous);

    /* the second attack object takes the position that the first one ends with */
    if (object->ExtraWord70 != 0) {
        position = actor_position;
        position.x =
            spawn_temp_attack_from_actor_state(&object->ExtraWord68, 1, object, actor_position.y, actor_position.z);
    } else {
        u32 attack_x = previous != NULL ? PHASE_NOT_INITIALIZED : position.x;
        SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 attack = spawn_linked_temp_attack(
            attack_x, position.y, position.z, SHOOT_PLAIN_ATTACK_PARAMS, object, &object->ExtraWord68, 0, &position.z);
        position.x = attack.active_flags_or_incoming_value;
        position.y = attack.header_flags_or_slot_mask;
    }
    previous = object->ExtraObject6c;
    reset_battle_object_phase(previous);
    if (previous != NULL) {
        position.x = PHASE_NOT_INITIALIZED;
    }
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 attack =
        spawn_linked_temp_attack(position.x, position.y, position.z, SHOOT_ATTACK_PARAMS, object, &object->ExtraWord6c,
                                 (uintptr_t)previous, &position.z);

    /* the projectile goes on the panel in front; its element is what ending the animation leaves */
    u32 element = end_anim_and_refresh(object->RelatedObject2Ptr, attack.active_flags_or_incoming_value,
                                       attack.header_flags_or_slot_mask, position.z, false, false)
                      .paletteRecord;
    SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE projectile =
        spawn_and_init_type3(front_direction_of(object).facing_multiplier + object->PanelX, object->PanelY, element,
                             SHOOT_PROJECTILE_Z, SHOOT_PROJECTILE_PARAMS, object, SHOOT_PROJECTILE_DAMAGE);
    if (projectile.spawned != 0) {
        ((ObjectHeader *)(uintptr_t)projectile.spawned)->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Enemy shooting phase: fire on the first tick, wait, then shoot again while Timer2 lasts or go to the next phase. */
void enemy_shoot_projectile_phase(BattleObject *object, SpawnPosition position, SpawnPosition actor_position) {
    if (object->PhaseInitialized == 0) {
        fire_enemy_projectile(object, position, actor_position);
    }
    s32 ticks_left = object->Timer - 1;
    object->Timer = ticks_left;
    if (ticks_left > 0) {
        return;
    }
    s32 shots_left = object->Timer2 - 1;
    object->Timer2 = shots_left;
    if (shots_left > 0) {
        object->PhaseInitialized = 0; /* fire again on the next tick */
    } else {
        object->CurPhaseAndPhaseInitialized = SHOOT_PHASE_DONE;
    }
}

/* battle_enemyShootProjectilePhase(r5 = battle object, r1-r3, r8, r9) */
Next battle_enemyShootProjectilePhase(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    enemy_shoot_projectile_phase(G(BattleObject, R5), (SpawnPosition){R1, R2, R3}, (SpawnPosition){0, R8, R9});
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectTimedSelfDestructPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_battle_objectTimedSelfDestructPhase(u32 battle_object) {
    reset_battle_object_phase(G(BattleObject, battle_object));
}

VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_battle_objectTimedSelfDestructPhase;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_objectTimedSelfDestructPhase
call_unpackVerActorTyAndAIIdx_800F29C_battle_objectTimedSelfDestructPhase(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_objectTimedSelfDestructPhase){result.actor_type,
                                                                                              result.ai_index};
}

void teardown_run(u32 kind, u32 slot, u32 entry_r5);
KillResult kill_object_with_dependents(BattleObject *obj);

/* Count down a short timer, then either destroy the object (and its related object)
 * or, if FuturePanelX is set, switch it to action 0xC. */
SelfDestructResult_battle_objectTimedSelfDestructPhase timed_self_destruct_phase(BattleObject *obj) {
    u32 timer;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = 0;
        call_battle_resetObjectPhaseCounter_80B8E58_battle_objectTimedSelfDestructPhase(obj->ExtraWord68);
        call_battle_resetObjectPhaseCounter_80B8E58_battle_objectTimedSelfDestructPhase(obj->ExtraWord6c);
        obj->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    timer = obj->Timer;
    obj->Timer = timer - 1;

    if (timer >= 1) {
        /* still counting down: the flags are those of the decrement */
        return (SelfDestructResult_battle_objectTimedSelfDestructPhase){timer - 1, timer, 1, timer - 1};
    }

    if (obj->FuturePanelX != 0) {
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
        return (SelfDestructResult_battle_objectTimedSelfDestructPhase){0, timer, 1, 0};
    }

    /* tear the object down by its name ID, then destroy it */
    call_unpackVerActorTyAndAIIdx_800F29C_result_battle_objectTimedSelfDestructPhase actor =
        call_unpackVerActorTyAndAIIdx_800F29C_battle_objectTimedSelfDestructPhase(obj->NameID);
    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)obj);

    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    KillResult killed = kill_object_with_dependents(obj->RelatedObject1Ptr);
    return (SelfDestructResult_battle_objectTimedSelfDestructPhase){killed.script_offset, killed.cmp_lhs,
                                                                    killed.cmp_rhs, killed.flag_source};
}

/* battle_objectTimedSelfDestructPhase(r5 = battle object) */
Next battle_objectTimedSelfDestructPhase(void) {
    u32 kept_value = R4, object = R5;
    timed_self_destruct_phase(G(BattleObject, R5));
    R4 = kept_value;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseHandler_80BDEC0 ── */
void advance_phase_after_timer30(BattleObject *obj);
SpawnEntryResult run_object_spawn_entry(BattleObject *object);
BackwardStepResult commit_backward_step_phase(BattleObject *obj);
void run_boss_attack_phase(BattleObject *self, u32 r1, u32 r2);
void run_wait_phase(BattleObject *object);
DelayedAppearStep delayed_appear_step(BattleObject *obj);
SpawnEnemyResult spawn_enemy_and_destroy(BattleObject *object, u32 r1);

/* CurPhase values: byte offsets into the phase handler table. */
enum {
    PHASE_WAIT_AFTER_ENTRY = 0x0,
    PHASE_SPAWN_ENTRY = 0x4,
    PHASE_BACKWARD_STEP = 0x8,
    PHASE_BOSS_ATTACK = 0xC,
    PHASE_WAIT_COUNTDOWN = 0x10,
    PHASE_DELAYED_APPEAR = 0x14,
    PHASE_SPAWN_ENEMY = 0x18
};

/* Run the handler for the battle object's current phase.
 * Some handlers also take their own table address; the boss attack passes on a further value from the caller. */
void run_current_phase_sub_80BDEC0(BattleObject *object, u32 bossAttackArg) {
    u32 phase = object->CurPhase;
    u32 handlerAddress = off_80BDED4[phase / sizeof(u32)];

    switch (phase) {
    case PHASE_WAIT_AFTER_ENTRY:
        advance_phase_after_timer30(object);
        break;
    case PHASE_SPAWN_ENTRY:
        run_object_spawn_entry(object);
        break;
    case PHASE_BACKWARD_STEP:
        commit_backward_step_phase(object);
        break;
    case PHASE_BOSS_ATTACK:
        run_boss_attack_phase(object, handlerAddress, bossAttackArg);
        break;
    case PHASE_WAIT_COUNTDOWN:
        run_wait_phase(object);
        break;
    case PHASE_DELAYED_APPEAR:
        delayed_appear_step(object);
        break;
    case PHASE_SPAWN_ENEMY:
        spawn_enemy_and_destroy(object, handlerAddress);
        break;
    default:
        /* past the end of the handler table: not a valid phase */
        break;
    }
}

/* battleObject_dispatchCurPhaseHandler_80BDEC0(r5 = battle object, r2 = passed on to the boss attack phase) */
Next battleObject_dispatchCurPhaseHandler_80BDEC0(void) {
    run_current_phase_sub_80BDEC0(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_advancePhaseAfterTimer30 ── */
enum {
    PHASE_TIMER_FRAMES = 30,
    NEXT_PHASE = 4, /* halfword write: sets CurPhase and clears PhaseInitialized */
};

/* Wait 30 frames in the current phase of a battle object, then advance to the next phase.
 * The timer is started on the first call of the phase. */
void advance_phase_after_timer30(BattleObject *obj) {
    u32 timer_before;
    u32 timer_left;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = PHASE_TIMER_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    timer_before = obj->Timer;
    timer_left = timer_before - 1;
    obj->Timer = timer_left;

    if ((s32)timer_left <= 0) {
        obj->CurPhaseAndPhaseInitialized = NEXT_PHASE;
    }
}

Next battleObject_advancePhaseAfterTimer30(void) {
    advance_phase_after_timer30(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runObjectSpawnEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_battle_runObjectSpawnEntry(u32 battle_object) {
    reset_battle_object_phase(G(BattleObject, battle_object));
}

enum {
    PHASE_AFTER_SPAWN_ENTRY = 8 /* phase that follows the spawn-entry wait */
};

/* Spawn-entry phase of a battle object: on the first frame, play animation 4 and
 * reset the phase counters of the two linked objects, then wait 4 frames before
 * advancing to the next phase. */
SpawnEntryResult run_object_spawn_entry(BattleObject *object) {
    SpawnEntryResult result = {0};
    s32 timer;

    if (object->PhaseInitialized == 0) {
        object->CurAnim = CUR_ANIM_DESPAWN;
        call_battle_resetObjectPhaseCounter_80B8E58_battle_runObjectSpawnEntry(object->ExtraWord68);
        call_battle_resetObjectPhaseCounter_80B8E58_battle_runObjectSpawnEntry(object->ExtraWord6c);
        object->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.oldTimer = object->Timer;
    timer = result.oldTimer - 1;
    object->Timer = timer;

    if (timer <= 0) {
        /* Wait is over: switch to the next phase, not yet initialized. */
        object->CurPhaseAndPhaseInitialized = PHASE_AFTER_SPAWN_ENTRY;
    }
    return result;
}

Next battle_runObjectSpawnEntry(void) {
    run_object_spawn_entry(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_commitBackwardStepPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_commitBackwardStepPhase(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_ai_commitBackwardStepPhase(u32 object, u32 aux, u32 wanted_set,
                                                                              u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

void set_coordinates_from_panels(BattleObject *battleObject);

enum {
    /* Next AI phase (stored with PhaseInitialized = 0) once the step delay runs out. */
    PHASE_AFTER_STEP_BLOCKED = 0x18,
    PHASE_AFTER_STEP_TAKEN = 0x0C,

    /* Panel flags the target panel must have, and those it must not have for each alliance. */
    STEP_PANEL_REQUIRED_FLAGS = 0x10,
    STEP_PANEL_FORBIDDEN_FLAGS_ALLIANCE_0 = 0x7800000,
    STEP_PANEL_FORBIDDEN_FLAGS_OTHER_ALLIANCE = 0xB800000
};

/* Try to move the object one panel backward from its future panel. */
static void try_backward_step(BattleObject *obj) {
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;

    u32 front = call_object_getFrontDirection_ai_commitBackwardStepPhase(obj);
    u32 panel_x = obj->FuturePanelX - front;
    u32 panel_y = obj->FuturePanelY;

    /* The panels that may be entered depend on which side the object is on. */
    u32 forbidden_flags = STEP_PANEL_FORBIDDEN_FLAGS_ALLIANCE_0;
    if (obj->Alliance != 0) {
        forbidden_flags = STEP_PANEL_FORBIDDEN_FLAGS_OTHER_ALLIANCE;
    }

    bool can_step = call_object_checkPanelParameters_ai_commitBackwardStepPhase(
                        panel_x, panel_y, STEP_PANEL_REQUIRED_FLAGS, forbidden_flags) != 0;
    if (can_step) {
        obj->PanelX = panel_x;
        obj->PanelY = panel_y;
        set_coordinates_from_panels(obj);
    } else {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    /* Remember whether the step happened, then wait a few frames. */
    obj->Param4 = can_step;
    obj->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* AI phase: commit a backward step on the first frame, then count down and
 * switch to the follow-up phase depending on whether the step succeeded.
 * The handler address passed by the phase dispatcher is not used, and of the
 * returned struct only the timer value before the countdown is filled in. */
BackwardStepResult commit_backward_step_phase(BattleObject *obj) {
    BackwardStepResult result = {0};

    if (obj->PhaseInitialized == 0) {
        try_backward_step(obj);
    }

    result.timer_before = obj->Timer;
    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;

    if (frames_left <= 0) {
        if (obj->Param4 == 0) {
            obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_STEP_BLOCKED;
        } else {
            obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_STEP_TAKEN;
        }
    }
    return result;
}

/* ai_commitBackwardStepPhase(r5 = battle object) */
Next ai_commitBackwardStepPhase(void) {
    commit_backward_step_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runBossAttackPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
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

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_runBossAttackPhase(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_runBossAttackPhase(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_runBossAttackPhase;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_runBossAttackPhase
call_object_getCoordinatesForPanels_battle_runBossAttackPhase(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_runBossAttackPhase){result.x, result.y};
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_battle_runBossAttackPhase(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
NaviIdResult resolve_navi_id_from_actor(BattleObject *battleObj);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
DimmingRegionSpawn spawn_and_flag_region(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                         BattleObject *template_obj, u32 damage, u32 region_colors);
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);

enum {
    BOSS_ATTACK_SOUND = 0xB0,
    BOSS_ATTACK_VALUE = 3, /* what every ordinary attack variant has in byte_80EBB64 */
    BOSS_ATTACK_FIRE_FRAME = 0xA,
    BOSS_ATTACK_LAST_FRAME = 0x32,
    BOSS_NEXT_PHASE = 0x10,
    STRIKE_EFFECT = 0x18,
    STRIKE_EFFECT_STRONG = 0x36,
    STRIKE_EFFECT_Z = 0x10 << 16,
    STRIKE_REGION_PARAMS = 0x405FF01,
    STRIKE_REGION_PARAMS_STRONG = 0x405FF13,
    STRIKE_REGION_COLORS = 3,
    STRIKE_SHAKE_MAGNITUDE = 1,
    STRIKE_SHAKE_MAGNITUDE_STRONG = 3,
    STRIKE_SHAKE_FRAMES = 0x19,
    STRIKE_SHAKE_FRAMES_STRONG = 0x23,
    STRIKE_EXTRA_OBJECT_PARAMS = 0x11E00,
    STRIKE_EXTRA_OBJECT_PARAMS_STRONG = 0x12800
};

/* First frame: play the sound and spawn the temporary attack object. */
static void boss_attack_setup(BattleObject *self, u32 soundParam, u32 spawnZ) {
    AIData *aiData;
    u32 params;

    self->CurAnim = CUR_ANIM_ATTACK_START;
    play_sound_effect(BOSS_ATTACK_SOUND, soundParam);

    /* Temporarily disguise the related object's AI as actor type 2, index 0,
     * so the lookups and the spawn below see that identity. */
    aiData = self->RelatedObject1Ptr->AIDataPtr;
    self->ExtraByte74 = aiData->ActorType;
    self->ExtraByte75 = aiData->AIIndex;
    aiData->ActorType = ACTOR_TYPE_PLAYER;
    aiData->AIIndex = 0;

    /* Pack the attack parameters: actor slot, 1, navi id, attack value. The original looks the value up by an
     * attack variant that this object does not have (docs/ORIGINAL_BUGS.md). */
    call_battle_getSpecialActorSlotIfAiMatches_80EBB78_result actor =
        call_battle_getSpecialActorSlotIfAiMatches_80EBB78(self);
    params = ((actor.slot << 8) + 1) << 8;
    NaviIdResult navi = resolve_navi_id_from_actor(self);
    params = (params + navi.naviId) << 8;
    params += BOSS_ATTACK_VALUE;

    spawn_linked_temp_attack(self->AIDataPtr->AIIndex, actor.version, spawnZ, params, self, &self->ExtraWord68,
                             BOSS_ATTACK_VALUE, &spawnZ);

    /* Restore the related object's real AI identity */
    aiData = self->RelatedObject1Ptr->AIDataPtr;
    aiData->ActorType = self->ExtraByte74;
    aiData->AIIndex = self->ExtraByte75;

    self->Timer = 0;
    self->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Fire frame: visual effect, hit region in front of the boss, and screen shake. */
static void boss_attack_fire(BattleObject *self) {
    u32 effectId = STRIKE_EFFECT;
    u32 regionParams = STRIKE_REGION_PARAMS;
    u32 shakeStrength = STRIKE_SHAKE_MAGNITUDE;
    u32 shakeDuration = STRIKE_SHAKE_FRAMES;
    u32 extraObjectParams = STRIKE_EXTRA_OBJECT_PARAMS;

    /* Stronger version when Param4 of the linked object is set */
    BattleObject *linked = self->ExtraObject64;
    if (linked != NULL && linked->Param4 != 0) {
        effectId = STRIKE_EFFECT_STRONG;
        regionParams = STRIKE_REGION_PARAMS_STRONG;
        shakeStrength = STRIKE_SHAKE_MAGNITUDE_STRONG;
        shakeDuration = STRIKE_SHAKE_FRAMES_STRONG;
        extraObjectParams = STRIKE_EXTRA_OBJECT_PARAMS_STRONG;
    }

    /* Effect on the panel in front, mirrored to match the boss */
    u32 effectParams = (call_object_getFlip_battle_runBossAttackPhase(self) << 8) + effectId;
    u32 panelX = call_object_getFrontDirection_battle_runBossAttackPhase(self);
    panelX += self->PanelX;
    call_object_getCoordinatesForPanels_result_battle_runBossAttackPhase pos =
        call_object_getCoordinatesForPanels_battle_runBossAttackPhase(panelX, self->PanelY);
    spawn_effect_object_0(pos.x, pos.y, STRIKE_EFFECT_Z, effectParams);

    /* Damaging region on that same panel */
    panelX = call_object_getFrontDirection_battle_runBossAttackPhase(self);
    panelX += self->PanelX;
    u32 panelY = self->PanelY;
    u32 element = self->Element;
    DimmingRegionSpawn region =
        spawn_and_flag_region(panelX, panelY, element, 0, regionParams, self,
                              self->DamageAndStaminaDamageCounterDisabler, STRIKE_REGION_COLORS);

    u32 shake = call_camera_initShakeEffect_80302a8_battle_runBossAttackPhase(shakeStrength, shakeDuration);

    spawn_with_extra_vars(shakeDuration, shake, region.element, extraObjectParams, STRIKE_REGION_COLORS);
}

/* Boss attack phase: set up on the first frame, strike on frame 10,
 * and move to the next phase once the timer passes 50. */
static void boss_attack_phase(BattleObject *self, u32 soundParam, u32 spawnZ) {
    if (self->PhaseInitialized == 0) {
        boss_attack_setup(self, soundParam, spawnZ);
    }

    if (self->Timer == BOSS_ATTACK_FIRE_FRAME) {
        boss_attack_fire(self);
    }

    u32 timer = self->Timer + 1;
    self->Timer = timer;

    if (timer > BOSS_ATTACK_LAST_FRAME) {
        self->CurPhaseAndPhaseInitialized = BOSS_NEXT_PHASE;
    }
}

/* Entry for the phase dispatcher: the temporary attack object starts at height 0. */
void run_boss_attack_phase(BattleObject *self, u32 handlerAddress, u32 soundParam) {
    (void)handlerAddress;
    boss_attack_phase(self, soundParam, 0);
}

Next battle_runBossAttackPhase(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    boss_attack_phase(G(BattleObject, R5), R2, R3);
    R4 = savedR4, R5 = object, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runWaitPhaseCountdown_80BE098 ── */
void reset_battle_object_phase(BattleObject *battle_object);

/* Battle object phase: on the first frame, reset the phase counters of the two
 * objects held in ExtraVars and start a 4-frame wait. Then count the timer down;
 * when it expires, hide the object and move on to phase 0x14. */
void run_wait_phase(BattleObject *object) {
    s32 ticks_left;

    if (object->PhaseInitialized == 0) {
        reset_battle_object_phase(object->ExtraObject68);
        reset_battle_object_phase(object->ExtraObject6c);

        object->CurAnim = CUR_ANIM_DESPAWN;
        object->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    ticks_left = object->Timer - 1;
    object->Timer = ticks_left;

    if (ticks_left <= 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
        /* also resets PhaseInitialized, the high byte of this halfword */
        object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_RUN_WAIT;
    }
}

Next battleObject_runWaitPhaseCountdown_80BE098(void) {
    run_wait_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_delayedAppearPhaseStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_delayedAppearPhaseStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

enum { APPEAR_DELAY_ANIM = 3, APPEAR_DELAY_TICKS = 3, APPEAR_NEXT_PHASE = 0x18 };

/* Wait a few ticks on the related object's panel, then advance to the next phase. */
DelayedAppearStep delayed_appear_step(BattleObject *obj) {
    s32 ticksLeft;

    if (obj->PhaseInitialized == 0) {
        BattleObject *related;

        obj->CurAnim = APPEAR_DELAY_ANIM;

        /* appear on the same panel as the related object */
        related = obj->RelatedObject1Ptr;
        obj->PanelXY = related->PanelXY;
        call_object_setCoordinatesFromPanels_object_delayedAppearPhaseStep(obj);

        obj->Timer = APPEAR_DELAY_TICKS;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    DelayedAppearStep step = {.timerBefore = obj->Timer};
    ticksLeft = step.timerBefore - 1;
    obj->Timer = ticksLeft;

    if (ticksLeft <= 0) {
        /* also clears PhaseInitialized for the new phase */
        obj->CurPhaseAndPhaseInitialized = APPEAR_NEXT_PHASE;
    }
    return step;
}

Next object_delayedAppearPhaseStep(void) {
    DelayedAppearStep step = delayed_appear_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnEnemyAndDestroy ── */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
void teardown_run(u32 kind, u32 slot, u32 entry_r5);

#define SPAWN_DELAY_FRAMES 10
#define OBJECT_FLAG_BIT1   0x02 /* object header flag cleared before destruction */

/* addends that produce a chosen carry/overflow combination */
#define OPERAND_SIGN_BIT_battle_spawnEnemyAndDestroy     0x80000000u
#define OPERAND_MAX_POSITIVE_battle_spawnEnemyAndDestroy 0x7FFFFFFFu
#define OPERAND_ALL_ONES_battle_spawnEnemyAndDestroy     0xFFFFFFFFu

/* Pick two addends whose sum sets exactly the wanted carry and overflow flags. */
static void set_carry_overflow_operands_battle_spawnEnemyAndDestroy(SpawnEnemyResult *result, bool carry,
                                                                    bool overflow) {
    if (overflow) {
        result->carryOperandA =
            carry ? OPERAND_SIGN_BIT_battle_spawnEnemyAndDestroy : OPERAND_MAX_POSITIVE_battle_spawnEnemyAndDestroy;
        result->carryOperandB = carry ? OPERAND_SIGN_BIT_battle_spawnEnemyAndDestroy : 1;
    } else {
        result->carryOperandA = carry ? OPERAND_ALL_ONES_battle_spawnEnemyAndDestroy : 0;
        result->carryOperandB = carry ? 1 : 0;
    }
}

/* Wait a few frames, then run the teardown for this object's name ID and destroy the object. */
SpawnEnemyResult spawn_enemy_and_destroy(BattleObject *object, u32 handler_address) {
    if (object->PhaseInitialized == 0) {
        object->Timer = SPAWN_DELAY_FRAMES;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 timer = object->Timer;
    u32 framesLeft = timer - 1;
    object->Timer = framesLeft;

    if ((s32)framesLeft > 0) {
        SpawnEnemyResult waiting = {framesLeft, handler_address};
        set_carry_overflow_operands_battle_spawnEnemyAndDestroy(&waiting, timer >= 1, false);
        return waiting;
    }

    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(object->NameID);
    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)object);

    object->Flags &= ~OBJECT_FLAG_VISIBLE; /* object header flag cleared before destruction */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    /* carry and overflow carry no meaning once the object is destroyed */
    SpawnEnemyResult destroyed = {CUR_STATE_DESTROY, OBJECT_FLAG_BIT1};
    set_carry_overflow_operands_battle_spawnEnemyAndDestroy(&destroyed, false, false);
    return destroyed;
}

/* battle_spawnEnemyAndDestroy(r5 = battle object) */
Next battle_spawnEnemyAndDestroy(void) {
    SpawnEnemyResult result = spawn_enemy_and_destroy(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── object_waitPhasePlaySoundAndAdvance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool carry;
    bool overflow;
} call_PlaySoundEffect_result_object_waitPhasePlaySoundAndAdvance;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_object_waitPhasePlaySoundAndAdvance
call_PlaySoundEffect_object_waitPhasePlaySoundAndAdvance(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_object_waitPhasePlaySoundAndAdvance){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

/* How long this phase lasts after the sound starts, in frames. */
#define WAIT_PHASE_FRAMES_object_waitPhasePlaySoundAndAdvance 0x3C
#define WAIT_PHASE_SOUND                                      0x94

#define ACTION_STEP 4

#define ADDEND_ALL_ONES     0xFFFFFFFFu /* -1: adding 1 carries out */
#define ADDEND_MAX_POSITIVE 0x7FFFFFFFu /* largest positive value: adding 1 overflows */
#define ADDEND_SIGN_BIT     0x80000000u /* two of these carry and overflow */

typedef struct {
    u32 a;
    u32 b;
} FlagAddends;

static FlagAddends addends_for_flags(bool carry, bool overflow) {
    FlagAddends addends;

    if (overflow) {
        addends.a = carry ? ADDEND_SIGN_BIT : ADDEND_MAX_POSITIVE;
        addends.b = carry ? ADDEND_SIGN_BIT : 1;
    } else {
        addends.a = carry ? ADDEND_ALL_ONES : 0;
        addends.b = carry ? 1 : 0;
    }
    return addends;
}

/* Battle object phase: on the first frame, play a sound and start the wait timer.
 * On later frames, count the timer down and move to the next action when it expires. */
WaitPhaseResult wait_phase_play_sound_and_advance(BattleObject *obj, u32 sound_arg) {
    WaitPhaseResult result;

    if (obj->PhaseInitialized == 0) {
        call_PlaySoundEffect_result_object_waitPhasePlaySoundAndAdvance sound =
            call_PlaySoundEffect_object_waitPhasePlaySoundAndAdvance(WAIT_PHASE_SOUND, sound_arg);

        obj->Timer = WAIT_PHASE_FRAMES_object_waitPhasePlaySoundAndAdvance;
        obj->CurAnim = 1;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;

        result.carry = sound.carry; /* carry and overflow are left over from the sound call */
        result.overflow = sound.overflow;
        return result;
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    if ((s32)remaining > 0) {
        result.carry = true; /* no borrow from timer - 1 */
        result.overflow = false;
        return result;
    }

    /* Timer expired: advance to the next action and reset the phase state. */
    obj->CurAction += ACTION_STEP;
    obj->CurPhaseAndPhaseInitialized = 0;

    result.carry = false; /* the byte-sized add never carries */
    result.overflow = false;
    return result;
}

Next object_waitPhasePlaySoundAndAdvance(void) {
    WaitPhaseResult result = wait_phase_play_sound_and_advance(G(BattleObject, R5), R2);
    FlagAddends flags = addends_for_flags(result.carry, result.overflow);
    RETURN_TO_CALLER();
}

/* ── sub_80BE174 ── */
/* the handlers of off_80BE188 (typed functions, called directly) */
AttackWindupResult_battleObject_runAttackWindupPhase_80BE190
update_attack_windup_battleObject_runAttackWindupPhase_80BE190(u32 spawn_x, u32 spawn_y, u32 spawn_z,
                                                               BattleObject *obj);
void update_dimming_region_phase(BattleObject *obj, u32 *timerBefore);
/* Selectors of off_80BE188 (a byte offset; the ROM words, in order: 0x080be191, 0x080be1dd). */
enum {
    RUN_BATTLE_OBJECT_RUN_ATTACK_WINDUP_PHASE_80BE190 = 0,
    RUN_BATTLE_OBJECT_HOLD_DIMMING_REGION_PHASE_80BE1DC = 4,
};

void dispatch_by_phase(BattleObject *object, u32 spawn_y, u32 spawn_z) {
    u32 phase = object->CurPhase;

    /* The handler's registers and flags pass straight through to our caller. */
    switch (phase) {
    case RUN_BATTLE_OBJECT_RUN_ATTACK_WINDUP_PHASE_80BE190:
        /* update_attack_windup_battleObject_runAttackWindupPhase_80BE190 takes the handler's address, which the original leaves in its register */
        update_attack_windup_battleObject_runAttackWindupPhase_80BE190(
            off_80BE188[RUN_BATTLE_OBJECT_RUN_ATTACK_WINDUP_PHASE_80BE190 / sizeof(*off_80BE188)], spawn_y, spawn_z,
            object);
        break;
    case RUN_BATTLE_OBJECT_HOLD_DIMMING_REGION_PHASE_80BE1DC: {
        u32 timerBefore;
        update_dimming_region_phase(object, &timerBefore);
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b590) */
        break;
    }
}

/* sub_80BE174(r5 = battle object) */
Next sub_80BE174(void) {
    dispatch_by_phase(G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_runAttackWindupPhase_80BE190 ── */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 caller_value);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
BattleObject *spawn_linked_object_sub_80E5D12(u32 x_offset, u32 y_offset, u32 z_offset, u32 params, BattleObject *owner,
                                              u32 *linkSlot);

enum {
    TEMP_ATTACK_PARAMS_battleObject_runAttackWindupPhase_80BE190 =
        0x1080B,                    /* parameter word of the temporary attack object */
    WINDUP_SOUND_ID = 0xF8,         /* sound effect played as the wind-up starts */
    FOLLOWUP_FORWARD_PIXELS = 0x50, /* distance of the follow-up ahead of the attacker */
    FOLLOWUP_PARAMS = 0x10000       /* parameter word of the follow-up object */
};

/* Attack wind-up: on the first frame, start the animation, spawn the temporary
 * attack object and play its sound. When the 10-frame timer runs out, spawn the
 * follow-up in the facing direction and advance to phase 4.
 * The spawn position is only passed through to the first spawn. */
AttackWindupResult_battleObject_runAttackWindupPhase_80BE190
update_attack_windup_battleObject_runAttackWindupPhase_80BE190(u32 spawn_x, u32 spawn_y, u32 spawn_z,
                                                               BattleObject *obj) {
    AttackWindupResult_battleObject_runAttackWindupPhase_80BE190 result;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        obj->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;
        u32 sound_param =
            spawn_temp_attack(spawn_x, spawn_y, spawn_z, TEMP_ATTACK_PARAMS_battleObject_runAttackWindupPhase_80BE190,
                              obj, &obj->ExtraWord68, BATTLE_OBJECT_TIMER_ACTION_WAIT)
                .header_flags_or_slot_mask;
        play_sound_effect(WINDUP_SOUND_ID, sound_param);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 timer = obj->Timer;
    u32 timeLeft = timer - 1;
    obj->Timer = timeLeft;
    if ((s32)timeLeft > 0) {
        /* still winding up: the compare operands are those of the timer decrement */
        result.cvLhs = timer;
        result.cvRhs = 1;
        return result;
    }

    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 xOffset = (direction * FOLLOWUP_FORWARD_PIXELS) << 16; /* 16.16 fixed point */
    BattleObject *followUp = spawn_linked_object_sub_80E5D12(xOffset, 0, 0, FOLLOWUP_PARAMS, obj, &obj->ExtraWord6c);
    obj->ExtraWord6c = (uintptr_t)followUp;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;

    /* carry and overflow are scratch once the follow-up has been spawned */
    result.cvLhs = 0;
    result.cvRhs = 0;
    return result;
}

Next battleObject_runAttackWindupPhase_80BE190(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    /* the follow-up spawn takes the address of the slot that holds the new object */
    R7 = (u32)(uintptr_t)&G(BattleObject, object)->ExtraWord6c;
    update_attack_windup_battleObject_runAttackWindupPhase_80BE190(R1, R2, R3, G(BattleObject, object));
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_holdDimmingRegionPhase_80BE1DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_set_object_anim(BattleObject *object, u32 anim);
/* generated wrapper: battle_setObjectAnim calls its typed function battle_set_object_anim directly (C values, no guest registers) */
static inline void call_battle_setObjectAnim_sub_80BE1DC(BattleObject *object, u32 anim) {
    battle_set_object_anim(object, anim);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80BE1DC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline void call_object_spawnDimmingCollisionRegion_sub_80BE1DC(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2,
                                                                       u32 spawn_arg3, u32 spawn_arg4,
                                                                       BattleObject *spawn_arg5, u32 spawn_arg6,
                                                                       u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
}

u32 set_object_state8(BattleObject *object);
/* generated wrapper: object_setState8 calls its typed function set_object_state8 directly (C values, no guest registers) */
static inline void call_object_setState8(BattleObject *object) {
    set_object_state8(object);
}

enum {
    REGION_ANIM = 4,        /* object animation used during this phase */
    REGION_EXTRA_ANIM = 9,  /* animation given to the linked object */
    REGION_DURATION = 0x78, /* frames the phase lasts */
    REGION_NEXT_ACTION = 8,
    REGION_PANELS_AHEAD = 2,  /* distance in front of the object */
    REGION_SPAWN_KIND = 5,    /* third argument of the region spawn */
    REGION_SPAWN_SETTING = 3, /* seventh argument of the region spawn */
};

#define REGION_PARAMS 0x1705FF04u

/* Hold a dimming collision region two panels in front of the object until the timer expires, then
 * advance to the next action. *timerBefore receives the timer as it was before this frame's decrement. */
void update_dimming_region_phase(BattleObject *obj, u32 *timerBefore) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = REGION_ANIM;
        call_battle_setObjectAnim_sub_80BE1DC(obj->ExtraObject68, REGION_EXTRA_ANIM);
        obj->Timer = REGION_DURATION;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 frontDirection = call_object_getFrontDirection_sub_80BE1DC(obj);
    u32 panelX = frontDirection * REGION_PANELS_AHEAD + obj->PanelX;
    u32 panelY = obj->PanelY;
    call_object_spawnDimmingCollisionRegion_sub_80BE1DC(panelX, panelY, REGION_SPAWN_KIND, 0, REGION_PARAMS, obj,
                                                        REGION_SPAWN_SETTING, 0);

    u32 timer = obj->Timer;
    u32 framesLeft = timer - 1;
    *timerBefore = timer;
    obj->Timer = framesLeft;
    if ((s32)framesLeft > 0) {
        return;
    }

    BattleObject *linkedObject = obj->ExtraObject6c;
    if (linkedObject != 0) {
        call_object_setState8(linkedObject);
    }

    obj->CurAction = REGION_NEXT_ACTION;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next battleObject_holdDimmingRegionPhase_80BE1DC(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, timerBefore;
    update_dimming_region_phase(G(BattleObject, R5), &timerBefore);
    R4 = savedR4, R6 = savedR6, R7 = savedR7; /* used as call arguments above */
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseHandler_80BE22E ── */
void delay_phase(BattleObject *obj);
void update_timed_phase(BattleObject *object);
PhaseAdvanceResult advance_one_panel(BattleObject *obj);
void front_panel_strike_update(BattleObject *obj, u32 soundArg);
DelayResult delay_4_then_destroy(BattleObject *obj);

/* CurPhase values: each phase is a byte offset into the phase handler table */
enum {
    PHASE_DELAY = 0x0,
    PHASE_SETTLE_COUNTDOWN = 0x4,
    PHASE_ADVANCE_PANEL = 0x8,
    PHASE_FRONT_PANEL_STRIKE = 0xC,
    PHASE_DELAY_THEN_DESTROY = 0x10
};

/* Run the battle object's current phase: delay, settle countdown, advance one panel,
 * front panel strike, or delay 4 and destroy. The sound argument is only used by the strike. */
void run_object_phase_sub_80BE22E(BattleObject *object, u32 soundArg) {
    switch (object->CurPhase) {
    case PHASE_DELAY:
        delay_phase(object);
        break;
    case PHASE_SETTLE_COUNTDOWN:
        update_timed_phase(object);
        break;
    case PHASE_ADVANCE_PANEL:
        advance_one_panel(object);
        break;
    case PHASE_FRONT_PANEL_STRIKE:
        front_panel_strike_update(object, soundArg);
        break;
    case PHASE_DELAY_THEN_DESTROY:
        delay_4_then_destroy(object);
        break;
    default:
        break; /* past the phase table: out of domain */
    }
}

/* battleObject_dispatchCurPhaseHandler_80BE22E(R5 = battle object, R2 = strike sound argument) */
Next battleObject_dispatchCurPhaseHandler_80BE22E(void) {
    u32 saved_r4 = R4;
    run_object_phase_sub_80BE22E(G(BattleObject, R5), R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_objectDelayPhase ── */
void reset_battle_object_phase(BattleObject *battle_object);

enum {
    DELAY_PHASE_FRAMES = 30,
    /* halfword written over CurPhase and PhaseInitialized when the delay ends:
     * the next phase, not yet initialized */
    NEXT_PHASE_UNINITIALIZED = 4
};

/* Attack phase that just waits DELAY_PHASE_FRAMES frames, then moves on to the next phase. */
void delay_phase(BattleObject *obj) {
    s32 remaining;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = 0;
        /* reset the phase of both linked objects; the handed-back value is not used */
        reset_battle_object_phase(obj->ExtraObject68);
        reset_battle_object_phase(obj->ExtraObject6c);
        obj->Timer = DELAY_PHASE_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining <= 0) {
        obj->CurPhaseAndPhaseInitialized = NEXT_PHASE_UNINITIALIZED;
    }
}

Next battle_objectDelayPhase(void) {
    delay_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickSettleCountdownPhase_80BE282 ── */

/* Timed phase of a battle object: on entry, set the settle animation and a short
 * countdown timer. When the timer runs out, either destroy the object (FuturePanelX == 0)
 * or move on to the vanish phase. The auxiliary value is only changed on the destroy path. */
void update_timed_phase(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->CurAnim = CUR_ANIM_SETTLE;
        object->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;

    if ((s32)remaining > 0) {
        return;
    }

    if (object->FuturePanelX == 0) {
        u32 flags = object->Flags;
        object->Flags = flags & ~OBJECT_FLAG_VISIBLE; /* flag bit cleared when the object is destroyed */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    } else {
        /* Next phase is vanish, with its "initialized" byte cleared. */
        object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
    }
}

Next battleObject_tickSettleCountdownPhase_80BE282(void) {
    update_timed_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseAdvanceOnePanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_phaseAdvanceOnePanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
typedef struct {
    u32 result;
    bool c;
    bool v;
} call_object_checkPanelParameters_result_battle_phaseAdvanceOnePanel;
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline call_object_checkPanelParameters_result_battle_phaseAdvanceOnePanel
call_object_checkPanelParameters_battle_phaseAdvanceOnePanel(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    PanelCheckResult_object_checkPanelParameters result = check_panel_flags(object, aux, wanted_set, wanted_clear);
    return (call_object_checkPanelParameters_result_battle_phaseAdvanceOnePanel){
        result.result, (u32)result.cmp_lhs >= (u32)result.cmp_rhs,
        ((((u32)result.cmp_lhs ^ (u32)result.cmp_rhs) &
          ((u32)result.cmp_lhs ^ ((u32)result.cmp_lhs - (u32)result.cmp_rhs))) >>
         31) != 0};
}

enum {
    PANEL_REQUIRED_FLAGS_battle_phaseAdvanceOnePanel = 0x10, /* must all be set for the target panel to be entered */
    PANEL_FORBIDDEN_FLAGS = 0xF800000                        /* must all be clear for the target panel to be entered */
};

/* Addends whose sum produces a given carry/overflow combination. */
#define ADDEND_SIGN_BIT_battle_phaseAdvanceOnePanel     0x80000000
#define ADDEND_MAX_POSITIVE_battle_phaseAdvanceOnePanel 0x7FFFFFFF

static void addends_for_carry_overflow(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry && overflow) {
        *a = ADDEND_SIGN_BIT_battle_phaseAdvanceOnePanel;
        *b = ADDEND_SIGN_BIT_battle_phaseAdvanceOnePanel;
    } else if (carry) {
        *a = -1;
        *b = 1;
    } else if (overflow) {
        *a = ADDEND_MAX_POSITIVE_battle_phaseAdvanceOnePanel;
        *b = 1;
    } else {
        *a = 0;
        *b = 0;
    }
}

/* Battle object phase: step one panel backwards (opposite its facing direction) from its future
 * position, then wait 3 frames before moving to the next phase. If that panel can't be entered, the
 * object is destroyed instead. */
PhaseAdvanceResult advance_one_panel(BattleObject *obj) {
    PhaseAdvanceResult result;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = 1;

        u32 front = call_object_getFrontDirection_battle_phaseAdvanceOnePanel(obj);
        u32 panelX = obj->FuturePanelX - front;
        u32 panelY = obj->FuturePanelY;
        call_object_checkPanelParameters_result_battle_phaseAdvanceOnePanel check =
            call_object_checkPanelParameters_battle_phaseAdvanceOnePanel(
                panelX, panelY, PANEL_REQUIRED_FLAGS_battle_phaseAdvanceOnePanel, PANEL_FORBIDDEN_FLAGS);

        if (check.result == 0) {
            /* Panel is not enterable: hide the object and destroy it. */
            obj->Flags &= ~OBJECT_FLAG_VISIBLE;
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            addends_for_carry_overflow(check.c, check.v, &result.flag_a, &result.flag_b);
            return result;
        }

        obj->PanelX = panelX;
        obj->PanelY = panelY;
        set_coordinates_from_panels(obj);

        obj->Param4 = 1;
        obj->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count down the wait. */
    u32 timer = obj->Timer;
    s32 remaining = timer - 1;
    obj->Timer = remaining;

    result.flag_a = timer;
    result.flag_b = -1;

    if (remaining <= 0) {
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
    }
    return result;
}

/* battle_phaseAdvanceOnePanel(r5 = battle object) */
Next battle_phaseAdvanceOnePanel(void) {
    advance_one_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseFrontPanelStrikeUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_phaseFrontPanelStrikeUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_phaseFrontPanelStrikeUpdate(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_phaseFrontPanelStrikeUpdate(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_phaseFrontPanelStrikeUpdate;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_phaseFrontPanelStrikeUpdate
call_object_getCoordinatesForPanels_battle_phaseFrontPanelStrikeUpdate(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_phaseFrontPanelStrikeUpdate){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: spawn_t1_0x0_EffectObject calls its typed function spawn_effect_object_0 directly (C values, no guest registers) */
static inline void call_spawn_t1_0x0_EffectObject_battle_phaseFrontPanelStrikeUpdate(u32 x, u32 y, u32 z, u32 params) {
    spawn_effect_object_0(x, y, z, params);
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline void call_object_spawnDimmingCollisionRegion_battle_phaseFrontPanelStrikeUpdate(
    u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4, BattleObject *spawn_arg5,
    u32 spawn_arg6, u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
}

enum {
    STRIKE_SOUND_battle_phaseFrontPanelStrikeUpdate = 0xB0,
    STRIKE_ANIM_battle_phaseFrontPanelStrikeUpdate = 5,
    STRIKE_HIT_FRAME = 0xA,
    STRIKE_LAST_FRAME = 0x32,
    STRIKE_NEXT_PHASE_battle_phaseFrontPanelStrikeUpdate = 0x10, /* also clears PhaseInitialized */
    STRIKE_EFFECT_HEIGHT = 0x10 << 16,

    STRIKE_EFFECT_ID_battle_phaseFrontPanelStrikeUpdate = 0x18,
    ALTERNATE_STRIKE_EFFECT_ID = 0x36,
    STRIKE_COLLISION_PARAMS = 0x405FF01,
    ALTERNATE_STRIKE_COLLISION_PARAMS = 0x405FF13,
    STRIKE_REGION_LAST_SPAWN_PARAM = 3
};

/* On the hit frame: show the strike effect on the panel in front of the user
 * and spawn the damaging region there. */
static void strike_front_panel(BattleObject *obj) {
    u32 effectId = STRIKE_EFFECT_ID_battle_phaseFrontPanelStrikeUpdate;
    u32 collisionParams = STRIKE_COLLISION_PARAMS;

    /* byte 7 of the optional attack data selects the alternate strike */
    BattleObject *attackData = obj->ExtraObject64;
    if (attackData != NULL && attackData->Param4 != 0) {
        effectId = ALTERNATE_STRIKE_EFFECT_ID;
        collisionParams = ALTERNATE_STRIKE_COLLISION_PARAMS;
    }

    /* effect: id in the low byte, horizontal flip above it */
    u32 flip = call_object_getFlip_battle_phaseFrontPanelStrikeUpdate(obj);
    u32 effectParams = (flip << 8) + effectId;

    u32 panelX = call_object_getFrontDirection_battle_phaseFrontPanelStrikeUpdate(obj) + obj->PanelX;
    u32 panelY = obj->PanelY;
    call_object_getCoordinatesForPanels_result_battle_phaseFrontPanelStrikeUpdate pos =
        call_object_getCoordinatesForPanels_battle_phaseFrontPanelStrikeUpdate(panelX, panelY);
    call_spawn_t1_0x0_EffectObject_battle_phaseFrontPanelStrikeUpdate(pos.x, pos.y, STRIKE_EFFECT_HEIGHT, effectParams);

    /* damage region on the same panel */
    panelX = call_object_getFrontDirection_battle_phaseFrontPanelStrikeUpdate(obj) + obj->PanelX;
    panelY = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;
    call_object_spawnDimmingCollisionRegion_battle_phaseFrontPanelStrikeUpdate(
        panelX, panelY, element, 0, collisionParams, obj, damage, STRIKE_REGION_LAST_SPAWN_PARAM);
}

/* Battle phase: swing at the panel in front, hit on frame 10, leave after frame 50. */
void front_panel_strike_update(BattleObject *obj, u32 soundArg) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = STRIKE_ANIM_battle_phaseFrontPanelStrikeUpdate;
        call_PlaySoundEffect_battle_phaseFrontPanelStrikeUpdate(STRIKE_SOUND_battle_phaseFrontPanelStrikeUpdate,
                                                                soundArg);
        obj->Timer = 0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Timer == STRIKE_HIT_FRAME) {
        strike_front_panel(obj);
    }

    u32 timer = (u32)obj->Timer + 1;
    obj->Timer = timer;

    if (timer > STRIKE_LAST_FRAME) {
        obj->CurPhaseAndPhaseInitialized = STRIKE_NEXT_PHASE_battle_phaseFrontPanelStrikeUpdate;
    }
}

/* battle_phaseFrontPanelStrikeUpdate(r5 = battle object, r2 = passed on to PlaySoundEffect) */
Next battle_phaseFrontPanelStrikeUpdate(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    front_panel_strike_update(G(BattleObject, R5), R2);
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_objectDelay4ThenDestroy ── */
/* Visibility bit in the object header Flags: cleared to hide the object. */

/* Show animation 2 for 4 frames, then hide the object and move it to its destroy state. */
DelayResult delay_4_then_destroy(BattleObject *obj) {
    DelayResult result;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_SETTLE;
        obj->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.timer_before = obj->Timer;
    result.remaining_time = result.timer_before - 1;
    obj->Timer = result.remaining_time;

    if ((s32)result.remaining_time <= 0) {
        /* hide the object: clear the visibility bit in the object header */
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        result.remaining_time = CUR_STATE_DESTROY;
    }
    return result;
}

Next battle_objectDelay4ThenDestroy(void) {
    DelayResult result = delay_4_then_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeAndClearExtraVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_object_freeAndClearExtraVars;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_object_freeAndClearExtraVars
call_unpackVerActorTyAndAIIdx_800F29C_object_freeAndClearExtraVars(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_object_freeAndClearExtraVars){result.actor_type,
                                                                                       result.ai_index};
}

void teardown_run(u32 kind, u32 slot, u32 entry_r5);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Free a battle object. If Param1 is 0, first run the teardown routine for its
 * NameID. Then clear the first byte of its ExtraVars block (if it has one)
 * and release the object's memory slot. */
void free_object_and_clear_extra_vars(BattleObject *object) {
    if (object->Param1 == 0) {
        u32 name_id = object->NameID;
        call_unpackVerActorTyAndAIIdx_800F29C_result_object_freeAndClearExtraVars actor =
            call_unpackVerActorTyAndAIIdx_800F29C_object_freeAndClearExtraVars(name_id);

        /* The teardown handler works on this same object. */
        teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)object);
    }

    u8 *extra_vars = object->ExtraBytes60;
    if (extra_vars != 0) {
        *extra_vars = 0;
    }

    release_battle_object_memory(object);
}

/* object_freeAndClearExtraVars(r5 = battle object) */
Next object_freeAndClearExtraVars(void) {
    u32 saved_r4 = R4; /* the teardown routine overwrites r4; callers expect it kept */
    free_object_and_clear_extra_vars(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildOnPanel_80BE3E8 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_INDEX_battleObject_spawnChildOnPanel_80BE3E8 = 0x21, /* type-1 battle object spawned as the child */
};

/* Spawn type-1 object 0x21 as a child of `parent` and place it on a panel.
 * panelY and element are also passed on to the spawner as the object's x and y.
 * `damage` is the child's damage word and `spawnedFlag` an optional pointer to a byte
 * that is set to 1 once the object exists. */
SpawnType21Result spawn_type1_object_21(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                        u32 damage, u8 *spawnedFlag) {
    SpawnType21Result result;
    BattleObject *object =
        spawn_type1(CHILD_OBJECT_INDEX_battleObject_spawnChildOnPanel_80BE3E8, panelY, element, z, params).object;

    result.object = object;
    result.element = element;
    result.parent = (uintptr_t)parent;
    if (object == NULL) {
        return result;
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->RelatedObject1Ptr = parent;
    object->ExtraWord60 = (uintptr_t)spawnedFlag;
    if (spawnedFlag != NULL) {
        *spawnedFlag = 1;
    }

    /* face the same way and fight for the same side as the parent */
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return result;
}

/* battleObject_spawnChildOnPanel_80BE3E8(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = params,
 *             r5 = parent, r6 = damage, r7 = flag byte pointer or 0) -> r0 = object */
Next battleObject_spawnChildOnPanel_80BE3E8(void) {
    SpawnType21Result result = spawn_type1_object_21(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u8, R7));
    R0 = (u32)(uintptr_t)result.object;
    R3 = result.element;
    R5 = result.parent; /* the parent stays in r5 for the caller */
    RETURN_TO_CALLER();
}

/* ── object_findPlacementPanelAhead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_findPlacementPanelAhead(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 get_panel_parameters(u32 object, u32 extra);

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_findPlacementPanelAhead(u32 object, u32 aux, u32 wanted_set,
                                                                                  u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

enum {
    PLACEMENT_REQUIRED_FLAGS = 0x10,
    PLACEMENT_FORBIDDEN_FLAGS = 0x0F800000,
    PLACEMENT_ANCHOR_DISTANCE = 2,
    PLACEMENT_LEFTMOST_COLUMN = 1,
    PLACEMENT_RIGHTMOST_COLUMN = 6
};

/* Find the first alliance-flagged anchor ahead and try placing two panels
 * beyond it. Fall back to the far edge of the field in the facing direction. */
PlacementPanel find_placement_panel_ahead(BattleObject *object) {
    u32 row = object->PanelY;
    u32 alliance = object->Alliance;
    u32 targetFlag = off_80BE4C8[alliance];
    u32 direction = call_object_getFrontDirection_object_findPlacementPanelAhead(object);
    u32 scanX = direction + object->PanelX;
    u32 scanY = object->PanelY;
    u32 column;

    for (;;) {
        u32 panelFlags = get_panel_parameters(scanX, scanY);

        if (panelFlags == 0) {
            /* The scan left the field without finding an anchor. */
            scanX = 0;
            scanY = 0;
            break;
        }

        if (panelFlags & targetFlag) {
            column = scanX + direction * PLACEMENT_ANCHOR_DISTANCE;
            row = scanY;
            if (call_object_checkPanelParameters_object_findPlacementPanelAhead(column, row, PLACEMENT_REQUIRED_FLAGS,
                                                                                PLACEMENT_FORBIDDEN_FLAGS)) {
                return (PlacementPanel){column, row, scanX, scanY};
            }
            break;
        }

        scanX += direction;
    }

    /* Try the end column on the same row. */
    column = (s32)direction < 0 ? PLACEMENT_LEFTMOST_COLUMN : PLACEMENT_RIGHTMOST_COLUMN;
    if (!call_object_checkPanelParameters_object_findPlacementPanelAhead(column, row, PLACEMENT_REQUIRED_FLAGS,
                                                                         PLACEMENT_FORBIDDEN_FLAGS)) {
        column = 0;
        row = 0;
    }

    return (PlacementPanel){column, row, scanX, scanY};
}

/* object_findPlacementPanelAhead(r5 = object) -> r0 = column, r1 = row,
 * r2 = scan stop column, r3 = scan stop row */
Next object_findPlacementPanelAhead(void) {
    PlacementPanel panel = find_placement_panel_ahead(G(BattleObject, R5));
    R0 = panel.column;
    R1 = panel.row;
    R2 = panel.stopColumn;
    R3 = panel.stopRow;
    RETURN_TO_CALLER();
}
