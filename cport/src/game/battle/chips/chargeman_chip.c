/*
 * battle/chips/chargeman_chip.c
 * The ChargeMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x16_80BB914 ── */
void reset_sprite_and_state(BattleObject *object);
void run_current_action_phase_sub_80BB976(BattleObject *obj, u32 sound_param);
UnscalableResult release_battle_object_memory(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of a battle object: run the handler for its current state
 * (initialise, main update or free), then advance its sprite unless time is stopped.
 * The sound parameter is handed on to the current action's phase handler. */
static void update_object_t1_0x16_80BB914(BattleObject *obj, u32 sound_param) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        reset_sprite_and_state(obj);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_phase_sub_80BB976(obj, sound_param);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default:
        /* no handler past the end of the table */
        break;
    }

    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj);
}

/* t1_0x16_80BB914(r5 = battle object) */
Next t1_0x16_80BB914(void) {
    u32 object = R5;
    update_object_t1_0x16_80BB914(G(BattleObject, R5), R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_resetSpriteAndState ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    RESET_SPRITE_LOAD_FLAGS = 0x80, /* load flags passed to sprite_load */
    RESET_SPRITE_CATEGORY_object_resetSpriteAndState = 8,
    RESET_SPRITE_INDEX_object_resetSpriteAndState = 5,
    DEFAULT_ANIMATION = 0,
    DEFAULT_PALETTE = 0
};

/* Put a battle object back at its panel, reload its sprite (category 8, index 5) with default
 * animation, palette and facing, and restart it in the update state. */
void reset_sprite_and_state(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    u32 flip;

    set_coordinates_from_panels(object);
    object->ZCoord = 0;

    load_object_sprite_sprite_load(RESET_SPRITE_LOAD_FLAGS, RESET_SPRITE_CATEGORY_object_resetSpriteAndState,
                                   RESET_SPRITE_INDEX_object_resetSpriteAndState, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* restart from the default animation */
    object->CurAnim = DEFAULT_ANIMATION;
    object->CurAnimCopy = DEFAULT_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, DEFAULT_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_palette(DEFAULT_PALETTE, header);

    /* face the direction the object's side requires */
    flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    /* one word write: sets the state and clears the action, phase and initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* object_resetSpriteAndState(r5 = battle object) */
Next object_resetSpriteAndState(void) {
    reset_sprite_and_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurActionPhaseHandler_80BB976 ── */
void check_panel_after_appear(BattleObject *obj, u32 sound_param);
PanelLineResult update_panel_line_attack(BattleObject *obj);
SlideXMoveResult slide_x_move_phase(BattleObject *object, u32 r2);
void update_object_wind_down(BattleObject *object);
void destroy_battle_object_sub_80BBAB8(BattleObject *battleObject);

/* CurAction values: byte offsets into the game's table of word-sized phase handlers. */
enum {
    PHASE_CHECK_PANEL_AFTER_APPEAR = 0,
    PHASE_PANEL_LINE_ATTACK = 4,
    PHASE_SLIDE_X = 8,
    PHASE_COUNTDOWN_THEN_DESTROY = 0xC,
    PHASE_DESTROY = 0x10
};

/* Run the phase handler for the battle object's current action. */
void run_current_action_phase_sub_80BB976(BattleObject *obj, u32 sound_param) {
    switch (obj->CurAction) {
    case PHASE_CHECK_PANEL_AFTER_APPEAR:
        check_panel_after_appear(obj, sound_param);
        break;
    case PHASE_PANEL_LINE_ATTACK:
        update_panel_line_attack(obj);
        break;
    case PHASE_SLIDE_X:
        slide_x_move_phase(obj, sound_param);
        break;
    case PHASE_COUNTDOWN_THEN_DESTROY:
        update_object_wind_down(obj);
        break;
    case PHASE_DESTROY:
        destroy_battle_object_sub_80BBAB8(obj);
        break;
    default: /* past the end of the table: never happens */
        break;
    }
}

/* battleObject_runCurActionPhaseHandler_80BB976(r5 = battle object, r2 = sound parameter for the handlers) */
Next battleObject_runCurActionPhaseHandler_80BB976(void) {
    run_current_action_phase_sub_80BB976(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_phaseCheckPanelAfterAppear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_phaseCheckPanelAfterAppear;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_phaseCheckPanelAfterAppear
call_PlaySoundEffect_battle_phaseCheckPanelAfterAppear(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_phaseCheckPanelAfterAppear){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_phaseCheckPanelAfterAppear(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Panel flags that must all be set for the object to stay on the panel it appeared on */
#define APPEAR_PANEL_FLAGS 0x10010
#define APPEAR_SOUND       0x94
#define APPEAR_FRAMES      3

enum {
    ACTION_PANEL_OK_battle_phaseCheckPanelAfterAppear = 0x4,
    ACTION_PANEL_BAD_battle_phaseCheckPanelAfterAppear = 0xC
};

/* Appear phase of a battle object: on the first frame, start the appear animation and sound.
 * Once the timer runs out, choose the next action based on the panel under the object. */
void check_panel_after_appear(BattleObject *obj, u32 sound_param) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        call_PlaySoundEffect_battle_phaseCheckPanelAfterAppear(APPEAR_SOUND, sound_param);
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->TimerAndTimer2 = APPEAR_FRAMES;
        return;
    }

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left > 0) {
        return;
    }

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 panel_flags =
        call_object_getPanelParameters_battle_phaseCheckPanelAfterAppear(panel_x, panel_y) & APPEAR_PANEL_FLAGS;

    if (panel_flags == APPEAR_PANEL_FLAGS) {
        obj->CurAction = ACTION_PANEL_OK_battle_phaseCheckPanelAfterAppear;
    } else {
        obj->CurAction = ACTION_PANEL_BAD_battle_phaseCheckPanelAfterAppear;
    }
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_phaseCheckPanelAfterAppear(r5 = battle object, r2 = passed to the sound call) */
Next battle_phaseCheckPanelAfterAppear(void) {
    check_panel_after_appear(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_runPanelLineAttack_80BB9F0 ── */
u32 attack_panel_line(BattleObject *attacker);

enum {
    PANEL_LINE_TIMER_FRAMES = 0x3C, /* total length of the attack */
    PANEL_LINE_ANIM_FRAME = 0x1E,   /* timer value at which the animation changes */
    PANEL_LINE_ANIM = 0x0F,
    PANEL_LINE_NEXT_ACTION = 8
};

/* adding 1 to this gives carry set and overflow clear */
#define CARRY_ONLY_ADDEND 0xFFFFFFFF

/* Attack along a line of panels: set it up, then run it down on a timer. */
PanelLineResult update_panel_line_attack(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->ExtraWord60 = attack_panel_line(obj);
        obj->Timer = PANEL_LINE_TIMER_FRAMES;
        return (PanelLineResult){PANEL_LINE_TIMER_FRAMES};
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    u32 value = timer;
    if (timer == PANEL_LINE_ANIM_FRAME) {
        obj->CurAnim = PANEL_LINE_ANIM;
        value = PANEL_LINE_ANIM;
    } else if (timer <= 0) {
        /* time is up: move on to the next action */
        obj->CurAction = PANEL_LINE_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
        value = 0;
    }

    /* the timer comparisons leave carry set and overflow clear */
    return (PanelLineResult){value, CARRY_ONLY_ADDEND, 1};
}

/* battleObject_runPanelLineAttack_80BB9F0(r5 = battle object) */
Next battleObject_runPanelLineAttack_80BB9F0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    PanelLineResult result = update_panel_line_attack(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_slideXMovePhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_slideXMovePhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

SlideXInfo start_slide_x(BattleObject *obj);
typedef struct {
    u32 frames;
    bool z;
    bool n;
    bool c;
    bool v;
} call_battle_slideXStart_result;
/* generated wrapper: battle_slideXStart calls its typed function start_slide_x directly (C values, no guest registers) */
static inline call_battle_slideXStart_result call_battle_slideXStart(BattleObject *r5) {
    SlideXInfo result = start_slide_x(r5);
    return (call_battle_slideXStart_result){result.frames, result.distance == 0, (s32)result.distance < 0, false,
                                            false};
}

PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 column;
    u32 row;
} call_convertXYToPanelXY_800E258_result;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result call_convertXYToPanelXY_800E258(u32 r0, u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result){result.column, result.row};
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_slideXMovePhase(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

u32 object_panelSolidBits(u32 object, u32 position);

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_slideXMovePhase(BattleObject *obj) {
    set_panels_from_object(obj);
}

void slide_x_spawn_dimming_region(BattleObject *object);

#define SFX_SLIDE_X 0xE3

enum {
    SLIDE_ACTION_BLOCKED = 0x0C,  /* the panel ahead is not solid */
    SLIDE_ACTION_FINISHED = 0x10, /* the move timer ran out */
    SLIDE_PHASE_MOVING = 4
};

/* Count down the slide; when the timer runs out, move on to the finishing action. */
static void slide_x_tick_timer(BattleObject *object) {
    u32 timer = object->Timer;

    object->Timer = timer - 1;

    if (timer <= 1) {
        object->CurAction = SLIDE_ACTION_FINISHED;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* Horizontal slide: the first frame plays the sound and sets up the slide; later
 * frames move the object along X, updating its panel, until it either reaches a
 * non-solid panel or the timer expires. No caller reads the returned value. */
SlideXMoveResult slide_x_move_phase(BattleObject *object, u32 sound_param) {
    if (object->CurPhase == 0) {
        object->CurPhase = SLIDE_PHASE_MOVING;
        call_PlaySoundEffect_battle_slideXMovePhase(SFX_SLIDE_X, sound_param);
        call_battle_slideXStart(object);
        return (SlideXMoveResult){0};
    }

    u32 old_panel_x = object->PanelX;

    u32 new_x = object->XVelocity + object->XCoord;
    object->XCoord = new_x;

    call_convertXYToPanelXY_800E258_result panel = call_convertXYToPanelXY_800E258(object->XCoord, object->YCoord);

    /* Off the field, only the timer keeps running. */
    if (call_object_isValidPanel_battle_slideXMovePhase(panel.column, panel.row) != 0) {
        if (object_panelSolidBits(panel.column, panel.row) == 0) {
            object->CurAction = SLIDE_ACTION_BLOCKED;
            object->CurPhaseAndPhaseInitialized = 0;
            return (SlideXMoveResult){0};
        }

        call_object_setPanelsFromCoordinates_battle_slideXMovePhase(object);
        if (object->PanelX != old_panel_x) {
            slide_x_spawn_dimming_region(object);
        }
    }

    slide_x_tick_timer(object);
    return (SlideXMoveResult){0};
}

Next battle_slideXMovePhase(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    slide_x_move_phase(G(BattleObject, R5), R2);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_countdownThenDestroy_80BBA8E ── */
/* First frame: switch to the despawn animation and start a short timer. Afterwards count the
 * timer down, and when it runs out disable collision and move the object to its destroy state. */
void update_object_wind_down(BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = CUR_ANIM_DESPAWN;
        object->TimerAndTimer2 = BATTLE_OBJECT_TIMER_WAIT;
        return;
    }

    if (object->Timer-- == 0) {
        object->CollisionDataPtr->Enabled = 0;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battleObject_countdownThenDestroy_80BBA8E(r5 = battle object) */
Next battleObject_countdownThenDestroy_80BBA8E(void) {
    update_object_wind_down(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80BBAB8 ── */
/* Disable collision and move the battle object into the destroy state. */
void destroy_battle_object_sub_80BBAB8(BattleObject *battleObject) {
    battleObject->CollisionDataPtr->Enabled = 0;

    /* Clear the action, phase and phase-initialized bytes together. */
    battleObject->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

Next sub_80BBAB8(void) {
    destroy_battle_object_sub_80BBAB8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildHitbox_80BBAC6 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { CHILD_HITBOX_OBJECT_INDEX = 0x16 };

/* Spawn type-1 object 0x16 as a child of `parent`: place it on the given panel with the parent's
 * alliance and facing, hand it its damage word and collision data, and enable that collision data.
 * Returns the new object, or 0 if none could be spawned. */
BattleObject *spawn_child_hitbox(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                 u32 damage, CollisionData *collisionData) {
    SpawnedBattleObject spawned = spawn_type1(CHILD_HITBOX_OBJECT_INDEX, panelY, element, z, params);

    if (spawned.object != NULL) {
        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->CollisionDataPtr = collisionData;
        collisionData->Enabled = 1;
    }
    return spawned.object;
}

/* battleObject_spawnChildHitbox_80BBAC6(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = params,
 *             r5 = parent object, r6 = damage, r7 = collision data) -> r0 = new object */
Next battleObject_spawnChildHitbox_80BBAC6(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_child_hitbox(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_slideXStart ── */
FrontDirection front_direction_of(BattleObject *obj);

#define SLIDE_SPEED_battle_slideXStart       0x40000  /* 4 pixels per frame, 16.16 fixed point */
#define PANEL_WIDTH_FIXED_battle_slideXStart 0x280000 /* one panel is 40 pixels, 16.16 fixed point */
#define OFF_FIELD_COLUMN_battle_slideXStart  7        /* one column past the far edge of the field */

/* Start sliding the object forward until it is past the far side of the field:
 * set its X velocity and the number of frames the slide takes. */
SlideXInfo start_slide_x(BattleObject *obj) {
    SlideXInfo slide;
    u32 front_direction = front_direction_of(obj).facing_multiplier;
    s32 target_column = OFF_FIELD_COLUMN_battle_slideXStart;
    s32 column_distance;

    obj->XVelocity = front_direction * SLIDE_SPEED_battle_slideXStart;

    /* the other alliance slides toward column 0 instead */
    if (obj->Alliance != 0) {
        target_column = 0;
    }

    column_distance = target_column - obj->PanelX;
    if (column_distance < 0) {
        column_distance = -column_distance;
    }

    slide.distance = column_distance * PANEL_WIDTH_FIXED_battle_slideXStart;
    slide.frames = bios_divide(slide.distance, SLIDE_SPEED_battle_slideXStart).quotient;
    obj->Timer = slide.frames;
    return slide;
}

/* battle_slideXStart(battle object in R5) */
Next battle_slideXStart(void) {
    SlideXInfo slide = start_slide_x(G(BattleObject, R5));
    R0 = slide.frames;
    R2 = PANEL_WIDTH_FIXED_battle_slideXStart;
    SET_FLAGS_ADD(slide.distance, 0); /* N/Z from the distance, C and V clear */
    RETURN_TO_CALLER();
}

/* ── battle_slideXSpawnDimmingRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline void call_object_spawnDimmingCollisionRegion_battle_slideXSpawnDimmingRegion(
    u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4, BattleObject *spawn_arg5,
    u32 spawn_arg6, u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
}

enum {
    SLIDE_X_REGION_PARAMS = 0x06050A01, /* r4 argument of the region spawn */
    SLIDE_X_REGION_MODE = 3             /* r7 argument of the region spawn */
};

/* Spawn a dimming collision region on the object's panel, using the object's
 * element and its damage / stamina-damage-counter word. */
void slide_x_spawn_dimming_region(BattleObject *object) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    call_object_spawnDimmingCollisionRegion_battle_slideXSpawnDimmingRegion(
        panel_x, panel_y, element, 0, SLIDE_X_REGION_PARAMS, object, damage, SLIDE_X_REGION_MODE);
}

/* battle_slideXSpawnDimmingRegion(r5 = battle object) */
Next battle_slideXSpawnDimmingRegion(void) {
    /* The original pushes and pops r4, r6 and r7 around the spawn call. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    slide_x_spawn_dimming_region(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_attackPanelLine ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_attackPanelLine(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_battle_attackPanelLine(u32 object, u32 aux, u32 wanted_set,
                                                                          u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

LinkedChildResult spawn_linked_child_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                            BattleObject *parent, u32 damageWord, u32 extraVars);
/* generated wrapper: battle_spawnLinkedChildObject calls its typed function spawn_linked_child_object directly (C values, no guest registers) */
static inline void call_battle_spawnLinkedChildObject(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                                      BattleObject *parent, u32 damageWord, u32 extraVars) {
    spawn_linked_child_object(panelX, panelY, element, spawnArg3, spawnArg4, parent, damageWord, extraVars);
}

enum { PANEL_LINE_LENGTH = 5, PANEL_LINE_SPAWN_ARG7 = 0x40000 };

/* fields of the packed words handed to each panel's hitbox */
#define LINE_HIT_PARAM_LOW_BYTE   1
#define LINE_HIT_INDEX_SHIFT      8 /* panel index in the line, byte 1 */
#define LINE_HIT_PARAM_THIRD_BYTE (0x3Cu << 16)
#define LINE_HIT_PARAM_TOP_BYTE   (0xFFu << 24)
#define LINE_HIT_SPAWN_ARG3       (0xFFu << 24)

/* Spawn an attack hitbox on each of up to five panels in a straight line next to
 * the attacker, stopping at the first panel that fails the parameter check. */
u32 attack_panel_line(BattleObject *attacker) {
    u32 line;
    u32 i = 0;

    do {
        u32 direction = call_object_getFrontDirection_battle_attackPanelLine(attacker);
        /* the line extends opposite to the object's front direction */
        u32 panel_x = (0 - direction) * (i + 1) + attacker->PanelX;
        u32 panel_y = attacker->PanelY;
        u32 required_flags = dword_80BBB8C;
        u32 forbidden_flags = dword_80BBB90;

        if (call_object_checkPanelParameters_battle_attackPanelLine(panel_x, panel_y, required_flags,
                                                                    forbidden_flags) == 0) {
            line = i;
            return line;
        }

        u32 element = attacker->Element;
        /* packed hitbox parameters: panel index in the line in byte 1 */
        u32 params =
            (i << LINE_HIT_INDEX_SHIFT) | LINE_HIT_PARAM_LOW_BYTE | LINE_HIT_PARAM_THIRD_BYTE | LINE_HIT_PARAM_TOP_BYTE;
        u32 damage = attacker->DamageAndStaminaDamageCounterDisabler;

        call_battle_spawnLinkedChildObject(panel_x, panel_y, element, LINE_HIT_SPAWN_ARG3, params, attacker, damage,
                                           PANEL_LINE_SPAWN_ARG7);
        i++;
    } while (i < PANEL_LINE_LENGTH);

    line = i;
    return line;
}

/* battle_attackPanelLine(r5 = attacking object) -> r0 = number of panels attacked */
Next battle_attackPanelLine(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    u32 line = attack_panel_line(G(BattleObject, R5));
    R0 = line;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7; /* the spawn call uses these for arguments */
    RETURN_TO_CALLER();
}
