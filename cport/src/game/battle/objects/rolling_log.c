/*
 * battle/objects/rolling_log.c
 * The RlngLog log, also used by the enemy Shrubby.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x66_80D1218 ── */
/* the handlers of off_80D1230 (typed functions, called directly) */
void battle_initSpawnState_impl(BattleObject *obj);
void bomb_update(BattleObject *obj);
void destroy_object_and_unlink_related(BattleObject *object);
void update_paused_object_sprite(BattleObject *obj_addr);

/* run one battle object's per-state update.
 * The object's current state selects a handler from the table at off_80D1230
 * (battle_initSpawnState / object_bombUpdate_80D12CA / battle_destroyWithRelatedUnlink),
 * then the object's sprite is always refreshed (paused handling included). */

/* Takes the battle object both as a struct pointer (to read its state) and as its
 * guest address (handed to the handlers and the sprite update).
 * Returns the object address the original leaves behind after the sprite update. */
static u32 battle_object_update_by_state(BattleObject *object, BattleObject *object_addr) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        battle_initSpawnState_impl(object);
        break;
    case CUR_STATE_UPDATE:
        bomb_update(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_and_unlink_related(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x6ce8b500) */
        break;
    }
    update_paused_object_sprite(object_addr);
    return (uintptr_t)object_addr;
}

