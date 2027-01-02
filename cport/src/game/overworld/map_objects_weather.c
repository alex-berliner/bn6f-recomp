/*
 * overworld/map_objects_weather.c
 * The tornado, Mr. Weather and the weather orbs of the weather computer.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── owMapObject_weatherTornado_80A8E74 ── */
void owMapObject_weatherTornado_init_impl(OverworldMapObject *tornado, TornadoSaveState *save, ObjectHeader *header,
                                          OverworldNPCObject *state, u32 *leftover);
void tornado_active_logic(OverworldMapObject *obj, u8 *data);
SpriteUpdateResult weather_tornado_caught(OverworldMapObject *tornado, u8 *data);
SpriteUpdateResult update_weather_tornado(ObjectHeader *object);

/* Selectors of off_80A8E88 (a byte offset; the ROM words, in order: 0x080a8e9d, 0x080a8f09, 0x080a8fa1, 0x080a8fe5). */
enum {
    RUN_OW_MAP_OBJECT_WEATHER_TORNADO_INIT = 0,
    RUN_OW_MAP_OBJECT_WEATHER_TORNADO_ACTIVE = 4,
    RUN_OW_MAP_OBJECT_WEATHER_TORNADO_CAUGHT = 8,
    RUN_OW_MAP_OBJECT_WEATHER_TORNADO_FREE_WHEN_ANIM_ENDS = 12,
};

