/*
 * battle/chips/earth_dragon.c
 * The dragon of the four dragon chips and of the enemy ErthDrgn.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x2e_80C0F6C ── */
void init_mirror_sprite_state(BattleObject *obj);
void update_synced_object(BattleObject *obj, u32 entry_r2);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Run the battle object's handler for its current state: initialize the mirrored
 * sprite, sync appearance from the related object and dispatch its action, or
 * free the object. The sync value is handed on to the update handler unchanged. */
static void run_mirror_object_state(BattleObject *object, u32 sync_value) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_mirror_sprite_state(object);
        break;
    case CUR_STATE_UPDATE:
        update_synced_object(object, sync_value);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        break; /* no other state is in the handler table */
    }
}

/* t1_0x2e_80C0F6C(r5 = battle object, r2 = value passed on to the update handler) */
Next t1_0x2e_80C0F6C(void) {
    u32 saved_r5 = R5;
    run_mirror_object_state(G(BattleObject, R5), R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_initMirrorSpriteState ── */
u32 get_battle_mode(void);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void update_synced_object(BattleObject *object, u32 spawn_y);

enum {
    MIRROR_BATTLE_MODE = 6, /* the original stores the mode itself as the flags */
    MIRROR_SPRITE_FLAGS = 0x80,
    MIRROR_SPRITE_CATEGORY = 4,
    MIRROR_SPRITE_INDEX = 0x10,
    MIRROR_ANIMATION = 8,
    MIRROR_PALETTES_PER_NAVI = 3,
    MIRROR_FIRST_PALETTE = 0x12
};

/* First-frame setup of a mirror sprite: load its sprite, give it a palette derived from the related object's, remember
 * where that object is, then switch to the update state and run it once. */
void init_mirror_sprite_state(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    obj->Flags = get_battle_mode() == MIRROR_BATTLE_MODE ? OBJECT_FLAG_VISIBLE | OBJECT_FLAG_PAUSE_UPDATE
                                                         : OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    load_object_sprite_sprite_load(MIRROR_SPRITE_FLAGS, MIRROR_SPRITE_CATEGORY, MIRROR_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    BattleObject *related = obj->RelatedObject1Ptr;
    u32 source_palette = sprite_palette_of_object((ObjectHeader *)related);
    set_sprite_palette(source_palette / MIRROR_PALETTES_PER_NAVI + MIRROR_FIRST_PALETTE, header);
    set_sprite_animation_sprite_setAnimation(header, MIRROR_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    obj->ExtraWord60 = related->XCoord;
    obj->ExtraWord64 = related->YCoord;
    obj->ExtraWord68 = related->ZCoord;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_synced_object(obj, 0);
}

/* battle_initMirrorSpriteState(r5 = battle object) */
Next battle_initMirrorSpriteState(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    init_mirror_sprite_state(G(BattleObject, R5));
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_syncAppearanceFromRelatedAndDispatchAction ── */
u32 get_battle_mode(void);
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
SpriteAlphaResult_sprite_setAlpha copy_look_of_related_object(BattleObject *object);
SignalActionResult start_action_if_signalled(BattleObject *object, u32 objectAddress, AttachAndSignalState state);
AttachAndSignalState attach_and_read_battle_signal(BattleObject *object);
RelatedRefresh refresh_related_object(u32 x, u32 y, u32 z, BattleObject *object);
CountdownResult_object_syncAppearanceFromRelatedAndDispatchAction countdown_notify_source_then_destroy(
    BattleObject *object, u32 last_checked, u32 palette_record, u32 last_sub_frame);

enum {
    COMPANION_UNPAUSE_MODE = 6,    /* battle mode in which it does not stay paused */
    COMPANION_UNPAUSE_PHASE = 0xC, /* phase of the battle from which on it goes on */
};

/* CurAction values (byte offsets into the handler table) */
enum { COMPANION_ATTACHED = 0, COMPANION_WATCH_OWNER = 4, COMPANION_LEAVE = 8 };

/* Copies the look of the object it is attached to, unless it is leaving or that object (look_owner) forbids it with
 * ExtraWord70. Then runs the current action. An action spawns an object when the other one is defeated; the
 * position is made of leftovers, as in the original. */
static void copy_look_and_run_action(BattleObject *object, const BattleObject *look_owner, u32 spawn_y) {
    ObjectHeader *header = (ObjectHeader *)object;
    u32 spawn_z;
    if (look_owner != NULL && look_owner->ExtraWord70 != 0) {
        zero_color_shader_slot(header, (uintptr_t)object);
        clear_final_palette(header);
        spawn_z = (uintptr_t)object_sprite(header);
    } else {
        SpriteAlphaResult_sprite_setAlpha alpha = copy_look_of_related_object(object);
        spawn_y = alpha.blendControl;
        spawn_z = alpha.blendBlock;
    }

    switch (object->CurAction) {
    case COMPANION_ATTACHED:
        start_action_if_signalled(object, 0, attach_and_read_battle_signal(object));
        break;
    case COMPANION_WATCH_OWNER:
        refresh_related_object(off_80C106C[COMPANION_WATCH_OWNER / sizeof(*off_80C106C)], spawn_y, spawn_z, object);
        break;
    case COMPANION_LEAVE:
        countdown_notify_source_then_destroy(object, 0, spawn_y, spawn_z);
        break;
    default: /* past the handler table */
        break;
    }
}

/* Per-frame update of an object attached to another one: end its pause when the battle goes on, then follow the
 * other object. */
void update_synced_object(BattleObject *object, u32 spawn_y) {
    const BattleState *battle = eToolkit.BattleStatePtr;

    if (get_battle_mode() == COMPANION_UNPAUSE_MODE && (object->Flags & OBJECT_FLAG_PAUSE_UPDATE) != 0 &&
        battle->PhaseIndex == COMPANION_UNPAUSE_PHASE) {
        object->Flags &= ~OBJECT_FLAG_PAUSE_UPDATE;
    }

    copy_look_and_run_action(object, object->CurAction != COMPANION_LEAVE ? object->RelatedObject1Ptr : NULL, spawn_y);
}

/* object_syncAppearanceFromRelatedAndDispatchAction(r5 = battle object) */
Next object_syncAppearanceFromRelatedAndDispatchAction(void) {
    u32 saved_r4 = R4;
    update_synced_object(G(BattleObject, R5), R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* loc_80C1014(r0 = related object, r5 = battle object), entered with {lr} pushed */
Next loc_80C1014(void) {
    u32 saved_r4 = R4;
    copy_look_and_run_action(G(BattleObject, R5), G(BattleObject, R0), R2);
    R4 = saved_r4;
    RETURN_POP_FRAME(0);
}

/* ── battle_objectAttachAndCheckStateBit1_80C1078 ── */
u32 read_alliance_permission_flags(void);
AttachResult attach_to_parent(BattleObject *obj);
RelatedRefresh refresh_related_object(u32 x, u32 y, u32 z, BattleObject *object);

/* Bit of the battle state's Unk5c that switches the object to its next action. */
enum { BATTLE_STATE_SIGNAL_BIT = 1 };

/* Keep the object attached to its parent, then read the battle state's signal bit. */
AttachAndSignalState attach_and_read_battle_signal(BattleObject *object) {
    AttachAndSignalState state;
    state.attach = attach_to_parent(object);

    u32 stateFlags = read_alliance_permission_flags();
    u32 nudgedZ = state.attach.z16BeforeNudge;

    state.upperStateBits = stateFlags >> (BATTLE_STATE_SIGNAL_BIT + 1);
    state.signalled = (stateFlags >> BATTLE_STATE_SIGNAL_BIT) & 1;
    /* signed overflow of the parent follow's final "z - 1" */
    state.overflow = (((nudgedZ ^ 1) & (nudgedZ ^ (nudgedZ - 1))) >> 31) != 0;
    return state;
}

/* If the battle state's signal bit is set, switch the object to its wait-animation
 * action and start that action right away. */
SignalActionResult start_action_if_signalled(BattleObject *object, u32 objectAddress, AttachAndSignalState state) {
    SignalActionResult result;
    result.value = state.upperStateBits;
    result.nzValue = state.upperStateBits;
    result.z_or_blind_flag = state.attach.z_out;
    result.z_or_offset = state.attach.z_or_offset_out;

    if (state.signalled) {
        object->CurAction = CUR_ACTION_WAIT_ANIM;
        object->CurPhaseAndPhaseInitialized = 0;
        RelatedRefresh spawn =
            refresh_related_object(state.attach.z_out, state.attach.y_out, state.attach.z_or_offset_out, object);
        result.value = spawn.status.render_state;
        result.nzValue = spawn.status.nz_value;
        result.z_or_blind_flag = spawn.list_head_or_blind_flag;
        result.z_or_offset = spawn.z_or_offset;
    }
    return result;
}

/* battle_objectAttachAndCheckStateBit1_80C1078(r5 = battle object) */
Next battle_objectAttachAndCheckStateBit1_80C1078(void) {
    AttachAndSignalState state = attach_and_read_battle_signal(G(BattleObject, R5));
    SignalActionResult result = start_action_if_signalled(G(BattleObject, R5), R5, state);
    R0 = result.value;
    R1 = result.z_or_blind_flag;
    R3 = result.z_or_offset;
    RETURN_TO_CALLER();
}

/* ── battle_objectCheckRelatedDefeatThenRefresh_80C1094 ── */
RelatedDefeatSpawn spawn_linked_object_on_related_defeat(u32 x, u32 y, u32 z, BattleObject *object);
SpriteUpdateResult advance_linked_object_sprite(BattleObject *object, u32 lastChecked, u32 paletteRecord,
                                                u32 lastValue);
AttachResult attach_to_parent(BattleObject *obj);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);

/* A value that has only the sign bit set: negative and not zero. */
#define NEGATIVE_NZ_VALUE 0x80000000u

/* Z and N never both come out set from one result. */
static u32 nz_value_from_flags_sub_80C1094(bool z, bool n) {
    if (z) {
        return 0;
    }
    return n ? NEGATIVE_NZ_VALUE : 1;
}

/* Spawn the related object for this battle object. If the related object's HP is 0, stop
 * there with a render state of 0. Otherwise refresh the sprite, attach the object to its
 * parent's position and render it. */
RelatedRefresh refresh_related_object(u32 x, u32 y, u32 z, BattleObject *object) {
    RelatedRefresh result;
    RelatedDefeatSpawn defeat = spawn_linked_object_on_related_defeat(x, y, z, object);

    if (defeat.related_hp == 0) {
        result.status.render_state = 0;
        result.status.nz_value = 0;
        result.list_head_or_blind_flag = defeat.spawn.list_head_or_slot_map;
        result.z_or_offset = defeat.spawn.z_or_pool_end;
        return result;
    }

    advance_linked_object_sprite(defeat.object, defeat.spawn.list_head_or_slot_map, y, defeat.spawn.z_or_pool_end);
    AttachResult attach = attach_to_parent(defeat.object);
    RenderBlindResult render = render_blind_for_object(defeat.object);

    result.status.render_state = render.action_type_or_flags;
    result.status.nz_value = nz_value_from_flags_sub_80C1094(render.nzValue == 0, (s32)render.nzValue < 0);
    result.list_head_or_blind_flag = render.alliance_or_blind_flag;
    result.z_or_offset = attach.z_or_offset_out;
    return result;
}

/* battle_objectCheckRelatedDefeatThenRefresh_80C1094(r1, r2, r3, r5) -> r0, r1, r3 */
Next battle_objectCheckRelatedDefeatThenRefresh_80C1094(void) {
    u32 object = R5;
    RelatedRefresh result = refresh_related_object(R1, R2, R3, G(BattleObject, R5));
    R0 = result.status.render_state;
    R1 = result.list_head_or_blind_flag;
    R3 = result.z_or_offset;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_countdownNotifySourceThenDestroy ── */
SpriteUpdateResult advance_linked_object_sprite(BattleObject *object, u32 lastChecked, u32 paletteRecord,
                                                u32 lastValue);
u32 notify_spawner_if_present(BattleObject *spawner, u32 unchanged_value);

/* Keep the object's sprite updated while its timer runs down. When the timer
 * reaches zero, notify the object that spawned it and switch to the destroy state. */
CountdownResult_object_syncAppearanceFromRelatedAndDispatchAction countdown_notify_source_then_destroy(
    BattleObject *object, u32 last_checked, u32 palette_record, u32 last_sub_frame) {
    CountdownResult_object_syncAppearanceFromRelatedAndDispatchAction result;
    u32 timer;

    SpriteUpdateResult sprite = advance_linked_object_sprite(object, last_checked, palette_record, last_sub_frame);
    result.palette_row = sprite.palette_row;
    result.last_sub_frame = sprite.last_sub_frame;

    result.timer_before = object->Timer;
    timer = result.timer_before - 1;
    object->Timer = timer;
    result.last_value = timer;

    if (timer == 0) {
        AIData *ai_data = object->AIDataPtr;

        result.palette_row = notify_spawner_if_present(ai_data->SpawnedSourceObjectPtr, result.palette_row);

        /* Writes the state and clears the action, phase and init bytes. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        result.last_value = CUR_STATE_DESTROY;
    }
    return result;
}

/* battle_countdownNotifySourceThenDestroy(r5 = battle object) -> r0, r1, r3 */
Next battle_countdownNotifySourceThenDestroy(void) {
    CountdownResult_object_syncAppearanceFromRelatedAndDispatchAction result =
        countdown_notify_source_then_destroy(G(BattleObject, R5), R1, R2, R3);
    R0 = result.last_value;
    R1 = result.palette_row;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedChild2E ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define LINKED_CHILD_OBJ_IDX 0x2E

/* Spawn a type-1 battle object (index 0x2E) linked to `parent`, giving it the
 * parent's alliance and facing direction. */
LinkedChild2ESpawn spawn_linked_child_battle_spawnLinkedChild2E(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type1(LINKED_CHILD_OBJ_IDX, x, y, z, params);
    BattleObject *child = spawned.object;

    if (child != NULL) {
        child->RelatedObject1Ptr = parent;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->Flags |= OBJECT_FLAG_PAUSE_UPDATE;
    }
    return (LinkedChild2ESpawn){child, spawned.z_or_pool_end};
}

/* battle_spawnLinkedChild2E(r1 = x, r2 = y, r3 = z, r4 = params, r5 = parent) -> r0 = child */
Next battle_spawnLinkedChild2E(void) {
    u32 parent = R5;
    LinkedChild2ESpawn spawn = spawn_linked_child_battle_spawnLinkedChild2E(R1, R2, R3, R4, G(BattleObject, parent));
    R0 = (u32)(uintptr_t)spawn.child;
    R3 = spawn.z_or_pool_end;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_objectSetAuxField8 ── */
/* Value written to the auxiliary field when the 0x40000000 collision flag fires. */
enum { COLLISION_FLAG30_AUX_VALUE = 8 };

/* Set the battle object's auxiliary field if the object exists. */
void set_aux_field8(BattleObject *battle_object) {
    if (battle_object != 0) {
        battle_object->CurStateActionPhaseAndPhaseInitialized = COLLISION_FLAG30_AUX_VALUE;
    }
}

Next battle_objectSetAuxField8(void) {
    set_aux_field8(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battle_setByte10IfNotNull_80C10F2 ── */
/*
 * battle_setByte10IfNotNull_80C10F2: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C10F2-080C10FE
 * THUMB, bn6f asm31.s:21769). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C10F2_typed) */
static Next L_battle_setByte10IfNotNull_80C10F2(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 080C10F2: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 080C10F4: mov r5, r0 */
    r5 = r0;
    /* 080C10F6: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080C10FC;
    }
    /* 080C10F8: beq locret_80C10FC */
    /* 080C10FA: strb r1, [r5,#0x10] */
    ST8(r5 + 0x10, r1);
L_080C10FC:;
    /* 080C10FC: pop {r5,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_80C10F2_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_battle_setByte10IfNotNull_80C10F2);
    LR = return_address;
}

/*
 * battle_setByte10IfNotNull_80C10F2(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setByte10IfNotNull_80C10F2(void) {
    sub_80C10F2_typed(R0, R1);
    return DONE;
}

/* ── battleObject_attachToParentPosition_80C10FE ── */
/* Byte offsets of the high (whole-pixel) halfwords of the saved Y and Z words
 * in ExtraVars (ExtraWord64 and ExtraWord68). Returned as values, not read. */
enum { SAVED_Y16_OFFSET = 0x66, SAVED_Z16_OFFSET = 0x6A };

/* Values the original leaves in r1-r3, plus the Z16 operand used for the V flag. */

/* Place the object just off its parent (Y - 1, Z - 1). While the parent's
 * ExtraVars+0x10 word is zero, follow the parent and remember its position;
 * once it is set, stay at the remembered position. */
AttachResult attach_to_parent(BattleObject *obj) {
    AttachResult result;
    BattleObject *parent = obj->RelatedObject1Ptr;

    if (parent->ExtraWord70 == 0) {
        /* Copy the parent's X, Y, Z. */
        u32 x = parent->XCoord;
        u32 y = parent->YCoord;
        u32 z = parent->ZCoord;
        obj->XCoord = x;
        obj->YCoord = y;
        obj->ZCoord = z;

        /* Nudge the object's half-pixel Y and Z just off the parent. */
        u32 y16 = obj->Y16;
        u32 z16 = obj->Z16;
        obj->Y16 = y16 - 1;
        obj->Z16 = z16 - 1;

        /* Remember the parent's position for when we stop following it. */
        parent = obj->RelatedObject1Ptr;
        obj->ExtraWord60 = parent->XCoord;
        obj->ExtraWord64 = parent->YCoord;
        u32 parent_z = parent->ZCoord;
        obj->ExtraWord68 = parent_z;

        result.z_out = parent_z;
        result.y_out = y;
        result.z_or_offset_out = z;
        result.z16BeforeNudge = z16;
    } else {
        /* Restore the remembered position. */
        obj->XCoord = obj->ExtraWord60;
        obj->YCoord = obj->ExtraWord64;
        obj->ZCoord = obj->ExtraWord68;

        /* The whole-pixel Y and Z are the high halfwords of the saved words. */
        u32 y16 = obj->ExtraWord64 >> 16;
        u32 z16 = obj->ExtraWord68 >> 16;
        obj->Y16 = y16 - 1;
        obj->Z16 = z16 - 1;

        result.z_out = z16 - 1;
        result.y_out = SAVED_Y16_OFFSET;
        result.z_or_offset_out = SAVED_Z16_OFFSET;
        result.z16BeforeNudge = z16;
    }
    return result;
}

/* battleObject_attachToParentPosition_80C10FE(r5 = battle object) -> r1, r2, r3, v */
Next battleObject_attachToParentPosition_80C10FE(void) {
    AttachResult result = attach_to_parent(G(BattleObject, R5));
    R1 = result.z_out;
    R2 = result.y_out;
    R3 = result.z_or_offset_out;
    SET_FLAGS_CMP(result.z16BeforeNudge, 1);
    RETURN_TO_CALLER();
}

/* ── battle_updateRelatedObjectSprite ── */
u32 get_battle_mode(void);
BattlePauseQuery query_battle_paused(void);
u32 battle_time_stop_flag(void);
SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);

#define RELATED_SPRITE_BLOCKING_FLAGS 0x80110C00

enum {
    BATTLE_MODE_IGNORES_PAUSE_battle_updateRelatedObjectSprite = 6,
    TIME_STOP_BATTLE_FLAG = 4 /* battle flags bit tested by the time-stop query */
};

/* The result of a skipped sprite update, in the form the update itself returns:
 * no sub-frame offset, the last value checked, the palette record, the last
 * value kept, and no carry/overflow source. */
static SpriteUpdateResult skipped_sprite_update(u32 lastChecked, u32 paletteRecord, u32 lastValue) {
    return (SpriteUpdateResult){0, lastChecked, paletteRecord, lastValue, 0};
}

/* Update the sprite of this object's related object.
 * Outside battle mode 6, nothing happens while the battle is paused. The update
 * is also skipped if the related object has no HP, has one of the blocking
 * collision flags, or time is stopped.
 * The values passed in are returned unchanged on the paths that do not replace them. */
SpriteUpdateResult advance_linked_object_sprite(BattleObject *object, u32 lastChecked, u32 paletteRecord,
                                                u32 lastValue) {
    if (get_battle_mode() != BATTLE_MODE_IGNORES_PAUSE_battle_updateRelatedObjectSprite) {
        BattlePauseQuery query = query_battle_paused();
        lastChecked = (uintptr_t)query.game_state;
        if (query.paused != 0) {
            return skipped_sprite_update(lastChecked, paletteRecord, lastValue);
        }
    }

    BattleObject *related = object->RelatedObject1Ptr;
    lastValue = (uintptr_t)related;
    if (related->HP == 0) {
        return skipped_sprite_update(lastChecked, paletteRecord, lastValue);
    }

    CollisionData *collision = related->CollisionDataPtr;
    u32 objectFlags = collision->ObjectFlags1;
    lastChecked = RELATED_SPRITE_BLOCKING_FLAGS;
    if (objectFlags & RELATED_SPRITE_BLOCKING_FLAGS) {
        return skipped_sprite_update(lastChecked, paletteRecord, lastValue);
    }

    u32 timeStopped = battle_time_stop_flag();
    lastChecked = TIME_STOP_BATTLE_FLAG;
    if (timeStopped != 0) {
        return skipped_sprite_update(lastChecked, paletteRecord, lastValue);
    }

    return update_battle_object_sprite_UpdateBattleObjectSprite(object, paletteRecord, lastValue);
}

/* battle_updateRelatedObjectSprite(r5 = battle object) */
Next battle_updateRelatedObjectSprite(void) {
    SpriteUpdateResult result = advance_linked_object_sprite(G(BattleObject, R5), R1, R2, R3);
    R1 = result.palette_row;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnOnRelatedDefeat_80C1182 ── */
SpawnedBattleObject spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *parent, u32 *slot_addr);

enum {
    LINKED_OBJECT_SPAWN_PARAMS_battleObject_spawnOnRelatedDefeat_80C1182 =
        0x10000, /* parameter word of the object spawned on the related object's defeat */
};

/* Once the related object's HP reaches 0, spawn the linked object at (x, y, z),
 * start the spawn delay timer and switch to the delay action. */
RelatedDefeatSpawn spawn_linked_object_on_related_defeat(u32 x, u32 y, u32 z, BattleObject *object) {
    RelatedDefeatSpawn result;
    BattleObject *related = object->RelatedObject1Ptr;
    u32 relatedHp = related->HP;

    result.object = object;

    if (relatedHp != 0) {
        result.related_hp = relatedHp;
        result.spawned = 0;
        result.spawn = (SpawnedBattleObject){0, x, y, z, NULL, 0, 0};
        return result;
    }

    AIData *aiData = object->AIDataPtr;
    result.spawn = spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(
        x, y, z, LINKED_OBJECT_SPAWN_PARAMS_battleObject_spawnOnRelatedDefeat_80C1182, object,
        (u32 *)&aiData->SpawnedSourceObjectPtr);

    object->Timer = BATTLE_OBJECT_TIMER_SPAWN_DELAY;
    object->CurAction = CUR_ACTION_DELAY_WAIT;

    result.related_hp = 0;
    result.spawned = 1;
    return result;
}

Next battleObject_spawnOnRelatedDefeat_80C1182(void) {
    RelatedDefeatSpawn result = spawn_linked_object_on_related_defeat(R1, R2, R3, G(BattleObject, R5));
    R5 = (u32)(uintptr_t)result.object;
    R0 = result.related_hp;
    R1 = result.spawn.list_head_or_slot_map;
    R3 = result.spawn.z_or_pool_end;
    RETURN_TO_CALLER();
}

/* ── t1_0x2f_80C11AC ── */
/* the handlers of off_80C11C0 (typed functions, called directly) */
void init_sprite_from_related_object(BattleObject *object);
void update_mirrored_object(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Selectors of off_80C11C0 (a byte offset; the ROM words, in order: 0x080c11cd, 0x080c1205, 0x08003459). */
/* Run the handler for the object's current state:
 * initialise the sprite from the related object, update (battleObject_mirrorRelatedSpriteAndRunAction_80C1204), or free the object.
 * CurState is used directly as a byte offset into the handler table. */
static void run_object_state_t1_0x2f_80C11AC(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_sprite_from_related_object(object);
        break;
    case CUR_STATE_UPDATE:
        update_mirrored_object(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2080b580) */
        break;
    }
}

/* t1_0x2f_80C11AC(r5 = battle object) */
Next t1_0x2f_80C11AC(void) {
    run_object_state_t1_0x2f_80C11AC(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteFromRelatedObject ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void update_mirrored_object(BattleObject *object);

enum {
    FOLLOWER_SPRITE_LOAD_FLAGS = 0x80,
    FOLLOWER_SPRITE_CATEGORY = 4,
    FOLLOWER_SPRITE_INDEX = 0x10,
    FOLLOWER_SPRITE_ANIMATION = 7,
};

/* Set up the sprite of an object spawned from another one: load it without a shadow,
 * take the related object's palette, start its animation and enter the update state. */
void init_sprite_from_related_object(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    load_object_sprite_sprite_load(FOLLOWER_SPRITE_LOAD_FLAGS, FOLLOWER_SPRITE_CATEGORY, FOLLOWER_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* use the same palette as the related object */
    u32 palette = sprite_palette_of_object((ObjectHeader *)object->RelatedObject1Ptr);
    set_sprite_palette(palette, header);

    set_sprite_animation_sprite_setAnimation(header, FOLLOWER_SPRITE_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    /* sets state = update and clears action, phase and phase-initialized */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_mirrored_object(object);
}

/* battle_initSpriteFromRelatedObject(r5 = battle object); r5 and r8-r12 are left as
 * battleObject_mirrorRelatedSpriteAndRunAction_80C1204 leaves them. */
Next battle_initSpriteFromRelatedObject(void) {
    u32 kept_r7 = R7;
    init_sprite_from_related_object(G(BattleObject, R5));
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_mirrorRelatedSpriteAndRunAction_80C1204 ── */
SpriteAlphaResult_sprite_setAlpha copy_look_of_related_object(BattleObject *object);
u32 linked_defeat_countdown_step(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object);
void object_stepVerticalMove(u32 spawn_param_first, u32 palette_record, u32 spawn_param_last, BattleObject *obj);
u32 sweep_update_motion(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object);
void update_fall_into_hole(u32 spawn_data, u32 palette_record, u32 spawn_extra, BattleObject *obj);
void countdown_notify_source_and_destroy(BattleObject *self, u32 kept_palette_record);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);

/* CurAction values (byte offsets into the handler table) */
enum {
    SWEEPER_WAIT = 0,
    SWEEPER_CHANGE_ROW = 4,
    SWEEPER_SWEEP = 8,
    SWEEPER_FALL = 0xC,
    SWEEPER_NOTIFY_AND_LEAVE = 0x10,
};

/* Per-frame update of an object that looks like its related object: copy the look, run the current action and
 * show the effect of blindness. The actions spawn an object when the related one is defeated; its position is
 * made of leftovers, as in the original. */
void update_mirrored_object(BattleObject *object) {
    SpriteAlphaResult_sprite_setAlpha alpha = copy_look_of_related_object(object);
    u32 spawn_x = off_80C1254[object->CurAction / sizeof(*off_80C1254)];

    switch (object->CurAction) {
    case SWEEPER_WAIT:
        linked_defeat_countdown_step(spawn_x, alpha.blendControl, alpha.blendBlock, object);
        break;
    case SWEEPER_CHANGE_ROW:
        object_stepVerticalMove(spawn_x, alpha.blendControl, alpha.blendBlock, object);
        break;
    case SWEEPER_SWEEP:
        sweep_update_motion(spawn_x, alpha.blendControl, alpha.blendBlock, object);
        break;
    case SWEEPER_FALL:
        update_fall_into_hole(spawn_x, alpha.blendControl, alpha.blendBlock, object);
        break;
    case SWEEPER_NOTIFY_AND_LEAVE:
        countdown_notify_source_and_destroy(object, alpha.blendControl);
        break;
    default: /* past the handler table */
        break;
    }
    render_blind_for_object(object);
}

/* battleObject_mirrorRelatedSpriteAndRunAction_80C1204(r5 = battle object) */
Next battleObject_mirrorRelatedSpriteAndRunAction_80C1204(void) {
    update_mirrored_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_linkedDefeatCountdownStep ── */
u32 spawn_on_linked_object_defeat(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object);
u32 update_sprite_while_related_object_active(BattleObject *object, u32 kept_palette_record);
void spawn_ground_effect_at_object(u32 enabled, BattleObject *object);

/* Once the linked object's defeat has been handled, keep this object hidden while its
 * countdown runs. When it expires, show the object again and move it to action 4.
 * Returns the object's address. */
u32 linked_defeat_countdown_step(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object) {
    if (spawn_on_linked_object_defeat(spawn_arg1, spawn_arg2, spawn_arg3, object) == 0) {
        return (uintptr_t)object;
    }

    /* the sprite update takes the same value as the spawn's second argument */
    if (update_sprite_while_related_object_active(object, spawn_arg2) == 0) {
        return (uintptr_t)object;
    }

    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    if (--object->ExtraByte61 != 0) {
        return (uintptr_t)object;
    }

    object->Flags |= OBJECT_FLAG_VISIBLE;
    spawn_ground_effect_at_object(1, object);

    object->CurAction = CUR_ACTION_WAIT_ANIM;
    object->CurPhase = 0;
    return (uintptr_t)object;
}

/* battle_linkedDefeatCountdownStep(r1, r2, r3, r5 = battle object) -> r5 */
Next battle_linkedDefeatCountdownStep(void) {
    BattleObject *object = G(BattleObject, R5);
    u32 saved_r4 = R4, saved_r7 = R7;
    R5 = linked_defeat_countdown_step(R1, R2, R3, object);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_moveYUntilTargetRow_80C12A6 ── */
u32 spawn_on_linked_object_defeat(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object);
u32 update_sprite_while_related_object_active(BattleObject *object, u32 kept_palette_record);
bool can_object_act(BattleObject *object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void set_y_travel_frames(BattleObject *object);

enum {
    TARGET_ROW_SPACING = 3, /* the target row is this or 0, picked by the object's byte 0x64 */
    FIRST_PANEL_COLUMN_battleObject_moveYUntilTargetRow_80C12A6 = 1,
    FAR_COLUMN_DISTANCE_battleObject_moveYUntilTargetRow_80C12A6 =
        5, /* columns from the first one to the other end of the field */
    ACTION_TURN_AROUND = 8,
    ACTION_LAND = 0xC
};

/* Object that travels vertically by YVelocity each frame: advances Y, updates panels,
 * and on reaching its target row switches to the turn-around or the landing action. */
void object_stepVerticalMove(u32 spawn_param_first, u32 palette_record, u32 spawn_param_last, BattleObject *obj) {
    if (spawn_on_linked_object_defeat(spawn_param_first, palette_record, spawn_param_last, obj) == 0) {
        return;
    }

    if (update_sprite_while_related_object_active(obj, palette_record) == 0) {
        return;
    }

    if (!can_object_act(obj)) {
        return;
    }

    /* Move vertically by the current velocity */
    obj->YCoord += obj->YVelocity;

    update_object_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    /* Only continue once the object has reached its target row */
    u32 target_row = (obj->ExtraByte64 ^ 1) * TARGET_ROW_SPACING;
    if (target_row != obj->PanelY) {
        return;
    }

    if (obj->ExtraByte63 != 0) {
        u32 target_column = (obj->Alliance ^ 1) * FAR_COLUMN_DISTANCE_battleObject_moveYUntilTargetRow_80C12A6 +
                            FIRST_PANEL_COLUMN_battleObject_moveYUntilTargetRow_80C12A6;
        if (target_column != obj->PanelX) {
            /* Not on the expected column: turn around from the current Y */
            obj->ExtraByte67 = 0;
            obj->ExtraWord68 = obj->YCoord;
            obj->CurAction = ACTION_TURN_AROUND;
            obj->CurPhase = 0;
            return;
        }
    }

    set_y_travel_frames(obj);
    obj->CurAction = ACTION_LAND;
    obj->CurPhase = 0;
}

/* battleObject_moveYUntilTargetRow_80C12A6(r1, r2, r3, r5 = object) */
Next battleObject_moveYUntilTargetRow_80C12A6(void) {
    object_stepVerticalMove(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_sweepUpdateMotion ── */
u32 spawn_on_linked_object_defeat(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object);
u32 update_sprite_while_related_object_active(BattleObject *object, u32 kept_palette_record);
bool can_object_act(BattleObject *object);
void update_sine_hover_y(BattleObject *object_addr);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);

/* Advance the sweeping object by one frame: slide it horizontally, and when the
 * pass is over, turn it around and move to the next action.
 * ExtraByte61 counts the frames of the current pass, ExtraByte65 is the length
 * of a pass, ExtraByte63 counts down the passes and ExtraByte64 flips on each one.
 * Returns the object's address. */
u32 sweep_update_motion(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object) {
    if (spawn_on_linked_object_defeat(spawn_arg1, spawn_arg2, spawn_arg3, object) == 0) {
        return (uintptr_t)object;
    }

    if (update_sprite_while_related_object_active(object, spawn_arg2) == 0) {
        return (uintptr_t)object;
    }

    if (!can_object_act(object)) {
        return (uintptr_t)object;
    }

    u32 frames_in_pass = object->ExtraByte61 + 1;
    object->ExtraByte61 = frames_in_pass;

    if (frames_in_pass != object->ExtraByte65) {
        /* still mid-pass: move, hover, and update the occupied panel */
        object->XCoord += object->XVelocity;
        update_sine_hover_y(object);
        update_object_panels(object);
        return (uintptr_t)object;
    }

    /* end of the pass */
    object->ExtraByte63--;
    object->ExtraByte64 ^= 1;
    object->YVelocity = 0 - object->YVelocity;

    /* snap X to the current panel */
    object->XCoord = panel_to_screen_coords(object->PanelX, object->PanelY).x;

    object->ExtraByte61 = 0;
    object->CurAction = CUR_ACTION_WAIT_ANIM;
    object->CurPhase = 0;
    return (uintptr_t)object;
}

/* battle_sweepUpdateMotion(r1, r2, r3, r5 = battle object) -> r5 */
Next battle_sweepUpdateMotion(void) {
    R5 = sweep_update_motion(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateFallIntoHole ── */
u32 spawn_on_linked_object_defeat(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object);
u32 update_sprite_while_related_object_active(BattleObject *object, u32 kept_palette_record);
bool can_object_act(BattleObject *object);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void spawn_ground_effect_at_object(u32 enabled, BattleObject *object);

enum {
    FALL_KIND_NOTIFY_OWNER = 3, /* this kind flags its related object when done */
    OWNER_FALL_DONE_VAR = 28    /* the related object's extra variable that receives the flag */
};

/* Advance an object that is falling into a hole: it drops while the timer runs,
 * then it is cleaned up and moved to the destroy state. */
void update_fall_into_hole(u32 spawn_data, u32 palette_record, u32 spawn_extra, BattleObject *obj) {
    if (spawn_on_linked_object_defeat(spawn_data, palette_record, spawn_extra, obj) == 0) {
        return;
    }

    if (update_sprite_while_related_object_active(obj, palette_record) == 0) {
        return;
    }

    if (!can_object_act(obj)) {
        return;
    }

    if (obj->ExtraByte61 != 0) {
        /* still falling: move down and refresh the panels it occupies */
        obj->ExtraByte61--;
        obj->YCoord += obj->YVelocity;

        u32 row_magnitude = 0;
        update_object_panels_with_row_magnitude(obj, &row_magnitude);
        update_collision_panels_object_updateCollisionPanels(obj);
        return;
    }

    /* the fall is over */
    if (obj->ExtraByte60 == FALL_KIND_NOTIFY_OWNER) {
        BattleObject *owner = obj->RelatedObject1Ptr;
        owner->ExtraVars[OWNER_FALL_DONE_VAR] = 1;
    }
    spawn_ground_effect_at_object(obj->ExtraByte64, obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_updateFallIntoHole(r1, r2, r3, r5 = battle object) -> r5 */
Next battle_updateFallIntoHole(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    update_fall_into_hole(R1, R2, R3, G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_countdownNotifySourceAndDestroy ── */
u32 update_sprite_while_related_object_active(BattleObject *object, u32 kept_palette_record);
u32 notify_spawner_if_present(BattleObject *spawner, u32 unchanged_value);

/* Tick the battle object's countdown. When it reaches zero, notify the object
 * that spawned it and move this object to its destroy state. */
void countdown_notify_source_and_destroy(BattleObject *self, u32 kept_palette_record) {
    update_sprite_while_related_object_active(self, kept_palette_record);

    if (--self->Timer == 0) {
        AIData *ai_data = self->AIDataPtr;

        /* the notify call's returned value is not used here */
        notify_spawner_if_present(ai_data->SpawnedSourceObjectPtr, 0);
        self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_countdownNotifySourceAndDestroy(r5 = battle object) -> r5 (unchanged) */
Next battle_countdownNotifySourceAndDestroy(void) {
    countdown_notify_source_and_destroy(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_spawnChildObjectType1_80C1400 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { CHILD_OBJECT_INDEX_battle_spawnChildObjectType1_80C1400 = 0x2F };

/* Spawn a type-1 child that inherits its parent's side, facing, motion and position.
 * Return the parent's Z on success or the spawn result on failure. */
u32 spawn_child_object_sub_80C1400(BattleObject *parent, u32 x, u32 slot, u32 childType, u32 params) {
    SpawnedBattleObject result =
        spawn_type1(CHILD_OBJECT_INDEX_battle_spawnChildObjectType1_80C1400, x, slot, childType, params);
    BattleObject *child = result.object;

    if (child == NULL) {
        return result.list_head_or_slot_map;
    }

    child->RelatedObject1Ptr = parent;
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    child->ExtraByte60 = slot;
    child->ExtraByte61 = childType;
    child->ExtraByte62 = 0;
    child->ExtraByte67 = 0;

    /* Copy the parent's object-specific settings. */
    child->ExtraByte63 = parent->ExtraByte67;
    child->ExtraByte64 = parent->ExtraByte74;
    child->ExtraByte65 = parent->ExtraByte75;
    child->ExtraByte66 = parent->ExtraByte76;

    u32 xVelocity = parent->XVelocity;
    u32 yVelocity = parent->YVelocity;
    child->XVelocity = xVelocity;
    child->YVelocity = yVelocity;

    child->XCoord = parent->XCoord;
    child->YCoord = parent->YCoord;
    u32 z = parent->ZCoord;
    child->ZCoord = z;
    return z;
}

Next battle_spawnChildObjectType1_80C1400(void) {
    BattleObject *parent = G(BattleObject, R5);
    u32 childType = R3;
    R1 = spawn_child_object_sub_80C1400(parent, R1, R2, childType, R4);
    R3 = childType;
    R5 = (u32)(uintptr_t)parent;
    RETURN_TO_CALLER();
}

/* ── writeWord8AtOffset8_80C1460 ── */
/*
 * writeWord8AtOffset8_80C1460: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C1460-080C1466
 * THUMB, bn6f asm31.s:22261). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80C1460_typed) */
static Next L_writeWord8AtOffset8_80C1460(void) {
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
    /* 080C1460: mov r1, #8 */
    r1 = 8;
    /* 080C1462: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
    /* 080C1464: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80C1460_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_writeWord8AtOffset8_80C1460);
    LR = return_address;
}

/*
 * writeWord8AtOffset8_80C1460(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next writeWord8AtOffset8_80C1460(void) {
    sub_80C1460_typed(R0);
    return DONE;
}

/* ── battle_updateSpriteIfRelatedActive_80C1466 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_sub_80C1466(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_sub_80C1466(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);

/* Collision ObjectFlags1 bits of the related object that stop the sprite from updating. */
#define SPRITE_FREEZE_OBJECT_FLAGS 0x80110C00

/* Update this object's sprite while its related object is alive and not in a blocking state,
 * and the battle is neither paused nor in time stop.
 * Returns 1 if the sprite was updated, 0 if not. */
u32 update_sprite_while_related_object_active(BattleObject *object, u32 kept_palette_record) {
    if (!call_battle_isPaused_sub_80C1466()) {
        return 0;
    }

    BattleObject *related = object->RelatedObject1Ptr;
    if (related->HP == 0) {
        return 0;
    }

    CollisionData *collision = related->CollisionDataPtr;
    if (collision->ObjectFlags1 & SPRITE_FREEZE_OBJECT_FLAGS) {
        return 0;
    }

    if (!call_battle_isTimeStop_sub_80C1466()) {
        return 0;
    }

    update_battle_object_sprite_UpdateBattleObjectSprite(object, kept_palette_record, (uintptr_t)related);
    return 1;
}

/* battle_updateSpriteIfRelatedActive_80C1466(r5 = battle object) -> r0 = whether the sprite was updated */
Next battle_updateSpriteIfRelatedActive_80C1466(void) {
    R0 = update_sprite_while_related_object_active(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_spawnOnLinkedObjectDefeat ── */
BattleObject *spawn_linked_object_battle_spawnLinkedObject_80E1A6A(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                                                   BattleObject *parent, u32 *slot_addr);

enum {
    LINKED_OBJECT_SPAWN_PARAMS = 0x10000 /* fourth spawn argument used for this follow-up object */
};

/* Once the related object's HP reaches 0, spawn a linked object from this one,
 * then start a timed wait action on the object the spawn routine hands back.
 * Returns the related object's remaining HP (0 if the spawn happened). */
u32 spawn_on_linked_object_defeat(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    u32 related_hp = related->HP;

    if (related_hp != 0) {
        return related_hp;
    }

    AIData *ai_data = object->AIDataPtr;
    BattleObject *current = spawn_linked_object_battle_spawnLinkedObject_80E1A6A(
        spawn_arg1, spawn_arg2, spawn_arg3, LINKED_OBJECT_SPAWN_PARAMS, object,
        (u32 *)&ai_data->SpawnedSourceObjectPtr);

    current->Timer = BATTLE_OBJECT_TIMER_SPAWN_DELAY;
    current->CurAction = CUR_ACTION_PLAY_ANIM_WAIT;
    return 0;
}

/* battle_spawnOnLinkedObjectDefeat(r1, r2, r3 = spawn arguments, r5 = object) -> r0, r5 */
Next battle_spawnOnLinkedObjectDefeat(void) {
    BattleObject *object = G(BattleObject, R5);
    u32 saved_r4 = R4, saved_r7 = R7; /* the spawn routine may leave these changed */
    R0 = spawn_on_linked_object_defeat(R1, R2, R3, object);
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_updateSineHoverY ── */

#define HOVER_AMPLITUDE 12

/* Advance the object's hover phase and set its Y to the base height plus a sine bob. */
void update_sine_hover_y(BattleObject *object) {
    u32 speed = object->ExtraByte66;
    u32 phase = object->ExtraByte67 + speed;
    object->ExtraByte67 = phase;

    /* The table lookup uses the sum before it is cut down to a byte. */
    u32 sine = math_sinTable[phase];

    u32 direction_index = object->ExtraByte64;
    u32 sign = byte_80C14E4[direction_index]; /* +1 or -1 */

    u32 bob = ((sine * HOVER_AMPLITUDE) << 8) * sign;
    u32 base_y = object->ExtraWord68;
    object->YCoord = base_y + bob;
}

/* battle_updateSineHoverY(r5 = battle object) */
Next battle_updateSineHoverY(void) {
    update_sine_hover_y(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_canObjectAct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battle_canObjectAct(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_canObjectAct(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

/* Object flags that stop an object from acting. */
#define CANNOT_ACT_OBJECT_FLAGS 0x80110C00

/* An object may act only while the battle is running (not paused, no time stop)
 * and its related object is alive and has none of the blocking flags set. */
bool can_object_act(BattleObject *object) {
    if (!call_battle_isPaused_battle_canObjectAct()) {
        return false;
    }

    BattleObject *related = object->RelatedObject1Ptr;
    if (related->HP == 0) {
        return false;
    }

    CollisionData *collision = related->CollisionDataPtr;
    if (collision->ObjectFlags1 & CANNOT_ACT_OBJECT_FLAGS) {
        return false;
    }

    return call_battle_isTimeStop_battle_canObjectAct();
}

/* battle_canObjectAct(r5 = battle object) -> r0 = 1 if it can act, else 0 */
Next battle_canObjectAct(void) {
    R0 = can_object_act(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnGroundEffectIfEnabled_80C1514 ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Effect parameter word: low byte = effect kind, second byte = horizontal flip. */
#define SPAWNED_EFFECT_KIND       2
#define SPAWNED_EFFECT_FLIP_SHIFT 8

/* If requested, spawn effect 2 at the battle object's X/Y position on the ground (Z = 0),
 * mirrored to match the way the object faces. */
void spawn_ground_effect_at_object(u32 enabled, BattleObject *object) {
    if (enabled == 0) {
        return;
    }

    /* facing depends on which side the object is on and whether it is turned around */
    u32 flip = object->Alliance ^ object->DirectionFlip;
    /* the position is a full 32-bit word (whole part plus sub-pixel half) */
    u32 x = *(u32 *)&object->X;
    u32 y = *(u32 *)&object->YFraction;

    spawn_effect_object_0(x, y, 0, SPAWNED_EFFECT_KIND | (flip << SPAWNED_EFFECT_FLIP_SHIFT));
}

/* battleObject_spawnGroundEffectIfEnabled_80C1514(r0 = enabled, r5 = battle object) */
Next battleObject_spawnGroundEffectIfEnabled_80C1514(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5; /* the spawn code may leave these different */
    spawn_ground_effect_at_object(R0, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_getScaledAbsYVelocity ── */

/* BIOS Div (svc 6): signed numerator / denominator, returns the quotient. */
static u32 bios_div_battle_getScaledAbsYVelocity(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* Work out how long the object takes to cover its table distance at its
 * current vertical speed (either direction), and store it as a byte. */
void set_y_travel_frames(BattleObject *object) {
    u32 index = object->ExtraByte64;
    u32 distance = byte_80C1558[index];
    u32 speed = object->YVelocity;

    if ((s32)speed < 0) {
        speed = 0 - speed;
    }

    object->ExtraByte61 = bios_div_battle_getScaledAbsYVelocity(distance, speed);
}

/* battle_getScaledAbsYVelocity(r5 = battle object); r5 is left unchanged */
Next battle_getScaledAbsYVelocity(void) {
    set_y_travel_frames(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
