/*
 * battle/objects/cross_beast_attacks.c
 * The attack object of the Tengu form.
 * The attack object of the Slash form.
 * The attack object of the Ground form, and a thrown piece.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x60_80D0500 ── */
/* the handlers of off_80D0518 (typed functions, called directly) */
void init_object_sprite_for_update(BattleObject *object_addr);
void run_battle_action(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Run the handler for the object's current state (init, action or destroy), then step its sprite
 * with the update that also works while the object's logic is paused. */
static void run_object_state_update(BattleObject *object, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_for_update(object);
        break;
    case CUR_STATE_UPDATE:
        run_battle_action(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf73db500) */
        break;
    }
    step_paused_sprite(object);
}

/* t3_0x60_80D0500: per-frame state handler of a time-stop-aware battle object.
 * Returns to the caller, which the original does by popping the saved lr. */
Next t3_0x60_80D0500(void) {
    u32 caller_lr = LR;

    run_object_state_update(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());

    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectSpriteForUpdate ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battle_initObjectSpriteForUpdate =
        0x80, /* load flags this object passes to the sprite loader */
    OBJECT_SPRITE_CATEGORY_battle_initObjectSpriteForUpdate = 0x10, /* sprite category of this object's sprite */
    OBJECT_SPRITE_INDEX_battle_initObjectSpriteForUpdate = 0x42,    /* sprite number within that category */
    START_ANIMATION = 0,
    START_PALETTE = 0
};

/* Set up an object's sprite and animation state for the update phase. */
void init_object_sprite_for_update(BattleObject *object_addr) {
    ObjectHeader *header = (ObjectHeader *)object_addr;

    /* Place the object on its panel, at ground level. */
    set_coordinates_from_panels(object_addr);
    object_addr->Z16 = 0;

    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battle_initObjectSpriteForUpdate,
                                   OBJECT_SPRITE_CATEGORY_battle_initObjectSpriteForUpdate,
                                   OBJECT_SPRITE_INDEX_battle_initObjectSpriteForUpdate, header);
    set_sprite_shadow_flags(header);

    object_addr->Flags |= OBJECT_FLAG_VISIBLE;

    object_addr->CurAnim = START_ANIMATION;
    object_addr->CurAnimCopy = START_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, START_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_palette(START_PALETTE, header);

    /* Apply the object's current flip to its sprite. */
    u32 flip = read_object_flip(object_addr).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object_addr);

    object_addr->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battle_initObjectSpriteForUpdate(void) {
    init_object_sprite_for_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_runBattleAction ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void update_periodic_self_element_hitbox(BattleObject *object);

/* Byte offsets of the handlers in the action table. */
enum { ACTION_PERIODIC_SELF_HITBOX = 0 };

/* object_runBattleAction: 080D0566-080D0590 THUMB, bn6f asm31.s:57232. Runs one battle object's per-
 * frame action. A non-zero battle-over check marks the object for destruction. If time is stopped,
 * nothing runs. */
void run_battle_action(BattleObject *object) {
    /* Battle-over check: mark the object for destruction and stop. */
    if (check_battle_over().result != 0) {
        object->CurState = CUR_STATE_DESTROY;
        return;
    }

    /* Time stopped: skip the action. */
    if (battle_time_stop_flag() != 0) {
        return;
    }

    /* Run the handler selected by the object's current action. */
    switch (object->CurAction) {
    case ACTION_PERIODIC_SELF_HITBOX:
        update_periodic_self_element_hitbox(object);
        break;
    default: /* past the end of the action table: out of domain */
        break;
    }
}

Next object_runBattleAction(void) {
    run_battle_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updatePeriodicSelfElementHitbox ── */
void spawn_self_element_collision_region(BattleObject *object);

/* The hitbox's lifetime. The shared half-second wait constant is for a delay
 * before an attack, not for how long an object lives. */
enum { HITBOX_LIFETIME_FRAMES = 30 };

/* Advance the periodic self-element hitbox object by one tick.
 * On its first tick the object enters its waiting phase and arms its timers.
 * Every 12 ticks it spawns a collision region. When the lifetime timer runs
 * out it switches to the destroy state. */
void update_periodic_self_element_hitbox(BattleObject *object) {
    /* First tick: enter the waiting phase and arm both timers. */
    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->Timer = HITBOX_LIFETIME_FRAMES;
        object->Timer2 = BATTLE_OBJ_TIMER2_SPAWN_COLLISION;
    }

    /* Count the spawn timer up; spawn a collision region when it reaches the interval. */
    u32 spawn_ticks = object->Timer2 + 1;
    object->Timer2 = spawn_ticks;
    if (spawn_ticks >= BATTLE_OBJ_TIMER2_SPAWN_COLLISION) {
        spawn_self_element_collision_region(object);
        object->Timer2 = 0;
    }

    /* Count the lifetime down; when it passes zero, destroy the object. */
    if (object->Timer-- == 0) {
        object->CurState = CUR_STATE_DESTROY;
    }
}

/* battle_updatePeriodicSelfElementHitbox: 080D0590-080D05C4, bn6f asm31.s:57262 Inputs: r5 = object. */
Next battle_updatePeriodicSelfElementHitbox(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_periodic_self_element_hitbox(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_spawnPanelDamageObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_DAMAGE_OBJECT_INDEX = 0x60, /* type-3 battle object that damages a panel */
    PANEL_DAMAGE_HEADER_FLAG = 0x10   /* header flag set on every new panel-damage object */
};

/* Spawn a panel-damage object on a panel and link it to the source object, whose side it inherits.
 * The spawn call receives the panel Y, element and the two following values as its x, y, z and params.
 * Returns the source object. */
BattleObject *spawn_panel_damage_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                        BattleObject *sourceObj, u32 damageCounterDisabler) {
    SpawnedBattleObject spawn = spawn_type3(PANEL_DAMAGE_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);
    BattleObject *spawned;

    /* no free object slot: nothing to initialize */
    if (spawn.object == NULL) {
        return sourceObj;
    }

    spawned = spawn.object;

    /* place the new object on the panel and link it to its source */
    spawned->PanelX = panelX;
    spawned->PanelY = panelY;
    spawned->Element = element;
    spawned->RelatedObject1Ptr = sourceObj;
    spawned->DamageAndStaminaDamageCounterDisabler = damageCounterDisabler;

    /* same alliance and direction flip as the source */
    spawned->AllianceAndDirectionFlip = sourceObj->AllianceAndDirectionFlip;

    (spawned)->Flags |= PANEL_DAMAGE_HEADER_FLAG;

    return sourceObj;
}

/* ai_spawnPanelDamageObject adapter: r0 = panel X, r1 = panel Y, r2 = element, r3 and r4 go on to the spawn,
 * r5 = source object (restored after the spawn), r6 = damage counter disabler. */
Next ai_spawnPanelDamageObject(void) {
    R5 = (u32)(uintptr_t)spawn_panel_damage_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battle_spawnSelfElementCollisionRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r5;
} call_object_spawnCollisionRegion_result_battle_spawnSelfElementCollisionRegion;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_spawnSelfElementCollisionRegion
call_object_spawnCollisionRegion_battle_spawnSelfElementCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                        BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_spawnSelfElementCollisionRegion){
        region.panel_x, region.panel_y, region.element, (u32)(uintptr_t)region.template_object};
}