Next t3_0x66_80D1218(void) {
    u32 saved_r4 = R4;
    R5 = battle_object_update_by_state(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_destroyWithRelatedUnlink ── */
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Clear the related object's header, then destroy this battle object. */
void destroy_object_and_unlink_related(BattleObject *object) {
    /* If the object references a related object, drop that object's owner header
     * so it no longer points back at the object being destroyed. */
    BattleObject *related = object->RelatedObject1Ptr;
    if (related != NULL) {
        *(u32 *)&related->ObjectHeader = 0; /* all four header bytes in one write */
    }

    release_battle_object_object_genericDestroy(object);
}

Next battle_destroyWithRelatedUnlink(void) {
    u32 object = R5;
    destroy_object_and_unlink_related(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initSpawnState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initSpawnState(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_battle_initSpawnState(u32 hit_effect,
                                                                           BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initSpawnState(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battle_initSpawnState(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

u32 present_collision_data(BattleObject *battle_object);
void battle_initSpawnMotion_impl(BattleObject *obj);

enum {
    SPAWN_PACKED_ANIM = 0x1034,         /* sprite/animation setup of the spawned object */
    SPAWN_PACKED_COLLISION = 0xC0D0100, /* collision setup of the spawned object */
    VANISH_EFFECT_RAISE = 0x10 << 16,   /* added to the Z position of the vanish effect */
    VANISH_EFFECT_PARAMS_battle_initSpawnState = 0x14,
    NO_HIT_EFFECT = 0xFF,
    RELATED_SPAWN_FAILED = 0,
    RELATED_SPAWN_ACTIVE = 2
};

/* First word of the related object, as this function uses it: it receives the spawn outcome. */
typedef struct {
    u32 spawnStatus;
} RelatedSpawnLink;

/* Battle object spawn-state initialization.
 *
 * The object either fails sprite setup (a vanish effect is spawned and its memory is released
 * again) or is fully configured: flags, animation, hit effect, HP, palette, collision data and
 * spawn motion, then switched to its update state. The related object, if any, is told which
 * of the two happened. */
void battle_initSpawnState_impl(BattleObject *obj) {
    /* Place the object on its panel coordinates. */
    call_object_setCoordinatesFromPanels_battle_initSpawnState(obj);

    if (battle_object_init_body(SPAWN_PACKED_ANIM, SPAWN_PACKED_COLLISION, obj) == 0) {
        RelatedSpawnLink *related = (RelatedSpawnLink *)obj->RelatedObject1Ptr;
        if (related != NULL) {
            related->spawnStatus = RELATED_SPAWN_FAILED;
        }

        /* Spawn the vanish effect above the object, then release the object's memory.
         * The position is three consecutive words starting at X. */
        const Rec_battle_initSpawnState_impl_args *position = (const Rec_battle_initSpawnState_impl_args *)&obj->X;
        u32 x = position->unk_00;
        u32 y = position->unk_04;
        u32 z = position->unk_08 + VANISH_EFFECT_RAISE;
        spawn_effect_object_0(x, y, z, VANISH_EFFECT_PARAMS_battle_initSpawnState);
        release_battle_object_memory(obj);
        return;
    }

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Param1 is reduced to 0 or 1; the animation index is 2 * Param1 + 1. */
    u32 variant = obj->Param1;
    if (variant != 0) {
        variant = 1;
    }
    obj->Param1 = variant;
    obj->CurAnim = (variant << 1) + 1;

    call_object_setCollisionHitEffect_battle_initSpawnState(NO_HIT_EFFECT, obj);

    /* HP, max HP and an extra variable come from Param3. */
    u32 hp = obj->Param3;
    obj->HP = hp;
    obj->MaxHP = hp;
    obj->ExtraWord68 = hp;

    /* Reset palette and collision region, publish collision data and start the spawn motion. */
    call_sprite_setPalette_battle_initSpawnState(0, (ObjectHeader *)obj);

    call_object_clearCollisionRegion_battle_initSpawnState(obj);
    present_collision_data(obj);

    battle_initSpawnMotion_impl(obj);

    /* Tell the related object (if any) that we are active. */
    RelatedSpawnLink *related = (RelatedSpawnLink *)obj->RelatedObject1Ptr;
    if (related != NULL) {
        related->spawnStatus = RELATED_SPAWN_ACTIVE;
    }

    /* Switch to the per-frame update state. */
    obj->CurState = CUR_STATE_UPDATE;
}

/* battle_initSpawnState(r5 = object) -> r5; r8 is left as the callees leave it */
Next battle_initSpawnState(void) {
    /* r4 comes back as it was: the original pushes and pops it */
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    u32 object = R5;
    battle_initSpawnState_impl(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_bombUpdate_80D12CA ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 bomb_check_over_hole(BattleObject *obj);
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 leap_airborne_step(BattleObject *obj);
u32 slide_until_off_panels(BattleObject *object);
void timer_wait_step_countdown(BattleObject *obj);
u32 linger_then_destroy_battle_objectLingerThenDestroy(Rec_linger_then_destroy_object *object);

/* object_bombUpdate_80D12CA: 080D12CA-080D1394 THUMB.
 * Bomb object per-frame update. Explodes when destroyed by damage, otherwise runs the current action. */

enum {
    BREAK_EFFECT_HEIGHT = 16 << 16,   /* added to the bomb's Z for the break effect */
    BREAK_EFFECT_PARAMS = 0x14,       /* effect spawned when the bomb is removed */
    EXPLOSION_HEIGHT_PER_LEVEL = 0xC, /* explosion height step per Param1 */
    EXPLOSION_BASE_HEIGHT = 0x10,
    BOMB_BREAKING_COLLISION_FLAGS = 0xF800000, /* collision hits that remove the bomb at once */
    STEP_LEAP = 0,                             /* byte offsets into the action table */
    STEP_SLIDE = 4,
    STEP_TIMER_WAIT = 8,
    STEP_LINGER = 0xC
};

/* Remove the bomb: spawn the break effect above its position, play the hit sound,
 * clear its collision and set the destroy state. */
static void bomb_destroy(BattleObject *obj) {
    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord + BREAK_EFFECT_HEIGHT;
    spawn_effect_object_0(x, y, z, BREAK_EFFECT_PARAMS);
    play_sound_effect(SOUND_HIT_BOMB_1, y);
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Explode the bomb: spawn an effect at a height set by Param1, play the sound, clear its
 * collision and arm the timer. */
static void bomb_explode(BattleObject *obj) {
    u32 height = ((EXPLOSION_HEIGHT_PER_LEVEL * obj->Param1) + EXPLOSION_BASE_HEIGHT) << 16;
    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    spawn_effect_object_0(x, y, height, 0);
    play_sound_effect(SOUND_HIT_BOMB_1, y);
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
}

/* Hide the bomb and switch it to the timer-wait action. */
static void bomb_set_idle(BattleObject *obj) {
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Body of object_bombUpdate_80D12CA. */
void bomb_update(BattleObject *obj) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    if (check_battle_over().result != 0) {
        bomb_destroy(obj);
        return;
    }

    if (bomb_check_over_hole(obj) == 0) {
        bomb_destroy(obj);
        return;
    }

    if (obj->CurAction == CUR_ACTION_WAIT_TIMER) {
        bomb_set_idle(obj);
    } else {
        DamageOutcome damage = basic_handle_battle_object_damage(0, 0, obj);

        if (damage.result + 1 == 0) {
            /* Damage result was -1: the bomb explodes. */
            bomb_explode(obj);
            bomb_set_idle(obj);
        } else {
            /* Still alive: check collision flags, then react to an HP change. */
            CollisionData *collision = obj->CollisionDataPtr;
            if (collision->FlagsFromCollision & BOMB_BREAKING_COLLISION_FLAGS) {
                bomb_destroy(obj);
                return;
            }
            u32 hp = obj->HP;
            u32 previous_hp = obj->ExtraWord68;
            obj->ExtraWord68 = hp;
            if (hp != previous_hp) {
                obj->Timer = obj->Param2;
                obj->CurAction = CUR_ACTION_DELAY_WAIT;
                obj->CurPhaseAndPhaseInitialized = 0;
            }
        }
    }

    /* Run the current action unless time is stopped, then present collision data. */
    u32 time_stopped = battle_time_stop_flag();
    if (!time_stopped) {
        u32 action = obj->CurAction;
        switch (action) {
        case STEP_LEAP:
            leap_airborne_step(obj);
            break;
        case STEP_SLIDE:
            slide_until_off_panels(obj);
            break;
        case STEP_TIMER_WAIT:
            timer_wait_step_countdown(obj);
            /* this step leaves the handler address as the value passed on */
            break;
        case STEP_LINGER:
            linger_then_destroy_battle_objectLingerThenDestroy((Rec_linger_then_destroy_object *)obj);
            break;
        default:
            break; /* not an action of the bomb's table */
        }
    }
    present_collision_data(obj);
}

/* Thin adapter. The saved values are put back after the body. */
Next object_bombUpdate_80D12CA(void) {
    u32 entry_r4 = R4;
    u32 object = R5;
    u32 entry_r7 = R7;
    bomb_update(G(BattleObject, R5));
    R4 = entry_r4;
    R5 = object;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── object_leapAirborneStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_leapAirborneStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_object_leapAirborneStep(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_leapAirborneStep(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

#define LEAP_Z_GRAVITY     0xFFFF8000 /* added to the Z velocity each airborne frame (negative) */
#define LEAP_FORWARD_SPEED 0x30000    /* X speed in the facing direction after landing */

enum { LANDING_REGION_NORMAL = 1, LANDING_REGION_WIDE = 0x18 };

/* Advance a leaping/airborne battle object one frame: integrate velocity,
 * apply gravity on Z, and if the airborne timer expires, land the object
 * onto the panel grid and reset its action state.
 * Returns the Z velocity used this frame while airborne; on landing, the
 * collision region result, or the forward speed if the object is pushed on. */
u32 leap_airborne_step(BattleObject *obj) {
    /* Integrate each axis: pos += vel */
    u32 x = obj->XCoord;
    u32 xvel = obj->XVelocity;
    obj->XCoord = x + xvel;

    u32 y = obj->YCoord;
    u32 yvel = obj->YVelocity;
    obj->YCoord = y + yvel;

    u32 z = obj->ZCoord;
    u32 zvel = obj->ZVelocity;
    obj->ZCoord = z + zvel;

    /* If the leap parameter is set, decelerate Z velocity (gravity) */
    if (obj->Param4 != 0) {
        obj->ZVelocity = zvel + LEAP_Z_GRAVITY;
    }

    /* Count down the airborne timer; while it runs, we remain in the air */
    if (--obj->Timer2 != 0) {
        return zvel;
    }

    /* Timer reached zero: land the object */
    call_object_setCoordinatesFromPanels_object_leapAirborneStep(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    /* Snap Z to ground level */
    obj->ZCoord = 0;

    /* Wide objects get the wide collision region */
    u32 region = (obj->Param1 == 0) ? LANDING_REGION_NORMAL : LANDING_REGION_WIDE;
    u32 region_result = call_object_setCollisionRegion_object_leapAirborneStep(region, obj);

    /* Transition to idle action, reset phase */
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;

    /* If leap parameter set, push the object forward at a fixed speed */
    if (obj->Param4 != 0) {
        u32 direction = call_object_getFrontDirection_object_leapAirborneStep(obj);
        obj->XVelocity = direction * LEAP_FORWARD_SPEED;
        return LEAP_FORWARD_SPEED;
    }

    return region_result;
}

/* object_leapAirborneStep(r5 = battle object ptr) -> r1 */
Next object_leapAirborneStep(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = leap_airborne_step(G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_stepXByVelocityDestroyOffPanel_80D13F6 ── */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Slide the object horizontally by its X velocity and refresh its panel and collision panels. Once it
 * is no longer on a valid panel, remove its collision region and put it into the destroy state.
 * Returns the second result of the panel check while the panel is valid, else 0. */
u32 slide_until_off_panels(BattleObject *object) {
    /* Move by the X velocity as a full 32-bit add and store starting at X. */
    *(u32 *)&object->X += object->XVelocity;

    set_panels_from_object(object);
    update_collision_panels_object_updateCollisionPanels(object);

    call_object_isValidPanel_result_object_isCurrentPanelValid panel_check = check_current_panel(object);
    if (panel_check.resultX != 0) {
        return panel_check.resultY;
    }

    clear_collision_region_object_clearCollisionRegion(object);
    /* A word store: sets the state and resets the action, phase and init bytes. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

Next object_stepXByVelocityDestroyOffPanel_80D13F6(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = slide_until_off_panels(G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_timerWaitStep ── */
/* object_timerWaitStep: counts down the object's timer. When it reaches zero, the object
 * moves to the wait-animation action and its phase is cleared. */

void timer_wait_step_countdown(BattleObject *obj) {
    if (--obj->Timer == 0) {
        /* Time is up: switch to the next action and reset the phase. */
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next object_timerWaitStep(void) {
    timer_wait_step_countdown(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectLingerThenDestroy ── */
/* battle_objectLingerThenDestroy: 080D142C-080D1442 THUMB, bn6f asm31.s:59408 Clears the lingering bit
 * on the object and counts its linger timer down. When the timer reaches zero, the object switches to
 * the destroy state. */

u32 linger_then_destroy_battle_objectLingerThenDestroy(Rec_linger_then_destroy_object *object) {
    u32 out;
    const u32 LINGER_BIT = 2;

    /* Clear the lingering bit in the object header flags. */
    u32 flags = object->Flags;
    object->Flags = flags & ~LINGER_BIT;

    /* Count the linger timer down by one. */
    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;

    out = LINGER_BIT;

    if (remaining != 0) {
        /* Still lingering: flags are those of the countdown. */
        return out;
    }

    /* Timer expired: switch the object to its destroy state. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return out;
}

Next battle_objectLingerThenDestroy(void) {
    u32 out = linger_then_destroy_battle_objectLingerThenDestroy(G(Rec_linger_then_destroy_object, R5));
    R1 = out;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject66Linked ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_INDEX = 0x66,                          /* battle object spawned by this helper */
    LINKED_OBJECT_FLAG_battle_spawnObject66Linked = 0x10 /* header flag set on the new object */
};

/* Spawn battle object 0x66 and link it to its owner object.
 *
 * On success the new object gets its element and panel position from the
 * caller, its damage word and related object from the caller, and its
 * alliance and facing from the owner; then the "linked" header flag is set.
 *
 * The original hands its first three arguments back shifted by one slot, so
 * the result holds panelX, panelY and element (on success the first two are
 * replaced by the new flag byte and the flag mask), plus the owner object.
 */
spawn_object66_result spawn_object66_linked(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                            BattleObject *ownerObj, u32 damage, BattleObject *relatedObj) {
    SpawnedBattleObject spawn = spawn_type3(LINKED_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawn.object == NULL) {
        return (spawn_object66_result){panelX, panelY, element, (uintptr_t)ownerObj};
    }

    BattleObject *newObj = spawn.object;

    newObj->Element = element;
    newObj->PanelX = panelX;
    newObj->PanelY = panelY;
    newObj->DamageAndStaminaDamageCounterDisabler = damage;
    newObj->AllianceAndDirectionFlip = ownerObj->AllianceAndDirectionFlip;
    newObj->RelatedObject1Ptr = relatedObj;

    u32 flags = newObj->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    newObj->Flags = flags;

    return (spawn_object66_result){flags, LINKED_OBJECT_FLAG_battle_spawnObject66Linked, element, (uintptr_t)ownerObj};
}

/* battle_spawnObject66Linked
 * inputs:  r0 = panelX, r1 = panelY, r2 = element, r3/r4 = forwarded to
 *          object_spawnType3, r5 = owner object, r6 = damage word,
 *          r7 = related object
 * outputs: r1 r2 r3 r5   clobbers: r0, flags */
Next battle_spawnObject66Linked(void) {
    spawn_object66_result res = spawn_object66_linked(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(BattleObject, R7));
    R1 = res.panel_x_or_flags;
    R2 = res.panel_y_or_link_flag;
    R3 = res.element;
    R5 = res.owner;
    RETURN_TO_CALLER();
}

/* ── object_bombCheckOverHole ── */
u32 get_panel_parameters(u32 object, u32 extra);

enum { PANEL_HOLE_FLAG = 0x10 };

u32 bomb_check_over_hole(BattleObject *obj) {
    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->Region == 0) {
        return 1;
    }

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 here = get_panel_parameters(panel_x, panel_y) & PANEL_HOLE_FLAG;

    /* Some bombs also check the panel one row above. */
    if (obj->Param1 == 0) {
        return here;
    }

    panel_x = obj->PanelX;
    panel_y = obj->PanelY;
    u32 above = get_panel_parameters(panel_x, panel_y - 1) & PANEL_HOLE_FLAG;
    return above | here;
}

Next object_bombCheckOverHole(void) {
    R0 = bomb_check_over_hole(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initSpawnMotion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_initSpawnMotion(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 pixel_x;
    u32 pixel_y;
} call_object_getCoordinatesForPanels_result_battle_initSpawnMotion;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_initSpawnMotion
call_object_getCoordinatesForPanels_battle_initSpawnMotion(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_initSpawnMotion){result.x, result.y};
}

ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);
typedef struct {
    u32 speed_x;
    u32 speed_y;
    u32 speed_z;
} call_math_getThrowSpeeds_result;
/* generated wrapper: math_getThrowSpeeds calls its typed function get_throw_speeds directly (C values, no guest registers) */
static inline call_math_getThrowSpeeds_result call_math_getThrowSpeeds(u32 start_ptr, u32 target_x, u32 target_y,
                                                                       u32 target_z, u32 duration, u32 gravity) {
    ThrowSpeeds result =
        get_throw_speeds(G(Rec_get_throw_speeds_start_ptr, start_ptr), target_x, target_y, target_z, duration, gravity);
    return (call_math_getThrowSpeeds_result){result.x, result.y, result.z};
}

#define THROW_TIMER_VALUE 0xD
#define THROW_HEIGHT      0xFFFF8000u
#define DEFAULT_X_SPEED   0x1C000u
#define DEFAULT_Z_SPEED   0xFFFE0000u
#define Z_GRAVITY_STEP    0x00020000u /* -DEFAULT_Z_SPEED as unsigned */

/* Signed 32-bit division, the same result as the BIOS QuickDivide (SWI 6). */
static u32 quick_divide(u32 dividend, u32 divisor) {
    return (s32)dividend / (s32)divisor;
}

/* Spawn motion for a battle object: a thrown arc when Param4 is set,
 * otherwise a straight vertical drop. */
void battle_initSpawnMotion_impl(BattleObject *obj) {
    u32 param4 = obj->Param4;

    if (param4 != 0) {
        /* Thrown spawn: advance one panel forward, compute parabolic arc speeds. */
        u32 front_dir = call_object_getFrontDirection_battle_initSpawnMotion(obj);
        u32 new_panel_x = front_dir + obj->PanelX;
        obj->PanelX = new_panel_x;

        u32 panel_y = obj->PanelY;
        call_object_getCoordinatesForPanels_result_battle_initSpawnMotion coords =
            call_object_getCoordinatesForPanels_battle_initSpawnMotion(new_panel_x, panel_y);

        obj->Timer2 = THROW_TIMER_VALUE;

        /* the throw starts at the object's current coordinates */
        call_math_getThrowSpeeds_result speeds = call_math_getThrowSpeeds(
            (uintptr_t)&obj->XCoord, coords.pixel_x, coords.pixel_y, 0, THROW_TIMER_VALUE, THROW_HEIGHT);

        obj->XVelocity = speeds.speed_x;
        obj->YVelocity = speeds.speed_y;
        obj->ZVelocity = speeds.speed_z;
    } else {
        /* In-place spawn with a fixed vertical fall; adjust X to land on panel. */
        obj->YVelocity = 0;

        u32 front_dir = call_object_getFrontDirection_battle_initSpawnMotion(obj);
        obj->XVelocity = front_dir * DEFAULT_X_SPEED;
        obj->ZVelocity = DEFAULT_Z_SPEED;

        /* fall_time = Z / gravity_step; shift X back by fall_time * x_vel. */
        u32 z = obj->ZCoord;
        u32 fall_time = quick_divide(z, Z_GRAVITY_STEP);
        obj->Timer2 = fall_time;

        u32 x_vel = obj->XVelocity;
        u32 x = obj->XCoord;
        obj->XCoord = x - (fall_time * x_vel);
    }
}

/* battle_initSpawnMotion(battle object in R5) -> R5 (unchanged).
 * The adapter restores the registers the helper calls clobber. */
Next battle_initSpawnMotion(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    BattleObject *obj = G(BattleObject, R5);
    battle_initSpawnMotion_impl(obj);
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)obj;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
