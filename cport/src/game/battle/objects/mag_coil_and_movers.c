/*
 * battle/objects/mag_coil_and_movers.c
 * The MagCoil coil, and a moving hit that is described by a table.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x95_80D7DE4 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_arm_attachment(BattleObject *obj);
void update_arm_attachment(BattleObject *object);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Per-frame routine of the battle arm attachment object: run the handler for its
 * current state (init / update / destroy), then update its sprite.
 * The sprite update after a destroy uses the same object: this relies on the
 * release routine leaving the current object address unchanged. */
static void arm_attachment_object_main(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_arm_attachment(obj);
        break;
    case CUR_STATE_UPDATE:
        update_arm_attachment(obj);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(obj);
        break;
    default:
        /* no other state has a handler */
        break;
    }

    update_object_sprite_object_updateSprite(obj);
}

/* t3_0x95_80D7DE4(r5 = battle object) */
Next t3_0x95_80D7DE4(void) {
    arm_attachment_object_main(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initArmAttachmentObject ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
void update_arm_attachment(BattleObject *object);

enum {
    ARM_SPRITE_LOAD_FLAGS = 0x80,
    ARM_SPRITE_CATEGORY = 0x10,
    ARM_SPRITE_INDEX = 0x43,
    ARM_PULLBACK_PIXELS = 0x28, /* distance moved back against the facing direction */
    ARM_ATTACHMENT_POSE = 0x1F  /* pose used to look up the owner's arm position */
};

/* Set up the arm attachment object: load its sprite, place it at the owner's
 * arm position, then run its first update. */
void init_arm_attachment(BattleObject *obj) {
    /* sprite setup */
    load_object_sprite_sprite_load(ARM_SPRITE_LOAD_FLAGS, ARM_SPRITE_CATEGORY, ARM_SPRITE_INDEX, (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);

    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    obj->Timer = obj->Param1;

    /* start from the panel position, pulled back against the facing direction */
    set_coordinates_from_panels(obj);
    u32 front = front_direction_of(obj).facing_multiplier;
    obj->X16 -= ARM_PULLBACK_PIXELS * front;

    /* look up the arm offset for the related (owner) object */
    BattleObject *owner = obj->RelatedObject1Ptr;
    ArmPosition_getBattleArmPositionMaybe_8018810 arm =
        get_battle_arm_position(owner->NameID, ARM_ATTACHMENT_POSE, obj->Alliance, obj->DirectionFlip);

    /* offsets are whole pixels; coordinates are 16.16 fixed point */
    u32 arm_x = arm.x;
    u32 arm_z = arm.y;
    obj->XCoord += arm_x << 16;
    obj->ZCoord += arm_z << 16;

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* first update */
    update_arm_attachment(obj);
}

/* battle_initArmAttachmentObject(r5 = object) */
Next battle_initArmAttachmentObject(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    init_arm_attachment(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_updateArmAttachmentObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battle_updateArmAttachmentObject(void) {
    return check_battle_over().result;
}

void arm_attachment_spawn_flank_effects(BattleObject *obj);

/* Whether the battle-over check lets this arm attachment keep running (the check reads 0). */
static bool arm_attachment_keeps_running(void) {
    return call_battle_isBattleOver_battle_updateArmAttachmentObject() == 0;
}

/* Counts the lifetime timer down by one and returns the value it had before. */
static u32 count_down_arm_timer(BattleObject *object) {
    u32 timer = object->Timer;
    object->Timer = timer - 1;
    return timer;
}

/* Switches the object to the destroy state; the write also resets its action, phase and
 * phase-initialized bytes. Returns the destroy state. */
static u32 set_arm_attachment_destroy_state(BattleObject *object) {
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return CUR_STATE_DESTROY;
}

/* One frame of an arm attachment: while the battle keeps it alive and its lifetime timer lasts, spawn
 * its flank effects; otherwise switch the object to the destroy state. */
void update_arm_attachment(BattleObject *object) {
    if (arm_attachment_keeps_running()) {
        u32 timer = count_down_arm_timer(object);

        /* the halfword was zero-extended, so a timer of 0 or 1 has now run out */
        if (timer > 1) {
            arm_attachment_spawn_flank_effects(object);
            return;
        }
    }

    set_arm_attachment_destroy_state(object);
}

/* battle_updateArmAttachmentObject: the adapter passes the battle object to update_arm_attachment */
Next battle_updateArmAttachmentObject(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_arm_attachment(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_armAttachmentSpawnFlankEffects ── */
void attack_panel_row(u32 panelX, u32 panelY, u32 damage, BattleObject *object);

enum {
    SPAWN_DURATION_FRAMES = 0xF,
    SPAWN_FLANK_FRAME = 0xB, /* timer value at which the side effects appear */
    FLANK_ABOVE_DAMAGE = 0xE1,
    FLANK_BELOW_DAMAGE = 0xD1,
};

/* Timed attachment phase: on one frame of the countdown, spawn an effect on the
 * panels directly above and below the object. When the timer runs out, the
 * phase is reset to 0. */
void arm_attachment_spawn_flank_effects(BattleObject *obj) {
    s32 frames_left;

    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        obj->Timer2 = SPAWN_DURATION_FRAMES;
    }

    if (obj->Timer2 == SPAWN_FLANK_FRAME) {
        attack_panel_row(obj->PanelX, obj->PanelY - 1, FLANK_ABOVE_DAMAGE, obj);
        /* the panel position is read again after the first spawn */
        attack_panel_row(obj->PanelX, obj->PanelY + 1, FLANK_BELOW_DAMAGE, obj);
    }

    frames_left = obj->Timer2 - 1;
    obj->Timer2 = frames_left;

    if (frames_left <= 0) {
        obj->CurPhase = 0;
    }
}

/* battle_armAttachmentSpawnFlankEffects(r5 = battle object) */
Next battle_armAttachmentSpawnFlankEffects(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    arm_attachment_spawn_flank_effects(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedType3 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_TYPE3_INDEX_battle_spawnLinkedType3 = 0x95 /* type 3 object that this function spawns */
};

/* Spawn type 3 object #0x95 on the given panel and link it to its parent.
 * `slot` receives the new object's pointer, and the object remembers the slot
 * in its ExtraVars. Nothing is written if the spawn fails.
 * Returns the panel position, then the element (or the parent's alliance and
 * facing once the object is linked), then the parent. */
LinkedSpawnRegs_battle_spawnLinkedType3 spawn_linked_object_battle_spawnLinkedType3(u32 panel_x, u32 panel_y,
                                                                                    u32 element, u32 spawn_z,
                                                                                    u32 spawn_params,
                                                                                    BattleObject *parent, u32 *slot) {
    u32 element_or_facing = element;
    SpawnedBattleObject spawned =
        spawn_type3(LINKED_OBJECT_TYPE3_INDEX_battle_spawnLinkedType3, panel_y, element, spawn_z, spawn_params);

    if (spawned.object != NULL) {
        BattleObject *object = spawned.object;

        object->PanelX = panel_x;
        object->PanelY = panel_y;
        object->Element = element;

        /* face the same way and fight on the same side as the parent */
        u32 alliance_and_flip = parent->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = alliance_and_flip;
        element_or_facing = alliance_and_flip;

        object->RelatedObject1Ptr = parent;
        *slot = (uintptr_t)spawned.object;
        object->ExtraWord60 = (uintptr_t)slot;
    }
    return (LinkedSpawnRegs_battle_spawnLinkedType3){panel_x, panel_y, element_or_facing, (uintptr_t)parent};
}

/* battle_spawnLinkedType3(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn arguments,
 *                         r5 = parent object, r7 = slot for the new object) */
Next battle_spawnLinkedType3(void) {
    LinkedSpawnRegs_battle_spawnLinkedType3 regs =
        spawn_linked_object_battle_spawnLinkedType3(R0, R1, R2, R3, R4, G(BattleObject, R5), G(u32, R7));
    R1 = regs.panel_x;
    R2 = regs.panel_y;
    R3 = regs.element_or_facing;
    R5 = regs.parent_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnCollisionRegionsAhead_80D7EF6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80D7EF6(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_sub_80D7EF6(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

typedef struct {
    u32 panelY, element, spawnParams;
    BattleObject *templateObject;
    u32 regionColors;
} call_object_spawnCollisionRegion_result_sub_80D7EF6;

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_sub_80D7EF6 call_object_spawnCollisionRegion_sub_80D7EF6(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_sub_80D7EF6){region.panel_x, region.panel_y, region.element,
                                                                 region.template_object, r7};
}

#define PANEL_ROW_LENGTH                 3
#define PANEL_TARGET_MASK_ALLIANCE_0     0x4000000
#define PANEL_TARGET_MASK_ALLIANCE_OTHER 0x8000000
#define ROW_COLLISION_PARAMS             0x3205FF01

/* Walk three panels in the attacker's facing direction, spawning a collision
 * region on each panel marked as a target for its alliance. */
void attack_panel_row(u32 panelX, u32 panelY, u32 damage, BattleObject *object) {
    u32 direction = call_object_getFrontDirection_sub_80D7EF6(object);

    for (s32 panelsLeft = PANEL_ROW_LENGTH; panelsLeft != 0; --panelsLeft) {
        u32 panelFlags = call_object_getPanelParameters_sub_80D7EF6(panelX, panelY);
        u32 targetMask = object->Alliance == 0 ? PANEL_TARGET_MASK_ALLIANCE_0 : PANEL_TARGET_MASK_ALLIANCE_OTHER;

        if (panelFlags & targetMask) {
            call_object_spawnCollisionRegion_result_sub_80D7EF6 region = call_object_spawnCollisionRegion_sub_80D7EF6(
                panelX, panelY, 0, 0, ROW_COLLISION_PARAMS, object, 0, damage);

            object = region.templateObject;
            damage = region.regionColors;
        }

        panelX += direction;
    }
}

/* battleObject_spawnCollisionRegionsAhead_80D7EF6(r0 = panel X, r1 = panel Y, r2 = damage, r5 = attacking object) */
Next battleObject_spawnCollisionRegionsAhead_80D7EF6(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    attack_panel_row(R0, R1, R2, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── t3_0x96_80D807C ── */
/*
 * t3_0x96_80D807C: Per-frame driver for a spawned attack object. It starts from a table definition, runs its
 * main state, and can copy an animation flag from a related parent object before ticking its sprite.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D807C-080D80B4
 * THUMB, bn6f asm31.s:75067). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v r0
 * r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t3_0x96_80D807C_typed) */
static Next L_t3_0x96_80D807C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080D807C:;
    /* 080D807C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D807E: ldr r1, off_80D80A4 // =off_80D80A8 */
    r1 = A_off_80D80A8;
    /* 080D8080: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080D8082: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080D8084: mov lr, pc */
    lr = 0x80D8088;
    /* 080D8086: bx r1 */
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
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80D8088, 0)) {
            RET_MISMATCH(0x80D8088);
        }
    }
    /* 080D8088: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080D808A: ldrb r0, [r0,#oBattleObject_Param4] */
    r0 = LD8(r0 + oBattleObject_Param4);
    /* 080D808C: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080D808E: beq locret_80D80A2 */
    if (COND_EQ) {
        goto L_080D80A2;
    }
    /* 080D8090: bl sprite_getFrameParameters */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D8094 | 1u;
        CALL_LEAF(sprite_getFrameParameters, 0x80D8094);
        SYNC_CHECK(0x80D8094, R5);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8094);
    }
    /* 080D8094: mov r1, #0x80 */
    r1 = 0x80;
    /* 080D8096: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_080D809E;
    }
    /* 080D8098: beq loc_80D809E */
    /* 080D809A: mov r0, #0xff */
    r0 = 0xFF;
    /* 080D809C: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
L_080D809E:;
    /* 080D809E: bl object_updateSprite */
    {
        SYNC_SNAP(R5) LR = (u32)0x80D80A2 | 1u;
        CALL_LEAF(object_updateSprite, 0x80D80A2);
        SYNC_CHECK(0x80D80A2, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D80A2);
    }
L_080D80A2:;
    /* 080D80A2: pop {pc} */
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
static u32 t3_0x96_80D807C_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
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
    run(L_t3_0x96_80D807C);
    LR = return_address;
    return R0;
}

/*
 * t3_0x96_80D807C(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t3_0x96_80D807C(void) {
    R0 = t3_0x96_80D807C_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_initMoveObjectFromTable ── */
/*
 * battle_initMoveObjectFromTable: Initializes a battle object (a spawned attack/projectile) from a static
 * 16-byte definition table entry selected by the object's Param1, then switches it to its update state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D80B4-080D8172
 * THUMB, bn6f asm31.s:75102). Contract: inputs r4 r5 r8 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initMoveObjectFromTable_typed) */
static Next L_battle_initMoveObjectFromTable(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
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
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080D80B4:;
    /* 080D80B4: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 080D80B6: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R3, R5, R7) LR = (u32)0x80D80BA | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80D80BA);
        SYNC_CHECK(0x80D80BA, R3, R5, R7);
        lr = LR;
        RET_ASSERT(0x80D80BA);
    }
    /* 080D80BA: ldrb r0, [r5,#oBattleObject_Param1] */
    r0 = LD8(r5 + oBattleObject_Param1);
    /* 080D80BC: mov r1, #0x10 */
    r1 = 0x10;
    /* 080D80BE: mul r0, r1 */
    r0 = r0 * r1;
    /* 080D80C0: ldr r7, off_80D8258 // =byte_80D7F4C */
    r7 = A_byte_80D7F4C;
    /* 080D80C2: add r7, r7, r0 */
    r7 = r7 + r0;
    /* 080D80C4: str r7, [r5,#oBattleObject_RelatedObject1Ptr] */
    ST32(r5 + oBattleObject_RelatedObject1Ptr, r7);
    /* 080D80C6: ldrb r1, [r7,#4] */
    r1 = LD8(r7 + 4);
    /* 080D80C8: ldrb r2, [r7,#5] */
    r2 = LD8(r7 + 5);
    /* 080D80CA: mov r0, #0x80 */
    r0 = 0x80;
    /* 080D80CC: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5, R7) LR = (u32)0x80D80D0 | 1u;
        CALL_LEAF(sprite_load, 0x80D80D0);
        SYNC_CHECK(0x80D80D0, R5, R7);
        lr = LR;
        RET_ASSERT(0x80D80D0);
    }
    /* 080D80D0: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80D80D4 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80D80D4);
        SYNC_CHECK(0x80D80D4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80D80D4);
    }
    /* 080D80D4: ldrb r0, [r7,#0xa] */
    r0 = LD8(r7 + 0xA);
    /* 080D80D6: mov r1, #0xf */
    r1 = 0xF;
    /* 080D80D8: and r0, r1 */
    r0 = r0 & r1;
    /* 080D80DA: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080D80E4;
    }
    /* 080D80DC: beq loc_80D80E4 */
    /* 080D80DE: bl sprite_hasShadow */
    {
        SYNC_SNAP(R2, R5, R7) LR = (u32)0x80D80E2 | 1u;
        CALL_LEAF(sprite_hasShadow, 0x80D80E2);
        SYNC_CHECK(0x80D80E2, R2, R5, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80D80E2);
    }
    /* 080D80E2: b loc_80D80E8 */
    goto L_080D80E8;
L_080D80E4:;
    /* 080D80E4: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R5, R7) LR = (u32)0x80D80E8 | 1u;
        CALL_LEAF(sprite_noShadow, 0x80D80E8);
        SYNC_CHECK(0x80D80E8, R2, R5, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80D80E8);
    }
L_080D80E8:;
    /* 080D80E8: ldrb r0, [r7,#6] */
    r0 = LD8(r7 + 6);
    /* 080D80EA: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080D80EC: mov r0, #0xff */
    r0 = 0xFF;
    /* 080D80EE: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 080D80F0: ldrb r0, [r7,#0xa] */
    r0 = LD8(r7 + 0xA);
    /* 080D80F2: lsr r0, r0, #4 */
    r0 = (r0 >> 4);
    /* 080D80F4: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5, R7) LR = (u32)0x80D80F8 | 1u;
        CALL_LEAF(sprite_setPalette, 0x80D80F8);
        SYNC_CHECK(0x80D80F8, R1, R2, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D80F8);
    }
    /* 080D80F8: ldrb r0, [r5,#oBattleObject_Param2] */
    r0 = LD8(r5 + oBattleObject_Param2);
    /* 080D80FA: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080D80FC: bne loc_80D8106 */
    if (COND_NE) {
        goto L_080D8106;
    }
    /* 080D80FE: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D8100: mov r1, #2 */
    r1 = 2;
    /* 080D8102: orr r0, r1 */
    r0 = r0 | r1;
    /* 080D8104: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
L_080D8106:;
    /* 080D8106: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x80D810A | 1u;
        CALL_LEAF(object_getFlip, 0x80D810A);
        SYNC_CHECK(0x80D810A, R2, R3, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D810A);
    }
    /* 080D810A: bl sprite_setFlip */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80D810E | 1u;
        CALL_LEAF(sprite_setFlip, 0x80D810E);
        SYNC_CHECK(0x80D810E, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D810E);
    }
    /* 080D810E: ldrb r0, [r7,#9] */
    r0 = LD8(r7 + 9);
    /* 080D8110: strb r0, [r5,#oBattleObject_Param4] */
    ST8(r5 + oBattleObject_Param4, r0);
    /* 080D8112: bl object_setPanelsFromCoordinates */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80D8116 | 1u;
        CALL_LEAF(object_setPanelsFromCoordinates, 0x80D8116);
        SYNC_CHECK(0x80D8116, R5, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D8116);
    }
    /* 080D8116: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x80D811A | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80D811A, R2, R3, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D811A);
    }
    /* 080D811A: ldr r1, [r7,#0xc] */
    r1 = LD32(r7 + 0xC);
    /* 080D811C: mul r0, r1 */
    r0 = r0 * r1;
    /* 080D811E: str r0, [r5,#oBattleObject_XVelocity] */
    ST32(r5 + oBattleObject_XVelocity, r0);
    /* 080D8120: ldrb r0, [r7,#8] */
    r0 = LD8(r7 + 8);
    /* 080D8122: strb r0, [r5,#oBattleObject_Param3] */
    ST8(r5 + oBattleObject_Param3, r0);
    /* 080D8124: bl object_createCollisionData */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80D8128 | 1u;
        CALL_LEAF(object_createCollisionData, 0x80D8128);
        SYNC_CHECK(0x80D8128, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D8128);
    }
    /* 080D8128: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080D8132;
    }
    /* 080D812A: bne loc_80D8132 */
    /* 080D812C: bl object_freeMemory */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80D8130 | 1u;
        CALL_LEAF(object_freeMemory, 0x80D8130);
        SYNC_CHECK(0x80D8130, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8130);
    }
    /* 080D8130: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
L_080D8132:;
    /* 080D8132: ldrb r1, [r7] */
    r1 = LD8(r7);
    /* 080D8134: ldrb r2, [r7,#1] */
    r2 = LD8(r7 + 1);
    /* 080D8136: ldrb r3, [r7,#2] */
    r3 = LD8(r7 + 2);
    /* 080D8138: bl object_setupCollisionData */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80D813C | 1u;
        CALL_LEAF(object_setupCollisionData, 0x80D813C);
        SYNC_CHECK(0x80D813C, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D813C);
    }
    /* 080D813C: mov r0, #0xff */
    r0 = 0xFF;
    nz = r0;
    /* 080D813E: bl object_setCollisionHitEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5, R7) LR = (u32)0x80D8142 | 1u;
        CALL_LEAF(object_setCollisionHitEffect, 0x80D8142);
        SYNC_CHECK(0x80D8142, R1, R2, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D8142);
    }
    /* 080D8142: ldrb r0, [r7,#3] */
    r0 = LD8(r7 + 3);
    /* 080D8144: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x80D8148 | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x80D8148);
        SYNC_CHECK(0x80D8148, R2, R3, R5, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80D8148);
    }
    /* 080D8148: ldrb r0, [r7,#0xb] */
    r0 = LD8(r7 + 0xB);
    /* 080D814A: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080D814C: beq loc_80D8152 */
    if (COND_EQ) {
        goto L_080D8152;
    }
    /* 080D814E: bl object_setCollisionStatusEffect1 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5, R7) LR = (u32)0x80D8152 | 1u;
        CALL_LEAF(object_setCollisionStatusEffect1, 0x80D8152);
        SYNC_CHECK(0x80D8152, R1, R2, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D8152);
    }
L_080D8152:;
    /* 080D8152: ldrb r0, [r5,#oBattleObject_Param1] */
    r0 = LD8(r5 + oBattleObject_Param1);
    /* 080D8154: cmp r0, #0x11 */
    nz = SUBS(r0, 0x11);
    /* 080D8156: bne loc_80D8160 */
    if (COND_NE) {
        goto L_080D8160;
    }
    /* 080D8158: mov r0, #0x18 */
    r0 = 0x18;
    /* 080D815A: mov r1, #1 */
    r1 = 1;
    /* 080D815C: bl battle_collisionSetPackedParam */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R5, R7) LR = (u32)0x80D8160 | 1u;
        CALL_LEAF(battle_collisionSetPackedParam, 0x80D8160);
        SYNC_CHECK(0x80D8160, R2, R5, R7);
        r1 = R1;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8160);
    }
