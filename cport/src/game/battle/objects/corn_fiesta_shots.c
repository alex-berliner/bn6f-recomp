/*
 * battle/objects/corn_fiesta_shots.c
 * The shots of CornFsta.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xaa_80DAA28 ── */
/* the handlers of off_80DAA3C (typed functions, called directly) */
void init_forward_object(BattleObject *object);
u32 update_collision_by_action(u32 carried_value, u32 object_addr, const BattleObject *obj, u32 saved_value,
                               u32 kept_value, u32 *carried_out);
void destroy_object_clear_extra_flag(BattleObject *object);
static void update_forward_object(BattleObject *object, u32 carried_value, u32 saved_value, u32 kept_value) {
    u32 state = object->CurState;
    /* State handler table in ROM, indexed by byte offset */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_forward_object(object);
        break;
    case CUR_STATE_UPDATE: {
        u32 carried;
        update_collision_by_action(carried_value, (uintptr_t)object, object, saved_value, kept_value, &carried);
        break;
    }
    case CUR_STATE_DESTROY:
        destroy_object_clear_extra_flag(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf733b580) */
        break;
    }
}

/* t3_0xaa_80DAA28(battle object in R5); outputs are whatever the state handler leaves */
Next t3_0xaa_80DAA28(void) {
    update_forward_object(G(BattleObject, R5), R4, R7, R8);
    RETURN_TO_CALLER();
}

/* ── spawn_initForwardObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_spawn_initForwardObject(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_spawn_initForwardObject(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_spawn_initForwardObject(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
typedef struct {
    u32 value;
    bool z;
    bool n;
} call_object_freeMemory_result_spawn_initForwardObject;
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline call_object_freeMemory_result_spawn_initForwardObject call_object_freeMemory_spawn_initForwardObject(
    BattleObject *obj) {
    UnscalableResult result = release_battle_object_memory(obj);
    return (call_object_freeMemory_result_spawn_initForwardObject){
        result.value, (u32)result.flags_a + (u32)result.flags_b == 0,
        (s32)((u32)result.flags_a + (u32)result.flags_b) < 0};
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline void call_object_setupCollisionData_spawn_initForwardObject(CollisionData *r0, u32 table_self,
                                                                          u32 table_target, u32 hit_modifier,
                                                                          BattleObject *r5) {
    setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier);
}

u32 present_collision_data(BattleObject *battle_object);

enum {
    FORWARD_OBJECT_SELF_COLLISION_TYPE = 0x3D,
    FORWARD_OBJECT_TARGET_COLLISION_TYPE = 5,
};

/* First-frame setup of a projectile-like object that travels forward: place it on
 * its panel, point it toward the front and give it collision data.
 * The object is freed if no collision data slot is available. */
