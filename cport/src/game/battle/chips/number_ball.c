/*
 * battle/chips/number_ball.c
 * The NumbrBl chip.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x45_80C3000 ── */
/* the handlers of off_80C3018 (typed functions, called directly) */
void init_sprite_from_source_object(BattleObject *obj);
void update_player_linked_object_sub_80C30C2(BattleObject *object, u32 attack_param_2, u32 destroy_param);
UnscalableResult release_battle_object_memory(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of battle object type 1, index 0x45:
 * run the handler for its current state (init / update / free memory),
 * then advance its sprite, respecting timestop. */
static void t1_0x45_update(BattleObject *obj, u32 palette_record, u32 attack_param_2, bool carry, bool overflow) {
    /* CurState is a byte offset into the handler table. */
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_sprite_from_source_object(obj);
        break;
    case CUR_STATE_UPDATE:
        update_player_linked_object_sub_80C30C2(obj, attack_param_2, 0);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }
    advance_sprite_timestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj, palette_record, attack_param_2, carry,
                            overflow);
}

/* t1_0x45_80C3000(r5 = battle object) */
Next t1_0x45_80C3000(void) {
    u32 object = R5;
    t1_0x45_update(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteFromSourceObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initSpriteFromSourceObject;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initSpriteFromSourceObject
call_unpackVerActorTyAndAIIdx_800F29C_battle_initSpriteFromSourceObject(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initSpriteFromSourceObject){result.actor_type,
                                                                                            result.ai_index};
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
NaviPaletteChoice pick_palette_index_for_navi(BattleObject *battle_obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);
CleanupResult cleanup_battle_object(BattleObject *object_addr, u32 skipMask, BattleObject *callerR5);

enum {
    VER_ACTOR_TYPE_NAVI = 2,
    NAVI_STAT_SPRITE_CLASS = 0x29, /* navi stat: class given to the sprite lookup */
    NAVI_STAT_SPRITE_CODE = 0x2C,  /* navi stat: code given to the sprite lookup */
    SPRITE_LOAD_FLAGS_battle_initSpriteFromSourceObject = 0x80,
    SOURCE_CLEANUP_MASK = 0xF /* which parts of the source object's state to reset */
};

/* Set up a battle object's sprite and position from the object it was spawned from (RelatedObject1),
 * then clean up that source object and enter the update state. */
void init_sprite_from_source_object(BattleObject *obj) {
    BattleObject *source = obj->RelatedObject1Ptr;
    u32 spriteCategory, spriteIndex;

    if (call_unpackVerActorTyAndAIIdx_800F29C_battle_initSpriteFromSourceObject(source->NameID).actor_type ==
        VER_ACTOR_TYPE_NAVI) {
        /* Navis: the sprite is chosen from two of the source's navi stats */
        BattleObject *navi = obj->RelatedObject1Ptr;
        u8 spriteCode = get_alliance_navi_stats_byte(navi, NAVI_STAT_SPRITE_CODE);
        u8 spriteClass = get_alliance_navi_stats_byte(navi, NAVI_STAT_SPRITE_CLASS);
        spriteIndex = chip_class_lookup(spriteClass, spriteCode, &spriteCategory);
    } else {
        /* Other enemies: the sprite is looked up by name ID. The lookup hands its second
         * argument (the source object) back unchanged for normal actor IDs, so the source
         * stays the same object. */
        ArmPositionValues sprite = lookup_arm_position(source->NameID, (uintptr_t)source);
        spriteCategory = sprite.x;
        spriteIndex = sprite.y;
    }

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battle_initSpriteFromSourceObject, spriteCategory, spriteIndex,
                                   (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);

    /* force the animation to be (re)started */
    obj->CurAnim = 0;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* take over the source's position */
    const Rec_init_sprite_from_source_object_from *from =
        (const Rec_init_sprite_from_source_object_from *)&obj->RelatedObject1Ptr->XCoord;
    u32 x = from->unk_00;
    u32 y = from->unk_04;
    u32 z = from->unk_08;
    Rec_init_sprite_from_source_object_to *to = (Rec_init_sprite_from_source_object_to *)&obj->XCoord;
    to->unk_00 = x;
    to->unk_04 = y;
    to->unk_08 = z;
    update_object_panels(obj);

    /* use the source's palette */
    u32 palette = pick_palette_index_for_navi(obj->RelatedObject1Ptr).palette;
    set_sprite_palette(palette, (ObjectHeader *)obj);

    call_unpackVerActorTyAndAIIdx_800F29C_result_battle_initSpriteFromSourceObject actor =
        call_unpackVerActorTyAndAIIdx_800F29C_battle_initSpriteFromSourceObject(source->NameID);
    obj->ExtraWord6c = actor.actor_type;
    obj->ExtraWord70 = actor.ai_index;

    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    actor = call_unpackVerActorTyAndAIIdx_800F29C_battle_initSpriteFromSourceObject(source->NameID);
    dispatch_spawn_helper(actor.actor_type, actor.ai_index, 1, obj);

    cleanup_battle_object(obj->RelatedObject1Ptr, SOURCE_CLEANUP_MASK, obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initSpriteFromSourceObject(r5 = battle object); r4, r5 and r7 are preserved */
Next battle_initSpriteFromSourceObject(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    init_sprite_from_source_object(G(BattleObject, R5));
    R4 = savedR4, R5 = savedR5, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_updatePlayerLinkedVisibility_80C30C2 ── */
u32 find_player_by_alliance(u32 alliance);
Sub80C3100Result sub_80C3100_wait_then_attack(u32 r1, u32 r2, u32 r3, BattleObject *obj);
void update_volley(BattleObject *obj);
u32 update_timer_and_destroy(BattleObject *self, u32 r4);

/* CurAction values: byte offsets into the handler table off_80C30F4. */
enum { ACTION_WAIT_THEN_ATTACK = 0, ACTION_VOLLEY = 4, ACTION_TIMER_THEN_DESTROY = 8 };

/* Per-frame update of a battle object: show it only while the player lookup for
 * its alliance finds no blinded opponent, then run the handler for its current action.
 * The extra values are handed on to the handlers that take them. */
void update_player_linked_object_sub_80C30C2(BattleObject *object, u32 attack_param_2, u32 destroy_param) {
    object->Flags |= OBJECT_FLAG_VISIBLE;

    if (find_player_by_alliance(object->Alliance) == 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    switch (object->CurAction) {
    case ACTION_WAIT_THEN_ATTACK:
        /* this handler receives its own table entry and, after the player lookup, a zero second value */
        sub_80C3100_wait_then_attack(off_80C30F4[ACTION_WAIT_THEN_ATTACK / sizeof(u32)], 0, attack_param_2, object);
        break;
    case ACTION_VOLLEY:
        update_volley(object);
        break;
    case ACTION_TIMER_THEN_DESTROY:
        update_timer_and_destroy(object, destroy_param);
        break;
    default:
        break; /* past the end of the handler table: not a valid action */
    }
}

/* battleObject_updatePlayerLinkedVisibility_80C30C2(the battle object in R5); R5 still holds the object on return */
Next battleObject_updatePlayerLinkedVisibility_80C30C2(void) {
    u32 object = R5;
    update_player_linked_object_sub_80C30C2(G(BattleObject, R5), R3, R4);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_waitThenSpawnTempAttack_80C3100 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
typedef struct {
    bool c;
    bool v;
} call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80C3100;
/* generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 calls its typed function spawn_temp_attack directly (C values, no guest registers) */
static inline call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80C3100
call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80C3100(u32 orig_r0, u32 x, u32 y, u32 z, u32 params,
                                                       BattleObject *related_obj, u32 result_addr) {
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 result =
        spawn_temp_attack(x, y, z, params, related_obj, G(u32, result_addr), orig_r0);
    return (call_spawn_t1_0x5_tempAttackObject_80B8E30_result_sub_80C3100){result.c_flag != 0, false};
}

enum {
    END_ANIM = 0xE,                                               /* animation shown once the wind-up ends */
    NEXT_ACTION_battleObject_waitThenSpawnTempAttack_80C3100 = 4, /* action that follows the wind-up */
    FIRST_HIGH_VARIANT = 0x19,                                    /* variants from here up spawn an object */
    HIGH_VARIANT_BIAS = 0x18,                                     /* taken off a high variant before spawning */
    TEMP_ATTACK_PARAM1 = 6,                                       /* lowest byte of the spawn parameters */
    TEMP_ATTACK_PARAM3_ONE = 0x100                                /* sets the third parameter byte to 1 once shifted */
};

/* Battle object action: wait out the attack delay, change animation, optionally
 * spawn a temporary attack object, then move on to the next action.
 * The returned value carries nothing. */
Sub80C3100Result sub_80C3100_wait_then_attack(u32 x, u32 y, u32 z, BattleObject *obj) {
    Sub80C3100Result result = {0};

    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Timer-- != 0) {
        return result;
    }

    obj->CurAnim = END_ANIM;
    obj->Timer2 = obj->Param1;

    if (obj->ExtraWord6c == BATTLE_OBJ_EXTRA_ATTACK_STEP) {
        u32 variant = obj->ExtraWord70;
        bool spawn = true;

        /* variant 0 and high variants spawn an object; those in between do not */
        if (variant != 0) {
            if ((s32)variant < FIRST_HIGH_VARIANT) {
                spawn = false;
            } else {
                variant -= HIGH_VARIANT_BIAS;
            }
        }

        if (spawn) {
            u32 params = ((TEMP_ATTACK_PARAM3_ONE | variant) << 8) + TEMP_ATTACK_PARAM1;
            call_spawn_t1_0x5_tempAttackObject_80B8E30_sub_80C3100(variant, x, y, z, params, obj,
                                                                   (uintptr_t)&obj->ExtraWord64);
        }
    }

    obj->CurAction = NEXT_ACTION_battleObject_waitThenSpawnTempAttack_80C3100;
    obj->CurPhaseAndPhaseInitialized = 0;
    return result;
}

Next battleObject_waitThenSpawnTempAttack_80C3100(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    sub_80C3100_wait_then_attack(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_repeatSpawnObject91Ahead_80C314E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80C314E(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 spawn_object_91(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent, u32 damage);
/* generated wrapper: battle_spawnObjectId91 calls its typed function spawn_object_91 directly (C values, no guest registers) */
static inline void call_battle_spawnObjectId91(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                               BattleObject *parent, u32 damage) {
    spawn_object_91(panelX, panelY, element, spawnZ, spawnParams, parent, damage);
}

#define VOLLEY_SHOT_SPAWN_Z      (0x10 << 16) /* spawn height of each shot */
#define VOLLEY_SHOT_SPAWN_PARAMS (0xA << 8)   /* spawn parameters of each shot */

/* Start one shot of the volley: hide the linked sprites and spawn the attack
 * on the panel in front of this object. */
static void start_volley_shot(BattleObject *obj) {
    obj->PhaseInitialized = 1;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    BattleObject *linked = obj->ExtraObject64;
    if (linked != NULL) {
        linked->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
        BattleObject *related = obj->RelatedObject2Ptr;
        if (related != NULL) {
            related->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
        }
    }

    obj->Timer = BATTLE_OBJECT_TIMER_VOLLEY_SHOT_START;

    u32 panelX = call_object_getFrontDirection_sub_80C314E(obj) + obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;
    call_battle_spawnObjectId91(panelX, panelY, element, VOLLEY_SHOT_SPAWN_Z, VOLLEY_SHOT_SPAWN_PARAMS, obj, damage);
}

/* Attack phase that fires repeatedly: Timer is the delay after each shot and
 * Timer2 the number of shots left. After the last one, move to action 8. */
void update_volley(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        start_volley_shot(obj);
    }

    u32 timer = obj->Timer;
    obj->Timer = timer - 1;
    if ((s32)(timer - 1) > 0) {
        return;
    }

    u32 shotsLeft = obj->Timer2;
    obj->Timer2 = shotsLeft - 1;
    if (shotsLeft - 1 != 0) {
        /* fire again next frame */
        obj->PhaseInitialized = 0;
    } else {
        obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battleObject_repeatSpawnObject91Ahead_80C314E(void) {
    u32 savedR4 = R4, savedR6 = R6; /* the spawn call uses these for arguments */
    update_volley(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimerThenDestroy_80C31B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80C31B0;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80C31B0
call_unpackVerActorTyAndAIIdx_800F29C_sub_80C31B0(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80C31B0){result.actor_type, result.ai_index};
}

void teardown_run(u32 kind, u32 slot, u32 entry_r5);
KillResult kill_object_with_dependents(BattleObject *obj);

/* Timer value at which the effect resets its animation. */
#define RESET_ANIM_TIME 0x2D

/* Count down the object's timer. When it runs out, tear down the related object (by its name ID), hide
 * and destroy this object, and clear the byte that ExtraVars points to.
 * kept_value is returned unchanged. */
u32 update_timer_and_destroy(BattleObject *self, u32 kept_value) {
    if (self->Timer == RESET_ANIM_TIME) {
        self->ExtraWord64 = 0;
        self->CurAnim = 0;
    }

    if (self->Timer-- != 0) {
        return kept_value;
    }

    BattleObject *related = self->RelatedObject1Ptr;
    call_unpackVerActorTyAndAIIdx_800F29C_result_sub_80C31B0 actor =
        call_unpackVerActorTyAndAIIdx_800F29C_sub_80C31B0(related->NameID);
    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)self);

    self->Flags &= ~OBJECT_FLAG_VISIBLE;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    kill_object_with_dependents(self->RelatedObject1Ptr);

    u8 *linked_flag = self->ExtraBytes60;
    *linked_flag = 0;

    return kept_value;
}

/* battleObject_tickTimerThenDestroy_80C31B0(r5 = battle object) */
Next battleObject_tickTimerThenDestroy_80C31B0(void) {
    u32 object = R5;
    R4 = update_timer_and_destroy(G(BattleObject, R5), R4);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject45WithState ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define OBJECT45_TYPE_INDEX 0x45

/* Spawn type-1 object 0x45 on a panel, owned by `parent`. The new object takes the parent's alliance
 * and facing, plus the given damage word and ExtraVars pointer. The byte at ExtraVars is set to 1.
 * panelY, element, spawnZ and params are also the arguments of the spawn. */
void spawn_object45_with_state(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 params, BattleObject *parent,
                               u32 damage, u8 *extraVars) {
    BattleObject *object = spawn_type1(OBJECT45_TYPE_INDEX, panelY, element, spawnZ, params).object;

    if (object == NULL) {
        return; /* no free object slot */
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ExtraWord60 = (uintptr_t)extraVars;
    *extraVars = 1;
}

/* battle_spawnObject45WithState(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 * r5 = parent object, r6 = damage word, r7 = ExtraVars pointer) */
Next battle_spawnObject45WithState(void) {
    u32 parent = R5;
    spawn_object45_with_state(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(u8, R7));
    R5 = parent; /* the caller keeps its parent object in r5 */
    RETURN_TO_CALLER();
}
