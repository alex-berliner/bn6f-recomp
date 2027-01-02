/*
 * battle/objects/thrown_objects.c
 * UNSURE: The object of HeadyA, and four flying or thrown objects that hit where they land.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xa2_80D954C ── */
/* the handlers of off_80D9560 (typed functions, called directly) */
void init_collision_body_state(BattleObject *object);
void relay_damage_update(BattleObject *relay, u32 r8);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Run this battle object's handler for its current state:
 * initialise the collision body, relay damage updates, or destroy the object.
 * CurState is a byte offset into the handler table (0, 4 or 8). */
static void run_collision_body_state(BattleObject *object, u32 arg8) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_collision_body_state(object);
        break;
    case CUR_STATE_UPDATE:
        relay_damage_update(object, arg8);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf000b510) */
        break;
    }
}

/* t3_0xa2_80D954C(r5 = battle object) */
Next t3_0xa2_80D954C(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    run_collision_body_state(G(BattleObject, R5), R8);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_initCollisionBodyState ── */
void copy_panel_pos_from_related(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);

enum {
    BODY_SELF_TYPE = 0x39, /* collision types of itself and its targets */
    BODY_TARGET_TYPE = 2,
    BODY_HIT_MODIFIER = 3,
    BODY_NO_HIT_EFFECT = 0xFF,
};

/* Sets up the invisible body that stands for its related object on the panels: same panel, collision region
 * from Param1. ExtraByte6a and ExtraByte6b keep the panel. Without free collision data it frees itself. */
void init_collision_body_state(BattleObject *body) {
    copy_panel_pos_from_related(body);
    set_coordinates_from_panels(body);

    CollisionData *collision = create_collision_data(body).data;
    if (collision == NULL) {
        release_battle_object_memory(body);
        return;
    }
    setup_collision_data(collision, body, body, BODY_SELF_TYPE, BODY_TARGET_TYPE, BODY_HIT_MODIFIER);
    u32 region = body->Param1;
    collision->Region = region;
    set_collision_hit_effect(body, BODY_NO_HIT_EFFECT);
    present_collision_data(body);
    body->ExtraByte6a = body->PanelX;
    body->ExtraByte6b = body->PanelY;
    body->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initCollisionBodyState(r5 = battle object) */
Next battle_initCollisionBodyState(void) {
    u32 saved_r4 = R4;
    init_collision_body_state(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_relayDamageUpdate ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 check_relay_flags(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void copy_panel_pos_from_related(BattleObject *obj_addr);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object);
u32 refresh_collision_on_panel_x_change(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    /* Collision flags that make the relay drop its collision region before re-adding it. */
    RELAY_CLEAR_REGION_FLAGS = 0xC000000
};

/* Damage handling result when the hit brings HP to zero or below. */
#define DAMAGE_RESULT_DEFEATED 0xFFFFFFFF

/* Pass the HP lost by the relay object on to the real object behind it (two RelatedObject1
 * links away), clamping the real HP at zero. The relay's HP as of the previous update is kept
 * in ExtraHalf68. */
static void relay_pass_on_hp_loss(BattleObject *relay) {
    u32 new_hp = relay->HP;
    u32 old_hp = relay->ExtraHalf68;
    BattleObject *target;
    s32 target_hp;

    relay->ExtraHalf68 = new_hp;

    target = relay->RelatedObject1Ptr->RelatedObject1Ptr;
    target_hp = target->HP - (old_hp - new_hp);
    if (target_hp < 0) {
        target_hp = 0;
    }
    target->HP = target_hp;
}

/* Per-frame damage update of a relay object: it takes hits for another object and forwards
 * the damage to it. The relay is destroyed when the battle is over, the relay flags say so,
 * or damage handling reports defeat (which also zeroes the real object's HP).
 * r8 is not used. */
void relay_damage_update(BattleObject *relay, u32 r8) {
    u32 collision_flags;
    u32 old_panel_x;

    remove_collision_data_object_removeCollisionData(relay);
    spawn_collision_effect(relay);

    if (check_battle_over().result != 0 || check_relay_flags(relay) != 0) {
        clear_collision_region_object_clearCollisionRegion(relay);
        present_collision_data(relay);
        relay->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    collision_flags = relay->CollisionDataPtr->FlagsFromCollision;
    if (collision_flags & RELAY_CLEAR_REGION_FLAGS) {
        clear_collision_region_object_clearCollisionRegion(relay);
    }

    /* follow the related object's panel position */
    copy_panel_pos_from_related(relay);
    set_coordinates_from_panels(relay);
    old_panel_x = update_collision_panels_object_updateCollisionPanels(relay).old_x;

    if (basic_handle_battle_object_damage(0, old_panel_x, relay).result == DAMAGE_RESULT_DEFEATED) {
        BattleObject *target = relay->RelatedObject1Ptr->RelatedObject1Ptr;

        target->HP = 0;
        clear_collision_region_object_clearCollisionRegion(relay);
        relay->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    } else {
        relay_pass_on_hp_loss(relay);
        refresh_collision_on_panel_x_change(relay);
    }

    present_collision_data(relay);
}

/* battle_relayDamageUpdate(r4, r5 = relay object, r7, r8) */
Next battle_relayDamageUpdate(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    relay_damage_update(G(BattleObject, R5), R8);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_refreshCollisionOnPanelXChange ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_object_refreshCollisionOnPanelXChange(u32 region,
                                                                                       BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* Object byte holding the panel column its collision region was last set up for. */
#define OBJECT_COLLISION_PANEL_X 0x6A

/* If the object has changed panel column, remember the new one and refresh its
 * collision region. Returns r1 as the original leaves it: the field offset when
 * nothing changed, otherwise what object_setCollisionRegion returns. */
u32 refresh_collision_on_panel_x_change(BattleObject *object) {
    u8 panel_x = object->PanelX;
    u8 collision_panel_x = object->ExtraByte6a;

    if (panel_x == collision_panel_x) {
        return OBJECT_COLLISION_PANEL_X;
    }

    object->ExtraByte6a = panel_x;
    return call_object_setCollisionRegion_object_refreshCollisionOnPanelXChange(1, object);
}

/* object_refreshCollisionOnPanelXChange(r5 = battle object) -> r1 */
Next object_refreshCollisionOnPanelXChange(void) {
    R1 = refresh_collision_on_panel_x_change(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnA2FromSource ── */
/* Battle object index of the type-3 object spawned here */
enum { SPAWNED_OBJECT_INDEX_object_spawnA2FromSource = 0xA2 };

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn the type-3 battle object 0xA2 on behalf of `source`, then give it its extra vars,
 * HP, the source's alliance and facing, a link back to the source and its damage word.
 * The second extra var and the HP are also handed to the spawner as its X and Y.
 * Returns the new object, or 0 if it could not be spawned. */
u32 spawn_a2_from_source(u32 extraVar0, u32 extraVar1, u32 hp, u32 spawnZ, u32 spawnParams, BattleObject *source,
                         u32 damage) {
    SpawnedBattleObject spawned =
        spawn_type3(SPAWNED_OBJECT_INDEX_object_spawnA2FromSource, extraVar1, hp, spawnZ, spawnParams);

    if (spawned.object != NULL) {
        BattleObject *object = spawned.object;

        object->ExtraWord60 = extraVar0;
        object->ExtraWord64 = extraVar1;
        object->HP = hp;
        object->MaxHP = hp;
        object->ExtraHalf68 = hp; /* third copy of the starting HP */
        object->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
        object->RelatedObject1Ptr = source;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return (uintptr_t)spawned.object;
}

/* object_spawnA2FromSource(r0 = extra var 0, r1 = extra var 1, r2 = HP, r3, r4 = spawner args,
 * r5 = source object, r6 = damage) -> r0 = new object or 0; r5 stays the source object */
Next object_spawnA2FromSource(void) {
    u32 source = R5;
    R0 = spawn_a2_from_source(R0, R1, R2, R3, R4, G(BattleObject, source), R6);
    R5 = source; /* the caller keeps its source object in r5 */
    RETURN_TO_CALLER();
}

/* ── sub_80D967C_setWordAt8To8_80D967C ── */
/*
 * sub_80D967C_setWordAt8To8_80D967C: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D967C-080D9682
 * THUMB, bn6f asm31.s:78358). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D967C_typed) */
static Next L_sub_80D967C_setWordAt8To8_80D967C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080D967C: mov r1, #8 */
    r1 = 8;
    /* 080D967E: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
    /* 080D9680: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80D967C_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_80D967C_setWordAt8To8_80D967C);
    LR = return_address;
}

/*
 * sub_80D967C_setWordAt8To8_80D967C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80D967C_setWordAt8To8_80D967C(void) {
    sub_80D967C_typed(R0);
    return DONE;
}

/* ── battle_copyPanelPosFromRelated ── */
/* Snap this object onto the same panel as its related (parent) object. */
void copy_panel_pos_from_related(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;

    obj->PanelX = related->PanelX;
    obj->PanelY = related->PanelY;
}

/* battle_copyPanelPosFromRelated(r5 = battle object) */
Next battle_copyPanelPosFromRelated(void) {
    copy_panel_pos_from_related(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_checkRelayFlags ── */
/* The object's ExtraVars, layout as this function uses it. */
typedef struct {
    u32 *RelayFlags; /* flag word being watched */
    u32 RelayMask;   /* which of those flags count for this object */
} RelayVars;

/* Returns 1 if any relay flag selected by the object's mask is set, else 0. */
u32 check_relay_flags(BattleObject *object) {
    RelayVars *vars = (RelayVars *)object->ExtraVars;
    u32 flags = *vars->RelayFlags;

    return (flags & vars->RelayMask) != 0;
}

/* battle_checkRelayFlags(r5 = battle object) -> r0 */
Next battle_checkRelayFlags(void) {
    R0 = check_relay_flags(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0xa1_80D96A4 ── */
/*
 * t3_0xa1_80D96A4: Per-frame state dispatcher for one battle object. It runs one of two unnamed state handlers
 * or the generic destructor, then ticks the object's sprite animation.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D96A4-080D96C8
 * THUMB, bn6f asm31.s:78399). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v r0
 * r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t3_0xa1_80D96A4_typed) */
static Next L_t3_0xa1_80D96A4(void) {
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
L_080D96A4:;
    /* 080D96A4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D96A6: ldr r1, off_80D96B8 // =off_80D96BC */
    r1 = A_off_80D96BC;
    /* 080D96A8: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080D96AA: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080D96AC: mov lr, pc */
    lr = 0x80D96B0;
    /* 080D96AE: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80D96B0, 0)) {
            RET_MISMATCH(0x80D96B0);
        }
    }
    /* 080D96B0: bl object_updateSprite */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D96B4 | 1u;
        CALL_LEAF(object_updateSprite, 0x80D96B4);
        SYNC_CHECK(0x80D96B4, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80D96B4);
    }
    /* 080D96B4: pop {pc} */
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
static u32 t3_0xa1_80D96A4_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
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
    run(L_t3_0xa1_80D96A4);
    LR = return_address;
    return R0;
}

/*
 * t3_0xa1_80D96A4(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t3_0xa1_80D96A4(void) {
    R0 = t3_0xa1_80D96A4_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_initFallingLaunch_80D96C8 ── */
/*
 * object_initFallingLaunch_80D96C8: Proposed name: object_initFallingLaunch_80D96C8. Loads and sets up the
 * object's sprite and position, derives Z, X and their velocities from the timer and facing, spawns an effect,
 * sets the state to UPDATE, and calls battle_fallingObjectLand once.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D96C8-080D9746
 * THUMB, bn6f asm31.s:78420). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_initFallingLaunch_80D96C8_typed) */
static Next L_object_initFallingLaunch_80D96C8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR;
L_080D96C8:;
    /* 080D96C8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D96CA: mov r1, #0x10 */
    r1 = 0x10;
    /* 080D96CC: mov r2, #0x4d */
    r2 = 0x4D;
    /* 080D96CE: mov r0, #0x80 */
    r0 = 0x80;
    /* 080D96D0: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5) LR = (u32)0x80D96D4 | 1u;
        CALL_LEAF(sprite_load, 0x80D96D4);
        SYNC_CHECK(0x80D96D4, R4, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80D96D4);
    }
    /* 080D96D4: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R4, R5) LR = (u32)0x80D96D8 | 1u;
        CALL_LEAF(sprite_noShadow, 0x80D96D8);
        SYNC_CHECK(0x80D96D8, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x80D96D8);
    }
    /* 080D96D8: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D96DA: mov r1, #2 */
    r1 = 2;
    /* 080D96DC: orr r0, r1 */
    r0 = r0 | r1;
    /* 080D96DE: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080D96E0: mov r0, #0 */
    r0 = 0;
    /* 080D96E2: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080D96E4: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 080D96E6: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x80D96EA | 1u;
        CALL_LEAF(sprite_setAnimation, 0x80D96EA);
        SYNC_CHECK(0x80D96EA, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x80D96EA);
    }
    /* 080D96EA: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80D96EE | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80D96EE);
        SYNC_CHECK(0x80D96EE, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80D96EE);
    }
    /* 080D96EE: mov r0, #0 */
    r0 = 0;
    /* 080D96F0: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x80D96F4 | 1u;
        CALL_LEAF(sprite_setPalette, 0x80D96F4);
        SYNC_CHECK(0x80D96F4, R1, R2, R4, R5);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D96F4);
    }
    /* 080D96F4: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5) LR = (u32)0x80D96F8 | 1u;
        CALL_LEAF(object_getFlip, 0x80D96F8);
        SYNC_CHECK(0x80D96F8, R2, R3, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D96F8);
    }
    /* 080D96F8: bl sprite_setFlip */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80D96FC | 1u;
        CALL_LEAF(sprite_setFlip, 0x80D96FC);
        SYNC_CHECK(0x80D96FC, R4, R5);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D96FC);
    }
    /* 080D96FC: ldrh r0, [r5,#oBattleObject_Param3] */
    r0 = LD16(r5 + oBattleObject_Param3);
    /* 080D96FE: strh r0, [r5,#oBattleObject_PanelXY] */
    ST16(r5 + oBattleObject_PanelXY, r0);
    /* 080D9700: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R3, R4, R5) LR = (u32)0x80D9704 | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80D9704);
        SYNC_CHECK(0x80D9704, R3, R4, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80D9704);
    }
    /* 080D9704: ldr r0, dword_80D9838 // =0x3c0000 */
    r0 = 0x3C0000;
    /* 080D9706: ldr r1, dword_80D983C // =0x190000 */
    r1 = 0x190000;
    /* 080D9708: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080D970A: str r1, [r5,#oBattleObject_Z] */
    ST32(r5 + oBattleObject_Z, r1);
    /* 080D970C: ldrb r1, [r5,#oBattleObject_Param1] */
    r1 = LD8(r5 + oBattleObject_Param1);
    /* 080D970E: strh r1, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r1);
    /* 080D9710: svc 6 */
    SWI(6);
    /* 080D9712: str r0, [r5,#oBattleObject_ZVelocity] */
    ST32(r5 + oBattleObject_ZVelocity, r0);
    /* 080D9714: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5) LR = (u32)0x80D9718 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80D9718, R2, R3, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D9718);
    }
    /* 080D9718: ldr r1, dword_80D9838 // =0x3c0000 */
    r1 = 0x3C0000;
    /* 080D971A: mul r1, r0 */
    r1 = r1 * r0;
    /* 080D971C: ldr r2, [r5,#oBattleObject_X] */
    r2 = LD32(r5 + oBattleObject_X);
    /* 080D971E: sub r2, r2, r1 */
    r2 = r2 - r1;
    /* 080D9720: ldr r3, dword_80D9840 // =0x140000 */
    r3 = 0x140000;
    /* 080D9722: mul r3, r0 */
    r3 = r3 * r0;
    /* 080D9724: sub r2, r2, r3 */
    r2 = r2 - r3;
    /* 080D9726: str r2, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r2);
    /* 080D9728: mov r0, r1 */
    r0 = r1;
    /* 080D972A: ldrh r1, [r5,#oBattleObject_Timer] */
    r1 = LD16(r5 + oBattleObject_Timer);
    /* 080D972C: svc 6 */
    SWI(6);
    /* 080D972E: str r0, [r5,#oBattleObject_XVelocity] */
    ST32(r5 + oBattleObject_XVelocity, r0);
    /* 080D9730: mov r0, #0x34 */
    r0 = 0x34;
    /* 080D9732: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080D9734: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080D9736: mov r4, #0x15 */
    r4 = 0x15;
    /* 080D9738: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80D973C | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x80D973C);
        SYNC_CHECK(0x80D973C, R5);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D973C);
    }
    /* 080D973C: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    /* 080D973E: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080D9740: bl battle_fallingObjectLand */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80D9744 | 1u;
        CALL_LEAF(battle_fallingObjectLand, 0x80D9744);
        SYNC_CHECK(0x80D9744, R4, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D9744);
    }
    /* 080D9744: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_initFallingLaunch_80D96C8_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_object_initFallingLaunch_80D96C8);
    LR = return_address;
    return R0;
}

/*
 * object_initFallingLaunch_80D96C8(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next object_initFallingLaunch_80D96C8(void) {
    R0 = object_initFallingLaunch_80D96C8_typed(R5);
    return DONE;
}

/* ── battleObject_tickActionOrEndOnBattleOver_80D9746 ── */
/*
 * battleObject_tickActionOrEndOnBattleOver_80D9746: Proposed name:
 * battleObject_tickActionOrEndOnBattleOver_80D9746. Per-frame tick. On battle over it spawns an effect, clears
 * the object's bit 0x2 flag and sets the state to DESTROY. Otherwise it skips the action during time stop, and
 * if neither applies it runs the current action from a handler table indexed by CurAction.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D9746-080D9788
 * THUMB, bn6f asm31.s:78478). Contract: inputs c v r2 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_tickActionOrEndOnBattleOver_80D9746_typed) */
static Next L_battleObject_tickActionOrEndOnBattleOver_80D9746(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        LR = lr;                                                                                                       \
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
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080D9746:;
    /* 080D9746: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D9748: bl battle_isBattleOver */
    {
        SYNC_SNAP(R2, R4, R5) LR = (u32)0x80D974C | 1u;
        CALL_LEAF(battle_isBattleOver, 0x80D974C);
        SYNC_CHECK(0x80D974C, R2, R4, R5);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D974C);
    }
    /* 080D974C: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080D9762;
    }
    /* 080D974E: bne loc_80D9762 */
    /* 080D9750: bl battle_isTimeStop */
    {
        SYNC_SNAP(R2, R3, R4, R5) LR = (u32)0x80D9754 | 1u;
        CALL_LEAF(battle_isTimeStop, 0x80D9754);
        SYNC_CHECK(0x80D9754, R2, R3, R4, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x80D9754);
    }
    /* 080D9754: bne locret_80D9760 */
    if (COND_NE) {
        goto L_080D9760;
    }
    /* 080D9756: ldr r1, off_80D977C // =off_80D9780 */
    r1 = A_off_80D9780;
    /* 080D9758: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080D975A: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080D975C: mov lr, pc */
    lr = 0x80D9760;
    /* 080D975E: bx r1 */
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
        r2 = R2;
        r3 = R3;
        r4 = R4;
        r5 = R5;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80D9760, 0)) {
            RET_MISMATCH(0x80D9760);
        }
    }
L_080D9760:;
    /* 080D9760: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080D9762:;
    /* 080D9762: mov r0, #0x34 */
    r0 = 0x34;
    /* 080D9764: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080D9766: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080D9768: mov r4, #0x14 */
    r4 = 0x14;
    /* 080D976A: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80D976E | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x80D976E);
        SYNC_CHECK(0x80D976E, R5);
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D976E);
    }
    /* 080D976E: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D9770: mov r1, #2 */
    r1 = 2;
    /* 080D9772: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080D9774: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080D9776: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080D9778: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080D977A: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r2, r4,
 * r5, r6, r7, r8, r9, r11, r12, flag c, flag v, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_tickActionOrEndOnBattleOver_80D9746_typed(u32 a2, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                                                                  u32 a9, u32 a11, u32 a12, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battleObject_tickActionOrEndOnBattleOver_80D9746);
    LR = return_address;
    return R0;
}

/*
 * battleObject_tickActionOrEndOnBattleOver_80D9746(r2 = a2, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c
 * v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_tickActionOrEndOnBattleOver_80D9746(void) {
    R0 = battleObject_tickActionOrEndOnBattleOver_80D9746_typed(R2, R4, R5, R6, R7, R8, R9, R11, R12, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_fallingObjectLand ── */
/*
 * battle_fallingObjectLand: Per-frame airborne update: drifts X by XVelocity and Z by -ZVelocity, decrements
 * oBattleObject_Timer. On expiry reloads Timer to 10, sets CurAction=4 and phase=0. If the object's panel has
 * status bit 0x10 set, shakes the camera (mag 2, dur 0x18); otherwise sets CUR_STATE_DESTROY and spawns a
 * type-4 effect object copying fields from object+0x34. Either way, spawns an elemental damage collision region
 * on the object's panel.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D9788-080D97EC
 * THUMB, bn6f asm31.s:78518). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_fallingObjectLand_typed) */
static Next L_battle_fallingObjectLand(void) {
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
L_080D9788:;
    /* 080D9788: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080D978A: ldr r0, [r5,#oBattleObject_X] */
    r0 = LD32(r5 + oBattleObject_X);
    /* 080D978C: ldr r1, [r5,#oBattleObject_XVelocity] */
    r1 = LD32(r5 + oBattleObject_XVelocity);
    /* 080D978E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080D9790: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080D9792: ldr r0, [r5,#oBattleObject_Z] */
    r0 = LD32(r5 + oBattleObject_Z);
    /* 080D9794: ldr r1, [r5,#oBattleObject_ZVelocity] */
    r1 = LD32(r5 + oBattleObject_ZVelocity);
    /* 080D9796: sub r0, r0, r1 */
    r0 = r0 - r1;
    /* 080D9798: str r0, [r5,#oBattleObject_Z] */
    ST32(r5 + oBattleObject_Z, r0);
    /* 080D979A: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080D979C: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080D979E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080D97A0: bge locret_80D97EA */
    if (COND_GE) {
        goto L_080D97EA;
    }
    /* 080D97A2: mov r0, #0xa */
    r0 = 0xA;
    /* 080D97A4: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080D97A6: mov r0, #4 */
    r0 = 4;
    /* 080D97A8: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080D97AA: mov r0, #0 */
    r0 = 0;
    /* 080D97AC: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080D97AE: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080D97B0: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080D97B2: bl object_getPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80D97B6 | 1u;
        CALL_LEAF(object_getPanelParameters, 0x80D97B6);
        SYNC_CHECK(0x80D97B6, R4, R5, R6, R7);
        r0 = R0;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D97B6);
    }
    /* 080D97B6: mov r1, #0x10 */
    r1 = 0x10;
    /* 080D97B8: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_080D97CE;
    }
    /* 080D97BA: bne loc_80D97CE */
    /* 080D97BC: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    /* 080D97BE: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080D97C0: mov r0, #0x34 */
    r0 = 0x34;
    /* 080D97C2: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080D97C4: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080D97C6: mov r4, #0x14 */
    r4 = 0x14;
    /* 080D97C8: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80D97CC | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x80D97CC);
        SYNC_CHECK(0x80D97CC, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80D97CC);
    }
    /* 080D97CC: b loc_80D97D6 */
    goto L_080D97D6;
L_080D97CE:;
    /* 080D97CE: mov r0, #2 */
    r0 = 2;
    /* 080D97D0: mov r1, #0x18 */
    r1 = 0x18;
    nz = r1;
    /* 080D97D2: bl camera_initShakeEffect_80302a8 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80D97D6 | 1u;
        CALL_LEAF(camera_initShakeEffect_80302a8, 0x80D97D6);
        SYNC_CHECK(0x80D97D6, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80D97D6);
    }
L_080D97D6:;
    /* 080D97D6: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080D97D8: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080D97DA: mov r3, #0x10 */
    r3 = 0x10;
    /* 080D97DC: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080D97DE: ldr r4, dword_80D9844 // =0xb050001 */
    r4 = 0xB050001;
    /* 080D97E0: ldrb r2, [r5,#oBattleObject_Element] */
    r2 = LD8(r5 + oBattleObject_Element);
    /* 080D97E2: ldr r6, [r5,#oBattleObject_DamageAndStaminaDamageCounterDisabler] */
    r6 = LD32(r5 + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    /* 080D97E4: ldr r7, dword_80D9848 // =0x1180003 */
    r7 = 0x1180003;
    /* 080D97E6: bl object_spawnCollisionRegion */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80D97EA | 1u;
        CALL_LEAF(object_spawnCollisionRegion, 0x80D97EA);
        SYNC_CHECK(0x80D97EA, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D97EA);
    }
L_080D97EA:;
    /* 080D97EA: pop {r4,r6,r7,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_fallingObjectLand_typed(u32 battle_object_pointer) {
    R5 = battle_object_pointer;
    u32 return_address = LR;
    run(L_battle_fallingObjectLand);
    LR = return_address;
    return R0;
}

/*
 * battle_fallingObjectLand(r5 = battle_object_pointer) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_fallingObjectLand(void) {
    R0 = battle_fallingObjectLand_typed(R5);
    return DONE;
}

/* ── object_blinkAndDestroyByTimer ── */
/*
 * object_blinkAndDestroyByTimer: Blinks a battle object (toggles oObjectHeader_Flags bit 0x2 based on
 * oBattleObject_Timer bit 1) each frame, decrements the timer, and when it underflows clears the flag and sets
 * CUR_STATE_DESTROY to remove the object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D97EC-080D981C
 * THUMB, bn6f asm31.s:78575). Contract: inputs r5 lr; outputs nz c v r0 r1 r4 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_blinkAndDestroyByTimer_typed) */
static Next L_object_blinkAndDestroyByTimer(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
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
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080D97EC:;
    /* 080D97EC: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080D97EE: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D97F0: mov r1, #2 */
    r1 = 2;
    /* 080D97F2: orr r0, r1 */
    r0 = r0 | r1;
    /* 080D97F4: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080D97F6: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080D97F8: mov r1, #2 */
    r1 = 2;
    /* 080D97FA: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_080D9806;
    }
    /* 080D97FC: bne loc_80D9806 */
    /* 080D97FE: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D9800: mov r1, #2 */
    r1 = 2;
    /* 080D9802: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080D9804: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
L_080D9806:;
    /* 080D9806: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080D9808: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080D980A: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080D980C: bge locret_80D981A */
    if (COND_GE) {
        goto L_080D981A;
    }
    /* 080D980E: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D9810: mov r1, #2 */
    r1 = 2;
    /* 080D9812: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080D9814: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080D9816: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080D9818: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080D981A:;
    /* 080D981A: pop {r4,r6,r7,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_blinkAndDestroyByTimer_typed(u32 battle_object_header) {
    R5 = battle_object_header;
    u32 return_address = LR;
    run(L_object_blinkAndDestroyByTimer);
    LR = return_address;
    return R0;
}

/*
 * object_blinkAndDestroyByTimer(r5 = battle_object_header) -> r0. The other results its contract lists (nz c v
 * r1 r4 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next object_blinkAndDestroyByTimer(void) {
    R0 = object_blinkAndDestroyByTimer_typed(R5);
    return DONE;
}

/* ── battleObject_spawnType3A1_80D981C ── */
/*
 * battleObject_spawnType3A1_80D981C: Proposed name: aiAttack_spawnStrikeObjectFromOwner_80D981C. Spawns a strike object with type id
 * 0xA1 that copies the owner's alliance and direction flip and takes the owner's damage counter setting.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D981C-080D984C
 * THUMB, bn6f asm31.s:78607). Contract: inputs r1 r2 r3 r4 r5 r6 lr; outputs r1 r2 r3 r5 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D981C_typed) */
static Next L_battleObject_spawnType3A1_80D981C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080D981C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D981E: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080D9820: mov r0, #0xa1 */
    r0 = 0xA1;
    /* 080D9822: bl object_spawnType3 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x80D9826 | 1u;
        CALL_LEAF(object_spawnType3, 0x80D9826);
        SYNC_CHECK(0x80D9826, R6);
        r1 = R1;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80D9826);
    }
    /* 080D9826: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080D9828: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080D982A: beq locret_80D9836 */
    if (COND_EQ) {
        goto L_080D9836;
    }
    /* 080D982C: ldrh r1, [r5,#oBattleObject_AllianceAndDirectionFlip] */
    r1 = LD16(r5 + oBattleObject_AllianceAndDirectionFlip);
    /* 080D982E: strh r1, [r0,#oBattleObject_AllianceAndDirectionFlip] */
    ST16(r0 + oBattleObject_AllianceAndDirectionFlip, r1);
    /* 080D9830: mov r1, #0x40 */
    r1 = 0x40;
    /* 080D9832: strb r1, [r0,#oBattleObject_Element] */
    ST8(r0 + oBattleObject_Element, r1);
    /* 080D9834: str r6, [r0,#oBattleObject_DamageAndStaminaDamageCounterDisabler] */
    ST32(r0 + oBattleObject_DamageAndStaminaDamageCounterDisabler, r6);
L_080D9836:;
    /* 080D9836: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r1, r2,
 * r3, r4, r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80D981C_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battleObject_spawnType3A1_80D981C);
    LR = return_address;
}

/*
 * battleObject_spawnType3A1_80D981C(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6) -> nothing. The other results its contract
 * lists (r1 r2 r3 r5 r7) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battleObject_spawnType3A1_80D981C(void) {
    sub_80D981C_typed(R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── t3_0xa3_80D984C ── */
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
void init_moving_attack_on_panel(BattleObject *obj, u32 first_update_value);
void process_object_collision(BattleObject *object, u32 carried_value, u32 anim_index);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Runs the current state's handler for one battle object, then refreshes its sprite. */
static void update_battle_object_state_t3_0xa3_80D984C(BattleObject *object, u32 first_update_value, u32 anim_index,
                                                       u32 frame_data, u32 carry_overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_moving_attack_on_panel(object, first_update_value);
        break;
    case CUR_STATE_UPDATE:
        process_object_collision(object, first_update_value, anim_index);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        break; /* no handler: the state table has only these three entries */
    }
    update_object_sprite_frame(object, anim_index, frame_data, carry_overflow);
}

/* t3_0xa3_80D984C: 080D984C-080D9870 THUMB, bn6f asm31.s:78638 */
Next t3_0xa3_80D984C(void) {
    u32 saved_r4 = R4;
    /* The original pushes lr on entry and pops it as the return address,
     * so the caller's lr must be restored after the internal calls. */
    u32 return_lr = LR;
    update_battle_object_state_t3_0xa3_80D984C(
        G(BattleObject, R5), R4, R2, R3, ((u32)CARRY_FLAG() << 31) | ((u32)(CARRY_FLAG() != OVERFLOW_FLAG()) << 30));
    LR = return_lr;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initMovingAttackOnPanel_80D9870 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
void process_object_collision(BattleObject *object, u32 carried_value, u32 anim_index);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ATTACK_SPRITE_LOAD_FLAGS = 0x80,
    ATTACK_SPRITE_CATEGORY = 0x10,
    ATTACK_SPRITE_INDEX = 0,
    ANIMS_PER_PARAM = 2,
    ATTACK_X_SPEED = 0xA0000,
    ATTACK_SELF_COLLISION_TYPE = 0xE,
    ATTACK_TARGET_COLLISION_TYPE = 0xF,
    ATTACK_HIT_MODIFIER = 3,
    ATTACK_HIT_EFFECT_battleObject_initMovingAttackOnPanel_80D9870 = 2,
    ATTACK_SOUND_EFFECT = 0x112
};

/* Set up a moving attack that travels across panels: load its sprite and animation,
 * face it, give it an x velocity, place it on its panel, then build and show its
 * collision data. If no collision data could be made, free the object instead. */
void init_moving_attack_on_panel(BattleObject *obj, u32 first_update_value) {
    ObjectHeader *header = (ObjectHeader *)obj;

    load_object_sprite_sprite_load(ATTACK_SPRITE_LOAD_FLAGS, ATTACK_SPRITE_CATEGORY, ATTACK_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);

    /* Show the object and pick its animation from its first parameter. */
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    u8 anim = obj->Param1 * ANIMS_PER_PARAM;
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* Face the sprite and set its x velocity towards the enemy side. */
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);
    u32 direction = get_alliance_direction_object_getEnemyDirection(obj).direction;
    obj->XVelocity = direction * ATTACK_X_SPEED;

    set_coordinates_from_panels(obj);

    /* Without a free collision data slot the attack cannot exist: free the object. */
    CollisionAlloc collision = create_collision_data(obj);
    if (collision.data == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    /* Set up, configure and present the collision data. */
    u32 frozen_self_flags = ATTACK_TARGET_COLLISION_TYPE;
    setup_collision_data_reporting_frozen_flags(collision.data, obj, obj, ATTACK_SELF_COLLISION_TYPE,
                                                ATTACK_TARGET_COLLISION_TYPE, ATTACK_HIT_MODIFIER, &frozen_self_flags);
    set_collision_hit_effect(obj, ATTACK_HIT_EFFECT_battleObject_initMovingAttackOnPanel_80D9870);
    present_collision_data(obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* Run the first update, then play the attack's sound. */
    process_object_collision(obj, first_update_value, frozen_self_flags);
    play_sound_effect(ATTACK_SOUND_EFFECT, frozen_self_flags);
}

/* battleObject_initMovingAttackOnPanel_80D9870(r5 = object, r4) */
Next battleObject_initMovingAttackOnPanel_80D9870(void) {
    u32 saved_r4 = R4;
    /* The original pushes r7 on entry and pops it on every return, so r7 comes back unchanged. */
    u32 saved_r7 = R7;
    init_moving_attack_on_panel(G(BattleObject, R5), R4);
    R7 = saved_r7;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateType3A3_80D98E8 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void explode_and_self_destruct(BattleObject *object);
u32 latch_anim_flag_and_hit_interrupt(BattleObject *obj, u32 animIndex);
PanelAdvanceResult advance_x_and_destroy_on_bad_panel(BattleObject *object, u32 carried_value);

/* Collision-result flags that make this object explode at once. */
#define COLLISION_FLAG_MASK 0x0C800000u

/* CurAction values handled by this object. */
enum { ACTION_LATCH_ANIM_AND_INTERRUPT = 0, ACTION_ADVANCE_X = 4, ACTION_EXPLODE = 8 };

/* Clear the object's collision region and blow the object up. */
static void clear_collision_and_explode(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    explode_and_self_destruct(object);
}

/* Per-frame update: handle the object's collision, run its current action, then keep the
 * collision present while the object stands on a valid panel. carried_value goes to the
 * advancing action, anim_index to the anim-latching action. */
void process_object_collision(BattleObject *object, u32 carried_value, u32 anim_index) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if ((object->CollisionDataPtr->FlagsFromCollision & COLLISION_FLAG_MASK) != 0) {
        clear_collision_and_explode(object);
        return;
    }

    /* Run the handler for the object's current action. */
    switch (object->CurAction) {
    case ACTION_LATCH_ANIM_AND_INTERRUPT:
        latch_anim_flag_and_hit_interrupt(object, anim_index);
        break;
    case ACTION_ADVANCE_X:
        advance_x_and_destroy_on_bad_panel(object, carried_value);
        break;
    case ACTION_EXPLODE:
        explode_and_self_destruct(object);
        break;
    default:
        /* no handler for any other action */
        break;
    }

    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(object);
    if (panel.resultX == 0) {
        clear_collision_and_explode(object);
        return;
    }
    present_collision_data(object);
}

/* battleObject_updateType3A3_80D98E8: the last callee's registers and flags are left as they are. */
Next battleObject_updateType3A3_80D98E8(void) {
    u32 saved_r4 = R4;
    process_object_collision(G(BattleObject, R5), R4, R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_latchAnimFlagAndHitInterrupt ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* Frame-parameter bit that latches the animation. */
#define FRAME_PARAM_LATCH_ANIM_BIT 0x80
/* Hit-modifier bits that interrupt the current action. */
#define HIT_MODIFIER_INTERRUPT_MASK 0x3C
#define ANIM_LATCHED                2
#define ACTION_HIT_INTERRUPT        4

/* Latch the animation once the first frame's latch bit is seen, then
 * interrupt the action on a hit-modifier flag.
 * Returns the animation index read with the frame parameters, or the
 * passed-in value when they are not read (already latched). */
u32 latch_anim_flag_and_hit_interrupt(BattleObject *obj, u32 animIndex) {
    /* Not yet latched: check the frame parameters for the latch bit. */
    if (obj->Param1 == 0) {
        struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);
        animIndex = frame.anim_index;
        if ((frame.attr_flags & FRAME_PARAM_LATCH_ANIM_BIT) == 0) {
            return animIndex;
        }
        obj->CurAnim = ANIM_LATCHED;
        obj->Param1 = ANIM_LATCHED;
    }

    /* Hit check: an interrupting hit modifier restarts the action. */
    if ((obj->CollisionDataPtr->HitModifierFinal & HIT_MODIFIER_INTERRUPT_MASK) != 0) {
        obj->CurAction = ACTION_HIT_INTERRUPT;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return animIndex;
}

Next battle_latchAnimFlagAndHitInterrupt(void) {
    latch_anim_flag_and_hit_interrupt(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceXAndDestroyOnBadPanel_80D995C ── */
/* Direct calls to the typed functions of the callees. */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_FLAG_SUPPORTS_OBJECT = 0x10, /* panel parameter bit the object needs to keep moving */
    DESTROY_EFFECT_HEIGHT = 0xC << 16, /* the effect appears this far above the object (16.16) */
    DESTROY_EFFECT_PARAMS_battleObject_advanceXAndDestroyOnBadPanel_80D995C =
        0x14 /* effect parameters used for this object's destruction */
};

/* battleObject_advanceXAndDestroyOnBadPanel_80D995C: move the object by its X velocity. If it lands on
 * a panel with the required flag, refresh its panel position and collision record. Otherwise clear its
 * collision region, spawn an effect, and mark it destroyed.
 * The result holds, in declaration order, the value left over from the path taken (the old collision X,
 * or the effect's Y position) and the caller's value, handed back unchanged. */

PanelAdvanceResult advance_x_and_destroy_on_bad_panel(BattleObject *object, u32 preserved_value) {
    /* Advance X by the velocity and store it back. */
    u32 new_x = object->XVelocity + object->XCoord;
    object->XCoord = new_x;

    /* Convert the position to panel coordinates and read the panel's parameters. */
    u32 y = object->YCoord;
    PanelPosition_convertXYToPanelXY_800E258 panel = position_to_panel(new_x, y);
    u32 panel_flags = find_panel_parameters(panel.column, panel.row).flags;

    if ((panel_flags & PANEL_FLAG_SUPPORTS_OBJECT) != 0) {
        /* Still on a valid panel: refresh the collision panels. */
        update_object_panels(object);
        u32 old_collision_x = update_collision_panels_object_updateCollisionPanels(object).old_x;
        return (PanelAdvanceResult){old_collision_x, preserved_value};
    }

    /* Bad panel: clear the collision region and spawn the destruction effect. */
    clear_collision_region_object_clearCollisionRegion(object);

    u32 effect_x = object->XCoord;
    u32 effect_y = object->YCoord;
    u32 effect_z = object->ZCoord + DESTROY_EFFECT_HEIGHT;
    spawn_effect_object_0(effect_x, effect_y, effect_z,
                          DESTROY_EFFECT_PARAMS_battleObject_advanceXAndDestroyOnBadPanel_80D995C);

    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    /* Put the object into the destroy state. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    return (PanelAdvanceResult){effect_y, preserved_value};
}

Next battleObject_advanceXAndDestroyOnBadPanel_80D995C(void) {
    u32 object = R5;
    PanelAdvanceResult res = advance_x_and_destroy_on_bad_panel(G(BattleObject, R5), R4);
    R4 = res.r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_explodeAndSelfDestruct ── */
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
u32 spawn_type4_object38(u32 arg1, u32 arg2, u32 arg3, u32 arg4);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_explodeAndSelfDestruct(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    EXPLOSION_VARIANCE = 0xF, /* random coordinate spread of each explosion */
    EXPLOSION_PARAM = 1,
    DESTROY_EFFECT_PARAM_battle_explodeAndSelfDestruct = 2,
    DESTROY_EFFECT_Z_OFFSET = 0x100000, /* 16.0 in 16.16 fixed point */
    DESTROY_SOUND_battle_explodeAndSelfDestruct = 0xD9,
};

/* Spawn one explosion with its x and z randomly jittered; y is used as is.
 * Returns what the explosion spawn hands back. */
static u32 spawn_jittered_explosion_battle_explodeAndSelfDestruct(u32 x, u32 y, u32 z) {
    /* The jitter only hands the kept values back; the last two are not used here. */
    VarianceResult jittered = add_random_variance_to_two_coords(x, z, EXPLOSION_VARIANCE, y, EXPLOSION_PARAM, 0, 0);
    return spawn_type4_object38(jittered.x, y, jittered.y, EXPLOSION_PARAM);
}

/* Blow up a battle object: two scattered explosions, one effect above it and a
 * sound, then hide it and switch it to the destroy state.
 * Returns what the second explosion spawn handed back. */
static u32 explode_object_and_get_last_spawn(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    /* Both explosions jitter around the position read before the first one. */
    spawn_jittered_explosion_battle_explodeAndSelfDestruct(x, y, z);
    u32 last_spawn = spawn_jittered_explosion_battle_explodeAndSelfDestruct(x, y, z);

    /* The position is read again for the effect. */
    x = object->XCoord;
    y = object->YCoord;
    z = object->ZCoord;
    spawn_effect_object_0(x, y, z + DESTROY_EFFECT_Z_OFFSET, DESTROY_EFFECT_PARAM_battle_explodeAndSelfDestruct);

    call_PlaySoundEffect_battle_explodeAndSelfDestruct(DESTROY_SOUND_battle_explodeAndSelfDestruct, y);

    object->Flags = object->Flags & ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return last_spawn;
}

void explode_and_self_destruct(BattleObject *object) {
    explode_object_and_get_last_spawn(object);
}

/* battle_explodeAndSelfDestruct(r5 = battle object) */
Next battle_explodeAndSelfDestruct(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 return_addr = LR;
    R7 = explode_object_and_get_last_spawn(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnA3SetupObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    A3_SPAWN_INDEX = 0xA3, /* type-3 object that this function spawns */
    A3_OBJECT_ELEMENT = 2  /* element given to the spawned object */
};

/* battle_spawnA3SetupObject (080D99EC): spawn object 0xA3, place it on a panel and copy the parent's
 * alliance onto it. If the spawn fails, nothing is written and panelX is returned; otherwise the
 * object's new header flags are returned. */
u32 setup_a3_object(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams, u32 damageWord,
                    BattleObject *parent) {
    SpawnedBattleObject spawn = spawn_type3(A3_SPAWN_INDEX, panelY, spawnY, spawnZ, spawnParams);

    if (spawn.object == NULL) {
        return panelX;
    }

    BattleObject *spawned = spawn.object;

    spawned->PanelX = panelX;
    spawned->PanelY = panelY;
    spawned->Element = A3_OBJECT_ELEMENT;
    spawned->DamageAndStaminaDamageCounterDisabler = damageWord;
    spawned->Alliance = parent->Alliance;

    u8 flags = spawned->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    spawned->Flags = flags;
    return flags;
}

/* battle_spawnA3SetupObject(r0 = panelX, r1 = panelY, r2, r3, r4, r5 = parent, r6 = damage word) */
Next battle_spawnA3SetupObject(void) {
    u32 parent = R5;
    R1 = setup_a3_object(R0, R1, R2, R3, R4, R6, G(BattleObject, parent));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t3_0xa4_80D9A50 ── */
void init_variant_object_battle_initVariantObject(BattleObject *obj, u32 arg6, u32 arg7, u32 arg8);
u32 thrown_projectile_hit(BattleObject *object, u32 param4, u32 param7, u32 param8);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Runs the thrown projectile's routine for its current state, then ticks its sprite. */
static void update_object_by_state_t3_0xa4_80D9A50(BattleObject *object, u32 hit_param, u32 init_arg, u32 effect_param,
                                                   u32 collision_param) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_variant_object_battle_initVariantObject(object, init_arg, effect_param, collision_param);
        break;
    case CUR_STATE_UPDATE:
        thrown_projectile_hit(object, hit_param, effect_param, collision_param);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        /* no handler for other states: out of domain */
        break;
    }
    /* the sprite ticker's pass-through values are not used by this function */
    update_object_sprite_frame(object, 0, 0, 0);
}

/* t3_0xa4_80D9A50: r5 = object */
Next t3_0xa4_80D9A50(void) {
    u32 object = R5, saved_r4 = R4;
    update_object_by_state_t3_0xa4_80D9A50(G(BattleObject, object), R4, R6, R7, R8);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initVariantObject ── */
/* Direct calls of the game functions it uses */
SpriteCollisionInit init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(u32 packed_anim,
                                                                                          u32 packed_collision,
                                                                                          BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
void set_hit_effect_from_element(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 thrown_projectile_hit(BattleObject *object, u32 param4, u32 param7, u32 param8);

/* One ROM record per variant, layout as this function uses it */
typedef struct {
    u8 unk_00[4];
    u8 Palette;
} VariantRecord;

enum {
    VARIANT_SPRITE_ANIM = 0x1001052,    /* packed sprite and animation selection */
    VARIANT_COLLISION_SETUP = 0xA050300 /* packed collision data setup */
};

/* Set up a variant object: pick its per-variant data, init its sprite and
 * collision, then apply the palette, mark it visible and run the projectile
 * hit handler. If sprite/collision setup fails, free the object instead.
 * Returns the object address the function ends with. */
static u32 init_variant_object(BattleObject *obj, u32 hit_effect_params, u32 effect_param, u32 collision_param) {
    u32 variant = obj->Param1;

    obj->ExtraWord60 = variant * sizeof(VariantRecord) + A_byte_80D9A20;

    if (init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(VARIANT_SPRITE_ANIM,
                                                                              VARIANT_COLLISION_SETUP, obj)
            .created == 0) {
        /* Sprite/collision setup failed: release the object */
        release_battle_object_memory(obj);
        return (uintptr_t)obj;
    }

    set_hit_effect_from_element(obj);
    clear_collision_region_object_clearCollisionRegion(obj);
    present_collision_data(obj);

    /* pointer field ExtraWord60 is still u32 */
    set_sprite_palette(((VariantRecord *)obj->VariantParams)->Palette, (ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return thrown_projectile_hit(obj, hit_effect_params, effect_param, collision_param);
}

/* Entry for C callers, which supply no hit effect parameters: the hit handler gets 0 */
void init_variant_object_battle_initVariantObject(BattleObject *obj, u32 init_arg, u32 effect_param,
                                                  u32 collision_param) {
    init_variant_object(obj, 0, effect_param, collision_param);
}

/* battle_initVariantObject: r4 r5 r7 r8 -> r5 */
Next battle_initVariantObject(void) {
    u32 hit_effect_params = R4;
    u32 return_address = LR;
    R5 = init_variant_object(G(BattleObject, R5), hit_effect_params, R7, R8);
    R4 = hit_effect_params;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_thrownProjectileHitHandler ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
DamageResult object_apply_damage(u32 r0, u32 r2, BattleObject *r5);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battleObject_throwProjectile(BattleObject *obj);
u32 step_reappear(BattleObject *obj);
u32 countdown_and_destroy(u32 incoming_value, u32 spawn_param_b, u32 spawn_param_c, BattleObject *object,
                          u32 extra_vars);

/* The three position words of a battle object, starting at its X (layout as this function uses it). */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} ProjectilePosition;

enum {
    /* Hit-flag mask: a collision carrying any of these bits destroys the projectile,
     * and the same mask is the damage argument passed to object_apply_damage. */
    HIT_FLAGS_MASK = 0xF800000,
    /* CurAction values: byte offsets of the projectile's step handlers. */
    STEP_THROW = 0,
    STEP_REAPPEAR = 4,
    STEP_COUNTDOWN = 8,
    /* spawn parameters of the effect shown when the battle is over */
    BATTLE_OVER_EFFECT_PARAMS = 0x14
};

/* Hide the projectile, take it out of its collision region and mark it as destroyed. */
static void destroy_thrown_projectile(BattleObject *object) {
    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Handles a thrown projectile that has hit something. Returns the projectile object. */
u32 thrown_projectile_hit(BattleObject *object, u32 init_value, u32 extra_vars, u32 collision_data) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    /* A hit carrying any masked collision flag destroys the projectile. */
    if ((object->CollisionDataPtr->FlagsFromCollision & HIT_FLAGS_MASK) != 0) {
        destroy_thrown_projectile(object);
        return (uintptr_t)object;
    }

    /* The countdown step takes damage first. A result of -1 destroys the projectile. */
    if (object->CurAction == STEP_COUNTDOWN) {
        DamageResult damage = object_apply_damage(0, HIT_FLAGS_MASK, object);
        if (damage.check_result + 1 == 0) {
            destroy_thrown_projectile(object);
            return (uintptr_t)object;
        }
    }

    /* Battle over: play the end effect at the projectile's position, then destroy it. */
    BattleOverResult battle = check_battle_over();
    if (battle.result != 0) {
        const ProjectilePosition *position = (const ProjectilePosition *)&object->X;
        spawn_effect_object_0(position->x, position->y, position->z, BATTLE_OVER_EFFECT_PARAMS);
        destroy_thrown_projectile(object);
        return (uintptr_t)object;
    }

    /* During time stop, just present the collision and leave the projectile alive. */
    if (battle_time_stop_flag() != 0) {
        present_collision_data(object);
        return (uintptr_t)object;
    }

    /* Otherwise run the handler for the current step, then present the collision. */
    switch (object->CurAction) {
    case STEP_THROW:
        battleObject_throwProjectile(object);
        break;
    case STEP_REAPPEAR:
        step_reappear(object);
        break;
    case STEP_COUNTDOWN:
        /* the countdown step is also given its own code address, as listed in the step table */
        countdown_and_destroy(thrown_projectile_steps[STEP_COUNTDOWN / sizeof(u32)], HIT_FLAGS_MASK,
                              (uintptr_t)battle.battleState, object, extra_vars);
        break;
    default:
        break; /* not a step of the handler table */
    }
    present_collision_data(object);
    return (uintptr_t)object;
}

Next battleObject_thrownProjectileHitHandler(void) {
    /* The callees change these registers, and the original leaves them as they were. */
    u32 entry_r4 = R4;
    u32 entry_r9 = R9;
    R5 = thrown_projectile_hit(G(BattleObject, R5), entry_r4, R7, R8);
    R4 = entry_r4;
    R9 = entry_r9;
    RETURN_TO_CALLER();
}

/* ── battleObject_throwProjectile_80D9B2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);
u32 set_panels_from_object(BattleObject *obj_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
PanelXY_convertBattleObjectXYToPanelXY_800E24C convert_battle_object_to_panel_xy(const BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);

typedef struct {
    u32 solid;
} call_object_isCurrentPanelSolid_result_battleObject_throwProjectile_80D9B2C;
u32 check_current_panel_solid(BattleObject *obj);
/* generated wrapper: object_isCurrentPanelSolid calls its typed function check_current_panel_solid directly (C values, no guest registers) */
static inline call_object_isCurrentPanelSolid_result_battleObject_throwProjectile_80D9B2C
call_object_isCurrentPanelSolid_battleObject_throwProjectile_80D9B2C(BattleObject *r5) {
    u32 result = check_current_panel_solid(r5);
    return (call_object_isCurrentPanelSolid_result_battleObject_throwProjectile_80D9B2C){result};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
void set_coordinates_from_panels(BattleObject *battleObject);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

/* Thrown-projectile update (battleObject_throwProjectile_80D9B2C). */

#define THROW_FLIGHT_FRAMES_battleObject_throwProjectile_80D9B2C 0x28        /* flight time: timer and arc argument */
#define THROW_GRAVITY                                            0xFFFFD000u /* added to Z velocity each frame */
#define PANEL_BLOCK_MASK_ALLIANCE0                               0x08000000u /* panel flags that block alliance 0 */
#define PANEL_BLOCK_MASK_OTHER                                   0x04000000u /* panel flags that block other alliances */
#define THROW_FLAG_VISIBLE                                       0x02 /* object flag cleared when the throw ends without landing */
#define IMPACT_EFFECT_PARAMS                                     1 /* parameters of the impact effect */

/* First frame of a throw: aim from the panel in Param3/Param4 and compute the arc. */
static void start_throw(BattleObject *obj) {
    u8 fromPanelX = obj->Param3;
    u8 fromPanelY = obj->Param4;
    PanelPos_object_getCoordinatesForPanels from = panel_to_screen_coords(fromPanelX, fromPanelY);

    /* the object's X/Y/Z position is the start of the arc */
    ThrowSpeeds speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&obj->XCoord, from.x, from.y, 0,
                                          THROW_FLIGHT_FRAMES_battleObject_throwProjectile_80D9B2C, THROW_GRAVITY);

    obj->XVelocity = speeds.x;
    obj->YVelocity = speeds.y;
    obj->ZVelocity = speeds.z;
    obj->Timer = THROW_FLIGHT_FRAMES_battleObject_throwProjectile_80D9B2C;
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
}

/* Move the object by its velocity; gravity reduces the Z velocity afterwards. */
static void advance_throw(BattleObject *obj) {
    u32 xVel = obj->XVelocity;
    u32 yVel = obj->YVelocity;
    u32 zVel = obj->ZVelocity;
    obj->XCoord = obj->XCoord + xVel;
    obj->YCoord = obj->YCoord + yVel;
    obj->ZCoord = obj->ZCoord + zVel;
    obj->ZVelocity = zVel + THROW_GRAVITY;
}

/* True if the panel under the projectile blocks it (the mask depends on alliance). */
static bool panel_blocks_landing(BattleObject *obj) {
    u8 panelX = obj->PanelX;
    u8 panelY = obj->PanelY;
    u32 panel = find_panel_parameters(panelX, panelY).flags;

    u32 blockMask = PANEL_BLOCK_MASK_ALLIANCE0;
    if (obj->Alliance != 0) {
        blockMask = PANEL_BLOCK_MASK_OTHER;
    }
    return (panel & blockMask) != 0;
}

/* Hit an empty or blocking panel: play the impact effect at the object's position. */
static void spawn_impact_effect(BattleObject *obj) {
    spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, IMPACT_EFFECT_PARAMS);
}

/* Landed on a valid, solid, unblocked panel: snap onto it and end the throw.
 * Returns the screen Y coordinate of that panel. */
static u32 land_projectile(BattleObject *obj) {
    set_collision_region_object_setCollisionRegion(obj, 1);
    set_coordinates_from_panels(obj);
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
    return obj->YCoord;
}

/* Release the reserved panel and mark the object for destruction.
 * Returns the flag bit it cleared. */
static u32 finish_throw(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    u8 futurePanelX = obj->FuturePanelX;
    u8 futurePanelY = obj->FuturePanelY;
    remove_panel_reserve(futurePanelX, futurePanelY, (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    obj->Flags &= ~OBJECT_FLAG_VISIBLE; /* object flag cleared when the throw ends without landing */
    return THROW_FLAG_VISIBLE;
}

/* The arc has ended: convert the position to panels and decide the outcome. */
static u32 resolve_landing(BattleObject *obj) {
    PanelXY_convertBattleObjectXYToPanelXY_800E24C landing = convert_battle_object_to_panel_xy(obj);

    obj->PanelX = landing.panel_x;
    obj->PanelY = landing.panel_y;
    CollisionData *collisionData = obj->CollisionDataPtr;
    collisionData->PanelX = landing.panel_x;
    collisionData->PanelY = landing.panel_y;

    if (panel_on_grid(landing.panel_x, landing.panel_y).valid != 0) {
        if (call_object_isCurrentPanelSolid_battleObject_throwProjectile_80D9B2C(obj).solid != 0 &&
            !panel_blocks_landing(obj)) {
            return land_projectile(obj);
        }
        spawn_impact_effect(obj);
    }
    return finish_throw(obj);
}

/* One frame of the throw. Returns the value the last step of this path leaves for the caller. */
u32 battleObject_throwProjectile(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        start_throw(obj);
    }

    advance_throw(obj);
    set_panels_from_object(obj);
    u32 deltaY = update_collision_panels_object_updateCollisionPanels(obj).delta_y;

    if (--obj->Timer != 0) {
        return deltaY;
    }

    return resolve_landing(obj);
}

/* Adapter: the callees may clobber r4, r6, r7 and r9 and may change r5, so restore them. */
Next battleObject_throwProjectile_80D9B2C(void) {
    u32 obj = R5, r4_in = R4, r6_in = R6, r7_in = R7, r9_in = R9;
    R1 = battleObject_throwProjectile(G(BattleObject, obj));
    R4 = r4_in;
    R5 = obj;
    R6 = r6_in;
    R7 = r7_in;
    R9 = r9_in;
    RETURN_TO_CALLER();
}

/* ── object_stepReappear ── */
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);

enum {
    REAPPEAR_HIT_MODIFIER = 3,            /* hit modifier of the restored collision */
    REAPPEAR_SELF_COLLISION_TYPE = 0xC,   /* collision type table entry for the object itself */
    REAPPEAR_TARGET_COLLISION_TYPE = 0xD, /* collision type table entry for what it hits */
};

/* Bring a reappearing object back into play: put it on the ground, restore its collision,
 * set its timer and HP from its extra vars, reserve its panel and switch to action 8.
 * Returns the object flags reported by the panel reservation. */
u32 step_reappear(BattleObject *obj) {
    obj->ZCoord = 0;
    update_collision_data(obj, REAPPEAR_HIT_MODIFIER, REAPPEAR_SELF_COLLISION_TYPE, REAPPEAR_TARGET_COLLISION_TYPE);
    obj->CurAnim = 1;

    /* extra vars: byte 0 = timer (stored plus one), byte 1 = HP */
    Rec_step_reappear_extra_vars *extra_vars = obj->ReappearParams;
    obj->Timer = extra_vars->unk_00 + 1;
    u32 hp = extra_vars->unk_01;
    obj->HP = hp;
    obj->MaxHP = hp;

    /* claim the panel the object is standing on */
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    obj->FuturePanelX = panel_x;
    obj->FuturePanelY = panel_y;
    reserve_panel_result reservation = reserve_panel(panel_x, panel_y, (ObjectHeader *)obj);

    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
    return reservation.object_flags;
}

/* object_stepReappear(r5 = battle object) -> r1 = object flags from the panel reservation */
Next object_stepReappear(void) {
    /* callers expect r4, r6 and r7 preserved across the callees */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = step_reappear(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectCountdownAndDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
spawn_extra_regs spawn_extra_vars_object(u32 r1, u32 r2, u32 r3, u32 r4, u32 extra_vars);
/* generated wrapper: battle_spawnExtraVarsObject calls its typed function spawn_extra_vars_object directly (C values, no guest registers) */
static inline u32 call_battle_spawnExtraVarsObject(u32 r1, u32 r2, u32 r3, u32 r4, u32 extra_vars) {
    return spawn_extra_vars_object(r1, r2, r3, r4, extra_vars).added_flags_or_slot_mask;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_objectCountdownAndDestroy(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void spawn_attack_collision_sub_80D9CE4(s32 hit_type, u32 damage, BattleObject *object, CollisionRegionResult *region);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_objectCountdownAndDestroy(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battle_objectCountdownAndDestroy(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

#define EXTRA_VARS_OBJECT_PARAMS                           0x601
#define COUNTDOWN_SOUND_ID                                 (0xBE + 0xFF)
#define SPAWN_EFFECT_TIMER                                 2
#define OBJECT_FLAG_BIT_1_battle_objectCountdownAndDestroy 0x02

/* Data behind the object's extra-vars pointer, layout as this function uses it. */

static BattleObject *countdown_extra_vars(BattleObject *object) {
    return object->ExtraObject60;
}

/* Spawn a collision region at the object's panel.
 * Returns the damage value, with the bits the spawn reports replaced by its panel X. */
static u32 spawn_collision_region(u32 hit_type, u32 damage, BattleObject *object) {
    CollisionRegionResult region = {0};
    spawn_attack_collision_sub_80D9CE4(hit_type, damage, object, &region);
    return (damage & ~region.done_mask) | region.panel_x;
}

/* Tick a battle object's lifetime timer.
 * When the timer reads 2, spawn the extra-vars object, play its sound and spawn a collision region.
 * When it runs out, release the object's collision and panel reservation and
 * switch it to the destroy state.
 * Returns the value the caller finds afterwards: the incoming one if nothing replaced it. */
u32 countdown_and_destroy(u32 incoming_value, u32 spawn_param_b, u32 spawn_param_c, BattleObject *object,
                          u32 extra_vars) {
    u32 result = incoming_value;

    if (object->Timer == SPAWN_EFFECT_TIMER) {
        u32 sound_param = call_battle_spawnExtraVarsObject(incoming_value, spawn_param_b, spawn_param_c,
                                                           EXTRA_VARS_OBJECT_PARAMS, extra_vars);
        call_PlaySoundEffect_battle_objectCountdownAndDestroy(COUNTDOWN_SOUND_ID, sound_param);

        u32 hit_type = countdown_extra_vars(object)->SpriteOffset;
        u32 damage = object->DamageAndStaminaDamageCounterDisabler;
        result = spawn_collision_region(hit_type, damage, object);
    }

    s32 timeLeft = object->Timer - 1;
    object->Timer = timeLeft;
    if (timeLeft > 0) {
        return result;
    }

    u32 expire_hit_type = countdown_extra_vars(object)->ListIndex;
    if (expire_hit_type != 0) {
        spawn_collision_region(expire_hit_type, 0, object);
    }

    call_object_clearCollisionRegion_battle_objectCountdownAndDestroy(object);
    u32 panelX = object->FuturePanelX;
    u32 panelY = object->FuturePanelY;
    call_object_removePanelReserve_battle_objectCountdownAndDestroy(panelX, panelY, (uintptr_t)object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    /* the original leaves the cleared bit mask as its result */
    return OBJECT_FLAG_BIT_1_battle_objectCountdownAndDestroy;
}

/* battle_objectCountdownAndDestroy(r1, r2, r3, r5 = object, r7) -> r1 */
Next battle_objectCountdownAndDestroy(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7; /* callees may leave these changed */
    R1 = countdown_and_destroy(R1, R2, R3, G(BattleObject, R5), R7);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3A4Child_80D9CA4 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWN_TYPE3_OBJECT_ID_sub_80D9CA4 0xA4

/* Spawn type 3 object 0xA4 as a child of `owner`. The child gets the owner's
 * alliance and facing, the given damage word and no element. `zOrPoolEnd`
 * receives the value the spawn hands on: the Z coordinate, or the end of the
 * object pool when there is no free slot. */
static BattleObject *spawn_child_attack(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 damageWord,
                                        u32 *zOrPoolEnd) {
    SpawnedBattleObject spawned = spawn_type3(SPAWN_TYPE3_OBJECT_ID_sub_80D9CA4, x, y, z, params);
    BattleObject *child = spawned.object;

    *zOrPoolEnd = spawned.z_or_pool_end;

    if (child != NULL) {
        child->AllianceAndDirectionFlip = owner->AllianceAndDirectionFlip;
        child->DamageAndStaminaDamageCounterDisabler = damageWord;
        child->Element = 0;
        child->RelatedObject1Ptr = owner;
    }
    return child;
}

/* The same spawn for callers that only need the new object (NULL if none). */
BattleObject *spawn_child_attack_sub_80D9CA4(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 damageWord) {
    u32 zOrPoolEnd;

    return spawn_child_attack(x, y, z, params, owner, damageWord, &zOrPoolEnd);
}

Next battleObject_spawnType3A4Child_80D9CA4(void) {
    u32 owner = R5;
    u32 zOrPoolEnd;
    spawn_child_attack(R1, R2, R3, R4, G(BattleObject, owner), R6, &zOrPoolEnd);
    R3 = zOrPoolEnd;
    R5 = owner; /* the spawn can leave the new object in r5 */
    RETURN_TO_CALLER();
}

/* ── battle_packMirroredPanelCoord ── */
FrontDirection front_direction_of(BattleObject *obj);
BattleObject *spawn_child_attack_sub_80D9CA4(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 damageWord);

enum {
    MIRROR_OFFSET_COLUMNS = 3 /* columns added toward the direction the object faces */
};

/* battle_packMirroredPanelCoord: 080D9CC2-080D9CE4 THUMB, bn6f asm31.s:79224
 *
 * Packs the object's panel position, shifted three columns in its facing
 * direction, into the upper half of the request word, then spawns the child
 * attack (battleObject_spawnType3A4Child_80D9CA4) with it.
 * Packed layout: bits 16-23 = PanelX + facing * 3, bits 24-31 = PanelY.
 */
void pack_mirrored_panel_coord(u32 x, u32 y, u32 z, u32 request, BattleObject *owner, u32 damageWord) {
    u32 facing = front_direction_of(owner).facing_multiplier;
    u32 panelX = owner->PanelX;
    u32 panelY = owner->PanelY;

    u32 packedPanel = ((facing * MIRROR_OFFSET_COLUMNS + panelX) << 16) | (panelY << 24);

    spawn_child_attack_sub_80D9CA4(x, y, z, request | packedPanel, owner, damageWord);
}

/* The child spawner receives the caller's position words and the request word
 * with the packed panel bits added. The owner register is held across the call. */
Next battle_packMirroredPanelCoord(void) {
    u32 owner = R5;
    pack_mirrored_panel_coord(R1, R2, R3, R4, G(BattleObject, owner), R6);
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnCollisionRegionAtPanel_80D9CE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 panel_y, element, damage_disabler, object;
    bool c, v;
} call_object_spawnCollisionRegion_result_sub_80D9CE4;

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_sub_80D9CE4 call_object_spawnCollisionRegion_sub_80D9CE4(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7, CollisionRegionResult *region) {
    *region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_sub_80D9CE4){
        region->panel_x,     region->panel_y,
        region->element,     (u32)(uintptr_t)region->template_object,
        region->flag_b != 0, false};
}

enum { HIT_TYPE_CLEAR_LOW_BIT_FIRST = 0x10, HIT_TYPE_CLEAR_LOW_BIT_LAST = 0x15, TRAP_COLLISION_DAMAGE = 0x14 << 16 };

/* Spawn an attack region on the object's panel, facing according to its alliance
 * and Param2. Only a consecutive range of hit types leaves the low bit clear. */
void spawn_attack_collision_sub_80D9CE4(s32 hit_type, u32 damage, BattleObject *object, CollisionRegionResult *region) {
    u32 hit_word = hit_type << 8;
    if (hit_type < HIT_TYPE_CLEAR_LOW_BIT_FIRST || hit_type > HIT_TYPE_CLEAR_LOW_BIT_LAST) {
        hit_word |= 1;
    }

    if (object->Param1 >= BATTLE_OBJECT_PARAM1_TRAP) {
        damage = TRAP_COLLISION_DAMAGE;
    }

    u32 side = object->Alliance ^ object->Param2;
    u32 collision_setup = byte_80D9D24[side];
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;

    call_object_spawnCollisionRegion_sub_80D9CE4(panel_x, panel_y, element, 0, collision_setup, object, damage,
                                                 hit_word, region);
}

/* battleObject_spawnCollisionRegionAtPanel_80D9CE4(r0 = hit type, r1 = damage, r5 = battle object) -> r1 */
Next battleObject_spawnCollisionRegionAtPanel_80D9CE4(void) {
    CollisionRegionResult region = REGION_NOT_SPAWNED;
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_attack_collision_sub_80D9CE4((s32)R0, R1, G(BattleObject, R5), &region);
    R1 = (R1 & ~region.done_mask) | region.panel_x;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0xa5_80D9D4C ── */
/* t3_0xa5_80D9D4C (080D9D4C-080D9D6C THUMB, bn6f asm31.s:79304)
 *
 * State dispatcher of battle object type 3 #0xA5. CurState is a byte offset
 * into the handler table (off_80D9D60): set up the scripted flight, update
 * the flight each frame, or destroy the object.
 */

void init_scripted_flight(BattleObject *obj);
void update_battle_object_sub_80D9E24(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Run the handler for the object's current state. */
static void run_state_handler_t3_0xa5_80D9D4C(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_scripted_flight(obj);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_sub_80D9E24(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* Thin adapter: the original's push {lr} / pop {pc} around the call. */
Next t3_0xa5_80D9D4C(void) {
    u32 caller_lr = LR;
    run_state_handler_t3_0xa5_80D9D4C(G(BattleObject, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_initScriptedFlight ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
AngleResult calc_angle(u32 first, u32 second);
PolarVector polar_vector(u32 angleIndex, u32 scale);
TargetApproach calc_target_approach(Rec_calc_target_approach_position *position, u32 targetX, u32 targetY, u32 targetZ,
                                    u32 speed, u32 accel, u32 currentY);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
void apply_random_navi_collision(BattleObject *battle_object);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void update_battle_object_sub_80D9E24(BattleObject *object);

enum {
    LOBBED_BOMB_SPRITE_LOAD_FLAGS = 0x80,
    LOBBED_BOMB_SPRITE_CATEGORY = 0xC,
    LOBBED_BOMB_SPRITE_INDEX = 2,
    LOBBED_BOMB_SPEED = 0x2C000,        /* over the ground, per frame, 16.16 (2.75) */
    LOBBED_BOMB_GRAVITY = -0x2800,      /* per frame, 16.16 */
    LOBBED_BOMB_LAND_HEIGHT = 10 << 16, /* 16.16 */
    LOBBED_BOMB_HP = 40,
    LOBBED_BOMB_SELF_TYPE = 0x4E, /* collision types of itself and its targets */
    LOBBED_BOMB_TARGET_TYPE = 0x14,
    LOBBED_BOMB_HIT_MODIFIER = 0,
    LOBBED_BOMB_STATUS_EFFECT = 0x20,
};

/* Sets up a bomb that flies in an arc to the panel in Param3 and Param4, and runs its first update. It has
 * HP of its own, so it can be shot down. Without free collision data it frees itself. */
void init_scripted_flight(BattleObject *bomb) {
    ObjectHeader *header = (ObjectHeader *)bomb;

    bomb->Flags |= OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(LOBBED_BOMB_SPRITE_LOAD_FLAGS, LOBBED_BOMB_SPRITE_CATEGORY, LOBBED_BOMB_SPRITE_INDEX,
                                   header);
    bomb->CurAnim = CUR_ANIM_ATTACK_START;
    bomb->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    set_sprite_animation_sprite_setAnimation(header, BATTLE_OBJ_ANIM_NONE);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_shadow_flags(header);

    bomb->FuturePanelX = bomb->Param3;
    bomb->FuturePanelY = bomb->Param4;
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(bomb->FuturePanelX, bomb->FuturePanelY);
    bomb->DirectionAngle = calc_angle(target.y - bomb->YCoord, target.x - bomb->XCoord).angle;
    PolarVector velocity = polar_vector(bomb->DirectionAngle, LOBBED_BOMB_SPEED);
    bomb->XVelocity = velocity.cosOut;
    bomb->YVelocity = velocity.negSinOut;
    TargetApproach arc = calc_target_approach((Rec_calc_target_approach_position *)&bomb->XCoord, target.x, target.y,
                                              LOBBED_BOMB_LAND_HEIGHT, LOBBED_BOMB_SPEED, LOBBED_BOMB_GRAVITY, 0);
    bomb->ZVelocity = arc.zVelocity;
    bomb->Timer = arc.frames;
    bomb->HP = LOBBED_BOMB_HP;
    bomb->MaxHP = LOBBED_BOMB_HP;

    CollisionData *collision = create_collision_data(bomb).data;
    if (collision == NULL) {
        release_battle_object_memory(bomb);
        return;
    }
    setup_collision_data(collision, bomb, bomb, LOBBED_BOMB_SELF_TYPE, LOBBED_BOMB_TARGET_TYPE,
                         LOBBED_BOMB_HIT_MODIFIER);
    apply_random_navi_collision(bomb);
    set_collision_status_effect(LOBBED_BOMB_STATUS_EFFECT, bomb);
    clear_collision_region_object_clearCollisionRegion(bomb);
    present_collision_data(bomb);
    bomb->CurState = CUR_STATE_UPDATE;
    update_battle_object_sub_80D9E24(bomb);
}

/* object_initScriptedFlight(r5 = battle object) */
Next object_initScriptedFlight(void) {
    init_scripted_flight(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateBombFlightObject_80D9E24 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageOutcome apply_collision_damage(u32 kind, u32 spawnArg2, BattleObject *object, bool carry, bool overflow,
                                     u32 *lastDataAddress);
u32 battle_time_stop_flag(void);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
u32 present_collision_data(BattleObject *battle_object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
LandResult land_flight_on_target_panel(BattleObject *obj);
BombImpactResult run_bomb_impact(BattleObject *bomb, u32 kept_value, u32 *list_spawn_arg);
void destroy_battle_object_sub_80D9F84(BattleObject *object);

/* battle_updateBombFlightObject_80D9E24: per-frame update of one battle object. Removes its collision data, then either
 * destroys it (battle over, or hit by a bomb), or runs its action and presents its collision. */

enum {
    /* CurAction is a byte offset into the action handler table */
    ACTION_FLIGHT_battle_updateBombFlightObject_80D9E24 = 0,
    ACTION_IMPACT = 4,
    ACTION_DESTROY = 8,

    FLAGS_FROM_COLLISION_MASK = 0x3F800000,                         /* collision flags that set the bomb off */
    HIT_EFFECT_PARAMS_battle_updateBombFlightObject_80D9E24 = 0x4A, /* effect object spawned when the bomb is hit */
    DAMAGE_KIND_NORMAL_battle_updateBombFlightObject_80D9E24 = 0,   /* the damage is subtracted from HP */
};

/* Clears the object's collision region and marks it as destroyed. */
static void destroy_object_sub_80D9E24(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Bomb hit: spawn the hit effect at the object's position, play the hit sound, destroy it. */
static void hit_and_destroy(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;
    spawn_effect_object_0(x, y, z, HIT_EFFECT_PARAMS_battle_updateBombFlightObject_80D9E24);
    play_sound_effect(SOUND_HIT_BOMB_1, y);
    destroy_object_sub_80D9E24(object);
}

void update_battle_object_sub_80D9E24(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);

    if (check_battle_over().result != 0) {
        destroy_object_sub_80D9E24(object);
        return;
    }

    u32 damage_data_address;
    DamageOutcome damage = apply_collision_damage(DAMAGE_KIND_NORMAL_battle_updateBombFlightObject_80D9E24, 0, object,
                                                  false, false, &damage_data_address);
    u32 lhs = damage.flags.a;
    u32 rhs = damage.flags.b;
    bool overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
    bool negative = (s32)damage.result < 0;
    if (negative != overflow) {
        hit_and_destroy(object);
        return;
    }

    if ((object->CollisionDataPtr->FlagsFromCollision & FLAGS_FROM_COLLISION_MASK) != 0) {
        hit_and_destroy(object);
        return;
    }

    if (battle_time_stop_flag() == 0) {
        /* Not time-stopped: run the action handler, then update the sprite. */
        u32 list_spawn_arg = 0;
        switch (object->CurAction) {
        case ACTION_FLIGHT_battle_updateBombFlightObject_80D9E24:
            land_flight_on_target_panel(object);
            break;
        case ACTION_IMPACT:
            run_bomb_impact(object, 0, &list_spawn_arg);
            break;
        case ACTION_DESTROY:
            destroy_battle_object_sub_80D9F84(object);
            break;
        default: /* past the handler table */
            break;
        }
        update_object_sprite_frame(object, FLAGS_FROM_COLLISION_MASK, damage_data_address, 0);
    }

    present_collision_data(object);
}

Next battle_updateBombFlightObject_80D9E24(void) {
    u32 object = R5;
    update_battle_object_sub_80D9E24(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_landFlightOnTargetPanel ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
u32 check_current_panel_solid(BattleObject *obj);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void set_coordinates_from_panels(BattleObject *battleObject);
SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

#define FLIGHT_GRAVITY 0xFFFFD800u /* added to the Z velocity each frame (-0x2800) */

enum {
    FLIGHT_LAND_HEIGHT = 0x000A0000, /* Z of a landed object: 10.0 in 16.16 */
    FLIGHT_LANDING_SOUND = 0x115,    /* sound played on touching down */
    FLIGHT_LANDED_REGION = 1,        /* collision region of a landed object */
};

/* One frame of a flying object. While its timer runs it moves under gravity;
 * when the timer expires or it falls to ground level it lands on its target panel.
 * Callers use nothing from the result, so it is all zero. */
LandResult land_flight_on_target_panel(BattleObject *obj) {
    const LandResult no_result = {0};

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer > 0) {
        u32 x_velocity = obj->XVelocity;
        u32 y_velocity = obj->YVelocity;
        u32 z_velocity = obj->ZVelocity + FLIGHT_GRAVITY;
        obj->ZVelocity = z_velocity;

        u32 x = obj->XCoord + x_velocity;
        u32 y = obj->YCoord + y_velocity;
        u32 z = obj->ZCoord + z_velocity;

        if ((s32)z > 0) {
            obj->XCoord = x;
            obj->YCoord = y;
            obj->ZCoord = z;
            return no_result;
        }
    }

    /* Landing: snap to the target panel. */
    u32 panel_x = obj->Param3;
    u32 panel_y = obj->Param4;
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    CollisionData *collision = obj->CollisionDataPtr;
    collision->PanelX = panel_x;
    collision->PanelY = panel_y;

    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(panel_x, panel_y);
    obj->XCoord = coords.x;
    obj->YCoord = coords.y;
    obj->ZCoord = FLIGHT_LAND_HEIGHT;

    if (check_current_panel_solid(obj) != 0) {
        /* Solid panel: stay as a landed object and play the landing sound. */
        set_collision_region_object_setCollisionRegion(obj, FLIGHT_LANDED_REGION);
        obj->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        play_sound_effect(FLIGHT_LANDING_SOUND, 0);
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
        return no_result;
    }

    /* Empty panel: spawn the effect object at this spot and destroy the flight. */
    set_coordinates_from_panels(obj);
    spawn_type4_object(obj->XCoord, obj->YCoord, 0, 0);
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    obj->CurState = CUR_STATE_DESTROY;
    return no_result;
}

/* object_landFlightOnTargetPanel: r5 = object.
 * The original pushes and pops r4, r6, r7 and never changes r5,
 * so those are saved at entry and written back after the call, which may change them. */
Next object_landFlightOnTargetPanel(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    land_flight_on_target_panel(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_bombImpactStep ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_bombImpactStep;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_bombImpactStep call_PlaySoundEffect_battle_bombImpactStep(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_bombImpactStep){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum {
    BOMB_IMPACT_FRAMES = 0x3C, /* frames before the bomb explodes */
    BOMB_BLAST_REGION = 0x10,  /* collision region of the explosion */
    BOMB_HIT_MODIFIER_BASE = 0,
    BOMB_SELF_COLLISION_TYPE = 4,
    BOMB_TARGET_COLLISION_TYPE = 5,
    BOMB_BLAST_EFFECT = 0x4A,    /* effect spawned on the panel */
    BOMB_BLAST_PANEL_SPEC = 0xF, /* which panels get the effect */
    BOMB_SHAKE_MAGNITUDE = 1,
    BOMB_SHAKE_FRAMES = 0xF,
    BOMB_FLAG_VISIBLE = 0x02 /* object flag cleared to hide the bomb */
};

/* Addends used to reproduce a given carry and overflow. */
#define ADDEND_ALL_ONES     0xFFFFFFFFu
#define ADDEND_SIGN_BIT     0x80000000u
#define ADDEND_MAX_POSITIVE 0x7FFFFFFFu

/* Pick two addends whose sum produces the requested carry and overflow flags. */
static void encode_carry_overflow_battle_bombImpactStep(BombImpactResult *result, bool carry, bool overflow) {
    if (overflow) {
        result->flag_lhs = carry ? ADDEND_SIGN_BIT : ADDEND_MAX_POSITIVE;
        result->flag_rhs = carry ? ADDEND_SIGN_BIT : 1u;
    } else {
        result->flag_lhs = carry ? ADDEND_ALL_ONES : 0u;
        result->flag_rhs = carry ? 1u : 0u;
    }
}

/* Bomb impact phase: count down, then hit the panel, spawn the blast effect,
 * shake the camera, play the sound and hide the bomb.
 * list_spawn_arg is set to the panel effects' spawn argument only when the bomb explodes. */
BombImpactResult run_bomb_impact(BattleObject *bomb, u32 kept_value, u32 *list_spawn_arg) {
    if (bomb->PhaseInitialized == 0) {
        bomb->Timer = BOMB_IMPACT_FRAMES;
        bomb->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 timer = bomb->Timer;
    bomb->Timer = timer - 1;
    if (timer != 0) {
        /* still waiting: flags are those of `timer - 1` (no borrow, no overflow) */
        BombImpactResult waiting = {timer - 1, kept_value};
        encode_carry_overflow_battle_bombImpactStep(&waiting, true, false);
        return waiting;
    }

    set_collision_region_object_setCollisionRegion(bomb, BOMB_BLAST_REGION);
    update_collision_data(bomb, BOMB_HIT_MODIFIER_BASE, BOMB_SELF_COLLISION_TYPE, BOMB_TARGET_COLLISION_TYPE);

    u32 panel_x = bomb->PanelX;
    u32 panel_y = bomb->PanelY;
    u32 alliance = bomb->Alliance;
    PanelEffectsResult effects;
    *list_spawn_arg = 0;
    spawn_panel_effects(panel_x, panel_y, BOMB_BLAST_EFFECT, BOMB_BLAST_PANEL_SPEC, alliance, *list_spawn_arg,
                        &effects);

    u32 shake = camera_initShakeEffect(BOMB_SHAKE_MAGNITUDE, BOMB_SHAKE_FRAMES);
    call_PlaySoundEffect_result_battle_bombImpactStep sound =
        call_PlaySoundEffect_battle_bombImpactStep(SOUND_HIT_BOMB_1, shake);

    u32 object_flags = bomb->Flags;
    bomb->Flags = object_flags & ~OBJECT_FLAG_VISIBLE;
    bomb->CurAction = CUR_ACTION_DELAY_WAIT;
    bomb->CurPhaseAndPhaseInitialized = 0;

    BombImpactResult exploded = {0, BOMB_FLAG_VISIBLE};
    encode_carry_overflow_battle_bombImpactStep(&exploded, sound.c, sound.v);
    return exploded;
}

/* battle_bombImpactStep(r5 = bomb object) */
Next battle_bombImpactStep(void) {
    u32 list_spawn_arg = R7;
    BombImpactResult result = run_bomb_impact(G(BattleObject, R5), R1, &list_spawn_arg);
    RETURN_TO_CALLER();
}

/* ── battle_destroyBombObjectAction_80D9F84 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Destroy a battle object: clear its collision region, then mark its current state as
 * CUR_STATE_DESTROY. */
void destroy_battle_object_sub_80D9F84(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next battle_destroyBombObjectAction_80D9F84(void) {
    destroy_battle_object_sub_80D9F84(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnA5SetDamageAlliance ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    DAMAGE_OBJECT_INDEX = 0xA5, /* type-3 object spawned by this function */
};

/* Spawn the type-3 object and, if there was a free slot, give it the damage word
 * and the parent's alliance and facing direction. */
static SpawnedBattleObject spawn_damage_object(u32 x, u32 y, u32 z, u32 param, BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(DAMAGE_OBJECT_INDEX, x, y, z, param);

    if (spawned.object != NULL) {
        spawned.object->DamageAndStaminaDamageCounterDisabler = damage;
        /* One halfword holds both the alliance and the direction flip. */
        spawned.object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    }
    return spawned;
}

/* Spawn the damage object for callers that only need the object itself. */
SpawnA5Result spawn_a5_with_damage_alliance(u32 x, u32 y, u32 z, u32 param, BattleObject *parent, u32 damage) {
    SpawnA5Result result = {0};

    result.object = spawn_damage_object(x, y, z, param, parent, damage).object;
    return result;
}

Next battle_spawnA5SetDamageAlliance(void) {
    u32 parent = R5;
    SpawnedBattleObject spawned = spawn_damage_object(R1, R2, R3, R4, G(BattleObject, parent), R6);
    R3 = spawned.z_or_pool_end;
    R5 = parent; /* the parent stays the current object */
    RETURN_TO_CALLER();
}

/* ── battle_spawnA5ThreeColumnsAhead_80D9FA8 ── */
FrontDirection front_direction_of(BattleObject *obj);
SpawnA5Result spawn_a5_with_damage_alliance(u32 x, u32 y, u32 z, u32 param, BattleObject *parent, u32 damage);

enum {
    COLUMNS_AHEAD = 3, /* how far in front of the object the spawn is aimed */
};

/* Spawn a damage-alliance effect (battle object type 0xA5) aimed three columns ahead of the object.
 * The panel's X/Y word is shifted by the column distance in the facing direction, then placed in the
 * high halfword of the spawn parameter. The coordinates and damage pass through to the spawn. */
void spawn_damage_at_panel(u32 x, u32 y, u32 z, BattleObject *object, u32 damage) {
    u32 direction = front_direction_of(object).facing_multiplier;
    u32 panel_xy = object->PanelXY;
    u32 target_panel = (panel_xy + direction * COLUMNS_AHEAD) << 16;

    spawn_a5_with_damage_alliance(x, y, z, target_panel, object, damage);
}

/* battle_spawnA5ThreeColumnsAhead_80D9FA8(r1 = x, r2 = y, r3 = z, r5 = object, r6 = damage)
 * r4 and r5 are preserved: the entry values are written back after the spawn call. */
Next battle_spawnA5ThreeColumnsAhead_80D9FA8(void) {
    u32 entry_r4 = R4;
    u32 object = R5;
    spawn_damage_at_panel(R1, R2, R3, G(BattleObject, object), R6);
    R4 = entry_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_setRandomCollisionParamByOpponentStats_80D9FC2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline Rec_apply_random_navi_collision_navi_stats *call_GetBattleNaviStatsAddr(u32 navi_index) {
    return G(Rec_apply_random_navi_collision_navi_stats, navi_stats_addr(navi_index).entry_address);
}

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_sub_80D9FC2(void) {
    return step_positive_rng().value;
}

PackedParamResult set_collision_packed_param(BattleObject *object, u32 low, u32 high);
/* generated wrapper: battle_collisionSetPackedParam calls its typed function set_collision_packed_param directly (C values, no guest registers) */
static inline void call_battle_collisionSetPackedParam_sub_80D9FC2(u32 low, u32 high, BattleObject *object) {
    set_collision_packed_param(object, low, high);
}

/* The collision options, each an index into the parameter pair table, named
 * for the navi stat check that allows it. */
enum {
    OP_IF_STAT_18_CLEAR = 0,
    OP_IF_STAT_19_CLEAR = 1,
    OP_IF_STAT_12_ALLOWS = 2,
    OP_IF_STAT_14_CLEAR = 3,
    COLLISION_OP_COUNT = 4,
    STAT_12_EXCLUDING_VALUE = 3 /* this value of the stat at 0x12 rules its option out */
};

/* Build the list of collision ops the navi stats allow, pick one at random,
 * and apply its packed parameter pair to the battle object's collision setter. */
void apply_random_navi_collision(BattleObject *battle_object) {
    u8 ops[COLLISION_OP_COUNT];
    u32 count = 0;

    /* Navi stats for the opposite alliance (alliance byte XOR 1). */
    Rec_apply_random_navi_collision_navi_stats *navi_stats = call_GetBattleNaviStatsAddr(battle_object->Alliance ^ 1);

    if (navi_stats->unk_18 == 0) {
        ops[count++] = OP_IF_STAT_18_CLEAR;
    }
    if (navi_stats->unk_19 == 0) {
        ops[count++] = OP_IF_STAT_19_CLEAR;
    }
    if (navi_stats->unk_12 != STAT_12_EXCLUDING_VALUE) {
        ops[count++] = OP_IF_STAT_12_ALLOWS;
    }
    if (navi_stats->unk_14 == 0) {
        ops[count++] = OP_IF_STAT_14_CLEAR;
    }

    /* No op qualified: fall back to the list of all ops. */
    if (count == 0) {
        ops[0] = OP_IF_STAT_18_CLEAR;
        ops[1] = OP_IF_STAT_19_CLEAR;
        ops[OP_IF_STAT_12_ALLOWS] = OP_IF_STAT_12_ALLOWS;
        ops[OP_IF_STAT_14_CLEAR] = OP_IF_STAT_14_CLEAR;
        count = COLLISION_OP_COUNT;
    }

    /* Pick an entry with rng % count (BIOS Div remainder; count is never 0). */
    s32 roll = call_GetPositiveSignedRNG_sub_80D9FC2();
    u32 pick = roll % (s32)count;
    u32 op = ops[pick];

    /* ROM table of (byte0, byte1) pairs, two bytes per op. */
    const Rec_byte_80DA034 *entry = &byte_80DA034[op];
    u8 param0 = entry->unk_00;
    u8 param1 = entry->unk_01;

    call_battle_collisionSetPackedParam_sub_80D9FC2(param0, param1, battle_object);
}

/* battle_setRandomCollisionParamByOpponentStats_80D9FC2(r5 = battle object) -> r4 r6 r7 unchanged.
 * The original's push/pop restores r4, r6 and r7, so the adapter restores them
 * too; the callees may have changed them. */
Next battle_setRandomCollisionParamByOpponentStats_80D9FC2(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    apply_random_navi_collision(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
