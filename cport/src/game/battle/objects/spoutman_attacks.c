/*
 * battle/objects/spoutman_attacks.c
 * Attack objects of SpoutMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x17_80C6DCC ── */
u32 battle_initShadowlessObject_impl(BattleObject *obj);
u32 update_battle_object_sub_80C6E50(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

enum {
    /* CurState values: byte offsets of the state handlers */
    /* Param1 value of an object whose sprite follows the time stop rules */
    PARAM1_TIMESTOP_SPRITE_t3_0x17_80C6DCC = 4,
};

/* Run the handler for the object's state, then the sprite updater selected by
 * Param1. */
static void run_object_update(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        battle_initShadowlessObject_impl(obj);
        break;
    case CUR_STATE_UPDATE:
        update_battle_object_sub_80C6E50(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* outside the handler table: out of domain */
        break;
    }

    if (obj->Param1 == PARAM1_TIMESTOP_SPRITE_t3_0x17_80C6DCC) {
        update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj);
    } else {
        step_paused_sprite(obj); /* the updater's result is not used */
    }
}

/* t3_0x17_80C6DCC(r5 = object) -> r5 = object */
Next t3_0x17_80C6DCC(void) {
    u32 object = R5;
    run_object_update(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initShadowlessObject ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 update_battle_object_sub_80C6E50(BattleObject *obj);

/* Arguments of sprite_load for the shadowless object's sprite. */
enum { SHADOWLESS_SPRITE_LOAD_FLAGS = 0x80, SHADOWLESS_SPRITE_CATEGORY = 0x10, SHADOWLESS_SPRITE_INDEX = 0x20 };

/* Initialize a shadowless battle object: set coordinates, load sprite (no shadow),
 * bump Z/Y by 1, make it visible, reset animation to frame 0 with palette 0, apply
 * current flip, then enter CUR_STATE_UPDATE and run its first update.
 * Returns the object pointer that the update leaves behind. */
u32 battle_initShadowlessObject_impl(BattleObject *obj) {
    /* Position the object from its current panel location. */
    set_coordinates_from_panels(obj);

    /* Start one unit up in Z and one further in Y. */
    obj->Z16 = 0;
    obj->Z16++;
    obj->Y16++;

    load_object_sprite_sprite_load(SHADOWLESS_SPRITE_LOAD_FLAGS, SHADOWLESS_SPRITE_CATEGORY, SHADOWLESS_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Reset animation to frame 0, then load animation data and palette 0. */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);

    /* Mirror the object's current flip onto its sprite. */
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* Advance the state machine to the update phase. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return update_battle_object_sub_80C6E50(obj);
}

/* battle_initShadowlessObject: 0x080C6DFC
 * inputs:  r5 (object), r10, lr
 * outputs: r5, r8, r9, r10, r11, r12  (as battle_objectUpdateDestroyOrRunAction_80C6E50 leaves them) */
Next battle_initShadowlessObject(void) {
    R5 = battle_initShadowlessObject_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateDestroyOrRunAction_80C6E50 ── */
u32 dimming_column_attack(BattleObject *obj, BattleObject *objAddr);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);

/* Byte offsets into the object's action handler table. */
enum { ACTION_DIMMING_COLUMN_ATTACK = 0 };

/* Destroy the object: CUR_STATE_DESTROY goes into its state field. */
static void set_state_destroy_sub_80C6E50(BattleObject *obj) {
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame update for a battle object. It is destroyed when the battle-over check
 * gives a nonzero result, or when Param1 is not 4 and its related object is not in
 * action 0x0B. Otherwise, while time is stopped (for objects with Param1 != 4) it does
 * nothing. Otherwise it runs the handler for its current action.
 * Returns the object address, or what the action handler returns in its place. */
u32 update_battle_object_sub_80C6E50(BattleObject *obj) {
    u32 object_addr = (uintptr_t)obj;
    u32 param1;
    BattleObject *related;

    if (check_battle_over().result != 0) {
        set_state_destroy_sub_80C6E50(obj);
        return object_addr;
    }

    param1 = obj->Param1;
    if (param1 != BATTLE_OBJECT_PARAM1_MOVE) {
        related = obj->RelatedObject1Ptr;
        if (related->CurAction != CUR_ACTION_FOLLOW_OWNER) {
            set_state_destroy_sub_80C6E50(obj);
            return object_addr;
        }
        /* time is stopped: leave the object alone this frame */
        if (battle_time_stop_flag() != 0) {
            return object_addr;
        }
    }

    switch (obj->CurAction) {
    case ACTION_DIMMING_COLUMN_ATTACK:
        return dimming_column_attack(obj, obj);
    default:
        break; /* the table has one handler: other actions are out of domain */
    }
    return object_addr;
}

/* battle_objectUpdateDestroyOrRunAction_80C6E50: r5 = battle object. r5 ends as the action handler leaves it,
 * or unchanged when no handler runs. */
Next battle_objectUpdateDestroyOrRunAction_80C6E50(void) {
    R5 = update_battle_object_sub_80C6E50(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dimmingColumnAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_forward_block_x(u32 excludeX, BattleObject *object, u32 *object_get_panel_data_offset_address);

void spawn_row_panel_effect(u32 arg_id, u32 target_x, u32 arg_r2, BattleObject *battle_obj);
void highlight_cross_panels(u32 origin_x, BattleObject *object_addr);
void spawn_dimming_collision_path(u32 timer, u32 source_col, BattleObject *battle_obj);

/* battle_dimmingColumnAttack (080C6E90): a column attack that dims the panels
 * ahead of the object. On the first tick it locks onto a forward column and
 * spawns the row panel effect. Every tick it highlights the cross panels, counts
 * down the main timer, and fires a collision path each time the secondary timer
 * completes a cycle. When the main timer runs out, the object is destroyed.
 *
 * obj and objAddr are the same battle object. Returns the object's address. */

enum {
    FIRST_PATH_DELAY = 1,      /* the first collision path fires on the first tick */
    DIMMING_PATH_INTERVAL = 30 /* frames between later collision paths */
};

u32 dimming_column_attack(BattleObject *obj, BattleObject *objAddr) {
    /* First tick: choose the target column and start the timers. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

        u32 effectArg = 0;
        u32 panelX = find_forward_block_x(obj->Param3, objAddr, &effectArg);
        obj->Param4 = panelX;

        obj->Timer = obj->Param2;
        obj->Timer2 = FIRST_PATH_DELAY;

        spawn_row_panel_effect(obj->Timer, obj->Param4, effectArg, objAddr);
    }

    highlight_cross_panels(obj->Param4, objAddr);

    /* Main timer: when it runs out, destroy the object. */
    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;
    if (timeLeft <= 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    } else if (--obj->Timer2 == 0) {
        /* Secondary timer: restart the cycle and fire a collision path. */
        obj->Timer2 = DIMMING_PATH_INTERVAL;
        spawn_dimming_collision_path(DIMMING_PATH_INTERVAL, obj->Param4, objAddr);
    }

    return (uintptr_t)objAddr;
}

/* battle_dimmingColumnAttack(object = r5) -> r5 */
Next battle_dimmingColumnAttack(void) {
    u32 objAddr = R5;
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = dimming_column_attack(G(BattleObject, objAddr), G(BattleObject, objAddr));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObjectOnPanel_80C6EE0 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_TYPE_LINKED_OBJECT = 0x17, /* object type spawned here */
    OBJECT_FLAG_LINKED = 0x10        /* header flag of an object spawned from a source object */
};

/* What spawning a linked object on a panel leaves for the caller. */

/* Spawns a type-0x17 object for the given panel. If that succeeds, the new object takes
 * the panel and element, the counter-disabler value, a link back to the source and the
 * source's alliance and direction. Its header gets OBJECT_FLAG_LINKED. */
LinkedPanelSpawnOutcome spawn_linked_object_on_panel(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                     u32 spawn_params, BattleObject *source, u32 counter_disabler) {
    SpawnedBattleObject spawn = spawn_type3(SPAWN_TYPE_LINKED_OBJECT, panel_y, element, spawn_z, spawn_params);
    LinkedPanelSpawnOutcome result;

    result.source = source;

    if (spawn.object == NULL) {
        /* nothing spawned: the panel and element are handed back */
        result.object = 0;
        result.x_or_link_flag = panel_x;
        result.y_or_header_flags = panel_y;
        result.element_or_alliance = element;
        result.flag_value = 0;
        return result;
    }

    BattleObject *obj = spawn.object;
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    obj->Element = element;
    obj->DamageAndStaminaDamageCounterDisabler = counter_disabler;
    obj->RelatedObject1Ptr = source;

    u16 alliance = source->AllianceAndDirectionFlip;
    obj->AllianceAndDirectionFlip = alliance;

    u8 header_flags = obj->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    obj->Flags = header_flags;

    result.object = (uintptr_t)spawn.object;
    result.x_or_link_flag = OBJECT_FLAG_LINKED;
    result.y_or_header_flags = header_flags;
    result.element_or_alliance = alliance;
    result.flag_value = header_flags;
    return result;
}

Next battle_spawnLinkedObjectOnPanel_80C6EE0(void) {
    LinkedPanelSpawnOutcome result = spawn_linked_object_on_panel(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = (u32)(uintptr_t)result.source;
    RETURN_TO_CALLER();
}

/* ── battle_findForwardBlockX ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);

u32 get_panel_parameters(u32 object, u32 extra);
PanelQuery query_panel(u32 panelX, u32 panelY);

enum { FORWARD_SCAN_LIMIT = 5, LEFT_EDGE_PANEL_X = 1, RIGHT_EDGE_PANEL_X = 6 };

/* Stop at the first blocked panel, excluded column, or field edge.
 * If the scan reaches its limit, return the last column examined.
 * object_get_panel_data_offset_address is set from the last get_panel_parameters call; it stays as it is when there is none. */
u32 find_forward_block_x(u32 excludeX, BattleObject *object, u32 *object_get_panel_data_offset_address) {
    u32 blockMask = byte_80C6F48[object->Alliance];
    u32 panelX = 0;

    for (u32 step = 1; step <= FORWARD_SCAN_LIMIT; ++step) {
        u32 direction = front_direction_of(object).facing_multiplier;
        panelX = direction * step + object->PanelX;
        u32 panelY = object->PanelY;
        u32 panelFlags = get_panel_parameters(panelX, panelY);
        *object_get_panel_data_offset_address = A__object_getPanelDataOffset + 1;

        if (panelFlags & blockMask) {
            break;
        }
        if (panelX == excludeX) {
            break;
        }
        if (panelX <= LEFT_EDGE_PANEL_X || panelX >= RIGHT_EDGE_PANEL_X) {
            break;
        }
    }

    return panelX;
}

/* battle_findForwardBlockX(r0 = excluded X, r5 = object) -> r0 */
Next battle_findForwardBlockX(void) {
    R0 = find_forward_block_x(R0, G(BattleObject, R5), &R2);
    RETURN_TO_CALLER();
}

/* ── battle_spawnDimmingCollisionPath ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_spawnDimmingCollisionPath(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline u32 call_object_spawnDimmingCollisionRegion(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2,
                                                          u32 spawn_arg3, u32 spawn_arg4, BattleObject *spawn_arg5,
                                                          u32 spawn_arg6, u32 spawn_arg7) {
    DimmingRegionResult result = spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4,
                                                      spawn_arg5, spawn_arg6, spawn_arg7);
    return (u32)(uintptr_t)result.region;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_spawnDimmingCollisionPath(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum {
    FRONT_SWEEP_PANELS = 4,              /* how far ahead of the object the path can reach */
    REGION_COLLISION_PARAMS = 0x4050201, /* packed collision setup bytes of each region */
    REGION_HIT_MODIFIER = 3
};

/* Spawn dimming collision regions around a battle object's path.
 *
 * Loop 1: checks the three rows at the source column (offsets -1, 0, +1 from the
 * object's row) and spawns a collision region at each valid panel.
 * Loop 2: sweeps forward in the object's facing direction, spawning a region at
 * each step until the scan reaches the source column (then stops).
 * Every spawned region has its Timer field set to the given value.
 */
void spawn_dimming_collision_path(u32 timer, u32 source_col, BattleObject *battle_obj) {
    /* Loop 1: three vertical neighbours at the source column. */
    for (s32 row_offset = -1; row_offset <= 1; row_offset++) {
        u32 target_y = battle_obj->PanelY + row_offset;

        if (call_object_isValidPanel_battle_spawnDimmingCollisionPath(source_col, target_y) == 0) {
            continue;
        }

        u32 element = battle_obj->Element;
        u32 damage = battle_obj->DamageAndStaminaDamageCounterDisabler;

        BattleObject *region =
            (BattleObject *)spawn_dimming_region(source_col, target_y, element, 0, REGION_COLLISION_PARAMS, battle_obj,
                                                 damage, REGION_HIT_MODIFIER)
                .region;

        region->Timer = timer;
    }

    /* Loop 2: lateral sweep in the facing direction. */
    for (s32 step = 1; step <= FRONT_SWEEP_PANELS; step++) {
        u32 facing = call_object_getFrontDirection_battle_spawnDimmingCollisionPath(battle_obj);
        u32 panel_x = battle_obj->PanelX;
        u32 panel_y = battle_obj->PanelY;
        u32 scan_x = facing * step + panel_x;

        if (scan_x == source_col) {
            break;
        }

        u32 element = battle_obj->Element;
        u32 damage = battle_obj->DamageAndStaminaDamageCounterDisabler;

        BattleObject *region =
            (BattleObject *)spawn_dimming_region(scan_x, panel_y, element, 0, REGION_COLLISION_PARAMS, battle_obj,
                                                 damage, REGION_HIT_MODIFIER)
                .region;

        region->Timer = timer;
    }
}

/* battle_spawnDimmingCollisionPath(r0 = timer, r1 = source_col, r5 = battle_obj)
 * Preserves r4, r6, r7; outputs r5 (= battle_obj, unchanged). */
Next battle_spawnDimmingCollisionPath(void) {
    /* register form: r4, r6, r7 are preserved by this function's contract (the
     * original used push/pop); the wrapper calls inside clobber them. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_dimming_collision_path(R0, R1, G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnRowPanelEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_and_place_object(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams, BattleObject *srcObj,
                           BattleObject *relatedObject);
/* generated wrapper: battle_spawnAndPlacePanelObject_80E3A92 calls its typed function spawn_and_place_object directly (C values, no guest registers) */
static inline void call_sub_80E3A92(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                    BattleObject *srcObj, BattleObject *relatedObject) {
    spawn_and_place_object(panelX, panelY, spawnY, spawnZ, spawnParams, srcObj, relatedObject);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_spawnRowPanelEffect(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/*
 * Spawns a "row panel" visual effect along the facing direction of a battle object.
 *
 * Draws the effect at the object's starting panel, then walks forward up to
 * 4 tiles, re-drawing at each step until the computed X equals the target X.
 *
 * The packed word handed to battle_spawnAndPlacePanelObject_80E3A92 encodes:
 *   bits  8-15: effect / arg id
 *   bits 16-23: per-object flag byte (from a small table indexed by Param1)
 *   bit     0 : 1 for the first draw, 0 for subsequent draws
 */
enum { ROW_EFFECT_MAX_STEPS = 4 };

void spawn_row_panel_effect(u32 arg_id, u32 target_x, u32 arg_r2, BattleObject *battle_obj) {
    /* Per-object flag: byte_80C7028 table indexed by Param1 (only value 4 → 1, else 0). */
    u32 flag = byte_80C7028[battle_obj->Param1];

    u32 word_first = (arg_id << 8) | (flag << 16) | 1;
    u32 word_next = (arg_id << 8) | (flag << 16);

    /* Draw at the object's current panel (first-draw flag = 1). */
    u32 panel_y = battle_obj->PanelY;
    call_sub_80E3A92(target_x, panel_y, arg_r2, 1, word_first, battle_obj, battle_obj->RelatedObject1Ptr);

    /* Walk forward up to 4 tiles; stop early when current X reaches the target. */
    for (u32 step = 1; step <= ROW_EFFECT_MAX_STEPS; step++) {
        u32 dir = call_object_getFrontDirection_battle_spawnRowPanelEffect(battle_obj);
        u32 cur_x = battle_obj->PanelX + dir * step;

        if (cur_x == target_x) {
            break;
        }

        u32 cur_y = battle_obj->PanelY;
        call_sub_80E3A92(cur_x, cur_y, target_x, 0, word_next, battle_obj, battle_obj->RelatedObject1Ptr);
    }
}

/* battle_spawnRowPanelEffect(r0 = arg_id, r1 = target_x, r2, r5 = BattleObject*) */
Next battle_spawnRowPanelEffect(void) {
    /* register form: original saves r4, r6, r7 on the stack (push/pop);
     * call_sub_80E3A92 writes r4, r7 as arguments and returns r6. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    spawn_row_panel_effect(R0, R1, R2, G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_highlightCrossPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_highlightCrossPanels(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_highlightCrossPanels(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_highlightCrossPanels(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum {
    CROSS_COLUMN_HEIGHT = 3,
    CROSS_FORWARD_RANGE = 4,
};

void highlight_cross_panels(u32 origin_x, BattleObject *object) {
    /* Highlight the origin column centered on the object's row. */
    for (u32 i = 0; i < CROSS_COLUMN_HEIGHT; i++) {
        u32 panel_y = object->PanelY + i - 1;
        if (call_object_isValidPanel_battle_highlightCrossPanels(origin_x, panel_y)) {
            call_object_highlightPanel_battle_highlightCrossPanels(origin_x, panel_y);
        }
    }

    /* Highlight forward panels until reaching the origin column. */
    for (u32 distance = 1; distance <= CROSS_FORWARD_RANGE; distance++) {
        u32 facing = call_object_getFrontDirection_battle_highlightCrossPanels(object);
        u32 panel_x = object->PanelX + facing * distance;
        u32 panel_y = object->PanelY;

        if (panel_x == origin_x) {
            return;
        }

        call_object_highlightPanel_battle_highlightCrossPanels(panel_x, panel_y);
    }
}

Next battle_highlightCrossPanels(void) {
    highlight_cross_panels(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x22_80C853C ── */
void update_paused_object_sprite(BattleObject *obj_addr);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);
u32 spawn_beast_out_actor(BattleObject *obj);
u32 update_hit_self_front_panel(BattleObject *obj, u32 soundArg);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

enum {
    /* Object states: byte offsets into the handler table. */
    /* Param1 value that selects the timestop sprite update instead of the paused one. */
    PARAM1_TIMESTOP_SPRITE_t3_0x22_80C853C = 4,
};

/* Run the current state's handler, then update the object's sprite.
 * Uses the timestop sprite update when Param1 is PARAM1_TIMESTOP_SPRITE_t3_0x22_80C853C,
 * otherwise the paused one. Returns the object address the handler hands back. */
static u32 update_beast_out_object(BattleObject *obj, u32 sound_arg) {
    u32 object_address = (uintptr_t)obj;

    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        object_address = spawn_beast_out_actor(obj);
        break;
    case CUR_STATE_UPDATE:
        object_address = update_hit_self_front_panel(obj, sound_arg);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        break; /* no handler: the state is outside the table */
    }

    /* The handlers work on this same object, so its sprite is the one to update. */
    if (obj->Param1 == PARAM1_TIMESTOP_SPRITE_t3_0x22_80C853C) {
        /* The palette record, last value and flags only pass through to
         * results that are not used here. */
        advance_sprite_timestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj, sound_arg, 0, false, false);
    } else {
        update_paused_object_sprite(obj);
    }
    return object_address;
}

/* t3_0x22_80C853C(r5 = battle object, r2 = sound argument of the hit-self state) -> r5 */
Next t3_0x22_80C853C(void) {
    R5 = update_beast_out_object(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnBeastOutActor_80C856C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_spawnBeastOutActor_80C856C(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battleObject_spawnBeastOutActor_80C856C(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_battleObject_spawnBeastOutActor_80C856C(u32 flags2, u32 category, u32 index,
                                                                            ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_spawnBeastOutActor_80C856C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_spawnBeastOutActor_80C856C(u32 animationIndex,
                                                                                    ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_spawnBeastOutActor_80C856C(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_spawnBeastOutActor_80C856C(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_spawnBeastOutActor_80C856C(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battleObject_spawnBeastOutActor_80C856C(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

enum {
    BEAST_OUT_FRONT_OFFSET_X = 0x180000, /* distance in front of the panel position */
    BEAST_OUT_HEIGHT_Z = 0x100000,       /* height of the actor */
    BEAST_OUT_SPRITE_LOAD_FLAGS_battleObject_spawnBeastOutActor_80C856C = 0x80,
    BEAST_OUT_SPRITE_CATEGORY_battleObject_spawnBeastOutActor_80C856C = 0x10,
    BEAST_OUT_SPRITE_INDEX_battleObject_spawnBeastOutActor_80C856C = 0x23
};

/* Spawns the beast-out actor on the object's current panel: sets its position,
 * loads and configures its sprite and animation, and marks it ready for update.
 * Returns the object's address. */
u32 spawn_beast_out_actor(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_battleObject_spawnBeastOutActor_80C856C(obj);

    /* Shift X toward the object's front and raise it off the ground */
    u32 front_direction = call_object_getFrontDirection_battleObject_spawnBeastOutActor_80C856C(obj);
    u32 x_offset = front_direction * BEAST_OUT_FRONT_OFFSET_X;
    obj->XCoord = x_offset + obj->XCoord;
    obj->ZCoord = BEAST_OUT_HEIGHT_Z;

    call_sprite_load_battleObject_spawnBeastOutActor_80C856C(
        BEAST_OUT_SPRITE_LOAD_FLAGS_battleObject_spawnBeastOutActor_80C856C,
        BEAST_OUT_SPRITE_CATEGORY_battleObject_spawnBeastOutActor_80C856C,
        BEAST_OUT_SPRITE_INDEX_battleObject_spawnBeastOutActor_80C856C, (ObjectHeader *)obj);
    call_sprite_noShadow_battleObject_spawnBeastOutActor_80C856C((ObjectHeader *)obj);

    /* Make the object visible and start animation 1 */
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 1;
    obj->CurAnimCopy = 1;
    call_sprite_setAnimation_battleObject_spawnBeastOutActor_80C856C(1, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battleObject_spawnBeastOutActor_80C856C((ObjectHeader *)obj);
    call_sprite_setPalette_battleObject_spawnBeastOutActor_80C856C(0, (ObjectHeader *)obj);
    call_sprite_setFlip_battleObject_spawnBeastOutActor_80C856C(
        call_object_getFlip_battleObject_spawnBeastOutActor_80C856C(obj), (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)obj;
}

/* battleObject_spawnBeastOutActor_80C856C (0x080C856C): r5 = object -> r5 */
Next battleObject_spawnBeastOutActor_80C856C(void) {
    R5 = spawn_beast_out_actor(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateHitSelfFrontPanelObj ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void sub_80C85F4_logic(BattleObject *obj);
u32 hit_self_and_front_panel(BattleObject *obj, u32 soundArg);

/* CurAction is a byte offset into the two-entry action table. */
enum { ACTION_FLY_TO_PANEL = 0, ACTION_HIT_SELF_AND_FRONT_PANEL = 4 };

/* Per-frame update for the hit-self / front-panel object.
 * Destroys the object when the battle-over check returns nonzero. During a time stop, only the "move" variant
 * keeps running. Otherwise runs the handler for the object's current action.
 * Returns the object address, or what the hit handler hands back in its place. */
u32 update_hit_self_front_panel(BattleObject *obj, u32 soundArg) {
    u32 resultObject = (uintptr_t)obj;

    if (check_battle_over().result != 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return resultObject;
    }

    if (obj->Param1 != BATTLE_OBJECT_PARAM1_MOVE) {
        if (battle_time_stop_flag() != 0) {
            return resultObject;
        }
    }

    switch (obj->CurAction) {
    case ACTION_FLY_TO_PANEL:
        sub_80C85F4_logic(obj);
        break;
    case ACTION_HIT_SELF_AND_FRONT_PANEL:
        resultObject = hit_self_and_front_panel(obj, soundArg);
        break;
    default:
        break; /* past the action table: out of domain */
    }
    return resultObject;
}

Next battle_updateHitSelfFrontPanelObj(void) {
    R5 = update_hit_self_front_panel(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_flyToPanelPhase4_80C85F4 ── */
FrontDirection front_direction_of(BattleObject *obj);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);

enum {
    LEAP_X_SPEED = 4 << 16,                        /* fixed point, per frame */
    LEAP_X_DISTANCE = (0x28 << 17) - (0x18 << 16), /* horizontal distance of the leap */
    LEAP_Z_DROP = 0x10 << 16,                      /* height lost over the whole leap */
    LANDING_PANEL_FLAG = 0x10                      /* panel flag: the object survives landing on it */
};

/* Battle-object fly-to-panel update: the first tick sets up the velocities and
 * flight time; later ticks move the object and, when the time is up, check the
 * panel it landed on. */
void sub_80C85F4_logic(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

        /* fly forward in the direction the object faces */
        obj->XVelocity = front_direction_of(obj).facing_multiplier * LEAP_X_SPEED;

        obj->Timer = bios_divide(LEAP_X_DISTANCE, LEAP_X_SPEED).quotient;
        obj->ZVelocity = bios_divide(LEAP_Z_DROP, obj->Timer).quotient;
        return;
    }

    obj->XCoord += obj->XVelocity;
    obj->ZCoord -= obj->ZVelocity;
    update_object_panels(obj);

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    if (find_panel_parameters(obj->PanelX, obj->PanelY).flags & LANDING_PANEL_FLAG) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    } else {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_flyToPanelPhase4_80C85F4(r5 = battle-object pointer) -> r5 (preserved) */
Next battle_flyToPanelPhase4_80C85F4(void) {
    sub_80C85F4_logic(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_hitSelfAndFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_hitSelfAndFrontPanel(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 spawn_and_init_object_sub_80C8806(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                      u32 counterDisabler, BattleObject *sourceObject);
/* generated wrapper: battle_spawnPanelEffectObject_80C8806 calls its typed function spawn_and_init_object_sub_80C8806 directly (C values, no guest registers) */
static inline u32 call_sub_80C8806(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                   BattleObject *sourceObject, u32 counterDisabler) {
    return spawn_and_init_object_sub_80C8806(panelX, panelY, element, spawnZ, spawnParams, counterDisabler,
                                             sourceObject);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_hitSelfAndFrontPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_hitSelfAndFrontPanel(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

enum {
    DESTROY_SFX = 0x11D,                                /* sound played when the object is destroyed */
    PANEL_EFFECT_OUTGOING = 0x100,                      /* effect kind flag: spawned on the object's own panel */
    PANEL_FLAG_SOLID_battle_hitSelfAndFrontPanel = 0x10 /* panel status bit: solid panel */
};

/* Play the destroy sound, spawn an outgoing element effect on the object's own
 * panel, check the panel one step ahead; if it is "solid", spawn an
 * incoming effect there too.  Finally mark the object DESTROY.
 * Returns the object address the last panel-effect call left behind. */
u32 hit_self_and_front_panel(BattleObject *obj, u32 soundArg) {
    BattleObject *objAddr = obj;

    call_PlaySoundEffect_battle_hitSelfAndFrontPanel(DESTROY_SFX, soundArg);

    /* Outgoing effect from the object's own panel. */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 element = obj->Element;
    u32 param1 = obj->Param1;
    u32 disabler = obj->DamageAndStaminaDamageCounterDisabler;

    u32 resultObject = call_sub_80C8806(panelX, panelY, element, PANEL_EFFECT_OUTGOING, param1 | PANEL_EFFECT_OUTGOING,
                                        objAddr, disabler);
    (void)resultObject;

    /* Panel one step in the facing direction. */
    u32 direction = call_object_getFrontDirection_battle_hitSelfAndFrontPanel(objAddr);
    resultObject = (uintptr_t)objAddr;
    u32 targetX = direction + obj->PanelX;
    u32 targetY = obj->PanelY;

    /* Solid panel: spawn an incoming effect there too. */
    if (call_object_getPanelParameters_battle_hitSelfAndFrontPanel(targetX, targetY) &
        PANEL_FLAG_SOLID_battle_hitSelfAndFrontPanel) {
        element = obj->Element;
        param1 = obj->Param1;
        disabler = obj->DamageAndStaminaDamageCounterDisabler;

        resultObject = call_sub_80C8806(targetX, targetY, element, 0, param1, objAddr, disabler);
    }

    /* Transition to DESTROY state. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return resultObject;
}

/* battle_hitSelfAndFrontPanel(r2 = sound argument, r5 = object ptr)
 * -> r5 = object address left by the last panel-effect call; preserves r4, r6, r7, r10 */
Next battle_hitSelfAndFrontPanel(void) {
    /* register form: call_sub_80C8806 uses r4/r6 as input parameters and the
     * callee clobbers them; the original preserves them via push/pop at entry/exit. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 resultObject = hit_self_and_front_panel(G(BattleObject, R5), R2);
    R5 = resultObject;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── t3_spawnAttackObjectWithSource ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
void step_paused_sprite(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);
void init_sprite_and_collision_battleObject_initSpriteAndCollision_80C8708(BattleObject *obj);
void run_collision_update(BattleObject *obj);
void crack_panel_object_destroy(BattleObject *object);

enum {
    ATTACK_OBJECT_SPAWN_INDEX = 0x22, /* type-3 battle object spawned for the attack */
                                      /* CurState values: byte offsets into the handler table */
};

/* Typed body of t3_spawnAttackObjectWithSource: copies the spawn parameters and the source
 * object's alliance/direction into the new attack object. */
static void init_attack_object_t3_spawnAttackObjectWithSource(BattleObject *obj, BattleObject *sourceObj, u32 panelX,
                                                              u32 panelY, u32 element, u32 damageDisabler) {
    obj->PanelX = panelX;
    obj->PanelY = panelY;
    obj->Element = element;
    obj->DamageAndStaminaDamageCounterDisabler = damageDisabler;
    obj->AllianceAndDirectionFlip = sourceObj->AllianceAndDirectionFlip;
    /* The new object keeps updating during a time stop. */
    obj->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

/* Spawns the attack object and sets it up from the source object.
 * Returns the source object. */
BattleObject *spawn_attack_object_with_source(u32 panelX, u32 panelY, u32 element, u32 spawnParam3, u32 spawnParam4,
                                              u32 damageDisabler, BattleObject *sourceObj) {
    SpawnedBattleObject spawn = spawn_type3(ATTACK_OBJECT_SPAWN_INDEX, panelY, element, spawnParam3, spawnParam4);
    BattleObject *newObj = spawn.object;
    /* A null object means the spawn failed: leave everything untouched. */
    if (newObj != NULL) {
        init_attack_object_t3_spawnAttackObjectWithSource(newObj, sourceObj, panelX, panelY, element, damageDisabler);
    }
    return sourceObj;
}

/* Runs the current state's handler, then updates the sprite: timestop if Param1 == 4,
 * otherwise the paused sprite update. */
static void update_object_state_and_sprite(BattleObject *sourceObj, u32 entry_palette_record, u32 entry_last_value,
                                           bool carry, bool overflow) {
    switch (sourceObj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_sprite_and_collision_battleObject_initSpriteAndCollision_80C8708(sourceObj);
        break;
    case CUR_STATE_UPDATE:
        run_collision_update(sourceObj);
        break;
    case CUR_STATE_DESTROY:
        crack_panel_object_destroy(sourceObj);
        break;
    default:
        break; /* outside the handler table: out of domain */
    }
    if (sourceObj->Param1 == BATTLE_OBJECT_PARAM1_MOVE) {
        advance_sprite_timestop((ObjectHeader *)sourceObj, (ObjectHeader *)sourceObj, sourceObj, entry_palette_record,
                                entry_last_value, carry, overflow);
    } else {
        step_paused_sprite(sourceObj);
    }
}

/* Entry of t3_spawnAttackObjectWithSource (the push/pop frame is balanced). */
Next t3_spawnAttackObjectWithSource(void) {
    R5 = (u32)(uintptr_t)spawn_attack_object_with_source(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* Second entry t3_0x23_80C86D8: its own push/pop of lr is balanced, so nothing from the
 * caller's frame is on the guest stack and the return is a plain RETURN_TO_CALLER. */
Next t3_0x23_80C86D8(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 return_address = LR;
    update_object_state_and_sprite(G(BattleObject, object), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = saved_r4;
    R5 = object;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_80C8708 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_initSpriteAndCollision_80C8708(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initSpriteAndCollision_80C8708(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initSpriteAndCollision_80C8708(u32 animationIndex,
                                                                                        ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_initSpriteAndCollision_80C8708(u32 palette,
                                                                                      ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_initSpriteAndCollision_80C8708(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battleObject_initSpriteAndCollision_80C8708(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battleObject_initSpriteAndCollision_80C8708(
    BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_battleObject_initSpriteAndCollision_80C8708(
    CollisionData *r0, u32 table_self, u32 table_target, u32 hit_modifier, BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_battleObject_initSpriteAndCollision_80C8708(
    u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80C8708 = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80C8708 = 0x0C,
    OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollision_80C8708 = 0x1A,
    OBJECT_IDLE_ANIMATION = 0,
    OBJECT_SPRITE_PALETTE = 0,
    OBJECT_COLLISION_SELF_TYPE_battleObject_initSpriteAndCollision_80C8708 = 0x0A,
    OBJECT_COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80C8708 = 5,
    OBJECT_COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80C8708 = 3,
    OBJECT_COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollision_80C8708 = 2
};

/* Init handler of a shadowless battle object standing on the ground: place it on its panel,
 * set up its sprite and collision data, then move it to the update state. */
void init_sprite_and_collision_battleObject_initSpriteAndCollision_80C8708(BattleObject *obj) {
    u32 flip;
    CollisionData *collision;

    call_object_setCoordinatesFromPanels_battleObject_initSpriteAndCollision_80C8708(obj);
    obj->Z16 = 0;

    /* Load the sprite, disable its shadow, and start the idle animation. */
    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80C8708,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80C8708,
                                   OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollision_80C8708,
                                   (ObjectHeader *)obj);
    call_sprite_noShadow_battleObject_initSpriteAndCollision_80C8708((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = OBJECT_IDLE_ANIMATION;
    obj->CurAnimCopy = OBJECT_IDLE_ANIMATION;
    call_sprite_setAnimation_battleObject_initSpriteAndCollision_80C8708(OBJECT_IDLE_ANIMATION, (ObjectHeader *)obj);

    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    call_sprite_setPalette_battleObject_initSpriteAndCollision_80C8708(OBJECT_SPRITE_PALETTE, (ObjectHeader *)obj);

    flip = call_object_getFlip_battleObject_initSpriteAndCollision_80C8708(obj);
    call_sprite_setFlip_battleObject_initSpriteAndCollision_80C8708(flip, (uintptr_t)obj);

    /* Build collision data. If that fails, free the object's memory and stop. */
    collision = call_object_createCollisionData_battleObject_initSpriteAndCollision_80C8708(obj);
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    /* Otherwise set up and present the collision data, then mark the object ready. */
    call_object_setupCollisionData_battleObject_initSpriteAndCollision_80C8708(
        collision, OBJECT_COLLISION_SELF_TYPE_battleObject_initSpriteAndCollision_80C8708,
        OBJECT_COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80C8708,
        OBJECT_COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80C8708, obj);
    call_object_setCollisionHitEffect_battleObject_initSpriteAndCollision_80C8708(
        OBJECT_COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollision_80C8708, obj);
    present_collision_data(obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initSpriteAndCollision_80C8708 entry point (thin adapter). */
Next battleObject_initSpriteAndCollision_80C8708(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_sprite_and_collision_battleObject_initSpriteAndCollision_80C8708(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_runCollisionUpdate_80C876C ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 battle_state_wait_then_destroy(BattleObject *object, BattleObject *object_addr, u32 carried_result);

enum {
    ACTION_WAIT_THEN_DESTROY = 0, /* byte offset into the action jump table */
};

/* Runs the object's current action and returns the value the handler hands on to presentation.
 * The jump table is indexed by the raw CurAction byte, so it is a byte offset. */
static u32 run_current_action_object_runCollisionUpdate_80C876C(BattleObject *obj) {
    switch (obj->CurAction) {
    case ACTION_WAIT_THEN_DESTROY:
        return battle_state_wait_then_destroy(obj, obj, off_80C87B4[0]);
    default:
        return 0; /* outside the jump table: out of domain */
    }
}

/* One collision update for a battle object. */
void run_collision_update(BattleObject *obj) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    if (check_battle_over().result != 0) {
        /* The battle-over check fired: drop the collision region and mark the object for destruction. */
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Clear the collision region only if the collision data reported any flags. */
    if (obj->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    /* Param1 == 4 always runs the action. Otherwise the action is skipped while time is stopped. */
    if (obj->Param1 == BATTLE_OBJECT_PARAM1_MOVE || battle_time_stop_flag() == 0) {
        run_current_action_object_runCollisionUpdate_80C876C(obj);
    }

    present_collision_data(obj);
}

Next object_runCollisionUpdate_80C876C(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    u32 return_address = LR;
    run_collision_update(G(BattleObject, R5));
    LR = return_address;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_stateWaitThenDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battle_stateWaitThenDestroy(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

/* Value returned on the first frame, when the wait phase is entered. */
enum { WAIT_FIRST_FRAME_RESULT = 4 };

/* battle_stateWaitThenDestroy: count the object's wait timer down, then clear its
 * collision region and move it to the destroy state once the timer runs out.
 * Returns WAIT_FIRST_FRAME_RESULT on the first frame, carried_result while still
 * waiting, and the result of object_clearCollisionRegion when the object is destroyed. */
u32 battle_state_wait_then_destroy(BattleObject *object, BattleObject *object_addr, u32 carried_result) {
    if (object->CurPhase == 0) {
        /* First frame: enter the wait phase with a 30-frame timer. */
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        return WAIT_FIRST_FRAME_RESULT;
    }

    /* Count down. The timer is stored back as 16 bits. */
    u16 timer = object->Timer;
    object->Timer = timer - 1;

    /* Keep waiting while the countdown is still above zero. */
    if (timer > 1) {
        return carried_result;
    }

    /* Countdown finished: release the collision region and switch to the destroy state. */
    u32 clear_result = call_object_clearCollisionRegion_battle_stateWaitThenDestroy(object_addr);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return clear_result;
}

/* battle_stateWaitThenDestroy: object address in r5, carried result in r1 -> r1 */
Next battle_stateWaitThenDestroy(void) {
    R1 = battle_state_wait_then_destroy(G(BattleObject, R5), G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_crackPanelObjectDestroy ── */
/* Panel parameter bit: the panel can be cracked only when this bit is set. */
enum { PANEL_FLAG_CRACKABLE = 0x10 };

/* object_getPanelParameters: returns the status flags word of the panel at (panelX, panelY). */
u32 get_panel_parameters(u32 object, u32 extra);

CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
/* generated wrapper: object_crackPanel calls its typed function crack_panel_object_crackPanel directly (C values, no guest registers) */
static inline void call_object_crackPanel(u32 x, u32 y) {
    crack_panel_object_crackPanel(x, y);
}

u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Panel-cracking part of battle_crackPanelObjectDestroy.
 * The panel is cracked only when its parameters have PANEL_FLAG_CRACKABLE set,
 * Param1 is at least BATTLE_OBJECT_PARAM1_PANEL_BREAK, and Param2 is nonzero.
 * The object is then destroyed in every case. */
void crack_panel_object_destroy(BattleObject *object) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 panelFlags = get_panel_parameters(panelX, panelY);

    if ((panelFlags & PANEL_FLAG_CRACKABLE) != 0 && object->Param1 >= BATTLE_OBJECT_PARAM1_PANEL_BREAK &&
        object->Param2 != 0) {
        panelX = object->PanelX;
        panelY = object->PanelY;
        call_object_crackPanel(panelX, panelY);
    }

    release_battle_object_object_genericDestroy(object);
}

/* battle_crackPanelObjectDestroy(object = the object address): the caller
 * gets the same object address back. */
Next battle_crackPanelObjectDestroy(void) {
    u32 object = R5;
    crack_panel_object_destroy(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelEffectObject_80C8806 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_EFFECT_OBJECT_INDEX = 0x23, /* type-3 object spawned by this function */
};

/* Spawn a type-3 panel effect object. If the spawn succeeds, copy the panel
 * position and element from the arguments into it, store the counter-disabler
 * word, copy the source object's alliance/direction flip, and let it update
 * during time stop.
 *
 * The spawn call receives the second and third arguments (panel Y and element)
 * in its first two position slots, followed by the two spawn arguments.
 * Returns the source object's address. */
u32 spawn_and_init_object_sub_80C8806(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                      u32 counterDisabler, BattleObject *sourceObject) {
    SpawnedBattleObject spawn = spawn_type3(PANEL_EFFECT_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);

    /* No free slot: leave everything alone. */
    if (spawn.object == NULL) {
        return (uintptr_t)sourceObject;
    }

    BattleObject *effect = spawn.object;
    effect->PanelX = panelX;
    effect->PanelY = panelY;
    effect->Element = element;
    effect->DamageAndStaminaDamageCounterDisabler = counterDisabler;
    effect->AllianceAndDirectionFlip = sourceObject->AllianceAndDirectionFlip;
    effect->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    return (uintptr_t)sourceObject;
}

/* battle_spawnPanelEffectObject_80C8806: the source object is passed in and returned unchanged. */
Next battle_spawnPanelEffectObject_80C8806(void) {
    R5 = spawn_and_init_object_sub_80C8806(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x29_80C91A0 ── */
u32 init_battle_object_sprite(BattleObject *obj);
void dispatch_action_by_param1(BattleObject *object, u32 sweep_arg_a, u32 sweep_arg_b, u32 sweep_arg_c);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/*
 * Battle object per-state update (0x080C91A0).
 *
 * Runs the handler for the object's CurState (set up the sprite, update the
 * panel sweep, or destroy the object), then advances the object's sprite
 * animation through the paused-sprite step.
 * Returns the address of the object the handler worked on.
 */
static u32 update_battle_object_state(u32 sweep_arg_a, u32 sweep_arg_b, BattleObject *object, u32 sweep_arg_c) {
    u32 handled_object = (uintptr_t)object;
    u32 palette_record = sweep_arg_a;
    u32 last_sub_frame = 0;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        handled_object = init_battle_object_sprite(object);
        break;
    case CUR_STATE_UPDATE:
        dispatch_action_by_param1(object, sweep_arg_a, sweep_arg_b, sweep_arg_c);
        break;
    case CUR_STATE_DESTROY: {
        UnscalableResult released = destroy_and_report_slot_release(object);
        palette_record = released.flag_word;
        last_sub_frame = released.offset_or_mask;
        break;
    }
    default: /* past the handler table: out of domain */
        break;
    }

    /* The values passed along only feed results that no caller of this function reads. */
    step_paused_sprite(object);
    return handled_object;
}

/* t3_0x29_80C91A0(inputs: r2 r4 r5 r6 r7 r10 lr; outputs: r5 r8-r12) */
Next t3_0x29_80C91A0(void) {
    R5 = update_battle_object_state(R2, R4, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndStartUpdate_80C91C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80C91C4(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_sub_80C91C4(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80C91C4(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80C91C4(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline BattleObject *call_sprite_loadAnimationData_sub_80C91C4(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return ((BattleObject *)object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80C91C4(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

/* The sprite this kind of battle object loads. */
enum { OBJECT_SPRITE_LOAD_FLAGS = 0x80, OBJECT_SPRITE_CATEGORY = 0x10, OBJECT_SPRITE_INDEX = 0x22 };

/* Set up a battle object's sprite: place it on the panels, clear its Z,
 * load its sprite and animation data, and start it in the update state.
 * Returns the object's address. */
u32 init_battle_object_sprite(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_sub_80C91C4(obj);

    obj->Z16 = 0;

    obj = call_sprite_load_sub_80C91C4(OBJECT_SPRITE_LOAD_FLAGS, OBJECT_SPRITE_CATEGORY, OBJECT_SPRITE_INDEX,
                                       ((ObjectHeader *)obj));
    call_sprite_noShadow_sub_80C91C4(((ObjectHeader *)obj));

    /* Make the object visible */
    (obj)->Flags = (obj)->Flags | OBJECT_FLAG_VISIBLE;

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_sub_80C91C4(0, ((ObjectHeader *)obj));
    obj = call_sprite_loadAnimationData_sub_80C91C4(((ObjectHeader *)obj));

    call_sprite_setPalette_sub_80C91C4(0, ((ObjectHeader *)obj));

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)obj;
}

Next battleObject_initSpriteAndStartUpdate_80C91C4(void) {
    R5 = init_battle_object_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchActionByParam1_80C91FE ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void update_panel_sweep(BattleObject *obj, u32 sound_param, u32 saved_damage, u32 saved_colors);

/* Battle object action dispatch (bn6f 080C91FE-080C9238).
 * Runs the current action's handler when the battle check returns zero, the object
 * is still valid, and time is not stopped. A nonzero battle check or an invalid
 * object marks the object for destruction.
 * The current action is a byte offset into the handler table. */

enum {
    ACTION_PANEL_SWEEP = 0 /* handler table byte offset of the panel sweep */
};

/* True when the object's Param1 is 4, or when its related object is in action 0xC. */
static bool isActionAllowed(BattleObject *object) {
    if (object->Param1 == BATTLE_OBJECT_PARAM1_MOVE) {
        return true;
    }
    BattleObject *related = object->RelatedObject1Ptr;
    return related->CurAction == CUR_ACTION_WAIT_TIMER;
}

/* Put the object into the destroy state. */
static void set_state_destroy(BattleObject *object) {
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* The unnamed values are handed through unchanged to the action handler. */
void dispatch_action_by_param1(BattleObject *object, u32 sweep_arg_a, u32 sweep_arg_b, u32 sweep_arg_c) {
    BattleOverResult battle_check = check_battle_over();
    if (battle_check.result != 0 || !isActionAllowed(object)) {
        set_state_destroy(object);
        return;
    }

    /* Time is stopped: skip this frame. */
    if (battle_time_stop_flag() != 0) {
        return;
    }

    /* Run the handler for the current action. */
    switch (object->CurAction) {
    case ACTION_PANEL_SWEEP:
        update_panel_sweep(object, sweep_arg_a, sweep_arg_b, sweep_arg_c);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* battleObject_dispatchActionByParam1_80C91FE: r5 = battle object.
 * r2, r4, r6 and r7 are handed through to the action handler. */
Next battleObject_dispatchActionByParam1_80C91FE(void) {
    dispatch_action_by_param1(G(BattleObject, R5), R2, R4, R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_runPanelSweepTick_80C9238 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
panel_attack_result panel_attack(u32 object_id, u32 timer, BattleObject *battle_obj, u32 saved_damage,
                                 u32 saved_colors);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void highlight_sweep_panels(u32 sweepIndex, BattleObject *battleObject);
typedef struct {
    u32 sound_param;
    u32 unused;
    u32 saved_damage;
    u32 saved_colors;
} call_battle_spawnAdjacentPanelHits_80C92F4_result;
/* generated wrapper: battle_spawnAdjacentPanelHits_80C92F4 calls its typed function panel_attack directly (C values, no guest registers) */
static inline call_battle_spawnAdjacentPanelHits_80C92F4_result call_battle_spawnAdjacentPanelHits_80C92F4(
    u32 object_id, u32 timer, BattleObject *battle_obj, u32 saved_damage, u32 saved_colors) {
    panel_attack_result result = panel_attack(object_id, timer, battle_obj, saved_damage, saved_colors);
    return (call_battle_spawnAdjacentPanelHits_80C92F4_result){result.r2, result.r4, result.r6, result.r7};
}

enum {
    SWEEP_DIRECTION_COUNT = 4,
    PANEL_SWEEP_SOUND = 0x128,
    SWEEP_SOUND_INTERVAL_FRAMES = 0x10,
};

/* Panel-sweep object. Phase 0 starts the object and fires its first adjacent-panel
 * hits. Later ticks run the sweep sound, the lifetime timer and the sweep step, and
 * the object destroys itself when its lifetime timer runs out.
 * ExtraWord60 is the sweep direction, ExtraWord64 the sound countdown. */
void update_panel_sweep(BattleObject *obj, u32 sound_param, u32 saved_damage, u32 saved_colors) {
    if (obj->CurPhase == 0) {
        /* Start the object. Lifetime = Param2 full turns of Param3-tick steps, plus one step. */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->ExtraWord60 = 0;
        obj->Timer = obj->Param3 * SWEEP_DIRECTION_COUNT * obj->Param2 + obj->Param3;
        obj->Timer2 = obj->Param3;

        call_battle_spawnAdjacentPanelHits_80C92F4_result spawn =
            call_battle_spawnAdjacentPanelHits_80C92F4(obj->ExtraWord60, obj->Param3, obj, saved_damage, saved_colors);
        sound_param = spawn.sound_param;
        saved_damage = spawn.saved_damage;
        saved_colors = spawn.saved_colors;
        obj->ExtraWord64 = 0;
    }

    /* Play the sweep sound each time its countdown runs out. */
    s32 sound_countdown = obj->ExtraWord64 - 1;
    obj->ExtraWord64 = sound_countdown;
    if (sound_countdown <= 0) {
        play_sound_effect(PANEL_SWEEP_SOUND, sound_param);
        obj->ExtraWord64 = SWEEP_SOUND_INTERVAL_FRAMES;
    }

    /* Lifetime timer: when it runs out, switch the object to its destroy state. */
    s32 life_timer = obj->Timer - 1;
    obj->Timer = life_timer;
    if (life_timer <= 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Highlight the panels of the current sweep direction. */
    highlight_sweep_panels(obj->ExtraWord60, obj);

    /* Sweep step timer: keep waiting until it runs out. */
    s32 step_timer = obj->Timer2 - 1;
    obj->Timer2 = step_timer;
    if (step_timer > 0) {
        return;
    }

    /* Turn to the next direction, pick its animation for this alliance,
     * and fire the next round of panel hits. */
    u32 direction = (obj->ExtraWord60 + 1) & (SWEEP_DIRECTION_COUNT - 1);
    obj->ExtraWord60 = direction;
    u32 anim_row = obj->Alliance << 2;
    obj->CurAnim = byte_80C92C4[anim_row + direction];
    obj->Timer2 = obj->Param3;
    call_battle_spawnAdjacentPanelHits_80C92F4(direction, obj->Param3, obj, saved_damage, saved_colors);
}

/* battleObject_runPanelSweepTick_80C9238: the typed body takes the values it passes on from r2, r6 and r7.
 * r5 (the object) and r10 are unchanged, so nothing is written back. */
Next battleObject_runPanelSweepTick_80C9238(void) {
    update_panel_sweep(G(BattleObject, R5), R2, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType29Child_80C92CC ── */
enum { HIT_SERIES_OBJECT = 0x29 /* a type 3 object */ };

/* Spawn the type 3 object 0x29 on a panel, linked to its parent and with the parent's alliance and facing. Nothing
 * happens if no object slot is free. */
void spawn_linked_object_sub_80C92CC(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                     BattleObject *parent, u32 damage) {
    BattleObject *child = spawn_type3(HIT_SERIES_OBJECT, panel_y, element, spawn_z, spawn_params).object;
    if (child == NULL) {
        return;
    }
    child->PanelX = panel_x;
    child->PanelY = panel_y;
    child->Element = element;
    child->DamageAndStaminaDamageCounterDisabler = damage;
    child->RelatedObject1Ptr = parent;
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

/* battleObject_spawnType29Child_80C92CC(r0 = panel X, r1 = panel Y, r2 = element, r3 = spawn Z, r4 = spawn parameters,
 * r5 = parent, r6 = damage) */
Next battleObject_spawnType29Child_80C92CC(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_linked_object_sub_80C92CC(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAdjacentPanelHits_80C92F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_80C92F4(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_sub_80C92F4(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

typedef struct {
    BattleObject *object;
    u32 spawn_result, spawn_data, template_address, region_colors;
} call_object_spawnCollisionRegion_result_sub_80C92F4;

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_sub_80C92F4 call_object_spawnCollisionRegion_sub_80C92F4(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_sub_80C92F4){region.object, region.panel_y, region.element,
                                                                 (u32)(uintptr_t)region.template_object, r7};
}

enum {
    OBJECTS_PER_ALLIANCE = 4,
    ADJACENT_PANEL_COUNT = 2,
    ADJACENT_HIT_SPAWN_FLAGS = 0x04050201,
    ADJACENT_HIT_COLORS = 3
};

/* Highlight each valid neighboring panel and give its collision region
 * the attacker's element, damage and hit duration. */
panel_attack_result panel_attack(u32 object_id, u32 timer, BattleObject *battle_obj, u32 saved_damage,
                                 u32 saved_colors) {
    u32 alliance = battle_obj->Alliance;
    u32 pair_index = byte_80C93C4[alliance * OBJECTS_PER_ALLIANCE + object_id];
    const Rec_byte_80C93B0 *offsets = &byte_80C93B0[pair_index * ADJACENT_PANEL_COUNT];

    u32 last_result = 0;

    for (u32 i = 0; i < ADJACENT_PANEL_COUNT; ++i) {
        s32 dx = offsets[i].unk_00;
        s32 dy = offsets[i].unk_01;
        u32 panel_x = battle_obj->PanelX;
        u32 panel_y = battle_obj->PanelY;
        u32 target_x = panel_x + dx;
        u32 target_y = panel_y + dy;

        /* An off-grid target leaves the attacker's column as the result. */
        last_result = panel_x;
        if (!call_object_isValidPanel_sub_80C92F4(target_x, target_y)) {
            continue;
        }

        call_object_highlightPanel_sub_80C92F4(target_x, target_y);

        u32 element = battle_obj->Element;
        u32 damage = battle_obj->DamageAndStaminaDamageCounterDisabler;
        call_object_spawnCollisionRegion_result_sub_80C92F4 region = call_object_spawnCollisionRegion_sub_80C92F4(
            target_x, target_y, element, 0, ADJACENT_HIT_SPAWN_FLAGS, battle_obj, damage, ADJACENT_HIT_COLORS);

        region.object->Timer = timer;
        last_result = region.spawn_result;
    }

    /* The original saves the timer over the caller's saved spawn argument. */
    return (panel_attack_result){last_result, timer, saved_damage, saved_colors};
}

Next battle_spawnAdjacentPanelHits_80C92F4(void) {
    panel_attack_result res = panel_attack(R0, R1, G(BattleObject, R5), R6, R7);
    R2 = res.r2;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_highlightSweepPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_highlightSweepPanels(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_highlightSweepPanels(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

/* Highlights the panel at one (dx, dy) offset from the object's panel,
 * but only when that panel is valid on the grid. */
static void highlight_offset_panel(u32 panelX, u32 panelY, s32 dx, s32 dy) {
    u32 column = dx + panelX;
    u32 row = dy + panelY;

    if (call_object_isValidPanel_battle_highlightSweepPanels(column, row) != 0) {
        call_object_highlightPanel_battle_highlightSweepPanels(column, row);
    }
}

/* Highlights the two panels offset from the object's panel for one sweep step.
 * sweepIndex selects a row of group indices for the object's alliance; the row
 * byte picks a group of two signed (dx, dy) pairs. Each group takes two records
 * of byte_80C93B0 (two bytes each), so the record index is the group index times two. */
void highlight_sweep_panels(u32 sweepIndex, BattleObject *battleObject) {
    u32 alliance = battleObject->Alliance;
    u32 panelX = battleObject->PanelX;
    u32 panelY = battleObject->PanelY;

    /* One row of group indices per alliance, four bytes each. */
    const u8 *allianceRow = &byte_80C93C4[alliance << 2];
    u32 firstPair = allianceRow[sweepIndex] << 1;

    /* Each pair is read, then its panel is checked, before the next pair is read. */
    for (u32 step = 0; step <= 1; step++) {
        const Rec_byte_80C93B0 *pair = &byte_80C93B0[firstPair + step];
        s32 dx = pair->unk_00;
        s32 dy = pair->unk_01;
        highlight_offset_panel(panelX, panelY, dx, dy);
    }
}

/* battle_highlightSweepPanels(r0 = sweep index, r5 = battle object).
 * Callee-saved r4, r6, r7 are restored by the original, so they are left alone. */
Next battle_highlightSweepPanels(void) {
    highlight_sweep_panels(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}
