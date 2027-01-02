/*
 * battle/chips/corn_fiesta.c
 * The CornFsta chip actor.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x1e_80BCB50 ── */
void spawn_navi_sprite(BattleObject *obj);
void update_navi_sprite_phase(BattleObject *object, u32 attackArgA, u32 attackArgB);
UnscalableResult release_battle_object_memory(BattleObject *obj);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame routine of battle object type 1, index 0x1E (a navi sprite):
 * run the current state's handler (spawn, phase update or free), then
 * update the object's sprite. */
static void run_navi_sprite_object(BattleObject *object, u32 attackArgA, u32 attackArgB) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        spawn_navi_sprite(object);
        break;
    case CUR_STATE_UPDATE:
        update_navi_sprite_phase(object, attackArgA, attackArgB);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    update_object_sprite_object_updateSprite(object);
}

Next t1_0x1e_80BCB50(void) {
    u32 object = R5, saved_r4 = R4;
    run_navi_sprite_object(G(BattleObject, R5), R2, R3);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnNaviSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_battle_spawnNaviSprite;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_spawnNaviSprite
call_unpackVerActorTyAndAIIdx_800F29C_battle_spawnNaviSprite(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_spawnNaviSprite){result.actor_type, result.ai_index};
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out);

ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);
typedef struct {
    u32 x;
    u32 y;
} call_enemy_getArmPosition_800F26C_result_battle_spawnNaviSprite;
/* generated wrapper: enemy_getArmPosition_800F26C calls its typed function lookup_arm_position directly (C values, no guest registers) */
static inline call_enemy_getArmPosition_800F26C_result_battle_spawnNaviSprite
call_enemy_getArmPosition_800F26C_battle_spawnNaviSprite(u32 arm_id) {
    ArmPositionValues result = lookup_arm_position(arm_id, 0);
    return (call_enemy_getArmPosition_800F26C_result_battle_spawnNaviSprite){result.x, result.y};
}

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
void update_navi_sprite_phase(BattleObject *object, u32 attackArgA, u32 attackArgB);

enum {
    NAVI_ACTOR_TYPE_battle_spawnNaviSprite = 2,           /* actor type whose sprite comes from the navi stats */
    NAVI_STAT_SPRITE_CLASS_battle_spawnNaviSprite = 0x29, /* navi stats byte: class for the sprite lookup */
    NAVI_STAT_SPRITE_CODE_battle_spawnNaviSprite = 0x2C,  /* navi stats byte: code for the sprite lookup */
    NAVI_SPRITE_LOAD_FLAGS = 0x80,
    NAVI_SPAWN_HELPER_ARG = 1,
    NAVI_CLEANUP_SKIP_MASK = 0xF /* cleanup steps left out for the owner */
};

/* First state of a navi's sprite object: load the sprite that matches the owning
 * battle object, copy its position, palette and facing, then switch to the update
 * state and run the first update. */
