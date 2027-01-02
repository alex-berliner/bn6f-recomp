/*
 * battle/objects/arm_status_and_cracks.c
 * The countdown sign over an arm, a clone sprite, and the crack lines of GolmHit and AquaNdl.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x3c_80E4A1C ── */
void spawn_arm_attack_object(BattleObject *obj);
void update_attached_arm_coords(BattleObject *object);
void battle_object_tick_action(BattleObject *obj, BattleObject *obj_addr);
SpriteAnimRefresh refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(
    BattleObject *obj, ObjectHeader *objAddr, u32 paletteRecord, u32 lastUpdateValue, bool carry, bool overflow);
u32 tick_battle_object_sprite_anim(BattleObject *obj);

/* t4_0x3c_80E4A1C — per-frame tick for the arm-attack battle object.
 *
 * Runs the handler for the object's CurState, then re-reads CurState (the
 * handler may have changed it): the destroy state gets the sprite-animation
 * refresh, any other state just ticks the animation. */
static void arm_attack_object_tick(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        spawn_arm_attack_object(object);
        break;
    case CUR_STATE_UPDATE:
        update_attached_arm_coords(object);
        break;
    case CUR_STATE_DESTROY:
        battle_object_tick_action(object, object);
        break;
    default:
        break; /* out of domain: the table has only three handlers */
    }

    if (object->CurState == CUR_STATE_DESTROY) {
        /* the palette record, last update value and C/V are not used by any caller of this tick */
        refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(object, (ObjectHeader *)object, 0, 0,
                                                                                false, false);
    } else {
        tick_battle_object_sprite_anim(object);
    }
}

