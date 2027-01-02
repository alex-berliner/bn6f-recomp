/*
 * battle/objects/killer_eye_beam.c
 * The beam of the enemy KillrEye and the Sensor chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x9f_80D9154 ── */
/* the handlers of off_80D916C (typed functions, called directly) */
void init_panel_object_spawn_initPanelObject(BattleObject *obj);
void update_object_sub_80D91C8(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x9f_80D9154(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of a panel object: dispatch on its current state
 * (init, active, destroy), then update its sprite, respecting pause.
 * CurState is a byte offset into the handler table (0, 4, 8).
 * object_addr is the guest address of object (the sprite update takes the address).
 * Returns the object address as the sprite update leaves it. */
static u32 update_panel_object_t3_0x9f_80D9154(BattleObject *object, BattleObject *object_addr) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_panel_object_spawn_initPanelObject(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_sub_80D91C8(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf735b500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x9f_80D9154(object_addr);
}

/* t3_0x9f_80D9154(r5 = battle object) -> r5 */
Next t3_0x9f_80D9154(void) {
    R5 = update_panel_object_t3_0x9f_80D9154(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawn_initPanelObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_spawn_initPanelObject(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_spawn_initPanelObject(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_spawn_initPanelObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_spawn_initPanelObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_spawn_initPanelObject(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_spawn_initPanelObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_spawn_initPanelObject(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline u32 call_sprite_setFlip_spawn_initPanelObject(u32 flipMode, u32 object) {
    return set_sprite_flip_sprite_setFlip(flipMode, object).flip;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_spawn_initPanelObject(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    /* sprite_load arguments that select the panel object's sprite */
    PANEL_OBJECT_SPRITE_LOAD_FLAGS = 0x80,
    PANEL_OBJECT_SPRITE_CATEGORY = 0x10,
    PANEL_OBJECT_SPRITE_INDEX = 0x50,
    /* Sound played when the panel object appears. */
    SOUND_PANEL_OBJECT_APPEAR = 0x10E
};

/* First-frame setup of a battle object that sits on a panel: place it on its panel,
 * load and show its sprite (no shadow, animation 0, palette 0, flipped to match its
 * side), play its appear sound and move it on to the update state. */
void init_panel_object_spawn_initPanelObject(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_spawn_initPanelObject(obj);
    obj->Z16 = 0;

    call_sprite_load_spawn_initPanelObject(PANEL_OBJECT_SPRITE_LOAD_FLAGS, PANEL_OBJECT_SPRITE_CATEGORY,
                                           PANEL_OBJECT_SPRITE_INDEX, (ObjectHeader *)obj);
    call_sprite_noShadow_spawn_initPanelObject((ObjectHeader *)obj);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_spawn_initPanelObject(0, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_spawn_initPanelObject((ObjectHeader *)obj);
    call_sprite_setPalette_spawn_initPanelObject(0, (ObjectHeader *)obj);

    u32 flip = call_object_getFlip_spawn_initPanelObject(obj);
    u32 sound_param = call_sprite_setFlip_spawn_initPanelObject(flip, (uintptr_t)obj);

    obj->ExtraByte66 = 0;
    /* The sound call's second argument is the value left over from setting the sprite flip. */
    call_PlaySoundEffect_spawn_initPanelObject(SOUND_PANEL_OBJECT_APPEAR, sound_param);

    /* Writing the whole word also resets the action, phase and phase-initialized bytes. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* spawn_initPanelObject(r5 = battle object); r5 and r10 are left as the callees leave them. */
Next spawn_initPanelObject(void) {
    init_panel_object_spawn_initPanelObject(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPanelBoundUpdate_80D91C8 ── */
BattleOverResult check_battle_over(void);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
u32 battle_time_stop_flag(void);
void release_after_panel_exit(u32 sound_arg, BattleObject *obj);

/* Panel parameter flag that applies to an object of each alliance */
#define PANEL_FLAG_FOR_ALLIANCE_0 0x4000000
#define PANEL_FLAG_FOR_ALLIANCE_1 0x8000000

/* CurAction values: byte offsets into the object's action handler table */
enum { ACTION_RELEASE_AFTER_PANEL_EXIT = 0 };

/* Run the handler for the object's current action.
 * The handler is also given the object's alliance. */
static void run_action_handler_sub_80D91C8(u32 action, BattleObject *object, u32 alliance) {
    switch (action) {
    case ACTION_RELEASE_AFTER_PANEL_EXIT:
        release_after_panel_exit(alliance, object);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* Per-frame update of a battle object: destroy it once the battle is over.
 * Otherwise note whether its panel is flagged for its side, and run its
 * current action unless time is stopped. */
void update_object_sub_80D91C8(BattleObject *object) {
    if (check_battle_over().result != 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 panel_params = find_panel_parameters(panel_x, panel_y).flags;

    u32 alliance = object->Alliance;
    u32 side_flag = PANEL_FLAG_FOR_ALLIANCE_0;
    if (alliance != 0) {
        side_flag = PANEL_FLAG_FOR_ALLIANCE_1;
    }

    /* remember that the object's panel had the flag for its side */
    if (panel_params & side_flag) {
        object->ExtraByte66 = 1;
    }

    if (battle_time_stop_flag() != 0) {
        return;
    }

    run_action_handler_sub_80D91C8(object->CurAction, object, alliance);
}

/* battleObject_tickPanelBoundUpdate_80D91C8(r5 = battle object) */
Next battleObject_tickPanelBoundUpdate_80D91C8(void) {
    update_object_sub_80D91C8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_releaseAfterPanelExit ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 advance_to_next_panel(BattleObject *object, u32 soundArg);

/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_releaseAfterPanelExit(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

/* Frames the object waits before being released. */
enum { RELEASE_DELAY_FRAMES = 8 };

/* Phase 0 starts the delay; the next phase counts it down. When it expires, the
 * object tries to step to the next panel; if that returns nonzero, it is put
 * back on its stored return panel (ExtraByte64/65) at ground height. Either way
 * the phase is then reset. */
void release_after_panel_exit(u32 sound_arg, BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->Timer = RELEASE_DELAY_FRAMES;
        return;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return;
    }

    if (advance_to_next_panel(obj, sound_arg) != 0) {
        u8 panel_x = obj->ExtraByte64;
        u8 panel_y = obj->ExtraByte65;
        obj->PanelX = panel_x;
        obj->PanelY = panel_y;
        call_object_setCoordinatesFromPanels_object_releaseAfterPanelExit(obj);
        obj->Z16 = 0;
    }
    obj->CurPhase = 0;
}

/* object_releaseAfterPanelExit(r2 = passed on to battle_tryStepToNextPanel_80D9298, r5 = battle object) */
Next object_releaseAfterPanelExit(void) {
    release_after_panel_exit(R2, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject9F ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_SPAWN_INDEX = 0x9F,                      /* type 3 battle object spawned here */
    LINKED_OBJECT_HEADER_FLAG_battle_spawnObject9F = 0x10, /* header flag set on the new object */
};

/* Spawn battle object 0x9F at a panel, on the parent's side of the field.
 * owner_slot is a pointer variable that receives the new object's address; the
 * object remembers it in its ExtraVars.
 * spawn_params is handed to the allocator along with panel_y, element and
 * owner_slot. */
SpawnObject9FResult spawn_object_9f(u32 panel_x, u32 panel_y, u32 element, u32 *owner_slot, u32 spawn_params,
                                    BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned =
        spawn_type3(LINKED_OBJECT_SPAWN_INDEX, panel_y, element, (uintptr_t)owner_slot, spawn_params);
    SpawnObject9FResult result = {(uintptr_t)spawned.object, panel_x, panel_y, element, (uintptr_t)parent};

    if (spawned.object == NULL) {
        return result;
    }

    BattleObject *object = spawned.object;

    object->ExtraWord60 = (uintptr_t)owner_slot;
    *owner_slot = (uintptr_t)spawned.object;

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->ExtraByte64 = panel_x;
    object->ExtraByte65 = panel_y;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    u32 alliance_and_flip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = alliance_and_flip;

    u32 flags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = flags;

    result.out1 = LINKED_OBJECT_HEADER_FLAG_battle_spawnObject9F;
    result.out2 = flags;
    result.out3 = alliance_and_flip;
    return result;
}

/* battle_spawnObject9F(r0 = panel X, r1 = panel Y, r2 = element, r3 = owner's pointer slot,
 *                      r4 = allocator argument, r5 = parent object, r6 = damage)
 * -> r0 = new object or 0 */
Next battle_spawnObject9F(void) {
    SpawnObject9FResult result = spawn_object_9f(R0, R1, R2, G(u32, R3), R4, G(BattleObject, R5), R6);
    R0 = result.object;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── ai_attackHitClearState8 ── */
enum {
    ATTACK_STATE_HIT_CLEARED = 8 /* state the attack enters once its hit data is cleared */
};

AttackHitClearResult clear_attack_hit_state8(Rec_clear_attack_hit_state8_attack *attack, u32 hitValue) {
    if (attack == 0) {
        return (AttackHitClearResult){0, hitValue};
    }

    /* Clear the hit data and switch the attack to the hit-cleared state. */
    u32 *hitData = attack->unk_60;
    *hitData = 0;
    attack->unk_08 = ATTACK_STATE_HIT_CLEARED;
    return (AttackHitClearResult){ATTACK_STATE_HIT_CLEARED, 0};
}

Next ai_attackHitClearState8(void) {
    AttackHitClearResult result = clear_attack_hit_state8(G(Rec_clear_attack_hit_state8_attack, R0), R1);
    RETURN_TO_CALLER();
}

/* ── battle_tryStepToNextPanel_80D9298 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80D9298(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_sub_80D9298(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80D9298(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80D9298(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

enum {
    PANEL_STEP_SOUND = 0x10E,          /* sound effect played on each step attempt */
    FIELD_COLUMN_SPAN_sub_80D9298 = 5, /* distance from the first to the last panel column */
    ROW_PAST_BOTTOM = 4                /* first row below the field */
};

/* Panel flags that stop the object, depending on which side it belongs to. */
#define BLOCKING_PANEL_FLAGS_ALLIANCE_0 0x1800000
#define BLOCKING_PANEL_FLAGS_ALLIANCE_1 0x2800000

/* True if the panel the object is on has a flag that blocks its side. */
static bool is_on_blocking_panel(BattleObject *object) {
    u32 x = object->PanelX;
    u32 y = object->PanelY;
    u32 panelFlags = call_object_getPanelParameters_sub_80D9298(x, y);
    u32 blockingFlags = BLOCKING_PANEL_FLAGS_ALLIANCE_0;

    if (object->Alliance != 0) {
        blockingFlags = BLOCKING_PANEL_FLAGS_ALLIANCE_1;
    }

    return (panelFlags & blockingFlags) != 0;
}

/* Hop the object one column forward, shifting its row according to Param1.
 * A nonzero Param2 also makes blocking panels end the movement.
 * Returns 1 if the object can't continue, 0 once it has been moved.
 * Note that PanelX stays updated even if the row or panel check then fails. */
u32 advance_to_next_panel(BattleObject *object, u32 soundArg) {
    call_PlaySoundEffect_sub_80D9298(PANEL_STEP_SOUND, soundArg);

    if (object->Param2 != 0 && is_on_blocking_panel(object)) {
        return 1;
    }

    u32 frontDirection = call_object_getFrontDirection_sub_80D9298(object);

    /* The column just past the far edge of the field in the facing direction. */
    u32 endColumn = (object->Alliance ^ 1) * FIELD_COLUMN_SPAN_sub_80D9298 + 1 + frontDirection;
    u32 newX = frontDirection + object->PanelX;
    if (newX == endColumn) {
        return 1;
    }
    object->PanelX = newX;

    /* Param1 selects a pointer to a signed row step. */
    s8 *rowStepAddr = off_80D9328[object->Param1];
    u32 newY = *rowStepAddr + object->PanelY;
    if (newY == 0 || newY == ROW_PAST_BOTTOM) {
        return 1;
    }
    object->PanelY = newY;

    if (object->Param2 != 0 && is_on_blocking_panel(object)) {
        return 1;
    }

    call_object_setCoordinatesFromPanels_sub_80D9298(object);
    object->Z16 = 0;
    return 0;
}

/* battle_tryStepToNextPanel_80D9298(r2 = passed to PlaySoundEffect, r5 = battle object) -> r0 */
Next battle_tryStepToNextPanel_80D9298(void) {
    R0 = advance_to_next_panel(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── t3_0xa0_80D9350 ── */
/* the handlers of off_80D9370 (typed functions, called directly) */
void init_battle_object_sub_80D937C(BattleObject *object);
void update_object_object_update(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
BattlePauseQuery query_battle_paused(void);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of a battle object: run the handler for its current state
 * (init / update / destroy), record whether the battle is paused, and when it
 * is not paused also run object_updateSpritePaused on the object's sprite. */
static void update_battle_object_t3_0xa0_80D9350(BattleObject *object, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE: /* set up the panel, sprite and collision */
        init_battle_object_sub_80D937C(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_object_update(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: the table has only these three handlers */
        break;
    }

    BattlePauseQuery query = query_battle_paused();
    object->ExtraWord68 = query.paused;

    if (query.paused == 0) {
        step_paused_sprite(object);
    }
}

/* t3_0xa0_80D9350(r5 = battle object) */
Next t3_0xa0_80D9350(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_battle_object_t3_0xa0_80D9350(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelSpriteAndCollision_80D937C ── */
void set_coordinates_from_panels(BattleObject *battleObject);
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
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initPanelSpriteAndCollision_80D937C = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initPanelSpriteAndCollision_80D937C = 0x10,
    OBJECT_SPRITE_INDEX_battleObject_initPanelSpriteAndCollision_80D937C = 0x51,
    OBJECT_SELF_COLLISION_TYPE_battleObject_initPanelSpriteAndCollision_80D937C = 0x16,
    OBJECT_TARGET_COLLISION_TYPE_battleObject_initPanelSpriteAndCollision_80D937C = 5,
    OBJECT_HIT_MODIFIER_battleObject_initPanelSpriteAndCollision_80D937C = 1,
    OBJECT_HIT_EFFECT = 3
};

/* Initialise this battle object: place it on its panel, load its sprite and set up
 * its collision, then move to the update state. If no collision data is available,
 * the object is freed instead. */
void init_battle_object_sub_80D937C(BattleObject *object) {
    set_coordinates_from_panels(object);

    /* Height and animation are both chosen by Param1. */
    u32 height_variant = object->Param1;
    object->Z16 = byte_80D9410[height_variant];

    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initPanelSpriteAndCollision_80D937C,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initPanelSpriteAndCollision_80D937C,
                                   OBJECT_SPRITE_INDEX_battleObject_initPanelSpriteAndCollision_80D937C,
                                   (ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);

    u8 anim = dword_80D9408[object->Param1];
    object->CurAnim = anim;
    object->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, anim);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_palette(0, (ObjectHeader *)object);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        /* Clear the word that ExtraWord60 points to, then give up on this object. */
        *object->ExtraWords60 = 0;
        release_battle_object_memory(object);
        return;
    }

    setup_collision_data(collision, object, object,
                         OBJECT_SELF_COLLISION_TYPE_battleObject_initPanelSpriteAndCollision_80D937C,
                         OBJECT_TARGET_COLLISION_TYPE_battleObject_initPanelSpriteAndCollision_80D937C,
                         OBJECT_HIT_MODIFIER_battleObject_initPanelSpriteAndCollision_80D937C);
    set_collision_hit_effect(object, OBJECT_HIT_EFFECT);

    /* ExtraByte64 picks the collision status effect. */
    u32 effect_index = object->ExtraByte64;
    set_collision_status_effect(byte_80D941C[effect_index], object);

    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    object->Timer = object->Param2;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initPanelSpriteAndCollision_80D937C(r5 = battle object) */
Next battleObject_initPanelSpriteAndCollision_80D937C(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_battle_object_sub_80D937C(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_update ── */
BattlePauseQuery query_battle_paused(void);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 expire_after_timer(BattleObject *object_addr, BattleObject *object);
u32 set_collision_region_one(BattleObject *object);
u32 check_panel_despawn(BattleObject *object);
u32 destroy_object_and_clear_collision(BattleObject *object);

enum {
    /* byte offsets into the per-action handler table */
    ACTION_STEP_EXPIRE_AFTER_TIMER = 0x0,
    ACTION_STEP_SET_REGION_ONE = 0x4,
    ACTION_STEP_CHECK_PANEL_DESPAWN = 0x8,
    ACTION_STEP_DESTROY = 0xC,

};

/* Per-frame update of a battle object: refresh its collision data, run the
 * handler for its current action (unless time is stopped), then present any
 * hits. When the battle-over check returns nonzero, the object is switched to
 * its destroy state instead. */
void update_object_object_update(BattleObject *object) {
    if (query_battle_paused().paused != 0) {
        return;
    }

    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        /* sets the state and clears action, phase and phase-initialized */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Something collided with the object: drop its collision region and,
     * unless it is already waiting on its timer, move it to the delay action. */
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        if (object->CurAction != CUR_ACTION_WAIT_TIMER) {
            object->CurAction = CUR_ACTION_DELAY_WAIT;
        }
    }

    if (battle_time_stop_flag() == 0) {
        /* CurAction is a byte offset into the handler table */
        switch (object->CurAction) {
        case ACTION_STEP_EXPIRE_AFTER_TIMER:
            expire_after_timer(object, object);
            break;
        case ACTION_STEP_SET_REGION_ONE:
            set_collision_region_one(object);
            break;
        case ACTION_STEP_CHECK_PANEL_DESPAWN:
            check_panel_despawn(object);
            break;
        case ACTION_STEP_DESTROY:
            destroy_object_and_clear_collision(object);
            break;
        default: /* past the handler table: not a valid action */
            break;
        }
    }

    present_collision_data(object);
}

/* object_update(r5 = object) */
Next object_update(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_object_object_update(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_expireAfterTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_object_expireAfterTimer(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

enum {
    EXPIRE_HEADER_FLAG = 0x02, /* object header flag bit set when the timer runs out */
    EXPIRE_ACTION = 4          /* action the object switches to when the timer runs out */
};

/* Clear the object's collision region and count its timer down by one frame.
 * When the timer runs out, move the object on to its expiry action, starting
 * from that action's first phase.
 * Returns the collision clear's result, or the flag bit if the timer expired. */
u32 expire_after_timer(BattleObject *object_addr, BattleObject *object) {
    u32 clear_result = call_object_clearCollisionRegion_object_expireAfterTimer(object_addr);

    s32 time_left = object->Timer - 1;
    object->Timer = time_left;
    if (time_left > 0) {
        return clear_result;
    }

    object->Flags |= OBJECT_FLAG_VISIBLE; /* object header flag bit set when the timer runs out */
    object->CurAction = EXPIRE_ACTION;
    object->CurPhaseAndPhaseInitialized = 0;
    return EXPIRE_HEADER_FLAG;
}

/* Entry point: takes the object's address and returns the result in the output register. */
Next object_expireAfterTimer(void) {
    R1 = expire_after_timer(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setCollisionRegionOne ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

/* Set the battle object's collision region to region 1.
 * Returns the collision data pointer from object_setCollisionRegion. */
u32 set_collision_region_one(BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, 1);
}

/* battle_setCollisionRegionOne(r5 = battle object) -> r1 (collision data pointer) */
Next battle_setCollisionRegionOne(void) {
    R1 = set_collision_region_one(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_checkPanelDespawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline u32 call_battle_isPaused_object_checkPanelDespawn(void) {
    return query_battle_paused().paused;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_checkPanelDespawn(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_object_checkPanelDespawn(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Panel parameter flags that keep the object alive; with none of them set it despawns. */
#define PANEL_KEEP_OBJECT_FLAGS 0xF880080
/* CurAction value that despawns the object. */
#define OBJECT_ACTION_DESPAWN 4

/* Check whether the panel under the object forces it to despawn.
 * The check runs only when battle_isPaused() matches the value held in the object's
 * extra vars; it then clears the collision region and, if the panel has none of the
 * keep flags, switches the object to its despawn action.
 * Returns what the original leaves in r1: the stored pause value if the check was
 * skipped, else the panel flag mask. */
u32 check_panel_despawn(BattleObject *object) {
    u32 pauseState = call_battle_isPaused_object_checkPanelDespawn();
    u32 requiredPauseState = object->ExtraWord68;

    if (pauseState != requiredPauseState) {
        return requiredPauseState;
    }

    call_object_clearCollisionRegion_object_checkPanelDespawn(object);

    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 panelFlags = call_object_getPanelParameters_object_checkPanelDespawn(panelX, panelY);

    if ((panelFlags & PANEL_KEEP_OBJECT_FLAGS) == 0) {
        object->CurAction = OBJECT_ACTION_DESPAWN;
    }

    return PANEL_KEEP_OBJECT_FLAGS;
}

/* object_checkPanelDespawn(r5 = battle object) -> r1 */
Next object_checkPanelDespawn(void) {
    R1 = check_panel_despawn(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_enterDestroyState_80D94E6 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Remove the battle object's collision region, then switch it to the destroy state.
 * The word store also resets the action, phase and phase-initialized bytes.
 * Returns 0, the second value that clearing the collision region leaves behind. */
u32 destroy_object_and_clear_collision(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

/* object_enterDestroyState_80D94E6(r5 = battle object) -> r1 = 0 (as object_clearCollisionRegion leaves it) */
Next object_enterDestroyState_80D94E6(void) {
    R1 = destroy_object_and_clear_collision(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObjectA0 ── */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline u32 call_battle_isPaused_battle_spawnLinkedObjectA0(void) {
    return query_battle_paused().paused;
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_TYPE3_INDEX = 0xA0 /* type-3 object spawned here */
};

/* layout of the new object's extra variables as this function uses it (the part past the header's members) */
typedef struct {
    u8 pad_00[8];
    u32 PausedAtSpawn;
} LinkedObjectA0Vars;

/* Spawn type-3 object 0xA0 on the given panel, linked to the parent object.
 * linkSlot points to the owner's pointer to this object: the slot receives the object,
 * and the object remembers the slot. damageWord becomes the object's damage word.
 * The result holds the panel row, element and parent if no object could be spawned,
 * else the new object flags, the alliance/flip halfword and the parent. */
LinkedSpawnResult_battle_spawnLinkedObjectA0 spawn_linked_object_a0(u32 panelX, u32 panelY, u32 element, u32 *linkSlot,
                                                                    u32 spawnArg, BattleObject *parent,
                                                                    u32 damageWord) {
    SpawnedBattleObject spawned =
        spawn_type3(LINKED_OBJECT_TYPE3_INDEX, panelY, element, (uintptr_t)linkSlot, spawnArg);
    if (spawned.object == NULL) {
        return (LinkedSpawnResult_battle_spawnLinkedObjectA0){panelY, element, parent};
    }

    BattleObject *object = spawned.object;

    /* link the object and its owner's slot both ways */
    object->ExtraWord60 = (uintptr_t)linkSlot;
    *linkSlot = (uintptr_t)spawned.object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damageWord;

    /* same side and facing as the parent */
    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    object->ExtraByte64 = object->Param3;

    u32 flags = (object)->Flags | (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);
    (object)->Flags = flags;

    ((LinkedObjectA0Vars *)object->ExtraVars)->PausedAtSpawn = call_battle_isPaused_battle_spawnLinkedObjectA0();

    return (LinkedSpawnResult_battle_spawnLinkedObjectA0){flags, allianceAndFlip, parent};
}

Next battle_spawnLinkedObjectA0(void) {
    LinkedSpawnResult_battle_spawnLinkedObjectA0 result =
        spawn_linked_object_a0(R0, R1, R2, G(u32, R3), R4, G(BattleObject, R5), R6);
    R2 = result.r2;
    R5 = (u32)(uintptr_t)result.r5;
    RETURN_TO_CALLER();
}

/* ── battle_releaseObject_80D9532 ── */

bool release_object_battle_releaseObject_80D9532(BattleObject *object) {
    if (object == NULL) {
        return true;
    }

    *object->ExtraWords60 = 0;                 /* clear the owner's slot for this object */
    object->CurAction = CUR_ACTION_WAIT_TIMER; /* destroy it on its next update */
    return false;
}

/* battle_releaseObject_80D9532: first argument = object; no result. Carry is set
 * for a NULL object and clear otherwise; overflow is clear. */
Next battle_releaseObject_80D9532(void) {
    bool was_null = release_object_battle_releaseObject_80D9532(G(BattleObject, R0));
    RETURN_TO_CALLER();
}