#define SELF_REGION_FLAGS 0x1200FF01

/* Spawn a collision region on the object's own panel, carrying its element and damage. */
void spawn_self_element_collision_region(BattleObject *object) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;
    /* word holding the damage and the stamina damage counter disabler */
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    call_object_spawnCollisionRegion_battle_spawnSelfElementCollisionRegion(panel_x, panel_y, element, 0,
                                                                            SELF_REGION_FLAGS, object, damage, 1);
}

/* battle_spawnSelfElementCollisionRegion(r5 = battle object); r4, r6 and r7 are preserved */
Next battle_spawnSelfElementCollisionRegion(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_self_element_collision_region(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0x69_80D18D8 ── */
/*
 * t3_0x69_80D18D8: Per-frame state dispatcher for a battle object tied to a related parent object. It
 * initializes from the parent on state 0, follows the parent's position on state 1, and tears down with a hit
 * effect on state 2.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D18D8-080D18F8
 * THUMB, bn6f asm31.s:60089). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v r0
 * r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t3_0x69_80D18D8_typed) */
static Next L_t3_0x69_80D18D8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080D18D8:;
    /* 080D18D8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D18DA: ldr r1, off_80D18E8 // =off_80D18EC */
    r1 = A_off_80D18EC;
    /* 080D18DC: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080D18DE: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080D18E0: mov lr, pc */
    lr = 0x80D18E4;
    /* 080D18E2: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80D18E4, 0)) {
            RET_MISMATCH(0x80D18E4);
        }
    }
    /* 080D18E4: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t3_0x69_80D18D8_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t3_0x69_80D18D8);
    LR = return_address;
    return R0;
}

/*
 * t3_0x69_80D18D8(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t3_0x69_80D18D8(void) {
    R0 = t3_0x69_80D18D8_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_initFromRelatedObject ── */
/*
 * object_initFromRelatedObject: Initializes a battle object from a related/parent object by copying its
 * position block, then sets up and runs its collision data once, advancing to the UPDATE state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D18F8-080D1934
 * THUMB, bn6f asm31.s:60112). Contract: inputs r5 r8 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_initFromRelatedObject_typed) */
static Next L_object_initFromRelatedObject(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz;
L_080D18F8:;
    /* 080D18F8: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080D18FA: ldr r4, [r5,#oBattleObject_RelatedObject1Ptr] */
    r4 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080D18FC: mov r0, #0x34 */
    r0 = 0x34;
    /* 080D18FE: add r0, r0, r4 */
    r0 = r0 + r4;
    /* 080D1900: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080D1902: mov r0, #0x34 */
    r0 = 0x34;
    /* 080D1904: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080D1906: stmia r0!, {r1-r3} */
    {
        u32 a = r0;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        r0 = a + 12;
    }
    /* 080D1908: bl object_setPanelsFromCoordinates */
    {
        R3 = r3;
        SYNC_SNAP(R4, R5) LR = (u32)0x80D190C | 1u;
        CALL_LEAF(object_setPanelsFromCoordinates, 0x80D190C);
        SYNC_CHECK(0x80D190C, R4, R5);
        lr = LR;
        RET_ASSERT(0x80D190C);
    }
    /* 080D190C: bl object_createCollisionData */
    {
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80D1910 | 1u;
        CALL_LEAF(object_createCollisionData, 0x80D1910);
        SYNC_CHECK(0x80D1910, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D1910);
    }
    /* 080D1910: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080D191A;
    }
    /* 080D1912: bne loc_80D191A */
    /* 080D1914: bl object_freeMemory */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80D1918 | 1u;
        CALL_LEAF(object_freeMemory, 0x80D1918);
        SYNC_CHECK(0x80D1918, R4, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x80D1918);
    }
    /* 080D1918: b locret_80D1932 */
    goto L_080D1932;
L_080D191A:;
    /* 080D191A: ldr r1, [r5,#oBattleObject_ExtraVars] */
    r1 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080D191C: ldr r2, [r5,#oBattleObject_ExtraVars+4] */
    r2 = LD32(r5 + (oBattleObject_ExtraVars + 4));
    /* 080D191E: ldrb r3, [r5,#oBattleObject_Param1] */
    r3 = LD8(r5 + oBattleObject_Param1);
    /* 080D1920: bl object_setupCollisionData */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5) LR = (u32)0x80D1924 | 1u;
        CALL_LEAF(object_setupCollisionData, 0x80D1924);
        SYNC_CHECK(0x80D1924, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x80D1924);
    }
    /* 080D1924: ldrb r0, [r5,#oBattleObject_Param2] */
    r0 = LD8(r5 + oBattleObject_Param2);
    /* 080D1926: bl object_setCollisionHitEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x80D192A | 1u;
        CALL_LEAF(object_setCollisionHitEffect, 0x80D192A);
        SYNC_CHECK(0x80D192A, R1, R2, R4, R5);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D192A);
    }
    /* 080D192A: bl object_presentCollisionData */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80D192E | 1u;
        CALL_LEAF(object_presentCollisionData, 0x80D192E);
        SYNC_CHECK(0x80D192E, R4, R5);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D192E);
    }
    /* 080D192E: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    nz = r0;
    /* 080D1930: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080D1932:;
    /* 080D1932: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r8,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_initFromRelatedObject_typed(u32 a5, u32 a8) {
    R5 = a5;
    u32 return_address = LR;
    run(L_object_initFromRelatedObject);
    LR = return_address;
    return R0;
}

/*
 * object_initFromRelatedObject(r5 = a5, r8 = a8) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next object_initFromRelatedObject(void) {
    R0 = object_initFromRelatedObject_typed(R5, R8);
    return DONE;
}

/* ── object_updateRelatedPosition ── */
/*
 * object_updateRelatedPosition: Per-frame update that removes its collision data and spawns a collision effect,
 * then either mirrors its related object's position (copying offset 0x34, re-deriving panels, and refreshing
 * collision) or tears down and enters CUR_STATE_DESTROY if the battle ended, the related object's CurAction
 * changed, or its own panel is invalid.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D1934-080D19C0
 * THUMB, bn6f asm31.s:60146). Contract: inputs r4 r5 r7 r8 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_updateRelatedPosition_typed) */
