/*
 * battle/chips/bug_fix.c
 * The object of the BugFix chip.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x5d_80C4828 ── */
void init_parent_overlay_object(BattleObject *object);
void run_behavior_and_tick(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Run the handler for this battle object's current state:
 * initialise, run behaviour and tick, or free the object.
 * behavior_value is handed on to the behaviour. */
static void update_object_0x5d(BattleObject *object, u32 behavior_value) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_parent_overlay_object(object);
        break;
    case CUR_STATE_UPDATE:
        run_behavior_and_tick(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        /* No handler: the table has only these three states. */
        break;
    }
}

/* t1_0x5d_80C4828(r5 = battle object) */
Next t1_0x5d_80C4828(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    update_object_0x5d(G(BattleObject, R5), R4);
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteFromRelatedObject_80C4848 ── */
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);
NaviPaletteLookup look_up_navi_palette(BattleObject *battle_obj, u32 last_operand);
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
u32 navi_sprite(BattleObject *navi, u32 *category);
void run_behavior_and_tick(BattleObject *object);
void show_sprite_at_parent(BattleObject *object, u32 sprite_category, u32 sprite_index);
/* Set up an object that overlays its parent (RelatedObject1): load the matching sprite, place it just in front of the
 * parent, copy the parent's palette, then go to the update state and run the first update. */
