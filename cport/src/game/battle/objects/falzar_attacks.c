/*
 * battle/objects/falzar_attacks.c
 * Attack objects of Falzar.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x81_80D5580 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
u32 init_object_sub_80D55A4(BattleObject *obj);
u32 tick_highlight_panel_line(BattleObject *objAddress, BattleObject *obj);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Per-frame update of a panel line highlight object: run the handler for its
 * current state, then update its sprite. */
static void update_object_t3_0x81_80D5580(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sub_80D55A4(object);
        break;
    case CUR_STATE_UPDATE:
        tick_highlight_panel_line(object, object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        break; /* past the handler table: not a valid state */
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x81_80D5580(r5 = battle object) */
Next t3_0x81_80D5580(void) {
    update_object_t3_0x81_80D5580(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelLineHighlight_80D55A4 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
u32 tick_highlight_panel_line(BattleObject *objAddress, BattleObject *obj);

enum {
    HIGHLIGHT_SPRITE_LOAD_FLAGS = 0x80,
    HIGHLIGHT_SPRITE_CATEGORY = 0x10,
    HIGHLIGHT_SPRITE_INDEX = 0x44,
    SPAWN_X_OFFSET_sub_80D55A4 = 0x280000 /* 40.0 pixels in 16.16 fixed point */
};

/* First-frame setup of a battle object: load its sprite, start the animation chosen by
 * Param4, set the timer from Param3, place it 40 pixels in front of its panel and move it
 * to the update state. Returns what the highlight tick returns. */
u32 init_object_sub_80D55A4(BattleObject *obj) {
    u8 anim;
    u32 flip, direction;

    load_object_sprite_sprite_load(HIGHLIGHT_SPRITE_LOAD_FLAGS, HIGHLIGHT_SPRITE_CATEGORY, HIGHLIGHT_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    anim = obj->Param4;
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, anim);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);

    flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);

    obj->Timer = obj->Param3;

    set_coordinates_from_panels(obj);
    direction = front_direction_of(obj).facing_multiplier;
    obj->XCoord += direction * SPAWN_X_OFFSET_sub_80D55A4;

    /* also clears the action, phase and phase-initialized bytes */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return tick_highlight_panel_line(obj, obj);
}

/* battleObject_initPanelLineHighlight_80D55A4(r5 = battle object) -> r5 (the same object) */
Next battleObject_initPanelLineHighlight_80D55A4(void) {
    u32 object = R5;
    init_object_sub_80D55A4(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_tickHighlightPanelLine ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 emit_particles(BattleObject *obj);
/* generated wrapper: battle_objEmitParticles calls its typed function emit_particles directly (C values, no guest registers) */
static inline void call_battle_objEmitParticles(BattleObject *obj) {
    emit_particles(obj);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_tickHighlightPanelLine(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_tickHighlightPanelLine(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);
/* generated wrapper: highlightPanelIfSomeCondition_8109660 calls its typed function highlight_panels_in_list directly (C values, no guest registers) */
static inline void call_highlightPanelIfSomeCondition_8109660(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction) {
    highlight_panels_in_list(baseCol, baseRow, listIndex, direction);
}

/* Panel-offset list of the 4-entry row, passed to highlightPanelIfSomeCondition_8109660. */
static const u32 PANEL_ROW_OFFSET_LIST = 4;

/* Run one frame of a panel-highlighting object: emit its particles and count down
 * its timer. While time remains, highlight its own panel and the next one in the
 * facing direction, then conditionally highlight the third. When the timer runs
 * out, the object moves to its destroy state. Returns the object address unchanged:
 * the emitter hands the address back as it received it, so the caller keeps its copy. */
u32 tick_highlight_panel_line(BattleObject *objAddress, BattleObject *obj) {
    call_battle_objEmitParticles(objAddress);

    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;

    if (timeLeft <= 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return (uintptr_t)objAddress;
    }

    u32 frontStep = call_object_getFrontDirection_battle_tickHighlightPanelLine(objAddress);
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;

    call_object_highlightPanel_battle_tickHighlightPanelLine(panelX, panelY);

    panelX += frontStep;
    call_object_highlightPanel_battle_tickHighlightPanelLine(panelX, panelY);

    panelX += frontStep;
    call_highlightPanelIfSomeCondition_8109660(panelX, panelY, PANEL_ROW_OFFSET_LIST, 0);

    return (uintptr_t)objAddress;
}

/* Battle object AI entry point: the object address comes in and goes out in R5. */
Next battle_tickHighlightPanelLine(void) {
    u32 objAddress = R5;
    R5 = tick_highlight_panel_line(G(BattleObject, objAddress), G(BattleObject, objAddress));
    RETURN_TO_CALLER();
}

/* ── battle_objEmitParticles ── */
void spawn_front_panel_collision_region(Rec_spawn_front_panel_collision_region_params *params, BattleObject *obj);

/* Timer values at which the default emitter releases a burst */
enum {
    EMIT_TIMER_FIRST = 0x2D,
    EMIT_TIMER_SECOND = 0x1E,
    EMIT_TIMER_THIRD = 0x0F,

    PARTICLES_PER_BURST = 3
};

/* Entries of the burst table, one list of spawn commands per burst */
enum { BURST_FIRST = 0, BURST_SECOND = 1, BURST_THIRD = 2 };

/* Emit a burst of front-panel collision regions when the emitter's timer says so.
 * Returns the emitter object. */
u32 emit_particles(BattleObject *obj) {
    Rec_spawn_front_panel_collision_region_params *params;
    u32 burst;
    int i;

    /* Once the related object leaves the expected action, start the despawn countdown */
    if (obj->CurAction == 0) {
        BattleObject *related = obj->RelatedObject1Ptr;

        if (related->CurAction != obj->Param2) {
            obj->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
            obj->CurAction = CUR_ACTION_WAIT_ANIM;
        }
    }

    if (obj->Param1 != 0) {
        /* Single burst, at the timer value given by Param3 */
        if (obj->Timer != obj->Param3) {
            return (uintptr_t)obj;
        }
        burst = BURST_FIRST;
    } else {
        /* Three bursts at fixed times, each with its own table entry */
        u32 timer = obj->Timer;

        if (timer == EMIT_TIMER_FIRST) {
            burst = BURST_FIRST;
        } else if (timer == EMIT_TIMER_SECOND) {
            burst = BURST_SECOND;
        } else if (timer == EMIT_TIMER_THIRD) {
            burst = BURST_THIRD;
        } else {
            return (uintptr_t)obj;
        }
    }

    params = off_80D56C4[burst];
    for (i = 0; i < PARTICLES_PER_BURST; i++) {
        spawn_front_panel_collision_region(&params[i], obj);
    }
    return (uintptr_t)obj;
}

/* battle_objEmitParticles(r5 = emitter object) -> r5 */
Next battle_objEmitParticles(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R5 = emit_particles(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnFrontPanelCollisionRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_spawnFrontPanelCollisionRegion(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

typedef struct {
    BattleObject *region;
    u32 panel_y, element, region_size, template_address;
} call_object_spawnCollisionRegion_result_battle_spawnFrontPanelCollisionRegion;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_spawnFrontPanelCollisionRegion
call_object_spawnCollisionRegion_battle_spawnFrontPanelCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                       BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_spawnFrontPanelCollisionRegion){
        region.object, region.panel_x, region.panel_y, region.element, (u32)(uintptr_t)region.template_object};
}

enum { FRONT_PANEL_REGION_SIZE = 0x10 << 16 };

/* Spawn a one-panel collision region ahead of the parent object. */
void spawn_front_panel_collision_region(Rec_spawn_front_panel_collision_region_params *params, BattleObject *obj) {
    if (params->unk_02 == 0) {
        return;
    }

    u32 direction = call_object_getFrontDirection_battle_spawnFrontPanelCollisionRegion(obj);
    u32 distance = params->unk_00;
    u32 panelX = direction * distance + obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 flags = params->unk_04;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    BattleObject *region = call_object_spawnCollisionRegion_battle_spawnFrontPanelCollisionRegion(
                               panelX, panelY, element, FRONT_PANEL_REGION_SIZE, flags, obj, damage, 1)
                               .region;

    if (region != NULL) {
        region->Timer = params->unk_01;
    }
}

/* battle_spawnFrontPanelCollisionRegion(r0 = params, r5 = object); r0, r4, r6, r7 are kept */
Next battle_spawnFrontPanelCollisionRegion(void) {
    u32 params = R0, savedR4 = R4, savedR6 = R6, savedR7 = R7;
    spawn_front_panel_collision_region(G(Rec_spawn_front_panel_collision_region_params, params), G(BattleObject, R5));
    R0 = params;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject81LinkedToSource ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object ID of the type 3 object spawned here */
#define LINKED_OBJECT_81_ID 0x81

/* Spawn type 3 object 0x81 on a panel, facing the same way as the source object and
 * linked back to it. The panel row, element, third spawn argument and spawnParam are also
 * handed to the spawner as they are. If no object slot is free, nothing is written. */
LinkedSpawnResult_battle_spawnObject81LinkedToSource spawn_object81_linked_to_source(u32 panelX, u32 panelY,
                                                                                     u32 element, u32 spawnArg3,
                                                                                     u32 spawnParam,
                                                                                     BattleObject *source, u32 damage) {
    BattleObject *spawned = spawn_type3(LINKED_OBJECT_81_ID, panelY, element, spawnArg3, spawnParam).object;
    /* The element is handed back unless a new object takes the source's facing */
    u32 elementOrFacing = element;

    if (spawned != 0) {
        /* pointer field object is still u32: SpawnedBattleObject needs it typed as BattleObject * */
        BattleObject *object = spawned;
        u32 allianceAndFlip;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;

        allianceAndFlip = source->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = allianceAndFlip;
        elementOrFacing = allianceAndFlip;

        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->RelatedObject1Ptr = source;
    }
    /* The panel column, panel row and element or facing go back to the caller, with the source object */
    return (LinkedSpawnResult_battle_spawnObject81LinkedToSource){panelX, panelY, elementOrFacing, (uintptr_t)source};
}

/* battle_spawnObject81LinkedToSource(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 *                                    r5 = source object, r6 = damage) -> r1, r2, r3, r5 */
Next battle_spawnObject81LinkedToSource(void) {
    LinkedSpawnResult_battle_spawnObject81LinkedToSource result =
        spawn_object81_linked_to_source(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = result.panel_x;
    R2 = result.panel_y;
    R3 = result.element_or_facing;
    R5 = result.source;
    RETURN_TO_CALLER();
}

/* ── t3_0xbc_80DCB1C ── */
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
void init_battle_object_sprite_battle_initBattleObjectSprite(BattleObject *obj);
void step_battle_object(BattleObject *object, u32 sound_param);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of a battle object: run its state routine (init, step or
 * destroy), then advance its sprite. Objects with a nonzero Param2 use the
 * timestop sprite update, the others the pause-aware one. */
static void update_battle_object_t3_0xbc_80DCB1C(BattleObject *obj, u32 sound_param) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_sprite_battle_initBattleObjectSprite(obj);
        break;
    case CUR_STATE_UPDATE:
        step_battle_object(obj, sound_param);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        break; /* no other state has a routine in the table */
    }

    if (obj->Param2 == 0) {
        /* the extra arguments only feed leftover results, which are not used here */
        step_paused_sprite(obj);
    } else {
        update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj);
    }
}

/* t3_0xbc_80DCB1C(r2 = passed to the step routine, r5 = battle object) -> r5 */
Next t3_0xbc_80DCB1C(void) {
    u32 object = R5, saved_r4 = R4;
    update_battle_object_t3_0xbc_80DCB1C(G(BattleObject, R5), R2);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initBattleObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initBattleObjectSprite(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_initBattleObjectSprite(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_initBattleObjectSprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initBattleObjectSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initBattleObjectSprite(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_initBattleObjectSprite(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_initBattleObjectSprite(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* Height at which the object is placed, which is also the distance it is
 * shifted along the X axis (16.16 fixed point). */
#define SPRITE_INIT_OFFSET 0xC00000u

/* Which sprite this object is given, as passed to the sprite loader. */
enum {
    INIT_SPRITE_LOAD_FLAGS = 0x80,
    INIT_SPRITE_CATEGORY_battle_initBattleObjectSprite = 0xC,
    INIT_SPRITE_INDEX_battle_initBattleObjectSprite = 0x67
};

/* Set up a battle object's position and sprite, then move it to the update state. */
void init_battle_object_sprite_battle_initBattleObjectSprite(BattleObject *obj) {
    /* Start on the object's panel, pulled back against its facing direction and raised. */
    call_object_setCoordinatesFromPanels_battle_initBattleObjectSprite(obj);
    u32 front_direction = call_object_getFrontDirection_battle_initBattleObjectSprite(obj);
    u32 x_offset = (0u - front_direction) * SPRITE_INIT_OFFSET;
    obj->XCoord = obj->XCoord + x_offset;
    obj->ZCoord = SPRITE_INIT_OFFSET;

    /* Load the sprite (without a shadow) and mark the object's header flags. */
    load_object_sprite_sprite_load(INIT_SPRITE_LOAD_FLAGS, INIT_SPRITE_CATEGORY_battle_initBattleObjectSprite,
                                   INIT_SPRITE_INDEX_battle_initBattleObjectSprite, (ObjectHeader *)obj);
    call_sprite_noShadow_battle_initBattleObjectSprite((ObjectHeader *)obj);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    /* Start on animation 0 with palette 0, flipped to match the object. */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_battle_initBattleObjectSprite(0, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    call_sprite_setPalette_battle_initBattleObjectSprite(0, (ObjectHeader *)obj);
    u32 flip = call_object_getFlip_battle_initBattleObjectSprite(obj);
    call_sprite_setFlip_battle_initBattleObjectSprite(flip, (uintptr_t)obj);

    /* Also resets the action, phase and phase-initialized bytes. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initBattleObjectSprite(r5 = battle object) -> r5 (unchanged) */
Next battle_initBattleObjectSprite(void) {
    init_battle_object_sprite_battle_initBattleObjectSprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepObject ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void sliding_attack_update(BattleObject *obj, u32 sound_param);

enum {
    PARAM2_SKIPS_BATTLE_CHECKS = 1, /* Param2 value: step without the battle-over and time-stop checks */
    ACTION_SLIDING_ATTACK = 0       /* CurAction: byte offset of the handler in the action table */
};

/* Per-frame step of a battle object. Unless Param2 says to skip the checks, the
 * object is marked for destroy when the battle-over check returns nonzero, and
 * does nothing during time stop. Otherwise the handler of its action runs. */
void step_battle_object(BattleObject *object, u32 sound_param) {
    if (object->Param2 != PARAM2_SKIPS_BATTLE_CHECKS) {
        if (check_battle_over().result != 0) {
            object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return;
        }
        if (battle_time_stop_flag() != 0) {
            return;
        }
    }

    switch (object->CurAction) {
    case ACTION_SLIDING_ATTACK:
        sliding_attack_update(object, sound_param);
        break;
    default: /* past the end of the action table: out of domain */
        break;
    }
}

/* battle_stepObject(r5 = battle object, r2 = sound parameter of the action handler) */
Next battle_stepObject(void) {
    u32 object = R5, saved_r4 = R4;
    step_battle_object(G(BattleObject, object), R2);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_slidingAttackUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_slidingAttackUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_slidingAttackUpdate(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 spawn_element_collision_region_with_fallback(BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_battle_slidingAttackUpdate(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_slidingAttackUpdate(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

enum {
    SLIDE_PHASE_MOVING_battle_slidingAttackUpdate = 4,
    SLIDE_START_SOUND_battle_slidingAttackUpdate = 0xC4,
    SLIDE_END_EFFECT_PARAMS = 7,
    SLIDE_END_SHAKE_MAGNITUDE = 2,
    SLIDE_END_SHAKE_FRAMES = 0xF,
    HIGHLIGHT_BLINK_OFF_BIT = 4
};

/* First frame: play the sound, then set the slide velocity and duration from Param1. */
static void slide_attack_start(BattleObject *obj, u32 sound_param) {
    obj->CurPhase = SLIDE_PHASE_MOVING_battle_slidingAttackUpdate;
    call_PlaySoundEffect_battle_slidingAttackUpdate(SLIDE_START_SOUND_battle_slidingAttackUpdate, sound_param);

    u32 speed = byte_80DCC4C[obj->Param1];
    u32 direction = call_object_getFrontDirection_battle_slidingAttackUpdate(obj);
    obj->XVelocity = direction * speed;
    obj->ZVelocity = speed;

    u32 duration = byte_80DCC60[obj->Param1];
    obj->Timer = duration;
}

/* The slide is over: leave a hit region and an effect, shake the camera, destroy the object. */
static void slide_attack_finish(BattleObject *obj) {
    spawn_element_collision_region_with_fallback(obj);

    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord;
    spawn_effect_object_0(x, y, z, SLIDE_END_EFFECT_PARAMS);

    call_camera_initShakeEffect_80302a8_battle_slidingAttackUpdate(SLIDE_END_SHAKE_MAGNITUDE, SLIDE_END_SHAKE_FRAMES);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame update of a sliding attack: move it until its timer runs out,
 * blinking the highlight of its panel (4 frames on, 4 frames off). */
void sliding_attack_update(BattleObject *obj, u32 sound_param) {
    if (obj->CurPhase == 0) {
        slide_attack_start(obj, sound_param);
    } else {
        obj->XCoord = obj->XCoord + obj->XVelocity;
        obj->ZCoord = obj->ZCoord - obj->ZVelocity;

        s32 time_left = obj->Timer - 1;
        obj->Timer = time_left;
        if (time_left <= 0) {
            slide_attack_finish(obj);
            return;
        }
    }

    u32 frame = obj->Timer2 + 1;
    obj->Timer2 = frame;
    if ((frame & HIGHLIGHT_BLINK_OFF_BIT) == 0) {
        call_object_highlightPanel_battle_slidingAttackUpdate(obj->PanelX, obj->PanelY);
    }
}

/* battle_slidingAttackUpdate(r5 = battle object, r2 = passed on to PlaySoundEffect) */
Next battle_slidingAttackUpdate(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    sliding_attack_update(G(BattleObject, object), R2);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_spawnType3_0xBCAtPanel_80DCC70 ── */
enum { PANEL_ATTACK_OBJECT_BC = 0xBC /* a type 3 object */ };

/* Spawn the type 3 object 0xBC on a panel, with the parent's alliance and facing. Nothing happens if no object slot is
 * free. */
void spawn_child_object_bc(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                           u32 damage) {
    BattleObject *child = spawn_type3(PANEL_ATTACK_OBJECT_BC, panel_y, element, spawn_z, spawn_params).object;
    if (child == NULL) {
        return;
    }
    child->PanelX = panel_x;
    child->PanelY = panel_y;
    child->Element = element;
    child->DamageAndStaminaDamageCounterDisabler = damage;
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

/* object_spawnType3_0xBCAtPanel_80DCC70(r0 = panel X, r1 = panel Y, r2 = element, r3 = spawn Z, r4 = spawn parameters,
 * r5 = parent, r6 = damage) */
Next object_spawnType3_0xBCAtPanel_80DCC70(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_child_object_bc(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_spawnElementCollisionRegionWithFallback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    BattleObject *object;
    bool z, n;
} call_object_spawnCollisionRegion_result_object_spawnElementCollisionRegionWithFallback;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_object_spawnElementCollisionRegionWithFallback
call_object_spawnCollisionRegion_object_spawnElementCollisionRegionWithFallback(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                                BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_object_spawnElementCollisionRegionWithFallback){
        region.template_object, true, false};
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline u32 call_object_spawnDimmingCollisionRegion_object_spawnElementCollisionRegionWithFallback(
    u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4, BattleObject *spawn_arg5,
    u32 spawn_arg6, u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
    return (u32)(uintptr_t)spawn_arg5;
}

#define COLLISION_REGION_PARAMS 0x0A050701
#define COLLISION_REGION_COLORS 0x3

/* Spawn an elemental collision region on the object's panel.
 * Param2 == 1 requests a region that keeps updating during timestop.
 * Use that variant as a fallback if the standard spawn fails. */
u32 spawn_element_collision_region_with_fallback(BattleObject *object) {
    if (object->Param2 != 1) {
        call_object_spawnCollisionRegion_result_object_spawnElementCollisionRegionWithFallback region =
            call_object_spawnCollisionRegion_object_spawnElementCollisionRegionWithFallback(
                object->PanelX, object->PanelY, object->Element, 0, COLLISION_REGION_PARAMS, object,
                object->DamageAndStaminaDamageCounterDisabler, COLLISION_REGION_COLORS);

        if (region.z) {
            return (uintptr_t)region.object;
        }

        object = region.object;
    }

    return call_object_spawnDimmingCollisionRegion_object_spawnElementCollisionRegionWithFallback(
        object->PanelX, object->PanelY, object->Element, 0, COLLISION_REGION_PARAMS, object,
        object->DamageAndStaminaDamageCounterDisabler, COLLISION_REGION_COLORS);
}

/* object_spawnElementCollisionRegionWithFallback(r5 = battle object) */
Next object_spawnElementCollisionRegionWithFallback(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_element_collision_region_with_fallback(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0xbd_80DCCD4 ── */
/* the handlers of off_80DCCEC (typed functions, called directly) */
void init_raised_sprite_object(BattleObject *obj);
void update_lunge_object(BattleObject *object, u32 sound_param);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0xbd_80DCCD4(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of this object: run the handler for its current state
 * (battleObject_initEntryFromBehind_80DCCF8, battleObject_tickActionUnlessBattleOver_80DCD48 or object_genericDestroy), then update its sprite
 * with the pause-aware routine. Returns the object as the sprite update leaves it. */
static u32 update_t3_object_0xbd(BattleObject *obj, u32 sound_param) {
    /* CurState is a byte offset into the handler table (0, 4, 8). */
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_raised_sprite_object(obj);
        break;
    case CUR_STATE_UPDATE:
        update_lunge_object(obj, sound_param);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4c4db510) */
        break;
    }
    return call_object_updateSpritePaused_t3_0xbd_80DCCD4(obj);
}

/* t3_0xbd_80DCCD4(r5 = battle object); r2 is left for the state handler */
Next t3_0xbd_80DCCD4(void) {
    u32 saved_r4 = R4;
    R5 = update_t3_object_0xbd(G(BattleObject, R5), R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initEntryFromBehind_80DCCF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80DCCF8(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80DCCF8(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_sub_80DCCF8(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80DCCF8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80DCCF8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sub_80DCCF8(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80DCCF8(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80DCCF8(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80DCCF8(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

enum {
    /* How far behind its panel the object starts, and how high above the ground. */
    ENTRY_OFFSET = 0x300000,
    /* The sprite and animation this entering object uses. */
    ENTRY_SPRITE_LOAD_FLAGS = 0x80,
    ENTRY_SPRITE_CATEGORY_battleObject_initEntryFromBehind_80DCCF8 = 8,
    ENTRY_SPRITE_INDEX_battleObject_initEntryFromBehind_80DCCF8 = 0x15,
    ENTRY_ANIMATION_battleObject_initEntryFromBehind_80DCCF8 = 0x29
};

/* Initialise this battle object: place it one offset behind its panel (opposite
 * the way it faces) and raised by the same amount, load its sprite without a
 * shadow, make it visible-flagged, and move on to the update state. */
void init_raised_sprite_object(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_sub_80DCCF8(obj);

    u32 front = call_object_getFrontDirection_sub_80DCCF8(obj);
    obj->XCoord -= front * ENTRY_OFFSET;
    obj->ZCoord = ENTRY_OFFSET;

    call_sprite_load_sub_80DCCF8(ENTRY_SPRITE_LOAD_FLAGS,
                                 ENTRY_SPRITE_CATEGORY_battleObject_initEntryFromBehind_80DCCF8,
                                 ENTRY_SPRITE_INDEX_battleObject_initEntryFromBehind_80DCCF8, (ObjectHeader *)obj);
    call_sprite_noShadow_sub_80DCCF8((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    obj->CurAnim = ENTRY_ANIMATION_battleObject_initEntryFromBehind_80DCCF8;
    obj->CurAnimCopy = ENTRY_ANIMATION_battleObject_initEntryFromBehind_80DCCF8;
    call_sprite_setAnimation_sub_80DCCF8(ENTRY_ANIMATION_battleObject_initEntryFromBehind_80DCCF8, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_sub_80DCCF8((ObjectHeader *)obj);
    call_sprite_setPalette_sub_80DCCF8(0, (ObjectHeader *)obj);

    u32 flip = call_object_getFlip_sub_80DCCF8(obj);
    call_sprite_setFlip_sub_80DCCF8(flip, (uintptr_t)obj);

    /* Also resets the action, phase and phase-initialized bytes. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initEntryFromBehind_80DCCF8(r5 = battle object); r5 is left as it was. */
Next battleObject_initEntryFromBehind_80DCCF8(void) {
    init_raised_sprite_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickActionUnlessBattleOver_80DCD48 ── */
void lunge_forward(BattleObject *self, u32 sound_param);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);

enum {
    /* CurAction is a byte offset into the lunge object's action handlers */
    ACTION_LUNGE_FORWARD = 0
};

/* Per-frame update of a lunging battle object:
 * destroy it when the battle-over check returns nonzero, freeze it during time stop,
 * otherwise run the handler for its current action. */
void update_lunge_object(BattleObject *object, u32 sound_param) {
    if (check_battle_over().result != 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (battle_time_stop_flag() != 0) {
        return;
    }

    switch (object->CurAction) {
    case ACTION_LUNGE_FORWARD:
        lunge_forward(object, sound_param);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* battleObject_tickActionUnlessBattleOver_80DCD48(r2 = passed to the action handler, r5 = battle object) */
Next battleObject_tickActionUnlessBattleOver_80DCD48(void) {
    u32 object = R5, saved_r4 = R4;
    update_lunge_object(G(BattleObject, R5), R2);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_lungeForwardState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_lungeForwardState(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_lungeForwardState(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void spawn_lunge_hit_region(BattleObject *obj);
void spawn_effect_on_object_panel(BattleObject *object);

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_lungeForwardState(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

enum {
    LUNGE_PHASE_START = 0,
    LUNGE_PHASE_MOVING = 4,
    LUNGE_SOUND = 0x17F,
    LUNGE_SPEED = 0x80000, /* horizontal speed, also the initial Z velocity */
    LUNGE_FRAMES = 6,
    BLINK_OFF_BIT = 4 /* the panel is not highlighted while this bit of the blink counter is set */
};

/* Lunge forward: on the first frame, play the sound and set up the movement; afterwards move
 * until the timer runs out, then spawn the hit region and destroy the object.
 * While lunging, the current panel blinks (highlighted 4 frames out of every 8). */
void lunge_forward(BattleObject *self, u32 sound_param) {
    if (self->CurPhase == LUNGE_PHASE_START) {
        self->CurPhase = LUNGE_PHASE_MOVING;
        call_PlaySoundEffect_battle_lungeForwardState(LUNGE_SOUND, sound_param);

        u32 front = call_object_getFrontDirection_battle_lungeForwardState(self);
        self->XVelocity = front * LUNGE_SPEED;
        self->ZVelocity = LUNGE_SPEED;
        self->Timer = LUNGE_FRAMES;
    } else {
        u32 x_velocity = self->XVelocity;
        self->XCoord = self->XCoord + x_velocity;
        u32 z_velocity = self->ZVelocity;
        self->ZCoord = self->ZCoord - z_velocity;

        s32 frames_left = self->Timer - 1;
        self->Timer = frames_left;
        if (frames_left <= 0) {
            spawn_lunge_hit_region(self);
            spawn_effect_on_object_panel(self);
            self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return;
        }
    }

    u32 blink_counter = self->Timer2 + 1;
    self->Timer2 = blink_counter;
    if ((blink_counter & BLINK_OFF_BIT) == 0) {
        u32 panel_x = self->PanelX;
        u32 panel_y = self->PanelY;
        call_object_highlightPanel_battle_lungeForwardState(panel_x, panel_y);
    }
}

/* battle_lungeForwardState(r2 = passed on to PlaySoundEffect, r5 = battle object) */
Next battle_lungeForwardState(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    lunge_forward(G(BattleObject, R5), R2);
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectBDFromTemplate ── */
/* Header flag set on every object spawned from this template. */
#define SPAWN_BD_HEADER_FLAG 0x10
#define SPAWN_BD_OBJECT_ID   0xBD

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn type-3 object 0xBD for the given panel and element, inheriting the parent's alliance
 * and facing. The damage word is the one the caller holds across the spawn. */
SpawnBDResult spawn_object_bd(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                              u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(SPAWN_BD_OBJECT_ID, panelY, element, spawnArg3, spawnArg4);
    BattleObject *object = spawned.object;
    u32 allianceAndFlip;

    if (object == NULL) { /* no free object slot */
        return (SpawnBDResult){panelX, element};
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return (SpawnBDResult){SPAWN_BD_HEADER_FLAG, allianceAndFlip};
}

Next battle_spawnObjectBDFromTemplate(void) {
    u32 parent = R5;
    SpawnBDResult result = spawn_object_bd(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent; /* the spawn leaves the new object in r5 */
    RETURN_TO_CALLER();
}

/* ── battle_lungeSpawnHitRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 spawnWord3, spawnAddr;
} call_object_spawnCollisionRegion_result_battle_lungeSpawnHitRegion;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_lungeSpawnHitRegion
call_object_spawnCollisionRegion_battle_lungeSpawnHitRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                                                            u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, G(BattleObject, r5), r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_lungeSpawnHitRegion){region.element,
                                                                                (u32)(uintptr_t)region.template_object};
}

/* Collision settings of the lunge attack's hit region (packed words passed to
 * object_spawnCollisionRegion). */
#define LUNGE_HIT_REGION_FLAGS 0x15050601
#define LUNGE_HIT_REGION_PARAM 0x3

/* Spawn the lunge's hit region on the attacker's current panel, carrying the
 * attacker's element and damage. The guest address of the object is still
 * needed for the callee, so it is recovered from the pointer. */
void spawn_lunge_hit_region(BattleObject *obj) {
    u32 obj_addr = (uintptr_t)obj;
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    call_object_spawnCollisionRegion_battle_lungeSpawnHitRegion(panelX, panelY, element, 0, LUNGE_HIT_REGION_FLAGS,
                                                                obj_addr, damage, LUNGE_HIT_REGION_PARAM);
}

/* battle_lungeSpawnHitRegion(r5 = battle object); r5 is left as the callee leaves it.
 * r4, r6 and r7 carry arguments to the callee, so they are saved and restored. */
Next battle_lungeSpawnHitRegion(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    spawn_lunge_hit_region(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnEffectAtCurPanel_80DCE18 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_EFFECT_PARAMS = 0x34, /* parameter word of the effect object spawned over the panel */
};

/* Spawn effect 0x34 at the centre of the panel the object stands on, at height 0.
 * The spawned object is not used. */
void spawn_effect_on_object_panel(BattleObject *object) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(panelX, panelY);

    spawn_effect_object_0(pos.x, pos.y, 0, PANEL_EFFECT_PARAMS);
}

/* battleObject_spawnEffectAtCurPanel_80DCE18(r5 = battle object) -> r5 (unchanged) */
Next battleObject_spawnEffectAtCurPanel_80DCE18(void) {
    u32 savedR4 = R4; /* callers expect r4 and r5 kept across the spawn */
    u32 savedR5 = R5;
    spawn_effect_on_object_panel(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── t3_0xbe_80DCE38 ── */
/* the handlers of off_80DCE50 (typed functions, called directly) */
u32 spawn_shadowless_at_panel(BattleObject *object);
void wait_for_object_action(BattleObject *obj);
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0xbe_80DCE38(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of battle object type 3, index 0xBE: run the current state
 * (spawn at panel, wait for the object action, or destroy), then update the sprite
 * with the paused-aware routine. Returns the object address the sprite update leaves behind. */
static u32 update_t3_0xbe_object(BattleObject *object, BattleObject *object_addr) {
    /* CurState is already a byte offset into the handler table (0, 4, 8) */
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        spawn_shadowless_at_panel(object);
        break;
    case CUR_STATE_UPDATE:
        wait_for_object_action(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf731b500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0xbe_80DCE38(object_addr);
}

/* t3_0xbe_80DCE38(r5 = battle object) -> r5 */
Next t3_0xbe_80DCE38(void) {
    R5 = update_t3_0xbe_object(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnShadowlessAtPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_spawnShadowlessAtPanel(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_object_spawnShadowlessAtPanel(u32 flags2, u32 category, u32 index,
                                                                           ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_spawnShadowlessAtPanel(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_spawnShadowlessAtPanel(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_object_spawnShadowlessAtPanel(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_object_spawnShadowlessAtPanel(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_object_spawnShadowlessAtPanel(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* sprite resource loaded for this object */
enum {
    SHADOWLESS_SPRITE_LOAD_FLAGS_object_spawnShadowlessAtPanel = 0x80,
    SHADOWLESS_SPRITE_CATEGORY_object_spawnShadowlessAtPanel = 8,
    SHADOWLESS_SPRITE_INDEX_object_spawnShadowlessAtPanel = 0x15
};

/* Finish setting up a battle object that stands on its panel and casts no shadow:
 * place it from its panel coordinates, load and configure its sprite, and move it
 * to the update state. Returns the object pointer as the sprite routines leave it. */
u32 spawn_shadowless_at_panel(BattleObject *object) {
    call_object_setCoordinatesFromPanels_object_spawnShadowlessAtPanel(object);
    object->Z16 = 0;

    object = call_sprite_load_object_spawnShadowlessAtPanel(SHADOWLESS_SPRITE_LOAD_FLAGS_object_spawnShadowlessAtPanel,
                                                            SHADOWLESS_SPRITE_CATEGORY_object_spawnShadowlessAtPanel,
                                                            SHADOWLESS_SPRITE_INDEX_object_spawnShadowlessAtPanel,
                                                            ((ObjectHeader *)object));
    call_sprite_noShadow_object_spawnShadowlessAtPanel(((ObjectHeader *)object));
    (object)->Flags = (object)->Flags | OBJECT_FLAG_VISIBLE;

    object->CurAnim = BATTLE_OBJ_ANIM_SHADOWLESS;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_SHADOWLESS;
    call_sprite_setAnimation_object_spawnShadowlessAtPanel(BATTLE_OBJ_ANIM_SHADOWLESS, ((ObjectHeader *)object));
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    call_sprite_setPalette_object_spawnShadowlessAtPanel(0, ((ObjectHeader *)object));

    /* face the same way as the object */
    u32 flip = call_object_getFlip_object_spawnShadowlessAtPanel(object);
    call_sprite_setFlip_object_spawnShadowlessAtPanel(flip, (uintptr_t)object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)object;
}

/* object_spawnShadowlessAtPanel(r5 = battle object) -> r5 */
Next object_spawnShadowlessAtPanel(void) {
    R5 = spawn_shadowless_at_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitForObjectAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battle_waitForObjectAction(void) {
    return check_battle_over().result;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_waitForObjectAction(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

/* Keep this object alive while its related object stays in the action given by Param2.
 * Param1 is a frame timeout, which does not count down during time stop.
 * The object is set to be destroyed when the battle ends, the timeout runs out,
 * or the related object leaves that action. */
void wait_for_object_action(BattleObject *obj) {
    if (call_battle_isBattleOver_battle_waitForObjectAction() == 0) {
        bool timed_out = false;

        /* battle_isTimeStop: Z set when time is not stopped */
        if (call_battle_isTimeStop_battle_waitForObjectAction()) {
            s32 frames_left = obj->Param1 - 1;
            obj->Param1 = frames_left;
            timed_out = frames_left <= 0;
        }

        if (!timed_out) {
            BattleObject *related = obj->RelatedObject1Ptr;
            if (related->CurAction == obj->Param2) {
                return;
            }
        }
    }

    obj->CurState = CUR_STATE_DESTROY;
}

/* battle_waitForObjectAction(r5 = battle object) */
Next battle_waitForObjectAction(void) {
    wait_for_object_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_spawnLinkedObjectAtPanel_80DCEC6 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_SPAWN_INDEX_ai_spawnLinkedObjectAtPanel_80DCEC6 = 0xBE, /* type-3 object spawned by this function */
    LINKED_OBJECT_HEADER_FLAG_ai_spawnLinkedObjectAtPanel_80DCEC6 = 0x10  /* header flag set on the new object */
};

/* Spawn a linked type-3 object on panel (panelX, panelY), owned by `parent` and
 * sharing its alliance and facing. Nothing is set up if the spawn fails. */
Sub80DCEC6Result spawn_object_be(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                 BattleObject *parent) {
    SpawnedBattleObject spawned;
    BattleObject *object;
    u32 allianceAndFlip;
    u32 headerFlags;

    /* The panel row is also what the spawner receives as its X argument. */
    spawned =
        spawn_type3(LINKED_OBJECT_SPAWN_INDEX_ai_spawnLinkedObjectAtPanel_80DCEC6, panelY, spawnY, spawnZ, spawnParams);

    /* On failure, the panel and the spawn Y are handed back unchanged. */
    if (spawned.object == NULL) {
        return (Sub80DCEC6Result){panelX, panelY, spawnY};
    }

    object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->RelatedObject1Ptr = parent;

    allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    headerFlags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = headerFlags;

    /* Values the original leaves behind on success: the flag bit, the new
     * header flags and the copied alliance and facing. */
    return (Sub80DCEC6Result){LINKED_OBJECT_HEADER_FLAG_ai_spawnLinkedObjectAtPanel_80DCEC6, headerFlags,
                              allianceAndFlip};
}

Next ai_spawnLinkedObjectAtPanel_80DCEC6(void) {
    u32 parent = R5;
    Sub80DCEC6Result result = spawn_object_be(R0, R1, R2, R3, R4, G(BattleObject, parent));
    R2 = result.r2;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t3_0xbf_80DCEF4 ── */
/* the handlers of off_80DCF0C (typed functions, called directly) */
void init_battle_object_sub_80DCF18(BattleObject *obj);
void update_sliding_object_sub_80DCF88(BattleObject *self);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0xbf_80DCEF4(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of a battle object: dispatch on its current state
 * (t3_0xbf_initSpriteAndCollision_80DCF18, object_t3_0xbfCollideAndSlide_80DCF88 or object_genericDestroy), then advance its sprite
 * with the paused-aware sprite update.
 * Returns the object address as the sprite update leaves it. */
static u32 update_object_by_state_t3_0xbf_80DCEF4(BattleObject *obj, BattleObject *object_addr) {
    u32 state = obj->CurState; /* byte offset into the table */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_sub_80DCF18(obj);
        break;
    case CUR_STATE_UPDATE:
        update_sliding_object_sub_80DCF88(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf731b500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0xbf_80DCEF4(
        object_addr); /* the state handlers keep the object in place */
}

Next t3_0xbf_80DCEF4(void) {
    R5 = update_object_by_state_t3_0xbf_80DCEF4(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0xbf_initSpriteAndCollision_80DCF18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80DCF18(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_sub_80DCF18(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_sub_80DCF18(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80DCF18(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sub_80DCF18(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80DCF18(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80DCF18(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80DCF18(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_sub_80DCF18(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80DCF18(BattleObject *obj) {
    release_battle_object_memory(obj);
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_sub_80DCF18(CollisionData *r0, u32 table_self, u32 table_target,
                                                             u32 hit_modifier, BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_sub_80DCF18(u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);

enum {
    SPAWN_HEIGHT_t3_0xbf_initSpriteAndCollision_80DCF18 = 8,
    SPRITE_LOAD_FLAGS_t3_0xbf_initSpriteAndCollision_80DCF18 = 0x80,
    SPRITE_CATEGORY_t3_0xbf_initSpriteAndCollision_80DCF18 = 8,
    SPRITE_INDEX_t3_0xbf_initSpriteAndCollision_80DCF18 = 0x15,
    INITIAL_ANIM = 0x2B,
    SELF_COLLISION_TYPE = 0x3B,
    TARGET_COLLISION_TYPE = 0xD,
    COLLISION_HIT_MODIFIER = 3
};

/* State-init routine of a battle object: places it on its panel, loads its sprite
 * and collision, and sets its HP from a table indexed by Param1.
 * The object frees itself if no collision data slot is available. */
void init_battle_object_sub_80DCF18(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_sub_80DCF18(obj);
    obj->Z16 = SPAWN_HEIGHT_t3_0xbf_initSpriteAndCollision_80DCF18;

    /* sprite */
    call_sprite_load_sub_80DCF18(SPRITE_LOAD_FLAGS_t3_0xbf_initSpriteAndCollision_80DCF18,
                                 SPRITE_CATEGORY_t3_0xbf_initSpriteAndCollision_80DCF18,
                                 SPRITE_INDEX_t3_0xbf_initSpriteAndCollision_80DCF18, ((ObjectHeader *)obj));
    call_sprite_hasShadow_sub_80DCF18(((ObjectHeader *)obj));
    (obj)->Flags = (obj)->Flags | OBJECT_FLAG_VISIBLE;
    obj->CurAnim = INITIAL_ANIM;
    obj->CurAnimCopy = INITIAL_ANIM;
    call_sprite_setAnimation_sub_80DCF18(INITIAL_ANIM, ((ObjectHeader *)obj));
    call_sprite_loadAnimationData_sub_80DCF18((ObjectHeader *)obj);
    call_sprite_setPalette_sub_80DCF18(0, ((ObjectHeader *)obj));
    call_sprite_setFlip_sub_80DCF18(call_object_getFlip_sub_80DCF18(obj), (uintptr_t)obj);

    /* collision */
    CollisionData *collision = call_object_createCollisionData_sub_80DCF18(obj);
    if (collision == 0) {
        call_object_freeMemory_sub_80DCF18(obj);
        return;
    }
    call_object_setupCollisionData_sub_80DCF18(collision, SELF_COLLISION_TYPE, TARGET_COLLISION_TYPE,
                                               COLLISION_HIT_MODIFIER, obj);
    call_object_setCollisionHitEffect_sub_80DCF18(1, obj);
    present_collision_data(obj);

    u32 hp = byte_80DCEEC[obj->Param1];
    obj->HP = hp;
    obj->MaxHP = hp;

    /* switch to the update state, clearing action, phase and phase-initialized */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* t3_0xbf_initSpriteAndCollision_80DCF18(r5 = battle object) */
Next t3_0xbf_initSpriteAndCollision_80DCF18(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_battle_object_sub_80DCF18(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_t3_0xbfCollideAndSlide_80DCF88 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 slide_object_by_x_velocity(BattleObject *obj, u32 sound_param);

enum {
    DAMAGE_KIND_NORMAL = 0,                                 /* any kind but 1 subtracts the damage from HP */
    ACTION_SLIDE_object_t3_0xbfCollideAndSlide_80DCF88 = 0, /* byte offset into the object's action table */
    DESTROYED_EFFECT_PARAMS = 0xE                           /* effect shown when the object is hit or collides */
};

/* Signed overflow of the compare a - b, as the damage handler leaves it. */
static bool compare_overflows(u32 a, u32 b) {
    return (((a ^ b) & (a ^ (a - b))) >> 31) != 0;
}

/* Per-frame update of a sliding attack object: take damage, then either keep moving,
 * or destroy itself (with an effect if it was hit or collided). */
void update_sliding_object_sub_80DCF88(BattleObject *self) {
    remove_collision_data_object_removeCollisionData(self);
    spawn_collision_effect(self);

    if (check_battle_over().result == 0) {
        /* The second argument only reaches PlaySoundEffect: the queued m4a_SongNumStart never reads it. */
        u32 spawnArg = 0;
        DamageOutcome damage = basic_handle_battle_object_damage(DAMAGE_KIND_NORMAL, spawnArg, self);
        /* signed "less than" on the result, with the overflow left by the handler's last compare */
        bool destroyedByDamage = ((s32)damage.result < 0) != compare_overflows(damage.flags.a, damage.flags.b);
        bool collided = false;
        u32 collisionFlags = 0;

        if (!destroyedByDamage) {
            CollisionData *collisionData = self->CollisionDataPtr;
            collisionFlags = collisionData->FlagsFromCollision;
            u32 alliance = self->Alliance;
            collided = (byte_80DCFEC[alliance] & collisionFlags) != 0;
        }

        if (!destroyedByDamage && !collided) {

            /* the object only moves while time is not stopped */
            if (battle_time_stop_flag() == 0) {
                switch (self->CurAction) {
                case ACTION_SLIDE_object_t3_0xbfCollideAndSlide_80DCF88:
                    slide_object_by_x_velocity(self, collisionFlags);
                    break;
                default: /* the action table has only the slide */
                    break;
                }
            }
            present_collision_data(self);
            return;
        }

        /* hit effect at the object's position */
        u32 x = self->XCoord;
        u32 y = self->YCoord;
        u32 z = self->ZCoord;
        spawn_effect_object_0(x, y, z, DESTROYED_EFFECT_PARAMS);
    }

    clear_collision_region_object_clearCollisionRegion(self);
    self->CurState = CUR_STATE_DESTROY;
}

/* object_t3_0xbfCollideAndSlide_80DCF88(r5 = self) */
Next object_t3_0xbfCollideAndSlide_80DCF88(void) {
    u32 object = R5;
    update_sliding_object_sub_80DCF88(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_slideObjectByXVelocity ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_slideObjectByXVelocity(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void set_straight_shot_motion(BattleObject *object);

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_slideObjectByXVelocity(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_battle_slideObjectByXVelocity(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

#define SE_STRAIGHT_SHOT                                 (0xC3 + 0xFF) /* sound played when the slide starts */
#define SLIDE_PHASE_MOVING_battle_slideObjectByXVelocity 4

/* Move a battle object horizontally by its X velocity for one frame.
 * The first frame plays the launch sound and sets up the shot motion.
 * Collision is removed while the object is off a valid panel, and the object
 * is marked for destruction once its timer runs out.
 * sound_param is passed on unchanged to PlaySoundEffect.
 * Returns the second value left by the panel check, or 0 once the collision
 * region has been cleared. */
u32 slide_object_by_x_velocity(BattleObject *obj, u32 sound_param) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = SLIDE_PHASE_MOVING_battle_slideObjectByXVelocity;
        call_PlaySoundEffect_battle_slideObjectByXVelocity(SE_STRAIGHT_SHOT, sound_param);
        set_straight_shot_motion(obj);
    }

    obj->XCoord += obj->XVelocity;
    call_object_setPanelsFromCoordinates_battle_slideObjectByXVelocity(obj);
    call_object_updateCollisionPanels_battle_slideObjectByXVelocity(obj);

    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(obj);
    u32 leftover = panel.resultY;
    if (panel.resultX == 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        leftover = 0;
    }

    /* The timer expires on the frame it is found already at zero. */
    u16 timer = obj->Timer;
    obj->Timer = timer - 1;
    if (timer == 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        leftover = 0;
        obj->CurState = CUR_STATE_DESTROY;
    }
    return leftover;
}

/* battle_slideObjectByXVelocity(r2 = sound parameter, r5 = battle object) -> r1 */
Next battle_slideObjectByXVelocity(void) {
    u32 saved_r4 = R4; /* the original preserves r4, which its callees overwrite */
    R1 = slide_object_by_x_velocity(G(BattleObject, R5), R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnAtPanelLinked_80DD03A ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWNED_OBJECT_INDEX_sub_80DD03A 0xBF
#define SPAWNED_HEADER_FLAG_sub_80DD03A  0x10

/* Spawn type-3 object 0xBF as a child of `parent`, at the given panel, with the
 * given element and damage word. It inherits the parent's alliance and facing.
 * spawnZ and spawnParams are only passed through to the spawner.
 * The result is the pair of values that callers read back: the panel column and
 * the element if no object could be spawned (nothing is written then), else the
 * header flag that was set and the inherited alliance and facing. */
SpawnChildResult_sub_80DD03A spawn_child_object_sub_80DD03A(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(SPAWNED_OBJECT_INDEX_sub_80DD03A, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        return (SpawnChildResult_sub_80DD03A){panelX, element};
    }

    BattleObject *child = spawned.object;
    child->PanelX = panelX;
    child->PanelY = panelY;
    child->Element = element;
    child->RelatedObject1Ptr = parent;
    child->DamageAndStaminaDamageCounterDisabler = damage;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    child->AllianceAndDirectionFlip = allianceAndFlip;

    child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return (SpawnChildResult_sub_80DD03A){SPAWNED_HEADER_FLAG_sub_80DD03A, allianceAndFlip};
}

Next battleObject_spawnAtPanelLinked_80DD03A(void) {
    BattleObject *parent = G(BattleObject, R5);
    SpawnChildResult_sub_80DD03A result = spawn_child_object_sub_80DD03A(R0, R1, R2, R3, R4, parent, R6);
    R5 = (u32)(uintptr_t)parent;
    RETURN_TO_CALLER();
}

/* ── battle_setStraightShotMotion ── */
FrontDirection front_direction_of(BattleObject *obj);

#define STRAIGHT_SHOT_PANEL_WIDTH (0x28 << 16) /* 40 pixels in 16.16 fixed point */

enum { COLUMN_PAST_LEFT_EDGE = 0, COLUMN_PAST_RIGHT_EDGE = 7 };

/* Send a battle object flying straight ahead: set its X velocity from the speed
 * chosen by Param1, and set its timer to the number of frames it takes to travel
 * from its column to just past the far edge of the field. */
void set_straight_shot_motion(BattleObject *object) {
    u32 direction = front_direction_of(object).facing_multiplier;
    u32 speed = byte_80DD098[object->Param1];
    u32 edgeColumn;
    s32 columns;

    object->XVelocity = direction * speed;

    /* Alliance 0 heads past the right edge, the other side past the left edge. */
    edgeColumn = (object->Alliance == 0) ? COLUMN_PAST_RIGHT_EDGE : COLUMN_PAST_LEFT_EDGE;
    columns = edgeColumn - object->PanelX;
    if (columns < 0) {
        columns = -columns;
    }

    object->Timer = bios_divide(columns * STRAIGHT_SHOT_PANEL_WIDTH, speed).quotient;
}

/* battle_setStraightShotMotion(r5 = battle object) */
Next battle_setStraightShotMotion(void) {
    set_straight_shot_motion(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