/* Run the handler of the current object state. The selector is a byte offset into the handler table. */
static void weather_tornado_dispatch(OverworldMapObject *object) {
    /* what the handlers leave in these is not read after the call */
    u32 leftover = 0;
    switch (object->CurState) {
    case RUN_OW_MAP_OBJECT_WEATHER_TORNADO_INIT:
        owMapObject_weatherTornado_init_impl(object, (TornadoSaveState *)eWeatherCompState, (ObjectHeader *)object,
                                             (OverworldNPCObject *)object, &leftover);
        break;
    case RUN_OW_MAP_OBJECT_WEATHER_TORNADO_ACTIVE:
        tornado_active_logic(object, (u8 *)eWeatherCompState);
        break;
    case RUN_OW_MAP_OBJECT_WEATHER_TORNADO_CAUGHT:
        weather_tornado_caught(object, (u8 *)eWeatherCompState);
        break;
    case RUN_OW_MAP_OBJECT_WEATHER_TORNADO_FREE_WHEN_ANIM_ENDS:
        update_weather_tornado((ObjectHeader *)object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* owMapObject_weatherTornado_80A8E74(r5 = the object) */
Next owMapObject_weatherTornado_80A8E74(void) {
    u32 saved_r5 = R5;
    weather_tornado_dispatch(G(OverworldMapObject, R5));
    R6 = A_eWeatherCompState;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_init_80A8E9C ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_owMapObject_weatherTornado_init_80A8E9C(u32 animationIndex,
                                                                                    ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_owMapObject_weatherTornado_init_80A8E9C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void load_tornado_home(OverworldMapObject *obj);
/* generated wrapper: owMapObject_weatherTornado_loadHome_80A90B0 calls its typed function load_tornado_home directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_loadHome_80A90B0(OverworldMapObject *obj) {
    load_tornado_home(obj);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_weatherTornado_init_80A8E9C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 test_tornado_caught_flag(OverworldMapObject *map_object);
/* generated wrapper: owMapObject_weatherTornado_isCaught_80A91D4 calls its typed function test_tornado_caught_flag directly (C values, no guest registers) */
static inline bool call_owMapObject_weatherTornado_isCaught_80A91D4(OverworldMapObject *map_object) {
    u32 result = test_tornado_caught_flag(map_object);
    return result == 0;
}

void restore_tornado_state(TornadoMapObject *object, TornadoSaveState *save);
/* generated wrapper: owMapObject_weatherTornado_restoreState_80A9268 calls its typed function restore_tornado_state directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_restoreState_80A9268(OverworldMapObject *object,
                                                                        TornadoSaveState *save) {
    restore_tornado_state((TornadoMapObject *)object, save);
}

void load_tornado_params(OverworldMapObject *obj);
/* generated wrapper: owMapObject_weatherTornado_loadParams_80A908C calls its typed function load_tornado_params directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_loadParams_80A908C(OverworldMapObject *obj) {
    load_tornado_params(obj);
}

void tornado_active_logic(OverworldMapObject *obj, u8 *data);
/* generated wrapper: owMapObject_weatherTornado_active_80A8F08 calls its typed function tornado_active_logic directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_active_80A8F08(OverworldMapObject *obj, u8 *data) {
    tornado_active_logic(obj, data);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 free_weather_tornado_map_object(OverworldMapObject *tornado);

enum {
    TORNADO_STATE_ACTIVE_owMapObject_weatherTornado_init_80A8E9C = 4,
    TORNADO_STATE_CAUGHT = 0xC,
    TORNADO_SPRITE_FLAGS = 0x80, /* sprite_load arguments for the tornado sprite */
    TORNADO_SPRITE_CATEGORY = 0x1C,
    TORNADO_SPRITE_INDEX = 0x6C,
    TORNADO_ANIMATION_IDLE = 0x18
};

#define EVENT_BFB_PAGE   0xB
#define EVENT_BFB_OFFSET 0xFB /* no named field: low byte of flag 0xBFB */

/* Initialize the weather-tornado overworld map object: load its sprite and
 * animation data, pick its draw layer, set its home position, then set up its
 * wandering state based on event flag BFB and whether the player already
 * caught it. leftover receives the priority bit mask, which the later steps may
 * replace, or the free routine's result if the tornado was already caught. */
void owMapObject_weatherTornado_init_impl(OverworldMapObject *tornado, TornadoSaveState *save, ObjectHeader *header,
                                          OverworldNPCObject *state, u32 *leftover) {
    header->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);

    /* Load tornado sprite */
    load_object_sprite_sprite_load(TORNADO_SPRITE_FLAGS, TORNADO_SPRITE_CATEGORY, TORNADO_SPRITE_INDEX, header);

    /* Set animation */
    call_sprite_setAnimation_owMapObject_weatherTornado_init_80A8E9C(TORNADO_ANIMATION_IDLE, (ObjectHeader *)tornado);

    /* Load the animation sequence data and clear the shadow flag */
    load_sprite_animation_data_sprite_loadAnimationData(header);
    call_sprite_noShadow_owMapObject_weatherTornado_init_80A8E9C((ObjectHeader *)tornado);

    /* Pick the draw layer from the map coordinates and use it as the sprite priority */
    u32 layer = apply_layer_effect_to_ow_object((LayerPoint *)&tornado->X);
    *leftover = set_sprite_priority_sprite_setPriority_8002E14(layer, header).priorityMask;

    /* Place the tornado at its saved home map coordinates */
    call_owMapObject_weatherTornado_loadHome_80A90B0(tornado);

    if (call_TestEventFlagFromImmediate_owMapObject_weatherTornado_init_80A8E9C(EVENT_BFB_PAGE, EVENT_BFB_OFFSET)) {
        /* Flag BFB not set: tornado starts dormant */
        *(u8 *)&tornado->ExtraWord28 = 0; /* only the low byte is written */
        state->CurAction = 0;
        tornado->MoveTimer = 1;
    } else if (call_owMapObject_weatherTornado_isCaught_80A91D4(tornado)) {
        /* Not caught: restore its previously saved wandering state */
        call_owMapObject_weatherTornado_restoreState_80A9268(tornado, save);
    } else {
        /* Already caught: enter the caught state and free the object */
        state->CurState = TORNADO_STATE_CAUGHT;
        *leftover = free_weather_tornado_map_object(tornado);
        return;
    }

    /* Dormant / not-caught paths: load parameters, mark active, begin movement */
    call_owMapObject_weatherTornado_loadParams_80A908C(tornado);
    state->CurState = TORNADO_STATE_ACTIVE_owMapObject_weatherTornado_init_80A8E9C;
    call_owMapObject_weatherTornado_active_80A8F08(tornado, (u8 *)save);
}

/* owMapObject_weatherTornado_init_80A8E9C(r5 = obj, r6 = save block) -> r2, r5 */
Next owMapObject_weatherTornado_init_80A8E9C(void) {
    u32 object = R5;
    owMapObject_weatherTornado_init_impl(G(OverworldMapObject, object), G(TornadoSaveState, R6),
                                         G(ObjectHeader, object), G(OverworldNPCObject, object), &R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_active_80A8F08 ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
SpriteUpdateResult weather_tornado_caught(OverworldMapObject *tornado, u8 *data);
u32 cutscene_isAtOriginalScriptPos(void);
u32 cutscene_checkOriginalCutsceneScriptPos(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
void tornado_move_or_pause(OverworldMapObject *tornado, u8 *weather_table);
void tornado_check_hit_player(OverworldMapObject *object);
void tornado_set_priority(ObjectHeader *obj);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
u32 tornado_save_state(Rec_tornado_save_state_map_obj *map_obj, TornadoSaveBuffer *save_buf);

enum {
    EVENT_BEF_HIGH = 0x0B, /* the player was caught by a tornado */
    EVENT_BEF_LOW = 0xEF,
    TORNADO_STATE_CAUGHT_owMapObject_weatherTornado_active_80A8F08 = 8,
    TORNADO_CHATBOX_OPEN = 0x80
};

/* One frame of a tornado: it moves while no cutscene runs and no chatbox is open. */
void tornado_active_logic(OverworldMapObject *tornado, u8 *data) {
    EventFlagByte caught = story_flag_test_from_immediate(EVENT_BEF_HIGH, EVENT_BEF_LOW);

    if (caught.value & caught.mask) {
        tornado->CurState = TORNADO_STATE_CAUGHT_owMapObject_weatherTornado_active_80A8F08;
        weather_tornado_caught(tornado, data);
    } else if (cutscene_isAtOriginalScriptPos() == 0 && cutscene_checkOriginalCutsceneScriptPos() == 0 &&
               chatbox_mask_eFlags(TORNADO_CHATBOX_OPEN) == 0) {
        tornado_move_or_pause(tornado, data);
        tornado_check_hit_player(tornado);
    }

    tornado_set_priority((ObjectHeader *)tornado);
    sprite_update_frame((ObjectHeader *)tornado);
    tornado_save_state((Rec_tornado_save_state_map_obj *)tornado, (TornadoSaveBuffer *)data);
}

/* owMapObject_weatherTornado_active_80A8F08(r5 = tornado, r6 = weather data) */
Next owMapObject_weatherTornado_active_80A8F08(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    tornado_active_logic(G(OverworldMapObject, R5), G(u8, R6));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_moveOrPause_80A8F48 ── */
void step_tornado_position(OverworldMapObject *obj);
u32 weather_tornado_is_blocked(OverworldMapObject *objectCoord);
void repick_direction(OverworldMapObject *tornado, u8 *weather_table);
void weather_tornado_pick_direction(Rec_weather_tornado_pick_direction_obj *obj, u8 *weather);
u32 tornado_pause_due(Rec_tornado_pause_due_obj *obj);

/* Count down the pause between moves; go back to moving when it runs out. */
static void tornado_pause_countdown(OverworldMapObject *tornado) {
    if (--tornado->PauseTimer == 0) {
        tornado->CurAction = 0; /* phase: moving */
    }
}

/* Advance one frame of the weather tornado: step along, check for obstacles,
 * re-pick a direction when blocked, and manage the short pause between moves.
 * The last argument is not used. */
void tornado_move_or_pause(OverworldMapObject *tornado, u8 *weather_table) {
    u32 phase = tornado->CurAction;

    /* Any non-zero phase is the pause between moves. */
    if (phase != 0) {
        tornado_pause_countdown(tornado);
        return;
    }

    if (--tornado->MoveTimer != 0) {
        /* Still moving: take a step, then test for collision. */
        step_tornado_position(tornado);
        if (!weather_tornado_is_blocked(tornado)) {
            return;
        }

        /* Blocked: restart the move timer and choose a new direction. */
        tornado->MoveTimer = tornado->MoveTimerInit;
        repick_direction(tornado, weather_table);
        return;
    }

    /* Move finished: pick a fresh direction and decide whether to pause. */
    tornado->MoveTimer = tornado->MoveTimerInit;
    weather_tornado_pick_direction((Rec_weather_tornado_pick_direction_obj *)tornado, weather_table);
    if (tornado_pause_due((Rec_tornado_pause_due_obj *)tornado) == 0) {
        return;
    }

    /* Start the pause: enter the next phase, load the countdown and tick it once. */
    tornado->CurAction = phase + 1;
    tornado->PauseTimer = tornado->PauseTimerInit;
    tornado_pause_countdown(tornado);
}

/* owMapObject_weatherTornado_moveOrPause_80A8F48(r5 = tornado, r6 = weather table) */
Next owMapObject_weatherTornado_moveOrPause_80A8F48(void) {
    tornado_move_or_pause(G(OverworldMapObject, R5), G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_caught_80A8FA0 ── */
u32 test_tornado_caught_flag(OverworldMapObject *map_object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void free_weather_tornado_when_anim_ends(ObjectHeader *object);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void tornado_active_logic(OverworldMapObject *obj, u8 *data);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    TORNADO_STATE_ACTIVE = 0x4,
    TORNADO_STATE_CAUGHT_ANIM = 0xC,
    TORNADO_ANIM_CAUGHT = 0x19,
    TORNADO_SOUND_CAUGHT = 0x160,
    TORNADO_EVENT_FLAG = 0xBEF /* EVENT_BEF */
};

/* Weather tornado map object, "caught" state.
 * Once the tornado is caught, switch to its caught animation (no shadow), play the
 * sound and move on to waiting for the animation to end. Otherwise, go back to the
 * active state unless the tornado's event flag is set.
 * The sprite is updated on every path; returns the result of that update. */
SpriteUpdateResult weather_tornado_caught(OverworldMapObject *tornado, u8 *data) {
    ObjectHeader *header = (ObjectHeader *)tornado;

    if (test_tornado_caught_flag(tornado) != 0) {
        set_sprite_animation_sprite_setAnimation(header, TORNADO_ANIM_CAUGHT);
        AnimLoadResult anim = load_sprite_animation_data_sprite_loadAnimationData(header);
        set_sprite_no_shadow(header);
        tornado->CurState = TORNADO_STATE_CAUGHT_ANIM;
        /* the sound parameter is the palette pointer left by the animation load */
        play_sound_effect(TORNADO_SOUND_CAUGHT, anim.sum);
        free_weather_tornado_when_anim_ends(header);
    } else {
        EventFlagByte flag = story_flag_test_from_immediate(TORNADO_EVENT_FLAG >> 8, TORNADO_EVENT_FLAG & 0xFF);
        if ((flag.value & flag.mask) == 0) {
            /* event flag is clear */
            tornado->CurState = TORNADO_STATE_ACTIVE;
            tornado_active_logic(tornado, data);
        }
    }

    return sprite_update_frame(header);
}

/* owMapObject_weatherTornado_caught_80A8FA0(r5 = map object, r6) -> r2 */
Next owMapObject_weatherTornado_caught_80A8FA0(void) {
    R2 = weather_tornado_caught(G(OverworldMapObject, R5), G(u8, R6)).palette_record;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4 ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Frame-parameter bit set on the last frame of an animation. */
#define TORNADO_FRAME_ANIM_END 0x80

/* Free the tornado once its animation ends.
 * The sprite is still updated on the frame in which the object is freed. */
SpriteUpdateResult update_weather_tornado(ObjectHeader *object) {
    u32 frame_parameters = read_sprite_frame_params(object).attr_flags;
    if (frame_parameters & TORNADO_FRAME_ANIM_END) {
        free_overworld_map_object_FreeOverworldMapObject(object);
    }
    return sprite_update_frame(object);
}

/* Entry point for other files, which pass the weather tornado map object as a number. */
void free_weather_tornado_when_anim_ends(ObjectHeader *object) {
    update_weather_tornado(object);
}

/* owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(r5 = overworld map object) -> r2 = palette record */
Next owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(void) {
    R2 = update_weather_tornado(G(ObjectHeader, R5)).palette_record;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_free_80A8FFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 status, mask_or_address, release_value, offset_or_mask;
    bool z, n, c, v;
} call_FreeOverworldMapObject_result_owMapObject_weatherTornado_free_80A8FFC;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_owMapObject_weatherTornado_free_80A8FFC
call_FreeOverworldMapObject_owMapObject_weatherTornado_free_80A8FFC(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_owMapObject_weatherTornado_free_80A8FFC){
        result.value,
        result.mask_or_addr,
        result.flag_word,
        result.offset_or_mask,
        ((u32)result.flags_a + (u32)result.flags_b == 0),
        ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0),
        ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a),
        (((~((u32)result.flags_a ^ (u32)result.flags_b) &
           ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >>
          31) != 0)};
}

/* Free the weather tornado's overworld map object, passing on the value
 * the release routine leaves behind. */
u32 free_weather_tornado_map_object(OverworldMapObject *tornado) {
    return call_FreeOverworldMapObject_owMapObject_weatherTornado_free_80A8FFC(tornado).release_value;
}

/* owMapObject_weatherTornado_free_80A8FFC(r5 = object) -> r2 */
Next owMapObject_weatherTornado_free_80A8FFC(void) {
    R2 = free_weather_tornado_map_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_pickDirection_80A9004 ── */
/* Tornado weather map object: pick a new blowing direction.
 * Draws a random direction (0..7); if it matches the previous direction it is
 * stepped one on (7 wraps to 0). The result is stored in the tornado object and
 * recorded in the weather state's "last direction" entry for this tornado; the
 * object also counts the re-picks. */

enum {
    DIRECTION_COUNT = 8,
    LAST_DIRECTION = DIRECTION_COUNT - 1,
    SLOT_MARKER_ORIGIN = 0x19, /* where the markers start; each marker holds its own position */
    TORNADO_SLOTS = 0x18
};

/* layout as this function uses it: per-tornado entries of the weather state */
typedef struct {
    u8 pad_00[SLOT_MARKER_ORIGIN];
    u8 SlotMarker[TORNADO_SLOTS];
    u8 LastDirection[TORNADO_SLOTS];
} WeatherTornadoState;

DivideResult_reqBBS_81409D0 random_byte_divide(u32 divisor_raw);
/* generated wrapper: reqBBS_81409D0 calls its typed function random_byte_divide directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409D0_owMapObject_weatherTornado_pickDirection_80A9004(u32 a1) {
    return random_byte_divide(a1).remainder;
}

void weather_tornado_pick_direction(Rec_weather_tornado_pick_direction_obj *obj, u8 *weather) {
    WeatherTornadoState *state = (WeatherTornadoState *)weather;
    s32 dir = call_reqBBS_81409D0_owMapObject_weatherTornado_pickDirection_80A9004(DIRECTION_COUNT);
    u32 slot = obj->unk_04;
    u32 prevDir = state->LastDirection[slot];

    state->SlotMarker[slot] = SLOT_MARKER_ORIGIN + slot;

    if (dir == prevDir) {
        /* same direction as last time: move one step on, wrapping to the first */
        if (dir < LAST_DIRECTION) {
            dir++;
        } else {
            dir = 0;
        }
    }

    state->LastDirection[slot] = dir;
    obj->unk_05 = dir;

    obj->unk_28++;
}

Next owMapObject_weatherTornado_pickDirection_80A9004(void) {
    weather_tornado_pick_direction(G(Rec_weather_tornado_pick_direction_obj, R5), G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_step_80A9038 ── */
enum {
    TORNADO_DOWN_LEFT = 0,
    TORNADO_LEFT = 1,
    TORNADO_DOWN_RIGHT = 2,
    TORNADO_UP = 3,
    TORNADO_UP_LEFT = 4,
    TORNADO_RIGHT = 5,
    TORNADO_UP_RIGHT = 6,
    TORNADO_DOWN = 7
};

/* Move the tornado one tick along its current direction. */
void step_tornado_position(OverworldMapObject *obj) {
    u32 step = obj->ExtraWord2c;
    u8 direction = obj->Param2;
    u32 x = obj->X;
    u32 y = obj->Y;

    switch (direction) {
    case TORNADO_DOWN_LEFT:
        x += step;
        y -= step;
        break;
    case TORNADO_LEFT:
        x += step;
        break;
    case TORNADO_UP:
        y += step;
        break;
    case TORNADO_UP_LEFT:
        x -= step;
        y += step;
        break;
    case TORNADO_RIGHT:
        x -= step;
        break;
    case TORNADO_DOWN:
        y -= step;
        break;
    default: {
        /* The other two diagonals use a separate step size. */
        u32 diagonalStep = obj->ExtraWord30;
        if (direction == TORNADO_DOWN_RIGHT) {
            x += diagonalStep;
            y += diagonalStep;
        } else {
            x -= diagonalStep;
            y -= diagonalStep;
        }
        break;
    }
    }

    obj->X = x;
    obj->Y = y;
}

Next owMapObject_weatherTornado_step_80A9038(void) {
    step_tornado_position(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_loadParams_80A908C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_load_tornado_params_params *weather_tornado_get_params(OverworldMapObject *object);
/* generated wrapper: owMapObject_weatherTornado_getParams_80A916C calls its typed function weather_tornado_get_params directly (C values, no guest registers) */
static inline Rec_load_tornado_params_params *
call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadParams_80A908C(
    OverworldMapObject *object) {
    return weather_tornado_get_params(object);
}

/* Load the current weather-tornado parameters into an overworld map object.
 *
 * r5 = object to fill in, r10 = weather state (passed through to getParams).
 * Copies from the weather param block into the object:
 *   +0x2C: countdown timer (word)
 *   +0x30: half of that timer (word)
 *   +0x26: param byte 4 (sprite/anim id)
 *   +0x27: param byte 6
 *   +0x07: param byte 0xC
 */
void load_tornado_params(OverworldMapObject *obj) {
    Rec_load_tornado_params_params *params =
        call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadParams_80A908C(obj);

    u32 timer = params->unk_00;
    obj->ExtraWord2c = timer;
    obj->ExtraWord30 = timer >> 1;

    obj->MoveTimerInit = params->unk_04;
    obj->PauseTimerInit = params->unk_06;
    obj->Param4 = params->unk_0C;
}

Next owMapObject_weatherTornado_loadParams_80A908C(void) {
    load_tornado_params(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_loadHome_80A90B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_load_tornado_params_params *weather_tornado_get_params(OverworldMapObject *object);
/* generated wrapper: owMapObject_weatherTornado_getParams_80A916C calls its typed function weather_tornado_get_params directly (C values, no guest registers) */
static inline Rec_load_tornado_params_params *
call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadHome_80A90B0(
    OverworldMapObject *object) {
    return weather_tornado_get_params(object);
}

enum {
    TORNADO_HOME_Z = 0x40 /* Z coordinate a weather tornado starts at, in whole units */
};

/* Load the tornado's home position: fetch the weather-tornado params for the map
 * object, copy its home X/Y coordinates into the object as 16.16 fixed point,
 * and set its starting Z (also 16.16). */
void load_tornado_home(OverworldMapObject *obj) {
    Rec_load_tornado_params_params *params =
        call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadHome_80A90B0(obj);

    obj->X = params->unk_08 << 16; /* home X */
    obj->Y = params->unk_0A << 16; /* home Y */
    obj->Z = TORNADO_HOME_Z << 16;
}

Next owMapObject_weatherTornado_loadHome_80A90B0(void) {
    load_tornado_home(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_isBlocked_80A90CC ── */
enum {
    /* Trigger id the coordinate table returns where a tornado is standing. */
    TORNADO_TRIGGER_ID = 0xC0
};

CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords);

/* Weather tornado map-object blocking check.
 * Asks the coordinate-trigger table about the tile at the object's coordinates;
 * the trigger there is TORNADO_TRIGGER_ID when a tornado is standing on it,
 * which means the object's move is blocked.
 * Returns 1 (blocked) or 0 (free). */
u32 weather_tornado_is_blocked(OverworldMapObject *objectCoord) {
    CoordinateTrigger trigger = find_coordinate_trigger((Rec_check_player_interaction_coords *)&objectCoord->Coords);
    return trigger.id == TORNADO_TRIGGER_ID;
}

/* inputs: the tornado map object
 * outputs: 0/1 result, nz from that value
 * The trigger lookup can disturb registers this function preserves, so they are put back. */
Next owMapObject_weatherTornado_isBlocked_80A90CC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    u32 blocked = weather_tornado_is_blocked(G(OverworldMapObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    R0 = blocked;
    SET_FLAGS_NZ(blocked);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_repickDirection_80A90E4 ── */
DivideResult_reqBBS_81409D0 random_byte_divide(u32 divisor_raw);
void step_tornado_position(OverworldMapObject *obj);
u32 weather_tornado_is_blocked(OverworldMapObject *objectCoord);

enum { TORNADO_DIRECTION_COUNT = 8, WEATHER_SLOT_COUNT = 24, HISTORY_OFFSET_IN_TABLE = 0x19 };

/* Direction history of each weather slot, layout as this function uses it. */
typedef struct {
    u8 pad_00[HISTORY_OFFSET_IN_TABLE];
    u8 OlderDirection[WEATHER_SLOT_COUNT];
    u8 LastDirection[WEATHER_SLOT_COUNT];
} WeatherDirectionHistory;

/* Pick a new movement direction for a weather tornado: roll randomly, step,
 * retry until the target tile is walkable, then update the per-weather
 * direction history and bump the spawn counter. */
void repick_direction(OverworldMapObject *tornado, u8 *weather_table) {
    for (;;) {
        u32 new_direction = random_byte_divide(TORNADO_DIRECTION_COUNT).remainder;

        /* Param2 is the current direction, Param3 the previous one */
        u8 current_direction = tornado->Param2;
        tornado->Param3 = current_direction;
        if (new_direction == current_direction) {
            continue;
        }

        /* Commit the new direction and back up the position */
        tornado->Param2 = new_direction;
        tornado->TargetX = tornado->X;
        tornado->TargetY = tornado->Y;

        step_tornado_position(tornado);

        if (!weather_tornado_is_blocked(tornado)) {
            break;
        }

        /* Blocked: restore the position and direction, then roll again */
        tornado->X = tornado->TargetX;
        tornado->Y = tornado->TargetY;
        tornado->Param2 = tornado->Param3;
    }

    /* Shift the direction history of this tornado's weather slot (Param1) */
    WeatherDirectionHistory *history = (WeatherDirectionHistory *)weather_table;
    u8 weather = tornado->Param1;
    history->OlderDirection[weather] = history->LastDirection[weather];
    history->LastDirection[weather] = tornado->Param3;

    /* The spawn counter is the low byte of the extra word */
    u8 *spawn_count = (u8 *)&tornado->ExtraWord28;
    ++*spawn_count;
}

/* owMapObject_weatherTornado_repickDirection(r5 = tornado, r6 = weather table) */
Next owMapObject_weatherTornado_repickDirection_80A90E4(void) {
    repick_direction(G(OverworldMapObject, R5), G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_isPauseDue_80A9150 ── */
/* Check whether a tornado map object has finished its pause timer.
 * The object keeps a countdown at +0x28; when it has counted down to the
 * threshold stored at +7, the timer is reset to 0 and the caller is told to
 * pause. Returns 1 when the pause fires, 0 otherwise; flags reflect the result
 * (the original's `tst r0, r0`). */
u32 tornado_pause_due(Rec_tornado_pause_due_obj *obj) {
    u8 timer = obj->unk_28;
    u8 threshold = obj->unk_07;

    if (timer >= threshold) {
        obj->unk_28 = 0; /* reset the countdown */
        return 1;
    }
    return 0;
}

/* owMapObject_weatherTornado_isPauseDue_80A9150(r5 = object) -> r0, nz */
Next owMapObject_weatherTornado_isPauseDue_80A9150(void) {
    R0 = tornado_pause_due(G(Rec_tornado_pause_due_obj, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_getParams_80A916C ── */
/* Weather tornado overworld map object: return the address of the parameter
 * record for the current map. The map table is indexed by map number, except
 * that map group MAP_GROUP_OVERWORLD always uses one fixed entry. Each table
 * entry points to an array of 0x10-byte records; the object's first parameter
 * selects which one. */
Rec_load_tornado_params_params *weather_tornado_get_params(OverworldMapObject *object) {
    enum { OVERWORLD_GROUP_TABLE_ENTRY = 3 };

    GameState *game_state = eToolkit.GameStatePtr;

    u32 map_index;
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD) {
        map_index = OVERWORLD_GROUP_TABLE_ENTRY;
    } else {
        map_index = game_state->MapNumber;
    }

    /* The ROM table holds one pointer to a record array per map. */
    Rec_load_tornado_params_params *const *table = (Rec_load_tornado_params_params *const *)off_80A9194;

    return &table[map_index][object->Param1];
}

/* inputs: r5 = map object, r10 = toolkit; outputs: r0 = parameter record */
Next owMapObject_weatherTornado_getParams_80A916C(void) {
    R0 = (u32)(uintptr_t)weather_tornado_get_params(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_checkHitPlayer_80A91A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_weatherTornado_checkHitPlayer_80A91A4(u32 high,
                                                                                                     u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
} call_ReadOWPlayerObjectCoords_result_owMapObject_weatherTornado_checkHitPlayer_80A91A4;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_owMapObject_weatherTornado_checkHitPlayer_80A91A4
call_ReadOWPlayerObjectCoords_owMapObject_weatherTornado_checkHitPlayer_80A91A4(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_owMapObject_weatherTornado_checkHitPlayer_80A91A4){result.x, result.y};
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline u32 call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherTornado_checkHitPlayer_80A91A4(
    u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
    return overworld_box_check(x, y, box_x, box_y, size).inside;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_owMapObject_weatherTornado_checkHitPlayer_80A91A4(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* Weather-tornado overworld map object: check whether the tornado's hitbox
 * covers the player, and if so raise the "player caught in tornado" event.
 * r5 holds the tornado map object; r10 (the overworld state base) is read
 * directly by the callees and must stay untouched. */

/* Flag bank/index pairs used by movflag EVENT_BE4 / EVENT_BE6. */
#define FLAG_BANK_EVENT_B 0x0Bu
#define FLAG_IDX_BE4      0xE4u /* tornado weather active */
#define FLAG_IDX_BE6      0xE6u /* player hit by tornado  */

/* Half-extent passed to the box test, as written by the original (0x14 << 16). */
#define TORNADO_BOX_HALF_EXTENT 0x140000u

/* Set FLAG_IDX_BE6 when the player's position falls inside the tornado's box
 * (the object's bounds at +0xC/+0x10 with half-extent 0x140000), provided the
 * tornado weather event (BE4) is set. */
void tornado_check_hit_player(OverworldMapObject *object) {
    /* No tornado weather active: nothing to check. */
    if (call_TestEventFlagFromImmediate_owMapObject_weatherTornado_checkHitPlayer_80A91A4(FLAG_BANK_EVENT_B,
                                                                                          FLAG_IDX_BE4)) {
        return;
    }

    call_ReadOWPlayerObjectCoords_result_owMapObject_weatherTornado_checkHitPlayer_80A91A4 player =
        call_ReadOWPlayerObjectCoords_owMapObject_weatherTornado_checkHitPlayer_80A91A4();

    u32 hit = call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherTornado_checkHitPlayer_80A91A4(
        object->X, /* box left/top bound  */
        object->Y, /* box right/bottom bound */
        player.x, player.y, TORNADO_BOX_HALF_EXTENT);

    if (hit == 1) {
        call_SetEventFlagFromImmediate_owMapObject_weatherTornado_checkHitPlayer_80A91A4(FLAG_BANK_EVENT_B,
                                                                                         FLAG_IDX_BE6);
    }
}

/* inputs: r5 r10 lr; outputs: none (flags clobbered); r4 ends as it started (the
 * original pushes and pops it; it passes the box half-extent in r4) */
Next owMapObject_weatherTornado_checkHitPlayer_80A91A4(void) {
    u32 saved_r4 = R4; /* register form: original's push {r4,lr} */
    tornado_check_hit_player(G(OverworldMapObject, R5));
    R4 = saved_r4; /* register form: original's pop {r4,pc} */
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_isCaught_80A91D4 ── */
EventFlagByte story_flag_test(u32 flag);

/* Test whether this weather tornado has already been caught, by checking its
 * event flag. Returns the flag's bit within its byte: non-zero when the flag
 * is set. */
u32 test_tornado_caught_flag(OverworldMapObject *map_object) {
    u32 tornado_index = map_object->Param1;        /* which tornado this is (0-2) */
    u32 caught_flag = byte_80A91EC[tornado_index]; /* u16 flag table */
    EventFlagByte flag_byte = story_flag_test(caught_flag);

    return flag_byte.value & flag_byte.mask;
}

/* owMapObject_weatherTornado_isCaught_80A91D4(r5 = map object) -> nz */
Next owMapObject_weatherTornado_isCaught_80A91D4(void) {
    u32 caught_bit = test_tornado_caught_flag(G(OverworldMapObject, R5));
    SET_FLAGS_NZ(caught_bit);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_setPriority_80A91F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_weatherTornado_setPriority_80A91F4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);

/* EVENT_BE6 (bank 11, flag 0xE6) marks the tornado as a foreground overlay. */
enum {
    TORNADO_EVENT_BANK = 0xB,
    TORNADO_EVENT_FLAG_owMapObject_weatherTornado_setPriority_80A91F4 = 0xE6,
    TORNADO_OVERLAY_PRIORITY = 1
};

/* Weather "tornado" overworld map object: sprite priority update.
 *
 * When the BE6 overlay flag is set, the sprite is forced to the overlay
 * priority (in front of the map). Otherwise the priority comes from the generic
 * layer-effect code, which is given the address of the object's coordinates.
 * The object arrives as a number, so that address is formed from the position
 * of the Coords member in OverworldMapObject. */
void tornado_set_priority(ObjectHeader *obj) {
    if (call_TestEventFlagFromImmediate_owMapObject_weatherTornado_setPriority_80A91F4(
            TORNADO_EVENT_BANK, TORNADO_EVENT_FLAG_owMapObject_weatherTornado_setPriority_80A91F4)) {
        /* Flag clear: the tornado is not overlaying, so let the layer effect decide. */
        LayerPoint *coords = (LayerPoint *)&((OverworldMapObject *)obj)->Coords;
        u32 priority = apply_layer_effect_to_ow_object(coords);
        set_sprite_priority_sprite_setPriority_8002E14(priority, obj);
    } else {
        /* Flag set: the tornado overlays the map, so force the overlay priority. */
        set_sprite_priority_sprite_setPriority_8002E14(TORNADO_OVERLAY_PRIORITY, obj);
    }
}

/* owMapObject_weatherTornado_setPriority_80A91F4(object = R5)
 * -> the object's sprite priority is updated */
Next owMapObject_weatherTornado_setPriority_80A91F4(void) {
    tornado_set_priority(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_saveState_80A9218 ── */
enum {
    TORNADO_SLOT_COUNT = 3, /* entries in each per-slot array */
    COORD_WHOLE_SHIFT = 16  /* whole part of a 16.16 coordinate */
};

/* Weather tornado part of the save buffer, one entry per slot in each array;
 * layout as this function uses it. */
typedef struct {
    u8 pad_00[0x28];
    u8 unk_28[TORNADO_SLOT_COUNT];
    u8 pad_2B[0x6];
    u8 unk_31[TORNADO_SLOT_COUNT];
    u8 pad_34[0x3];
    u8 unk_37[TORNADO_SLOT_COUNT];
    u8 unk_3A[TORNADO_SLOT_COUNT];
    u8 unk_3D[TORNADO_SLOT_COUNT];
    u16 x[TORNADO_SLOT_COUNT];
    u16 y[TORNADO_SLOT_COUNT];
} TornadoSaveSlots;

/* Copy weather tornado map object state fields into the save buffer,
 * indexed by the object's slot number. Returns the halfword stride (slot * 2). */
u32 tornado_save_state(Rec_tornado_save_state_map_obj *map_obj, TornadoSaveBuffer *save_buf) {
    TornadoSaveSlots *saved = (TornadoSaveSlots *)save_buf;
    u32 slot = map_obj->unk_04; /* slot index within the save buffer */

    /* Five byte-sized state fields */
    saved->unk_28[slot] = map_obj->unk_09;
    saved->unk_31[slot] = map_obj->unk_05;
    saved->unk_37[slot] = map_obj->unk_24;
    saved->unk_3A[slot] = map_obj->unk_25;
    saved->unk_3D[slot] = map_obj->unk_28;

    /* Position: only the whole part of each coordinate is kept */
    saved->x[slot] = map_obj->unk_0C >> COORD_WHOLE_SHIFT;
    saved->y[slot] = map_obj->unk_10 >> COORD_WHOLE_SHIFT;

    return slot << 1;
}

/* owMapObject_weatherTornado_saveState(r5 = map obj, r6 = save buf) -> r2 */
Next owMapObject_weatherTornado_saveState_80A9218(void) {
    R2 = tornado_save_state(G(Rec_tornado_save_state_map_obj, R5), G(TornadoSaveBuffer, R6));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_restoreState_80A9268 ── */

/* Reload a weather tornado's state and position from its saved slot. */
void restore_tornado_state(TornadoMapObject *object, TornadoSaveState *save) {
    /* Other files call this with both addresses as numbers, so the parameter types
     * stay u32 and the conversion to struct pointers has to happen here. */
    TornadoMapObject *tornado = object;
    TornadoSaveState *saved = save;
    u32 slot = tornado->Slot;

    tornado->CurAction = saved->CurAction[slot];
    tornado->Param2 = saved->Param2[slot];
    tornado->MoveTimer = saved->MoveTimer[slot];
    tornado->PauseTimer = saved->PauseTimer[slot];
    tornado->unk_28 = saved->unk_3D[slot];

    /* Positions are saved as whole units; widen them back to 16.16. */
    tornado->X = saved->X[slot] << 16;
    tornado->Y = saved->Y[slot] << 16;
}

/* owMapObject_weatherTornado_restoreState_80A9268(r5 = map object, r6 = saved state) */
Next owMapObject_weatherTornado_restoreState_80A9268(void) {
    restore_tornado_state(G(TornadoMapObject, R5), G(TornadoSaveState, R6));
    RETURN_TO_CALLER();
}

/* ── battle_weatherCompDispatch_80A92B8 ── */
/* Weather-comparison state machine dispatcher (0x080A92B8).
 *
 * The object's current state selects one of four handlers (the table
 * off_80A92CC). The handlers that need it work with the shared state block
 * eWeatherCompState. */

/* Byte offsets into the handler table, as stored in the object's state. */
enum {
    STATE_INIT_SPRITE = 0,
    STATE_UPDATE_BY_STORY = 4,
    STATE_WHITE_FADE = 8,
    STATE_FREE_OBJECT_battle_weatherCompDispatch_80A92B8 = 12
};

void init_beast_out_sprite(OverworldMapObject *sprite, Rec_init_beast_out_sprite_owner *owner);
BossUpdateResult update_boss_by_story_flags(OverworldMapObject *obj, u32 saved_first, u32 saved_third,
                                            u32 saved_fourth);
SpriteUpdateResult refresh_layer_and_sprite(ObjectHeader *sprite);
call_FreeOverworldMapObject_result_sub_80A93D0 free_overworld_map_object_via(OverworldMapObject *mapObject);

/* Run the handler for the object's state. The story-flag update also takes two
 * of the caller's values, which it keeps across the update. */
static void dispatch_weather_comp_state(OverworldMapObject *object, u32 first_kept, u32 fourth_kept) {
    switch (object->CurState) {
    case STATE_INIT_SPRITE:
        init_beast_out_sprite(object, (Rec_init_beast_out_sprite_owner *)eWeatherCompState);
        break;
    case STATE_UPDATE_BY_STORY:
        update_boss_by_story_flags(object, first_kept, A_eWeatherCompState, fourth_kept);
        break;
    case STATE_WHITE_FADE:
        refresh_layer_and_sprite((ObjectHeader *)object);
        break;
    case STATE_FREE_OBJECT_battle_weatherCompDispatch_80A92B8:
        free_overworld_map_object_via(object);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* battle_weatherCompDispatch_80A92B8(r5 = object) -> r4 r5 r6 r10 r11 */
Next battle_weatherCompDispatch_80A92B8(void) {
    u32 first_kept = R4;
    u32 object = R5;
    dispatch_weather_comp_state(G(OverworldMapObject, object), first_kept, R7);
    R4 = first_kept;
    R5 = object;
    R6 = A_eWeatherCompState;
    RETURN_TO_CALLER();
}

/* ── sprite_initBeastSp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);

SavedRegs_sub_80A931C sub_80A931C_body(OverworldMapObject *obj, u32 context, u32 r4, u32 r6, u32 r7);
/* generated wrapper: boss_updateStateByStoryFlags_80A931C calls its typed function sub_80A931C_body directly (C values, no guest registers) */
static inline void call_sub_80A931C(OverworldMapObject *obj) {
    sub_80A931C_body(obj, A_eToolkit, 0, 0, 0);
}

enum {
    BEAST_OUT_SPRITE_LOAD_FLAGS = 0x80,
    BEAST_OUT_SPRITE_CATEGORY = 0x1C,
    BEAST_OUT_SPRITE_INDEX = 0x6C,
    /* the shared state names belong to battle and NPC objects, this is a map object */
    MAP_OBJECT_STATE_UPDATE_sprite_initBeastSp = 4,
    /* the OAM attribute bits that hold a sprite's priority */
    SPRITE_PRIORITY_BITS = 0xC
};

/* Initialise the Beast Out sprite for its owning object: load the graphics, set up
 * animation, priority and palette, reset the counters and run the first update. */
void init_beast_out_sprite(OverworldMapObject *sprite, Rec_init_beast_out_sprite_owner *owner) {
    ObjectHeader *header = (ObjectHeader *)sprite;

    sprite->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(BEAST_OUT_SPRITE_LOAD_FLAGS, BEAST_OUT_SPRITE_CATEGORY, BEAST_OUT_SPRITE_INDEX,
                                   header);

    /* Animation, animation data and shadow removal all come from the sprite. */
    set_sprite_animation_sprite_setAnimation(header, sprite->Param1);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Priority from the sprite state, palette from the owning object. */
    set_sprite_priority_sprite_setPriority_8002E14(sprite->Param2, (ObjectHeader *)sprite);
    set_sprite_palette(owner->unk_1C, header);

    /* Reset the animation counters and enter the update state. */
    sprite->Param3 = 0;
    sprite->Param4 = 0;
    sprite->Timer = 0;
    sprite->CurState = MAP_OBJECT_STATE_UPDATE_sprite_initBeastSp;

    /* Beast Out specific finish-up. */
    call_sub_80A931C(sprite);
}

/* sprite_initBeastSp(r5 = sprite state, r6 = owning object) */
Next sprite_initBeastSp(void) {
    /* The priority setup leaves its bit mask in r2; the final update may replace it. */
    R2 = SPRITE_PRIORITY_BITS;
    init_beast_out_sprite(G(OverworldMapObject, R5), G(Rec_init_beast_out_sprite_owner, R6));
    RETURN_TO_CALLER();
}

/* ── boss_updateStateByStoryFlags_80A931C ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_80A931C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void refresh_overworld_sprite(ObjectHeader *sprite);
call_FreeOverworldMapObject_result_sub_80A93D0 free_overworld_map_object_via(OverworldMapObject *mapObject);
void reset_sprite_unk2c(ObjectHeader *object_state);
void animate_oscillation(OverworldMapObject *obj);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    STORY_FLAG_GROUP = 0xB,           /* high byte of both story flags */
    STORY_FLAG_BOSS_HIT = 0xE6,       /* EVENT_BE6 */
    STORY_FLAG_BOSS_ALTERNATE = 0xE4, /* EVENT_BE4 */

    /* The boss's own state values; the shared CurState names belong to other objects. */
    BOSS_STATE_HIT = 8,
    BOSS_STATE_ALTERNATE = 0xC,

    BOSS_HIT_SPRITE_PRIORITY = 3
};

/* Per-frame update for the boss actor.
 *
 * Three mutually exclusive cases, chosen by story flags:
 *   - EVENT_BE6 set: the "hit" reaction. Lift the sprite's priority,
 *     enter the hit state, play the hit sound and run the hit sub-step.
 *   - EVENT_BE4 set: enter the alternate state and run that sub-step instead.
 *   - neither: run the two idle sub-steps.
 * The sprite is updated afterwards on every path.
 *
 * The caller's saved values are handed back unchanged, along with the object. */
BossUpdateResult update_boss_by_story_flags(OverworldMapObject *obj, u32 saved_first, u32 saved_third,
                                            u32 saved_fourth) {
    BossUpdateResult result;

    /* The test returns true when the flag is clear. */
    if (!call_TestEventFlagFromImmediate_sub_80A931C(STORY_FLAG_GROUP, STORY_FLAG_BOSS_HIT)) {
        SpritePriorityResult priority =
            set_sprite_priority_sprite_setPriority_8002E14(BOSS_HIT_SPRITE_PRIORITY, (ObjectHeader *)obj);
        obj->CurState = BOSS_STATE_HIT;
        /* The sound parameter is the mask left over from setting the priority. */
        play_sound_effect(SOUND_HIT_6B, priority.priorityMask);
        refresh_overworld_sprite((ObjectHeader *)obj);
    } else if (!call_TestEventFlagFromImmediate_sub_80A931C(STORY_FLAG_GROUP, STORY_FLAG_BOSS_ALTERNATE)) {
        obj->CurState = BOSS_STATE_ALTERNATE;
        free_overworld_map_object_via(obj);
    } else {
        reset_sprite_unk2c((ObjectHeader *)obj);
        animate_oscillation(obj);
    }

    result.sprite = sprite_update_frame((ObjectHeader *)obj);
    result.saved = (SavedRegs_sub_80A931C){saved_first, (uintptr_t)obj, saved_third, saved_fourth};
    return result;
}

SavedRegs_sub_80A931C sub_80A931C_body(OverworldMapObject *obj, u32 context, u32 saved_first, u32 saved_third,
                                       u32 saved_fourth) {
    return update_boss_by_story_flags(obj, saved_first, saved_third, saved_fourth).saved;
}

/* boss_updateStateByStoryFlags_80A931C(r5 = object) -> r2 r4 r5 r6 r10 r11
 * (r2 comes from the sprite update; r4-r7 keep their entry values, as the
 * original's pop does). */
Next boss_updateStateByStoryFlags_80A931C(void) {
    BossUpdateResult result = update_boss_by_story_flags(G(OverworldMapObject, R5), R4, R6, R7);
    R2 = result.sprite.palette_record;
    R4 = result.saved.r4;
    R5 = result.saved.r5;
    R6 = result.saved.r6;
    R7 = result.saved.r7;
    RETURN_TO_CALLER();
}

/* ── ow_sprite_refreshLayerAndPriority_80A9360 ── */
void reset_sprite_unk2c(ObjectHeader *object_state);
u32 advance_grey_fade(OverworldMapObject *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Refresh one overworld map object's sprite: reset its unk2c state, step its
 * grey fade, pick the layer from its coordinates, set the sprite priority to
 * that layer, then update the sprite. Returns what the sprite update leaves. */
SpriteUpdateResult refresh_layer_and_sprite(ObjectHeader *sprite) {
    OverworldMapObject *object = (OverworldMapObject *)sprite;

    reset_sprite_unk2c(sprite);
    advance_grey_fade(object);

    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&object->Coords);

    set_sprite_priority_sprite_setPriority_8002E14(priority, sprite);
    return sprite_update_frame(sprite);
}

void refresh_overworld_sprite(ObjectHeader *sprite) {
    refresh_layer_and_sprite(sprite);
}

Next ow_sprite_refreshLayerAndPriority_80A9360(void) {
    SpriteUpdateResult update = refresh_layer_and_sprite(G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sub_80A937C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_sub_80A937C(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

call_FreeOverworldMapObject_result_sub_80A93D0 free_overworld_map_object_via(OverworldMapObject *mapObject);
/* generated wrapper: freeOverworldMapObject_trampoline_80A93D0 calls its typed function free_overworld_map_object_via directly (C values, no guest registers) */
static inline OverworldMapObject *call_freeOverworldMapObject_trampoline_80A93D0(OverworldMapObject *mapObject) {
    return free_overworld_map_object_via(mapObject).r5;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_80A937C(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* Mr. Weather comp map object fade. Each call applies the current ramp entry as a grey
 * colour shader and advances the counter at +0x24 by one. The ramp index is counter >> 1,
 * so each entry is held for two calls. Past the end of the ramp (0xFF), the object is
 * despawned and EVENT_BE7 is set. Returns the object pointer, which the freed-object
 * trampoline may change. */
#define FADE_STATE_DESPAWN 0x0C
#define FADE_RAMP_END      0xFF
#define EVENT_BE7_GROUP    0x0B
#define EVENT_BE7_INDEX    0xE7

u32 advance_grey_fade(OverworldMapObject *object) {
    u32 ramp_index = object->Timer >> 1;
    u32 level = byte_80A93C0[ramp_index];

    if (level != FADE_RAMP_END) {
        /* Replicate the level into the R, G and B fields of the colour shader. */
        u32 shader = level | (level << 5) | (level << 10);
        call_sprite_setColorShader_sub_80A937C(shader, ((ObjectHeader *)object));
    } else {
        object->CurState = FADE_STATE_DESPAWN;
        object = call_freeOverworldMapObject_trampoline_80A93D0(object);
        call_SetEventFlagFromImmediate_sub_80A937C(EVENT_BE7_GROUP, EVENT_BE7_INDEX);
    }

    object->Timer = object->Timer + 1;
    return (uintptr_t)object;
}

/* sub_80A937C: r5 = fade object -> r5 */
Next sub_80A937C(void) {
    R5 = advance_grey_fade(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── freeOverworldMapObject_trampoline_80A93D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_sub_80A93D0 call_FreeOverworldMapObject_sub_80A93D0(
    OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_sub_80A93D0){
        result.value,
        result.mask_or_addr,
        result.flag_word,
        result.offset_or_mask,
        r5,
        ((u32)result.flags_a + (u32)result.flags_b == 0),
        ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0),
        ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a),
        (((~((u32)result.flags_a ^ (u32)result.flags_b) &
           ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >>
          31) != 0)};
}

/* The original does this with push {lr} / bl / pop {pc}, i.e. a tail call. */

/* Perform the forwarded call and hand back everything FreeOverworldMapObject
 * left in the registers and flags. */
call_FreeOverworldMapObject_result_sub_80A93D0 free_overworld_map_object_via(OverworldMapObject *mapObject) {
    return call_FreeOverworldMapObject_sub_80A93D0(mapObject);
}

Next freeOverworldMapObject_trampoline_80A93D0(void) {
    call_FreeOverworldMapObject_result_sub_80A93D0 res = free_overworld_map_object_via(G(OverworldMapObject, R5));

    R2 = res.r2;
    R3 = res.r3;
    R5 = (u32)(uintptr_t)res.r5;
    /* nz/c/v and lr are already exactly as FreeOverworldMapObject left them,
     * so there is nothing more to set before returning. */
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk2cToE000000_80A93D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sub_80A93D8(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Value written into the sprite record's field 0x2C when an object is reset. */
#define SPRITE_UNK2C_DEFAULT 0x0E000000

/* Reset some sprite field to SPRITE_UNK2C_DEFAULT for the object whose state is passed in.
 * (sprite_setUnk0x2c takes the value in r0 and the object pointer in r5.) */
void reset_sprite_unk2c(ObjectHeader *object_state) {
    call_sprite_setUnk0x2c_sub_80A93D8(SPRITE_UNK2C_DEFAULT, object_state);
}

/* sprite_setUnk2cToE000000_80A93D8(r5 = object state) -> - */
Next sprite_setUnk2cToE000000_80A93D8(void) {
    reset_sprite_unk2c(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_animOscillatePos_80A93E8 ── */
#define ANIM_PHASE_COUNT 0x18
#define ANIM_STEP        (1 << 14)

/* Oscillate a fixed-point position back and forth over 24 steps per phase.
 * Phase byte toggles 0→1→0 each time the counter wraps at 24. */
void animate_oscillation(OverworldMapObject *obj) {
    u32 phase = obj->Param3;
    u32 counter = (u32)obj->Param4 + 1;
    obj->Param4 = counter;

    if (phase == 0) {
        if (counter < ANIM_PHASE_COUNT) {
            obj->Z = obj->Z - ANIM_STEP;
        } else {
            obj->Param3 = 1;
            obj->Param4 = 0;
        }
    } else {
        if (counter < ANIM_PHASE_COUNT) {
            obj->Z = obj->Z + ANIM_STEP;
        } else {
            obj->Param3 = 0;
            obj->Param4 = 0;
        }
    }
}

/* battle_animOscillatePos_80A93E8(r5 = battle object pointer) */
Next battle_animOscillatePos_80A93E8(void) {
    animate_oscillation(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── weatherMapObjectStateDispatch_80A9430 ── */
/* Weather map-object dispatcher.
 *
 * The weather object keeps a small state number that is also the byte offset of
 * its handler in the original's jump table. The init and per-frame step handlers
 * are also given the address of the weather component's state block.
 */

enum {
    STATE_INIT_weatherMapObjectStateDispatch_80A9430 = 0, /* spawn the object */
    STATE_STEP = 4,                                       /* per-frame step */
    STATE_FADE_TO_WHITE = 8,                              /* fade the sprite to white */
    STATE_FREE_weatherMapObjectStateDispatch_80A9430 = 12 /* despawn the object */
};

void init_mrWeather_object(OverworldMapObject *object, Rec_mr_weather_proximity_trigger_menuState *step_arg);
OverworldMapObject *weather_step(OverworldMapObject *map_object,
                                 Rec_mr_weather_proximity_trigger_menuState *object_index);
call_sprite_update_result_object_fadeSpriteToWhiteStep fade_to_white_step(OverworldMapObject *obj);
UnscalableResult free_map_object_owMapObject_freeThunk(OverworldMapObject *object);

/* Run the handler for the weather object's current state. The object is given
 * both as a struct and as the address the step handler expects. Returns the
 * object address, as updated by the step handler. */
static OverworldMapObject *weather_state_dispatch(OverworldMapObject *weatherObject,
                                                  OverworldMapObject *updatedObject) {
    /* the state byte sits where the common object layout keeps CurState */
    u32 state = (weatherObject)->CurState;

    switch (state) {
    case STATE_INIT_weatherMapObjectStateDispatch_80A9430:
        init_mrWeather_object(weatherObject, (Rec_mr_weather_proximity_trigger_menuState *)eWeatherCompState);
        break;
    case STATE_STEP:
        updatedObject = weather_step(updatedObject, (Rec_mr_weather_proximity_trigger_menuState *)eWeatherCompState);
        break;
    case STATE_FADE_TO_WHITE:
        fade_to_white_step(weatherObject);
        break;
    case STATE_FREE_weatherMapObjectStateDispatch_80A9430:
        free_map_object_owMapObject_freeThunk(weatherObject);
        break;
    default:
        break; /* past the jump table: out of domain */
    }
    return updatedObject;
}

/* weatherMapObjectStateDispatch_80A9430(r5 = weather object) */
Next weatherMapObjectStateDispatch_80A9430(void) {
    u32 saved_r4 = R4;
    R5 = (u32)(uintptr_t)weather_state_dispatch(G(OverworldMapObject, R5), G(OverworldMapObject, R5));
    R4 = saved_r4;
    R6 = A_eWeatherCompState;
    RETURN_TO_CALLER();
}

/* ── owMapObject_mrWeatherInit_80A9458 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_owMapObject_mrWeatherInit_80A9458(u32 animationIndex,
                                                                              ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_owMapObject_mrWeatherInit_80A9458(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline void call_sprite_setPriority_8002E14_owMapObject_mrWeatherInit_80A9458(u32 priority,
                                                                                     ObjectHeader *object) {
    set_sprite_priority_sprite_setPriority_8002E14(priority, object);
}

u32 map_table_address(BattleObject *objPtr);
/* generated wrapper: map_getPerMapTableRowPtr_80A9570 calls its typed function map_table_address directly (C values, no guest registers) */
static inline Rec_init_mrWeather_object_row *call_map_getPerMapTableRowPtr_80A9570(BattleObject *objPtr) {
    return G(Rec_init_mrWeather_object_row, map_table_address(objPtr));
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_owMapObject_mrWeatherInit_80A9458(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_owMapObject_mrWeatherInit_80A9458(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

void update_map_object_layer_priority(OverworldMapObject *object);

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_owMapObject_mrWeatherInit_80A9458(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_mrWeatherInit_80A9458(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 is_object_event_flag_set(OverworldMapObject *object);
/* generated wrapper: owMapObject_mrWeatherReadEventFlag_80A9628 calls its typed function is_object_event_flag_set directly (C values, no guest registers) */
static inline bool call_sub_80A9628(OverworldMapObject *object) {
    u32 result = is_object_event_flag_set(object);
    return result == 0;
}

void free_overworld_map_object_owMapObject_freeThunk(OverworldMapObject *object);
/* generated wrapper: owMapObject_freeThunk calls its typed function free_overworld_map_object_owMapObject_freeThunk directly (C values, no guest registers) */
static inline void call_owMapObject_freeThunk_owMapObject_mrWeatherInit_80A9458(OverworldMapObject *object) {
    free_overworld_map_object_owMapObject_freeThunk(object);
}

OverworldMapObject *weather_step(OverworldMapObject *map_object,
                                 Rec_mr_weather_proximity_trigger_menuState *object_index);
/* generated wrapper: object_mrWeatherStep_80A94DC calls its typed function weather_step directly (C values, no guest registers) */
static inline void call_object_mrWeatherStep_80A94DC(OverworldMapObject *map_object,
                                                     Rec_mr_weather_proximity_trigger_menuState *object_index) {
    weather_step(map_object, object_index);
}

enum {
    /* sprite of the Mr. Weather map object */
    MR_WEATHER_SPRITE_LOAD_FLAGS = 0x80,
    MR_WEATHER_SPRITE_CATEGORY = 0x1C,
    MR_WEATHER_SPRITE_INDEX = 0x6B,
    MR_WEATHER_SPRITE_PRIORITY = 2,

    /* story flags, passed to the flag functions as two bytes */
    MR_WEATHER_EVENT_FLAG_HIGH = 0x0B,
    MR_WEATHER_CLEARED_FLAG_LOW = 0xFC,
    MR_WEATHER_FREE_CHECK_FLAG_LOW = 0xFB,

    /* states of this map object (the shared state names belong to other object types) */
    MR_WEATHER_STATE_STEP = 4,
    MR_WEATHER_STATE_FREE = 0x0C
};

/* Sets up a Mr. Weather map object: loads its sprite, copies its per-map
 * table row, clears and checks the event flags, then runs the object's
 * step function (or frees it when the flag condition is met).
 * step_arg_record is passed on to the step. */
void init_mrWeather_object(OverworldMapObject *object, Rec_mr_weather_proximity_trigger_menuState *step_arg_record) {
    ObjectHeader *header = (ObjectHeader *)object;
    Rec_init_mrWeather_object_row *row;
    u32 palette;
    u32 has_shadow;
    bool event_set;

    /* Mark the object as active and visible before its sprite is loaded. */
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    /* Load the sprite and set up its animation, shadow and priority. */
    load_object_sprite_sprite_load(MR_WEATHER_SPRITE_LOAD_FLAGS, MR_WEATHER_SPRITE_CATEGORY, MR_WEATHER_SPRITE_INDEX,
                                   header);
    call_sprite_setAnimation_owMapObject_mrWeatherInit_80A9458(0, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    call_sprite_noShadow_owMapObject_mrWeatherInit_80A9458(header);
    call_sprite_setPriority_8002E14_owMapObject_mrWeatherInit_80A9458(MR_WEATHER_SPRITE_PRIORITY, header);

    /* Copy this object's row from the per-map table. The 16-bit fields
     * are stored in the top half of each 32-bit word. */
    row = call_map_getPerMapTableRowPtr_80A9570((BattleObject *)object);
    object->X = row->unk_00 << 16;
    object->Y = row->unk_02 << 16;
    object->Z = row->unk_04 << 16;
    palette = row->unk_07;
    object->Param1 = palette;
    call_sprite_setPalette_owMapObject_mrWeatherInit_80A9458(palette, header);

    /* A nonzero shadow flag adds a shadow and updates the layer priority. */
    has_shadow = row->unk_06;
    object->Param4 = has_shadow;
    if (has_shadow != 0) {
        call_sprite_hasShadow_owMapObject_mrWeatherInit_80A9458(header);
        update_map_object_layer_priority(object);
    }

    /* Clear event flag BFC and reset the timer. */
    call_ClearEventFlagFromImmediate_owMapObject_mrWeatherInit_80A9458(MR_WEATHER_EVENT_FLAG_HIGH,
                                                                       MR_WEATHER_CLEARED_FLAG_LOW);
    object->Timer = 0;

    /* If flag BFB is set and the object's own flag check says so, free the
     * object. Otherwise enter the step state. */
    event_set = !call_TestEventFlagFromImmediate_owMapObject_mrWeatherInit_80A9458(MR_WEATHER_EVENT_FLAG_HIGH,
                                                                                   MR_WEATHER_FREE_CHECK_FLAG_LOW);
    if (event_set && !call_sub_80A9628(object)) {
        object->CurState = MR_WEATHER_STATE_FREE;
        call_owMapObject_freeThunk_owMapObject_mrWeatherInit_80A9458(object);
        return;
    }
    object->CurState = MR_WEATHER_STATE_STEP;
    call_object_mrWeatherStep_80A94DC(object, step_arg_record);
}

/* owMapObject_mrWeatherInit_80A9458 (0x080A9458). Inputs: r5 = object, r6 = step arg.
 * The original's pop restores r4-r6 on return, so they are saved and written back. */
Next owMapObject_mrWeatherInit_80A9458(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    init_mrWeather_object(G(OverworldMapObject, R5), G(Rec_mr_weather_proximity_trigger_menuState, R6));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_mrWeatherStep_80A94DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_object_mrWeatherStep_80A94DC(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void mr_weather_proximity_trigger(OverworldMapObject *obj, Rec_mr_weather_proximity_trigger_menuState *menuState);
void update_map_object_layer_priority(OverworldMapObject *object);

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline void call_sprite_update_object_mrWeatherStep_80A94DC(ObjectHeader *header) {
    sprite_update_frame(header);
}

/* Weather event gate flag: page 11, offset 0xFC (EVENT_BFC) */
#define WEATHER_EVENT_PAGE   0xB
#define WEATHER_EVENT_OFFSET 0xFC

/* Advance the Mr. Weather overworld object:
 * - while the event flag is clear, run the player proximity trigger;
 * - recompute the draw-layer priority from the player's world Z;
 * - update the object's sprite frame.
 * Returns the map object. */
OverworldMapObject *weather_step(OverworldMapObject *map_object,
                                 Rec_mr_weather_proximity_trigger_menuState *object_index) {
    OverworldMapObject *object = map_object;

    bool event_flag_clear =
        call_TestEventFlagFromImmediate_object_mrWeatherStep_80A94DC(WEATHER_EVENT_PAGE, WEATHER_EVENT_OFFSET);

    if (event_flag_clear) {
        mr_weather_proximity_trigger(object, object_index);
    }

    /* Refresh the draw priority from the layer the player stands on */
    update_map_object_layer_priority(object);

    /* Advance the object's sprite frame */
    call_sprite_update_object_mrWeatherStep_80A94DC((ObjectHeader *)map_object);

    return map_object;
}

/* object_mrWeatherStep_80A94DC(map object, object index) -> map object */
Next object_mrWeatherStep_80A94DC(void) {
    u32 saved_r4 = R4;
    R5 = (u32)(uintptr_t)weather_step(G(OverworldMapObject, R5), G(Rec_mr_weather_proximity_trigger_menuState, R6));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_fadeSpriteToWhiteStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_object_fadeSpriteToWhiteStep(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

void free_overworld_map_object_owMapObject_freeThunk(OverworldMapObject *object);
/* generated wrapper: owMapObject_freeThunk calls its typed function free_overworld_map_object_owMapObject_freeThunk directly (C values, no guest registers) */
static inline void call_owMapObject_freeThunk(OverworldMapObject *object) {
    free_overworld_map_object_owMapObject_freeThunk(object);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline call_sprite_update_result_object_fadeSpriteToWhiteStep call_sprite_update_object_fadeSpriteToWhiteStep(
    OverworldMapObject *r5) {
    SpriteUpdateResult result = sprite_update_frame(((ObjectHeader *)r5));
    return (call_sprite_update_result_object_fadeSpriteToWhiteStep){
        result.sub_frame_offset,
        result.palette_row,
        result.palette_record,
        result.last_sub_frame,
        (result.palette_row == 0),
        ((s32)result.palette_row < 0),
        ((u32)result.carry_overflow + (u32)result.carry_overflow < (u32)result.carry_overflow),
        (((~((u32)result.carry_overflow ^ (u32)result.carry_overflow) &
           ((u32)result.carry_overflow ^ ((u32)result.carry_overflow + (u32)result.carry_overflow))) >>
          31) != 0)};
}

/* Per-frame data for the "fade to white" sprite effect. */
#define FADE_TO_WHITE_TABLE       byte_80A9544 /* 16 bytes: Y-shift delta per frame; 0xFF = done */
#define FADE_TO_WHITE_COLOR_TABLE byte_80A9558 /* 16 bytes: intensity (RGB5 replicated) per frame */

#define FADE_COMPLETE_MARKER 0xFF

/* EVENT_BFC = 0x0B, sub-flag = 0xFC (the fade trigger flag for this sprite) */
#define FADE_EVENT_BANK 0x0B
#define FADE_EVENT_FLAG 0xFC

/* Advance one frame of the "fade to white" animation.
 * Each frame shifts the sprite's Y upward and rewrites its color shader toward white.
 * When the fade table returns 0xFF the effect is complete: the triggering event flag is
 * cleared, the map-object thunk is freed, and sprite_update still runs once to reflect
 * the change. sprite_update's r2/r3 become this function's outputs. */
call_sprite_update_result_object_fadeSpriteToWhiteStep fade_to_white_step(OverworldMapObject *obj) {
    u32 step = obj->Timer;
    u32 frame = step >> 1;
    u32 delta = FADE_TO_WHITE_TABLE[frame];

    if (delta == FADE_COMPLETE_MARKER) {
        /* Fade finished – clear the triggering event flag and free the thunk */
        call_ClearEventFlagFromImmediate_object_fadeSpriteToWhiteStep(FADE_EVENT_BANK, FADE_EVENT_FLAG);
        call_owMapObject_freeThunk(obj);
    } else {
        /* Shift Y upward: delta lands in bits [31:16] of the fixed-point Y field */
        obj->Z = obj->Z + (delta << 16);

        /* Build a white/gray RGB5 color (each channel gets the same intensity) */
        u32 intensity = FADE_TO_WHITE_COLOR_TABLE[frame];
        u32 color = intensity | (intensity << 5) | (intensity << 10);
        call_sprite_setColorShader(color, (ObjectHeader *)obj);
    }

    /* Advance the step counter and update the sprite (produces r2/r3 outputs) */
    obj->Timer = obj->Timer + 1;
    return call_sprite_update_object_fadeSpriteToWhiteStep(obj);
}

/* object_fadeSpriteToWhiteStep(r5 = sprite obj, r10 = event bank) -> r2, r3 */
Next object_fadeSpriteToWhiteStep(void) {
    call_sprite_update_result_object_fadeSpriteToWhiteStep res = fade_to_white_step(G(OverworldMapObject, R5));
    R2 = res.r2;
    R3 = res.r3;
    /* R4, R5 are preserved (unchanged) – handled automatically */
    RETURN_TO_CALLER();
}

/* ── owMapObject_freeThunk ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release the overworld map object and hand back what the release reports.
 * The callee takes the object's address as a number. */
UnscalableResult free_map_object_owMapObject_freeThunk(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

/* owMapObject_freeThunk: thunk around FreeOverworldMapObject, for callers
 * that have no use for its results. */
void free_overworld_map_object_owMapObject_freeThunk(OverworldMapObject *object) {
    free_map_object_owMapObject_freeThunk(object);
}

Next owMapObject_freeThunk(void) {
    UnscalableResult res = free_map_object_owMapObject_freeThunk(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── map_getPerMapTableRowPtr_80A9570 ── */
enum { OVERWORLD_TABLE_INDEX = 3, MAP_TABLE_ROW_SIZE_map_getPerMapTableRowPtr_80A9570 = 8 };

/* The overworld uses the fourth table. Other maps use their map number. */
u32 map_table_address(BattleObject *objPtr) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 tableIndex = gameState->MapGroup == MAP_GROUP_OVERWORLD ? OVERWORLD_TABLE_INDEX : gameState->MapNumber;
    u32 tableBase = (uintptr_t)off_80A9598[tableIndex];
    u32 rowIndex = objPtr->Param1;

    return tableBase + rowIndex * MAP_TABLE_ROW_SIZE_map_getPerMapTableRowPtr_80A9570;
}

Next map_getPerMapTableRowPtr_80A9570(void) {
    R0 = map_table_address(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_mrWeatherProximityTrigger_80A95A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} call_ReadOWPlayerObjectCoords_result_object_mrWeatherProximityTrigger_80A95A8;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_object_mrWeatherProximityTrigger_80A95A8
call_ReadOWPlayerObjectCoords_object_mrWeatherProximityTrigger_80A95A8(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_object_mrWeatherProximityTrigger_80A95A8){result.x, result.y,
                                                                                           result.z};
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
typedef struct {
    u32 inside;
    u32 extent;
} call_overworldObject_withinBoxCheck_signed_80011D6_result_object_mrWeatherProximityTrigger_80A95A8;
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline call_overworldObject_withinBoxCheck_signed_80011D6_result_object_mrWeatherProximityTrigger_80A95A8
call_overworldObject_withinBoxCheck_signed_80011D6_object_mrWeatherProximityTrigger_80A95A8(u32 x, u32 y, u32 box_x,
                                                                                            u32 box_y, u32 size) {
    BoxCheckResult result = overworld_box_check(x, y, box_x, box_y, size);
    return (call_overworldObject_withinBoxCheck_signed_80011D6_result_object_mrWeatherProximityTrigger_80A95A8){
        result.inside, result.extent};
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_object_mrWeatherProximityTrigger_80A95A8(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void set_selected_event_flag(OverworldMapObject *work);
/* generated wrapper: setFlagFromMenuSelection_80A9614 calls its typed function set_selected_event_flag directly (C values, no guest registers) */
static inline void call_setFlagFromMenuSelection_80A9614(OverworldMapObject *work) {
    set_selected_event_flag(work);
}

ShadowClearResult clear_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_removeShadow calls its typed function clear_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_removeShadow(ObjectHeader *object) {
    clear_shadow_flags(object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

#define EVENT_BFC_FLAG_HI      0xB
#define EVENT_BFC_FLAG_LO      0xFC
#define SFX_MR_WEATHER_TRIGGER 0x1A4
#define TRIGGER_BOX_SIZE       (0xC << 16)

enum {
    /* state the trigger switches to once fired; the shared names for this value
     * belong to battle objects and NPC chatboxes, not to this map object */
    MR_WEATHER_STATE_TRIGGERED = 8
};

/* Mr. Weather's proximity trigger: when the player is on the same floor
 * (same Z as the object) and inside the trigger box, set event flag BFC,
 * copy the object's value to the menu state, set the object's own event flag,
 * remove its shadow, switch the object to the triggered state and play the
 * sound effect. */
void mr_weather_proximity_trigger(OverworldMapObject *obj, Rec_mr_weather_proximity_trigger_menuState *menuState) {
    call_ReadOWPlayerObjectCoords_result_object_mrWeatherProximityTrigger_80A95A8 player;
    call_overworldObject_withinBoxCheck_signed_80011D6_result_object_mrWeatherProximityTrigger_80A95A8 box;

    player = call_ReadOWPlayerObjectCoords_object_mrWeatherProximityTrigger_80A95A8();
    if (player.z != obj->Z) {
        return;
    }

    box = call_overworldObject_withinBoxCheck_signed_80011D6_object_mrWeatherProximityTrigger_80A95A8(
        obj->X, obj->Y, player.x, player.y, TRIGGER_BOX_SIZE);
    if (box.inside != 1) {
        return;
    }

    call_SetEventFlagFromImmediate_object_mrWeatherProximityTrigger_80A95A8(EVENT_BFC_FLAG_HI, EVENT_BFC_FLAG_LO);
    menuState->unk_04 = obj->Param1;
    call_setFlagFromMenuSelection_80A9614(obj);
    call_sprite_removeShadow((ObjectHeader *)obj);
    obj->CurState = MR_WEATHER_STATE_TRIGGERED;
    play_sound_effect(SFX_MR_WEATHER_TRIGGER, box.extent);
}

/* object_mrWeatherProximityTrigger_80A95A8(r5 = object, r6 = menu state)
 * r4 is preserved (the original pushes and pops it). */
Next object_mrWeatherProximityTrigger_80A95A8(void) {
    u32 savedR4 = R4;
    mr_weather_proximity_trigger(G(OverworldMapObject, R5), G(Rec_mr_weather_proximity_trigger_menuState, R6));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── owMapObject_updateLayerPriorityForPlayerZ_80A95EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);

enum {
    PLAYER_GROUND_Z_SPRITE_PRIORITY = 3, /* object's sprite priority while the player's Z is 0 */
};

/* Update an overworld map object's sprite priority from the player's current
 * Z position. */
void update_map_object_layer_priority(OverworldMapObject *object) {
    /* Objects whose parameter byte is clear are skipped entirely. */
    if (object->Param4 == 0) {
        return;
    }

    if (read_ow_player_coords().z == 0) {
        set_sprite_priority_sprite_setPriority_8002E14(PLAYER_GROUND_Z_SPRITE_PRIORITY, (ObjectHeader *)object);
        return;
    }

    /* Otherwise the layer at the object's coordinates decides its priority. */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&object->X);
    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)object);
}

/* owMapObject_updateLayerPriorityForPlayerZ_80A95EC
 * inputs: r5 (map object), r10; outputs: r5 r6 r10 r11 are left as the callees
 * leave them, so the adapter writes nothing itself. */
Next owMapObject_updateLayerPriorityForPlayerZ_80A95EC(void) {
    update_map_object_layer_priority(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── setFlagFromMenuSelection_80A9614 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_sub_80A9614(u32 flag) {
    story_flag_set(flag);
}

/* Set the story flag for the player's current menu selection. */
void set_selected_event_flag(OverworldMapObject *work) {
    enum { FLAG_ID_SIZE = 2 };
    u32 offset = work->Param1 * FLAG_ID_SIZE;
    u16 flag_id = byte_80A9648[offset / sizeof(*byte_80A9648)];
    call_SetEventFlag_sub_80A9614(flag_id);
}

Next setFlagFromMenuSelection_80A9614(void) {
    set_selected_event_flag(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_mrWeatherReadEventFlag_80A9628 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_80A9628(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* Check the event flag that belongs to this object. The byte at +4 of the
 * object selects one of the flag ids (0x0BF4..0x0BFA) in the table at
 * byte_80A9648. Returns 1 if that flag is set, 0 if it is clear. */
u32 is_object_event_flag_set(OverworldMapObject *object) {
    u32 flag_index = object->Param1;
    u32 flag_id = byte_80A9648[flag_index];

    if (call_TestEventFlag_sub_80A9628(flag_id)) { /* TestEventFlag: Z set when the flag is clear */
        return 0;
    }
    return 1;
}

/* owMapObject_mrWeatherReadEventFlag_80A9628(r5 = object) -> nz (Z clear when the flag is set) */
Next owMapObject_mrWeatherReadEventFlag_80A9628(void) {
    R0 = is_object_event_flag_set(G(OverworldMapObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTickCurrentState_80A9658 ── */
void init_weather_orb(OverworldMapObject *orb);
void weather_orb_step_fade_out_when_due(OverworldMapObject *mapObject, Rec_check_ring_closed_state *context);
u32 update_fade_white(OverworldMapObject *object);
void free_map_object_and_clear_flags(OverworldMapObject *obj);

/* The weather object's state, stored as a byte offset into the handler table. */
enum {
    STATE_SPAWN_INIT = 0x0,
    STATE_FADE_OUT_WHEN_DUE = 0x4,
    STATE_FADE_WHITE = 0x8,
    STATE_FREE_owMapObject_weatherTickCurrentState_80A9658 = 0xC
};

/* Run one frame of the overworld weather object's current state.
 * Returns the object value to carry on with: the white fade supplies its own,
 * every other state keeps the one passed in. */
static u32 update_weather_object(OverworldMapObject *weatherObject, u32 objectAddress) {
    switch (weatherObject->CurState) {
    case STATE_SPAWN_INIT:
        init_weather_orb(weatherObject);
        break;
    case STATE_FADE_OUT_WHEN_DUE:
        weather_orb_step_fade_out_when_due(weatherObject, eWeatherCompState);
        break;
    case STATE_FADE_WHITE:
        return update_fade_white(weatherObject);
    case STATE_FREE_owMapObject_weatherTickCurrentState_80A9658:
        free_map_object_and_clear_flags(weatherObject);
        break;
    default:
        /* outside the handler table: not a valid state */
        break;
    }
    return objectAddress;
}

/* owMapObject_weatherTickCurrentState_80A9658(r5 = weather object) */
Next owMapObject_weatherTickCurrentState_80A9658(void) {
    u32 object = R5;
    u32 keptR4 = R4;
    R6 = A_eWeatherCompState;
    R5 = update_weather_object(G(OverworldMapObject, object), object);
    R4 = keptR4;
    R6 = A_eWeatherCompState;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherOrb_spawnInit_80A9680 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 record_weather_orb_place(OverworldMapObject *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

void weather_orb_step_fade_out_when_due(OverworldMapObject *mapObject, Rec_check_ring_closed_state *context);

enum {
    WEATHER_ORB_FLAGS = 3, /* written to the object's first byte */
    WEATHER_ORB_SPRITE_FLAGS = 0x80,
    WEATHER_ORB_SPRITE_CATEGORY = 0x1C,
    WEATHER_ORB_SPRITE_INDEX = 0x6B,
    WEATHER_ORB_ANIMATION = 8,
    WEATHER_ORB_APPEAR_SOUND = 0x1B3,
    WEATHER_ORB_NEXT_STATE = 4
};

/* Set up a weather orb map object: load its sprite, place it on its layer,
 * play its sound and move on to the next state. */
void init_weather_orb(OverworldMapObject *orb) {
    orb->Flags = WEATHER_ORB_FLAGS;

    load_object_sprite_sprite_load(WEATHER_ORB_SPRITE_FLAGS, WEATHER_ORB_SPRITE_CATEGORY, WEATHER_ORB_SPRITE_INDEX,
                                   (ObjectHeader *)orb);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)orb, WEATHER_ORB_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)orb);
    set_sprite_no_shadow((ObjectHeader *)orb);

    /* the layer effect is chosen from the orb's coordinates; its result is the sprite priority */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&orb->Coords);
    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)orb);

    orb->Timer = 0;
    u32 recorded_place = record_weather_orb_place(orb);

    play_sound_effect(WEATHER_ORB_APPEAR_SOUND, recorded_place);

    orb->CurState = WEATHER_ORB_NEXT_STATE;
    weather_orb_step_fade_out_when_due(orb, eWeatherCompState);
}

/* owMapObject_weatherOrb_spawnInit_80A9680(r5 = weather orb object); the output registers are left by the callees */
Next owMapObject_weatherOrb_spawnInit_80A9680(void) {
    init_weather_orb(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8 ── */
void check_ring_closed(OverworldMapObject *obj, Rec_check_ring_closed_state *state);
u32 weather_orb_is_due_to_fade_out(OverworldMapObject *mapObject,
                                   Rec_weather_orb_is_due_to_fade_out_counterData *counterData);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void fade_white_update(OverworldMapObject *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum { WEATHER_ORB_STATE_FADING = 8, WEATHER_ORB_ANIM_FADE_OUT = 7 };

/* Per-frame step of a weather orb: once it is due, switch it to its fade-out
 * state and animation and start the white fade. The sprite is updated either way.
 * `mapObject` is the orb's map object; `state` is the weather comp state used by
 * the orb's checks. Returns what the sprite update produced. */
static SpriteUpdateResult step_orb_and_update_sprite(OverworldMapObject *mapObject,
                                                     Rec_check_ring_closed_state *state) {
    check_ring_closed(mapObject, state);

    if (weather_orb_is_due_to_fade_out(mapObject, (Rec_weather_orb_is_due_to_fade_out_counterData *)state) != 0) {
        mapObject->CurState = WEATHER_ORB_STATE_FADING;
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)mapObject, WEATHER_ORB_ANIM_FADE_OUT);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)mapObject);
        set_sprite_no_shadow((ObjectHeader *)mapObject);
        fade_white_update(mapObject);
    }

    return sprite_update_frame((ObjectHeader *)mapObject);
}

void weather_orb_step_fade_out_when_due(OverworldMapObject *mapObject, Rec_check_ring_closed_state *context) {
    step_orb_and_update_sprite(mapObject, context);
}

/* owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(r5 = map object, r6 = weather comp state) */
Next owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(void) {
    u32 r4 = R4, r5 = R5, r6 = R6; /* callees may change these; the caller keeps its own */
    R2 = step_orb_and_update_sprite(G(OverworldMapObject, r5), G(Rec_check_ring_closed_state, r6)).palette_record;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    RETURN_TO_CALLER();
}

/* ── object_updateFadeWhite ── */
void fade_white_update(OverworldMapObject *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Advance an object's white fade, then its sprite animation.
 * Returns what the sprite update produced. */
static SpriteUpdateResult fade_white_and_animate(OverworldMapObject *object) {
    fade_white_update(object);
    return sprite_update_frame((ObjectHeader *)object);
}

/* Advance an object's white fade and sprite animation; returns the object. */
u32 update_fade_white(OverworldMapObject *object) {
    fade_white_and_animate(object);
    return (uintptr_t)object;
}

/* object_updateFadeWhite(fading object in R5) -> R2 as the sprite update leaves it, R5 unchanged */
Next object_updateFadeWhite(void) {
    SpriteUpdateResult update = fade_white_and_animate(G(OverworldMapObject, R5));
    R2 = update.palette_record;
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObjectAndClearFlags_80A96FC ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

/* What freeing a map object leaves behind for the caller. */
typedef struct {
    u32 freed_value;  /* third result of freeing the map object */
    u32 flag_address; /* address of the last cleared event flag's byte */
} FreedMapObjectLeftovers;

/* movflag: an event flag number is passed as its high byte and low byte. */
static EventFlagByte clear_event_flag(u32 flag) {
    return story_flag_clear_from_immediate(flag >> 8, flag & 0xFF);
}

/* Free the overworld map object, then clear its related event flags
 * (which also re-enables the PET). */
static FreedMapObjectLeftovers free_and_clear_flags(OverworldMapObject *obj) {
    UnscalableResult freed = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)obj);

    clear_event_flag(EVENT_BE8);
    clear_event_flag(EVENT_PET_DISABLED);
    EventFlagByte last_cleared = clear_event_flag(EVENT_1739);

    return (FreedMapObjectLeftovers){freed.flag_word, last_cleared.address};
}

void free_map_object_and_clear_flags(OverworldMapObject *obj) {
    free_and_clear_flags(obj);
}

Next ow_freeMapObjectAndClearFlags_80A96FC(void) {
    FreedMapObjectLeftovers left = free_and_clear_flags(G(OverworldMapObject, R5));
    R2 = left.freed_value;
    R3 = left.flag_address;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherOrb_isDueToFadeOut_80A971C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_weatherOrb_isDueToFadeOut_80A971C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Event flags are passed to TestEventFlagFromImmediate as (high byte, low byte). */
#define WEATHER_ORB_FLAG_GROUP 0x0B
#define WEATHER_ORB_FLAG_BE5   0xE5 /* EVENT_BE5: while clear, the orb is due to fade */
#define WEATHER_ORB_FLAG_BE8   0xE8 /* EVENT_BE8: once set, the orb is due to fade */

/* First value of the byte at counterData+6 that selects an individual orb. */
#define WEATHER_ORB_FIRST_INDEX 0x19

/* Returns 1 if this weather orb map object should fade out, else 0. */
u32 weather_orb_is_due_to_fade_out(OverworldMapObject *mapObject,
                                   Rec_weather_orb_is_due_to_fade_out_counterData *counterData) {
    if (call_TestEventFlagFromImmediate_owMapObject_weatherOrb_isDueToFadeOut_80A971C(WEATHER_ORB_FLAG_GROUP,
                                                                                      WEATHER_ORB_FLAG_BE5)) {
        return 1;
    }
    if (!call_TestEventFlagFromImmediate_owMapObject_weatherOrb_isDueToFadeOut_80A971C(WEATHER_ORB_FLAG_GROUP,
                                                                                       WEATHER_ORB_FLAG_BE8)) {
        return 1;
    }

    /* Otherwise, only the orb whose number matches the current count fades. */
    u32 count = counterData->unk_06;
    if (count < WEATHER_ORB_FIRST_INDEX) {
        return 0;
    }
    return count - WEATHER_ORB_FIRST_INDEX == mapObject->Param1;
}

/* owMapObject_weatherOrb_isDueToFadeOut(r5 = map object, r6 = counter data) -> Z clear if due */
Next owMapObject_weatherOrb_isDueToFadeOut_80A971C(void) {
    u32 isDue = weather_orb_is_due_to_fade_out(G(OverworldMapObject, R5),
                                               G(Rec_weather_orb_is_due_to_fade_out_counterData, R6));
    SET_FLAGS_NZ(isDue);
    RETURN_TO_CALLER();
}

/* ── object_fadeWhiteUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_object_fadeWhiteUpdate(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

void free_map_object_and_clear_flags(OverworldMapObject *obj);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    FADE_TABLE_END = 0xFF, /* terminator of the brightness table */
    FADE_DONE_STATE = 0x0C /* object state entered once the fade has finished */
};

/* One step of an object's fade to white: tint the sprite with a gray color that
 * gets brighter every two frames (byte_80A978C), then advance the timer and
 * update the sprite. At the end of the table the object changes state and is
 * freed instead of being tinted. */
void fade_white_update(OverworldMapObject *object) {
    u32 step = object->Timer >> 1;
    u32 level = byte_80A978C[step];

    if (level != FADE_TABLE_END) {
        /* same intensity in all three BGR555 channels */
        u32 color = level | (level << 5) | (level << 10);
        call_sprite_setColorShader_object_fadeWhiteUpdate(color, (ObjectHeader *)object);
    } else {
        object->CurState = FADE_DONE_STATE;
        free_map_object_and_clear_flags(object);
    }

    object->Timer++;
    sprite_update_frame((ObjectHeader *)object);
}

/* object_fadeWhiteUpdate(r5 = object); r4 and r5 are left unchanged */
Next object_fadeWhiteUpdate(void) {
    fade_white_update(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherOrb_checkRingClosed_80A979C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
} call_ReadOWPlayerObjectCoords_result;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result
call_ReadOWPlayerObjectCoords_owMapObject_weatherOrb_checkRingClosed_80A979C(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result){result.x, result.y};
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
typedef struct {
    u32 inside;
    u32 extent;
} call_overworldObject_withinBoxCheck_signed_80011D6_result;
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline call_overworldObject_withinBoxCheck_signed_80011D6_result
call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherOrb_checkRingClosed_80A979C(u32 x, u32 y,
                                                                                                  u32 box_x, u32 box_y,
                                                                                                  u32 size) {
    BoxCheckResult result = overworld_box_check(x, y, box_x, box_y, size);
    return (call_overworldObject_withinBoxCheck_signed_80011D6_result){result.inside, result.extent};
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_owMapObject_weatherOrb_checkRingClosed_80A979C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    RING_MIN_STEP = 5,         /* no ring can close before this step */
    RING_INDEX_STEP = 0x19,    /* from this step on, the expected ring index is step - 0x19 */
    RING_BOX_RANGE = 0x120000, /* 18.0 in 16.16 fixed point */
    SOUND_RING_CLOSED = 0xD7
};

/* Weather orb map object: when the player is at this ring object while its turn
 * is up, flag the ring as closed (EVENT_BE8) and play a sound.
 * obj is the map object; state holds the progress step at offset 6. */
void check_ring_closed(OverworldMapObject *obj, Rec_check_ring_closed_state *state) {
    u32 step;
    u32 ring_index;
    u32 expected_index;
    u32 obj_x, obj_y;

    if (!call_TestEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(EVENT_BE8 >> 8,
                                                                                        EVENT_BE8 & 0xFF)) {
        return; /* already closed */
    }
    if (state->unk_06 < RING_MIN_STEP) {
        return;
    }

    ring_index = obj->Param1;
    step = state->unk_06;
    expected_index = 0;
    if (step >= RING_INDEX_STEP) {
        expected_index = step - RING_INDEX_STEP;
    }
    if (ring_index != expected_index) {
        return;
    }

    if (call_TestEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(EVENT_BE4 >> 8,
                                                                                       EVENT_BE4 & 0xFF)) {
        return;
    }

    call_ReadOWPlayerObjectCoords_result player =
        call_ReadOWPlayerObjectCoords_owMapObject_weatherOrb_checkRingClosed_80A979C();
    obj_x = obj->X;
    obj_y = obj->Y;
    call_overworldObject_withinBoxCheck_signed_80011D6_result box =
        call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherOrb_checkRingClosed_80A979C(
            obj_x, obj_y, player.x, player.y, RING_BOX_RANGE);
    if (box.inside != 1) {
        return;
    }

    call_SetEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(EVENT_BE8 >> 8, EVENT_BE8 & 0xFF);
    /* the sound routine also takes r2: it is still what the box check left there */
    call_PlaySoundEffect_owMapObject_weatherOrb_checkRingClosed_80A979C(SOUND_RING_CLOSED, box.extent);
}

/* owMapObject_weatherOrb_checkRingClosed_80A979C(r5 = map object, r6 = state) */
Next owMapObject_weatherOrb_checkRingClosed_80A979C(void) {
    u32 saved_r4 = R4; /* the box check takes its range in r4; callers expect r4 kept */
    check_ring_closed(G(OverworldMapObject, R5), G(Rec_check_ring_closed_state, R6));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherOrb_recordPlace_80A97F4 ── */
#define WEATHER_ORB_PLACE_SLOTS   25
#define WEATHER_ORB_PLACE_Y_TABLE 0x3C

/* Record the orb's whole-pixel coordinates in its ring slot.
 * Return the byte offset of the Y entry. */
u32 record_weather_orb_place(OverworldMapObject *object) {
    u32 slot = object->Param1 % WEATHER_ORB_PLACE_SLOTS;
    u32 x_offset = slot * sizeof(s16);
    u32 y_offset = WEATHER_ORB_PLACE_Y_TABLE + x_offset;

    byte_2011B30[x_offset / sizeof(*byte_2011B30)] = object->X >> 16;
    byte_2011B30[y_offset / sizeof(*byte_2011B30)] = object->Y >> 16;

    return y_offset;
}

/* owMapObject_weatherOrb_recordPlace_80A97F4(r5 = map object) -> r2 */
Next owMapObject_weatherOrb_recordPlace_80A97F4(void) {
    R2 = record_weather_orb_place(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}