L_080D8160:;
    /* 080D8160: bl object_presentCollisionData */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80D8164 | 1u;
        CALL_LEAF(object_presentCollisionData, 0x80D8164);
        SYNC_CHECK(0x80D8164, R5, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8164);
    }
    /* 080D8164: bl object_updateSprite */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80D8168 | 1u;
        CALL_LEAF(object_updateSprite, 0x80D8168);
        SYNC_CHECK(0x80D8168, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D8168);
    }
    /* 080D8168: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    /* 080D816A: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080D816C: bl battleObject_updateHorizontalAttack_80D8172 */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80D8170 | 1u;
        CALL_LEAF(battleObject_updateHorizontalAttack_80D8172, 0x80D8170);
        SYNC_CHECK(0x80D8170, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8170);
    }
    /* 080D8170: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r4, r5,
 * r8, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_initMoveObjectFromTable_typed(u32 a4, u32 battle_object, u32 a8) {
    R4 = a4;
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_initMoveObjectFromTable);
    LR = return_address;
    return R0;
}

/*
 * battle_initMoveObjectFromTable(r4 = a4, r5 = battle_object, r8 = a8) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_initMoveObjectFromTable(void) {
    R0 = battle_initMoveObjectFromTable_typed(R4, R5, R8);
    return DONE;
}

/* ── battleObject_updateHorizontalAttack_80D8172 ── */
/*
 * battleObject_updateHorizontalAttack_80D8172: Proposed name: battleObject_tickMovingAttackStep_80D8172. Advances a moving attack object one
 * frame: slides it by its X velocity, re-reads its panel, and ends it when its timer runs out or its panel
 * becomes invalid.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D8172-080D8222
 * THUMB, bn6f asm31.s:75189). Contract: inputs r4 r5 r7 r8 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D8172_typed) */
