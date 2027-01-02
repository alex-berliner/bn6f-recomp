/*
 * battle/objects/shockwave.c
 * The shock wave of Mettaur and WaveArm.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x16_80C6B40 ── */
u32 init_object_from_table(BattleObject *obj, u32 *handler_entry, u32 *handler_collision);
void update_kind0x16_object(BattleObject *self, u32 *spawn_carry, u32 step_param, u32 step_extra);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Runs the handler for the object's current state, then updates its sprite.
 * spawn_carry and frame_data point at live values: they are read again after the handler has run. */
static void battle_object_run_state_handler(BattleObject *obj, u32 panel_type, u32 step_param, u32 step_extra,
                                            u32 *spawn_carry, const u32 *frame_data) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE: {
        /* the init handler's working values are not kept after it returns */
        u32 handler_entry = step_param;
        u32 handler_collision = panel_type;
        init_object_from_table(obj, &handler_entry, &handler_collision);
        break;
    }
    case CUR_STATE_UPDATE:
        update_kind0x16_object(obj, spawn_carry, step_param, step_extra);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        break; /* no such state: the table has only three entries */
    }

    /* the sprite update's leftover flags are not used by this function's callers */
    update_object_sprite_frame(obj, *spawn_carry, *frame_data, 0);
}

/* t3_0x16_80C6B40: inputs r4 r5 r7 r8 r10 lr; outputs r5 r8 r9 r10 r11 r12 */
Next t3_0x16_80C6B40(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    battle_object_run_state_handler(G(BattleObject, R5), R7, R4, R6, &R2, &R3);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectInitFromParamTable_80C6B64 ── */
enum {
    PANEL_TYPE_FLAG = 0x10, /* panel status bit required for the object to spawn */
    SPRITE_LOAD_FLAGS_battle_objectInitFromParamTable_80C6B64 = 0x80,
    SPRITE_LOAD_CATEGORY_battle_objectInitFromParamTable_80C6B64 = 0x10,
    NO_PANEL_CHANGE = 0xFF,        /* table value of a spawn with no panel change */
    SELF_TYPE_NO_PANEL_CHANGE = 4, /* own collision type without a panel change */
    SELF_TYPE_PANEL_CHANGE = 0xA,  /* own collision type with a panel change */
    TARGET_COLLISION_TYPE_battle_objectInitFromParamTable_80C6B64 = 5,
    COLLISION_HIT_MODIFIER_battle_objectInitFromParamTable_80C6B64 = 3,
    COLLISION_REGION = 1,
    HIT_EFFECT_DEFAULT = 0xFF,
    SPAWN_SFX = 0xA6
};

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
struct PanelChangeResult dispatch_panel_change(u32 panel_x, u32 panel_y, u32 change_kind, u32 caller_a, u32 caller_b);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Spawn a battle object from the per-Param1 sprite table (byte_80C6B00).
 * Validates the panel, loads sprite/animation/palette, sets up collision with
 * a type depending on the panel change, plays the spawn SFX, and enters the
 * update phase. Returns CUR_STATE_UPDATE on success or the result of freeing
 * the object on any early-exit path.
 * Handlers run by the callees read the current table entry and collision data,
 * so both are published through handler_entry and handler_collision. */
u32 init_object_from_table(BattleObject *obj, u32 *handler_entry, u32 *handler_collision) {
    if (check_current_panel(obj).resultX == 0) {
        return release_battle_object_memory(obj).value;
    }

    /* Panel must carry the spawnable-type bit */
    if ((find_panel_parameters(obj->PanelX, obj->PanelY).flags & PANEL_TYPE_FLAG) == 0) {
        return release_battle_object_memory(obj).value;
    }

    /* Table entry: [0]=sprite index, [1]=anim, [2]=timer, [3]=panel change kind */
    const Rec_byte_80C6B00 *entry = &byte_80C6B00[obj->Param1];
    *handler_entry = (uintptr_t)entry;
    obj->ExtraWord60 = (uintptr_t)entry;

    ObjectHeader *header = (ObjectHeader *)obj;
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battle_objectInitFromParamTable_80C6B64,
                                   SPRITE_LOAD_CATEGORY_battle_objectInitFromParamTable_80C6B64, entry->unk_00, header);
    set_sprite_no_shadow(header);

    /* Make the object visible and start its animation */
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    u8 anim = entry->unk_01;
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* Initialize frame timers and palette */
    obj->Timer = entry->unk_02;
    obj->Timer2 = BATTLE_OBJ_TIMER2_START_STEP;
    set_sprite_palette(0, header);

    /* Apply the object's current horizontal flip */
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* Change the panel underneath and place the object at its coordinates */
    dispatch_panel_change(obj->PanelX, obj->PanelY, entry->unk_03, (uintptr_t)entry, (uintptr_t)obj);
    set_coordinates_from_panels(obj);

    /* Allocate collision data; abort on failure */
    CollisionData *collision = create_collision_data(obj).data;
    *handler_collision = (uintptr_t)collision;
    if (collision == NULL) {
        return release_battle_object_memory(obj).value;
    }

    u32 self_type = (entry->unk_03 == NO_PANEL_CHANGE) ? SELF_TYPE_NO_PANEL_CHANGE : SELF_TYPE_PANEL_CHANGE;
    u32 frozen_self_flags = TARGET_COLLISION_TYPE_battle_objectInitFromParamTable_80C6B64;
    setup_collision_data_reporting_frozen_flags(
        collision, obj, obj, self_type, TARGET_COLLISION_TYPE_battle_objectInitFromParamTable_80C6B64,
        COLLISION_HIT_MODIFIER_battle_objectInitFromParamTable_80C6B64, &frozen_self_flags);

    /* Activate collision, set the default hit effect, and present */
    collision->Region = COLLISION_REGION;
    set_collision_hit_effect(obj, HIT_EFFECT_DEFAULT);
    present_collision_data(obj);

    /* Spawn sound and transition to the update phase */
    play_sound_effect(SPAWN_SFX, 0);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return CUR_STATE_UPDATE;
}