void init_forward_object(BattleObject *object) {
    call_object_setCoordinatesFromPanels_spawn_initForwardObject(object);
    object->XVelocity = call_object_getFrontDirection_spawn_initForwardObject(object);

    CollisionData *collision = call_object_createCollisionData_spawn_initForwardObject(object);
    if (collision == 0) {
        call_object_freeMemory_spawn_initForwardObject(object);
        return;
    }

    call_object_setupCollisionData_spawn_initForwardObject(collision, FORWARD_OBJECT_SELF_COLLISION_TYPE,
                                                           FORWARD_OBJECT_TARGET_COLLISION_TYPE, 0, object);

    CollisionData *collisionData = object->CollisionDataPtr;
    collisionData->PrimaryElement = 0;
    present_collision_data(object);

    object->ExtraWord70 = 0;
    object->ExtraWord6c = 0;
    object->ExtraWord60 = BATTLE_OBJ_EXTRA_ATTACK_STEP;

    /* switch to the update state, clearing action, phase and phase-initialized */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* spawn_initForwardObject(r5 = battle object, r8) */
Next spawn_initForwardObject(void) {
    u32 savedR4 = R4; /* callees run register code that may change these; the original keeps them */
    u32 savedR7 = R7;
    u32 savedLr = LR;
    init_forward_object(G(BattleObject, R5));
    R4 = savedR4;
    R7 = savedR7;
    LR = savedLr;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionByAction ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
StepPanelXResult step_panel_x_until_hit(BattleObject *obj, u32 damage);
u32 cornfiesta_update(BattleObject *obj, u32 obj_addr, const u32 *alliance_params, const s8 *candidates, u32 handler);

/* CurAction is a byte offset into the handler table off_80DAAB4. */
enum { ACTION_STEP_PANEL_X = 0, ACTION_CORNFIESTA = 4 };

typedef struct {
    u32 object_addr;
    u32 navi_stats_addr;
} CollisionUpdateResult;

/* Pull the object's collision data, run the update for its current action,
 * then present the collision data again.
 * damage is what the panel step hands to its burst. */
static CollisionUpdateResult run_collision_update_object_updateCollisionByAction(BattleObject *object, u32 object_addr,
                                                                                 u32 damage, u32 navi_stats_addr) {

    remove_collision_data_object_removeCollisionData(object);

    switch (object->CurAction) {
    case ACTION_STEP_PANEL_X:
        step_panel_x_until_hit(object, damage);
        break;
    case ACTION_CORNFIESTA:
        /* the Cornfiesta parameter table is a ROM table known only by its address */
        cornfiesta_update(object, object_addr, cornfiesta_handlers, byte_80DACC0,
                          off_80DAAB4[ACTION_CORNFIESTA / sizeof(u32)]);
        break;
    default:
        break; /* past the end of the handler table: never used */
    }

    present_collision_data(object);

    return (CollisionUpdateResult){object_addr, navi_stats_addr};
}

/* Collision update for callers that have no burst damage to hand on.
 * Returns the navi stats address as it was passed in. */
u32 update_collision_by_action(u32 entry_word, u32 object_addr, const BattleObject *obj, u32 navi_stats_addr,
                               u32 collision_data_addr, u32 *word_out) {
    *word_out = entry_word;
    return run_collision_update_object_updateCollisionByAction(obj, object_addr, 0, navi_stats_addr).navi_stats_addr;
}

/* object_updateCollisionByAction(r5 = battle object) */
Next object_updateCollisionByAction(void) {
    CollisionUpdateResult result = run_collision_update_object_updateCollisionByAction(G(BattleObject, R5), R5, R6, R7);
    R5 = result.object_addr;
    R7 = result.navi_stats_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepPanelXUntilHit_80DAABC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80DAABC(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_80DAABC(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
SpawnedObject_battleObject_spawnType3Child_80C67D8 spawn_type3_object_10(u32 x, u32 y, u32 z, u32 spawn_arg,
                                                                         u32 spawn_params, BattleObject *parent,
                                                                         u32 damage);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);

enum { BURST_SPAWN_PARAMS = 0xFF, BURST_SHAKE_MAGNITUDE = 1, BURST_SHAKE_FRAMES = 0x14 };

/* Burst on the current panel: spawn the follow-up object with this one's element and
 * damage, shake the camera, drop the collision region and move to the wait-anim action. */
static StepPanelXResult projectile_burst(BattleObject *obj) {
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    SpawnedObject_battleObject_spawnType3Child_80C67D8 spawned =
        spawn_type3_object_10(panelX, panelY, element, 0, BURST_SPAWN_PARAMS, obj, damage);
    /* with no free slot the original's flag write goes to address 0 and has no effect */
    if (spawned.object != NULL) {
        spawned.object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }

    camera_initShakeEffect(BURST_SHAKE_MAGNITUDE, BURST_SHAKE_FRAMES);
    clear_collision_region_object_clearCollisionRegion(obj);

    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;

    return (StepPanelXResult){0, damage};
}

/* Per-frame update of a moving attack object: burst if it hit something, otherwise
 * advance by XVelocity panels. It is destroyed once it leaves the field, and bursts
 * when its step counter (ExtraVars) runs down. */
StepPanelXResult step_panel_x_until_hit(BattleObject *obj, u32 damage) {
    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        return projectile_burst(obj);
    }

    obj->PanelX += obj->XVelocity;
    call_object_setCoordinatesFromPanels_sub_80DAABC(obj);
    call_object_updateCollisionPanels_sub_80DAABC(obj);

    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(obj);
    if (panel.resultX == 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return (StepPanelXResult){0, damage};
    }

    if ((s32)--obj->ExtraWord60 <= 1) {
        return projectile_burst(obj);
    }

    /* still flying */
    return (StepPanelXResult){panel.resultY, damage};
}

/* battleObject_stepPanelXUntilHit_80DAABC(r5 = battle object) */
Next battleObject_stepPanelXUntilHit_80DAABC(void) {
    StepPanelXResult result = step_panel_x_until_hit(G(BattleObject, R5), R6);
    R1 = result.panelRow;
    RETURN_TO_CALLER();
}

/* ── object_cornfiestaUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
typedef struct {
    u32 result;
    u32 lastByte;
} call_battle_isBattleOver_result_object_cornfiestaUpdate;
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline call_battle_isBattleOver_result_object_cornfiestaUpdate call_battle_isBattleOver_object_cornfiestaUpdate(
    void) {
    BattleOverResult result = check_battle_over();
    return (call_battle_isBattleOver_result_object_cornfiestaUpdate){result.result, result.lastByte};
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_object_cornfiestaUpdate(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

PickedPanel_sub_80DAC0C choose_cornfiesta_panel(BattleObject *obj, BattleObject *obj_addr, const u32 *alliance_params,
                                                const s8 *candidates);
SpawnedObject_battleObject_spawnType3Child_80C67D8 spawn_type3_object_10(u32 x, u32 y, u32 z, u32 spawn_arg,
                                                                         u32 spawn_params, BattleObject *parent,
                                                                         u32 damage_counter_disabler);

enum {
    CORNFIESTA_FRAMES_PER_STRIKE = 8, /* frames between two corn drops */
    CORNFIESTA_STRIKE_LIMIT = 0x10,   /* the attack ends on this strike tick */
    CORNFIESTA_HISTORY_SLOTS = 3,     /* recently targeted panels remembered */
    CORN_SPAWN_PARAMS = 0xFF,         /* spawn parameters of the dropped attack object */
    CORN_SHAKE_MAGNITUDE = 1,
    CORN_SHAKE_FRAMES = 0x14
};

/* Controller's ExtraVars, layout as this function uses it: ring of recently targeted panels
 * (x | y << 4) and its write index. */
typedef struct {
    u8 pad_00[0x0C];
    u8 PanelHistory[CORNFIESTA_HISTORY_SLOTS];
    u8 pad_0F[1];
    s32 HistoryIndex;
} CornfiestaVars;

/* End the attack: put the controller object into its destroy state. */
static void cornfiesta_destroy(BattleObject *obj) {
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame update of the Cornfiesta controller: every 8 frames, drop an attack on a
 * chosen panel and shake the screen, until the strikes run out, the battle ends or no
 * panel can be chosen.
 * Returns handler unchanged while waiting or when the strikes run out; otherwise the
 * value the last step leaves behind (battle check, panel choice or shake duration). */
u32 cornfiesta_update(BattleObject *obj, u32 obj_addr, const u32 *alliance_params, const s8 *candidates, u32 handler) {
    u32 timer = obj->Timer + 1;
    obj->Timer = timer;
    if (timer < CORNFIESTA_FRAMES_PER_STRIKE) {
        return handler;
    }
    obj->Timer = 0;

    u32 strikes = obj->Timer2 + 1;
    obj->Timer2 = strikes;
    if (strikes >= CORNFIESTA_STRIKE_LIMIT) {
        cornfiesta_destroy(obj);
        return handler;
    }

    call_battle_isBattleOver_result_object_cornfiestaUpdate battle = call_battle_isBattleOver_object_cornfiestaUpdate();
    if (battle.result != 0) {
        cornfiesta_destroy(obj);
        return battle.lastByte;
    }

    PickedPanel_sub_80DAC0C panel = choose_cornfiesta_panel(obj, obj, alliance_params, candidates);
    if (panel.panel_x == 0) {
        cornfiesta_destroy(obj);
        return panel.panel_y;
    }

    /* spawn the attack object on the chosen panel and let it update during time stop */
    SpawnedObject_battleObject_spawnType3Child_80C67D8 spawned =
        spawn_type3_object_10(panel.panel_x, panel.panel_y, obj->Element, 0, CORN_SPAWN_PARAMS, obj,
                              obj->DamageAndStaminaDamageCounterDisabler);
    spawned.object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    /* remember the targeted panel */
    CornfiestaVars *vars = (CornfiestaVars *)obj->ExtraVars;
    vars->PanelHistory[vars->HistoryIndex] = panel.panel_x | (panel.panel_y << 4);

    s32 next_slot = vars->HistoryIndex + 1;
    if (next_slot >= CORNFIESTA_HISTORY_SLOTS) {
        next_slot = 0;
    }
    vars->HistoryIndex = next_slot;

    call_camera_initShakeEffect_80302a8_object_cornfiestaUpdate(CORN_SHAKE_MAGNITUDE, CORN_SHAKE_FRAMES);
    return CORN_SHAKE_FRAMES;
}

/* object_cornfiestaUpdate(r5 = battle object) */
Next object_cornfiestaUpdate(void) {
    R1 = cornfiesta_update(G(BattleObject, R5), R5, G(u32, A_off_80DABFC), G(s8, A_byte_80DACC0), R1);
    RETURN_TO_CALLER();
}

/* ── battle_destroyObjectClearExtraFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_battle_destroyObjectClearExtraFlag(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy a battle object. If its extra word holds a pointer to a flag byte owned by
 * someone else, clear that byte first so the owner sees this object is gone. */
void destroy_object_clear_extra_flag(BattleObject *object) {
    u8 *owner_flag = object->ExtraBytes64;

    if (owner_flag != NULL) {
        *owner_flag = 0;
    }

    call_object_genericDestroy_battle_destroyObjectClearExtraFlag(object);
}

/* battle_destroyObjectClearExtraFlag(r5 = battle object) */
Next battle_destroyObjectClearExtraFlag(void) {
    destroy_object_clear_extra_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnAttackChildObject_80DAB9C ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    ATTACK_CHILD_OBJECT_INDEX = 0xAA,  /* type 3 object spawned here */
    SPAWNED_OBJECT_HEADER_FLAG = 0x10, /* header flag set on every object spawned here */
    MARKER_SET = 1                     /* tells the caller that its child exists */
};

/* Spawn the attack child object (type 3) on behalf of `parent`.
 * The new object remembers the caller's marker byte, which is set if present.
 * Returns the header flag if the object was spawned, else panelY, along with the parent. */
SpawnObjectAAResult spawn_type3_object_aa(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                          BattleObject *parent, u32 damageCounterDisabler, u8 *marker) {
    /* The spawn takes its position arguments starting at panelY. */
    SpawnedBattleObject spawned = spawn_type3(ATTACK_CHILD_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);
    if (spawned.object == NULL) {
        return (SpawnObjectAAResult){panelY, (uintptr_t)parent};
    }

    BattleObject *child = spawned.object;
    basic_battle_object_initialize(child, panelX, panelY, element, parent, damageCounterDisabler);

    child->ExtraWord64 = (uintptr_t)marker;
    if (marker != 0) {
        *marker = MARKER_SET;
    }

    child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return (SpawnObjectAAResult){SPAWNED_OBJECT_HEADER_FLAG, (uintptr_t)parent};
}

Next battleObject_spawnAttackChildObject_80DAB9C(void) {
    SpawnObjectAAResult result = spawn_type3_object_aa(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u8, R7));
    R2 = result.panel_y_or_header_flag;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── chooseCornfiestaPanelXY_80DABC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py).
 * The tool supplies these; only the result field names are changed here. */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_chooseCornfiestaPanelXY_80DABC4(void) {
    return advance_rng_GetRNG().result;
}

PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check_by_alliance(u32 panelX, u32 panelY, BattleObject *object,
                                                                    const u32 *allianceParams, const s8 *candidates);
PickedPanel_sub_80DAC0C pick_random_target_panel_battle_pickRandomPanelIn3x3AvoidRecent_80DAC0C(u32 center_x,
                                                                                                u32 center_y,
                                                                                                BattleObject *object);

enum {
    PANEL_CHECK_ROLL_LIMIT = 6, /* rolls below this (of 16) check the object's own panel first */
    ROLL_RANGE_MASK = 0xF,      /* the roll is the low 4 bits of the RNG value: 0..15 */
};

/* Cornfiesta's choice of panel. In 6 of 16 rolls the alliance-dependent panel check is
 * run first, given the panel the object is standing on, and if it yields a result that
 * is the choice. Otherwise (and in the other 10 of 16) the neighbor-panel picker
 * chooses, starting from the object's panel. */
PickedPanel_sub_80DAC0C choose_cornfiesta_panel(BattleObject *obj, BattleObject *obj_addr, const u32 *alliance_params,
                                                const s8 *candidates) {
    u32 roll = call_GetRNG_chooseCornfiestaPanelXY_80DABC4() & ROLL_RANGE_MASK;

    if (roll < PANEL_CHECK_ROLL_LIMIT) {
        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        PanelFlagResult_panelFlagCheck_8015D80 check =
            panel_flag_check_by_alliance(panel_x, panel_y, obj, alliance_params, candidates);
        if (check.resultBits != 0) {
            PickedPanel_sub_80DAC0C checked;
            checked.panel_x = check.resultBits;
            /* the search's Y when it provides one, else the Y it was given */
            checked.panel_y = (check.pickedY & check.keepMask) | (panel_y & ~check.keepMask);
            return checked;
        }
    }

    return pick_random_target_panel_battle_pickRandomPanelIn3x3AvoidRecent_80DAC0C(obj->PanelX, obj->PanelY, obj_addr);
}

/* chooseCornfiestaPanelXY_80DABC4(R5 = battle object) -> R0 = panel X, R1 = panel Y */
Next chooseCornfiestaPanelXY_80DABC4(void) {
    PickedPanel_sub_80DAC0C chosen =
        choose_cornfiesta_panel(G(BattleObject, R5), G(BattleObject, R5), G(u32, A_off_80DABFC), G(s8, A_byte_80DACC0));
    R0 = chosen.panel_x;
    R1 = chosen.panel_y;
    RETURN_TO_CALLER();
}

/* ── battle_panelFlagCheckByAlliance ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);

/* Run the filtered panel pick starting from panel (panelX, panelY), using the panel-flag
 * arguments that match the alliance of the battle object. allianceParams holds one argument
 * pair per alliance; candidates is the list of relative panel offsets to try. */
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check_by_alliance(u32 panelX, u32 panelY, BattleObject *object,
                                                                    const u32 *allianceParams, const s8 *candidates) {
    PanelParamPair flagArgs = get_alliance_dependent_panel_param_args(allianceParams, object);

    return panel_flag_check(panelX, panelY, flagArgs.param, flagArgs.args, candidates, object);
}

/* battle_panelFlagCheckByAlliance(panel X, panel Y, battle object) -> result */
Next battle_panelFlagCheckByAlliance(void) {
    R4 = A_byte_80DACC0;
    PanelFlagResult_panelFlagCheck_8015D80 check =
        panel_flag_check_by_alliance(R0, R1, G(BattleObject, R5), G(u32, A_off_80DABFC), G(s8, A_byte_80DACC0));
    u32 leftoverR1 = R1;
    R0 = check.resultBits;
    R1 = (check.pickedY & check.keepMask) | (leftoverR1 & ~check.keepMask);
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelIn3x3AvoidRecent_80DAC0C ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelTest test_panel(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
PositiveRngResult step_positive_rng(void);

/* The panels around (and including) the target are (dx, dy) byte pairs, ended by a marker. */
enum {
    PANEL_OFFSETS_END = 0x7F,
    PANEL_OFFSET_SIZE = 2,
    MAX_CANDIDATE_PANELS = 12,
    RECENT_PANELS_OFFSET = 0xC, /* last three shots, within the object's extra variables */
    PACKED_PANEL_X_MASK = 7
};

/* Is this panel (packed as x | y << 4) one of the object's last three shots? */
static bool was_recently_hit(BattleObject *object, u32 packed_panel) {
    const Rec_was_recently_hit_recent *recent =
        (const Rec_was_recently_hit_recent *)&object->ExtraVars[RECENT_PANELS_OFFSET];

    return packed_panel == recent->unk_00 || packed_panel == recent->unk_01 || packed_panel == recent->unk_02;
}

/* Pick a random panel around (center_x, center_y) that passes the object's
 * alliance-dependent panel check, preferring panels not among its last three shots. */
static PickedPanel_sub_80DAC0C pick_random_target_panel_inner(u32 center_x, u32 center_y, BattleObject *object) {
    u8 fresh_panels[MAX_CANDIDATE_PANELS]; /* valid and not recently hit */
    u8 valid_panels[MAX_CANDIDATE_PANELS]; /* every valid panel */
    u32 fresh_count = 0;
    u32 valid_count = 0;
    u32 last_panel_aux = 0;
    PickedPanel_sub_80DAC0C picked;

    PanelParamPair params = get_alliance_dependent_panel_param_args(dword_80DACB0, object);
    u32 flags_wanted = params.param;
    u32 flags_unwanted = params.args;

    for (const s8 *offset = byte_80DACC0; offset[0] != PANEL_OFFSETS_END; offset += PANEL_OFFSET_SIZE) {
        u32 x = offset[0] + center_x;
        u32 y = offset[1] + center_y;

        PanelTest test = test_panel(x, y, flags_wanted, flags_unwanted);
        last_panel_aux = test.check.panel_aux;
        if (test.check.result == 0) {
            continue;
        }

        u32 packed_panel = x | (y << 4);
        valid_panels[valid_count++] = packed_panel;
        if (!was_recently_hit(object, packed_panel)) {
            fresh_panels[fresh_count++] = packed_panel;
        }
    }

    /* Fall back to all valid panels if every one of them was hit recently. */
    const u8 *candidates = fresh_panels;
    u32 count = fresh_count;
    if (count == 0) {
        candidates = valid_panels;
        count = valid_count;
    }

    if (count == 0) {
        /* No valid panel: Y is left as the last panel check's second result. */
        picked.panel_x = 0;
        picked.panel_y = last_panel_aux;
        return picked;
    }

    u32 random = step_positive_rng().value;
    u32 packed_panel = candidates[bios_divide(random, count).remainder];

    picked.panel_x = packed_panel & PACKED_PANEL_X_MASK;
    picked.panel_y = packed_panel >> 4;
    return picked;
}

PickedPanel_sub_80DAC0C pick_random_target_panel_battle_pickRandomPanelIn3x3AvoidRecent_80DAC0C(u32 center_x,
                                                                                                u32 center_y,
                                                                                                BattleObject *object) {
    return pick_random_target_panel_inner(center_x, center_y, object);
}

/* battle_pickRandomPanelIn3x3AvoidRecent_80DAC0C(r0 = panel X, r1 = panel Y, r5 = battle object) -> r0 = X, r1 = Y; C and V clear */
Next battle_pickRandomPanelIn3x3AvoidRecent_80DAC0C(void) {
    PickedPanel_sub_80DAC0C picked =
        pick_random_target_panel_battle_pickRandomPanelIn3x3AvoidRecent_80DAC0C(R0, R1, G(BattleObject, R5));
    R0 = picked.panel_x;
    R1 = picked.panel_y;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}