static Next L_object_updateRelatedPosition(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
L_080D1934:;
    /* 080D1934: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080D1936: bl object_removeCollisionData */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80D193A | 1u;
        CALL_LEAF(object_removeCollisionData, 0x80D193A);
        SYNC_CHECK(0x80D193A, R4, R5, R6, R7);
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D193A);
    }
    /* 080D193A: bl object_spawnCollisionEffect */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80D193E | 1u;
        CALL_LEAF(object_spawnCollisionEffect, 0x80D193E);
        SYNC_CHECK(0x80D193E, R4, R5, R6, R7);
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D193E);
    }
    /* 080D193E: bl battle_isBattleOver */
    {
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x80D1942 | 1u;
        CALL_LEAF(battle_isBattleOver, 0x80D1942);
        SYNC_CHECK(0x80D1942, R2, R4, R5, R6, R7);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D1942);
    }
    /* 080D1942: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080D19A8;
    }
    /* 080D1944: bne loc_80D19A8 */
    /* 080D1946: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080D1948: ldrb r0, [r0,#oBattleObject_CurAction] */
    r0 = LD8(r0 + oBattleObject_CurAction);
    /* 080D194A: ldr r1, [r5,#oBattleObject_ExtraVars+8] */
    r1 = LD32(r5 + (oBattleObject_ExtraVars + 8));
    /* 080D194C: cmp r0, r1 */
    nz = SUBS(r0, r1);
    /* 080D194E: bne loc_80D19A8 */
    if (COND_NE) {
        goto L_080D19A8;
    }
    /* 080D1950: ldr r2, [r5,#oBattleObject_CollisionDataPtr] */
    r2 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080D1952: ldr r2, [r2,#oCollisionData_FlagsFromCollision] */
    r2 = LD32(r2 + oCollisionData_FlagsFromCollision);
    /* 080D1954: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080D1956: lsl r0, r0, #2 */
    {
        u32 t = (r0 << 2);
        c = ((r0 >> 30) & 1);
        r0 = t;
    }
    /* 080D1958: ldr r1, off_80D19B4 // =byte_80D19B8 */
    r1 = A_byte_80D19B8;
    /* 080D195A: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 080D195C: tst r0, r2 */
    if ((r0 & r2) == 0) {
        goto L_080D196A;
    }
    /* 080D195E: beq loc_80D196A */
    /* 080D1960: ldrb r0, [r5,#oBattleObject_Param3] */
    r0 = LD8(r5 + oBattleObject_Param3);
    /* 080D1962: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080D19A8;
    }
    /* 080D1964: beq loc_80D19A8 */
    /* 080D1966: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80D196A | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80D196A);
        SYNC_CHECK(0x80D196A, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80D196A);
    }
L_080D196A:;
    /* 080D196A: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080D196C: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080D196E: bl object_isValidPanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80D1972 | 1u;
        CALL_LEAF(object_isValidPanel, 0x80D1972);
        SYNC_CHECK(0x80D1972, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D1972);
    }
    /* 080D1972: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080D19A8;
    }
    /* 080D1974: beq loc_80D19A8 */
    /* 080D1976: ldrb r4, [r5,#oBattleObject_PanelX] */
    r4 = LD8(r5 + oBattleObject_PanelX);
    /* 080D1978: ldrb r6, [r5,#oBattleObject_PanelY] */
    r6 = LD8(r5 + oBattleObject_PanelY);
    /* 080D197A: ldr r7, [r5,#oBattleObject_RelatedObject1Ptr] */
    r7 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080D197C: mov r0, #0x34 */
    r0 = 0x34;
    /* 080D197E: add r0, r0, r7 */
    r0 = r0 + r7;
    /* 080D1980: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080D1982: mov r0, #0x34 */
    r0 = 0x34;
    /* 080D1984: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080D1986: stmia r0!, {r1-r3} */
    {
        u32 a = r0;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        r0 = a + 12;
    }
    /* 080D1988: bl object_setPanelsFromCoordinates */
    {
        R3 = r3;
        R6 = r6;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80D198C | 1u;
        CALL_LEAF(object_setPanelsFromCoordinates, 0x80D198C);
        SYNC_CHECK(0x80D198C, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80D198C);
    }
    /* 080D198C: bl object_updateCollisionPanels */
    {
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80D1990 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80D1990);
        SYNC_CHECK(0x80D1990, R5, R6, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D1990);
    }
    /* 080D1990: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080D1992: cmp r0, r4 */
    nz = SUBS(r0, r4);
    /* 080D1994: bne loc_80D199C */
    if (COND_NE) {
        goto L_080D199C;
    }
    /* 080D1996: ldrb r0, [r5,#oBattleObject_PanelY] */
    r0 = LD8(r5 + oBattleObject_PanelY);
    /* 080D1998: cmp r0, r6 */
    nz = SUBS(r0, r6);
    /* 080D199A: beq loc_80D19A2 */
    if (COND_EQ) {
        goto L_080D19A2;
    }
L_080D199C:;
    /* 080D199C: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 080D199E: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80D19A2 | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x80D19A2);
        SYNC_CHECK(0x80D19A2, R2, R3, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80D19A2);
    }
L_080D19A2:;
    /* 080D19A2: bl object_presentCollisionData */
    {
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80D19A6 | 1u;
        CALL_LEAF(object_presentCollisionData, 0x80D19A6);
        SYNC_CHECK(0x80D19A6, R4, R5, R6);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D19A6);
    }
    /* 080D19A6: b locret_80D19B0 */
    goto L_080D19B0;
L_080D19A8:;
    /* 080D19A8: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80D19AC | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80D19AC);
        SYNC_CHECK(0x80D19AC, R2, R3, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80D19AC);
    }
    /* 080D19AC: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080D19AE: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080D19B0:;
    /* 080D19B0: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r4, r5,
 * r7, r8, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_updateRelatedPosition_typed(u32 a4, u32 battle_object_pointer, u32 a7, u32 a8) {
    R4 = a4;
    R5 = battle_object_pointer;
    R7 = a7;
    u32 return_address = LR;
    run(L_object_updateRelatedPosition);
    LR = return_address;
    return R0;
}

/*
 * object_updateRelatedPosition(r4 = a4, r5 = battle_object_pointer, r7 = a7, r8 = a8) -> r0. The other results
 * its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_updateRelatedPosition(void) {
    R0 = object_updateRelatedPosition_typed(R4, R5, R7, R8);
    return DONE;
}

/* ── object_destroyWithHitEffect ── */
/*
 * object_destroyWithHitEffect: Battle object teardown: removes collision data, spawns the collision hit effect,
 * clears the collision region, then frees the object via the generic destructor.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D19C0-080D19D4
 * THUMB, bn6f asm31.s:60216). Contract: inputs r4 r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_destroyWithHitEffect_typed) */
