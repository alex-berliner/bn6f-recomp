/*
 * battle/objects/air_hockey.c
 * The AirHocky puck.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x2e_80C9824 ── */
void init_attack_object_sub_80C9848(BattleObject *object, u32 r8);
void update_collision_panel_state(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Per-frame entry for battle object type 3, index 0x2E: run the handler for the
 * current state (init / update / destroy), then update the object's sprite. */
static void update_t3_0x2e(BattleObject *object, u32 incoming_collision) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_attack_object_sub_80C9848(object, incoming_collision);
        break;
    case CUR_STATE_UPDATE:
        update_collision_panel_state(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* no handler for any other state */
        break;
    }

    /* The palette record, frame data and carry/overflow arguments are only
     * handed back in the sprite update's result, which is not used here. */
    update_object_sprite_frame(object, 0, 0, 0);
}

Next t3_0x2e_80C9824(void) {
    u32 object = R5, saved_r4 = R4;
    update_t3_0x2e(G(BattleObject, R5), R8);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initAttackSpriteAndCollision_80C9848 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_collision_panel_state(BattleObject *obj);

enum {
    ATTACK_SPRITE_LOAD_FLAGS_battleObject_initAttackSpriteAndCollision_80C9848 = 0x80,
    ATTACK_SPRITE_CATEGORY_battleObject_initAttackSpriteAndCollision_80C9848 = 0x10,
    ATTACK_SPRITE_INDEX_battleObject_initAttackSpriteAndCollision_80C9848 = 6,
    BEHAVIOUR_ENTRY_SIZE = 3,
    ATTACK_COLLISION_SELF_TYPE = 6,
    ATTACK_COLLISION_TARGET_TYPE = 5,
    ATTACK_COLLISION_HIT_MODIFIER = 1,
    ATTACK_HIT_EFFECT_battleObject_initAttackSpriteAndCollision_80C9848 = 0xA,
    ATTACK_SOUND_EFFECT_battleObject_initAttackSpriteAndCollision_80C9848 = 0xB4
};

typedef struct {
    BattleObject *object; /* the attack object that was initialised (or freed) */
} AttackObjectInit;

/* Init state of a panel-travelling attack object: load its sprite, place it on its panel,
 * pick its behaviour entry and direction, give it collision data and start updating.
 * The object is freed if no collision data is available. */
static AttackObjectInit init_attack_object_battleObject_initAttackSpriteAndCollision_80C9848(BattleObject *object) {
    AttackObjectInit result = {object};
    ObjectHeader *header = (ObjectHeader *)object;

    load_object_sprite_sprite_load(ATTACK_SPRITE_LOAD_FLAGS_battleObject_initAttackSpriteAndCollision_80C9848,
                                   ATTACK_SPRITE_CATEGORY_battleObject_initAttackSpriteAndCollision_80C9848,
                                   ATTACK_SPRITE_INDEX_battleObject_initAttackSpriteAndCollision_80C9848, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* differs from CurAnim: restart the animation */

    set_coordinates_from_panels(object);
    object->ZCoord = 0;

    /* remember the starting panel */
    object->ExtraWord64 = object->PanelX;
    object->ExtraWord68 = object->PanelY;

    /* Param1 selects a behaviour entry */
    object->ExtraWord60 = A_byte_80C9818 + object->Param1 * BEHAVIOUR_ENTRY_SIZE;

    /* X step is the front direction; Y step is -1 or +1 from Param2 (0 or 1) */
    object->XVelocity = front_direction_of(object).facing_multiplier;
    object->YVelocity = object->Param2 + object->Param2 - 1;

    object->Param4 = 0;
    object->Param3 = 0;

    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return result;
    }

    u32 frozen_self_flags = ATTACK_COLLISION_TARGET_TYPE;
    setup_collision_data_reporting_frozen_flags(collision, object, object, ATTACK_COLLISION_SELF_TYPE,
                                                ATTACK_COLLISION_TARGET_TYPE, ATTACK_COLLISION_HIT_MODIFIER,
                                                &frozen_self_flags);
    set_collision_hit_effect(object, ATTACK_HIT_EFFECT_battleObject_initAttackSpriteAndCollision_80C9848);
    present_collision_data(object);
    /* the sound parameter only shapes condition flags, which nothing reads here */
    play_sound_effect(ATTACK_SOUND_EFFECT_battleObject_initAttackSpriteAndCollision_80C9848, 0);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_collision_panel_state(object);
    return result;
}

void init_attack_object_sub_80C9848(BattleObject *object, u32 incoming_collision) {
    init_attack_object_battleObject_initAttackSpriteAndCollision_80C9848(object);
}

/* battleObject_initAttackSpriteAndCollision_80C9848(r5 = object, r8): r5 stays the object, r8-r12 are left as the callees leave them */
Next battleObject_initAttackSpriteAndCollision_80C9848(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    AttackObjectInit init = init_attack_object_battleObject_initAttackSpriteAndCollision_80C9848(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)init.object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionPanelState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);

void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 present_collision_data(BattleObject *battle_object);
highlight_result highlight_panel(u32 panel, u32 arg1);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void hop_across_panels(BattleObject *obj);

enum {
    ACTION_HOP_ACROSS_PANELS = 0,    /* current action, as a byte offset into the handlers */
    BATTLE_END_EFFECT_PARAMS = 0x14, /* effect spawned where the object vanishes when the battle ends */
    OBJECT_COLLISION_REGION = 1      /* collision region set up after a panel change */
};

/* Per-frame collision and panel update for a battle object. Once the battle is over, the object
 * instead spawns an effect at its position, drops its collision region and is destroyed. */
void update_collision_panel_state(BattleObject *obj) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    if (check_battle_over().result != 0) {
        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, BATTLE_END_EFFECT_PARAMS);
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    /* Remember the panel, then let the current action move the object. */
    u32 old_panel_xy = collision->PanelXY;
    switch (obj->CurAction) {
    case ACTION_HOP_ACROSS_PANELS:
        hop_across_panels(obj);
        break;
    default:
        break; /* no other action has a handler */
    }

    u32 present_flags = 0;

    /* Set Param4 once the object is on a panel of a different alliance. */
    if (obj->Param4 == 0) {
        CollisionData *data = obj->CollisionDataPtr;
        PanelData *panel = panel_data_lookup(data->PanelX, data->PanelY).panelData;
        present_flags = panel->Alliance ^ obj->Alliance;
        if (present_flags != 0) {
            present_flags = 1;
            obj->Param4 = present_flags;
        }
    }

    /* The object changed panels: set up its collision region again (unless it is being destroyed). */
    if (obj->CurState != CUR_STATE_DESTROY) {
        CollisionData *data = obj->CollisionDataPtr;
        if (data->PanelXY != old_panel_xy) {
            present_flags = set_collision_region_object_setCollisionRegion(obj, OBJECT_COLLISION_REGION);
        }
    }

    present_collision_data(obj);

    CollisionData *data = obj->CollisionDataPtr;
    highlight_panel(data->PanelX, data->PanelY);
}

