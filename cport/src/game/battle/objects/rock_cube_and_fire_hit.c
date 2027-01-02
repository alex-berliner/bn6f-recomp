/*
 * battle/objects/rock_cube_and_fire_hit.c
 * The SonicBom wave, the RockCube, falling stones, the FireHit flame and a diving object.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x58_80CF7F0 ── */
void init_battle_panel_object(BattleObject *obj, u32 r8);
CollisionUpdateResult_sub_80CF8B0 update_object_collision(u32 r4, BattleObject *obj, u32 r7, u32 r8);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Run the battle panel object's current state: init, update or destroy.
 * The three caller values are whatever the object loop holds, handed on to the handlers that take them.
 * Returns the object's address, or what destroying the object leaves in its place. */
static u32 run_battle_panel_object(BattleObject *object, u32 objectAddress, u32 callerValue, u32 callerStats,
                                   u32 callerCollision) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_panel_object(object, callerCollision);
        break;
    case CUR_STATE_UPDATE:
        update_object_collision(callerValue, object, callerStats, callerCollision);
        break;
    case CUR_STATE_DESTROY:
        return release_battle_object_object_genericDestroy(object);
    default: /* no handler: the state is out of range */
        break;
    }
    return objectAddress;
}

/* t3_0x58_80CF7F0(r5 = battle object) -> r5 */
Next t3_0x58_80CF7F0(void) {
    R5 = run_battle_panel_object(G(BattleObject, R5), R5, R4, R7, R8);
    RETURN_TO_CALLER();
}

/* ── init_battlePanelObject ── */
BattleOverResult check_battle_over(void);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 present_collision_data(BattleObject *battle_object);
CollisionUpdateResult_sub_80CF8B0 update_object_collision(u32 r4, BattleObject *obj, u32 r7, u32 r8);
UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    PANEL_SPRITE_LOAD_FLAGS_init_battlePanelObject = 0x80,
    PANEL_SPRITE_CATEGORY_init_battlePanelObject = 0xC,
    PANEL_SPRITE_INDEX_init_battlePanelObject = 0x14,
    FIXED_PALETTE = 0xB,
    ELEMENT_INDEX_MASK = 0xF,
    SPAWN_HEIGHT_init_battlePanelObject = 0x10 << 16,
    PANEL_COLLISION_SELF_TYPE_init_battlePanelObject = 7,
    PANEL_COLLISION_TARGET_TYPE = 5,
    PANEL_COLLISION_REGION = 4
};

/* Set up a newly spawned battle panel object: load its sprite, pick a palette, place it
 * on its panel and give it collision data, then run its first update.
 * The object is freed instead if the battle is over or no collision data is available.
 * callerValue and callerPointer are handed on to the first update. */
static void spawn_battle_panel_object(BattleObject *obj, u32 callerValue, u32 callerPointer) {
    if (check_battle_over().result != 0) {
        release_battle_object_memory(obj);
        return;
    }

    obj->Flags = obj->Flags | (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);

    /* sprite */
    ObjectHeader *header = (ObjectHeader *)obj;
    load_object_sprite_sprite_load(PANEL_SPRITE_LOAD_FLAGS_init_battlePanelObject,
                                   PANEL_SPRITE_CATEGORY_init_battlePanelObject,
                                   PANEL_SPRITE_INDEX_init_battlePanelObject, header);
    set_sprite_no_shadow(header);
    obj->CurAnim = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* palette: fixed when Param2 is set, otherwise chosen by element */
    u32 palette = FIXED_PALETTE;
    if (obj->Param2 == 0) {
        u32 element = obj->Element & ELEMENT_INDEX_MASK;
        callerPointer = A_byte_80CF8A8; /* the palette table is what gets handed on */
        palette = byte_80CF8A8[element];
    }
    set_sprite_palette(palette, header);

    /* position and velocity (X velocity is mirrored to face forward) */
    set_coordinates_from_panels(obj);
    obj->ZCoord = SPAWN_HEIGHT_init_battlePanelObject;
    obj->Timer = 0;
    u32 direction = front_direction_of(obj).facing_multiplier;
    obj->XVelocity = direction * obj->XVelocity;

    /* collision */
    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }
    setup_collision_data(collision, obj, obj, PANEL_COLLISION_SELF_TYPE_init_battlePanelObject,
                         PANEL_COLLISION_TARGET_TYPE, obj->Param1);
    set_collision_region_object_setCollisionRegion(obj, PANEL_COLLISION_REGION);
    present_collision_data(obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    /* presenting leaves the object's own collision data as the one the first update works with */
    update_object_collision(callerValue, obj, callerPointer, (uintptr_t)collision);
}

/* Spawn setup for callers that have only the object and their collision data to hand on.
 * The first update uses the new object's collision data, not the caller's. */
void init_battle_panel_object(BattleObject *obj, u32 callerCollision) {
    spawn_battle_panel_object(obj, 0, 0);
}

