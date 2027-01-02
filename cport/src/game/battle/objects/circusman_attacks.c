/*
 * battle/objects/circusman_attacks.c
 * Attack objects of CircusMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x5d_80D00A0 ── */
/* the handlers of off_80D00B8 (typed functions, called directly) */
void object_initLoadSprite_body(BattleObject *obj);
void object_stateStep_run(u32 handlerArg, BattleObject *object);
u32 destroy_battle_object(BattleObject *object);
/* Object sprite update for a paused object; typed function of object_updateSpritePaused. */
void update_paused_object_sprite(BattleObject *obj_addr);

/*
 * Battle object "t3" step routine (0x080D00A0).
 *
 * Dispatches to the per-state handler selected by the battle object's
 * CurState byte -- the state value is used directly as a byte offset into
 * the handler table at off_80D00B8 (object_initLoadSprite /
 * object_stateStep / battle_destroyObject_80D01BC) -- and then always runs
 * object_updateSpritePaused on the object before returning.
 *
 * The state handler may update the object pointer; that updated pointer is
 * what the sprite update sees and what our caller receives.
 */

/* Typed body: run the object's state handler, then update its sprite. */
static u32 t3_state_step_and_sprite_update(BattleObject *object) {
    u32 state = object->CurState;
    /* State handler jump table, indexed by the state byte */

    BattleObject *updated_object_addr;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        object_initLoadSprite_body(object);
        updated_object_addr = object;
        break;
    case CUR_STATE_UPDATE:
        object_stateStep_run(0, object);
        updated_object_addr = object;
        break;
    case CUR_STATE_DESTROY:
        updated_object_addr = (BattleObject *)(destroy_battle_object(object));
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf73eb500) */
        updated_object_addr = object;
        break;
    }

    /* the original falls straight through into this call */
    update_paused_object_sprite(updated_object_addr);
    return (uintptr_t)updated_object_addr;
}

