/*
 * battle/objects/elecman_attacks.c
 * Attack objects of ElecMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x19_80C71A4 ── */
void init_panel_object_sub_80C71C4(BattleObject *obj);
u32 update_battle_object_sub_80C7250(BattleObject *obj, u32 attacker, u32 action_ctx_b, u32 action_ctx_c,
                                     u32 action_ctx_d);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Entries of the state handler table; CurState is a byte offset into it */
enum { STATE_INIT_t3_0x19_80C71A4 = 0, STATE_UPDATE_t3_0x19_80C71A4 = 1, STATE_DESTROY_t3_0x19_80C71A4 = 2 };

/* Per-frame update of battle object type 3, index 0x19: run the handler for its
 * current state (init, main, then generic destroy).
 * Returns the value the handler leaves as the current object; init keeps the
 * one passed in. */
static u32 update_t3_object_0x19(BattleObject *object, u32 current_object, u32 attacker, u32 action_ctx_b,
                                 u32 action_ctx_c, u32 action_ctx_d) {
    /* the handler table holds one pointer per entry; offsets inside an entry select that entry */
    switch (object->CurState / sizeof(u32)) {
    case STATE_INIT_t3_0x19_80C71A4:
        init_panel_object_sub_80C71C4(object);
        break;
    case STATE_UPDATE_t3_0x19_80C71A4:
        current_object = update_battle_object_sub_80C7250(object, attacker, action_ctx_b, action_ctx_c, action_ctx_d);
        break;
    case STATE_DESTROY_t3_0x19_80C71A4:
        current_object = release_battle_object_object_genericDestroy(object);
        break;
    default:
        break; /* past the handler table: not a valid state */
    }
    return current_object;
}

