/*
 * battle/objects/hook_and_sand_worm.c
 * The attack objects of BigHook and FlmHook, and those of SandWrm.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xca_80DE7F4 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_object_80DE818(BattleObject *obj, u32 r6);
void update_colliding_effect(BattleObject *object, u32 flash_extra);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of this launched-attack object: run the handler for its current
 * state (set up, refresh collision and highlight, or destroy), then advance its sprite.
 * The other arguments are values the handlers take over from the caller. */
static void update_type3_object_0xca(BattleObject *object, u32 game_state, u32 flash_extra) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_80DE818(object, game_state);
        break;
    case CUR_STATE_UPDATE:
        update_colliding_effect(object, flash_extra);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* no other state exists */
        break;
    }

    update_object_sprite_object_updateSprite(object);
}

/* t3_0xca_80DE7F4(r5 = battle object) */
Next t3_0xca_80DE7F4(void) {
    u32 object_addr = R5;
    update_type3_object_0xca(G(BattleObject, R5), R6, R7);
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_setupLaunchedAttackState_80DE818 ── */
FrontDirection front_direction_of(BattleObject *obj);
void apply_panel_x_origin_offset(BattleObject *object);
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_colliding_effect(BattleObject *object, u32 flash_extra);

enum {
    TIMER_ROW_BYTES = 4,            /* one row of the timer table per side */
    TIMER2_COLUMN = 2,              /* the Timer2 entries follow the two Timer entries */
    SPRITE_BASE_VARIANT = 0xC45,    /* packed sprite/animation when Param1 is 0 */
    SPRITE_OTHER_VARIANT = 0x10C45, /* packed sprite/animation otherwise */
    LAUNCH_COLLISION = 0x6050300,   /* packed collision setup */
    START_HEIGHT_OFFSET = 0x300000,
    LAUNCH_SOUND_battleObject_setupLaunchedAttackState_80DE818 = 0x158
};

/* Starting X offset for an object facing +1; mirrored by the facing multiplier. */
#define START_X_OFFSET 0xFF880000u

/* Set up a newly launched object: its timers from the per-side table, its starting
 * offsets, sprite and collision, play its sound, switch to the update state and run the
 * first update. The effect value is handed on to that first update. */
static void setup_launched_object(BattleObject *obj) {
    /* Timer table is chosen by Param2, row by side (alliance xor flip), column by Param1. */
    u32 side = obj->Alliance ^ obj->DirectionFlip;
    u8 *table = off_80DE88C[obj->Param2];
    u8 *row = &table[side * TIMER_ROW_BYTES];
    u32 variant = obj->Param1;

    obj->Timer = row[variant] << 8;
    obj->Timer2 = row[variant + TIMER2_COLUMN];

    u32 facing = front_direction_of(obj).facing_multiplier;
    obj->ExtraWord60 = facing * START_X_OFFSET;
    obj->ExtraWord64 = START_HEIGHT_OFFSET;
    apply_panel_x_origin_offset(obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    u32 sprite = obj->Param1 != 0 ? SPRITE_OTHER_VARIANT : SPRITE_BASE_VARIANT;
    battle_object_init_body(sprite, LAUNCH_COLLISION, obj);

    set_sprite_palette(obj->Param2, (ObjectHeader *)obj);
    set_collision_hit_effect(obj, obj->Param3);
    clear_collision_region_object_clearCollisionRegion(obj);

    /* The launch sound has no parameter of its own. */
    play_sound_effect(LAUNCH_SOUND_battleObject_setupLaunchedAttackState_80DE818, 0);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    /* The first update leaves the object and the other output values behind. */
    update_colliding_effect(obj, 0); /* new collision data has no hit, so there is no flash */
}

/* Entry for other code that sets up a launched object: there is no effect value to hand on.
 * The game state is not needed by the setup. */
void init_object_80DE818(BattleObject *obj, u32 game_state) {
    setup_launched_object(obj);
}

Next battleObject_setupLaunchedAttackState_80DE818(void) {
    setup_launched_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_applyPanelXOriginOffset ── */
/* Width of one panel in the object's X coordinate (40 pixels, 16.16 fixed point). */
#define PANEL_WIDTH_X 0x280000

/* Origin column when alliance ^ direction flip is 0; it is one column lower when that is 1. */
#define UNFLIPPED_ORIGIN_COLUMN 4

/* Shift the X position kept in the object's first ExtraVars word by a whole number of
 * panels: the object's panel column measured from an origin column that depends on
 * which way it faces (origin column - (alliance ^ direction flip)). */
void apply_panel_x_origin_offset(BattleObject *object) {
    u32 facing = object->Alliance ^ object->DirectionFlip;
    u32 originColumn = UNFLIPPED_ORIGIN_COLUMN - facing;
    u32 columnsFromOrigin = object->PanelX - originColumn;
    u32 x = object->ExtraWord60;

    object->ExtraWord60 = x + columnsFromOrigin * PANEL_WIDTH_X;
}

/* object_applyPanelXOriginOffset(r5 = battle object) */
Next object_applyPanelXOriginOffset(void) {
    apply_panel_x_origin_offset(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_refreshCollisionAndHighlight_80DE8C0 ── */
CollisionRemoval take_collision_off_panels(CollisionData *collision, u32 entry_table_value);
CollisionEffectOutcome try_spawn_collision_effect(BattleObject *object, u32 *mask_or_list_out, u32 *slot_mask_out,
                                                  u32 *data_or_z_out);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);
void update_timed_effect_object(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 present_collision_data(BattleObject *battle_object);
HighlightRegionLeftovers highlight_collision_region(BattleObject *object);

enum {
    LAUNCHED_FLASH_PARAMS = 0x10A00, /* parameters of the screen flash at a hit */
    LAUNCHED_REGION = 2,             /* collision region on each new panel */
};

/* Per-frame update of a launched attack: it has its collision region only on the frame on which it reaches
 * a new panel. A hit flashes the screen. Its panels are highlighted. */
void update_colliding_effect(BattleObject *object, u32 flash_extra) {
    /* the flash takes what these two leave behind; it has no place of its own */
    u32 left_mask, flash_z;
    u32 flash_y = take_collision_off_panels(object->CollisionDataPtr, 0).mask;
    try_spawn_collision_effect(object, &left_mask, &flash_y, &flash_z);
    clear_collision_region_object_clearCollisionRegion(object);

    u32 hit_flags = object->CollisionDataPtr->FlagsFromCollision;
    if (hit_flags != 0) {
        spawn_with_extra_vars(hit_flags, flash_y, flash_z, LAUNCHED_FLASH_PARAMS, flash_extra);
    }

    u16 panel_before = object->PanelXY;
    if (object->CurAction == 0) { /* the handler table has one entry */
        update_timed_effect_object(object);
    }
    if (object->CurState != CUR_STATE_DESTROY && object->PanelXY != panel_before &&
        panel_on_grid(object->PanelX, object->PanelY).valid != 0) {
        set_collision_region_object_setCollisionRegion(object, LAUNCHED_REGION);
    }
    highlight_collision_region(object);
    present_collision_data(object);
}

/* battleObject_refreshCollisionAndHighlight_80DE8C0(r5 = battle object) */
Next battleObject_refreshCollisionAndHighlight_80DE8C0(void) {
    u32 saved_r7 = R7;
    update_colliding_effect(G(BattleObject, R5), R7);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_updateTimedEffectObject ── */
u32 orbit_around_center(BattleObject *obj);
void spawn_object_illusion_battle_spawnObjectIllusion(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Frames in one illusion-spawn cycle; Param2 selects the slower one. */
enum { ILLUSION_PERIOD_SHORT = 4, ILLUSION_PERIOD_LONG = 6 };

/* Per-frame update of a timed effect object: spawn an illusion once every
 * cycle, destroy the object when its timer says so, and refresh its panels. */
void update_timed_effect_object(BattleObject *obj) {
    if (obj->ExtraWord68 == 1) {
        spawn_object_illusion_battle_spawnObjectIllusion(obj);
    }

    /* advance the illusion cycle counter, wrapping at the period */
    s32 frame = obj->ExtraWord68 + 1;
    s32 period = ILLUSION_PERIOD_SHORT;
    if (obj->Param2 != 0) {
        period = ILLUSION_PERIOD_LONG;
    }
    if (frame >= period) {
        frame = 0;
    }
    obj->ExtraWord68 = frame;

    /* the circular movement step returns zero once the effect is over */
    if (orbit_around_center(obj) == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
}

/* battle_updateTimedEffectObject(r5 = battle object) */
Next battle_updateTimedEffectObject(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    update_timed_effect_object(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAttackObject_80DE960 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);

enum {
    ATTACK_OBJECT_T3_INDEX = 0xCA,
    ATTACK_OBJECT_VARIANT_HEADER_FLAG = 0x10 /* header flag set when Param2 is 1 */
};

/* Spawn the type 3 attack object at the given panel on behalf of the parent object.
 * If its second parameter is 1, set an extra header flag on it.
 * Returns the parent, which the caller keeps whether or not the spawn worked. */
BattleObject *spawn_object_ca(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg, u32 params, BattleObject *parent,
                              u32 damage_counter_disabler) {
    /* the spawn routine takes its position arguments one place earlier than the initializer below */
    SpawnedBattleObject spawned = spawn_type3(ATTACK_OBJECT_T3_INDEX, panel_y, element, spawn_arg, params);

    if (spawned.object == NULL) { /* no free object slot */
        return parent;
    }

    BattleObject *object = spawned.object;

    basic_battle_object_initialize(object, panel_x, panel_y, element, parent, damage_counter_disabler);

    if (object->Param2 == 1) {
        (object)->Flags |= ATTACK_OBJECT_VARIANT_HEADER_FLAG;
    }
    return parent;
}

/* battle_spawnAttackObject_80DE960(r0 = panel x, r1 = panel y, r2 = element, r3 = spawn argument,
 * r4 = params, r5 = parent, r6 = damage counter disabler) -> r5 = parent */
Next battle_spawnAttackObject_80DE960(void) {
    R5 = (u32)(uintptr_t)spawn_object_ca(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battle_effectObjectCircularMoveTick_80DE984 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80DE984(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

#define ORBIT_RADIUS 0xA000u

/* Place the object on a circle around the centre kept in ExtraVars, using the
 * angle in the high byte of Timer. Then turn the angle for the next frame and
 * count Timer2 down. Returns the new Timer2 value (not truncated to 16 bits). */
u32 orbit_around_center(BattleObject *obj) {
    u32 angle_index = obj->Timer >> 8;
    s32 cos_value = math_cosTable[angle_index];
    s32 sin_value = (s16)math_sinTable[angle_index];

    u32 x = ORBIT_RADIUS * cos_value + obj->ExtraWord60;
    u32 y = ORBIT_RADIUS * sin_value + obj->ExtraWord64;
    obj->XCoord = x;
    obj->YCoord = y;

    u32 front = call_object_getFrontDirection_sub_80DE984(obj);

    /* Param2 selects the angular speed; Param1 (0 or 1) selects the turn direction,
     * relative to the direction the object's side faces. The direction is read as a
     * halfword starting at Param1, so it takes in the Param2 byte too, as the game does. */
    u32 angle = obj->Timer;
    u32 speed = off_80DE9DC[obj->Param2];
    u32 turn_sign = (*(u16 *)&obj->Param1 << 1) - 1;
    obj->Timer = angle + speed * turn_sign * front;

    u32 time_left = obj->Timer2 - 1;
    obj->Timer2 = time_left;
    return time_left;
}

/* battle_effectObjectCircularMoveTick_80DE984(r5 = battle object) -> r0 = remaining time; r7 is left as on entry */
Next battle_effectObjectCircularMoveTick_80DE984(void) {
    R0 = orbit_around_center(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectIllusion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);

illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);

typedef struct {
    u32 spawned_object;
} call_spawnIllusionObject_80E33FA_result;
/* generated wrapper: spawnIllusionObject_80E33FA calls its typed function spawn_illusion_object directly */
static inline call_spawnIllusionObject_80E33FA_result call_spawnIllusionObject_80E33FA(u32 x, u32 y, u32 z, u32 params,
                                                                                       BattleObject *parent,
                                                                                       u32 sprite_set,
                                                                                       u32 extra_value) {
    return (call_spawnIllusionObject_80E33FA_result){
        (u32)(uintptr_t)spawn_illusion_object(x, y, z, params, parent, sprite_set, extra_value).object};
}

void set_battle_object_extra_var_10(Rec_set_battle_object_extra_var_10_battle_object *battle_object, u32 value);
/* generated wrapper: battleObject_setExtraVarsWord10_80E3428 calls its typed function set_battle_object_extra_var_10 directly (C values, no guest registers) */
static inline void call_sub_80E3428(u32 battle_object, u32 value) {
    set_battle_object_extra_var_10(G(Rec_set_battle_object_extra_var_10_battle_object, battle_object), value);
}

/* Packed parameters for the illusion object */
enum {
    ILLUSION_BASE_PARAMS = 0x450C,       /* OR-ed with the flip (bits 24+) and animation (bits 16-23) */
    ILLUSION_SPRITE_SET_NORMAL = 0x83E0, /* used when Param2 == 0 */
    ILLUSION_SPRITE_SET_ALT = 0xA1EF,    /* used when Param2 != 0 */
    ILLUSION_EXTRA_VALUE = 0xE           /* second extra var of the illusion */
};

/* Spawn an illusion copy of a battle object at its position, with the same
 * facing and animation. Param2 selects the variant; variant 1 also stores
 * the variant in the illusion's extra vars afterwards. */
void spawn_object_illusion_battle_spawnObjectIllusion(BattleObject *object) {
    u32 flip = read_object_flip(object).flipped;
    u32 anim = object->CurAnim;
    u32 params = (flip << 24) | (anim << 16) | ILLUSION_BASE_PARAMS;

    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    u32 sprite_set = ILLUSION_SPRITE_SET_NORMAL;
    if (object->Param2 != 0) {
        sprite_set = ILLUSION_SPRITE_SET_ALT;
    }

    call_spawnIllusionObject_80E33FA_result spawned =
        call_spawnIllusionObject_80E33FA(x, y, z, params, object, sprite_set, ILLUSION_EXTRA_VALUE);

    /* Param2 is read again after the spawn */
    u32 variant = object->Param2;
    if (variant == 1) {
        call_sub_80E3428(spawned.spawned_object, variant);
    }
}

/* battle_spawnObjectIllusion(r5 = battle object); r4 to r7 are left as on entry */
Next battle_spawnObjectIllusion(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_object_illusion_battle_spawnObjectIllusion(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sandwormObject_80DEA7C ── */
void step_paused_sprite(BattleObject *obj);
void snakearm_init(BattleObject *object, u32 spawn_param);
SnakearmUpdateResult snakearm_update(u32 spawn_param, BattleObject *object);
void snake_arm_destroy(BattleObject *obj);

/* Per-frame update of the sandworm object: run its current state, then advance its sprite.
 * SPAWN_PARAM is handed on to the state handlers. */
static void update_sandworm_object(BattleObject *object, u32 spawn_param) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        snakearm_init(object, spawn_param);
        break;
    case CUR_STATE_UPDATE:
        snakearm_update(spawn_param, object);
        break;
    case CUR_STATE_DESTROY:
        snake_arm_destroy(object);
        break;
    default:
        break; /* no handler: the state is outside the table */
    }

    step_paused_sprite(object);
}

/* sandwormObject_80DEA7C(r5 = battle object) */
Next sandwormObject_80DEA7C(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_sandworm_object(G(BattleObject, object), R4);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── snakearmRelated_destroy_80DEAA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_snakearmRelated_destroy_80DEAA0(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy the snake arm's battle object (r5) using the generic object teardown. */
void snake_arm_destroy(BattleObject *obj) {
    call_object_genericDestroy_snakearmRelated_destroy_80DEAA0(obj);
}

/* snakearmRelated_destroy_80DEAA0(r5 = object); r0-r3 and flags are left by object_genericDestroy */
Next snakearmRelated_destroy_80DEAA0(void) {
    snake_arm_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmRelated_80DEAA8 ── */
CollisionAlloc create_collision_data(BattleObject *object);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
SnakearmUpdateResult snakearm_update(u32 spawn_param, BattleObject *object);
void snakearm_init_move_to_front_panel(BattleObject *arm);

enum {
    SNAKEARM_SPRITE_FLAGS = 0x80,
    SNAKEARM_SPRITE_CATEGORY = 4,
    SNAKEARM_SPRITE_INDEX = 0x1A,
    SNAKEARM_COLLISION_SELF = 0xA,
    SNAKEARM_COLLISION_TARGET = 5,
    SNAKEARM_HIT_MODIFIER = 3,
    SNAKEARM_REGION = 1,
    SNAKEARM_NO_HIT_EFFECT = 0xFF
};

/* First-frame setup of the snake arm object: load and show its sprite, place it on its panel, create its collision data,
 * start the move to the front panel, then run the first update. Without collision data the object is freed. */
void snakearm_init(BattleObject *object, u32 spawn_param) {
    ObjectHeader *header = (ObjectHeader *)object;
    load_object_sprite_sprite_load(SNAKEARM_SPRITE_FLAGS, SNAKEARM_SPRITE_CATEGORY, SNAKEARM_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = 1;
    object->CurAnimCopy = 1;
    set_sprite_animation_sprite_setAnimation(header, 1);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(object->ExtraByte62, header);
    set_coordinates_from_panels(object);

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }
    setup_collision_data(collision, object, object, SNAKEARM_COLLISION_SELF, SNAKEARM_COLLISION_TARGET,
                         SNAKEARM_HIT_MODIFIER);
    collision->Region = SNAKEARM_REGION;
    set_collision_hit_effect(object, SNAKEARM_NO_HIT_EFFECT);
    present_collision_data(object);
    snakearm_init_move_to_front_panel(object);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    snakearm_update(spawn_param, object);
}

/* snakearmRelated_80DEAA8(r5 = battle object, r4) */
Next snakearmRelated_80DEAA8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    snakearm_init(G(BattleObject, R5), R4);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── snakearmRelated_80DEB1C ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
HighlightRegionLeftovers highlight_collision_region(BattleObject *object);
u32 snakearm_spawn_arm(BattleObject *object, u32 spawnParam);
u32 snakearm_update_flight(BattleObject *self, u32 spawn_param);
u32 snakearm_action_shut_down(BattleObject *obj);

/* CurAction is a byte offset into the snake arm's action table. */
enum {
    SNAKEARM_ACTION_SPAWN_ARM = 0,
    SNAKEARM_ACTION_FLIGHT = 4,
    SNAKEARM_ACTION_SHUT_DOWN = 8,
    SNAKEARM_PANEL_LIST_END = 0x7F /* terminator of a collision region's panel list */
};

/* Collision flags that make the arm leave its collision region. */
#define SNAKEARM_CLEAR_REGION_FLAGS 0xFF800000

/* Per-frame update of the snake arm object.
 * Returns the value left for the caller, followed by the value its flags reflect. */
SnakearmUpdateResult snakearm_update(u32 spawn_param, BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    /* Destroy the arm when the battle-over check returns nonzero */
    if (check_battle_over().result != 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return (SnakearmUpdateResult){CUR_STATE_DESTROY, CUR_STATE_DESTROY};
    }

    CollisionData *collision = object->CollisionDataPtr;
    if (collision->FlagsFromCollision & SNAKEARM_CLEAR_REGION_FLAGS) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    /* The arm freezes during time stop */
    u32 time_stop = battle_time_stop_flag();
    if (time_stop != 0) {
        return (SnakearmUpdateResult){time_stop, time_stop};
    }

    /* The action handler's result is what the collision presentation takes */
    switch (object->CurAction) {
    case SNAKEARM_ACTION_SPAWN_ARM:
        snakearm_spawn_arm(object, spawn_param);
        break;
    case SNAKEARM_ACTION_FLIGHT:
        snakearm_update_flight(object, spawn_param);
        break;
    case SNAKEARM_ACTION_SHUT_DOWN:
        snakearm_action_shut_down(object);
        break;
    default:
        break; /* no such action in the table */
    }

    present_collision_data(object);
    highlight_collision_region(object);

    /* Highlighting ends on the panel list terminator, comparing equal */
    return (SnakearmUpdateResult){SNAKEARM_PANEL_LIST_END, 0};
}

Next snakearmRelated_80DEB1C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SnakearmUpdateResult result = snakearm_update(R4, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── snakearmRelated_action0x0_80DEB70 ── */
u32 spawn_snakearm_object(u32 panel_x, u32 panel_y, u32 extra_vars, u32 spawn_param, BattleObject *parent,
                          u32 *alliance_and_flip);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_snakearmRelated_action0x0_80DEB70(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define SOUND_SNAKEARM       0xE1
#define SNAKEARM_NEXT_ACTION 4

/* Snake arm attack, action 0: spawn the arm object on the user's panel, play
 * its sound and advance to the next action. Returns the spawner's alliance/flip
 * value. */
u32 snakearm_spawn_arm(BattleObject *object, u32 spawnParam) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 allianceAndFlip = panelX;

    /* the arm is linked to this object's related object and keeps this object's address */
    object->ExtraWord70 = spawn_snakearm_object(panelX, panelY, (uintptr_t)object, spawnParam,
                                                object->RelatedObject1Ptr, &allianceAndFlip); /* remember the arm */

    call_PlaySoundEffect_snakearmRelated_action0x0_80DEB70(SOUND_SNAKEARM, panelY);

    object->CurAction = SNAKEARM_NEXT_ACTION;
    object->CurPhase = 0;
    return allianceAndFlip;
}

/* snakearmRelated_action0x0_80DEB70(r4, r5 = battle object) -> r1 */
Next snakearmRelated_action0x0_80DEB70(void) {
    u32 object = R5;
    u32 savedR7 = R7;
    R1 = snakearm_spawn_arm(G(BattleObject, object), R4);
    R5 = object;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── snakearmRelated_action0x4_80DEB94 ── */
u32 quarter_index(u32 value, u32 total);
SnakeArmActionResult snake_arm_start_action_8(BattleObject *object, u32 passthrough_value, bool carry, bool overflow);
u32 spawn_snakearm_object(u32 panel_x, u32 panel_y, u32 extra_vars, u32 spawn_param, BattleObject *parent,
                          u32 *alliance_and_flip);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
void update_collision_on_panel_change(BattleObject *object);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* The snake arm's ExtraVars, layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 AnimStep; /* last animation chosen here */
    u16 ElapsedFrames;
    u16 FlightFrames;
    u16 AngleSpeed;
    u16 Angle; /* 8.8 fixed point */
    u8 pad_0C[4];
    BattleObject *LinkedObject; /* let go when the release timer runs out */
    u32 SpawnedObject;          /* the object spawned on landing */
} SnakearmFlightVars;

enum { SNAKEARM_ARC_HEIGHT = 0x16, SNAKEARM_LANDING_SOUND = 0x1BE, SNAKEARM_LANDED_ACTION = 8 };

/* Action 4: the snake arm flies in an arc. When the flight time is up, it spawns its
 * landing object, plays a sound and moves to the next action.
 * spawn_param is not used here; it is handed on to the object spawner.
 * Returns the panel row change found by the final collision panel update. */
u32 snakearm_update_flight(BattleObject *self, u32 spawn_param) {
    SnakearmFlightVars *flight = (SnakearmFlightVars *)self->ExtraVars;

    /* Count down, then let go of the linked object. */
    s32 release_timer = self->ExtraHalf78 - 1;
    self->ExtraHalf78 = release_timer;
    if (release_timer <= 0) {
        self->ExtraHalf78 = 0;
        snake_arm_start_action_8(flight->LinkedObject, 0, false, false);
        flight->LinkedObject = NULL;
    }

    /* Move along X; the height follows a sine arc. */
    self->XCoord += self->XVelocity;

    u32 angle_index = flight->Angle >> 8;
    u32 sine = math_sinTable[angle_index];
    self->ZCoord = (sine * SNAKEARM_ARC_HEIGHT) << 8;

    /* Pick the animation from the quarter of the flight we are in. */
    u32 anim = quarter_index(flight->ElapsedFrames, flight->FlightFrames) + 1;
    if (anim != flight->AnimStep) {
        self->CurAnim = anim;
        flight->AnimStep = anim;
    }

    flight->Angle += flight->AngleSpeed;

    u32 elapsed = flight->ElapsedFrames + 1;
    flight->ElapsedFrames = elapsed;

    if (elapsed == flight->FlightFrames) {
        /* Landed: spawn the follow-up object on this panel. */
        u32 panel_x = self->PanelX;
        u32 panel_y = self->PanelY;
        u32 alliance_and_flip = panel_x;
        flight->SpawnedObject = spawn_snakearm_object(panel_x, panel_y, (uintptr_t)self, spawn_param,
                                                      self->RelatedObject1Ptr, &alliance_and_flip);

        self->CurAnim = 0;
        play_sound_effect(SNAKEARM_LANDING_SOUND, panel_y);
        self->ZCoord = 0;
        self->CurAction = SNAKEARM_LANDED_ACTION;
        self->CurPhase = 0;
    }

    update_object_panels(self);
    update_collision_on_panel_change(self);
    return update_collision_panels_object_updateCollisionPanels(self).delta_y;
}

/* snakearmRelated_action0x4_80DEB94(r4, r5 = this object) -> r1 */
Next snakearmRelated_action0x4_80DEB94(void) {
    u32 saved_r6 = R6, saved_r7 = R7; /* the original saves and restores these */
    R1 = snakearm_update_flight(G(BattleObject, R5), R4);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── snakearmRelated_action0x8_80DEC3C ── */
SnakeArmActionResult snake_arm_start_action_8(BattleObject *object, u32 passthrough_value, bool carry, bool overflow);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* The snake arm's extra variables, layout as this function uses it. */
typedef struct {
    u8 pad_00[16];
    BattleObject *FirstLink;  /* released when the first timer runs out */
    BattleObject *SecondLink; /* released when the destroy timer runs out */
    u16 FirstTimer;           /* per-frame countdown */
    u16 DestroyTimer;         /* per-frame countdown */
} SnakearmExtraVars;

/* Snake arm shutdown: when the first timer expires, release the first linked
 * object. Hide the arm and remove its collision. When the destroy timer
 * expires, release the second linked object and destroy the arm.
 * Returns the destroy timer's remaining frames while it is still counting,
 * else the value handed back by releasing the second linked object. */
u32 snakearm_action_shut_down(BattleObject *obj) {
    SnakearmExtraVars *vars = (SnakearmExtraVars *)obj->ExtraVars;

    s32 first_time_left = vars->FirstTimer - 1;
    vars->FirstTimer = first_time_left;
    if (first_time_left <= 0) {
        vars->FirstTimer = 0;
        /* The expired-timer comparison leaves carry set and overflow clear. */
        snake_arm_start_action_8(vars->FirstLink, 0, true, false);
        vars->FirstLink = NULL;
    }

    clear_collision_region_object_clearCollisionRegion(obj);
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;

    s32 destroy_time_left = vars->DestroyTimer - 1;
    vars->DestroyTimer = destroy_time_left;
    if (destroy_time_left > 0) {
        return destroy_time_left;
    }

    vars->DestroyTimer = 0;
    SnakeArmActionResult released = snake_arm_start_action_8(vars->SecondLink, 0, true, false);
    vars->SecondLink = NULL;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return released.output_value;
}

Next snakearmRelated_action0x8_80DEC3C(void) {
    R1 = snakearm_action_shut_down(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnSandwormObject_80DEC84 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SANDWORM_OBJECT_INDEX = 0xCB, /* type-3 object spawned by this function */
};

/* Spawn type-3 object 0xCB (sandworm) as a child of `parent`, at the given panel and element.
 * The spawner also supplies the damage word, which is copied onto the new object. */
SandwormSpawn spawn_sandworm_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, u32 damage,
                                    BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type3(SANDWORM_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);
    SandwormSpawn result = {panel_x, element};

    if (spawned.object == NULL) {
        return result;
    }

    BattleObject *object = spawned.object;

    object->RelatedObject1Ptr = parent;
    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    /* Face the same way, and be on the same side, as the parent */
    u32 alliance_and_flip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = alliance_and_flip;

    /* Keep copies of Param1 and the starting panel */
    object->ExtraByte62 = object->Param1;
    object->ExtraByte6e = object->PanelX;
    object->ExtraByte6f = object->PanelY;

    object->ExtraWord70 = 0;
    object->ExtraWord74 = 0;

    result.panel_x_or_zero = 0;
    result.element_or_alliance = alliance_and_flip;
    return result;
}

Next spawnSandwormObject_80DEC84(void) {
    BattleObject *parent = G(BattleObject, R5);
    SandwormSpawn spawn = spawn_sandworm_object(R0, R1, R2, R3, R4, R6, parent);
    R1 = spawn.panel_x_or_zero;
    R3 = spawn.element_or_alliance;
    R5 = (u32)(uintptr_t)parent;
    RETURN_TO_CALLER();
}

/* ── snakearm_initMoveToFrontPanel ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleCoordStep calculate_battle_coord_step(const u32 *origin, s32 target_x, s32 target_y, s32 target_z, s32 steps);
void spawn_type_cc_pattern(BattleObject *parent);

/* Start SnakeArm's move to the panel in front of it: load the variant's parameters,
 * pick the target panel, and set the velocity that reaches it in the move duration. */
void snakearm_init_move_to_front_panel(BattleObject *arm) {
    const Rec_byte_80DEA70 *params = &byte_80DEA70[arm->ExtraByte62];
    arm->ExtraHalf78 = params->unk_00;
    arm->ExtraHalf7a = params->unk_02;
    arm->DirectionFlip = 1;

    /* target: one panel ahead, same row (kept in the arm's extra bytes) */
    FrontDirection front = front_direction_of(arm);
    arm->ExtraByte60 = arm->PanelX + front.facing_multiplier;
    arm->ExtraByte61 = arm->PanelY;

    /* the variant's move duration */
    arm->ExtraHalf6c = byte_80DEA50[arm->ExtraByte62];

    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(arm->ExtraByte60, arm->ExtraByte61);

    /* the step calculation reads the arm's position as words, starting at X */
    BattleCoordStep velocity =
        calculate_battle_coord_step((const u32 *)&arm->X, target.x, target.y, 0, arm->ExtraHalf6c);
    arm->XVelocity = velocity.dx;
    arm->YVelocity = velocity.dy;
    arm->ZVelocity = velocity.dz;
    arm->ExtraHalf68 = velocity.scale;

    /* reset the movement state */
    arm->ZCoord = 0;
    arm->ExtraHalf64 = 0;
    arm->ExtraHalf66 = arm->ExtraHalf6c; /* time left */
    arm->ExtraHalf6a = 0;
    arm->CurAnim = 1; /* animation used while moving */
    arm->ExtraByte63 = 1;

    spawn_type_cc_pattern(arm);
}

/* snakearm_initMoveToFrontPanel(r5 = SnakeArm object) */
Next snakearm_initMoveToFrontPanel(void) {
    u32 caller_r4 = R4;
    u32 object = R5;
    snakearm_init_move_to_front_panel(G(BattleObject, object));
    R4 = caller_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── snakearmRelated_80DED58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_snakearmRelated_80DED58(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* Where the object's last known panel is remembered, as indices into its ExtraVars. */
enum { SNAKEARM_LAST_PANEL_X = 0xE, SNAKEARM_LAST_PANEL_Y = 0xF };

/* When the object has moved to another panel since the last check,
 * remember the new panel and set its collision region again (region 1). */
void update_collision_on_panel_change(BattleObject *object) {
    u8 panel_x = object->PanelX;
    u8 panel_y = object->PanelY;
    u8 last_x = object->ExtraVars[SNAKEARM_LAST_PANEL_X];
    u8 last_y = object->ExtraVars[SNAKEARM_LAST_PANEL_Y];

    if (panel_x == last_x && panel_y == last_y) {
        return;
    }

    object->ExtraVars[SNAKEARM_LAST_PANEL_X] = panel_x;
    object->ExtraVars[SNAKEARM_LAST_PANEL_Y] = panel_y;
    call_object_setCollisionRegion_snakearmRelated_80DED58(1, object);
}

/* snakearmRelated_80DED58(battle object); the object pointer is left unchanged */
Next snakearmRelated_80DED58(void) {
    update_collision_on_panel_change(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnTypeCCObjectPattern ── */
u32 spawn_related_object_battle_spawnRelatedTypeCCObject(u32 panelX, u32 panelY, u32 value, u32 spawnArg3,
                                                         u32 spawnArg4, BattleObject *parent);

enum {
    PATTERN_SLOTS = 7, /* objects per pattern, and bytes per table row */
    PATTERN_SLOT_UNUSED = 0xFF,
    LAYOUT_LOW_NIBBLE = 0xF
};

/* Spawn the set of related type-CC objects for the parent's pattern, all at the
 * parent's panel. Each of the seven slots has a layout byte (shared by every
 * pattern) and a per-pattern variant byte for the spawner. */
void spawn_type_cc_pattern(BattleObject *parent) {
    u32 pattern = parent->ExtraByte62;

    for (s32 slot = 0; slot < PATTERN_SLOTS; slot++) {
        u32 layout = byte_80DEDD8[slot];
        if (layout == PATTERN_SLOT_UNUSED) {
            continue;
        }

        u32 variant = byte_80DEA58[pattern * PATTERN_SLOTS + slot];

        /* Spawn parameter word: pattern index in the low byte, the layout
         * byte's low nibble at bit 8 and its high nibble at bit 16. */
        u32 params = pattern | ((layout & LAYOUT_LOW_NIBBLE) << 8) | ((layout >> 4) << 16);

        u32 panel_x = parent->PanelX;
        u32 panel_y = parent->PanelY;

        spawn_related_object_battle_spawnRelatedTypeCCObject(panel_x, panel_y, variant, 0, params, parent);
    }
}

/* battle_spawnTypeCCObjectPattern(r5 = parent battle object) */
Next battle_spawnTypeCCObjectPattern(void) {
    u32 saved_r4 = R4; /* both are preserved for the caller, but the */
    u32 parent = R5;   /* spawner's inner code can leave them changed */
    spawn_type_cc_pattern(G(BattleObject, parent));
    R4 = saved_r4;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── sandwormAttack_80DEDE0 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
SandwormSpawn spawn_sandworm_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, u32 damage,
                                    BattleObject *parent);

enum { SANDWORM_ACTORS_PER_ALLIANCE = 4 };

/* Spawn a sandworm object on the panel in front of each living opponent, provided that panel
 * passes the panel check of the attacker's side. The result is what the last step left behind. */
SandwormSpawn spawn_sandworms_before_opponents(u32 element, u32 spawn_z, u32 spawn_params, u32 damage,
                                               BattleObject *self) {
    SandwormSpawn last = {SANDWORM_ACTORS_PER_ALLIANCE * sizeof(BattleObject *), spawn_z};
    const BattleState *battle = eToolkit.BattleStatePtr;
    u32 opponents_offset = (self->Alliance ^ 1) * sizeof(battle->AlivePlayerActors);
    BattleObject *const *opponents = (BattleObject *const *)&battle->AlivePlayerActors[opponents_offset];

    for (u32 i = 0; i < SANDWORM_ACTORS_PER_ALLIANCE; i++) {
        const BattleObject *opponent = opponents[i];

        if (opponent == NULL) {
            continue;
        }

        u32 panel_x = front_direction_of(self).facing_multiplier + opponent->PanelX;
        u32 panel_y = opponent->PanelY;
        PanelParamPair filter = get_alliance_dependent_panel_param_args(sandworm_panel_filters, self);
        last = (SandwormSpawn){panel_y, filter.args};
        if (test_panel_with_checked_index(panel_x, panel_y, filter.param, filter.args, &last.element_or_alliance)
                .check.result != 0) {
            last = spawn_sandworm_object(panel_x, panel_y, element, spawn_z, spawn_params, damage, self);
        }
    }
    return last;
}

/* sandwormAttack_80DEDE0(r2 = element, r3 = height, r4 = spawn parameters, r5 = attacking object, r6 = damage) -> r1, r3 */
Next sandwormAttack_80DEDE0(void) {
    SandwormSpawn last = spawn_sandworms_before_opponents(R2, R3, R4, R6, G(BattleObject, R5));
    R1 = last.panel_x_or_zero;
    R3 = last.element_or_alliance;
    RETURN_TO_CALLER();
}

/* ── t3_0xcc_80DEE60 ── */
void step_paused_sprite(BattleObject *obj);
void init_sprite_enter_update(BattleObject *obj);
BattleActionResult run_object_action_handler(BattleObject *object, bool carry, bool overflow);
void destroy_object_sub_80DEE84(BattleObject *object);

/* Per-frame update of a battle object: run the handler for its current state
 * (sprite init, action handler, or destroy), then step its sprite even while paused.
 * The carry and overflow flags are handed on to the action handler. */
static void update_battle_object_t3_0xcc_80DEE60(BattleObject *object, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_sprite_enter_update(object);
        break;
    case CUR_STATE_UPDATE:
        run_object_action_handler(object, carry, overflow);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_sub_80DEE84(object);
        break;
    default: /* past the end of the handler table: not a valid state */
        break;
    }
    step_paused_sprite(object);
}

/* t3_0xcc_80DEE60(r5 = battle object); the object address is kept across the handlers */
Next t3_0xcc_80DEE60(void) {
    u32 object = R5;
    update_battle_object_t3_0xcc_80DEE60(G(BattleObject, object), CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_destroyInstance_80DEE84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_sub_80DEE84(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy the battle object with the standard teardown, nothing type-specific. */
void destroy_object_sub_80DEE84(BattleObject *object) {
    call_object_genericDestroy_sub_80DEE84(object);
}

/* battleObject_destroyInstance_80DEE84(r5 = battle object) */
Next battleObject_destroyInstance_80DEE84(void) {
    destroy_object_sub_80DEE84(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initSpriteEnterUpdate ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowClearResult clear_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void lunge_to_front_panel(BattleObject *obj);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
BattleActionResult run_object_action_handler(BattleObject *object, bool carry, bool overflow);

enum {
    INIT_SPRITE_LOAD_FLAGS_object_initSpriteEnterUpdate = 0x80,
    INIT_SPRITE_CATEGORY_object_initSpriteEnterUpdate = 4,
    INIT_SPRITE_INDEX_object_initSpriteEnterUpdate = 0x1A,
};

/* First frame of an object: load its sprite, set the starting animation, palette and
 * facing, place it for its lunge to the front panel, then switch to the update state
 * and run the first action handler right away. */
void init_sprite_enter_update(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* load the object's sprite, without a shadow */
    load_object_sprite_sprite_load(INIT_SPRITE_LOAD_FLAGS_object_initSpriteEnterUpdate,
                                   INIT_SPRITE_CATEGORY_object_initSpriteEnterUpdate,
                                   INIT_SPRITE_INDEX_object_initSpriteEnterUpdate, header);
    clear_shadow_flags(header);
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;

    /* the object's variant selects the starting animation */
    u8 anim = dword_80DEEE4[obj->ExtraByte6e];
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(obj->ExtraByte62, header);

    lunge_to_front_panel(obj);

    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    /* the handler's flag results are not used */
    run_object_action_handler(obj, false, false);
}

Next object_initSpriteEnterUpdate(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* callee-saved: the callees overwrite them */
    init_sprite_enter_update(G(BattleObject, R5));
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectRunActionHandler ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
CountdownResult_battle_countdownObjectTimer countdown_object_timer(Chatbox *chatbox, ObjectHeader *header,
                                                                   BattleObject *battle_object);
CollisionPanelsResult battle_spinJumpUpdate_impl(BattleObject *obj);
u32 hide_and_destroy_object(BattleObject *object);

enum {
    /* Value the time-stop check leaves beside its answer: battle flags bit 2. */
    TIME_STOP_BATTLE_FLAG_battle_objectRunActionHandler = 4,

    /* CurAction is a byte offset into the handler table. */
    ACTION_COUNTDOWN = 0,
    ACTION_SPIN_JUMP = 4,
    ACTION_HIDE_AND_DESTROY = 8
};

/* Per-frame action dispatcher of a battle object: destroys the object if the battle-over
 * check says so, does nothing during time stop, else runs the current action's handler. */
BattleActionResult run_object_action_handler(BattleObject *object, bool carry, bool overflow) {
    BattleOverResult battleOver = check_battle_over();
    if (battleOver.result != 0) {
        /* Destroy the object and clear its action and phase fields. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return (BattleActionResult){
            CUR_STATE_DESTROY, battleOver.lastByte, battleOver.battleState, CUR_STATE_DESTROY, carry, overflow};
    }

    u32 timeStop = battle_time_stop_flag();
    if (timeStop != 0) {
        return (BattleActionResult){
            timeStop, TIME_STOP_BATTLE_FLAG_battle_objectRunActionHandler, battleOver.battleState, timeStop, carry,
            overflow};
    }

    u32 action = object->CurAction;
    u32 handler = off_80DEF10[action / sizeof(*off_80DEF10)];
    /* What stands if the handler gives no result of its own. */
    BattleActionResult result = {action, handler, battleOver.battleState, timeStop, carry, overflow};

    switch (action) {
    case ACTION_COUNTDOWN: {
        CountdownResult_battle_countdownObjectTimer countdown =
            countdown_object_timer((Chatbox *)object, (ObjectHeader *)object, object);
        result.value = countdown.offset_or_zero;
        result.detail = countdown.timer_or_expire_flag;
        /* Flags of comparing the remaining time with zero. */
        result.flagValue = countdown.timer_left;
        result.carry = true;
        result.overflow = false;
        break;
    }
    case ACTION_SPIN_JUMP:
        battle_spinJumpUpdate_impl(object);
        break;
    case ACTION_HIDE_AND_DESTROY:
        result.value = hide_and_destroy_object(object);
        result.detail = OBJECT_FLAG_VISIBLE;
        result.flagValue = result.value;
        break;
    default: /* no such action: outside the handler table */
        break;
    }
    return result;
}

Next battle_objectRunActionHandler(void) {
    u32 object = R5, savedR6 = R6;
    BattleActionResult result = run_object_action_handler(G(BattleObject, object), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.value, R1 = result.detail, R3 = (u32)(uintptr_t)result.battleState;
    R5 = object, R6 = savedR6;
    SET_FLAGS_NZ(result.flagValue);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_countdownObjectTimer ── */
/* Countdown timer: the halfword at +0x64 of the object is the frame countdown,
 * the TextScriptTimer field of the Chatbox struct. */
#define COUNTDOWN_FLAG_ON_EXPIRE 2 /* header flag bit set when the timer runs out */
#define COUNTDOWN_NEXT_ACTION    4 /* action the object switches to on expiry */

/* Tick the object's countdown. When it reaches zero, set the header flag and
 * move the object to its next action, starting at phase 0. */
CountdownResult_battle_countdownObjectTimer countdown_object_timer(Chatbox *chatbox, ObjectHeader *header,
                                                                   BattleObject *battle_object) {
    CountdownResult_battle_countdownObjectTimer result;
    u32 timer_left = chatbox->TextScriptTimer - 1;

    chatbox->TextScriptTimer = timer_left;
    result.timer_left = timer_left;

    if (timer_left != 0) {
        result.offset_or_zero = offsetof(Chatbox, TextScriptTimer);
        result.timer_or_expire_flag = timer_left;
        return result;
    }

    header->Flags |= OBJECT_FLAG_VISIBLE; /* header flag bit set when the timer runs out */
    battle_object->CurAction = COUNTDOWN_NEXT_ACTION;
    battle_object->CurPhase = 0;

    result.offset_or_zero = 0;
    result.timer_or_expire_flag = COUNTDOWN_FLAG_ON_EXPIRE;
    return result;
}

/* Entry point: takes the object pointer, returns the timer offset or 0,
 * the timer or expire flag, and sets the flags from the timer compare. */
Next battle_countdownObjectTimer(void) {
    CountdownResult_battle_countdownObjectTimer result =
        countdown_object_timer(G(Chatbox, R5), G(ObjectHeader, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spinJumpUpdate ── */
u32 quarter_index(u32 value, u32 total);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Spin jump: advance X, Z follows a sine arc, pick the animation frame from progress,
 * advance the spin angle and counter, and finish the move when the counter reaches
 * the duration. */
enum {
    SPINJUMP_ARC_HEIGHT = 0x16 /* scales the sine value into the jump's Z height */
};

CollisionPanelsResult battle_spinJumpUpdate_impl(BattleObject *obj) {
    obj->XCoord += obj->XVelocity;

    /* Z height follows a sine arc indexed by the high byte of the spin angle */
    u32 angle_index = obj->ExtraHalf6a >> 8;
    u32 sine = math_sinTable[angle_index];
    obj->ZCoord = (sine * SPINJUMP_ARC_HEIGHT) << 8;

    /* Animation frame depends on progress through the jump (counter out of duration) */
    u32 quarter = quarter_index(obj->ExtraHalf64, obj->ExtraHalf66);
    u32 anim = quarter + byte_80DEFC4[obj->ExtraByte6e];
    if (anim != obj->ExtraByte63) {
        obj->CurAnim = anim;
        obj->ExtraByte63 = anim; /* last animation set */
    }

    /* Advance spin angle by the angle speed */
    obj->ExtraHalf6a += obj->ExtraHalf68;

    /* Advance counter; finish when it reaches the duration */
    u32 counter = obj->ExtraHalf64 + 1;
    obj->ExtraHalf64 = counter;
    if (counter == obj->ExtraHalf66) {
        obj->CurAnim = 0;
        obj->ZCoord = 0;
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
        obj->CurPhase = 0;
    }

    update_object_panels(obj);
    return update_collision_panels_object_updateCollisionPanels(obj);
}

/* battle_spinJumpUpdate(r5 = battle object); r0-r3 and flags are left by the last callee,
 * r4-r6 are restored as the original's pop does. */
Next battle_spinJumpUpdate(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6;
    CollisionPanelsResult panels = battle_spinJumpUpdate_impl(G(BattleObject, object));
    R0 = panels.direction, R1 = panels.delta_y, R2 = panels.old_x, R3 = panels.old_y;
    SET_FLAGS_NZ(panels.direction);
    cpu.c = panels.step_size >= 2;
    cpu.v = 0;
    R4 = saved_r4, R5 = object, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectHideAndDestroy_80DEFC6 ── */
/* Bit of oObjectHeader_Flags that makes the object get drawn. */

/* Hide a battle object and move it to its destroy state. The word write also
 * resets the action, phase and phase-initialized bytes. Returns the state word. */
u32 hide_and_destroy_object(BattleObject *object) {
    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    u32 destroy_state = CUR_STATE_DESTROY;
    object->CurStateActionPhaseAndPhaseInitialized = destroy_state;
    return destroy_state;
}

Next battle_objectHideAndDestroy_80DEFC6(void) {
    hide_and_destroy_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedTypeCCObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_OBJECT_INDEX_battle_spawnRelatedTypeCCObject = 0xCC /* type 3 battle object kind spawned here */
};

/* Spawn a type 0xCC object related to `parent`, on panel (panelX, panelY).
 * It takes the parent's alliance, facing and position, nudged one unit back in Y.
 * spawnZ and spawnParams are only passed through to the spawner.
 * Returns the parent, which the caller keeps. */
u32 spawn_related_object_battle_spawnRelatedTypeCCObject(u32 panelX, u32 panelY, u32 value, u32 spawnZ, u32 spawnParams,
                                                         BattleObject *parent) {
    /* The spawner takes the panel Y and the value as its x and y arguments */
    SpawnedBattleObject spawned =
        spawn_type3(SPAWNED_OBJECT_INDEX_battle_spawnRelatedTypeCCObject, panelY, value, spawnZ, spawnParams);
    BattleObject *object;

    if (spawned.object == NULL) {
        return (uintptr_t)parent; /* no free object slot */
    }

    object = spawned.object;
    object->RelatedObject1Ptr = parent;
    object->PanelX = panelX;
    object->PanelY = panelY;

    /* Keep copies of the spawn parameters */
    object->ExtraByte6e = object->Param2;
    object->ExtraByte6f = object->Param3;
    object->ExtraHalf64 = value;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->ExtraByte62 = object->Param1;

    object->XCoord = parent->XCoord;
    object->YCoord = parent->YCoord - 1;
    object->ZCoord = parent->ZCoord;
    return (uintptr_t)parent;
}

/* battle_spawnRelatedTypeCCObject(r0 = panel X, r1 = panel Y, r2 = value, r3 = spawner z,
 *                                 r4 = spawner params, r5 = parent object) -> r5 = parent */
Next battle_spawnRelatedTypeCCObject(void) {
    R5 = spawn_related_object_battle_spawnRelatedTypeCCObject(R0, R1, R2, R3, R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initLungeToFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_initLungeToFrontPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_initLungeToFrontPanel;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_initLungeToFrontPanel
call_object_getCoordinatesForPanels_battle_initLungeToFrontPanel(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_initLungeToFrontPanel){result.x, result.y};
}

BattleCoordStep calculate_battle_coord_step(const u32 *origin, s32 target_x, s32 target_y, s32 target_z, s32 steps);
typedef struct {
    u32 dx;
    u32 dy;
    u32 dz;
    u32 scale;
} call_battleCoordCalc_8114F6A_result;
/* generated wrapper: battleCoordCalc_8114F6A calls its typed function calculate_battle_coord_step directly (C values, no guest registers) */
static inline call_battleCoordCalc_8114F6A_result call_battleCoordCalc_8114F6A(u32 origin, u32 r1, u32 r2, u32 r3,
                                                                               u32 r4) {
    BattleCoordStep result = calculate_battle_coord_step(G(u32, origin), (s32)r1, (s32)r2, (s32)r3, (s32)r4);
    return (call_battleCoordCalc_8114F6A_result){(u32)result.dx, (u32)result.dy, (u32)result.dz, (u32)result.scale};
}

/* Start a lunge from the object's panel to the panel right in front of it. */
void lunge_to_front_panel(BattleObject *obj) {
    obj->DirectionFlip = 1;

    /* target = the panel one step ahead, in the same row */
    u32 front = call_object_getFrontDirection_battle_initLungeToFrontPanel(obj);
    obj->ExtraByte60 = obj->PanelX + front;
    obj->ExtraByte61 = obj->PanelY;

    /* the lunge speed selects how long it lasts */
    u32 speed_index = obj->ExtraByte62;
    obj->ExtraHalf6c = byte_80DEA50[speed_index];

    /* velocity that carries the object to the target panel (at height 0) in that time */
    u32 target_column = obj->ExtraByte60;
    u32 target_row = obj->ExtraByte61;
    call_object_getCoordinatesForPanels_result_battle_initLungeToFrontPanel target =
        call_object_getCoordinatesForPanels_battle_initLungeToFrontPanel(target_column, target_row);
    u32 duration = obj->ExtraHalf6c;
    call_battleCoordCalc_8114F6A_result velocity =
        call_battleCoordCalc_8114F6A((uintptr_t)&obj->XCoord, target.x, target.y, 0, duration);
    obj->XVelocity = velocity.dx;
    obj->YVelocity = velocity.dy;
    obj->ZVelocity = velocity.dz;
    obj->ExtraHalf68 = velocity.scale;

    /* start the timers: time left and time elapsed */
    obj->ExtraHalf66 = obj->ExtraHalf6c;
    obj->ExtraHalf6a = 0;

    /* set the lunge animation and keep a copy of it */
    u32 anim = dword_80DF098[obj->ExtraByte6e];
    obj->CurAnim = anim;
    obj->ExtraByte63 = anim;
}

/* battle_initLungeToFrontPanel(r5 = battle object) */
Next battle_initLungeToFrontPanel(void) {
    lunge_to_front_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
