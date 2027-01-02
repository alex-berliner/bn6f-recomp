/*
 * battle/objects/meteor_knuckle_and_sun_moon.c
 * The falling hits of MetrKnuk, the hits of SunMoon, and a hit box in front of its owner.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xb4_80DBCEC ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_jump(BattleObject *obj);
void run_current_action_sub_80DBDA0(BattleObject *obj, u32 kept_first, u32 kept_second);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Per-frame update of type 3 object 0xB4: run the current state
 * (init jump, main, or destroy), then advance its sprite.
 * kept_first and kept_second are values the main state's handler takes
 * and passes along. */
static void update_t3_object_0xb4(BattleObject *object, u32 kept_first, u32 kept_second) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_jump(object);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_sub_80DBDA0(object, kept_first, kept_second);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }

    update_object_sprite_object_updateSprite(object);
}

/* t3_0xb4_80DBCEC(r5 = battle object); r5 is left pointing at the object */
Next t3_0xb4_80DBCEC(void) {
    u32 object = R5, saved_r4 = R4;
    update_t3_object_0xb4(G(BattleObject, R5), R4, R6);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initJump ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initJump(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_initJump(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_initJump(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initJump(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battle_initJump(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initJump(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_initJump(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline u32 call_sprite_setFlip_battle_initJump(u32 flipMode, u32 object) {
    return set_sprite_flip_sprite_setFlip(flipMode, object).flip;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_initJump(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define JUMP_BACKSTEP_X        0x860000 /* how far behind its panel the object starts */
#define JUMP_START_HEIGHT_Y    0x100000 /* added to Y at the start of the jump */
#define JUMP_SPRITE_LOAD_FLAGS 0x80
#define JUMP_SPRITE_CATEGORY   0xC
#define JUMP_SPRITE_INDEX      0x62
#define JUMP_SOUND             0xC4

/* First state of a jumping battle object: place it behind its panel, give it the jump velocities
 * chosen by Param2, set up its sprite and play the jump sound. */
void init_jump(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_battle_initJump(obj);

    u32 front = call_object_getFrontDirection_battle_initJump(obj);
    obj->XCoord = obj->XCoord - front * JUMP_BACKSTEP_X;
    obj->YCoord = obj->YCoord + JUMP_START_HEIGHT_Y;

    /* Param2 is a byte offset into the velocity tables */
    u32 z_velocity = byte_80DBD8C[obj->Param2 / sizeof(byte_80DBD8C[0])];
    obj->ZVelocity = z_velocity;

    front = call_object_getFrontDirection_battle_initJump(obj);
    u32 x_speed = byte_80DBD98[obj->Param2 / sizeof(byte_80DBD98[0])];
    obj->XVelocity = front * x_speed;

    load_object_sprite_sprite_load(JUMP_SPRITE_LOAD_FLAGS, JUMP_SPRITE_CATEGORY, JUMP_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    call_sprite_noShadow_battle_initJump((ObjectHeader *)obj);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_battle_initJump(0, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battle_initJump((ObjectHeader *)obj);
    call_sprite_setPalette_battle_initJump(0, (ObjectHeader *)obj);

    u32 flip = call_object_getFlip_battle_initJump(obj);
    /* the sound's second argument is what setting the flip returns */
    u32 sound_param = call_sprite_setFlip_battle_initJump(flip, (uintptr_t)obj);
    call_PlaySoundEffect_battle_initJump(JUMP_SOUND, sound_param);

    /* advance to the update state, resetting action, phase and init flag */
    u32 state = CUR_STATE_UPDATE;
    obj->CurStateActionPhaseAndPhaseInitialized = state;
}

/* battle_initJump(r5 = battle object) */
Next battle_initJump(void) {
    init_jump(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchJumpStateAction_80DBDA0 ── */
FallStepResult falling_object_step(BattleObject *obj, u32 saved_r4, u32 saved_r6);
ShortLivedObjectResult update_short_lived_object(BattleObject *obj, u32 r1);

/* Byte offsets into the jump-arc handler table, as held in CurAction. */
enum { ACTION_FALL_AND_LAND = 0, ACTION_RETURN_THEN_DESTROY = 4 };

/* Run the handler for the battle object's current jump-arc action.
 * The two kept values are only handed through the falling step, which returns them unchanged. */
void run_current_action_sub_80DBDA0(BattleObject *obj, u32 kept_first, u32 kept_second) {
    u32 action = obj->CurAction;
    u32 handler = off_80DBDB4[action / sizeof(*off_80DBDB4)];

    switch (action) {
    case ACTION_FALL_AND_LAND:
        falling_object_step(obj, kept_first, kept_second);
        break;
    case ACTION_RETURN_THEN_DESTROY:
        /* the return step also receives its own handler address */
        update_short_lived_object(obj, handler);
        break;
    default:
        /* past the end of the table: not a valid action */
        break;
    }
}

/* battleObject_dispatchJumpStateAction_80DBDA0(r5 = battle object) */
Next battleObject_dispatchJumpStateAction_80DBDA0(void) {
    u32 preserved = R7, saved_r4 = R4;
    run_current_action_sub_80DBDA0(G(BattleObject, R5), R4, R6);
    R7 = preserved;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepFallAndLandArc_80DBDBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80DBDBC;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80DBDBC call_object_getCoordinatesForPanels_sub_80DBDBC(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80DBDBC){result.x, result.y};
}

VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
typedef struct {
    u32 x;
    u32 y;
} call_AddRandomVarianceToTwoCoords_result_sub_80DBDBC;
/* generated wrapper: AddRandomVarianceToTwoCoords calls its typed function add_random_variance_to_two_coords directly (C values, no guest registers) */
static inline call_AddRandomVarianceToTwoCoords_result_sub_80DBDBC call_AddRandomVarianceToTwoCoords_sub_80DBDBC(
    u32 mask, u32 x, u32 y) {
    VarianceResult result = add_random_variance_to_two_coords(x, y, mask, 0, 0, 0, 0);
    return (call_AddRandomVarianceToTwoCoords_result_sub_80DBDBC){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: spawn_t1_0x0_EffectObject calls its typed function spawn_effect_object_0 directly (C values, no guest registers) */
static inline void call_spawn_t1_0x0_EffectObject_sub_80DBDBC(u32 x, u32 y, u32 z, u32 params) {
    spawn_effect_object_0(x, y, z, params);
}

void spawn_object_element_region(u32 panel_x, u32 panel_y, BattleObject *object);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);

PositiveRngResult step_positive_rng(void);
typedef struct {
    u32 value;
    u32 seed_shl1;
    bool c;
    bool v;
} call_GetPositiveSignedRNG_result_sub_80DBDBC;
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline call_GetPositiveSignedRNG_result_sub_80DBDBC call_GetPositiveSignedRNG_sub_80DBDBC(void) {
    PositiveRngResult result = step_positive_rng();
    return (call_GetPositiveSignedRNG_result_sub_80DBDBC){
        result.value, result.seed_shl1, (u32)result.flag_lhs + (u32)result.flag_rhs < (u32)result.flag_lhs,
        ((~((u32)result.flag_lhs ^ (u32)result.flag_rhs) &
          ((u32)result.flag_lhs ^ ((u32)result.flag_lhs + (u32)result.flag_rhs))) >>
         31) != 0};
}

CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_sub_80DBDBC(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

#define PANEL_FLAG_NO_CRACK                              0x40 /* panel parameter: resists cracking on a light landing */
#define PANEL_FLAG_SHAKE                                 0x10 /* panel parameter: landing shakes the camera */
#define SIGN_BIT_battleObject_stepFallAndLandArc_80DBDBC 0x80000000u

enum {
    DUST_JITTER_MASK = 3,    /* range of the random offset of the landing dust */
    LANDING_DUST_EFFECT = 5, /* effect spawned where the object lands */
    LANDING_SHAKE_FRAMES_battleObject_stepFallAndLandArc_80DBDBC = 5
};

/* Operands of a compare (lhs - rhs) that yields the given carry and overflow. */
static void cmp_operands_for_cv_sub_80DBDBC(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry && !overflow) {
        *lhs = 0;
        *rhs = 0;
    } /* 0 - 0 */
    else if (!carry && !overflow) {
        *lhs = 0;
        *rhs = 1;
    } /* borrow, no overflow */
    else if (carry && overflow) {
        *lhs = SIGN_BIT_battleObject_stepFallAndLandArc_80DBDBC;
        *rhs = 1;
    } /* no borrow, overflow */
    else {
        *lhs = 0;
        *rhs = SIGN_BIT_battleObject_stepFallAndLandArc_80DBDBC;
    } /* borrow, overflow */
}

/* One frame of a falling object: move it, apply gravity, and when it reaches the
 * ground switch to action 4, spawn a dust effect and the element region, maybe
 * crack the panel and maybe shake the camera. */
FallStepResult falling_object_step(BattleObject *obj, u32 kept_first, u32 kept_second) {
    FallStepResult res = {kept_first, kept_second};

    obj->XCoord = obj->XCoord + obj->XVelocity;

    /* Param2 is the byte offset of the object's gravity: 0 = light, 4 = heavy. */
    u32 weight = obj->Param2;
    u32 z_velocity = obj->ZVelocity + byte_80DBE44[weight / sizeof(u32)];
    obj->ZVelocity = z_velocity;

    u32 old_z = obj->ZCoord;
    u32 z = old_z - z_velocity;

    if ((s32)z >= 0) {
        /* Still in the air. */
        obj->ZCoord = z;
        res.flag_lhs = old_z;
        res.flag_rhs = z_velocity;
        return res;
    }

    /* Landed. */
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;

    call_object_getCoordinatesForPanels_result_sub_80DBDBC pos =
        call_object_getCoordinatesForPanels_sub_80DBDBC(obj->PanelX, obj->PanelY);
    call_AddRandomVarianceToTwoCoords_result_sub_80DBDBC dust =
        call_AddRandomVarianceToTwoCoords_sub_80DBDBC(DUST_JITTER_MASK, pos.x, 0);
    call_spawn_t1_0x0_EffectObject_sub_80DBDBC(dust.x, pos.y, dust.y, LANDING_DUST_EFFECT);

    spawn_object_element_region(obj->PanelX, obj->PanelY, obj);

    PanelLookup_object_getPanelParameters panel = find_panel_parameters(obj->PanelX, obj->PanelY);
    u32 panel_params = panel.flags;

    bool crack;
    bool carry = true, overflow = false; /* as left by comparing the weight with zero */
    if (obj->Param2 != 0) {
        crack = true; /* heavy objects always crack */
    } else if (panel_params & PANEL_FLAG_NO_CRACK) {
        crack = false;
    } else {
        call_GetPositiveSignedRNG_result_sub_80DBDBC rng = call_GetPositiveSignedRNG_sub_80DBDBC();
        carry = rng.c;
        overflow = rng.v;
        crack = (rng.value & 1) == 0; /* 50% chance */
    }

    if (crack) {
        crack_panel_object_crackPanel(obj->PanelX, obj->PanelY);
    }

    if (panel_params & PANEL_FLAG_SHAKE) {
        call_camera_initShakeEffect_80302a8_sub_80DBDBC(1,
                                                        LANDING_SHAKE_FRAMES_battleObject_stepFallAndLandArc_80DBDBC);
    }

    obj->ZCoord = 0;
    cmp_operands_for_cv_sub_80DBDBC(carry, overflow, &res.flag_lhs, &res.flag_rhs);
    return res;
}

Next battleObject_stepFallAndLandArc_80DBDBC(void) {
    u32 object = R5, saved_r7 = R7; /* the spawns can leave these changed */
    FallStepResult res = falling_object_step(G(BattleObject, object), R4, R6);
    R4 = res.r4, R6 = res.r6; /* values the original saves and restores */
    R5 = object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickReturnArcThenDestroy_80DBE4C ── */

/* Wait seven frames, following the return arc during the last four. */
ShortLivedObjectResult update_short_lived_object(BattleObject *obj, u32 previousZPosition) {
    ShortLivedObjectResult result;

    result.zPosition = previousZPosition;

    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = 1;
        obj->Timer = BATTLE_OBJECT_TIMER_LUNGE_PAUSE;
        result.timerOrState = BATTLE_OBJECT_TIMER_LUNGE_PAUSE;
        result.flagTimer = 1;
        return result;
    }

    if (obj->Timer <= BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN) {
        obj->XCoord -= obj->XVelocity;
        result.zPosition = obj->ZCoord + obj->ZVelocity;
        obj->ZCoord = result.zPosition;
    }

    result.flagTimer = obj->Timer;
    result.timerOrState = result.flagTimer - 1;
    obj->Timer = result.timerOrState;

    /* Enter the destroy state when the return arc ends. */
    if (result.timerOrState == 0) {
        result.timerOrState = CUR_STATE_DESTROY;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return result;
}

Next battleObject_tickReturnArcThenDestroy_80DBE4C(void) {
    ShortLivedObjectResult result = update_short_lived_object(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectB4AtPanel ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_CHILD_SPAWN_INDEX = 0xB4 /* type-3 battle object that this function creates */
};

/* Spawn type-3 battle object 0xB4 on a panel, linked to the object that created it.
 * The new object takes the parent's alliance and facing. */
SpawnB4Result spawn_object_b4_at_panel(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                       u32 damage) {
    SpawnB4Result result;
    /* panelY and element go to the spawner in its x and y arguments */
    SpawnedBattleObject spawned = spawn_type3(PANEL_CHILD_SPAWN_INDEX, panelY, element, z, params);
    BattleObject *object = spawned.object;

    result.object = (ObjectHeader *)object;
    result.parent = (uintptr_t)parent;

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->RelatedObject1Ptr = parent;
    }
    return result;
}

/* battle_spawnObjectB4AtPanel(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 * r5 = parent object, r6 = damage) -> r0 = new object or 0 */
Next battle_spawnObjectB4AtPanel(void) {
    SpawnB4Result result = spawn_object_b4_at_panel(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R0 = (u32)(uintptr_t)result.object;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_setObjectFlag10Param24 ── */
SpawnB4Result spawn_object_b4_at_panel(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                       u32 damage);

enum {
    SPAWNED_OBJECT_FLAG_battle_setObjectFlag10Param24 = 0x10, /* header flag set on the new object */
    SPAWNED_OBJECT_PARAM2 = 4                                 /* Param2 given to the new object */
};

/* Spawn a B4 object at a panel, then set header flag 0x10 and Param2 = 4 on it.
 * The arguments are passed straight through to the spawner. */
SpawnFlag10Result_battle_setObjectFlag10Param24 spawn_b4_with_flag10(u32 panelX, u32 panelY, u32 element, u32 z,
                                                                     u32 params, BattleObject *parent, u32 damage) {
    SpawnB4Result spawned = spawn_object_b4_at_panel(panelX, panelY, element, z, params, parent, damage);
    SpawnFlag10Result_battle_setObjectFlag10Param24 result;

    /* If nothing was spawned, the panel Y and element are handed back */
    result.out_first = panelY;
    result.out_second = element;

    if (spawned.object != NULL) {
        BattleObject *object = (BattleObject *)spawned.object;

        spawned.object->Flags |= SPAWNED_OBJECT_FLAG_battle_setObjectFlag10Param24;
        object->Param2 = SPAWNED_OBJECT_PARAM2;

        /* The caller receives the Param2 value and the flag bits as its two results */
        result.out_first = SPAWNED_OBJECT_PARAM2;
        result.out_second = SPAWNED_OBJECT_FLAG_battle_setObjectFlag10Param24;
    }
    return result;
}

Next battle_setObjectFlag10Param24(void) {
    u32 parent = R5;
    spawn_b4_with_flag10(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectElementRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    ObjectHeader *region;
    BattleObject *template_obj;
} call_object_spawnCollisionRegion_result_battle_spawnObjectElementRegion;

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_spawnObjectElementRegion
call_object_spawnCollisionRegion_battle_spawnObjectElementRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                 BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_spawnObjectElementRegion){(ObjectHeader *)region.object,
                                                                                     region.template_object};
}

#define ELEMENT_REGION_PARAMS 0x15050001 /* Fixed collision settings. */
#define ELEMENT_REGION_COLORS 3          /* Packed region color bytes. */

/* Spawn a collision region with the parent object's element and height. */
void spawn_object_element_region(u32 panel_x, u32 panel_y, BattleObject *object) {
    u32 counter_disabler = object->DamageAndStaminaDamageCounterDisabler;
    u32 element = object->Element;
    u32 height = object->ZCoord;

    call_object_spawnCollisionRegion_result_battle_spawnObjectElementRegion spawned =
        call_object_spawnCollisionRegion_battle_spawnObjectElementRegion(
            panel_x, panel_y, element, height, ELEMENT_REGION_PARAMS, object, counter_disabler, ELEMENT_REGION_COLORS);

    /* Let the region update during time stop if its parent does. */
    if (spawned.region != NULL) {
        u32 inherited = spawned.template_obj->Flags & OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        spawned.region->Flags |= inherited;
    }
}

/* battle_spawnObjectElementRegion(r0 = panel x, r1 = panel y, r5 = battle object) */
Next battle_spawnObjectElementRegion(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    spawn_object_element_region(R0, R1, G(BattleObject, object));
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── t3_0xb5_80DBEE6 ── */
/* the handlers of off_80DBEF8 (typed functions, called directly) */
void init_lobbed_object(BattleObject *obj);
void run_object_frame(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Per-frame entry of this battle object: run the handler for its current state
 * (battleObject_initLaunchToTargetPanel_80DBF04, object_runFrame or object_genericDestroy).
 * CurState is a byte offset into the handler table (0, 4, 8). */
static void run_object_state_t3_0xb5_80DBEE6(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_lobbed_object(object);
        break;
    case CUR_STATE_UPDATE:
        run_object_frame(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b580) */
        break;
    }
}

/* t3_0xb5_80DBEE6(r5 = battle object); output registers and flags are whatever the handler leaves */
Next t3_0xb5_80DBEE6(void) {
    u32 saved_r5 = R5;
    run_object_state_t3_0xb5_80DBEE6(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_initLaunchToTargetPanel_80DBF04 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
void set_hit_effect_from_element(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SPRITE_LOAD_FLAGS_sub_80DBF04 = 0x80,
    SPRITE_CATEGORY_sub_80DBF04 = 0xC,
    START_HEIGHT = 0x140000, /* 20 pixels, 16.16 fixed point */
    TRAVEL_PANELS = 3,
    TRAVEL_FRAMES = 0x10,
    COLLISION_REGION = 3,
    LAUNCH_SOUND_sub_80DBF04 = 0xC4,
};

/* Init state of a projectile object: set up its sprite, start it in the air next to
 * its panel, aim it at the panel three columns ahead (landing in 16 frames) and
 * create its collision data. */
void init_lobbed_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    Rec_byte_80DBEE0 *params;
    u8 anim;
    u32 direction, target_panel_x, target_x;

    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    /* Per-variant data: sprite id, animation, then two collision setup bytes. */
    params = &byte_80DBEE0[obj->Param1];
    obj->LaunchParams = params;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_sub_80DBF04, SPRITE_CATEGORY_sub_80DBF04, params->unk_00, header);
    anim = params->unk_01;
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_no_shadow(header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* Start above and half a step ahead of the current panel. */
    set_coordinates_from_panels(obj);
    direction = front_direction_of(obj).facing_multiplier;
    obj->ZCoord = obj->ZCoord - START_HEIGHT;
    obj->XCoord = obj->XCoord + START_HEIGHT * direction;

    /* Velocities that reach the target panel and the ground in time. */
    target_panel_x = direction * TRAVEL_PANELS + obj->PanelX;
    target_x = panel_to_screen_coords(target_panel_x, obj->PanelY).x;
    obj->XVelocity = bios_divide(target_x - obj->XCoord, TRAVEL_FRAMES).quotient;
    obj->ZVelocity = bios_divide(0 - obj->ZCoord, TRAVEL_FRAMES).quotient;
    obj->Timer = 1;

    CollisionAlloc collision = create_collision_data(obj);
    if (collision.data == NULL) {
        /* No collision slot left: delete the object. The original's early return here
         * is unbalanced (it would jump to the saved value); this returns normally. */
        release_battle_object_memory(obj);
        return;
    }

    params = obj->LaunchParams;
    u32 frozen_self_flags = params->unk_03;
    setup_collision_data_reporting_frozen_flags(collision.data, obj, obj, params->unk_02, params->unk_03,
                                                COLLISION_REGION, &frozen_self_flags);
    set_hit_effect_from_element(obj);
    clear_collision_region_object_clearCollisionRegion(obj);
    present_collision_data(obj);
    /* The sound id selects the launch sound; no extra sound parameter. */
    play_sound_effect(LAUNCH_SOUND_sub_80DBF04, 0);

    obj->CurState = CUR_STATE_UPDATE;
}

/* battleObject_initLaunchToTargetPanel_80DBF04(r5 = battle object) */
Next battleObject_initLaunchToTargetPanel_80DBF04(void) {
    u32 saved_r4 = R4, saved_r7 = R7, return_address = LR;
    init_lobbed_object(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── object_runFrame ── */
/* the handlers of off_80DBFF4 (typed functions, called directly) */
u32 wait_then_set_action4(BattleObject *obj);
u32 falling_object_update(BattleObject *obj);
void begin_object_destroy(BattleObject *object);
/* the other game functions it calls */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
u32 present_collision_data(BattleObject *battle_object);

/* Selectors of off_80DBFF4 (CurAction is a byte offset into the table). */
enum {
    RUN_BATTLE_WAIT_THEN_SET_ACTION4 = 0,
    RUN_BATTLE_OBJECT_FALLING_LAND_UPDATE = 4,
    RUN_OBJECT_BEGIN_DESTROY = 8,
};

/* One frame of a battle object: clear last frame's collision, spawn any hit effect,
 * run the current action, then update the sprite and re-present the collision data. */
void run_object_frame(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    switch (object->CurAction) {
    case RUN_BATTLE_WAIT_THEN_SET_ACTION4:
        wait_then_set_action4(object);
        break;
    case RUN_BATTLE_OBJECT_FALLING_LAND_UPDATE:
        falling_object_update(object);
        break;
    case RUN_OBJECT_BEGIN_DESTROY:
        begin_object_destroy(object);
        break;
    default: /* out of domain: not an entry of the table */
        break;
    }

    /* the palette record, frame data and carry/overflow only pass through the sprite update, and nothing here uses them */
    update_object_sprite_frame(object, 0, 0, 0);
    present_collision_data(object);
}

Next object_runFrame(void) {
    u32 saved_r5 = R5;
    run_object_frame(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_waitThenSetAction4 ── */
/* Count down the battle object's timer. When it expires, restart it at 16 frames
 * and move on to action 4, starting from its first phase.
 * Returns the timer value from before this tick. */
u32 wait_then_set_action4(BattleObject *obj) {
    u32 timer = obj->Timer;
    u32 remaining = timer - 1;

    obj->Timer = remaining;
    if (remaining == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_SIXTEEN_FRAME_WAIT;
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        /* clears both CurPhase and PhaseInitialized */
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return timer;
}

Next battle_waitThenSetAction4(void) {
    u32 timer = wait_then_set_action4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectFallingLandUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_objectFallingLandUpdate(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_objectFallingLandUpdate(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_objectFallingLandUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_battle_objectFallingLandUpdate(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
/* generated wrapper: object_crackPanel calls its typed function crack_panel_object_crackPanel directly (C values, no guest registers) */
static inline void call_object_crackPanel_battle_objectFallingLandUpdate(u32 x, u32 y) {
    crack_panel_object_crackPanel(x, y);
}

PanelBreakResult break_panel_object_breakPanel(u32 arg0, u32 arg1);
/* generated wrapper: object_breakPanel calls its typed function break_panel_object_breakPanel directly (C values, no guest registers) */
static inline void call_object_breakPanel_battle_objectFallingLandUpdate(u32 arg0, u32 arg1) {
    break_panel_object_breakPanel(arg0, arg1);
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_objectFallingLandUpdate(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline u32 call_object_updateCollisionPanels_battle_objectFallingLandUpdate(BattleObject *object) {
    return update_collision_panels_object_updateCollisionPanels(object).delta_y;
}

/* Panel flags: a panel with any of these gets the landing effects, any other is just broken */
#define LANDING_IMPACT_PANEL_MASK                              0x0F800010
#define LANDING_IMPACT_EFFECT                                  5
#define LANDING_SHAKE_MAGNITUDE_battle_objectFallingLandUpdate 1
#define LANDING_SHAKE_FRAMES_battle_objectFallingLandUpdate    0xF
#define OBJECT_FLAG_FALLING                                    0x02
#define ACTION_LANDED                                          8

/* Move the object along its fall and refresh the panels it collides with. */
static u32 falling_object_move(BattleObject *obj) {
    obj->XCoord += obj->XVelocity;
    obj->ZCoord += obj->ZVelocity;
    call_object_setPanelsFromCoordinates_battle_objectFallingLandUpdate(obj);
    return call_object_updateCollisionPanels_battle_objectFallingLandUpdate(obj);
}

static void falling_object_break_panel(BattleObject *obj) {
    call_object_breakPanel_battle_objectFallingLandUpdate(obj->PanelX, obj->PanelY);
}

/* Play the impact effects and damage the panel the object landed on. */
static void falling_object_impact(BattleObject *obj) {
    u32 panelParams = call_object_getPanelParameters_battle_objectFallingLandUpdate(obj->PanelX, obj->PanelY);
    if (!(panelParams & LANDING_IMPACT_PANEL_MASK)) {
        falling_object_break_panel(obj);
        return;
    }

    spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, LANDING_IMPACT_EFFECT);
    /* the sound's second argument is the Y coordinate left over from spawning the effect */
    call_PlaySoundEffect_battle_objectFallingLandUpdate(SOUND_HIT_BOMB_1, obj->YCoord);

    Rec_falling_object_impact_vars *vars = obj->FallingImpactParams;
    if (vars->unk_04 != 0) { /* shake the camera on impact */
        call_camera_initShakeEffect_80302a8_battle_objectFallingLandUpdate(
            LANDING_SHAKE_MAGNITUDE_battle_objectFallingLandUpdate,
            LANDING_SHAKE_FRAMES_battle_objectFallingLandUpdate);
    }

    /* panel effect: 0 leaves the panel alone, 1 cracks it, anything else breaks it */
    u32 panelEffect = vars->unk_05;
    if (panelEffect == 1) {
        call_object_crackPanel_battle_objectFallingLandUpdate(obj->PanelX, obj->PanelY);
    } else if (panelEffect != 0) {
        falling_object_break_panel(obj);
    }
}

/* Count down the fall; keep moving until the timer expires, then land on the target panel. */
u32 falling_object_update(BattleObject *obj) {
    if (--obj->Timer != 0) {
        return falling_object_move(obj);
    }

    /* Snap onto the panel at ground level */
    call_object_setCoordinatesFromPanels_battle_objectFallingLandUpdate(obj);
    obj->ZCoord = 0;
    falling_object_impact(obj);

    CollisionData *collisionData = obj->CollisionDataPtr;
    collisionData->Region = 1;
    obj->CurAction = ACTION_LANDED;
    obj->CurPhaseAndPhaseInitialized = 0;
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;

    return OBJECT_FLAG_FALLING;
}

/* battle_objectFallingLandUpdate(r5 = battle object) */
Next battle_objectFallingLandUpdate(void) {
    u32 object = R5;
    u32 result = falling_object_update(G(BattleObject, R5));
    R1 = result;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_beginDestroy ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Object header flag bit 1: the object is drawn. */

/* Start destroying a battle object: hide it, drop its collision region and switch it to the destroy
 * state (action, phase and phase-initialized all reset). */
void begin_object_destroy(BattleObject *object) {
    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    clear_collision_region_object_clearCollisionRegion(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next object_beginDestroy(void) {
    begin_object_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3ChildAtPanel_80DC0C0 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_INDEX_battleObject_spawnType3ChildAtPanel_80DC0C0 = 0xB5, /* type 3 object spawned here */
};

/* Spawn a type 3 child object for `parent` at the given panel, with the given element
 * and damage. The child inherits the parent's alliance. Does nothing further if no
 * object slot was available. */
void spawn_child_object_sub_80DC0C0(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    const BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(CHILD_OBJECT_INDEX_battleObject_spawnType3ChildAtPanel_80DC0C0, panelY,
                                              element, spawnZ, spawnParams);

    if (spawned.object != NULL) {
        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->Alliance = parent->Alliance;
        child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
}

/* battleObject_spawnType3ChildAtPanel_80DC0C0(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawn arguments,
 *             r5 = parent object, r6 = damage) */
Next battleObject_spawnType3ChildAtPanel_80DC0C0(void) {
    u32 parent = R5;
    spawn_child_object_sub_80DC0C0(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t3_0xb6_80DC0E8 ── */
/* the handlers of off_80DC0FC (typed functions, called directly) */
void init_object_in_front_of_owner(BattleObject *object);
void update_object_by_action_battle_updateObjectByAction(BattleObject *object, u32 soundParam);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* Run this battle object's handler for its current state:
 * init in front of owner, update by action, or generic destroy.
 * CurState is a byte offset into the table of handler pointers. */
static void run_object_state_t3_0xb6_80DC0E8(BattleObject *object, u32 soundParam) {
    u32 state = object->CurState;

    /* The handler's registers and flags are this function's results. */
    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_object_in_front_of_owner(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_by_action_battle_updateObjectByAction(object, soundParam);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7828b580) */
        break;
    }
}

/* t3_0xb6_80DC0E8(r5 = battle object) */
Next t3_0xb6_80DC0E8(void) {
    run_object_state_t3_0xb6_80DC0E8(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_initObjectInFrontOfOwner ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
void update_object_by_action_battle_updateObjectByAction(BattleObject *object, u32 soundParam);

/* Set up a freshly spawned object's sprite, place it just ahead of its owner's panel
 * and run its first update. */
void init_object_in_front_of_owner(BattleObject *object) {
    enum {
        OBJECT_SPRITE_LOAD_FLAGS_battle_initObjectInFrontOfOwner = 0x80,
        OBJECT_SPRITE_CATEGORY_battle_initObjectInFrontOfOwner = 0xC,
        OBJECT_SPRITE_INDEX_battle_initObjectInFrontOfOwner = 0x64,
        INITIAL_ANIMATION_battle_initObjectInFrontOfOwner = 4,
        FRONT_DISTANCE = 40 /* pixels */
    };
    ObjectHeader *header = (ObjectHeader *)object;

    object->Flags |= OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battle_initObjectInFrontOfOwner,
                                   OBJECT_SPRITE_CATEGORY_battle_initObjectInFrontOfOwner,
                                   OBJECT_SPRITE_INDEX_battle_initObjectInFrontOfOwner, header);
    object->CurAnim = INITIAL_ANIMATION_battle_initObjectInFrontOfOwner;
    object->CurAnimCopy = INITIAL_ANIMATION_battle_initObjectInFrontOfOwner;
    set_sprite_animation_sprite_setAnimation(header, INITIAL_ANIMATION_battle_initObjectInFrontOfOwner);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    sprite_update_frame(header);
    set_sprite_no_shadow(header);

    u32 flip = read_object_flip(object).flipped;
    SpriteFlipResult spriteFlip = set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    /* Place the object 40 pixels ahead of its owner's panel. */
    set_coordinates_from_panels(object);
    u32 direction = front_direction_of(object).facing_multiplier;
    object->XCoord += (FRONT_DISTANCE * direction) << 16;
    object->ZCoord = 0;

    /* Start the object's action immediately. The sprite's flip bits are what is passed
     * on as the update's sound argument. */
    object->ExtraWord60 = 0;
    object->CurState = CUR_STATE_UPDATE;
    update_object_by_action_battle_updateObjectByAction(object, spriteFlip.flip);
}

Next battle_initObjectInFrontOfOwner(void) {
    u32 savedR7 = R7;
    init_object_in_front_of_owner(G(BattleObject, R5));
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_updateObjectByAction ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void wait_3_frames_then_end_phase(BattleObject *obj, u32 *timerBeforeTick);
void update_dimming_collision_object(BattleObject *self, u32 sound_param);

/* CurAction of this object is a byte offset into its two-entry handler table. */
enum { ACTION_WAIT_THEN_END_PHASE = 0, ACTION_UPDATE_DIMMING_REGION = 4 };

/* Run one frame of a battle object: its current action, then its sprite.
 * The sound parameter is only used by the dimming region action. */
void update_object_by_action_battle_updateObjectByAction(BattleObject *object, u32 soundParam) {
    u32 timerBeforeTick;

    switch (object->CurAction) {
    case ACTION_WAIT_THEN_END_PHASE:
        wait_3_frames_then_end_phase(object, &timerBeforeTick);
        break;
    case ACTION_UPDATE_DIMMING_REGION:
        update_dimming_collision_object(object, soundParam);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* battle_updateObjectByAction(r5 = battle object, r2 = sound parameter of the dimming region action) */
Next battle_updateObjectByAction(void) {
    update_object_by_action_battle_updateObjectByAction(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectWait3FramesThenEndPhase ── */
#define WAIT_FRAMES      3
#define ACTION_PHASE_END 4 /* action 4: the phase-end action the object switches to */

/* Wait 3 frames, then end the current phase by switching the object to action 4. *timerBeforeTick
 * receives the timer value before this frame's countdown (the flags come from that subtraction). */
void wait_3_frames_then_end_phase(BattleObject *obj, u32 *timerBeforeTick) {
    u32 timer;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = WAIT_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    timer = obj->Timer;
    *timerBeforeTick = timer;
    timer--;
    obj->Timer = timer;
    if ((s32)timer > 0) {
        return;
    }

    /* time is up: switch to the phase-end action and reset the phase state */
    obj->CurAction = ACTION_PHASE_END;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next battle_objectWait3FramesThenEndPhase(void) {
    u32 timerBeforeTick;

    wait_3_frames_then_end_phase(G(BattleObject, R5), &timerBeforeTick);
    RETURN_TO_CALLER();
}

/* ── battle_updateDimmingRegionThreeAhead_80DC1A2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80DC1A2(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline u32 call_object_spawnDimmingCollisionRegion_sub_80DC1A2(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2,
                                                                      u32 spawn_arg3, u32 spawn_arg4,
                                                                      BattleObject *spawn_arg5, u32 spawn_arg6,
                                                                      u32 spawn_arg7) {
    return spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                                spawn_arg7)
        .aux2;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80DC1A2(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    REGION_PANELS_AHEAD = 3, /* columns between the object and its region */
    SOUND_INTERVAL_FRAMES = 8,
    DIMMING_REGION_SOUND = 0x111,
    INITIAL_REGION_PARAMS = 0x1705FF01, /* fifth spawn argument, first frame */
    INITIAL_REGION_DAMAGE = 0x2000,
    INITIAL_REGION_SPAWN_ARG7 = 0,
    FRAME_REGION_PARAMS = 0x3005FF01, /* fifth spawn argument, every frame */
    FRAME_REGION_SPAWN_ARG7 = 3
};

/* Column of the panel three panels in front of the object. */
static u32 panel_x_three_ahead(BattleObject *self) {
    u32 direction = call_object_getFrontDirection_sub_80DC1A2(self);
    return direction * REGION_PANELS_AHEAD + self->PanelX;
}

/* Update of a dimming attack object: keeps a collision region three panels ahead
 * for 100 frames, playing a sound every 8 frames, then destroys itself.
 * `sound_param` is only handed on to PlaySoundEffect. */
void update_dimming_collision_object(BattleObject *self, u32 sound_param) {
    /* First frame: start the timer and spawn the initial region. */
    if (self->PhaseInitialized == 0) {
        self->Timer = BATTLE_OBJECT_TIMER_HUNDRED_FRAME_WAIT;
        self->Timer2 = 0;

        u32 x = panel_x_three_ahead(self);
        u32 y = self->PanelY;
        /* The spawn's result replaces the sound parameter on this frame. */
        sound_param = call_object_spawnDimmingCollisionRegion_sub_80DC1A2(
            x, y, 0, 0, INITIAL_REGION_PARAMS, self, INITIAL_REGION_DAMAGE, INITIAL_REGION_SPAWN_ARG7);

        self->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* The sound counter cycles through the interval; the sound plays on 0. */
    if (self->ExtraWord60 == 0) {
        call_PlaySoundEffect_sub_80DC1A2(DIMMING_REGION_SOUND, sound_param);
    }

    if ((s32)++self->ExtraWord60 >= SOUND_INTERVAL_FRAMES) {
        self->ExtraWord60 = 0;
    }

    /* Spawn this frame's damaging region. */
    u32 x = panel_x_three_ahead(self);
    u32 y = self->PanelY;
    u32 damage = self->DamageAndStaminaDamageCounterDisabler;
    call_object_spawnDimmingCollisionRegion_sub_80DC1A2(x, y, 0, 0, FRAME_REGION_PARAMS, self, damage,
                                                        FRAME_REGION_SPAWN_ARG7);

    /* Count down and destroy the object when time is up. */
    s32 timeLeft = self->Timer - 1;
    self->Timer = timeLeft;
    if (timeLeft <= 0) {
        self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

Next battle_updateDimmingRegionThreeAhead_80DC1A2(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    update_dimming_collision_object(G(BattleObject, R5), R2);
    R4 = savedR4, R6 = savedR6, R7 = savedR7; /* the region spawns overwrite these */
    RETURN_TO_CALLER();
}

/* ── spawnType3_0xb6_80DC22C ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { SPAWN_TYPE3_ID_0xB6 = 0xB6 };

/* Spawn type-3 object 0xB6 on a panel, with the given element and damage word,
 * on the same side and facing as the parent object. Does nothing more if no
 * object slot is free. */
u32 spawn_object_0xb6(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *parent, u32 damage) {
    BattleObject *object = spawn_type3(SPAWN_TYPE3_ID_0xB6, panel_y, element, z, params).object;
    u32 result = panel_x;

    if (object == NULL) {
        return result;
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    result = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = result;
    return result;
}

Next spawnType3_0xb6_80DC22C(void) {
    u32 parent = R5;
    spawn_object_0xb6(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t3_0xb7_80DC260 ── */
void set_four_panel_offset_position(BattleObject *obj);
void step_collision_object(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Run the battle object's handler for its current state:
 * set up the four-panel offset position, step collision, or destroy. */
static void run_object_state_t3_0xb7_80DC260(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE: /* set up the four-panel offset position */
        set_four_panel_offset_position(object);
        break;
    case CUR_STATE_UPDATE:
        step_collision_object(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* t3_0xb7_80DC260(r5 = battle object); results are those of the state handler */
Next t3_0xb7_80DC260(void) {
    u32 entry_r4 = R4, entry_r6 = R6;
    run_object_state_t3_0xb7_80DC260(G(BattleObject, R5));
    R4 = entry_r4, R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battle_setFourPanelOffsetPosition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_setFourPanelOffsetPosition(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_setFourPanelOffsetPosition(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battle_setFourPanelOffsetPosition(BattleObject *object) {
    return create_collision_data(object).data;
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_battle_setFourPanelOffsetPosition(CollisionData *r0, u32 table_self,
                                                                                   u32 table_target, u32 hit_modifier,
                                                                                   BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_battle_setFourPanelOffsetPosition(u32 hit_effect,
                                                                                       BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Collision parameters passed to object_setupCollisionData */
enum {
    AHEAD_OFFSET_X = 4, /* distance in front of the related object, in X16 units */
    FOUR_PANEL_COLLISION_ARG1 = 0x58,
    FOUR_PANEL_COLLISION_ARG2 = 0x49,
    FOUR_PANEL_COLLISION_ARG3 = 0,
    FOUR_PANEL_HIT_EFFECT = 0xFF,
};

/* Place the object just in front of its related object, then present its
 * collision. If no collision data can be allocated, clear the first word of
 * its extra vars and free the object. */
void set_four_panel_offset_position(BattleObject *obj) {
    /* Copy the related object's position, offset on X towards the front */
    u32 x_offset = call_object_getFrontDirection_battle_setFourPanelOffsetPosition(obj) * AHEAD_OFFSET_X;
    BattleObject *related = obj->RelatedObject1Ptr;
    obj->X16 = x_offset + related->X16;
    obj->Y16 = related->Y16;
    obj->Z16 = related->Z16;
    call_object_setPanelsFromCoordinates_battle_setFourPanelOffsetPosition(obj);

    obj->DamageAndStaminaDamageCounterDisabler = 0;
    obj->Param1 = 0;

    CollisionData *collision = call_object_createCollisionData_battle_setFourPanelOffsetPosition(obj);
    if (collision != 0) {
        call_object_setupCollisionData_battle_setFourPanelOffsetPosition(
            collision, FOUR_PANEL_COLLISION_ARG1, FOUR_PANEL_COLLISION_ARG2, FOUR_PANEL_COLLISION_ARG3, obj);
        call_object_setCollisionHitEffect_battle_setFourPanelOffsetPosition(FOUR_PANEL_HIT_EFFECT, obj);
        present_collision_data(obj);

        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    } else {
        u32 *extra_vars = obj->ExtraWords60;
        *extra_vars = 0;
        release_battle_object_memory(obj);
    }
}

/* battle_setFourPanelOffsetPosition(r5 = battle object) */
Next battle_setFourPanelOffsetPosition(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    set_four_panel_offset_position(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_objectStepCollision ── */
BattleOverResult check_battle_over(void);
u32 step_in_front_hitbox(BattleObject *object);

/* Per-frame step of a hitbox object: refresh its collision data and keep it in front of its owner, or destroy it once
 * the battle is over, and clear the owner's link to it. */
void step_collision_object(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);
    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        *object->ExtraWords60 = 0;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    if (object->CurAction == 0) { /* the only action in the table */
        step_in_front_hitbox(object);
    }
    present_collision_data(object);
}

/* battle_objectStepCollision(r5 = hitbox object) */
Next battle_objectStepCollision(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    step_collision_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepInFrontHitbox ── */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
PanelQuery query_panel(u32 panelX, u32 panelY);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SetCollisionFlagResult set_collision_flag_8000(BattleObject *object, u32 collisionData, u32 flags2);
u32 set_related_object2_from_collisions(BattleObject *object, BattleObject **list);

enum {
    HITBOX_FRONT_OFFSET = 0x14, /* how far in front of its parent the hitbox is, in pixels */
    HITBOX_PANEL_FLAG = 0x10,   /* a panel must have this flag for the hitbox to stay */
    HITBOX_HIT_LIST_SIZE = 4
};

/* Keep a hitbox just in front of the object that spawned it. Param1 is 1 on a frame where it hit something, else 0. On
 * an unusable panel the hitbox is destroyed, and the word that its extra variable points at is cleared. Returns what
 * the last call leaves. */
u32 step_in_front_hitbox(BattleObject *object) {
    object->Param1 = 0;
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        BattleObject *hits[HITBOX_HIT_LIST_SIZE];
        bool has_target = set_related_object2_from_collisions(object, hits) != 0;
        if (has_target) {
            set_collision_flag_8000(object->RelatedObject2Ptr, 0, 0);
        }
        clear_collision_region_object_clearCollisionRegion(object);
        object->Param1 = has_target;
    }
    u32 old_column = object->PanelX;
    object->X16 = front_direction_of(object).facing_multiplier * HITBOX_FRONT_OFFSET + object->RelatedObject1Ptr->X16;
    set_panels_from_object(object);
    update_collision_panels_object_updateCollisionPanels(object);
    /* a new column: the hitbox can hit again */
    if (object->PanelX != old_column) {
        set_collision_region_object_setCollisionRegion(object, 1);
    }
    if ((query_panel(object->PanelX, object->PanelY).lookup.flags & HITBOX_PANEL_FLAG) != 0) {
        call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(object);
        if (panel.resultX != 0) {
            return panel.resultY;
        }
    }
    clear_collision_region_object_clearCollisionRegion(object);
    *object->ExtraWords60 = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

/* battle_stepInFrontHitbox(r5 = hitbox object) -> r1 */
Next battle_stepInFrontHitbox(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R1 = step_in_front_hitbox(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedCompanion ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define COMPANION_OBJECT_ID 0xB7

/* Spawn the companion object (type 3, index 0xB7) linked to `owner`.
 * The companion takes the owner's alliance and facing, and its address is written
 * to the owner's link slot. Returns the companion, or NULL if none could be spawned. */
BattleObject *spawn_linked_companion(BattleObject *owner, u32 x, u32 y, u32 z, u32 params, BattleObject **link_slot) {
    SpawnedBattleObject spawned = spawn_type3(COMPANION_OBJECT_ID, x, y, z, params);
    BattleObject *companion;

    if (spawned.object == NULL) {
        return NULL;
    }
    companion = spawned.object;

    /* cross-link the two: the companion remembers its owner and the slot that points back at it */
    companion->RelatedObject1Ptr = owner;
    companion->ExtraWord60 = (uintptr_t)link_slot;
    *link_slot = companion;

    companion->Alliance = owner->Alliance;
    companion->DirectionFlip = owner->DirectionFlip;
    companion->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return companion;
}

/* battle_spawnLinkedCompanion(r1-r4 = spawn arguments, r5 = owner, r7 = link slot) -> r0 = companion.
 * r5 is restored to the owner after the spawn call replaces it. */
Next battle_spawnLinkedCompanion(void) {
    BattleObject *owner = G(BattleObject, R5);
    R0 = (u32)(uintptr_t)spawn_linked_companion(owner, R1, R2, R3, R4, G(BattleObject *, R7));
    R5 = (u32)(uintptr_t)owner;
    RETURN_TO_CALLER();
}

/* ── battle_setRelatedObject2FromCollisions ── */
u32 get_colliding_objects(BattleObject **dest, s32 destSize, BattleObject *object);
u32 battle_id_is_standard(u32 battle_id);

enum {
    SAVED_REGS_SIZE = 0x0C,         /* size of the original frame's saved registers */
    COLLISION_LIST_CAPACITY = 0x10, /* buffer size in bytes: up to 4 object pointers */
    RELATED_ID_MIN = 0xCD,
    RELATED_ID_MAX = 0xFF
};

/* Fill `list` with the objects colliding with this one, then pick the first
 * whose id is in the related-id range and counts as a "standard" id. If one is
 * found, store it as the object's RelatedObject2 and return 1. Otherwise return 0. */
u32 set_related_object2_from_collisions(BattleObject *object, BattleObject **list) {
    s32 count = get_colliding_objects(list, COLLISION_LIST_CAPACITY, object);

    if (count != 0) {
        s32 i = 0;
        do {
            BattleObject *other = list[i];
            s32 id = other->NameIDAndChip;
            if (id >= RELATED_ID_MIN && id <= RELATED_ID_MAX) {
                if (battle_id_is_standard(id) != 0) {
                    object->RelatedObject2Ptr = other;
                    return 1;
                }
            }
            i++;
        } while (i < count);
    }

    return 0;
}

/* battle_setRelatedObject2FromCollisions(r5 = battle object) -> r0 = 1 if a related object was set */
Next battle_setRelatedObject2FromCollisions(void) {
    /* the collision list lives on the game's stack, below the original's saved registers */
    R0 = set_related_object2_from_collisions(G(BattleObject, R5),
                                             G(BattleObject *, SP - (SAVED_REGS_SIZE + COLLISION_LIST_CAPACITY)));
    RETURN_TO_CALLER();
}
