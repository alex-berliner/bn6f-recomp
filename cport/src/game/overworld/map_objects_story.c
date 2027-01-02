/*
 * overworld/map_objects_story.c
 * Map objects of types 0x11 to 0x18, among them the crow of the lesson minigame.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── npc_runStateHandler ── */
void ow_initBeastEventActor_impl(OverworldMapObject *actor_ptr, Rec_get_dir_scale_mover *spawn_desc);
npc_guard_regs npc_update_guarded_body(u32 r4, OverworldMapObject *r5, Rec_get_dir_scale_mover *r6);
void cleanup_npc_after_cutscene(OverworldMapObject *npc);

/* The actor's state is a byte offset into the handler table. */
enum { STATE_INIT_npc_runStateHandler = 0, STATE_UPDATE_npc_runStateHandler = 4, STATE_CLEANUP = 8 };

/* Runs the handler for the actor's current state. Every handler works with the
 * record at unk_2000B40, whose address is returned for the caller. */
static u32 npc_run_state_handler(OverworldMapObject *actor, u32 carried_value) {
    switch (actor->CurState) {
    case STATE_INIT_npc_runStateHandler:
        ow_initBeastEventActor_impl(actor, (Rec_get_dir_scale_mover *)&unk_2000B40);
        break;
    case STATE_UPDATE_npc_runStateHandler:
        npc_update_guarded_body(carried_value, actor, (Rec_get_dir_scale_mover *)&unk_2000B40);
        break;
    case STATE_CLEANUP:
        cleanup_npc_after_cutscene(actor);
        break;
    default:
        /* past the end of the handler table: not a valid state */
        break;
    }
    return A_unk_2000B40;
}

/* npc_runStateHandler: 080A8394-080A83B8 THUMB, bn6f asm29.s:6529
 * inputs:  r5 r10 lr
 * outputs: r2 r4 r5 r6 r10 r11
 * clobbers (unused by callers): nz c v r0 r1 r3 r7 r8 r9 r12 lr
 * preserved: - */