void init_parent_overlay_object(BattleObject *object) {
    BattleObject *parent = object->RelatedObject1Ptr;
    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(parent->NameID);
    u32 sprite_category, sprite_index;
    if (actor.actor_type == ACTOR_TYPE_PLAYER) {
        sprite_index = navi_sprite(parent, &sprite_category);
    } else {
        ArmPositionValues arm = lookup_arm_position(parent->NameID, (uintptr_t)parent);
        sprite_category = arm.x;
        sprite_index = arm.y;
    }
    show_sprite_at_parent(object, sprite_category, sprite_index);
    /* one pixel in front of the parent */
    object->Y16++;
    object->Z16++;
    set_sprite_palette(look_up_navi_palette(parent, 0).choice.palette, (ObjectHeader *)object);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    dispatch_spawn_helper(actor.actor_type, actor.ai_index, actor.version, object);
    BattleObject *companion = object->RelatedObject2Ptr;
    if (companion != NULL) {
        companion->Param3 = 1;
        companion->Flags |= OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    run_behavior_and_tick(object);
}

/* battleObject_initSpriteFromRelatedObject_80C4848(r5 = battle object) */
Next battleObject_initSpriteFromRelatedObject_80C4848(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_parent_overlay_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_runBehaviorAndTick ── */
u32 find_player_by_alliance(u32 alliance);
void run_current_action_sub_80C493C(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
u32 battle_whiteFlashCopyState_typed(BattleObject *object);
u32 battle_updateObjByCurAction_typed(BattleObject *object);

/* Indexes into off_80C4930 (the ROM words, in order: battleObject_dispatchFlashOrKillByCurAction_80C493C,
 * battle_whiteFlashCopyState, battle_updateObjByCurAction) */
enum { BEHAVIOR_FLASH_OR_KILL = 0, BEHAVIOR_WHITE_FLASH_COPY = 1, BEHAVIOR_KILL_RELATED = 2 };

/* One frame of an object that stands in for a deleted one: hide it from a blinded player, run its behaviour, then its
 * sprite. */
void run_behavior_and_tick(BattleObject *object) {
    object->Flags |= OBJECT_FLAG_VISIBLE;
    if (find_player_by_alliance(object->Alliance) == 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
    }
    switch (object->Param1) {
    case BEHAVIOR_FLASH_OR_KILL:
        run_current_action_sub_80C493C(object);
        break;
    case BEHAVIOR_WHITE_FLASH_COPY:
        battle_whiteFlashCopyState_typed(object);
        break;
    case BEHAVIOR_KILL_RELATED:
        battle_updateObjByCurAction_typed(object);
        break;
    }
    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (const ObjectHeader *)object, object);
}

/* object_runBehaviorAndTick(r5 = object) */
Next object_runBehaviorAndTick(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_behavior_and_tick(G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchFlashOrKillByCurAction_80C493C ── */
void update_white_flash_battleObject_flashWhiteWithSound_80C4958(BattleObject *obj);
DelayedKillResult delayed_kill_linked_object(BattleObject *obj);

/* CurAction values: byte offsets into the handler table off_80C4950. */
enum { ACTION_FLASH_WHITE = 0, ACTION_DELAYED_KILL = 4 };

/* Run the handler for the battle object's current action: either flash it white
 * with sound, or kill its linked object after a delay. */
void run_current_action_sub_80C493C(BattleObject *obj) {
    switch (obj->CurAction) {
    case ACTION_FLASH_WHITE:
        update_white_flash_battleObject_flashWhiteWithSound_80C4958(obj);
        break;
    case ACTION_DELAYED_KILL:
        delayed_kill_linked_object(obj);
        break;
    default:
        /* The table has only these two entries. */
        break;
    }
}

/* battleObject_dispatchFlashOrKillByCurAction_80C493C(r5 = battle object) */
Next battleObject_dispatchFlashOrKillByCurAction_80C493C(void) {
    run_current_action_sub_80C493C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_flashWhiteWithSound_80C4958 ── */
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
CleanupResult cleanup_battle_object(BattleObject *object_addr, u32 skipMask, BattleObject *callerR5);
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    FLASH_CLEANUP_STEPS = 0xF, /* which of the related object's cleanup steps to run */
    FLASH_COUNTDOWN_FIRST = 2, /* frames before the first white flash */
    FLASH_TOTAL_FRAMES = 0x78, /* how long the flashing lasts */
    FLASH_SOUND = 0xD1,
};

/* Flashes the object white with a sound, at intervals that grow longer as time passes
 * (a quarter of the elapsed time), then moves it on to action 4. */
void update_white_flash_battleObject_flashWhiteWithSound_80C4958(BattleObject *obj) {
    clear_final_palette((ObjectHeader *)obj);

    if (obj->PhaseInitialized == 0) {
        cleanup_battle_object(obj->RelatedObject1Ptr, FLASH_CLEANUP_STEPS, obj);
        obj->Timer = 0;                      /* elapsed frames */
        obj->Timer2 = FLASH_COUNTDOWN_FIRST; /* frames to next flash */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 countdown = obj->Timer2 - 1;
    obj->Timer2 = countdown;
    if (countdown < 0) {
        obj->Timer2 = obj->Timer >> 2;
        u32 palette_mask = force_white_palette_sprite_forceWhitePalette((ObjectHeader *)obj).mask;
        play_sound_effect(FLASH_SOUND, palette_mask);
    }

    u32 elapsed = obj->Timer + 1;
    obj->Timer = elapsed;

    if (elapsed >= FLASH_TOTAL_FRAMES) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battleObject_flashWhiteWithSound_80C4958(void) {
    update_white_flash_battleObject_flashWhiteWithSound_80C4958(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_delayedKillLinkedObject ── */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
void teardown_run(u32 kind, u32 slot, u32 entry_r5);
KillResult kill_object_with_dependents(BattleObject *obj);

/* operands for additions that produce a wanted carry / overflow combination */
#define SIGN_BIT_OPERAND     0x80000000u
#define MAX_POSITIVE_OPERAND 0x7FFFFFFFu
#define ALL_ONES_OPERAND     0xFFFFFFFFu

/* Pick two addends whose sum yields the requested carry and overflow flags. */
static void flag_operands(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (overflow) {
        *lhs = carry ? SIGN_BIT_OPERAND : MAX_POSITIVE_OPERAND;
        *rhs = carry ? SIGN_BIT_OPERAND : 1u;
    } else {
        *lhs = carry ? ALL_ONES_OPERAND : 0;
        *rhs = carry ? 1u : 0;
    }
}

/* Count down 30 frames, then tear down and kill the linked object, release the owner's slot byte and
 * move this object to its destroy state. */
DelayedKillResult delayed_kill_linked_object(BattleObject *obj) {
    DelayedKillResult result;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        /* still waiting: the countdown leaves carry set and overflow clear */
        flag_operands(true, false, &result.flagLhs, &result.flagRhs);
        return result;
    }

    /* hide this object */
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;

    /* run the linked object's name-specific teardown */
    BattleObject *linked = obj->RelatedObject1Ptr;
    VerActorTyAndAIIdx actor = unpack_ver_actor_type_and_ai_index(linked->NameID);
    teardown_run(actor.actor_type, actor.ai_index, (uintptr_t)obj);

    KillResult killed = kill_object_with_dependents(obj->RelatedObject1Ptr);

    *obj->ExtraBytes60 = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    /* carry and overflow stay as the kill routine's last compare left them */
    u32 lhs = killed.cmp_lhs;
    u32 rhs = killed.cmp_rhs;
    bool carry = lhs >= rhs;
    bool overflow = (((lhs ^ rhs) & (lhs ^ (lhs - rhs))) >> 31) != 0;
    flag_operands(carry, overflow, &result.flagLhs, &result.flagRhs);
    return result;
}

/* battle_delayedKillLinkedObject(r5 = battle object) */
Next battle_delayedKillLinkedObject(void) {
    u32 object = R5;
    u32 saved_r4 = R4;
    delayed_kill_linked_object(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_whiteFlashCopyState ── */
/*
 * battle_whiteFlashCopyState: Battle-object state that spawns a white-flashed duplicate of its related object,
 * holds it for 30 frames, then unpacks enemy info on the copy, kills the copy with its dependents, plays sound
 * 0x93, and transitions the host object to CUR_STATE_DESTROY.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C49E4-080C4A52 THUMB, bn6f asm31.s:30242). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_whiteFlashCopyState_typed) */
static Next L_battle_whiteFlashCopyState(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C49E4:;
    /* 080C49E4: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080C49E6: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080C49E8: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080C4A0E;
    }
    /* 080C49EA: bne loc_80C4A0E */
    /* 080C49EC: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C49EE: mov r1, #0xf */
    r1 = 0xF;
    /* 080C49F0: bl battle_objectCleanup */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5) LR = (u32)0x80C49F4 | 1u;
        CALL_LEAF(battle_objectCleanup, 0x80C49F4);
        SYNC_CHECK(0x80C49F4, R4, R5);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80C49F4);
    }
    /* 080C49F4: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080C49F6: ldr r5, [r5,#oBattleObject_RelatedObject1Ptr] */
    r5 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C49F8: bl battle_resetCollisionState_80101C4 */
    {
        R5 = r5;
        SYNC_SNAP(R4) LR = (u32)0x80C49FC | 1u;
        CALL_LEAF(battle_resetCollisionState_80101C4, 0x80C49FC);
        SYNC_CHECK(0x80C49FC, R4);
        lr = LR;
        RET_ASSERT(0x80C49FC);
    }
    /* 080C49FC: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080C49FE: mov r0, #0 */
    r0 = 0;
    /* 080C4A00: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C4A02: bl sprite_forceWhitePalette */
    {
        R5 = r5;
        SYNC_SNAP(R4) LR = (u32)0x80C4A06 | 1u;
        CALL_LEAF(sprite_forceWhitePalette, 0x80C4A06);
        SYNC_CHECK(0x80C4A06, R4);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80C4A06);
    }
    /* 080C4A06: mov r0, #0x1e */
    r0 = 0x1E;
    /* 080C4A08: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C4A0A: mov r0, #4 */
    r0 = 4;
    /* 080C4A0C: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080C4A0E:;
    /* 080C4A0E: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C4A10: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080C4A12: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C4A14: bge locret_80C4A50 */
    if (COND_GE) {
        goto L_080C4A50;
    }
    /* 080C4A16: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C4A18: mov r1, #2 */
    r1 = 2;
    /* 080C4A1A: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080C4A1C: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080C4A1E: ldr r4, [r5,#oBattleObject_RelatedObject1Ptr] */
    r4 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C4A20: ldrh r0, [r4,#oBattleObject_NameID] */
    r0 = LD16(r4 + oBattleObject_NameID);
    /* 080C4A22: bl unpackVerActorTyAndAIIdx_800F29C */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x80C4A26 | 1u;
        CALL_LEAF(unpackVerActorTyAndAIIdx_800F29C, 0x80C4A26);
        SYNC_CHECK(0x80C4A26, R4, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80C4A26);
    }
    /* 080C4A26: mov r2, #1 */
    r2 = 1;
    /* 080C4A28: bl battle_runObjectTeardownByNameID */
    {
        R4 = r4;
        LR = (u32)0x80C4A2C | 1u;
        CALL_LEAF(battle_runObjectTeardownByNameID, 0x80C4A2C);
        r2 = R2;
        r4 = R4;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80C4A2C);
    }
    /* 080C4A2C: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C4A2E: bl battle_killObjectWithDependents */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x80C4A32 | 1u;
        CALL_LEAF(battle_killObjectWithDependents, 0x80C4A32);
        SYNC_CHECK(0x80C4A32, R4, R5);
        lr = LR;
        RET_ASSERT(0x80C4A32);
    }
    /* 080C4A32: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080C4A34: ldr r5, [r5,#oBattleObject_RelatedObject1Ptr] */
    r5 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C4A36: mov r0, #0xf0 */
    r0 = 0xF0;
    /* 080C4A38: add r0, r0, r0 */
    r0 = ADDS(r0, r0);
    /* 080C4A3A: bl battle_startHitCountdown */
    {
        R0 = r0;
        R5 = r5;
        SYNC_SNAP(R4) LR = (u32)0x80C4A3E | 1u;
        CALL_LEAF(battle_startHitCountdown, 0x80C4A3E);
        SYNC_CHECK(0x80C4A3E, R4);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80C4A3E);
    }
    /* 080C4A3E: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080C4A40: mov r0, #0x93 */
    r0 = 0x93;
    /* 080C4A42: bl PlaySoundEffect */
    {
        R0 = r0;
        R5 = r5;
        SYNC_SNAP(R1, R2, R4) LR = (u32)0x80C4A46 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80C4A46);
        SYNC_CHECK(0x80C4A46, R1, R2, R4);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80C4A46);
    }
    /* 080C4A46: ldr r0, [r5,#oBattleObject_ExtraVars] */
    r0 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080C4A48: mov r1, #0 */
    r1 = 0;
    /* 080C4A4A: strb r1, [r0] */
    ST8(r0, r1);
    /* 080C4A4C: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080C4A4E: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080C4A50:;
    /* 080C4A50: pop {r4,pc} */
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
u32 battle_whiteFlashCopyState_typed(BattleObject *object) {
    R5 = (uintptr_t)object;
    u32 return_address = LR;
    run(L_battle_whiteFlashCopyState);
    LR = return_address;
    return R0;
}

/*
 * battle_whiteFlashCopyState(r5 = object) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next battle_whiteFlashCopyState(void) {
    R0 = battle_whiteFlashCopyState_typed(G(BattleObject, R5));
    return DONE;
}

/* ── battle_updateObjByCurAction ── */
/*
 * battle_updateObjByCurAction: Per-frame update for a battle object that dispatches on oBattleObject_CurAction,
 * killing its related object when the action is 1
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C4A52-080C4A6C THUMB, bn6f asm31.s:30298). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_updateObjByCurAction_typed) */
static Next L_battle_updateObjByCurAction(void) {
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
L_080C4A52:;
    /* 080C4A52: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C4A54: ldr r1, off_80C4A60 // =off_80C4A64 */
    r1 = A_off_80C4A64;
    /* 080C4A56: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080C4A58: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080C4A5A: mov lr, pc */
    lr = 0x80C4A5E;
    /* 080C4A5C: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80C4A5E, 0)) {
            RET_MISMATCH(0x80C4A5E);
        }
    }
    /* 080C4A5E: pop {pc} */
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
u32 battle_updateObjByCurAction_typed(BattleObject *object) {
    R5 = (uintptr_t)object;
    u32 return_address = LR;
    run(L_battle_updateObjByCurAction);
    LR = return_address;
    return R0;
}

/* battle_updateObjByCurAction(r5 = object) -> r0. The other results stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE. */
Next battle_updateObjByCurAction(void) {
    R0 = battle_updateObjByCurAction_typed(G(BattleObject, R5));
    return DONE;
}

/* ── battleObject_cleanupRelatedAndFlashWhite_80C4A6C ── */
/*
 * battleObject_cleanupRelatedAndFlashWhite_80C4A6C: Proposed name: battleObject_flashWhiteAndDespawn_80C4A6C. Plays the exit sound, removes the
 * related object, flashes the sprite white for 30 frames, then ends the object's current action.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C4A6C-080C4AAC THUMB, bn6f asm31.s:30316). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C4A6C_typed) */
static Next L_battleObject_cleanupRelatedAndFlashWhite_80C4A6C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C4A6C:;
    /* 080C4A6C: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080C4A6E: bl sprite_clearFinalPalette */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80C4A72 | 1u;
        CALL_LEAF(sprite_clearFinalPalette, 0x80C4A72);
        SYNC_CHECK(0x80C4A72, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80C4A72);
    }
    /* 080C4A72: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080C4A74: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080C4A94;
    }
    /* 080C4A76: bne loc_80C4A94 */
    /* 080C4A78: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C4A7A: mov r1, #0xf */
    r1 = 0xF;
    /* 080C4A7C: bl battle_objectCleanup */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5) LR = (u32)0x80C4A80 | 1u;
        CALL_LEAF(battle_objectCleanup, 0x80C4A80);
        SYNC_CHECK(0x80C4A80, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80C4A80);
    }
    /* 080C4A80: mov r0, #0x1e */
    r0 = 0x1E;
    /* 080C4A82: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C4A84: mov r0, #SOUND_LOG_IN_77 */
    r0 = SOUND_LOG_IN_77;
    /* 080C4A86: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x80C4A8A | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80C4A8A);
        SYNC_CHECK(0x80C4A8A, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x80C4A8A);
    }
    /* 080C4A8A: mov r0, #0xd1 */
    r0 = 0xD1;
    /* 080C4A8C: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x80C4A90 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80C4A90);
        SYNC_CHECK(0x80C4A90, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x80C4A90);
    }
    /* 080C4A90: mov r0, #4 */
    r0 = 4;
    /* 080C4A92: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080C4A94:;
    /* 080C4A94: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C4A96: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080C4A98: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C4A9A: bgt loc_80C4AA6 */
    if (COND_GT) {
        goto L_080C4AA6;
    }
    /* 080C4A9C: mov r0, #4 */
    r0 = 4;
    /* 080C4A9E: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080C4AA0: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080C4AA2: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080C4AA4: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
L_080C4AA6:;
    /* 080C4AA6: bl sprite_forceWhitePalette */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80C4AAA | 1u;
        CALL_LEAF(sprite_forceWhitePalette, 0x80C4AAA);
        SYNC_CHECK(0x80C4AAA, R4, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80C4AAA);
    }
    /* 080C4AAA: pop {r4,pc} */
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
static u32 sub_80C4A6C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_cleanupRelatedAndFlashWhite_80C4A6C);
    LR = return_address;
    return R0;
}