/* t3_0x5d_80D00A0(r5 = battle object) -> r5 */
Next t3_0x5d_80D00A0(void) {
    R5 = t3_state_step_and_sprite_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initLoadSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_initLoadSprite(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_object_initLoadSprite(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initLoadSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_object_initLoadSprite(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_object_initLoadSprite(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_object_initLoadSprite(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_object_initLoadSprite(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* Which sprite a freshly initialized object loads. */
enum {
    OBJECT_SPRITE_LOAD_FLAGS_object_initLoadSprite = 0x80,
    OBJECT_SPRITE_CATEGORY_object_initLoadSprite = 8,
    OBJECT_SPRITE_INDEX_object_initLoadSprite = 0x0E
};

/* Initialize a battle object's sprite: position, graphics, animation, palette, flip, and state. */
void object_initLoadSprite_body(BattleObject *obj) {
    /* Compute screen coordinates from the object's tile panels */
    call_object_setCoordinatesFromPanels_object_initLoadSprite(obj);

    /* Clear the 16-bit sub-pixel Z offset */
    obj->Z16 = 0;

    /* Load the sprite graphics */
    call_sprite_load_object_initLoadSprite(OBJECT_SPRITE_LOAD_FLAGS_object_initLoadSprite,
                                           OBJECT_SPRITE_CATEGORY_object_initLoadSprite,
                                           OBJECT_SPRITE_INDEX_object_initLoadSprite, (ObjectHeader *)obj);

    /* Enable shadow rendering for this sprite */
    call_sprite_hasShadow((ObjectHeader *)obj);

    /* Make the object visible */
    u32 flags = obj->Flags;
    flags |= OBJECT_FLAG_VISIBLE;
    obj->Flags = flags;

    /* Look up the default animation ID from a per-Param2 table */
    u32 param2 = obj->Param2;
    u32 animId = word_80D0130[param2];
    obj->CurAnim = animId;
    obj->CurAnimCopy = animId;

    /* Apply the animation to the sprite */
    call_sprite_setAnimation_object_initLoadSprite(animId, (ObjectHeader *)obj);

    /* Load animation frame data for the current sprite */
    call_sprite_loadAnimationData_object_initLoadSprite((ObjectHeader *)obj);

    /* Set palette index 0 */
    call_sprite_setPalette_object_initLoadSprite(0, (ObjectHeader *)obj);

    /* Read the object's flip state and apply it to the sprite */
    u32 flip = call_object_getFlip_object_initLoadSprite(obj);
    call_sprite_setFlip_object_initLoadSprite(flip, (uintptr_t)obj);

    /* Reset Param3 */
    obj->Param3 = 0;

    /* If Param2 is 0 (idle animation), nudge Y and Z down by one unit */
    if (obj->Param2 == 0) {
        s32 y = obj->YCoord;
        s32 z = obj->ZCoord;
        obj->YCoord = y - 1;
        obj->ZCoord = z - 1;
    }

    /* Transition the object to the update state */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* object_initLoadSprite(r5 = battle object) -> r5 (unchanged) */
Next object_initLoadSprite(void) {
    object_initLoadSprite_body(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_stateStep ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void timed_hit_update(BattleObject *obj, u32 sound_param);

/* object_stateStep: advance one battle object's state machine by one step.
 *
 * If the battle-over check returns nonzero, or the object's related partner is
 * not performing the gating action, the object is put into the destroy state.
 * Otherwise, unless time is currently stopped, the object's own current action
 * selects its handler. The caller's extra argument is forwarded to that
 * handler. */

enum {
    PARTNER_ACTION_GATE = 0xA, /* partner action that lets the object keep running */
    STEP_TIMED_HIT_CHECK = 0   /* action (handler table byte offset): timed hit check */
};

/* Move the object to the destroy state (state/action/phase word). */
static void destroy_object(BattleObject *object) {
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

void object_stateStep_run(u32 handlerArg, BattleObject *object) {
    /* The battle-over check returned nonzero: tear the object down. */
    if (check_battle_over().result != 0) {
        destroy_object(object);
        return;
    }

    /* Partner not in the gating action: tear the object down. */
    if (object->RelatedObject1Ptr->CurAction != PARTNER_ACTION_GATE) {
        destroy_object(object);
        return;
    }

    /* Time is stopped: hold this object's step (no destroy, no handler call). */
    if (battle_time_stop_flag() != 0) {
        return;
    }

    /* Run this object's own action handler. */
    switch (object->CurAction) {
    case STEP_TIMED_HIT_CHECK:
        timed_hit_update(object, handlerArg);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

Next object_stateStep(void) {
    BattleObject *object = G(BattleObject, R5);
    object_stateStep_run(R2, object);
    R5 = (u32)(uintptr_t)object;
    RETURN_TO_CALLER();
}

/* ── battle_timedHitCheckUpdate ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void spawn_self_panel_region(BattleObject *obj);

enum {
    TICK_SPAWN_HIT_CHECK = 15, /* countdown value at which the panel collision region is spawned */
    TICK_PLAY_HIT_SOUND = 10,  /* countdown value at which the hit sound plays */
    TIMED_HIT_SOUND = 0x180    /* sound effect of the timed hit */
};

/* Timed hit: drives a battle object through a countdown sequence,
 * spawning a panel collision check at 15 ticks and playing a sound at 10,
 * then self-destructing at 0. */

void timed_hit_update(BattleObject *obj, u32 sound_param) {
    /* First tick: enter the waiting phase and start the countdown */
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
        return;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == TICK_SPAWN_HIT_CHECK) {
        /* spawn a collision region and check for a panel match */
        if (obj->Param2 == 0) {
            spawn_self_panel_region(obj);

            BattleObject *owner = obj->ExtraObject64;
            if (owner->PanelX == obj->PanelX) {
                obj->Param3 = 1;
            }
        }
    } else if (timer == TICK_PLAY_HIT_SOUND) {
        if (obj->Param2 == 0) {
            play_sound_effect(TIMED_HIT_SOUND, sound_param);
        }
    } else if (timer <= 0) {
        /* countdown expired (0 or wrapped negative): destroy self */
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* Per-frame handler of the timed hit-check object. */
Next battle_timedHitCheckUpdate(void) {
    BattleObject *object = G(BattleObject, R5);
    timed_hit_update(object, R2);
    R5 = (u32)(uintptr_t)object;
    RETURN_TO_CALLER();
}

/* ── battle_destroyObject_80D01BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void battle_clearExtraVarsOwnerRef_typed(BattleObject *object);
/* generated wrapper: battle_clearExtraVarsOwnerRef calls its typed function battle_clearExtraVarsOwnerRef_typed directly (C values, no guest registers) */
static inline void call_battle_clearExtraVarsOwnerRef(BattleObject *object) {
    battle_clearExtraVarsOwnerRef_typed(object);
}

/* object_genericDestroy: releases the panel tile reserves, collision data and memory of the object */
void destroy_battle_object_object_genericDestroy(BattleObject *battleObject);

/* Tear down a battle object: clear its owner back-reference in the extra-vars
 * list, then release the object itself. Returns the object pointer,
 * which both callees leave unchanged. */
u32 destroy_battle_object(BattleObject *object) {
    call_battle_clearExtraVarsOwnerRef(object);
    destroy_battle_object_object_genericDestroy(object);
    return (uintptr_t)object;
}

/* battle_destroyObject_80D01BC: the object pointer is passed in R5 and returned in R5 */
Next battle_destroyObject_80D01BC(void) {
    R5 = destroy_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnElemWithParent ── */
/* Spawns an element object (type-3 object 0x5D) and links it to a parent object. */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    ELEM_OBJECT_INDEX = 0x5D,   /* index of the element object among the type-3 objects */
    OBJECT_FLAG_PARENTED = 0x10 /* header flag bit set when spawned with a parent */
};

/* Returns OBJECT_FLAG_PARENTED if the object was spawned, else panelX unchanged.
 * childSlot receives the new object; extraValue is kept in its second extra word. */
u32 spawn_elem_with_parent(u32 panelX, u32 panelY, u32 element, u32 extraValue, u32 params, BattleObject *parent,
                           u32 damage, u32 *childSlot) {
    SpawnedBattleObject spawned = spawn_type3(ELEM_OBJECT_INDEX, panelY, element, extraValue, params);
    if (spawned.object == NULL) {
        return panelX; /* no free slot: nothing to link */
    }

    BattleObject *obj = spawned.object;
    obj->PanelX = panelX;
    obj->PanelY = panelY;
    obj->Element = element;
    obj->RelatedObject1Ptr = parent;
    obj->DamageAndStaminaDamageCounterDisabler = damage;
    obj->ExtraWord60 = (uintptr_t)childSlot;
    *childSlot = (uintptr_t)obj;

    /* inherit alliance and direction flip from the parent */
    obj->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    obj->ExtraWord64 = extraValue;

    obj->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP; /* header flag bit set when spawned with a parent */

    return OBJECT_FLAG_PARENTED;
}

Next object_spawnElemWithParent(void) {
    u32 extraValue = R3;
    u32 parent = R5;
    spawn_elem_with_parent(R0, R1, R2, extraValue, R4, G(BattleObject, parent), R6, G(u32, R7));
    R3 = extraValue;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_clearExtraVarsOwnerRef ── */
/* Clear the object's extra-vars back-pointer.
 * ExtraVars points at a slot whose first word is the owner: if it still
 * points back to this object, blank the slot so it is no longer owned. */
void battle_clearExtraVarsOwnerRef_typed(BattleObject *object) {
    BattleObject **owner_slot = (BattleObject **)object->ExtraWords60;
    if (*owner_slot == object) {
        *owner_slot = NULL;
    }
}

/* battle_clearExtraVarsOwnerRef(r5 = object) */
Next battle_clearExtraVarsOwnerRef(void) {
    battle_clearExtraVarsOwnerRef_typed(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnSelfPanelCollisionRegion ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* Fixed values the game passes for a self-panel collision region. */
enum {
    SELF_REGION_SPAWN_PARAM = 0x10u << 16, /* 0x10 in the high halfword */
    SELF_REGION_DESCRIPTOR = 0x4050604,
    SELF_REGION_SIZE = 3,
};

/* Spawns this battle object's collision region over its own panel, using the
 * object's element. The object also serves as the region's template. */
void spawn_self_panel_region(BattleObject *obj) {
    spawn_collision_region_impl(obj->PanelX, obj->PanelY, obj->Element, SELF_REGION_SPAWN_PARAM, SELF_REGION_DESCRIPTOR,
                                obj, obj->DamageAndStaminaDamageCounterDisabler, SELF_REGION_SIZE);
}

/* battle_spawnSelfPanelCollisionRegion(r5 = battle object) */
Next battle_spawnSelfPanelCollisionRegion(void) {
    spawn_self_panel_region(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawn_facingOffsetEffect ── */
/*
 * spawn_facingOffsetEffect: Spawns an effect object (type 0x12 or 0x13 from table at 0x80D0264, selected by r0)
 * at the caller's battle-object position offset 0x140000 in the front-facing direction and +/-0x180000
 * vertically depending on [r5+5].
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D0230-080D0268
 * THUMB, bn6f asm31.s:56739). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is spawn_facingOffsetEffect_typed) */
static Next L_spawn_facingOffsetEffect(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR;
    /* 080D0230: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080D0232: mov r6, r0 */
    r6 = r0;
    /* 080D0234: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6) LR = (u32)0x80D0238 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80D0238, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D0238);
    }
    /* 080D0238: mov r1, #0x14 */
    r1 = 0x14;
    /* 080D023A: lsl r1, r1, #0x10 */
    r1 = (r1 << 16);
    /* 080D023C: mul r0, r1 */
    r0 = r0 * r1;
    /* 080D023E: ldr r1, [r5,#0x34] */
    r1 = LD32(r5 + 0x34);
    /* 080D0240: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080D0242: ldr r2, [r5,#0x38] */
    r2 = LD32(r5 + 0x38);
    /* 080D0244: mov r3, #0x18 */
    r3 = 0x18;
    /* 080D0246: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080D0248: ldrb r0, [r5,#5] */
    r0 = LD8(r5 + 5);
    /* 080D024A: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080D0250;
    }
    /* 080D024C: bne loc_80D0250 */
    /* 080D024E: neg r3, r3 */
    r3 = 0 - r3;
L_080D0250:;
    /* 080D0250: add r2, r2, r3 */
    r2 = r2 + r3;
    /* 080D0252: ldr r3, [r5,#0x3c] */
    r3 = LD32(r5 + 0x3C);
    /* 080D0254: ldr r4, off_80D0260 // =dword_80D0264 */
    r4 = A_dword_80D0264;
    /* 080D0256: ldrb r4, [r4,r6] */
    r4 = LD8(r4 + r6);
    /* 080D0258: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5) LR = (u32)0x80D025C | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x80D025C);
        SYNC_CHECK(0x80D025C, R5);
        lr = LR;
        RET_ASSERT(0x80D025C);
    }
    /* 080D025C: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void spawn_facingOffsetEffect_typed(u32 effect_selector, u32 battle_object_ptr) {
    R0 = effect_selector;
    R5 = battle_object_ptr;
    u32 return_address = LR;
    run(L_spawn_facingOffsetEffect);
    LR = return_address;
}

/*
 * spawn_facingOffsetEffect(r0 = effect_selector, r5 = battle_object_ptr) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next spawn_facingOffsetEffect(void) {
    spawn_facingOffsetEffect_typed(R0, R5);
    return DONE;
}

/* ── t3_0x5e_80D0268 ── */
/* Jump-table dispatch of the per-state handler for a battle object, followed by
 * a paused sprite update of that object. */

u32 battleObject_initializeFromStateUpdate(BattleObject *obj);
void object_stepDependentOnParent_step(BattleObject *objPtr, u32 soundArg);
u32 destroy_object_with_panel_release(BattleObject *objectAddr, BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Returns the object reference the handler leaves behind. */
static u32 state_update_and_sprite(BattleObject *obj, u32 object_ref, u32 sound_arg, bool carry, bool overflow) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        object_ref = battleObject_initializeFromStateUpdate(obj);
        break;
    case CUR_STATE_UPDATE:
        object_stepDependentOnParent_step(obj, sound_arg);
        break;
    case CUR_STATE_DESTROY:
        object_ref = destroy_object_with_panel_release(obj, obj);
        break;
    default: /* no handler past the end of the table */
        break;
    }

    /* The sprite update's own results are not used here. */
    step_paused_sprite(obj);

    return object_ref;
}

/* t3_0x5e_80D0268: r2, r5, r10, lr -> r5, r8, r9, r10, r11, r12 */
Next t3_0x5e_80D0268(void) {
    u32 object = R5;
    R5 = state_update_and_sprite(G(BattleObject, object), object, R2, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_initializeFromStateUpdate_80D028C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initializeFromStateUpdate_80D028C(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_battleObject_initializeFromStateUpdate_80D028C(u32 flags2, u32 category, u32 index,
                                                                                   ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initializeFromStateUpdate_80D028C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initializeFromStateUpdate_80D028C(u32 animationIndex,
                                                                                           ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_initializeFromStateUpdate_80D028C(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_initializeFromStateUpdate_80D028C(u32 palette,
                                                                                         ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_initializeFromStateUpdate_80D028C(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battleObject_initializeFromStateUpdate_80D028C(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_battleObject_initializeFromStateUpdate_80D028C(u32 panel_x, u32 panel_y,
                                                                                           ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initializeFromStateUpdate_80D028C = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initializeFromStateUpdate_80D028C = 8,
    OBJECT_SPRITE_INDEX_battleObject_initializeFromStateUpdate_80D028C = 0xE,
    STATE_UPDATE_START_ANIMATION = 0x3E,
    STATE_UPDATE_PALETTE = 0
};

/* Bring a battle object up from its stored state: place it on the ground,
 * load its sprite resources, set its current animation, apply palette and
 * flip from its facing, re-reserve the panel it stands on, and switch it to
 * the "update" state. Returns the object pointer unchanged. */
u32 battleObject_initializeFromStateUpdate(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_battleObject_initializeFromStateUpdate_80D028C(obj);

    obj->ZCoord = 0;

    call_sprite_load_battleObject_initializeFromStateUpdate_80D028C(
        OBJECT_SPRITE_LOAD_FLAGS_battleObject_initializeFromStateUpdate_80D028C,
        OBJECT_SPRITE_CATEGORY_battleObject_initializeFromStateUpdate_80D028C,
        OBJECT_SPRITE_INDEX_battleObject_initializeFromStateUpdate_80D028C, (ObjectHeader *)obj);
    call_sprite_noShadow_battleObject_initializeFromStateUpdate_80D028C((ObjectHeader *)obj);

    /* Make the object visible */
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    /* Select the starting animation and load its frame data */
    obj->CurAnim = STATE_UPDATE_START_ANIMATION;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_STATE_UPDATE;
    call_sprite_setAnimation_battleObject_initializeFromStateUpdate_80D028C(STATE_UPDATE_START_ANIMATION,
                                                                            (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battleObject_initializeFromStateUpdate_80D028C((ObjectHeader *)obj);

    call_sprite_setPalette_battleObject_initializeFromStateUpdate_80D028C(STATE_UPDATE_PALETTE, (ObjectHeader *)obj);
    call_sprite_setFlip_battleObject_initializeFromStateUpdate_80D028C(
        call_object_getFlip_battleObject_initializeFromStateUpdate_80D028C(obj), (uintptr_t)obj);

    call_object_reservePanel_battleObject_initializeFromStateUpdate_80D028C(obj->PanelX, obj->PanelY,
                                                                            (ObjectHeader *)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)obj;
}

/* battleObject_initializeFromStateUpdate_80D028C(r5 = object) -> r5 */
Next battleObject_initializeFromStateUpdate_80D028C(void) {
    R5 = battleObject_initializeFromStateUpdate(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_stepDependentOnParent ── */
/* Prototypes of the callees. */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void obj_wait_then_set_action(BattleObject *obj, u32 sound_arg);
void battle_objectDestroyAfterTimer_impl(BattleObject *obj);

/* The object's own step routines, as byte offsets into the jump table off_80D0308
 * (selected by the object's current action). */
enum { STEP_WAIT_THEN_SET_ACTION = 0, STEP_DESTROY_AFTER_TIMER = 4 };

/* object_stepDependentOnParent — step for a battle object that follows a related
 * object ("parent"):
 *   - If the battle check returns nonzero, or the parent's current action is no
 *     longer 0xB, switch this object to the destroy state.
 *   - Otherwise, while time is stopped, do nothing and keep waiting.
 *   - Otherwise run the object's own step routine for its current action.
 */

/* Switch the object into the destroy state. */
static void dep_obj_start_destroy(BattleObject *objPtr) {
    objPtr->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Run the step routine for the object's current action. */
static void dispatch_parent_action(BattleObject *objPtr, u32 soundArg) {
    switch (objPtr->CurAction) {
    case STEP_WAIT_THEN_SET_ACTION:
        obj_wait_then_set_action(objPtr, soundArg);
        break;
    case STEP_DESTROY_AFTER_TIMER:
        battle_objectDestroyAfterTimer_impl(objPtr);
        break;
    default: /* past the two-entry table: out of domain */
        break;
    }
}

void object_stepDependentOnParent_step(BattleObject *objPtr, u32 soundArg) {
    if (check_battle_over().result != 0) {
        dep_obj_start_destroy(objPtr);
        return;
    }

    /* The parent has left the action this object depends on: nothing to wait for. */
    BattleObject *related = objPtr->RelatedObject1Ptr;
    if (related->CurAction != CUR_ACTION_FOLLOW_OWNER) {
        dep_obj_start_destroy(objPtr);
        return;
    }

    /* Keep waiting while time is stopped. */
    if (battle_time_stop_flag() != 0) {
        return;
    }

    dispatch_parent_action(objPtr, soundArg);
}

/* inputs: r2 r5 r10 lr / outputs: r5 r8 r9 r10 r11 r12 */
Next object_stepDependentOnParent(void) {
    object_stepDependentOnParent_step(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objWaitThenSetAction4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_objWaitThenSetAction4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Sound effect played when the wait starts. The ID has no game name yet. */
enum { WAIT_START_SOUND_EFFECT = 0x146 };

/* Battle object helper: the object waits a short time, then performs action 4.
 *
 * First call (CurPhase == 0): mark the wait as started, play the wait-start
 * sound effect, and set the wait timer.
 * Later calls: count the timer down. While it is still positive, keep waiting.
 * Once it drops to zero or below, set CurAction to 4 and clear the phase.
 */
void obj_wait_then_set_action(BattleObject *obj, u32 sound_arg) {
    if (obj->CurPhase == 0) {
        /* First run: begin the wait. */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        call_PlaySoundEffect_battle_objWaitThenSetAction4(WAIT_START_SOUND_EFFECT, sound_arg);
        obj->Timer = BATTLE_OBJECT_TIMER_WAIT_BEFORE_ACTION;
    } else {
        /* Waiting: count the timer down and act when it expires. */
        s32 frames_left = obj->Timer - 1;
        obj->Timer = frames_left;
        if (frames_left <= 0) {
            obj->CurAction = CUR_ACTION_WAIT_ANIM;
            obj->CurPhaseAndPhaseInitialized = 0;
        }
    }
}

/* battle_objWaitThenSetAction4(pass-through argument, battle object) -> nothing
 * Flag outputs are clobbers here; callers never branch on them. */
Next battle_objWaitThenSetAction4(void) {
    obj_wait_then_set_action(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectDestroyAfterTimer ── */
/* Battle object "destroy after timer" update (obj = the battle object).
 *
 * On the first run (CurPhase == 0) the object enters the wait phase and arms its
 * timer with Param1 minus a short lead-in. Every run then decrements the
 * timer; when it reaches zero (or was already zero, wrapping to -1) the
 * object's state is switched to CUR_STATE_DESTROY. */
enum { DESTROY_TIMER_LEAD_IN = 0xA };

void battle_objectDestroyAfterTimer_impl(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* First entry: mark the phase as started and arm the timer. */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->Timer = obj->Param1 - DESTROY_TIMER_LEAD_IN;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer <= 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

Next battle_objectDestroyAfterTimer(void) {
    battle_objectDestroyAfterTimer_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_destroyObjectReleasePanel_80D035C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void destroy_battle_object_object_genericDestroy(BattleObject *battleObject);

/* Destroy a battle object, first giving back the panel area it reserved.
 * objectAddr is the object's guest address, object the same object read
 * through the pointer. Returns the object's address unchanged. */
u32 destroy_object_with_panel_release(BattleObject *objectAddr, BattleObject *object) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;

    call_object_removePanelReserve(panelX, panelY, (uintptr_t)objectAddr);
    destroy_battle_object_object_genericDestroy(objectAddr);
    return (uintptr_t)objectAddr;
}

/* battle_destroyObjectReleasePanel_80D035C(r5 = object) -> r5 */
Next battle_destroyObjectReleasePanel_80D035C(void) {
    R5 = destroy_object_with_panel_release(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnType5ELinkedToObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_SPAWN_INDEX_spawnType5ELinkedToObject = 0x5E, /* type-3 object index of the linked object */
    LINKED_OBJECT_FLAG = 0x10                                   /* header flag set on the linked object */
};

/* Spawn the linked type-3 object on the given panel, linked to `owner` and
 * facing the same way on the same side. panelY, element, spawnZ and spawnParams
 * are also forwarded to the spawner unchanged.
 * Returns the set flag, the owner's alliance and flip, and the owner; when no
 * object slot is free, the first two are panelX and element instead. */
LinkedSpawnResult_spawnType5ELinkedToObject spawn_type_5e_linked(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                                 u32 spawnParams, BattleObject *owner) {
    SpawnedBattleObject spawned =
        spawn_type3(LINKED_OBJECT_SPAWN_INDEX_spawnType5ELinkedToObject, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) { /* no free object slot */
        return (LinkedSpawnResult_spawnType5ELinkedToObject){panelX, element, (uintptr_t)owner};
    }

    /* SpawnedBattleObject declares the new object's address as a u32, not as a BattleObject pointer */
    BattleObject *object = spawned.object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = owner;

    u32 allianceAndFlip = owner->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return (LinkedSpawnResult_spawnType5ELinkedToObject){LINKED_OBJECT_FLAG, allianceAndFlip, (uintptr_t)owner};
}

Next spawnType5ELinkedToObject(void) {
    LinkedSpawnResult_spawnType5ELinkedToObject result = spawn_type_5e_linked(R0, R1, R2, R3, R4, G(BattleObject, R5));
    R5 = result.owner;
    RETURN_TO_CALLER();
}

/* ── t3_0x5f_80D0394 ── */
void step_paused_sprite(BattleObject *obj);
void init_spawned_object(BattleObject *obj);
void update_collision_and_destroy(BattleObject *obj);
u32 destroy_object_sub_80D04D2(BattleObject *object);

/* Battle-object t3 per-frame state update.
 * Runs the handler for the object's current state, then steps the object's
 * sprite while its logic is paused. */
static void t3_state_machine_update(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_spawned_object(obj);
        break;
    case CUR_STATE_UPDATE:
        update_collision_and_destroy(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_sub_80D04D2(obj);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }

    /* The incoming palette record, last value and flags only feed the sprite
     * step's leftover results, which nothing here uses. */
    step_paused_sprite(obj);
}

Next t3_0x5f_80D0394(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    t3_state_machine_update(G(BattleObject, R5));
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpawnedObject_80D03B8 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SPAWN_SPRITE_LOAD_FLAGS_battleObject_initSpawnedObject_80D03B8 = 0x80,
    SPAWN_SPRITE_CATEGORY_battleObject_initSpawnedObject_80D03B8 = 8,
    SPAWN_SPRITE_INDEX_battleObject_initSpawnedObject_80D03B8 = 0xE,
    SPAWN_COLLISION_SELF_TYPE_battleObject_initSpawnedObject_80D03B8 = 4,
    SPAWN_COLLISION_TARGET_TYPE_battleObject_initSpawnedObject_80D03B8 = 5,
    SPAWN_COLLISION_HIT_MODIFIER_battleObject_initSpawnedObject_80D03B8 = 3,
    SPAWN_HIT_EFFECT_battleObject_initSpawnedObject_80D03B8 = 6,
    SPAWN_SOUND_ID = 0xB3
};

/* Initialize a newly spawned battle object: position, sprite, animation,
 * collision hitbox, and spawn sound.  Frees the object if collision
 * allocation fails; otherwise transitions it to CUR_STATE_UPDATE. */
void init_spawned_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* Derive world coordinates from the panel grid */
    set_coordinates_from_panels(obj);

    /* Drop to ground level, then nudge Y16 and Z16 by one */
    obj->ZCoord = 0;
    obj->Y16++;
    obj->Z16++;

    /* X velocity = facing direction * speed selected by Param1 (four-entry table) */
    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 speed_index = obj->Param1;
    u32 speed = byte_80D0444[speed_index];
    obj->XVelocity = direction * speed;

    /* Load the sprite and turn on its shadow */
    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS_battleObject_initSpawnedObject_80D03B8,
                                   SPAWN_SPRITE_CATEGORY_battleObject_initSpawnedObject_80D03B8,
                                   SPAWN_SPRITE_INDEX_battleObject_initSpawnedObject_80D03B8, header);
    set_sprite_shadow_flags(header);

    /* Make the object visible */
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start the spawn animation with palette 0 */
    obj->CurAnim = BATTLE_OBJ_ANIM_SPAWNED;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_SPAWNED;
    set_sprite_animation_sprite_setAnimation(header, BATTLE_OBJ_ANIM_SPAWNED);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    /* Mirror sprite to match object's facing */
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* Allocate collision data; bail out if the pool is exhausted */
    CollisionData *collision = create_collision_data(obj).data;
    if (!collision) {
        release_battle_object_memory(obj);
        return;
    }

    /* Configure the hitbox and its hit effect, then present it */
    setup_collision_data(collision, obj, obj, SPAWN_COLLISION_SELF_TYPE_battleObject_initSpawnedObject_80D03B8,
                         SPAWN_COLLISION_TARGET_TYPE_battleObject_initSpawnedObject_80D03B8,
                         SPAWN_COLLISION_HIT_MODIFIER_battleObject_initSpawnedObject_80D03B8);
    set_collision_hit_effect(obj, SPAWN_HIT_EFFECT_battleObject_initSpawnedObject_80D03B8);
    present_collision_data(obj);

    /* Spawn SFX (no sound parameter of its own) and enter the per-frame update state */
    play_sound_effect(SPAWN_SOUND_ID, 0);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initSpawnedObject_80D03B8(r5 = obj, r8, r10) -> (r5, r8, r10) */
Next battleObject_initSpawnedObject_80D03B8(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_spawned_object(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionAndDestroy ── */
/* object_updateCollisionAndDestroy: 080D0454-080D0498 THUMB
 * Removes the object's collision data and spawns its hit effect. Clears the
 * object's collision region and destroys it when the battle-over check returns
 * nonzero or its collision flags are set. Otherwise runs the object's current
 * action handler (unless time is stopped) and presents its collision data. */

void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 advance_object_x_and_maybe_destroy(BattleObject *object);

enum {
    COLLIDER_ACTION_ADVANCE_X = 0, /* current action: advance along X */
};

/* Returns true when the object has collision flags set in its collision data. */
static bool object_has_collision_flags(BattleObject *obj) {
    CollisionData *collision_data = obj->CollisionDataPtr;
    return collision_data->FlagsFromCollision != 0;
}

/* Clears the collision region and puts the object in its destroy state. */
static void destroy_collided_object(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

void update_collision_and_destroy(BattleObject *obj) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    /* Destroy the object if the battle-over check is nonzero or it has collided */
    if (check_battle_over().result != 0 || object_has_collision_flags(obj)) {
        destroy_collided_object(obj);
        return;
    }

    /* While time is not stopped, run the current action's handler before presenting */
    if (battle_time_stop_flag() == 0) {
        switch (obj->CurAction) {
        case COLLIDER_ACTION_ADVANCE_X:
            advance_object_x_and_maybe_destroy(obj);
            break;
        default: /* no other actions exist */
            break;
        }
    }

    present_collision_data(obj);
}

Next object_updateCollisionAndDestroy(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_collision_and_destroy(G(BattleObject, R5));
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_advanceObjectXAndDestroyIfInvalid_80D0498 ── */
/* Battle object upkeep: advance the object along X by its velocity, refresh
 * its panel data, and destroy it if it has collided or ended up somewhere
 * it cannot stay. */

enum {
    /* Panel flag the object needs under it to stay alive. */
    PANEL_FLAG_SUPPORTS_OBJECT_battle_advanceObjectXAndDestroyIfInvalid_80D0498 = 0x10
};

typedef struct {
    u32 object;     /* the object that was advanced */
    u32 checkedRow; /* row from the current-panel check if the object survived, 0 if it was destroyed */
} AdvanceObjectXResult;

ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Move the object by its X velocity and destroy it if it may not stay. */
static AdvanceObjectXResult advance_object_x(BattleObject *object) {
    AdvanceObjectXResult result;

    result.object = (uintptr_t)object;

    object->XCoord += object->XVelocity;
    update_object_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);

    /* Any collision flagged by the last collision check destroys at once. */
    if (object->CollisionDataPtr->FlagsFromCollision == 0) {
        /* The arguments here are the panel column and row. */
        u32 panelFlags = find_panel_parameters(object->PanelX, object->PanelY).flags;

        /* The object survives only on a supporting panel that is still valid. */
        if ((panelFlags & PANEL_FLAG_SUPPORTS_OBJECT_battle_advanceObjectXAndDestroyIfInvalid_80D0498) != 0) {
            call_object_isValidPanel_result_object_isCurrentPanelValid check = check_current_panel(object);

            if (check.resultX != 0) {
                result.checkedRow = check.resultY;
                return result;
            }
        }
    }

    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    result.checkedRow = 0;
    return result;
}

/* Same upkeep for callers that only need the (unchanged) object pointer. */
u32 advance_object_x_and_maybe_destroy(BattleObject *object) {
    return advance_object_x(object).object;
}

/* battle_advanceObjectXAndDestroyIfInvalid_80D0498(r5 = battle object) -> r1 (checked row or 0), r5 */
Next battle_advanceObjectXAndDestroyIfInvalid_80D0498(void) {
    AdvanceObjectXResult result = advance_object_x(G(BattleObject, R5));
    R1 = result.checkedRow;
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── object_destroyWrapper_80D04D2 ── */
/* Destroys a battle object: releases its panel tile reserves, collision data and memory. */
void destroy_battle_object_object_genericDestroy(BattleObject *battleObject);

/* Destroy an object and hand the (unchanged) object pointer back to the caller.
 * The real work is done by object_genericDestroy, which leaves the object pointer unchanged. */
u32 destroy_object_sub_80D04D2(BattleObject *object) {
    destroy_battle_object_object_genericDestroy(object);
    return (uintptr_t)object;
}

/* object_destroyWrapper_80D04D2: r5 = object -> r5 */
Next object_destroyWrapper_80D04D2(void) {
    R5 = destroy_object_sub_80D04D2(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject5FAtPanel_80D04DA ── */
/* Spawns a type-3 battle object. */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_KIND = 0x5F,      /* spawner kind of the object made here */
    OBJECT_FLAG_INIT = 0x10 /* header flag set on the freshly spawned object */
};

/* Spawn a type-3 object of kind 0x5F and initialise its battle fields.
 *
 * The new object receives the given panel, element and damage word, plus the
 * parent's alliance and direction flip, and gets a header flag set. The spawner
 * itself is given the panel Y and element as its first two position arguments.
 * If no object could be spawned, nothing is written.
 *
 * The results are the leftovers callers see: the header flag and the parent's
 * alliance/flip after a successful spawn, otherwise the panel X and element
 * that were passed in; the parent object is unchanged either way. */
sub_80D04DA_result spawn_and_init_object_battle_spawnObject5FAtPanel_80D04DA(u32 panel_x, u32 panel_y, u32 element,
                                                                             u32 spawn_z, u32 spawn_params, u32 damage,
                                                                             BattleObject *parent) {
    sub_80D04DA_result out;
    out.r1_out = panel_x;
    out.r3_out = element;
    out.r5_out = (uintptr_t)parent;

    SpawnedBattleObject spawned = spawn_type3(SPAWN_KIND, panel_y, element, spawn_z, spawn_params);

    if (spawned.object != NULL) {
        /* the spawner's result type holds the new object's address as a u32 */
        BattleObject *object = spawned.object;
        object->PanelX = panel_x;
        object->PanelY = panel_y;
        object->Element = element;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        u32 alliance_and_flip = parent->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = alliance_and_flip;
        object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        out.r1_out = OBJECT_FLAG_INIT;
        out.r3_out = alliance_and_flip;
    }
    return out;
}

Next battle_spawnObject5FAtPanel_80D04DA(void) {
    sub_80D04DA_result out =
        spawn_and_init_object_battle_spawnObject5FAtPanel_80D04DA(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    R5 = out.r5_out;
    RETURN_TO_CALLER();
}