static Next L_battleObject_updateHorizontalAttack_80D8172(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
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
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080D8172:;
    /* 080D8172: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080D8174: bl object_removeCollisionData */
    {
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80D8178 | 1u;
        CALL_LEAF(object_removeCollisionData, 0x80D8178);
        SYNC_CHECK(0x80D8178, R4, R5, R6);
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8178);
    }
    /* 080D8178: bl object_spawnCollisionEffect */
    {
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80D817C | 1u;
        CALL_LEAF(object_spawnCollisionEffect, 0x80D817C);
        SYNC_CHECK(0x80D817C, R4, R5, R6);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D817C);
    }
    /* 080D817C: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080D817E: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080D8180: beq loc_80D81A4 */
    if (COND_EQ) {
        goto L_080D81A4;
    }
    /* 080D8182: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080D8184: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080D8186: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080D8188: beq loc_80D81F8 */
    if (COND_EQ) {
        goto L_080D81F8;
    }
    /* 080D818A: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D818C: mov r1, #2 */
    r1 = 2;
    /* 080D818E: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080D8190: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080D8192: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080D8194: mov r1, #2 */
    r1 = 2;
    /* 080D8196: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_080D8208;
    }
    /* 080D8198: bne loc_80D8208 */
    /* 080D819A: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D819C: mov r1, #2 */
    r1 = 2;
    /* 080D819E: orr r0, r1 */
    r0 = r0 | r1;
    /* 080D81A0: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080D81A2: b loc_80D8208 */
    goto L_080D8208;
