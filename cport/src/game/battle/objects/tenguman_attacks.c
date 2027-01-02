/*
 * battle/objects/tenguman_attacks.c
 * Attack objects of TenguMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x47_80CCD70 ── */
void init_object_sprite_and_collision_sub_80CCD94(BattleObject *object);
void run_collision_object(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of this object: run the handler for its current state
 * (init, collision handling or destroy), then update its sprite in paused mode. */
static void update_type3_object_0x47(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_and_collision_sub_80CCD94(object);
        break;
    case CUR_STATE_UPDATE:
        run_collision_object(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        /* no handler: the state is outside the table */
        break;
    }

    /* The leftover values and flags passed here only reach scratch results, which nothing reads. */
    step_paused_sprite(object);
}

Next t3_0x47_80CCD70(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_type3_object_0x47(G(BattleObject, object));
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_80CCD94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80CCD94(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_sub_80CCD94(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80CCD94(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80CCD94(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80CCD94(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80CCD94(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80CCD94(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_sub_80CCD94(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80CCD94(BattleObject *obj) {
    release_battle_object_memory(obj);
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline void call_object_setupCollisionData_sub_80CCD94(CollisionData *r0, u32 table_self, u32 table_target,
                                                              u32 hit_modifier, BattleObject *r5) {
    setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier);
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_sub_80CCD94(u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_sub_80CCD94(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

u32 present_collision_data(BattleObject *battle_object);

#define SPRITE_LOAD_MODE_sub_80CCD94     0x80
#define SPRITE_CATEGORY_sub_80CCD94      0x10
#define SPRITE_INDEX_sub_80CCD94         0x42
#define OBJECT_Z                         0xFF
#define COLLISION_ARG_1                  4
#define COLLISION_ARG_2                  5
#define COLLISION_ARG_3                  3
#define COLLISION_HIT_EFFECT_sub_80CCD94 0xFF

/* Initialize a battle object: place it on its panel, load its sprite and set up
 * its collision. If no collision data can be allocated, the object is freed. */
void init_object_sprite_and_collision_sub_80CCD94(BattleObject *object) {
    call_object_setCoordinatesFromPanels_sub_80CCD94(object);
    object->Z16 = OBJECT_Z;

    object = call_sprite_load_sub_80CCD94(SPRITE_LOAD_MODE_sub_80CCD94, SPRITE_CATEGORY_sub_80CCD94,
                                          SPRITE_INDEX_sub_80CCD94, ((ObjectHeader *)object));
    call_sprite_noShadow_sub_80CCD94(((ObjectHeader *)object));
    object->Flags |= OBJECT_FLAG_VISIBLE;

    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    call_sprite_setAnimation_sub_80CCD94(0, ((ObjectHeader *)object));
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    call_sprite_setPalette_sub_80CCD94(0, ((ObjectHeader *)object));
    call_sprite_setFlip_sub_80CCD94(call_object_getFlip_sub_80CCD94(object), (uintptr_t)object);

    CollisionData *collision = call_object_createCollisionData_sub_80CCD94(object);
    if (collision == NULL) {
        call_object_freeMemory_sub_80CCD94(object);
        return;
    }

    call_object_setupCollisionData_sub_80CCD94(collision, COLLISION_ARG_1, COLLISION_ARG_2, COLLISION_ARG_3, object);
    call_object_setCollisionHitEffect_sub_80CCD94(COLLISION_HIT_EFFECT_sub_80CCD94, object);
    call_object_clearCollisionRegion_sub_80CCD94(object);
    present_collision_data(object);

    /* Move on to the update state, resetting action and phase. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initSpriteAndCollision_80CCD94(r5 = battle object) */
Next battleObject_initSpriteAndCollision_80CCD94(void) {
    u32 saved_r4 = R4;
    init_object_sprite_and_collision_sub_80CCD94(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_runCollisionHandler ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 highlight_panel_then_surface(BattleObject *obj, u32 result);
u32 wait_then_change_action_sub_80CCEAC(BattleObject *obj, u32 passthrough_value);
u32 update_slide_battleObject_slideAcrossPanels_80CCED0(BattleObject *obj);
u32 self_destruct_after_delay(BattleObject *obj, BattleObject *obj_addr, u32 result);

enum {
    /* CurAction values: byte offsets into the phase handler table */
    PHASE_HIGHLIGHT_PANEL = 0x0,
    PHASE_WAIT_object_runCollisionHandler = 0x4,
    PHASE_SLIDE = 0x8,
    PHASE_SELF_DESTRUCT = 0xC,
    /* collision flags presented while time stop freezes the phases */
};

/* Per-frame update of a collision object: refresh its collision data and run its current
 * phase, or destroy it once the battle is over. */
void run_collision_object(BattleObject *obj) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurState = CUR_STATE_DESTROY;
        return;
    }

    u32 hitFlags = obj->CollisionDataPtr->FlagsFromCollision;
    u32 alliance = obj->Alliance;

    /* Clear the collision region if hit by something in this alliance's mask. */
    if (byte_80CCE5C[alliance] & hitFlags) {
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    /* The phases are frozen during time stop; the collision data is still presented. */
    if (battle_time_stop_flag() == 0) {
        u32 action = obj->CurAction; /* byte offset into the table */
        /* the handlers receive their own table entry and may hand it back */
        u32 handlerEntry = off_80CCE48[action / sizeof(*off_80CCE48)];

        switch (action) {
        case PHASE_HIGHLIGHT_PANEL:
            highlight_panel_then_surface(obj, handlerEntry);
            break;
        case PHASE_WAIT_object_runCollisionHandler:
            wait_then_change_action_sub_80CCEAC(obj, handlerEntry);
            break;
        case PHASE_SLIDE:
            update_slide_battleObject_slideAcrossPanels_80CCED0(obj);
            break;
        case PHASE_SELF_DESTRUCT:
            self_destruct_after_delay(obj, obj, handlerEntry);
            break;
        default: /* no other action exists for this object */
            break;
        }
    }

    present_collision_data(obj);
}

Next object_runCollisionHandler(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    run_collision_object(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_phaseHighlightPanelThenSurface ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_object_phaseHighlightPanelThenSurface(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_object_phaseHighlightPanelThenSurface(u32 region,
                                                                                        BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline u32 call_sprite_hasShadow_object_phaseHighlightPanelThenSurface(ObjectHeader *object) {
    return set_sprite_shadow_flags(object).mask;
}

#define HIGHLIGHT_PHASE_RUNNING 4
#define ACTION_AFTER_SURFACING  4

enum { PANEL_BLINK_OFF_BIT = 1 << 2 };

/* Blink the panel during the warning delay, then surface and restore collision
 * and shadow. Preserve the previous result on frames without a highlight. */
u32 highlight_panel_then_surface(BattleObject *obj, u32 result) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = HIGHLIGHT_PHASE_RUNNING;
        obj->Timer = obj->Param3;
        obj->Timer2 = 0;
        return HIGHLIGHT_PHASE_RUNNING;
    }

    u32 blink_counter = obj->Timer2 + 1;
    obj->Timer2 = blink_counter;

    /* Highlight the panel for four frames out of every eight. */
    if ((blink_counter & PANEL_BLINK_OFF_BIT) == 0) {
        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        result = call_object_highlightPanel_object_phaseHighlightPanelThenSurface(panel_x, panel_y);
    }

    /* Test the signed countdown before narrowing it to the timer field. */
    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left >= 0) {
        return result;
    }

    /* Surface and restore the object's collision and shadow. */
    call_object_setCollisionRegion_object_phaseHighlightPanelThenSurface(1, obj);
    obj->Z16 = 0;
    u32 shadow_mask = call_sprite_hasShadow_object_phaseHighlightPanelThenSurface((ObjectHeader *)obj);
    obj->CurAction = ACTION_AFTER_SURFACING;
    obj->CurPhaseAndPhaseInitialized = 0;
    return shadow_mask;
}

/* object_phaseHighlightPanelThenSurface(r5 = battle object) -> r1 */
Next object_phaseHighlightPanelThenSurface(void) {
    R1 = highlight_panel_then_surface(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── sub_80CCEAC ── */
/* CurPhase value once the wait has been set up */
#define PHASE_WAITING_sub_80CCEAC 4
/* length of the wait, in frames */
#define WAIT_FRAMES_sub_80CCEAC 0x3C
/* CurAction to switch to when the wait is over */
#define NEXT_ACTION_sub_80CCEAC 8

/* Battle object action step: wait for a fixed time, then move on to the next action.
 * The first call starts the timer and each later call counts it down.
 * Returns PHASE_WAITING_sub_80CCEAC on the setup call, else passthrough_value unchanged. */
u32 wait_then_change_action_sub_80CCEAC(BattleObject *obj, u32 passthrough_value) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = PHASE_WAITING_sub_80CCEAC;
        obj->Timer = WAIT_FRAMES_sub_80CCEAC;
        return PHASE_WAITING_sub_80CCEAC;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer < 0) {
        obj->CurAction = NEXT_ACTION_sub_80CCEAC;
        /* reset both the phase and its "initialized" byte for the new action */
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return passthrough_value;
}

/* sub_80CCEAC(r5 = battle object) -> r1 */
Next sub_80CCEAC(void) {
    R1 = wait_then_change_action_sub_80CCEAC(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_slideAcrossPanels_80CCED0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80CCED0(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_sub_80CCED0(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
typedef struct {
    u32 resultX;
    u32 resultY;
} call_object_isCurrentPanelValid_result_sub_80CCED0;
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline call_object_isCurrentPanelValid_result_sub_80CCED0 call_object_isCurrentPanelValid_sub_80CCED0(
    BattleObject *battleObject) {
    call_object_isValidPanel_result_object_isCurrentPanelValid result = check_current_panel(battleObject);
    return (call_object_isCurrentPanelValid_result_sub_80CCED0){result.resultX, result.resultY};
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_80CCED0(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

u32 get_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function get_panel_parameters directly (C values, no guest registers) */
static inline void call_object_getPanelParameters_sub_80CCED0(u32 object, u32 extra) {
    get_panel_parameters(object, extra);
}

/* The object's action to switch to once its slide ends. */
#define SLIDE_END_ACTION 0xC

/* Initialize the slide's velocity and duration.
 * Mirror the horizontal direction according to the object's facing. */
static u32 start_slide_sub_80CCED0(BattleObject *obj) {
    obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

    u32 speed = byte_80CCF6C[obj->Param1];
    u32 facing = 0 - call_object_getFrontDirection_sub_80CCED0(obj);

    const Rec_byte_80CCF80 *direction = &byte_80CCF80[obj->Param2];
    u32 x_velocity = direction->unk_00 * facing * speed;
    u32 y_velocity = direction->unk_01 * speed;

    obj->XVelocity = x_velocity;
    obj->YVelocity = y_velocity;
    obj->Timer = obj->Param4;
    return x_velocity;
}

/* Advance the slide until its timer expires or the object leaves the field. */
static u32 continue_slide(BattleObject *obj) {
    obj->XCoord += obj->XVelocity;
    obj->YCoord += obj->YVelocity;

    u32 old_panel_x = obj->PanelX;
    u32 old_panel_y = obj->PanelY;
    call_object_setPanelsFromCoordinates_sub_80CCED0(obj);
    u32 slide_result_battleObject_slideAcrossPanels_80CCED0 =
        update_collision_panels_object_updateCollisionPanels(obj).delta_y;

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;

    bool on_valid_panel = false;
    if (frames_left > 0) {
        call_object_isCurrentPanelValid_result_sub_80CCED0 panel = call_object_isCurrentPanelValid_sub_80CCED0(obj);
        slide_result_battleObject_slideAcrossPanels_80CCED0 = panel.resultY;
        on_valid_panel = panel.resultX != 0;
    }

    if (!on_valid_panel) {
        obj->CurAction = SLIDE_END_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
        return slide_result_battleObject_slideAcrossPanels_80CCED0;
    }

    /* Update the collision region when crossing a panel boundary. */
    if (obj->PanelX != old_panel_x || obj->PanelY != old_panel_y) {
        call_object_setCollisionRegion_sub_80CCED0(1, obj);
    }

    /* Read the panel's status even though it does not affect the slide. */
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    call_object_getPanelParameters_sub_80CCED0(panel_x, panel_y);
    return panel_y;
}

/* Initialize the slide or advance it by one frame. */
u32 update_slide_battleObject_slideAcrossPanels_80CCED0(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        return start_slide_sub_80CCED0(obj);
    }
    return continue_slide(obj);
}

/* battleObject_slideAcrossPanels_80CCED0(r5 = battle object) -> r1, r5 */
Next battleObject_slideAcrossPanels_80CCED0(void) {
    u32 saved_r5 = R5;
    R1 = update_slide_battleObject_slideAcrossPanels_80CCED0(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_selfDestructAfterDelay ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battle_selfDestructAfterDelay(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

/* Phase 0 starts the fuse; phase 4 counts it down. */
#define SELF_DESTRUCT_PHASE_COUNTDOWN 4
#define SELF_DESTRUCT_DELAY_FRAMES    0x1E

/* Wait a short delay, then remove the object's collision and destroy it.
 * Returns the result value: the new phase when the delay starts, whatever
 * object_clearCollisionRegion leaves when it expires, else result unchanged. */
u32 self_destruct_after_delay(BattleObject *obj, BattleObject *obj_addr, u32 result) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = SELF_DESTRUCT_PHASE_COUNTDOWN;
        obj->Timer = SELF_DESTRUCT_DELAY_FRAMES;
        return SELF_DESTRUCT_PHASE_COUNTDOWN;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer < 0) {
        result = call_object_clearCollisionRegion_battle_selfDestructAfterDelay(obj_addr);
        obj->CurState = CUR_STATE_DESTROY;
    }
    return result;
}

/* battle_selfDestructAfterDelay(r5 = battle object) -> r1 */
Next battle_selfDestructAfterDelay(void) {
    R1 = self_destruct_after_delay(G(BattleObject, R5), G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── ai_spawnStrikeAttackChild_80CCFAC ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    STRIKE_CHILD_OBJECT_INDEX = 0x47, /* type-3 object: strike attack child */
    STRIKE_CHILD_OBJECT_FLAG = 0x10
};

/* The two values the spawn leaves for its caller besides the parent. */

/* Spawn a strike attack child of `parent` on the given panel with the given
 * element and damage word, facing the same side as its parent. */
StrikeChildSpawn spawn_strike_child(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                    BattleObject *parent, u32 damage) {
    StrikeChildSpawn result = {panel_x, element};
    SpawnedBattleObject spawn = spawn_type3(STRIKE_CHILD_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);

    /* no object is created when no slot is free */
    if (spawn.object != NULL) {
        BattleObject *child = spawn.object;
        u32 facing;

        child->PanelX = panel_x;
        child->PanelY = panel_y;
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->DamageAndStaminaDamageCounterDisabler = damage;

        facing = parent->AllianceAndDirectionFlip;
        child->AllianceAndDirectionFlip = facing;

        child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

        result.panel_x_or_flag = STRIKE_CHILD_OBJECT_FLAG;
        result.element_or_facing = facing;
    }
    return result;
}

Next ai_spawnStrikeAttackChild_80CCFAC(void) {
    u32 parent = R5;
    StrikeChildSpawn result = spawn_strike_child(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = parent;
    RETURN_TO_CALLER();
}