/* init_battlePanelObject(r5 = object) */
Next init_battlePanelObject(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7; /* the collision callees may overwrite r4 and r7; the original keeps them */
    spawn_battle_panel_object(G(BattleObject, R5), R4, R7);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battlePanelObject_updateXMove_80CF8B0 ── */
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
u32 move_x_until_off_field(BattleObject *self);
u32 present_collision_data(BattleObject *battle_object);

/* Collision flags that make the object react to a hit */
#define HIT_FLAGS 0x3F800000

enum {
    NEW_PANEL_COLLISION_REGION = 4 /* region set when the object reaches another panel */
};

/* Per-frame collision update of a moving battle panel object.
 * The object is destroyed if the battle is over, or if it was hit and Param2 is 0.
 * Otherwise it steps along X, sets its collision region if it changed panels,
 * and presents its collision data again.
 * The callers do not use the returned value. */
CollisionUpdateResult_sub_80CF8B0 update_object_collision(u32 panel_xy, BattleObject *obj, u32 navi_stats_address,
                                                          u32 collision_data_address) {
    CollisionUpdateResult_sub_80CF8B0 result = {0};
    bool destroy = false;

    (void)navi_stats_address;
    (void)collision_data_address;

    remove_collision_data_object_removeCollisionData(obj);

    if (check_battle_over().result != 0) {
        destroy = true;
    } else if (obj->CollisionDataPtr->FlagsFromCollision & HIT_FLAGS) {
        if (obj->Param2 == 0) {
            destroy = true;
        } else {
            clear_collision_region_object_clearCollisionRegion(obj);
        }
    }

    if (destroy) {
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurState = CUR_STATE_DESTROY;
    } else {
        /* remember the panel from before the step */
        panel_xy = obj->PanelXY;
        move_x_until_off_field(obj);

        if (obj->PanelXY != panel_xy) {
            set_collision_region_object_setCollisionRegion(obj, NEW_PANEL_COLLISION_REGION);
        }

        present_collision_data(obj);
    }

    return result;
}

/* battlePanelObject_updateXMove_80CF8B0(r4, r5 = object, r7, r8) */
Next battlePanelObject_updateXMove_80CF8B0(void) {
    u32 savedR4 = R4;
    update_object_collision(R4, G(BattleObject, R5), R7, R8);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battlePanelObject_stepXAndRecomputePanel_80CF8F8 ── */
u32 set_panels_from_object(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Move the object along X by its velocity and keep its collision panel in step.
 * Once it has left the field, drop its collision region and destroy it.
 * Returns the panel row from the grid check, or 0 if the object was destroyed. */
u32 move_x_until_off_field(BattleObject *self) {
    u32 x = self->XVelocity + self->XCoord;
    self->XCoord = x;

    /* recompute the object's panel for the new position */
    set_panels_from_object(self);
    u32 column = self->PanelX;
    u32 row = self->PanelY;

    CollisionData *collision = self->CollisionDataPtr;
    collision->PanelX = column;
    collision->PanelY = row;

    PanelOnGrid at = panel_on_grid(column, row);
    if (at.valid == 0) {
        clear_collision_region_object_clearCollisionRegion(self);
        self->CurState = CUR_STATE_DESTROY;
        return 0;
    }
    return at.row;
}

/* battlePanelObject_stepXAndRecomputePanel_80CF8F8(r5 = battle object) -> r1 */
Next battlePanelObject_stepXAndRecomputePanel_80CF8F8(void) {
    R1 = move_x_until_off_field(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnAndInitObject58 ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize_battle_spawnAndInitObject58(BattleObject *object, u32 panelX,
                                                                               u32 panelY, u32 element,
                                                                               BattleObject *relatedObject,
                                                                               u32 damageCounterDisabler) {
    return basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    OBJECT58_SPAWN_INDEX = 0x58 /* type 3 battle object spawned here */
};

/* Spawn battle object 0x58 (type 3) and, if a slot was free, run the basic
 * battle object setup on it with the caller's panel, element and the parent object.
 * The panel row and element values also serve as the spawn's x and y. */
SpawnObject58Result spawn_and_init_object58(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                            BattleObject *parent, u32 damage_counter_disabler) {
    SpawnObject58Result result;
    SpawnedBattleObject spawned = spawn_type3(OBJECT58_SPAWN_INDEX, panel_y, element, spawn_z, spawn_params);

    result.object = spawned.object;
    result.init_result = panel_x;
    result.arg1 = panel_y;
    result.spawn_arg2 = element;
    result.parent = (uintptr_t)parent;

    if (result.object != NULL) {
        result.init_result = call_BasicBattleObjectInitialize_battle_spawnAndInitObject58(
            result.object, panel_x, panel_y, element, parent, damage_counter_disabler);
    }
    return result;
}

/* Adapter: maps the guest arguments onto spawn_and_init_object58 and back. */
Next battle_spawnAndInitObject58(void) {
    SpawnObject58Result result = spawn_and_init_object58(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R0 = (u32)(uintptr_t)result.object;
    R1 = result.init_result;
    R3 = result.spawn_arg2;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── t3_0x59_80CF954 ── */
void init_spawnTableObject_body(BattleObject *object, u32 pass_r9, u32 pass_r11, u32 pass_r12);
void update_battle_object_frame(BattleObject *battle_object, u32 hit_param, u32 r9, u32 r11, u32 r12);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Runs the spawn init, per-frame update or destroy handler for the object's current state.
 * The values after the object are handed through to the init and update handlers.
 * Returns the object's address, or what the destroy handler leaves in its place. */
static u32 run_object_state_handler(BattleObject *object, u32 object_address, u32 hit_param, u32 ram_pointer,
                                    u32 context_value, u32 extra_value) {
    u32 current_object = object_address;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_spawnTableObject_body(object, ram_pointer, context_value, extra_value);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_frame(object, hit_param, ram_pointer, context_value, extra_value);
        break;
    case CUR_STATE_DESTROY:
        current_object = release_battle_object_object_genericDestroy(object);
        break;
    default:
        break; /* past the three-entry table: not a valid state */
    }
    return current_object;
}

/* t3_0x59_80CF954 (r5 = battle object) -> dispatches to the state handler, then returns */
Next t3_0x59_80CF954(void) {
    u32 object_address = R5, saved_r6 = R6;
    R5 = run_object_state_handler(G(BattleObject, object_address), object_address, R4, R9, R11, R12);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── init_spawnTableObject ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void update_battle_object_frame(BattleObject *battle_object, u32 hit_param, u32 r9, u32 r11, u32 r12);

enum {
    SPAWN_SPRITE_LOAD_FLAGS_init_spawnTableObject = 0x80,
    SPAWN_SPRITE_CATEGORY_init_spawnTableObject = 0x10,
    SPAWN_SPRITE_INDEX_init_spawnTableObject = 0,
    PARAM3_USES_ENTRY_ANIM = 3,
    TRAP_ELEMENT = 2,
    SPAWN_SELF_COLLISION_TYPE_init_spawnTableObject = 0xE,
    SPAWN_TARGET_COLLISION_TYPE_init_spawnTableObject = 0xF,
    SPAWN_HIT_MODIFIER_init_spawnTableObject = 3,
    SPAWN_HIT_EFFECT_init_spawnTableObject = 0xA,
    NO_HIT_PARAM = 0
};

/* Set up a spawn-table object from its table entry (selected by Param1): load its
 * sprite and animation, set its stats, and build its collision data, then run its
 * first update. If the collision allocation fails, free the object's memory and stop. */
static void init_spawn_table_object(BattleObject *object, u32 hit_param, u32 ram_pointer, u32 extra_value,
                                    u32 last_value) {
    const Rec_byte_80CF934 *table_entry = &byte_80CF934[object->Param1];
    object->ExtraWord60 = (uintptr_t)table_entry;
    object->Flags |= OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS_init_spawnTableObject,
                                   SPAWN_SPRITE_CATEGORY_init_spawnTableObject,
                                   SPAWN_SPRITE_INDEX_init_spawnTableObject, (ObjectHeader *)object);
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    /* Only one Param3 kind takes its animation from the table entry */
    u8 anim = 0;
    if (object->Param3 == PARAM3_USES_ENTRY_ANIM) {
        anim = table_entry->unk_00;
    }
    object->CurAnim = anim;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, anim);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    sprite_update_frame((ObjectHeader *)object);
    set_sprite_shadow_flags((ObjectHeader *)object);
    set_coordinates_from_panels(object);

    object->ZCoord = 0;
    object->FuturePanelXY = object->PanelXY;

    /* Trap entries have their own element */
    u8 element = 0;
    if (object->Param1 >= BATTLE_OBJECT_PARAM1_TRAP) {
        element = TRAP_ELEMENT;
    }
    object->Element = element;

    /* HP is the entry's value doubled; zero becomes 1 */
    u32 hp = table_entry->unk_02 << 1;
    if (hp == 0) {
        hp = 1;
    }
    object->HP = hp;
    object->MaxHP = hp;
    object->NameID = table_entry->unk_06;
    object->Timer = BATTLE_OBJECT_TIMER_TIMED_LIFETIME;

    /* Build the collision data; on failure free the object and stop */
    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }

    u32 frozen_self_flags = SPAWN_TARGET_COLLISION_TYPE_init_spawnTableObject;
    setup_collision_data_reporting_frozen_flags(collision, object, object,
                                                SPAWN_SELF_COLLISION_TYPE_init_spawnTableObject,
                                                SPAWN_TARGET_COLLISION_TYPE_init_spawnTableObject,
                                                SPAWN_HIT_MODIFIER_init_spawnTableObject, &frozen_self_flags);
    set_collision_hit_effect(object, SPAWN_HIT_EFFECT_init_spawnTableObject);
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    object->CurState = CUR_STATE_UPDATE;
    /* The first update works on the collision data that was just presented */
    update_battle_object_frame(object, hit_param, ram_pointer, extra_value, last_value);
}

/* Entry used by the object's state dispatcher, which supplies no hit parameter. */
void init_spawnTableObject_body(BattleObject *object, u32 ram_pointer, u32 extra_value,
                                u32 last_value) { /* replaced by the new collision data before the first update */
    init_spawn_table_object(object, NO_HIT_PARAM, ram_pointer, extra_value, last_value);
}

/* init_spawnTableObject(r5 = object, r4, r9, r11, r12) */
Next init_spawnTableObject(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    init_spawn_table_object(G(BattleObject, R5), R4, R9, R11, R12);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpawnTableObject_80CFA18 ── */
void object_applyCollisionHit(u32 savedR4, BattleObject *obj);
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
void spawn_collision_effect(BattleObject *object);
void count_down_object_timer(BattleObject *object);
u32 dispatch_battle_action(u32 table, u32 arg2, u32 arg3, u32 arg4, BattleObject *object, u32 arg9, u32 arg11,
                           u32 arg12);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
u32 present_collision_data(BattleObject *battle_object);

/* Per-frame update for a battle object: make it visible, run collision and
 * timer logic, dispatch its action handler, then refresh its sprite and
 * present its collision data. */
void update_battle_object_frame(BattleObject *battle_object, u32 hit_param, u32 ram_pointer, u32 context_value,
                                u32 extra_value) {
    battle_object->Flags |= OBJECT_FLAG_VISIBLE;

    clear_final_palette((ObjectHeader *)battle_object);
    object_applyCollisionHit(hit_param, battle_object);
    spawn_collision_effect(battle_object);
    count_down_object_timer(battle_object);

    /* Run the current action's handler from this object's action table. The
     * two zero arguments are scratch values with no meaning at this point. */
    dispatch_battle_action(A_off_80CFA48, 0, 0, hit_param, battle_object, ram_pointer, context_value, extra_value);

    /* No earlier palette record, frame data or carry/overflow state to hand on. */
    update_object_sprite_frame(battle_object, 0, 0, 0);

    present_collision_data(battle_object);
}

/* battleObject_updateSpawnTableObject_80CFA18: r2 r4 r5 r8 r9 r10 r11 r12 lr -> r5 r8 r9 r10 r11 r12 */
Next battleObject_updateSpawnTableObject_80CFA18(void) {
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    update_battle_object_frame(G(BattleObject, R5), R4, R9, R11, R12);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_attackPanelCheckStep ── */
u32 battleObject_dropOntoPanelTick(BattleObject *obj);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_object_attackPanelCheckStep(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_object_attackPanelCheckStep(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* object_attackPanelCheckStep: 080CFA6C-080CFAC0 THUMB, bn6f asm31.s:55538 */

enum {
    PARAM3_WAIT_FOR_ATTACK_FRAME = 0,
    PARAM3_DROP_ONTO_PANEL = 2,
    ATTACK_FRAME_ATTR_BIT = 0x80, /* sprite frame attribute that lets the attack go on */
    ATTACK_PANEL_REQUIRED_FLAGS = 0x10,
    ATTACK_PANEL_FORBIDDEN_FLAGS = 0xF880080,
};

/* One step of an attack's panel check. */
static void attack_panel_check_step(BattleObject *obj) {
    u32 mode = obj->Param3;

    /* Dropping objects are handled entirely by the drop tick. */
    if (mode == PARAM3_DROP_ONTO_PANEL) {
        battleObject_dropOntoPanelTick(obj);
        return;
    }

    /* Wait until the sprite reaches a frame with the attack attribute. */
    if (mode == PARAM3_WAIT_FOR_ATTACK_FRAME) {
        u32 frame_attr = call_sprite_getFrameParameters_object_attackPanelCheckStep((ObjectHeader *)obj);
        if ((frame_attr & ATTACK_FRAME_ATTR_BIT) == 0) {
            return;
        }
    }

    /* Check the panel the object is on. */
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    PanelCheckResult_object_checkPanelParameters check =
        check_panel_flags(panel_x, panel_y, ATTACK_PANEL_REQUIRED_FLAGS, ATTACK_PANEL_FORBIDDEN_FLAGS);

    /* Unusable panel: go back to the enter action. */
    if (check.result == 0) {
        obj->CurAction = CUR_ACTION_ENTER;
        obj->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    /* Usable panel: take the animation from the extra vars, set the collision
     * region, clear the object flag and move on to the delay action. */
    u8 *extra_vars = obj->ExtraBytes60;
    obj->CurAnim = *extra_vars;
    call_object_setCollisionRegion_object_attackPanelCheckStep(1, obj);

    obj->Flags &= ~OBJECT_FLAG_PAUSE_UPDATE;
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next object_attackPanelCheckStep(void) {
    attack_panel_check_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dropOntoPanelTick_80CFAC0 ── */
u32 check_current_panel_solid(BattleObject *obj);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 isSolid;
} call_object_isCurrentPanelSolid_result_battleObject_dropOntoPanelTick_80CFAC0;
/* generated wrapper: object_isCurrentPanelSolid calls its typed function check_current_panel_solid directly (C values, no guest registers) */
static inline call_object_isCurrentPanelSolid_result_battleObject_dropOntoPanelTick_80CFAC0
call_object_isCurrentPanelSolid_battleObject_dropOntoPanelTick_80CFAC0(BattleObject *r5) {
    u32 value0 = check_current_panel_solid(r5);
    return (call_object_isCurrentPanelSolid_result_battleObject_dropOntoPanelTick_80CFAC0){value0};
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_battleObject_dropOntoPanelTick_80CFAC0(u32 magnitude,
                                                                                             u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battleObject_dropOntoPanelTick_80CFAC0(u32 region,
                                                                                         BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_dropOntoPanelTick_80CFAC0(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_battleObject_dropOntoPanelTick_80CFAC0(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

#define DROP_GRAVITY 0xFFFFC000u /* per-frame Z velocity change (-0x4000) */

enum {
    DROP_START_Z_battleObject_dropOntoPanelTick_80CFAC0 = 0xA0 << 16, /* height the object is dropped from */
    ACTION_FALL_THROUGH = 2,                                          /* action: the panel below is not solid */
    ACTION_LANDED_battleObject_dropOntoPanelTick_80CFAC0 = 8,         /* action: after touching down */
    LANDING_SHAKE_MAGNITUDE = 1,
    LANDING_SHAKE_FRAMES = 0x14,
    LANDING_COLLISION_REGION = 1,
    LANDING_SOUND_battleObject_dropOntoPanelTick_80CFAC0 = 0xC0
};

/* True when a + b (as s32) overflowed, given sum = a + b. */
static bool add_overflows_s32(u32 a, u32 b, u32 sum) {
    return ((a ^ sum) & (b ^ sum)) >> 31;
}

u32 battleObject_dropOntoPanelTick(BattleObject *obj) {
    /* First tick: start the drop from the top with the animation from ExtraVars. */
    if (obj->PhaseInitialized == 0) {
        u8 anim = *obj->ExtraBytes60;
        obj->CurAnim = anim;
        obj->ZVelocity = 0;
        obj->ZCoord = DROP_START_Z_battleObject_dropOntoPanelTick_80CFAC0;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Apply gravity to the fall speed, then move the object down by it. */
    u32 zVelocity = obj->ZVelocity + DROP_GRAVITY;
    obj->ZVelocity = zVelocity;
    u32 zBefore = obj->ZCoord;
    u32 z = zBefore + zVelocity;
    obj->ZCoord = z;

    /* Signed "greater than zero" of the sum: nonzero, and its sign bit agrees
     * with the overflow of the addition. The overflow matters when the sum wraps. */
    bool overflowed = add_overflows_s32(zBefore, zVelocity, z);
    bool negative = (z >> 31) != 0;
    bool aboveGround = (z != 0) && (negative == overflowed);

    if (!aboveGround) {
        if (call_object_isCurrentPanelSolid_battleObject_dropOntoPanelTick_80CFAC0(obj).isSolid != 0) {
            /* Landed on a solid panel: shake the screen, stop falling, play the impact. */
            u32 soundParam = call_camera_initShakeEffect_80302a8_battleObject_dropOntoPanelTick_80CFAC0(
                LANDING_SHAKE_MAGNITUDE, LANDING_SHAKE_FRAMES);
            obj->ZCoord = 0;
            call_object_setCollisionRegion_battleObject_dropOntoPanelTick_80CFAC0(LANDING_COLLISION_REGION, obj);
            call_PlaySoundEffect_battleObject_dropOntoPanelTick_80CFAC0(
                LANDING_SOUND_battleObject_dropOntoPanelTick_80CFAC0, soundParam);
            obj->CurAction = ACTION_LANDED_battleObject_dropOntoPanelTick_80CFAC0;
            obj->CurPhaseAndPhaseInitialized = 0;
        } else {
            /* Panel is not solid: switch to the fall-through action. */
            obj->CurAction = ACTION_FALL_THROUGH;
            obj->CurPhaseAndPhaseInitialized = 0;
        }
    }

    /* Highlight the panel under the object (all paths end here). */
    return call_object_highlightPanel_battleObject_dropOntoPanelTick_80CFAC0(obj->PanelX, obj->PanelY);
}

Next battleObject_dropOntoPanelTick_80CFAC0(void) {
    battleObject_dropOntoPanelTick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_actionNoop_80CFB28 ── */
/* Empty stub: does nothing in the original game. */
static void do_nothing_80CFB28(void) {
}

/* battleObject_actionNoop_80CFB28() */
Next battleObject_actionNoop_80CFB28(void) {
    do_nothing_80CFB28();
    RETURN_TO_CALLER();
}

/* ── battle_objectRunDestroyStep_80CFB2C ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut);
u32 get_object_flags2(BattleObject *object_addr);
void spawn_with_object_attrs(u32 attrs, BattleObject *object);
BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
VarianceResult add_random_variance_to_two_coords(u32 x, u32 y, u32 mask, u32 kept_a, u32 kept_b, u32 kept_c,
                                                 u32 kept_d);
u32 spawn_type4_object38(u32 arg1, u32 arg2, u32 arg3, u32 arg4);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    FLAG2_SPECIAL_DESTROY = 0x8000, /* when clear: the normal explosion */
    FLAG2_SHATTER = 0x300000,       /* destroyed through spawn attributes */
    EXPLOSION_BURST_COUNT = 2,
    EXPLOSION_BURST_JITTER_MASK = 0xF,                                        /* random scatter range of a burst */
    EXPLOSION_EFFECT_HEIGHT_battle_objectRunDestroyStep_80CFB2C = 0x10 << 16, /* above the object, 16.16 fixed point */
    EXPLOSION_EFFECT_PARAMS_battle_objectRunDestroyStep_80CFB2C = 2,
    SHATTER_SPAWN_ATTRS = 4,
    BLINK_END_EFFECT_HEIGHT = 0xC << 16, /* above the object, 16.16 fixed point */
    BLINK_END_EFFECT_PARAMS = 0x14,
    BLINK_RUNNING_battle_objectRunDestroyStep_80CFB2C = 0,
    BLINK_TIMER_EXPIRED_battle_objectRunDestroyStep_80CFB2C = 1
};

/* Burst effects for a normal destroy: two type 4 objects scattered around the
 * object, one effect object above it, and the object's destroy sound. */
static void spawn_destroy_explosion(BattleObject *self) {
    u32 x = self->XCoord;
    u32 y = self->YCoord;
    u32 z = self->ZCoord;
    u32 burst_kind = self->BurstParams->BurstKind;

    /* Each burst jitters X and Z; Y and the kind are unchanged. */
    for (int i = 0; i < EXPLOSION_BURST_COUNT; i++) {
        VarianceResult jittered = add_random_variance_to_two_coords(x, z, EXPLOSION_BURST_JITTER_MASK, 0, 0, 0, 0);
        spawn_type4_object38(jittered.x, y, jittered.y, burst_kind);
    }

    x = self->XCoord;
    y = self->YCoord;
    z = self->ZCoord;
    spawn_effect_object_0(x, y, z + EXPLOSION_EFFECT_HEIGHT_battle_objectRunDestroyStep_80CFB2C,
                          EXPLOSION_EFFECT_PARAMS_battle_objectRunDestroyStep_80CFB2C);

    u32 sound = self->BurstParams->DestroySound;
    /* The sound call's second argument is the Y coordinate given to the effect spawn. */
    play_sound_effect(sound, y);
}

/* Destroy a battle object: release its collision, panel reservation and list entry, play the matching
 * destroy effect, then hide it and switch it to the destroy state. While the blink animation is still
 * running, the state is left alone. */
static void destroy_battle_object_sub_80CFB2C(BattleObject *self) {
    u32 self_addr = (uintptr_t)self;

    clear_collision_region_object_clearCollisionRegion(self);
    remove_panel_reserve(self->FuturePanelX, self->FuturePanelY, self_addr);
    dispatch_destroy_events(self);

    u32 cleared_count;
    u32 last_entry;
    clear_battle_object_list(self_addr, &cleared_count, &last_entry);

    u32 flags = get_object_flags2(self);
    if (!(flags & FLAG2_SPECIAL_DESTROY)) {
        spawn_destroy_explosion(self);
    } else if (flags & FLAG2_SHATTER) {
        spawn_with_object_attrs(SHATTER_SPAWN_ATTRS, self);
    } else {
        BlinkResult_battle_objectDestroyBlinkStep blink = destroy_blink_step(flags, self);
        if (blink.state == BLINK_RUNNING_battle_objectRunDestroyStep_80CFB2C) {
            return; /* still blinking */
        }
        if (blink.state != BLINK_TIMER_EXPIRED_battle_objectRunDestroyStep_80CFB2C) {
            u32 x = self->XCoord;
            u32 y = self->YCoord;
            u32 z = self->ZCoord;
            spawn_effect_object_0(x, y, z + BLINK_END_EFFECT_HEIGHT, BLINK_END_EFFECT_PARAMS);
        }
    }

    /* Hide the object and enter the destroy state. */
    self->Flags &= ~OBJECT_FLAG_VISIBLE;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next battle_objectRunDestroyStep_80CFB2C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    destroy_battle_object_sub_80CFB2C(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnFieldPanelObject ── */
struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type);
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    FIELD_PANEL_OBJECT_ID = 0x59,    /* type 3 object index of the field panel object */
    FIELD_PANEL_HEADER_FLAGS = 0x10, /* header flag every field panel object gets */
    FIELD_PANEL_VARIANT_FLAG = 0x04, /* extra header flag of one variant */
    FIELD_PANEL_FLAGGED_VARIANT = 3  /* Param3 of the variant with the extra flag */
};

/* Spawn a field panel object on a panel, set its damage and header flags,
 * and register it as a field battle object for its alliance.
 * spawnZ and spawnParams are handed through to the object spawner.
 * Returns what registering the object returned; if no object could be spawned,
 * returns panelX, panelY and alliance unchanged. */
FieldPanelSpawnResult spawn_field_panel_object(u32 panelX, u32 panelY, u32 alliance, u32 spawnZ, u32 spawnParams,
                                               u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(FIELD_PANEL_OBJECT_ID, panelY, alliance, spawnZ, spawnParams);
    if (spawned.object == NULL) {
        return (FieldPanelSpawnResult){panelX, panelY, alliance};
    }

    BattleObject *object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Alliance = alliance;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    u32 newFlags = FIELD_PANEL_HEADER_FLAGS;
    if (object->Param3 == FIELD_PANEL_FLAGGED_VARIANT) {
        newFlags = FIELD_PANEL_HEADER_FLAGS | FIELD_PANEL_VARIANT_FLAG;
    }
    object->Flags |= newFlags;

    struct BattleSlotResult registered = place_battle_object(spawned.object, alliance, object->Param2);
    return (FieldPanelSpawnResult){registered.address, registered.displaced_object, registered.spare_value};
}

/* battle_spawnFieldPanelObject(r0 = panel X, r1 = panel Y, r2 = alliance, r3, r4 = spawn params,
 * r6 = damage) -> r1, r2, r3. The caller's r5 is kept across the spawn. */
Next battle_spawnFieldPanelObject(void) {
    u32 callerR5 = R5;
    FieldPanelSpawnResult result = spawn_field_panel_object(R0, R1, R2, R3, R4, R6);
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R5 = callerR5;
    RETURN_TO_CALLER();
}

/* ── t3_0x5a_80CFC08 ── */
/*
 * t3_0x5a_80CFC08: Per-frame state dispatcher for a timed battle object: runs its spawn setup, its
 * timed-destroy handler, or its release step based on state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080CFC08-080CFC28 THUMB, bn6f asm31.s:55764). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t3_0x5a_80CFC08_typed) */
static Next L_t3_0x5a_80CFC08(void) {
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
L_080CFC08:;
    /* 080CFC08: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080CFC0A: ldr r1, off_80CFC18 // =off_80CFC1C */
    r1 = A_off_80CFC1C;
    /* 080CFC0C: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080CFC0E: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080CFC10: mov lr, pc */
    lr = 0x80CFC14;
    /* 080CFC12: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80CFC14, 0)) {
            RET_MISMATCH(0x80CFC14);
        }
    }
    /* 080CFC14: pop {pc} */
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
static u32 t3_0x5a_80CFC08_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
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
    run(L_t3_0x5a_80CFC08);
    LR = return_address;
    return R0;
}

/*
 * t3_0x5a_80CFC08(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t3_0x5a_80CFC08(void) {
    R0 = t3_0x5a_80CFC08_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_objectInitSpawnState ── */
/*
 * battle_objectInitSpawnState: Spawn-time setup for a battle object: sets 100/8-frame timers, allocates and
 * configures collision data, plays sound 0xAD, and advances to the UPDATE state phase.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080CFC28-080CFC5E THUMB, bn6f asm31.s:55786). Contract: inputs r4 r5 r7 r8 r10 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 r8 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectInitSpawnState_typed) */
static Next L_battle_objectInitSpawnState(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR;
L_080CFC28:;
    /* 080CFC28: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080CFC2A: mov r0, #0x64 */
    r0 = 0x64;
    /* 080CFC2C: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080CFC2E: mov r0, #8 */
    r0 = 8;
    /* 080CFC30: strh r0, [r5,#oBattleObject_Timer2] */
    ST16(r5 + oBattleObject_Timer2, r0);
    /* 080CFC32: bl object_createCollisionData */
    {
        SYNC_SNAP(R5) LR = (u32)0x80CFC36 | 1u;
        CALL_LEAF(object_createCollisionData, 0x80CFC36);
        SYNC_CHECK(0x80CFC36, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80CFC36);
    }
    /* 080CFC36: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080CFC58;
    }
    /* 080CFC38: beq loc_80CFC58 */
    /* 080CFC3A: mov r1, #0x1b */
    r1 = 0x1B;
    /* 080CFC3C: mov r2, #0 */
    r2 = 0;
    /* 080CFC3E: mov r3, #0 */
    r3 = 0;
    /* 080CFC40: bl object_setupCollisionData */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R5) LR = (u32)0x80CFC44 | 1u;
        CALL_LEAF(object_setupCollisionData, 0x80CFC44);
        SYNC_CHECK(0x80CFC44, R5);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80CFC44);
    }
    /* 080CFC44: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R5) LR = (u32)0x80CFC48 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80CFC48);
        SYNC_CHECK(0x80CFC48, R2, R3, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80CFC48);
    }
    /* 080CFC48: mov r0, #0xad */
    r0 = 0xAD;
    /* 080CFC4A: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R3, R5) LR = (u32)0x80CFC4E | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80CFC4E);
        SYNC_CHECK(0x80CFC4E, R1, R2, R3, R5);
        lr = LR;
        RET_ASSERT(0x80CFC4E);
    }
    /* 080CFC4E: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    /* 080CFC50: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
    /* 080CFC52: bl battle_objectTimedDestroyHandler */
    {
        SYNC_SNAP(R5) LR = (u32)0x80CFC56 | 1u;
        CALL_LEAF(battle_objectTimedDestroyHandler, 0x80CFC56);
        SYNC_CHECK(0x80CFC56, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80CFC56);
    }
    /* 080CFC56: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080CFC58:;
    /* 080CFC58: bl object_freeMemory */
    {
        SYNC_SNAP(R5) LR = (u32)0x80CFC5C | 1u;
        CALL_LEAF(object_freeMemory, 0x80CFC5C);
        SYNC_CHECK(0x80CFC5C, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80CFC5C);
    }
    /* 080CFC5C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r7, r8, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_objectInitSpawnState_typed(u32 a4, u32 battle_object, u32 a7, u32 a8) {
    R4 = a4;
    R5 = battle_object;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_objectInitSpawnState);
    LR = return_address;
    return R0;
}

/*
 * battle_objectInitSpawnState(r4 = a4, r5 = battle_object, r7 = a7, r8 = a8) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r10 lr) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_objectInitSpawnState(void) {
    R0 = battle_objectInitSpawnState_typed(R4, R5, R7, R8);
    return DONE;
}

/* ── battle_objectTimedDestroyHandler ── */
/*
 * battle_objectTimedDestroyHandler: Per-frame handler that removes an object's collision data, runs battle_spawnObj3AAtRandomSidePoint_80CFCA8
 * every 8 frames via oBattleObject_Timer2, and when oBattleObject_Timer expires sets collision region 0x80,
 * clears ExtraVars[0] if present, transitions to CUR_STATE_DESTROY, then refreshes present-frame collision
 * state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080CFC5E-080CFC96 THUMB, bn6f asm31.s:55816). Contract: inputs r4 r5 r7 r8 r10 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 r8 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectTimedDestroyHandler_typed) */
static Next L_battle_objectTimedDestroyHandler(void) {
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
L_080CFC5E:;
    /* 080CFC5E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080CFC60: bl object_removeCollisionData */
    {
        SYNC_SNAP(R5) LR = (u32)0x80CFC64 | 1u;
        CALL_LEAF(object_removeCollisionData, 0x80CFC64);
        SYNC_CHECK(0x80CFC64, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80CFC64);
    }
    /* 080CFC64: ldrh r0, [r5,#oBattleObject_Timer2] */
    r0 = LD16(r5 + oBattleObject_Timer2);
    /* 080CFC66: sub r0, #1 */
    r0 = r0 - 1;
    nz = r0;
    /* 080CFC68: strh r0, [r5,#oBattleObject_Timer2] */
    ST16(r5 + oBattleObject_Timer2, r0);
    /* 080CFC6A: bne loc_80CFC74 */
    if (COND_NE) {
        goto L_080CFC74;
    }
    /* 080CFC6C: bl battle_spawnObj3AAtRandomSidePoint_80CFCA8 */
    {
        SYNC_SNAP(R5) LR = (u32)0x80CFC70 | 1u;
        CALL_LEAF(battle_spawnObj3AAtRandomSidePoint_80CFCA8, 0x80CFC70);
        SYNC_CHECK(0x80CFC70, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80CFC70);
    }
    /* 080CFC70: mov r0, #8 */
    r0 = 8;
    /* 080CFC72: strh r0, [r5,#oBattleObject_Timer2] */
    ST16(r5 + oBattleObject_Timer2, r0);
L_080CFC74:;
    /* 080CFC74: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080CFC76: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080CFC78: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080CFC7A: bne loc_80CFC90 */
    if (COND_NE) {
        goto L_080CFC90;
    }
    /* 080CFC7C: mov r0, #0x80 */
    r0 = 0x80;
    nz = r0;
    /* 080CFC7E: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80CFC82 | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x80CFC82);
        SYNC_CHECK(0x80CFC82, R5);
        lr = LR;
        RET_ASSERT(0x80CFC82);
    }
    /* 080CFC82: ldr r1, [r5,#oBattleObject_ExtraVars] */
    r1 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080CFC84: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080CFC8C;
    }
    /* 080CFC86: beq loc_80CFC8C */
    /* 080CFC88: mov r0, #0 */
    r0 = 0;
    /* 080CFC8A: strb r0, [r1] */
    ST8(r1, r0);
L_080CFC8C:;
    /* 080CFC8C: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    /* 080CFC8E: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080CFC90:;
    /* 080CFC90: bl object_presentCollisionData */
    {
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80CFC94 | 1u;
        CALL_LEAF(object_presentCollisionData, 0x80CFC94);
        SYNC_CHECK(0x80CFC94, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80CFC94);
    }
    /* 080CFC94: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r7, r8, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_objectTimedDestroyHandler_typed(u32 a4, u32 battle_object_pointer, u32 a7, u32 a8) {
    R4 = a4;
    R5 = battle_object_pointer;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_objectTimedDestroyHandler);
    LR = return_address;
    return R0;
}

/*
 * battle_objectTimedDestroyHandler(r4 = a4, r5 = battle_object_pointer, r7 = a7, r8 = a8) -> r0. The other
 * results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 lr) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_objectTimedDestroyHandler(void) {
    R0 = battle_objectTimedDestroyHandler_typed(R4, R5, R7, R8);
    return DONE;
}

/* ── object_release ── */
/*
 * object_release: Fully tears down a battle object: removes its collision data, frees its collision slot, and
 * releases its object memory slot.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080CFC96-080CFCA8 THUMB, bn6f asm31.s:55850). Contract: inputs r4 r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_release_typed) */
static Next L_object_release(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
L_080CFC96:;
    /* 080CFC96: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080CFC98: bl object_removeCollisionData */
    {
        SYNC_SNAP(R5) LR = (u32)0x80CFC9C | 1u;
        CALL_LEAF(object_removeCollisionData, 0x80CFC9C);
        SYNC_CHECK(0x80CFC9C, R5);
        lr = LR;
        RET_ASSERT(0x80CFC9C);
    }
    /* 080CFC9C: ldr r0, [r5,#oBattleObject_CollisionDataPtr] */
    r0 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080CFC9E: bl object_freeCollisionData */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80CFCA2 | 1u;
        CALL_LEAF(object_freeCollisionData, 0x80CFCA2);
        SYNC_CHECK(0x80CFCA2, R5);
        lr = LR;
        RET_ASSERT(0x80CFCA2);
    }
    /* 080CFCA2: bl object_freeMemory */
    {
        SYNC_SNAP(R5) LR = (u32)0x80CFCA6 | 1u;
        CALL_LEAF(object_freeMemory, 0x80CFCA6);
        SYNC_CHECK(0x80CFCA6, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80CFCA6);
    }
    /* 080CFCA6: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_release_typed(u32 a4, u32 a5, u32 a7) {
    R4 = a4;
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_object_release);
    LR = return_address;
    return R0;
}

/*
 * object_release(r4 = a4, r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next object_release(void) {
    R0 = object_release_typed(R4, R5, R7);
    return DONE;
}

/* ── battle_spawnObj3AAtRandomSidePoint_80CFCA8 ── */
/*
 * battle_spawnObj3AAtRandomSidePoint_80CFCA8: Proposed name: battleObject_spawnRandomOffsetEffect_80CFCA8. Picks a random horizontal offset
 * from the RNG, mirrors it by facing, and spawns an effect at that point near the object
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080CFCA8-080CFCD6 THUMB, bn6f asm31.s:55862). Contract: inputs r5 lr; outputs r1 r4 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80CFCA8_typed) */
static Next L_battle_spawnObj3AAtRandomSidePoint_80CFCA8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR;
    /* 080CFCA8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080CFCAA: bl GetRNG // () -> u32? */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x80CFCAE | 1u;
        CALL_LEAF(GetRNG, 0x80CFCAE);
        SYNC_CHECK(0x80CFCAE, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80CFCAE);
    }
    /* 080CFCAE: mov r1, #0x1f */
    r1 = 0x1F;
    /* 080CFCB0: and r1, r0 */
    r1 = r1 & r0;
    /* 080CFCB2: sub r1, #0x98 */
    r1 = r1 - 0x98;
    /* 080CFCB4: ldrb r2, [r5,#oBattleObject_Alliance] */
    r2 = LD8(r5 + oBattleObject_Alliance);
    /* 080CFCB6: ldrb r3, [r5,#oBattleObject_DirectionFlip] */
    r3 = LD8(r5 + oBattleObject_DirectionFlip);
    /* 080CFCB8: eor r2, r3 */
    r2 = r2 ^ r3;
    /* 080CFCBA: tst r2, r2 */
    if ((r2 & r2) == 0) {
        goto L_080CFCC2;
    }
    /* 080CFCBC: beq loc_80CFCC2 */
    /* 080CFCBE: add r1, #0x11 */
    r1 = r1 + 0x11;
    /* 080CFCC0: add r1, #0xff */
    r1 = r1 + 0xFF;
L_080CFCC2:;
    /* 080CFCC2: lsl r1, r1, #0x10 */
    r1 = (r1 << 16);
    /* 080CFCC4: lsr r0, r0, #0x19 */
    r0 = (r0 >> 25);
    /* 080CFCC6: sub r0, #0x40 */
    r0 = r0 - 0x40;
    /* 080CFCC8: lsl r2, r0, #0x10 */
    r2 = (r0 << 16);
    /* 080CFCCA: mov r3, #0x28 */
    r3 = 0x28;
    /* 080CFCCC: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080CFCCE: mov r4, #0 */
    r4 = 0;
    /* 080CFCD0: bl battle_spawnType4Obj3ACopyAllianceFlip_80E48F8 */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x80CFCD4 | 1u;
        CALL_LEAF(battle_spawnType4Obj3ACopyAllianceFlip_80E48F8, 0x80CFCD4);
        SYNC_CHECK(0x80CFCD4, R5);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80CFCD4);
    }
    /* 080CFCD4: pop {pc} */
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
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_80CFCA8_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_spawnObj3AAtRandomSidePoint_80CFCA8);
    LR = return_address;
}

/*
 * battle_spawnObj3AAtRandomSidePoint_80CFCA8(r5 = a5) -> nothing. The other results its contract lists (r1 r4 r5 r6 r7) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnObj3AAtRandomSidePoint_80CFCA8(void) {
    sub_80CFCA8_typed(R5);
    return DONE;
}

/* ── object_spawnType3Index5A_80CFCD6 ── */
/*
 * object_spawnType3Index5A_80CFCD6: Proposed name: battleObject_spawnChildCopyAlliance_80CFCD6. Spawns a type 3 child object that
 * inherits the parent's alliance and facing and takes an extra variable from the caller
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080CFCD6-080CFCF8 THUMB, bn6f asm31.s:55890). Contract: inputs r1 r2 r3 r4 r5 r7 lr; outputs c v r1 r2 r3 r5
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80CFCD6_typed) */
static Next L_object_spawnType3Index5A_80CFCD6(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080CFCD6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080CFCD8: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080CFCDA: mov r0, #0x5a */
    r0 = 0x5A;
    /* 080CFCDC: bl object_spawnType3 */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x80CFCE0 | 1u;
        CALL_LEAF(object_spawnType3, 0x80CFCE0);
        SYNC_CHECK(0x80CFCE0, R7);
        r1 = R1;
        r2 = R2;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80CFCE0);
    }
    /* 080CFCE0: mov r0, r5 */
    r0 = ADDS(r5, 0);
    nz = r0;
    /* 080CFCE2: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080CFCE4: beq locret_80CFCF4 */
    if (COND_EQ) {
        goto L_080CFCF4;
    }
    /* 080CFCE6: str r7, [r0,#oBattleObject_ExtraVars] */
    ST32(r0 + oBattleObject_ExtraVars, r7);
    /* 080CFCE8: ldrh r1, [r5,#oBattleObject_AllianceAndDirectionFlip] */
    r1 = LD16(r5 + oBattleObject_AllianceAndDirectionFlip);
    /* 080CFCEA: strh r1, [r0,#oBattleObject_AllianceAndDirectionFlip] */
    ST16(r0 + oBattleObject_AllianceAndDirectionFlip, r1);
    /* 080CFCEC: ldrb r2, [r0,#oObjectHeader_Flags] */
    r2 = LD8(r0);
    /* 080CFCEE: mov r1, #0x10 */
    r1 = 0x10;
    /* 080CFCF0: orr r2, r1 */
    r2 = r2 | r1;
    /* 080CFCF2: strb r2, [r0,#oObjectHeader_Flags] */
    ST8(r0, r2);
L_080CFCF4:;
    /* 080CFCF4: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r4, r5, r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80CFCD6_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a7) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_object_spawnType3Index5A_80CFCD6);
    LR = return_address;
}

/*
 * object_spawnType3Index5A_80CFCD6(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r7 = a7) -> nothing. The other results its contract
 * lists (c v r1 r2 r3 r5 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next object_spawnType3Index5A_80CFCD6(void) {
    sub_80CFCD6_typed(R1, R2, R3, R4, R5, R7);
    return DONE;
}

/* ── t3_0x5b_80CFCF8 ── */
void init_sprite_object_battle_initSpriteObjectState(BattleObject *object, BattleObject *object_addr);
void run_current_action_sub_80CFD64(BattleObject *object);
u32 release_battle_object_object_genericDestroy(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of this type-3 object: run the handler for its current state
 * (init, active or destroy), then advance its sprite.
 * The routine arguments are only used by the init handler. */
static void update_t3_object_0x5b(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_sprite_object_battle_initSpriteObjectState(object, object);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_sub_80CFD64(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        /* no other state exists in the table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x5b_80CFCF8(r5 = battle object) */
Next t3_0x5b_80CFCF8(void) {
    u32 object = R5;
    update_t3_object_0x5b(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteObjectState ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_current_action_sub_80CFD64(BattleObject *object);

enum {

    /* Which sprite this object loads, as sprite_load takes it */
    APPEAR_SPRITE_LOAD_FLAGS_battle_initSpriteObjectState = 0x80,
    APPEAR_SPRITE_CATEGORY_battle_initSpriteObjectState = 0x14,
    APPEAR_SPRITE_INDEX_battle_initSpriteObjectState = 0x1A,

    /* Sound effect played when the object appears */
    SOUND_EFFECT_OBJECT_APPEAR = 0xED
};

/* Set up a battle object's sprite: load it with no shadow, reset its animation, place it on its panel
 * facing the right way, play its appear sound, move it to the update state and run its current action.
 * object and object_addr are the same object. The routine arguments are not used here. */
void init_sprite_object_battle_initSpriteObjectState(BattleObject *object, BattleObject *object_addr) {
    load_object_sprite_sprite_load(APPEAR_SPRITE_LOAD_FLAGS_battle_initSpriteObjectState,
                                   APPEAR_SPRITE_CATEGORY_battle_initSpriteObjectState,
                                   APPEAR_SPRITE_INDEX_battle_initSpriteObjectState, (ObjectHeader *)object_addr);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object_addr);
    set_sprite_no_shadow((ObjectHeader *)object_addr);

    /* Reset the animation; CurAnimCopy = BATTLE_OBJ_ANIM_NONE differs from CurAnim */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    object->Flags &= ~OBJECT_FLAG_VISIBLE;

    set_coordinates_from_panels(object_addr);
    ObjectFlip facing = read_object_flip(object_addr);
    SpriteFlipResult flipped = set_sprite_flip_sprite_setFlip(facing.flipped, (uintptr_t)object_addr);

    /* the flip bits left by the sprite flip are the sound's second argument */
    play_sound_effect(SOUND_EFFECT_OBJECT_APPEAR, flipped.flip);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    run_current_action_sub_80CFD64(object_addr);
}

/* battle_initSpriteObjectState(object = R5); R4, R6 and R7 are preserved */
Next battle_initSpriteObjectState(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    init_sprite_object_battle_initSpriteObjectState(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runBlinkOrCollisionAction_80CFD64 ── */
BlinkResult_object_phaseHighlightPanelBlink phase_highlight_panel_blink(BattleObject *obj);
u32 spawn_collision_region_and_expire(BattleObject *obj);

/* Byte offsets into the action handler table. */
enum { ACTION_HIGHLIGHT_PANEL_BLINK = 0, ACTION_SPAWN_COLLISION_AND_EXPIRE = 4 };

/* Run the handler for the battle object's current action:
 * either the panel highlight blink phase, or spawning the collision region
 * and then expiring. CurAction is a byte offset into the handler table. */
void run_current_action_sub_80CFD64(BattleObject *object) {
    u32 action = object->CurAction; /* Action handler table */

    switch (action) {
    case ACTION_HIGHLIGHT_PANEL_BLINK:
        phase_highlight_panel_blink(object);
        break;
    case ACTION_SPAWN_COLLISION_AND_EXPIRE:
        /* the spawn handler also receives its own code address */
        spawn_collision_region_and_expire(object);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* battle_runBlinkOrCollisionAction_80CFD64(r5 = battle object) */
Next battle_runBlinkOrCollisionAction_80CFD64(void) {
    run_current_action_sub_80CFD64(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_phaseHighlightPanelBlink ── */
highlight_result highlight_panel(u32 panel, u32 arg1);

enum {
    BLINK_FRAMES = 10,      /* length of the phase */
    BLINK_NEXT_ACTION = 4,  /* CurAction entered when the timer runs out */
    BLINK_LIT_BIT = 1 << 2, /* timer bit that is set while the panel is lit */
};

/* Object phase: blink the highlight on the object's panel for a few frames,
 * then switch to the next action. Callers use nothing of the returned value,
 * so it is left zeroed. */
BlinkResult_object_phaseHighlightPanelBlink phase_highlight_panel_blink(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->Timer = BLINK_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left <= 0) {
        obj->CurAction = BLINK_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }

    /* the panel is lit for 4 frames out of every 8 */
    if (obj->Timer & BLINK_LIT_BIT) {
        highlight_panel(obj->PanelX, obj->PanelY);
    }

    return (BlinkResult_object_phaseHighlightPanelBlink){0};
}

Next object_phaseHighlightPanelBlink(void) {
    phase_highlight_panel_blink(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnCollisionRegionAndExpire ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 element, spawn_flags, spawn_config, template_obj, damage, region_colors;
} call_object_spawnCollisionRegion_result_battle_spawnCollisionRegionAndExpire;

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_spawnCollisionRegionAndExpire
call_object_spawnCollisionRegion_battle_spawnCollisionRegionAndExpire(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                      BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_spawnCollisionRegionAndExpire){
        region.panel_y, region.element, r4, (u32)(uintptr_t)region.template_object, r6, r7};
}

enum { COLLISION_REGION_SPAWN_FLAGS = 0x100000, COLLISION_REGION_SPAWN_CONFIG = 0x4050101 };

/* Spawn the collision region once, then destroy the object when its timer underflows. */
u32 spawn_collision_region_and_expire(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        u32 panelX = obj->PanelX;
        u32 panelY = obj->PanelY;
        u32 element = obj->Element;
        u32 damage = obj->DamageAndStaminaDamageCounterDisabler;
        u32 regionColors = obj->Param2;

        call_object_spawnCollisionRegion_battle_spawnCollisionRegionAndExpire(
            panelX, panelY, element, COLLISION_REGION_SPAWN_FLAGS, COLLISION_REGION_SPAWN_CONFIG, obj, damage,
            regionColors);

        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->CurAnim = 0;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
        obj->Timer = BATTLE_OBJECT_TIMER_COLLISION_EXPIRE;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Check for underflow before narrowing the countdown to the timer field. */
    u32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if ((s32)remaining < 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return CUR_STATE_DESTROY;
    }

    return remaining;
}

Next battle_spawnCollisionRegionAndExpire(void) {
    spawn_collision_region_and_expire(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject5b ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize_battle_spawnObject5b(BattleObject *object, u32 panelX, u32 panelY,
                                                                        u32 element, BattleObject *relatedObject,
                                                                        u32 damageCounterDisabler) {
    return basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { BATTLE_OBJECT_5B = 0x5B };

/* Spawn battle object 0x5B (a type 3 object) and, if a slot was free, initialize
 * it on the panel with the element, on behalf of the parent object.
 * Returns the initializer's result, or panel_x if nothing spawned. */
u32 spawn_battle_object_5b(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                           u32 damage_counter_disabler) {
    SpawnedBattleObject spawned = spawn_type3(BATTLE_OBJECT_5B, panel_y, element, spawn_z, spawn_params);

    if (spawned.object == 0) {
        return panel_x;
    }

    BattleObject *new_object = spawned.object;

    return call_BasicBattleObjectInitialize_battle_spawnObject5b(new_object, panel_x, panel_y, element, parent,
                                                                 damage_counter_disabler);
}

Next battle_spawnObject5b(void) {
    u32 element = R2, parent = R5;
    R1 = spawn_battle_object_5b(R0, R1, element, R3, R4, G(BattleObject, parent), R6);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_sweepFireHitForward_80CFE08 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
u32 spawn_object5b_on_flagged_panels_with_checked_index(u32 checkX, u32 spawnX, u32 arg2, u32 arg3, u32 arg4,
                                                        BattleObject *object, u32 arg6, u32 *r1_out,
                                                        u32 *checked_index);

/* The second spawn column trails the hit column, advancing only while fewer than this many steps were taken. */
enum { FIRE_HIT_TRAIL_STEPS = 3 };

/* Sweeps the fire hit column by column from the panel in front of the object, until a spawn succeeds
 * or the column leaves the field. Returns the second value handed back by the last step: the row from
 * the grid check when the sweep leaves the field, else the second result of the spawn routine.
 * checked_index receives the index of the last panel looked up; left alone when there is none. */
u32 spawn_fire_hit_line(BattleObject *object, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4, u32 spawnArg6,
                        u32 *checked_index) {
    u32 direction = front_direction_of(object).facing_multiplier;
    u32 panelX = direction + object->PanelX;
    u32 trailX = panelX;
    s32 steps = 0;

    for (;;) {
        u32 panelY = object->PanelY;
        PanelOnGrid panel = panel_on_grid(panelX, panelY);
        if (panel.valid == 0) {
            return panel.row;
        }

        u32 secondResult;
        u32 spawnedCount = spawn_object5b_on_flagged_panels_with_checked_index(
            panelX, trailX, spawnArg2, spawnArg3, spawnArg4, object, spawnArg6, &secondResult, checked_index);
        if (spawnedCount != 0) {
            return secondResult;
        }

        panelX += direction;
        steps++;
        if (steps < FIRE_HIT_TRAIL_STEPS) {
            trailX += direction;
        }
    }
}

Next battle_sweepFireHitForward_80CFE08(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R1 = spawn_fire_hit_line(G(BattleObject, R5), R2, R3, R4, R6, &R3);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject5bOnFlaggedPanels ── */
u32 spawn_battle_object_5b(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                           u32 damage_counter_disabler);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelQuery query_panel(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_spawnObject5bOnFlaggedPanels(u32 object, u32 extra,
                                                                                     u32 *checked_index) {
    PanelQuery panel_query = query_panel(object, extra);
    *checked_index = panel_query.checkedIndex;
    return panel_query.lookup.flags;
}

enum { FIRST_PANEL_Y = 1, LAST_PANEL_Y = 3 };

/* Walk the three panel rows of column checkX and spawn battle object 0x5B in column spawnX for each
 * row whose panel has the flag picked by the object's alliance. Returns how many were spawned.
 * *lastValue receives the flag mask if the last row was skipped, or the spawn's result if it spawned.
 * *checked_index receives the index checked by the last panel lookup, or the element if the last row spawned. */
u32 spawn_object5b_on_flagged_panels_with_checked_index(u32 checkX, u32 spawnX, u32 element, u32 spawnZ,
                                                        u32 spawnParams, BattleObject *object,
                                                        u32 damageCounterDisabler, u32 *lastValue, u32 *checked_index) {
    u32 alliance = object->Alliance;
    u32 panelFlagMask = off_80CFEB8[alliance];
    u32 spawnCount = 0;

    for (s32 panelY = FIRST_PANEL_Y; panelY <= LAST_PANEL_Y; panelY++) {
        u32 panelFlags =
            call_object_getPanelParameters_battle_spawnObject5bOnFlaggedPanels(checkX, panelY, checked_index);

        if (panelFlags & panelFlagMask) {
            *lastValue =
                spawn_battle_object_5b(spawnX, panelY, element, spawnZ, spawnParams, object, damageCounterDisabler);
            *checked_index = element;
            spawnCount++;
        } else {
            *lastValue = panelFlagMask;
        }
    }

    return spawnCount;
}

/* The same for callers that do not need checked_index. */
u32 spawn_object5b_on_flagged_panels(u32 checkX, u32 spawnX, u32 element, u32 spawnZ, u32 spawnParams,
                                     BattleObject *object, u32 damageCounterDisabler, u32 *lastValue) {
    u32 checked_index = 0;
    return spawn_object5b_on_flagged_panels_with_checked_index(checkX, spawnX, element, spawnZ, spawnParams, object,
                                                               damageCounterDisabler, lastValue, &checked_index);
}

/* battle_spawnObject5bOnFlaggedPanels(r0 = column to check, r1 = column to spawn at,
 * r2, r3, r4, r6 = spawn parameters, r5 = battle object) -> r0 = number spawned */
Next battle_spawnObject5bOnFlaggedPanels(void) {
    u32 object = R5;
    u32 lastValue;
    R0 = spawn_object5b_on_flagged_panels_with_checked_index(R0, R1, R2, R3, R4, G(BattleObject, object), R6,
                                                             &lastValue, &R3);
    R1 = lastValue;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── t3_0x5c_80CFEC4 ── */
void init_panel_spawn(BattleObject *obj);
void update_battle_object_sub_80CFF62(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame entry of type-3 object 0x5C: run the handler for its current state.
 * The carried_* values are not used here; they are handed on to the handlers as this
 * object's caller left them. */
static void run_object_state_t3_0x5c_80CFEC4(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_spawn(object);
        break;
    case CUR_STATE_UPDATE: /* state panel middle */
        update_battle_object_sub_80CFF62(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* no handler: a state past the table is out of domain */
        break;
    }
}

/* t3_0x5c_80CFEC4(r5 = battle object) */
Next t3_0x5c_80CFEC4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    run_object_state_t3_0x5c_80CFEC4(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_initPanelSpawn ── */
BattleOverResult check_battle_over(void);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
FrontDirection front_direction_of(BattleObject *obj);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void update_battle_object_sub_80CFF62(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    SPAWN_SPRITE_LOAD_FLAGS_object_initPanelSpawn = 0x80,
    SPAWN_SPRITE_CATEGORY_object_initPanelSpawn = 0xC,
    SPAWN_SPRITE_INDEX_object_initPanelSpawn = 0x2F,
    SPAWN_SELF_COLLISION_TYPE_object_initPanelSpawn = 0x1C,
    SPAWN_TARGET_COLLISION_TYPE_object_initPanelSpawn = 5
};

/* Starting height, and X distance from the spawn panel (16.16 fixed point). */
#define SPAWN_START_DISTANCE (0xB4 << 16)

/* First update of an object that spawns on a panel: load its sprite, place it relative to
 * the panel, set up its collision, then go to the update state. The object is freed instead
 * if the battle is over, the panel is invalid or no collision data is available.
 * The incoming and carried words are only handed on to the first update. */
static void spawn_object_on_panel(BattleObject *obj) {
    if (check_battle_over().result == 0 && check_current_panel(obj).resultX != 0) {
        /* sprite without a shadow */
        ObjectHeader *header = (ObjectHeader *)obj;
        load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS_object_initPanelSpawn,
                                       SPAWN_SPRITE_CATEGORY_object_initPanelSpawn,
                                       SPAWN_SPRITE_INDEX_object_initPanelSpawn, header);
        load_sprite_animation_data_sprite_loadAnimationData(header);
        set_sprite_no_shadow(header);

        obj->CurAnim = 0;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

        /* start high up and off to the side opposite the facing direction */
        PanelPos_object_getCoordinatesForPanels panel = panel_to_screen_coords(obj->PanelX, obj->PanelY);
        obj->YCoord = panel.y;
        u32 back_direction = 0 - front_direction_of(obj).facing_multiplier;
        obj->ZCoord = SPAWN_START_DISTANCE;
        obj->XCoord = panel.x + SPAWN_START_DISTANCE * back_direction;

        set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

        CollisionData *collision = create_collision_data(obj).data;
        if (collision != NULL) {
            u32 frozen_self_flags = SPAWN_TARGET_COLLISION_TYPE_object_initPanelSpawn;
            setup_collision_data_reporting_frozen_flags(
                collision, obj, obj, SPAWN_SELF_COLLISION_TYPE_object_initPanelSpawn,
                SPAWN_TARGET_COLLISION_TYPE_object_initPanelSpawn, obj->Param1, &frozen_self_flags);
            clear_collision_region_object_clearCollisionRegion(obj);
            present_collision_data(obj);

            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
            /* run the first update right away, with the object's new collision data */
            update_battle_object_sub_80CFF62(obj);
            return;
        }
    }
    release_battle_object_memory(obj);
}

/* Panel spawn for direct C callers: the first update gets zero for the incoming words, which
 * they do not supply. The carried collision data is not needed, since the object gets its own. */
void init_panel_spawn(BattleObject *obj) {
    spawn_object_on_panel(obj);
}

/* object_initPanelSpawn(r5 = battle object); output registers and flags are left by the callees */
Next object_initPanelSpawn(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    spawn_object_on_panel(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runPanelMiddleState_80CFF62 ── */
void start_timed_action(BattleObject *battle_object);
u32 step_dive_descent(BattleObject *obj, u32 sound_param);
u32 advance_action_timer(BattleObject *obj, u32 region_byte);
TimerTickResult_sub_80D0044 tick_object_timer(Rec_tick_object_timer_object *object, u32 aux_in);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
BattleOverResult check_battle_over(void);
u32 present_collision_data(BattleObject *battle_object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* CurAction values (byte offsets into the handler table) */
enum { DIVE_START = 0, DIVE_DESCEND = 4, DIVE_LAND = 8, DIVE_BLINK_AWAY = 0xC };

static void run_dive_action(BattleObject *object) {
    switch (object->CurAction) {
    case DIVE_START:
        start_timed_action(object);
        break;
    case DIVE_DESCEND:
        step_dive_descent(object, 0);
        break;
    case DIVE_LAND:
        advance_action_timer(object, 0);
        break;
    case DIVE_BLINK_AWAY:
        tick_object_timer((Rec_tick_object_timer_object *)object, 0);
        break;
    default: /* past the handler table */
        break;
    }
}

/* Per-frame update of a diving object: take its collision off the panels, run its current action, advance
 * its sprite and put the collision back. A hit takes its collision region away; the end of the battle
 * destroys it. */
void update_battle_object_sub_80CFF62(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }
    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurState = CUR_STATE_DESTROY;
        return;
    }
    run_dive_action(object);
    update_object_sprite_object_updateSprite(object);
    present_collision_data(object);
}

/* battleObject_runPanelMiddleState_80CFF62(r5 = battle object) */
Next battleObject_runPanelMiddleState_80CFF62(void) {
    update_battle_object_sub_80CFF62(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_restartPanelActionTimer_80CFFB0 ── */
enum {
    CUR_ACTION_80CFFB0 = 4,   /* action the object switches to */
    ACTION_TIMER_80CFFB0 = 15 /* frames loaded into the object's timer */
};

/* Switch the battle object to action 4 with a 15-frame timer. */
void start_timed_action(BattleObject *battle_object) {
    battle_object->Timer = ACTION_TIMER_80CFFB0;
    battle_object->CurAction = CUR_ACTION_80CFFB0;
}

Next battleObject_restartPanelActionTimer_80CFFB0(void) {
    start_timed_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_stepDiveDescent ── */
highlight_result highlight_panel(u32 panel, u32 arg1);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_object_stepDiveDescent(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_stepDiveDescent(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum {
    DIVE_SPAWN_TIMER = 7,   /* timer value at which the dive effect appears */
    DIVE_EFFECT_PARAMS = 2, /* parameters of the effect object spawned mid-dive */
    DIVE_STEP = 0xC0000,    /* per-frame descent and forward movement */
    DIVE_LAND_SOUND = 0x97,
    DIVE_NEXT_ACTION = 8,
    DIVE_NEXT_TIMER = 0x1E
};

/* One frame of a diving object's descent: highlight its panel, move it down and
 * forward, and switch to the next action once the timer runs out.
 * Returns the collision data pointer on landing, else the forward step taken. */
u32 step_dive_descent(BattleObject *obj, u32 sound_param) {
    highlight_panel(obj->PanelX, obj->PanelY);

    if (obj->Timer == DIVE_SPAWN_TIMER) {
        obj->CurAnim = 0;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* force the animation to reload */
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        /* effect at the object's position */
        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, DIVE_EFFECT_PARAMS);
    }

    if (obj->Timer-- == 0) {
        /* landed */
        obj->CurAnim = 1;
        call_object_setCollisionRegion_object_stepDiveDescent(1, obj);
        u32 collisionData = (uintptr_t)obj->CollisionDataPtr;
        play_sound_effect(DIVE_LAND_SOUND, sound_param);
        obj->CurAction = DIVE_NEXT_ACTION;
        obj->Timer = DIVE_NEXT_TIMER;
        play_sound_effect(DIVE_LAND_SOUND, sound_param);
        return collisionData;
    }

    /* still diving: drop and advance in the facing direction */
    u32 direction = call_object_getFrontDirection_object_stepDiveDescent(obj);
    obj->ZCoord -= DIVE_STEP;

    u32 stepX = DIVE_STEP * direction;
    obj->XCoord += stepX;
    return stepX;
}

/* object_stepDiveDescent(r5 = battle object) */
Next object_stepDiveDescent(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    step_dive_descent(G(BattleObject, R5), R2);
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── object_advanceActionTimer ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    CLEAR_COLLISION_TICK = 0x1C, /* timer value at which the collision region is removed */
    NEXT_ACTION_TIMER = 0x14,    /* timer for the following action (Timer2 becomes 0) */
    NEXT_SCRIPTED_ACTION = 0x0C, /* action number the object moves to when its timer expires */
};

/* Count the object's action timer down by one frame, moving on to the next action when it runs out.
 * Returns region_byte as passed in, or 0 on the frame the collision region is cleared. */
u32 advance_action_timer(BattleObject *obj, u32 region_byte) {
    if (obj->Timer == CLEAR_COLLISION_TICK) {
        clear_collision_region_object_clearCollisionRegion(obj);
        region_byte = 0;
    }

    /* the timer is read again after the collision region has been cleared */
    if (--obj->Timer == 0) {
        obj->TimerAndTimer2 = NEXT_ACTION_TIMER;
        obj->CurAction = NEXT_SCRIPTED_ACTION;
    }
    return region_byte;
}

Next object_advanceActionTimer(void) {
    advance_action_timer(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_object_tickTimerToggleFlag2ThenDestroy_80D0044 ── */
/* Bit 1 of an object's header flags, which mirrors bit 1 of the countdown timer. */
#define OBJECT_FLAG_TIMER_BIT (1u << 1)
/* Bit 1 of the timer, tested after each decrement. */
#define TIMER_BIT1_MASK (1u << 1)

/* Result of one timer tick. */

/* Count down an object's timer. When it reaches zero, the object switches to its
 * destroy state. Otherwise bit 1 of the remaining time is copied into bit 1 of the
 * object's header flags. Other files call this function directly, so it is not static. */
TimerTickResult_sub_80D0044 tick_object_timer(Rec_tick_object_timer_object *object, u32 aux_in) {
    TimerTickResult_sub_80D0044 out;
    u16 timer = object->Timer;
    u32 remaining = timer - 1;

    object->Timer = remaining;
    out.timer_before = timer;

    if (remaining == 0) {
        /* Time is up: move to the destroy state. The aux value is not touched on this path. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        out.result = CUR_STATE_DESTROY;
        out.aux = aux_in;
        out.nz_result = CUR_STATE_DESTROY;
        return out;
    }

    {
        /* Mirror the timer's bit 1 into the object's timer flag. */
        u32 flags = object->Flags;
        if (remaining & TIMER_BIT1_MASK) {
            flags = flags | OBJECT_FLAG_TIMER_BIT;
        } else {
            flags = flags & ~OBJECT_FLAG_TIMER_BIT;
        }
        object->Flags = flags;
        out.result = flags;
        out.aux = OBJECT_FLAG_TIMER_BIT;
        out.nz_result = flags;
    }
    return out;
}

Next battle_object_tickTimerToggleFlag2ThenDestroy_80D0044(void) {
    TimerTickResult_sub_80D0044 t = tick_object_timer(G(Rec_tick_object_timer_object, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildWithPanelAndElement_80D006E ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { CHILD_OBJECT_TYPE3_INDEX = 0x5C };

/* Spawn the child type-3 object on a panel, on behalf of the `parent` battle object.
 * The new object gets the given panel and element, the parent's alliance and
 * facing, and the given damage word.
 * Returns the new object, or 0 if the spawn failed.
 * The spawner receives panelY and element as its first two coordinates;
 * spawnZ and spawnParams are only passed on to it. */
u32 spawn_object_5c(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                    u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(CHILD_OBJECT_TYPE3_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawned.object != NULL) {
        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->DamageAndStaminaDamageCounterDisabler = damage;
    }
    return (uintptr_t)spawned.object;
}

Next battleObject_spawnChildWithPanelAndElement_80D006E(void) {
    u32 panelY = R1;
    u32 element = R2;
    u32 parent = R5;
    R0 = spawn_object_5c(R0, panelY, element, R3, R4, G(BattleObject, parent), R6);
    R2 = panelY;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildSetFlag10_80D008C ── */
/*
 * battleObject_spawnChildSetFlag10_80D008C: Proposed name: battleObject_spawnFlaggedPanelChild_80D008C. Spawns a panel child object through
 * the shared spawner and sets flag bit 0x10 on it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D008C-080D00A0
 * THUMB, bn6f asm31.s:56456). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80D008C_typed) */
static Next L_battleObject_spawnChildSetFlag10_80D008C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 080D008C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D008E: bl battleObject_spawnChildWithPanelAndElement_80D006E */
    {
        LR = (u32)0x80D0092 | 1u;
        CALL_LEAF(battleObject_spawnChildWithPanelAndElement_80D006E, 0x80D0092);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D0092);
    }
    /* 080D0092: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080D0094: mov r2, #0x10 */
    r2 = 0x10;
    /* 080D0096: orr r1, r2 */
    r1 = r1 | r2;
    /* 080D0098: strb r1, [r0] */
    ST8(r0, r1);
    /* 080D009A: pop {pc} */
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
 * r2, r3, r4, r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80D008C_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battleObject_spawnChildSetFlag10_80D008C);
    LR = return_address;
}

/*
 * battleObject_spawnChildSetFlag10_80D008C(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6) -> nothing. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_spawnChildSetFlag10_80D008C(void) {
    sub_80D008C_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}
