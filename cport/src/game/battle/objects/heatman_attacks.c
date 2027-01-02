/*
 * battle/objects/heatman_attacks.c
 * Attack objects of HeatMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x25_80C8AA4 ── */
/* the handlers of off_80C8ABC (typed functions, called directly) */
void init_battle_object_sub_80C8AC8(BattleObject *obj);
void update_collision_state(BattleObject *object);
void destroy_object_object_destroyThunk(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x25_80C8AA4(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of this battle object: run its current state
 * (sub_80C8AC8, battle_collisionStateUpdate or object_destroyThunk),
 * then update its sprite with the paused-aware routine.
 * CurState is already a byte offset into the table of word pointers.
 * object and object_addr are the same object (as a pointer and as a guest address).
 * Returns the object address the sprite update leaves behind. */
static u32 update_object_t3_0x25_80C8AA4(BattleObject *object, BattleObject *object_addr) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_sub_80C8AC8(object);
        break;
    case CUR_STATE_UPDATE:
        update_collision_state(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_object_destroyThunk(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf745b500) */
        break;
    }
    /* The state handlers keep the same object in place. */
    u32 sprite_result = call_object_updateSpritePaused_t3_0x25_80C8AA4(object_addr);
    return sprite_result;
}

/* t3_0x25_80C8AA4(r5 = battle object); other registers and flags are left as the callees set them */
Next t3_0x25_80C8AA4(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = update_object_t3_0x25_80C8AA4(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── sub_80C8AC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80C8AC8(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80C8AC8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80C8AC8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sub_80C8AC8(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80C8AC8(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80C8AC8(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80C8AC8(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline u32 call_object_createCollisionData_sub_80C8AC8(BattleObject *object) {
    CollisionAlloc result = create_collision_data(object);
    return (u32)(uintptr_t)result.data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
typedef struct {
    u32 value;
    bool z;
    bool n;
} call_object_freeMemory_result_sub_80C8AC8;
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline call_object_freeMemory_result_sub_80C8AC8 call_object_freeMemory_sub_80C8AC8(BattleObject *obj) {
    UnscalableResult result = release_battle_object_memory(obj);
    return (call_object_freeMemory_result_sub_80C8AC8){result.value, (u32)result.flags_a + (u32)result.flags_b == 0,
                                                       (s32)((u32)result.flags_a + (u32)result.flags_b) < 0};
}

CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data_reporting_frozen_flags directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_sub_80C8AC8(u32 out_ptr, u32 table_self, u32 table_target,
                                                             u32 hit_modifier, BattleObject *r5) {
    u32 frozen_self_flags = table_target;
    CollisionSetupResult result = setup_collision_data_reporting_frozen_flags(
        G(CollisionData, out_ptr), r5, r5, table_self, table_target, hit_modifier, &frozen_self_flags);
    return result.status_arg;
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_sub_80C8AC8(u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80C8AC8(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80C8AC8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Sprite (category, index) loaded for this object. */
#define INIT_SPRITE_LOAD_MODE 0x80
#define INIT_SPRITE_CATEGORY  0x10
#define INIT_SPRITE_INDEX     0x1A
#define INIT_SOUND_EFFECT     0x106

enum {
    INIT_COLLISION_SELF_TYPE = 4,   /* index into the self collision-type flag table */
    INIT_COLLISION_TARGET_TYPE = 5, /* index into the target collision-type flag table */
    INIT_COLLISION_HIT_MODIFIER = 3,
    INIT_SOUND_PARAM = 0 /* this caller has no second sound argument of its own */
};

/* Initialize state of a battle object: place it on its panel, set up its sprite
 * and collision data, play its spawn sound and move it to the update state.
 * If no collision data can be allocated, the object frees itself instead. */
void init_battle_object_sub_80C8AC8(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_sub_80C8AC8(obj);
    obj->Z16 = 0;

    load_object_sprite_sprite_load(INIT_SPRITE_LOAD_MODE, INIT_SPRITE_CATEGORY, INIT_SPRITE_INDEX, (ObjectHeader *)obj);
    call_sprite_noShadow_sub_80C8AC8((ObjectHeader *)obj);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    /* start animation 0 with palette 0, facing the object's side */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_sub_80C8AC8(0, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_sub_80C8AC8((ObjectHeader *)obj);
    call_sprite_setPalette_sub_80C8AC8(0, (ObjectHeader *)obj);
    u32 flip = call_object_getFlip_sub_80C8AC8(obj);
    call_sprite_setFlip_sub_80C8AC8(flip, (uintptr_t)obj);

    u32 collision = call_object_createCollisionData_sub_80C8AC8(obj);
    if (collision == 0) {
        call_object_freeMemory_sub_80C8AC8(obj);
        return;
    }

    call_object_setupCollisionData_sub_80C8AC8(collision, INIT_COLLISION_SELF_TYPE, INIT_COLLISION_TARGET_TYPE,
                                               INIT_COLLISION_HIT_MODIFIER, obj);
    call_object_setCollisionHitEffect_sub_80C8AC8(1, obj);
    present_collision_data(obj);

    obj->PhaseInitialized = 0;
    u32 front = call_object_getFrontDirection_sub_80C8AC8(obj);
    obj->Param4 = front;

    call_PlaySoundEffect_sub_80C8AC8(INIT_SOUND_EFFECT, INIT_SOUND_PARAM);
    obj->CurState_CurAction = CUR_STATE_UPDATE;
}

Next sub_80C8AC8(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_battle_object_sub_80C8AC8(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_collisionStateUpdate ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 update_panel_hopper(BattleObject *obj);

/* Byte offsets into the action handler table. */
enum { ACTION_HOP_BETWEEN_PANELS = 0 };

/* Per-frame collision handling for a battle object. The object is destroyed when the
 * battle-over check returns nonzero or it has collided with something. Otherwise, outside
 * of time stop, it runs its action update and presents its collision data again. */
void update_collision_state(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    bool destroy = check_battle_over().result != 0;
    if (!destroy) {
        destroy = object->CollisionDataPtr->FlagsFromCollision != 0;
    }

    if (destroy) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (battle_time_stop_flag() != 0) {
        return;
    }

    switch (object->CurAction) {
    case ACTION_HOP_BETWEEN_PANELS:
        update_panel_hopper(object);
        break;
    default: /* past the end of the handler table: never happens */
        break;
    }

    present_collision_data(object);
}

Next battle_collisionStateUpdate(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_collision_state(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_hopBetweenPanelsUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 valid;
    bool c;
    bool v;
} call_object_isValidPanel_result_battle_hopBetweenPanelsUpdate;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_battle_hopBetweenPanelsUpdate
call_object_isValidPanel_battle_hopBetweenPanelsUpdate(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_battle_hopBetweenPanelsUpdate){
        result.valid, (u32)result.compared >= (u32)result.limit,
        ((((u32)result.compared ^ (u32)result.limit) &
          ((u32)result.compared ^ ((u32)result.compared - (u32)result.limit))) >>
         31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_hopBetweenPanelsUpdate(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_hopBetweenPanelsUpdate(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_hopBetweenPanelsUpdate(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_hopBetweenPanelsUpdate(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_hopBetweenPanelsUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battle_hopBetweenPanelsUpdate(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

enum {
    HOP_AIRBORNE_Z = 0xF0,         /* height while off the field between panels */
    HOP_LAND_SOUND = 0x106,        /* sound effect played on landing */
    HOP_PANEL_REQUIRED_FLAG = 0x10 /* panel flag without which the hopper is destroyed */
};

/* (Re)start the hop timer: Param2 + Param3 frames. Returns the airborne frame count (Param3). */
static u32 start_hop_timer(BattleObject *obj) {
    u32 hopFrames = obj->Param2;
    u32 landFrames = obj->Param3;

    obj->Timer = hopFrames + landFrames;
    return landFrames;
}

/* Remove the object: it can't hop any further. Returns the result of clearing its collision region. */
static u32 destroy_hopper(BattleObject *obj) {
    u32 clearResult = call_object_clearCollisionRegion_battle_hopBetweenPanelsUpdate(obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return clearResult;
}

/* Move the object onto its new panel and begin the next hop. */
static u32 land_and_start_next_hop(BattleObject *obj) {
    u32 soundParam;

    call_object_setCoordinatesFromPanels_battle_hopBetweenPanelsUpdate(obj);
    soundParam = update_collision_panels_object_updateCollisionPanels(obj).old_x; /* passed on to the sound call */
    call_object_setCollisionRegion_battle_hopBetweenPanelsUpdate(1, obj);
    obj->Z16 = 0;
    call_PlaySoundEffect_battle_hopBetweenPanelsUpdate(HOP_LAND_SOUND, soundParam);

    return start_hop_timer(obj);
}

/* Per-frame update of an object that hops from panel to panel.
 * Param1: bounce back at the edge of the field; Param2 + Param3: frames per hop
 * (airborne once the timer is down to Param3); Param4: signed X step.
 * PhaseInitialized is set once the object has bounced. */
u32 update_panel_hopper(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        return start_hop_timer(obj);
    }

    u32 timer = obj->Timer - 1;
    obj->Timer = timer;
    u32 landFrames = obj->Param3;

    /* Time to leave the panel: stop colliding and go airborne. */
    if (timer == landFrames) {
        u32 clearResult = call_object_clearCollisionRegion_battle_hopBetweenPanelsUpdate(obj);
        obj->Z16 = HOP_AIRBORNE_Z;
        return clearResult;
    }

    /* Still counting down. */
    if ((s32)timer > 0) {
        return landFrames;
    }

    /* Hop finished: try to step one panel along X. */
    u32 nextX = (s8)obj->Param4 + obj->PanelX;
    u32 panelY = obj->PanelY;
    call_object_isValidPanel_result_battle_hopBetweenPanelsUpdate panel =
        call_object_isValidPanel_battle_hopBetweenPanelsUpdate(nextX, panelY);

    if (panel.valid != 0) {
        obj->PanelX = nextX;
        u32 panelFlags = call_object_getPanelParameters_battle_hopBetweenPanelsUpdate(nextX, panelY);

        if (!(panelFlags & HOP_PANEL_REQUIRED_FLAG)) {
            return destroy_hopper(obj);
        }
        /* After bouncing, vanish on reaching a panel matching the alliance's mask. */
        if (obj->PhaseInitialized != 0) {
            u32 alliance = obj->Alliance;
            if (byte_80C8C3C[alliance] & panelFlags) {
                return destroy_hopper(obj);
            }
        }
    } else {
        /* Off the field: bounce back if allowed, otherwise disappear. */
        if (obj->Param1 == 0) {
            return destroy_hopper(obj);
        }
        obj->PhaseInitialized = 1;
        obj->Param4 = 0 - obj->Param4;

        u32 flip = obj->Alliance ^ obj->DirectionFlip;
        call_sprite_setFlip_battle_hopBetweenPanelsUpdate(flip ^ 1, (uintptr_t)obj);
    }

    return land_and_start_next_hop(obj);
}

/* battle_hopBetweenPanelsUpdate(r5 = battle object) */
Next battle_hopBetweenPanelsUpdate(void) {
    R1 = update_panel_hopper(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_destroyThunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_object_destroyThunk(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Thunk for destroying a battle object: hands it straight to the generic destroy routine,
 * whose registers and flags are passed through to the caller as it leaves them. */
void destroy_object_object_destroyThunk(BattleObject *object) {
    call_object_genericDestroy_object_destroyThunk(object);
}

/* object_destroyThunk(r5 = object) */
Next object_destroyThunk(void) {
    destroy_object_object_destroyThunk(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType37Object ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define TYPE37_OBJECT_ID   0x25
#define TYPE37_HEADER_FLAG 0x10

/* The four values the function returns. On success the first three are the
 * header flag, the new header flags and the alliance/flip word; on failure
 * they are the panel X, panel Y and element that were passed in. */

/* Spawn battle object type 0x25 at (panelX, panelY) with the given element.
 * It takes the given damage word and its alliance/facing from the parent
 * object. If the spawn fails, the first three result values come back as
 * panelX, panelY and element. */
Type37SpawnResult spawn_type37_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                      BattleObject *parent, u32 damage) {
    Type37SpawnResult result = {panelX, panelY, element, parent};
    SpawnedBattleObject spawned = spawn_type3(TYPE37_OBJECT_ID, panelY, element, spawnArg3, spawnArg4);

    if (spawned.object != 0) {
        BattleObject *object = spawned.object;
        u16 allianceAndFlip;
        u8 headerFlags;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->DamageAndStaminaDamageCounterDisabler = damage;

        allianceAndFlip = parent->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = allianceAndFlip;

        headerFlags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        object->Flags = headerFlags;

        /* the scratch values the original leaves behind */
        result.panelXOrFlagBit = TYPE37_HEADER_FLAG;
        result.panelYOrHeaderFlags = headerFlags;
        result.elementOrAllianceFlip = allianceAndFlip;
    }
    return result;
}

/* battle_spawnType37Object(panel X, panel Y, element, spawn args 3 and 4,
 *                          parent object, damage word) -> three result values and the parent */
Next battle_spawnType37Object(void) {
    Type37SpawnResult result = spawn_type37_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = (u32)result.parent;
    RETURN_TO_CALLER();
}

/* ── t3_0x26_80C8C74 ── */
/* the handlers of off_80C8C98 (typed functions, called directly) */
void init_object_sprite_and_collision(BattleObject *obj);
void update_collision_state_param1_gated(BattleObject *obj, u32 sound_param);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* the sprite updates */
void step_paused_sprite(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Param1 value of objects whose sprite keeps animating through the timestop update */
#define PARAM1_TIMESTOP_SPRITE 4

/* Per-frame update of a type 3 object (index 0x26): run the handler for its current
 * state (init, collision update or destroy), then advance its sprite. */
static void update_t3_object_26(BattleObject *obj, u32 palette_record, u32 last_value) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_and_collision(obj);
        break;
    case CUR_STATE_UPDATE:
        update_collision_state_param1_gated(obj, 0);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }

    u32 param1 = obj->Param1;
    /* the sprite update takes the carry and overflow of the Param1 comparison; a byte cannot overflow it */
    bool carry = param1 >= PARAM1_TIMESTOP_SPRITE;
    bool overflow = false;

    if (param1 == PARAM1_TIMESTOP_SPRITE) {
        advance_sprite_timestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj, palette_record, last_value, carry,
                                overflow);
    } else {
        step_paused_sprite(obj);
    }
}

/* t3_0x26_80C8C74(r5 = battle object) */
Next t3_0x26_80C8C74(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_t3_object_26(G(BattleObject, R5), R2, R3);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_80C8CA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80C8CA4(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80C8CA4(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80C8CA4(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sub_80C8CA4(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80C8CA4(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80C8CA4(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80C8CA4(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline u32 call_object_createCollisionData_sub_80C8CA4(BattleObject *object) {
    CollisionAlloc result = create_collision_data(object);
    return (u32)(uintptr_t)result.data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
typedef struct {
    u32 value;
    bool z;
    bool n;
} call_object_freeMemory_result_sub_80C8CA4;
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline call_object_freeMemory_result_sub_80C8CA4 call_object_freeMemory_sub_80C8CA4(BattleObject *obj) {
    UnscalableResult result = release_battle_object_memory(obj);
    return (call_object_freeMemory_result_sub_80C8CA4){result.value, (u32)result.flags_a + (u32)result.flags_b == 0,
                                                       (s32)((u32)result.flags_a + (u32)result.flags_b) < 0};
}

CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data_reporting_frozen_flags directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_sub_80C8CA4(u32 out_ptr, u32 table_self, u32 table_target,
                                                             u32 hit_modifier, BattleObject *r5) {
    u32 frozen_self_flags = table_target;
    CollisionSetupResult result = setup_collision_data_reporting_frozen_flags(
        G(CollisionData, out_ptr), r5, r5, table_self, table_target, hit_modifier, &frozen_self_flags);
    return result.status_arg;
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_sub_80C8CA4(u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80C8CA4 = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80C8CA4 = 0x10,
    OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollision_80C8CA4 = 2,
    COLLISION_SELF_TYPE_NORMAL = 4,
    COLLISION_SELF_TYPE_PARAM3_SET = 0xA,
    COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80C8CA4 = 5,
    COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80C8CA4 = 3
};

/* First-frame setup of a battle object: place it on its panel, load its sprite
 * and give it collision data. The object is freed if no collision data is
 * available. */
void init_object_sprite_and_collision(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_sub_80C8CA4(obj);
    obj->Z16 = 0;

    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80C8CA4,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80C8CA4,
                                   OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollision_80C8CA4,
                                   (ObjectHeader *)obj);
    call_sprite_noShadow_sub_80C8CA4((ObjectHeader *)obj);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_sub_80C8CA4(0, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_sub_80C8CA4((ObjectHeader *)obj);
    call_sprite_setPalette_sub_80C8CA4(0, (ObjectHeader *)obj);

    u32 flip = call_object_getFlip_sub_80C8CA4(obj);
    call_sprite_setFlip_sub_80C8CA4(flip, (uintptr_t)obj);

    u32 collisionData = call_object_createCollisionData_sub_80C8CA4(obj);
    if (collisionData == 0) {
        call_object_freeMemory_sub_80C8CA4(obj);

        return;
    }

    /* Param3 selects the object's own collision type */
    u32 selfType = obj->Param3 != 0 ? COLLISION_SELF_TYPE_PARAM3_SET : COLLISION_SELF_TYPE_NORMAL;
    call_object_setupCollisionData_sub_80C8CA4(collisionData, selfType,
                                               COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80C8CA4,
                                               COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80C8CA4, obj);
    call_object_setCollisionHitEffect_sub_80C8CA4(1, obj);
    present_collision_data(obj);

    /* advance to the update state (also resets action, phase and phase-initialized) */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initSpriteAndCollision_80C8CA4(void) {
    u32 object = R5;
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_object_sprite_and_collision(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionStateParam1Gated ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 advance_to_action4_after_delay(BattleObject *obj, u32 unchanged_value, u32 sound_param);
u32 timed_vanish_update(BattleObject *obj, BattleObject *objAddr, u32 incomingSecondary);
Anim2DestroyResult anim2_then_destroy(BattleObject *object, u32 incoming_arg, bool carry, bool overflow);

enum {
    /* byte offsets into the action jump table */
    ACTION_ADVANCE_AFTER_DELAY = 0,
    ACTION_TIMED_VANISH = 4,
    ACTION_ANIM_THEN_DESTROY = 8,

};

/* Per-frame collision handling for an object whose action is gated by Param1:
 * destroy it if the battle check returns nonzero; otherwise run the current action
 * (always when Param1 is 4, else only outside time stop) and present its collision data. */
void update_collision_state_param1_gated(BattleObject *obj, u32 sound_param) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    u8 param1 = obj->Param1;
    bool run_action = param1 == BATTLE_OBJECT_PARAM1_MOVE;
    if (!run_action) {
        run_action = battle_time_stop_flag() == 0;
    }

    if (run_action) {
        u32 action = obj->CurAction;
        u32 handler = off_80C8D58[action / sizeof(*off_80C8D58)];
        /* a handler may pass its own table entry through */

        switch (action) {
        case ACTION_ADVANCE_AFTER_DELAY:
            advance_to_action4_after_delay(obj, handler, sound_param);
            break;
        case ACTION_TIMED_VANISH:
            timed_vanish_update(obj, obj, handler);
            break;
        case ACTION_ANIM_THEN_DESTROY: {
            /* carry and overflow as the Param1 comparison leaves them */
            bool carry = param1 >= BATTLE_OBJECT_PARAM1_MOVE;
            anim2_then_destroy(obj, handler, carry, false);
            break;
        }
        default:
            /* past the table: out of domain */
            break;
        }
    }

    present_collision_data(obj);
}

Next object_updateCollisionStateParam1Gated(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_collision_state_param1_gated(G(BattleObject, R5), R2);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_advanceToAction4AfterDelay ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Sound effect and phase IDs used by this handler. The names describe their use here. */
enum { SFX_BATTLE_ACTION_START = 0xF7, PHASE_DELAY_COUNTDOWN = 4 };

/* First frame: play the battle action sound and start a 5-frame delay.
 * Later frames: count the delay down, then switch the object to action 4.
 * Returns the new phase on the first frame, else the value passed in. */
u32 advance_to_action4_after_delay(BattleObject *obj, u32 unchanged_value, u32 sound_param) {
    if (obj->CurPhase == 0) {
        u32 next_phase = PHASE_DELAY_COUNTDOWN;
        obj->CurPhase = next_phase;
        play_sound_effect(SFX_BATTLE_ACTION_START, sound_param);
        obj->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
        return next_phase;
    }

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;

    if (frames_left <= 0) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return unchanged_value;
}

/* battle_advanceToAction4AfterDelay(R5 = battle object, R2 = passed to the sound call) */
Next battle_advanceToAction4AfterDelay(void) {
    R1 = advance_to_action4_after_delay(G(BattleObject, R5), R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectTimedVanishUpdate ── */
/* Frames subtracted from Param2 to get the vanish timer. */
enum {
    VANISH_TIMER_LEAD = 5,
    VANISH_START_SECONDARY = 4 /* value left in the second output when the vanish starts */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battle_objectTimedVanishUpdate(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

/* Vanish a battle object after a delay.
 * Phase 0 starts the vanish animation and sets the timer to Param2 - 5 frames.
 * Later phases count the timer down. When it runs out, the object's collision
 * is removed and it moves on to action 8. */
u32 timed_vanish_update(BattleObject *obj, BattleObject *objAddr, u32 incomingSecondary) {
    u32 result;
    u32 phase = obj->CurPhase;

    if (phase == 0) {
        u32 duration;
        u32 startTimer;

        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = 1; /* anim: vanish */
        duration = obj->Param2;
        startTimer = duration - VANISH_TIMER_LEAD;
        obj->Timer = startTimer;

        result = VANISH_START_SECONDARY;
    } else {
        u32 timer = obj->Timer;

        obj->Timer = timer - 1;

        result = incomingSecondary;

        if (timer <= 1) {
            /* Time is up: stop colliding and switch to the next action. */
            result = call_object_clearCollisionRegion_battle_objectTimedVanishUpdate(objAddr);
            obj->CurAction = CUR_ACTION_DELAY_WAIT;
            obj->CurPhaseAndPhaseInitialized = 0;
        }
    }
    return result;
}

Next battle_objectTimedVanishUpdate(void) {
    u32 result = timed_vanish_update(G(BattleObject, R5), G(BattleObject, R5), R1);
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── object_anim2ThenDestroy ── */
/* Phase the object enters on its first tick, when it switches to animation 2. */
enum {
    ANIM2_START_PHASE = 4,
    ANIM2_TIMER_FRAMES = 2,
};

static const u32 ADD_OPERAND_SIGN_BIT_object_anim2ThenDestroy = 0x80000000;
static const u32 ADD_OPERAND_ALL_BUT_SIGN = 0x7FFFFFFF;
static const u32 ADD_OPERAND_MINUS_ONE = 0xFFFFFFFF;

/* First tick: switch to animation 2 and start a 2-frame timer.
 * Later ticks: count the timer down, and destroy the object when it runs out. */
Anim2DestroyResult anim2_then_destroy(BattleObject *object, u32 incoming_arg, bool carry, bool overflow) {
    Anim2DestroyResult result;

    result.phase = incoming_arg;

    if (object->CurPhase == 0) {
        result.phase = ANIM2_START_PHASE;
        object->CurPhase = result.phase;
        object->CurAnim = CUR_ANIM_SETTLE;
        result.value = ANIM2_TIMER_FRAMES;
        object->Timer = result.value;
    } else {
        u32 timer = object->Timer;

        result.value = timer - 1;
        object->Timer = result.value;

        carry = timer >= 1;
        overflow = false;

        if ((s32)result.value <= 0) {
            result.value = CUR_STATE_DESTROY;
            object->CurStateActionPhaseAndPhaseInitialized = result.value;
        }
    }

    /* Encode carry/overflow as addition operands */
    if (carry && overflow) {
    } else if (carry) {
    } else if (overflow) {
    }
    return result;
}

Next object_anim2ThenDestroy(void) {
    Anim2DestroyResult result = anim2_then_destroy(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R1 = result.phase;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType3Object26OnPanel_80C8DE0 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_INDEX_battle_spawnType3Object26OnPanel_80C8DE0 = 0x26, /* type-3 object spawned by this routine */
    CHILD_OBJECT_FLAG = 0x10 /* header flag set on the freshly spawned object */
};

/* Spawn type-3 object 0x26 on the given panel, with the given element and damage,
 * facing the same way and on the same side as the parent object. */
SpawnType3ChildResult spawn_type3_child(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                        BattleObject *parent, u32 damage) {
    BattleObject *object = spawn_type3(CHILD_OBJECT_INDEX_battle_spawnType3Object26OnPanel_80C8DE0, panel_y, element,
                                       spawn_z, spawn_params)
                               .object;

    if (object == NULL) {
        /* No free slot: the panel and element are handed back unchanged. */
        return (SpawnType3ChildResult){panel_x, panel_y, element, (uintptr_t)parent};
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    u32 alliance_and_flip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = alliance_and_flip;

    u32 flags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = flags;

    return (SpawnType3ChildResult){CHILD_OBJECT_FLAG, flags, alliance_and_flip, (uintptr_t)parent};
}

/* battle_spawnType3Object26OnPanel_80C8DE0(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn arguments,
 *             r5 = parent object, r6 = damage) */
Next battle_spawnType3Object26OnPanel_80C8DE0(void) {
    SpawnType3ChildResult result = spawn_type3_child(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = result.panel_x_or_child_flag;
    R2 = result.panel_y_or_flags;
    R3 = result.element_or_flip;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── t3_0x27_80C8E08 ── */
void setup_spawned_object_sprite(BattleObject *object);
void update_trail_effect(BattleObject *trail);
void destroy_and_release_slot(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of this type-3 object: run the handler for its current state,
 * then advance its sprite, which is done in every state. */
static void update_state_object(BattleObject *object, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        setup_spawned_object_sprite(object);
        break;
    case CUR_STATE_UPDATE:
        update_trail_effect(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_release_slot(object);
        break;
    default: /* no handler past the end of the table */
        break;
    }
    step_paused_sprite(object);
}

/* t3_0x27_80C8E08(r5 = object); the object address is kept across the calls */
Next t3_0x27_80C8E08(void) {
    u32 object = R5;
    update_state_object(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── spawn_setupObjectSprite ── */
enum {
    SPAWN_SPRITE_LOAD_FLAGS = 0x80,
    SPAWN_SPRITE_CATEGORY_spawn_setupObjectSprite = 0x10,
    SPAWN_SPRITE_INDEX_spawn_setupObjectSprite = 0x1B,
};

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_spawn_setupObjectSprite(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_spawn_setupObjectSprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_spawn_setupObjectSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_spawn_setupObjectSprite(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_spawn_setupObjectSprite(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_spawn_setupObjectSprite(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_spawn_setupObjectSprite(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* Set up the sprite of a newly spawned object: place it on its panel at ground height, load sprite
 * 0x10/0x1B without a shadow, start animation 0 with palette 0, face it the right way and move the
 * object to its update state. */
void setup_spawned_object_sprite(BattleObject *object) {
    u32 flip;
    u32 state;

    call_object_setCoordinatesFromPanels_spawn_setupObjectSprite(object);
    object->Z16 = 0;

    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS, SPAWN_SPRITE_CATEGORY_spawn_setupObjectSprite,
                                   SPAWN_SPRITE_INDEX_spawn_setupObjectSprite, (ObjectHeader *)object);
    call_sprite_noShadow_spawn_setupObjectSprite((ObjectHeader *)object);

    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;

    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    call_sprite_setAnimation_spawn_setupObjectSprite(0, (ObjectHeader *)object);
    call_sprite_loadAnimationData_spawn_setupObjectSprite((ObjectHeader *)object);
    call_sprite_setPalette_spawn_setupObjectSprite(0, (ObjectHeader *)object);

    flip = call_object_getFlip_spawn_setupObjectSprite(object);
    call_sprite_setFlip_spawn_setupObjectSprite(flip, (uintptr_t)object);

    state = CUR_STATE_UPDATE;
    object->CurStateActionPhaseAndPhaseInitialized = state;
}

Next spawn_setupObjectSprite(void) {
    setup_spawned_object_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_trailEffectUpdate_80C8E6E ── */
/* callees */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void advance_object_action(BattleObject *object);
SlideResult_object_slideToTargetPanelY slide_to_target_panel_y(BattleObject *obj);
void trail_emitter_update(BattleObject *object);

enum {
    /* The owner's action during which this trail effect stays alive. */
    TRAIL_OWNER_ACTION = 0xC,

    /* The trail's own actions, as byte offsets into its handler table. */
    TRAIL_STEP_START = 0,
    TRAIL_STEP_SLIDE = 4,
    TRAIL_STEP_EMIT = 8
};

/* Trail effect object update: destroy the object when the battle-over check
 * returns nonzero or its owner has left the trail action. Otherwise, unless time
 * is stopped, run the handler for the trail's action (start, slide to the target
 * panel row, or trail emitter update). */
void update_trail_effect(BattleObject *trail) {
    if (check_battle_over().result == 0) {
        BattleObject *owner = trail->RelatedObject1Ptr;

        if (owner->CurAction == TRAIL_OWNER_ACTION) {
            if (battle_time_stop_flag() != 0) {
                return;
            }

            switch (trail->CurAction) {
            case TRAIL_STEP_START:
                advance_object_action(trail);
                break;
            case TRAIL_STEP_SLIDE:
                slide_to_target_panel_y(trail);
                break;
            case TRAIL_STEP_EMIT:
                trail_emitter_update(trail);
                break;
            default: /* outside the handler table: never set for a trail */
                break;
            }
            return;
        }
    }

    trail->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_trailEffectUpdate_80C8E6E(r5 = trail effect object) */
Next battleObject_trailEffectUpdate_80C8E6E(void) {
    update_trail_effect(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceActionAfterPhaseInit_80C8EAC ── */
u32 highlight_panels_behind(BattleObject *object, BattleObject *object_addr);

/* Once the object's current phase has been initialized, move it on to its next action:
 * phase state 1 -> action 4; phase state 2 -> action 8, highlighting the panels behind it. */
void advance_object_action(BattleObject *object) {
    u8 phase_state = object->PhaseInitialized;

    if (phase_state == 1) {
        object->CurAction = CUR_ACTION_WAIT_ANIM;
        object->CurPhaseAndPhaseInitialized = 0;
    } else if (phase_state == BATTLE_OBJECT_PHASE_NEXT_STEP) {
        object->CurAction = CUR_ACTION_DELAY_WAIT;
        object->CurPhaseAndPhaseInitialized = 0;
        highlight_panels_behind(object, object);
    }
}

/* battleObject_advanceActionAfterPhaseInit_80C8EAC(r5 = battle object) */
Next battleObject_advanceActionAfterPhaseInit_80C8EAC(void) {
    advance_object_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_trailEmitterUpdate ── */
u32 spawn_backward_trail(BattleObject *obj);
u32 highlight_panels_behind(BattleObject *object, BattleObject *object_addr);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_trailEmitterUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define TRAIL_SOUND_EFFECT   (0x2C + 0xFF)
#define TRAIL_SOUND_INTERVAL 0x10
#define TRAIL_END_PHASE      3

/* Per-frame update of a trail emitter object: sets up its trail collision once,
 * highlights the panels behind it, replays the trail sound on a timer and
 * resets the object when the end phase is reached. */
void trail_emitter_update(BattleObject *object) {
    if (object->CurPhase == 0) {
        /* first frame */
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        spawn_backward_trail(object);
        object->CurAnim = CUR_ANIM_SETTLE;
        object->Timer2 = 0;
    }

    u32 highlight_result = highlight_panels_behind(object, object);

    s32 time_left = object->Timer2 - 1;
    object->Timer2 = time_left;
    if (time_left <= 0) {
        /* the sound's parameter is the panel highlight's result */
        call_PlaySoundEffect_battle_trailEmitterUpdate(TRAIL_SOUND_EFFECT, highlight_result);
        object->Timer2 = TRAIL_SOUND_INTERVAL;
    }

    u32 phase = object->PhaseInitialized;
    if (phase == TRAIL_END_PHASE) {
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
        object->CurAction = 0;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_trailEmitterUpdate(r5 = object) */
Next battle_trailEmitterUpdate(void) {
    trail_emitter_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_slideToTargetPanelY ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);

/* CurPhase value once the slide has been set up (0 = not started yet). */
enum { SLIDE_PHASE_MOVING_object_slideToTargetPanelY = 4 };

/* Y distance of one panel (24 pixels, 16.16 fixed point) and the slide speed per panel crossed. */
#define PANEL_HEIGHT_FIXED          0x180000u
#define SLIDE_SPEED_PER_PANEL_FIXED 0x40000u

/* Build a result with N/Z taken from flag_source and the given C (no signed overflow),
 * the latter expressed as the operands of a compare. */
static SlideResult_object_slideToTargetPanelY slide_result(u32 value, u32 flag_source, bool carry) {
    u32 compare_left = 0;
    u32 compare_right = carry ? 0 : 1;

    return (SlideResult_object_slideToTargetPanelY){value, flag_source, compare_left, compare_right};
}

/* Slide an object vertically to the panel row held in Param4.
 * The first call sets the velocity and duration; later calls move the object each frame,
 * then snap it to its panel and end the action. */
SlideResult_object_slideToTargetPanelY slide_to_target_panel_y(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = SLIDE_PHASE_MOVING_object_slideToTargetPanelY;

        u32 panel_y = obj->PanelY;
        u32 target_y = obj->Param4;
        u32 rows = target_y - panel_y; /* negative (wrapped) when moving up */
        u32 velocity = SLIDE_SPEED_PER_PANEL_FIXED * rows;
        obj->YVelocity = velocity;

        u32 frames = bios_divide(PANEL_HEIGHT_FIXED * rows, velocity).quotient;
        obj->Timer = frames;
        return slide_result(frames, velocity, false);
    }

    u32 y = obj->YCoord + obj->YVelocity;
    obj->YCoord = y;
    update_object_panels(obj);

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;
    if (frames_left > 0) {
        return slide_result(frames_left, frames_left, true);
    }

    /* Arrived: align to the panel and finish the action. */
    set_coordinates_from_panels(obj);
    obj->CurAction = 0;
    obj->CurPhaseAndPhaseInitialized = 0;
    return slide_result(0, 0, false);
}

/* object_slideToTargetPanelY(r5 = battle object) -> r0, flags */
Next object_slideToTargetPanelY(void) {
    SlideResult_object_slideToTargetPanelY result = slide_to_target_panel_y(G(BattleObject, R5));
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    SET_FLAGS_NZ(result.flag_source);
    RETURN_TO_CALLER();
}

/* ── battleObject_destroyAndReleaseSlot_80C8F60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_sub_80C8F60(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy a battle object. If its owner's slot (whose address is in ExtraWord60)
 * still refers to this object, clear the slot first so no dangling reference remains. */
void destroy_and_release_slot(BattleObject *object) {
    u32 *owner_slot = object->ExtraWords60;

    if (*owner_slot == object) {
        *owner_slot = 0;
    }

    call_object_genericDestroy_sub_80C8F60(object);
}

/* battleObject_destroyAndReleaseSlot_80C8F60(r5 = battle object); registers and flags are left as object_genericDestroy sets them */
Next battleObject_destroyAndReleaseSlot_80C8F60(void) {
    destroy_and_release_slot(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildOnPanel_80C8F74 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define TYPE3_OBJECT_INDEX              0x27
#define SPAWNED_OBJECT_FLAG_sub_80C8F74 0x10

/* Spawn type-3 object 0x27 as a child of `parent` on panel (panelX, panelY) with `element`.
 * The new object's pointer is also written to *ownerSlot. Nothing happens if the spawn fails.
 * The result holds three values the function leaves for its caller, then the parent. */
SpawnChildRegs_battleObject_spawnChildOnPanel_80C8F74 spawn_child_object_sub_80C8F74(u32 panelX, u32 panelY,
                                                                                     u32 element, u32 spawnArg3,
                                                                                     u32 spawnArg4,
                                                                                     BattleObject *parent, u32 damage,
                                                                                     u32 *ownerSlot) {
    /* The spawner is given the panel Y and element in its position arguments. */
    SpawnedBattleObject spawned = spawn_type3(TYPE3_OBJECT_INDEX, panelY, element, spawnArg3, spawnArg4);
    BattleObject *child = spawned.object;

    /* If the spawn fails, the panel and element arguments are handed back. */
    if (child == NULL) {
        return (SpawnChildRegs_battleObject_spawnChildOnPanel_80C8F74){panelX, panelY, element, (uintptr_t)parent};
    }

    child->PanelX = panelX;
    child->PanelY = panelY;
    child->Element = element;
    child->RelatedObject1Ptr = parent;
    child->DamageAndStaminaDamageCounterDisabler = damage;
    child->ExtraWord60 = (uintptr_t)ownerSlot;
    *ownerSlot = (uintptr_t)child;

    /* Face the same way, on the same side, as the parent. */
    u16 facing = parent->AllianceAndDirectionFlip;
    child->AllianceAndDirectionFlip = facing;

    u8 childFlags = child->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    child->Flags = childFlags;

    /* On success the caller is left the flag bit, the child's new flags and its facing. */
    return (SpawnChildRegs_battleObject_spawnChildOnPanel_80C8F74){SPAWNED_OBJECT_FLAG_sub_80C8F74, childFlags, facing,
                                                                   (uintptr_t)parent};
}

/* battleObject_spawnChildOnPanel_80C8F74(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawner arguments,
 *             r5 = parent object, r6 = damage, r7 = slot receiving the child pointer) */
Next battleObject_spawnChildOnPanel_80C8F74(void) {
    SpawnChildRegs_battleObject_spawnChildOnPanel_80C8F74 regs =
        spawn_child_object_sub_80C8F74(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u32, R7));
    R5 = regs.parent;
    RETURN_TO_CALLER();
}

/* ── object_spawnBackwardTrailCollision ── */
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum { TRAIL_LENGTH = 3, TRAIL_REGION_FLAGS = 0x4050101, TRAIL_REGION_KIND = 3 };

static CollisionRegionResult spawn_trail_region(u32 panelX, u32 panelY, u32 element, BattleObject *obj) {
    CollisionRegionResult spawned =
        spawn_collision_region_impl(panelX, panelY, element, 0, TRAIL_REGION_FLAGS, obj,
                                    obj->DamageAndStaminaDamageCounterDisabler, TRAIL_REGION_KIND);

    return spawned;
}

/* Spawn a collision region on the object's panel and on each of the two panels
 * behind it. Each region's timer is set from the object's Param2.
 * Returns the third value left by the last spawn, which callers receive. */
u32 spawn_backward_trail(BattleObject *obj) {
    u32 lastSpawnValue = 0;

    for (u32 distance = 0; distance < TRAIL_LENGTH; distance++) {
        /* step against the direction the object is facing */
        u32 facingMultiplier = front_direction_of(obj).facing_multiplier;
        u32 panelX = obj->PanelX - facingMultiplier * distance;
        u32 panelY = obj->PanelY;
        u32 element = obj->Element;

        CollisionRegionResult spawned = spawn_trail_region(panelX, panelY, element, obj);
        BattleObject *region = spawned.object;
        lastSpawnValue = spawned.panel_y;

        if (region != NULL) {
            region->Timer = obj->Param2;
        }
    }

    return lastSpawnValue;
}

/* object_spawnBackwardTrailCollision: the battle object comes in as the caller's
 * object register. */
Next object_spawnBackwardTrailCollision(void) {
    R2 = spawn_backward_trail(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_highlightPanelsBehind ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_highlightPanelsBehind(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_highlightPanelsBehind(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

enum { PANELS_TO_HIGHLIGHT = 3 };

/* Highlight the object's own panel and the two behind it, in the same row.
 * object_addr is the object's guest address, needed by the facing query.
 * Returns the final loop count, which the original's last compare leaves in the flags. */
u32 highlight_panels_behind(BattleObject *object, BattleObject *object_addr) {
    u32 distance;

    for (distance = 0; distance < PANELS_TO_HIGHLIGHT; distance++) {
        /* Step against the way the object is facing. */
        u32 facing = call_object_getFrontDirection_battle_highlightPanelsBehind(object_addr);
        u32 backward = 0 - facing;
        u32 panelX = backward * distance + object->PanelX;
        u32 panelY = object->PanelY;

        call_object_highlightPanel_battle_highlightPanelsBehind(panelX, panelY);
    }
    return distance;
}

/* battle_highlightPanelsBehind(r5 = battle object); r0-r3 are left as the last highlight call set them */
Next battle_highlightPanelsBehind(void) {
    u32 count = highlight_panels_behind(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}
