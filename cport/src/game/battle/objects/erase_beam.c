/*
 * battle/objects/erase_beam.c
 * The erase beam and the H-Burst shots.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── eraseBeamObject_80D8E10 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_object_sprite_sub_80D8E34(BattleObject *obj);
u32 countdown_timer_until_destroy(BattleObject *r5);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Runs the erase beam's handler for its current state, then updates its sprite.
 * The carried_* values come from the caller and are only handed on to the handlers. */
static void erase_beam_object(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_sub_80D8E34(object);
        break;
    case CUR_STATE_UPDATE:
        countdown_timer_until_destroy(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default: /* past the end of the handler table: not a valid state */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* eraseBeamObject_80D8E10(r5 = object) -> (registers left by the callees; r5 stays the object) */
Next eraseBeamObject_80D8E10(void) {
    u32 object = R5;
    erase_beam_object(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── eraseBeamObject_init_80D8E34 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
u32 countdown_timer_until_destroy(BattleObject *r5);

enum {
    ERASE_BEAM_SPRITE_LOAD_FLAGS = 0x80,
    ERASE_BEAM_SPRITE_CATEGORY = 0x10,
    ERASE_BEAM_SPRITE_INDEX = 0x4C,
    ERASE_BEAM_LIFETIME_FRAMES = 70,
    ERASE_BEAM_NO_TIMEOUT = 0xFFFF, /* timer value used by the variants with a nonzero Param1 */
};

/* Sprite init for a freshly spawned erase beam object. Loads its sprite and animation, sets its
 * flags, starting timer, and position, then runs the countdown step.
 * The carried_* values are not used here; they are handed to the countdown step unchanged. */
void init_object_sprite_sub_80D8E34(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    load_object_sprite_sprite_load(ERASE_BEAM_SPRITE_LOAD_FLAGS, ERASE_BEAM_SPRITE_CATEGORY, ERASE_BEAM_SPRITE_INDEX,
                                   header);
    set_sprite_no_shadow(header);

    /* Mark the object as visible and reset its animation. */
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    /* Keep the object's current flip state on its sprite. */
    u32 flipped = read_object_flip(obj).flipped;
    u32 sprite_data = set_sprite_flip_sprite_setFlip(flipped, (uintptr_t)obj).sprite;

    /* The beam times out only when Param1 is 0. */
    if (obj->Param1 == 0) {
        obj->Timer = ERASE_BEAM_LIFETIME_FRAMES;
    } else {
        obj->Timer = ERASE_BEAM_NO_TIMEOUT;
    }

    set_coordinates_from_panels(obj);

    /* Nudge X by the front direction times a per-variant step from the ROM table
     * (one 32-bit word per Param1 value). */
    u32 facing = front_direction_of(obj).facing_multiplier;
    u32 table_offset = obj->Param1 << 2;
    u32 step = byte_80D8EA4[table_offset / sizeof(*byte_80D8EA4)];
    obj->XCoord = obj->XCoord + facing * step;

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* Hand off to the countdown step, along with the table offset and the sprite data address.
     * Its third value is a scratch value that nothing here provides, so it gets 0. */
    countdown_timer_until_destroy(obj);
}

Next eraseBeamObject_init_80D8E34(void) {
    init_object_sprite_sub_80D8E34(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_countdownTimerUntilDestroy ── */
void run_object_phase_handler(BattleObject *object);

/* Runs the object's phase handler, then counts its lifetime timer down by one. When the timer
 * was already 0 or 1 it expires and the object is switched to the destroy state. The carried_* values are also part of
 * that interface and are not read here. */
u32 countdown_timer_until_destroy(BattleObject *object) {
    u16 timer;
    u32 result;

    run_object_phase_handler(object);

    timer = object->Timer;
    object->Timer = timer - 1;

    if (timer > 1) {
        result = 1;
    } else {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        result = (timer == 0) ? 0u - CUR_STATE_DESTROY : 0u;
    }
    return result;
}

/* object_countdownTimerUntilDestroy: per-frame update of a timed battle object. */
Next object_countdownTimerUntilDestroy(void) {
    u32 kept_value = R7;
    countdown_timer_until_destroy(G(BattleObject, R5));
    R7 = kept_value;
    RETURN_TO_CALLER();
}

/* ── battle_runObjectPhaseHandler ── */
/* battle_runObjectPhaseHandler: runs the handler for the battle object's current phase.
 * CurPhase is a byte offset into the three-entry handler table. */

void scan_attack_panels(BattleObject *object);
void update_object_timer_sub_80D8F20(BattleObject *obj);
void nullsub_11_noop(void);

enum { PHASE_SCAN_ATTACK_PANELS = 0, PHASE_UPDATE_TIMER = 4, PHASE_IDLE = 8 };

void run_object_phase_handler(BattleObject *object) {
    switch (object->CurPhase) {
    case PHASE_SCAN_ATTACK_PANELS:
        scan_attack_panels(object);
        break;
    case PHASE_UPDATE_TIMER:
        update_object_timer_sub_80D8F20(object);
        break;
    case PHASE_IDLE:
        nullsub_11_noop();
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

Next battle_runObjectPhaseHandler(void) {
    run_object_phase_handler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_scanAttackPanels ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
FrontDirection front_direction_of(BattleObject *obj);
void spawn_object_at_parent_panel(u32 r0_in, BattleObject *spawn_param, BattleObject *parent);

enum {
    FRAME_PARAM_ATTACK_FLAG = 0x80,
    ATTACK_ANIM_battle_scanAttackPanels = 1,
    ATTACK_DONE_PHASE = 4,
    PANEL_SCAN_STEPS = 5,
    PANEL_X_LAST = 6,
};

#define SPAWN_LIST_END 0xFFFFFFFFu

/* When the sprite's animation frame carries the attack flag, switch to the attack
 * animation and spawn an object on each panel ahead of this one (up to 5, stopping
 * at the field edge). The spawn list in the object's extra variables is then
 * terminated and the phase advances. */
void scan_attack_panels(BattleObject *object) {
    if ((read_sprite_frame_params((ObjectHeader *)object).attr_flags & FRAME_PARAM_ATTACK_FLAG) == 0) {
        return;
    }

    object->CurAnim = ATTACK_ANIM_battle_scanAttackPanels;

    u32 direction = front_direction_of(object).facing_multiplier;
    u32 panelX = object->PanelX;
    /* one word per spawned object, ended by SPAWN_LIST_END */
    u32 *spawnSlot = &object->ExtraWord60;

    for (u32 stepsLeft = PANEL_SCAN_STEPS; stepsLeft != 0; stepsLeft--) {
        spawn_object_at_parent_panel(panelX, (BattleObject *)spawnSlot, object);
        spawnSlot++;
        panelX += direction;
        if (panelX == 0 || (s32)panelX > PANEL_X_LAST) {
            break;
        }
    }

    *spawnSlot = SPAWN_LIST_END;
    object->CurPhase = ATTACK_DONE_PHASE;
}

Next battle_scanAttackPanels(void) {
    u32 saved4 = R4, saved6 = R6, saved7 = R7;
    scan_attack_panels(G(BattleObject, R5));
    R4 = saved4;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_objectSetListTimerAnim2Phase8_80D8F20 ── */
/* battle_objectSetListTimerAnim2Phase8_80D8F20: per-frame timer check for a battle object.
 *
 * Unless the object is in a state that exempts it, its timer is reset to 5 and
 * every child object in the list held in its extra variables (terminated by
 * 0xFFFFFFFF, skipping null entries) gets halfword 2 at +0x20. If the timer is
 * then 5 or less, the object's animation is set to 2 and its phase to 8. */

enum {
    /* Param1 value for which Param2 decides the reset. Not named as a panel break:
     * nothing here touches panels. */
    PARAM1_RESET_GATED_BY_PARAM2 = 2,
    ACTION_EXEMPT = 0x45, /* related object's action that skips the reset */
    TIMER_RESET_VALUE = 5,
    TIMER_EXPIRED_LIMIT = 5,
    CHILD_REFRESH_VALUE = 2, /* written to each listed child on a reset */
    ANIM_AFTER_EXPIRY = 2,
    PHASE_AFTER_EXPIRY = 8
};

#define CHILD_LIST_END 0xFFFFFFFF /* sentinel ending the child list */

void update_object_timer_sub_80D8F20(BattleObject *obj) {
    /* Decide whether the timer reset applies to this object. */
    bool resetTimer;
    if (obj->Param1 == PARAM1_RESET_GATED_BY_PARAM2) {
        resetTimer = obj->Param2 != 0;
    } else {
        BattleObject *related = obj->RelatedObject1Ptr;
        resetTimer = related->CurAction != ACTION_EXEMPT;
    }

    if (resetTimer) {
        obj->Timer = TIMER_RESET_VALUE;

        /* Walk the child list; each live child gets the refresh value. */
        Rec_update_object_timer_sub_80D8F20_child **slot = (Rec_update_object_timer_sub_80D8F20_child **)obj->ExtraVars;
        Rec_update_object_timer_sub_80D8F20_child *child;
        while ((child = *slot++) != CHILD_LIST_END) {
            if (child != NULL) {
                child->unk_20 = CHILD_REFRESH_VALUE;
            }
        }
    }

    /* Expire the object once its timer is at or below the limit. */
    if (obj->Timer <= TIMER_EXPIRED_LIMIT) {
        obj->CurAnim = ANIM_AFTER_EXPIRY;
        obj->CurPhase = PHASE_AFTER_EXPIRY;
    }
}

Next battle_objectSetListTimerAnim2Phase8_80D8F20(void) {
    update_object_timer_sub_80D8F20(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── nullsub_11 ── */
/* nullsub_11 (080D8F64): empty stub. Does nothing and returns to the caller. */
void nullsub_11_noop(void) {
}

/* nullsub_11: mov pc, lr */
Next nullsub_11(void) {
    nullsub_11_noop();
    RETURN_TO_CALLER();
}

/* ── spawn_objectAtParentPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *spawn_object_8b(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                              u32 damage, BattleObject *relatedObject);
/* generated wrapper: battle_spawnType3Object8BAtPanel_80D69E2 calls its typed function spawn_object_8b directly (C values, no guest registers) */
static inline BattleObject *call_sub_80D69E2_spawn_objectAtParentPanel(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                                       u32 spawnParams, BattleObject *parent,
                                                                       u32 damage, BattleObject *relatedObject) {
    return spawn_object_8b(panelX, panelY, element, spawnZ, spawnParams, parent, damage, relatedObject);
}

enum {
    SPAWN_FLAG_KEEP = 0x10,                         /* header flag bit the new object inherits from its parent */
    SPAWN_Z_spawn_objectAtParentPanel = 0x10 << 16, /* height the object is spawned at */
    SPAWN_PARAMS_spawn_objectAtParentPanel = 1      /* spawn parameter this caller uses */
};

/* Spawns an object on the parent's panel, then copies the parent's keep flag onto it and, if the spawn
 * succeeded, the parent's timer. */
void spawn_object_at_parent_panel(u32 panel_x, BattleObject *related_object, BattleObject *parent) {
    /* Read the parent's panel, element and damage word before spawning. */
    u32 panel_y = parent->PanelY;
    u32 element = parent->Element;
    u32 damage = parent->DamageAndStaminaDamageCounterDisabler;

    BattleObject *spawned = call_sub_80D69E2_spawn_objectAtParentPanel(
        panel_x, panel_y, element, SPAWN_Z_spawn_objectAtParentPanel, SPAWN_PARAMS_spawn_objectAtParentPanel, parent,
        damage, related_object);

    /* Copy the keep flag from the parent onto the new object. This store happens
     * even if the spawn returned 0, as in the original. */
    u32 spawned_flags = (spawned)->Flags;
    u32 parent_keep = (parent)->Flags & SPAWN_FLAG_KEEP;
    (spawned)->Flags = (spawned_flags & ~SPAWN_FLAG_KEEP) | parent_keep;

    /* Give the new object the parent's timer only if the spawn succeeded. */
    if (spawned != NULL) {
        spawned->Timer = parent->Timer;
    }
}

/* Takes the panel X, the related object and the parent object. The original restores its saved
 * registers to their entry values, so the adapter does the same after the call. */
Next spawn_objectAtParentPanel(void) {
    u32 r0_in = R0, r1_in = R1, r3_in = R3, r4_in = R4, r6_in = R6, r7_in = R7;
    spawn_object_at_parent_panel(r0_in, G(BattleObject, r3_in), G(BattleObject, R5));
    R0 = r0_in, R1 = r1_in, R3 = r3_in, R4 = r4_in, R6 = r6_in, R7 = r7_in;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelElementAttack_80D8F98 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* battleObject_spawnPanelElementAttack_80D8F98: 080D8F98-080D8FB8 THUMB, bn6f asm31.s:77301
 *
 * Spawns a panel-attack object (type 0x9D). If the spawn succeeded, it stamps the new
 * object with the panel position, element and damage counter disabler, links the parent
 * as its related object and copies the parent's alliance/direction-flip halfword.
 *
 * The result holds the new object (0 if the spawn failed), the panel position and element,
 * and the parent. Its second value is panelX on failure and the copied halfword on success.
 */

#define OBJECT_TYPE_PANEL_ATTACK 0x9D

panel_attack_spawn_result spawn_panel_attack(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             u32 damageDisabler, BattleObject *parent) {
    panel_attack_spawn_result out;
    SpawnedBattleObject spawn = spawn_type3(OBJECT_TYPE_PANEL_ATTACK, panelY, element, spawnZ, spawnParams);

    BattleObject *spawned = spawn.object;
    u32 directionFlip;

    out.spawned = (ObjectHeader *)spawned;
    out.r1Out = panelX;
    out.panelY = panelY;
    out.element = element;
    out.parent = (uintptr_t)parent;

    if (spawned == 0) {
        return out;
    }

    spawned->PanelX = panelX;
    spawned->PanelY = panelY;
    spawned->Element = element;
    spawned->DamageAndStaminaDamageCounterDisabler = damageDisabler;
    spawned->RelatedObject1Ptr = parent;

    /* Copy the parent's alliance and direction-flip halfword into the new object. */
    directionFlip = parent->AllianceAndDirectionFlip;
    spawned->AllianceAndDirectionFlip = directionFlip;
    out.r1Out = directionFlip;

    return out;
}

Next battleObject_spawnPanelElementAttack_80D8F98(void) {
    panel_attack_spawn_result res = spawn_panel_attack(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)res.spawned;
    R1 = res.r1Out;
    R2 = res.panelY;
    R3 = res.element;
    R5 = res.parent;
    RETURN_TO_CALLER();
}

/* ── object_setByte5IfByte4Is2_80D8FB8 ── */
enum {
    OBJECT_STATE_ARMED = 2 /* state byte value at which the object gets marked */
};

/* An object in the "armed" state has its flag byte set, and 1 is returned.
 * Any other state is left alone and the state value itself is returned. */
u32 arm_object_if_ready(Rec_arm_object_if_ready_obj *obj) {
    u32 state = obj->unk_04;
    if (state != OBJECT_STATE_ARMED) {
        return state;
    }
    obj->unk_05 = 1;
    return 1;
}

Next object_setByte5IfByte4Is2_80D8FB8(void) {
    arm_object_if_ready(G(Rec_arm_object_if_ready_obj, R0));
    RETURN_TO_CALLER();
}

/* ── t3_0x9e_80D8FC4 ── */
/* the handlers of off_80D8FD8 (typed functions, called directly) */
void init_status_effect(BattleObject *object);
CollisionObjectUpdate update_collision_object_sub_80D9024(u32 r4, BattleObject *object, u32 r7);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Run the current state of a type-3 battle object (index 0x9E):
 * initialise the status effect, update it, or destroy the object.
 * CurState is a byte offset into the handler table (0, 4 or 8). */
static void update_status_effect_object(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_status_effect(object);
        break;
    case CUR_STATE_UPDATE:
        update_collision_object_sub_80D9024(0, object, 0);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ca8b500) */
        break;
    }
}

/* t3_0x9e_80D8FC4(the battle object); results are whatever the state handler leaves */
Next t3_0x9e_80D8FC4(void) {
    u32 saved_r4 = R4;
    update_status_effect_object(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initStatusEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_initStatusEffect;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_initStatusEffect
call_object_getCoordinatesForPanels_battle_initStatusEffect(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_initStatusEffect){result.x, result.y};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_initStatusEffect(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battle_initStatusEffect(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
typedef struct {
    u32 value;
    bool z;
    bool n;
} call_object_freeMemory_result_battle_initStatusEffect;
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline call_object_freeMemory_result_battle_initStatusEffect call_object_freeMemory_battle_initStatusEffect(
    BattleObject *obj) {
    UnscalableResult result = release_battle_object_memory(obj);
    return (call_object_freeMemory_result_battle_initStatusEffect){
        result.value, (u32)result.flags_a + (u32)result.flags_b == 0,
        (s32)((u32)result.flags_a + (u32)result.flags_b) < 0};
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_battle_initStatusEffect(CollisionData *r0, u32 table_self,
                                                                         u32 table_target, u32 hit_modifier,
                                                                         BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 set_collision_status_effect(u8 status, BattleObject *object);
/* generated wrapper: object_setCollisionStatusEffect1 calls its typed function set_collision_status_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionStatusEffect1_battle_initStatusEffect(u32 status, BattleObject *object) {
    set_collision_status_effect((u8)status, object);
}

u32 present_collision_data(BattleObject *battle_object);

enum {
    STATUS_EFFECT_SELF_COLLISION_TYPE = 0x3D,
    STATUS_EFFECT_TARGET_COLLISION_TYPE = 5,
    STATUS_EFFECT_BASE_VALUE = 0x10
};

/* Initialise a status effect battle object: place it on its panel, give it collision data
 * and advance it to the update state. If no collision data is available, free the object. */
void init_status_effect(BattleObject *object) {
    /* Snap the object to the centre of its panel. */
    call_object_getCoordinatesForPanels_result_battle_initStatusEffect coords =
        call_object_getCoordinatesForPanels_battle_initStatusEffect(object->PanelX, object->PanelY);
    object->XCoord = coords.x;
    object->YCoord = coords.y;

    object->XVelocity = call_object_getFrontDirection_battle_initStatusEffect(object);
    object->Timer2 = object->Params;

    CollisionData *collision_data = call_object_createCollisionData_battle_initStatusEffect(object);
    if (collision_data == NULL) {
        call_object_freeMemory_battle_initStatusEffect(object);
        return;
    }

    call_object_setupCollisionData_battle_initStatusEffect(collision_data, STATUS_EFFECT_SELF_COLLISION_TYPE,
                                                           STATUS_EFFECT_TARGET_COLLISION_TYPE, 0, object);
    call_object_setCollisionStatusEffect1_battle_initStatusEffect(STATUS_EFFECT_BASE_VALUE, object);
    present_collision_data(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initStatusEffect(r5 = battle object) */
Next battle_initStatusEffect(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_status_effect(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── t3_0x9e_updateCollisionObject_80D9024 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
u32 battle_get_flags(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 step_object_to_next_panel_column(BattleObject *object);
u32 run_panel_aura_phase(BattleObject *obj);

enum {
    ACTION_STEP_COLUMN = 0,     /* CurAction: move one panel column per update */
    ACTION_PANEL_AURA = 4,      /* CurAction: run the panel aura phases */
    BATTLE_FLAG_RUN_ACTIONS = 1 /* battle flag bit: objects run their actions */
};

/* Update step of the object: take its collision data out, react to the first hit, then run the
 * current action, or destroy the object when the battle flag is clear. */
CollisionObjectUpdate update_collision_object_sub_80D9024(u32 spawn_value, BattleObject *object, u32 stats_address) {
    remove_collision_data_object_removeCollisionData(object);

    CollisionData *collision = object->CollisionDataPtr;

    /* The first time something collides with the object, switch it to the panel aura action. */
    if (collision->FlagsFromCollision != 0 && object->DirectionAngle == 0) {
        object->DirectionAngle = 1; /* used here as an "already hit" mark */
        object->CurAction = ACTION_PANEL_AURA;
        object->CurPhaseAndPhaseInitialized = 0;
    }

    if (battle_get_flags() & BATTLE_FLAG_RUN_ACTIONS) {
        /* Run the current action, then put the collision data back. */
        u32 collision_flags = 0;
        switch (object->CurAction) {
        case ACTION_STEP_COLUMN:
            collision_flags = step_object_to_next_panel_column(object);
            break;
        case ACTION_PANEL_AURA:
            collision_flags = run_panel_aura_phase(object);
            break;
        default: /* no handler for other actions */
            break;
        }

        u32 presented = present_collision_data(object);

        return (CollisionObjectUpdate){presented, collision_flags, (uintptr_t)collision, presented};
    }

    /* The battle flag is clear: drop the collision region and destroy the object. */
    clear_collision_region_object_clearCollisionRegion(object);
    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    return (CollisionObjectUpdate){CUR_STATE_DESTROY, OBJECT_FLAG_VISIBLE, (uintptr_t)collision, CUR_STATE_DESTROY};
}

Next t3_0x9e_updateCollisionObject_80D9024(void) {
    u32 saved_r4 = R4;
    CollisionObjectUpdate result = update_collision_object_sub_80D9024(R4, G(BattleObject, R5), R7);
    R0 = result.r0;
    R1 = result.r1;
    R4 = saved_r4;
    R7 = result.collision;
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battleObject_moveByVelocityDestroyOffPanel_80D907C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80D907C;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80D907C call_object_getCoordinatesForPanels_sub_80D907C(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80D907C){result.x, result.y};
}

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
typedef struct {
    u32 isValid;
    u32 checkValue;
} call_object_isCurrentPanelValid_result_sub_80D907C;
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline call_object_isCurrentPanelValid_result_sub_80D907C call_object_isCurrentPanelValid_sub_80D907C(
    BattleObject *battleObject) {
    call_object_isValidPanel_result_object_isCurrentPanelValid result = check_current_panel(battleObject);
    return (call_object_isCurrentPanelValid_result_sub_80D907C){result.resultX, result.resultY};
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_80D907C(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Move a battle object sideways by its X velocity (counted in panels), snap it to
 * the new panel, and destroy it if that panel is not a valid one. */
u32 step_object_to_next_panel_column(BattleObject *object) {
    u32 result;

    u32 velocity_x = object->XVelocity;
    u32 panel_x = object->PanelX + velocity_x;
    object->PanelX = panel_x;

    CollisionData *collision_data = object->CollisionDataPtr;
    collision_data->PanelX = panel_x;

    u32 panel_y = object->PanelY;
    call_object_getCoordinatesForPanels_result_sub_80D907C coords =
        call_object_getCoordinatesForPanels_sub_80D907C(panel_x, panel_y);
    object->XCoord = coords.x;
    object->YCoord = coords.y;

    call_object_isCurrentPanelValid_result_sub_80D907C panel = call_object_isCurrentPanelValid_sub_80D907C(object);
    if (panel.isValid != 0) {
        result = panel.checkValue;
        return result;
    }

    /* Off the field: drop the collision region, hide the object and destroy it. */
    call_object_clearCollisionRegion_sub_80D907C(object);

    object->Flags = object->Flags & ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    result = OBJECT_FLAG_VISIBLE;
    return result;
}

Next battleObject_moveByVelocityDestroyOffPanel_80D907C(void) {
    u32 result = step_object_to_next_panel_column(G(BattleObject, R5));
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── battle_runPanelAuraPhase_80D90AE ── */
u32 panel_aura_pulse(BattleObject *obj);
u32 timer_wait_then_reset_phase(BattleObject *object);

/* CurPhase values: byte offsets into the phase handler table. */
enum { PHASE_PANEL_AURA = 0, PHASE_TIMER_WAIT = 4 };

/* Run the battle object's current phase: lay a panel aura pulse, or wait on the
 * timer and then reset the phase. The result is the pulse phase's result; the
 * timer phase produces none, so the handler's table entry is returned instead. */
u32 run_panel_aura_phase(BattleObject *obj) {
    u32 phaseOffset = obj->CurPhase;
    u32 handler = off_80D90C0[phaseOffset / sizeof(*off_80D90C0)];

    switch (phaseOffset) {
    case PHASE_PANEL_AURA:
        return panel_aura_pulse(obj);
    case PHASE_TIMER_WAIT:
        timer_wait_then_reset_phase(obj);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return handler;
}

/* battle_runPanelAuraPhase_80D90AE(r5 = battle object) -> r1 */
Next battle_runPanelAuraPhase_80D90AE(void) {
    u32 saved_r4 = R4;
    R1 = run_panel_aura_phase(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_panelAuraPhase ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Collision region flags; bit 1 alternates with the low bit of Timer2. */
#define AURA_REGION_EVEN_TICK 0x405FF09
#define AURA_REGION_ODD_TICK  0x405FF0B

enum {
    AURA_REGION_PARAM_BYTES = 0x1000, /* four bytes handed to the new collision region */
    AURA_PANEL_EFFECT = 0x3D,         /* panel effect shown with each pulse */
    AURA_EFFECT_SPAWN_ARG = 0xA0000,  /* extra argument for spawning the panel effect */
    AURA_PHASE_WAIT = 4               /* phase that waits for the next pulse */
};

/* One pulse of a panel aura: hit the panel under the object and show its effect,
 * then count down the remaining pulses. Destroys the object after the last one.
 * Returns the second value left by the last callee, which callers can see. */
u32 panel_aura_pulse(BattleObject *obj) {
    PanelEffectsResult effects;
    u32 region = AURA_REGION_EVEN_TICK;

    if (obj->Timer2 & 1) {
        region = AURA_REGION_ODD_TICK;
    }

    spawn_collision_region_impl(obj->PanelX, obj->PanelY, obj->Element, 0, region, obj,
                                obj->DamageAndStaminaDamageCounterDisabler, AURA_REGION_PARAM_BYTES);

    /* The panel effect takes the low byte of the region flags. */
    spawn_panel_effects(obj->PanelX, obj->PanelY, AURA_PANEL_EFFECT, region & 0xFF, obj->Alliance,
                        AURA_EFFECT_SPAWN_ARG, &effects);

    if (--obj->Timer2 != 0) {
        /* More pulses left: wait 8 frames before the next one. */
        obj->Timer = BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP;
        obj->CurPhaseAndPhaseInitialized = AURA_PHASE_WAIT;
        return effects.panelY;
    }

    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0; /* clearing the region leaves zero */
}

/* battle_panelAuraPhase(r5 = battle object) */
Next battle_panelAuraPhase(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = panel_aura_pulse(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_timerWaitThenResetPhase ── */
/* Count the battle object's timer down by one frame; when it runs out, reset the
 * current phase (and its "initialized" byte) to 0.
 * Returns the timer value from before the decrement. */
u32 timer_wait_then_reset_phase(BattleObject *object) {
    u32 timer = object->Timer;

    object->Timer = timer - 1;
    if (timer == 1) {
        object->CurPhaseAndPhaseInitialized = 0;
    }

    return timer;
}

/* battle_timerWaitThenResetPhase(battle object) -> new timer value, flags of the decrement */
Next battle_timerWaitThenResetPhase(void) {
    u32 old_timer = timer_wait_then_reset_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_spawnStrikeAttackObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define STRIKE_ATTACK_OBJECT_ID 0x9E /* type 3 object index of the strike attack */

/* Spawn a strike attack object on a panel, with the given element and damage,
 * facing the same way and on the same side as the object that spawned it. */
StrikeAttackSpawn spawn_strike_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParam,
                                             BattleObject *spawner, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(STRIKE_ATTACK_OBJECT_ID, panelY, element, spawnZ, spawnParam);
    /* The panel column, unless a spawn succeeds: then the copied side and facing */
    u32 columnOrFacing = panelX;

    if (spawned.object != NULL) {

        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->DamageAndStaminaDamageCounterDisabler = damage;

        columnOrFacing = spawner->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = columnOrFacing;
    }
    return (StrikeAttackSpawn){columnOrFacing, element, (uintptr_t)spawner};
}

/* ai_spawnStrikeAttackObject(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 * r5 = spawner, r6 = damage) */
Next ai_spawnStrikeAttackObject(void) {
    StrikeAttackSpawn spawn = spawn_strike_attack_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = spawn.alliance_or_panel_x;
    R3 = spawn.element;
    R5 = spawn.spawner;
    RETURN_TO_CALLER();
}
