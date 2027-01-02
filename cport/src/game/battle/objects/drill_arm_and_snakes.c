/*
 * battle/objects/drill_arm_and_snakes.c
 * The DrilArm drill, the Snake chip, and an object that flies to a panel and hits it.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x71_80D2A94 ── */
/* Type-3 battle object state dispatcher.
 *
 * The object's CurState byte indexes a small table of per-state update
 * routines at off_80D2AA8 (init / pulsing-attacker update / generic destroy),
 * and the matching routine is run for this frame. */

void battle_initSpawnObjectCollision_impl(u32 r1, BattleObject *r5, u32 r8);
void update_pulsing_attacker(u32 r4, BattleObject *r5, u32 r7, u32 r8);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Returns the object's address, or what the destructor hands back when the object is destroyed. */
static u32 run_state_handler_t3_0x71_80D2A94(BattleObject *object, u32 object_address, u32 pulse_value, u32 pulse_link,
                                             u32 collision_value) {
    u32 state = object->CurState;
    u32 handler = off_80D2AA8[state / sizeof(*off_80D2AA8)]; /* Per-state handler table, indexed by the state byte */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        /* the init routine also takes its own table entry as an argument */
        battle_initSpawnObjectCollision_impl(handler, object, collision_value);
        break;
    case CUR_STATE_UPDATE:
        update_pulsing_attacker(pulse_value, object, pulse_link, collision_value);
        break;
    case CUR_STATE_DESTROY:
        return release_battle_object_object_genericDestroy(object);
    default:
        break; /* past the end of the table: never used by the game */
    }
    return object_address;
}