Next t4_0x3c_80E4A1C(void) {
    u32 object = R5;
    arm_attack_object_tick(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objectTickAction3_80E4A4C ── */
/* Frame flag in the sprite's current frame flags: set when the animation has finished. */
enum { FRAME_FLAG_ANIM_END = 0x80 };

/* Action an idle object (CurAction == 0) begins on its next tick. No bn6f name exists for this action ID yet. */
enum { ACTION_START_WHEN_IDLE = 3 };

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

void free_battle_object_object_freeMemoryWrapper_8016C9C(BattleObject *object);
/* generated wrapper: object_freeMemoryWrapper_8016C9C calls its typed function free_battle_object_object_freeMemoryWrapper_8016C9C directly (C values, no guest registers) */
static inline void call_sub_8016C9C(BattleObject *object) {
    free_battle_object_object_freeMemoryWrapper_8016C9C(object);
}

/* Tick a battle object's current action.
 * If no action is queued (CurAction == 0), start the idle action and its matching animation.
 * Otherwise read the sprite's frame parameters and, when the animation-end flag
 * is set, run the action-completion routine object_freeMemoryWrapper_8016C9C.
 * obj_addr is the address of the same object; the completion routine takes the
 * address, not the pointer. */
void battle_object_tick_action(BattleObject *obj, BattleObject *obj_addr) {
    if (obj->CurAction == 0) {
        /* Nothing queued: begin the idle action and its matching animation. */
        obj->CurAction = ACTION_START_WHEN_IDLE;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        return;
    }

    u32 frame_flags = read_sprite_frame_params((ObjectHeader *)obj).attr_flags;
    if (frame_flags & FRAME_FLAG_ANIM_END) {
        call_sub_8016C9C(obj_addr);
    }
}

/* battle_objectTickAction3_80E4A4C(r5 = battle object) -> r5 unchanged */
Next battle_objectTickAction3_80E4A4C(void) {
    battle_object_tick_action(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnArmAttackObject ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void update_attached_arm_coords(BattleObject *object);

enum { ARM_ATTACK_SPRITE_FLAGS = 0x80, ARM_ATTACK_SPRITE_CATEGORY = 0xC, ARM_ATTACK_SPRITE_INDEX = 0x20 };

/* Initialize the arm attack sprite and attach it to its parent object. */
void spawn_arm_attack_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    load_object_sprite_sprite_load(ARM_ATTACK_SPRITE_FLAGS, ARM_ATTACK_SPRITE_CATEGORY, ARM_ATTACK_SPRITE_INDEX,
                                   header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start the spawn animation and display its first frame. */
    obj->CurAnim = CUR_ANIM_SETTLE;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_VARIANT_SPAWN;
    set_sprite_animation_sprite_setAnimation(header, CUR_ANIM_SETTLE);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    /* Match the sprite to the object's facing. */
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* Enter the update state and position the arm immediately. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_attached_arm_coords(obj);
}

Next battle_spawnArmAttackObject(void) {
    u32 object = R5;
    spawn_arm_attack_object(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateAttachedArmCoords_80E4AAE ── */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 object_read_flags(BattleObject *object);

enum {
    ARM_ITEM_ARM_POSE = 0x1E,
    ARM_ITEM_FIXED_POINT = 16,
    ARM_ITEM_OFFSET = -0x20000, /* added to y and z, 16.16 */
};
#define ARM_ITEM_OWNER_FLAG 0x80000000u /* flag of the owner that keeps this object alive */

/* Keeps an object at the arm of its owner, with the scale, the blending and the visibility of the owner. It ends
 * when the word that ExtraWord60 points to is clear or when the owner has lost its flag. */
void update_attached_arm_coords(BattleObject *object) {
    BattleObject *owner = object->RelatedObject1Ptr;
    ObjectHeader *owner_header = (ObjectHeader *)owner;
    ObjectHeader *header = (ObjectHeader *)object;

    ArmPosition_getBattleArmPositionMaybe_8018810 arm =
        get_battle_arm_position(owner->NameID, ARM_ITEM_ARM_POSE, owner->Alliance, owner->DirectionFlip);
    object->XCoord = owner->XCoord + (arm.x << ARM_ITEM_FIXED_POINT);
    object->YCoord = owner->YCoord + ARM_ITEM_OFFSET;
    object->ZCoord = owner->ZCoord + (arm.y << ARM_ITEM_FIXED_POINT) + ARM_ITEM_OFFSET;

    SpriteFlagMosaic mosaic = read_sprite_flag10_and_mosaic_high(owner_header);
    apply_mosaic(mosaic.mosaic_high, mosaic.sprite_flag10, header);
    MosaicScalingResult scaling = get_mosaic_scaling_params(owner_header);
    sprite_set_alpha(scaling.scalingParam, scaling.spriteFlags, header);
    update_object_panels(object);

    if (check_current_panel(object).resultX == 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
    }
    if (*object->ExtraWords60 != 0) {
        object->Flags = (object->Flags & ~OBJECT_FLAG_VISIBLE) | (owner->Flags & OBJECT_FLAG_VISIBLE);
        if ((object_read_flags(owner) & ARM_ITEM_OWNER_FLAG) != 0) {
            return;
        }
    }

    /* destroyed: the word belongs to whoever spawned the object */
    *object->ExtraWords60 = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_updateAttachedArmCoords_80E4AAE(r5 = battle object) */
Next battleObject_updateAttachedArmCoords_80E4AAE(void) {
    u32 object = R5;
    update_attached_arm_coords(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObj3C ── */
/* battle_spawnLinkedObj3C: spawn battle object type 0x3C and link it to a parent object.
 *
 * x, y, z and params are passed straight through to the type 4 object spawner.
 * The new object inherits the parent's alliance/direction-flip halfword and keeps a
 * back-pointer to the parent; the first word of the owner's extra-vars block receives
 * the new object. If the spawn fails, nothing is linked. The spawner's result is
 * handed back unchanged. */

enum {
    LINKED_OBJECT_INDEX_battle_spawnLinkedObj3C = 0x3C, /* which type 4 battle object this spawns */
};

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

SpawnedBattleObject spawn_linked_obj3c(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 *extraVars) {
    SpawnedBattleObject spawn = spawn_type4(LINKED_OBJECT_INDEX_battle_spawnLinkedObj3C, x, y, z, params);

    if (spawn.object != NULL) {

        BattleObject *newObject = spawn.object;

        /* Copy the parent's alliance/direction-flip and record the mutual link. */
        newObject->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        newObject->RelatedObject1Ptr = parent;
        newObject->ExtraWord60 = (uintptr_t)extraVars;
        *extraVars = (uintptr_t)spawn.object;

        /* Keep the new object updating while paused and during time stop. */
        newObject->Flags |= OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }

    return spawn;
}

/* r1-r4: spawn args, r5: parent object, r7: extra-vars block -> r3 r5 (r6 is left as it was) */
Next battle_spawnLinkedObj3C(void) {
    u32 parent = R5;
    SpawnedBattleObject spawn = spawn_linked_obj3c(R1, R2, R3, R4, G(BattleObject, parent), G(u32, R7));
    R3 = spawn.z_or_pool_end;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── setWord8To8_80E4B58 ── */
/*
 * setWord8To8_80E4B58: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E4B58-080E4B68
 * THUMB, bn6f asm31.s:104998). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E4B58_typed) */
static Next L_setWord8To8_80E4B58(void) {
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
    /* 080E4B58: mov r1, #8 */
    r1 = 8;
    /* 080E4B5A: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
    /* 080E4B5C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80E4B58_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_setWord8To8_80E4B58);
    LR = return_address;
}

/*
 * setWord8To8_80E4B58(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next setWord8To8_80E4B58(void) {
    sub_80E4B58_typed(R0);
    return DONE;
}

/* ── battleObject_dispatchStateHandler_80E4B68 ── */
/*
 * battleObject_dispatchStateHandler_80E4B68: Proposed name: battleObject_dispatchStateHandler_80E4B68. Reads
 * the object's state byte at [r5+8] and calls the handler for that value from a three-entry word table: state 0
 * goes to battleObject_setState4AndDispatchSubHandler_80E4B88, state 4 to battle_dispatchObjectSubHandler, and state 8 to object_freeMemory, which
 * releases the object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E4B68-080E4B88
 * THUMB, bn6f asm31.s:105012). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_dispatchStateHandler_80E4B68_typed) */
static Next L_battleObject_dispatchStateHandler_80E4B68(void) {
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
    /* 080E4B68: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4B6A: ldr r1, off_80E4B78 // =off_80E4B7C */
    r1 = A_off_80E4B7C;
    /* 080E4B6C: ldrb r0, [r5,#8] */
    r0 = LD8(r5 + 8);
    /* 080E4B6E: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E4B70: mov lr, pc */
    lr = 0x80E4B74;
    /* 080E4B72: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80E4B74, 0)) {
            RET_MISMATCH(0x80E4B74);
        }
    }
    /* 080E4B74: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_dispatchStateHandler_80E4B68_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                                                            u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c,
                                                            u32 flag_v) {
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
    run(L_battleObject_dispatchStateHandler_80E4B68);
    LR = return_address;
}

/*
 * battleObject_dispatchStateHandler_80E4B68(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> nothing. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_dispatchStateHandler_80E4B68(void) {
    battleObject_dispatchStateHandler_80E4B68_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battleObject_setState4AndDispatchSubHandler_80E4B88 ── */
/*
 * battleObject_setState4AndDispatchSubHandler_80E4B88: Proposed name: battleObject_enterTimedSubStateB_80E4B88. Puts an object into a timed sub state
 * with preset timers and then dispatches its sub handler.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4B88-080E4B9E THUMB, bn6f asm31.s:105032). Contract: inputs c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr;
 * outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E4B88_typed) */
static Next L_battleObject_setState4AndDispatchSubHandler_80E4B88(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
L_080E4B88:;
    /* 080E4B88: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4B8A: mov r0, #0xd3 */
    r0 = 0xD3;
    /* 080E4B8C: strh r0, [r5,#0x28] */
    ST16(r5 + 0x28, r0);
    /* 080E4B8E: mov r0, #1 */
    r0 = 1;
    /* 080E4B90: strh r0, [r5,#0x24] */
    ST16(r5 + 0x24, r0);
    /* 080E4B92: strh r0, [r5,#0x26] */
    ST16(r5 + 0x26, r0);
    /* 080E4B94: mov r0, #4 */
    r0 = 4;
    /* 080E4B96: str r0, [r5,#8] */
    ST32(r5 + 8, r0);
    /* 080E4B98: bl battle_dispatchObjectSubHandler */
    {
        LR = (u32)0x80E4B9C | 1u;
        CALL_LEAF(battle_dispatchObjectSubHandler, 0x80E4B9C);
        r0 = R0;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E4B9C);
    }
    /* 080E4B9C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag c, flag v, the result comes from r0, and LR is kept as GUEST_CALL
 * keeps it
 */
static u32 sub_80E4B88_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                             u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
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
    run(L_battleObject_setState4AndDispatchSubHandler_80E4B88);
    LR = return_address;
    return R0;
}

/*
 * battleObject_setState4AndDispatchSubHandler_80E4B88(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8
 * r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battleObject_setState4AndDispatchSubHandler_80E4B88(void) {
    R0 = sub_80E4B88_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_dispatchObjectSubHandler ── */
u32 battle_time_stop_flag(void);
void start_beep_countdown(BattleObject *battleObject);
BeepStepResult battleObject_tickBeepCountdownStep(BattleObject *obj);

/* The phase is a byte offset into the two-entry handler table. */
enum { PHASE_START_BEEP_COUNTDOWN = 0, PHASE_TICK_BEEP_COUNTDOWN = 4 };

/* Run the handler for the object's current phase, unless battle time is stopped. */
static void dispatch_object_sub_handler(BattleObject *obj) {
    if (battle_time_stop_flag() != 0) {
        return;
    }

    switch (obj->CurPhase) {
    case PHASE_START_BEEP_COUNTDOWN:
        start_beep_countdown(obj);
        break;
    case PHASE_TICK_BEEP_COUNTDOWN:
        battleObject_tickBeepCountdownStep(obj);
        break;
    default: /* past the table: out of domain */
        break;
    }
}

/* battle_dispatchObjectSubHandler(r5 = battle object) */
Next battle_dispatchObjectSubHandler(void) {
    dispatch_object_sub_handler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_startBeepCountdown_80E4BC0 ── */
BeepStepResult battleObject_tickBeepCountdownStep(BattleObject *obj);

enum {
    BEEP_COUNTDOWN_STEPS = 11, /* starting value of Timer2 for the beep countdown */
    BEEP_STEP_FRAMES = 20,     /* starting value of Timer for one countdown step */
    PHASE_BEEP_COUNTDOWN = 4   /* phase 4, not yet initialized; used here for the countdown, not a teardown */
};

/* Start a beep countdown on a battle object: set the countdown fields, then run the
 * first countdown step at once. */
void start_beep_countdown(BattleObject *battleObject) {
    battleObject->Timer2 = BEEP_COUNTDOWN_STEPS;
    battleObject->Timer = BEEP_STEP_FRAMES;
    battleObject->CurPhaseAndPhaseInitialized = PHASE_BEEP_COUNTDOWN;
    battleObject_tickBeepCountdownStep(battleObject);
}

/* battleObject_startBeepCountdown_80E4BC0(r5 = battle object) */
Next battleObject_startBeepCountdown_80E4BC0(void) {
    u32 savedR4 = R4, savedR6 = R6;
    start_beep_countdown(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickBeepCountdownStep_80E4BD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battleObject_tickBeepCountdownStep_80E4BD4(void) {
    return check_battle_over().result;
}

OpposingActorChoice select_opposing_alive_actor(BattleObject *self, u32 previous_target);

u32 spawn_object_5c(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent, u32 damage);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battleObject_tickBeepCountdownStep_80E4BD4;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battleObject_tickBeepCountdownStep_80E4BD4
call_PlaySoundEffect_battleObject_tickBeepCountdownStep_80E4BD4(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battleObject_tickBeepCountdownStep_80E4BD4){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
typedef struct {
    bool c;
    bool v;
} call_clearEntryOfBattleStateBattleObjectList_800F656_result_battleObject_tickBeepCountdownStep_80E4BD4;
/* generated wrapper: clearEntryOfBattleStateBattleObjectList_800F656 calls its typed function clear_battle_object_list directly (C values, no guest registers) */
static inline call_clearEntryOfBattleStateBattleObjectList_800F656_result_battleObject_tickBeepCountdownStep_80E4BD4
call_clearEntryOfBattleStateBattleObjectList_800F656_battleObject_tickBeepCountdownStep_80E4BD4(u32 object) {
    u32 count;
    u32 lastEntry;
    clear_battle_object_list(object, &count, &lastEntry);
    return (call_clearEntryOfBattleStateBattleObjectList_800F656_result_battleObject_tickBeepCountdownStep_80E4BD4){
        (u32)count >= (u32)6, ((((u32)count ^ (u32)6) & ((u32)count ^ ((u32)count - (u32)6))) >> 31) != 0};
}

/* battleObject_tickBeepCountdownStep_80E4BD4 (080E4BD4-080E4C26).
 * Ticks a beeping battle object. When its beep timer runs out, it picks an opposing alive
 * actor, spawns a child beep, plays the beep sound and reloads the timer. Otherwise it counts
 * down the gate timer and ends the step when that runs out or no target is left.
 * The adapter keeps the two registers the original saves and restores. */

enum {
    BEEP_INTERVAL_FRAMES = 20,  /* reload value of the beep timer */
    BEEP_OBJECT_STATE_DONE = 8, /* state word written when the step ends */
    NO_OPPOSING_ACTOR = 0xFF,   /* panel column returned when there is no target */
    NO_PREVIOUS_TARGET = 0
};

/* operands of compares that produce a chosen carry/overflow pair */
#define SIGNED_MIN_BITS 0x80000000u
#define SIGNED_MAX_BITS 0x7FFFFFFFu

/* Result value with carry and overflow as the original leaves them. */
static BeepStepResult result_with_cv(u32 value, bool carry, bool overflow) {
    BeepStepResult out = {value, 0, 1}; /* C = 0, V = 0 */
    if (carry && overflow) {
        out.cmpLhs = SIGNED_MIN_BITS;
        out.cmpRhs = 1; /* C = 1, V = 1 */
    } else if (carry) {
        out.cmpLhs = 1;
        out.cmpRhs = 0; /* C = 1, V = 0 */
    } else if (overflow) {
        out.cmpLhs = SIGNED_MAX_BITS;
        out.cmpRhs = -1; /* C = 0, V = 1 */
    }
    return out;
}

/* End of step: clear this object's battle-list entry and mark the object done. */
static BeepStepResult end_step(BattleObject *obj) {
    call_clearEntryOfBattleStateBattleObjectList_800F656_result_battleObject_tickBeepCountdownStep_80E4BD4 cleared =
        call_clearEntryOfBattleStateBattleObjectList_800F656_battleObject_tickBeepCountdownStep_80E4BD4((uintptr_t)obj);
    obj->CurStateActionPhaseAndPhaseInitialized = BEEP_OBJECT_STATE_DONE;
    return result_with_cv(BEEP_OBJECT_STATE_DONE, cleared.c, cleared.v);
}

/* Battle over, countdown done or no target: clear the word the object points at, then end the step. */
static BeepStepResult stop_step(BattleObject *obj) {
    *obj->ExtraWords60 = 0;
    return end_step(obj);
}

/* One frame of the countdown. previous_target is handed on to the target selection. */
static BeepStepResult tick_beep_countdown(BattleObject *obj, u32 previous_target) {
    if (call_battle_isBattleOver_battleObject_tickBeepCountdownStep_80E4BD4() != 0) {
        return stop_step(obj);
    }

    /* Step counter not running: nothing to beep, end the step. */
    if (obj->HP == 0) {
        return end_step(obj);
    }

    /* Beep timer counts down. Still running: flags are those of the subtraction. */
    u32 beepTimer = obj->Timer;
    u32 newBeepTimer = beepTimer - 1;
    obj->Timer = newBeepTimer;
    if (newBeepTimer != 0) {
        return (BeepStepResult){newBeepTimer, beepTimer, 1};
    }

    /* Beep timer expired: count down the gate timer. */
    u32 gateTimer = obj->Timer2;
    u32 newGateTimer = gateTimer - 1;
    obj->Timer2 = newGateTimer;
    if (newGateTimer == 0) {
        return stop_step(obj);
    }

    /* Pick the opposing target. No target: end the step. */
    OpposingActorChoice choice = select_opposing_alive_actor(obj, previous_target);
    if (choice.panel_x == NO_OPPOSING_ACTOR) {
        return stop_step(obj);
    }

    /* Spawn the child beep at the target's panel, with this object's element and damage. */
    spawn_object_5c(choice.panel_x, choice.panel_y, obj->Element, choice.target, 1, obj,
                    obj->DamageAndStaminaDamageCounterDisabler);

    /* Play the beep and reload the beep timer. */
    call_PlaySoundEffect_result_battleObject_tickBeepCountdownStep_80E4BD4 beep =
        call_PlaySoundEffect_battleObject_tickBeepCountdownStep_80E4BD4(SOUND_BEEP_64, choice.panel_y);
    obj->Timer = BEEP_INTERVAL_FRAMES;
    return result_with_cv(BEEP_INTERVAL_FRAMES, beep.c, beep.v);
}

BeepStepResult battleObject_tickBeepCountdownStep(BattleObject *obj) {
    return tick_beep_countdown(obj, NO_PREVIOUS_TARGET);
}

Next battleObject_tickBeepCountdownStep_80E4BD4(void) {
    u32 savedR4 = R4, savedR6 = R6; /* the original pops r4 and r6 back on return */
    BeepStepResult step = tick_beep_countdown(G(BattleObject, R5), R3);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_selectOpposingAliveActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_selectOpposingAliveActor(void) {
    return get_battle_effects_GetBattleEffects();
}

u32 find_opposing_player_panel(Rec_find_target_info_unit *unit, u32 *panel_y);
typedef struct {
    u32 result;
    u32 value;
    u32 unit;
} call_sub_80E4C78_result;
/* generated wrapper: sub_80E4C78 calls its typed function find_opposing_player_panel directly (C values, no guest registers) */
static inline call_sub_80E4C78_result call_sub_80E4C78(u32 unit) {
    u32 left_r1 = 0x10;
    u32 result = find_opposing_player_panel(G(Rec_find_target_info_unit, unit), &left_r1);
    return (call_sub_80E4C78_result){result, left_r1, unit};
}

enum {
    ALIVE_ACTOR_SIDES = 2,
    ALIVE_ACTOR_SLOTS = 4,
    ALIVE_ACTOR_LIST_BYTES = 0x10,              /* size of one side's list */
    BATTLE_EFFECT_TARGET_OPPOSING_PLAYER = 0x8, /* target the opposing player object instead */
    NO_TARGET_PANEL = 0xFF
};

/* The battle state's alive-actor lists, one per side (layout as this function uses it). */
typedef struct {
    u8 pad_00[oBattleState_AliveBattleActors];
    BattleObject *actors[ALIVE_ACTOR_SIDES][ALIVE_ACTOR_SLOTS];
} AliveActorLists;

/* What the targeting reports: the target's panel, the actor picked and the attacker. */

/* Scan the opposing side's alive-actor list and return the actor with the most HP.
 * A later slot wins ties. Returns NULL when no slot holds a live actor. */
static BattleObject *find_top_alive_actor(BattleObject *self) {
    u32 opposing_side = self->Alliance ^ 1;
    AliveActorLists *lists = (AliveActorLists *)eToolkit.BattleStatePtr;
    BattleObject **list = lists->actors[opposing_side];
    BattleObject *best = NULL;

    for (u32 slot = 0; slot < ALIVE_ACTOR_SLOTS; slot++) {
        BattleObject *actor = list[slot];
        if (actor == NULL) {
            continue;
        }
        if (best == NULL || actor->HP >= best->HP) {
            best = actor;
        }
    }
    return best;
}

/* Pick the opposing actor to target and report its panel. A battle effect can defer
 * the choice to sub_80E4C78; otherwise the top alive actor is chosen. */
OpposingActorChoice select_opposing_alive_actor(BattleObject *self, u32 previous_target) {
    OpposingActorChoice choice;

    if (call_GetBattleEffects_battle_selectOpposingAliveActor() & BATTLE_EFFECT_TARGET_OPPOSING_PLAYER) {
        /* This path picks no actor here, so the previous target value is passed back. */
        call_sub_80E4C78_result player = call_sub_80E4C78((uintptr_t)self);
        choice.panel_x = player.result;
        choice.panel_y = player.value;
        choice.target = previous_target;
        choice.attacker = player.unit;
        return choice;
    }

    BattleObject *best = find_top_alive_actor(self);
    choice.attacker = (uintptr_t)self;
    choice.target = (uintptr_t)best;
    if (best == NULL) {
        /* No live opposing actor. The second value is left at the list size used to index the sides. */
        choice.panel_x = NO_TARGET_PANEL;
        choice.panel_y = ALIVE_ACTOR_LIST_BYTES;
    } else {
        choice.panel_x = best->PanelX;
        choice.panel_y = best->PanelY;
    }
    return choice;
}

/* battle_selectOpposingAliveActor: r5, r3 (entry) in; r0, r1, r3, r5 out. */
Next battle_selectOpposingAliveActor(void) {
    OpposingActorChoice choice = select_opposing_alive_actor(G(BattleObject, R5), R3);
    R0 = choice.panel_x;
    R1 = choice.panel_y;
    R3 = choice.target;
    R5 = choice.attacker;
    RETURN_TO_CALLER();
}

/* ── battle_getOpposingPlayerBytes12And13_80E4C78 ── */
/* The opposing player's panel position, or "no target". */

enum {
    NO_TARGET = 0xFF,                 /* result when the opposing player has no HP left */
    PLAYER_SEARCH_SECOND_VALUE = 0x10 /* second value the player search starts out with */
};

PlayerSearch search_player_actor(u32 alliance, u32 version);

/* Finds the player object on the side opposite to the unit (its alliance bit is inverted).
 * If that player's HP is non-zero, returns its panel X and stores its panel Y.
 * Otherwise returns NO_TARGET and leaves *panel_y as the player search left it. */
u32 find_opposing_player_panel(Rec_find_target_info_unit *unit, u32 *panel_y) {
    u32 opposing_alliance = unit->unk_16 ^ 1;
    PlayerSearch player_search = search_player_actor(opposing_alliance, 0);
    *panel_y = player_search.side_bytes_or_ai_index;
    BattleObject *target = player_search.found.actor;

    if (target->HP != 0) {
        u32 panel_x = target->PanelX;
        *panel_y = target->PanelY;
        return panel_x;
    }
    return NO_TARGET;
}

/* battle_getOpposingPlayerBytes12And13_80E4C78(r5 = unit) -> r0, r1 */
Next battle_getOpposingPlayerBytes12And13_80E4C78(void) {
    R1 = PLAYER_SEARCH_SECOND_VALUE;
    R0 = find_opposing_player_panel(G(Rec_find_target_info_unit, R5), &R1);
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Obj6EAsFieldObject_80E4C96 ── */
/*
 * battle_spawnType4Obj6EAsFieldObject_80E4C96: Proposed name: battleObject_spawnFieldChildObject_80E4C96. Spawns a child battle object from the
 * current one, copies its alliance and slot fields, and registers it as a field object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E4C96-080E4CB8
 * THUMB, bn6f asm31.s:105207). Contract: inputs r1 r2 r3 r4 r5 r6 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E4C96_typed) */
static Next L_battle_spawnType4Obj6EAsFieldObject_80E4C96(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E4C96: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4C98: push {r2,r5} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r2);
        ST32(a + 4, r5);
    }
    /* 080E4C9A: mov r0, #0x6e */
    r0 = 0x6E;
    /* 080E4C9C: bl object_spawnType4 */
    {
        R0 = r0;
        SYNC_SNAP(R6) LR = (u32)0x80E4CA0 | 1u;
        CALL_LEAF(object_spawnType4, 0x80E4CA0);
        SYNC_CHECK(0x80E4CA0, R6);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E4CA0);
    }
    /* 080E4CA0: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E4CA2: pop {r2,r5} */
    {
        u32 a = SP;
        r2 = LD32(a);
        r5 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080E4CA4: beq locret_80E4CB4 */
    if (COND_EQ) {
        goto L_080E4CB4;
    }
    /* 080E4CA6: strb r2, [r0,#0xe] */
    ST8(r0 + 0xE, r2);
    /* 080E4CA8: ldrb r1, [r5,#0x16] */
    r1 = LD8(r5 + 0x16);
    /* 080E4CAA: strb r1, [r0,#0x16] */
    ST8(r0 + 0x16, r1);
    /* 080E4CAC: str r6, [r0,#0x2c] */
    ST32(r0 + 0x2C, r6);
    /* 080E4CAE: mov r2, #1 */
    r2 = 1;
    /* 080E4CB0: bl setFieldBattleObject_800F614 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5, R6) LR = (u32)0x80E4CB4 | 1u;
        CALL_LEAF(setFieldBattleObject_800F614, 0x80E4CB4);
        SYNC_CHECK(0x80E4CB4, R5, R6);
        lr = LR;
        RET_ASSERT(0x80E4CB4);
    }
L_080E4CB4:;
    /* 080E4CB4: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r2,
 * r3, r4, r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80E4C96_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_spawnType4Obj6EAsFieldObject_80E4C96);
    LR = return_address;
}

/*
 * battle_spawnType4Obj6EAsFieldObject_80E4C96(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnType4Obj6EAsFieldObject_80E4C96(void) {
    sub_80E4C96_typed(R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── t4_0x3e_80E4CB8 ── */
/*
 * t4_0x3e_80E4CB8: Per-frame state dispatcher for a clone battle object. It runs the handler for the object's
 * current state, then ticks its sprite animation. State 1 runs the clone update and state 2 frees the object.
 * State 0 calls battleObject_initCloneSpriteState_80E4CDC, whose purpose is not yet known.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4CB8-080E4CDC THUMB, bn6f asm31.s:105229). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x3e_80E4CB8_typed) */
static Next L_t4_0x3e_80E4CB8(void) {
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
L_080E4CB8:;
    /* 080E4CB8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4CBA: ldr r1, off_80E4CCC // =off_80E4CD0 */
    r1 = A_off_80E4CD0;
    /* 080E4CBC: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E4CBE: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E4CC0: mov lr, pc */
    lr = 0x80E4CC4;
    /* 080E4CC2: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80E4CC4, 0)) {
            RET_MISMATCH(0x80E4CC4);
        }
    }
    /* 080E4CC4: bl object_updateSprite */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E4CC8 | 1u;
        CALL_LEAF(object_updateSprite, 0x80E4CC8);
        SYNC_CHECK(0x80E4CC8, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E4CC8);
    }
    /* 080E4CC8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t4_0x3e_80E4CB8_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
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
    run(L_t4_0x3e_80E4CB8);
    LR = return_address;
    return R0;
}

/*
 * t4_0x3e_80E4CB8(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t4_0x3e_80E4CB8(void) {
    R0 = t4_0x3e_80E4CB8_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battleObject_initCloneSpriteState_80E4CDC ── */
/*
 * battleObject_initCloneSpriteState_80E4CDC: Proposed name: battleObject_initCloneSpriteState_80E4CDC. Sets up
 * a clone battle object. It sets the object's flag bit 0x2, loads its sprite and animation data, turns on the
 * shadow, sets the animation to 0, moves the object into the update state, and runs battle_cloneUpdate once.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4CDC-080E4D1E THUMB, bn6f asm31.s:105250). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_initCloneSpriteState_80E4CDC_typed) */
static Next L_battleObject_initCloneSpriteState_80E4CDC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR;
L_080E4CDC:;
    /* 080E4CDC: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080E4CDE: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E4CE0: mov r1, #2 */
    r1 = 2;
    /* 080E4CE2: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E4CE4: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080E4CE6: mov r1, #0xc */
    r1 = 0xC;
    /* 080E4CE8: mov r2, #0 */
    r2 = 0;
    /* 080E4CEA: mov r0, #0x80 */
    r0 = 0x80;
    /* 080E4CEC: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5) LR = (u32)0x80E4CF0 | 1u;
        CALL_LEAF(sprite_load, 0x80E4CF0);
        SYNC_CHECK(0x80E4CF0, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E4CF0);
    }
    /* 080E4CF0: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80E4CF4 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80E4CF4);
        SYNC_CHECK(0x80E4CF4, R4, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E4CF4);
    }
    /* 080E4CF4: bl sprite_hasShadow */
    {
        SYNC_SNAP(R2, R4, R5) LR = (u32)0x80E4CF8 | 1u;
        CALL_LEAF(sprite_hasShadow, 0x80E4CF8);
        SYNC_CHECK(0x80E4CF8, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E4CF8);
    }
    /* 080E4CF8: bl sprite_setField0x3Bit5 */
    {
        SYNC_SNAP(R2, R4, R5) LR = (u32)0x80E4CFC | 1u;
        CALL_LEAF(sprite_setField0x3Bit5, 0x80E4CFC);
        SYNC_CHECK(0x80E4CFC, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E4CFC);
    }
    /* 080E4CFC: mov r0, #1 */
    r0 = 1;
    /* 080E4CFE: bl sprite_setCurFrameBits0CAndFlags2Bit40_800302A */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x80E4D02 | 1u;
        CALL_LEAF(sprite_setCurFrameBits0CAndFlags2Bit40_800302A, 0x80E4D02);
        SYNC_CHECK(0x80E4D02, R4, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E4D02);
    }
    /* 080E4D02: mov r0, #0 */
    r0 = 0;
    /* 080E4D04: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080E4D06: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 080E4D08: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x80E4D0C | 1u;
        CALL_LEAF(sprite_setAnimation, 0x80E4D0C);
        SYNC_CHECK(0x80E4D0C, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E4D0C);
    }
    /* 080E4D0C: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80E4D10 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80E4D10);
        SYNC_CHECK(0x80E4D10, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E4D10);
    }
    /* 080E4D10: bl sprite_update */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80E4D14 | 1u;
        CALL_LEAF(sprite_update, 0x80E4D14);
        SYNC_CHECK(0x80E4D14, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E4D14);
    }
    /* 080E4D14: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    /* 080E4D16: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080E4D18: bl battle_cloneUpdate */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80E4D1C | 1u;
        CALL_LEAF(battle_cloneUpdate, 0x80E4D1C);
        SYNC_CHECK(0x80E4D1C, R4, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E4D1C);
    }
    /* 080E4D1C: pop {r4,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_initCloneSpriteState_80E4CDC_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_initCloneSpriteState_80E4CDC);
    LR = return_address;
    return R0;
}

/*
 * battleObject_initCloneSpriteState_80E4CDC(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battleObject_initCloneSpriteState_80E4CDC(void) {
    R0 = battleObject_initCloneSpriteState_80E4CDC_typed(R5);
    return DONE;
}

/* ── battle_cloneUpdate ── */
/*
 * battle_cloneUpdate: Per-frame update for a clone battle object that copies the first 12 bytes of the
 * animation block from its RelatedObject1 and maps related CurAnim 0→0/3→2/4→1/else→2 into its own CurAnim;
 * visibility (object flags bit 0x2) defaults hidden and is cleared either when CurAnim falls into the default
 * case or when the opposing alliance's player is blinded; on first call it spawns effect 0x5D and marks
 * phase-initialized=4.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4D1E-080E4D8A THUMB, bn6f asm31.s:105282). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_cloneUpdate_typed) */
static Next L_battle_cloneUpdate(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E4D1E:;
    /* 080E4D1E: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080E4D20: ldr r4, [r5,#oBattleObject_RelatedObject1Ptr] */
    r4 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E4D22: mov r0, #0x34 */
    r0 = 0x34;
    /* 080E4D24: add r0, r0, r4 */
    r0 = r0 + r4;
    /* 080E4D26: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080E4D28: mov r3, #0 */
    r3 = 0;
    /* 080E4D2A: mov r0, #0x34 */
    r0 = 0x34;
    /* 080E4D2C: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080E4D2E: stmia r0!, {r1-r3} */
    {
        u32 a = r0;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        r0 = a + 12;
    }
    /* 080E4D30: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E4D32: mov r1, #2 */
    r1 = 2;
    /* 080E4D34: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E4D36: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080E4D38: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080E4D3A: mov r1, #0 */
    r1 = 0;
    /* 080E4D3C: ldrb r0, [r4,#oBattleObject_CurAnim] */
    r0 = LD8(r4 + oBattleObject_CurAnim);
    /* 080E4D3E: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080E4D40: beq loc_80E4D56 */
    if (COND_EQ) {
        goto L_080E4D56;
    }
    /* 080E4D42: mov r1, #2 */
    r1 = 2;
    /* 080E4D44: cmp r0, #3 */
    nz = SUBS(r0, 3);
    /* 080E4D46: beq loc_80E4D56 */
    if (COND_EQ) {
        goto L_080E4D56;
    }
    /* 080E4D48: mov r1, #1 */
    r1 = 1;
    /* 080E4D4A: cmp r0, #4 */
    nz = SUBS(r0, 4);
    /* 080E4D4C: beq loc_80E4D56 */
    if (COND_EQ) {
        goto L_080E4D56;
    }
    /* 080E4D4E: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E4D50: mov r1, #2 */
    r1 = 2;
    /* 080E4D52: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080E4D54: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
L_080E4D56:;
    /* 080E4D56: strb r1, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r1);
    /* 080E4D58: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E4D5A: mov r1, #2 */
    r1 = 2;
    /* 080E4D5C: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E4D5E: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080E4D60: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080E4D62: bl battle_findPlayerByAlliance_800EB6C */
    {
        R0 = r0;
        R4 = r4;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R3, R5) LR = (u32)0x80E4D66 | 1u;
        CALL_LEAF(battle_findPlayerByAlliance_800EB6C, 0x80E4D66);
        SYNC_CHECK(0x80E4D66, R3, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E4D66);
    }
    /* 080E4D66: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E4D72;
    }
    /* 080E4D68: bne loc_80E4D72 */
    /* 080E4D6A: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E4D6C: mov r1, #2 */
    r1 = 2;
    /* 080E4D6E: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080E4D70: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
L_080E4D72:;
    /* 080E4D72: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E4D74: tst r0, r0 */
    nz = r0 & r0;
    /* 080E4D76: bne locret_80E4D88 */
    if (COND_NE) {
        goto L_080E4D88;
    }
    /* 080E4D78: mov r0, #0x34 */
    r0 = 0x34;
    /* 080E4D7A: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080E4D7C: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080E4D7E: mov r4, #0x5d */
    r4 = 0x5D;
    /* 080E4D80: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80E4D84 | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x80E4D84);
        SYNC_CHECK(0x80E4D84, R5);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E4D84);
    }
    /* 080E4D84: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080E4D86: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080E4D88:;
    /* 080E4D88: pop {r4,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_cloneUpdate_typed(u32 battle_object_pointer) {
    R5 = battle_object_pointer;
    u32 return_address = LR;
    run(L_battle_cloneUpdate);
    LR = return_address;
    return R0;
}

/*
 * battle_cloneUpdate(r5 = battle_object_pointer) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_cloneUpdate(void) {
    R0 = battle_cloneUpdate_typed(R5);
    return DONE;
}

/* ── object_spawnChildOfEntity ── */
/*
 * object_spawnChildOfEntity: Spawns a battle object of type 0x3E linked to a parent entity, copying the
 * parent's byte at +0x16 into the child and storing the parent pointer in child +0x4c; returns the parent
 * entity pointer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E4D8A-080E4DA2
 * THUMB, bn6f asm31.s:105346). Contract: inputs r1 r2 r3 r4 r5 lr; outputs r0 r4 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_spawnChildOfEntity_typed) */
static Next L_object_spawnChildOfEntity(void) {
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
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E4D8A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4D8C: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080E4D8E: mov r0, #0x3e */
    r0 = 0x3E;
    /* 080E4D90: bl object_spawnType4 */
    {
        R0 = r0;
        LR = (u32)0x80E4D94 | 1u;
        CALL_LEAF(object_spawnType4, 0x80E4D94);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E4D94);
    }
    /* 080E4D94: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E4D96: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080E4D98: beq locret_80E4DA0 */
    if (COND_EQ) {
        goto L_080E4DA0;
    }
    /* 080E4D9A: ldrb r1, [r5,#0x16] */
    r1 = LD8(r5 + 0x16);
    /* 080E4D9C: strb r1, [r0,#0x16] */
    ST8(r0 + 0x16, r1);
    /* 080E4D9E: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
L_080E4DA0:;
    /* 080E4DA0: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r2,
 * r3, r4, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_spawnChildOfEntity_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 parent_source_entity) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = parent_source_entity;
    u32 return_address = LR;
    run(L_object_spawnChildOfEntity);
    LR = return_address;
    return R0;
}

/*
 * object_spawnChildOfEntity(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = parent_source_entity) -> r0. The other
 * results its contract lists (r4 r7) stay in the guest registers as the lifted body leaves them. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next object_spawnChildOfEntity(void) {
    R0 = object_spawnChildOfEntity_typed(R1, R2, R3, R4, R5);
    return DONE;
}

/* ── object_resetChildEntityState ── */
/*
 * object_resetChildEntityState: Resets a spawned child entity's state byte to the inactive value 8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E4DA2-080E4DB0
 * THUMB, bn6f asm31.s:105365). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_resetChildEntityState_typed) */
static Next L_object_resetChildEntityState(void) {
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
    /* 080E4DA2: mov r1, #8 */
    r1 = 8;
    /* 080E4DA4: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
    /* 080E4DA6: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void object_resetChildEntityState_typed(u32 object_pointer) {
    R0 = object_pointer;
    u32 return_address = LR;
    run(L_object_resetChildEntityState);
    LR = return_address;
}

/*
 * object_resetChildEntityState(r0 = object_pointer) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next object_resetChildEntityState(void) {
    object_resetChildEntityState_typed(R0);
    return DONE;
}

/* ── t4_0x3f_80E4DB0 ── */
void fly_in_init(BattleObject *obj);
u32 battleObject_tickCurActionAndSprite(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Run the current state handler of the fly-in battle object. Returns the object
 * address the caller continues with: the per-frame tick supplies its own, the
 * other states keep the one passed in. */
static u32 run_battle_object_state_t4_0x3f_80E4DB0(BattleObject *battle_object, u32 object_address) {
    switch (battle_object->CurState) {
    case CUR_STATE_INITIALIZE:
        fly_in_init(battle_object);
        break;
    case CUR_STATE_UPDATE: /* per-frame tick of the current action and sprite */
        object_address = battleObject_tickCurActionAndSprite(battle_object);
        break;
    case CUR_STATE_DESTROY: /* release the object's slot */
        release_battle_object_memory(battle_object);
        break;
    default: /* no handler: states outside the table do not occur */
        break;
    }
    return object_address;
}

/* t4_0x3f_80E4DB0: runs the handler for the object's current state, then returns
 * to the caller. Inputs: r5 = battle object, lr = return address. */
Next t4_0x3f_80E4DB0(void) {
    u32 saved_r4 = R4;
    u32 return_address = LR;
    R5 = run_battle_object_state_t4_0x3f_80E4DB0(G(BattleObject, R5), R5);
    /* The handlers may overwrite LR; restore the caller's return address. */
    LR = return_address;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_flyInInit ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);
FrontDirection front_direction_of(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 battleObject_tickCurActionAndSprite(BattleObject *obj);

enum {
    FLY_IN_SPRITE_LOAD_FLAGS = 0x80,
    FLY_IN_SPRITE_CATEGORY = 0x10,
    FLY_IN_SPRITE_INDEX = 0x30,
    FLY_IN_START_DISTANCE_X = 0x5F0000,
    FLY_IN_START_HEIGHT_Z = 0x280000,
    FLY_IN_SPEED_X = 0x208000,
    FLY_IN_LAUNCH_SPEED_Z = 0xC8000,
    FLY_IN_SOUND = 0x188,
    FLY_IN_ANIMATION = 4
};

/* Snap the object's panel column to the closest panel in its row. If no panel
 * matches, land one column in front instead. */
static void snap_to_landing_panel(BattleObject *obj) {
    u32 alliance = obj->Alliance;
    u32 directionFlip = obj->DirectionFlip;
    u32 panelFilter = (alliance ^ directionFlip) ^ 1;
    u32 panelY = obj->PanelY;

    PanelParamPair params = get_alliance_dependent_panel_param_args(byte_80E4E74, obj);
    /* The search only hands its caller value back, so none is needed here. */
    PanelSearchWithCompare closest = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
        panelFilter, panelY, params.param, params.args, 0, obj);

    u32 panelX = closest.search.position;
    if (panelX == 0) {
        /* No match: step one column ahead of the current column. */
        u32 frontDirection = front_direction_of(obj).facing_multiplier;
        panelX = frontDirection + obj->PanelX;
    }
    obj->PanelX = panelX;
}

/* Set up a fly-in: load the sprite, pick the landing panel, start the flight
 * arc, hand over to the update state and run its first tick. Returns the object
 * pointer as the tick leaves it. */
static u32 fly_in_and_tick(BattleObject *obj) {
    load_object_sprite_sprite_load(FLY_IN_SPRITE_LOAD_FLAGS, FLY_IN_SPRITE_CATEGORY, FLY_IN_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* Unless Param2 is set, choose the landing panel from the object's row. */
    if (obj->Param2 == 0) {
        snap_to_landing_panel(obj);
    }
    set_coordinates_from_panels(obj);

    /* Start the arc: offset X back from the front, set Z and launch velocities. */
    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 newX = obj->XCoord - FLY_IN_START_DISTANCE_X * direction;
    obj->XCoord = newX;
    obj->ZCoord = FLY_IN_START_HEIGHT_Z;
    obj->XVelocity = FLY_IN_SPEED_X * direction;
    obj->ZVelocity = FLY_IN_LAUNCH_SPEED_Z;
    obj->Timer = BATTLE_OBJECT_TIMER_BRIEF_WAIT;
    set_sprite_palette(obj->Param1, (ObjectHeader *)obj);

    /* Make the object visible and play the fly-in sound. */
    (obj)->Flags = (obj)->Flags | OBJECT_FLAG_VISIBLE;
    play_sound_effect(FLY_IN_SOUND, newX);

    obj->CurAnimAndCurAnimCopy = FLY_IN_ANIMATION;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, FLY_IN_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    sprite_update_frame((ObjectHeader *)obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return battleObject_tickCurActionAndSprite(obj);
}

void fly_in_init(BattleObject *obj) {
    fly_in_and_tick(obj);
}

Next object_flyInInit(void) {
    u32 saved_r4 = R4;
    R5 = fly_in_and_tick(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickCurActionAndSprite_80E4E84 ── */
BattleOverResult check_battle_over(void);
SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);
u32 hop_action_handler(BattleObject *battleObject);
void battle_hop_update(BattleObject *obj);
u32 update_slide_attack_object(BattleObject *obj);
u32 tick_timer_and_highlight_panel(BattleObject *obj);

/* CurAction values of this object: byte offsets into its handler table. */
enum { ACTION_HOP_START = 0, ACTION_HOP_UPDATE = 4, ACTION_SLIDE_ATTACK = 8, ACTION_TIMER_HIGHLIGHT = 12 };

/* Ticks one battle object's current action and refreshes its sprite.
 * When the battle check returns nonzero, the object is switched to the destroy
 * state instead. Returns the object's address.
 * The action handlers keep working on the same object, which is then used for
 * the sprite update. */
u32 battleObject_tickCurActionAndSprite(BattleObject *obj) {
    if (check_battle_over().result != 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return (uintptr_t)obj;
    }

    switch (obj->CurAction) {
    case ACTION_HOP_START:
        hop_action_handler(obj);
        break;
    case ACTION_HOP_UPDATE:
        battle_hop_update(obj);
        break;
    case ACTION_SLIDE_ATTACK:
        update_slide_attack_object(obj);
        break;
    case ACTION_TIMER_HIGHLIGHT:
        tick_timer_and_highlight_panel(obj);
        break;
    default: /* outside the handler table: out of domain */
        break;
    }

    /* The kept values only pass through to results that nothing here reads. */
    update_battle_object_sprite_UpdateBattleObjectSprite(obj, 0, 0);
    return (uintptr_t)obj;
}

/* 080E4E84: battleObject_tickCurActionAndSprite (bn6f asm31.s:105474)
 * inputs: r5; outputs: r5 */
Next battleObject_tickCurActionAndSprite_80E4E84(void) {
    u32 saved_r4 = R4;
    R5 = battleObject_tickCurActionAndSprite(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_hopActionHandler ── */
u32 spawn_flipped_illusion(BattleObject *object);
void battle_hop_update(BattleObject *obj);

/* Hop action: spawn the flipped illusion, set the object's current action,
 * then run the first hop update. Returns the battle object's address. */
u32 hop_action_handler(BattleObject *battleObject) {
    spawn_flipped_illusion(battleObject);
    battleObject->CurAction = CUR_ACTION_WAIT_ANIM;
    battle_hop_update(battleObject);
    return (uintptr_t)battleObject;
}

/* battle_hopActionHandler(r5 = battle object) -> r5 */
Next battle_hopActionHandler(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = hop_action_handler(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_hopUpdate ── */
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
void spawn_illusion_at_feet(BattleObject *object);
void highlight_facing_panels(BattleObject *battleObject);

/* battle_hopUpdate: one frame of a hop. Advance the object along its arc. When the
 * hop timer runs out, snap it to the panel it faces, launch the next hop toward
 * that panel, spawn an illusion, and queue the next action. Then highlight the
 * facing panels every frame. */

enum {
    HOP_TIMER_RESET = 2,            /* frames until the next hop starts */
    HOP_Z_START = 0x1E0000,         /* height at the start of a hop */
    HOP_X_STEP_PER_PANEL = 0xA0000, /* X distance covered per panel of facing direction */
    HOP_X_VEL_PER_PANEL = 0x50000,  /* X velocity per panel of facing direction */
    HOP_Z_VELOCITY = 0xF0000,       /* upward velocity at the start of a hop */
    HOP_ANIM_ID = 3,
    HOP_NEXT_ACTION = 8
};

void battle_hop_update(BattleObject *obj) {
    /* Integrate position: X moves forward, Z falls. */
    obj->XCoord += obj->XVelocity;
    obj->ZCoord -= obj->ZVelocity;

    if (--obj->Timer == 0) {
        obj->Timer = HOP_TIMER_RESET;

        /* Land on the panel in front, then start the next hop toward it. */
        set_coordinates_from_panels(obj);
        u32 facing = front_direction_of(obj).facing_multiplier;

        obj->XCoord -= HOP_X_STEP_PER_PANEL * facing;
        obj->ZCoord = HOP_Z_START;
        obj->XVelocity = HOP_X_VEL_PER_PANEL * facing;
        obj->ZVelocity = HOP_Z_VELOCITY;
        obj->CurAnim = HOP_ANIM_ID;

        spawn_illusion_at_feet(obj);
        obj->CurAction = HOP_NEXT_ACTION;
    }

    highlight_facing_panels(obj);
}

/* Adapter: the object stays where the caller put it; the saved registers are kept across the callees. */
Next battle_hopUpdate(void) {
    u32 kept_r5 = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    battle_hop_update(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── battle_updateSlideAttackObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_updateSlideAttackObject(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
BattleObject *spawn_hits_on_panel_and_neighbors(BattleObject *object, u32 carried_first, u32 carried_second,
                                                u32 carried_third);

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_battle_updateSlideAttackObject(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CrackPanelResult_object_crackPanelDup1 crack_panel_object_crackPanelDup1(u32 x, u32 y);
void highlight_facing_panels(BattleObject *battleObject);

/* Slide attack object: each frame it advances by its velocity. When its timer runs out
 * it lands on its panel (impact or collision region, see below), then it is highlighted. */

enum {
    SLIDE_IMPACT_PANEL_FLAG = 0x10, /* panel parameter bit: landing here is an impact */
    SLIDE_IMPACT_SHAKE_MAGNITUDE = 2,
    SLIDE_IMPACT_SHAKE_FRAMES = 0x1E,
    SLIDE_IMPACT_SFX = 0xC0,
    SLIDE_QUAKE_SFX = 0x10D,
    SLIDE_COLLISION_PARAMS = 0x1505FF01,
    SLIDE_COLLISION_KIND = 3,
    SLIDE_LANDING_EFFECT_PARAMS = 0x15,
    SLIDE_AFTERMATH_TIMER = 0x2D,
    SLIDE_AFTERMATH_ACTION = 0xC
};

/* Landing on an impact panel: spawn hits, shake the screen, play sounds, crack the panels
 * (the centre, and the two panels above and below if Param4 is 1). */
static void slide_impact(BattleObject *obj) {
    u32 sound_param;

    /* the neighbour-hit spawner needs no carried values from this attack */
    spawn_hits_on_panel_and_neighbors(obj, 0, 0, 0);

    /* the sound parameter is what the camera shake call leaves behind, for both sounds */
    sound_param = call_camera_initShakeEffect_80302a8_battle_updateSlideAttackObject(SLIDE_IMPACT_SHAKE_MAGNITUDE,
                                                                                     SLIDE_IMPACT_SHAKE_FRAMES);
    play_sound_effect(SLIDE_IMPACT_SFX, sound_param);
    play_sound_effect(SLIDE_QUAKE_SFX, sound_param);

    if (obj->Param3 != 0) {
        crack_panel_object_crackPanelDup1(obj->PanelX, obj->PanelY);
        if (obj->Param4 == 1) {
            crack_panel_object_crackPanelDup1(obj->PanelX, obj->PanelY - 1);
            crack_panel_object_crackPanelDup1(obj->PanelX, obj->PanelY + 1);
        }
    }

    /* The attack lingers for a while, then goes to its aftermath action */
    obj->Timer = SLIDE_AFTERMATH_TIMER;
    obj->CurAction = SLIDE_AFTERMATH_ACTION;
}

/* Landing on a non-impact panel: spawn a collision region, then the landing effect,
 * and mark the object for destruction. */
static void slide_spawn_collision(BattleObject *obj) {
    spawn_collision_region_impl(obj->PanelX, obj->PanelY, obj->Element, 0, SLIDE_COLLISION_PARAMS, obj,
                                obj->DamageAndStaminaDamageCounterDisabler, SLIDE_COLLISION_KIND);

    spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, SLIDE_LANDING_EFFECT_PARAMS);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Timer expired: resolve the landing on the panel under the object. */
static void slide_land(BattleObject *obj) {
    u32 panel_params = call_object_getPanelParameters_battle_updateSlideAttackObject(obj->PanelX, obj->PanelY);

    if (panel_params & SLIDE_IMPACT_PANEL_FLAG) {
        slide_impact(obj);
    } else {
        slide_spawn_collision(obj);
    }
}

/* Per-frame update: move, count down, land when the timer expires and highlight the
 * facing panels. Returns the object's address. */
u32 update_slide_attack_object(BattleObject *obj) {
    obj->XCoord += obj->XVelocity;
    obj->ZCoord -= obj->ZVelocity;

    if (--obj->Timer == 0) {
        slide_land(obj);
    }

    highlight_facing_panels(obj);
    return (uintptr_t)obj;
}

/* The original pushes r4, r6 and r7 on entry and pops them on every return path,
 * so the adapter saves them here and writes them back before returning. */
Next battle_updateSlideAttackObject(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R5 = update_slide_attack_object(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimerAndHighlightPanel_80E4FB6 ── */
void highlight_facing_panels(BattleObject *battleObject);

/* Count down the object's timer by one. When it reaches zero, switch the object to its
 * destroy state. Then refresh the highlight on the panels it faces.
 * Returns the address of the object, unchanged. */
u32 tick_timer_and_highlight_panel(BattleObject *obj) {
    if (--obj->Timer == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    highlight_facing_panels(obj);
    return (uintptr_t)obj;
}

/* battleObject_tickTimerAndHighlightPanel_80E4FB6(r5 = obj) -> r5 */
Next battleObject_tickTimerAndHighlightPanel_80E4FB6(void) {
    R5 = tick_timer_and_highlight_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setupCrackPanelEffect ── */
enum {
    CRACK_PANEL_OBJECT_INDEX = 0x3F /* type-4 object: crack-panel effect */
};

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawns a crack-panel effect object. If the spawn succeeded, copies the panel
 * position, element and the source object's alliance/direction flags into it, and
 * sets its damage and counter-disabler word. */
SetupCrackPanelEffectResult setup_crack_panel_effect(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                     BattleObject *sourceObj, u32 damage) {
    SpawnedBattleObject spawned = spawn_type4(CRACK_PANEL_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);
    SetupCrackPanelEffectResult result = {panelX, panelY, element};

    if (spawned.object != NULL) {
        BattleObject *effect = spawned.object;

        effect->PanelX = panelX;
        effect->PanelY = panelY;
        effect->Element = element;
        result.allianceOrPanelX = sourceObj->AllianceAndDirectionFlip;
        effect->AllianceAndDirectionFlip = result.allianceOrPanelX;
        effect->DamageAndStaminaDamageCounterDisabler = damage;
    }
    return result;
}

Next battle_setupCrackPanelEffect(void) {
    u32 source = R5;
    SetupCrackPanelEffectResult out = setup_crack_panel_effect(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = out.allianceOrPanelX;
    R3 = out.element;
    R5 = source;
    RETURN_TO_CALLER();
}

/* ── battleObject_highlightFacingPanels_80E4FE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);
/* generated wrapper: highlightPanelIfSomeCondition_8109660 calls its typed function highlight_panels_in_list directly (C values, no guest registers) */
static inline void call_highlightPanelIfSomeCondition_8109660(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction) {
    highlight_panels_in_list(baseCol, baseRow, listIndex, direction);
}

/* Highlight the panels in front of a battle object: its panel X/Y, plus its
 * alliance flipped by its direction, passed to the panel highlighter.
 * The highlighter's results are not needed; r0-r3 are clobbered and r5 is unchanged. */
#define FACING_PANEL_HIGHLIGHT_KIND 4u

void highlight_facing_panels(BattleObject *battleObject) {
    u32 panelX = battleObject->PanelX;
    u32 panelY = battleObject->PanelY;
    u32 alliance = battleObject->Alliance;
    u32 directionFlip = battleObject->DirectionFlip;

    call_highlightPanelIfSomeCondition_8109660(panelX, panelY, FACING_PANEL_HIGHLIGHT_KIND, alliance ^ directionFlip);
}

Next battleObject_highlightFacingPanels_80E4FE8(void) {
    highlight_facing_panels(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnFlippedIllusion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_spawnFlippedIllusion(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);
/* generated wrapper: spawnIllusionObject_80E33FA calls its typed function spawn_illusion_object directly (C values, no guest registers) */
static inline u32 call_spawnIllusionObject_80E33FA_spawnFlippedIllusion(u32 r1, u32 r2, u32 r3, u32 r4,
                                                                        BattleObject *parent, u32 extra0, u32 extra1) {
    return (u32)(uintptr_t)spawn_illusion_object(r1, r2, r3, r4, parent, extra0, extra1).parent;
}

enum { FLIPPED_ILLUSION_BASE_ATTR = 0x43010, FLIPPED_ILLUSION_RESOURCE = 0x83E0, FLIPPED_ILLUSION_TYPE = 0xE };

/* Spawn an illusion at the parent's position with its effective facing. */
u32 spawn_flipped_illusion(BattleObject *object) {
    u32 flip = call_object_getFlip_spawnFlippedIllusion(object);
    u32 spawn_attr = (flip << 24) | FLIPPED_ILLUSION_BASE_ATTR;

    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    return call_spawnIllusionObject_80E33FA_spawnFlippedIllusion(x, y, z, spawn_attr, object, FLIPPED_ILLUSION_RESOURCE,
                                                                 FLIPPED_ILLUSION_TYPE);
}

/* spawnFlippedIllusion(r5 = object), preserving the parent object. */
Next spawnFlippedIllusion(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_flipped_illusion(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── spawnIllusionAtFeet ── */
ObjectFlip read_object_flip(BattleObject *obj);
illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);

/* Spawn an illusion object at the feet of the given battle object.
 * The object's flip direction goes into the top byte of the spawn parameter word. */
enum {
    ILLUSION_SPAWN_FLAGS = 0x33010,   /* base spawn parameter word for the illusion */
    ILLUSION_FEET_OFFSET_Y = 0x40000, /* Y offset added to place it at the feet */
    ILLUSION_EFFECT_ID = 0x83E0,      /* first extra var stored in the illusion */
    ILLUSION_EFFECT_PARAM = 0xE       /* second extra var stored in the illusion */
};

void spawn_illusion_at_feet(BattleObject *object) {
    u32 flip = read_object_flip(object).flipped;
    u32 flags = (flip << 24) | ILLUSION_SPAWN_FLAGS;

    u32 x = object->XCoord;
    u32 y = object->YCoord + ILLUSION_FEET_OFFSET_Y;
    u32 z = object->ZCoord;

    spawn_illusion_object(x, y, z, flags, object, ILLUSION_EFFECT_ID, ILLUSION_EFFECT_PARAM);
}

Next spawnIllusionAtFeet(void) {
    /* The spawn code changes these two; the original ends with both as on entry. */
    u32 saved_r4 = R4;
    u32 parent = R5;
    spawn_illusion_at_feet(G(BattleObject, parent));
    R4 = saved_r4;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnHitsOnPanelAndNeighbors_80E5050 ── */
HitEntryRegisters spawn_hit_on_flagged_panel(u32 panelA, u32 panelB, BattleObject *battleObject, u32 r4, u32 r6,
                                             u32 r7);

enum { NEIGHBOR_ROW_DISTANCE = 1 };

/* Spawn a hit on the object's panel, then on the row above it and the row below it.
 * The carried values are only handed on to the hit spawner.
 * Returns the object. */
BattleObject *spawn_hits_on_panel_and_neighbors(BattleObject *object, u32 carried_first, u32 carried_second,
                                                u32 carried_third) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;

    /* Hit the object's own panel. */
    spawn_hit_on_flagged_panel(panel_x, panel_y, object, carried_first, carried_second, carried_third);

    /* Hit the row above. */
    spawn_hit_on_flagged_panel(panel_x, panel_y - NEIGHBOR_ROW_DISTANCE, object, carried_first, carried_second,
                               carried_third);

    /* Hit the row below. */
    spawn_hit_on_flagged_panel(panel_x, panel_y + NEIGHBOR_ROW_DISTANCE, object, carried_first, carried_second,
                               carried_third);

    return object;
}

/* battle_spawnHitsOnPanelAndNeighbors_80E5050: r5 = object -> r5 */
Next battle_spawnHitsOnPanelAndNeighbors_80E5050(void) {
    u32 kept_r4 = R4, kept_r6 = R6, kept_r7 = R7;
    R5 = (u32)(uintptr_t)spawn_hits_on_panel_and_neighbors(G(BattleObject, R5), R4, R6, R7);
    R4 = kept_r4;
    R6 = kept_r6;
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnHitOnFlaggedPanel_80E5068 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_spawnHitOnFlaggedPanel_80E5068(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

typedef struct {
    u32 regionParams, collisionParams, object, damage, regionColors;
} call_object_spawnCollisionRegion_result_battle_spawnHitOnFlaggedPanel_80E5068;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_spawnHitOnFlaggedPanel_80E5068
call_object_spawnCollisionRegion_battle_spawnHitOnFlaggedPanel_80E5068(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                       BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_spawnHitOnFlaggedPanel_80E5068){
        region.element, r4, (u32)(uintptr_t)region.template_object, r6, r7};
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_spawnHitOnFlaggedPanel_80E5068;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_spawnHitOnFlaggedPanel_80E5068
call_object_getCoordinatesForPanels_battle_spawnHitOnFlaggedPanel_80E5068(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_spawnHitOnFlaggedPanel_80E5068){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: spawn_t1_0x0_EffectObject calls its typed function spawn_effect_object_0 directly (C values, no guest registers) */
static inline void call_spawn_t1_0x0_EffectObject_battle_spawnHitOnFlaggedPanel_80E5068(u32 x, u32 y, u32 z,
                                                                                        u32 params) {
    spawn_effect_object_0(x, y, z, params);
}

#define PANEL_FLAGGED_BIT    0x10u
#define HIT_COLLISION_PARAMS 0x1505FF01u
#define HIT_COLLISION_KIND   3u
#define HIT_EFFECT_ID        0x34u

/* Spawn the collision and its visual effect only on flagged panels.
 * Preserve the caller's panel, object and collision arguments. */
HitEntryRegisters spawn_hit_on_flagged_panel(u32 column, u32 row, BattleObject *battleObject, u32 savedCollisionParams,
                                             u32 savedDamage, u32 savedRegionColors) {
    u32 panelFlags = call_object_getPanelParameters_battle_spawnHitOnFlaggedPanel_80E5068(column, row);

    if (panelFlags & PANEL_FLAGGED_BIT) {
        u8 element = battleObject->Element;
        u32 damage = battleObject->DamageAndStaminaDamageCounterDisabler;

        call_object_spawnCollisionRegion_battle_spawnHitOnFlaggedPanel_80E5068(
            column, row, element, 0, HIT_COLLISION_PARAMS, battleObject, damage, HIT_COLLISION_KIND);

        /* Place the hit effect at the panel's screen coordinates. */
        call_object_getCoordinatesForPanels_result_battle_spawnHitOnFlaggedPanel_80E5068 coords =
            call_object_getCoordinatesForPanels_battle_spawnHitOnFlaggedPanel_80E5068(column, row);

        call_spawn_t1_0x0_EffectObject_battle_spawnHitOnFlaggedPanel_80E5068(coords.x, coords.y, 0, HIT_EFFECT_ID);
    }

    return (HitEntryRegisters){column, row, savedCollisionParams, battleObject, savedDamage, savedRegionColors};
}

Next battle_spawnHitOnFlaggedPanel_80E5068(void) {
    HitEntryRegisters entry = spawn_hit_on_flagged_panel(R0, R1, G(BattleObject, R5), R4, R6, R7);
    R0 = entry.r0;
    R1 = entry.r1;
    R4 = entry.r4;
    R5 = (u32)(uintptr_t)entry.r5;
    R6 = entry.r6;
    R7 = entry.r7;
    RETURN_TO_CALLER();
}

/* ── t4_0x40_80E50C4 ── */
void init_extra_vars_and_enter_update(BattleObject *object);
void scripted_effect_tick(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Runs the handler for the current state of the scripted-effect object:
 * set up, tick the effect script, or free the object. */
static void run_state_handler(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_extra_vars_and_enter_update(obj);
        break;
    case CUR_STATE_UPDATE:
        scripted_effect_tick(obj);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* t4_0x40_80E50C4: runs the handler for the current state of the object in r5,
 * which is left in r5 for the caller. The return address slot stays reserved
 * during the call, so the handler runs at the original's stack depth. */
Next t4_0x40_80E50C4(void) {
    u32 object = R5;
    SP -= 4;
    run_state_handler(G(BattleObject, R5));
    SP += 4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_initExtraVarsAndEnterUpdate ── */
void scripted_effect_tick(BattleObject *obj);
void ai_sortEnemyPanelCoords_impl(BattleObject *battleObj);

enum { SCRIPTED_PANEL_COUNT = 3 };

/* Start a scripted effect: its script is the sorted list of enemy panels in its own extra bytes. */
void init_extra_vars_and_enter_update(BattleObject *object) {
    ai_sortEnemyPanelCoords_impl(object);
    object->ExtraBytes60 = (u8 *)&object->ExtraWord64;
    object->Param2 = SCRIPTED_PANEL_COUNT;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    scripted_effect_tick(object);
}

/* object_initExtraVarsAndEnterUpdate(r5 = battle object) */
Next object_initExtraVarsAndEnterUpdate(void) {
    init_extra_vars_and_enter_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_scriptedEffectTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_object_scriptedEffectTick(void) {
    return check_battle_over().result;
}

PanelSpawnResult_sub_80CE6E6 spawn_panel_object_sub_80CE6E6(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                            u32 spawn_params, BattleObject *source,
                                                            u32 damage_disabler);
/* generated wrapper: battle_spawnPanelObjectFromSource_80CE6E6 calls its typed function spawn_panel_object_sub_80CE6E6 directly (C values, no guest registers) */
static inline void call_sub_80CE6E6(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                    BattleObject *source, u32 damage_disabler) {
    spawn_panel_object_sub_80CE6E6(panel_x, panel_y, element, spawn_z, spawn_params, source, damage_disabler);
}

enum {
    SCRIPT_PANEL_X_MASK = 0x07, /* bits of a script byte that hold the panel column */
    SCRIPT_PANEL_Y_SHIFT = 4    /* the panel row is in the high nibble */
};

/* Per-frame tick for a scripted-effect battle object.
 *
 * - If the battle is already over, the object is destroyed immediately.
 * - On the first tick of its action (CurAction == 0) the action is marked
 *   started, one byte is consumed from the object's script stream, and a
 *   panel object is spawned on the panel that byte names, with this object's
 *   element, Param1 and damage word; the action Timer is then seeded.
 * - Every tick the Timer counts down; when it expires, Param2 counts the
 *   remaining repetitions: while any remain, CurAction is cleared so the
 *   effect runs again, otherwise the object is destroyed. */
void scripted_effect_tick(BattleObject *obj) {
    bool destroyed = false;

    if (call_battle_isBattleOver_object_scriptedEffectTick() != 0) {
        destroyed = true;
    } else {
        /* First frame of the scripted action: kick off the sub-effect. */
        if (obj->CurAction == 0) {
            obj->CurAction = 1;

            /* Consume one script byte and split it into the target panel. */
            u8 *cursor = obj->ExtraBytes60;
            obj->ExtraBytes60 = cursor + 1;
            u8 script = *cursor;
            u32 panel_x = script & SCRIPT_PANEL_X_MASK;
            u32 panel_y = script >> SCRIPT_PANEL_Y_SHIFT;

            u32 element = obj->Element;
            u32 spawn_params = obj->Param1;
            u32 damage_disabler = obj->DamageAndStaminaDamageCounterDisabler;

            call_sub_80CE6E6(panel_x, panel_y, element, 0, spawn_params, obj, damage_disabler);

            obj->Timer = BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP;
        }

        /* Countdown the action timer, then the repetition counter. */
        s32 timer = obj->Timer - 1;
        obj->Timer = timer;
        if (timer <= 0) {
            if (--obj->Param2 != 0) {
                obj->CurAction = 0; /* restart the action */
            } else {
                destroyed = true; /* no repetitions left */
            }
        }
    }

    if (destroyed) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

Next object_scriptedEffectTick(void) {
    u32 entry_r4 = R4; /* register form: the callee clobbers r4 and r6; the original push {r4,r6} / pop restores them */
    u32 entry_r6 = R6; /* register form: saved entry r6 for the restore below */
    scripted_effect_tick(G(BattleObject, R5));
    R4 = entry_r4; /* register form: restore r4 (original pop) */
    R6 = entry_r6; /* register form: restore r6 (original pop) */
    RETURN_TO_CALLER();
}

/* ── battle_spawnHitObject ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    HIT_OBJECT_TYPE4_INDEX = 0x40, /* type-4 object index of the hit object */
};

/* battle_spawnHitObject (080E5150): spawn a hit object and link it to the source
 * object, giving it the element, the source's alliance/direction and the damage.
 * If no object slot is free, nothing is written. */
SpawnedBattleObject spawn_damage_hit_object(u32 x, u32 element, u32 z, u32 params, BattleObject *source, u32 damage) {
    SpawnedBattleObject out;
    BattleObject *object;

    out = spawn_type4(HIT_OBJECT_TYPE4_INDEX, x, element, z, params);
    object = out.object;
    if (object == NULL) {
        return out;
    }

    /* Link the new object to its source and copy the source's alliance/direction bits */
    object->RelatedObject1Ptr = source;
    object->Element = element;
    object->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    object->Flags &= ~OBJECT_FLAG_UPDATE_DURING_TIMESTOP; /* header flag bit cleared once the hit object is set up */
    out.list_head_or_slot_map = object->Flags;
    return out;
}

/* battle_spawnHitObject: r1..r4 -> spawn arguments, r5 -> source object, r6 -> damage */
Next battle_spawnHitObject(void) {
    u32 source = R5;
    SpawnedBattleObject out = spawn_damage_hit_object(R1, R2, R3, R4, G(BattleObject, source), R6);
    R1 = out.list_head_or_slot_map;
    R3 = out.z_or_pool_end;
    R5 = source;
    RETURN_TO_CALLER();
}

/* ── ai_sortEnemyPanelCoords ── */
PositiveRngResult step_positive_rng(void);
u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex);
OrderedPair order_pair_by_alliance_flip(u32 valueA, u32 valueB, BattleObject *object);

enum {
    NAVI_NAME_ID_MAX = 0xAE, /* name IDs of navis and of viruses */
    VIRUS_NAME_ID_MIN = 0x100,
    VIRUS_NAME_ID_MAX = 0x1C3,
    SIDE_TARGET_MAX = 4, /* one name ID search finds at most this many */
    TARGET_LIST_SIZE = 2 * SIDE_TARGET_MAX,
    TARGET_PAIR = 2,
    SORTED_PANEL_COUNT = 3,
    SECOND_TARGET_BIT = 4 /* random bit that picks the second of two equal targets */
};

/* With two targets, the one with more HP is hit twice. Equal HP leaves it to chance. */
static BattleObject *pick_target_hit_twice(BattleObject *first, BattleObject *second) {
    if (first->HP < second->HP) {
        return second;
    }
    if (first->HP > second->HP) {
        return first;
    }
    return step_positive_rng().value & SECOND_TARGET_BIT ? second : first;
}

/* Write the panels of three enemies into the object's extra bytes (row in the high half, column in the low half),
 * sorted from front to back. With fewer than three enemies some are taken more than once. Without an enemy the bytes are 0,
 * which is no panel (docs/ORIGINAL_BUGS.md 41). */
void ai_sortEnemyPanelCoords_impl(BattleObject *battleObj) {
    BattleObject *targets[TARGET_LIST_SIZE] = {NULL};
    u32 enemy_side = battleObj->Alliance ^ 1;
    u32 count = collect_enemies_in_name_range(targets, 0, NAVI_NAME_ID_MAX, enemy_side);
    count += collect_enemies_in_name_range(&targets[count], VIRUS_NAME_ID_MIN, VIRUS_NAME_ID_MAX, enemy_side);
    if (count == TARGET_PAIR) {
        targets[count] = pick_target_hit_twice(targets[0], targets[1]);
    } else {
        for (; count < SORTED_PANEL_COUNT; count++) {
            targets[count] = targets[0];
        }
    }

    u8 *panels = (u8 *)&battleObj->ExtraWord64;
    for (u32 i = 0; i < SORTED_PANEL_COUNT; i++) {
        const BattleObject *target = targets[i];
        panels[i] = target == NULL ? 0 : target->PanelX | target->PanelY << 4;
    }

    for (u32 i = 0; i < SORTED_PANEL_COUNT - 1; i++) {
        for (u32 j = i + 1; j < SORTED_PANEL_COUNT; j++) {
            OrderedPair pair = order_pair_by_alliance_flip(panels[i], panels[j], battleObj);
            panels[i] = pair.first;
            panels[j] = pair.second;
        }
    }
}

/* ai_sortEnemyPanelCoords(r5 = battle object) */
Next ai_sortEnemyPanelCoords(void) {
    ai_sortEnemyPanelCoords_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_orderPairByAllianceFlip ── */
/* Two values returned by the ordering helper. */

/* Mask that takes the low nibble of a value: the battle sort key. */
enum { SORT_KEY_NIBBLE_MASK = 0xF };

/* Orders a pair of values by their low nibbles (battle sort key).
 * When the object's alliance and direction-flip agree, the lower nibble
 * goes first; when they differ, the order is reversed. Equal nibbles
 * fall back to a signed compare of the full values, which is not
 * reversed by the flip. */
OrderedPair order_pair_by_alliance_flip(u32 valueA, u32 valueB, BattleObject *object) {
    u8 alliance = object->Alliance;
    u8 directionFlip = object->DirectionFlip;
    bool flipped = (alliance ^ directionFlip) != 0;

    u32 nibbleA = valueA & SORT_KEY_NIBBLE_MASK;
    u32 nibbleB = valueB & SORT_KEY_NIBBLE_MASK;
    int nibbleOrder = (nibbleA > nibbleB) - (nibbleA < nibbleB);

    /* Positive means "swap" once the flip is taken into account. */
    int swapVote = flipped ? nibbleOrder : -nibbleOrder;

    bool swap;
    if (swapVote != 0) {
        swap = swapVote > 0;
    } else {
        swap = (s32)valueA > (s32)valueB;
    }

    OrderedPair result;
    if (swap) {
        result.first = valueB;
        result.second = valueA;
    } else {
        result.first = valueA;
        result.second = valueB;
    }
    return result;
}

/* battle_orderPairByAllianceFlip(r0 = a, r1 = b, r5 = object) -> r0, r1 */
Next battle_orderPairByAllianceFlip(void) {
    OrderedPair pair = order_pair_by_alliance_flip(R0, R1, G(BattleObject, R5));
    R0 = pair.first;
    R1 = pair.second;
    RETURN_TO_CALLER();
}