L_080D81A4:;
    /* 080D81A4: ldr r0, [r5,#oBattleObject_CollisionDataPtr] */
    r0 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080D81A6: ldr r1, [r0,#oCollisionData_FlagsFromCollision] */
    r1 = LD32(r0 + oCollisionData_FlagsFromCollision);
    /* 080D81A8: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080D81BA;
    }
    /* 080D81AA: beq loc_80D81BA */
    /* 080D81AC: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6) LR = (u32)0x80D81B0 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80D81B0);
        SYNC_CHECK(0x80D81B0, R2, R3, R4, R5, R6);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80D81B0);
    }
    /* 080D81B0: mov r0, #0xa */
    r0 = 0xA;
    /* 080D81B2: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080D81B4: mov r0, #1 */
    r0 = 1;
    /* 080D81B6: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080D81B8: b loc_80D8208 */
    goto L_080D8208;
L_080D81BA:;
    /* 080D81BA: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080D81BC: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080D81BE: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R4, R5, R6) LR = (u32)0x80D81C2 | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x80D81C2);
        SYNC_CHECK(0x80D81C2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D81C2);
    }
    /* 080D81C2: mov r2, r0 */
    r2 = r0;
    /* 080D81C4: ldr r1, [r5,#oBattleObject_X] */
    r1 = LD32(r5 + oBattleObject_X);
    /* 080D81C6: ldr r0, [r5,#oBattleObject_XVelocity] */
    r0 = LD32(r5 + oBattleObject_XVelocity);
    /* 080D81C8: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080D81CA: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080D81CC: ldr r3, [r5,#oBattleObject_ExtraVars] */
    r3 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080D81CE: cmp r3, #0 */
    if (r3 == 0) {
        goto L_080D81E4;
    }
    /* 080D81D0: beq loc_80D81E4 */
    /* 080D81D2: bl IsR2BetweenR0AndR1 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80D81D6 | 1u;
        CALL_LEAF(IsR2BetweenR0AndR1, 0x80D81D6);
        SYNC_CHECK(0x80D81D6, R4, R5, R6);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D81D6);
    }
    /* 080D81D6: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080D81E8;
    }
    /* 080D81D8: beq loc_80D81E8 */
    /* 080D81DA: ldrb r0, [r5,#oBattleObject_Param4] */
    r0 = LD8(r5 + oBattleObject_Param4);
    /* 080D81DC: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080D81DE: strb r0, [r5,#oBattleObject_Param4] */
    ST8(r5 + oBattleObject_Param4, r0);
    /* 080D81E0: bgt loc_80D81E8 */
    if (COND_GT) {
        goto L_080D81E8;
    }
    /* 080D81E2: b loc_80D81F8 */
    goto L_080D81F8;
L_080D81E4:;
    /* 080D81E4: mov r3, #1 */
    r3 = 1;
    /* 080D81E6: str r3, [r5,#oBattleObject_ExtraVars] */
    ST32(r5 + oBattleObject_ExtraVars, r3);
L_080D81E8:;
    /* 080D81E8: bl object_setPanelsFromCoordinates */
    {
        R3 = r3;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80D81EC | 1u;
        CALL_LEAF(object_setPanelsFromCoordinates, 0x80D81EC);
        SYNC_CHECK(0x80D81EC, R4, R5, R6);
        lr = LR;
        RET_ASSERT(0x80D81EC);
    }
    /* 080D81EC: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80D81F0 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80D81F0);
        SYNC_CHECK(0x80D81F0, R4, R5, R6);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D81F0);
    }
    /* 080D81F0: bl object_isCurrentPanelValid */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6) LR = (u32)0x80D81F4 | 1u;
        CALL_LEAF(object_isCurrentPanelValid, 0x80D81F4);
        SYNC_CHECK(0x80D81F4, R2, R3, R4, R5, R6);
        r0 = R0;
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D81F4);
    }
    /* 080D81F4: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080D8208;
    }
    /* 080D81F6: bne loc_80D8208 */