void spawn_navi_sprite(BattleObject *obj) {
    BattleObject *owner = obj->RelatedObject1Ptr;

    u32 sprite_category, sprite_index;
    if (call_unpackVerActorTyAndAIIdx_800F29C_battle_spawnNaviSprite(owner->NameID).actor_type ==
        NAVI_ACTOR_TYPE_battle_spawnNaviSprite) {
        /* The stats are looked up for the owner object. */
        BattleObject *stats_obj = obj->RelatedObject1Ptr;
        u32 sprite_code = get_alliance_navi_stats_byte(stats_obj, NAVI_STAT_SPRITE_CODE_battle_spawnNaviSprite);
        u32 sprite_class = get_alliance_navi_stats_byte(stats_obj, NAVI_STAT_SPRITE_CLASS_battle_spawnNaviSprite);
        sprite_index = chip_class_lookup(sprite_class, sprite_code, &sprite_category);
    } else {
        call_enemy_getArmPosition_800F26C_result_battle_spawnNaviSprite enemy =
            call_enemy_getArmPosition_800F26C_battle_spawnNaviSprite(owner->NameID);
        sprite_category = enemy.x;
        sprite_index = enemy.y;
    }

    load_object_sprite_sprite_load(NAVI_SPRITE_LOAD_FLAGS, sprite_category, sprite_index, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);

    /* A "current animation copy" that differs forces the animation to start. */
    obj->CurAnim = 0;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Stand where the owner stands. */
    BattleObject *position_source = obj->RelatedObject1Ptr;
    u32 x = position_source->XCoord;
    u32 y = position_source->YCoord;
    u32 z = position_source->ZCoord;
    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;
    update_object_panels(obj);

    /* Use the owner's palette and facing. */
    u32 palette = pick_palette_index_for_navi(obj->RelatedObject1Ptr).palette;
    set_sprite_palette(palette, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    call_unpackVerActorTyAndAIIdx_800F29C_result_battle_spawnNaviSprite actor =
        call_unpackVerActorTyAndAIIdx_800F29C_battle_spawnNaviSprite(owner->NameID);
    dispatch_spawn_helper(actor.actor_type, actor.ai_index, NAVI_SPAWN_HELPER_ARG, obj);

    CleanupResult cleanup = cleanup_battle_object(obj->RelatedObject1Ptr, NAVI_CLEANUP_SKIP_MASK, obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    /* The first update takes the values the cleanup left over as its attack arguments. */
    update_navi_sprite_phase(obj, (uintptr_t)cleanup.aiDataOrMask, cleanup.flagValue);
}

/* battle_spawnNaviSprite(r5 = sprite object); r4, r5 and r7 are kept */
Next battle_spawnNaviSprite(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 saved_r7 = R7;
    spawn_navi_sprite(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_naviSpritePhaseUpdate ── */
AttackPanelResult_battle_phaseAttackPanelInFront attack_panel_in_front(u32 r1, u32 r2, u32 r3, BattleObject *obj);
void phase_wait_param4_zero(BattleObject *obj);
DelayedSwapResult delayed_swap_related_actor(BattleObject *self, u32 r1);

/* CurPhase values: byte offsets into the handler table */
enum { PHASE_ATTACK_PANEL_IN_FRONT = 0, PHASE_WAIT_PARAM4_ZERO = 4, PHASE_DELAYED_SWAP_RELATED_ACTOR = 8 };

/* Run the current phase of a navi's action: attack the panel in front, wait out
 * the delay, then swap the related actor. */
void update_navi_sprite_phase(BattleObject *object, u32 attackArgA, u32 attackArgB) {
    u32 phase = object->CurPhase;
    /* ROM table of per-phase handler addresses; two handlers also take the address as an argument */
    u32 handler = off_80BCC20[phase / sizeof(*off_80BCC20)];

    switch (phase) {
    case PHASE_ATTACK_PANEL_IN_FRONT:
        attack_panel_in_front(handler, attackArgA, attackArgB, object);
        break;
    case PHASE_WAIT_PARAM4_ZERO:
        phase_wait_param4_zero(object);
        break;
    case PHASE_DELAYED_SWAP_RELATED_ACTOR:
        delayed_swap_related_actor(object, handler);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* battle_naviSpritePhaseUpdate(battle object in the fifth saved register); results are the phase handler's */
Next battle_naviSpritePhaseUpdate(void) {
    update_navi_sprite_phase(G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_phaseAttackPanelInFront ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
/* generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 calls its typed function spawn_temp_attack directly (C values, no guest registers) */
static inline u32 call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_phaseAttackPanelInFront(u32 orig_r0, u32 x, u32 y,
                                                                                            u32 z, u32 params,
                                                                                            BattleObject *related_obj,
                                                                                            u32 *result_addr) {
    return spawn_temp_attack(x, y, z, params, related_obj, result_addr, orig_r0).active_flags_or_incoming_value;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_phaseAttackPanelInFront(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnObjectAAResult spawn_type3_object_aa(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                          BattleObject *parent, u32 damageCounterDisabler, u8 *marker);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_phaseAttackPanelInFront;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_phaseAttackPanelInFront
call_PlaySoundEffect_battle_phaseAttackPanelInFront(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_phaseAttackPanelInFront){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum {
    ATTACK_PANEL_WINDUP_FRAMES = 0xA, /* frames before the panel in front is struck */
    ATTACK_PANEL_SOUND_EFFECT = 0x180,
    TEMP_ATTACK_SPAWN_PARAMS_battle_phaseAttackPanelInFront = 0x10018,
    STRIKE_SPAWN_Z = 0,
    STRIKE_SPAWN_PARAMS_battle_phaseAttackPanelInFront = 0xFF
};

#define MOST_NEGATIVE_WORD_battle_phaseAttackPanelInFront 0x80000000u
#define MOST_POSITIVE_WORD_battle_phaseAttackPanelInFront 0x7FFFFFFFu

/* Pick operands whose compare yields the requested carry and overflow flags. */
static void operands_for_carry_overflow_battle_phaseAttackPanelInFront(
    bool carry, bool overflow, AttackPanelResult_battle_phaseAttackPanelInFront *result) {
    if (overflow) {
        result->cmpLeft = carry ? MOST_NEGATIVE_WORD_battle_phaseAttackPanelInFront
                                : MOST_POSITIVE_WORD_battle_phaseAttackPanelInFront;
        result->cmpRight = carry ? 1 : -1;
    } else {
        result->cmpLeft = 0;
        result->cmpRight = carry ? 0 : 1;
    }
}

/* Attack phase: spawn the temporary attack object, wait out the wind-up,
 * then hit the panel in front of the object and end the phase. */
AttackPanelResult_battle_phaseAttackPanelInFront attack_panel_in_front(u32 spawnX, u32 spawnY, u32 spawnZ,
                                                                       BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_DELAY;
        spawnX = call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_phaseAttackPanelInFront(
            CUR_ANIM_DELAY, spawnX, spawnY, spawnZ, TEMP_ATTACK_SPAWN_PARAMS_battle_phaseAttackPanelInFront, obj,
            &obj->ExtraWord64);
        obj->Timer = 0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 timer = obj->Timer + 1;
    obj->Timer = timer;
    if (timer < ATTACK_PANEL_WINDUP_FRAMES) {
        /* still winding up: timer, spawn value, flag value, compared operands */
        return (AttackPanelResult_battle_phaseAttackPanelInFront){timer, spawnX, timer - ATTACK_PANEL_WINDUP_FRAMES,
                                                                  timer, ATTACK_PANEL_WINDUP_FRAMES};
    }

    u32 targetX = call_object_getFrontDirection_battle_phaseAttackPanelInFront(obj) + obj->PanelX;
    u32 targetY = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;
    SpawnObjectAAResult strike =
        spawn_type3_object_aa(targetX, targetY, element, STRIKE_SPAWN_Z,
                              STRIKE_SPAWN_PARAMS_battle_phaseAttackPanelInFront, obj, damage, &obj->Param4);

    /* Count this strike in the data the object's extra variables point to. */
    BattleObject *counterData = obj->ExtraObject64;
    u32 strikeCount = counterData->CurAnim + 1;
    counterData->CurAnim = strikeCount;

    call_PlaySoundEffect_result_battle_phaseAttackPanelInFront sound =
        call_PlaySoundEffect_battle_phaseAttackPanelInFront(ATTACK_PANEL_SOUND_EFFECT, strike.panel_y_or_header_flag);

    /* Next phase, not yet initialized. */
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;

    AttackPanelResult_battle_phaseAttackPanelInFront result = {BATTLE_OBJ_PHASE_TEARDOWN, strikeCount,
                                                               BATTLE_OBJ_PHASE_TEARDOWN};
    operands_for_carry_overflow_battle_phaseAttackPanelInFront(sound.c, sound.v, &result);
    return result;
}

/* battle_phaseAttackPanelInFront(r5 = battle object; r1-r3 passed on to the spawn)
 * r4, r6 and r7 are handed back as they came in. */
Next battle_phaseAttackPanelInFront(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    AttackPanelResult_battle_phaseAttackPanelInFront result = attack_panel_in_front(R1, R2, R3, G(BattleObject, R5));
    R0 = result.timer_or_next_phase, R1 = result.r1;
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    SET_FLAGS_CMP(result.cmpLeft, result.cmpRight);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── object_phaseWaitParam4Zero ── */
#define PHASE_WAIT_DONE 8

/* Advance the attack phase once the object's Param4 counter has reached zero. Writing the halfword
 * sets CurPhase to 8 and clears PhaseInitialized. */
void phase_wait_param4_zero(BattleObject *obj) {
    u32 param4 = obj->Param4;

    if (param4 != 0) {
        return;
    }

    obj->CurPhaseAndPhaseInitialized = PHASE_WAIT_DONE;
}

Next object_phaseWaitParam4Zero(void) {
    phase_wait_param4_zero(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_delayedSwapRelatedActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result_battle_delayedSwapRelatedActor;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_delayedSwapRelatedActor
call_unpackVerActorTyAndAIIdx_800F29C_battle_delayedSwapRelatedActor(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_delayedSwapRelatedActor){result.actor_type,
                                                                                         result.ai_index};
}

void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_battle_delayedSwapRelatedActor(u32 battle_object) {
    reset_battle_object_phase(G(BattleObject, battle_object));
}

void teardown_run(u32 kind, u32 slot, u32 entry_r5);
KillResult kill_object_with_dependents(BattleObject *obj);

/* addends at the limits of the 32-bit ranges */
#define ADDEND_SIGNED_MIN   0x80000000u
#define ADDEND_SIGNED_MAX   0x7FFFFFFFu
#define ADDEND_UNSIGNED_MAX 0xFFFFFFFFu

/* Pick two addends whose sum produces the wanted carry and overflow flags. */
static void encode_carry_overflow_battle_delayedSwapRelatedActor(DelayedSwapResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->addendA = ADDEND_SIGNED_MIN;
        result->addendB = ADDEND_SIGNED_MIN;
    } else if (carry) {
        result->addendA = ADDEND_UNSIGNED_MAX;
        result->addendB = 1;
    } else if (overflow) {
        result->addendA = ADDEND_SIGNED_MAX;
        result->addendB = 1;
    } else {
        result->addendA = 0;
        result->addendB = 0;
    }
}

/* Wait 30 frames, then tear down the related actor, kill it along with its
 * dependents and move this object to its destroy state. */
DelayedSwapResult delayed_swap_related_actor(BattleObject *self, u32 handler) {
    /* first frame: start the delay */
    if (self->PhaseInitialized == 0) {
        self->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        self->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 timer = self->Timer;
    u32 remaining = timer - 1;
    self->Timer = remaining;
    if (timer >= 1) {
        /* still waiting; flags are those of the countdown subtraction */
        DelayedSwapResult waiting = {remaining, handler, .nzValue = remaining};
        encode_carry_overflow_battle_delayedSwapRelatedActor(&waiting, true, false);
        return waiting;
    }

    BattleObject *related = self->RelatedObject1Ptr;
    call_unpackVerActorTyAndAIIdx_800F29C_result_battle_delayedSwapRelatedActor actor =
        call_unpackVerActorTyAndAIIdx_800F29C_battle_delayedSwapRelatedActor(related->NameID);
    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)self);
    call_battle_resetObjectPhaseCounter_80B8E58_battle_delayedSwapRelatedActor(self->ExtraWord64);

    self->Flags &= ~OBJECT_FLAG_VISIBLE;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    KillResult killed = kill_object_with_dependents(self->RelatedObject1Ptr);

    /* clear the byte this object's first extra variable points to */
    u8 *done_flag = self->ExtraBytes60;
    *done_flag = 0;

    /* carry and overflow are those of the kill's last compare */
    u32 lhs = killed.cmp_lhs;
    u32 rhs = killed.cmp_rhs;
    bool carry = lhs >= rhs;
    bool overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;

    DelayedSwapResult finished = {0, (uintptr_t)done_flag, .nzValue = 0};
    encode_carry_overflow_battle_delayedSwapRelatedActor(&finished, carry, overflow);
    return finished;
}

/* battle_delayedSwapRelatedActor(r5 = battle object) */
Next battle_delayedSwapRelatedActor(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    delayed_swap_related_actor(G(BattleObject, object), R1);
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildOnPanel_80BCCDC ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWNED_OBJECT_INDEX_sub_80BCCDC 0x1E

/* Spawn battle object 0x1E as a child of `parent`, on panel (panelX, panelY) with the given
 * element, damage word and extra-vars block. (spawnZ and spawnParams are passed straight
 * through to the spawner.) */
void spawn_child_object_sub_80BCCDC(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damage, u8 *extraVars) {
    BattleObject *child = spawn_type1(SPAWNED_OBJECT_INDEX_sub_80BCCDC, panelY, element, spawnZ, spawnParams).object;

    if (child == NULL) { /* no free object slot */
        return;
    }

    child->PanelX = panelX;
    child->PanelY = panelY;
    child->Element = element;
    child->DamageAndStaminaDamageCounterDisabler = damage;
    child->RelatedObject1Ptr = parent;
    child->ExtraWord60 = (uintptr_t)extraVars;
    *extraVars = 1; /* mark the first extra-vars byte */

    /* The child is on the same side, facing the same way, as its parent. */
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    child->NameID = parent->NameID;

    child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

Next battleObject_spawnChildOnPanel_80BCCDC(void) {
    u32 parent = R5;
    spawn_child_object_sub_80BCCDC(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(u8, R7));
    R5 = parent; /* callers expect the parent back */
    RETURN_TO_CALLER();
}