/* t3_0x19_80C71A4(r5 = battle object) -> r5; the other outputs are whatever the handler leaves */
Next t3_0x19_80C71A4(void) {
    u32 saved_r7 = R7;
    R5 = update_t3_object_0x19(G(BattleObject, R5), R5, R4, R9, R11, R12);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelObject_80C71C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80C71C4(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_sub_80C71C4(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_sub_80C71C4(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_80C71C4(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80C71C4(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sub_80C71C4(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80C71C4(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80C71C4(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80C71C4(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_sub_80C71C4(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
typedef struct {
    u32 value;
    bool z;
    bool n;
} call_object_freeMemory_result_sub_80C71C4;
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline call_object_freeMemory_result_sub_80C71C4 call_object_freeMemory_sub_80C71C4(BattleObject *obj) {
    UnscalableResult result = release_battle_object_memory(obj);
    return (call_object_freeMemory_result_sub_80C71C4){result.value, (u32)result.flags_a + (u32)result.flags_b == 0,
                                                       (s32)((u32)result.flags_a + (u32)result.flags_b) < 0};
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_sub_80C71C4(CollisionData *r0, u32 table_self, u32 table_target,
                                                             u32 hit_modifier, BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 present_collision_data(BattleObject *battle_object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80C71C4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_80C71C4(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

enum {
    PANEL_OBJECT_SPRITE_LOAD_FLAGS_battleObject_initPanelObject_80C71C4 = 0x80,
    PANEL_OBJECT_SPRITE_CATEGORY_battleObject_initPanelObject_80C71C4 = 0x10,
    PANEL_OBJECT_SPRITE_INDEX_battleObject_initPanelObject_80C71C4 = 0x13,
    PANEL_OBJECT_SELF_COLLISION_TYPE = 0x13,
    PANEL_OBJECT_TARGET_COLLISION_TYPE = 0x14,
    PANEL_OBJECT_HIT_MODIFIER = 3,
    PANEL_OBJECT_APPEAR_SOUND = 0x94
};

/* First-state init of a battle object that sits on a panel: load its sprite, set its HP
 * from its variant (Param1) and give it collision. The object is freed if no collision
 * data is available. The second argument is not used. */
void init_panel_object_sub_80C71C4(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_sub_80C71C4(obj);
    obj->Z16 = 0;

    /* sprite */
    call_sprite_load_sub_80C71C4(PANEL_OBJECT_SPRITE_LOAD_FLAGS_battleObject_initPanelObject_80C71C4,
                                 PANEL_OBJECT_SPRITE_CATEGORY_battleObject_initPanelObject_80C71C4,
                                 PANEL_OBJECT_SPRITE_INDEX_battleObject_initPanelObject_80C71C4, (ObjectHeader *)obj);
    call_sprite_hasShadow_sub_80C71C4((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    u32 panel_x = obj->FuturePanelX;
    u32 panel_y = obj->FuturePanelY;
    call_object_removePanelReserve_sub_80C71C4(panel_x, panel_y, (uintptr_t)obj);

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_sub_80C71C4(0, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_sub_80C71C4((ObjectHeader *)obj);
    call_sprite_setPalette_sub_80C71C4(0, (ObjectHeader *)obj);
    u32 flip = call_object_getFlip_sub_80C71C4(obj);
    call_sprite_setFlip_sub_80C71C4(flip, (uintptr_t)obj);

    /* starting HP: one 2-byte table entry per variant, only the low byte is read */
    u32 variant = obj->Param1;
    u32 hp = byte_80C7248[(variant << 1)];
    obj->HP = hp;
    obj->MaxHP = hp;

    CollisionData *collision = call_object_createCollisionData_sub_80C71C4(obj);
    if (collision == 0) {
        call_object_freeMemory_sub_80C71C4(obj);
        return;
    }

    call_object_setupCollisionData_sub_80C71C4(collision, PANEL_OBJECT_SELF_COLLISION_TYPE,
                                               PANEL_OBJECT_TARGET_COLLISION_TYPE, PANEL_OBJECT_HIT_MODIFIER, obj);
    present_collision_data(obj);
    /* the original passes a leftover value as the sound's second argument */
    call_PlaySoundEffect_sub_80C71C4(PANEL_OBJECT_APPEAR_SOUND, 0);
    call_object_setFlag1_sub_80C71C4(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* advance to the update state (also resets action and phase) */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initPanelObject_80C71C4(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_panel_object_sub_80C71C4(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateType3Id19_80C7250 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_sub_80C7250(void) {
    return check_battle_over().result;
}

SpritePaletteInfo clear_final_palette(ObjectHeader *header);
/* generated wrapper: sprite_clearFinalPalette calls its typed function clear_final_palette directly (C values, no guest registers) */
static inline void call_sprite_clearFinalPalette_sub_80C7250(ObjectHeader *header) {
    clear_final_palette(header);
}

void object_applyCollisionHit(u32 savedR4, BattleObject *obj);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
u32 present_collision_data(BattleObject *battle_object);

/* Typed callee: steps the sprite of a battle object whose logic is paused (time-stop immune),
 * syncing its animation to the current selection and advancing one frame. */
void update_paused_object_sprite(BattleObject *obj_addr);

/* Per-frame update of a battle object: once the battle is over (or when the phase flag reads 1),
 * force it into action 2; then handle hits, run the current action's handler, and present the
 * collision data and sprite. Returns the object's address. */
u32 update_battle_object_sub_80C7250(BattleObject *obj, u32 attacker, u32 action_ctx_b, u32 action_ctx_c,
                                     u32 action_ctx_d) {
    bool battle_over = call_battle_isBattleOver_sub_80C7250() != 0;

    if (battle_over || obj->PhaseInitialized == 1) {
        /* switch to action 2, restarting from its first phase */
        obj->CurAction = CUR_ACTION_ENTER;
        obj->CurPhaseAndPhaseInitialized = 0;
    }

    call_sprite_clearFinalPalette_sub_80C7250((ObjectHeader *)obj);

    object_applyCollisionHit(attacker, obj);

    /* Run the handler for the object's current action from its jump table. Of the handlers only battle_actionVanish
     * reads the first leftover argument: it becomes the Y of the object it spawns, whose first update sets Y anew
     * from its panel. So 0 is passed. */
    dispatch_battle_action(A_off_80C7284, 0, 0, attacker, obj, action_ctx_b, action_ctx_c, action_ctx_d);

    present_collision_data(obj);

    /* step the sprite of the object (paused-logic object: time-stop immune) */
    update_paused_object_sprite(obj);
    return (uintptr_t)obj;
}

/* battleObject_updateType3Id19_80C7250(r5 = battle object) -> r5 = the object's address */
Next battleObject_updateType3Id19_80C7250(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_lr = LR;
    R5 = update_battle_object_sub_80C7250(G(BattleObject, R5), R4, R9, R11, R12);
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_switchToAction8_80C72B0 ── */
enum { SUB_80C72B0_NEXT_ACTION = 8 };

/* Switch the battle object to action 8 and restart that action's phase. */
static void battle_object_start_action_8(BattleObject *obj) {
    obj->CurAction = SUB_80C72B0_NEXT_ACTION;
    /* one halfword write clears both CurPhase and PhaseInitialized */
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_switchToAction8_80C72B0(battle object) -> result, nz */
Next battleObject_switchToAction8_80C72B0(void) {
    battle_object_start_action_8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseBranchToAction ── */
/* Values of PhaseInitialized that end the current action, and the action each leads to */
#define BRANCH_PHASE_TO_ACTION_9  3
#define BRANCH_PHASE_TO_ACTION_10 4
#define ACTION_AFTER_PHASE_3      9
#define ACTION_AFTER_PHASE_4      0xA

/* Switch the object to a new action and restart it from phase 0, not yet initialized. */
static void start_action(BattleObject *object, u32 action) {
    object->CurAction = action;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* If the object's phase byte is 3 or 4, move it on to the matching action. */
static void phase_branch_to_action(BattleObject *object) {
    u32 phase = object->PhaseInitialized;

    if (phase == BRANCH_PHASE_TO_ACTION_9) {
        start_action(object, ACTION_AFTER_PHASE_3);
        return;
    }
    if (phase == BRANCH_PHASE_TO_ACTION_10) {
        start_action(object, ACTION_AFTER_PHASE_4);
        return;
    }
}

Next battle_phaseBranchToAction(void) {
    phase_branch_to_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_commitMovePanel ── */
/* generated wrapper of object_setCoordinatesFromPanels: it calls the typed function directly */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_commitMovePanel(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_commitMovePanel(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define SOUND_PANEL_MOVE  0x94 /* sound effect played when the object steps to a new panel */
#define ACTION_AFTER_MOVE 8    /* CurAction entered once the move is committed */

/* Move a battle object onto its future panel: update its position and collision,
 * reset its animation, play the movement sound and start the next action.
 * Returns the row change of the step, as the collision update reports it. */
static u32 commit_move_panel(BattleObject *object) {
    u8 panel_x = object->FuturePanelX;
    u8 panel_y = object->FuturePanelY;

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    call_object_setCoordinatesFromPanels_battle_commitMovePanel(object);
    CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(object);

    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* differs from any CurAnim, so the animation is reloaded */
    /* the sound argument is the old panel column left by the collision update */
    call_PlaySoundEffect_battle_commitMovePanel(SOUND_PANEL_MOVE, collision.old_x);

    object->CurAction = ACTION_AFTER_MOVE;
    object->CurPhaseAndPhaseInitialized = 0;
    return collision.delta_y;
}

/* battle_commitMovePanel: battle object address in R5 */
Next battle_commitMovePanel(void) {
    R1 = commit_move_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_actionVanish ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_actionVanish(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void spawn_linked_panel_object_battleObject_spawnAtPanelPosition_80E1E20(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ,
                                                                         u32 spawnParams, const BattleObject *parent,
                                                                         u32 *ownerSlot);
ColumnHitboxLeftovers spawn_column_hitboxes(BattleObject *object, CollisionRegionResult *region);
u32 set_object_state_if_present(BattleObject *object, u32 prior_value);

enum {
    VANISH_PHASE_RUNNING = 4,
    VANISH_END_STEP = 5, /* PhaseInitialized value at which the vanish is over */
    VANISH_SOUND = 0xC6,
    VANISH_NEXT_ACTION = 8
};

/* Battle action: the object vanishes. The first frame spawns the linked effect
 * object and the column hitboxes; once the step counter reaches the end, move
 * on to the next action. The spawn position height and parameters are only
 * handed through to the spawned object. Returns the value the last callee left
 * behind for the caller, or carried_value unchanged if none did. */
static u32 vanish_action(BattleObject *obj, u32 carried_value, u32 spawn_y, u32 spawn_z, u32 spawn_params) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = VANISH_PHASE_RUNNING;

        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        spawn_linked_panel_object_battleObject_spawnAtPanelPosition_80E1E20(panel_x, panel_y, spawn_y, spawn_z,
                                                                            spawn_params, obj, &obj->ExtraWord64);

        /* the sound parameter is the panel row still left over from the spawn */
        call_PlaySoundEffect_battle_actionVanish(VANISH_SOUND, panel_y);

        CollisionRegionResult region = {0};
        ColumnHitboxLeftovers hitboxes = spawn_column_hitboxes(obj, &region);
        carried_value = hitboxes.panel_y_or_lifetime;
        obj->CurAnim = 1;
    }

    if (obj->PhaseInitialized == VANISH_END_STEP) {
        obj->CurAnim = 0;

        BattleObject *linked = obj->ExtraObject64;
        if (linked != NULL) {
            carried_value = set_object_state_if_present(linked, carried_value);
        }

        obj->CurAction = VANISH_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }

    return carried_value;
}

/* battle_actionVanish(r5 = battle object; r2, r3, r4 passed on) */
Next battle_actionVanish(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    u32 object = R5;
    R1 = vanish_action(G(BattleObject, object), R1, R2, R3, R4);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_destroyWithExplosion ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 set_object_state_if_present(BattleObject *object, u32 prior_value);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_destroyWithExplosion(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_destroyWithExplosion(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* What the ownership check at the end leaves behind for the caller. */
typedef struct {
    u32 *owner_slot; /* address of the pointer that tracks this object */
    u32 owner;       /* what that pointer held before any clearing */
} DestroyResult_object_destroyWithExplosion;

/* Blow up a battle object: spawn an explosion effect where it stands, play the
 * bomb hit sound, remove its collision, and move it to the destroy state. */
static DestroyResult_object_destroyWithExplosion destroy_with_explosion(BattleObject *object) {
    DestroyResult_object_destroyWithExplosion result;
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    spawn_effect_object_0(x, y, z, 0);
    /* the sound's second argument is the Y coordinate given to the effect */
    call_PlaySoundEffect_object_destroyWithExplosion(SOUND_HIT_BOMB_1, y);
    call_object_clearCollisionRegion_object_destroyWithExplosion(object);

    BattleObject *linked_object = object->ExtraObject64;
    if (linked_object != NULL) {
        set_object_state_if_present(linked_object, 0);
    }

    /* Clear the tracking pointer, but only if it still refers to this object. */
    result.owner_slot = object->ExtraWords60;
    result.owner = *result.owner_slot;
    if (result.owner == object) {
        *result.owner_slot = 0;
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return result;
}

/* object_destroyWithExplosion(r5 = battle object) */
Next object_destroyWithExplosion(void) {
    u32 object_address = R5;
    DestroyResult_object_destroyWithExplosion result = destroy_with_explosion(G(BattleObject, R5));
    R1 = (u32)(uintptr_t)result.owner_slot;
    R5 = object_address;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelObjectAndLink_80C7382 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_sub_80C7382(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

enum {
    PANEL_OBJECT_SPAWN_INDEX = 0x19 /* type-3 battle object that this function places on a panel */
};

/* Spawn a type-3 battle object, place it on a panel, reserve that panel for it and link it to its parent.
 * The object's address is also stored at *ownerSlot. If no object slot is free, nothing is written here.
 * Always returns the parent. */
BattleObject *spawn_object_on_panel_battle_spawnPanelObjectAndLink_80C7382(u32 panelX, u32 panelY, u32 element,
                                                                           u32 spawnZ, u32 spawnParams,
                                                                           BattleObject *parent, u32 damage,
                                                                           u32 *ownerSlot) {
    SpawnedBattleObject spawned = spawn_type3(PANEL_OBJECT_SPAWN_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        return parent;
    }

    BattleObject *object = spawned.object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->FuturePanelX = panelX;
    object->FuturePanelY = panelY;
    call_object_reservePanel_sub_80C7382(panelX, panelY, (ObjectHeader *)object);

    object->Element = element;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ExtraWord60 = (uintptr_t)ownerSlot;
    *ownerSlot = (uintptr_t)object;

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return parent;
}

Next battle_spawnPanelObjectAndLink_80C7382(void) {
    BattleObject *parent = spawn_object_on_panel_battle_spawnPanelObjectAndLink_80C7382(
        R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u32, R7));
    R5 = (u32)(uintptr_t)parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnColumnHitboxes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    BattleObject *hitbox;
    u32 panel_y, element, spawn_param, template_address;
} call_object_spawnCollisionRegion_result_battle_spawnColumnHitboxes;

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_spawnColumnHitboxes
call_object_spawnCollisionRegion_battle_spawnColumnHitboxes(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5,
                                                            u32 r6, u32 r7, CollisionRegionResult *region) {
    *region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_spawnColumnHitboxes){
        region->object, region->panel_x, region->panel_y, region->element, (u32)(uintptr_t)region->template_object};
}

#define COLUMN_ROWS          3
#define COLUMN_HITBOX_REGION 0x405FF01
#define COLUMN_HITBOX_FLAGS  3

/* Spawn a hitbox on each row of the object's column using its element and damage.
 * Param1 selects the lifetime of each successfully spawned hitbox. */
ColumnHitboxLeftovers spawn_column_hitboxes(BattleObject *object, CollisionRegionResult *region) {
    ColumnHitboxLeftovers leftovers;

    for (s32 row = 1; row <= COLUMN_ROWS; row++) {
        u32 panel_x = object->PanelX;
        u32 element = object->Element;
        u32 damage = object->DamageAndStaminaDamageCounterDisabler;
        call_object_spawnCollisionRegion_result_battle_spawnColumnHitboxes spawned =
            call_object_spawnCollisionRegion_battle_spawnColumnHitboxes(panel_x, row, element, 0, COLUMN_HITBOX_REGION,
                                                                        object, damage, COLUMN_HITBOX_FLAGS, region);

        leftovers = (ColumnHitboxLeftovers){spawned.panel_y, spawned.element};

        if (spawned.hitbox != NULL) {
            u32 variant = object->Param1;
            u32 lifetime = off_80C73FC[variant];

            spawned.hitbox->Timer = lifetime;
            leftovers = (ColumnHitboxLeftovers){lifetime, A_off_80C73FC};
        }
    }

    return leftovers;
}

/* battle_spawnColumnHitboxes(r5 = battle object); r4, r6 and r7 are preserved */
Next battle_spawnColumnHitboxes(void) {
    CollisionRegionResult region = REGION_NOT_SPAWNED;
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    ColumnHitboxLeftovers leftovers = spawn_column_hitboxes(G(BattleObject, R5), &region);
    R3 = (R3 & ~region.done_mask) | region.element, R1 = leftovers.panel_y_or_lifetime,
    R2 = leftovers.element_or_table_address;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── t3_0x1a_80C740C ── */
/* the handlers of off_80C7420 (typed functions, called directly) */
void set_timer_from_param1(Rec_set_timer_from_param1_obj *obj);
void tick_battle_object_battle_objectTick(BattleObject *object);
void clear_backref_and_destroy_object_destroyClearBackref(BattleObject *object);
/* Per-frame update of a battle object: run the handler for its current state
 * (set timer from param1, tick, or destroy and clear the back-reference).
 * CurState is a byte offset into the handler table. Whatever the handler
 * leaves in the registers and flags is passed on to the caller. */
static void run_battle_object_state_t3_0x1a_80C740C(BattleObject *object) {
    u32 state = object->CurState;
    /* State handler table at A_off_80C7420, indexed by byte offset */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        set_timer_from_param1((Rec_set_timer_from_param1_obj *)object);
        break;
    case CUR_STATE_UPDATE:
        tick_battle_object_battle_objectTick(object);
        break;
    case CUR_STATE_DESTROY:
        clear_backref_and_destroy_object_destroyClearBackref(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7928b500) */
        break;
    }
}

/* t3_0x1a_80C740C(r5 = battle object) */
Next t3_0x1a_80C740C(void) {
    run_battle_object_state_t3_0x1a_80C740C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateSetTimerFromParam1 ── */
/* Load the battle object's timers from the duration table (indexed by Param1), clear Param3 and move
 * the object into its update state. */
void set_timer_from_param1(Rec_set_timer_from_param1_obj *obj) {
    u32 param = obj->Param1;
    u16 duration = byte_80C7448[param];
    u32 state = CUR_STATE_UPDATE;

    obj->Timer = duration;
    obj->Timer2 = duration;
    obj->Param3 = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = state;
}

Next battle_stateSetTimerFromParam1(void) {
    set_timer_from_param1(G(Rec_set_timer_from_param1_obj, R5));
    cpu.c = 0;
    RETURN_TO_CALLER();
}

/* ── battle_objectTick ── */
void panel_repeat_action_tick(BattleObject *obj, PanelRepeatResult *out);
void reset_action_and_phase(Rec_reset_action_and_phase_object *object);
BattleOverResult check_battle_over(void);
u32 count_active_slots(u32 *base);
u32 battle_time_stop_flag(void);

/* CurAction values: byte offsets into the table of action handlers */
enum { ACTION_PANEL_REPEAT_TICK = 0, ACTION_RESET = 4 };

/* Per-frame tick of a battle object: destroy it if the battle-over check returns non-zero,
 * otherwise run its current action (unless time is stopped). */
void tick_battle_object_battle_objectTick(BattleObject *object) {
    if (check_battle_over().result != 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    object->Param2 = count_active_slots((u32 *)object);

    if (battle_time_stop_flag() != 0) {
        return;
    }

    switch (object->CurAction) {
    case ACTION_PANEL_REPEAT_TICK: {
        PanelRepeatResult result;
        panel_repeat_action_tick(object, &result);
        break;
    }
    case ACTION_RESET:
        reset_action_and_phase((Rec_reset_action_and_phase_object *)object);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
}

/* battle_objectTick(r5 = battle object) */
Next battle_objectTick(void) {
    tick_battle_object_battle_objectTick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_panelRepeatActionTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_flag_on_three_refs(u32 *owner);
/* generated wrapper: battle_setFlag01OnThreeRefs calls its typed function set_flag_on_three_refs directly (C values, no guest registers) */
static inline void call_battle_setFlag01OnThreeRefs(BattleObject *owner) {
    set_flag_on_three_refs(G(u32, owner));
}

bool pick_random_panel_and_target(BattleObject *object);
/* generated wrapper: battle_pickRandomPanelAndTarget calls its typed function pick_random_panel_and_target directly (C values, no guest registers) */
static inline void call_battle_pickRandomPanelAndTarget(BattleObject *object) {
    pick_random_panel_and_target(object);
}

void mark_subobjects_matching_panel_y(BattleObject *object);
/* generated wrapper: battle_markSubobjectsMatchingPanelY calls its typed function mark_subobjects_matching_panel_y directly (C values, no guest registers) */
static inline void call_battle_markSubobjectsMatchingPanelY(BattleObject *object) {
    mark_subobjects_matching_panel_y(object);
}

u32 set_linked_objects_state(u32 *object);
/* generated wrapper: battleObject_setLinkedObjectsState_80C791E calls its typed function set_linked_objects_state directly (C values, no guest registers) */
static inline void call_sub_80C791E(BattleObject *object) {
    set_linked_objects_state(G(u32, object));
}

SendHelperResult send_helper_with_panel_list(u32 filter_a, u32 filter_b, BattleObject *object);
typedef struct {
    u32 value;
    u32 value2;
    bool c;
    bool v;
} call_sub_80C776C_result;
/* generated wrapper: object_sendHelperToRandomColumnPanel_80C776C calls its typed function send_helper_with_panel_list directly (C values, no guest registers) */
static inline call_sub_80C776C_result call_sub_80C776C(u32 filter_a, u32 filter_b, BattleObject *object) {
    SendHelperResult result = send_helper_with_panel_list(filter_a, filter_b, object);
    return (call_sub_80C776C_result){
        result.r0, result.r1, (u32)result.flag_lhs >= (u32)1,
        ((((u32)result.flag_lhs ^ (u32)1) & ((u32)result.flag_lhs ^ ((u32)result.flag_lhs - (u32)1))) >> 31) != 0};
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_object_panelRepeatActionTick(u32 panel_x, u32 panel_y,
                                                                         ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

void send_helper_to_random_panel_sub_80C780C(BattleObject *obj, u32 skip_column, u32 row, u32 required_flags,
                                             u32 forbidden_flags);

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
typedef struct {
    u32 value;
    u32 value2;
    bool z;
    bool n;
    bool c;
    bool v;
} call_object_removePanelReserve_result_object_panelRepeatActionTick;
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline call_object_removePanelReserve_result_object_panelRepeatActionTick
call_object_removePanelReserve_object_panelRepeatActionTick(u32 gridX, u32 gridY, u32 reserver) {
    RemovePanelReserveResult result = remove_panel_reserve(gridX, gridY, reserver);
    return (call_object_removePanelReserve_result_object_panelRepeatActionTick){
        result.released,
        result.panel_flags_or_owner,
        result.released == 0,
        (s32)result.released < 0,
        (u32)result.cmp_a >= (u32)result.cmp_b,
        ((((u32)result.cmp_a ^ (u32)result.cmp_b) & ((u32)result.cmp_a ^ ((u32)result.cmp_a - (u32)result.cmp_b))) >>
         31) != 0};
}

#define CMP_A_FOR(c, v) ((v) ? ((c) ? 0x80000000u : 0x7FFFFFFFu) : 0u)
#define CMP_B_FOR(c, v) ((v) ? ((c) ? 1u : 0xFFFFFFFFu) : ((c) ? 0u : 1u))

#define NEGATIVE_RESULT 0x80000000u

enum { PHASE_MARK_ROW_OBJECTS = 4, PHASE_RELEASE_LINKED_OBJECTS = 5 };

/* Fill the whole report of the tick. Its members, in order: the two values the tick
 * ends with, the two compared operands and the value that gives N and Z. */
static void fill_result(PanelRepeatResult *out, u32 value, u32 value2, u32 cmpA, u32 cmpB, u32 nzValue) {
    *out = (PanelRepeatResult){value, value2, cmpA, cmpB, nzValue};
}

/* Report a tick that stopped on the comparison of a with b. */
static void result_compare(PanelRepeatResult *out, u32 value, u32 value2, u32 a, u32 b) {
    fill_result(out, value, value2, a, b, a - b);
}

/* Run the pending setup phase of the attack, if there is one. */
static void run_pending_phase(BattleObject *obj) {
    u32 phase = obj->PhaseInitialized;

    if (phase == 1) {
        call_battle_setFlag01OnThreeRefs(obj);
    } else if (phase == BATTLE_OBJECT_PHASE_NEXT_STEP) {
        call_battle_pickRandomPanelAndTarget(obj);
        obj->Timer2 = obj->Timer;
    } else if (phase == PHASE_MARK_ROW_OBJECTS) {
        call_battle_markSubobjectsMatchingPanelY(obj);
        obj->Param3 = 1;
    } else {
        if (phase != PHASE_RELEASE_LINKED_OBJECTS) {
            /* Marked panels are cleaned up once the user leaves the follow-owner action. */
            if (obj->Param3 == 0) {
                return;
            }
            BattleObject *user = obj->RelatedObject1Ptr;
            if (user->CurAction == CUR_ACTION_FOLLOW_OWNER) {
                return;
            }
        }
        call_sub_80C791E(obj);
        obj->Param3 = 0;
    }

    obj->PhaseInitialized = 0;
}

/* While the user is in the timer-wait action and repeating is enabled, act on a new panel
 * every time the repeat timer runs out. */
void panel_repeat_action_tick(BattleObject *obj, PanelRepeatResult *out) {
    run_pending_phase(obj);

    BattleObject *user = obj->RelatedObject1Ptr;
    u32 action = user->CurAction;
    if (action != CUR_ACTION_TIMER_WAIT_ADVANCE) {
        result_compare(out, action, CUR_ACTION_TIMER_WAIT_ADVANCE, action, CUR_ACTION_TIMER_WAIT_ADVANCE);
        return;
    }

    if (obj->Param2 == 0) {
        result_compare(out, 0, CUR_ACTION_TIMER_WAIT_ADVANCE, 0, 0);
        return;
    }

    u32 timer = obj->Timer2;
    u32 remaining = timer - 1;
    obj->Timer2 = remaining;
    if ((s32)remaining > 0) {
        result_compare(out, remaining, CUR_ACTION_TIMER_WAIT_ADVANCE, timer, 1);
        return;
    }
    obj->Timer2 = obj->Timer;

    /* Pick the next panel. */
    call_sub_80C776C_result pick = call_sub_80C776C(dword_80C751C, dword_80C7520, obj);
    if (pick.value == 0) {
        fill_result(out, pick.value, pick.value2, CMP_A_FOR(pick.c, pick.v), CMP_B_FOR(pick.c, pick.v), 0);
        return;
    }

    /* Hold the reservation of the picked panel while moving the helper object. */
    call_object_reservePanel_object_panelRepeatActionTick(pick.value, pick.value2, (ObjectHeader *)obj);
    send_helper_to_random_panel_sub_80C780C(obj, pick.value, pick.value2, dword_80C751C, dword_80C7520);
    call_object_removePanelReserve_result_object_panelRepeatActionTick release =
        call_object_removePanelReserve_object_panelRepeatActionTick(pick.value, pick.value2, (uintptr_t)obj);

    fill_result(out, release.value, release.value2, CMP_A_FOR(release.c, release.v), CMP_B_FOR(release.c, release.v),
                release.n ? NEGATIVE_RESULT : (release.z ? 0 : 1));
}

Next object_panelRepeatActionTick(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    PanelRepeatResult result;
    panel_repeat_action_tick(G(BattleObject, R5), &result);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_resetActionAndPhase ── */
/* Clear a battle object's current action and its phase-plus-init word. */
void reset_action_and_phase(Rec_reset_action_and_phase_object *object) {
    object->CurAction = 0;
    object->CurPhaseAndPhaseInitialized = 0;
}

Next object_resetActionAndPhase(void) {
    reset_action_and_phase(G(Rec_reset_action_and_phase_object, R5));
    RETURN_TO_CALLER();
}

/* ── object_destroyClearBackref ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_object_destroyClearBackref(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* object_destroyClearBackref (080C7530): if the object's ExtraVars slot points back at
 * the object, clear it, then destroy the object. */
void clear_backref_and_destroy_object_destroyClearBackref(BattleObject *object) {
    u32 *backref = object->ExtraWords60;
    if (*backref == object) {
        *backref = 0;
    }
    call_object_genericDestroy_object_destroyClearBackref(object);
}

/* Entry point. The return address is kept across the call, and the destroy call's
 * flags are the final flags, so they are not reset here. */
Next object_destroyClearBackref(void) {
    u32 caller_lr = LR;
    clear_backref_and_destroy_object_destroyClearBackref(G(BattleObject, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_spawnType26Linked ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_LINKED_OBJECT_ID = 0x1A, /* type 3 object index spawned here */
};

/* Spawn object 0x1A as a child of `parent`, with the given element and damage word.
 * The new object's address is written to *linkSlot, and the address of its second extra word
 * to *extraWordSlot.
 * x, element (as the spawn's y), z and params are passed on to the spawner.
 * If no object could be spawned, nothing is written. */
SpawnLinkedResult spawn_linked_object_object_spawnType26Linked(u32 *linkSlot, u32 x, u32 element, u32 z, u32 params,
                                                               BattleObject *parent, u32 damage, u32 *extraWordSlot) {
    SpawnLinkedResult result;
    SpawnedBattleObject spawn = spawn_type3(SPAWN_LINKED_OBJECT_ID, x, element, z, params);
    /* pointer result object is still u32: the spawner returns the address as a number */
    BattleObject *object = spawn.object;

    result.elementOrAlliance = element;
    result.parent = parent;

    if (object != NULL) {
        u32 alliance, headerFlags;

        object->Element = element;
        object->RelatedObject1Ptr = parent;

        /* the child takes the parent's alliance and facing */
        alliance = parent->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = alliance;

        object->DamageAndStaminaDamageCounterDisabler = damage;

        /* link both ways: the object remembers the slot, and the slot points to the object */
        object->ExtraWord60 = (uintptr_t)linkSlot;
        *linkSlot = (uintptr_t)object;
        *extraWordSlot = (uintptr_t)&object->ExtraWord64;

        headerFlags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        object->Flags = headerFlags;

        result.elementOrAlliance = alliance;
    }
    return result;
}

Next object_spawnType26Linked(void) {
    SpawnLinkedResult result =
        spawn_linked_object_object_spawnType26Linked(G(u32, R0), R1, R2, R3, R4, G(BattleObject, R5), R6, G(u32, R7));
    R3 = result.elementOrAlliance;
    R5 = (u32)(uintptr_t)result.parent;
    /* the object is 0 or a RAM address, so this gives N = C = V = 0 and Z = "no object" */
    RETURN_TO_CALLER();
}

/* ── battle_countActiveSlots ── */
#define BATTLE_SLOT_COUNT 3
/* word index of slot 0 in the caller's struct (the slots are the three words after the first 0x64 bytes) */
#define BATTLE_SLOT_FIRST_WORD 25

/* Count how many of the three slot words are in use (non-zero). */
u32 count_active_slots(u32 *base) {
    u32 count = 0;
    for (s32 slot = 0; slot < BATTLE_SLOT_COUNT; slot++) {
        if (base[slot + BATTLE_SLOT_FIRST_WORD] != 0) {
            count++;
        }
    }
    return count;
}

Next battle_countActiveSlots(void) {
    R0 = count_active_slots(G(u32, R5));
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelAndTarget ── */
ListedPanel ai_pick_weighted_panel_target(u32 required_flags, u32 forbidden_flags, BattleObject *object);
void run_for_object_slot(u32 panelX, u32 panelY, u32 slot, u32 spawnZ, BattleObject *parent);
u32 object_read_flags(BattleObject *object_addr);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);
void pick_random_panel_battle_spawnOnRandomPanelInRow_80C76B8(u32 excluded_column, u32 preferred_row,
                                                              u32 required_flags, u32 forbidden_flags,
                                                              BattleObject *object);

enum {
    RELATED_FLAGS_MASK = 0xA000, /* flags of the related object that switch to the plain random panel */
    OTHER_PANELS_LENGTH = 24
};

/* Use the AI's weighted choice of a panel, then put a second object into the same row. False when there is no panel. */
static bool pick_weighted_panel_target(BattleObject *object) {
    ListedPanel panel = ai_pick_weighted_panel_target(dword_80C7600, dword_80C7604, object);
    if (panel.column == 0) {
        return false;
    }

    pick_random_panel_battle_spawnOnRandomPanelInRow_80C76B8(panel.column, panel.row, dword_80C7600, dword_80C7604,
                                                             object);
    return true;
}

/* Put a panel object on a random panel, other than the object's own, that passes the filter of its alliance. False when
 * there is none. */
static bool pick_random_panel_target(BattleObject *object) {
    const Rec_off_80C760C *filter = &off_80C760C[object->Alliance];
    u8 panels[OTHER_PANELS_LENGTH];
    u32 count = get_other_panels_filtered(filter->unk_00, filter->unk_04, object, panels);
    if (count == 0) {
        return false;
    }

    u32 roll = step_positive_rng().value;
    u32 panel = panels[roll % count];
    /* the object's height is the quotient that the original's division leaves in r3 */
    run_for_object_slot(panel & LISTED_PANEL_COLUMN, panel >> LISTED_PANEL_ROW_SHIFT, 0, roll / count, object);
    return true;
}

bool pick_random_panel_and_target(BattleObject *object) {
    if (object_read_flags(object->RelatedObject1Ptr) & RELATED_FLAGS_MASK) {
        return pick_random_panel_target(object);
    }
    return pick_weighted_panel_target(object);
}

/* battle_pickRandomPanelAndTarget(r5 = battle object) -> r0 = an object was put on a panel */
Next battle_pickRandomPanelAndTarget(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = pick_random_panel_and_target(G(BattleObject, saved_r5));
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelObjectFromSlot_80C761C ── */
BattleObject *spawn_object_on_panel_battle_spawnPanelObjectAndLink_80C7382(u32 panelX, u32 panelY, u32 element,
                                                                           u32 spawnZ, u32 spawnParams,
                                                                           BattleObject *parent, u32 damage,
                                                                           u32 *ownerSlot);

/* Spawn a panel object and link it to the selected slot in its parent. */
void run_for_object_slot(u32 panelX, u32 panelY, u32 slot, u32 spawnZ, BattleObject *parent) {
    u32 *ownerSlot = &parent->ExtraWord64 + slot;
    u8 element = parent->Element;
    u8 spawnParams = parent->Param1;
    u32 damage = parent->DamageAndStaminaDamageCounterDisabler;

    spawn_object_on_panel_battle_spawnPanelObjectAndLink_80C7382(panelX, panelY, element, spawnZ, spawnParams, parent,
                                                                 damage, ownerSlot);
}

Next battle_spawnPanelObjectFromSlot_80C761C(void) {
    u32 panelX = R0, panelY = R1, saved4 = R4, saved6 = R6, saved7 = R7;
    run_for_object_slot(panelX, panelY, R2, R3, G(BattleObject, R5));
    R0 = panelX;
    R1 = panelY;
    R4 = saved4;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_aiPickWeightedPanelTarget ── */
void run_for_object_slot(u32 panelX, u32 panelY, u32 slot, u32 spawnZ, BattleObject *parent);
PositiveRngResult step_positive_rng(void);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);

enum {
    AI_COLUMN_LIST_LENGTH = 8, /* columns in a list; a column that is listed twice counts twice */
    AI_LOW_HP_LIST = 1,        /* the second list of an alliance */
    AI_LISTS_PER_ALLIANCE = 2,
    PANEL_ROWS = 3
};

/* Pick a random panel for the AI among those that pass the two flag filters in a list of columns. The list depends on the
 * alliance and on whether the related object is down to a quarter of its HP. Puts a panel object there and returns
 * the panel, 0 when none passes. */
ListedPanel ai_pick_weighted_panel_target(u32 required_flags, u32 forbidden_flags, BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    u32 list = object->Alliance * AI_LISTS_PER_ALLIANCE;
    if (related->MaxHP >> 2 >= related->HP) {
        list += AI_LOW_HP_LIST;
    }

    const u8 *columns = &byte_80C7698[list * AI_COLUMN_LIST_LENGTH];
    u8 candidates[AI_COLUMN_LIST_LENGTH * PANEL_ROWS];
    u32 count = 0;
    for (u32 i = 0; i < AI_COLUMN_LIST_LENGTH; i++) {
        count += scan_panel_column(columns[i], &candidates[count], required_flags, forbidden_flags).count;
    }
    if (count == 0) {
        return (ListedPanel){0, 0};
    }

    u32 roll = step_positive_rng().value;
    u32 panel = candidates[roll % count];
    ListedPanel choice = {panel & LISTED_PANEL_COLUMN, panel >> LISTED_PANEL_ROW_SHIFT};
    /* the object's height is the quotient that the original's division leaves in r3 */
    run_for_object_slot(choice.column, choice.row, 0, roll / count, object);
    return choice;
}

/* battle_aiPickWeightedPanelTarget(r2 = required flags, r3 = forbidden flags, r5 = object) -> r0 = column, r1 = row */
Next battle_aiPickWeightedPanelTarget(void) {
    ListedPanel choice = ai_pick_weighted_panel_target(R2, R3, G(BattleObject, R5));
    R0 = choice.column;
    R1 = choice.row;
    RETURN_TO_CALLER();
}

/* ── battle_spawnOnRandomPanelInRow_80C76B8 ── */
PositiveRngResult step_positive_rng(void);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
void run_for_object_slot(u32 panelX, u32 panelY, u32 slot, u32 spawnZ, BattleObject *parent);

enum {
    SIDE_COLUMNS = 3,
    SIDE_PANELS_MAX = 12,
    SIDE_PANEL_X_MASK = 7, /* a listed panel is X in the low 3 bits, Y in the high nibble */
    SIDE_PANEL_Y_SHIFT = 4,
    SAME_ROW_ROLL_MASK = 3,     /* a roll of 0 to 3 ... */
    SAME_ROW_ROLLS_HEALTHY = 3, /* ... under this tries the preferred row first, */
    SAME_ROW_ROLLS_LOW_HP = 1,  /* or under this once the HP is down to a quarter */
    LOW_HP_DIVISOR_SHIFT = 2,
    RANDOM_PANEL_SLOT = 1
};

/* Pick a random panel on the three columns of this object's side that passes the filter.
 *
 * Panels in `preferred_row` are tried first (3 in 4 chance while the related object has more
 * than a quarter of its HP, else 1 in 4). If that is skipped or finds nothing, the other rows
 * of every column except `excluded_column` are searched. Column 0 stands for no panel. */
SidePanelPick pick_random_side_panel(const BattleObject *object, u32 excluded_column, u32 preferred_row,
                                     u32 required_flags, u32 forbidden_flags) {
    u8 panels[SIDE_PANELS_MAX];
    u32 count = 0;
    const u8 *columns = &side_columns_front_to_back[object->Alliance * SIDE_COLUMNS];
    const BattleObject *owner = object->RelatedObject1Ptr;
    bool low_hp = (owner->MaxHP >> LOW_HP_DIVISOR_SHIFT) >= owner->HP;
    u32 same_row_rolls = low_hp ? SAME_ROW_ROLLS_LOW_HP : SAME_ROW_ROLLS_HEALTHY;

    if ((step_positive_rng().value & SAME_ROW_ROLL_MASK) < same_row_rolls) {
        for (u32 i = 0; i < SIDE_COLUMNS; i++) {
            if (check_panel_flags(columns[i], preferred_row, required_flags, forbidden_flags).result != 0) {
                panels[count] = columns[i] | (preferred_row << SIDE_PANEL_Y_SHIFT);
                count++;
            }
        }
    }
    if (count == 0) {
        for (u32 i = 0; i < SIDE_COLUMNS; i++) {
            if (columns[i] != excluded_column) {
                count += scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(
                    columns[i], preferred_row, required_flags, forbidden_flags, &panels[count]);
            }
        }
    }
    if (count == 0) {
        return (SidePanelPick){0, 0, 0};
    }

    u32 random = step_positive_rng().value;
    u32 panel = panels[random % count];
    return (SidePanelPick){panel & SIDE_PANEL_X_MASK, panel >> SIDE_PANEL_Y_SHIFT, random / count};
}

/* Spawn this object's helper on a random panel of its side; nothing happens if no panel fits. The original gives it the
 * rest of the random number as its height, as the division leaves it. */
void pick_random_panel_battle_spawnOnRandomPanelInRow_80C76B8(u32 excluded_column, u32 preferred_row,
                                                              u32 required_flags, u32 forbidden_flags,
                                                              BattleObject *object) {
    SidePanelPick panel =
        pick_random_side_panel(object, excluded_column, preferred_row, required_flags, forbidden_flags);

    if (panel.column != 0) {
        run_for_object_slot(panel.column, panel.row, RANDOM_PANEL_SLOT, panel.roll, object);
    }
}

/* battle_spawnOnRandomPanelInRow_80C76B8(r0 = excluded column, r1 = preferred row, r2 = required panel flags,
 *             r3 = forbidden panel flags, r5 = battle object) */
Next battle_spawnOnRandomPanelInRow_80C76B8(void) {
    pick_random_panel_battle_spawnOnRandomPanelInRow_80C76B8(R0, R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_sendHelperToRandomColumnPanel_80C776C ── */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_sub_80C776C(void) {
    return step_positive_rng().value;
}

PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);

enum {
    COLUMN_PICKS = 8,      /* column searches per call */
    PANELS_PER_COLUMN = 3, /* most panels one column search can add */
    PANEL_LIST_SIZE_object_sendHelperToRandomColumnPanel_80C776C = COLUMN_PICKS * PANELS_PER_COLUMN,
    LOW_HP_LIST_START = 8, /* a side's column list for an owner at 1/4 HP or less */
    PANEL_X_MASK_object_sendHelperToRandomColumnPanel_80C776C =
        7,            /* panel ID: column in the low bits, row in the high nibble */
    HELPER_SLOTS = 3, /* linked helper objects that can take a target */
    HELPER_STEP_GO_TO_TARGET = 3
};

/* Gather candidate panels from the enemy side's columns, pick one at random and
 * send the first existing helper object to it. */
static SendHelperResult send_helper_to_random_panel(u32 filter_a, u32 filter_b, BattleObject *object, u8 *panel_list) {
    /* Each side has two column lists; the second is used at 1/4 HP or less. */
    const u8 *columns = &byte_80C77EC[(object->Alliance << 4)];
    BattleObject *owner = object->RelatedObject1Ptr;
    s32 quarter_hp = owner->MaxHP >> 2;
    if (quarter_hp >= owner->HP) {
        columns += LOW_HP_LIST_START;
    }

    /* Append the matching panels of each listed column (repeats weight the odds). */
    PanelColumnScan scan;
    u32 panel_count = 0;
    u32 pick = 0;
    do {
        scan = scan_panel_column(columns[pick], panel_list + panel_count, filter_a, filter_b);
        panel_count += scan.count;
        pick++;
    } while (pick < COLUMN_PICKS);

    if (panel_count == 0) {
        return (SendHelperResult){0, scan.last_row_value, filter_a, filter_b, 1};
    }

    u32 roll = call_GetPositiveSignedRNG_sub_80C776C();
    u32 panel = panel_list[roll % panel_count];
    u32 panel_x = panel & PANEL_X_MASK_object_sendHelperToRandomColumnPanel_80C776C;
    u32 panel_y = panel >> 4;

    for (u32 slot = 0; slot < HELPER_SLOTS; slot++) {
        /* the helpers are consecutive object pointers in the extra data */
        Rec_send_helper_to_random_panel_helper *helper =
            (Rec_send_helper_to_random_panel_helper *)(&object->ExtraObject64)[slot];
        if (helper != NULL) {
            helper->unk_14 = panel_x;
            helper->unk_15 = panel_y;
            helper->unk_0B = HELPER_STEP_GO_TO_TARGET;
            return (SendHelperResult){panel_x, panel_y, (uintptr_t)helper, slot, 0};
        }
    }

    /* no helper available */
    return (SendHelperResult){0, panel_y, 0, HELPER_SLOTS, 1};
}

/* Send a helper to a random panel matching the two filters, using a temporary panel list. */
SendHelperResult send_helper_with_panel_list(u32 filter_a, u32 filter_b, BattleObject *object) {
    u8 panel_list[PANEL_LIST_SIZE_object_sendHelperToRandomColumnPanel_80C776C];
    return send_helper_to_random_panel(filter_a, filter_b, object, panel_list);
}

Next object_sendHelperToRandomColumnPanel_80C776C(void) {
    SendHelperResult result = send_helper_with_panel_list(R2, R3, G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── object_sendHelperToRandomPanel_80C780C ── */
SidePanelPick pick_random_side_panel(const BattleObject *object, u32 excluded_column, u32 preferred_row,
                                     u32 required_flags, u32 forbidden_flags);

enum { HELPER_PHASE_SENT = 3 /* PhaseInitialized of a helper that has been given a panel */ };

/* Pick a random panel of the object's side and send its first helper there. */
void send_helper_to_random_panel_sub_80C780C(BattleObject *obj, u32 skip_column, u32 row, u32 required_flags,
                                             u32 forbidden_flags) {
    SidePanelPick panel = pick_random_side_panel(obj, skip_column, row, required_flags, forbidden_flags);
    BattleObject *helper = obj->ExtraObject68 != NULL ? obj->ExtraObject68 : obj->ExtraObject6c;

    if (panel.column != 0 && helper != NULL) {
        helper->FuturePanelX = panel.column;
        helper->FuturePanelY = panel.row;
        helper->PhaseInitialized = HELPER_PHASE_SENT;
    }
}

/* object_sendHelperToRandomPanel_80C780C(r0 = column to skip, r1 = row, r2 = required panel flags,
 *             r3 = forbidden panel flags, r5 = object) */
Next object_sendHelperToRandomPanel_80C780C(void) {
    send_helper_to_random_panel_sub_80C780C(G(BattleObject, R5), R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_setFlag01OnThreeRefs ── */
enum {
    THREE_REFS_OFFSET = 0x64, /* first of three consecutive object pointers in the owner */
    THREE_REFS_COUNT = 3
};

/* The owner's three object references, layout as this function uses it. */
typedef struct {
    u8 pad_00[THREE_REFS_OFFSET];
    Rec_set_flag_on_three_refs_object *Refs[THREE_REFS_COUNT];
} ThreeRefsOwner;

/* Set the flag byte to 1 on each of the (up to) three objects referenced by the owner. Empty slots are
 * skipped. */
u32 set_flag_on_three_refs(u32 *owner) {
    ThreeRefsOwner *refs_owner = (ThreeRefsOwner *)owner;
    u32 slot;

    for (slot = 0; slot < THREE_REFS_COUNT; slot++) {
        Rec_set_flag_on_three_refs_object *object = refs_owner->Refs[slot];
        if (object != NULL) {
            object->unk_0B = 1;
        }
    }
    return slot;
}

Next battle_setFlag01OnThreeRefs(void) {
    set_flag_on_three_refs(G(u32, R5));
    RETURN_TO_CALLER();
}

/* ── battle_markSubobjectsMatchingPanelY ── */
enum {
    SUBOBJECT_SLOT_COUNT = 3, /* subobject pointers kept by the parent object */
    SUBOBJECT_MARKED = 4      /* written to a subobject's state byte to mark it */
};

/* Mark every subobject of `object` that stands on the same panel row as the object's first related
 * object. */
void mark_subobjects_matching_panel_y(BattleObject *object) {
    /* The parent keeps its subobject pointers in the extra words of the object. */
    BattleObject **subobjects = (BattleObject **)&object->ExtraWord64;
    u32 slot;

    for (slot = 0; slot < SUBOBJECT_SLOT_COUNT; slot++) {
        BattleObject *subobject = subobjects[slot];

        if (subobject == NULL) {
            continue;
        }

        if (object->RelatedObject1Ptr->PanelY == subobject->PanelY) {
            subobject->PhaseInitialized = SUBOBJECT_MARKED;
        }
    }
}

Next battle_markSubobjectsMatchingPanelY(void) {
    mark_subobjects_matching_panel_y(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setLinkedObjectsState_80C791E ── */
enum {
    LINKED_OBJECT_COUNT = 3,
    /* written to the state byte of each linked object */
    LINKED_OBJECT_NEW_STATE = 5
};

/* The object keeps up to three pointers to linked objects; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x64];
    Rec_set_linked_objects_state_linked *Linked[LINKED_OBJECT_COUNT];
} LinkedObjectOwner;

/* Set the state byte of every linked object that exists. Returns the number of slots checked. */
u32 set_linked_objects_state(u32 *object) {
    LinkedObjectOwner *owner = (LinkedObjectOwner *)object;
    s32 slot;

    for (slot = 0; slot < LINKED_OBJECT_COUNT; slot++) {
        Rec_set_linked_objects_state_linked *linked = owner->Linked[slot];

        if (linked != NULL) {
            linked->unk_0B = LINKED_OBJECT_NEW_STATE;
        }
    }
    return slot;
}

Next battleObject_setLinkedObjectsState_80C791E(void) {
    set_linked_objects_state(G(u32, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x1b_80C793C ── */
/* the handlers of off_80C7950 (typed functions, called directly) */
void init_object_timer(BattleObject *object);
void update_attached_object(BattleObject *obj);
void destroy_and_unlink_related2(BattleObject *object);
/* Per-frame update of battle object type 3, index 0x1B: run the handler for the
 * object's current state (CurState is a byte offset into the table of
 * battleObject_initType3Id1bTimer_80C795C, battleObject_tickAttachedToParent_80C7980 and battle_destroyUnlinkRelated2).
 * Registers and flags are left as the handler leaves them. */
static void update_object_state(BattleObject *object) {
    u32 stateOffset = object->CurState;

    switch (stateOffset) {
    case CUR_STATE_INITIALIZE:
        init_object_timer(object);
        break;
    case CUR_STATE_UPDATE:
        update_attached_object(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_unlink_related2(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2000b500) */
        break;
    }
}

/* t3_0x1b_80C793C(r5 = battle object) */
Next t3_0x1b_80C793C(void) {
    update_object_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initType3Id1bTimer_80C795C ── */

/* Battle object init: clear Param3 and the byte after it, pick Timer2 from the duration table
 * by Param1, and switch the object to its update state (action and phase reset). */
void init_object_timer(BattleObject *object) {
    /* one halfword store starting at Param3 */
    *(u16 *)&object->Param3 = 0;

    u32 variant = object->Param1;
    object->Timer2 = byte_80C7978[variant];

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initType3Id1bTimer_80C795C(void) {
    init_object_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickAttachedToParent_80C7980 ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
PanelVolleyResult update_random_panel_volleys(BattleObject *obj, BattleObject *objectAddr);
void force_action_on_attack_step(BattleObject *object);
void timed_repeat_phase(BattleObject *object, u32 spawnArg);

enum { VOLLEY_OWNER_ACTION = 0xC }; /* the action of the owner during which it exists */

/* CurAction values (byte offsets into the handler table) */
enum { VOLLEY_RANDOM_PANELS = 0, VOLLEY_ATTACK_STEP = 4, VOLLEY_REPEAT = 8 };

/* Runs the current action of an object that lives as long as its owner attacks and the battle goes on. Time stop holds it.
 * What it spawns takes one parameter from the caller. */
void update_attached_object(BattleObject *object) {
    if (check_battle_over().result != 0 || object->RelatedObject1Ptr->CurAction != VOLLEY_OWNER_ACTION) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    if (battle_time_stop_flag() != 0) {
        return;
    }
    switch (object->CurAction) {
    case VOLLEY_RANDOM_PANELS:
        update_random_panel_volleys(object, object);
        break;
    case VOLLEY_ATTACK_STEP:
        force_action_on_attack_step(object);
        break;
    case VOLLEY_REPEAT:
        timed_repeat_phase(object, (uintptr_t)eToolkit.BattleStatePtr);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_tickAttachedToParent_80C7980(r5 = battle object) */
Next battleObject_tickAttachedToParent_80C7980(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_attached_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickRandomPanelVolleys_80C79BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void highlight_object_panel_group(BattleObject *object);
/* generated wrapper: battle_highlightObjectPanelGroup calls its typed function highlight_object_panel_group directly (C values, no guest registers) */
static inline void call_battle_highlightObjectPanelGroup(BattleObject *object) {
    highlight_object_panel_group(object);
}

PickTargetsResult pick_random_target_panels(BattleObject *obj);
/* generated wrapper: object_pickRandomTargetPanels calls its typed function pick_random_target_panels directly (C values, no guest registers) */
static inline u32 call_object_pickRandomTargetPanels(BattleObject *obj) {
    pick_random_target_panels(obj);
    return (u32)(uintptr_t)obj;
}

#define PHASE_RUNNING_sub_80C79BC 4
#define ACTION_AFTER_LAST_VOLLEY  4

/* Attack object update that fires Param2 volleys at random panels, Timer2 frames apart.
 * Param3 counts the volleys fired so far. */
PanelVolleyResult update_random_panel_volleys(BattleObject *obj, BattleObject *objectAddr) {
    PanelVolleyResult result;
    u32 volleysFired, volleyCount;

    result.objectAddr = (uintptr_t)objectAddr;

    if (obj->CurPhase == 0) {
        /* first frame: fire the first volley right away */
        obj->CurPhase = PHASE_RUNNING_sub_80C79BC;
    } else {
        u32 halfDelay = obj->Timer2 >> 1;
        u32 timer;

        /* highlight the targeted panels during the first half of the delay */
        if (obj->Timer >= halfDelay) {
            call_battle_highlightObjectPanelGroup(objectAddr);
        }

        timer = obj->Timer;
        obj->Timer = timer - 1;
        if (timer != 0) {
            /* still waiting: flags of timer - 1 */
            result.status = timer - 1;
            return result;
        }
    }

    volleysFired = obj->Param3;
    volleyCount = obj->Param2;
    if (volleysFired < volleyCount) {
        u32 picked = call_object_pickRandomTargetPanels(objectAddr);
        result.objectAddr = picked;

        volleysFired = obj->Param3;
        obj->Param3 = volleysFired + 1;

        result.status = obj->Timer2;
        obj->Timer = result.status;

        /* flags of the volley counter increment */
    } else {
        /* all volleys fired: move on to the next action */
        *(u16 *)&obj->Param3 = 0; /* the counter is cleared as a halfword */
        obj->CurAction = ACTION_AFTER_LAST_VOLLEY;
        obj->CurPhaseAndPhaseInitialized = 0;

        result.status = 0;
        /* zero result with carry set, no overflow (1 + -1) */
    }
    return result;
}

/* battleObject_tickRandomPanelVolleys_80C79BC(r5 = battle object) */
Next battleObject_tickRandomPanelVolleys_80C79BC(void) {
    PanelVolleyResult result = update_random_panel_volleys(G(BattleObject, R5), G(BattleObject, R5));
    R5 = result.objectAddr;
    RETURN_TO_CALLER();
}

/* ── battle_aiHookForcedActionOnHitElement ── */
/* Wrapper result struct (no wrappers in this part). */

enum {
    AI_DATA_ATTACK_VARS = 0xA0, /* offset of the attack variables in the AI data */
    ATTACK_STEP_FORCING = 0x14, /* attack step that forces the reaction */
    FORCED_ACTION = 8
};

/* The AI data, layout as this function uses it: only the attack variables. */
typedef struct {
    u8 pad_00[AI_DATA_ATTACK_VARS];
    AIAttackVars AttackVars;
} ForcedActionAIData;

/* If the related object was hit by the forcing element, switch this battle object
 * to the forced action and restart its phase. */
void force_action_on_attack_step(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    ForcedActionAIData *aiData = (ForcedActionAIData *)related->AIDataPtr;

    if (aiData->AttackVars.AttackStep == ATTACK_STEP_FORCING) {
        object->CurAction = FORCED_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* Takes the battle object; produces no results. */
Next battle_aiHookForcedActionOnHitElement(void) {
    force_action_on_attack_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectTimedRepeatPhase ── */
void spawn_thunderbolts_on_queued_panels(BattleObject *object, u32 spawnArg3);

enum {
    THUNDERBOLT_PHASE_REPEATING = 4,
    THUNDERBOLT_INTERVAL = 0x12 /* frames loaded into the timer between volleys */
};

/* Timed repeat phase of a battle object: each time the timer runs out, strike the queued panels
 * with thunderbolts, Param2 times in total (Param3 counts them), then destroy the object.
 * spawnArg is passed on unchanged to the thunderbolt spawner. */
void timed_repeat_phase(BattleObject *object, u32 spawnArg) {
    if (object->CurPhase == 0) {
        /* first frame: start the countdown to the first volley */
        object->CurPhase = THUNDERBOLT_PHASE_REPEATING;
        object->Timer = THUNDERBOLT_INTERVAL;
        return;
    }

    if (object->Timer-- != 0) {
        return;
    }

    if (object->Param3 < object->Param2) {
        spawn_thunderbolts_on_queued_panels(object, spawnArg);

        /* count the volley and restart the countdown */
        object->Param3++;
        object->Timer = THUNDERBOLT_INTERVAL;
    } else {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_objectTimedRepeatPhase(r3 = spawner argument, r5 = battle object) */
Next battle_objectTimedRepeatPhase(void) {
    /* the thunderbolt spawner's register code does not keep these, the original does */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    timed_repeat_phase(G(BattleObject, R5), R3);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_destroyUnlinkRelated2 ── */
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* The first word of a related object, layout as this function uses it: a link back to its owner. */
typedef struct {
    BattleObject *BackLink;
} RelatedObjectLink;

/* Destroy a battle object. If its second related object still has a link back to this one
 * in its header word, clear that link first so it isn't left pointing at a freed object. */
void destroy_and_unlink_related2(BattleObject *object) {
    RelatedObjectLink *related = (RelatedObjectLink *)object->RelatedObject2Ptr;

    if (related->BackLink == object) {
        related->BackLink = NULL;
    }

    release_battle_object_object_genericDestroy(object);
}

/* battle_destroyUnlinkRelated2(r5 = battle object) */
Next battle_destroyUnlinkRelated2(void) {
    destroy_and_unlink_related2(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedElementObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define LINKED_ELEMENT_OBJECT_TYPE3_ID 0x1b
#define LINKED_ELEMENT_OBJECT_FLAG     0x10

/* What the function leaves behind for its caller. It depends on whether the object could be spawned. */

/* Spawn a type 3 battle object of the given element, link it to its parent object,
 * and record it in the owner's slot. Does nothing more if no object could be spawned.
 * spawn_x/y/z/param are handed to the spawner; spawn_y also carries the element.
 * unused_arg only matters as a leftover value when the spawn fails. */
struct linked_spawn_leftovers spawn_linked_element_object(u32 unused_arg, u32 spawn_x, u32 spawn_y, u32 spawn_z,
                                                          u32 spawn_param, BattleObject *parent, u32 damage,
                                                          BattleObject **owner_slot) {
    BattleObject *object = spawn_type3(LINKED_ELEMENT_OBJECT_TYPE3_ID, spawn_x, spawn_y, spawn_z, spawn_param).object;

    /* On failure the first three arguments are handed back, each one place further on. */
    if (object == NULL) {
        return (struct linked_spawn_leftovers){unused_arg, spawn_x, spawn_y};
    }

    object->Element = spawn_y;
    object->RelatedObject1Ptr = parent;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    /* Take the parent's alliance and facing direction. */
    u16 alliance_and_flip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = alliance_and_flip;

    /* Link both ways: the object remembers the owner's slot, and the slot holds the object. */
    object->RelatedObject2Ptr = (BattleObject *)owner_slot;
    *owner_slot = object;

    u8 flags = object->Flags | LINKED_ELEMENT_OBJECT_FLAG;
    object->Flags = flags;
    return (struct linked_spawn_leftovers){LINKED_ELEMENT_OBJECT_FLAG, flags, alliance_and_flip};
}

Next battle_spawnLinkedElementObject(void) {
    u32 parent = R5;
    struct linked_spawn_leftovers left =
        spawn_linked_element_object(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(BattleObject *, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── object_pickRandomTargetPanels ── */
PositiveRngResult step_positive_rng(void);
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);

enum {
    MODE_SINGLE_PANEL = 1,       /* Param2: pick exactly one panel */
    MODE_FEWER_PANELS = 3,       /* Param2: roll the amount from the first half of the table */
    COUNT_ROLLS = 8,             /* weighted entries in each half of the amount table */
    PICKED_LIST_CAPACITY = 0x14, /* room in the chosen-panel list */
    PICKED_COUNT_SLOTS = 5,      /* per-Param3 panel counts */
    PANEL_BUFFER_SIZE = 0x18     /* candidate panels of one search */
};

/* Chosen target panels of an attack object, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x60];
    u8 Panels[PICKED_LIST_CAPACITY]; /* byte list of chosen target panels */
    u8 Counts[PICKED_COUNT_SLOTS];   /* number of panels chosen, indexed by Param3 */
} PickedPanelsRecord;

/* Append one panel to the object's chosen-panel list; returns the list slot it went into. */
static u32 append_target_panel(BattleObject *obj, u8 panel) {
    PickedPanelsRecord *record = (PickedPanelsRecord *)obj;
    u32 slot = obj->ExtraByte79; /* next free slot in the chosen-panel list */

    record->Panels[slot] = panel;
    obj->ExtraByte79 = slot + 1;
    return slot;
}

/* Choose random target panels for an attack object.
 * Param2 == 1 picks a single panel; otherwise several distinct panels are picked,
 * with the amount rolled from a weighted table (Param2 == 3 uses the first half). */
PickTargetsResult pick_random_target_panels(BattleObject *obj) {
    PickedPanelsRecord *record = (PickedPanelsRecord *)obj;
    u8 mode = obj->Param2;
    u32 wanted = 0;
    const Rec_byte_80C7B64 *filter;
    u8 panels[PANEL_BUFFER_SIZE];

    if (mode != MODE_SINGLE_PANEL) {
        u32 table_base = (mode == MODE_FEWER_PANELS) ? 0 : COUNT_ROLLS;
        u32 roll = step_positive_rng().value & (COUNT_ROLLS - 1);
        wanted = target_panel_amounts[table_base + roll];
        filter = &byte_80C7B64[obj->Alliance];
    } else {
        filter = &byte_80C7B78[obj->Alliance];
    }

    u32 required = filter->unk_00;
    u32 forbidden = filter->unk_04;
    u32 found = get_other_panels_filtered(required, forbidden, obj, panels);

    /* leftover values handed back with the result; they change once a panel is picked */
    u32 last_offset = 0;
    u32 total_or_required = required;
    u32 slot_or_forbidden = forbidden;

    if (found != 0) {
        u32 picked;
        u32 slot;

        if (mode != MODE_SINGLE_PANEL) {
            /* shuffle the candidates, then take the first few */
            shuffle_byte_list_ShuffleByteList_PrimaryRNG(panels, found, found);
            picked = 0;
            do {
                slot = append_target_panel(obj, panels[picked]);
                picked++;
            } while (picked < wanted && picked < found);
        } else {
            /* take one candidate at random */
            u32 index = step_positive_rng().value % found;
            slot = append_target_panel(obj, panels[index]);
            picked = 1;
        }
        record->Counts[obj->Param3] = picked;

        last_offset = offsetof(PickedPanelsRecord, Counts);
        total_or_required = slot + 1;
        slot_or_forbidden = (uintptr_t)&record->Panels[slot];
    }

    return (PickTargetsResult){last_offset, total_or_required, slot_or_forbidden};
}

/* object_pickRandomTargetPanels(r5 = battle object) */
Next object_pickRandomTargetPanels(void) {
    u32 saved_r7 = R7;
    PickTargetsResult result = pick_random_target_panels(G(BattleObject, R5));
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_highlightObjectPanelGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_highlightObjectPanelGroup(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

/* Panel lists in the battle object's extra variables: all groups' panels are
 * packed back to back from PANEL_LIST, and PANEL_GROUP_SIZES holds the panel
 * count of each group. */
enum {
    PANEL_LIST = 0,           /* index into ExtraVars */
    PANEL_GROUP_SIZES = 0x14, /* index into ExtraVars */
    PANEL_X_MASK = 7,         /* column bits of a packed panel position */
    PANEL_Y_SHIFT = 4         /* row position in a packed panel position */
};

/* Highlight every panel of the group selected by Param3 (1-based).
 * Each list entry packs a panel position: X in bits 0-2, Y in the high nibble. */
void highlight_object_panel_group(BattleObject *object) {
    s32 group = object->Param3 - 1;
    s32 panelCount = object->ExtraVars[PANEL_GROUP_SIZES + group];

    /* The group's panels start after those of all earlier groups. */
    u32 firstPanel = 0;
    for (s32 i = 0; i < object->Param3 - 1; i++) {
        firstPanel += object->ExtraVars[PANEL_GROUP_SIZES + i];
    }

    /* At least one panel is always highlighted, even if the count is zero. */
    s32 i = 0;
    do {
        u32 panel = object->ExtraVars[PANEL_LIST + firstPanel + i];
        call_object_highlightPanel_battle_highlightObjectPanelGroup(panel & PANEL_X_MASK, panel >> PANEL_Y_SHIFT);
        i++;
    } while (i < panelCount);
}

/* battle_highlightObjectPanelGroup(r5 = battle object)
 * r1-r3 are left as the last object_highlightPanel call set them. */
Next battle_highlightObjectPanelGroup(void) {
    highlight_object_panel_group(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnThunderboltsOnQueuedPanels ── */
thunderbolt_spawn_result spawn_thunderbolt_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg3, u32 spawn_arg4,
                                                  BattleObject *source, BattleObject *source_address, u32 damage);

/* Layout of the thunderbolt queue in the object's ExtraVars */
enum {
    QUEUED_PANELS_INDEX = 0, /* one byte per panel: x in the low 3 bits, y in the high nibble */
    WAVE_SIZES_INDEX = 0x14, /* number of panels in each wave */
    PANEL_X_MASK_battle_spawnThunderboltsOnQueuedPanels = 7,
    PANEL_Y_SHIFT_battle_spawnThunderboltsOnQueuedPanels = 4
};

/* Spawn a thunderbolt on every queued panel of the current wave (selected by Param3).
 * spawnArg3 is handed to the spawner; the value each spawn returns in its place feeds the next one. */
void spawn_thunderbolts_on_queued_panels(BattleObject *object, u32 spawnArg3) {
    s32 waveSize = object->ExtraVars[WAVE_SIZES_INDEX + object->Param3];

    /* The current wave's panels start after those of all earlier waves */
    u32 firstPanel = 0;
    for (s32 wave = 0; wave < object->Param3; wave++) {
        firstPanel += object->ExtraVars[WAVE_SIZES_INDEX + wave];
    }

    /* A wave always spawns at least one thunderbolt */
    s32 i = 0;
    do {
        u32 panel = object->ExtraVars[QUEUED_PANELS_INDEX + firstPanel + i];
        u32 panelX = panel & PANEL_X_MASK_battle_spawnThunderboltsOnQueuedPanels;
        u32 panelY = panel >> PANEL_Y_SHIFT_battle_spawnThunderboltsOnQueuedPanels;
        u32 element = object->Element;
        u32 damage = object->DamageAndStaminaDamageCounterDisabler;

        thunderbolt_spawn_result spawned =
            spawn_thunderbolt_object(panelX, panelY, element, spawnArg3, 0, object, object, damage);

        spawnArg3 = spawned.alliance;
        i++;
    } while (i < waveSize);
}

/* battle_spawnThunderboltsOnQueuedPanels(r3 = spawner argument, r5 = battle object) */
Next battle_spawnThunderboltsOnQueuedPanels(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    spawn_thunderbolts_on_queued_panels(G(BattleObject, R5), R3);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── t3_0x1c_80C7C18 ── */
void panelShaker_init(BattleObject *object);
void update_object_collisions(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/*
 * t3_0x1c_80C7C18 — one step of the panel shaker battle object.
 *
 * Runs the handler for the object's current state (init, collision update or
 * destroy), then always refreshes the object's sprite with the update that
 * also works while the object's logic is paused. The palette record, last
 * value, carry and overflow are handed on to that sprite update.
 */
static void battle_object_state_step(BattleObject *object, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        panelShaker_init(object);
        break;
    case CUR_STATE_UPDATE: /* panel shaker state update */
        update_object_collisions(object);
        break;
    case CUR_STATE_DESTROY: /* panel shaker state destroy */
        destroy_and_report_slot_release(object);
        break;
    default:
        break; /* past the state table: out of domain */
    }

    step_paused_sprite(object);
}

Next t3_0x1c_80C7C18(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    u32 return_address = LR; /* the original saves lr with push and restores it with pop {pc} */
    u32 object = R5;
    battle_object_state_step(G(BattleObject, object), CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    LR = return_address;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_panelShaker_init_80C7C3C ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    PANEL_SHAKER_SPRITE_LOAD_FLAGS = 0x80,
    PANEL_SHAKER_SPRITE_CATEGORY = 0x14,
    PANEL_SHAKER_SPRITE_INDEX = 0x14,
    PANEL_SHAKER_PARALYZING_SELF_TYPE = 0xA, /* collision type flags when Param1 == 1 */
    PANEL_SHAKER_NORMAL_SELF_TYPE = 4,       /* collision type flags otherwise */
    PANEL_SHAKER_TARGET_TYPE = 5,
    PANEL_SHAKER_HIT_MODIFIER = 3,
    PANEL_SHAKER_PARALYSIS_STATUS = 0x10,
    PANEL_SHAKER_HIT_EFFECT = 3,
    PANEL_SHAKER_SHAKE_SOUND = 0x12E
};

/* Initialize a panel-shaker battle object: position, sprite, animation,
 * collision box and state. */
void panelShaker_init(BattleObject *object) {
    set_coordinates_from_panels(object);
    object->Z16 = 0;

    load_object_sprite_sprite_load(PANEL_SHAKER_SPRITE_LOAD_FLAGS, PANEL_SHAKER_SPRITE_CATEGORY,
                                   PANEL_SHAKER_SPRITE_INDEX, (ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start the first animation with palette 0. */
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_palette(0, (ObjectHeader *)object);

    /* Mirror the object's facing onto the sprite. */
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    /* Without a free collision slot the object is released. */
    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }

    /* The Param1 == 1 variant uses another collision type and paralyzes. */
    if (object->Param1 == 1) {
        setup_collision_data(collision, object, object, PANEL_SHAKER_PARALYZING_SELF_TYPE, PANEL_SHAKER_TARGET_TYPE,
                             PANEL_SHAKER_HIT_MODIFIER);
        set_collision_status_effect(PANEL_SHAKER_PARALYSIS_STATUS, object);
    } else {
        setup_collision_data(collision, object, object, PANEL_SHAKER_NORMAL_SELF_TYPE, PANEL_SHAKER_TARGET_TYPE,
                             PANEL_SHAKER_HIT_MODIFIER);
    }

    set_collision_hit_effect(object, PANEL_SHAKER_HIT_EFFECT);
    present_collision_data(object);

    /* Only the sound id is chosen here; the second argument carries nothing for this object. */
    play_sound_effect(PANEL_SHAKER_SHAKE_SOUND, 0);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_panelShaker_init_80C7C3C(r5 = object, r8, r10) -> r5 r8 r10 (preserved) */
Next battleObject_panelShaker_init_80C7C3C(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    panelShaker_init(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_updateObjectCollisions ── */
/* battle_updateObjectCollisions: 080C7CC0-080C7D08 */

void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 object_tick_collision_highlight(BattleObject *obj);

enum {
    /* the only action with a collision handler: the collision highlight tick */
    ACTION_COLLISION_HIGHLIGHT = 0,
};

/* Per-frame collision update of a battle object. */
void update_object_collisions(BattleObject *object) {
    /* Resolve the last collision: remove its data and spawn the hit effect. */
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        /* Battle over: clear the collision region and mark the object for destruction. */
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Clear the collision region if something collided with the object. */
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    if (battle_time_stop_flag() == 0) {
        /* Time is not stopped: run the collision handler of the current action.
         * Actions past the end of the handler table do not occur here. */
        if (object->CurAction == ACTION_COLLISION_HIGHLIGHT) {
            object_tick_collision_highlight(object);
        }
    }

    present_collision_data(object);
}

Next battle_updateObjectCollisions(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_object_collisions(G(BattleObject, object));
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_tickCollisionHighlight_80C7D08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_sub_80C7D08(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_sub_80C7D08(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

/* Highlight the object's panel until its lifetime expires. */
u32 object_tick_collision_highlight(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->Timer = BATTLE_OBJECT_TIMER_FIFTEEN_FRAME_WAIT;
        obj->Timer2 = BATTLE_OBJ_TIMER2_WAIT_DELAY;
        return BATTLE_OBJECT_PHASE_WAIT;
    }

    /* A hit removes the object from its collision region. */
    if (obj->CollisionDataPtr->FlagsFromCollision != 0) {
        call_object_clearCollisionRegion_sub_80C7D08(obj);
    }

    u32 result = call_object_highlightPanel_sub_80C7D08(obj->PanelX, obj->PanelY);

    /* Stop collision detection when the short timer expires. */
    s32 collision_time = obj->Timer2 - 1;
    obj->Timer2 = collision_time;
    if (collision_time <= 0) {
        result = call_object_clearCollisionRegion_sub_80C7D08(obj);
    }

    /* Destroy the object when its highlight ends. */
    s32 lifetime = obj->Timer - 1;
    obj->Timer = lifetime;
    if (lifetime <= 0) {
        result = call_object_clearCollisionRegion_sub_80C7D08(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return result;
}

/* battle_tickCollisionHighlight_80C7D08(r5 = battle object pointer) -> r1 */
Next battle_tickCollisionHighlight_80C7D08(void) {
    R1 = object_tick_collision_highlight(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnThunderboltObject_80C7D50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 object_address;
    BattleObject *object;
} call_object_spawnType3_result_spawnThunderboltObject_80C7D50;
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType3 calls its typed function spawn_type3 directly (C values, no guest registers) */
static inline call_object_spawnType3_result_spawnThunderboltObject_80C7D50
call_object_spawnType3_spawnThunderboltObject_80C7D50(u32 index, u32 x, u32 y, u32 z, u32 params) {
    SpawnedBattleObject result = spawn_type3(index, x, y, z, params);
    return (call_object_spawnType3_result_spawnThunderboltObject_80C7D50){(u32)(uintptr_t)result.object, result.object};
}

#define THUNDERBOLT_TYPE        0x1C
#define THUNDERBOLT_HEADER_FLAG 0x10

/* Spawn a thunderbolt on the target panel and inherit the attacker's alliance. */
thunderbolt_spawn_result spawn_thunderbolt_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg3, u32 spawn_arg4,
                                                  BattleObject *source, BattleObject *source_address, u32 damage) {
    call_object_spawnType3_result_spawnThunderboltObject_80C7D50 spawned =
        call_object_spawnType3_spawnThunderboltObject_80C7D50(THUNDERBOLT_TYPE, panel_y, element, spawn_arg3,
                                                              spawn_arg4);

    BattleObject *bolt = spawned.object;

    /* A full object pool leaves the panel coordinates and element intact. */
    if (bolt == NULL) {
        return (thunderbolt_spawn_result){.object_address = 0,
                                          .flag_mask = panel_x,
                                          .header_flags = panel_y,
                                          .alliance = element,
                                          .source_address = source_address,
                                          .condition_value = 0};
    }

    bolt->PanelX = panel_x;
    bolt->PanelY = panel_y;
    bolt->Element = element;
    bolt->DamageAndStaminaDamageCounterDisabler = damage;

    u32 alliance = source->AllianceAndDirectionFlip;
    bolt->AllianceAndDirectionFlip = alliance;

    ObjectHeader *header = (ObjectHeader *)bolt;
    u32 flags = header->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    header->Flags = flags;

    return (thunderbolt_spawn_result){.object_address = spawned.object_address,
                                      .flag_mask = THUNDERBOLT_HEADER_FLAG,
                                      .header_flags = flags,
                                      .alliance = alliance,
                                      .source_address = source_address,
                                      .condition_value = flags};
}

Next spawnThunderboltObject_80C7D50(void) {
    thunderbolt_spawn_result result =
        spawn_thunderbolt_object(R0, R1, R2, R3, R4, G(BattleObject, R5), G(BattleObject, R5), R6);
    R1 = result.flag_mask;
    R3 = result.alliance;
    R5 = (u32)(uintptr_t)result.source_address;
    RETURN_TO_CALLER();
}

/* ── t3_0x1e_80C7F40 ── */
/* the handlers of off_80C7F58 (typed functions, called directly) */
void init_object_80C7F64(BattleObject *object);
void process_collision_hit(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x1e_80C7F40(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of type-3 object 0x1E: dispatch on CurState, then update its sprite
 * (the paused-aware variant). The state handlers keep the object pointer intact.
 * Returns the object address as the sprite update leaves it. */
static u32 t3_0x1e_update(BattleObject *obj) {
    u32 state = obj->CurState; /* byte offset into the pointer table */
    u32 sprite_result;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_object_80C7F64(obj);
        break;
    case CUR_STATE_UPDATE:
        process_collision_hit(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf746b500) */
        break;
    }
    sprite_result = call_object_updateSpritePaused_t3_0x1e_80C7F40(obj);
    return sprite_result;
}

/* t3_0x1e_80C7F40(r5 = battle object); registers and flags are left as the sprite update sets them */
Next t3_0x1e_80C7F40(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = t3_0x1e_update(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_80C7F64 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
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
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);

enum {
    SPAWN_FRONT_OFFSET = 0x88, /* X16 nudge toward the object's front */

    SPAWN_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80C7F64 = 0x80, /* sprite this object loads */
    SPAWN_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80C7F64 = 0x10,
    SPAWN_SPRITE_INDEX_battleObject_initSpriteAndCollision_80C7F64 = 0x12,

    SPAWN_COLLISION_SELF_TYPE_battleObject_initSpriteAndCollision_80C7F64 = 4, /* collision setup of this object */
    SPAWN_COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80C7F64 = 5,
    SPAWN_COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80C7F64 = 3,
    SPAWN_COLLISION_REGION = 8,
    SPAWN_COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollision_80C7F64 = 0xFF
};

/* Init state of a battle object: position it slightly ahead of its panel, set up its
 * shadowless sprite and collision, then advance to the update state.
 * The object frees itself if no collision data can be allocated. */
void init_object_80C7F64(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    /* Position: on the panel, at ground height, shifted forward */
    set_coordinates_from_panels(object);
    object->Z16 = 0;
    u32 frontDirection = front_direction_of(object).facing_multiplier;
    u32 x = object->X16;
    object->X16 = frontDirection * SPAWN_FRONT_OFFSET + x;

    /* Sprite: load, make visible, start animation 0 facing the right way */
    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80C7F64,
                                   SPAWN_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80C7F64,
                                   SPAWN_SPRITE_INDEX_battleObject_initSpriteAndCollision_80C7F64, header);
    set_sprite_no_shadow(header);
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    /* Collision */
    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }

    u32 frozenSelfFlags = SPAWN_COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80C7F64;
    setup_collision_data_reporting_frozen_flags(
        collision, object, object, SPAWN_COLLISION_SELF_TYPE_battleObject_initSpriteAndCollision_80C7F64,
        SPAWN_COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80C7F64,
        SPAWN_COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80C7F64, &frozenSelfFlags);
    set_collision_region_object_setCollisionRegion(object, SPAWN_COLLISION_REGION);
    set_collision_hit_effect(object, SPAWN_COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollision_80C7F64);
    present_collision_data(object);

    /* writes state, action, phase and phase-initialized at once */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initSpriteAndCollision_80C7F64(void) {
    u32 saved_r4 = R4;
    init_object_80C7F64(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_processCollisionHit ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
TimedLifeResult run_timed_life(BattleObject *object, bool overflow);

enum {
    OWNER_ACTION_KEEPS_HIT = 0xB, /* related object's action in which the collision stays alive */
    HIT_ACTION_TIMED_LIFE = 0     /* byte offset of the timed-life handler among the hit actions */
};

/* Remove the object's collision and mark the object to be destroyed. */
static void destroy_hit_object_object_processCollisionHit(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Handle a collision object that has hit: spawn the hit effect, then either destroy
 * the object or, while its related object is in the keep-alive action, keep running it. */
void process_collision_hit(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        destroy_hit_object_object_processCollisionHit(object);
        return;
    }

    CollisionData *collisionData = object->CollisionDataPtr;
    if (collisionData->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    BattleObject *relatedObject = object->RelatedObject1Ptr;
    if (relatedObject->CurAction != OWNER_ACTION_KEEPS_HIT) {
        destroy_hit_object_object_processCollisionHit(object);
        return;
    }

    /* Frozen during time stop. */
    if (battle_time_stop_flag() != 0) {
        return;
    }

    /* The per-action handler leaves the value that the collision refresh takes. */
    switch (object->CurAction) {
    case HIT_ACTION_TIMED_LIFE:
        run_timed_life(object, false);
        break;
    default: /* outside the action table: does not occur */
        break;
    }

    present_collision_data(object);
}

/* object_processCollisionHit(r5 = battle object) */
Next object_processCollisionHit(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    u32 returnAddress = LR;
    process_collision_hit(G(BattleObject, R5));
    LR = returnAddress;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_runTimedLife ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_object_runTimedLife(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

static const u32 SIGNED_ADD_LIMIT = 0x7FFFFFFF;
static const u32 UNSIGNED_ADD_LIMIT = 0xFFFFFFFF;

/* Preserve overflow while clearing carry on the first frame. */
static void flag_addends_keep_overflow(TimedLifeResult *result, bool overflow) {
    result->carryAddend1 = overflow ? SIGNED_ADD_LIMIT : 0;
    result->carryAddend2 = overflow ? 1 : 0;
}

/* Reproduce the carry from decrementing the timer, with no overflow. */
static void flag_addends_carry_only(TimedLifeResult *result, bool carry) {
    result->carryAddend1 = carry ? UNSIGNED_ADD_LIMIT : 0;
    result->carryAddend2 = carry ? 1 : 0;
}

/* Load the selected lifetime on the first frame, then count down to destruction. */
TimedLifeResult run_timed_life(BattleObject *object, bool overflow) {
    TimedLifeResult result;

    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

        u32 lifetimeIndex = object->Param1;
        u32 lifetime = byte_80C8068[lifetimeIndex];
        object->Timer = lifetime;

        result.timerOrState = lifetime;
        result.tableOrCollisionAddress = A_byte_80C8068;
        result.zeroSignValue = lifetimeIndex * sizeof(*byte_80C8068);
        flag_addends_keep_overflow(&result, overflow);
        return result;
    }

    /* Remove the object from its collision region after a hit. */
    CollisionData *collision = object->CollisionDataPtr;
    result.tableOrCollisionAddress = (uintptr_t)collision;
    if (collision->FlagsFromCollision != 0) {
        result.tableOrCollisionAddress = call_object_clearCollisionRegion_object_runTimedLife(object);
    }

    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;
    flag_addends_carry_only(&result, timer != 0);
    result.timerOrState = remaining;

    /* Expiration clears the collision region even if a hit already cleared it. */
    if ((s32)remaining <= 0) {
        result.tableOrCollisionAddress = call_object_clearCollisionRegion_object_runTimedLife(object);
        result.timerOrState = CUR_STATE_DESTROY;
        object->CurStateActionPhaseAndPhaseInitialized = result.timerOrState;
    }

    result.zeroSignValue = result.timerOrState;
    return result;
}

Next object_runTimedLife(void) {
    TimedLifeResult result = run_timed_life(G(BattleObject, R5), OVERFLOW_FLAG());
    R1 = result.tableOrCollisionAddress;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj1E ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_OBJ1E_INDEX = 0x1E /* type-3 battle object spawned here */
};

/* Spawn type-3 object 0x1E for `parent` on the given panel, with the given element and damage.
 * The new object takes the parent's alliance and facing.
 * Returns the new object's header flags and the facing it took. If no object slot is free,
 * nothing is written and the panel Y and element are returned in their place. */
SpawnObj1EResult spawn_obj1e(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                             u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(SPAWN_OBJ1E_INDEX, panelY, element, spawnArg3, spawnArg4);
    BattleObject *object;
    u32 facing, flags;

    if (spawned.object == NULL) {
        return (SpawnObj1EResult){panelY, element};
    }

    object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    facing = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = facing;

    flags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = flags;

    return (SpawnObj1EResult){flags, facing};
}

/* battle_spawnObj1E(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawn arguments,
 *                   r5 = parent object, r6 = damage word) */
Next battle_spawnObj1E(void) {
    u32 parent = R5;
    SpawnObj1EResult result = spawn_obj1e(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R2 = result.r2;
    R5 = parent; /* the caller keeps its own object */
    RETURN_TO_CALLER();
}

/* ── t3_0x64_80D0D7C ── */
/* the handlers of off_80D0DA0 (typed functions, called directly) */
void spawn_object_init_state(BattleObject *object);
void update_hitbox_object_80D0E14(BattleObject *object, u32 sound_param);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* sprite update routines */
void step_paused_sprite(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of type-3 object 0x64: run the current state (init, main, destroy),
 * then advance its sprite. A nonzero Param1 selects the timestop sprite update
 * instead of the normal pause-aware one. */
static void update_t3_object_0x64(BattleObject *object, u32 palette_record, u32 last_value, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        spawn_object_init_state(object);
        break;
    case CUR_STATE_UPDATE:
        update_hitbox_object_80D0E14(object, 0);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }

    /* Param1 is read after the handler, which may have just set it */
    if (object->Param1 == 0) {
        step_paused_sprite(object);
    } else {
        ObjectHeader *header = (ObjectHeader *)object;

        advance_sprite_timestop(header, header, object, palette_record, last_value, carry, overflow);
    }
}

/* t3_0x64_80D0D7C(battle object in the object register) */
Next t3_0x64_80D0D7C(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_t3_object_0x64(G(BattleObject, object), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_spawnInitState ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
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
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    SPAWN_SPRITE_LOAD_FLAGS_object_spawnInitState = 0x80,
    SPAWN_SPRITE_CATEGORY_object_spawnInitState = 0x14,
    SPAWN_SPRITE_INDEX_object_spawnInitState = 0x14,
    SPAWN_COLLISION_SELF_TABLE = 0xA, /* collision-type flags of the object itself */
    SPAWN_COLLISION_TARGET_TABLE = 5, /* collision-type flags of what it can hit */
    SPAWN_COLLISION_HIT_MODIFIER_object_spawnInitState = 3,
    SPAWN_COLLISION_HIT_EFFECT_object_spawnInitState = 3
};

/* First-frame setup of a battle object: place it on its panel, load and pose
 * its sprite, then register its collision data. If no collision data can be
 * allocated, the object is freed instead. */
void spawn_object_init_state(BattleObject *object) {
    set_coordinates_from_panels(object);
    object->Z16 = BATTLE_OBJ_Z16_INACTIVE;

    /* load the sprite, without a shadow */
    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS_object_spawnInitState,
                                   SPAWN_SPRITE_CATEGORY_object_spawnInitState,
                                   SPAWN_SPRITE_INDEX_object_spawnInitState, (ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);

    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* start on animation 0 with palette 0, facing the object's way */
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_palette(0, (ObjectHeader *)object);
    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    CollisionData *collisionData = create_collision_data(object).data;
    if (collisionData == NULL) {
        /* out of collision slots: give the object back */
        release_battle_object_memory(object);
        return;
    }

    u32 frozenSelfFlags = SPAWN_COLLISION_TARGET_TABLE;
    setup_collision_data_reporting_frozen_flags(collisionData, object, object, SPAWN_COLLISION_SELF_TABLE,
                                                SPAWN_COLLISION_TARGET_TABLE,
                                                SPAWN_COLLISION_HIT_MODIFIER_object_spawnInitState, &frozenSelfFlags);
    set_collision_hit_effect(object, SPAWN_COLLISION_HIT_EFFECT_object_spawnInitState);
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    /* advance to the update state (also resets action, phase and phase init) */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next object_spawnInitState(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    spawn_object_init_state(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_runPanelActionOnCollision_80D0E14 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 update_panel_highlight_wait(BattleObject *object, u32 accumulator);
sub_80D0E9E_result sub_80D0E9E_update(u32 sound_param, BattleObject *obj);

/* CurAction values: byte offsets into the handler table off_80D0E5C. */
enum { ACTION_HIGHLIGHT_WAIT = 0, ACTION_PANEL_HIT = 4 };

/* Per-frame step of a panel-bound battle object: refresh its collision, then
 * either destroy it (nonzero battle check) or run its current action. */
void update_hitbox_object_80D0E14(BattleObject *object, u32 sound_param) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    /* Objects with Param1 == 0 freeze during time stop. */
    if (object->Param1 == 0 && battle_time_stop_flag() != 0) {
        return;
    }

    u32 action = object->CurAction;
    u32 handler = off_80D0E5C[action / sizeof(*off_80D0E5C)];
    switch (action) {
    case ACTION_HIGHLIGHT_WAIT: {
        /* the word the handler leaves becomes the new collision accumulator */
        update_panel_highlight_wait(object, handler);
        break;
    }
    case ACTION_PANEL_HIT:
        sub_80D0E9E_update(sound_param, object);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    present_collision_data(object);
}

Next battleObject_runPanelActionOnCollision_80D0E14(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_hitbox_object_80D0E14(G(BattleObject, R5), R2);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_updatePanelHighlightWait ── */
highlight_result highlight_panel(u32 panel, u32 arg1);

enum {
    HIGHLIGHT_WAIT_PHASE = 4,     /* CurPhase value once the wait has been set up */
    HIGHLIGHT_WAIT_FRAMES = 0x14, /* length of the wait */
    HIGHLIGHT_BLINK_BIT = 4,      /* the panel is lit while this bit of the frame counter is clear */
    ACTION_AFTER_HIGHLIGHT_WAIT = 4
};

/* Blink the highlight on the object's panel for 0x14 frames, then move on to the next action.
 * Returns the next collision accumulator, which the caller stores: the phase or the highlight result,
 * or the accumulator passed in on frames that write neither. */
u32 update_panel_highlight_wait(BattleObject *object, u32 accumulator) {
    if (object->CurPhase == 0) {
        object->CurPhase = HIGHLIGHT_WAIT_PHASE;
        object->Timer = HIGHLIGHT_WAIT_FRAMES;
        object->Timer2 = 0;
        return HIGHLIGHT_WAIT_PHASE;
    }

    object->Timer2++;
    if ((object->Timer2 & HIGHLIGHT_BLINK_BIT) == 0) {
        accumulator = highlight_panel(object->PanelX, object->PanelY).highlighted;
    }

    s32 remaining = object->Timer - 1;
    object->Timer = remaining;
    if (remaining <= 0) {
        object->CurAction = ACTION_AFTER_HIGHLIGHT_WAIT;
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return accumulator;
}

/* object_updatePanelHighlightWait(r1 = collision accumulator, r5 = battle object) -> r1 */
Next object_updatePanelHighlightWait(void) {
    R1 = update_panel_highlight_wait(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPanelHit_80D0E9E ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
u32 spawn_dimming_regions_around(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum { PANEL_HIT_COLLISION_REGION = 1, PANEL_HIT_SOUND = 0x12E };

/* First phase: arm the hitbox, play the sound, start both timers and
 * apply the variant selected by Param1. */
static sub_80D0E9E_result sub_80D0E9E_init(u32 sound_param, BattleObject *obj) {
    obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
    u32 panel_flags_or_region = set_collision_region_object_setCollisionRegion(obj, PANEL_HIT_COLLISION_REGION);
    obj->Z16 = 0;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    play_sound_effect(PANEL_HIT_SOUND, sound_param);
    obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    obj->Timer2 = BATTLE_OBJ_TIMER2_CHIP_PANEL_CHECK_LATE;

    /* variant 0 cracks the panel the object is on */
    if (obj->Param1 == 0) {
        panel_flags_or_region = crack_panel_object_crackPanel(obj->PanelX, obj->PanelY).panel_flags;
    }

    u32 variant = obj->Param1;
    if (variant == BATTLE_OBJECT_PARAM1_PANEL_BREAK) {
        panel_flags_or_region = spawn_dimming_regions_around(obj);
    }

    return (sub_80D0E9E_result){variant, panel_flags_or_region};
}

/* Later phases: drop the hitbox once it has hit something or its active time
 * (Timer2) is over, and destroy the object when its lifetime (Timer) ends. */
static sub_80D0E9E_result sub_80D0E9E_active(BattleObject *obj) {
    /* handed on to the caller: the collision data, or nothing once the region is cleared */
    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        collision = NULL;
    }

    s32 active_left = obj->Timer2 - 1;
    obj->Timer2 = active_left;
    if (active_left <= 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        collision = NULL;
    }

    s32 life_left = obj->Timer - 1;
    obj->Timer = life_left;

    u32 status = life_left;
    if (life_left <= 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        collision = NULL;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        status = CUR_STATE_DESTROY;
    }
    return (sub_80D0E9E_result){status, (uintptr_t)collision};
}

sub_80D0E9E_result sub_80D0E9E_update(u32 sound_param, BattleObject *obj) {
    if (obj->CurPhase == 0) {
        return sub_80D0E9E_init(sound_param, obj);
    }
    return sub_80D0E9E_active(obj);
}

Next battleObject_tickPanelHit_80D0E9E(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    sub_80D0E9E_result result = sub_80D0E9E_update(R2, G(BattleObject, R5));
    R1 = result.next_collision_accumulator;
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelHitChild_80D0F0C ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_HIT_CHILD_OBJECT_ID = 0x64, /* type-3 battle object spawned by this routine */
};

/* The leftover values the routine leaves behind.
 * Spawn succeeded: the flag bit, the new header flags, and the parent's alliance and facing flip.
 * Spawn failed: the panel X, panel Y and element that were passed in. */

/* Spawn the panel hit child object for `parent` at the given panel, with the given element.
 * It takes the caller's damage word and the parent's alliance and facing. */
u32 spawn_panel_hit_child(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, u32 damageWord,
                          const BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type3(PANEL_HIT_CHILD_OBJECT_ID, panelY, element, spawnZ, spawnParams);

    if (spawned.object == 0) {
        /* nothing spawned: hand back the arguments that were passed in */
        return element;
    }

    BattleObject *child = spawned.object;

    child->PanelX = panelX;
    child->PanelY = panelY;
    child->Element = element;
    child->DamageAndStaminaDamageCounterDisabler = damageWord;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    child->AllianceAndDirectionFlip = allianceAndFlip;

    u32 flags = child->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    child->Flags = flags;

    return allianceAndFlip;
}

Next battleObject_spawnPanelHitChild_80D0F0C(void) {
    u32 parent = R5;
    u32 result = spawn_panel_hit_child(R0, R1, R2, R3, R4, R6, G(BattleObject, parent));
    R3 = result;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnDimmingRegionsOnSurroundingPanels_80D0F32 ── */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

/* Extra fixed arguments the original passes to the dimming-region spawn. */
#define SPAWN_DIMMING_R4_FLAGS 0x0A050301u
#define SPAWN_DIMMING_R7_FLAGS 0x00001201u

enum { SURROUNDING_PANEL_COUNT = 8 };

/* (dx, dy) of the eight panels surrounding an object, in the order the game visits them
 * (the table at byte_80D0F74). */
static const s8 kSurroundingPanelOffsets[SURROUNDING_PANEL_COUNT][2] = {
    {-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1},
};

/* Spawn a dimming collision region on each panel around the object.
 * Returns the first auxiliary result of the last spawn, which the original leaves to its caller. */
u32 spawn_dimming_regions_around(BattleObject *object) {
    u32 lastSpawnAux = 0;
    for (u32 i = 0; i < SURROUNDING_PANEL_COUNT; i++) {
        u32 panelX = object->PanelX + kSurroundingPanelOffsets[i][0];
        u32 panelY = object->PanelY + kSurroundingPanelOffsets[i][1];
        u32 element = object->Element;
        u32 damageDisabler = object->DamageAndStaminaDamageCounterDisabler;
        DimmingRegionResult spawned = spawn_dimming_region(panelX, panelY, element, 0, SPAWN_DIMMING_R4_FLAGS, object,
                                                           damageDisabler, SPAWN_DIMMING_R7_FLAGS);
        lastSpawnAux = spawned.aux1;
    }
    return lastSpawnAux;
}

/* battle_spawnDimmingRegionsOnSurroundingPanels_80D0F32(r5 = object) -> r1 from the last spawn; r4, r6, r7 restored to
 * their entry values as the original's pop does. */
Next battle_spawnDimmingRegionsOnSurroundingPanels_80D0F32(void) {
    u32 entryR4 = R4, entryR6 = R6, entryR7 = R7;
    R1 = spawn_dimming_regions_around(G(BattleObject, R5));
    R4 = entryR4;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}