L_080D81F8:;
    /* 080D81F8: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080D81FA: mov r1, #2 */
    r1 = 2;
    /* 080D81FC: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080D81FE: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080D8200: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6) LR = (u32)0x80D8204 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80D8204);
        SYNC_CHECK(0x80D8204, R2, R3, R4, R5, R6);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80D8204);
    }
    /* 080D8204: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    /* 080D8206: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080D8208:;
    /* 080D8208: bl object_presentCollisionData */
    {
        R1 = r1;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80D820C | 1u;
        CALL_LEAF(object_presentCollisionData, 0x80D820C);
        SYNC_CHECK(0x80D820C, R4, R5, R6);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D820C);
    }
    /* 080D820C: ldrb r0, [r5,#oBattleObject_Param3] */
    r0 = LD8(r5 + oBattleObject_Param3);
    /* 080D820E: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080D8216;
    }
    /* 080D8210: beq loc_80D8216 */
    /* 080D8212: bl object_highlightCurrentCollisionPanels */
    {
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80D8216 | 1u;
        CALL_LEAF(object_highlightCurrentCollisionPanels, 0x80D8216);
        SYNC_CHECK(0x80D8216, R4, R5, R6);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80D8216);
    }
L_080D8216:;
    /* 080D8216: ldrb r0, [r5,#oBattleObject_Param1] */
    r0 = LD8(r5 + oBattleObject_Param1);
    /* 080D8218: cmp r0, #0x10 */
    nz = SUBS(r0, 0x10);
    /* 080D821A: bne locret_80D8220 */
    if (COND_NE) {
        goto L_080D8220;
    }
    /* 080D821C: bl object_updateSprite */
    {
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80D8220 | 1u;
        CALL_LEAF(object_updateSprite, 0x80D8220);
        SYNC_CHECK(0x80D8220, R4, R5, R6);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80D8220);
    }
