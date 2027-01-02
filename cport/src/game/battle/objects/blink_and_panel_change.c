/*
 * battle/objects/blink_and_panel_change.c
 * Periodic effects, fading copies, flying pieces, and the blink before a side of panels changes.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x11_80E19BC ── */
void set_timer_from_param1_table(BattleObject *obj);
void dispatch_current_action(BattleObject *object);
void battle_object_freeWithPhaseReset(BattleObject *object);

/* One frame of the object: run the handler of its state. */
void update_type4_object_11(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        set_timer_from_param1_table(object);
        break;
    case CUR_STATE_UPDATE:
        dispatch_current_action(object);
        break;
    case CUR_STATE_DESTROY:
        battle_object_freeWithPhaseReset(object);
        break;
    default:
        break;
    }
}

/* t4_0x11_80E19BC(r5 = battle object) */
Next t4_0x11_80E19BC(void) {
    u32 saved_r4 = R4;
    update_type4_object_11(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_objectSetTimerFromParam1Table_80E19DC ── */
/* Set the object's timer from a byte table indexed by Param1, then switch its
 * state to CUR_STATE_UPDATE. */
void set_timer_from_param1_table(BattleObject *obj) {
    u32 param1 = obj->Param1;
    const u8 *table = dword_80E19F0;
    u16 timer = table[param1];

    obj->Timer = timer;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_objectSetTimerFromParam1Table_80E19DC(r5 = object) */
Next battle_objectSetTimerFromParam1Table_80E19DC(void) {
    set_timer_from_param1_table(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runActionDispatcher_80E19F4 ── */
void periodic_effect_emitter_update(BattleObject *obj);

/* CurAction is a byte offset into the object's table of action handlers. */
enum { ACTION_EMIT_PERIODIC_EFFECT = 0 };

/* Run the handler for the object's current action. */
void dispatch_current_action(BattleObject *object) {
    switch (object->CurAction) {
    case ACTION_EMIT_PERIODIC_EFFECT:
        periodic_effect_emitter_update(object);
        break;
    default:
        /* The table has a single entry; other actions are out of domain. */
        break;
    }
}

/* battleObject_runActionDispatcher_80E19F4(r5 = battle object) */
Next battleObject_runActionDispatcher_80E19F4(void) {
    u32 saved_r4 = R4;
    u32 return_address = LR;
    dispatch_current_action(G(BattleObject, R5));
    LR = return_address;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_periodicEffectEmitterState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
typedef struct {
    u32 x;
    u32 y;
} call_AddRandomVarianceToTwoCoords_result;
/* generated wrapper: AddRandomVarianceToTwoCoords calls its typed function add_random_variance_to_two_coords directly (C values, no guest registers) */
static inline call_AddRandomVarianceToTwoCoords_result call_AddRandomVarianceToTwoCoords(u32 mask, u32 x, u32 y) {
    VarianceResult result = add_random_variance_to_two_coords(x, y, mask, 0, 0, 0, 0);
    return (call_AddRandomVarianceToTwoCoords_result){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_periodicEffectEmitterState(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    EMIT_INTERVAL_MASK = 0xF,      /* one effect every 16 frames */
    EMIT_JITTER_MASK = 0x1F,       /* range of the random X/Z offset */
    EMIT_HEIGHT_OFFSET = 0x100000, /* 16 pixels above, 16.16 fixed point */
    EMIT_SOUND_EFFECT = 0x6F       /* sound that accompanies each effect */
};

/* Periodic effect emitter: every 16 frames, spawns an effect object near its
 * related object, and optionally plays a sound. Destroys itself when the
 * timer runs out, or when its linked extra-vars block has been cleared. */
void periodic_effect_emitter_update(BattleObject *obj) {
    u32 *extraVars = obj->ExtraWords60;

    /* A linked control block whose first word is 0 kills the emitter at once */
    if (extraVars != 0 && *extraVars == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Count down the lifetime; destroy when it reaches 0 (or was already 0) */
    u32 oldTimer = obj->Timer;
    u32 timer = oldTimer - 1;
    obj->Timer = timer;
    if (oldTimer <= 1) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Emit only once every 16 frames */
    if ((timer & EMIT_INTERVAL_MASK) != EMIT_INTERVAL_MASK) {
        return;
    }

    /* Spawn the effect at a randomly jittered X/Z around the related object
     * (Y kept as is), raised by 16 pixels */
    BattleObject *related = obj->RelatedObject1Ptr;
    u32 y = related->YCoord;
    call_AddRandomVarianceToTwoCoords_result pos =
        call_AddRandomVarianceToTwoCoords(EMIT_JITTER_MASK, related->XCoord, related->ZCoord);
    u32 effectType = obj->Param2;
    spawn_effect_object_0(pos.x, y, pos.y + EMIT_HEIGHT_OFFSET, effectType);

    /* Param3 == 0 means play the accompanying sound */
    if (obj->Param3 == 0) {
        call_PlaySoundEffect_battle_periodicEffectEmitterState(EMIT_SOUND_EFFECT, y);
    }
}

/* battle_periodicEffectEmitterState(r5 = battle object); r4-r7 restored to their entry values */
Next battle_periodicEffectEmitterState(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    periodic_effect_emitter_update(G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_object_freeWithPhaseReset_80E1A5E ── */
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Mark the battle object's phase as initialised, then free its memory. */
void battle_object_freeWithPhaseReset(BattleObject *object) {
    object->PhaseInitialized = 1;
    release_battle_object_memory(object);
}

/* battle_object_freeWithPhaseReset_80E1A5E: object pointer; the pointer is left unchanged */
Next battle_object_freeWithPhaseReset_80E1A5E(void) {
    battle_object_freeWithPhaseReset(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObject_80E1A6A ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_INDEX_battle_spawnLinkedObject_80E1A6A = 0x11 /* type-4 object index of the linked object */
};

/* Spawn the linked object and, if a slot was free, attach it to its parent. The new object
 * pointer is also written to the parent's slot (if one was given), and the object keeps the
 * slot address. Returns what the spawn left behind. */
SpawnedBattleObject spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *parent, u32 *slot_addr) {
    SpawnedBattleObject spawn = spawn_type4(LINKED_OBJECT_INDEX_battle_spawnLinkedObject_80E1A6A, x, y, z, params);

    if (spawn.object != NULL) {
        /* SpawnedBattleObject.object is still a u32, so this cannot be a plain pointer
         * assignment until spawn_type4's result type declares it as BattleObject *. */
        BattleObject *spawned = spawn.object;

        spawned->RelatedObject1Ptr = parent;
        if (slot_addr != NULL) {
            *slot_addr = (uintptr_t)spawn.object;
        }
        spawned->ExtraWord60 = (uintptr_t)slot_addr;
    }
    return spawn;
}

/* battle_spawnLinkedObject_80E1A6A: spawn object type 0x11 and link it to a parent object.
 * Returns the parent, so the caller's current object is unchanged. */
BattleObject *spawn_linked_object_battle_spawnLinkedObject_80E1A6A(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                                                   BattleObject *parent, u32 *slot_addr) {
    spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(arg1, arg2, arg3, arg4, parent, slot_addr);
    return parent;
}

/* battle_spawnLinkedObject_80E1A6A(r1..r4 = spawn args, r5 = parent, r7 = slot) */
Next battle_spawnLinkedObject_80E1A6A(void) {
    u32 parent = R5;
    SpawnedBattleObject spawn =
        spawn_and_link_object_battle_spawnLinkedObject_80E1A6A(R1, R2, R3, R4, G(BattleObject, R5), G(u32, R7));
    R1 = spawn.list_head_or_slot_map;
    R3 = spawn.z_or_pool_end;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_notifySpawnerIfPresent_80E1A86 ── */
/* Object state written to the spawner: the destroy state of a battle object. */
enum { SPAWNER_STATE_DESTROY = 8 };

/* Puts the spawning object, if there is one, into the destroy state.
 * Returns that state value when it was written; otherwise returns
 * `unchanged_value`, which the original leaves alone when there is no spawner. */
u32 notify_spawner_if_present(BattleObject *spawner, u32 unchanged_value) {
    if (spawner == NULL) {
        return unchanged_value;
    }
    /* one word store: sets the state and resets the action, phase and init flag */
    spawner->CurStateActionPhaseAndPhaseInitialized = SPAWNER_STATE_DESTROY;
    return SPAWNER_STATE_DESTROY;
}

/* battle_notifySpawnerIfPresent_80E1A86(r0 = object pointer, r1 = value in) -> r1 */
Next battle_notifySpawnerIfPresent_80E1A86(void) {
    R1 = notify_spawner_if_present(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── t4_0x12_80E1A90 ── */
u32 setup_object_sprite_battleObject_initSpriteOnActionEnter_80E1AB4(BattleObject *object);
void destroy_object_if_battle_over(BattleObject *obj);
void clear_extra_owner_and_free(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* t4_0x12_80E1A90: 080E1A90-080E1AB4 THUMB, bn6f asm31.s:94457
 *
 * Runs the handler for the object's current state, then steps the object's
 * sprite as a paused (time-stop immune) one.
 */
static void update_object_for_state(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        setup_object_sprite_battleObject_initSpriteOnActionEnter_80E1AB4(obj);
        break;
    case CUR_STATE_UPDATE:
        destroy_object_if_battle_over(obj);
        break;
    case CUR_STATE_DESTROY:
        clear_extra_owner_and_free(obj);
        break;
    default: /* past the table: out of domain */
        break;
    }

    /* the other inputs only shape the step's leftover results, which are unused here */
    step_paused_sprite(obj);
}

/* Thin adapter: the object is kept across the update. */
Next t4_0x12_80E1A90(void) {
    u32 object = R5;
    update_object_for_state(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteOnActionEnter_80E1AB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initSpriteOnActionEnter_80E1AB4(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_battleObject_initSpriteOnActionEnter_80E1AB4(u32 flags2, u32 category,
                                                                                          u32 index,
                                                                                          ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_battleObject_initSpriteOnActionEnter_80E1AB4(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initSpriteOnActionEnter_80E1AB4(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initSpriteOnActionEnter_80E1AB4(u32 animationIndex,
                                                                                         ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_initSpriteOnActionEnter_80E1AB4(u32 palette,
                                                                                       ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_initSpriteOnActionEnter_80E1AB4(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battleObject_initSpriteOnActionEnter_80E1AB4(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

enum {
    ACTION_SPRITE_LOAD_FLAGS = 0x80,
    ACTION_SPRITE_CATEGORY = 8,
    ACTION_SPRITE_INDEX = 0xC,
};

/* Set up a battle object's sprite: place it, load its sprite and animation data,
 * draw it without a shadow, make it visible, start its animation with palette 0,
 * apply the object's flip, and switch the object to its update state.
 * Returns the address of the object. */
u32 setup_object_sprite_battleObject_initSpriteOnActionEnter_80E1AB4(BattleObject *object) {
    call_object_setCoordinatesFromPanels_battleObject_initSpriteOnActionEnter_80E1AB4(object);
    object->Z16 = 0;

    call_sprite_load_battleObject_initSpriteOnActionEnter_80E1AB4(ACTION_SPRITE_LOAD_FLAGS, ACTION_SPRITE_CATEGORY,
                                                                  ACTION_SPRITE_INDEX, (ObjectHeader *)object);
    call_sprite_loadAnimationData_battleObject_initSpriteOnActionEnter_80E1AB4((ObjectHeader *)object);
    call_sprite_noShadow_battleObject_initSpriteOnActionEnter_80E1AB4((ObjectHeader *)object);

    object->Flags |= OBJECT_FLAG_VISIBLE;

    object->CurAnim = CUR_ANIM_DIM_ATTACK;
    object->CurAnimCopy = CUR_ANIM_DIM_ATTACK;
    call_sprite_setAnimation_battleObject_initSpriteOnActionEnter_80E1AB4(CUR_ANIM_DIM_ATTACK, (ObjectHeader *)object);

    call_sprite_loadAnimationData_battleObject_initSpriteOnActionEnter_80E1AB4((ObjectHeader *)object);
    call_sprite_setPalette_battleObject_initSpriteOnActionEnter_80E1AB4(0, (ObjectHeader *)object);

    call_sprite_setFlip_battleObject_initSpriteOnActionEnter_80E1AB4(
        call_object_getFlip_battleObject_initSpriteOnActionEnter_80E1AB4(object), (uintptr_t)object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)object;
}

/* battleObject_initSpriteOnActionEnter_80E1AB4(r5 = object) -> r5 */
Next battleObject_initSpriteOnActionEnter_80E1AB4(void) {
    R5 = setup_object_sprite_battleObject_initSpriteOnActionEnter_80E1AB4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_markDestroyWhenBattleOver_80E1AFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battleObject_markDestroyWhenBattleOver_80E1AFA(void) {
    return check_battle_over().result;
}

/* battleObject_markDestroyWhenBattleOver_80E1AFA: if the battle is over, set this object's state to CUR_STATE_DESTROY.
 * The original only tests the first result from battle_isBattleOver, so a nonzero value is enough. */
void destroy_object_if_battle_over(BattleObject *obj) {
    u32 over = call_battle_isBattleOver_battleObject_markDestroyWhenBattleOver_80E1AFA();
    if (over == 0) {
        return;
    }
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_markDestroyWhenBattleOver_80E1AFA(r5 = battle object) */
Next battleObject_markDestroyWhenBattleOver_80E1AFA(void) {
    destroy_object_if_battle_over(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_freeAndClearExtraOwner_80E1B0A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80E1B0A(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Detach the object from its ExtraVars owner slot, if this object owns it,
 * then free the object's memory. The owner slot is only cleared when it still
 * points at this object. */
void clear_extra_owner_and_free(BattleObject *object) {
    u32 *owner_slot = object->ExtraWords60;

    if (*owner_slot == object) {
        *owner_slot = 0;
    }

    call_object_freeMemory_sub_80E1B0A(object);
}

/* battleObject_freeAndClearExtraOwner_80E1B0A: r5 = object. Frees the object. Returns to the caller. */
Next battleObject_freeAndClearExtraOwner_80E1B0A(void) {
    clear_extra_owner_and_free(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelObjectAndLink_80E1B1E ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_PANEL_OBJECT_INDEX = 0x12, /* which battle object the type-4 spawn creates here */
};

/* Spawn a battle object at a panel position. On success, store the new object
 * through the owner's slot (the object remembers that slot) and copy the
 * alliance and direction-flip bits from the source object.
 * Returns what the spawn call produced. */
SpawnedBattleObject spawn_panel_object_battle_spawnPanelObjectAndLink_80E1B1E(u32 panelX, u32 panelY, u32 spawnY,
                                                                              u32 spawnZ, u32 spawnParams,
                                                                              const BattleObject *sourceObj,
                                                                              BattleObject **ownerSlot) {
    SpawnedBattleObject spawned = spawn_type4(LINKED_PANEL_OBJECT_INDEX, panelY, spawnY, spawnZ, spawnParams);
    BattleObject *newObj = spawned.object;

    if (spawned.object != NULL) {
        newObj->PanelX = panelX;
        newObj->PanelY = panelY;
        newObj->ExtraWord60 = (uintptr_t)ownerSlot;
        *ownerSlot = newObj;
        newObj->AllianceAndDirectionFlip = sourceObj->AllianceAndDirectionFlip;
    }
    return spawned;
}

/* battle_spawnPanelObjectAndLink_80E1B1E(r0 = panelX, r1 = panelY, r2, r3, r4 = spawn args, r5 = source object, r7 = owner slot)
 * -> r3 as left by the spawn call; r4/r5/r6 unchanged. */
Next battle_spawnPanelObjectAndLink_80E1B1E(void) {
    u32 sourceAddr = R5;
    SpawnedBattleObject spawned = spawn_panel_object_battle_spawnPanelObjectAndLink_80E1B1E(
        R0, R1, R2, R3, R4, G(BattleObject, R5), G(BattleObject *, R7));
    R3 = spawned.z_or_pool_end;
    R5 = sourceAddr;
    RETURN_TO_CALLER();
}

/* ── battleObject_setStateIfNonNull_80E1B3C ── */
/* Move the battle object to state 8, doing nothing if there is no object.
 * The word store starting at the current-state field also sets the three bytes after it to 0. */
void set_object_field8_if_valid(BattleObject *object) {
    if (object == 0) {
        return;
    }
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_setStateIfNonNull_80E1B3C(r0 = object) -> (none); clobbers nz and r1 */
Next battleObject_setStateIfNonNull_80E1B3C(void) {
    set_object_field8_if_valid(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── t4_0x13_80E1B48 ── */
/*
 * t4_0x13_80E1B48: Per-state dispatcher for a battle object: state 0 resets it to idle, state 1 runs an unnamed
 * routine, and state 2 frees the object slot.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1B48-080E1B68 THUMB, bn6f asm31.s:97702). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x13_80E1B48_typed) */
static Next L_t4_0x13_80E1B48(void) {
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
L_080E1B48:;
    /* 080E1B48: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E1B4A: ldr r1, off_80E1B58 // =off_80E1B5C */
    r1 = A_off_80E1B5C;
    /* 080E1B4C: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E1B4E: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E1B50: mov lr, pc */
    lr = 0x80E1B54;
    /* 080E1B52: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80E1B54, 0)) {
            RET_MISMATCH(0x80E1B54);
        }
    }
    /* 080E1B54: pop {pc} */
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
static u32 t4_0x13_80E1B48_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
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
    run(L_t4_0x13_80E1B48);
    LR = return_address;
    return R0;
}

/*
 * t4_0x13_80E1B48(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t4_0x13_80E1B48(void) {
    R0 = t4_0x13_80E1B48_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_resetToIdle ── */
/*
 * object_resetToIdle: Reloads the object's base sprite (using Param1 as the sprite ID), forces shadow off
 * (hasShadow then removeShadow), zeroes CurAnim/CurAnimCopy and replays animation 0, resets palette to 0,
 * reapplies effective horizontal flip, sets header flag bit 1, plays sound 0x8C, calls battle_dispatchSpawnHelperByKind_8010DF6(1, Param1,
 * 1), and writes CUR_STATE_UPDATE to resume the normal update loop.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1B68-080E1BBE THUMB, bn6f asm31.s:97724). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_resetToIdle_typed) */
static Next L_object_resetToIdle(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_080E1B68:;
    /* 080E1B68: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 080E1B6A: mov r1, #8 */
    r1 = 8;
    /* 080E1B6C: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E1B6E: mov r0, #0x80 */
    r0 = 0x80;
    /* 080E1B70: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80E1B74 | 1u;
        CALL_LEAF(sprite_load, 0x80E1B74);
        SYNC_CHECK(0x80E1B74, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E1B74);
    }
    /* 080E1B74: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80E1B78 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80E1B78);
        SYNC_CHECK(0x80E1B78, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E1B78);
    }
    /* 080E1B78: bl sprite_hasShadow */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80E1B7C | 1u;
        CALL_LEAF(sprite_hasShadow, 0x80E1B7C);
        SYNC_CHECK(0x80E1B7C, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E1B7C);
    }
    /* 080E1B7C: bl sprite_removeShadow */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80E1B80 | 1u;
        CALL_LEAF(sprite_removeShadow, 0x80E1B80);
        SYNC_CHECK(0x80E1B80, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E1B80);
    }
    /* 080E1B80: mov r0, #0 */
    r0 = 0;
    /* 080E1B82: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080E1B84: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 080E1B86: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x80E1B8A | 1u;
        CALL_LEAF(sprite_setAnimation, 0x80E1B8A);
        SYNC_CHECK(0x80E1B8A, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E1B8A);
    }
    /* 080E1B8A: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80E1B8E | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80E1B8E);
        SYNC_CHECK(0x80E1B8E, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E1B8E);
    }
    /* 080E1B8E: bl sprite_update */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80E1B92 | 1u;
        CALL_LEAF(sprite_update, 0x80E1B92);
        SYNC_CHECK(0x80E1B92, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E1B92);
    }
    /* 080E1B92: mov r0, #0 */
    r0 = 0;
    /* 080E1B94: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5, R7) LR = (u32)0x80E1B98 | 1u;
        CALL_LEAF(sprite_setPalette, 0x80E1B98);
        SYNC_CHECK(0x80E1B98, R1, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E1B98);
    }
    /* 080E1B98: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80E1B9C | 1u;
        CALL_LEAF(object_getFlip, 0x80E1B9C);
        SYNC_CHECK(0x80E1B9C, R2, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E1B9C);
    }
    /* 080E1B9C: bl sprite_setFlip */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80E1BA0 | 1u;
        CALL_LEAF(sprite_setFlip, 0x80E1BA0);
        SYNC_CHECK(0x80E1BA0, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E1BA0);
    }
    /* 080E1BA0: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E1BA2: mov r1, #2 */
    r1 = 2;
    /* 080E1BA4: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E1BA6: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080E1BA8: mov r0, #0x8c */
    r0 = 0x8C;
    /* 080E1BAA: bl PlaySoundEffect */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80E1BAE | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80E1BAE);
        SYNC_CHECK(0x80E1BAE, R2, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E1BAE);
    }
    /* 080E1BAE: mov r0, #1 */
    r0 = 1;
    /* 080E1BB0: ldrb r1, [r5,#oBattleObject_Param1] */
    r1 = LD8(r5 + oBattleObject_Param1);
    /* 080E1BB2: mov r2, #1 */
    r2 = 1;
    /* 080E1BB4: bl battle_dispatchSpawnHelperByKind_8010DF6 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x80E1BB8 | 1u;
        CALL_LEAF(battle_dispatchSpawnHelperByKind_8010DF6, 0x80E1BB8);
        r1 = R1;
        r2 = R2;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E1BB8);
    }
    /* 080E1BB8: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    nz = r0;
    /* 080E1BBA: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080E1BBC: pop {r4,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r7 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_resetToIdle_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_object_resetToIdle);
    LR = return_address;
    return R0;
}

/*
 * object_resetToIdle(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6
 * r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next object_resetToIdle(void) {
    R0 = object_resetToIdle_typed(R5);
    return DONE;
}

/* ── battleObject_dispatchCurActionHandler_80E1BBE ── */
/*
 * battleObject_dispatchCurActionHandler_80E1BBE: Proposed name: battleObject_dispatchCurActionHandler_80E1BBE.
 * Dispatches the battle object's current action: it jumps to object_blinkPhase for action 0, battleObject_blinkFlag2ThenSetAction8_80E1C24 for
 * action 4, or battle_stateFadeOutDestroy for action 8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1BBE-080E1BDC THUMB, bn6f asm31.s:97761). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_dispatchCurActionHandler_80E1BBE_typed) */
static Next L_battleObject_dispatchCurActionHandler_80E1BBE(void) {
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
L_080E1BBE:;
    /* 080E1BBE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E1BC0: ldr r1, off_80E1BCC // =off_80E1BD0 */
    r1 = A_off_80E1BD0;
    /* 080E1BC2: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E1BC4: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E1BC6: mov lr, pc */
    lr = 0x80E1BCA;
    /* 080E1BC8: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80E1BCA, 0)) {
            RET_MISMATCH(0x80E1BCA);
        }
    }
    /* 080E1BCA: pop {pc} */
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
static u32 battleObject_dispatchCurActionHandler_80E1BBE_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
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
    run(L_battleObject_dispatchCurActionHandler_80E1BBE);
    LR = return_address;
    return R0;
}

/*
 * battleObject_dispatchCurActionHandler_80E1BBE(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8,
 * r9 = a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results
 * its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_dispatchCurActionHandler_80E1BBE(void) {
    R0 = battleObject_dispatchCurActionHandler_80E1BBE_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c,
                                                             cpu.v);
    return DONE;
}

/* ── object_blinkPhase ── */
/*
 * object_blinkPhase: Battle-object phase handler applying color shader 0x2108 each frame with timer-derived
 * parameters over ~22 frames, then advancing to action 4.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1BDC-080E1C24 THUMB, bn6f asm31.s:97781). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_blinkPhase_typed) */
static Next L_object_blinkPhase(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E1BDC:;
    /* 080E1BDC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E1BDE: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E1BE0: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E1BF2;
    }
    /* 080E1BE2: bne loc_80E1BF2 */
    /* 080E1BE4: mov r0, #0 */
    r0 = 0;
    /* 080E1BE6: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80E1BEA | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x80E1BEA);
        SYNC_CHECK(0x80E1BEA, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E1BEA);
    }
    /* 080E1BEA: mov r0, #0x16 */
    r0 = 0x16;
    /* 080E1BEC: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E1BEE: mov r0, #4 */
    r0 = 4;
    /* 080E1BF0: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080E1BF2:;
    /* 080E1BF2: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E1BF4: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E1BF6: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E1BF8: bge loc_80E1C04 */
    if (COND_GE) {
        goto L_080E1C04;
    }
    /* 080E1BFA: mov r0, #4 */
    r0 = 4;
    /* 080E1BFC: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E1BFE: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E1C00: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080E1C02: b locret_80E1C1C */
    goto L_080E1C1C;
L_080E1C04:;
    /* 080E1C04: ldrh r1, [r5,#oBattleObject_Timer] */
    r1 = LD16(r5 + oBattleObject_Timer);
    /* 080E1C06: lsl r0, r1, #2 */
    r0 = (r1 << 2);
    /* 080E1C08: ldrh r1, [r5,#oBattleObject_Timer] */
    r1 = LD16(r5 + oBattleObject_Timer);
    /* 080E1C0A: mov r2, #0x70 */
    r2 = 0x70;
    /* 080E1C0C: mul r1, r2 */
    r1 = r1 * r2;
    /* 080E1C0E: mov r2, #0xff */
    r2 = 0xFF;
    /* 080E1C10: and r1, r2 */
    r1 = r1 & r2;
    /* 080E1C12: bl battle_setPosRadialOffsetFromRelatedObject */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80E1C16 | 1u;
        CALL_LEAF(battle_setPosRadialOffsetFromRelatedObject, 0x80E1C16);
        SYNC_CHECK(0x80E1C16, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E1C16);
    }
    /* 080E1C16: ldr r0, dword_80E1C20 // =0x2108 */
    r0 = 0x2108;
    /* 080E1C18: bl sprite_setColorShader */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5) LR = (u32)0x80E1C1C | 1u;
        CALL_LEAF(sprite_setColorShader, 0x80E1C1C);
        SYNC_CHECK(0x80E1C1C, R1, R2, R5);
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E1C1C);
    }
L_080E1C1C:;
    /* 080E1C1C: pop {pc} */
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
static u32 object_blinkPhase_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_object_blinkPhase);
    LR = return_address;
    return R0;
}

/*
 * object_blinkPhase(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1 r2 r3 r6 r7 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next object_blinkPhase(void) {
    R0 = object_blinkPhase_typed(R5);
    return DONE;
}

/* ── battleObject_blinkFlag2ThenSetAction8_80E1C24 ── */
/*
 * battleObject_blinkFlag2ThenSetAction8_80E1C24: Proposed name: battleObject_runFlashCountdownPhase_80E1C24. Counts down a timer while toggling a
 * flag bit to make the battle object flash, then switches it to the next action.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1C24-080E1C66 THUMB, bn6f asm31.s:97823). Contract: inputs r5 lr; outputs nz c v r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E1C24_typed) */
static Next L_battleObject_blinkFlag2ThenSetAction8_80E1C24(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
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
L_080E1C24:;
    /* 080E1C24: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E1C26: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E1C28: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E1C34;
    }
    /* 080E1C2A: bne loc_80E1C34 */
    /* 080E1C2C: mov r0, #0x1e */
    r0 = 0x1E;
    /* 080E1C2E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E1C30: mov r0, #4 */
    r0 = 4;
    /* 080E1C32: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080E1C34:;
    /* 080E1C34: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E1C36: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E1C38: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E1C3A: bge loc_80E1C4E */
    if (COND_GE) {
        goto L_080E1C4E;
    }
    /* 080E1C3C: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E1C3E: mov r1, #2 */
    r1 = 2;
    /* 080E1C40: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E1C42: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080E1C44: mov r0, #8 */
    r0 = 8;
    /* 080E1C46: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E1C48: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E1C4A: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080E1C4C: b locret_80E1C64 */
    goto L_080E1C64;
L_080E1C4E:;
    /* 080E1C4E: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E1C50: mov r1, #2 */
    r1 = 2;
    /* 080E1C52: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E1C54: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080E1C56: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E1C58: lsr r0, r0, #2 */
    {
        u32 t = (r0 >> 2);
        c = ((r0 >> 1) & 1);
        r0 = t;
    }
    nz = r0;
    /* 080E1C5A: bcc locret_80E1C64 */
    if (COND_CC) {
        goto L_080E1C64;
    }
    /* 080E1C5C: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E1C5E: mov r1, #2 */
    r1 = 2;
    /* 080E1C60: bic r0, r1 */
    r0 = r0 & ~r1;
    nz = r0;
    /* 080E1C62: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
L_080E1C64:;
    /* 080E1C64: pop {pc} */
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
static u32 sub_80E1C24_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_blinkFlag2ThenSetAction8_80E1C24);
    LR = return_address;
    return R0;
}

/*
 * battleObject_blinkFlag2ThenSetAction8_80E1C24(r5 = a5) -> r0. The other results its contract lists (nz c v r1) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_blinkFlag2ThenSetAction8_80E1C24(void) {
    R0 = sub_80E1C24_typed(R5);
    return DONE;
}

/* ── battle_stateFadeOutDestroy ── */
/*
 * battle_stateFadeOutDestroy: Per-frame state handler that, on first run, sets OAM priority 2 and timer to 8;
 * each frame decrements the timer and calls sprite_setAlpha with timer*2 (16→2 over 8 frames); when it
 * underflows, disables alpha, clears bit 1 of oObjectHeader_Flags, calls battle_runObjectTeardownByNameID(1, Param1), and
 * transitions the object to CUR_STATE_DESTROY.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1C66-080E1CB0 THUMB, bn6f asm31.s:97867). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_stateFadeOutDestroy_typed) */
static Next L_battle_stateFadeOutDestroy(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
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
L_080E1C66:;
    /* 080E1C66: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E1C68: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E1C6A: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E1C84;
    }
    /* 080E1C6C: bne loc_80E1C84 */
    /* 080E1C6E: mov r0, #0 */
    r0 = 0;
    /* 080E1C70: mov r1, #0 */
    r1 = 0;
    /* 080E1C72: bl battle_setPosRadialOffsetFromRelatedObject */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80E1C76 | 1u;
        CALL_LEAF(battle_setPosRadialOffsetFromRelatedObject, 0x80E1C76);
        SYNC_CHECK(0x80E1C76, R5);
        lr = LR;
        RET_ASSERT(0x80E1C76);
    }
    /* 080E1C76: mov r0, #2 */
    r0 = 2;
    /* 080E1C78: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80E1C7C | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x80E1C7C);
        SYNC_CHECK(0x80E1C7C, R5);
        lr = LR;
        RET_ASSERT(0x80E1C7C);
    }
    /* 080E1C7C: mov r0, #8 */
    r0 = 8;
    /* 080E1C7E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E1C80: mov r0, #4 */
    r0 = 4;
    /* 080E1C82: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080E1C84:;
    /* 080E1C84: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E1C86: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E1C88: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E1C8A: bge loc_80E1CA6 */
    if (COND_GE) {
        goto L_080E1CA6;
    }
    /* 080E1C8C: bl sprite_disableAlpha */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E1C90 | 1u;
        CALL_LEAF(sprite_disableAlpha, 0x80E1C90);
        SYNC_CHECK(0x80E1C90, R5);
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80E1C90);
    }
    /* 080E1C90: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E1C92: mov r1, #2 */
    r1 = 2;
    /* 080E1C94: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080E1C96: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080E1C98: mov r0, #1 */
    r0 = 1;
    /* 080E1C9A: ldrb r1, [r5,#oBattleObject_Param1] */
    r1 = LD8(r5 + oBattleObject_Param1);
    /* 080E1C9C: bl battle_runObjectTeardownByNameID */
    {
        R0 = r0;
        R1 = r1;
        LR = (u32)0x80E1CA0 | 1u;
        CALL_LEAF(battle_runObjectTeardownByNameID, 0x80E1CA0);
        r1 = R1;
        r5 = R5;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E1CA0);
    }
    /* 080E1CA0: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080E1CA2: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080E1CA4: b locret_80E1CAE */
    goto L_080E1CAE;
L_080E1CA6:;
    /* 080E1CA6: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E1CA8: add r0, r0, r0 */
    r0 = r0 + r0;
    /* 080E1CAA: bl sprite_setAlpha_8002c7a */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80E1CAE | 1u;
        CALL_DIRECT(sprite_setAlpha_8002c7a);
        SYNC_CHECK(0x80E1CAE, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E1CAE);
    }
L_080E1CAE:;
    /* 080E1CAE: pop {pc} */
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
static u32 battle_stateFadeOutDestroy_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_stateFadeOutDestroy);
    LR = return_address;
    return R0;
}

/*
 * battle_stateFadeOutDestroy(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next battle_stateFadeOutDestroy(void) {
    R0 = battle_stateFadeOutDestroy_typed(R5);
    return DONE;
}

/* ── battle_setPosRadialOffsetFromRelatedObject ── */
/*
 * battle_setPosRadialOffsetFromRelatedObject: Positions this battle object at a radial offset (distance r0,
 * angle r1) from its linked object's position, copying that object's 3-word position block to +0x34 with
 * cos/dist applied to the first word and sin/dist to the third.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1CB0-080E1CD6 THUMB, bn6f asm31.s:97910). Contract: inputs r0 r1 r5 lr; outputs r1 r2 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setPosRadialOffsetFromRelatedObject_typed) */
static Next L_battle_setPosRadialOffsetFromRelatedObject(void) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 080E1CB0: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 080E1CB2: ldr r2, off_80E1CF0 // =math_cosTable */
    r2 = A_math_cosTable;
    /* 080E1CB4: add r3, r1, r1 */
    r3 = r1 + r1;
    /* 080E1CB6: ldrsh r6, [r2,r3] */
    r6 = LDS16(r2 + r3);
    /* 080E1CB8: mul r6, r0 */
    r6 = r6 * r0;
    /* 080E1CBA: lsl r6, r6, #8 */
    r6 = (r6 << 8);
    /* 080E1CBC: ldr r2, off_80E1CF4 // =math_sinTable */
    r2 = A_math_sinTable;
    /* 080E1CBE: ldrsh r7, [r2,r3] */
    r7 = LDS16(r2 + r3);
    /* 080E1CC0: mul r7, r0 */
    r7 = r7 * r0;
    /* 080E1CC2: lsl r7, r7, #8 */
    r7 = (r7 << 8);
    /* 080E1CC4: ldr r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject1Ptr);
    /* 080E1CC6: add r0, #0x34 */
    r0 = r0 + 0x34;
    /* 080E1CC8: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080E1CCA: add r1, r1, r6 */
    r1 = r1 + r6;
    /* 080E1CCC: add r3, r3, r7 */
    r3 = r3 + r7;
    /* 080E1CCE: mov r0, #0x34 */
    r0 = 0x34;
    /* 080E1CD0: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080E1CD2: stmia r0!, {r1-r3} */
    {
        u32 a = r0;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        r0 = a + 12;
    }
    /* 080E1CD4: pop {r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_setPosRadialOffsetFromRelatedObject_typed(u32 distance, u32 angle_index, u32 a5) {
    R0 = distance;
    R1 = angle_index;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_setPosRadialOffsetFromRelatedObject);
    LR = return_address;
}

/*
 * battle_setPosRadialOffsetFromRelatedObject(r0 = distance, r1 = angle_index, r5 = a5) -> nothing. The other
 * results its contract lists (r1 r2 r6 r7) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setPosRadialOffsetFromRelatedObject(void) {
    battle_setPosRadialOffsetFromRelatedObject_typed(R0, R1, R5);
    return DONE;
}

/* ── battle_spawnType4Object13WithParent_80E1CD6 ── */
/*
 * battle_spawnType4Object13WithParent_80E1CD6: Proposed name: battleObject_spawnLinkedType13Child_80E1CD6. Spawns a type 0x13 battle object and
 * links it to the calling object by storing a parent pointer and copying one byte from the parent.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E1CD6-080E1CF8
 * THUMB, bn6f asm31.s:97935). Contract: inputs r1 r2 r3 r4 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E1CD6_typed) */
static Next L_battle_spawnType4Object13WithParent_80E1CD6(void) {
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
    /* 080E1CD6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E1CD8: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080E1CDA: mov r0, #0x13 */
    r0 = 0x13;
    /* 080E1CDC: bl object_spawnType4 */
    {
        R0 = r0;
        LR = (u32)0x80E1CE0 | 1u;
        CALL_LEAF(object_spawnType4, 0x80E1CE0);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E1CE0);
    }
    /* 080E1CE0: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E1CE2: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080E1CE4: beq locret_80E1CEC */
    if (COND_EQ) {
        goto L_080E1CEC;
    }
    /* 080E1CE6: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
    /* 080E1CE8: ldrb r1, [r5,#0x16] */
    r1 = LD8(r5 + 0x16);
    /* 080E1CEA: strb r1, [r0,#0x16] */
    ST8(r0 + 0x16, r1);
L_080E1CEC:;
    /* 080E1CEC: pop {pc} */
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
 * r3, r4, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80E1CD6_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_spawnType4Object13WithParent_80E1CD6);
    LR = return_address;
}

/*
 * battle_spawnType4Object13WithParent_80E1CD6(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_spawnType4Object13WithParent_80E1CD6(void) {
    sub_80E1CD6_typed(R1, R2, R3, R4, R5);
    return DONE;
}

/* ── t4_0x14_80E1CF8 ── */
u32 battle_object_fly_anim_update_and_destroy(BattleObject *object);
void free_battle_object(BattleObject *object);
void init_fly_anim_object(BattleObject *obj);

/* Per-frame update of a flying animation object: run the handler for its state. */
static void run_fly_anim_state(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_fly_anim_object(object);
        break;
    case CUR_STATE_UPDATE:
        battle_object_fly_anim_update_and_destroy(object);
        break;
    case CUR_STATE_DESTROY:
        free_battle_object(object);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* t4_0x14_80E1CF8(r5 = battle object) */
Next t4_0x14_80E1CF8(void) {
    run_fly_anim_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initFlyAnimObject ── */
enum {
    FLY_SPRITE_LOAD_FLAGS = 0x80,
    FLY_SPRITE_CATEGORY = 0x14,
    FLY_SPRITE_INDEX = 2,
    FLY_INITIAL_Z_VELOCITY = 2 << 16 /* 2.0 in 16.16 fixed point */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_battle_initFlyAnimObject(u32 flags2, u32 category, u32 index,
                                                                      ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_initFlyAnimObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initFlyAnimObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_battle_initFlyAnimObject(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initFlyAnimObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

u32 battle_object_fly_anim_update_and_destroy(BattleObject *object);

/* battle_initFlyAnimObject (080E1D18): set up an existing battle object as a
 * shadowless flying animation and run its first update. */
void init_fly_anim_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    header->Flags |= OBJECT_FLAG_VISIBLE;

    /* Load the sprite and disable its shadow. */
    call_sprite_load_battle_initFlyAnimObject(FLY_SPRITE_LOAD_FLAGS, FLY_SPRITE_CATEGORY, FLY_SPRITE_INDEX, header);
    call_sprite_noShadow_battle_initFlyAnimObject(header);

    /* Start animation 1 and remember it as the current animation. */
    obj->CurAnim = 1;
    obj->CurAnimCopy = 1;
    call_sprite_setAnimation_battle_initFlyAnimObject(1, header);
    call_sprite_loadAnimationData_battle_initFlyAnimObject((ObjectHeader *)obj);

    /* Apply the palette selected by Param1. */
    call_sprite_setPalette_battle_initFlyAnimObject(obj->Param1, header);

    /* Give the object its initial Z velocity and move it to the update state. */
    obj->ZVelocity = FLY_INITIAL_Z_VELOCITY;
    obj->CurState = CUR_STATE_UPDATE;

    /* Run the first fly-anim update. */
    battle_object_fly_anim_update_and_destroy(obj);
}

/* Thin adapter: the object pointer comes in r5 and stays there. */
Next battle_initFlyAnimObject(void) {
    init_fly_anim_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectFlyAnimUpdateAndDestroy_80E1D54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline u32 call_sprite_update_battle_objectFlyAnimUpdateAndDestroy_80E1D54(ObjectHeader *header) {
    sprite_update_frame(header);
    return (u32)(uintptr_t)header;
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battle_objectFlyAnimUpdateAndDestroy_80E1D54(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

enum {
    ANIM_FRAME_FLAG_END = 0x80 /* frame attribute bit: the flying animation has reached its end */
};

/* battle_objectFlyAnimUpdateAndDestroy_80E1D54: advance a flying object's animation and move it by its Z velocity.
 * Once the current animation frame has the end flag set, switch the object to the destroy state.
 * Returns the object's address. */
u32 battle_object_fly_anim_update_and_destroy(BattleObject *object) {
    call_sprite_update_battle_objectFlyAnimUpdateAndDestroy_80E1D54((ObjectHeader *)object);

    /* Move the object along Z by its vertical velocity. */
    object->ZCoord += object->ZVelocity;

    /* Destroy the object once its animation is over. */
    u32 frame_flags =
        call_sprite_getFrameParameters_battle_objectFlyAnimUpdateAndDestroy_80E1D54((ObjectHeader *)object);
    if (frame_flags & ANIM_FRAME_FLAG_END) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return (uintptr_t)object;
}

/* battle_objectFlyAnimUpdateAndDestroy_80E1D54(r5 = object) -> r5 */
Next battle_objectFlyAnimUpdateAndDestroy_80E1D54(void) {
    R5 = battle_object_fly_anim_update_and_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectFreeWrapper_80E1D72 ── */
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Destructor for a battle object: releases its slot back to the object pool. */
void free_battle_object(BattleObject *object) {
    release_battle_object_memory(object);
}

/* battle_objectFreeWrapper_80E1D72(r5 = object) -> r5 (unchanged) */
Next battle_objectFreeWrapper_80E1D72(void) {
    free_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Object14_80E1D7A ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Type 4 object index used for a panel-movement effect. */
enum { PANEL_EFFECT_OBJECT_INDEX = 0x14 };

/* Spawns a panel-movement effect object at the given position with the
 * caller-supplied parameters. */
SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params) {
    return spawn_type4(PANEL_EFFECT_OBJECT_INDEX, x, y, z, params);
}

/* battle_spawnType4Object14_80E1D7A: spawn a panel-movement effect object and hand back the new
 * object, along with what the spawn left in the other result registers. */
Next battle_spawnType4Object14_80E1D7A(void) {
    SpawnedBattleObject spawned = spawn_type4_object(R1, R2, R3, R4);
    R1 = spawned.list_head_or_slot_map;
    R2 = spawned.neighbor_or_slot_mask;
    R3 = spawned.z_or_pool_end;
    RETURN_TO_CALLER();
}

/* ── t4_0x15_80E1D88 ── */
/* the handlers of off_80E1DA0 (typed functions, called directly) */
u32 init_panel_object_spawn_panelObjectRowOffset(BattleObject *object);
u32 destroy_self_if_battle_over(BattleObject *object);
void free_object_clearing_owner_ref(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of this object: run the handler for its current state
 * (spawn, destroy itself if the battle is over, or free), then update its sprite. */
static void update_panel_object(BattleObject *object, bool carry, bool overflow) {
    /* CurState is already a byte offset into the handler table (0, 4, 8) */
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_object_spawn_panelObjectRowOffset(object);
        break;
    case CUR_STATE_UPDATE:
        destroy_self_if_battle_over(object);
        break;
    case CUR_STATE_DESTROY:
        free_object_clearing_owner_ref(object);
        break;
    default: /* out of domain: the table has only these three entries */
        break;
    }

    step_paused_sprite(object);
}

/* t4_0x15_80E1D88(r5 = object) */
Next t4_0x15_80E1D88(void) {
    update_panel_object(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── spawn_panelObjectRowOffset ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);

enum {
    PANEL_OBJECT_UNSHIFTED_ROW = 3,
    PANEL_OBJECT_ROW_OFFSET = 0x30,
    PANEL_OBJECT_SPRITE_FLAGS = 0x80,
    PANEL_OBJECT_SPRITE_CATEGORY = 0x10,
    PANEL_OBJECT_SPRITE_INDEX = 0x13,
    PANEL_OBJECT_ANIM = 2,
};

/* Initialise a panel object: place it on its panel (shifted in Y and Z unless
 * it is on row 3), load and start its sprite, then move to the update state.
 * Returns the new state word. */
u32 init_panel_object_spawn_panelObjectRowOffset(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    set_coordinates_from_panels(object);
    object->Z16 = 0;

    if (object->PanelY != PANEL_OBJECT_UNSHIFTED_ROW) {
        object->Y16 += PANEL_OBJECT_ROW_OFFSET;
        object->Z16 += PANEL_OBJECT_ROW_OFFSET;
    }

    load_object_sprite_sprite_load(PANEL_OBJECT_SPRITE_FLAGS, PANEL_OBJECT_SPRITE_CATEGORY, PANEL_OBJECT_SPRITE_INDEX,
                                   header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = PANEL_OBJECT_ANIM;
    object->CurAnimCopy = PANEL_OBJECT_ANIM;
    set_sprite_animation_sprite_setAnimation(header, PANEL_OBJECT_ANIM);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    /* Also resets the action, phase and phase-initialized bytes. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return CUR_STATE_UPDATE;
}

Next spawn_panelObjectRowOffset(void) {
    init_panel_object_spawn_panelObjectRowOffset(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_destroySelfIfBattleOver ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battle_destroySelfIfBattleOver(void) {
    return check_battle_over().result;
}

/* Once the battle has ended, send this battle object to its destroy state.
 * The write covers the state, action, phase and phase-initialized bytes at once,
 * so the destroy state starts from its first step.
 * Returns CUR_STATE_DESTROY if it did so, else 0 (battle still running). */
u32 destroy_self_if_battle_over(BattleObject *object) {
    u32 battle_over = call_battle_isBattleOver_battle_destroySelfIfBattleOver();

    if (battle_over == 0) {
        return battle_over;
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return CUR_STATE_DESTROY;
}

Next battle_destroySelfIfBattleOver(void) {
    destroy_self_if_battle_over(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeClearingOwnerRef ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_freeClearingOwnerRef(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Free a battle object. First, if the owner's reference slot (pointed to by the
 * object's ExtraVars) still points at this object, clear it so that the owner
 * does not keep a dangling reference. */
void free_object_clearing_owner_ref(BattleObject *object) {
    BattleObject **owner_ref_slot = (BattleObject **)object->ExtraBytes60;

    /* The slot may already refer to a different object; leave it alone then. */
    if (*owner_ref_slot == object) {
        *owner_ref_slot = NULL;
    }

    /* The result registers and flags are the ones object_freeMemory leaves. */
    call_object_freeMemory_object_freeClearingOwnerRef(object);
}

/* object_freeClearingOwnerRef(r5 = object) */
Next object_freeClearingOwnerRef(void) {
    free_object_clearing_owner_ref(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnAtPanelPosition_80E1E20 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_TYPE4_INDEX_battleObject_spawnAtPanelPosition_80E1E20 = 0x15, /* which type 4 object is spawned */
};

/* Spawn type 4 object #0x15 for the parent object and place it on panel (panelX, panelY).
 * The new object remembers the owner slot that points back to it, and inherits the
 * parent's alliance and facing. Nothing more happens if the spawn fails.
 * The spawner receives panelY as its X coordinate; its other arguments are passed through. */
void spawn_linked_panel_object_battleObject_spawnAtPanelPosition_80E1E20(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ,
                                                                         u32 spawnParams, const BattleObject *parent,
                                                                         u32 *ownerSlot) {
    SpawnedBattleObject spawned = spawn_type4(LINKED_OBJECT_TYPE4_INDEX_battleObject_spawnAtPanelPosition_80E1E20,
                                              panelY, spawnY, spawnZ, spawnParams);
    BattleObject *object;

    if (spawned.object == NULL) {
        return;
    }

    object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->ExtraWord60 = (uintptr_t)ownerSlot;
    *ownerSlot = (uintptr_t)spawned.object;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
}

/* battleObject_spawnAtPanelPosition_80E1E20(r0 = panel X, r1 = panel Y, r2-r4 = spawn arguments, r5 = parent object,
 * r7 = owner slot) -> r2 = panel Y, r5 = parent object; r4 and r6 as the spawner leaves them */
Next battleObject_spawnAtPanelPosition_80E1E20(void) {
    u32 panelY = R1;
    u32 parent = R5;
    spawn_linked_panel_object_battleObject_spawnAtPanelPosition_80E1E20(R0, panelY, R2, R3, R4, G(BattleObject, parent),
                                                                        G(u32, R7));
    R2 = panelY;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_setStateFieldIfValid_80E1E3E ── */
/* State value written to the object's state word. Teardown is state 8 (likely). */
#define OBJECT_STATE_WORD_VALUE 8

/* Set the state word of an object, if there is one. The word also holds the
 * sub-state bytes, which this write clears.
 * Returns the value stored, or prior_value unchanged when the object is null. */
u32 set_object_state_if_present(BattleObject *object, u32 prior_value) {
    if (object == NULL) {
        return prior_value;
    }
    object->CurStateActionPhaseAndPhaseInitialized = OBJECT_STATE_WORD_VALUE;
    return OBJECT_STATE_WORD_VALUE;
}

/* battleObject_setStateFieldIfValid_80E1E3E(r0 = object or null) -> r1 */
Next battleObject_setStateFieldIfValid_80E1E3E(void) {
    R1 = set_object_state_if_present(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── t4_0x16_80E1E4C ── */
/*
 * t4_0x16_80E1E4C: Panel effect dispatcher: picks one of four panel routines (blink then set all, an unnamed
 * routine, convert with blinking, or blink then set) using Param2.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1E4C-080E1E70 THUMB, bn6f asm31.s:98188). Contract: inputs v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr;
 * outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x16_80E1E4C_typed) */
static Next L_t4_0x16_80E1E4C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c;
L_080E1E4C:;
    /* 080E1E4C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E1E4E: ldr r1, off_80E1E5C // =off_80E1E60 */
    r1 = A_off_80E1E60;
    /* 080E1E50: ldrb r0, [r5,#oBattleObject_Param2] */
    r0 = LD8(r5 + oBattleObject_Param2);
    /* 080E1E52: lsl r0, r0, #2 */
    {
        u32 t = (r0 << 2);
        c = ((r0 >> 30) & 1);
        r0 = t;
    }
    nz = r0;
    /* 080E1E54: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E1E56: mov lr, pc */
    lr = 0x80E1E5A;
    /* 080E1E58: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        cpu.nz = nz;
        cpu.c = c;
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
        if (__builtin_expect(cpu.ret != (u32)0x80E1E5A, 0)) {
            RET_MISMATCH(0x80E1E5A);
        }
    }
    /* 080E1E5A: pop {pc} */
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
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag v, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 t4_0x16_80E1E4C_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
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
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t4_0x16_80E1E4C);
    LR = return_address;
    return R0;
}

/*
 * t4_0x16_80E1E4C(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag v = flag_v) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next t4_0x16_80E1E4C(void) {
    R0 = t4_0x16_80E1E4C_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.v);
    return DONE;
}

/* ── battle_panelBlinkAndSetAll ── */
/*
 * battle_panelBlinkAndSetAll: Blinks every non-empty panel each 8th frame for Param3 frames, then converts the
 * full 7x4 grid to Param1's panel type and frees the object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1E70-080E1EC6 THUMB, bn6f asm31.s:98211). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_panelBlinkAndSetAll_typed) */
static Next L_battle_panelBlinkAndSetAll(void) {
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
L_080E1E70:;
    /* 080E1E70: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E1E72: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E1E74: add r0, #1 */
    r0 = r0 + 1;
    /* 080E1E76: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E1E78: ldrb r1, [r5,#oBattleObject_Param3] */
    r1 = LD8(r5 + oBattleObject_Param3);
    /* 080E1E7A: cmp r0, r1 */
    nz = SUBS(r0, r1);
    /* 080E1E7C: bge loc_80E1EAA */
    if (COND_GE) {
        goto L_080E1EAA;
    }
    /* 080E1E7E: lsr r0, r0, #3 */
    {
        u32 t = (r0 >> 3);
        c = ((r0 >> 2) & 1);
        r0 = t;
    }
    nz = r0;
    /* 080E1E80: bcs locret_80E1EC4 */
    if (COND_CS) {
        goto L_080E1EC4;
    }
    /* 080E1E82: mov r7, #3 */
    r7 = 3;
L_080E1E84:;
    /* 080E1E84: mov r6, #6 */
    r6 = 6;
L_080E1E86:;
    /* 080E1E86: mov r0, r6 */
    r0 = r6;
    /* 080E1E88: mov r1, r7 */
    r1 = r7;
    /* 080E1E8A: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1E8E | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x80E1E8E);
        SYNC_CHECK(0x80E1E8E, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E1E8E);
    }
    /* 080E1E8E: ldrb r1, [r0,#oPanelData_Type] */
    r1 = LD8(r0 + oPanelData_Type);
    /* 080E1E90: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E1EA0;
    }
    /* 080E1E92: beq loc_80E1EA0 */
    /* 080E1E94: ldrb r3, [r0,#oPanelData_Alliance] */
    r3 = LD8(r0 + oPanelData_Alliance);
    /* 080E1E96: mov r0, r6 */
    r0 = r6;
    /* 080E1E98: mov r1, r7 */
    r1 = r7;
    /* 080E1E9A: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E1E9C: bl object_setPanelTypeBlink */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1EA0 | 1u;
        CALL_LEAF(object_setPanelTypeBlink, 0x80E1EA0);
        SYNC_CHECK(0x80E1EA0, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E1EA0);
    }
L_080E1EA0:;
    /* 080E1EA0: sub r6, #1 */
    {
        u32 a = r6, b = 1;
        r6 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E1E86;
        }
    }
    /* 080E1EA2: bge loc_80E1E86 */
    /* 080E1EA4: sub r7, #1 */
    r7 = SUBS(r7, 1);
    nz = r7;
    /* 080E1EA6: bge loc_80E1E84 */
    if (COND_GE) {
        goto L_080E1E84;
    }
    /* 080E1EA8: b locret_80E1EC4 */
    goto L_080E1EC4;
L_080E1EAA:;
    /* 080E1EAA: mov r7, #3 */
    r7 = 3;
L_080E1EAC:;
    /* 080E1EAC: mov r6, #6 */
    r6 = 6;
L_080E1EAE:;
    /* 080E1EAE: mov r0, r6 */
    r0 = r6;
    /* 080E1EB0: mov r1, r7 */
    r1 = r7;
    /* 080E1EB2: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E1EB4: bl object_setPanelType */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R4, R5) LR = (u32)0x80E1EB8 | 1u;
        CALL_LEAF(object_setPanelType, 0x80E1EB8);
        SYNC_CHECK(0x80E1EB8, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E1EB8);
    }
    /* 080E1EB8: sub r6, #1 */
    {
        u32 a = r6, b = 1;
        r6 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E1EAE;
        }
    }
    /* 080E1EBA: bge loc_80E1EAE */
    /* 080E1EBC: sub r7, #1 */
    {
        u32 a = r7, b = 1;
        r7 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E1EAC;
        }
    }
    /* 080E1EBE: bge loc_80E1EAC */
    /* 080E1EC0: bl object_freeMemory */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1EC4 | 1u;
        CALL_LEAF(object_freeMemory, 0x80E1EC4);
        SYNC_CHECK(0x80E1EC4, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E1EC4);
    }
L_080E1EC4:;
    /* 080E1EC4: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_panelBlinkAndSetAll_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_panelBlinkAndSetAll);
    LR = return_address;
    return R0;
}

/*
 * battle_panelBlinkAndSetAll(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_panelBlinkAndSetAll(void) {
    R0 = battle_panelBlinkAndSetAll_typed(R5);
    return DONE;
}

/* ── battle_panelBlinkThenSetType3_80E1EC6 ── */
/*
 * battle_panelBlinkThenSetType3_80E1EC6: Proposed name: battle_panelBlinkThenConvertTick_80E1EC6. Each frame counts up a timer; while it
 * runs, enemy panels blink, and when it reaches the limit the enemy panels are converted to type 3 and the
 * effect object is freed.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1EC6-080E1F32 THUMB, bn6f asm31.s:98263). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E1EC6_typed) */
static Next L_battle_panelBlinkThenSetType3_80E1EC6(void) {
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
L_080E1EC6:;
    /* 080E1EC6: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E1EC8: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E1ECA: add r0, #1 */
    r0 = r0 + 1;
    /* 080E1ECC: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E1ECE: ldrb r1, [r5,#oBattleObject_Param3] */
    r1 = LD8(r5 + oBattleObject_Param3);
    /* 080E1ED0: cmp r0, r1 */
    nz = SUBS(r0, r1);
    /* 080E1ED2: bge loc_80E1F06 */
    if (COND_GE) {
        goto L_080E1F06;
    }
    /* 080E1ED4: lsr r0, r0, #3 */
    {
        u32 t = (r0 >> 3);
        c = ((r0 >> 2) & 1);
        r0 = t;
    }
    nz = r0;
    /* 080E1ED6: bcs locret_80E1F30 */
    if (COND_CS) {
        goto L_080E1F30;
    }
    /* 080E1ED8: mov r7, #3 */
    r7 = 3;
L_080E1EDA:;
    /* 080E1EDA: mov r6, #6 */
    r6 = 6;
L_080E1EDC:;
    /* 080E1EDC: mov r0, r6 */
    r0 = r6;
    /* 080E1EDE: mov r1, r7 */
    r1 = r7;
    /* 080E1EE0: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1EE4 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x80E1EE4);
        SYNC_CHECK(0x80E1EE4, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E1EE4);
    }
    /* 080E1EE4: ldrb r3, [r0,#oPanelData_Alliance] */
    r3 = LD8(r0 + oPanelData_Alliance);
    /* 080E1EE6: ldrb r2, [r5,#oBattleObject_Alliance] */
    r2 = LD8(r5 + oBattleObject_Alliance);
    /* 080E1EE8: eor r2, r3 */
    r2 = r2 ^ r3;
    if (r2 == 0) {
        goto L_080E1EFC;
    }
    /* 080E1EEA: beq loc_80E1EFC */
    /* 080E1EEC: ldrb r1, [r0,#oPanelData_Type] */
    r1 = LD8(r0 + oPanelData_Type);
    /* 080E1EEE: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E1EFC;
    }
    /* 080E1EF0: beq loc_80E1EFC */
    /* 080E1EF2: mov r0, r6 */
    r0 = r6;
    /* 080E1EF4: mov r1, r7 */
    r1 = r7;
    /* 080E1EF6: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E1EF8: bl object_setPanelTypeBlink */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1EFC | 1u;
        CALL_LEAF(object_setPanelTypeBlink, 0x80E1EFC);
        SYNC_CHECK(0x80E1EFC, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E1EFC);
    }
L_080E1EFC:;
    /* 080E1EFC: sub r6, #1 */
    {
        u32 a = r6, b = 1;
        r6 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E1EDC;
        }
    }
    /* 080E1EFE: bge loc_80E1EDC */
    /* 080E1F00: sub r7, #1 */
    r7 = SUBS(r7, 1);
    nz = r7;
    /* 080E1F02: bge loc_80E1EDA */
    if (COND_GE) {
        goto L_080E1EDA;
    }
    /* 080E1F04: b locret_80E1F30 */
    goto L_080E1F30;
L_080E1F06:;
    /* 080E1F06: mov r7, #3 */
    r7 = 3;
L_080E1F08:;
    /* 080E1F08: mov r6, #6 */
    r6 = 6;
L_080E1F0A:;
    /* 080E1F0A: mov r0, r6 */
    r0 = r6;
    /* 080E1F0C: mov r1, r7 */
    r1 = r7;
    /* 080E1F0E: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1F12 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x80E1F12);
        SYNC_CHECK(0x80E1F12, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E1F12);
    }
    /* 080E1F12: ldrb r1, [r0,#oPanelData_Alliance] */
    r1 = LD8(r0 + oPanelData_Alliance);
    /* 080E1F14: ldrb r2, [r5,#oBattleObject_Alliance] */
    r2 = LD8(r5 + oBattleObject_Alliance);
    /* 080E1F16: eor r1, r2 */
    r1 = r1 ^ r2;
    if (r1 == 0) {
        goto L_080E1F24;
    }
    /* 080E1F18: beq loc_80E1F24 */
    /* 080E1F1A: mov r0, r6 */
    r0 = r6;
    /* 080E1F1C: mov r1, r7 */
    r1 = r7;
    /* 080E1F1E: mov r2, #3 */
    r2 = 3;
    /* 080E1F20: bl object_setPanelType */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R4, R5) LR = (u32)0x80E1F24 | 1u;
        CALL_LEAF(object_setPanelType, 0x80E1F24);
        SYNC_CHECK(0x80E1F24, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E1F24);
    }
L_080E1F24:;
    /* 080E1F24: sub r6, #1 */
    {
        u32 a = r6, b = 1;
        r6 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E1F0A;
        }
    }
    /* 080E1F26: bge loc_80E1F0A */
    /* 080E1F28: sub r7, #1 */
    {
        u32 a = r7, b = 1;
        r7 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E1F08;
        }
    }
    /* 080E1F2A: bge loc_80E1F08 */
    /* 080E1F2C: bl object_freeMemory */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1F30 | 1u;
        CALL_LEAF(object_freeMemory, 0x80E1F30);
        SYNC_CHECK(0x80E1F30, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E1F30);
    }
L_080E1F30:;
    /* 080E1F30: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E1EC6_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_panelBlinkThenSetType3_80E1EC6);
    LR = return_address;
    return R0;
}

/*
 * battle_panelBlinkThenSetType3_80E1EC6(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_panelBlinkThenSetType3_80E1EC6(void) {
    R0 = sub_80E1EC6_typed(R5);
    return DONE;
}

/* ── battle_panelConvertUpdate ── */
/*
 * battle_panelConvertUpdate: Battle-object routine that gradually converts all panels on one side of the field
 * (relative to its PanelX) to a given panel type, blinking them for a while, then commits the change and frees
 * itself.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1F32-080E1FB6 THUMB, bn6f asm31.s:98327). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_panelConvertUpdate_typed) */
static Next L_battle_panelConvertUpdate(void) {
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
L_080E1F32:;
    /* 080E1F32: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E1F34: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E1F36: add r0, #1 */
    r0 = r0 + 1;
    /* 080E1F38: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E1F3A: ldrb r1, [r5,#oBattleObject_Param3] */
    r1 = LD8(r5 + oBattleObject_Param3);
    /* 080E1F3C: cmp r0, r1 */
    nz = SUBS(r0, r1);
    /* 080E1F3E: bge loc_80E1F7C */
    if (COND_GE) {
        goto L_080E1F7C;
    }
    /* 080E1F40: lsr r0, r0, #3 */
    {
        u32 t = (r0 >> 3);
        c = ((r0 >> 2) & 1);
        r0 = t;
    }
    nz = r0;
    /* 080E1F42: bcs locret_80E1FB4 */
    if (COND_CS) {
        goto L_080E1FB4;
    }
    /* 080E1F44: mov r7, #3 */
    r7 = 3;
L_080E1F46:;
    /* 080E1F46: mov r6, #6 */
    r6 = 6;
L_080E1F48:;
    /* 080E1F48: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080E1F4A: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080E1F4C: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_080E1F54;
    }
    /* 080E1F4E: bne loc_80E1F54 */
    /* 080E1F50: cmp r6, r0 */
    nz = SUBS(r6, r0);
    /* 080E1F52: b loc_80E1F56 */
    goto L_080E1F56;
L_080E1F54:;
    /* 080E1F54: cmp r0, r6 */
    nz = SUBS(r0, r6);
L_080E1F56:;
    /* 080E1F56: ble loc_80E1F72 */
    if (COND_LE) {
        goto L_080E1F72;
    }
    /* 080E1F58: mov r0, r6 */
    r0 = r6;
    /* 080E1F5A: mov r1, r7 */
    r1 = r7;
    /* 080E1F5C: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1F60 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x80E1F60);
        SYNC_CHECK(0x80E1F60, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E1F60);
    }
    /* 080E1F60: ldrb r1, [r0,#oPanelData_Type] */
    r1 = LD8(r0 + oPanelData_Type);
    /* 080E1F62: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E1F72;
    }
    /* 080E1F64: beq loc_80E1F72 */
    /* 080E1F66: ldrb r3, [r0,#oPanelData_Alliance] */
    r3 = LD8(r0 + oPanelData_Alliance);
    /* 080E1F68: mov r0, r6 */
    r0 = r6;
    /* 080E1F6A: mov r1, r7 */
    r1 = r7;
    /* 080E1F6C: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E1F6E: bl object_setPanelTypeBlink */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1F72 | 1u;
        CALL_LEAF(object_setPanelTypeBlink, 0x80E1F72);
        SYNC_CHECK(0x80E1F72, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E1F72);
    }
L_080E1F72:;
    /* 080E1F72: sub r6, #1 */
    {
        u32 a = r6, b = 1;
        r6 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E1F48;
        }
    }
    /* 080E1F74: bge loc_80E1F48 */
    /* 080E1F76: sub r7, #1 */
    r7 = SUBS(r7, 1);
    nz = r7;
    /* 080E1F78: bge loc_80E1F46 */
    if (COND_GE) {
        goto L_080E1F46;
    }
    /* 080E1F7A: b locret_80E1FB4 */
    goto L_080E1FB4;
L_080E1F7C:;
    /* 080E1F7C: mov r7, #3 */
    r7 = 3;
L_080E1F7E:;
    /* 080E1F7E: mov r6, #6 */
    r6 = 6;
L_080E1F80:;
    /* 080E1F80: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080E1F82: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080E1F84: tst r1, r1 */
    if ((r1 & r1) != 0) {
        goto L_080E1F8C;
    }
    /* 080E1F86: bne loc_80E1F8C */
    /* 080E1F88: cmp r6, r0 */
    nz = SUBS(r6, r0);
    /* 080E1F8A: b loc_80E1F8E */
    goto L_080E1F8E;
L_080E1F8C:;
    /* 080E1F8C: cmp r0, r6 */
    nz = SUBS(r0, r6);
L_080E1F8E:;
    /* 080E1F8E: ble loc_80E1FA8 */
    if (COND_LE) {
        goto L_080E1FA8;
    }
    /* 080E1F90: mov r0, r6 */
    r0 = r6;
    /* 080E1F92: mov r1, r7 */
    r1 = r7;
    /* 080E1F94: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1F98 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x80E1F98);
        SYNC_CHECK(0x80E1F98, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E1F98);
    }
    /* 080E1F98: ldrb r1, [r0,#oPanelData_Type] */
    r1 = LD8(r0 + oPanelData_Type);
    /* 080E1F9A: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E1FA8;
    }
    /* 080E1F9C: beq loc_80E1FA8 */
    /* 080E1F9E: mov r0, r6 */
    r0 = r6;
    /* 080E1FA0: mov r1, r7 */
    r1 = r7;
    /* 080E1FA2: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E1FA4: bl object_setPanelType */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R4, R5) LR = (u32)0x80E1FA8 | 1u;
        CALL_LEAF(object_setPanelType, 0x80E1FA8);
        SYNC_CHECK(0x80E1FA8, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E1FA8);
    }
L_080E1FA8:;
    /* 080E1FA8: sub r6, #1 */
    {
        u32 a = r6, b = 1;
        r6 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E1F80;
        }
    }
    /* 080E1FAA: bge loc_80E1F80 */
    /* 080E1FAC: sub r7, #1 */
    {
        u32 a = r7, b = 1;
        r7 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E1F7E;
        }
    }
    /* 080E1FAE: bge loc_80E1F7E */
    /* 080E1FB0: bl object_freeMemory */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1FB4 | 1u;
        CALL_LEAF(object_freeMemory, 0x80E1FB4);
        SYNC_CHECK(0x80E1FB4, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E1FB4);
    }
L_080E1FB4:;
    /* 080E1FB4: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_panelConvertUpdate_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_panelConvertUpdate);
    LR = return_address;
    return R0;
}

/*
 * battle_panelConvertUpdate(r5 = battle_object) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4
 * r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next battle_panelConvertUpdate(void) {
    R0 = battle_panelConvertUpdate_typed(R5);
    return DONE;
}

/* ── object_blinkPanelsThenSet ── */
/*
 * object_blinkPanelsThenSet: Battle object that blinks a set of panels as a warning for Param3 frames, then
 * permanently converts them to panel type Param1 and frees itself.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E1FB6-080E2068 THUMB, bn6f asm31.s:98408). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_blinkPanelsThenSet_typed) */
static Next L_object_blinkPanelsThenSet(void) {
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
L_080E1FB6:;
    /* 080E1FB6: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E1FB8: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E1FBA: add r0, #1 */
    r0 = r0 + 1;
    /* 080E1FBC: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E1FBE: ldrb r1, [r5,#oBattleObject_Param3] */
    r1 = LD8(r5 + oBattleObject_Param3);
    /* 080E1FC0: cmp r0, r1 */
    nz = SUBS(r0, r1);
    /* 080E1FC2: bge loc_80E2010 */
    if (COND_GE) {
        goto L_080E2010;
    }
    /* 080E1FC4: lsr r0, r0, #3 */
    {
        u32 t = (r0 >> 3);
        c = ((r0 >> 2) & 1);
        r0 = t;
    }
    nz = r0;
    /* 080E1FC6: bcs locret_80E2058 */
    if (COND_CS) {
        goto L_080E2058;
    }
    /* 080E1FC8: mov r6, #6 */
    r6 = 6;
L_080E1FCA:;
    /* 080E1FCA: mov r0, r6 */
    r0 = r6;
    /* 080E1FCC: mov r1, #2 */
    r1 = 2;
    /* 080E1FCE: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1FD2 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x80E1FD2);
        SYNC_CHECK(0x80E1FD2, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E1FD2);
    }
    /* 080E1FD2: ldrb r1, [r0,#oPanelData_Type] */
    r1 = LD8(r0 + oPanelData_Type);
    /* 080E1FD4: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E1FE4;
    }
    /* 080E1FD6: beq loc_80E1FE4 */
    /* 080E1FD8: ldrb r3, [r0,#oPanelData_Alliance] */
    r3 = LD8(r0 + oPanelData_Alliance);
    /* 080E1FDA: mov r0, r6 */
    r0 = r6;
    /* 080E1FDC: mov r1, #2 */
    r1 = 2;
    /* 080E1FDE: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E1FE0: bl object_setPanelTypeBlink */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1FE4 | 1u;
        CALL_LEAF(object_setPanelTypeBlink, 0x80E1FE4);
        SYNC_CHECK(0x80E1FE4, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80E1FE4);
    }
L_080E1FE4:;
    /* 080E1FE4: sub r6, #1 */
    {
        u32 a = r6, b = 1;
        r6 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E1FCA;
        }
    }
    /* 080E1FE6: bge loc_80E1FCA */
    /* 080E1FE8: mov r6, #0 */
    r6 = 0;
    /* 080E1FEA: ldr r7, off_80E205C // =byte_80E2060 */
    r7 = A_byte_80E2060;
L_080E1FEC:;
    /* 080E1FEC: ldrb r0, [r7] */
    r0 = LD8(r7);
    /* 080E1FEE: ldrb r1, [r7,#0x1] // (byte_80E2061 - 0x80e2060) */
    r1 = LD8(r7 + (A_byte_80E2061 - 0x80E2060));
    /* 080E1FF0: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E1FF4 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x80E1FF4);
        SYNC_CHECK(0x80E1FF4, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E1FF4);
    }
    /* 080E1FF4: ldrb r1, [r0,#oPanelData_Type] */
    r1 = LD8(r0 + oPanelData_Type);
    /* 080E1FF6: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E2006;
    }
    /* 080E1FF8: beq loc_80E2006 */
    /* 080E1FFA: ldrb r3, [r0,#oPanelData_Alliance] */
    r3 = LD8(r0 + oPanelData_Alliance);
    /* 080E1FFC: ldrb r0, [r7] */
    r0 = LD8(r7);
    /* 080E1FFE: ldrb r1, [r7,#1] */
    r1 = LD8(r7 + 1);
    /* 080E2000: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E2002: bl object_setPanelTypeBlink */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E2006 | 1u;
        CALL_LEAF(object_setPanelTypeBlink, 0x80E2006);
        SYNC_CHECK(0x80E2006, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E2006);
    }
L_080E2006:;
    /* 080E2006: add r7, #2 */
    r7 = r7 + 2;
    /* 080E2008: add r6, #1 */
    r6 = r6 + 1;
    /* 080E200A: cmp r6, #4 */
    nz = SUBS(r6, 4);
    /* 080E200C: blt loc_80E1FEC */
    if (COND_LT) {
        goto L_080E1FEC;
    }
    /* 080E200E: b locret_80E2058 */
    goto L_080E2058;
L_080E2010:;
    /* 080E2010: mov r6, #6 */
    r6 = 6;
L_080E2012:;
    /* 080E2012: mov r0, r6 */
    r0 = r6;
    /* 080E2014: mov r1, #2 */
    r1 = 2;
    /* 080E2016: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E201A | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x80E201A);
        SYNC_CHECK(0x80E201A, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E201A);
    }
    /* 080E201A: ldrb r1, [r0,#oPanelData_Type] */
    r1 = LD8(r0 + oPanelData_Type);
    /* 080E201C: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E202A;
    }
    /* 080E201E: beq loc_80E202A */
    /* 080E2020: mov r0, r6 */
    r0 = r6;
    /* 080E2022: mov r1, #2 */
    r1 = 2;
    /* 080E2024: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E2026: bl object_setPanelType */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R6 = r6;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80E202A | 1u;
        CALL_LEAF(object_setPanelType, 0x80E202A);
        SYNC_CHECK(0x80E202A, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80E202A);
    }
L_080E202A:;
    /* 080E202A: sub r6, #1 */
    {
        u32 a = r6, b = 1;
        r6 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_080E2012;
        }
    }
    /* 080E202C: bge loc_80E2012 */
    /* 080E202E: mov r6, #0 */
    r6 = 0;
    /* 080E2030: ldr r7, off_80E205C // =byte_80E2060 */
    r7 = A_byte_80E2060;
L_080E2032:;
    /* 080E2032: ldrb r0, [r7] */
    r0 = LD8(r7);
    /* 080E2034: ldrb r1, [r7,#0x1] // (byte_80E2061 - 0x80e2060) */
    r1 = LD8(r7 + (A_byte_80E2061 - 0x80E2060));
    /* 080E2036: bl object_getPanelDataOffset */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E203A | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x80E203A);
        SYNC_CHECK(0x80E203A, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E203A);
    }
    /* 080E203A: ldrb r1, [r0,#oPanelData_Type] */
    r1 = LD8(r0 + oPanelData_Type);
    /* 080E203C: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E204C;
    }
    /* 080E203E: beq loc_80E204C */
    /* 080E2040: ldrb r3, [r0,#oPanelData_Alliance] */
    r3 = LD8(r0 + oPanelData_Alliance);
    /* 080E2042: ldrb r0, [r7] */
    r0 = LD8(r7);
    /* 080E2044: ldrb r1, [r7,#1] */
    r1 = LD8(r7 + 1);
    /* 080E2046: ldrb r2, [r5,#oBattleObject_Param1] */
    r2 = LD8(r5 + oBattleObject_Param1);
    /* 080E2048: bl object_setPanelType */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R4, R5) LR = (u32)0x80E204C | 1u;
        CALL_LEAF(object_setPanelType, 0x80E204C);
        SYNC_CHECK(0x80E204C, R4, R5);
        lr = LR;
        RET_ASSERT(0x80E204C);
    }
L_080E204C:;
    /* 080E204C: add r7, #2 */
    r7 = r7 + 2;
    /* 080E204E: add r6, #1 */
    r6 = r6 + 1;
    /* 080E2050: cmp r6, #4 */
    if ((s32)r6 < (s32)4) {
        goto L_080E2032;
    }
    /* 080E2052: blt loc_80E2032 */
    /* 080E2054: bl object_freeMemory */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80E2058 | 1u;
        CALL_LEAF(object_freeMemory, 0x80E2058);
        SYNC_CHECK(0x80E2058, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E2058);
    }
L_080E2058:;
    /* 080E2058: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_blinkPanelsThenSet_typed(u32 battle_object_param1, u32 a7) {
    R5 = battle_object_param1;
    R7 = a7;
    u32 return_address = LR;
    run(L_object_blinkPanelsThenSet);
    LR = return_address;
    return R0;
}

/*
 * object_blinkPanelsThenSet(r5 = battle_object_param1, r7 = a7) -> r0. The other results its contract lists (nz
 * c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next object_blinkPanelsThenSet(void) {
    R0 = object_blinkPanelsThenSet_typed(R5, R7);
    return DONE;
}

/* ── battle_spawnType4Obj16AtPanel_80E2068 ── */
/*
 * battle_spawnType4Obj16AtPanel_80E2068: Proposed name: battleObject_spawnEffectFromParent_80E2068. Spawns a type 0x16 effect object and
 * copies two parameter bytes from the caller's data plus one byte from the parent's field at offset 0x16 into
 * it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E2068-080E2080
 * THUMB, bn6f asm31.s:98504). Contract: inputs r0 r1 r2 r3 r4 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E2068_typed) */
static Next L_battle_spawnType4Obj16AtPanel_80E2068(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R5 = r5;                                                                                                       \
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
    /* 080E2068: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E206A: push {r0,r1,r5} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r5);
    }
    /* 080E206C: mov r0, #0x16 */
    r0 = 0x16;
    /* 080E206E: bl object_spawnType4 */
    {
        R0 = r0;
        LR = (u32)0x80E2072 | 1u;
        CALL_LEAF(object_spawnType4, 0x80E2072);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E2072);
    }
    /* 080E2072: mov r0, r5 */
    r0 = r5;
    /* 080E2074: pop {r1,r2,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r5 = LD32(a + 8);
        SP = a + 12;
    }
    /* 080E2076: strb r1, [r0,#0x12] */
    ST8(r0 + 0x12, r1);
    /* 080E2078: strb r2, [r0,#0x13] */
    ST8(r0 + 0x13, r2);
    /* 080E207A: ldrb r1, [r5,#0x16] */
    r1 = LD8(r5 + 0x16);
    /* 080E207C: strb r1, [r0,#0x16] */
    ST8(r0 + 0x16, r1);
    /* 080E207E: pop {pc} */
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
 * r2, r3, r4, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80E2068_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_spawnType4Obj16AtPanel_80E2068);
    LR = return_address;
}

/*
 * battle_spawnType4Obj16AtPanel_80E2068(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnType4Obj16AtPanel_80E2068(void) {
    sub_80E2068_typed(R0, R1, R2, R3, R4, R5);
    return DONE;
}

/* ── t4_0x19_80E2080 ── */
/* the handlers of off_80E20A4 (typed functions, called directly) */
u32 init_lobbed_projectile(BattleObject *obj);
void battle_drift_update(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* the sprite updates */
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

enum {
    /* Selectors of the state handler table (byte offsets of its pointers). */

    /* Param2 value of a projectile whose sprite is animated with the timestop update. */
    LOBBED_PROJECTILE_TIMESTOP = 2,
};

/* Type-4 object 0x19 (lobbed projectile): run the current state's handler
 * (init, drift, free), then advance its sprite. */
static void update_lobbed_projectile(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_lobbed_projectile(object);
        break;
    case CUR_STATE_UPDATE:
        battle_drift_update(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }

    u32 param2 = object->Param2;
    if (param2 == LOBBED_PROJECTILE_TIMESTOP) {
        update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
    } else {
        /* carry and overflow are those of comparing Param2 with the timestop value */
        step_paused_sprite(object);
    }
}

Next t4_0x19_80E2080(void) {
    u32 object = R5;
    update_lobbed_projectile(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_initLobbedProjectile ── */
void set_coordinates_from_panels(BattleObject *battleObject);
PositiveRngResult step_positive_rng(void);
FrontDirection front_direction_of(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    /* Length of a full flight; not a phase wait, so the shared fifteen-frame-wait name does not apply. */
    FLIGHT_FRAMES = 15,

    /* Arguments of sprite_load for the projectile's art. */
    PROJECTILE_SPRITE_LOAD_FLAGS = 0x80,
    PROJECTILE_SPRITE_CATEGORY = 0x10,
    PROJECTILE_SPRITE_INDEX = 0x10,

    PROJECTILE_ANIMATION = 0,
    PROJECTILE_PALETTE = 0
};

#define LAUNCH_SETBACK_X  0x140000u       /* start distance behind the spawn panel position */
#define LAUNCH_HEIGHT_Z   0x800000u       /* height at the start of a full flight */
#define FLIGHT_SPEED_X    (0x15555u << 1) /* per frame, toward the facing direction */
#define FLIGHT_VELOCITY_Z 0xFFF77778u     /* per frame, negative as a signed value */

/* Set up a lobbed projectile: random landing spread, arc velocity, sprite and timers.
 * Returns CUR_STATE_UPDATE (the original leaves it as its result and sets N/Z from it). */
u32 init_lobbed_projectile(BattleObject *obj) {
    set_coordinates_from_panels(obj);

    /* Random spread: the flight starts 0..14 frames into the arc. */
    u32 randomValue = step_positive_rng().value;
    u32 skippedFrames = bios_divide(randomValue, FLIGHT_FRAMES).remainder;

    /* Horizontal position: push back along the facing direction, then advance by the skipped frames. */
    u32 facing = front_direction_of(obj).facing_multiplier;
    u32 backward = 0u - facing;
    u32 x = obj->XCoord;
    x += backward * LAUNCH_SETBACK_X;
    x -= FLIGHT_SPEED_X * backward * skippedFrames;
    obj->XCoord = x;

    /* Height and flight timers. */
    obj->ZCoord = LAUNCH_HEIGHT_Z + FLIGHT_VELOCITY_Z * skippedFrames;
    obj->Timer = FLIGHT_FRAMES - skippedFrames;
    obj->Timer2 = obj->Param1;

    /* Velocities: horizontal follows facing, vertical is fixed. */
    facing = front_direction_of(obj).facing_multiplier;
    obj->XVelocity = facing * FLIGHT_SPEED_X;
    obj->ZVelocity = FLIGHT_VELOCITY_Z;

    /* Sprite setup: load art, no shadow, make visible, set animation, palette and flip. */
    load_object_sprite_sprite_load(PROJECTILE_SPRITE_LOAD_FLAGS, PROJECTILE_SPRITE_CATEGORY, PROJECTILE_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = PROJECTILE_ANIMATION;
    obj->CurAnimCopy = PROJECTILE_ANIMATION;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, PROJECTILE_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(PROJECTILE_PALETTE, (ObjectHeader *)obj);

    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return CUR_STATE_UPDATE;
}

/* object_initLobbedProjectile: r5 = object -> r0 = CUR_STATE_UPDATE, flags N/Z from r0 */
Next object_initLobbedProjectile(void) {
    R0 = init_lobbed_projectile(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_driftUpdate ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* battle_driftUpdate (080E213C): per-frame update of a drifting object.
 *
 * Ends the drift (releases the object) when the battle is over or the owner's action
 * no longer matches the one the object expects. Otherwise, unless time is stopped, it
 * counts down the lifetime timer and moves the object by its velocity. When the hop
 * timer runs out, it snaps the object to the panel grid, steps it one panel back along
 * its facing, and gives it a new Z hop.
 */

enum {
    DRIFT_PARAM_UNTETHERED = 2,    /* Param2: skip the owner-action and time-stop checks */
    DRIFT_HOP_Z = 0x800000,        /* Z position set at the start of each hop */
    DRIFT_PANEL_STEP_X = 0x140000, /* X distance of one panel */
    DRIFT_HOP_FRAMES = 15          /* hop timer reload */
};

void battle_drift_update(BattleObject *object) {
    if (check_battle_over().result != 0) {
        release_battle_object_memory(object);
        return;
    }

    if (object->Param2 != DRIFT_PARAM_UNTETHERED) {
        BattleObject *owner = object->RelatedObject1Ptr;
        u32 ownerAction = owner->CurAction;
        u32 expectedAction = dword_80E21A8[object->Param2];

        if (ownerAction != expectedAction) {
            release_battle_object_memory(object);
            return;
        }

        /* Time stop freezes the drift without releasing the object. */
        if (battle_time_stop_flag() != 0) {
            return;
        }
    }

    /* Count down the drift lifetime. Expiry releases the object. */
    u16 lifetimeBefore = object->Timer2;
    object->Timer2 = lifetimeBefore - 1;
    if (lifetimeBefore <= 1) {
        release_battle_object_memory(object);
        return;
    }

    object->XCoord += object->XVelocity;
    object->ZCoord += object->ZVelocity;

    /* Count down the hop timer. While it is still positive, keep drifting. */
    u16 hopBefore = object->Timer;
    object->Timer = hopBefore - 1;
    if (hopBefore > 1) {
        return;
    }

    /* Hop finished: snap to the panel grid, step one panel back, and hop again. */
    set_coordinates_from_panels(object);
    u32 facing = front_direction_of(object).facing_multiplier;
    object->XCoord -= facing * DRIFT_PANEL_STEP_X;
    object->ZCoord = DRIFT_HOP_Z;
    object->Timer = DRIFT_HOP_FRAMES;
}

/* Thin adapter: the object is passed in r5. */
Next battle_driftUpdate(void) {
    battle_drift_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Obj19AtPanel_80E21AC ── */
/* Spawn object kind 0x19 at a panel and link it to the spawner's related object. */
#define OBJECT_SPAWN_KIND_PANEL 0x19

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

void spawn_panel_object_sub_80E21AC(u32 panelX, u32 panelY, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4,
                                    Rec_spawn_panel_object_sub_80E21AC_sourceObj *sourceObj, BattleObject *related) {
    BattleObject *newObj = spawn_type4(OBJECT_SPAWN_KIND_PANEL, panelY, spawnArg2, spawnArg3, spawnArg4).object;

    /* Nothing to set up when no object could be spawned. */
    if (newObj == NULL) {
        return;
    }

    newObj->PanelX = panelX;
    newObj->PanelY = panelY;
    newObj->RelatedObject1Ptr = related;

    /* Copy the source object's alliance/direction flags into the new object. */
    newObj->AllianceAndDirectionFlip = sourceObj->AllianceAndDirectionFlip;
}

/* battle_spawnType4Obj19AtPanel_80E21AC(r0 = panelX, r1 = panelY, r2..r4 = spawn args, r5 = source object, r7 = related object) */
Next battle_spawnType4Obj19AtPanel_80E21AC(void) {
    u32 sourceObj = R5;

    spawn_panel_object_sub_80E21AC(R0, R1, R2, R3, R4, G(Rec_spawn_panel_object_sub_80E21AC_sourceObj, sourceObj),
                                   G(BattleObject, R7));

    R5 = sourceObj;
    RETURN_TO_CALLER();
}

/* ── t4_0x1a_80E21D8 ── */
void reset_timers_to_update_state(BattleObject *object);
u32 update_timed_emitter(BattleObject *obj, u32 r2);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Per-frame update of a battle object of type 0x1A: run the handler for its current state
 * (reset timers and enter update, update the periodic spawner, or free the object).
 * emitterInput is handed on to the spawner. Returns the object address the handler leaves
 * behind: the spawner supplies its own, the other states keep objectAddress. */
static u32 update_object_by_state(BattleObject *object, u32 emitterInput, u32 objectAddress) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        reset_timers_to_update_state(object);
        break;
    case CUR_STATE_UPDATE:
        return update_timed_emitter(object, emitterInput);
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
    return objectAddress;
}

/* t4_0x1a_80E21D8(r5 = battle object, r2 = spawner input) -> r5 */
Next t4_0x1a_80E21D8(void) {
    R5 = update_object_by_state(G(BattleObject, R5), R2, R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectResetTimersToUpdateState ── */
/* Reset a battle object's timers and put it into the update state:
 * Timer = 1, Timer2 = Param2. The word store also clears the action,
 * phase and phase-initialized bytes. */
void reset_timers_to_update_state(BattleObject *object) {
    object->Timer = 1;
    object->Timer2 = object->Param2;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_objectResetTimersToUpdateState(r5 = battle object) */
Next battle_objectResetTimersToUpdateState(void) {
    reset_timers_to_update_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPeriodicSpawnOrFree_80E2208 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
typedef struct {
    u32 result;
    u32 battleState;
} call_battle_isBattleOver_result_sub_80E2208;
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline call_battle_isBattleOver_result_sub_80E2208 call_battle_isBattleOver_sub_80E2208(void) {
    BattleOverResult result = check_battle_over();
    return (call_battle_isBattleOver_result_sub_80E2208){result.result, (u32)(uintptr_t)result.battleState};
}

u32 battle_time_stop_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isTimeStop_result_sub_80E2208;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_sub_80E2208 call_battle_isTimeStop_sub_80E2208(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_sub_80E2208){4, result == 0};
}

void spawn_type4_for_parent_sub_80E2388(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
/* generated wrapper: battleObject_spawnType1BChild_80E2388 calls its typed function spawn_type4_for_parent_sub_80E2388 directly (C values, no guest registers) */
static inline BattleObject *call_sub_80E2388(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    spawn_type4_for_parent_sub_80E2388(x, y, z, params, parent);
    return parent;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline u32 call_object_freeMemory_sub_80E2208(BattleObject *obj) {
    release_battle_object_memory(obj);
    return (u32)(uintptr_t)obj;
}

enum {
    PARENT_ACTION_ACTIVE = 0xC, /* CurAction the related object must stay in for this object to keep running */
    SPAWN_INTERVAL = 0xA        /* frames loaded into the interval timer after each spawn */
};

/* Timed emitter object tied to a related object. While that object stays in its
 * action and the lifetime (Timer2) lasts, spawns a type-4 child each time the interval
 * (Timer) runs out. Otherwise frees itself. Does nothing during time stop.
 * spawn_y is only passed through to the spawn. Returns the address of the object
 * as the callees leave it. */
u32 update_timed_emitter(BattleObject *obj, u32 spawn_y) {
    call_battle_isBattleOver_result_sub_80E2208 battle = call_battle_isBattleOver_sub_80E2208();
    if (battle.result != 0) {
        return call_object_freeMemory_sub_80E2208(obj);
    }

    BattleObject *parent = obj->RelatedObject1Ptr;
    if (parent->CurAction != PARENT_ACTION_ACTIVE) {
        return call_object_freeMemory_sub_80E2208(obj);
    }

    call_battle_isTimeStop_result_sub_80E2208 time_stop = call_battle_isTimeStop_sub_80E2208();
    if (!time_stop.z) {
        return (uintptr_t)obj;
    }

    /* lifetime countdown */
    s32 lifetime = obj->Timer2 - 1;
    obj->Timer2 = lifetime;
    if (lifetime <= 0) {
        return call_object_freeMemory_sub_80E2208(obj);
    }

    /* interval countdown */
    s32 delay = obj->Timer - 1;
    obj->Timer = delay;
    if (delay >= 0) {
        return (uintptr_t)obj;
    }

    u32 param = obj->Param1;
    obj = call_sub_80E2388(time_stop.value, spawn_y, battle.battleState, param, obj);
    obj->Timer = SPAWN_INTERVAL;
    return (uintptr_t)obj;
}

/* battleObject_tickPeriodicSpawnOrFree_80E2208(r2, r5 = battle object) -> r5 */
Next battleObject_tickPeriodicSpawnOrFree_80E2208(void) {
    u32 saved_r4 = R4; /* the call to battleObject_spawnType1BChild_80E2388 uses r4; the caller's value is kept */
    R5 = update_timed_emitter(G(BattleObject, R5), R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedType1A_80E2244 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Type-4 object index spawned by this function */
#define SPAWNED_OBJECT_INDEX 0x1A

/* Spawn a type-4 object at (x, y, z) belonging to `parent`: it remembers its
 * parent and takes on the parent's alliance and facing direction.
 * Does nothing more if no object slot is free. Returns `parent`, which the
 * caller keeps as its current object. */
u32 spawn_child_effect(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    BattleObject *child = spawn_type4(SPAWNED_OBJECT_INDEX, x, y, z, params).object;

    if (child != NULL) {
        child->RelatedObject1Ptr = parent;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    }
    return (uintptr_t)parent;
}

/* battleObject_spawnLinkedType1A_80E2244(r1 = x, r2 = y, r3 = z, r4 = params, r5 = parent object) */
Next battleObject_spawnLinkedType1A_80E2244(void) {
    R5 = spawn_child_effect(R1, R2, R3, R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t4_0x1b_80E225C ── */
/* the handlers of off_80E2274 (typed functions, called directly) */
void init_sweep_obstacle(BattleObject *obj);
void tick_move_lifetime(BattleObject *object, BattleObject *object_addr);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t4_0x1b_80E225C(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Selectors of off_80E2274 (a byte offset; the ROM words, in order: 0x080e2281, 0x080e2359, 0x08003459). */
/* Per-frame update of the object: run the handler for its current state
 * (init sweep obstacle / tick movement lifetime / free), then update its sprite.
 * Returns the object address as the sprite update leaves it. */
static u32 update_sweep_obstacle(BattleObject *obj, BattleObject *object_addr) {
    /* CurState is a byte offset into the table of handler pointers */
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_sweep_obstacle(obj);
        break;
    case CUR_STATE_UPDATE:
        tick_move_lifetime(obj, object_addr);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7928b500) */
        break;
    }
    return call_object_updateSpritePaused_t4_0x1b_80E225C(obj);
}

/* t4_0x1b_80E225C(r5 = battle object) -> r5 */
Next t4_0x1b_80E225C(void) {
    R5 = update_sweep_obstacle(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initSweepObstacle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initSweepObstacle(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

PositiveRngResult step_positive_rng(void);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    /* Param1 values 0-1 sweep horizontally and get a random Y offset;
     * 2 and up sweep vertically and get a random X offset. */
    FIRST_X_OFFSET_VARIANT = 2,

    START_HEIGHT = 0x28,
    Y_OFFSET_RANGE = 0x48,
    X_OFFSET_RANGE = 0xF0,

    SPEED_MINIMUM = 4 << 16,
    SPEED_RANDOM_MASK = 0x3FFFF,

    HORIZONTAL_SWEEP_FRAMES = 0x46,
    VERTICAL_SWEEP_FRAMES = 0x1E,

    SWEEPER_SPRITE_LOAD_FLAGS = 0x80,
    SWEEPER_SPRITE_CATEGORY = 8,
    SWEEPER_SPRITE_INDEX = 0xC,

    HORIZONTAL_SWEEP_ANIM = 0xF,
    VERTICAL_SWEEP_ANIM = 0x10
};

/* Set up a sweeping obstacle: pick its start position, velocity, lifetime and sprite
 * from its variant (Param1), then move it to the update state. */
void init_sweep_obstacle(BattleObject *obj) {
    /* Starting panel for this variant (X, Y byte pairs). */
    const Rec_byte_80E233C *start_panel = &byte_80E233C[obj->Param1];
    u32 panel_x = start_panel->unk_00;
    u32 panel_y = start_panel->unk_01;
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    call_object_setCoordinatesFromPanels_battle_initSweepObstacle(obj);
    obj->Z16 = START_HEIGHT;

    /* Randomly shift the start position along one axis. */
    u32 random = step_positive_rng().value;
    if (obj->Param1 < FIRST_X_OFFSET_VARIANT) {
        obj->Y16 += bios_divide(random, Y_OFFSET_RANGE).remainder;
    } else {
        obj->X16 += bios_divide(random, X_OFFSET_RANGE).remainder;
    }
    update_object_panels(obj);

    /* Random speed, applied along the variant's direction (signed X, Y byte pairs). */
    u32 speed = SPEED_MINIMUM + (step_positive_rng().value & SPEED_RANDOM_MASK);
    const Rec_byte_80E2348 *direction = &byte_80E2348[obj->Param1];
    s32 direction_x = direction->unk_00;
    s32 direction_y = direction->unk_01;
    obj->XVelocity = direction_x * speed;
    obj->YVelocity = direction_y * speed;

    u32 lifetime = obj->Param1 < FIRST_X_OFFSET_VARIANT ? HORIZONTAL_SWEEP_FRAMES : VERTICAL_SWEEP_FRAMES;
    obj->Timer = lifetime;

    /* Load the sprite, without a shadow. */
    load_object_sprite_sprite_load(SWEEPER_SPRITE_LOAD_FLAGS, SWEEPER_SPRITE_CATEGORY, SWEEPER_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    u32 anim = obj->Param1 < FIRST_X_OFFSET_VARIANT ? HORIZONTAL_SWEEP_ANIM : VERTICAL_SWEEP_ANIM;
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, anim);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(dword_80E2354[obj->Param1], (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initSweepObstacle(r5 = battle object) */
Next battle_initSweepObstacle(void) {
    init_sweep_obstacle(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_tickMoveLifetime ── */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_object_tickMoveLifetime(void) {
    return check_battle_over().result;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_object_tickMoveLifetime(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_tickMoveLifetime(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Freeze movement and lifetime during time stop. */
void tick_move_lifetime(BattleObject *object, BattleObject *object_addr) {
    if (call_battle_isBattleOver_object_tickMoveLifetime() != 0) {
        call_object_freeMemory_object_tickMoveLifetime(object_addr);
        return;
    }

    if (!call_battle_isTimeStop_object_tickMoveLifetime()) {
        return;
    }

    s32 time_left = object->Timer - 1;
    object->Timer = time_left;
    if (time_left <= 0) {
        call_object_freeMemory_object_tickMoveLifetime(object_addr);
        return;
    }

    /* Each fixed-point coordinate spans a full word starting at its u16 field. */
    u32 position;
    __builtin_memcpy(&position, &object->X, sizeof(position));
    position += object->XVelocity;
    __builtin_memcpy(&object->X, &position, sizeof(position));

    __builtin_memcpy(&position, &object->YFraction, sizeof(position));
    position += object->YVelocity;
    __builtin_memcpy(&object->YFraction, &position, sizeof(position));
}

/* object_tickMoveLifetime(r5 = battle object) */
Next object_tickMoveLifetime(void) {
    tick_move_lifetime(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType1BChild_80E2388 ── */
/* Type-4 object spawned by this routine */
enum { SPAWNED_TYPE4_ID = 0x1B };

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn type-4 object 0x1B at (x, y, z) with the given params, and give it the
 * parent's alliance and facing direction. Nothing is copied if the spawn fails. */
void spawn_type4_for_parent_sub_80E2388(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type4(SPAWNED_TYPE4_ID, x, y, z, params);

    if (spawned.object != 0) {
        BattleObject *child = spawned.object;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    }
}

/* battleObject_spawnType1BChild_80E2388(r1 = x, r2 = y, r3 = z, r4 = spawn params, r5 = parent object) -> r5 */
Next battleObject_spawnType1BChild_80E2388(void) {
    u32 parent_addr = R5;
    spawn_type4_for_parent_sub_80E2388(R1, R2, R3, R4, G(BattleObject, parent_addr));
    R5 = parent_addr;
    RETURN_TO_CALLER();
}