static Next L_object_destroyWithHitEffect(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_080D19C0:;
    /* 080D19C0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D19C2: bl object_removeCollisionData */
    {
        LR = (u32)0x80D19C6 | 1u;
        CALL_LEAF(object_removeCollisionData, 0x80D19C6);
        lr = LR;
        RET_ASSERT(0x80D19C6);
    }
    /* 080D19C6: bl object_spawnCollisionEffect */
    {
        LR = (u32)0x80D19CA | 1u;
        CALL_LEAF(object_spawnCollisionEffect, 0x80D19CA);
        lr = LR;
        RET_ASSERT(0x80D19CA);
    }
    /* 080D19CA: bl object_clearCollisionRegion // () -> void */
    {
        LR = (u32)0x80D19CE | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80D19CE);
        lr = LR;
        RET_ASSERT(0x80D19CE);
    }
    /* 080D19CE: bl object_genericDestroy */
    {
        LR = (u32)0x80D19D2 | 1u;
        CALL_LEAF(object_genericDestroy, 0x80D19D2);
        lr = LR;
        RET_ASSERT(0x80D19D2);
    }
    /* 080D19D2: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r4, r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_destroyWithHitEffect_typed(u32 a4, u32 battle_object_pointer, u32 a7) {
    R4 = a4;
    R5 = battle_object_pointer;
    R7 = a7;
    u32 return_address = LR;
    run(L_object_destroyWithHitEffect);
    LR = return_address;
    return R0;
}

/*
 * object_destroyWithHitEffect(r4 = a4, r5 = battle_object_pointer, r7 = a7) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them.
 * The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_destroyWithHitEffect(void) {
    R0 = object_destroyWithHitEffect_typed(R4, R5, R7);
    return DONE;
}

/* ── battle_spawnObjectCopy ── */
/*
 * battle_spawnObjectCopy: Spawns battle object 0x69 (type 3) and copies the source object's state into it,
 * marking the clone with header flag 0x10.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D19D4-080D1A00
 * THUMB, bn6f asm31.s:60230). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs r0 r1 r2 r3 r5 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_spawnObjectCopy_typed) */