/* battle_objectInitFromParamTable_80C6B64(r5 = battle object ptr, r7 = panel type passed through) */
Next battle_objectInitFromParamTable_80C6B64(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = init_object_from_table(G(BattleObject, R5), &R4, &R7);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_kind0x16Handler_80C6C14 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
PanelQuery query_panel(u32 panelX, u32 panelY);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
HighlightRegionLeftovers highlight_collision_region(BattleObject *object);
SnakearmStepResult snakearm_step(BattleObject *obj, u32 entry_r2, u32 entry_r4, u32 entry_r6);
u32 dying_tick_despawn(BattleObject *obj, u32 carriedValue);

enum {
    PANEL_FLAG_REQUIRED = 0x10, /* Panel flag Snakearm needs to stay alive. */
    ACTION_SNAKEARM_STEP = 0,
    ACTION_DYING = 4,
};

/* Run the current action and return its collision flags. */
static u32 run_kind0x16_action(BattleObject *self, u32 *spawn_carry, u32 step_param, u32 step_extra) {
    /* CurAction is a byte offset into the handler table. */
    u32 action = self->CurAction;
    u32 collision_flags = off_80C6C58[action / sizeof(*off_80C6C58)];

    switch (action) {
    case ACTION_SNAKEARM_STEP: {
        SnakearmStepResult step = snakearm_step(self, *spawn_carry, step_param, step_extra);

        /* The first member of the step result holds the collision flags. */
        collision_flags = *(const u32 *)&step;
        break;
    }
    case ACTION_DYING:
        collision_flags = dying_tick_despawn(self, collision_flags);
        break;
    default:
        /* No handler outside the action table. */
        break;
    }

    return collision_flags;
}

/* Update Snakearm and refresh its collision region while its panel remains valid. */
void update_kind0x16_object(BattleObject *self, u32 *spawn_carry, u32 step_param, u32 step_extra) {
    remove_collision_data_object_removeCollisionData(self);
    spawn_collision_effect(self);

    if (check_battle_over().result == 0) {
        u32 panel_x = self->PanelX;
        u32 panel_y = self->PanelY;

        *spawn_carry = A__object_getPanelDataOffset + 1;
        if (find_panel_parameters(panel_x, panel_y).flags & PANEL_FLAG_REQUIRED) {
            CollisionData *collision_data = self->CollisionDataPtr;

            /* Drop the collision region after a hit. */
            if (collision_data->FlagsFromCollision != 0) {
                clear_collision_region_object_clearCollisionRegion(self);
            }

            run_kind0x16_action(self, spawn_carry, step_param, step_extra);
            present_collision_data(self);
            highlight_collision_region(self);
            return;
        }
    }

    clear_collision_region_object_clearCollisionRegion(self);
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next battleObject_kind0x16Handler_80C6C14(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    u32 saved_r7 = R7;
    update_kind0x16_object(G(BattleObject, R5), &R2, R4, R6);
    R5 = object;
    R7 = saved_r7;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_kind0x16SnakearmStep_80C6C6A ── */
/* Typed functions of the game that the snake arm calls. */
TargetPanel_battle_pickFrontTargetPanel choose_front_target_panel(BattleObject *obj, const u32 *param_table,
                                                                  u32 *row_code);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battleObject_kind0x16SnakearmStep_80C6C6A(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnKind16Result spawn_basic_object_kind_16(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler);

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battleObject_kind0x16SnakearmStep_80C6C6A(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battleObject_kind0x16SnakearmStep_80C6C6A(
    BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

enum {
    SNAKEARM_PARAM1_LAST = 0xE, /* last Param1 value that aims at a picked front panel */
    SNAKEARM_FRAME_END = 0x80,  /* sprite frame attribute bit: the segment's animation is over */
    SNAKEARM_FINISHED_X = 0xF0  /* X position given to a segment whose animation is over */
};

/* Picks the target panel (a chosen front panel for Param1 0x0C..0x0E, else the panel
 * one ahead), spawns the next snake-arm segment there, and waits for the animation. */
static void snakearm_launch(BattleObject *obj, u32 spawn_y) {
    u32 panel_x, panel_y;
    u32 param1 = obj->Param1;

    if (param1 >= BATTLE_OBJECT_PARAM1_SNAKEARM_FIRST && param1 <= SNAKEARM_PARAM1_LAST) {
        /* Picking the panel also replaces the spawn Y value with the chosen row code.
         * The front-panel table is a ROM table known only by its address. */
        TargetPanel_battle_pickFrontTargetPanel target = choose_front_target_panel(obj, off_8109784, &spawn_y);
        panel_x = target.x;
        panel_y = target.y;
    } else {
        /* Spawn one panel ahead of the object's current panel. */
        u32 front_offset = call_object_getFrontDirection_battleObject_kind0x16SnakearmStep_80C6C6A(obj);
        panel_x = front_offset + obj->PanelX;
        panel_y = obj->PanelY;
    }

    u32 params = obj->Params;
    u32 damage_disabler = obj->DamageAndStaminaDamageCounterDisabler;
    spawn_basic_object_kind_16(panel_x, panel_y, spawn_y, 0, params, obj, damage_disabler);
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
}

/* Per-frame step of the snake arm. step_param and step_extra are handed back unchanged. */
SnakearmStepResult snakearm_step(BattleObject *obj, u32 spawn_y, u32 step_param, u32 step_extra) {
    /* First step moves the object from phase 0 to phase 1. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
    }

    /* Timer is a halfword. Subtract in 32 bits so that only a stored 1 reaches zero. */
    u32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer == 0) {
        snakearm_launch(obj, spawn_y);
    }

    /* Once the sprite frame ends, move the segment's X position away and
     * free its collision region. Otherwise the tested bit is what is reported. */
    u32 frame = call_sprite_getFrameParameters_battleObject_kind0x16SnakearmStep_80C6C6A((ObjectHeader *)obj);
    u32 step_value = SNAKEARM_FRAME_END;
    if ((frame & SNAKEARM_FRAME_END) != 0) {
        obj->X16 = SNAKEARM_FINISHED_X;
        step_value = call_object_clearCollisionRegion_battleObject_kind0x16SnakearmStep_80C6C6A(obj);
    }

    return (SnakearmStepResult){step_value, (uintptr_t)obj, step_param, step_extra};
}

/* battleObject_kind0x16SnakearmStep_80C6C6A: r2 r5 -> r1 r5 (r4 and r6 preserved) */
Next battleObject_kind0x16SnakearmStep_80C6C6A(void) {
    /* register form: callees may leave r4 and r6 changed;
     * the original pops the saved values back, so they are written back here. */
    SnakearmStepResult out = snakearm_step(G(BattleObject, R5), R2, R4, R6);
    R1 = out.r1;
    R5 = out.object;
    R4 = out.r4;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_dyingTickDespawn_80C6CBA ── */
/* Constants of the dying tick. */
enum {
    DYING_ANIM_PARAM_LIMIT = 0xC,    /* Param1 below this: dying by death animation; otherwise lingering on Timer2 */
    FRAME_FLAG_ANIM_FINISHED = 0x80, /* sprite frame flag: death animation has finished */
    DYING_WAIT_RESULT = 0x80,        /* value returned while the death animation is still playing */
    PARKED_X_OFFSCREEN = 0xF0,       /* X position that parks a despawned object offscreen */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battleObject_dyingTickDespawn_80C6CBA(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battleObject_dyingTickDespawn_80C6CBA(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

/* Dying-state tick for a battle object. Returns the new value to pass back.
 * Short animation dying (Param1 below the limit): keep waiting until the frame flag is set.
 * Long dying (Param1 at or above the limit): count Timer2 down; keep waiting while it is nonzero.
 * Despawn: park X offscreen, clear the collision region, and switch to CUR_STATE_DESTROY. */
u32 dying_tick_despawn(BattleObject *obj, u32 carriedValue) {
    BattleObject *objectAddress = obj;

    if (obj->Param1 < DYING_ANIM_PARAM_LIMIT) {
        u32 frame =
            call_sprite_getFrameParameters_battleObject_dyingTickDespawn_80C6CBA(((ObjectHeader *)objectAddress));
        if ((frame & FRAME_FLAG_ANIM_FINISHED) == 0) {
            return DYING_WAIT_RESULT;
        }
    } else {
        if (--obj->Timer2 != 0) {
            return carriedValue;
        }
    }

    obj->X16 = PARKED_X_OFFSCREEN;
    u32 collisionValue = call_object_clearCollisionRegion_battleObject_dyingTickDespawn_80C6CBA(objectAddress);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return collisionValue;
}

/* battleObject_dyingTickDespawn_80C6CBA: object = r5, the carried value is passed through on unchanged paths -> r1 */
Next battleObject_dyingTickDespawn_80C6CBA(void) {
    R1 = dying_tick_despawn(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_spawnBasicObjectKind0x16_80C6CE4 ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize_battle_spawnBasicObjectKind0x16_80C6CE4(u32 object, u32 panelX,
                                                                                           u32 panelY, u32 element,
                                                                                           BattleObject *relatedObject,
                                                                                           u32 damageCounterDisabler) {
    return basic_battle_object_initialize(G(BattleObject, object), panelX, panelY, element, relatedObject,
                                          damageCounterDisabler);
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    TYPE3_INDEX_BASIC_OBJECT = 0x16 /* which type-3 object this spawner creates */
};

/* Spawn a type-3 object of kind 0x16 and, if one was created, initialize it as a
 * basic battle object related to the spawning object.
 * The spawn takes panelY, spawnY and spawnZ as its x, y and z.
 * Hands back, in order: the initializer's result (else panelX), panelY,
 * the element 0 (else spawnY) and the spawning object. */
SpawnKind16Result spawn_basic_object_kind_16(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler) {
    SpawnedBattleObject spawned = spawn_type3(TYPE3_INDEX_BASIC_OBJECT, panelY, spawnY, spawnZ, spawnParams);
    u32 newObject = (uintptr_t)spawned.object;

    if (newObject != 0) {
        u32 initResult = call_BasicBattleObjectInitialize_battle_spawnBasicObjectKind0x16_80C6CE4(
            newObject, panelX, panelY, 0, relatedObject, damageCounterDisabler);
        return (SpawnKind16Result){initResult, 0};
    }
    return (SpawnKind16Result){panelX, spawnY};
}

/* battle_spawnBasicObjectKind0x16_80C6CE4(r0..r3 = spawn/init args, r4, r5 = context, r6) -> r1, r3 */
Next battle_spawnBasicObjectKind0x16_80C6CE4(void) {
    SpawnKind16Result r = spawn_basic_object_kind_16(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = r.panel_x_or_init_result;
    R3 = r.spawn_y;
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchPanelChange_80C6CFC ── */
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
void break_panel_object_breakPanel_dup1(u32 object, u32 panelKey);
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);

/* Panel change kinds requested by a battle object; any other value is the panel type to set. */
enum PanelChangeKind {
    PANEL_CHANGE_NONE = 0xFF, /* nothing to change */
    PANEL_CHANGE_CRACK = 3,   /* crack the panel */
    PANEL_CHANGE_BREAK = 1    /* break the panel */
};

/* Route a panel change to the handler for its kind:
 *   PANEL_CHANGE_NONE  -> nothing to do
 *   PANEL_CHANGE_CRACK -> crack the panel
 *   PANEL_CHANGE_BREAK -> break the panel
 *   else               -> set the panel type to that value */
struct PanelChangeResult dispatch_panel_change(u32 panel_x, u32 panel_y, u32 change_kind, u32 caller_a, u32 caller_b) {
    struct PanelChangeResult out;

    if (change_kind != PANEL_CHANGE_NONE) {
        if (change_kind == PANEL_CHANGE_CRACK) {
            crack_panel_object_crackPanel(panel_x, panel_y);
        } else if (change_kind == PANEL_CHANGE_BREAK) {
            break_panel_object_breakPanel_dup1(panel_x, panel_y);
        } else {
            set_panel_type_object_setPanelType(panel_x, panel_y, change_kind);
        }
    }

    out.value_a = caller_a;
    out.value_b = caller_b;
    return out;
}

/* Entry point for battle_objectDispatchPanelChange_80C6CFC: thin adapter over dispatch_panel_change.
 * R4, R5 and R6 are held across the call, since the panel routines may run register code. */
Next battle_objectDispatchPanelChange_80C6CFC(void) {
    u32 saved_r6 = R6;
    struct PanelChangeResult out = dispatch_panel_change(R0, R1, R2, R4, R5);
    R4 = out.value_a;
    R5 = out.value_b;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_pickFrontTargetPanel ── */
RandomPanelPick pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(u32 panel_x, u32 panel_y, u32 list_index,
                                                                               const u32 *param_table,
                                                                               BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);

enum {
    /* Panel check kinds for the rows beside the user */
    PANEL_CHECK_ROW_ABOVE = 0x16,
    PANEL_CHECK_ROW_BELOW = 0x17,
    /* Values of Param2: which row beside the user was chosen (0 = none yet) */
    TARGET_ROW_ABOVE = 1,
    TARGET_ROW_BELOW = 2,
    LAST_PANEL_ROW = 3,
    /* byte_80C6DB8 holds the own-row check kinds: one run of columns per side */
    CHECK_KINDS_PER_SIDE = 8,
};

/* Checks panel (x, y) with the given kind for the object. The row code becomes the
 * number of panels that qualify. Returns nonzero if there is one. */
static u32 check_panel(u32 x, u32 y, u32 kind, const u32 *param_table, BattleObject *obj, u32 *row_code) {
    RandomPanelPick pick = pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(x, y, kind, param_table, obj);
    *row_code = pick.match_count;
    return pick.panel_x;
}

/* Column of the panel directly in front of the object. */
static u32 front_panel_x(BattleObject *obj) {
    u32 facing = front_direction_of(obj).facing_multiplier;
    return facing + obj->PanelX;
}

/* Pick the panel in the column ahead to target.
 * The first time (Param2 == 0), try the object's own row, then the row above,
 * then the row below, and remember in Param2 which neighbouring row was taken.
 * Later calls reuse that remembered row. */
TargetPanel_battle_pickFrontTargetPanel choose_front_target_panel(BattleObject *obj, const u32 *param_table,
                                                                  u32 *row_code) {
    TargetPanel_battle_pickFrontTargetPanel target = {0};
    u32 chosen_row = obj->Param2;
    u32 x, y, side, kind;

    if (chosen_row != 0) {
        u32 row;

        target.x = front_panel_x(obj);
        target.y = obj->PanelY;
        /* dword_80C6DC8 holds the row offsets: -1 (above), +1 (below) */
        row = target.y + dword_80C6DC8[chosen_row - 1];
        *row_code = row;
        if (row != 0 && (s32)row <= LAST_PANEL_ROW) {
            target.y = row;
        }
        return target;
    }

    /* own row first: the check kind depends on side and column */
    x = front_panel_x(obj);
    y = obj->PanelY;
    side = obj->Alliance ^ obj->DirectionFlip;
    kind = byte_80C6DB8[side * CHECK_KINDS_PER_SIDE + obj->PanelX];

    if (check_panel(x, y, kind, param_table, obj, row_code) == 0) {
        /* row above */
        target.x = front_panel_x(obj);
        target.y = obj->PanelY - 1;
        if (target.y != 0 && check_panel(target.x, target.y, PANEL_CHECK_ROW_ABOVE, param_table, obj, row_code) != 0) {
            obj->Param2 = TARGET_ROW_ABOVE;
            *row_code = TARGET_ROW_ABOVE;
            return target;
        }

        /* row below */
        *row_code = PANEL_CHECK_ROW_BELOW;
        target.y = obj->PanelY + 1;
        if (target.y <= LAST_PANEL_ROW) {
            if (check_panel(target.x, target.y, PANEL_CHECK_ROW_BELOW, param_table, obj, row_code) != 0) {
                obj->Param2 = TARGET_ROW_BELOW;
                *row_code = TARGET_ROW_BELOW;
                return target;
            }
        }
    }

    /* fall back to the panel straight ahead */
    target.x = front_panel_x(obj);
    target.y = obj->PanelY;
    return target;
}

/* battle_pickFrontTargetPanel(r5 = battle object) -> r0 = panel X, r1 = panel Y, r2 */
Next battle_pickFrontTargetPanel(void) {
    u32 kept_r4 = R4;
    u32 kept_r6 = R6;
    TargetPanel_battle_pickFrontTargetPanel target =
        choose_front_target_panel(G(BattleObject, R5), G(u32, A_off_8109784), &R2);
    R0 = target.x;
    R1 = target.y;
    R4 = kept_r4;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}
