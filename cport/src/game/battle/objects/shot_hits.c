/*
 * battle/objects/shot_hits.c
 * Invisible shots and hits: cannon and air shot impact, BatCan, moving hit box and plain collision region.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x0_80C4E58 ── */
void init_attack_from_def_table(BattleObject *object);
void process_collision_phase(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Dispatch the battle object's per-state handler (keyed by the CurState byte),
 * then unconditionally refresh its sprite. */
static void battle_object_state_update(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_attack_from_def_table(object);
        break;
    case CUR_STATE_UPDATE:
        process_collision_phase(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        /* outside the handler table: not a state of this object */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x0_80C4E58(r5 = battle object pointer) */
Next t3_0x0_80C4E58(void) {
    u32 entry_r4 = R4, entry_r6 = R6;
    u32 object = R5;
    battle_object_state_update(G(BattleObject, R5));
    R5 = object;
    R4 = entry_r4, R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initAttackFromDefTable_80C4E7C ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
void step_up_onto_elevated_panel(BattleObject *object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_collision_status_effect(u8 status, BattleObject *object);
PackedParamResult set_collision_packed_param(BattleObject *object, u32 low, u32 high);
u32 present_collision_data(BattleObject *battle_object);
void process_collision_phase(BattleObject *object);

/* One entry of the attack definition table (off_80C4C78), indexed by Param1; layout as this function uses it. */
typedef struct {
    u8 collision_self;   /* 0x00: three arguments of the collision data setup */
    u8 collision_target; /* 0x01 */
    u8 hit_modifier;     /* 0x02 */
    u8 element;          /* 0x03 */
    u8 hit_effect;       /* 0x04 */
    u8 sprite_category;  /* 0x05: NO_SPRITE if the attack has no sprite */
    u8 sprite_index;     /* 0x06 */
    u8 animation;        /* 0x07 */
    u8 unk_08;           /* 0x08 */
    u8 status_effect;    /* 0x09: 0 = none */
    u8 bug_param_low;    /* 0x0A: 0 = no bug inflicted */
    u8 bug_param_high;   /* 0x0B */
} AttackDef;

enum { NO_SPRITE = 0xFF, SPRITE_LOAD_FLAGS_battleObject_initAttackFromDefTable_80C4E7C = 0x80 };

/* First-frame setup of an attack object from its definition table entry: sprite,
 * element, position and collision data. Then runs the first collision phase.
 * The object is freed if no collision data could be allocated.
 */
void init_attack_from_def_table(BattleObject *object) {
    const Rec_off_80C4C78 *def_entry = &off_80C4C78[object->Param1];
    object->RelatedObject1Ptr = (BattleObject *)def_entry;
    const AttackDef *def = (const AttackDef *)def_entry;

    u32 sprite_category = def->sprite_category;
    if (sprite_category != NO_SPRITE) {
        load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_initAttackFromDefTable_80C4E7C, sprite_category,
                                       def->sprite_index, (ObjectHeader *)object);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
        set_sprite_no_shadow((ObjectHeader *)object);
        object->Flags |= OBJECT_FLAG_VISIBLE;
        object->CurAnim = def->animation;
        /* differs from CurAnim, so the animation gets (re)started */
        object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    }

    object->Element = def->element;
    set_coordinates_from_panels(object);
    step_up_onto_elevated_panel(object);
    object->Timer2 = 1;

    CollisionData *collision_data = create_collision_data(object).data;
    if (collision_data == NULL) {
        release_battle_object_memory(object);
        return;
    }

    setup_collision_data(collision_data, object, object, def->collision_self, def->collision_target, def->hit_modifier);
    set_collision_hit_effect(object, def->hit_effect);

    u8 status_effect = def->status_effect;
    if (status_effect != 0) {
        set_collision_status_effect(status_effect, object);
    }

    u32 bug_param_low = def->bug_param_low;
    u32 collision_flags = def->bug_param_high;
    if (bug_param_low != 0) {
        collision_flags = set_collision_packed_param(object, bug_param_low, collision_flags).packed;
    }

    present_collision_data(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    process_collision_phase(object);
}

/* battleObject_initAttackFromDefTable_80C4E7C(r5 = battle object) */
Next battleObject_initAttackFromDefTable_80C4E7C(void) {
    u32 caller_r4 = R4;
    u32 caller_r6 = R6, caller_r7 = R7;
    init_attack_from_def_table(G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6, R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── battle_object_collisionPhase_80C4F02 ── */
PanelChange break_panel_object_breakPanel_dup2(u32 panel_x, u32 panel_y);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
FrontDirection front_direction_of(BattleObject *obj);
u32 object_panelSolidBits(u32 object, u32 position);
PanelOnGrid panel_on_grid(u32 column, u32 row);
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void step_up_onto_elevated_panel(BattleObject *object);
void quake_strike_attack(BattleObject *object);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
void spawn_impact_effects_and_shake(BattleObject *object);

/* Param1 values of attack objects that do something to the panel they hit */
enum {
    ATTACK_PARAM_CRACKS_PANEL = 7,
    ATTACK_PARAM_ALSO_CRACKS_PANEL = 0x15,
    ATTACK_PARAM_BREAKS_PANEL = 0x16,
    ATTACK_PARAM_PANEL_TYPE_BY_SIDE = 0x22, /* these two set another panel type for the enemy's side */
    ATTACK_PARAM_PANEL_TYPE_BY_SIDE_ALT = 0x24,
    ENEMY_PANEL_TYPE = 0xC,
    ENEMY_PANEL_TYPE_ALT = 0xB,
    PANEL_TYPE_UNCHANGED = 0xFF
};

/* Clear the collision region of an attack object and go to the destroy state. */
static void end_attack_object(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* The object hit nothing: every few frames it moves one panel forward, until it leaves the field.
 * Returns the value that goes with the collision data. */
static u32 advance_attack_object(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->Timer = object->Timer2;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }
    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left >= 0) {
        return 0;
    }
    u32 column = front_direction_of(object).facing_multiplier + object->PanelX;
    u32 row = object->PanelY + (s8)object->Param2;
    object->PanelX = column;
    object->PanelY = row;
    object->Param2 = 0;
    if (!panel_on_grid(column, row).valid) {
        if (object->Param1 == BATTLE_OBJECT_PARAM1_SNAKEARM_FIRST) {
            quake_strike_attack(object);
        }
        end_attack_object(object);
        return 0;
    }
    set_coordinates_from_panels(object);
    step_up_onto_elevated_panel(object);
    object->PhaseInitialized = 0;
    return update_collision_panels_object_updateCollisionPanels(object).delta_y;
}

/* The object hit something: change the panel in the way that Param1 tells, and end the object. */
static void strike_panel_and_end(BattleObject *object) {
    u32 kind = object->Param1;
    if (kind == BATTLE_OBJECT_PARAM1_SNAKEARM_FIRST) {
        spawn_impact_effects_and_shake(object);
    }
    u32 column = object->PanelX;
    u32 row = object->PanelY;
    if (kind == ATTACK_PARAM_CRACKS_PANEL || kind == ATTACK_PARAM_ALSO_CRACKS_PANEL) {
        crack_panel_object_crackPanel(column, row);
    } else if (kind == ATTACK_PARAM_BREAKS_PANEL) {
        break_panel_object_breakPanel_dup2(column, row);
    } else if (object_panelSolidBits(column, row) != 0) {
        u32 panel_type = object->RelatedObject1Ptr->CurState;
        bool keep_type = false;
        if (kind == ATTACK_PARAM_PANEL_TYPE_BY_SIDE) {
            panel_type = object->Alliance != 0 ? ENEMY_PANEL_TYPE : panel_type;
        } else if (kind == ATTACK_PARAM_PANEL_TYPE_BY_SIDE_ALT) {
            panel_type = object->Alliance != 0 ? ENEMY_PANEL_TYPE_ALT : panel_type;
        } else {
            keep_type = panel_type == PANEL_TYPE_UNCHANGED;
        }
        if (!keep_type) {
            set_panel_type_object_setPanelType(column, row, panel_type);
        }
    }
    end_attack_object(object);
}

/* Update phase of an attack object that moves from panel to panel until it hits something, leaves the field or the
 * battle is over. */
void process_collision_phase(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);
    if (check_battle_over().result != 0) {
        end_attack_object(object);
    } else if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        strike_panel_and_end(object);
    } else {
        advance_attack_object(object);
    }
    present_collision_data(object);
}

/* battle_object_collisionPhase_80C4F02(r5 = battle object) */
Next battle_object_collisionPhase_80C4F02(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    process_collision_phase(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_SpawnAndInitObjectType3_80C4FFE ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);

/* Spawn a type-3 battle object (spawn type 0) and, if one was created, fill in its base
 * battle-object fields: panel position, element, related object and damage counter disabler.
 *
 * The result holds the new object (0 if none) and the value of the initialization;
 * with no object, the latter is the panel X argument unchanged. */
SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE spawn_and_init_type3(u32 panel_x, u32 panel_y, u32 element,
                                                                            u32 spawn_z, u32 spawn_params,
                                                                            BattleObject *related_object,
                                                                            u32 damage_counter_disabler) {
    SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE res;
    SpawnedBattleObject spawn = spawn_type3(0, panel_y, element, spawn_z, spawn_params);

    res.spawned = (uintptr_t)spawn.object;
    if (spawn.object == NULL) {
        res.init_result = panel_x;
        return res;
    }

    res.init_result = basic_battle_object_initialize(spawn.object, panel_x, panel_y, element, related_object,
                                                     damage_counter_disabler);
    return res;
}

/* Thin adapter: besides the object and the initialization value, the panel Y and element
 * arguments are handed back one register up; the related object is kept */
Next battle_SpawnAndInitObjectType3_80C4FFE(void) {
    u32 related_object = R5, panel_y = R1, element = R2;
    SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE res =
        spawn_and_init_type3(R0, panel_y, element, R3, R4, G(BattleObject, related_object), R6);
    R0 = res.spawned;
    R1 = res.init_result;
    R2 = panel_y;
    R3 = element;
    R5 = related_object;
    RETURN_TO_CALLER();
}

/* ── object_executeQuakeStrikeAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_object_executeQuakeStrikeAttack(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_executeQuakeStrikeAttack(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result);

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    QUAKE_SHAKE_MAGNITUDE = 3,
    QUAKE_SHAKE_DURATION = 0x28,
    QUAKE_SOUND_EFFECT = 0xC3,
    QUAKE_PANELS_AHEAD = 2,
    QUAKE_PANEL_EFFECT_SPEC = 0x11,
    QUAKE_REGION_SPAWN_PARAMS = 0x405FF11,
    QUAKE_REGION_COLORS = 3,
};

/* Quake Strike attack: shakes the screen, plays the quake sound, spawns the panel
 * effects two panels away from the attacker along its facing, then spawns the
 * damaging collision region on that same panel. */
void quake_strike_attack(BattleObject *object) {
    /* The sound call takes the shake call's result as its second argument. */
    u32 shake_result = call_camera_initShakeEffect_80302a8_object_executeQuakeStrikeAttack(QUAKE_SHAKE_MAGNITUDE,
                                                                                           QUAKE_SHAKE_DURATION);
    play_sound_effect(QUAKE_SOUND_EFFECT, shake_result);

    /* Quake position, offset from the attacker's panel by the front direction. */
    u32 front = call_object_getFrontDirection_object_executeQuakeStrikeAttack(object);
    u32 panel_x = object->PanelX - front * QUAKE_PANELS_AHEAD;
    u32 panel_y = object->PanelY;

    /* Panel effects at the quake position. */
    PanelEffectsResult panel_effects;
    spawn_panel_effects(panel_x, panel_y, 0, QUAKE_PANEL_EFFECT_SPEC, object->Alliance, 0, &panel_effects);

    /* Damaging collision region at the same panel, with the attacker's element and damage. */
    u32 element = object->Element;
    u32 damage_disabler = object->DamageAndStaminaDamageCounterDisabler;
    spawn_collision_region_impl(panel_x, panel_y, element, 0, QUAKE_REGION_SPAWN_PARAMS, object, damage_disabler,
                                QUAKE_REGION_COLORS);
}

/* object_executeQuakeStrikeAttack: r5 = battle object; r4, r5, r6, r7, r8 unchanged */
Next object_executeQuakeStrikeAttack(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    quake_strike_attack(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnImpactEffectsAndShake_80C5050 ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    IMPACT_SHAKE_MAGNITUDE_battleObject_spawnImpactEffectsAndShake_80C5050 = 3,
    IMPACT_SHAKE_FRAMES_battleObject_spawnImpactEffectsAndShake_80C5050 = 0x28,
    IMPACT_SOUND_EFFECT = 0xC3,
    IMPACT_PANEL_EFFECT_SPEC = 0xF,
    IMPACT_REGION_SPAWN_PARAMS = 0x405FF10,
    IMPACT_REGION_COLORS = 3
};

/* Shake the screen, play the impact sound, then spawn the panel impact effect and the
 * collision region at this object's panel. */
void spawn_impact_effects_and_shake(BattleObject *object) {
    /* The shake call's result is handed on to the sound call. */
    u32 sound_param = camera_initShakeEffect(IMPACT_SHAKE_MAGNITUDE_battleObject_spawnImpactEffectsAndShake_80C5050,
                                             IMPACT_SHAKE_FRAMES_battleObject_spawnImpactEffectsAndShake_80C5050);
    play_sound_effect(IMPACT_SOUND_EFFECT, sound_param);

    /* Panel position and alliance of the object. */
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 alliance = object->Alliance;

    /* Panel impact effect at the object's panel. */
    PanelEffectsResult panel_effects;
    spawn_panel_effects(panel_x, panel_y, 0, IMPACT_PANEL_EFFECT_SPEC, alliance, 0, &panel_effects);

    /* Collision region at the same panel, using the object's element and damage-counter disabler. */
    u32 element = object->Element;
    u32 damage_counter_disabler = object->DamageAndStaminaDamageCounterDisabler;
    spawn_collision_region_impl(panel_x, panel_y, element, 0, IMPACT_REGION_SPAWN_PARAMS, object,
                                damage_counter_disabler, IMPACT_REGION_COLORS);
}

/* battleObject_spawnImpactEffectsAndShake_80C5050: r5 = battle object.
 * The original saves and restores r4, r6 and r7 on the stack, so the adapter restores them
 * after the call. */
Next battleObject_spawnImpactEffectsAndShake_80C5050(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    spawn_impact_effects_and_shake(G(BattleObject, R5));
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectStepUpOntoElevatedPanel_80C5090 ── */
enum { ELEVATED_PANEL_STEP_COMPLETE = 0x1D, ELEVATED_PANEL_STEP_HEIGHT = 0x10000 };

/* Raise the object one 16.16 fixed-point unit when it finishes stepping up. */
void step_up_onto_elevated_panel(BattleObject *object) {
    if (object->Param1 != ELEVATED_PANEL_STEP_COMPLETE) {
        return;
    }

    object->YCoord += ELEVATED_PANEL_STEP_HEIGHT;
    object->ZCoord += ELEVATED_PANEL_STEP_HEIGHT;
}

Next battle_objectStepUpOntoElevatedPanel_80C5090(void) {
    step_up_onto_elevated_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x1_80C50B8 ── */
u32 init_sliding_object(BattleObject *obj, u32 r4, u32 r7, u32 r8);
void panel_slide_step(u32 r4, BattleObject *obj, u32 r7, u32 r8);
u32 release_battle_object_object_genericDestroy(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of battle object type 3, #0x1: run the handler for the
 * object's current state (init, panel slide step or destroy), then advance
 * its sprite. The three caller values are handed on to the handlers as they are. */
static void update_t3_0x1_object(BattleObject *obj, u32 caller_value, u32 caller_data, u32 caller_collision) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_sliding_object(obj, caller_value, caller_data, caller_collision);
        break;
    case CUR_STATE_UPDATE:
        panel_slide_step(caller_value, obj, caller_data, caller_collision);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(obj);
        break;
    default:
        break; /* no handler: outside the table */
    }

    update_object_sprite_object_updateSprite(obj);
}

Next t3_0x1_80C50B8(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_t3_0x1_object(G(BattleObject, R5), R4, R7, R8);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelMoveCollision_80C50DC ── */
CollisionAlloc create_collision_data(BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_extra_element_damage_from_param(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
void panel_slide_step(u32 r4, BattleObject *obj, u32 r7, u32 r8);

enum {
    SLIDE_COLLISION_SELF_TABLE = 4,   /* collision-type flag table for the object itself */
    SLIDE_COLLISION_TARGET_TABLE = 5, /* collision-type flag table for what it hits */
    SLIDE_HIT_EFFECT = 0xD            /* effect shown when the sliding object hits */
};

/* Spawn setup for a sliding battle object: place it on its panel, give it collision data,
 * then advance it into the update state and take its first slide step.
 * If no collision data can be allocated, the object frees itself.
 * The caller's value and data are handed on to the slide step; caller_data is also returned unchanged. */
u32 init_sliding_object(BattleObject *obj, u32 caller_value, u32 caller_data, u32 caller_collision) {
    set_coordinates_from_panels(obj);
    obj->Timer2 = 1;

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return caller_data;
    }

    u32 frozen_self_flags = SLIDE_COLLISION_TARGET_TABLE;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, SLIDE_COLLISION_SELF_TABLE,
                                                SLIDE_COLLISION_TARGET_TABLE, obj->Param2, &frozen_self_flags);
    set_collision_hit_effect(obj, SLIDE_HIT_EFFECT);

    set_extra_element_damage_from_param(obj);
    present_collision_data(obj);

    /* presenting leaves this object's collision data as the current one, replacing the caller's */
    caller_collision = (uintptr_t)collision;

    /* initialization done: switch to the update state */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    panel_slide_step(caller_value, obj, caller_data, caller_collision);
    return caller_data;
}

Next battleObject_initPanelMoveCollision_80C50DC(void) {
    u32 kept_r6 = R6;
    u32 caller_value = R4;
    R7 = init_sliding_object(G(BattleObject, R5), caller_value, R7, R8);
    R4 = caller_value;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── object_panelSlideStep ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

/* Advance the slide by one frame. When the step timer runs out, move one panel forward.
 * The object is destroyed if the battle is over, it has collided with something,
 * or the next panel is off the field.
 * Returns the collision flags argument for presenting the collision data. */
static u32 update_panel_slide(BattleObject *obj) {
    if (check_battle_over().result == 0) {
        CollisionData *collision = obj->CollisionDataPtr;
        u32 hit_flags = collision->FlagsFromCollision;

        if (hit_flags == 0) {
            /* First frame of a step: load the per-panel delay. */
            if (obj->PhaseInitialized == 0) {
                obj->Timer = obj->Timer2;
                obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
            }

            if (obj->Timer-- != 0) {
                return hit_flags;
            }

            /* Step onto the panel in front. */
            u32 panel_x = front_direction_of(obj).facing_multiplier + obj->PanelX;
            obj->PanelX = panel_x;
            u32 panel_y = obj->PanelY;

            if (panel_on_grid(panel_x, panel_y).valid != 0) {
                set_coordinates_from_panels(obj);
                /* the value left by the panel update is what gets presented */
                u32 present_flags = update_collision_panels_object_updateCollisionPanels(obj).delta_y;
                obj->PhaseInitialized = 0; /* restart the delay */
                return present_flags;
            }
        }
    }

    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

/* One frame of a panel-sliding object: drop last frame's collision, move, then re-present it.
 * The caller's other values are not needed here. */
void panel_slide_step(u32 caller_value, BattleObject *obj, u32 caller_data, u32 caller_collision) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    update_panel_slide(obj);

    present_collision_data(obj);
}

/* object_panelSlideStep(r4, r5 = battle object, r7, r8) */
Next object_panelSlideStep(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    panel_slide_step(R4, G(BattleObject, R5), R7, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType3Object1_80C5176 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType3 calls its typed function spawn_type3 directly (C values, no guest registers) */
static inline BattleObject *call_object_spawnType3_sub_80C5176(u32 index, u32 x, u32 y, u32 z, u32 params) {
    return G(BattleObject, spawn_type3(index, x, y, z, params).object);
}

u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize_sub_80C5176(BattleObject *object, u32 panelX, u32 panelY,
                                                               u32 element, BattleObject *relatedObject,
                                                               u32 damageCounterDisabler) {
    return basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

/* Spawn type of the object created here (first argument of object_spawnType3). */
#define SPAWNED_OBJECT_ID_sub_80C5176 1

/* Spawn a type-3 battle object at (x, y, z) on behalf of `parent`, and initialize it if a
 * slot was free. spawnArg3 and spawnArg4 are handed through to the spawner.
 * Returns the initializer's result on success, else x. */
u32 spawn_child_object_sub_80C5176(u32 x, u32 y, u32 z, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                                   u32 damage) {
    BattleObject *object =
        call_object_spawnType3_sub_80C5176(SPAWNED_OBJECT_ID_sub_80C5176, y, z, spawnArg3, spawnArg4);

    if (object == 0) { /* no free object slot */
        return x;
    }

    return call_BasicBattleObjectInitialize_sub_80C5176(object, x, y, z, parent, damage);
}

Next battle_spawnType3Object1_80C5176(void) {
    u32 x = R0, y = R1, z = R2, parent = R5;
    R1 = spawn_child_object_sub_80C5176(x, y, z, R3, R4, G(BattleObject, parent), R6);
    R3 = z;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battleObject_setExtraElementDamage_80C518C ── */
enum { EXTRA_ELEMENT_DAMAGE_ENTRY_SIZE = 4 };

/* Set extra element damage from Param1 and return the table's byte offset. */
u32 set_extra_element_damage_from_param(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 table_offset = object->Param1 * EXTRA_ELEMENT_DAMAGE_ENTRY_SIZE;

    collision->ExtraElementDamage = byte_80C50AC[table_offset / sizeof(*byte_80C50AC)];
    return table_offset;
}

/* battleObject_setExtraElementDamage_80C518C(r5 = battle object) -> r1 = table offset */
Next battleObject_setExtraElementDamage_80C518C(void) {
    R1 = set_extra_element_damage_from_param(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x2_80C51AC ── */
/* t3_0x2_80C51AC: 080C51AC-080C51CC THUMB, bn6f asm31.s:31162
 *
 * Battle-object state dispatcher: run the handler for the object's current
 * state (the three entries of the table at off_80C51C0).
 */

AttackInitResult_sub_80C51CC init_attack_object_sub_80C51CC(BattleObject *object_addr, u32 r7);
AdvanceResult advance_object_x_and_cull(BattleObject *object, u32 r4, u32 r7, u32 r8);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Run the handler for the object's current state and return the object
 * address the caller continues with (only the destroy handler replaces it). */
static u32 run_state_handler_t3_0x2_80C51AC(BattleObject *object, BattleObject *object_addr, u32 carried_value,
                                            u32 variant, u32 extra_value) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_attack_object_sub_80C51CC(object, variant);
        break;
    case CUR_STATE_UPDATE:
        advance_object_x_and_cull(object_addr, carried_value, variant, extra_value);
        break;
    case CUR_STATE_DESTROY:
        return release_battle_object_object_genericDestroy(object);
    default:
        break; /* past the table: not a valid state */
    }
    return (uintptr_t)object_addr;
}

/* Entry point: the object pointer arrives in r5. */
Next t3_0x2_80C51AC(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = run_state_handler_t3_0x2_80C51AC(G(BattleObject, R5), G(BattleObject, R5), R4, R7, R8);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_t3_0x2_initMovingHitbox_80C51CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80C51CC(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80C51CC(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 set_collision_status_effect(u8 status, BattleObject *object);
/* generated wrapper: object_setCollisionStatusEffect1 calls its typed function set_collision_status_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionStatusEffect1_sub_80C51CC(u32 status, BattleObject *object) {
    set_collision_status_effect((u8)status, object);
}

void set_hit_effect_from_element(BattleObject *object);
/* generated wrapper: battle_setCollisionHitEffectFromElement calls its typed function set_hit_effect_from_element directly (C values, no guest registers) */
static inline void call_battle_setCollisionHitEffectFromElement_sub_80C51CC(BattleObject *object) {
    set_hit_effect_from_element(object);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
FrontDirection front_direction_of(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
CollisionWalkCompare store_hit_and_cover_panels(BattleObject *battle_object, u32 *row_out, u32 *bitmap_out,
                                                u32 *filter_out);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Spawn-init for a straight-flying attack object.
 *
 * Original bug, on the failure path only (no collision data available): it pushes two words
 * but pops only one into the program counter, so it jumps to the saved record value and
 * leaves one word on the stack. C cannot reproduce that jump, so this version returns
 * normally on that path, with the values the original has at that point. */

enum {
    SPRITE_LOAD_FLAGS_battleObject_t3_0x2_initMovingHitbox_80C51CC = 0x80,
    SPRITE_CATEGORY_HITBOX = 0x0C,
    SPRITE_INDEX_HITBOX = 0,

    SELF_COLLISION_TYPE_battleObject_t3_0x2_initMovingHitbox_80C51CC = 4,
    TARGET_COLLISION_TYPE_battleObject_t3_0x2_initMovingHitbox_80C51CC = 5,
};

/* The init result, plus the two operands of the addition that gives the final flags. */
typedef struct {
    AttackInitResult_sub_80C51CC result;
    u32 flags_lhs;
    u32 flags_rhs;
} MovingHitboxInit;

static MovingHitboxInit init_moving_hitbox(BattleObject *object, u32 previous_variant, u32 *walk_row, u32 *sound_param,
                                           u32 *walk_filter) {
    ObjectHeader *header = (ObjectHeader *)object;
    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* set up the sprite and place it on its panel */
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_t3_0x2_initMovingHitbox_80C51CC,
                                   SPRITE_CATEGORY_HITBOX, SPRITE_INDEX_HITBOX, header);
    object->CurAnimAndCurAnimCopy = 0;
    call_sprite_setAnimation_sub_80C51CC(0, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_no_shadow(header);
    call_object_setCoordinatesFromPanels_sub_80C51CC(object);

    /* fly forwards at the variant's speed */
    u32 facing = front_direction_of(object).facing_multiplier;
    const Rec_byte_80C51A0 *variant = &byte_80C51A0 + object->Param1;
    object->ExtraWord60 = (uintptr_t)variant;
    object->XVelocity = (facing * variant->unk_00) << 16;

    CollisionAlloc collision = create_collision_data(object);
    if (collision.data == NULL) {
        UnscalableResult freed = release_battle_object_memory(object);
        *walk_row = freed.mask_or_addr;
        *sound_param = freed.flag_word;
        *walk_filter = freed.offset_or_mask;
        return (MovingHitboxInit){
            {freed.value, (uintptr_t)variant, freed.flags_a + freed.flags_b},
            freed.flags_a,
            freed.flags_b,
        };
    }

    u32 frozen_self_flags = TARGET_COLLISION_TYPE_battleObject_t3_0x2_initMovingHitbox_80C51CC;
    setup_collision_data_reporting_frozen_flags(
        collision.data, object, object, SELF_COLLISION_TYPE_battleObject_t3_0x2_initMovingHitbox_80C51CC,
        TARGET_COLLISION_TYPE_battleObject_t3_0x2_initMovingHitbox_80C51CC, 0, &frozen_self_flags);

    u32 statusEffect = variant->unk_01;
    if (statusEffect != 0) {
        call_object_setCollisionStatusEffect1_sub_80C51CC(statusEffect, object);
    }
    call_battle_setCollisionHitEffectFromElement_sub_80C51CC(object);
    store_hit_and_cover_panels(object, walk_row, sound_param, walk_filter);

    /* the sound parameter is the collision bitmap that covering the panels left there */
    SoundQueueFlags sound = play_sound_effect(variant->unk_02, *sound_param);

    /* move on to the update state (clears action, phase and phase-initialised) */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (MovingHitboxInit){
        {CUR_STATE_UPDATE, previous_variant, CUR_STATE_UPDATE},
        sound.lhs,
        sound.rhs,
    };
}

AttackInitResult_sub_80C51CC init_attack_object_sub_80C51CC(BattleObject *object_addr, u32 previous_variant) {
    u32 walk_row = 0;
    u32 sound_param = 0;
    u32 walk_filter = 0;
    return init_moving_hitbox(object_addr, previous_variant, &walk_row, &sound_param, &walk_filter).result;
}

/* battleObject_t3_0x2_initMovingHitbox_80C51CC(r5 = object, r7, r8) -> r0, r7, nz, c, v */
Next battleObject_t3_0x2_initMovingHitbox_80C51CC(void) {
    u32 saved_r4 = R4, saved_lr = LR;
    MovingHitboxInit init = init_moving_hitbox(G(BattleObject, R5), R7, &R1, &R2, &R3);
    R0 = init.result.r0;
    R7 = init.result.variant;
    R4 = saved_r4, LR = saved_lr;
    SET_FLAGS_ADD(init.flags_lhs, init.flags_rhs);
    SET_FLAGS_NZ(init.result.flagValue);
    RETURN_TO_CALLER();
}

/* ── object_advanceXAndCull ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
typedef struct {
    u32 value;
    u32 value2;
    bool z;
    bool n;
} call_object_updateSprite_result_object_advanceXAndCull;
/* generated wrapper: object_updateSprite calls its typed function update_object_sprite_object_updateSprite directly (C values, no guest registers) */
static inline call_object_updateSprite_result_object_advanceXAndCull call_object_updateSprite_object_advanceXAndCull(
    BattleObject *obj) {
    struct updateSprite_out result = update_object_sprite_object_updateSprite(obj);
    return (call_object_updateSprite_result_object_advanceXAndCull){result.r0, result.next_collision_accumulator,
                                                                    result.zn_operand == 0, (s32)result.zn_operand < 0};
}

void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum { OBJECT_HEADER_FLAG_VISIBLE = 0x2 };

/* Value with the sign bit set, standing for a negative sprite update status. */
#define NEGATIVE_STATUS_SOURCE 0x80000000u

/* Destroy path: clear the object's collision region, hide it,
 * and switch it to the DESTROY state. */
static AdvanceResult destroy_object_after_collision(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);

    ObjectHeader *header = (ObjectHeader *)obj;
    header->Flags &= ~OBJECT_FLAG_VISIBLE;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    /* The flags the original leaves come from the destroy state value. */
    return (AdvanceResult){CUR_STATE_DESTROY, OBJECT_HEADER_FLAG_VISIBLE, CUR_STATE_DESTROY};
}

/* Advance a battle object one step along X. Cull it if it has hit a collision,
 * the battle is over or it is on an invalid panel, otherwise present it and
 * update its sprite. The carried, variant and extra values are not used here. */
AdvanceResult advance_object_x_and_cull(BattleObject *object, u32 carried_value, u32 variant, u32 extra_value) {
    /* The shared interface passes the object's address as a number. */
    BattleObject *obj = object;

    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    if (obj->CollisionDataPtr->FlagsFromCollision != 0 || check_battle_over().result != 0) {
        return destroy_object_after_collision(obj);
    }

    u32 *positionX = (u32 *)&obj->X; /* the whole fixed-point word */
    *positionX += obj->XVelocity;

    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(obj);
    if (panel.resultX == 0) {
        return destroy_object_after_collision(obj);
    }

    present_collision_data(obj);
    call_object_updateSprite_result_object_advanceXAndCull sprite =
        call_object_updateSprite_object_advanceXAndCull(object);

    u32 statusSource = sprite.z ? 0 : (sprite.n ? NEGATIVE_STATUS_SOURCE : 1);
    return (AdvanceResult){sprite.value, sprite.value2, statusSource};
}

Next object_advanceXAndCull(void) {
    u32 incoming_r4 = R4;
    u32 incoming_r6 = R6;
    advance_object_x_and_cull(G(BattleObject, R5), R4, R7, R8);
    R4 = incoming_r4;
    R6 = incoming_r6;
    RETURN_TO_CALLER();
}

/* ── object_spawnKind2AndInitBase ── */
/*
 * object_spawnKind2AndInitBase: Pushes caller's args, calls object_spawnType3 with kind=2 in r0, then on
 * success calls BasicBattleObjectInitialize with r0 set to the caller's original r5 (a parent/entity argument)
 * and r1-r3 restored from the saved caller registers; on spawn failure (Z set) the initializer is skipped.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080C529A-080C52B0
 * THUMB, bn6f asm31.s:31281). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_spawnKind2AndInitBase_typed) */
static Next L_object_spawnKind2AndInitBase(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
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
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080C529A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080C529C: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080C529E: mov r0, #2 */
    r0 = 2;
    /* 080C52A0: bl object_spawnType3 */
    {
        R0 = r0;
        LR = (u32)0x80C52A4 | 1u;
        CALL_LEAF(object_spawnType3, 0x80C52A4);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80C52A4);
    }
    /* 080C52A4: mov r0, r5 */
    r0 = ADDS(r5, 0);
    nz = r0;
    /* 080C52A6: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080C52A8: beq locret_80C52AE */
    if (COND_EQ) {
        goto L_080C52AE;
    }
    /* 080C52AA: bl BasicBattleObjectInitialize */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R5 = r5;
        LR = (u32)0x80C52AE | 1u;
        CALL_LEAF(BasicBattleObjectInitialize, 0x80C52AE);
        lr = LR;
        RET_ASSERT(0x80C52AE);
    }
L_080C52AE:;
    /* 080C52AE: pop {pc} */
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
static void object_spawnKind2AndInitBase_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 spawn_init_arguments,
                                               u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = spawn_init_arguments;
    R6 = a6;
    u32 return_address = LR;
    run(L_object_spawnKind2AndInitBase);
    LR = return_address;
}

/*
 * object_spawnKind2AndInitBase(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = spawn_init_arguments, r6 = a6)
 * -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_spawnKind2AndInitBase(void) {
    object_spawnKind2AndInitBase_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── battle_t3id3_main_80c52b0 ── */
void init_chained_collision(BattleObject *obj);
void step_lifetime_destroy_on_hit(BattleObject *object);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Runs the handler for the object's current state. */
static void run_current_state_handler(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_chained_collision(object);
        break;
    case CUR_STATE_UPDATE:
        step_lifetime_destroy_on_hit(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        break; /* past the end of the three-entry table: out of domain */
    }
}

/* battle_t3id3_main_80c52b0: dispatches the current state's handler for the battle object. */
Next battle_t3id3_main_80c52b0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_current_state_handler(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepInitializeChainedCollision_80C52D0 ── */
CollisionAlloc create_collision_data(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_collision_status_effect(u8 status, BattleObject *object);
PackedParamResult set_collision_packed_param(BattleObject *object, u32 low, u32 high);
u32 present_collision_data(BattleObject *battle_object);
void step_lifetime_destroy_on_hit(BattleObject *object);

/* First step of a chained collision object: snap it to its panel, build and present
 * its collision data, then run the first update step. The object is freed instead if
 * its panel is invalid or no collision data could be created. */
void init_chained_collision(BattleObject *obj) {
    if (check_current_panel(obj).resultX == 0) {
        release_battle_object_memory(obj);
        return;
    }

    /* place the object at the world position of its panel */
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(panel_x, panel_y);
    obj->XCoord = position.x;
    obj->YCoord = position.y;

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    /* configure the collision from the object's spawn parameters */
    u32 table_self = obj->Param4;
    u32 table_target = obj->Param3;
    u32 hit_modifier = obj->ExtraWord60;
    u32 frozen_self_flags = table_target;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, table_self, table_target, hit_modifier,
                                                &frozen_self_flags);

    u32 region = obj->Param1;
    collision->Region = region;
    set_collision_hit_effect(obj, obj->Param2);

    u32 status_effect = obj->ExtraWord64;
    if (status_effect != 0) {
        set_collision_status_effect(status_effect, obj);
    }

    u32 packed_low = obj->ExtraWord68;
    if (packed_low != 0) {
        u32 packed_high = obj->ExtraWord6c;
        set_collision_packed_param(obj, packed_low, packed_high);
    }

    present_collision_data(obj);

    /* switch to the update state and run its first step right away */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    step_lifetime_destroy_on_hit(obj);
}

/* battleObject_stepInitializeChainedCollision_80C52D0(r5 = battle object) */
Next battleObject_stepInitializeChainedCollision_80C52D0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_chained_collision(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_object_stepLifetimeDestroyOnHit_80C532E ── */
void free_collision_data(CollisionData *collisionData);
enum { REPORTED_COLLISION_FLAGS = 0xC000000 /* the collision flags that the object's owner gets */ };

/* Per-frame update of a collision object: report what it hit through the pointer in its extra variables, and free it
 * once it has hit something or its timer has run out. */
void step_lifetime_destroy_on_hit(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);
    u32 flags = object->CollisionDataPtr->FlagsFromCollision;
    if (object->ExtraWords70 != NULL) {
        *object->ExtraWords70 = flags & REPORTED_COLLISION_FLAGS;
    }
    if (flags == 0) {
        s32 frames_left = object->Timer - 1;
        object->Timer = frames_left;
        if (frames_left > 0) {
            /* the original presents the address of the report here */
            present_collision_data(object);
            return;
        }
    }
    clear_collision_region_object_clearCollisionRegion(object);
    free_collision_data(object->CollisionDataPtr);
    release_battle_object_memory(object);
}

/* battle_object_stepLifetimeDestroyOnHit_80C532E(r5 = battle object) */
Next battle_object_stepLifetimeDestroyOnHit_80C532E(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    step_lifetime_destroy_on_hit(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_spawnCollisionRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { COLLISION_REGION_OBJECT = 3, REGION_COLOR_BYTE_MASK = 0xFF, REGION_RESULT_COMPLETE = 0xFFFFFFFF };

/* Spawn a collision region using the template object's alliance and facing. */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors) {
    SpawnedBattleObject spawned = spawn_type3(COLLISION_REGION_OBJECT, panel_y, element, spawn_z, spawn_params);
    BattleObject *obj = spawned.object;
    u32 result_x = panel_x;
    u32 result_y = panel_y;
    u32 carry = 0;

    if (obj != NULL) {
        obj->PanelX = panel_x;
        obj->PanelY = panel_y;
        obj->Element = element;
        obj->DamageAndStaminaDamageCounterDisabler = damage;
        obj->AllianceAndDirectionFlip = template_obj->AllianceAndDirectionFlip;

        /* Store each color byte in a separate extra word. */
        obj->ExtraWord60 = region_colors & REGION_COLOR_BYTE_MASK;
        obj->ExtraWord64 = (region_colors >> 8) & REGION_COLOR_BYTE_MASK;
        obj->ExtraWord68 = (region_colors >> 16) & REGION_COLOR_BYTE_MASK;
        obj->ExtraWord6c = (region_colors >> 24) & REGION_COLOR_BYTE_MASK;
        obj->ExtraWord70 = 0;

        /* The final color shift leaves bit 23 in carry. */
        carry = (region_colors >> 23) & 1;
        result_x = 0;
        result_y = REGION_COLOR_BYTE_MASK;
    }

    /* The addition produces zero with the carry from the color shift. */
    return (CollisionRegionResult){obj,
                                   result_x,
                                   result_y,
                                   element,
                                   template_obj,
                                   .flag_a = 0u - carry,
                                   .flag_b = carry,
                                   .done_mask = REGION_RESULT_COMPLETE};
}

Next object_spawnCollisionRegion(void) {
    CollisionRegionResult res = spawn_collision_region_impl(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = (u32)(uintptr_t)res.object;
    R1 = res.panel_x;
    R2 = res.panel_y;
    R3 = res.element;
    R5 = (u32)(uintptr_t)res.template_object;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── object_spawnDimmingCollisionRegion ── */
/* object_spawnDimmingCollisionRegion: spawn a collision region and, if one was
 * created, flag it to keep updating during time-stop. */

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* The region result, plus the element value the spawn hands back alongside it. */

DimmingRegionSpawn spawn_and_flag_region(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                         BattleObject *template_obj, u32 damage, u32 region_colors) {
    CollisionRegionResult spawned = spawn_collision_region_impl(panel_x, panel_y, element, spawn_z, spawn_params,
                                                                template_obj, damage, region_colors);

    DimmingRegionSpawn spawn;
    spawn.region_result.region = (ObjectHeader *)spawned.object;
    spawn.region_result.aux1 = spawned.panel_x;
    spawn.region_result.aux2 = spawned.panel_y;
    spawn.region_result.cmp = 0;
    spawn.element = spawned.element;

    /* No region: everything stays as the spawn returned it. */
    if (spawned.object == NULL) {
        return spawn;
    }

    /* Region created: set the time-stop flag in its header, keeping the other flags. */
    u32 flags = spawned.object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    spawned.object->Flags = flags;

    spawn.region_result.aux1 = flags;
    spawn.region_result.aux2 = OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    spawn.region_result.cmp = flags;
    return spawn;
}

DimmingRegionResult spawn_dimming_region(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                         BattleObject *template_obj, u32 damage, u32 region_colors) {
    return spawn_and_flag_region(panel_x, panel_y, element, spawn_z, spawn_params, template_obj, damage, region_colors)
        .region_result;
}

/* object_spawnDimmingCollisionRegion(r0..r7) -> r0 r1 r2 r3 */
Next object_spawnDimmingCollisionRegion(void) {
    DimmingRegionSpawn spawn = spawn_and_flag_region(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = (u32)(uintptr_t)spawn.region_result.region;
    R1 = spawn.region_result.aux1;
    R2 = spawn.region_result.aux2;
    R3 = spawn.element;
    RETURN_TO_CALLER();
}
