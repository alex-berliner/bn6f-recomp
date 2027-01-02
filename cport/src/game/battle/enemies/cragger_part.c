/*
 * battle/enemies/cragger_part.c
 * UNSURE: A body part of the enemy Cragger as its own battle object.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x2_80B85E0 ── */
/* the handlers of off_80B85F4 (typed functions, called directly) */
void battleObject_initVisuals(BattleObject *obj);
void sync_visual_state(BattleObject *self_addr);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Battle object state dispatch (0x080B85E0).
 *
 * The battle object carries a current state; this routine looks the
 * state up in a small table and tail-calls the matching handler with
 * the state as its argument:
 *   0: battleObject_initVisualsFromRelatedObject  - first-time visual setup
 *   1: battleObject_syncVisualStateFromRelatedObject - refresh visuals
 *   2: object_freeMemory                          - release the object
 * Whatever the handler leaves behind in the output registers are this
 * routine's outputs, and it returns straight to its own caller afterwards.
 */

/* Selectors of off_80B85F4 (a byte offset; the ROM words, in order: 0x080b8601, 0x080b863b, 0x08003459). */
static void run_curstate_handler_t1_0x2_80B85E0(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        battleObject_initVisuals(object);
        break;
    case CUR_STATE_UPDATE:
        sync_visual_state(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2080b580) */
        break;
    }
}