Next object_updateCollisionPanelState(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    update_collision_panel_state(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_hopAcrossPanels ── */
void hop_spawn_trail_effect(BattleObject *obj);
PanelMoveResult move_object_by_panels(u32 col, u32 row, u32 dcol, u32 drow, Rec_move_object_by_panels_object *object);
HopLanding resolve_hop_landing(u32 panelX, u32 panelY, u32 dx, u32 dy, BattleObject *object);
PanelConversion convert_position(s32 x, s32 y);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
LerpPoint lerp_point(u32 start_x, u32 start_y, u32 end_x, u32 end_y, u32 step, u32 total_steps);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
u32 object_panelSolidBits_with_checked_index(u32 object, u32 position, u32 *checked_index);
PanelOnGrid panel_on_grid(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_object_hopAcrossPanels(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

enum {
    VANISH_EFFECT_PARAMS_object_hopAcrossPanels = 0x14 /* effect spawned when the hopper is destroyed */
};

/* Hop settings pointed to by ExtraWord60 (layout as this function uses it). */
typedef struct {
    u8 hopLimit;       /* 0 = unlimited */
    u8 resolveLanding; /* 0 = bounce at the field edges, else resolve the landing panel */
    u8 duration;       /* frames per hop */
} HopAcrossPanelsRecord;

/* Plan the next hop from the start panel stored in ExtraVars: pick the target and
 * velocity, then restart the hop timer. Returns false if no landing could be resolved.
 * *routine receives the byte that selected how the hop was planned. */
static bool hop_plan_next(BattleObject *object, u32 *routine) {
    u32 startX = object->ExtraWord64;
    u32 startY = object->ExtraWord68;
    u32 xVelocity = object->XVelocity;
    u32 yVelocity = object->YVelocity;
    HopAcrossPanelsRecord *settings = (HopAcrossPanelsRecord *)object->Hop;
    u32 targetX, targetY;

    *routine = settings->resolveLanding;
    if (*routine == 0) {
        PanelMoveResult move =
            move_object_by_panels(startX, startY, xVelocity, yVelocity, (Rec_move_object_by_panels_object *)object);
        targetX = move.col;
        targetY = move.row;
        xVelocity = move.dcol;
        yVelocity = move.drow;
    } else {
        HopLanding landing = resolve_hop_landing(startX, startY, xVelocity, yVelocity, object);
        targetX = landing.x;
        targetY = landing.y;
        xVelocity = landing.dx;
        yVelocity = landing.dy;
        if (xVelocity == 0) { /* nowhere to land */
            return false;
        }
    }

    object->ExtraWord6c = targetX;
    object->ExtraWord70 = targetY;
    object->XVelocity = xVelocity;
    object->YVelocity = yVelocity;
    call_object_updateCollisionPanels_object_hopAcrossPanels(object);
    object->Timer = 0;
    return true;
}

/* Spawn the vanishing effect at the object's position, drop its collision and destroy it. */
static void hop_destroy(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    spawn_effect_object_0(x, y, z, VANISH_EFFECT_PARAMS_object_hopAcrossPanels);
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* One frame of hopping. Returns the panel row from the final grid check,
 * or 0 if the object was destroyed. */
static u32 hop_step(BattleObject *object) {
    HopAcrossPanelsRecord *settings;
    CollisionData *collision;
    u32 duration, timer, lerpTotal, routine;
    u32 panelX, panelY;
    u32 rowMagnitude = 0;
    u32 checkedIndex = 0;

    hop_spawn_trail_effect(object);

    if (object->PhaseInitialized == 0) {
        if (!hop_plan_next(object, &routine)) {
            hop_destroy(object);
            return 0;
        }
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    settings = (HopAcrossPanelsRecord *)object->Hop;
    duration = settings->duration;
    lerpTotal = duration;
    timer = object->Timer + 1;
    object->Timer = timer;

    /* halfway through the hop, the collision moves to the target panel */
    if (timer == duration >> 1) {
        PanelConversion target = convert_position(object->ExtraWord6c, object->ExtraWord70);
        collision = object->CollisionDataPtr;
        collision->PanelX = target.panel.column;
        collision->PanelY = target.panel.row;
    }

    /* landed: count the hop and start the next one */
    if (timer == duration) {
        u32 hopLimit;

        settings = (HopAcrossPanelsRecord *)object->Hop;
        hopLimit = settings->hopLimit;
        if (hopLimit != 0) {
            u32 hopCount = object->Param3 + 1;
            object->Param3 = hopCount;
            if (hopCount >= hopLimit) {
                hop_destroy(object);
                return 0;
            }
        }
        object->ExtraWord64 = object->PanelX;
        object->ExtraWord68 = object->PanelY;
        if (!hop_plan_next(object, &routine)) {
            hop_destroy(object);
            return 0;
        }
        /* on this frame the game interpolates over the routine byte; the timer is 0 */
        lerpTotal = routine;
    }

    /* interpolate the position between the start panel and the target */
    PanelPos_object_getCoordinatesForPanels start = panel_to_screen_coords(object->ExtraWord64, object->ExtraWord68);
    LerpPoint position =
        lerp_point(start.x, start.y, object->ExtraWord6c, object->ExtraWord70, object->Timer, lerpTotal);
    object->XCoord = position.x;
    object->YCoord = position.y;
    update_object_panels_with_row_magnitude(object, &rowMagnitude);

    /* keep going only while over a solid, valid panel */
    collision = object->CollisionDataPtr;
    panelX = collision->PanelX;
    panelY = collision->PanelY;
    if (object_panelSolidBits_with_checked_index(panelX, panelY, &checkedIndex) != 0) {
        collision = object->CollisionDataPtr;
        panelX = collision->PanelX;
        panelY = collision->PanelY;
        PanelOnGrid grid = panel_on_grid(panelX, panelY);
        if (grid.valid != 0) {
            return grid.row;
        }
    }
    hop_destroy(object);
    return 0;
}

/* Per-frame update of an object that hops from panel to panel. */
void hop_across_panels(BattleObject *obj) {
    hop_step(obj);
}

/* object_hopAcrossPanels(r5 = object) -> r1 */
Next object_hopAcrossPanels(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R1 = hop_step(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_stepPanelBounceAtEdge_80C9A58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80C9A58(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels_sub_80C9A58(u32 column,
                                                                                                         u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result){result.x, result.y};
}

/* Sound effect played when a move would take the object past a panel edge. */
#define SOUND_PANEL_EDGE 0xB6

/* Playable rows are 1..3. Player columns run up to 6; other alliances start at column 1. */
#define PANEL_ROW_FIRST 1
#define PANEL_ROW_LAST  3
#define PLAYER_LAST_COL 6
#define ENEMY_FIRST_COL 1

/* Final panel coordinates of the move, plus the (possibly bounced) offsets
 * that the original leaves in r2 and r3. */

/* Moves an object by (dcol, drow) in panel units, reversing a step that would
 * leave the playable area and playing the edge sound for each reversal. */
PanelMoveResult move_object_by_panels(u32 col, u32 row, u32 dcol, u32 drow, Rec_move_object_by_panels_object *object) {
    u32 target_row = row + drow;
    s32 target_col = col + dcol;
    u32 alliance = object->Alliance;
    bool col_out_of_bounds;
    PanelMoveResult res;
    call_object_getCoordinatesForPanels_result coords;

    /* Row step: bounce if the target row is outside rows 1..3. */
    if ((target_row - PANEL_ROW_FIRST) > (PANEL_ROW_LAST - PANEL_ROW_FIRST)) {
        drow = 0 - drow;
        call_PlaySoundEffect_sub_80C9A58(SOUND_PANEL_EDGE, dcol);
    }

    /* Column step: the player must stay at or before column 6,
     * other alliances must stay at or after column 1. */
    if (alliance == 0) {
        col_out_of_bounds = target_col > PLAYER_LAST_COL;
    } else {
        col_out_of_bounds = target_col < ENEMY_FIRST_COL;
    }

    if (col_out_of_bounds) {
        dcol = 0 - dcol;
        call_PlaySoundEffect_sub_80C9A58(SOUND_PANEL_EDGE, dcol);
    }

    /* Convert the adjusted move to panel coordinates. */
    coords = call_object_getCoordinatesForPanels_sub_80C9A58(col + dcol, row + drow);
    res.col = coords.x;
    res.row = coords.y;
    res.dcol = dcol;
    res.drow = drow;
    return res;
}

/* battle_stepPanelBounceAtEdge_80C9A58(r0 = col, r1 = row, r2 = dcol, r3 = drow, r5 = object) -> r0 r1 r2 r3 */
Next battle_stepPanelBounceAtEdge_80C9A58(void) {
    PanelMoveResult res = move_object_by_panels(R0, R1, R2, R3, G(Rec_move_object_by_panels_object, R5));
    R0 = res.col;
    R1 = res.row;
    R2 = res.dcol;
    R3 = res.drow;
    RETURN_TO_CALLER();
}

/* ── object_hopResolveLanding ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

typedef struct {
    PanelData *panel;
} call_object_getPanelDataOffset_result;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result){G(PanelData, ((u32)(uintptr_t)result.panelData))};
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);

#define HOP_BOUNCE_SOUND 0xB6
#define FIELD_COLUMNS    6
#define FIELD_ROWS       3

/* True if the panel exists and belongs to the other alliance than the object. */
static bool is_opposing_panel(u32 panelX, u32 panelY, BattleObject *object) {
    PanelData *panel = call_object_getPanelDataOffset(panelX, panelY).panel;

    if (panel == NULL) {
        return false;
    }
    return panel->Alliance != object->Alliance;
}

/* Work out where a hop of (dx, dy) panels from (panelX, panelY) lands.
 * The step bounces off the field edges. If the object's Param4 is set, it may only land
 * on the other alliance's panels: the column step is reversed if needed, and the hop is
 * cancelled if neither direction works. */
HopLanding resolve_hop_landing(u32 panelX, u32 panelY, u32 dx, u32 dy, BattleObject *object) {
    HopLanding landing;

    /* Panel rows and columns are 1-based; the unsigned compare catches both edges. */
    if (panelY + dy - 1 >= FIELD_ROWS) {
        dy = 0 - dy;
        play_sound_effect(HOP_BOUNCE_SOUND, dx);
    }
    if (panelX + dx - 1 >= FIELD_COLUMNS) {
        dx = 0 - dx;
        play_sound_effect(HOP_BOUNCE_SOUND, dx);
    }

    if (object->Param4 != 0 && !is_opposing_panel(panelX + dx, panelY + dy, object)) {
        dx = 0 - dx;
        if (!is_opposing_panel(panelX + dx, panelY + dy, object)) {
            landing.x = panelX;
            landing.y = panelY;
            landing.dx = 0;
            landing.dy = dy;
            return landing;
        }
        play_sound_effect(HOP_BOUNCE_SOUND, dx);
    }

    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(panelX + dx, panelY + dy);
    landing.x = coords.x;
    landing.y = coords.y;
    landing.dx = dx;
    landing.dy = dy;
    return landing;
}

/* object_hopResolveLanding(r0 = panel x, r1 = panel y, r2 = dx, r3 = dy, r5 = object)
 * -> r0 = x, r1 = y, r2 = dx, r3 = dy */
Next object_hopResolveLanding(void) {
    HopLanding landing = resolve_hop_landing(R0, R1, R2, R3, G(BattleObject, R5));
    R0 = landing.x;
    R1 = landing.y;
    R2 = landing.dx;
    R3 = landing.dy;
    RETURN_TO_CALLER();
}

/* ── object_lerpPoint ── */

/* BIOS Div (svc 6): signed quotient of numerator / denominator. */
static u32 bios_div_object_lerpPoint(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* Point that lies step/total_steps of the way from (start_x, start_y) to (end_x, end_y). */
LerpPoint lerp_point(u32 start_x, u32 start_y, u32 end_x, u32 end_y, u32 step, u32 total_steps) {
    /* Scale both distances before dividing, to keep precision. */
    u32 scaled_dx = (end_x - start_x) * step;
    u32 scaled_dy = (end_y - start_y) * step;
    u32 offset_x = bios_div_object_lerpPoint(scaled_dx, total_steps);
    u32 offset_y = bios_div_object_lerpPoint(scaled_dy, total_steps);
    LerpPoint point;

    point.x = start_x + offset_x;
    point.y = start_y + offset_y;
    return point;
}

/* object_lerpPoint(r0 = start x, r1 = start y, r2 = end x, r3 = end y,
 *                  r6 = step, r7 = total steps) -> r0 = x, r1 = y */
Next object_lerpPoint(void) {
    LerpPoint point = lerp_point(R0, R1, R2, R3, R6, R7);
    R0 = point.x;
    R1 = point.y;
    RETURN_TO_CALLER();
}

/* ── object_hopSpawnTrailEffect ── */
ObjectFlip read_object_flip(BattleObject *obj);
illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);

/* Param1 value of objects that leave an afterimage trail while hopping. */
enum {
    HOP_TRAIL_PARAM = 3,
    HOP_TRAIL_PERIOD_MASK = 3, /* one afterimage every 4th frame */
    HOP_TRAIL_BASE_ARG = 0x610,
    HOP_TRAIL_SPAWN_ARG_A = 0x8318,
    HOP_TRAIL_SPAWN_ARG_B = 8
};

/* While a trail-enabled object hops, count frames in Timer2 and spawn an
 * illusion (afterimage) at its position, facing the same way, every 4th one. */
void hop_spawn_trail_effect(BattleObject *obj) {
    if (obj->Param1 != HOP_TRAIL_PARAM) {
        return;
    }

    if ((++obj->Timer2 & HOP_TRAIL_PERIOD_MASK) != HOP_TRAIL_PERIOD_MASK) {
        return;
    }

    /* the flip flag goes in the top byte of the spawn parameter */
    u32 facing = read_object_flip(obj).flipped;
    u32 spawn_param = (facing << 24) + HOP_TRAIL_BASE_ARG;

    /* note: the header types X, Y and Z as u16; the original loads 32 bits at each */
    u32 x = *(const u32 *)&obj->X;
    u32 y = *(const u32 *)&obj->YFraction;
    u32 z = *(const u32 *)&obj->Z;

    spawn_illusion_object(x, y, z, spawn_param, obj, HOP_TRAIL_SPAWN_ARG_A, HOP_TRAIL_SPAWN_ARG_B);
}

/* object_hopSpawnTrailEffect(r5 = battle object) -> r5 = the same object */
Next object_hopSpawnTrailEffect(void) {
    /* the caller keeps these across the spawn */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    hop_spawn_trail_effect(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildAttackEffect_80C9BA4 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_ATTACK_EFFECT_OBJECT_ID = 0x2E /* type-3 object spawned as the parent's attack effect */
};

/* Spawn an attack effect child (a type-3 object) for the parent object, placing it on the
 * given panel with the given element. It inherits the parent's alliance and facing and takes
 * the given damage word. */
SpawnChildResult_sub_80C9BA4 spawn_child_object_sub_80C9BA4(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *parent, u32 damage) {
    SpawnChildResult_sub_80C9BA4 result;
    result.allianceOrPanelX = panelX;
    result.element = element;

    SpawnedBattleObject spawned = spawn_type3(CHILD_ATTACK_EFFECT_OBJECT_ID, panelY, element, spawnZ, spawnParams);

    /* The spawn fails (0) when no object slot is free. */
    if (spawned.object != 0) {
        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;

        result.allianceOrPanelX = parent->AllianceAndDirectionFlip;
        child->AllianceAndDirectionFlip = result.allianceOrPanelX;

        /* the damage word for the new object */
        child->DamageAndStaminaDamageCounterDisabler = damage;
    }
    return result;
}

/* battleObject_spawnChildAttackEffect_80C9BA4(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawn args,
 *             r5 = parent object, r6 = damage) -> r1, r3, r5 */
Next battleObject_spawnChildAttackEffect_80C9BA4(void) {
    u32 parentAddr = R5;
    SpawnChildResult_sub_80C9BA4 result =
        spawn_child_object_sub_80C9BA4(R0, R1, R2, R3, R4, G(BattleObject, parentAddr), R6);
    R1 = result.allianceOrPanelX;
    R3 = result.element;
    R5 = parentAddr;
    RETURN_TO_CALLER();
}