static Next L_battle_spawnObjectCopy(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080D19D4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D19D6: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080D19D8: mov r0, #0x69 */
    r0 = 0x69;
    /* 080D19DA: bl object_spawnType3 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x80D19DE | 1u;
        CALL_LEAF(object_spawnType3, 0x80D19DE);
        SYNC_CHECK(0x80D19DE, R6);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80D19DE);
    }
    /* 080D19DE: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080D19E0: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080D19E2: beq locret_80D19FE */
    if (COND_EQ) {
        goto L_080D19FE;
    }
    /* 080D19E4: str r1, [r0,#oBattleObject_ExtraVars] */
    ST32(r0 + oBattleObject_ExtraVars, r1);
    /* 080D19E6: str r2, [r0,#oBattleObject_ExtraVars+4] */
    ST32(r0 + (oBattleObject_ExtraVars + 4), r2);
    /* 080D19E8: strb r3, [r0,#oBattleObject_Element] */
    ST8(r0 + oBattleObject_Element, r3);
    /* 080D19EA: str r6, [r0,#oBattleObject_DamageAndStaminaDamageCounterDisabler] */
    ST32(r0 + oBattleObject_DamageAndStaminaDamageCounterDisabler, r6);
    /* 080D19EC: ldrh r3, [r5,#oBattleObject_AllianceAndDirectionFlip] */
    r3 = LD16(r5 + oBattleObject_AllianceAndDirectionFlip);
    /* 080D19EE: strh r3, [r0,#oBattleObject_AllianceAndDirectionFlip] */
    ST16(r0 + oBattleObject_AllianceAndDirectionFlip, r3);
    /* 080D19F0: str r5, [r0,#oBattleObject_RelatedObject1Ptr] */
    ST32(r0 + oBattleObject_RelatedObject1Ptr, r5);
    /* 080D19F2: ldrb r2, [r5,#oBattleObject_CurAction] */
    r2 = LD8(r5 + oBattleObject_CurAction);
    /* 080D19F4: str r2, [r0,#oBattleObject_ExtraVars+8] */
    ST32(r0 + (oBattleObject_ExtraVars + 8), r2);
    /* 080D19F6: ldrb r2, [r0,#oObjectHeader_Flags] */
    r2 = LD8(r0);
    /* 080D19F8: mov r1, #0x10 */
    r1 = 0x10;
    /* 080D19FA: orr r2, r1 */
    r2 = r2 | r1;
    /* 080D19FC: strb r2, [r0,#oObjectHeader_Flags] */
    ST8(r0, r2);
L_080D19FE:;
    /* 080D19FE: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_spawnObjectCopy_typed(u32 a0, u32 a1, u32 a2, u32 values_copied, u32 a4, u32 source_battle_object,
                                        u32 source_damage_field) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = values_copied;
    R4 = a4;
    R5 = source_battle_object;
    R6 = source_damage_field;
    u32 return_address = LR;
    run(L_battle_spawnObjectCopy);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnObjectCopy(r0 = a0, r1 = a1, r2 = a2, r3 = values_copied, r4 = a4, r5 = source_battle_object, r6
 * = source_damage_field) -> r0. The other results its contract lists (r1 r2 r3 r5 r7) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnObjectCopy(void) {
    R0 = battle_spawnObjectCopy_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── battle_objectSetStateWord8_80D1A00 ── */
/*
 * battle_objectSetStateWord8_80D1A00: Proposed name: aiAttack_setLandedStateOnPanel_80D1A00. Writes state value 8 into the attacker
 * object at offset 8 when it lands on its future panel.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D1A00-080D1A08
 * THUMB, bn6f asm31.s:60258). Contract: inputs r0 lr; outputs nz r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D1A00_typed) */
static Next L_battle_objectSetStateWord8_80D1A00(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR, nz = cpu.nz;
    /* 080D1A00: mov r1, #8 */
    r1 = 8;
    nz = r1;
    /* 080D1A02: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
    /* 080D1A04: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80D1A00_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_objectSetStateWord8_80D1A00);
    LR = return_address;
}

/*
 * battle_objectSetStateWord8_80D1A00(r0 = a0) -> nothing. The other results its contract lists (nz r1) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_objectSetStateWord8_80D1A00(void) {
    sub_80D1A00_typed(R0);
    return DONE;
}

/* ── t3_0xc6_80DDDF0 ── */
/* the handlers of off_80DDE08 (typed functions, called directly) */
void init_panel_sprite_collision(BattleObject *obj);
void update_hit_state(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Runs the state handler for an object, then steps its sprite even while time is stopped.
 * The palette record, last value and carry/overflow are handed on to the sprite step. */
static void run_object_state_and_step_sprite(BattleObject *object, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_sprite_collision(object);
        break;
    case CUR_STATE_UPDATE:
        update_hit_state(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }
    step_paused_sprite(object);
}

/* t3_0xc6_80DDDF0: 080DDDF0-080DDE14 THUMB, bn6f asm31.s:88756 */
Next t3_0xc6_80DDDF0(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    run_object_state_and_step_sprite(G(BattleObject, object), CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelSpriteCollision_80DDE14 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);

enum {
    PANEL_OBJECT_SPRITE_LOAD_FLAGS_battleObject_initPanelSpriteCollision_80DDE14 = 0x80,
    PANEL_OBJECT_SPRITE_CATEGORY_battleObject_initPanelSpriteCollision_80DDE14 = 8,
    PANEL_OBJECT_SPRITE_INDEX_battleObject_initPanelSpriteCollision_80DDE14 = 9,
    PANEL_OBJECT_COLLISION_SELF_TYPE = 6,
    PANEL_OBJECT_COLLISION_TARGET_TYPE = 5,
    PANEL_OBJECT_COLLISION_HIT_MODIFIER = 1,
    PANEL_OBJECT_HIT_EFFECT = 0xA
};

/* battleObject_initPanelSpriteCollision_80DDE14 (080DDE14): initialize a panel-placed battle object.
 * Sets its coordinates, sprite, animation and palette, then creates its collision data. If collision
 * data cannot be created, the object's memory is freed and the state is left unchanged. */
void init_panel_sprite_collision(BattleObject *obj) {
    set_coordinates_from_panels(obj);
    obj->Z16 = BATTLE_OBJ_Z16_SPAWN_INIT;

    load_object_sprite_sprite_load(PANEL_OBJECT_SPRITE_LOAD_FLAGS_battleObject_initPanelSpriteCollision_80DDE14,
                                   PANEL_OBJECT_SPRITE_CATEGORY_battleObject_initPanelSpriteCollision_80DDE14,
                                   PANEL_OBJECT_SPRITE_INDEX_battleObject_initPanelSpriteCollision_80DDE14,
                                   (ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* The starting animation comes from a small table indexed by Param1. */
    u8 anim = byte_80DDE80[obj->Param1];
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, anim);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        /* No collision data: free the object's memory and stop here. */
        release_battle_object_memory(obj);
        return;
    }

    u32 frozen_self_flags = PANEL_OBJECT_COLLISION_TARGET_TYPE;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, PANEL_OBJECT_COLLISION_SELF_TYPE,
                                                PANEL_OBJECT_COLLISION_TARGET_TYPE, PANEL_OBJECT_COLLISION_HIT_MODIFIER,
                                                &frozen_self_flags);
    set_collision_hit_effect(obj, PANEL_OBJECT_HIT_EFFECT);
    present_collision_data(obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initPanelSpriteCollision_80DDE14(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_panel_sprite_collision(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_objHitStateUpdate ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
WaitTimerResult_battle_objectWaitTimer wait_timer_battle_objectWaitTimer(BattleObject *object, u32 previous_phase,
                                                                         bool carry, bool overflow);
u32 dash_forward_update(BattleObject *obj, u32 soundParam);
u32 update_repeated_panel_hitbox(BattleObject *object, u32 carried_value);

enum {
    /* CurAction of the hit object is a byte offset into its handler table. */
    HIT_STEP_WAIT = 0,
    HIT_STEP_DASH_FORWARD = 4,
    HIT_STEP_REPEATED_HITBOX = 8, /* not a delay wait: this object's third handler */

    /* The hit object lives only while its related object is in this action. */
    RELATED_ACTION_KEEPS_HIT_OBJECT = 9,

};

/* Remove the object's collision region and mark it for destruction. */
static void destroy_hit_object_battle_objHitStateUpdate(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurState = CUR_STATE_DESTROY;
}

/* Run the handler for the hit object's current step. Returns the value the handler
 * leaves for the collision update that follows. */
static u32 run_hit_action_battle_objHitStateUpdate(BattleObject *object, u32 collision_flags) {
    u32 action = object->CurAction;
    u32 handler = off_80DDEDC[action / sizeof(*off_80DDEDC)];
    u32 carried_value = handler;

    switch (action) {
    case HIT_STEP_WAIT:
        /* The carry and overflow inputs only feed the timer's compare result, unused here. */
        carried_value = wait_timer_battle_objectWaitTimer(object, handler, false, false).armed_phase;
        break;
    case HIT_STEP_DASH_FORWARD:
        carried_value = dash_forward_update(object, collision_flags);
        break;
    case HIT_STEP_REPEATED_HITBOX:
        carried_value = update_repeated_panel_hitbox(object, handler);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
    return carried_value;
}

/* Per-frame update of a hit object that lives while its related object is in action 9. */
void update_hit_state(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        destroy_hit_object_battle_objHitStateUpdate(object);
        return;
    }

    BattleObject *related = object->RelatedObject1Ptr;
    if (related->CurAction != RELATED_ACTION_KEEPS_HIT_OBJECT) {
        destroy_hit_object_battle_objHitStateUpdate(object);
        return;
    }

    /* Hit by the mask for this object's alliance: switch to the repeated hitbox step. */
    CollisionData *collision = object->CollisionDataPtr;
    u32 hit_flags = collision->FlagsFromCollision;
    u32 alliance = object->Alliance;
    u32 hit_mask = byte_80DDEEC[alliance];
    if (hit_mask & hit_flags) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurAction = HIT_STEP_REPEATED_HITBOX;
        object->CurPhase = 0;
    }

    /* The current step only advances while time is not stopped. */
    if (battle_time_stop_flag() == 0) {
        run_hit_action_battle_objHitStateUpdate(object, hit_flags);
    }

    present_collision_data(object);
}

Next battle_objHitStateUpdate(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    u32 saved_lr = LR;
    update_hit_state(G(BattleObject, R5));
    LR = saved_lr;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitTimer ── */

#define INT32_SIGN_BIT_battle_objectWaitTimer 0x80000000u
#define INT32_LARGEST                         0x7FFFFFFFu
#define MINUS_ONE_BITS                        0xFFFFFFFFu

enum {
    /* action entered once the wait is over; it is not itself a waiting action */
    ACTION_AFTER_WAIT_battle_objectWaitTimer = 4
};

/* Pick a pair of compare operands whose subtraction yields the given carry and overflow. */
void operands_keeping_cv(bool carry, bool overflow, u32 *a, u32 *b) {
    if (overflow) {
        *a = carry ? INT32_SIGN_BIT_battle_objectWaitTimer : INT32_LARGEST;
        *b = carry ? 1u : MINUS_ONE_BITS;
    } else {
        *a = 0;
        *b = carry ? 0u : 1u;
    }
}

/* Make a battle object wait for Param2 frames.
 * The first call (phase 0) starts the timer. Later calls count it down, and when it
 * runs out the object moves to action 4, phase 0.
 * The returned phase value is only changed by the starting call. */
WaitTimerResult_battle_objectWaitTimer wait_timer_battle_objectWaitTimer(BattleObject *object, u32 previous_phase,
                                                                         bool carry, bool overflow) {
    WaitTimerResult_battle_objectWaitTimer result;
    u32 timer;

    result.armed_phase = previous_phase;

    if (object->CurPhase == 0) {
        u32 duration;

        result.armed_phase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        duration = object->Param2;
        object->Timer = duration;

        operands_keeping_cv(carry, overflow, &result.cmpA, &result.cmpB);
        return result;
    }

    timer = object->Timer;
    object->Timer = timer - 1;

    result.cmpA = timer;
    result.cmpB = 1;

    if (timer <= 1) {
        /* time is up */
        object->CurAction = ACTION_AFTER_WAIT_battle_objectWaitTimer;
        object->CurPhase = 0;
    }
    return result;
}

Next battle_objectWaitTimer(void) {
    WaitTimerResult_battle_objectWaitTimer result =
        wait_timer_battle_objectWaitTimer(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R1 = result.armed_phase;
    RETURN_TO_CALLER();
}

/* ── battle_dashForwardUpdate ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Dash-forward update: while dashing, the object moves along its facing direction
 * each frame. It stops when the dash timer runs out, or when it leaves a valid
 * panel, in which case it is destroyed. */

enum {
    DASH_PHASE_START = 0,
    DASH_PHASE_MOVING = 4,
    DASH_SOUND_EFFECT = 0xF0,
    DASH_SPEED_battle_dashForwardUpdate = 0x8 << 16, /* X distance per frame, 16.16 fixed point */
    PANEL_WIDTH = 0x28 << 16,                        /* 16.16 fixed point */
    DASH_PANELS = 2,
    DASH_TIMER_FRAMES = PANEL_WIDTH * DASH_PANELS / DASH_SPEED_battle_dashForwardUpdate
};

/* Returns the value the dash leaves for the caller: the second result of the panel
 * check while the dash goes on, 0 once the collision region has been cleared. */
u32 dash_forward_update(BattleObject *obj, u32 soundParam) {
    /* First frame of the dash: enter the dash phase, play the dash sound,
     * and set velocity and timer from the facing direction. */
    if (obj->CurPhase == DASH_PHASE_START) {
        obj->CurPhase = DASH_PHASE_MOVING;
        /* the animation table in ROM has no header declaration */
        obj->CurAnim = byte_80DDF84[obj->Param1];
        play_sound_effect(DASH_SOUND_EFFECT, soundParam);
        obj->XVelocity = front_direction_of(obj).facing_multiplier * DASH_SPEED_battle_dashForwardUpdate;
        obj->Timer = DASH_TIMER_FRAMES;
    }

    /* Every frame: advance by the dash velocity and refresh the panels under the object.
     * The whole 32-bit X position is updated. */
    *(u32 *)&obj->X += obj->XVelocity;
    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
    call_object_isValidPanel_result_object_isCurrentPanelValid panelCheck = check_current_panel(obj);

    if (panelCheck.resultX == 0) {
        /* Left the valid panels: clear the collision region and destroy the object. */
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return 0;
    }

    /* Still on valid panels: count the dash timer down. */
    s32 framesLeft = obj->Timer - 1;
    obj->Timer = framesLeft;
    if (framesLeft > 0) {
        return panelCheck.resultY; /* dash still running */
    }

    /* Timer ran out: end the dash and move on to the delay-wait action. */
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhase = DASH_PHASE_START;
    return 0;
}

/* battle_dashForwardUpdate: r2 = entry r2 (passed to the sound call), r5 = object. */
Next battle_dashForwardUpdate(void) {
    R1 = dash_forward_update(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_repeatedPanelHitboxUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
call_object_spawnCollisionRegion_result_object_spawnCollisionRegionAtPanel spawn_collision_region_at_panel(
    BattleObject *object);
/* generated wrapper: object_spawnCollisionRegionAtPanel calls its typed function spawn_collision_region_at_panel directly (C values, no guest registers) */
static inline u32 call_object_spawnCollisionRegionAtPanel(BattleObject *object) {
    return spawn_collision_region_at_panel(object).r1;
}

enum {
    HITBOX_PHASE_ACTIVE = 4,
    HITBOX_LIFETIME = 30,     /* frames */
    HITBOX_SPAWN_TIME_1 = 20, /* frames left when the collision region is spawned */
    HITBOX_SPAWN_TIME_2 = 10
};

/* Per-frame update of a panel hitbox object that lasts 30 frames, spawns its
 * collision region when 20 and 10 frames remain, then destroys itself.
 * Returns the new phase on the first update, the spawner's second result after
 * a spawn, otherwise the incoming value unchanged. */
u32 update_repeated_panel_hitbox(BattleObject *object, u32 carried_value) {
    s32 timer;

    if (object->CurPhase == 0) {
        object->CurPhase = HITBOX_PHASE_ACTIVE;
        object->Timer = HITBOX_LIFETIME;
        return HITBOX_PHASE_ACTIVE;
    }

    timer = object->Timer - 1;
    object->Timer = timer;

    if (timer == HITBOX_SPAWN_TIME_2 || timer == HITBOX_SPAWN_TIME_1) {
        return call_object_spawnCollisionRegionAtPanel(object);
    }

    if (timer <= 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return carried_value;
}

/* object_repeatedPanelHitboxUpdate(r5 = battle object) */
Next object_repeatedPanelHitboxUpdate(void) {
    R1 = update_repeated_panel_hitbox(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── ai_spawnColumnAttackObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    OBJ_SPAWN_TYPE_COLUMN_ATTACK = 0xC6,
    COLUMN_ATTACK_HEADER_FLAG = 0x10 /* header flag set on every new column attack */
};

/* Spawns the column attack object (type 3) for the parent object and copies the
 * panel, element, damage, parent link and alliance/direction flip into it.
 * The result is what the original leaves behind: on success the header flag,
 * the new header flags, the alliance/flip halfword and the parent; if the spawn
 * fails, the panel, element and parent unchanged. */
SpawnColumnResult spawn_column_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             u32 damage, Rec_spawn_column_attack_object_parent *parent) {
    SpawnedBattleObject spawned = spawn_type3(OBJ_SPAWN_TYPE_COLUMN_ATTACK, panelY, element, spawnZ, spawnParams);

    /* Spawn failed: nothing to initialise. */
    if (spawned.object == NULL) {
        return (SpawnColumnResult){panelX, panelY, element, parent};
    }

    /* pointer field object is still u32: SpawnedBattleObject must type it as BattleObject * */
    BattleObject *attack = spawned.object;

    /* Position, element, link to the parent object and damage. */
    attack->PanelX = panelX;
    attack->PanelY = panelY;
    attack->Element = element;
    attack->RelatedObject1Ptr = (BattleObject *)parent;
    attack->DamageAndStaminaDamageCounterDisabler = damage;

    /* Same side and facing as the parent. */
    u16 allianceFlip = parent->AllianceAndDirectionFlip;
    attack->AllianceAndDirectionFlip = allianceFlip;

    u8 flags = (attack)->Flags;
    flags |= COLUMN_ATTACK_HEADER_FLAG;
    (attack)->Flags = flags;

    return (SpawnColumnResult){COLUMN_ATTACK_HEADER_FLAG, flags, allianceFlip, parent};
}

Next ai_spawnColumnAttackObject(void) {
    SpawnColumnResult res =
        spawn_column_attack_object(R0, R1, R2, R3, R4, R6, G(Rec_spawn_column_attack_object_parent, R5));
    R2 = res.r2;
    R5 = (u32)(uintptr_t)res.r5;
    RETURN_TO_CALLER();
}

/* ── object_spawnCollisionRegionAtPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_object_spawnCollisionRegionAtPanel
call_object_spawnCollisionRegion_object_spawnCollisionRegionAtPanel(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                    BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_object_spawnCollisionRegionAtPanel){
        (u32)(uintptr_t)region.object,
        region.panel_x,
        region.panel_y,
        region.element,
        (u32)(uintptr_t)region.template_object,
        true,
        false,
        region.flag_b != 0,
        false};
}

/* Fixed arguments of the collision region spawned on an object's own panel. */
enum { PANEL_REGION_SPAWN_ARG = 0, PANEL_REGION_SPAWN_PARAMS = 0x6050A01, PANEL_REGION_COLORS = 1 };

/* object_spawnCollisionRegionAtPanel (080DDFDE): spawns a collision region at the
 * object's panel, using its panel X/Y, element and damage word. */
call_object_spawnCollisionRegion_result_object_spawnCollisionRegionAtPanel spawn_collision_region_at_panel(
    BattleObject *object) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    return call_object_spawnCollisionRegion_object_spawnCollisionRegionAtPanel(
        panel_x, panel_y, element, PANEL_REGION_SPAWN_ARG, PANEL_REGION_SPAWN_PARAMS, object, damage,
        PANEL_REGION_COLORS);
}

Next object_spawnCollisionRegionAtPanel(void) {
    /* register form: the original returns r4 to r7 unchanged, and the callee can
     * leave them different, so the entry values are held across the call. */
    u32 entry_r4 = R4, object = R5, entry_r6 = R6, entry_r7 = R7;
    call_object_spawnCollisionRegion_result_object_spawnCollisionRegionAtPanel res =
        spawn_collision_region_at_panel(G(BattleObject, object));
    R0 = res.r0, R1 = res.r1, R2 = res.r2, R3 = res.r3;
    /* register form: restores the caller's r4 to r7 (see above). */
    R4 = entry_r4, R5 = object, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0xc7_80DE000 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_thrown_object(BattleObject *object_addr);
void tick_thrown_object_frame(BattleObject *obj);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

typedef struct {
    struct updateSprite_out sprite; /* what the sprite ticker returned */
    bool started_throw;             /* the start-throw handler ran this frame */
} ThrownObjectFrame;

/* Thrown-object state machine: run the handler for the object's current state,
 * then tick its sprite. */
static ThrownObjectFrame run_thrown_object_state(BattleObject *object) {
    ThrownObjectFrame frame;
    frame.started_throw = false;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_thrown_object(object);
        frame.started_throw = true;
        break;
    case CUR_STATE_UPDATE:
        tick_thrown_object_frame(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        break; /* no other states in the handler table */
    }

    frame.sprite = update_object_sprite_object_updateSprite(object);
    return frame;
}

/* t3_0xc7_80DE000(r5 = object) */
Next t3_0xc7_80DE000(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    ThrownObjectFrame frame = run_thrown_object_state(G(BattleObject, object));
    R0 = frame.sprite.r0, R1 = frame.sprite.next_collision_accumulator;
    SET_FLAGS_NZ(frame.sprite.zn_operand);
    R4 ^= (R4 ^ saved_r4) & -(u32)frame.started_throw; /* starting the throw keeps r4 */
    R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initThrownObject ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
ObjectFlip read_object_flip(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);

enum {
    THROWN_SPRITE_LOAD_FLAGS = 0x80,
    THROWN_SPRITE_CATEGORY = 0x0C,
    THROWN_SPRITE_INDEX = 0x4D,
    THROW_FRAMES = 20, /* flight time, also the object's timer */
};

/* Downward acceleration of the throw arc (negative 16.16 fixed point). */
#define THROW_GRAVITY_battle_initThrownObject 0xFFFF7778

/* Set up a thrown object: make it visible, load its sprite, start animation 0,
 * aim its arc at the target panel and enter the UPDATE state.
 * Returns the launch speeds. */
static ThrowSpeeds launch_thrown_object(BattleObject *object) {
    object->Flags |= OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(THROWN_SPRITE_LOAD_FLAGS, THROWN_SPRITE_CATEGORY, THROWN_SPRITE_INDEX,
                                   (ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);

    /* Start on animation 0 before loading and updating the sprite. */
    object->CurAnimAndCurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    sprite_update_frame((ObjectHeader *)object);

    /* Match the sprite's flip to the object's current facing. */
    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    /* The target panel is given in Param3 (column) and Param4 (row). */
    u32 panel_column = object->Param3;
    u32 panel_row = object->Param4;
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(panel_column, panel_row);

    /* Solve the arc from the object's position to the target at ground height. */
    ThrowSpeeds speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&object->XCoord, target.x, target.y, 0,
                                          THROW_FRAMES, THROW_GRAVITY_battle_initThrownObject);
    object->XVelocity = speeds.x;
    object->YVelocity = speeds.y;
    object->ZVelocity = speeds.z;

    object->Timer = THROW_FRAMES;
    object->CurState = CUR_STATE_UPDATE;
    return speeds;
}

/* battle_initThrownObject for callers that do not need the launch speeds. */
void init_thrown_object(BattleObject *object_addr) {
    launch_thrown_object(object_addr);
}

/* The original pushes and pops r4 and r6, so their entry values are restored. */
Next battle_initThrownObject(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    ThrowSpeeds speeds = launch_thrown_object(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_tickThrownObjectFrame_80DE080 ── */
void update_projectile_object(BattleObject *obj);

/* battle_tickThrownObjectFrame_80DE080: advance a thrown object by one frame
 * by running the projectile update (movement, gravity and expiry). */
void tick_thrown_object_frame(BattleObject *obj) {
    update_projectile_object(obj);
}

/* battle_tickThrownObjectFrame_80DE080(r5 = object) */
Next battle_tickThrownObjectFrame_80DE080(void) {
    u32 object = R5;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    tick_thrown_object_frame(G(BattleObject, object));
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_updateProjectileObject ── */
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
PlayerSearch search_player_actor(u32 alliance, u32 version);
void object_add_hp(BattleObject *object, s32 amount);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
InstalledBarrier install_barrier(u32 barrier_type, BattleObject *battle_object);
u32 set_target_field_to_8(Rec_set_target_field_to_8_target *target, u32 r1_unchanged);
LinkedSpawn_sub_80E0D98 spawn_and_link_child(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 *owner_slot);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    RECOVERY_FRAME_END = 0x80, /* frame flag at the end of the first animation */
    RECOVERY_FLY_ANIM = 1,
    RECOVERY_HIT_EFFECT = 6, /* effect parameter */
    RECOVERY_HP = 300,
    RECOVERY_BARRIER = 5, /* barrier type */
    RECOVERY_GRAVITY = -0x8888,
};

/* It has arrived: end it, and give the player of its side HP and a barrier with its picture. */
static void projectile_hit(BattleObject *object) {
    object->RelatedObject1Ptr->Flags = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    SpawnedBattleObject effect =
        spawn_effect_object_0_report(object->XCoord, object->YCoord, object->ZCoord, RECOVERY_HIT_EFFECT);

    PlayerSearch search = search_player_actor(object->Alliance, effect.neighbor_or_slot_mask);
    BattleObject *player = search.found.actor;
    object_add_hp(player, RECOVERY_HP);
    play_sound_effect(SOUND_UNK_8A, 0);
    InstalledBarrier barrier = install_barrier(RECOVERY_BARRIER, player);

    /* the place of the picture is made of leftovers */
    AIData *ai_data = player->AIDataPtr;
    u32 spawn_x = barrier.counter;
    if (ai_data->SubordinateObjectPtr != NULL) { /* the picture of the barrier before */
        spawn_x = set_target_field_to_8((Rec_set_target_field_to_8_target *)ai_data->SubordinateObjectPtr, spawn_x);
    }
    spawn_and_link_child(spawn_x, search.version, barrier.collision_data, RECOVERY_BARRIER, player,
                         (u32 *)&ai_data->SubordinateObjectPtr);
}

static void projectile_fly(BattleObject *object) {
    object->XCoord += object->XVelocity;
    object->YCoord += object->YVelocity;
    object->ZCoord += object->ZVelocity;
    object->ZVelocity += RECOVERY_GRAVITY;
    update_object_panels(object);
}

/* Per-frame update of an item that flies in an arc to the player until its timer runs out. */
void update_projectile_object(BattleObject *object) {
    if ((read_sprite_frame_params((ObjectHeader *)object).attr_flags & RECOVERY_FRAME_END) != 0) {
        object->CurAnimAndCurAnimCopy = RECOVERY_FLY_ANIM;
    }
    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left >= 0) {
        projectile_fly(object);
    } else {
        projectile_hit(object);
    }
}

/* battle_updateProjectileObject(r5 = battle object) */
Next battle_updateProjectileObject(void) {
    update_projectile_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3C7LinkedToR7_80DE112 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_CHILD_SPAWN_INDEX = 0xC7 /* type-3 object this function spawns */
};

/* The spawn position as the spawn leaves it; after a successful spawn the first
 * two hold the flag bit set on the child and the child's resulting flags. */

/* Spawn a type-3 child of the source object: copy its alliance, link the child
 * to the owner's flag byte, raise that flag, and let the child keep updating
 * during time stop. */
SpawnType3C7Outcome spawn_type3_c7_linked_child(u32 x, u32 y, u32 z, u32 params, BattleObject *source, u8 *owner_flag) {
    SpawnedBattleObject spawned = spawn_type3(LINKED_CHILD_SPAWN_INDEX, x, y, z, params);
    SpawnType3C7Outcome result = {spawned.list_head_or_slot_map, spawned.neighbor_or_slot_mask, spawned.z_or_pool_end};

    if (spawned.object == 0) {
        return result;
    }

    BattleObject *child = spawned.object;
    child->Alliance = source->Alliance;
    child->RelatedObject1Ptr = (BattleObject *)owner_flag;
    *owner_flag = 1;

    ObjectHeader *header = (ObjectHeader *)child;
    u8 flags = header->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    header->Flags = flags;

    result.x_or_flag_bit = OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    result.y_or_flags = flags;
    return result;
}

/* battleObject_spawnType3C7LinkedToR7_80DE112: r1-r4 are the spawn arguments, r5 the source object, r7 the owner flag pointer. */
Next battleObject_spawnType3C7LinkedToR7_80DE112(void) {
    u32 source = R5;
    SpawnType3C7Outcome result = spawn_type3_c7_linked_child(R1, R2, R3, R4, G(BattleObject, source), G(u8, R7));
    R1 = result.x_or_flag_bit;
    R2 = result.y_or_flags;
    R3 = result.z;
    R5 = source;
    RETURN_TO_CALLER();
}