Next t3_0x71_80D2A94(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R5 = run_state_handler_t3_0x71_80D2A94(G(BattleObject, R5), R5, R4, R7, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_initSpawnObjectCollision ── */
SpawnedBattleObject spawn_linked_type71(u32 x, u32 element, u32 z, u32 params, BattleObject *related_object,
                                        u32 damage_disabler, u32 *back_reference);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
CollisionPanelsResult battle_syncToPanelInFrontOfRelated_impl(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
void update_pulsing_attacker(u32 r4, BattleObject *r5, u32 r7, u32 r8);

enum {
    SELF_COLLISION_TYPE_FIRST = 6,        /* collision type of an object with Param1 == 0 */
    SELF_COLLISION_TYPE_COMPANION = 0x4A, /* collision type of an object with Param1 set */
    TARGET_COLLISION_TYPE_battle_initSpawnObjectCollision = 5,
    HIT_MODIFIER_PARAM3_ONE = 3,
    HIT_MODIFIER_DEFAULT = 0x61,
    ATTACK_COLLISION_REGION = 1,
    ATTACK_HIT_EFFECT = 0xA
};

/* Set up the collision half of a freshly spawned battle attack object.
 * spawner_arg goes on to the companion spawner, pulse_context to the pulsing-attacker
 * update, and so does caller_value when no companion is spawned. */
static void init_spawn_object_collision(u32 spawner_arg, BattleObject *object, u32 pulse_context, u32 caller_value) {
    u32 variant = object->Param1;
    u32 link_value = caller_value;

    if (variant == 0) {
        /* No companion yet: spawn one, with our extra word as its back reference. */
        u32 element = object->Element;
        u32 height = object->ZCoord;
        u32 companion_params = object->Params + 1;
        u32 damage_disabler = object->DamageAndStaminaDamageCounterDisabler;
        SpawnedBattleObject spawn = spawn_linked_type71(spawner_arg, element, height, companion_params, object,
                                                        damage_disabler, &object->ExtraWord68);
        BattleObject *companion = spawn.object;

        variant = companion_params;
        link_value = (uintptr_t)&object->ExtraWord68;

        /* The companion takes over our update-during-timestop flag. */
        companion->Flags = (companion->Flags & ~OBJECT_FLAG_UPDATE_DURING_TIMESTOP) |
                           (object->Flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP);
    }

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        /* No collision slot left: clear the extra word and free the object. */
        object->ExtraWord68 = 0;
        release_battle_object_memory(object);
        return;
    }

    u32 self_type = (object->Param1 != 0) ? SELF_COLLISION_TYPE_COMPANION : SELF_COLLISION_TYPE_FIRST;
    u32 hit_modifier = (object->Param3 == 1) ? HIT_MODIFIER_PARAM3_ONE : HIT_MODIFIER_DEFAULT;
    u32 frozen_self_flags = TARGET_COLLISION_TYPE_battle_initSpawnObjectCollision;

    setup_collision_data_reporting_frozen_flags(collision, object, object, self_type,
                                                TARGET_COLLISION_TYPE_battle_initSpawnObjectCollision, hit_modifier,
                                                &frozen_self_flags);

    /* Param2 is the pulse duration; each pulse phase lasts 12 frames. */
    object->Timer2 = object->Param2;
    object->Timer = BATTLE_OBJECT_TIMER_TWELVE_FRAME_WAIT;

    /* Move in front of the related object, then arm the collision. */
    battle_syncToPanelInFrontOfRelated_impl(object);
    set_collision_region_object_setCollisionRegion(object, ATTACK_COLLISION_REGION);
    set_collision_hit_effect(object, ATTACK_HIT_EFFECT);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* Run the first pulsing-attacker tick right away. */
    update_pulsing_attacker(variant, object, link_value, pulse_context);
}

void battle_initSpawnObjectCollision_impl(u32 spawner_arg, BattleObject *object, u32 pulse_context) {
    /* Direct callers have no extra value to hand on to the update. */
    init_spawn_object_collision(spawner_arg, object, pulse_context, 0);
}

/* battle_initSpawnObjectCollision(r1 = spawner argument, r5 = battle object,
 *                                 r8 = pulsing context) -> r5 r8            */
Next battle_initSpawnObjectCollision(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    init_spawn_object_collision(R1, G(BattleObject, R5), R8, R7);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdatePulsingAttacker ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
CollisionPanelsResult battle_syncToPanelInFrontOfRelated_impl(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_objectUpdatePulsingAttacker(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_objectUpdatePulsingAttacker(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

enum { CONTACT_SHAKE_MAGNITUDE = 0, CONTACT_SHAKE_FRAMES = 12 };

/* battle_objectUpdatePulsingAttacker: 080D2B2C-080D2B8E THUMB */
/* Pulse the attacker's collision region and timers.  Destroys the object if the
 * attacker link is invalid or Timer2 underflows.  Always syncs to the front panel
 * and presents collision data at the end. */

void update_pulsing_attacker(u32 variant, BattleObject *object, u32 link_value, u32 collision_context) {
    /* Remove current collision data, then spawn the pulse visual effect. */
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    bool destroy = false;

    /* If ExtraVars points to another object that doesn't back-reference us,
     * the attacker is gone: mark for destruction. */
    u32 *attacker_link = object->ExtraWords60;
    if (attacker_link != 0 && *attacker_link != object) {
        destroy = true;
    }

    if (!destroy) {
        /* On contact, clear the region and shake the screen. */
        if (object->CollisionDataPtr->FlagsFromCollision != 0) {
            call_object_clearCollisionRegion_battle_objectUpdatePulsingAttacker(object);
            call_camera_initShakeEffect_80302a8(CONTACT_SHAKE_MAGNITUDE, CONTACT_SHAKE_FRAMES);
        }

        /* Pulse duration timer: underflow means the attack phase ended. */
        s32 duration_left = object->Timer2 - 1;
        object->Timer2 = duration_left;
        if (duration_left < 0) {
            destroy = true;
        } else {
            /* Pulse interval timer: on expiry restart it and (unless Param3 is 1)
             * turn the collision region back on. */
            s32 interval_left = object->Timer - 1;
            object->Timer = interval_left;
            if (interval_left <= 0) {
                object->Timer = BATTLE_OBJECT_TIMER_TWELVE_FRAME_WAIT;
                if (object->Param3 != 1) {
                    call_object_setCollisionRegion_battle_objectUpdatePulsingAttacker(1, object);
                }
            }
        }
    }

    if (destroy) {
        call_object_clearCollisionRegion_battle_objectUpdatePulsingAttacker(object);
        object->ExtraWord68 = 0;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    /* Common tail: align with the panel in front, then present collision data. */
    battle_syncToPanelInFrontOfRelated_impl(object);
    present_collision_data(object);
}

/* battle_objectUpdatePulsingAttacker(r4, r5 = battle object, r7, r8) */
Next battle_objectUpdatePulsingAttacker(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    update_pulsing_attacker(R4, G(BattleObject, R5), R7, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedType71Object_80D2B8E ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_SPAWN_INDEX_battle_spawnLinkedType71Object_80D2B8E =
        0x71 /* type-3 spawn index of the linked object */
};

/* Spawn a type-0x71 object and link it to the related object. On success,
 * set its element, copy the alliance/direction flip from the related object,
 * point the new object back at it, store the damage-disabler and extra-vars
 * words, and if the back-reference pointer is non-null, store the new object
 * there. Returns what the spawn returned. */
SpawnedBattleObject spawn_linked_type71(u32 x, u32 element, u32 z, u32 params, BattleObject *related_object,
                                        u32 damage_disabler, u32 *back_reference) {
    SpawnedBattleObject spawn =
        spawn_type3(LINKED_OBJECT_SPAWN_INDEX_battle_spawnLinkedType71Object_80D2B8E, x, element, z, params);

    if (spawn.object != NULL) {
        BattleObject *new_object = spawn.object;

        new_object->Element = element;
        new_object->AllianceAndDirectionFlip = related_object->AllianceAndDirectionFlip;
        new_object->RelatedObject1Ptr = related_object;
        new_object->DamageAndStaminaDamageCounterDisabler = damage_disabler;
        new_object->ExtraWord60 = (uintptr_t)back_reference;

        /* Optional back-reference: store the new object through the extra-vars pointer. */
        if (back_reference != 0) {
            *back_reference = (uintptr_t)spawn.object;
        }
    }

    return spawn;
}

/* battle_spawnLinkedType71Object_80D2B8E(r1, r2 = element, r3, r4, r5 = related object,
 *   r6 = damage disabler, r7 = back-reference pointer, lr)
 *   -> r0 = new object (or 0), r3 as left by the spawn, r2 and r5 restored */
Next battle_spawnLinkedType71Object_80D2B8E(void) {
    u32 element = R2;
    u32 related_object = R5;
    SpawnedBattleObject spawn = spawn_linked_type71(R1, element, R3, R4, G(BattleObject, R5), R6, G(u32, R7));
    R0 = (u32)(uintptr_t)spawn.object;
    R3 = spawn.z_or_pool_end;
    R2 = element;
    R5 = related_object;
    RETURN_TO_CALLER();
}

/* ── ptr_clearIndirectWordIfEqualsR5_80D2BB2 ── */
/*
 * ptr_clearIndirectWordIfEqualsR5_80D2BB2: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D2BB2-080D2BC0
 * THUMB, bn6f asm31.s:62887). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D2BB2_typed) */
static Next L_ptr_clearIndirectWordIfEqualsR5_80D2BB2(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR;
    /* 080D2BB2: ldr r1, [r0] */
    r1 = LD32(r0);
    /* 080D2BB4: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 080D2BB6: cmp r2, r5 */
    if (r2 != r5) {
        goto L_080D2BBE;
    }
    /* 080D2BB8: bne locret_80D2BBE */
    /* 080D2BBA: mov r2, #0 */
    r2 = 0;
    /* 080D2BBC: str r2, [r1] */
    ST32(r1, r2);
L_080D2BBE:;
    /* 080D2BBE: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_80D2BB2_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_ptr_clearIndirectWordIfEqualsR5_80D2BB2);
    LR = return_address;
}

/*
 * ptr_clearIndirectWordIfEqualsR5_80D2BB2(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ptr_clearIndirectWordIfEqualsR5_80D2BB2(void) {
    sub_80D2BB2_typed(R0, R5);
    return DONE;
}

/* ── battle_syncToPanelInFrontOfRelated ── */
FrontDirection front_direction_of(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_syncToPanelInFrontOfRelated(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

/* Move this battle object to the panel in front of its related object (the tile
 * it is facing, using that object's front direction), then refresh the derived
 * coordinates and collision footprint. */
CollisionPanelsResult battle_syncToPanelInFrontOfRelated_impl(BattleObject *object) {
    /* Column step (+1 or -1) from this object's alliance side and direction flip. */
    u32 front_dir = front_direction_of(object).facing_multiplier;

    BattleObject *related = object->RelatedObject1Ptr;

    /* Copy the related object's panel position, offset by the front direction. */
    object->PanelX = related->PanelX + front_dir;
    object->PanelY = related->PanelY;

    call_object_setCoordinatesFromPanels_battle_syncToPanelInFrontOfRelated(object);
    return update_collision_panels_object_updateCollisionPanels(object);
}

Next battle_syncToPanelInFrontOfRelated(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = battle_syncToPanelInFrontOfRelated_impl(G(BattleObject, R5));
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── t3_0x72_80D2BDC ── */
/* the handlers of off_80D2BF4 (typed functions, called directly) */
u32 enter_update_state(BattleObject *object, BattleObject *object_addr, u32 handler_arg3, u32 handler_arg4,
                       u32 handler_arg6, u32 handler_arg7, u32 handler_arg8, u32 handler_arg9, u32 handler_arg11,
                       u32 handler_arg12);
void call_cur_action_handler(BattleObject *object, u32 spawn_params);
void free_extra_vars_child(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of battle object type 3, index 0x72:
 * dispatch on the current state, then update the object's sprite.
 * CurState is already a byte offset into the handler table. */
static void update_t3_0x72(BattleObject *object, u32 handler_arg3, u32 handler_arg4, u32 handler_arg6, u32 handler_arg7,
                           u32 handler_arg8, u32 handler_arg9, u32 handler_arg11, u32 handler_arg12) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        enter_update_state(object, object, handler_arg3, handler_arg4, handler_arg6, handler_arg7, handler_arg8,
                           handler_arg9, handler_arg11, handler_arg12);
        break;
    case CUR_STATE_UPDATE:
        call_cur_action_handler(object, handler_arg4);
        break;
    case CUR_STATE_DESTROY:
        free_extra_vars_child(object);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x72_80D2BDC(r5 = battle object); r5 still holds the object on return */
Next t3_0x72_80D2BDC(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_t3_0x72(G(BattleObject, object), R3, R4, R6, R7, R8, R9, R11, R12);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_repositionAndRunAction_80D2C00 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
void call_cur_action_handler(BattleObject *object, u32 spawn_params);

/* Snap a battle object to its panel, switch it to the update state (action and
 * phase restart from zero) and run its current action handler in the same frame.
 * The handler_arg parameters belong to the interface the other callers use; the
 * handler takes only the object. No caller uses the result, which is always 0. */
u32 enter_update_state(BattleObject *object, BattleObject *object_addr, u32 handler_arg3, u32 handler_arg4,
                       u32 handler_arg6, u32 handler_arg7, u32 handler_arg8, u32 handler_arg9, u32 handler_arg11,
                       u32 handler_arg12) {
    set_coordinates_from_panels(object_addr);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    call_cur_action_handler(object_addr, handler_arg4);
    return 0;
}

/* battleObject_repositionAndRunAction_80D2C00(r5 = battle object); outputs are whatever the action handler leaves. */
Next battleObject_repositionAndRunAction_80D2C00(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    enter_update_state(G(BattleObject, R5), G(BattleObject, R5), R3, R4, R6, R7, R8, R9, R11, R12);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_callCurActionHandler ── */
void dispatch_cur_phase_handler_battle_dispatchCurPhaseHandler(BattleObject *battle_object, u32 spawn_params);

/* Byte offsets into the handler table off_80D2C24, as stored in CurAction. */
enum { ACTION_WALK_AND_SPAWN = 0 };

/* Run the handler for the battle object's current action. */
void call_cur_action_handler(BattleObject *object, u32 spawn_params) {
    switch (object->CurAction) {
    case ACTION_WALK_AND_SPAWN:
        dispatch_cur_phase_handler_battle_dispatchCurPhaseHandler(object, spawn_params);
        break;
    default: /* out of domain: the table has one entry */
        break;
    }
}

/* object_callCurActionHandler(r4 = parameters of the spawned objects, r5 = battle object) */
Next object_callCurActionHandler(void) {
    call_cur_action_handler(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchCurPhaseHandler ── */
void midRowUpdate(BattleObject *self, u32 spawn_params);

/* Phases of this object, as byte offsets into its handler table */
enum {
    PHASE_MID_ROW_UPDATE = 0,
};

/* Run the handler for the battle object's current phase. CurPhase is a byte offset into the handler table. */
void dispatch_cur_phase_handler_battle_dispatchCurPhaseHandler(BattleObject *battle_object, u32 spawn_params) {
    u32 phase = battle_object->CurPhase;

    switch (phase) {
    case PHASE_MID_ROW_UPDATE:
        midRowUpdate(battle_object, spawn_params);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* battle_dispatchCurPhaseHandler(r5 = battle object); results are the handler's */
Next battle_dispatchCurPhaseHandler(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    dispatch_cur_phase_handler_battle_dispatchCurPhaseHandler(G(BattleObject, R5), R4);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_midRowFlagUpdate ── */
PanelOnGrid panel_on_grid(u32 column, u32 row);
BackwardPanelScan scan_panels_backward(BattleObject *obj);
u32 spawn_panel_object_object_spawnType115(u32 panel_x, u32 panel_y, u32 extra0, u32 extra1, u32 spawn_params,
                                           const BattleObject *template_obj, u32 damage, u32 extra2);

enum {
    /* frames until the next spawn: short while the next pick matches the last one */
    MID_ROW_DELAY_SAME = 8,
    MID_ROW_DELAY_CHANGED = 0x18,
    MID_ROW_NO_PICK = 0xFF,
    MID_ROW_FAR_COLUMN = 6, /* where the walk starts when the object faces forward; else at column 1 */
    MID_ROW_COLUMN_SPAN = 5
};
enum { MID_ROW_PHASE_RUNNING = 1, MID_ROW_PHASE_DRAINING = 2 };

/* Spawn a type 115 object on the next panel of the walk and set the time to the one after it.
 * Returns whether there was a panel left. */
static bool spawn_on_next_panel(BattleObject *self, u32 spawn_params) {
    if (panel_on_grid(self->Param3, self->Param4).valid == 0) {
        return false;
    }
    BackwardPanelScan pick = scan_panels_backward(self);
    if (pick.column == MID_ROW_NO_PICK) {
        return false;
    }

    BattleObject *spawned = (BattleObject *)(uintptr_t)spawn_panel_object_object_spawnType115(
        pick.column, pick.row, pick.ahead.column, pick.ahead.row_or_index, spawn_params, self,
        self->DamageAndStaminaDamageCounterDisabler, (uintptr_t)&self->ExtraWord64);
    spawned->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    /* look at the pick after this one, and go back to where the walk is */
    u32 column = self->Param3;
    u32 row = self->Param4;
    BackwardPanelScan next = scan_panels_backward(self);
    self->Param3 = column;
    self->Param4 = row;
    self->Timer = next.column == pick.column ? MID_ROW_DELAY_SAME : MID_ROW_DELAY_CHANGED;
    return true;
}

/* Walk over the field's panels, spawning a type 115 object each time the timer runs out.
 * When there is no panel left, wait for the spawned objects (ExtraWord64) and destroy the object. */
void midRowUpdate(BattleObject *self, u32 spawn_params) {
    if (self->PhaseInitialized != MID_ROW_PHASE_DRAINING) {
        if (self->PhaseInitialized != MID_ROW_PHASE_RUNNING) {
            self->Timer = 1;
            self->Param3 = MID_ROW_FAR_COLUMN - (self->Alliance ^ self->DirectionFlip) * MID_ROW_COLUMN_SPAN;
            self->Param4 = 1;
            self->PhaseInitialized = MID_ROW_PHASE_RUNNING;
        }
        self->Timer--;
        if (self->Timer != 0 || spawn_on_next_panel(self, spawn_params)) {
            return;
        }
        self->PhaseInitialized = MID_ROW_PHASE_DRAINING;
    }

    if (self->ExtraWord64 == 0) {
        self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_midRowFlagUpdate(r4 = parameters of the spawned objects, r5 = battle object) */
Next battle_midRowFlagUpdate(void) {
    midRowUpdate(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battle_scanColumnsBackwardForPanel_80D2CBE ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
FlaggedPanelResult find_nearest_flagged_panel_ahead(BattleObject *object, u32 origin_col, u32 origin_row, u32 r3_in);

enum {
    FIRST_ROW_battle_scanColumnsBackwardForPanel_80D2CBE = 1,
    LAST_ROW_battle_scanColumnsBackwardForPanel_80D2CBE = 3,
    COLUMN_SCAN_LIMIT = 7, /* the scan ends once column + 1 passes this */
    NO_PANEL_FOUND = 0xFF,
};

/* Scan the field column by column, starting at the object's (Param3, Param4) cursor and moving
 * opposite to the way it faces, for a panel that passes its side's panel filter.
 * When one is found, also look for the nearest flagged panel ahead of it. */
BackwardPanelScan scan_panels_backward(BattleObject *obj) {
    BackwardPanelScan result;
    u32 step = 0 - front_direction_of(obj).facing_multiplier;
    u32 panel_x = 0;
    u32 panel_y = 0;
    u32 last_panel_aux = 0;
    u32 checked_index = 0;
    bool found = false;

    while (!found) {
        /* two filter words (required and forbidden panel flags) per alliance */
        const Rec_byte_80D2D30 *filter = &byte_80D2D30[obj->Alliance];
        u32 required = filter->unk_00;
        u32 forbidden = filter->unk_04;
        PanelTest test;
        u32 next_y;

        checked_index = forbidden; /* stays if the test does not report an index */
        test = test_panel_with_checked_index(obj->Param3, obj->Param4, required, forbidden, &checked_index);
        last_panel_aux = test.check.panel_aux;
        if (test.check.result != 0) {
            panel_x = obj->Param3;
            panel_y = obj->Param4;
            found = true;
        }

        /* advance the cursor, even past a match */
        next_y = obj->Param4 + 1;
        obj->Param4 = next_y;
        if (next_y > LAST_ROW_battle_scanColumnsBackwardForPanel_80D2CBE) {
            u32 next_x;

            obj->Param4 = FIRST_ROW_battle_scanColumnsBackwardForPanel_80D2CBE;
            next_x = obj->Param3 + step;
            obj->Param3 = next_x;
            if (next_x + 1 > COLUMN_SCAN_LIMIT) { /* walked off the field */
                break;
            }
        }
    }

    if (!found) {
        result.column = NO_PANEL_FOUND;
        result.row = last_panel_aux;
        result.ahead = (FlaggedPanelResult){A__object_getPanelDataOffset + 1, checked_index};
        return result;
    }

    result.ahead = find_nearest_flagged_panel_ahead(obj, panel_x, panel_y, checked_index);
    result.column = panel_x;
    result.row = panel_y;
    return result;
}

PanelScanResult_sub_80D2CBE scan_for_target_panel(BattleObject *obj) {
    BackwardPanelScan scan = scan_panels_backward(obj);

    return (PanelScanResult_sub_80D2CBE){scan.column, scan.row};
}

/* battle_scanColumnsBackwardForPanel_80D2CBE(r5 = battle object) -> r0 = panel X or 0xFF, r1 = panel Y */
Next battle_scanColumnsBackwardForPanel_80D2CBE(void) {
    BackwardPanelScan scan = scan_panels_backward(G(BattleObject, R5));
    R0 = scan.column;
    R1 = scan.row;
    R2 = scan.ahead.column;
    R3 = scan.ahead.row_or_index;
    RETURN_TO_CALLER();
}

/* ── battle_findNearestFlaggedPanelAhead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_findNearestFlaggedPanelAhead(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_findNearestFlaggedPanelAhead(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

PanelQuery query_panel(u32 panelX, u32 panelY);

enum {
    FIRST_PANEL_ROW_battle_findNearestFlaggedPanelAhead = 1,
    LAST_PANEL_ROW_battle_findNearestFlaggedPanelAhead = 3,
    FLAGGED_LIST_SIZE = 24, /* room for the packed panels collected by the scan */
    PACKED_COLUMN_MASK = 7, /* a packed panel is column | (row << PACKED_ROW_SHIFT) */
    PACKED_ROW_SHIFT = 4,
    NO_PANEL_COLUMN = 0xFF /* column reported when no panel is flagged */
};

/* |a - b|, with the difference read as a signed 32-bit value. */
static s32 abs_diff(u32 a, u32 b) {
    s32 d = a - b;
    if (d < 0) {
        d = 0u - d;
    }
    return d;
}

/* Is the panel at (col, row) nearer the origin than the current best?
 * Compares row distance first, then column distance. The final tie-break compares
 * the candidate column against the best row, as the original does.
 * A best column of 0 means no best panel yet, so the first candidate is always taken. */
static bool is_nearer_panel(u32 col, u32 row, u32 best_col, u32 best_row, u32 origin_col, u32 origin_row) {
    if (best_col == 0) {
        return true;
    }

    s32 row_dist = abs_diff(row, origin_row);
    s32 best_row_dist = abs_diff(best_row, origin_row);
    if (row_dist != best_row_dist) {
        return row_dist < best_row_dist;
    }

    s32 col_dist = abs_diff(col, origin_col);
    s32 best_col_dist = abs_diff(best_col, origin_col);
    if (col_dist != best_col_dist) {
        return col_dist < best_col_dist;
    }

    return (s32)col <= (s32)best_row;
}

/* Scan outward from the origin in the object's facing direction, column by column,
 * rows 1..3 per column. The first invalid panel ends the scan. Collect the panels whose
 * status flags match the object's alliance mask, then pick the nearest one.
 * The result is the chosen panel's column and row. If none is flagged, it is NO_PANEL_COLUMN
 * and the index checked by the last panel query (the incoming value if no panel was queried). */
FlaggedPanelResult find_nearest_flagged_panel_ahead(BattleObject *object, u32 origin_col, u32 origin_row,
                                                    u32 checked_index) {
    u32 alliance = object->Alliance;
    u32 flag_mask = byte_80D2E28[alliance].unk_00;
    u32 step = call_object_getFrontDirection_battle_findNearestFlaggedPanelAhead(object); /* +1 or -1 column per step */

    u32 last_checked_index = checked_index;

    u8 found[FLAGGED_LIST_SIZE]; /* packed panels */
    u32 found_count = 0;

    bool on_board = true;
    for (u32 col = origin_col + step; on_board; col += step) {
        for (u32 row = FIRST_PANEL_ROW_battle_findNearestFlaggedPanelAhead;
             row <= LAST_PANEL_ROW_battle_findNearestFlaggedPanelAhead; row++) {
            if (call_object_isValidPanel_battle_findNearestFlaggedPanelAhead(col, row) == 0) {
                on_board = false;
                break;
            }
            PanelQuery panel = query_panel(col, row);
            last_checked_index = panel.checkedIndex;
            if ((panel.lookup.flags & flag_mask) != 0) {
                found[found_count++] = col | (row << PACKED_ROW_SHIFT);
            }
        }
    }

    if (found_count == 0) {
        return (FlaggedPanelResult){NO_PANEL_COLUMN, last_checked_index};
    }

    /* Pick the nearest flagged panel. */
    u32 best_col = 0;
    u32 best_row = 0;
    for (u32 i = 0; i < found_count; i++) {
        u32 col = found[i] & PACKED_COLUMN_MASK;
        u32 row = found[i] >> PACKED_ROW_SHIFT;
        if (is_nearer_panel(col, row, best_col, best_row, origin_col, origin_row)) {
            best_col = col;
            best_row = row;
        }
    }

    return (FlaggedPanelResult){best_col, best_row};
}

/* battle_findNearestFlaggedPanelAhead(r0 = origin column, r1 = origin row, r3 = entry r3, r5 = object) -> r2, r3.
 * r4, r6 and r7 are restored by the original's pop, so they are not written here. */
Next battle_findNearestFlaggedPanelAhead(void) {
    FlaggedPanelResult result = find_nearest_flagged_panel_ahead(G(BattleObject, R5), R0, R1, R3);
    R2 = result.column;
    R3 = result.row_or_index;
    RETURN_TO_CALLER();
}

/* ── battle_playerAtOrPastColumn ── */
/*
 * battle_playerAtOrPastColumn: Returns the opposing player's BattleObject if the input panel column is on the
 * [r5+0x16]-selected side of the player, with r2 = the player's panel column or 0xFF.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D2E38-080D2E86
 * THUMB, bn6f asm31.s:63278). Contract: inputs r0 r1 r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_playerAtOrPastColumn_typed) */
static Next L_battle_playerAtOrPastColumn(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 080D2E38: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 080D2E3A: sub sp, sp, #0x18 */
    SP = SP - 0x18;
    /* 080D2E3C: str r0, [sp] */
    ST32(SP, r0);
    /* 080D2E3E: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 080D2E40: mov r0, #0 */
    r0 = 0;
    /* 080D2E42: str r0, [sp,#0xc] */
    ST32(SP + 0xC, r0);
    /* 080D2E44: mov r0, r10 */
    r0 = r10;
    /* 080D2E46: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 080D2E48: ldrb r0, [r5,#0xd] */
    r0 = LD8(r5 + 0xD);
    /* 080D2E4A: mov r1, #1 */
    r1 = 1;
    /* 080D2E4C: eor r0, r1 */
    r0 = r0 ^ r1;
    /* 080D2E4E: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        R0 = r0;
        SYNC_SNAP(R3, R5, R6, R7, R10) LR = (u32)0x80D2E52 | 1u;
        CALL_LEAF(battle_findPlayer, 0x80D2E52);
        SYNC_CHECK(0x80D2E52, R3, R5, R6, R7, R10);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80D2E52);
    }
    /* 080D2E52: mov r6, r0 */
    r6 = r0;
    /* 080D2E54: ldr r0, [r6,#0x34] */
    r0 = LD32(r6 + 0x34);
    /* 080D2E56: ldr r1, [r6,#0x38] */
    r1 = LD32(r6 + 0x38);
    /* 080D2E58: bl convertXYToPanelXY_800E258 */
    {
        R0 = r0;
        R1 = r1;
        R6 = r6;
        SYNC_SNAP(R5, R7, R10) LR = (u32)0x80D2E5C | 1u;
        CALL_LEAF(convertXYToPanelXY_800E258, 0x80D2E5C);
        SYNC_CHECK(0x80D2E5C, R5, R7, R10);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80D2E5C);
    }
    /* 080D2E5C: str r0, [sp,#0x10] */
    ST32(SP + 0x10, r0);
    /* 080D2E5E: str r1, [sp,#0x14] */
    ST32(SP + 0x14, r1);
    /* 080D2E60: ldr r2, [sp] */
    r2 = LD32(SP);
    /* 080D2E62: ldr r3, [sp,#0x10] */
    r3 = LD32(SP + 0x10);
    /* 080D2E64: ldrb r1, [r5,#0x16] */
    r1 = LD8(r5 + 0x16);
    /* 080D2E66: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_080D2E70;
    }
    /* 080D2E68: bne loc_80D2E70 */
    /* 080D2E6A: cmp r2, r3 */
    if ((s32)r2 >= (s32)r3) {
        goto L_080D2E76;
    }
    /* 080D2E6C: bge loc_80D2E76 */
    /* 080D2E6E: b loc_80D2E74 */
    goto L_080D2E74;
L_080D2E70:;
    /* 080D2E70: cmp r2, r3 */
    if ((s32)r2 <= (s32)r3) {
        goto L_080D2E76;
    }
    /* 080D2E72: ble loc_80D2E76 */
L_080D2E74:;
    /* 080D2E74: str r6, [sp,#0xc] */
    ST32(SP + 0xC, r6);
L_080D2E76:;
    /* 080D2E76: mov r2, #0xff */
    r2 = 0xFF;
    /* 080D2E78: ldr r7, [sp,#0xc] */
    r7 = LD32(SP + 0xC);
    /* 080D2E7A: tst r7, r7 */
    if ((r7 & r7) == 0) {
        goto L_080D2E82;
    }
    /* 080D2E7C: beq loc_80D2E82 */
    /* 080D2E7E: ldr r2, [sp,#0x10] */
    r2 = LD32(SP + 0x10);
    /* 080D2E80: ldr r3, [sp,#0x14] */
    r3 = LD32(SP + 0x14);
L_080D2E82:;
    /* 080D2E82: add sp, sp, #0x18 */
    SP = SP + 0x18;
    /* 080D2E84: pop {r6,r7,pc} */
    {
        u32 a = SP;
        r6 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_playerAtOrPastColumn_typed(u32 panel_column, u32 unused, u32 entity) {
    R0 = panel_column;
    R1 = unused;
    R5 = entity;
    u32 return_address = LR;
    run(L_battle_playerAtOrPastColumn);
    LR = return_address;
}

/*
 * battle_playerAtOrPastColumn(r0 = panel_column, r1 = unused, r5 = entity) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_playerAtOrPastColumn(void) {
    battle_playerAtOrPastColumn_typed(R0, R1, R5);
    return DONE;
}

/* ── object_freeExtraVarsChild ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_freeExtraVarsChild(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Clear the flag byte that ExtraVars+8 points to (the parent's record of this
 * child, presumably), then free the object itself. */
void free_extra_vars_child(BattleObject *object) {
    u8 *childFlag = object->ExtraBytes68;

    *childFlag = 0;
    call_object_freeMemory_object_freeExtraVarsChild(object);
}

/* object_freeExtraVarsChild(r5 = battle object) */
Next object_freeExtraVarsChild(void) {
    free_extra_vars_child(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnOnPanelLinked_80D2E94 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_OBJECT_INDEX_sub_80D2E94 = 0x72, /* type-3 object spawned here */
    SPAWNED_OBJECT_FLAG_sub_80D2E94 = 0x10   /* header flag set on the new object */
};

/* Spawn a type-3 child object on panel (panelX, panelY), linked to `parent`
 * and sharing its alliance and facing. The spawner is given the panel Y, then
 * spawnY, spawnZ and spawnParams. */
void spawn_child_object_sub_80D2E94(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damageWord, u32 extraWord) {
    SpawnedBattleObject spawned = spawn_type3(SPAWNED_OBJECT_INDEX_sub_80D2E94, panelY, spawnY, spawnZ, spawnParams);

    if (spawned.object != NULL) {

        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->DamageAndStaminaDamageCounterDisabler = damageWord;
        child->RelatedObject1Ptr = parent;
        child->ExtraWord68 = extraWord;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

        (child)->Flags |= SPAWNED_OBJECT_FLAG_sub_80D2E94;
    }
}

/* battleObject_spawnOnPanelLinked_80D2E94(r0 = panel X, r1 = panel Y, r2, r3, r4, r5 = parent object,
 * r6 = damage word, r7 = extra word) */
Next battleObject_spawnOnPanelLinked_80D2E94(void) {
    u32 parent = R5;
    spawn_child_object_sub_80D2E94(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, R7);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t3_0x73_80D2EBC ── */
/* the handlers of off_80D2ED0 (typed functions, called directly) */
void place_object_on_panel_and_start_update(BattleObject *object);
void tick_state_or_destroy_off_panel(BattleObject *object, u32 sound_param);
void free_dec_extra_counter(BattleObject *battle_object);
/* Run the handler for the object's current state. CurState is a byte index into the
 * handler table (entries are 4 bytes apart). Returns the caller's return address, which
 * the original restores from the stack after the handler returns. */
static u32 dispatch_object_state_t3_0x73_80D2EBC(Rec_dispatch_object_state_t3_0x73_80D2EBC_object *object,
                                                 u32 return_lr, u32 sound_param) {
    u32 state = object->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        place_object_on_panel_and_start_update((BattleObject *)object);
        break;
    case CUR_STATE_UPDATE:
        tick_state_or_destroy_off_panel((BattleObject *)object, sound_param);
        break;
    case CUR_STATE_DESTROY:
        free_dec_extra_counter((BattleObject *)object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf739b500) */
        break;
    }
    return return_lr;
}

/* t3_0x73_80D2EBC: 080D2EBC-080D2EDC THUMB, bn6f asm31.s:63365
 * Dispatches the battle object in r5 to the handler for its current state, then returns
 * to the original caller. */
Next t3_0x73_80D2EBC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    LR = dispatch_object_state_t3_0x73_80D2EBC(G(Rec_dispatch_object_state_t3_0x73_80D2EBC_object, R5), LR, R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_placeOnPanelAndStartUpdate_80D2EDC ── */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ObjectFlip read_object_flip(BattleObject *obj);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void tick_state_or_destroy_off_panel(BattleObject *object, u32 sound_param);
u32 set_velocity_toward_target_or_facing(BattleObject *object);

enum { HOMING_SPRITE_FLAGS = 0x80, HOMING_SPRITE_CATEGORY = 0xC, HOMING_SPRITE_INDEX = 0x2C };

/* Place a battle object on its panel, count it in the byte that its extra variable points at, aim it at its target and
 * run its first update. If the panel is not valid, the object is freed instead. */
void place_object_on_panel_and_start_update(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    if (check_current_panel(object).resultX == 0) {
        release_battle_object_memory(object);
        return;
    }
    ++*object->ExtraBytes68;
    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(object->PanelX, object->PanelY);
    object->XCoord = position.x;
    object->YCoord = position.y;
    object->ZCoord = 0;
    object->Flags |= OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(HOMING_SPRITE_FLAGS, HOMING_SPRITE_CATEGORY, HOMING_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    object->CurAnim = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
    u32 sound_param = set_velocity_toward_target_or_facing(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    tick_state_or_destroy_off_panel(object, sound_param);
}

/* battleObject_placeOnPanelAndStartUpdate_80D2EDC(r5 = battle object) */
Next battleObject_placeOnPanelAndStartUpdate_80D2EDC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    place_object_on_panel_and_start_update(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickStateOrDestroyOffPanel_80D2F3C ── */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
void tick_timer_sub_80D2F70(BattleObject *obj, u32 sound_param);
void advance_timer_phase(Rec_advance_timer_phase_obj *obj);
void dispatch_state_step_object_dispatchStateStepHandler(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* CurAction values (byte offsets into the handler table) */
enum { PANEL_SWEEP_WAIT = 0, PANEL_SWEEP_TIME = 4, PANEL_SWEEP_STEPS = 8 };

/* Runs the current action and advances the sprite. Off the field the object destroys itself. */
void tick_state_or_destroy_off_panel(BattleObject *object, u32 sound_param) {
    if (check_current_panel(object).resultX == 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    switch (object->CurAction) {
    case PANEL_SWEEP_WAIT:
        tick_timer_sub_80D2F70(object, sound_param);
        break;
    case PANEL_SWEEP_TIME:
        advance_timer_phase((Rec_advance_timer_phase_obj *)object);
        break;
    case PANEL_SWEEP_STEPS:
        dispatch_state_step_object_dispatchStateStepHandler(object);
        break;
    default: /* past the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* battleObject_tickStateOrDestroyOffPanel_80D2F3C(r5 = battle object) */
Next battleObject_tickStateOrDestroyOffPanel_80D2F3C(void) {
    tick_state_or_destroy_off_panel(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_playSfxAndAdvanceWord3CTo10_80D2F70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80D2F70(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    RISE_SPEED = 0x20000, /* 2 pixels per frame (16.16) */
    RISE_END_HEIGHT = 10, /* height in whole pixels at which the rise ends */
    /* The shared "wait" phase and action names do not apply: the object is moving, not paused. */
    PHASE_RISING = 4,       /* the rise has been set up */
    ACTION_AFTER_RISE = 4,  /* action that follows the rise */
    SFX_OBJECT_START = 0x94 /* sound effect played when the rise starts */
};

/* Per-frame rise of this object. On the first tick it sets the upward speed, starts a
 * sound effect and enters the rising phase. Every tick it moves the object up. Once the
 * height reaches RISE_END_HEIGHT it changes the action and clears the phase. */
void tick_timer_sub_80D2F70(BattleObject *obj, u32 sound_param) {
    /* First tick: set the speed, start the sound effect, and advance the phase. */
    if (obj->CurPhase == 0) {
        obj->ZVelocity = RISE_SPEED;
        call_PlaySoundEffect_sub_80D2F70(SFX_OBJECT_START, sound_param);
        obj->CurPhase = PHASE_RISING;
    }

    obj->ZCoord += obj->ZVelocity;

    /* Z16 is the whole-pixel part of the height. */
    if (obj->Z16 >= RISE_END_HEIGHT) {
        obj->CurAction = ACTION_AFTER_RISE;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battleObject_playSfxAndAdvanceWord3CTo10_80D2F70(void) {
    tick_timer_sub_80D2F70(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_count20ThenSetByte9To8_80D2FA0 ── */
/* Object timer phase: when the sub-state byte is 0, start a 0x14-frame timer and move
 * the sub-state to 4. Then count the timer down. When it reaches zero, set the phase to 8
 * and clear the sub-state. Returns the new timer value, or 0 when it has just expired.
 * The adapter derives the flags from the pre-decrement timer value. */
#define TIMER_START     0x14
#define SUBSTATE_TIMING 4
#define PHASE_EXPIRED   8

void advance_timer_phase(Rec_advance_timer_phase_obj *obj) {
    if (obj->unk_0A_u8 == 0) {
        obj->unk_20 = TIMER_START;
        obj->unk_0A_u8 = SUBSTATE_TIMING;
    }

    /* 32-bit subtraction, as the original sub on a zero-extended halfword */
    u32 remaining = obj->unk_20 - 1;
    obj->unk_20 = remaining;
    if (remaining != 0) {
        return;
    }

    obj->unk_09 = PHASE_EXPIRED;
    obj->unk_0A = 0;
}

Next battleObject_count20ThenSetByte9To8_80D2FA0(void) {
    advance_timer_phase(G(Rec_advance_timer_phase_obj, R5));
    /* old timer value = R0 + 1 (mod 2^32); the expired path returns 0, so old = 1 */
    RETURN_TO_CALLER();
}

/* ── object_dispatchStateStepHandler ── */
void set_object_state(BattleObject *object);
void play_sfx_on_frame_flag(BattleObject *object);
StepFlags_object_stepMoveToTargetPanelThenDim step_move_to_target_panel_then_dim(BattleObject *obj);

/* The object's current step is stored as a byte offset into the handler table. */
enum { STEP_SET_STATE = 0, STEP_PLAY_SFX = 4, STEP_MOVE_TO_TARGET = 8 };

/* Run the handler for the object's current step. */
void dispatch_state_step_object_dispatchStateStepHandler(BattleObject *object) {
    switch (object->CurPhase) {
    case STEP_SET_STATE:
        set_object_state(object);
        break;
    case STEP_PLAY_SFX:
        play_sfx_on_frame_flag(object);
        break;
    case STEP_MOVE_TO_TARGET:
        step_move_to_target_panel_then_dim(object);
        break;
    default:
        break; /* no handler in the table for other values */
    }
}

/* object_dispatchStateStepHandler(r5 = battle object) */
Next object_dispatchStateStepHandler(void) {
    dispatch_state_step_object_dispatchStateStepHandler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setByte10To1AndHalfATo4_80D2FE0 ── */
/* Switches the object to animation 1 and moves it to the teardown phase, with the
 * phase marked as not yet initialized. */
void set_object_state(BattleObject *object) {
    object->CurAnim = 1;
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

Next object_setByte10To1AndHalfATo4_80D2FE0(void) {
    set_object_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_playSfxOnFrameFlag_80D2FEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 attr_flags;
    u32 anim_index;
} call_sprite_getFrameParameters_result;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result
call_sprite_getFrameParameters_battleObject_playSfxOnFrameFlag_80D2FEC(ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result){result.attr_flags, result.anim_index};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_playSfxOnFrameFlag_80D2FEC(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Frame-flag bit that requests the sound effect, and the sound effect it plays. */
#define FRAME_SFX_TRIGGER_FLAG 0x80u
#define FRAME_SFX_SOUND_ID     0xB3u
/* Value stored to the object's SFX timer field after the sound plays. */
#define FRAME_SFX_TIMER_VALUE 8u

/* If the current animation frame has the SFX trigger flag set, play the frame sound effect and start
 * the object's SFX timer. */
void play_sfx_on_frame_flag(BattleObject *object) {
    call_sprite_getFrameParameters_result frame =
        call_sprite_getFrameParameters_battleObject_playSfxOnFrameFlag_80D2FEC((ObjectHeader *)object);

    if ((frame.attr_flags & FRAME_SFX_TRIGGER_FLAG) == 0) {
        /* Flag clear: nothing to do. The flags come from the TST. */
        return;
    }

    /* Flag set: play the sound, then arm the timer. The flags come from the MOV of 8. */
    call_PlaySoundEffect_battleObject_playSfxOnFrameFlag_80D2FEC(FRAME_SFX_SOUND_ID, frame.anim_index);
    object->CurPhaseAndPhaseInitialized = FRAME_SFX_TIMER_VALUE;
}

Next battleObject_playSfxOnFrameFlag_80D2FEC(void) {
    play_sfx_on_frame_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_stepMoveToTargetPanelThenDim ── */
/* object_stepMoveToTargetPanelThenDim: 080D3004-080D3048 THUMB, bn6f asm31.s:63568. Advances the
 * object by its velocity, snaps it to panels, and once it stands on its target panel spawns a dimming
 * collision region and moves on to its next state. */

ObjectPanelUpdate update_object_panels(BattleObject *obj);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

enum {
    DIMMING_REGION_SETUP = 0x00080000,         /* fourth spawn argument of the dimming region */
    DIMMING_REGION_PACKED_PARAMS = 0x04050501, /* fifth spawn argument: packed parameter bytes */
    DIMMING_REGION_LAST_ARG = 3,               /* eighth spawn argument of the dimming region */
    STATE_AFTER_DIMMING_REGION = 8             /* object state once the region has been spawned */
};

static StepFlags_object_stepMoveToTargetPanelThenDim compare_result(u32 left, u32 right) {
    StepFlags_object_stepMoveToTargetPanelThenDim out;
    out.cmpLeft = left;
    out.cmpRight = right;
    return out;
}

StepFlags_object_stepMoveToTargetPanelThenDim step_move_to_target_panel_then_dim(BattleObject *obj) {
    /* Advance the position by the velocity. */
    obj->XCoord += obj->XVelocity;
    obj->YCoord += obj->YVelocity;

    /* Snap the object onto the panels under its new position. */
    update_object_panels(obj);

    /* Stop unless the object is on its target panel (column in ExtraWord60, row in ExtraWord64). */
    u32 col = obj->PanelX;
    u32 targetCol = obj->ExtraWord60;
    if (col != targetCol) {
        return compare_result(col, targetCol);
    }

    u32 row = obj->PanelY;
    u32 targetRow = obj->ExtraWord64;
    if (row != targetRow) {
        return compare_result(row, targetRow);
    }

    /* On the target panel: spawn the dimming collision region, then advance the state. */
    spawn_dimming_region(obj->PanelX, obj->PanelY, 0, DIMMING_REGION_SETUP, DIMMING_REGION_PACKED_PARAMS, obj,
                         obj->DamageAndStaminaDamageCounterDisabler, DIMMING_REGION_LAST_ARG);
    obj->CurStateActionPhaseAndPhaseInitialized = STATE_AFTER_DIMMING_REGION;

    return compare_result(STATE_AFTER_DIMMING_REGION, 0);
}

Next object_stepMoveToTargetPanelThenDim(void) {
    step_move_to_target_panel_then_dim(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeDecExtraCounter ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_freeDecExtraCounter(BattleObject *obj) {
    release_battle_object_memory(obj);
}

void free_dec_extra_counter(BattleObject *battle_object) {
    Rec_free_dec_extra_counter_counter_addr *counter =
        (Rec_free_dec_extra_counter_counter_addr *)battle_object->ExtraBytes68;
    counter->unk_00_u8 = counter->unk_00 - 1; /* word read, only the low byte is stored */
    call_object_freeMemory_object_freeDecExtraCounter(battle_object);
}

/* object_freeDecExtraCounter(r5 = battle object) */
Next object_freeDecExtraCounter(void) {
    free_dec_extra_counter(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setVelocityTowardTargetOrFacing ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
AngleResult calc_angle(u32 first, u32 second);
PolarVector polar_vector(u32 angleIndex, u32 scale);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_setVelocityTowardTargetOrFacing(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Velocity used for both moving toward a target and moving along the facing direction.
 * Fixed-point speed: 0x100000 is the unit step. */
#define VELOCITY_SPEED 0x100000u

/* ExtraVars[0] holds the target panel X; 0xFF means there is no target. */
#define NO_TARGET_PANEL 0xFFu

/* Point the battle object's velocity at its target panel, or along its facing
 * direction when it has no target. Writes XVelocity and YVelocity.
 * Returns the leftover value callers can see: the screen Y origin of the panels
 * when there is no target, else the unshifted sine product of the velocity. */
u32 set_velocity_toward_target_or_facing(BattleObject *object) {
    PanelPos_object_getCoordinatesForPanels start = panel_to_screen_coords(object->PanelX, object->PanelY);

    u32 targetColumn = object->ExtraWord60;
    u32 xVelocity;
    u32 yVelocity;
    u32 leftover;

    if (targetColumn == NO_TARGET_PANEL) {
        /* No target: move straight along the facing direction. */
        u32 facing = call_object_getFrontDirection_battle_setVelocityTowardTargetOrFacing(object);
        xVelocity = facing * VELOCITY_SPEED;
        yVelocity = 0;
        leftover = start.y - start.yOffset;
    } else {
        /* Target set: move along the angle from our panel to the target panel. */
        u32 targetRow = object->ExtraWord64;
        PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(targetColumn, targetRow);
        u32 deltaY = target.y - start.y;
        u32 deltaX = target.x - start.x;
        u32 angle = calc_angle(deltaY, deltaX).angle;
        PolarVector velocity = polar_vector(angle, VELOCITY_SPEED);
        xVelocity = velocity.cosOut;
        yVelocity = velocity.negSinOut;
        leftover = velocity.negSinProduct;
    }

    object->XVelocity = xVelocity;
    object->YVelocity = yVelocity;
    return leftover;
}

/* battle_setVelocityTowardTargetOrFacing(r5 = battle object) -> r2 */
Next battle_setVelocityTowardTargetOrFacing(void) {
    R2 = set_velocity_toward_target_or_facing(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnType115 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* object_spawnType115: 080D30A4-080D30D0 THUMB, bn6f asm31.s:63669
 *
 * Spawns a type-3 object with index 0x73 and, if the spawn succeeded, initialises
 * it from the caller's arguments. The alliance and direction-flip flags are copied
 * from the template object. Returns the new object's address, or 0. */

enum { SPAWNED_OBJECT_INDEX_object_spawnType115 = 0x73 };

u32 spawn_panel_object_object_spawnType115(u32 panel_x, u32 panel_y, u32 extra0, u32 extra1, u32 spawn_params,
                                           const BattleObject *template_obj, u32 damage, u32 extra2) {
    /* The spawn call gets the caller's arguments from the second one on. */
    SpawnedBattleObject spawned =
        spawn_type3(SPAWNED_OBJECT_INDEX_object_spawnType115, panel_y, extra0, extra1, spawn_params);

    if (spawned.object == NULL) {
        return (uintptr_t)spawned.object; /* spawn failed: nothing to initialise */
    }

    BattleObject *obj = spawned.object;
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    obj->ExtraWord60 = extra0;
    obj->ExtraWord64 = extra1;
    obj->DamageAndStaminaDamageCounterDisabler = damage;
    /* Copy the alliance and direction-flip halfword from the template object. */
    obj->AllianceAndDirectionFlip = template_obj->AllianceAndDirectionFlip;
    obj->ExtraWord68 = extra2;

    return (uintptr_t)spawned.object;
}

Next object_spawnType115(void) {
    u32 template_address = R5;
    R0 = spawn_panel_object_object_spawnType115(R0, R1, R2, R3, R4, G(BattleObject, template_address), R6, R7);
    R5 = template_address;
    RETURN_TO_CALLER();
}