Next npc_runStateHandler(void) {
    u32 carried_value = R4;
    u32 object = R5;
    R6 = A_unk_2000B40; /* the handlers run with the record's address already loaded */
    R6 = npc_run_state_handler(G(OverworldMapObject, R5), carried_value);
    R4 = carried_value;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ow_initBeastEventActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline u32 call_sprite_load_ow_initBeastEventActor(u32 flags2, u32 category, u32 index, ObjectHeader *r5) {
    load_object_sprite_sprite_load(flags2, category, index, (ObjectHeader *)(r5));
    return (u32)(uintptr_t)((ObjectHeader *)(r5));
}

void compute_point_from_player_angle(OverworldMapObject *obj);

void set_anim_toward_target(OverworldMapObject *object, Rec_get_dir_scale_mover *args);
/* generated wrapper: sprite_setAnimFromArgs calls its typed function set_anim_toward_target directly (C values, no guest registers) */
static inline u32 call_sprite_setAnimFromArgs(OverworldMapObject *object, Rec_get_dir_scale_mover *args) {
    set_anim_toward_target(object, args);
    return (u32)(uintptr_t)object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_initBeastEventActor(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_ow_initBeastEventActor(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_initBeastEventActor(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 apply_layer_effect_to_ow_object(LayerPoint *object);

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline void call_sprite_setPriority_8002E14_ow_initBeastEventActor(u32 priority, ObjectHeader *object) {
    set_sprite_priority_sprite_setPriority_8002E14(priority, object);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_initBeastEventActor(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_ow_initBeastEventActor(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

npc_guard_regs npc_update_guarded_body(u32 r4, OverworldMapObject *r5, Rec_get_dir_scale_mover *r6);
/* generated wrapper: npc_updateGuarded calls its typed function npc_update_guarded_body directly (C values, no guest registers) */
static inline void call_npc_updateGuarded(OverworldMapObject *r5, Rec_get_dir_scale_mover *r6) {
    npc_update_guarded_body(0, r5, r6);
}

enum {
    /* sprite of the beast event actor */
    BEAST_SPRITE_LOAD_FLAGS_ow_initBeastEventActor = 0x80,
    BEAST_SPRITE_CATEGORY_ow_initBeastEventActor = 0x1C,
    BEAST_SPRITE_INDEX_ow_initBeastEventActor = 0x52,

    /* event flags, as the two bytes the flag functions take */
    FLAG_BEAST_GATE_PAGE = 9,
    FLAG_BEAST_GATE_OFFSET = 0xFF,
    FLAG_BEAST_SPAWN_PAGE = 9,
    FLAG_BEAST_SPAWN_OFFSET = 0xD7,

    ACTION_PLACED_AT_SPAWN_POINT = 1
};

/* layout as this function uses it: the requested spawn position, in whole pixels */
typedef struct {
    u8 pad_00[0x16];
    u16 X;
    u16 Y;
} BeastSpawnPoint;

/*
 * Initialize a beast event actor: load its sprite, place it at a point around
 * the player, set its layer priority and activate it.
 * If the spawn-point event flag is set, move the actor to the recorded spawn
 * position instead and clear the flag.
 */
void ow_initBeastEventActor_impl(OverworldMapObject *actor_ptr, Rec_get_dir_scale_mover *spawn_desc) {
    actor_ptr->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    call_sprite_load_ow_initBeastEventActor(BEAST_SPRITE_LOAD_FLAGS_ow_initBeastEventActor,
                                            BEAST_SPRITE_CATEGORY_ow_initBeastEventActor,
                                            BEAST_SPRITE_INDEX_ow_initBeastEventActor, (ObjectHeader *)actor_ptr);

    /* random point on a circle around the player */
    compute_point_from_player_angle(actor_ptr);

    /* face according to the spawn record, then start the actor's own animation */
    call_sprite_setAnimFromArgs(actor_ptr, spawn_desc);
    call_sprite_setAnimation_ow_initBeastEventActor(actor_ptr->Param1, (ObjectHeader *)actor_ptr);
    call_sprite_loadAnimationData_ow_initBeastEventActor((ObjectHeader *)actor_ptr);
    call_sprite_noShadow_ow_initBeastEventActor((ObjectHeader *)actor_ptr);

    /* draw priority from the layer under the actor's position */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&actor_ptr->X);
    call_sprite_setPriority_8002E14_ow_initBeastEventActor(priority, (ObjectHeader *)actor_ptr);

    call_ClearEventFlagFromImmediate_ow_initBeastEventActor(FLAG_BEAST_GATE_PAGE, FLAG_BEAST_GATE_OFFSET);

    bool spawn_flag_clear =
        call_TestEventFlagFromImmediate_ow_initBeastEventActor(FLAG_BEAST_SPAWN_PAGE, FLAG_BEAST_SPAWN_OFFSET);

    if (!spawn_flag_clear) {
        const BeastSpawnPoint *spawn_point = (const BeastSpawnPoint *)spawn_desc;
        u32 x = spawn_point->X << 16;
        u32 y = spawn_point->Y << 16;
        actor_ptr->X = x;
        actor_ptr->Y = y;
        actor_ptr->Z = 0;
        actor_ptr->CurAction = ACTION_PLACED_AT_SPAWN_POINT;
        call_ClearEventFlagFromImmediate_ow_initBeastEventActor(FLAG_BEAST_SPAWN_PAGE, FLAG_BEAST_SPAWN_OFFSET);
    }

    /* initialization done: run the first guarded update */
    actor_ptr->CurState = CUR_STATE_UPDATE;
    call_npc_updateGuarded(actor_ptr, spawn_desc);
}

/* ow_initBeastEventActor(r5 = actor ptr, r6 = spawn descriptor) */
Next ow_initBeastEventActor(void) {
    ow_initBeastEventActor_impl(G(OverworldMapObject, R5), G(Rec_get_dir_scale_mover, R6));
    RETURN_TO_CALLER();
}

/* ── npc_updateGuarded ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_npc_updateGuarded(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull_npc_updateGuarded(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462_npc_updateGuarded(void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_npc_updateGuarded(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

PetMenuFlagTest test_pet_menu_flag(u32 mask);

u32 sub_80A856C_decrement(OverworldMapObject *obj_addr);
/* generated wrapper: obj_decrementFixedCounterBy4_80A856C calls its typed function sub_80A856C_decrement directly (C values, no guest registers) */
static inline bool call_obj_decrementFixedCounterBy4_80A856C(OverworldMapObject *obj) {
    u32 result = sub_80A856C_decrement(obj);
    return result == 0;
}

void npc_stepTowardTarget(OverworldMapObject *npc, Rec_get_dir_scale_mover *args);
typedef struct {
    OverworldMapObject *npc;
    Rec_get_dir_scale_mover *args;
} call_npc_stepTowardTargetPos_result;
/* generated wrapper: npc_stepTowardTargetPos calls its typed function npc_stepTowardTarget directly (C values, no guest registers) */
static inline call_npc_stepTowardTargetPos_result call_npc_stepTowardTargetPos(OverworldMapObject *npc,
                                                                               Rec_get_dir_scale_mover *args) {
    npc_stepTowardTarget(npc, args);
    return (call_npc_stepTowardTargetPos_result){npc, args};
}

void run_player_proximity_trigger(OverworldMapObject *npc);
/* generated wrapper: npc_playerProximityEventTrigger calls its typed function run_player_proximity_trigger directly (C values, no guest registers) */
static inline void call_npc_playerProximityEventTrigger(OverworldMapObject *r5) {
    run_player_proximity_trigger(r5);
}

void sync_screen_pos_to_camera(OverworldMapObject *src, Rec_sync_screen_pos_to_camera_dst *dst);
/* generated wrapper: npc_syncScreenPosToCamera calls its typed function sync_screen_pos_to_camera directly (C values, no guest registers) */
static inline void call_npc_syncScreenPosToCamera(OverworldMapObject *src, Rec_sync_screen_pos_to_camera_dst *dst) {
    sync_screen_pos_to_camera(src, dst);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* npc_updateGuarded (080A8424): guarded NPC update.
 * Event 9FF puts the NPC in the destroy state and skips the step. Otherwise, when no
 * cutscene, player action, chat box, or PET menu blocks it, the NPC steps toward
 * its target and fires proximity events. The sprite is always synced to the
 * camera and updated. */

enum {
    REMOVE_EVENT_HIGH = 0x09, /* EVENT_9FF: the NPC is to be removed */
    REMOVE_EVENT_LOW = 0xFF,
    FREEZE_EVENT_HIGH = 0x09, /* EVENT_9D4: the NPC holds still */
    FREEZE_EVENT_LOW = 0xD4,
    BLOCKING_CHATBOX_FLAGS = 0x80,
    BLOCKING_PET_MENU_FLAGS = 1
};

/* True when no cutscene, player action, chat box, or PET menu blocks the NPC. */
static bool npc_gates_open(void) {
    if (!call_IsCutsceneScriptNonNull_npc_updateGuarded()) {
        return false;
    }
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462_npc_updateGuarded()) {
        return false;
    }
    if (!call_chatbox_mask_eFlags2009F38_npc_updateGuarded(BLOCKING_CHATBOX_FLAGS)) {
        return false;
    }
    if (!call_TestEventFlagFromImmediate_npc_updateGuarded(FREEZE_EVENT_HIGH, FREEZE_EVENT_LOW)) {
        return false;
    }
    if (test_pet_menu_flag(BLOCKING_PET_MENU_FLAGS).result != 0) {
        return false;
    }
    return true;
}

/* A nonzero step counter lets the NPC step. At zero, try the fixed-step
 * decrement; on success, bump the counter and step. */
static bool npc_counter_allows_step(OverworldMapObject *npc) {
    u8 step_counter = npc->CurAction;
    if (step_counter != 0) {
        return true;
    }
    if (!call_obj_decrementFixedCounterBy4_80A856C(npc)) {
        return false;
    }
    npc->CurAction = step_counter + 1;
    return true;
}

/* Runs the whole update and returns what the sprite update reports. */
static SpriteUpdateResult npc_run_guarded_update(OverworldMapObject *npc, Rec_get_dir_scale_mover *mover) {
    if (!call_TestEventFlagFromImmediate_npc_updateGuarded(REMOVE_EVENT_HIGH, REMOVE_EVENT_LOW)) {
        /* Event 9FF is set: remove the NPC and skip the step */
        npc->CurState = CUR_STATE_DESTROY;
        npc->Param4 = 1;
    } else if (npc_gates_open() && npc_counter_allows_step(npc)) {
        /* Step toward the target, then fire proximity events at the new position */
        call_npc_stepTowardTargetPos(npc, mover);
        call_npc_playerProximityEventTrigger(npc);
    }

    call_npc_syncScreenPosToCamera(npc, (Rec_sync_screen_pos_to_camera_dst *)mover);
    return sprite_update_frame((ObjectHeader *)npc);
}

npc_guard_regs npc_update_guarded_body(u32 carried_value, OverworldMapObject *npc, Rec_get_dir_scale_mover *mover) {
    npc_guard_regs entry = {carried_value, (uintptr_t)npc, (uintptr_t)mover};
    npc_run_guarded_update(npc, mover);
    return entry;
}

Next npc_updateGuarded(void) {
    npc_guard_regs saved = {R4, R5, R6};
    R2 = npc_run_guarded_update(G(OverworldMapObject, R5), G(Rec_get_dir_scale_mover, R6)).palette_record;
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    RETURN_TO_CALLER();
}

/* ── ow_cleanupNpcAfterCutscene ── */
u32 check_original_cutscene_script_pos(u32 scriptPos, u32 *posOut, u32 *flagOut);
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

u32 set_jack_out_lock_state(u8 lock_state);
/* generated wrapper: gameState_setUnk09_8001172 calls its typed function set_jack_out_lock_state directly (C values, no guest registers) */
static inline void call_gameState_setUnk09_8001172(u32 lock_state) {
    set_jack_out_lock_state((u8)lock_state);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_cleanupNpcAfterCutscene(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

BbsClearResult bbs_clear_request_flag(void);
/* generated wrapper: reqBBS_clearFlag_8140A0C calls its typed function bbs_clear_request_flag directly (C values, no guest registers) */
static inline void call_reqBBS_clearFlag_8140A0C(void) {
    bbs_clear_request_flag();
}

/* The event flags this NPC's scene raised, as the high and low bytes of each flag number. */
enum {
    NPC_SCENE_FLAG_HIGH = 9,
    NPC_SCENE_FIRST_FLAG_LOW = 0xD8,
    NPC_SCENE_SECOND_FLAG_LOW = 0xFF,
    NPC_SCENE_THIRD_FLAG_LOW = 0xD9
};

/* Clean up the overworld NPC after its cutscene: count down a short delay, then
 * clear the event flags the scene set and free the map object.
 * Returns the script check's flag output while still waiting, else the third
 * output of freeing the object. */
static u32 run_npc_cutscene_cleanup(OverworldMapObject *npc) {
    u32 savedScriptPos;
    u32 scriptCheckFlag;

    /* Wait while the cutscene's saved original script position is this script. */
    if (check_original_cutscene_script_pos(A_byte_808C74C, &savedScriptPos, &scriptCheckFlag) != 0) {
        return scriptCheckFlag;
    }

    /* The object sticks around a few more frames before the cleanup runs. */
    if (--npc->Param4 != 0) {
        return scriptCheckFlag;
    }

    call_gameState_setUnk09_8001172(0);

    /* Clear the flags the cutscene raised. */
    call_ClearEventFlagFromImmediate_ow_cleanupNpcAfterCutscene(NPC_SCENE_FLAG_HIGH, NPC_SCENE_FIRST_FLAG_LOW);
    call_ClearEventFlagFromImmediate_ow_cleanupNpcAfterCutscene(NPC_SCENE_FLAG_HIGH, NPC_SCENE_SECOND_FLAG_LOW);
    call_ClearEventFlagFromImmediate_ow_cleanupNpcAfterCutscene(NPC_SCENE_FLAG_HIGH, NPC_SCENE_THIRD_FLAG_LOW);

    call_reqBBS_clearFlag_8140A0C();
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)npc).flag_word;
}

/* npc: the overworld map object being cleaned up */
void cleanup_npc_after_cutscene(OverworldMapObject *npc) {
    run_npc_cutscene_cleanup(npc);
}

/* ow_cleanupNpcAfterCutscene(r5 = map object, r10 = context) -> r2 */
Next ow_cleanupNpcAfterCutscene(void) {
    R2 = run_npc_cutscene_cleanup(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_computePointFromPlayerAngle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_random_fade_level(void);
/* generated wrapper: getRandomFadeLevel calls its typed function get_random_fade_level directly (C values, no guest registers) */
static inline u32 call_getRandomFadeLevel(void) {
    return get_random_fade_level();
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} call_ReadOWPlayerObjectCoords_result_ow_computePointFromPlayerAngle;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_ow_computePointFromPlayerAngle
call_ReadOWPlayerObjectCoords_ow_computePointFromPlayerAngle(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_ow_computePointFromPlayerAngle){result.x, result.y, result.z};
}

/* Radius of the orbit point: 0x6000 (0x60 << 8) in fixed point. */
#define OW_POINT_RADIUS 0x6000u

/* Z offset added to the computed point: 0x800000 (0x80 << 16). */
#define OW_POINT_Z_BIAS 0x800000u

/* Store the point at angle (random fade level) around the player's position into the
 * object at obj: X at +0xC, Y at +0x10, Z at +0x14. */
void compute_point_from_player_angle(OverworldMapObject *obj) {
    u32 fade_level = call_getRandomFadeLevel();
    u32 table_index = fade_level << 1; /* halfword table index */

    s32 cos_value = math_cosTable[table_index / sizeof(*math_cosTable)];
    s32 sin_value = (s16)math_sinTable[table_index / sizeof(*math_sinTable)];

    /* Scale the unit cos/sin by the radius (low 32 bits, as mul does). */
    u32 offset_x = cos_value * OW_POINT_RADIUS;
    u32 offset_y = sin_value * OW_POINT_RADIUS;

    /* Player's current overworld position. */
    call_ReadOWPlayerObjectCoords_result_ow_computePointFromPlayerAngle player =
        call_ReadOWPlayerObjectCoords_ow_computePointFromPlayerAngle();

    obj->X = player.x + offset_x;
    obj->Y = player.y + offset_y;
    obj->Z = player.z + OW_POINT_Z_BIAS;
}

/* ow_computePointFromPlayerAngle(r5 = object) -> r5, r6 unchanged */
Next ow_computePointFromPlayerAngle(void) {
    compute_point_from_player_angle(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── getRandomFadeLevel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DivideResult_reqBBS_81409D0 random_byte_divide(u32 divisor_raw);
/* generated wrapper: reqBBS_81409D0 calls its typed function random_byte_divide directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409D0_getRandomFadeLevel(u32 divisor_raw) {
    return random_byte_divide(divisor_raw).remainder;
}

enum { FADE_LEVEL_COUNT = 8 };

/* Pick one of the eight preset fade/blend intensity levels (0x00..0xFF) at
 * random: the random helper yields 0..7, which indexes the level table. */
u32 get_random_fade_level(void) {
    u32 level_index = call_reqBBS_81409D0_getRandomFadeLevel(FADE_LEVEL_COUNT);
    return byte_80A8510[level_index];
}

/* getRandomFadeLevel() -> r0 = fade level from byte_80A8510[index] */
Next getRandomFadeLevel(void) {
    R0 = get_random_fade_level();
    RETURN_TO_CALLER();
}

/* ── battle_getDirTowardPoint ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A_battle_getDirTowardPoint(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

/* battle_getDirTowardPoint: 080A8518-080A8548 THUMB
 *   inputs:  r0 (point X), r1 (point Y), r5 (object pointer)
 *   outputs: r0 (direction index)
 *   preserved: r4
 * Returns the direction from the object toward the point. If the point is
 * exactly at the object's reference position (octant 0), returns the object's
 * fallback direction byte; otherwise maps the octant through a lookup table. */

u32 dir_toward_point(u32 point_x, u32 point_y, OverworldMapObject *obj) {
    /* Offset from the object's reference position to the point, 16.16 fixed. */
    u32 dx = (point_x << 16) - obj->X;
    u32 dy = (point_y << 16) - obj->Y;

    u32 octant = call_battle_calcAngleOctant_800118A_battle_getDirTowardPoint(dx, dy);
    if (octant == 0) {
        return obj->Param1;
    }

    return byte_80A8540[octant];
}

Next battle_getDirTowardPoint(void) {
    R0 = dir_toward_point(R0, R1, G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setAnimFromArgs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 dir_toward_point(u32 point_x, u32 point_y, OverworldMapObject *obj);
/* generated wrapper: battle_getDirTowardPoint calls its typed function dir_toward_point directly (C values, no guest registers) */
static inline u32 call_battle_getDirTowardPoint(u32 point_x, u32 point_y, OverworldMapObject *obj) {
    return dir_toward_point(point_x, point_y, obj);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_setAnimFromArgs(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sprite_setAnimFromArgs(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_setAnimFromArgs(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Turn the object's sprite toward the target point in `args`.
 * The direction is used as the animation number, and the animation is only
 * restarted (without a shadow) when the direction has changed. */
void set_anim_toward_target(OverworldMapObject *object, Rec_get_dir_scale_mover *args) {
    u32 target_x = args->unk_1A;
    u32 target_y = args->unk_1C;
    u32 direction = call_battle_getDirTowardPoint(target_x, target_y, object);

    if (direction == object->Param1) {
        return;
    }

    call_sprite_setAnimation_sprite_setAnimFromArgs(direction, (ObjectHeader *)object);
    call_sprite_loadAnimationData_sprite_setAnimFromArgs((ObjectHeader *)object);
    call_sprite_noShadow_sprite_setAnimFromArgs((ObjectHeader *)object);
    object->Param1 = direction;
}

/* sprite_setAnimFromArgs(r5 = object, r6 = argument block) */
Next sprite_setAnimFromArgs(void) {
    set_anim_toward_target(G(OverworldMapObject, R5), G(Rec_get_dir_scale_mover, R6));
    RETURN_TO_CALLER();
}

/* ── obj_decrementFixedCounterBy4_80A856C ── */
enum {
    Z_DROP_STEP = 4 << 16 /* 4.0 in 16.16 fixed point */
};

/* Lower the map object's Z by 4.0, store the raw result (it may go below zero),
 * and return it clamped at 0, so a zero result means Z has reached the floor. */
u32 sub_80A856C_decrement(OverworldMapObject *obj_addr) {
    OverworldMapObject *obj = obj_addr;
    s32 z = obj->Z - Z_DROP_STEP;

    obj->Z = z;

    if (z > 0) {
        return z;
    }
    return 0;
}

/* obj_decrementFixedCounterBy4_80A856C(r5 = object, lr = return address) -> flags nz */
Next obj_decrementFixedCounterBy4_80A856C(void) {
    R0 = sub_80A856C_decrement(G(OverworldMapObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── getDirScale ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AngleResult calc_angle(u32 first, u32 second);
/* generated wrapper: calcAngle_800117C calls its typed function calc_angle directly (C values, no guest registers) */
static inline u32 call_calcAngle_800117C_getDirScale(u32 first, u32 second) {
    return calc_angle(first, second).angle;
}

/* Angles are a byte, 256 steps to a full turn. These two opposite diagonals
 * use the other scale. */
enum { ANGLE_45_DEGREES = 0x20, ANGLE_225_DEGREES = 0xA0 };

/* Entries of the scale table byte_80A85AC: { 0x00024000, 0x00012000 }. */
enum { SCALE_ENTRY_NORMAL, SCALE_ENTRY_DIAGONAL };

/* getDirScale: 080A8580-080A85B4 THUMB, bn6f asm29.s:6806.
 *
 * Picks a scale value from a two-entry table, based on the angle from the
 * anchor point (16.16 fixed-point position) to the mover (whole-number
 * position). The 45 and 225 degree diagonals use the second entry.
 */
u32 get_dir_scale(OverworldMapObject *anchor, Rec_get_dir_scale_mover *mover) {
    /* Mover position in the same 16.16 format as the anchor. */
    u32 mover_x = mover->unk_1A << 16;
    u32 mover_y = mover->unk_1C << 16;

    u32 dx = mover_x - anchor->X;
    u32 dy = mover_y - anchor->Y;

    u32 angle = call_calcAngle_800117C_getDirScale(dx, dy);

    u32 entry;
    if (angle == ANGLE_45_DEGREES || angle == ANGLE_225_DEGREES) {
        entry = SCALE_ENTRY_DIAGONAL;
    } else {
        entry = SCALE_ENTRY_NORMAL;
    }

    return byte_80A85AC[entry];
}

/* getDirScale(r5 = anchor, r6 = mover, lr = return) -> r0 = scale.
 * r4 is restored to its entry value by the original's pop, so it is not written here. */
Next getDirScale(void) {
    R0 = get_dir_scale(G(OverworldMapObject, R5), G(Rec_get_dir_scale_mover, R6));
    RETURN_TO_CALLER();
}

/* ── npc_stepTowardTargetPos ── */
void set_anim_toward_target(OverworldMapObject *object, Rec_get_dir_scale_mover *args);
u32 get_dir_scale(OverworldMapObject *anchor, Rec_get_dir_scale_mover *mover);

/* Take a full step only if it won't overshoot the target on this axis. */
static bool npc_stepAxis(u32 *posAddr, u16 *targetAddr, u32 step) {
    u32 pos = *posAddr;
    u32 target = *targetAddr << 16;

    if (pos == target) {
        return false;
    }

    if ((s32)pos < (s32)target) {
        if ((s32)(target - pos) < (s32)step) {
            return false;
        }
        pos += step;
    } else {
        if ((s32)(pos - target) < (s32)step) {
            return false;
        }
        pos -= step;
    }

    *posAddr = pos;
    return true;
}

/* Face the NPC toward its target, move it one step there and record whether it moved. */
void npc_stepTowardTarget(OverworldMapObject *npc, Rec_get_dir_scale_mover *args) {
    set_anim_toward_target(npc, args);
    u32 step = get_dir_scale(npc, args);

    /* Both axes can advance during the same frame. */
    bool movedX = npc_stepAxis(&npc->X, &args->unk_1A, step);
    bool movedY = npc_stepAxis(&npc->Y, &args->unk_1C, step);
    args->unk_0C = movedX || movedY;
}

Next npc_stepTowardTargetPos(void) {
    u32 savedR4 = R4;
    u32 npc = R5;
    u32 args = R6;
    npc_stepTowardTarget(G(OverworldMapObject, npc), G(Rec_get_dir_scale_mover, args));
    R4 = savedR4;
    R5 = npc;
    R6 = args;
    RETURN_TO_CALLER();
}

/* ── npc_playerProximityEventTrigger ── */
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_set(u32 flag);
OWPlayerCoords read_ow_player_coords(void);
BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);

enum {
    PROXIMITY_HALF_SIZE = 8 << 16, /* half the side of the box around the player */
    NPC_STATE_TALK = 8,
    NPC_SCRIPT_TALK = 0x50
};

/* Unless the player is made to walk ahead: once the player is near the NPC, note that and make the NPC talk. */
void run_player_proximity_trigger(OverworldMapObject *npc) {
    EventFlagByte advancing = story_flag_test(EVENT_1717_PLAYER_ADVANCE_FORWARD);
    if ((advancing.value & advancing.mask) != 0) {
        return;
    }
    OWPlayerCoords player = read_ow_player_coords();
    if (overworld_box_check(npc->X, npc->Y, player.x, player.y, PROXIMITY_HALF_SIZE).inside == 0) {
        return;
    }
    story_flag_set(EVENT_9D9);
    npc->CurState = NPC_STATE_TALK;
    npc->Param4 = NPC_SCRIPT_TALK;
}

/* npc_playerProximityEventTrigger(r5 = the NPC) */
Next npc_playerProximityEventTrigger(void) {
    run_player_proximity_trigger(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_syncScreenPosToCamera ── */
/* Copy an NPC's fixed-point screen position into its on-screen coordinates:
 * take the two 32-bit values at [src+0xC] and [src+0x10], drop the low
 * 16 fractional bits, and store the integer parts as halfwords at
 * [dst+0x16] (x) and [dst+0x18] (y). */
void sync_screen_pos_to_camera(OverworldMapObject *src, Rec_sync_screen_pos_to_camera_dst *dst) {
    s32 x = (u32)src->X >> 16;
    s32 y = (u32)src->Y >> 16;
    dst->unk_16 = x;
    dst->unk_18 = y;
}

/* npc_syncScreenPosToCamera(r5 = source object, r6 = destination) -> nothing */
Next npc_syncScreenPosToCamera(void) {
    sync_screen_pos_to_camera(G(OverworldMapObject, R5), G(Rec_sync_screen_pos_to_camera_dst, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchUpdateByCurAction_80A8654 ── */
/* the handlers of off_80A8668 (typed functions, called directly) */
SpriteUpdateResult beast_sp_setup(OverworldMapObject *beast, u32 soundParam);
SpriteUpdateResult battle_beastSP_updateOrInit(OverworldMapObject *beast, u32 soundParam);
UnscalableResult forward_to_FreeOverworldMapObject(OverworldMapObject *object);

/* Values of the current state byte: byte offsets into the handler table off_80A8668. */
enum {
    STATE_BEAST_SP_INIT_SPRITE = 0,
    STATE_BEAST_SP_UPDATE = 4,
    STATE_FREE_OBJECT_battleObject_dispatchUpdateByCurAction_80A8654 = 8,
};

/* What the dispatched handler hands back. */
typedef struct {
    SpriteUpdateResult spriteUpdate; /* filled by the two Beast SP handlers */
    u32 soundParam;                  /* the sound parameter when no Beast SP handler ran */
    bool ranBeastSpHandler;
} BeastSpDispatchResult;

/* Run the handler for the object's current state: set up the Beast SP sprite, update it,
 * or free the object. The Beast SP handlers also take the sound parameter. */
static BeastSpDispatchResult dispatch_cur_action_battleObject_dispatchUpdateByCurAction_80A8654(BattleObject *obj,
                                                                                                u32 soundParam) {
    BeastSpDispatchResult result = {.soundParam = soundParam};

    switch (obj->CurState) {
    case STATE_BEAST_SP_INIT_SPRITE:
        result.spriteUpdate = beast_sp_setup((OverworldMapObject *)obj, soundParam);
        result.ranBeastSpHandler = true;
        break;
    case STATE_BEAST_SP_UPDATE:
        result.spriteUpdate = battle_beastSP_updateOrInit((OverworldMapObject *)obj, soundParam);
        result.ranBeastSpHandler = true;
        break;
    case STATE_FREE_OBJECT_battleObject_dispatchUpdateByCurAction_80A8654:
        result.soundParam = forward_to_FreeOverworldMapObject((OverworldMapObject *)obj).flag_word;
        break;
    default: /* no other state has a handler in the table */
        break;
    }
    return result;
}

/* battleObject_dispatchUpdateByCurAction_80A8654: 080A8654-080A8674 THUMB, bn6f asm29.s:6942
 * inputs: r2 r5 r10 lr; outputs: r2 r4 r5 r6 r10 r11; preserved: r4 r5 r6 r7 */
Next battleObject_dispatchUpdateByCurAction_80A8654(void) {
    BeastSpDispatchResult result =
        dispatch_cur_action_battleObject_dispatchUpdateByCurAction_80A8654(G(BattleObject, R5), R2);
    u32 soundParams[] = {result.soundParam, result.spriteUpdate.palette_record};
    R2 = soundParams[result.ranBeastSpHandler];
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSp_initSprite_80A8674 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_sub_80A8674(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A8674(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A8674(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void beastSP_initOrUpdate(OverworldMapObject *beast, u32 soundParam);
SpriteUpdateResult battle_beastSP_updateOrInit(OverworldMapObject *beast, u32 soundParam);

enum {
    BEAST_SPRITE_LOAD_FLAGS = 0x80,
    BEAST_SPRITE_CATEGORY = 0x10,
    BEAST_SPRITE_INDEX = 0x27,
};

/* Sets up the beast SP object: initialises it, loads its sprite, plays animation 0,
 * turns off the shadow, sets the object's state, clears its timer,
 * then runs the first battle update and returns what that update produced. */
SpriteUpdateResult beast_sp_setup(OverworldMapObject *beast, u32 soundParam) {
    ObjectHeader *spriteObject = (ObjectHeader *)beast;

    beastSP_initOrUpdate(beast, soundParam);

    /* Load the sprite graphics and start animation 0. */
    call_sprite_load_sub_80A8674(BEAST_SPRITE_LOAD_FLAGS, BEAST_SPRITE_CATEGORY, BEAST_SPRITE_INDEX, spriteObject);
    call_sprite_setAnimation_sub_80A8674(0, spriteObject);

    /* The animation loader's sum is what the battle update receives as its sound parameter. */
    AnimLoadResult anim = load_sprite_animation_data_sprite_loadAnimationData(spriteObject);
    call_sprite_noShadow_sub_80A8674(spriteObject);

    beast->CurState = CUR_STATE_UPDATE;
    beast->Timer = 0;

    return battle_beastSP_updateOrInit(beast, anim.sum);
}

/* Adapter: the beast object and sound param come from the registers; the update's result goes back. */
Next battleObject_beastSp_initSprite_80A8674(void) {
    u32 object = R5;
    SpriteUpdateResult sprite = beast_sp_setup(G(OverworldMapObject, R5), R2);
    R2 = sprite.palette_record;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastSP_updateOrInit_80A86A0 ── */
void beastSP_initOrUpdate(OverworldMapObject *beast, u32 soundParam);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Tick the BeastSP secondary object: run its init-or-update step, then advance
 * its sprite. Returns what the sprite update produced. */
SpriteUpdateResult battle_beastSP_updateOrInit(OverworldMapObject *beast, u32 soundParam) {
    beastSP_initOrUpdate(beast, soundParam);
    return sprite_update_frame((ObjectHeader *)beast);
}

/* battle_beastSP_updateOrInit_80A86A0 (r2 r5 lr -> r2 r11) */
Next battle_beastSP_updateOrInit_80A86A0(void) {
    SpriteUpdateResult sprite = battle_beastSP_updateOrInit(G(OverworldMapObject, R5), R2);
    R2 = sprite.palette_record;
    RETURN_TO_CALLER();
}

/* ── battleObject_freeOverworldMapObject_80A86AC ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release the overworld map object and hand back what the release produced. */
UnscalableResult forward_to_FreeOverworldMapObject(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

Next battleObject_freeOverworldMapObject_80A86AC(void) {
    UnscalableResult res = forward_to_FreeOverworldMapObject(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── beastSP_initOrUpdate_80A86B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 *scenario_effect_state_addr(void);

u32 read_scenario_effect_state_byte(void);
/* generated wrapper: battle_getScenarioEffectStateField_81421D0 calls its typed function read_scenario_effect_state_byte directly (C values, no guest registers) */
static inline u32 call_battle_getScenarioEffectStateField_81421D0(void) {
    return read_scenario_effect_state_byte();
}

u32 read_scenario_effect_byte(u8 *effect_state_address);
/* generated wrapper: battle_checkScenarioEffectActive_8142190 calls its typed function read_scenario_effect_byte directly (C values, no guest registers) */
static inline bool call_battle_checkScenarioEffectActive_8142190(u32 r0) {
    u32 result = read_scenario_effect_byte(G(u8, A_eScenarioEffectState2000780 + 0x10 + r0));
    return result == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

CursorCameraPos soul_weapon_cursor_camera_pos(u32 packed_tiles);

OWPlayerCoords read_ow_player_coords(void);

u32 apply_layer_effect_to_ow_object(LayerPoint *object);

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

MapObjectChipCount count_map_objects_with_chip(u32 chip, u32 saved_first, u32 saved_second);
/* generated wrapper: owMapObject_countByChipOrSomething_8142B04 calls its typed function count_map_objects_with_chip directly (C values, no guest registers) */
static inline bool call_owMapObject_countByChipOrSomething_8142B04(u32 chip) {
    MapObjectChipCount result = count_map_objects_with_chip(chip, 0, 0);
    return result.count == 0;
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);

enum {
    CURSOR_SHOWN_FLAGS = 3, /* object flags while the scenario effect is active */
    CURSOR_APPEAR_SOUND = 0xBD,
    CURSOR_HEIGHT_ABOVE_PLAYER = 12 << 16, /* 16.16 fixed point */
    CURSOR_PALETTE_NORMAL = 4,
    CURSOR_PALETTE_OVER_MAP_OBJECT = 5
};

/* Update a Soul Weapon cursor: set its object flags from the scenario effect state,
 * play the appear sound once, place it above the player's height and pick its palette.
 * soundParam is passed unchanged to the sound player. */
void beastSP_initOrUpdate(OverworldMapObject *beast, u32 soundParam) {
    u32 flags = 1;

    u32 *effectSlots = scenario_effect_state_addr();
    u32 cursorTiles = effectSlots[beast->Param1];

    if (cursorTiles != 0) {
        u32 effectField = call_battle_getScenarioEffectStateField_81421D0();
        if (!call_battle_checkScenarioEffectActive_8142190(effectField)) {
            flags = CURSOR_SHOWN_FLAGS;
            /* Only the cursor with parameter 0 plays the sound, and only once */
            if (beast->Param1 == 0 && beast->Timer == 0) {
                beast->Timer = 1;
                play_sound_effect(CURSOR_APPEAR_SOUND, soundParam);
            }
        }
    }

    beast->Flags = flags;

    /* Position at the soul weapon cursor, at the player's height */
    CursorCameraPos cursor = soul_weapon_cursor_camera_pos(cursorTiles);
    beast->X = cursor.x;
    beast->Y = cursor.y;
    beast->Z = read_ow_player_coords().z;

    /* The sprite priority follows the layer chosen for the cursor's position */
    u32 layer = apply_layer_effect_to_ow_object((LayerPoint *)&beast->X);
    set_sprite_priority_sprite_setPriority_8002E14(layer, (ObjectHeader *)beast);

    beast->Z += CURSOR_HEIGHT_ABOVE_PLAYER;

    /* A different palette when any overworld map object matches the cursor's tiles */
    u32 palette = CURSOR_PALETTE_NORMAL;
    if (!call_owMapObject_countByChipOrSomething_8142B04(cursorTiles)) {
        palette = CURSOR_PALETTE_OVER_MAP_OBJECT;
    }
    set_sprite_palette(palette, (ObjectHeader *)beast);
}

/* Entry point: r2 = sound parameter, r5 = beast object. No results to return. */
Next beastSP_initOrUpdate_80A86B4(void) {
    beastSP_initOrUpdate(G(OverworldMapObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectByType_80A8728 ── */
/* the handlers of off_80A873C (typed functions, called directly) */
SpriteUpdateResult spawn_scenario_effect_object(OverworldMapObject *obj);
SpriteUpdateResult apply_frame_attr_mode8(OverworldMapObject *obj);
u32 free_map_object_ow_freeMapObjectThunk(OverworldMapObject *object);
/* battle_dispatchObjectByType_80A8728 -- per-type handler dispatch for a battle object.
 *
 * The object's type byte selects a handler from the jump table at
 * off_80A873C.  The handler is called as an ordinary subroutine: it gets
 * the table entry in the first argument register, the type byte in the
 * second, the object still in its register, and the toolkit untouched.
 * Whatever the handler leaves in the scratch registers flows straight
 * through to the caller; the saved registers are restored after the call.
 */

/* Selectors of off_80A873C (a byte offset; the ROM words, in order: 0x080a8749, 0x080a87d3, 0x080a87e9). */
enum {
    RUN_OVERWORLD_OBJECT_SPAWN_FROM_SCENARIO_EFFECT_INDEX_80A8748 = 0,
    RUN_SPRITE_APPLY_FRAME_ATTR_MODE8 = 4,
    RUN_OW_FREE_MAP_OBJECT_THUNK = 8,
};

/* Look up the handler for the object's type and run it. */
static void dispatch_object_type(BattleObject *obj) {
    u32 type = obj->CurState;
    /* Handler jump table, indexed by the raw type byte */
    switch (type) {
    case RUN_OVERWORLD_OBJECT_SPAWN_FROM_SCENARIO_EFFECT_INDEX_80A8748:
        spawn_scenario_effect_object((OverworldMapObject *)obj);
        break;
    case RUN_SPRITE_APPLY_FRAME_ATTR_MODE8:
        apply_frame_attr_mode8((OverworldMapObject *)obj);
        break;
    case RUN_OW_FREE_MAP_OBJECT_THUNK:
        free_map_object_ow_freeMapObjectThunk((OverworldMapObject *)obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7928b5f0) */
        break;
    }
}

/* battle_dispatchObjectByType_80A8728() */
Next battle_dispatchObjectByType_80A8728(void) {
    dispatch_object_type(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── overworldObject_spawnFromScenarioEffectIndex_80A8748 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_scenario_effect_state_byte(void);
/* generated wrapper: battle_getScenarioEffectStateField_81421D0 calls its typed function read_scenario_effect_state_byte directly (C values, no guest registers) */
static inline u32 call_battle_getScenarioEffectStateField_81421D0_overworldObject_spawnFromScenarioEffectIndex_80A8748(
    void) {
    return read_scenario_effect_state_byte();
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 animationIndex,
                                                                                                 ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_overworldObject_spawnFromScenarioEffectIndex_80A8748(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

OWPlayerCoords read_ow_player_coords(void);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Scenario-effect table, 4 bytes per state (byte_80A87B0):
 *   [0] sprite category, [1] sprite index,
 *   [2] animation index, [3] height offset, added to the object's Z in whole units.
 * Sound table (byte_80A87C8): one halfword per state, 0 means no sound. */
enum {
    SCENARIO_EFFECT_SPRITE_FLAG = 0x80, /* first sprite_load argument */
    /* map object state entered once spawned; the shared CurState names are for battle and NPC objects */
    MAP_OBJECT_STATE_UPDATE_overworldObject_spawnFromScenarioEffectIndex_80A8748 = 4
};

/* Spawn an overworld object for a scenario effect: set its flags, load its sprite
 * and animation, place it, apply its layer and priority, play its sound if it has
 * one, then update the sprite. Returns the result of that sprite update. */
SpriteUpdateResult spawn_scenario_effect_object(OverworldMapObject *obj) {
    u32 state;
    const Rec_byte_80A87B0 *entry;
    u32 sound_id;
    u32 layer_priority;
    SpritePriorityResult priority;

    /* Use the object's own effect index if it is set, otherwise ask the battle for the state. */
    state = obj->Param1;
    if (state == 0) {
        state = call_battle_getScenarioEffectStateField_81421D0_overworldObject_spawnFromScenarioEffectIndex_80A8748();
    }

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    entry = &byte_80A87B0[state];
    load_object_sprite_sprite_load(SCENARIO_EFFECT_SPRITE_FLAG, entry->unk_00, entry->unk_01, (ObjectHeader *)obj);
    call_sprite_setAnimation_overworldObject_spawnFromScenarioEffectIndex_80A8748(entry->unk_02, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    call_sprite_noShadow_overworldObject_spawnFromScenarioEffectIndex_80A8748((ObjectHeader *)obj);

    /* Place the object at the player's height. */
    obj->Z = read_ow_player_coords().z;

    layer_priority = apply_layer_effect_to_ow_object((LayerPoint *)&obj->Coords);
    priority = set_sprite_priority_sprite_setPriority_8002E14(layer_priority, (ObjectHeader *)obj);

    /* Raise the object by the entry's height offset. */
    obj->Z += entry->unk_03 << 16;

    /* Play the state's sound effect, if it has one. */
    sound_id = byte_80A87C8[state];
    if (sound_id != 0) {
        play_sound_effect(sound_id, priority.priorityMask);
    }

    obj->CurState = MAP_OBJECT_STATE_UPDATE_overworldObject_spawnFromScenarioEffectIndex_80A8748;
    return sprite_update_frame((ObjectHeader *)obj);
}

/* overworldObject_spawnFromScenarioEffectIndex_80A8748: 080A8748-080A87D2 THUMB, bn6f asm29.s:7084
 *   inputs:  r5 (object) r10 lr
 *   outputs: r2 (left by the sprite update) r10 r11 (left by the callees; not written here)
 *   clobbers: nz c v r0 r1 r3 lr
 *   preserved: r4 r5 r6 r7 r8 r9 r12 */
Next overworldObject_spawnFromScenarioEffectIndex_80A8748(void) {
    R2 = spawn_scenario_effect_object(G(OverworldMapObject, R5)).palette_record;
    RETURN_TO_CALLER();
}

/* ── sprite_applyFrameAttrMode8 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    FRAME_ATTR_SET_STATE = 0x80, /* frame attribute bit that requests the state change */
    STATE_REQUESTED_BY_FRAME = 8 /* object state set when a frame requests it */
};

/* If the current animation frame asks for it, switch the object's state, then update its sprite.
 * Returns what the sprite update reports. */
SpriteUpdateResult apply_frame_attr_mode8(OverworldMapObject *obj) {
    u32 attrFlags = read_sprite_frame_params((ObjectHeader *)obj).attr_flags;

    if (attrFlags & FRAME_ATTR_SET_STATE) {
        obj->CurState = STATE_REQUESTED_BY_FRAME;
    }

    return sprite_update_frame((ObjectHeader *)obj);
}

/* sprite_applyFrameAttrMode8: r5 = object -> r2 (palette record address from sprite_update) */
Next sprite_applyFrameAttrMode8(void) {
    SpriteUpdateResult update = apply_frame_attr_mode8(G(OverworldMapObject, R5));
    R2 = update.palette_record;
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObjectThunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 value, mask_or_address, flag_word, offset_or_mask;
    bool z, n, c, v;
} call_FreeOverworldMapObject_result_ow_freeMapObjectThunk;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_ow_freeMapObjectThunk
call_FreeOverworldMapObject_ow_freeMapObjectThunk(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_ow_freeMapObjectThunk){
        result.value,
        result.mask_or_addr,
        result.flag_word,
        result.offset_or_mask,
        ((u32)result.flags_a + (u32)result.flags_b == 0),
        ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0),
        ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a),
        (((~((u32)result.flags_a ^ (u32)result.flags_b) &
           ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >>
          31) != 0)};
}

/* Frees an overworld map object. Passes on the one value the release leaves
 * behind for the caller; its other results are not used. */
u32 free_map_object_ow_freeMapObjectThunk(OverworldMapObject *object) {
    return call_FreeOverworldMapObject_ow_freeMapObjectThunk(object).flag_word;
}

/* ow_freeMapObjectThunk: r5 = object -> r2 = value left by the release */
Next ow_freeMapObjectThunk(void) {
    R2 = free_map_object_ow_freeMapObjectThunk(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_npcDispatchLifecycleState_80A87F0 ── */
SpriteUpdateResult ow_npc_load_sprite_and_init(OverworldMapObject *obj);
SpriteUpdateResult finish_sprite_load(OverworldMapObject *sprite);
UnscalableResult clear_event_flag_and_free_object(OverworldMapObject *object);

/* NPC lifecycle states; each is a byte offset into the original's handler table. */
enum { LIFECYCLE_LOAD = 0, LIFECYCLE_FINISH_LOAD = 4, LIFECYCLE_FREE = 8 };

/* Runs the lifecycle step selected by the NPC's state byte: load its sprite,
 * finish the load, or free the object. Returns the step's last sprite value,
 * or previous_value when no step runs. */
static u32 npc_dispatch_lifecycle(OverworldMapObject *npc, u32 previous_value) {
    switch (((Rec_npc_dispatch_lifecycle_npc *)npc)->unk_08) {
    case LIFECYCLE_LOAD:
        return ow_npc_load_sprite_and_init(npc).last_sub_frame;
    case LIFECYCLE_FINISH_LOAD:
        return finish_sprite_load(npc).last_sub_frame;
    case LIFECYCLE_FREE:
        return clear_event_flag_and_free_object(npc).offset_or_mask;
    default:
        break; /* past the handler table: out of domain */
    }
    return previous_value;
}

/* ow_npcDispatchLifecycleState_80A87F0(r5 = NPC object) */
Next ow_npcDispatchLifecycleState_80A87F0(void) {
    R6 = A_unk_2011A90;
    R3 = npc_dispatch_lifecycle(G(OverworldMapObject, R5), R3);
    RETURN_TO_CALLER();
}

/* ── ow_npcLoadSpriteAndInit_80A8814 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteUpdateResult finish_sprite_load(OverworldMapObject *sprite);

enum {
    NPC_SPRITE_LOAD_FLAGS = 0x80,
    NPC_SPRITE_CATEGORY = 0x1C,
    NPC_SPRITE_INDEX = 0,
    /* This is an OverworldMapObject, so the OverworldNPCObject state names are not used. */
    MAP_OBJECT_STATE_READY_ow_npcLoadSpriteAndInit_80A8814 = 4
};

/* Set up an overworld NPC's sprite: activate the object, load its sprite and animation
 * without a shadow, pick the layer it draws on, then mark it ready and finish the load. */
SpriteUpdateResult ow_npc_load_sprite_and_init(OverworldMapObject *obj) {
    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(NPC_SPRITE_LOAD_FLAGS, NPC_SPRITE_CATEGORY, NPC_SPRITE_INDEX, (ObjectHeader *)obj);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    /* The layer is chosen from the object's coordinates and becomes the sprite priority. */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&obj->Coords);
    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)obj);

    obj->CurState = MAP_OBJECT_STATE_READY_ow_npcLoadSpriteAndInit_80A8814;
    return finish_sprite_load(obj);
}

/* Adapter: r5 = object pointer. The flags are clobbered by this function, so they are not set here. */
Next ow_npcLoadSpriteAndInit_80A8814(void) {
    SpriteUpdateResult done = ow_npc_load_sprite_and_init(G(OverworldMapObject, R5));
    R2 = done.palette_record;
    R3 = done.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_finishLoad ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    SPRITE_FRAME_FLIP_FLAG = 0x80, /* bit of the current frame's attribute flags */
    /* state of a sprite whose first frame has that flag; the shared names for this value
     * mean "destroy" (battle object) and "in chatbox" (NPC), neither of which is meant here */
    MAP_OBJECT_STATE_FLIP_FRAME = 8,
};

/* Finish loading a sprite: if its current frame has the flip flag, switch the
 * object to the matching state, then run a sprite update and return its results. */
SpriteUpdateResult finish_sprite_load(OverworldMapObject *sprite) {
    u32 attr_flags = read_sprite_frame_params((ObjectHeader *)sprite).attr_flags;
    if (attr_flags & SPRITE_FRAME_FLIP_FLAG) {
        sprite->CurState = MAP_OBJECT_STATE_FLIP_FRAME;
    }
    return sprite_update_frame((ObjectHeader *)sprite);
}

Next sprite_finishLoad(void) {
    SpriteUpdateResult update = finish_sprite_load(G(OverworldMapObject, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── ow_clearEventFlagAndFreeObject ── */
/* ow_clearEventFlagAndFreeObject: 080A8860-080A8870 THUMB, bn6f asm29.s:7443
 * Clears event flag EVENT_5E0, then frees the overworld map object.
 * Returns what freeing the object leaves behind. */
#define EVENT_5E0_BANK    5
#define EVENT_5E0_FLAG_ID 0xE0

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

UnscalableResult clear_event_flag_and_free_object(OverworldMapObject *object) {
    story_flag_clear_from_immediate(EVENT_5E0_BANK, EVENT_5E0_FLAG_ID);
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

Next ow_clearEventFlagAndFreeObject(void) {
    UnscalableResult freed = clear_event_flag_and_free_object(G(OverworldMapObject, R5));
    R2 = freed.flag_word;
    R3 = freed.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── dispatchTableCall ── */
void init_removable_object(ObjectHeader *object);
void update_removable_object(u32 r2, OverworldMapObject *object);
void update_rising_fade_effect(OverworldMapObject *obj);
void release_map_object_slot_ow_npcReleaseMapObjectSlot_80A8980(OverworldMapObject *map_object_slot);

/* CurState of a removable overworld object, kept as a byte offset into the handler list. */
enum { STATE_INIT = 0, STATE_UPDATE = 4, STATE_RISE_AND_FADE = 8, STATE_RELEASE = 12 };

/* Run the handler for the object's current state. The update step also takes the
 * value the dispatcher was entered with. */
static void dispatch_object_state(u32 update_arg, OverworldMapObject *object) {
    switch (object->CurState) {
    case STATE_INIT:
        init_removable_object((ObjectHeader *)object);
        break;
    case STATE_UPDATE:
        update_removable_object(update_arg, object);
        break;
    case STATE_RISE_AND_FADE:
        update_rising_fade_effect(object);
        break;
    case STATE_RELEASE:
        release_map_object_slot_ow_npcReleaseMapObjectSlot_80A8980(object);
        break;
    default: /* no other state exists */
        break;
    }
}

/* dispatchTableCall(r2 = passed on to the update step, r5 = object) */
Next dispatchTableCall(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_object_state(R2, G(OverworldMapObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_initRemovableObject_80A8894 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A8894(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A8894(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteUpdateResult refresh_removable_object(u32 removal_sound_arg, OverworldMapObject *object);

enum {
    REMOVABLE_SPRITE_LOAD_FLAGS = 0x80,
    REMOVABLE_SPRITE_CATEGORY = 0x1C,
    REMOVABLE_STATE_UPDATE = 4 /* state table byte offset of the per-frame update */
};

/* Spawn position copy kept in the object, starting at ExtraWord2c (layout as this function uses it) */
typedef struct {
    s32 X;
    s32 Y;
} RemovableSpawnPosition;

/* First-frame setup of a removable overworld object: load its sprite, apply the
 * map layer effect and priority, remember where it spawned, then update it once.
 * Returns what that first update produced. */
static SpriteUpdateResult set_up_removable_object(ObjectHeader *object) {
    OverworldMapObject *removable = (OverworldMapObject *)object;
    RemovableSpawnPosition *spawn;
    SpritePriorityResult priority;
    u32 layer_priority;
    s32 x, y;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    /* the object type (second spawn parameter) selects the sprite */
    load_object_sprite_sprite_load(REMOVABLE_SPRITE_LOAD_FLAGS, REMOVABLE_SPRITE_CATEGORY,
                                   byte_80A88E0[removable->Param2], object);
    call_sprite_setAnimation_sub_80A8894(0, object);
    load_sprite_animation_data_sprite_loadAnimationData(object);
    call_sprite_noShadow_sub_80A8894(object);

    layer_priority = apply_layer_effect_to_ow_object((LayerPoint *)&removable->X);
    priority = set_sprite_priority_sprite_setPriority_8002E14(layer_priority, object);

    removable->ExtraWord28 = 0;
    x = removable->X;
    y = removable->Y;
    spawn = (RemovableSpawnPosition *)&removable->ExtraWord2c;
    spawn->X = x;
    spawn->Y = y;
    removable->Timer = 0;
    removable->CurState = REMOVABLE_STATE_UPDATE;

    return refresh_removable_object(priority.priorityMask, removable);
}

void init_removable_object(ObjectHeader *object) {
    set_up_removable_object(object);
}

/* ow_initRemovableObject_80A8894(r5 = removable object); r2 comes from the first update, r10 and r11 are left as the callees set them */
Next ow_initRemovableObject_80A8894(void) {
    /* the sprite routines may overwrite r4-r7, which callers expect to keep */
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    R2 = set_up_removable_object(G(ObjectHeader, r5)).palette_record;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── ow_updateRemovableObject_80A88E2 ── */
void remove_map_object(OverworldMapObject *object, u32 sound_r2);
InteractionAreaPacked create_ow_object_interaction_area(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags,
                                                        u32 interactionFlagMask, u32 *interactionFlags);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum { REMOVABLE_OBJECT_AREA_RADIUS_AND_REACH = 0x80A };

/* Remove the current instance of a removable overworld object, register its interaction area
 * at its position again (tied to the word holding its sprite status), reset that word and
 * update its sprite. Returns the result of the sprite update. */
SpriteUpdateResult refresh_removable_object(u32 removal_sound_arg, OverworldMapObject *object) {
    remove_map_object(object, removal_sound_arg);

    create_ow_object_interaction_area(object->X, object->Y, object->Z, REMOVABLE_OBJECT_AREA_RADIUS_AND_REACH,
                                      OW_OBJECT_INTERACTION_AREA_FLAG_0x40000, OW_OBJECT_INTERACTION_AREA_FLAG_0x10000,
                                      &object->ExtraWord28);

    /* cleared after the area is created, which was given this field's address */
    object->ExtraWord28 = 0;
    return sprite_update_frame((ObjectHeader *)object);
}

/* The same update for C callers that need no result. */
void update_removable_object(u32 removal_sound_arg, OverworldMapObject *object) {
    refresh_removable_object(removal_sound_arg, object);
}

/* ow_updateRemovableObject_80A88E2(r2, r5 = overworld object) -> r2 */
Next ow_updateRemovableObject_80A88E2(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R2 = refresh_removable_object(R2, G(OverworldMapObject, R5)).palette_record;
    R4 = saved_r4; /* the original preserves these; the removal's code may reuse them */
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_riseAndFadeEffectTick_80A8918 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);

enum {
    FX_END = 0xFF /* marks the last step in the movement table: the effect is over */
};

/* One frame of an overworld effect object that moves while its color shader
 * ramps up. Each table entry lasts two frames. When the movement table ends,
 * the object frees itself. Returns what the sprite update produced. */
static SpriteUpdateResult advance_rising_fade_effect(OverworldMapObject *obj) {
    u32 step = obj->Timer >> 1;
    u32 rise = byte_80A895C[step];

    if (rise != FX_END) {
        /* the table holds whole units, Z is 16.16 */
        obj->Z += rise << 16;

        /* same intensity on all three 5-bit color channels (a shade of gray) */
        u32 level = byte_80A8970[obj->Timer >> 1];
        u32 color = level | (level << 5) | (level << 10);
        set_color_shader(color, (ObjectHeader *)obj);
    } else {
        free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)obj);
    }

    /* the timer and sprite still advance on the frame the object is freed */
    obj->Timer++;
    return sprite_update_frame((ObjectHeader *)obj);
}

void update_rising_fade_effect(OverworldMapObject *obj) {
    advance_rising_fade_effect(obj);
}

/* ow_riseAndFadeEffectTick_80A8918(r5 = overworld map object) -> r2 (as left by the sprite update) */
Next ow_riseAndFadeEffectTick_80A8918(void) {
    R2 = advance_rising_fade_effect(G(OverworldMapObject, R5)).palette_record;
    RETURN_TO_CALLER();
}

/* ── ow_npcReleaseMapObjectSlot_80A8980 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free the overworld map object held by a map object slot and hand back what the
 * free routine reports, which this function's callers can see. */
static UnscalableResult free_slot_map_object(OverworldMapObject *map_object_slot) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object_slot);
}

/* Release a map object slot by freeing its overworld map object. */
void release_map_object_slot_ow_npcReleaseMapObjectSlot_80A8980(OverworldMapObject *map_object_slot) {
    free_slot_map_object(map_object_slot);
}

/* ow_npcReleaseMapObjectSlot_80A8980 (0x080A8980) */
Next ow_npcReleaseMapObjectSlot_80A8980(void) {
    UnscalableResult freed = free_slot_map_object(G(OverworldMapObject, R5));
    R2 = freed.flag_word;
    R3 = freed.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── ow_removeObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShadowClearResult clear_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_removeShadow calls its typed function clear_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_removeShadow_ow_removeObject(ObjectHeader *object) {
    clear_shadow_flags(object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ow_removeObject(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

event_flag_ids_result event_flag_ids_for_area(u32 base);
typedef struct {
    u32 first_flag_id;
    u32 second_flag_id;
} call_ow_getEventFlagIds_result;
/* generated wrapper: ow_getEventFlagIds calls its typed function event_flag_ids_for_area directly (C values, no guest registers) */
static inline call_ow_getEventFlagIds_result call_ow_getEventFlagIds(u32 base) {
    event_flag_ids_result result = event_flag_ids_for_area(base);
    return (call_ow_getEventFlagIds_result){result.first_flag_id, result.second_flag_id};
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_ow_removeObject(u32 flag) {
    story_flag_set(flag);
}

void add_byte_saturating_at_5(u32 addend);
/* generated wrapper: e_addByteSaturatingAt5 calls its typed function add_byte_saturating_at_5 directly (C values, no guest registers) */
static inline void call_e_addByteSaturatingAt5(u32 addend) {
    add_byte_saturating_at_5(addend);
}

#define OBJ_FLAG_REMOVABLE   0x10000
#define OBJ_STATE_REMOVED    8
#define OBJ_REMOVE_ALT_SOUND 0x1A4

/* Remove an overworld map object: drop its shadow, mark it removed, play a
 * sound and set the event flag that records it. Does nothing unless the object
 * is flagged as removable. `sound_r2` is handed on to PlaySoundEffect. */
void remove_map_object(OverworldMapObject *object, u32 sound_r2) {
    if (!(object->ExtraWord28 & OBJ_FLAG_REMOVABLE)) {
        return;
    }

    bool alternate = object->Param2 != 0;

    call_sprite_removeShadow_ow_removeObject((ObjectHeader *)object);
    object->CurState = OBJ_STATE_REMOVED;
    call_PlaySoundEffect_ow_removeObject(alternate ? OBJ_REMOVE_ALT_SOUND : SOUND_UNK_73, sound_r2);

    /* each event flag index maps to a pair of flags, one per removal kind */
    call_ow_getEventFlagIds_result flags = call_ow_getEventFlagIds(object->Param1);

    if (alternate) {
        call_SetEventFlag_ow_removeObject(flags.second_flag_id);
        call_e_addByteSaturatingAt5(1);
    } else {
        call_SetEventFlag_ow_removeObject(flags.first_flag_id);
    }
}

/* ow_removeObject(r5 = map object, r2 = passed to PlaySoundEffect) */
Next ow_removeObject(void) {
    /* ow_getEventFlagIds overwrites r4, r6 and r7, which our callers expect to keep */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    remove_map_object(G(OverworldMapObject, R5), R2);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_dispatchMovingObjectState_80A89DC ── */
void init_moving_object(OverworldMapObject *obj);
void step_moving_object(OverworldMapObject *object);
void free_moving_object_state(OverworldMapObject *r5);

/* State byte of a moving object: a byte offset into its handler table. */
enum {
    MOVING_STATE_INIT = 0,
    MOVING_STATE_MOVE = 4,
    MOVING_STATE_FREE = 8,
};

/* Run the overworld moving object's current state: spawn setup, step the object and free it at the end,
 * or free it. */
static void dispatch_moving_object_state(OverworldMapObject *object, OverworldMapObject *object_address) {
    switch (object->CurState) {
    case MOVING_STATE_INIT:
        init_moving_object(object);
        break;
    case MOVING_STATE_MOVE:
        step_moving_object(object_address);
        break;
    case MOVING_STATE_FREE:
        free_moving_object_state(object);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* ow_dispatchMovingObjectState_80A89DC(r5 = moving object) */
Next ow_dispatchMovingObjectState_80A89DC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_moving_object_state(G(OverworldMapObject, R5), G(OverworldMapObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_initFlyingObjectSpawn_80A89FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A89FC(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A89FC(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void update_movement_angle(OverworldMapObject *object);
/* generated wrapper: object_updateMovementAngle calls its typed function update_movement_angle directly (C values, no guest registers) */
static inline void call_object_updateMovementAngle_sub_80A89FC(OverworldMapObject *object) {
    update_movement_angle(object);
}

void step_moving_object(OverworldMapObject *object);
/* generated wrapper: ow_stepMovingObjectAndFreeAtEnd_80A8A50 calls its typed function step_moving_object directly (C values, no guest registers) */
static inline void call_ow_stepMovingObjectAndFreeAtEnd_80A8A50(OverworldMapObject *object) {
    step_moving_object(object);
}

enum {
    FLYING_OBJECT_SPRITE_LOAD_FLAGS = 0x80,
    FLYING_OBJECT_SPRITE_CATEGORY = 0x1C,
    FLYING_OBJECT_SPRITE_INDEX = 0x6A,
    ANGLE_HALF_DIRECTION = 0x10, /* half of one of the 8 sectors of the 256-step angle */
    DIRECTION_MASK = 7,          /* 8 facing directions */
    MOVING_OBJECT_STATE_MOVE =
        4,                  /* state of this map object once spawned; the shared names belong to other object types */
    SPAWN_ADVANCE_STEPS = 4 /* movement angle steps taken before the first move */
};

/* Spawn setup for a moving overworld object: load its sprite, face it along its
 * angle, advance its movement angle a few steps, then run its first movement step. */
void init_moving_object(OverworldMapObject *obj) {
    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(FLYING_OBJECT_SPRITE_LOAD_FLAGS, FLYING_OBJECT_SPRITE_CATEGORY,
                                   FLYING_OBJECT_SPRITE_INDEX, (ObjectHeader *)obj);

    /* round the 256-step angle (Param1) to the nearest of 8 directions */
    u32 direction = ((obj->Param1 + ANGLE_HALF_DIRECTION) >> 5) & DIRECTION_MASK;
    call_sprite_setAnimation_sub_80A89FC(byte_80A8A48[direction], (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    call_sprite_noShadow_sub_80A89FC((ObjectHeader *)obj);

    obj->Timer = 0;
    obj->CurState = MOVING_OBJECT_STATE_MOVE;

    for (int i = 0; i < SPAWN_ADVANCE_STEPS; i++) {
        call_object_updateMovementAngle_sub_80A89FC(obj);
    }

    call_ow_stepMovingObjectAndFreeAtEnd_80A8A50(obj);
}

/* ow_initFlyingObjectSpawn_80A89FC(r5 = object) */
Next ow_initFlyingObjectSpawn_80A89FC(void) {
    init_moving_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_stepMovingObjectAndFreeAtEnd_80A8A50 ── */
void update_movement_angle(OverworldMapObject *object);
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Move the flying map object one step, free it once no steps are left, then give its
 * sprite the priority of the layer it is on and animate it (also on the step it is freed).
 * Returns what the sprite update reports. */
static SpriteUpdateResult advance_moving_object(OverworldMapObject *object) {
    update_movement_angle(object);

    /* the remaining step count is a signed halfword starting at Param3 */
    if (*(const s16 *)&object->Param3 <= 0) {
        free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
    }

    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&object->Coords);

    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)object);
    return sprite_update_frame((ObjectHeader *)object);
}

void step_moving_object(OverworldMapObject *object) {
    advance_moving_object(object);
}

/* ow_stepMovingObjectAndFreeAtEnd_80A8A50(r5 = object) -> r2 = palette record address from the sprite update */
Next ow_stepMovingObjectAndFreeAtEnd_80A8A50(void) {
    R2 = advance_moving_object(G(OverworldMapObject, R5)).palette_record;
    RETURN_TO_CALLER();
}

/* ── ow_freeMovingObjectState_80A8A74 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release the moving object's overworld map object slot and hand back what the release reports. */
static UnscalableResult release_moving_object(OverworldMapObject *obj) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)obj);
}

/* Free state handler of the moving-object update: the object is released, nothing else is done. */
void free_moving_object_state(OverworldMapObject *obj) {
    release_moving_object(obj);
}

/* ow_freeMovingObjectState_80A8A74 (080A8A74): r5 -> FreeOverworldMapObject; returns to caller. */
Next ow_freeMovingObjectState_80A8A74(void) {
    UnscalableResult res = release_moving_object(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── object_updateMovementAngle ── */
/* Advance the object one frame along its heading and tick its movement timer.
 * Param1 is the heading angle, Param2 the speed, and the halfword at Param3
 * the number of movement frames remaining. X and Y are fixed-point. */
void update_movement_angle(OverworldMapObject *object) {
    OverworldMapObject *mover = object;
    s32 sine = (s16)math_sinTable[mover->Param1];
    s32 cosine = math_cosTable[mover->Param1];
    u32 speed = mover->Param2;

    /* X follows the sine, Y follows the cosine */
    u32 step_x = (sine * speed) << 6;
    u32 step_y = (cosine * speed) << 6;

    mover->X += step_x;
    mover->Y += step_y;

    /* count down, but never take the timer below zero */
    s16 *timer = (s16 *)&mover->Param3;
    s32 frames_left = *timer;
    if (frames_left >= 1) {
        *timer = frames_left - 1;
    }
}

/* object_updateMovementAngle(r5 = object) */
Next object_updateMovementAngle(void) {
    update_movement_angle(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowUpdateObjectFromRecord_80A8AB4 ── */
u8 *cybercrow_record_address(u32 index);
void init_cybercrow(OverworldMapObject *crow, BattleObject *behavior);
void dispatch_cybercrow_behavior(ObjectHeader *state, OverworldMapObject *crow);
u32 free_cybercrow_map_object(OverworldMapObject *map_object);

/* One crow's record, layout as this function uses it: the position is kept here in s16.16. */
typedef struct {
    u8 pad_00[8];
    s32 X;
    s32 Y;
    s32 Z;
} CybercrowRecord;

/* The object's state is a byte offset into the handler table. */
enum {
    STATE_INIT_ow_cybercrowUpdateObjectFromRecord_80A8AB4 = 0,
    STATE_BEHAVIOR = 4,
    STATE_FREE_ow_cybercrowUpdateObjectFromRecord_80A8AB4 = 8,
};

/* Update one overworld CyberCrow: load its position from the crow record into the object,
 * run the handler for its current state, then save the position back to the record. */
static void update_cybercrow(OverworldMapObject *object) {
    CybercrowRecord *record = (CybercrowRecord *)cybercrow_record_address(object->Param1);

    s32 x = record->X;
    s32 y = record->Y;
    s32 z = record->Z;
    object->X = x;
    object->Y = y;
    object->Z = z;

    switch (object->CurState) {
    case STATE_INIT_ow_cybercrowUpdateObjectFromRecord_80A8AB4:
        init_cybercrow(object, (BattleObject *)record);
        break;
    case STATE_BEHAVIOR:
        dispatch_cybercrow_behavior((ObjectHeader *)record, object);
        break;
    case STATE_FREE_ow_cybercrowUpdateObjectFromRecord_80A8AB4:
        free_cybercrow_map_object(object);
        break;
    default:
        break; /* no handler: outside the table */
    }

    x = object->X;
    y = object->Y;
    z = object->Z;
    record->X = x;
    record->Y = y;
    record->Z = z;
}

/* ow_cybercrowUpdateObjectFromRecord_80A8AB4(r5 = CyberCrow object) */
Next ow_cybercrowUpdateObjectFromRecord_80A8AB4(void) {
    update_cybercrow(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowInitObject_80A8AF4 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
u32 dir_to_anim_index(BattleObject *object_addr);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void dispatch_cybercrow_behavior(ObjectHeader *state, OverworldMapObject *crow);

enum { CROW_INITIAL_FLAGS = 3, CROW_INITIAL_STATE = 4, CROW_INITIAL_TIMER = 0 };

/* sprite_load arguments for the Cybercrow's sprite */
enum { CROW_SPRITE_LOAD_MODE = 0x80, CROW_SPRITE_CATEGORY = 0x1C, CROW_SPRITE_INDEX = 0x66 };

/* Initialise the overworld Cybercrow: load its sprite, face it the right way
 * without a shadow, then run its behaviour for the first time. */
void init_cybercrow(OverworldMapObject *crow, BattleObject *behavior) {
    ObjectHeader *crow_header = (ObjectHeader *)crow;

    crow->Flags = CROW_INITIAL_FLAGS;
    load_object_sprite_sprite_load(CROW_SPRITE_LOAD_MODE, CROW_SPRITE_CATEGORY, CROW_SPRITE_INDEX, crow_header);

    u32 anim_index = dir_to_anim_index(behavior);
    crow->Param4 = anim_index;
    set_sprite_animation_sprite_setAnimation(crow_header, anim_index);
    load_sprite_animation_data_sprite_loadAnimationData(crow_header);
    set_sprite_no_shadow(crow_header);

    crow->Timer = CROW_INITIAL_TIMER;
    crow->CurState = CROW_INITIAL_STATE;

    dispatch_cybercrow_behavior((ObjectHeader *)behavior, crow);
}

/* ow_cybercrowInitObject_80A8AF4(r5 = Cybercrow object, r7 = its state) */
Next ow_cybercrowInitObject_80A8AF4(void) {
    init_cybercrow(G(OverworldMapObject, R5), G(BattleObject, R7));
    RETURN_TO_CALLER();
}

/* ── ow_freeCybercrowObject_80A8B24 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free the Cybercrow overworld map object. Returns the sprite offset or flag bit
 * mask that the release leaves behind, which callers of this function receive. */
u32 free_cybercrow_map_object(OverworldMapObject *map_object) {
    UnscalableResult freed = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
    return freed.offset_or_mask;
}

/* ow_freeCybercrowObject_80A8B24(r5 = map object) -> r3 */
Next ow_freeCybercrowObject_80A8B24(void) {
    R3 = free_cybercrow_map_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowDispatchBehavior_80A8B2C ── */
/* the handlers of off_80A8B40 (typed functions, called directly) */
void update_cybercrow_orbit(OverworldMapObject *crow, void *state);
void cybercrow_step(OverworldMapObject *crow, Rec_cybercrow_countdown_near_player_state *state);
void update_cybercrow_sub_80A8C08(OverworldMapObject *crow, u8 *activeFlagAddr_addr);
/* Selectors of off_80A8B40 (a byte offset; the ROM words, in order: 0x080a8b4d, 0x080a8bbd, 0x080a8c09). */
enum {
    RUN_OBJECT_CYBERCROW_ORBIT_UPDATE = 0,
    RUN_SUB_80A8BBC = 4,
    RUN_OW_CYBERCROW_ORBIT_AND_HOVER_STEP_80A8C08 = 8,
};

/* Run the cybercrow's current behaviour. Byte 1 of its object header is the behaviour,
 * stored as a byte offset into the handler table (orbit update and two others). */
void dispatch_cybercrow_behavior(ObjectHeader *state, OverworldMapObject *crow) {
    u32 behaviorOffset = state->Index;
    /* ROM table of cybercrow behaviour handler addresses, indexed by byte offset */

    switch (behaviorOffset) {
    case RUN_OBJECT_CYBERCROW_ORBIT_UPDATE:
        update_cybercrow_orbit(crow, state);
        break;
    case RUN_SUB_80A8BBC:
        cybercrow_step(crow, (Rec_cybercrow_countdown_near_player_state *)state);
        break;
    case RUN_OW_CYBERCROW_ORBIT_AND_HOVER_STEP_80A8C08:
        update_cybercrow_sub_80A8C08(crow, (u8 *)state);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf000b5f0) */
        break;
    }
}

/* ow_cybercrowDispatchBehavior_80A8B2C(r7 = cybercrow state, r5 = its object) */
Next ow_cybercrowDispatchBehavior_80A8B2C(void) {
    dispatch_cybercrow_behavior(G(ObjectHeader, R7), G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_cybercrowOrbitUpdate ── */
void trigger_npc_cutscene(OverworldMapObject *npc);
u32 cybercrow_update_blocked_head(void);
AngleStep step_angle_toward_target(s32 maxStep, Rec_step_angle_toward_target_mover *mover,
                                   Rec_step_angle_toward_target_state *state);
void refresh_object_sprite_priority(OverworldMapObject *object);
u32 dir_to_anim_index(BattleObject *object);
void change_sprite_animation(u32 animation, BattleObject *object);
Rec_enqueue_object_interaction_area_object *enqueue_object_interaction_area(
    Rec_enqueue_object_interaction_area_object *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void cybercrow_countdown_near_player(OverworldMapObject *crow, Rec_cybercrow_countdown_near_player_state *state);
void update_jittering_effect(OverworldMapObject *object, Rec_update_jittering_effect_effect *effect);
OWPlayerCoords read_ow_player_coords(void);

enum {
    CROW_ORBIT_TURN_STEP = 0x85, /* the most it turns in a frame, 8.8 fixed point */
    CROW_ANGLE_FRACTION_BITS = 8,
    CROW_ANGLE_STEPS = 0x100, /* of a full turn, in the tables */
    CROW_STEP_SPEED = 8,      /* multiplier for the cos/sin of the heading */
    CROW_STEP_SHIFT = 5,
    CROW_HEIGHT_ABOVE_PLAYER = 0x14 << 16
};

/* Turn the crow's sprite as its state says and queue its interaction area. */
void refresh_cybercrow_sprite(OverworldMapObject *crow, void *state) {
    refresh_object_sprite_priority(crow);
    change_sprite_animation(dir_to_anim_index(state), (BattleObject *)crow);
    enqueue_object_interaction_area((Rec_enqueue_object_interaction_area_object *)crow);
}

/* Per-frame update of the Cybercrow: unless blocked, run its trigger and timers,
 * steer it around, hover it above the player's height and refresh its sprite.
 * The sprite is always advanced. */
void update_cybercrow_orbit(OverworldMapObject *crow, void *state) {
    if (cybercrow_update_blocked_head() == 0) {
        trigger_npc_cutscene(crow);
        cybercrow_countdown_near_player(crow, state);
        update_jittering_effect(crow, state);

        u32 heading =
            step_angle_toward_target(CROW_ORBIT_TURN_STEP, (Rec_step_angle_toward_target_mover *)crow, state).angle;
        u32 table_index = (heading >> CROW_ANGLE_FRACTION_BITS) % CROW_ANGLE_STEPS;
        s32 cosine = math_cosTable[table_index];
        s32 sine = (s16)math_sinTable[table_index];
        crow->X -= (cosine * CROW_STEP_SPEED) << CROW_STEP_SHIFT;
        crow->Y -= (sine * CROW_STEP_SPEED) << CROW_STEP_SHIFT;
        crow->Z = CROW_HEIGHT_ABOVE_PLAYER + read_ow_player_coords().z;

        refresh_cybercrow_sprite(crow, state);
    }
    sprite_update_frame((ObjectHeader *)crow);
}

/* object_cybercrowOrbitUpdate(r5 = crow object, r7 = its state) */
Next object_cybercrowOrbitUpdate(void) {
    update_cybercrow_orbit(G(OverworldMapObject, R5), G(void, R7));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowTurnUntilAligned_80A8BBC ── */
void trigger_npc_cutscene(OverworldMapObject *npc);
u32 cybercrow_update_blocked_head(void);
AngleStep step_angle_toward_target(s32 maxStep, Rec_step_angle_toward_target_mover *mover,
                                   Rec_step_angle_toward_target_state *state);
void refresh_cybercrow_sprite(OverworldMapObject *crow, void *state);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void set_random_timer(u32 crow_id);
void reseed_crow_record(u32 crowId);

enum {
    CYBERCROW_TURN_STEP = 0x400,      /* the most it turns in a frame, 8.8 fixed point */
    CYBERCROW_ALIGNED_WITHIN = 0x400, /* of its turn in this frame, 16.16 */
    CYBERCROW_TURN_SHIFT = 8
};

/* Per-frame step of a Cybercrow that turns on the spot. Unless blocked: run the cutscene trigger and turn toward the
 * player; once the turn is small enough, fly on and set the crow's timers anew. The sprite is always advanced. */
void cybercrow_step(OverworldMapObject *crow, Rec_cybercrow_countdown_near_player_state *state) {
    if (cybercrow_update_blocked_head() == 0) {
        trigger_npc_cutscene(crow);

        u32 turned = step_angle_toward_target(CYBERCROW_TURN_STEP, (Rec_step_angle_toward_target_mover *)crow,
                                              (Rec_step_angle_toward_target_state *)state)
                         .step
                     << CYBERCROW_TURN_SHIFT;
        s32 amount = (s32)turned < 0 ? -turned : turned;
        if (amount <= CYBERCROW_ALIGNED_WITHIN) {
            state->unk_01 = 0; /* the orbit again */
            set_random_timer(crow->Param1);
            reseed_crow_record(crow->Param1);
        }

        refresh_cybercrow_sprite(crow, state);
    }
    sprite_update_frame((ObjectHeader *)crow);
}

/* ow_cybercrowTurnUntilAligned_80A8BBC(r5 = crow object, r7 = its state) */
Next ow_cybercrowTurnUntilAligned_80A8BBC(void) {
    cybercrow_step(G(OverworldMapObject, R5), G(Rec_cybercrow_countdown_near_player_state, R7));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowOrbitAndHoverStep_80A8C08 ── */
u32 cybercrow_update_blocked_head(void);
AngleResult calc_angle(u32 first, u32 second);
OWPlayerCoords read_ow_player_coords(void);
SubEntryAttr read_sub_entry_attr(ObjectHeader *obj);
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
void refresh_object_sprite_priority(OverworldMapObject *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    CROW_FLEE_SPEED = 0x80,      /* scale applied to the heading's cosine/sine */
    CROW_HOVER_HEIGHT = 0x140000 /* height kept above the player (16.16 fixed point) */
};

/* Fly the cybercrow directly away from the overworld player. */
static void cybercrow_flee_from_player(OverworldMapObject *crow) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;

    /* heading from the player to the crow */
    u32 dy = crow->Y - player->Y;
    u32 dx = crow->X - player->X;
    u32 angle = calc_angle(dy, dx).angle & 0xFF;

    s32 cosine = math_cosTable[angle];
    s32 sine = (s16)math_sinTable[angle];
    u32 stepX = (cosine * CROW_FLEE_SPEED) << 5;
    u32 stepY = (sine * CROW_FLEE_SPEED) << 5;

    crow->X += stepX;
    crow->Y += stepY;
}

/* Per-frame update of a fleeing cybercrow. Unless updates are blocked, move it, and free the
 * object (clearing its active byte) when its hidden-flag check finds the flag clear. The sprite is
 * animated either way. */
void update_cybercrow_sub_80A8C08(OverworldMapObject *crow, u8 *activeFlagAddr_addr) {

    if (cybercrow_update_blocked_head() == 0) {
        cybercrow_flee_from_player(crow);

        crow->Z = CROW_HOVER_HEIGHT + read_ow_player_coords().z;

        if (read_sub_entry_attr((ObjectHeader *)crow).hidden == 0) {
            *activeFlagAddr_addr = 0;
            free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)crow);
        }
        refresh_object_sprite_priority(crow);
    }
    sprite_update_frame((ObjectHeader *)crow);
}

/* ow_cybercrowOrbitAndHoverStep_80A8C08(r5 = crow object, r7 = its active byte, r10 = toolkit) */
Next ow_cybercrowOrbitAndHoverStep_80A8C08(void) {
    update_cybercrow_sub_80A8C08(G(OverworldMapObject, R5), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_dirToAnimIndex ── */
/* Angle rounding and quadrant mask for the facing-direction conversion. */
enum {
    ANGLE_ROUNDING_BIAS = 0x20, /* half a quarter turn (64 steps / 2): rounds to nearest quadrant */
    DIRECTION_QUADRANT_MASK = 3 /* four quadrants per turn */
};

/* Pick one of the four directional animations for a sprite.
 * The halfword at +4 of the object is its angle (high byte: 256 steps per turn).
 * The angle is rounded to the nearest quarter turn, and the ROM table maps
 * that quadrant to an animation index (2, 3, 0, 1). */
u32 dir_to_anim_index(BattleObject *object) {
    /* The angle is the high byte of the halfword at oBattleObject_Params (+4). */
    u32 angle = (object->Params & 0xFFFF) >> 8;
    u32 quadrant = ((angle + ANGLE_ROUNDING_BIAS) >> 6) & DIRECTION_QUADRANT_MASK;

    return dword_80A8C94[quadrant];
}

/* sprite_dirToAnimIndex(r7 = object) -> r0 = animation index */
Next sprite_dirToAnimIndex(void) {
    R0 = dir_to_anim_index(G(BattleObject, R7));
    RETURN_TO_CALLER();
}

/* ── ow_refreshObjectSpritePriority ── */
s32 check_z_coord_modifiers(SourceCoords *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

/* Recompute an overworld object's sprite priority from the layer it stands on.
 * The object's height is swapped out temporarily so the layer effect is applied using the
 * height found by the Z-coordinate modifier check, then the original value is restored. */
void refresh_object_sprite_priority(OverworldMapObject *object) {
    s32 saved_z = object->Z;

    u32 modified_height = check_z_coord_modifiers((SourceCoords *)&object->X);
    object->Z = modified_height << 16;

    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&object->X);
    object->Z = saved_z;

    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)object);
}

/* ow_refreshObjectSpritePriority(r5 = overworld object) */
Next ow_refreshObjectSpritePriority(void) {
    u32 caller_lr = LR;
    refresh_object_sprite_priority(G(OverworldMapObject, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── sprite_changeAnimation ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_changeAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sprite_changeAnimation(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

/* Switch the object's sprite to `animation`, unless it is already the current one
 * (so a running animation is not restarted). Param4 remembers which animation
 * the object last switched to. */
void change_sprite_animation(u32 animation, BattleObject *object) {
    if (animation == object->Param4) {
        return;
    }

    object->Param4 = animation;
    call_sprite_setAnimation_sprite_changeAnimation(animation, (ObjectHeader *)object);
    call_sprite_loadAnimationData_sprite_changeAnimation((ObjectHeader *)object);
}

/* sprite_changeAnimation(r0 = animation, r5 = object); r5 is left unchanged */
Next sprite_changeAnimation(void) {
    change_sprite_animation(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowWobbleHeadingTick_80A8CCC ── */
RngStep advance_rng_GetRNG(void);
void reseed_crow_record(u32 crowId);

enum {
    STATE_COUNTDOWN = 2, /* effect state in which the timer runs */
    JITTER_RANGE = 0x60,
    DIRECTION_ROLL_MASK = 7,      /* the direction is rolled out of 8 values */
    REVERSED_DIRECTION_ROLLS = 4, /* rolls below this flip the direction */
};

/* A random offset of up to 0x5F whole units (8.8 fixed point), in either direction. */
static u32 random_jitter(void) {
    u32 magnitude = bios_divide(advance_rng_GetRNG().result, JITTER_RANGE).remainder << 8;

    /* Half of the 8 possible rolls flip the direction. */
    if ((advance_rng_GetRNG().result & DIRECTION_ROLL_MASK) < REVERSED_DIRECTION_ROLLS) {
        return 0 - magnitude;
    }
    return magnitude;
}

/* Effect update. While in the countdown state, wait for the timer to run out,
 * then shift the effect's value at +4 by a random amount. On expiry, or in any
 * other state, rearm the random countdown of the crow record named by the
 * object's first parameter. */
void update_jittering_effect(OverworldMapObject *object, Rec_update_jittering_effect_effect *effect) {
    if (effect->unk_00 == STATE_COUNTDOWN) {
        s32 timer = effect->unk_02 - 1;
        effect->unk_02 = timer;
        if (timer > 0) {
            return;
        }

        u32 jitter = random_jitter();
        effect->unk_04 += jitter;
    }

    reseed_crow_record(object->Param1);
}

/* ow_cybercrowWobbleHeadingTick_80A8CCC(r5 = object, r7 = effect state) */
Next ow_cybercrowWobbleHeadingTick_80A8CCC(void) {
    update_jittering_effect(G(OverworldMapObject, R5), G(Rec_update_jittering_effect_effect, R7));
    RETURN_TO_CALLER();
}

/* ── ow_stepAngleTowardTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AngleResult calc_angle(u32 first, u32 second);
/* generated wrapper: calcAngle_800117C calls its typed function calc_angle directly (C values, no guest registers) */
static inline u32 call_calcAngle_800117C_ow_stepAngleTowardTarget(u32 first, u32 second) {
    return calc_angle(first, second).angle;
}

/* Turn the object's heading toward the angle defined by its offset from the
 * overworld player, moving by at most maxStep per call. */
AngleStep step_angle_toward_target(s32 maxStep, Rec_step_angle_toward_target_mover *mover,
                                   Rec_step_angle_toward_target_state *state) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    u32 playerY = player->Y;
    u32 playerX = player->X;
    u32 dy = mover->unk_10 - playerY;
    u32 dx = mover->unk_0C - playerX;

    u32 targetAngle = call_calcAngle_800117C_ow_stepAngleTowardTarget(dy, dx) << 8;

    /* Signed 16-bit difference, so the turn takes the shorter way round. */
    s32 diff = (s16)(targetAngle - state->unk_04);

    s32 magnitude = diff < 0 ? -diff : diff;
    if (magnitude > maxStep) {
        magnitude = maxStep;
    }

    AngleStep result;
    result.step = diff < 0 ? 0u - magnitude : magnitude;
    result.angle = state->unk_04 + result.step;
    state->unk_04 = result.angle;
    return result;
}

/* ow_stepAngleTowardTarget(r0 = max step, r5 = object, r7 = state, r10 = toolkit)
 * -> r0 = new angle, r1 = applied step */
Next ow_stepAngleTowardTarget(void) {
    AngleStep result = step_angle_toward_target((s32)R0, G(Rec_step_angle_toward_target_mover, R5),
                                                G(Rec_step_angle_toward_target_state, R7));
    R0 = result.angle;
    R1 = result.step;
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowCountdownWhileNearPlayer_80A8D42 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hypot_fixed12(s32 x, s32 y);
void set_random_timer(u32 crow_id);

/* The countdown only runs while the player is closer than this (16.16 fixed point). */
#define CYBERCROW_PLAYER_RANGE (0x14 << 16)

enum {
    CROW_ACTION_TIMER_EXPIRED = 4,
};

/* While the overworld player is near the cybercrow, count its timer down and
 * switch to the next action when it runs out. If the player is out of range,
 * set a new random timer instead. */
void cybercrow_countdown_near_player(OverworldMapObject *crow, Rec_cybercrow_countdown_near_player_state *state) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    u32 player_y = player->Y;
    u32 player_x = player->X;
    u32 dy = crow->Y - player_y;
    u32 dx = crow->X - player_x;
    s32 distance = hypot_fixed12(dy, dx);

    if (distance < CYBERCROW_PLAYER_RANGE) {
        s32 frames_left = state->unk_06 - 1;

        state->unk_06 = frames_left;
        if (frames_left <= 0) {
            state->unk_01 = CROW_ACTION_TIMER_EXPIRED;
        }
    } else {
        set_random_timer(crow->Param1);
    }
}

/* ow_cybercrowCountdownWhileNearPlayer_80A8D42(r5 = cybercrow object, r7 = its state, r10 = toolkit) */
Next ow_cybercrowCountdownWhileNearPlayer_80A8D42(void) {
    u32 saved[4] = {R4, R5, R6, R7};
    cybercrow_countdown_near_player(G(OverworldMapObject, R5), G(Rec_cybercrow_countdown_near_player_state, R7));
    R4 = saved[0];
    R5 = saved[1];
    R6 = saved[2];
    R7 = saved[3];
    RETURN_TO_CALLER();
}

/* ── ow_enqueueObjectInteractionArea ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InteractionAreaPacked create_ow_object_interaction_area(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags,
                                                        u32 interactionFlagMask, u32 *interactionFlags);
/* generated wrapper: createOWObjectInteractionArea_80037ac calls its typed function create_ow_object_interaction_area directly (C values, no guest registers) */
static inline void call_createOWObjectInteractionArea_80037ac(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags,
                                                              u32 interactionFlagMask, u32 interactionFlags) {
    create_ow_object_interaction_area(x, y, z, radiusAndReach, flags, interactionFlagMask, G(u32, interactionFlags));
}

/* Overworld object fields used here */
#define OBJECT_AREA_VALUE_OFFSET 0x24

/* The area sits 20.0 (16.16 fixed point) below the object's Z */
#define AREA_Z_DROP (0x14 << 16)
/* Size argument of the interaction area */
#define AREA_SIZE 0x808

/* Register the object's interaction area for this frame, handing over the
 * address of its +0x24 word, then clear that word. Returns the object. */
Rec_enqueue_object_interaction_area_object *enqueue_object_interaction_area(
    Rec_enqueue_object_interaction_area_object *object) {
    u32 x = object->unk_0C;
    u32 y = object->unk_10;
    u32 z = object->unk_14 - AREA_Z_DROP;

    call_createOWObjectInteractionArea_80037ac(x, y, z, AREA_SIZE, OW_OBJECT_INTERACTION_AREA_FLAG_0x40000,
                                               OW_OBJECT_INTERACTION_AREA_FLAG_0x10000,
                                               (uintptr_t)object + OBJECT_AREA_VALUE_OFFSET);

    object->unk_24 = 0;
    return object;
}

/* ow_enqueueObjectInteractionArea(r5 = overworld object) -> r5 (unchanged) */
Next ow_enqueueObjectInteractionArea(void) {
    u32 saved_r4 = R4; /* the call's arguments overwrite r4 and r6 */
    u32 saved_r6 = R6;
    R5 = (u32)(uintptr_t)enqueue_object_interaction_area(G(Rec_enqueue_object_interaction_area_object, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── npc_triggerCutscene ── */
bool player_advance_allowed(void);
SubEntryAttr read_sub_entry_attr(ObjectHeader *obj);
u32 crow_lesson_area_index(void);
u32 start_cutscene_StartCutscene(u32 script, u32 param);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void set_random_timer(u32 crow_id);
void reseed_crow_record(u32 crowId);

/* Sound played when the cutscene starts */
#define SOUND_TRIGGER_CUTSCENE  0x122
#define CUTSCENE_SCRIPT_808C315 0x808C315
/* The word that the interaction area reports to, here in the object's Timer: the player acted on it */
#define NPC_CUTSCENE_FLAG 0x10000

/* When the player may act and has acted on this visible object, start its cutscene and set the crow's timers anew. */
void trigger_npc_cutscene(OverworldMapObject *npc) {
    if (!player_advance_allowed() || read_sub_entry_attr((ObjectHeader *)npc).hidden == 0 ||
        !(npc->Timer & NPC_CUTSCENE_FLAG)) {
        return;
    }

    start_cutscene_StartCutscene(CUTSCENE_SCRIPT_808C315, crow_lesson_area_index());
    play_sound_effect(SOUND_TRIGGER_CUTSCENE, 0);
    set_random_timer(npc->Param1);
    reseed_crow_record(npc->Param1);
}

/* npc_triggerCutscene(r5 = object) */
Next npc_triggerCutscene(void) {
    trigger_npc_cutscene(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowIsUpdateBlocked_80A8DF0 ── */
/* Cybercrow update gate (080A8DF0). Returns 1 when the Cybercrow object must not run its behaviour
 * this frame, else 0. The shared tail takes the running "blocked" value, so the loc_80A8E0A entry
 * passes in the value its caller holds. */

u32 chatbox_mask_eFlags(u32 flag_mask);
u32 check_original_cutscene_script_pos(u32 scriptPos, u32 *posOut, u32 *flagOut);
u32 cutscene_script_position(void);
OwBusyQuery owPlayer_queryBusy(void);
u32 screen_fade_active_flag(void);

enum { CHATBOX_FLAG_BLOCKS_CYBERCROW = 0x80 };

/* Shared tail (from loc_80A8E0A): a busy player or active cutscene keeps the block, and so does
 * a screen fade check that reports 1; otherwise the block is lifted. */
static u32 cybercrow_block_tail(u32 blocked) {
    if (owPlayer_queryBusy().busy != 0) {
        return blocked;
    }
    if (screen_fade_active_flag() == 1) {
        return blocked;
    }
    return 0;
}

/* Head of the gate: the chatbox flag blocks outright, and so does a loaded cutscene script other
 * than the crow lesson one; otherwise the shared tail decides. */
u32 cybercrow_update_blocked_head(void) {
    const u32 blocked = 1;
    u32 original_script_pos;
    u32 position_check_flag;

    if (chatbox_mask_eFlags(CHATBOX_FLAG_BLOCKS_CYBERCROW) != 0) {
        return blocked;
    }
    if (check_original_cutscene_script_pos(A_byte_808C2F0, &original_script_pos, &position_check_flag) == 0 &&
        cutscene_script_position() != 0) {
        return blocked;
    }
    return cybercrow_block_tail(blocked);
}

Next ow_cybercrowIsUpdateBlocked_80A8DF0(void) {
    R0 = cybercrow_update_blocked_head();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

Next loc_80A8E0A(void) {
    R0 = cybercrow_block_tail(R4);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}