L_080D8220:;
    /* 080D8220: pop {r4,r6,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r4, r5,
 * r7, r8, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80D8172_typed(u32 a4, u32 a5, u32 a7, u32 a8) {
    R4 = a4;
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battleObject_updateHorizontalAttack_80D8172);
    LR = return_address;
    return R0;
}

/*
 * battleObject_updateHorizontalAttack_80D8172(r4 = a4, r5 = a5, r7 = a7, r8 = a8) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battleObject_updateHorizontalAttack_80D8172(void) {
    R0 = sub_80D8172_typed(R4, R5, R7, R8);
    return DONE;
}

/* ── spawnType3CopyOfObject ── */
/*
 * spawnType3CopyOfObject: Spawns a battle object of type 0x96 that mirrors a source object's panel position,
 * element, and alliance, and links back to the source object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D8222-080D8242
 * THUMB, bn6f asm31.s:75281). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is spawnType3CopyOfObject_typed) */
static Next L_spawnType3CopyOfObject(void) {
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
    /* 080D8222: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D8224: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080D8226: mov r0, #0x96 */
    r0 = 0x96;
    /* 080D8228: bl object_spawnType3 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x80D822C | 1u;
        CALL_LEAF(object_spawnType3, 0x80D822C);
        SYNC_CHECK(0x80D822C, R6);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80D822C);
    }
    /* 080D822C: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080D822E: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080D8230: beq locret_80D8240 */
    if (COND_EQ) {
        goto L_080D8240;
    }
    /* 080D8232: strb r1, [r0,#oBattleObject_PanelX] */
    ST8(r0 + oBattleObject_PanelX, r1);
    /* 080D8234: strb r2, [r0,#oBattleObject_PanelY] */
    ST8(r0 + oBattleObject_PanelY, r2);
    /* 080D8236: strb r3, [r0,#oBattleObject_Element] */
    ST8(r0 + oBattleObject_Element, r3);
    /* 080D8238: str r6, [r0,#oBattleObject_DamageAndStaminaDamageCounterDisabler] */
    ST32(r0 + oBattleObject_DamageAndStaminaDamageCounterDisabler, r6);
    /* 080D823A: ldrh r1, [r5,#oBattleObject_AllianceAndDirectionFlip] */
    r1 = LD16(r5 + oBattleObject_AllianceAndDirectionFlip);
    /* 080D823C: strh r1, [r0,#oBattleObject_AllianceAndDirectionFlip] */
    ST16(r0 + oBattleObject_AllianceAndDirectionFlip, r1);
    /* 080D823E: str r5, [r0,#oBattleObject_RelatedObject1Ptr] */
    ST32(r0 + oBattleObject_RelatedObject1Ptr, r5);
L_080D8240:;
    /* 080D8240: pop {pc} */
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
static u32 spawnType3CopyOfObject_typed(u32 panelx, u32 panely, u32 element, u32 a3, u32 a4, u32 source_battle_object,
                                        u32 a6) {
    R0 = panelx;
    R1 = panely;
    R2 = element;
    R3 = a3;
    R4 = a4;
    R5 = source_battle_object;
    R6 = a6;
    u32 return_address = LR;
    run(L_spawnType3CopyOfObject);
    LR = return_address;
    return R0;
}

/*
 * spawnType3CopyOfObject(r0 = panelx, r1 = panely, r2 = element, r3 = a3, r4 = a4, r5 = source_battle_object,
 * r6 = a6) -> r0. The other results its contract lists (r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next spawnType3CopyOfObject(void) {
    R0 = spawnType3CopyOfObject_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── battle_spawnObjectCopyAndSetFlag10_80D8242 ── */
/*
 * battle_spawnObjectCopyAndSetFlag10_80D8242: Proposed name: battleObject_spawnMirrorCopyAndFlag_80D8242. Spawns a mirror copy of the current
 * object and sets bit 0x10 on the copy's flags.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D8242-080D825C
 * THUMB, bn6f asm31.s:75303). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D8242_typed) */
static Next L_battle_spawnObjectCopyAndSetFlag10_80D8242(void) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 080D8242: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D8244: bl spawnType3CopyOfObject */
    {
        LR = (u32)0x80D8248 | 1u;
        CALL_LEAF(spawnType3CopyOfObject, 0x80D8248);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D8248);
    }
    /* 080D8248: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080D8254;
    }
    /* 080D824A: beq locret_80D8254 */
    /* 080D824C: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080D824E: mov r2, #0x10 */
    r2 = 0x10;
    /* 080D8250: orr r1, r2 */
    r1 = r1 | r2;
    /* 080D8252: strb r1, [r0] */
    ST8(r0, r1);
L_080D8254:;
    /* 080D8254: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80D8242_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_spawnObjectCopyAndSetFlag10_80D8242);
    LR = return_address;
}

/*
 * battle_spawnObjectCopyAndSetFlag10_80D8242(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6) -> nothing. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnObjectCopyAndSetFlag10_80D8242(void) {
    sub_80D8242_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}