/*
 * battleObject_cleanupRelatedAndFlashWhite_80C4A6C(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11
 * r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_cleanupRelatedAndFlashWhite_80C4A6C(void) {
    R0 = sub_80C4A6C_typed(R5);
    return DONE;
}

/* ── battle_delayedKillRelatedObject ── */
/*
 * battle_delayedKillRelatedObject: Battle object state handler that waits ~30 frames, then uses its linked
 * object's identity for a spawn/notify call, deletes that linked object, and destroys itself.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080C4AAC-080C4AEC THUMB, bn6f asm31.s:30352). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_delayedKillRelatedObject_typed) */
static Next L_battle_delayedKillRelatedObject(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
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
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080C4AAC:;
    /* 080C4AAC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C4AAE: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080C4AB0: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080C4ABC;
    }
    /* 080C4AB2: bne loc_80C4ABC */
    /* 080C4AB4: mov r0, #0x1e */
    r0 = 0x1E;
    /* 080C4AB6: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C4AB8: mov r0, #4 */
    r0 = 4;
    /* 080C4ABA: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080C4ABC:;
    /* 080C4ABC: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080C4ABE: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080C4AC0: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080C4AC2: bgt locret_80C4AEA */
    if (COND_GT) {
        goto L_080C4AEA;
    }
    /* 080C4AC4: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080C4AC6: mov r1, #2 */
    r1 = 2;
    /* 080C4AC8: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080C4ACA: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080C4ACC: ldr r4, [r5,#oBattleObject_RelatedObject1Ptr] */
    r4 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C4ACE: ldrh r0, [r4,#oBattleObject_NameID] */
    r0 = LD16(r4 + oBattleObject_NameID);
    /* 080C4AD0: bl unpackVerActorTyAndAIIdx_800F29C */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x80C4AD4 | 1u;
        CALL_LEAF(unpackVerActorTyAndAIIdx_800F29C, 0x80C4AD4);
        SYNC_CHECK(0x80C4AD4, R4, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80C4AD4);
    }
    /* 080C4AD4: mov r2, #1 */
    r2 = 1;
    /* 080C4AD6: bl battle_runObjectTeardownByNameID */
    {
        R4 = r4;
        LR = (u32)0x80C4ADA | 1u;
        CALL_LEAF(battle_runObjectTeardownByNameID, 0x80C4ADA);
        r2 = R2;
        r4 = R4;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80C4ADA);
    }
    /* 080C4ADA: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080C4ADC: bl battle_killObjectWithDependents */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x80C4AE0 | 1u;
        CALL_LEAF(battle_killObjectWithDependents, 0x80C4AE0);
        SYNC_CHECK(0x80C4AE0, R4, R5);
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80C4AE0);
    }
    /* 080C4AE0: ldr r0, [r5,#oBattleObject_ExtraVars] */
    r0 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080C4AE2: mov r1, #0 */
    r1 = 0;
    /* 080C4AE4: strb r1, [r0] */
    ST8(r0, r1);
    /* 080C4AE6: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080C4AE8: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080C4AEA:;
    /* 080C4AEA: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_delayedKillRelatedObject_typed(u32 battle_object_pointer) {
    R5 = battle_object_pointer;
    u32 return_address = LR;
    run(L_battle_delayedKillRelatedObject);
    LR = return_address;
    return R0;
}

/*
 * battle_delayedKillRelatedObject(r5 = battle_object_pointer) -> r0. The other results its contract lists (nz c
 * v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_delayedKillRelatedObject(void) {
    R0 = battle_delayedKillRelatedObject_typed(R5);
    return DONE;
}

/* ── battle_spawnAlliedLinkedObject ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer(u32 alliance) {
    return find_player_actor(alliance).actor;
}

#define LINKED_OBJECT_INDEX 0x5D

/* Spawn the type-1 object 0x5D on behalf of `parent`, on the parent's side.
 * `activeFlag` is a byte that is set to 1 once the object exists; its address
 * is kept in the new object's ExtraVars.
 * Returns the parent, which stays the current object for the caller. */
BattleObject *spawn_allied_linked_object(u8 *activeFlag, u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type1(LINKED_OBJECT_INDEX, x, y, z, params);

    if (spawned.object != NULL) {
        BattleObject *child = spawned.object;

        child->ExtraWord60 = (uintptr_t)activeFlag;
        *activeFlag = 1;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->RelatedObject1Ptr = call_battle_findPlayer(parent->Alliance);
    }
    return parent;
}

/* battle_spawnAlliedLinkedObject(r0 = active flag address, r1 = x, r2 = y, r3 = z,
 * r4 = params, r5 = parent object) -> r5 = parent object */
Next battle_spawnAlliedLinkedObject(void) {
    R5 = (u32)(uintptr_t)spawn_allied_linked_object(G(u8, R0), R1, R2, R3, R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}