Next t1_0x2_80B85E0(void) {
    run_curstate_handler_t1_0x2_80B85E0(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initVisualsFromRelatedObject ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void sync_visual_state(BattleObject *self_addr);

enum {
    BATTLE_SPRITE_LOAD_FLAGS_battleObject_initVisualsFromRelatedObject = 0x80,
    BATTLE_SPRITE_CATEGORY_battleObject_initVisualsFromRelatedObject = 0x10,
    BATTLE_SPRITE_INDEX_battleObject_initVisualsFromRelatedObject = 0x30
};

/* Battle object visual setup from a related object:
 * load the standard battle sprite resource and its animation data, mark the
 * sprite as casting no shadow, copy the related object's palette and current
 * animation over, advance this object's state machine to "update", then let
 * the state-sync helper finish the remaining visuals. */
void battleObject_initVisuals(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* Load the standard battle sprite resource plus its animation data, and
     * mark the sprite as casting no shadow. */
    load_object_sprite_sprite_load(BATTLE_SPRITE_LOAD_FLAGS_battleObject_initVisualsFromRelatedObject,
                                   BATTLE_SPRITE_CATEGORY_battleObject_initVisualsFromRelatedObject,
                                   BATTLE_SPRITE_INDEX_battleObject_initVisualsFromRelatedObject, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Copy the palette of the related object onto this object. */
    u32 palette = sprite_palette_of_object((ObjectHeader *)obj->RelatedObject1Ptr);
    set_sprite_palette(palette, header);

    /* Mirror the related object's current animation (kept as a value/copy
     * pair on the object) and rebuild the frame data for it. */
    u8 anim = obj->RelatedObject1Ptr->CurAnim;
    obj->CurAnimAndCurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    /* Advance the state machine to "update" and hand the visuals over to the
     * state-sync helper. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    sync_visual_state(obj);
}

/* battleObject_initVisualsFromRelatedObject: 080B8600-080B863A THUMB
 * inputs: r5 r10 lr; outputs: r5 r8 r9 r10 r11 r12; preserved: r7 */
Next battleObject_initVisualsFromRelatedObject(void) {
    u32 saved_r7 = R7;
    battleObject_initVisuals(G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_syncVisualStateFromRelatedObject_80B863A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 get_sprite_color_shader(BattleObject *object);
/* generated wrapper: sprite_getColorShader calls its typed function get_sprite_color_shader directly (C values, no guest registers) */
static inline u32 call_sprite_getColorShader(BattleObject *object) {
    return get_sprite_color_shader(object);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
u32 sprite_palette_of(ObjectHeader *object);
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits);
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object);
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object);
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);

/* the handlers of off_80B8698 (typed functions, called directly) */
void battleObject_stepSprite_battleObject_stepSprite_80B86A4(BattleObject *obj, BattleObject *obj_addr);
u32 battleObject_stepSprite_battleObject_stepSprite_80B86C4(BattleObject *obj);
u32 update_lobbed_projectile_battle_lobbedProjectileUpdate(BattleObject *projectile);

/* Selectors of off_80B8698: CurAction is a byte offset into the table of step routines. */
enum {
    RUN_BATTLE_OBJECT_STEP_SPRITE_80B86A4 = 0,
    RUN_BATTLE_OBJECT_STEP_SPRITE_80B86C4 = 4,
    RUN_BATTLE_LOBBED_PROJECTILE_UPDATE = 8,
};

/* Copy the visible flag from the related object to this one. */
static void sync_visible_flag(BattleObject *self, BattleObject *related) {
    self->Flags = (self->Flags & ~OBJECT_FLAG_VISIBLE) | (related->Flags & OBJECT_FLAG_VISIBLE);
}

/* Copy every visual property (flags, shader, palette, mosaic, flip, alpha)
 * from the related battle object onto this one, then run the current action's step routine. */
void sync_visual_state(BattleObject *self_addr) {
    BattleObject *self = self_addr;
    ObjectHeader *header = (ObjectHeader *)self;

    sync_visible_flag(self, self->RelatedObject1Ptr);

    /* Colour shader. */
    u32 shader = call_sprite_getColorShader(self->RelatedObject1Ptr);
    set_color_shader(shader, header);

    /* Final palette. */
    u32 palette = sprite_palette_of((ObjectHeader *)self->RelatedObject1Ptr);
    set_final_palette_sprite_setFinalPalette(header, palette);

    /* Mosaic: the sprite's flag 0x10 and the mosaic size. */
    SpriteFlagMosaic mosaic = read_sprite_flag10_and_mosaic_high((ObjectHeader *)self->RelatedObject1Ptr);
    apply_mosaic(mosaic.mosaic_high, mosaic.sprite_flag10, header);

    /* Facing: copy the direction flip, then flip the sprite to match. */
    self->DirectionFlip = self->RelatedObject1Ptr->DirectionFlip;
    u32 flipped = read_object_flip(self).flipped;
    set_sprite_flip_sprite_setFlip(flipped, (uintptr_t)self);

    /* Alpha blending. */
    MosaicScalingResult blend = get_mosaic_scaling_params((ObjectHeader *)self->RelatedObject1Ptr);
    sprite_set_alpha(blend.scalingParam, blend.spriteFlags, header);

    /* Run the step routine of the current action. */
    switch (self->CurAction) {
    case RUN_BATTLE_OBJECT_STEP_SPRITE_80B86A4:
        battleObject_stepSprite_battleObject_stepSprite_80B86A4(self, self);
        break;
    case RUN_BATTLE_OBJECT_STEP_SPRITE_80B86C4:
        battleObject_stepSprite_battleObject_stepSprite_80B86C4(self);
        break;
    case RUN_BATTLE_LOBBED_PROJECTILE_UPDATE:
        update_lobbed_projectile_battle_lobbedProjectileUpdate(self);
        break;
    default: /* outside the table: out of domain */
        break;
    }
}

/* battleObject_syncVisualStateFromRelatedObject_80B863A(r5 = self, r10 = render base, lr = return) */
Next battleObject_syncVisualStateFromRelatedObject_80B863A(void) {
    sync_visual_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_stepSprite_80B86A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void battleObject_copyCoordsFromRelatedObject(BattleObject *thisObj);
/* generated wrapper: battleObject_copyCoordsFromRelatedObject_80B8800 calls its typed function battleObject_copyCoordsFromRelatedObject directly (C values, no guest registers) */
static inline void call_battleObject_copyCoordsFromRelatedObject_80B8800_battleObject_stepSprite_80B86A4(
    BattleObject *thisObj) {
    battleObject_copyCoordsFromRelatedObject(thisObj);
}

void battle_object_clamp_cur_anim(BattleObject *self);
/* generated wrapper: battleObject_clampCurAnim_80B8810 calls its typed function battle_object_clamp_cur_anim directly (C values, no guest registers) */
static inline void call_battleObject_clampCurAnim_80B8810_battleObject_stepSprite_80B86A4(BattleObject *self) {
    battle_object_clamp_cur_anim(self);
}

u32 read_alliance_permission_flags(void);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    return read_alliance_permission_flags();
}

u32 battleObject_stepSprite_battleObject_stepSprite_80B86C4(BattleObject *obj);
/* generated wrapper: battleObject_stepSprite_80B86C4 calls its typed function battleObject_stepSprite_battleObject_stepSprite_80B86C4 directly (C values, no guest registers) */
static inline void call_battleObject_stepSprite_80B86C4(BattleObject *obj) {
    battleObject_stepSprite_battleObject_stepSprite_80B86C4(obj);
}

/* Bit 1 of the battle state word: the action interrupt flag. */
enum { BATTLE_STATE_ACTION_INTERRUPT = 2 };

/* battleObject_stepSprite_80B86A4: advance a battle object's sprite one step.
 *
 * First syncs the object's coordinates with the related object it follows and
 * clamps its current animation. Then, if the action interrupt flag is set in the
 * battle state, the object's action is forced to WAIT with a fresh phase counter,
 * and the sprite stepper runs to update it.
 * The object pointer itself is not changed, so nothing is returned. */
void battleObject_stepSprite_battleObject_stepSprite_80B86A4(BattleObject *obj, BattleObject *obj_addr) {
    call_battleObject_copyCoordsFromRelatedObject_80B8800_battleObject_stepSprite_80B86A4(obj_addr);
    call_battleObject_clampCurAnim_80B8810_battleObject_stepSprite_80B86A4(obj_addr);

    u32 battle_state_flags = call_battle_getStateUnk5c_800139A();

    if (battle_state_flags & BATTLE_STATE_ACTION_INTERRUPT) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
        call_battleObject_stepSprite_80B86C4(obj_addr);
    }
}

/* The adapter passes the object's address both as a number (for the wrappers)
 * and as a typed pointer. The object is returned unchanged. */
Next battleObject_stepSprite_80B86A4(void) {
    u32 object = R5;
    battleObject_stepSprite_battleObject_stepSprite_80B86A4(G(BattleObject, object), G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepSprite_80B86C4 ── */
void battleObject_copyCoordsFromRelatedObject(BattleObject *thisObj);
void battle_object_clamp_cur_anim(BattleObject *self);
SpriteStepResult battleObject_stepSpriteIfAliveAndUnfrozen(BattleObject *obj);

/* Per-frame sprite update of a battle object: sync its coordinates with the
 * object it is attached to, clamp the current animation, then step the sprite
 * if the object is alive and not frozen. Returns the object the sprite step
 * hands back. The toolkit argument is not read; it is part of the signature
 * that callers in other files use. */
u32 battleObject_stepSprite_battleObject_stepSprite_80B86C4(BattleObject *obj) {
    battleObject_copyCoordsFromRelatedObject(obj);
    battle_object_clamp_cur_anim(obj);
    return battleObject_stepSpriteIfAliveAndUnfrozen(obj).object;
}

Next battleObject_stepSprite_80B86C4(void) {
    u32 object = R5;
    battleObject_stepSprite_battleObject_stepSprite_80B86C4(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_lobbedProjectileUpdate ── */
/* Byte offsets of the phase handlers, as stored in CurPhase. */
enum { PHASE_LAND = 0, PHASE_IDLE = 4 };

SpriteStepResult battleObject_stepSpriteIfAliveAndUnfrozen(BattleObject *obj);
void lobbed_projectile_land_phase(BattleObject *obj);
void do_nothing_8(void);

/* Per-frame update of a lobbed projectile: step its sprite, then, if the object
 * is still alive and not frozen, run the handler for its current phase.
 * Returns the object pointer left by the sprite step, which keeps the object in place. */
u32 update_lobbed_projectile_battle_lobbedProjectileUpdate(BattleObject *projectile) {
    SpriteStepResult step = battleObject_stepSpriteIfAliveAndUnfrozen(projectile);
    if (step.stepped == 0) {
        return step.object;
    }

    switch (projectile->CurPhase) {
    case PHASE_LAND:
        lobbed_projectile_land_phase(projectile);
        break;
    case PHASE_IDLE:
        do_nothing_8();
        break;
    default:
        break; /* past the handler table: out of domain */
    }
    return step.object;
}

/* battle_lobbedProjectileUpdate(r5 = battle object) */
Next battle_lobbedProjectileUpdate(void) {
    u32 saved_r4 = R4;
    R5 = update_lobbed_projectile_battle_lobbedProjectileUpdate(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_lobbedProjectileLandPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_lobbedProjectileLandPhase(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_lobbedProjectileLandPhase(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 apply_panel_state_column(BattleObject *obj);
/* generated wrapper: battle_applyPanelStateColumn calls its typed function apply_panel_state_column directly (C values, no guest registers) */
static inline void call_battle_applyPanelStateColumn(BattleObject *obj) {
    apply_panel_state_column(obj);
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
/* generated wrapper: object_crackPanel calls its typed function crack_panel_object_crackPanel directly (C values, no guest registers) */
static inline u32 call_object_crackPanel_battle_lobbedProjectileLandPhase(u32 x, u32 y) {
    return crack_panel_object_crackPanel(x, y).panel_type_or_mask;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_battle_lobbedProjectileLandPhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

/* Bit of object_getPanelParameters' result that selects how the projectile lands */
#define LOB_PANEL_FLAG_CRACK_LANDING 0x10

enum {
    LOB_PHASE_LANDED = 4,
    LOB_HIT_EFFECT = 0x15,
    LOB_HIT_REGION_COLORS = 3,
    LOB_SHAKE_MAGNITUDE = 2,
    LOB_SHAKE_FRAMES = 0x1E,
    LOB_SOUND_IMPACT = 0xC0,
    LOB_SOUND_CRACK = 0x10D
};

/* Normal landing: hit the target panel and show the effect where the projectile is. */
static void lobbed_projectile_hit_panel(BattleObject *obj) {
    u32 region_param = obj->ExtraWord64;
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    spawn_collision_region_impl(panel_x, panel_y, 0, 0, region_param, obj, damage, LOB_HIT_REGION_COLORS);

    spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, LOB_HIT_EFFECT);

    /* move the object to panel (0, 0), off the field */
    obj->PanelXY = 0;
    call_object_setCoordinatesFromPanels_battle_lobbedProjectileLandPhase(obj);
}

/* Heavy landing: shake the screen and crack the target panel and those above and below. */
static void lobbed_projectile_crack_column(BattleObject *obj) {
    u32 sound_param;

    call_battle_applyPanelStateColumn(obj);
    call_camera_initShakeEffect_80302a8(LOB_SHAKE_MAGNITUDE, LOB_SHAKE_FRAMES);

    call_object_crackPanel_battle_lobbedProjectileLandPhase(obj->PanelX, obj->PanelY);
    call_object_crackPanel_battle_lobbedProjectileLandPhase(obj->PanelX, obj->PanelY - 1);
    /* PlaySoundEffect's second argument is what the last panel crack left behind */
    sound_param = call_object_crackPanel_battle_lobbedProjectileLandPhase(obj->PanelX, obj->PanelY + 1);

    sound_param = call_PlaySoundEffect_battle_lobbedProjectileLandPhase(LOB_SOUND_IMPACT, sound_param);
    call_PlaySoundEffect_battle_lobbedProjectileLandPhase(LOB_SOUND_CRACK, sound_param);
}

/* Advance the lobbed projectile along its arc; when its flight timer runs out,
 * resolve the landing and move on to the next phase. */
void lobbed_projectile_land_phase(BattleObject *obj) {
    u32 panel_flags;

    obj->XCoord += obj->XVelocity;
    obj->ZCoord -= obj->ZVelocity;

    if (--obj->Timer != 0) {
        return;
    }

    panel_flags = call_object_getPanelParameters_battle_lobbedProjectileLandPhase(obj->PanelX, obj->PanelY);
    if (panel_flags & LOB_PANEL_FLAG_CRACK_LANDING) {
        lobbed_projectile_crack_column(obj);
    } else {
        lobbed_projectile_hit_panel(obj);
    }

    obj->CurPhase = LOB_PHASE_LANDED;
}

/* battle_lobbedProjectileLandPhase(r5 = battle object); r4 to r7 are preserved */
Next battle_lobbedProjectileLandPhase(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    lobbed_projectile_land_phase(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_8 ── */
/* Intentionally empty: a stub the game calls that does nothing. */
void do_nothing_8(void) {
}

/* nullsub_8() */
Next nullsub_8(void) {
    do_nothing_8();
    RETURN_TO_CALLER();
}

/* ── battle_spawnType2LinkedChild ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_CHILD_OBJ_INDEX = 2,
};

/* Spawn object #2, link it to its parent and inherit the parent's
 * alliance and facing direction. */
LinkedChild spawn_linked_child(u32 x, u32 y, u32 z, u32 params, BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type1(LINKED_CHILD_OBJ_INDEX, x, y, z, params);
    BattleObject *child = spawned.object;

    if (child == NULL) {
        return (LinkedChild){.child = NULL, .parent = parent, .z_or_pool_end = spawned.z_or_pool_end};
    }

    child->RelatedObject1Ptr = parent;
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    u32 header_flags = child->Flags | OBJECT_FLAG_PAUSE_UPDATE;
    child->Flags = header_flags;

    return (LinkedChild){.child = child, .parent = parent, .z_or_pool_end = spawned.z_or_pool_end};
}

Next battle_spawnType2LinkedChild(void) {
    LinkedChild result = spawn_linked_child(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)result.child;
    R3 = result.z_or_pool_end;
    R5 = (u32)(uintptr_t)result.parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_setPhaseToEight_80B87A6 ── */
/* Phase ID that battleObject_setPhaseToEight_80B87A6 writes into the phase field.
 * The phase's game meaning is not named yet, so the name only says where it is used. */
static const u32 SET_PHASE_TO_EIGHT_PHASE_ID = 8;

/* Reset the phase field of the battle object pointed to by `object` to
 * SET_PHASE_TO_EIGHT_PHASE_ID. Returns the stored phase. */
u32 set_field_to_8(BattleObject *object) {
    object->CurStateActionPhaseAndPhaseInitialized = SET_PHASE_TO_EIGHT_PHASE_ID;
    return SET_PHASE_TO_EIGHT_PHASE_ID;
}

Next battleObject_setPhaseToEight_80B87A6(void) {
    set_field_to_8(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battle_initBackstepDash ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initBackstepDash(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_initBackstepDash(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* The action the object must be in to start the dash, and the one it moves to. */
#define BACKSTEP_FROM_ACTION 4
#define BACKSTEP_DASH_ACTION 8

#define BACKSTEP_ANIM   3
#define BACKSTEP_FRAMES 3

/* Fixed-point (16.16) distances and speeds. */
#define BACKSTEP_START_OFFSET_X 0x140000 /* 20 pixels */
#define BACKSTEP_START_Z        0x280000
#define BACKSTEP_X_VELOCITY     0x6AAAA
#define BACKSTEP_Z_VELOCITY     0xD5555

/* Start a backstep dash: put the object on the target panel, pull it back
 * against its front direction, and let it dash forward into place. */
void init_backstep_dash(BattleObject *object_address, BattleObject *obj, u32 damage, u32 panel_x, u32 panel_y) {
    u32 front;

    if (object_address == 0 || obj->CurAction != BACKSTEP_FROM_ACTION) {
        return;
    }

    /* word-wide store: also covers the halfword after the damage */
    *(u32 *)&obj->Damage = damage;
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    call_object_setCoordinatesFromPanels_battle_initBackstepDash(object_address);

    front = call_object_getFrontDirection_battle_initBackstepDash(object_address);
    /* positions and velocities are whole 16.16 words */
    *(u32 *)&obj->X -= BACKSTEP_START_OFFSET_X * front;
    *(u32 *)&obj->Z = BACKSTEP_START_Z;
    *&obj->XVelocity = BACKSTEP_X_VELOCITY * front;
    *&obj->ZVelocity = BACKSTEP_Z_VELOCITY;

    obj->Timer = BACKSTEP_FRAMES;
    obj->CurAnim = BACKSTEP_ANIM;
    obj->CurAction = BACKSTEP_DASH_ACTION;
    /* halfword store: clears the phase and its "initialized" byte together */
    *(u16 *)&obj->CurPhase = 0;
}

/* battle_initBackstepDash(r0 = object or 0, r1 = damage, r2 = panel X, r3 = panel Y);
 * r5 is left as the caller had it. */
Next battle_initBackstepDash(void) {
    u32 caller_r5 = R5;
    init_backstep_dash(G(BattleObject, R0), G(BattleObject, R0), R1, R2, R3);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── object_transitionToState4 ── */
/* Object states involved in this transition */
enum {
    OBJECT_STATE_RESTARTABLE = 8, /* state that gets moved back to state 4 */
    OBJECT_STATE_RESTARTED = 4    /* state the object is moved into */
};

/* If the object is in state 8, move it to state 4 and restart that state from its beginning. */
void transition_object_to_state4(BattleObject *object) {
    if (object->CurAction != OBJECT_STATE_RESTARTABLE) {
        return;
    }

    object->CurAction = OBJECT_STATE_RESTARTED;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* object_transitionToState4(r0 = object) */
Next object_transitionToState4(void) {
    transition_object_to_state4(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battleObject_copyCoordsFromRelatedObject_80B8800 ── */
/* Snap this battle object to the position of its related object: copy the
 * X, Y and Z coordinates from RelatedObject1. */
void battleObject_copyCoordsFromRelatedObject(BattleObject *thisObj) {
    BattleObject *related = thisObj->RelatedObject1Ptr;

    thisObj->XCoord = related->XCoord;
    thisObj->YCoord = related->YCoord;
    thisObj->ZCoord = related->ZCoord;
}

/* battleObject_copyCoordsFromRelatedObject_80B8800(r5 = this battle object) -> nothing */
Next battleObject_copyCoordsFromRelatedObject_80B8800(void) {
    battleObject_copyCoordsFromRelatedObject(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_clampCurAnim_80B8810 ── */
/* Clamp this object's current animation index to at most 3.
 * The value is read from the related object's CurAnim, and the clamped
 * result is written back into this object's own CurAnim field. */
void battle_object_clamp_cur_anim(BattleObject *self) {
    BattleObject *related = self->RelatedObject1Ptr;
    u32 anim = related->CurAnim;

    if (anim > CUR_ANIM_ANIM_WAIT) {
        anim = CUR_ANIM_ANIM_WAIT;
    }

    self->CurAnim = anim;
}

/* battleObject_clampCurAnim_80B8810(r5 = battle object) -> nothing */
Next battleObject_clampCurAnim_80B8810(void) {
    battle_object_clamp_cur_anim(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_stepSpriteIfAliveAndUnfrozen_80B881E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
typedef struct {
    u32 scratch;
    bool z;
} call_battle_isPaused_result;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result call_battle_isPaused(void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result){(u32)(uintptr_t)result.game_state, result.paused == 0};
}

void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* battleObject_stepSpriteIfAliveAndUnfrozen_80B881E
 *
 * Advances a battle object's sprite animator by one step, but only when it is
 * actually allowed to move:
 *   - the battle must not be paused,
 *   - the object's related object must still be alive (HP != 0),
 *   - its collision ObjectFlags1 must not carry one of the bits in
 *     STEP_BLOCK_FLAGS_MASK (frozen/hidden states that stop the animation).
 *
 * Returns whether the animator was stepped, plus the leftover values the
 * original hands back: scratch is the flag mask when the mask test bails out,
 * otherwise the value left by the last callee run; scratchPtr is the related
 * object pointer once it has been loaded, and the incoming value before that.
 * The object pointer is unchanged unless the animator ran. */

#define STEP_BLOCK_FLAGS_MASK 0x80110C00u /* ObjectFlags1 bits that block the sprite step */

SpriteStepResult battleObject_stepSpriteIfAliveAndUnfrozen(BattleObject *obj) {
    SpriteStepResult out;

    call_battle_isPaused_result paused = call_battle_isPaused();
    if (!paused.z) {
        /* battle is paused: leave the sprite alone entirely */
        out.stepped = 0;
        out.object = (uintptr_t)obj;
        return out;
    }

    BattleObject *related = obj->RelatedObject1Ptr;
    if (related->HP == 0) {
        /* the object is dead: no step */
        out.stepped = 0;
        out.object = (uintptr_t)obj;
        return out;
    }

    CollisionData *collision = related->CollisionDataPtr;
    u32 flags1 = collision->ObjectFlags1;
    if ((flags1 & STEP_BLOCK_FLAGS_MASK) != 0) {
        /* frozen/hidden flag set: no step (the mask test leaves the mask behind) */
        out.stepped = 0;
        out.object = (uintptr_t)obj;
        return out;
    }

    /* all clear: run the sprite animator for this object */
    u32 update = call_object_updateSpritePaused(obj);
    out.stepped = 1;
    out.object = update;
    return out;
}

Next battleObject_stepSpriteIfAliveAndUnfrozen_80B881E(void) {
    SpriteStepResult res = battleObject_stepSpriteIfAliveAndUnfrozen(G(BattleObject, R5));
    R0 = res.stepped;
    R5 = res.object;
    RETURN_TO_CALLER();
}

/* ── battle_applyPanelStateColumn ── */
void spawn_panel_hit_sub_80B8870(u32 panelX, u32 panelY, BattleObject *object);

enum {
    SECOND_STATE_WORD_OFFSET = 4 /* byte offset of the table's second panel-state word */
};

/* Apply a panel state to the three panels of the object's column: the row it
 * stands on, the row above and the row below. The panel hit spawner reads the
 * state word from the object's extra variables. Param1 >= 4 selects the second
 * word of the table for the middle panel; the row above and the row below use
 * the first word.
 * Returns the object's address. */
u32 apply_panel_state_column(BattleObject *obj) {
    u32 table_offset = obj->Param1 < BATTLE_OBJECT_PARAM1_MOVE ? 0 : SECOND_STATE_WORD_OFFSET;
    obj->ExtraWord64 = byte_80B88B4[table_offset / sizeof(*byte_80B88B4)];

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;

    /* middle panel */
    spawn_panel_hit_sub_80B8870(panel_x, panel_y, obj);

    /* row above */
    obj->ExtraWord64 = byte_80B88B4[0];
    spawn_panel_hit_sub_80B8870(panel_x, panel_y - 1, obj);

    /* row below */
    spawn_panel_hit_sub_80B8870(panel_x, panel_y + 1, obj);

    return (uintptr_t)obj;
}

/* battle_applyPanelStateColumn(r5 = battle object) -> r5 */
Next battle_applyPanelStateColumn(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R5 = apply_panel_state_column(G(BattleObject, R5));
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelHitWithEffect_80B8870 ── */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Panel parameter bit that must be set for the hit to happen on a panel. */
#define PANEL_PARAM_REQUIRED_FLAG 0x10

/* Settings of the collision region spawned for the hit. */
enum { HIT_REGION_ELEMENT = 0, HIT_REGION_SPAWN_SETTING = 0x300000, HIT_REGION_COLORS = 3 };

/* Effect object type spawned over the panel as the visual. */
#define PANEL_HIT_EFFECT_ID 0x34

/* If the panel at (panelX, panelY) qualifies, spawn a collision region on it
 * for `object` and play an effect at the panel's world coordinates. */
void spawn_panel_hit_sub_80B8870(u32 panelX, u32 panelY, BattleObject *object) {
    if ((find_panel_parameters(panelX, panelY).flags & PANEL_PARAM_REQUIRED_FLAG) == 0) {
        return;
    }

    u32 regionParam = object->ExtraWord64;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;
    spawn_collision_region_impl(panelX, panelY, HIT_REGION_ELEMENT, HIT_REGION_SPAWN_SETTING, regionParam, object,
                                damage, HIT_REGION_COLORS);

    PanelPos_object_getCoordinatesForPanels world = panel_to_screen_coords(panelX, panelY);
    spawn_effect_object_0(world.x, world.y, 0, PANEL_HIT_EFFECT_ID);
}

/* battle_spawnPanelHitWithEffect_80B8870(r0 = panel X, r1 = panel Y, r5 = battle object); r0, r1, r4, r5, r6 and r7 are kept */
Next battle_spawnPanelHitWithEffect_80B8870(void) {
    u32 panelX = R0, panelY = R1;
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    spawn_panel_hit_sub_80B8870(panelX, panelY, G(BattleObject, R5));
    R0 = panelX;
    R1 = panelY;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}
