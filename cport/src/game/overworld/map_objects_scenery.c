/*
 * overworld/map_objects_scenery.c
 * Map objects of types 0 to 6: event markers, boards and simple scenery.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ho_80A4984 ── */
ObjectEventResult init_map_object_sprite(OverworldMapObject *obj, Rec_apply_entry_palette_entry *cfg,
                                         u32 previous_palette);
ObjectEventResult apply_object_event(OverworldMapObject *obj, Rec_apply_entry_palette_entry *entry,
                                     u32 previous_palette);
UnscalableResult free_overworld_map_object_tail(OverworldMapObject *object);

/* One entry of the OverworldMapObjects data table. */
typedef u8 MapObjectDataRecord[oMapObjectData_Size];

/* Map object states, as byte offsets into the handler table. */
enum { MAP_OBJECT_STATE_INIT = 0, MAP_OBJECT_STATE_EVENT = 4, MAP_OBJECT_STATE_FREE = 8 };

/* Find the object's data by its ID and run the handler for its current state.
 * data_value starts as the data record size and takes what the init or free
 * handler hands back; event_value takes what the event handler hands back.
 * palette is set from the last run_object_event call; it stays as it is when there is none. */
static void dispatch_map_object(OverworldMapObject *map_object, MapObjectDataRecord *object_data_table, u32 *data_value,
                                u32 *event_value, u32 *palette) {
    u32 object_id = map_object->Param1;
    Rec_apply_entry_palette_entry *object_data = (Rec_apply_entry_palette_entry *)object_data_table[object_id];
    u32 state = map_object->CurState;

    *data_value = sizeof(MapObjectDataRecord);
    switch (state) {
    case MAP_OBJECT_STATE_INIT:
        ObjectEventResult event_result_again = init_map_object_sprite(map_object, object_data, *palette);
        *event_value = event_result_again.phase;
        *palette = event_result_again.palette;
        *data_value = event_result_again.phase;
        break;
    case MAP_OBJECT_STATE_EVENT:
        ObjectEventResult event_result = apply_object_event(map_object, object_data, *palette);
        *palette = event_result.palette;
        *event_value = event_result.phase;
        break;
    case MAP_OBJECT_STATE_FREE:
        *data_value = free_overworld_map_object_tail(map_object).flag_word;
        break;
    default: /* past the handler table: not a valid state */
        break;
    }
}

/* ho_80A4984(r5 = map object) -> returns to the caller */
Next ho_80A4984(void) {
    u32 saved_r5 = R5;
    dispatch_map_object(G(OverworldMapObject, R5), G(MapObjectDataRecord, A_OverworldMapObjects), &R2, &R6, &R4);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_initFromParams_80A49B0 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
s32 check_z_coord_modifiers(SourceCoords *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectEventResult apply_object_event(OverworldMapObject *obj, Rec_apply_entry_palette_entry *entry,
                                     u32 previous_palette);

enum {
    MAP_OBJECT_SPRITE_LOAD_FLAGS_battleObject_initFromParams_80A49B0 = 0x80,
    PRIORITY_FROM_POSITION = 0xFF /* config priority: derive it from where the object stands */
};

/* Set up an overworld map object from its config record: load its sprite, set
 * animation, priority, script parameter and palette, put it in the update state
 * and apply the record's event. Returns the event's object phase and palette. */
ObjectEventResult init_map_object_sprite(OverworldMapObject *obj, Rec_apply_entry_palette_entry *cfg,
                                         u32 previous_palette) {
    load_object_sprite_sprite_load(MAP_OBJECT_SPRITE_LOAD_FLAGS_battleObject_initFromParams_80A49B0, cfg->unk_00,
                                   cfg->unk_01, (ObjectHeader *)obj);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, cfg->unk_02);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    u32 priority = cfg->unk_03;
    if (priority == PRIORITY_FROM_POSITION) {
        /* Look up the layer with the height taken from the map's Z modifier,
         * then restore the object's real height. */
        s32 saved_z = obj->Z;
        u32 modified_z = check_z_coord_modifiers((SourceCoords *)&obj->Coords);
        obj->Z = modified_z << 16;
        priority = apply_layer_effect_to_ow_object((LayerPoint *)&obj->Coords);
        obj->Z = saved_z;
    }

    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)obj);
    store_script_param((ObjectHeader *)obj, cfg->unk_04);
    set_sprite_palette(cfg->unk_08, (ObjectHeader *)obj);

    obj->CurState = CUR_STATE_UPDATE;
    obj->Param3 = 0;
    obj->Param4 = 0;

    return apply_object_event(obj, cfg, previous_palette);
}

/* Set up an overworld map object's sprite from its config record; returns the
 * phase the object ends in. */
u32 init_field_sprite(OverworldMapObject *obj, Rec_apply_entry_palette_entry *cfg) {
    return init_map_object_sprite(obj, cfg, 0).phase;
}

/* battleObject_initFromParams_80A49B0(r5 = map object, r7 = config record) -> r4 = palette, r6 = phase */
Next battleObject_initFromParams_80A49B0(void) {
    ObjectEventResult event =
        init_map_object_sprite(G(OverworldMapObject, R5), G(Rec_apply_entry_palette_entry, R7), R4);
    R4 = event.palette;
    R6 = event.phase;
    RETURN_TO_CALLER();
}

/* ── event_80A4A08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_event_80A4A08(u32 flag) {
    story_flag_set(flag);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_event_80A4A08(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag_event_80A4A08(u32 flag) {
    story_flag_clear(flag);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_event_80A4A08(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);
/* generated wrapper: sprite_forceWhitePalette calls its typed function force_white_palette_sprite_forceWhitePalette directly (C values, no guest registers) */
static inline void call_sprite_forceWhitePalette(ObjectHeader *object) {
    force_white_palette_sprite_forceWhitePalette(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_event_80A4A08(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_event_80A4A08(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_event_80A4A08(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    PHASE_PENDING = 1,            /* the record is not applied yet */
    PHASE_APPLIED = 3,            /* the record has been applied */
    ALT_PALETTE_FLAG_HIGH = 0x17, /* event flag 0x171C selects the alternate palette */
    ALT_PALETTE_FLAG_LOW = 0x1C,
    FORCE_WHITE_PALETTE = 0xFF, /* palette value that forces the sprite white first */
};

/* Set both entry flags that are nonzero. */
static void set_entry_flags(Rec_apply_entry_palette_entry *entry) {
    u32 flag_a = entry->unk_0C;
    if (flag_a != 0) {
        call_SetEventFlag_event_80A4A08(flag_a);
    }
    u32 flag_b = entry->unk_0E;
    if (flag_b != 0) {
        call_SetEventFlag_event_80A4A08(flag_b);
    }
}

/* Clear both entry flags that are nonzero. */
static void clear_entry_flags(Rec_apply_entry_palette_entry *entry) {
    u32 flag_a = entry->unk_0C;
    if (flag_a != 0) {
        call_ClearEventFlag_event_80A4A08(flag_a);
    }
    u32 flag_b = entry->unk_0E;
    if (flag_b != 0) {
        call_ClearEventFlag_event_80A4A08(flag_b);
    }
}

/* Pick the palette (event flag 0x171C selects the alternate one), apply it and return it. */
static u32 apply_entry_palette(ObjectHeader *obj, Rec_apply_entry_palette_entry *entry) {
    u32 palette = entry->unk_09;
    if (call_TestEventFlagFromImmediate_event_80A4A08(ALT_PALETTE_FLAG_HIGH, ALT_PALETTE_FLAG_LOW)) { /* flag clear */
        palette = entry->unk_08;
    }
    if (palette == FORCE_WHITE_PALETTE) {
        call_sprite_forceWhitePalette(obj);
    }
    call_sprite_setPalette_event_80A4A08(palette, obj);
    return palette;
}

/* Apply an event record to an overworld map object and update its sprite. */
ObjectEventResult apply_object_event(OverworldMapObject *obj, Rec_apply_entry_palette_entry *entry,
                                     u32 previous_palette) {
    ObjectEventResult result = {PHASE_PENDING, previous_palette};

    obj->Param4 = 0;
    obj->Flags = result.phase;
    set_entry_flags(entry);

    /* A gated entry stays pending until its gate flag is set. */
    u32 gate = entry->unk_0A;
    bool gated_out = (gate != 0) && call_TestEventFlag_event_80A4A08(gate);

    if (!gated_out) {
        result.phase = PHASE_APPLIED;
        obj->Param4 = 1;
        obj->Flags = result.phase;
        clear_entry_flags(entry);
        result.palette = apply_entry_palette((ObjectHeader *)obj, entry);
    }

    /* Switch animation when a request is pending for the active state. */
    if ((obj->Param3 & obj->Param4) != 0) {
        obj->Param3 = obj->Param4;
        call_sprite_setAnimation_event_80A4A08(entry->unk_02, (ObjectHeader *)obj);
        call_sprite_loadAnimationData_event_80A4A08((ObjectHeader *)obj);
    }

    sprite_update_frame((ObjectHeader *)obj);
    return result;
}

/* Apply an event record to an overworld map object. Returns the phase the object ends in
 * (1 = still pending, 3 = applied). */
u32 run_object_event(OverworldMapObject *obj, Rec_apply_entry_palette_entry *entry) {
    return apply_object_event(obj, entry, 0).phase;
}

/* event_80A4A08: r5 = map object, r7 = event record; r4 = palette picked (kept if not applied),
 * r6 = resulting phase. */
Next event_80A4A08(void) {
    ObjectEventResult event = apply_object_event(G(OverworldMapObject, R5), G(Rec_apply_entry_palette_entry, R7), R4);
    R4 = event.palette;
    R6 = event.phase;
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObjectTailcall ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free an overworld map object: a plain hand-off to FreeOverworldMapObject,
 * whose result is passed back to our caller unchanged. */
UnscalableResult free_overworld_map_object_tail(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

/* ow_freeMapObjectTailcall: r5 = map object -> (tail call to FreeOverworldMapObject) */
Next ow_freeMapObjectTailcall(void) {
    UnscalableResult res = free_overworld_map_object_tail(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchState4Handler_80A4A98 ── */
void battle_object_enter_state4_latch_tile_pos(OverworldMapObject *obj);
void tick_spawner(Rec_pick_spawn_position_obj *obj);
UnscalableResult free_overworld_object(OverworldMapObject *objectPtr);

/* CurState is used directly as a byte offset into the three-entry handler table. */
enum { STATE_LATCH_TILE_POS = 0, STATE_TICK_SPAWNER = 4, STATE_FREE_OBJECT = 8 };

/* Run the object's handler for its current state. Only freeing the object yields a value to
 * pass on to the caller; the other handlers leave that output as they set it themselves. */
static void dispatch_battle_state(OverworldMapObject *obj, u32 *pass_value) {
    switch (obj->CurState) {
    case STATE_LATCH_TILE_POS:
        battle_object_enter_state4_latch_tile_pos(obj);
        break;
    case STATE_TICK_SPAWNER:
        tick_spawner((Rec_pick_spawn_position_obj *)obj);
        break;
    case STATE_FREE_OBJECT:
        *pass_value = free_overworld_object(obj).flag_word;
        break;
    default:
        /* outside the handler table */
        break;
    }
}

/* battle_dispatchState4Handler_80A4A98(r5 = battle object ptr) -> r2 (set by the handler), r4-r6 kept */
Next battle_dispatchState4Handler_80A4A98(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6;
    dispatch_battle_state(G(OverworldMapObject, entry_r5), &R2);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectEnterState4LatchTilePos_80A4AB8 ── */
void tick_spawner(Rec_pick_spawn_position_obj *obj);

enum {
    /* OverworldMapObject state set here; CUR_STATE_UPDATE is named for BattleObject.CurState */
    MAP_OBJECT_STATE_UPDATE = 4
};

/* Put the map object in its update state, latch its two parameter bytes into the
 * 32-bit timer and extra word, then run the explosion spawner tick on it. */
void battle_object_enter_state4_latch_tile_pos(OverworldMapObject *obj) {
    obj->CurState = MAP_OBJECT_STATE_UPDATE;
    obj->Timer = obj->Param2;
    obj->ExtraWord28 = obj->Param3;
    tick_spawner((Rec_pick_spawn_position_obj *)obj);
}

Next battle_objectEnterState4LatchTilePos_80A4AB8(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6;
    battle_object_enter_state4_latch_tile_pos(G(OverworldMapObject, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── ow_explosionSpawnerTick_80A4ACC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_sub_80A4ACC(void) {
    return step_positive_rng().value;
}

MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
/* generated wrapper: SpawnOverworldMapObject calls its typed function spawn_overworld_map_object directly (C values, no guest registers) */
static inline u32 call_SpawnOverworldMapObject_sub_80A4ACC(u32 index, u32 x, u32 y, u32 z, u32 objectId) {
    spawn_overworld_map_object(index, x, y, z, objectId, false);
    return y;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80A4ACC(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* ow_explosionSpawnerTick_80A4ACC: periodic spawner for story explosions.
 * Counts down two timers in the spawner object. When the spawn timer runs out it
 * reloads it (from unk_05) and spawns a map object at a randomised position near
 * the spawner's origin (unk_0C/10/14); when the sound timer runs out it reloads
 * that (from unk_06) and plays the hit sound, unless the reload is zero.
 * unk_07 picks the coordinate table (bits 6-7) and the entry in it (bits 0-5). */

enum {
    TABLE_SHIFT = 6,
    ENTRY_MASK = 0x3F,
    BASE_OFFSET_COUNT = 8,
    JITTER_MASK = 0xF,
    JITTER_BIAS = 7,
    X_JITTER_SHIFT = 0,
    Y_JITTER_SHIFT = 8,
    Z_JITTER_SHIFT = 16,
    SPAWN_OBJECT_INDEX = 2,
    SPAWN_OBJECT_ID = 0x140000
};

/* Counts a timer down. Returns true once it has run out (value <= 1, signed);
 * otherwise stores the decremented value and returns false. */
static bool countdown_done(u32 *timer) {
    s32 remaining = *timer;
    if (remaining <= 1) {
        return true;
    }
    *timer = remaining - 1;
    return false;
}

/* Table value plus a random offset in -7..8 (one nibble of the random word),
 * moved into the high half-word. */
static u32 jitter_axis(s32 table_value, u32 random, u32 nibble_shift) {
    s32 offset = ((random >> nibble_shift) & JITTER_MASK) - JITTER_BIAS;
    return (table_value + offset) << 16;
}

/* Spawn position = random jitter around a table entry, plus the coordinates
 * from the selected table, plus the spawner's origin. */
static void pick_spawn_position(Rec_pick_spawn_position_obj *obj, u32 *x, u32 *y, u32 *z) {
    u32 select = obj->unk_07;

    /* Each table entry is {base address, entry size}. */
    const Rec_off_80A4B88 *table = &off_80A4B88[select >> TABLE_SHIFT];
    u32 coords_size = table->unk_04;
    Rec_pick_spawn_position_coords *coords =
        (Rec_pick_spawn_position_coords *)(table->Entries + (select & ENTRY_MASK) * coords_size);

    /* Remainder of a random number picks a row of signed base offsets. */
    s32 slot = (s32)call_GetPositiveSignedRNG_sub_80A4ACC() % BASE_OFFSET_COUNT;
    const Rec_byte_80A4BA4 *offsets = &byte_80A4BA4[slot];
    s32 base_x = offsets->unk_00;
    s32 base_y = offsets->unk_02;
    s32 base_z = offsets->unk_04;

    /* Second random number supplies the three jitter nibbles. */
    u32 jitter = call_GetPositiveSignedRNG_sub_80A4ACC();

    *x = jitter_axis(base_x, jitter, X_JITTER_SHIFT) + coords->unk_00 + obj->unk_0C;
    *y = jitter_axis(base_y, jitter, Y_JITTER_SHIFT) + coords->unk_04 + obj->unk_10;
    *z = jitter_axis(base_z, jitter, Z_JITTER_SHIFT) + coords->unk_08 + obj->unk_14;
}

void tick_spawner(Rec_pick_spawn_position_obj *obj) {
    if (!countdown_done(&obj->unk_24)) {
        return;
    }
    obj->unk_24 = obj->unk_05;

    u32 x, y, z;
    pick_spawn_position(obj, &x, &y, &z);
    u32 sound_param = call_SpawnOverworldMapObject_sub_80A4ACC(SPAWN_OBJECT_INDEX, x, y, z, SPAWN_OBJECT_ID);

    if (!countdown_done(&obj->unk_28)) {
        return;
    }
    u32 sound_reload = obj->unk_06;
    obj->unk_28 = sound_reload;
    if (sound_reload != 0) {
        call_PlaySoundEffect_sub_80A4ACC(SOUND_HIT_BOMB_1, sound_param);
    }
}

/* Entry point. The original pops r4, r5 and r6 back to their entry values on
 * exit, and the callees can change them, so all three are restored here. */
Next ow_explosionSpawnerTick_80A4ACC(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6;
    tick_spawner(G(Rec_pick_spawn_position_obj, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── ow_freeObject ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free the overworld map object at objectPtr and hand back what
 * FreeOverworldMapObject leaves for the caller. */
UnscalableResult free_overworld_object(OverworldMapObject *objectPtr) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)objectPtr);
}

/* ow_freeObject(r5 = object) -> returns to lr */
Next ow_freeObject(void) {
    UnscalableResult res = free_overworld_object(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── menu_stateDispatch_80A4BDC ── */
u32 setup_effect_sprite(OverworldMapObject *obj);
SpriteUpdateResult sprite_tick_with_flag_reset(ObjectHeader *header, OverworldMapObject *object);
u32 free_overworld_map_object_ow_freeOverworldMapObject_80A4C5C(OverworldMapObject *mapObject);

/* The state byte is a byte offset into the handler table. */
enum {
    STATE_SETUP_menu_stateDispatch_80A4BDC = 0,
    STATE_ANIMATE_menu_stateDispatch_80A4BDC = 4,
    STATE_FREE_menu_stateDispatch_80A4BDC = 8,
};

/* Runs the menu object's handler for its current state. Only the setup handler
 * produces a new saved value; the other states hand the entry value back. */
static u32 run_menu_state(BattleObject *menu_object, u32 saved_value) {
    switch (menu_object->CurState) {
    case STATE_SETUP_menu_stateDispatch_80A4BDC:
        saved_value = setup_effect_sprite((OverworldMapObject *)menu_object);
        break;
    case STATE_ANIMATE_menu_stateDispatch_80A4BDC:
        sprite_tick_with_flag_reset((ObjectHeader *)menu_object, (OverworldMapObject *)menu_object);
        break;
    case STATE_FREE_menu_stateDispatch_80A4BDC:
        free_overworld_map_object_ow_freeOverworldMapObject_80A4C5C((OverworldMapObject *)menu_object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return saved_value;
}

/* menu_stateDispatch_80A4BDC: 080A4BDC-080A4BFC THUMB, bn6f asm29.s:325 */
Next menu_stateDispatch_80A4BDC(void) {
    u32 caller_lr = LR; /* the handlers overwrite LR; the original pops it back */
    R6 = run_menu_state(G(BattleObject, R5), R6);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── sprite_setupEffect_80A4BFC ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
s32 check_z_coord_modifiers(SourceCoords *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult sprite_tick_with_flag_reset(ObjectHeader *header, OverworldMapObject *object);

enum {
    EFFECT_SPRITE_LOAD_FLAGS = 0x80,                       /* sprite flags the effect's sprite is loaded with */
    MAP_OBJECT_STATE_UPDATE_sprite_setupEffect_80A4BFC = 4 /* overworld map object state: set up, now updating */
};

/* Sprite setup for a shockwave / effect overworld object: marks the object active and visible,
 * loads its sprite, picks the draw layer at the modified height, sets up priority, animation,
 * shadow and palette, then runs the first animation tick. Returns the object's Z, which the
 * original also leaves behind for its caller. */
u32 setup_effect_sprite(OverworldMapObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(EFFECT_SPRITE_LOAD_FLAGS, obj->Param3, obj->Param4, header);

    /* The layer is chosen with Z temporarily replaced by the modifier's height. */
    u32 saved_z = obj->Z;
    u32 z_mod = check_z_coord_modifiers((SourceCoords *)&obj->Coords);
    obj->Z = z_mod << 16;
    u32 layer = apply_layer_effect_to_ow_object((LayerPoint *)&obj->Coords);
    obj->Z = saved_z;

    set_sprite_priority_sprite_setPriority_8002E14(layer, header);
    set_sprite_animation_sprite_setAnimation(header, obj->Param1);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(obj->Param2, header);

    obj->CurState = MAP_OBJECT_STATE_UPDATE_sprite_setupEffect_80A4BFC;

    sprite_tick_with_flag_reset(header, obj);

    return saved_z;
}

/* sprite_setupEffect_80A4BFC: sprite setup for a shockwave/effect overworld object. r5 holds the
 * object pointer; r6 is left with the object's Z. */
Next sprite_setupEffect_80A4BFC(void) {
    u32 caller_lr = LR;
    R6 = setup_effect_sprite(G(OverworldMapObject, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── sprite_tickWithFlagReset_80A4C46 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum { FRAME_PARAM_RESET_STATE = 0x80, SPRITE_RESET_STATE = 8 };

/* Reset the object's state on flagged frames before advancing its animation. */
SpriteUpdateResult sprite_tick_with_flag_reset(ObjectHeader *header, OverworldMapObject *object) {
    u32 frame_flags = read_sprite_frame_params(header).attr_flags;

    if (frame_flags & FRAME_PARAM_RESET_STATE) {
        object->CurState = SPRITE_RESET_STATE;
    }

    return sprite_update_frame(header);
}

/* sprite_tickWithFlagReset_80A4C46(r5 = object) -> r2 */
Next sprite_tickWithFlagReset_80A4C46(void) {
    SpriteUpdateResult update = sprite_tick_with_flag_reset(G(ObjectHeader, R5), G(OverworldMapObject, R5));
    R2 = update.palette_record;
    RETURN_TO_CALLER();
}

/* ── ow_freeOverworldMapObject_80A4C5C ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release an overworld map object. Returns the third value of the release:
 * the pass-through value (unscaled) or the flag word after the clear (scaled). */
u32 free_overworld_map_object_ow_freeOverworldMapObject_80A4C5C(OverworldMapObject *mapObject) {
    UnscalableResult freed = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)mapObject);
    return freed.flag_word;
}

Next ow_freeOverworldMapObject_80A4C5C(void) {
    R2 = free_overworld_map_object_ow_freeOverworldMapObject_80A4C5C(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_stateDispatchStep_80A51C4 ── */
/* the handlers of off_80A51E0 (typed functions, called directly) */
void update_entry(OverworldMapObject *object, Rec_update_entry_entry_addr *entry);
void sub_80A5268_impl(Rec_sub_80A5268_impl_r7 *entry, OverworldMapObject *npc, u32 sound_param);
SpriteUpdateResult update_sprite_frame(OverworldMapObject *sprite, Rec_update_sprite_frame_record *record);
SpriteUpdateResult beast_roar_cutscene_tick(OverworldMapObject *obj, Rec_beast_roar_cutscene_tick_params *params);
UnscalableResult call_FreeOverworldMapObject_overworld_freeMapObjectWrapper_80A5350(OverworldMapObject *object);
enum {
    /* size of one NPC kind's entry in the table at byte_80A4C64 */
    NPC_KIND_ENTRY_SIZE = 0x10,

    /* Selectors of off_80A51E0 (a byte offset; the ROM words, in order: 0x080a51f9, 0x080a5269, 0x080a52e5, 0x080a5305, 0x080a5351). */
    RUN_MAP_ENTRY_UPDATE_80A51F8 = 0,
    RUN_MAP_ENTRY_ON_UPDATE_80A5268 = 4,
    RUN_NPC_SIGNAL_EVENT_AT_ANIM_END_80A52E4 = 8,
    RUN_OBJECT_BEAST_ROAR_CUTSCENE_TICK = 12,
    RUN_OVERWORLD_FREE_MAP_OBJECT_WRAPPER_80A5350 = 16,
};

/* Runs the current state's update handler for one NPC.
 * npc+4 is the NPC kind, which selects a 16-byte entry in the state table.
 * npc+8 is the current state, used as a byte offset into the handler table. */
static void npc_dispatch_state_step(OverworldMapObject *npc) {
    u32 kind = npc->Param1;
    u32 state = npc->CurState;
    u32 state_entry = A_byte_80A4C64 + NPC_KIND_ENTRY_SIZE * kind;
    switch (state) {
    case RUN_MAP_ENTRY_UPDATE_80A51F8:
        update_entry(npc, (Rec_update_entry_entry_addr *)state_entry);
        break;
    case RUN_MAP_ENTRY_ON_UPDATE_80A5268:
        sub_80A5268_impl((Rec_sub_80A5268_impl_r7 *)state_entry, npc, 0);
        break;
    case RUN_NPC_SIGNAL_EVENT_AT_ANIM_END_80A52E4:
        update_sprite_frame(npc, (Rec_update_sprite_frame_record *)state_entry);
        break;
    case RUN_OBJECT_BEAST_ROAR_CUTSCENE_TICK:
        beast_roar_cutscene_tick(npc, (Rec_beast_roar_cutscene_tick_params *)state_entry);
        break;
    case RUN_OVERWORLD_FREE_MAP_OBJECT_WRAPPER_80A5350:
        call_FreeOverworldMapObject_overworld_freeMapObjectWrapper_80A5350(npc);
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x080a4c64) */
        break;
    }
}

/* Entry point. The original pushes lr on entry and pops it as its return address,
 * so the handler's use of lr does not matter: save the caller's lr and restore it
 * before returning. */
Next npc_stateDispatchStep_80A51C4(void) {
    u32 saved_r5 = R5;
    u32 return_to = LR;
    npc_dispatch_state_step(G(OverworldMapObject, R5));
    LR = return_to;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── mapEntry_update_80A51F8 ── */
EventFlagByte story_flag_test(u32 flag);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
EventFlagByte story_flag_clear(u32 flag);
EventFlagByte story_flag_set(u32 flag);
void sub_80A5268_impl(Rec_sub_80A5268_impl_r7 *entry, OverworldMapObject *npc, u32 sound_param);
UnscalableResult call_FreeOverworldMapObject_overworld_freeMapObjectWrapper_80A5350(OverworldMapObject *object);

enum {
    /* states of this map object (the shared CUR_STATE_UPDATE belongs to battle objects) */
    MAP_ENTRY_STATE_UPDATE = 0x4,
    MAP_ENTRY_STATE_FREE = 0x10,

    MAP_ENTRY_SPRITE_LOAD_FLAGS = 0x80,
};

/* ---------- typed function ---------- */

/* Map-entry show/hide controller. If the entry's trigger flag is set, show the object: load and
 * set up its sprite, clear the entry's two event flags and run the map entry's update.
 * Otherwise set those two flags and free the map object. */
void update_entry(OverworldMapObject *object, Rec_update_entry_entry_addr *entry) {
    EventFlagByte trigger = story_flag_test(entry->unk_00);

    if ((trigger.value & trigger.mask) != 0) {
        ObjectHeader *header = (ObjectHeader *)object;

        object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

        load_object_sprite_sprite_load(MAP_ENTRY_SPRITE_LOAD_FLAGS, entry->unk_06, entry->unk_07, header);
        set_sprite_priority_sprite_setPriority_8002E14(entry->unk_0C, header);
        set_sprite_animation_sprite_setAnimation(header, entry->unk_08);
        AnimLoadResult animation = load_sprite_animation_data_sprite_loadAnimationData(header);
        set_sprite_no_shadow(header);
        u32 script_param = entry->unk_0A;
        store_script_param(header, script_param << 24);
        set_sprite_palette(entry->unk_0B, header);

        story_flag_clear(entry->unk_02);
        story_flag_clear(entry->unk_04);

        object->CurState = MAP_ENTRY_STATE_UPDATE;
        /* the update also receives the animation loader's palette table pointer */
        sub_80A5268_impl((Rec_sub_80A5268_impl_r7 *)entry, object, animation.sum);
    } else {
        story_flag_set(entry->unk_02);
        story_flag_set(entry->unk_04);
        object->CurState = MAP_ENTRY_STATE_FREE;
        call_FreeOverworldMapObject_overworld_freeMapObjectWrapper_80A5350(object);
    }
}

/* ---------- thin adapter ---------- */

Next mapEntry_update_80A51F8(void) {
    u32 saved_r5 = R5;
    update_entry(G(OverworldMapObject, R5), G(Rec_update_entry_entry_addr, R7));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── mapEntry_onUpdate_80A5268 ── */
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_set(u32 flag);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
ScreenFadeBytes read_screen_fade_bytes(void);

enum {
    MAP_ENTRY_SCREEN_FADED = 1 << 2, /* bit of the fade mode */
    MAP_ENTRY_KIND_TIMED = 1,
    MAP_ENTRY_NO_SOUND = 0xFFFF,
    MAP_ENTRY_STATE_ANIMATING = 8,
    MAP_ENTRY_STATE_TIMED = 12,
    MAP_ENTRY_STATE_DONE = 16
};

static void start_entry_animation(OverworldMapObject *npc, u32 animation) {
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)npc, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)npc);
}

/* Once the entry's first event flag is set: play the sound, show the animation of the entry and
 * go to the state that waits for its end. The second flag says that the animation has started. */
static void trigger_map_entry(const Rec_sub_80A5268_impl_r7 *entry, OverworldMapObject *npc, u32 sound_param) {
    if ((read_screen_fade_bytes().fade_mode & MAP_ENTRY_SCREEN_FADED) == 0) {
        if (entry->unk_07 == MAP_ENTRY_KIND_TIMED) {
            start_entry_animation(npc, entry->unk_09);
            story_flag_set(entry->unk_04);
            npc->Timer = 0;
            npc->CurState = MAP_ENTRY_STATE_TIMED;
            return;
        }
        if (entry->unk_0E != MAP_ENTRY_NO_SOUND) {
            play_sound_effect(entry->unk_0E, sound_param);
        }
    }

    story_flag_set(entry->unk_04);
    if (entry->unk_09 == entry->unk_08) { /* the same animation: nothing to wait for */
        story_flag_set(entry->unk_02);
        npc->CurState = MAP_ENTRY_STATE_DONE;
    } else {
        start_entry_animation(npc, entry->unk_09);
        npc->CurState = MAP_ENTRY_STATE_ANIMATING;
    }
}

/* One frame of a map object that waits for an event. sound_param goes on to the sound queue. */
void sub_80A5268_impl(Rec_sub_80A5268_impl_r7 *entry, OverworldMapObject *npc, u32 sound_param) {
    EventFlagByte flag = story_flag_test(entry->unk_00);
    if ((flag.value & flag.mask) == 0) {
        trigger_map_entry(entry, npc, sound_param);
    }
    sprite_update_frame((ObjectHeader *)npc);
}

/* mapEntry_onUpdate_80A5268(r5 = map object, r7 = its entry) */
Next mapEntry_onUpdate_80A5268(void) {
    sub_80A5268_impl(G(Rec_sub_80A5268_impl_r7, R7), G(OverworldMapObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── npc_signalEventAtAnimEnd_80A52E4 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

enum {
    FRAME_FLAG_EVENT = 0x80,           /* bit of the current frame's parameters that signals the event */
    SPRITE_STATE_EVENT_SIGNALED = 0x10 /* stored in the sprite once its event flag has been raised */
};

/* Per-frame sprite update. If the current frame's parameters have FRAME_FLAG_EVENT set, raise the
 * event flag named in the record and mark the sprite as done. Then run the regular sprite update
 * and return its result. */
SpriteUpdateResult update_sprite_frame(OverworldMapObject *sprite, Rec_update_sprite_frame_record *record) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)sprite);

    if (frame.attr_flags & FRAME_FLAG_EVENT) {
        u32 event_id = record->unk_02;
        call_SetEventFlag(event_id);
        sprite->CurState = SPRITE_STATE_EVENT_SIGNALED;
    }

    return sprite_update_frame((ObjectHeader *)sprite);
}

/* npc_signalEventAtAnimEnd_80A52E4: r5 = sprite, r7 = record -> r2 = palette record address */
Next npc_signalEventAtAnimEnd_80A52E4(void) {
    SpriteUpdateResult update = update_sprite_frame(G(OverworldMapObject, R5), G(Rec_update_sprite_frame_record, R7));
    R2 = update.palette_record;
    RETURN_TO_CALLER();
}

/* ── object_beastRoarCutsceneTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_object_beastRoarCutsceneTick(u32 flag) {
    story_flag_set(flag);
}

/* Beast roar cutscene object: each tick, either wait for the animation to finish
 * (then set the event flag and mark the object done) or advance the timer and
 * play the roar sound effects at fixed frames. Always ends by updating the sprite. */

enum {
    ROAR_ANIM_DONE_MASK = 0x80, /* frame parameter bit: animation finished */
    ROAR_STATE_DONE = 0x10,     /* object state written when the roar ends */

    ROAR_START_FRAME = 0x32,
    ROAR_MIDDLE_FRAME = 0x4A,
    ROAR_END_FRAME = 0x5D,

    ROAR_START_SOUND = 0x14C, /* roar starts */
    ROAR_MIDDLE_SOUND = 0xE6, /* roar mid-section */
    ROAR_END_SOUND = 0x99     /* roar ends */
};

SpriteUpdateResult beast_roar_cutscene_tick(OverworldMapObject *obj, Rec_beast_roar_cutscene_tick_params *params) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);

    if (frame.attr_flags & ROAR_ANIM_DONE_MASK) {
        call_SetEventFlag_object_beastRoarCutsceneTick(params->unk_02);
        obj->CurState = ROAR_STATE_DONE;
    } else {
        u32 timer = ++obj->Timer;

        /* the animation index of the current frame goes along as the sound parameter */
        if (timer == ROAR_START_FRAME) {
            play_sound_effect(ROAR_START_SOUND, frame.anim_index);
        } else if (timer == ROAR_MIDDLE_FRAME) {
            play_sound_effect(ROAR_MIDDLE_SOUND, frame.anim_index);
        } else if (timer == ROAR_END_FRAME) {
            play_sound_effect(ROAR_END_SOUND, frame.anim_index);
        }
    }

    return sprite_update_frame((ObjectHeader *)obj);
}

/* object_beastRoarCutsceneTick (0x080A5304): r5 = object, r7 = parameter block */
Next object_beastRoarCutsceneTick(void) {
    SpriteUpdateResult update =
        beast_roar_cutscene_tick(G(OverworldMapObject, R5), G(Rec_beast_roar_cutscene_tick_params, R7));
    R2 = update.palette_record;
    RETURN_TO_CALLER();
}

/* ── overworld_freeMapObjectWrapper_80A5350 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free an overworld map object; hands back what clearing its sprite scale leaves. */
UnscalableResult call_FreeOverworldMapObject_overworld_freeMapObjectWrapper_80A5350(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

Next overworld_freeMapObjectWrapper_80A5350(void) {
    UnscalableResult freed =
        call_FreeOverworldMapObject_overworld_freeMapObjectWrapper_80A5350(G(OverworldMapObject, R5));
    R2 = freed.flag_word;
    R3 = freed.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── dispatchModeHandler_80A5428 ── */
/* Overworld map object states. The state byte is the byte offset of the
 * handler in the original's handler table. */
enum {
    MAP_OBJECT_STATE_SETUP = 0,
    MAP_OBJECT_STATE_UPDATE_dispatchModeHandler_80A5428 = 4,
    MAP_OBJECT_STATE_RELEASE = 8
};

SpriteSetupResult setup_sprite_from_map(OverworldMapObject *object, u32 caller_first_value, u32 caller_second_value);
SpriteUpdateResult sprite_update_tail(ObjectHeader *header);
UnscalableResult release_overworld_map_object(OverworldMapObject *object);

/* Run the handler for the map object's current state: set up its sprite,
 * update the sprite, or release the object. Only the setup handler changes
 * the caller's two values and object address; otherwise they are returned
 * as they came in. */
static SpriteSetupResult dispatch_mode(OverworldMapObject *object, u32 object_address, u32 caller_first_value,
                                       u32 caller_second_value) {
    SpriteSetupResult result = {0, caller_first_value, object_address, caller_second_value};

    /* the state byte sits where battle objects keep CurState */
    switch ((object)->CurState) {
    case MAP_OBJECT_STATE_SETUP:
        result = setup_sprite_from_map(object, caller_first_value, caller_second_value);
        break;
    case MAP_OBJECT_STATE_UPDATE_dispatchModeHandler_80A5428:
        sprite_update_tail((ObjectHeader *)object);
        break;
    case MAP_OBJECT_STATE_RELEASE:
        release_overworld_map_object(object);
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }
    return result;
}

/* dispatchModeHandler_80A5428: dispatch on the state of the overworld map object. */
Next dispatchModeHandler_80A5428(void) {
    SpriteSetupResult res = dispatch_mode(G(OverworldMapObject, R5), R5, R4, R6);
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── sub_80A5448 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapEntryPair lookup_map_entry_pair(BattleObject *object);
typedef struct {
    Rec_setup_sprite_from_map_table *first_entry;
    Rec_setup_sprite_from_map_entry *second_entry;
} call_lookupMapEntryPair_80A54A4_result;
/* generated wrapper: lookupMapEntryPair_80A54A4 calls its typed function lookup_map_entry_pair directly (C values, no guest registers) */
static inline call_lookupMapEntryPair_80A54A4_result call_lookupMapEntryPair_80A54A4(u32 object) {
    MapEntryPair result = lookup_map_entry_pair(G(BattleObject, object));
    return (call_lookupMapEntryPair_80A54A4_result){result.first_entry, result.second_entry};
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_sub_80A5448(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A5448(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sub_80A5448(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A5448(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline void call_sprite_setPriority_8002E14(u32 r0, ObjectHeader *r5) {
    set_sprite_priority_sprite_setPriority_8002E14(r0, r5);
}

typedef struct {
    u32 update_value;
} call_sub_80A5494_result;
SpriteUpdateResult sprite_update_tail(ObjectHeader *header);
/* generated wrapper: sprite_runUpdateTrampoline_80A5494 calls its typed function sprite_update_tail directly (C values, no guest registers) */
static inline call_sub_80A5494_result call_sub_80A5494(ObjectHeader *r5) {
    SpriteUpdateResult result = sprite_update_tail(r5);
    return (call_sub_80A5494_result){result.palette_record};
}

/* Results of sub_80A5448 that the adapter writes back to guest registers. */

/* Sets up a battle object's sprite from its map entry pair.
 * The result holds the value from the final sprite update, the two caller values handed back as they
 * went in, and the object's address as the caller passed it. */
SpriteSetupResult setup_sprite_from_map(OverworldMapObject *object, u32 caller_first_value, u32 caller_second_value) {
    enum { SPRITE_LOAD_FLAGS_sub_80A5448 = 0x80, SPRITE_OAM_PRIORITY = 2, STATE_AFTER_SPRITE_SETUP = 4 };
    Rec_setup_sprite_from_map_table *table; /* map entry table */
    Rec_setup_sprite_from_map_entry *entry; /* map entry pair */
    u32 anim_id;
    call_lookupMapEntryPair_80A54A4_result lookup;
    ObjectHeader *sprite; /* the object as sprite_load hands it back */
    BattleObject *fields; /* same object, for its parameter and state bytes */
    call_sub_80A5494_result last;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    lookup = call_lookupMapEntryPair_80A54A4((uintptr_t)object);
    table = lookup.first_entry;
    entry = lookup.second_entry;

    /* Store the entry's two 16-bit values, shifted to the top half of each word. */
    object->X = entry->unk_00 << 16;
    object->Y = entry->unk_02 << 16;
    object->Z = 0;

    sprite = call_sprite_load_sub_80A5448(SPRITE_LOAD_FLAGS_sub_80A5448, table->unk_00, table->unk_01,
                                          (ObjectHeader *)object);
    fields = (BattleObject *)sprite;

    anim_id = table->unk_02;
    fields->Param2 = anim_id;
    call_sprite_setAnimation_sub_80A5448(anim_id, sprite);

    /* The wrapper hands back the same object, so the pointer stays valid. */
    call_sprite_loadAnimationData_sub_80A5448(sprite);
    call_sprite_noShadow_sub_80A5448(sprite);
    call_sprite_setPriority_8002E14(SPRITE_OAM_PRIORITY, sprite);

    fields->Param2 = table->unk_03;
    fields->CurState = STATE_AFTER_SPRITE_SETUP;

    last = call_sub_80A5494(sprite);

    return (SpriteSetupResult){last.update_value, caller_first_value, (uintptr_t)object, caller_second_value};
}

/* sub_80A5448: r5 = object, returns r2 = result of sprite_runUpdateTrampoline_80A5494. r4 and r6 are passed
 * in and returned unchanged. */
Next sub_80A5448(void) {
    SpriteSetupResult res = setup_sprite_from_map(G(OverworldMapObject, R5), R4, R6);
    R2 = res.r2;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── sprite_runUpdateTrampoline_80A5494 ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* sprite_runUpdateTrampoline_80A5494: 080A5494-080A549C (bn6f asm29.s:856).
 * Advances the object's sprite by one update and hands the sprite update's
 * result back to the caller. */
SpriteUpdateResult sprite_update_tail(ObjectHeader *header) {
    return sprite_update_frame(header);
}

/* inputs: r5, lr; outputs: r2 r4 r5; preserved: r4 r5 */
Next sprite_runUpdateTrampoline_80A5494(void) {
    R2 = sprite_update_tail(G(ObjectHeader, R5)).palette_record;
    RETURN_TO_CALLER();
}

/* ── ow_releaseOverworldMapObject_80A549C ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Releases an overworld map object's slot (a per-mode cleanup step).
 * Returns what FreeOverworldMapObject reports about the release. */
UnscalableResult release_overworld_map_object(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

Next ow_releaseOverworldMapObject_80A549C(void) {
    UnscalableResult res = release_overworld_map_object(G(OverworldMapObject, R5));
    R2 = res.flag_word;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── lookupMapEntryPair_80A54A4 ── */
/* Two results of lookupMapEntryPair_80A54A4: the entries from both tables. */

enum {
    OVERWORLD_TABLE_SLOT = 2, /* map group 0x85 always reads table slot 2 */
    SELECTOR_ENTRY_BYTES = 4  /* bytes per selector entry */
};

/* Looks up one entry in each of the two per-map pointer tables for the current
 * game state, then offsets both by the object's selector byte (scaled by 4).
 * object: the battle object whose selector byte picks the entry. */
MapEntryPair lookup_map_entry_pair(BattleObject *object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 table_slot;
    u32 entry_index_offset;
    MapEntryPair pair;

    /* Map group 0x85 always uses slot 2; otherwise slot is the map number. */
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD) {
        table_slot = OVERWORLD_TABLE_SLOT;
    } else {
        table_slot = game_state->MapNumber;
    }

    /* Selector byte of the object (its Param1 field), scaled to bytes. */
    entry_index_offset = object->Param1 * SELECTOR_ENTRY_BYTES;

    /* The table elements are untyped 32-bit addresses of the per-map entry lists. */
    pair.first_entry = (Rec_setup_sprite_from_map_table *)(off_80A54D8[table_slot] + entry_index_offset);
    pair.second_entry = (Rec_setup_sprite_from_map_entry *)(off_80A54E4[table_slot] + entry_index_offset);
    return pair;
}

/* lookupMapEntryPair_80A54A4: the object -> two table entries */
Next lookupMapEntryPair_80A54A4(void) {
    MapEntryPair pair = lookup_map_entry_pair(G(BattleObject, R5));
    R0 = (u32)(uintptr_t)pair.first_entry;
    R1 = (u32)(uintptr_t)pair.second_entry;
    RETURN_TO_CALLER();
}

/* ── battleObject_panelSnapshotBufferInit_80A54F0 ── */
void ow_obj_spawn_setup(OverworldMapObject *ow_obj, Rec_ow_obj_spawn_setup_cur_r6 *source);
SpriteUpdateResult bbs_object_update(OverworldMapObject *object, Rec_bbs_request_pending_object *bbs);
FreeMapObjectResult free_map_object(OverworldMapObject *object);

/* Selectors of off_80A5504 (a byte offset; the ROM words, in order: 0x080a5515, 0x080a5589, 0x080a55cd). */
enum {
    RUN_OW_MAP_OBJECT_BBS_OBJECT_INIT = 0,
    RUN_OW_MAP_OBJECT_BBS_OBJECT_UPDATE = 4,
    RUN_FREE_MAP_OBJECT = 8,
};

/* Run the handler of the current object state. The selector is a byte offset into the handler table. */
static void panel_snapshot_dispatch(OverworldMapObject *object) {
    switch (object->CurState) {
    case RUN_OW_MAP_OBJECT_BBS_OBJECT_INIT:
        ow_obj_spawn_setup(object, (Rec_ow_obj_spawn_setup_cur_r6 *)&unk_2013960);
        break;
    case RUN_OW_MAP_OBJECT_BBS_OBJECT_UPDATE:
        bbs_object_update(object, (Rec_bbs_request_pending_object *)&unk_2013960);
        break;
    case RUN_FREE_MAP_OBJECT:
        free_map_object(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battleObject_panelSnapshotBufferInit_80A54F0(r5 = the object) */
Next battleObject_panelSnapshotBufferInit_80A54F0(void) {
    u32 saved_r5 = R5;
    panel_snapshot_dispatch(G(OverworldMapObject, R5));
    R6 = A_unk_2013960;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── owMapObject_bbsObjectInit_80A5514 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(LayerPoint *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpriteUpdateResult bbs_object_update(OverworldMapObject *object, Rec_bbs_request_pending_object *bbs);

enum {
    BBS_SPRITE_LOAD_FLAGS = 0x80,
    BBS_SPRITE_CATEGORY = 0x1C,
    BBS_SPRITE_ON_OVERWORLD = 0x4E,
    BBS_SPRITE_ELSEWHERE = 0x0B,
    BBS_STATE_TIMEOUT_FRAMES = 0x12,
    BBS_PARAM_NO_SOUND = 1, /* bit of Param1 */
    BBS_SPAWN_SOUND = 0x17F,
    BBS_SPAWN_SOUND_PARAM = 1,
    BBS_SOURCE_COUNTDOWN_FRAMES = 0x0A,
    BBS_STATE_UPDATE = 4 /* CurState of this map object once set up */
};

/* Set up the BBS overworld object: pick its sprite (a special one for map group
 * MAP_GROUP_OVERWORLD), load graphics and animation, choose its draw layer,
 * remember its position, play the spawn sound unless disabled, then enter the
 * update state and run the first update. */
void ow_obj_spawn_setup(OverworldMapObject *ow_obj, Rec_ow_obj_spawn_setup_cur_r6 *source) {
    ow_obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    u32 sprite_id =
        (eToolkit.GameStatePtr->MapGroup == MAP_GROUP_OVERWORLD) ? BBS_SPRITE_ON_OVERWORLD : BBS_SPRITE_ELSEWHERE;

    load_object_sprite_sprite_load(BBS_SPRITE_LOAD_FLAGS, BBS_SPRITE_CATEGORY, sprite_id, (ObjectHeader *)ow_obj);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)ow_obj, source->unk_05);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)ow_obj);
    set_sprite_no_shadow((ObjectHeader *)ow_obj);

    /* The draw layer depends on where the object stands. */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&ow_obj->X);
    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)ow_obj);

    /* Remember the starting position. */
    ow_obj->Timer = ow_obj->X;
    ow_obj->ExtraWord28 = ow_obj->Y;

    ow_obj->Param2 = 0;
    ow_obj->Param3 = 0;
    ow_obj->ExtraWord2c = BBS_STATE_TIMEOUT_FRAMES;
    ow_obj->Param4 = source->unk_05;

    if ((ow_obj->Param1 & BBS_PARAM_NO_SOUND) == 0) {
        play_sound_effect(BBS_SPAWN_SOUND, BBS_SPAWN_SOUND_PARAM);
        /* A completely unflagged object also starts the source's countdown. */
        if (ow_obj->Param1 == 0) {
            source->unk_0F = BBS_SOURCE_COUNTDOWN_FRAMES;
        }
    }

    ow_obj->CurState = BBS_STATE_UPDATE;

    bbs_object_update(ow_obj, (Rec_bbs_request_pending_object *)source);
}

/* owMapObject_bbsObjectInit_80A5514(r5 = ow_object, r6 = source_object) -> r2 r10 r11 (as the callees leave them) */
Next owMapObject_bbsObjectInit_80A5514(void) {
    u32 ow_object = R5;
    R2 = 1; /* the original holds 1 here going into the update, which may leave it */
    ow_obj_spawn_setup(G(OverworldMapObject, R5), G(Rec_ow_obj_spawn_setup_cur_r6, R6));
    R5 = ow_object;
    RETURN_TO_CALLER();
}

/* ── owMapObject_bbsObjectUpdate_80A5588 ── */
u32 cutscene_isAtOriginalScriptPos(void);
u32 cutscene_checkOriginalCutsceneScriptPos(void);
void update_bobbing_camera_and_play_chime(OverworldMapObject *cam, GameState *bbs);
void check_bbs_req_flag(OverworldNPCObject *saved_obj, OverworldNPCObject *compare_obj);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462(void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

enum {
    CHATBOX_BUSY_MASK = 0x80, /* chat box flag that pauses the BBS object */
    BBS_EVENT_FLAG_GROUP = 4,
    BBS_REQUEST_CHANGED_EVENT_FLAG = 0xEA, /* EVENT_4EA */
    BBS_REQUEST_BLOCK_EVENT_FLAG = 0xEB,   /* EVENT_4EB */
    BBS_STATE_NO_REQUEST_CHECK = 2
};

/* True when the BBS request should be checked this frame: both BBS event flags
 * are clear and the BBS state is not the one that skips the check. */
static bool bbs_request_pending(Rec_bbs_request_pending_object *bbs) {
    /* EVENT_4EA set: the request change is already recorded */
    if (!call_TestEventFlagFromImmediate(BBS_EVENT_FLAG_GROUP, BBS_REQUEST_CHANGED_EVENT_FLAG)) {
        return false;
    }
    /* EVENT_4EB set: the request check is blocked */
    if (!call_TestEventFlagFromImmediate(BBS_EVENT_FLAG_GROUP, BBS_REQUEST_BLOCK_EVENT_FLAG)) {
        return false;
    }
    return bbs->unk_08 != BBS_STATE_NO_REQUEST_CHECK;
}

/* Per-frame update of the overworld BBS map object. Does nothing while a
 * cutscene, the chat box or the player is busy. Otherwise runs the bobbing
 * camera and chime, checks the BBS request if due, and updates the sprite.
 * Returns the sprite update's result; when the update stops early, only the
 * palette record is meaningful and holds what the last cutscene check returned. */
SpriteUpdateResult bbs_object_update(OverworldMapObject *object, Rec_bbs_request_pending_object *bbs) {
    u32 message_script_check = cutscene_isAtOriginalScriptPos();
    if (message_script_check != 0) {
        return (SpriteUpdateResult){0, 0, message_script_check};
    }

    u32 jack_out_script_check = cutscene_checkOriginalCutsceneScriptPos();
    if (jack_out_script_check != 0) {
        return (SpriteUpdateResult){0, 0, jack_out_script_check};
    }
    if (!call_chatbox_mask_eFlags2009F38(CHATBOX_BUSY_MASK)) {
        return (SpriteUpdateResult){0, 0, jack_out_script_check};
    }
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462()) {
        return (SpriteUpdateResult){0, 0, jack_out_script_check};
    }

    update_bobbing_camera_and_play_chime(object, (GameState *)bbs);

    if (bbs_request_pending(bbs)) {
        check_bbs_req_flag((OverworldNPCObject *)object, (OverworldNPCObject *)bbs);
    }

    return sprite_update_frame((ObjectHeader *)object);
}

/* Thin adapter: the object and its BBS state are the inputs and are kept across the call. */
Next owMapObject_bbsObjectUpdate_80A5588(void) {
    u32 object = R5;
    u32 bbs = R6;
    R2 = bbs_object_update(G(OverworldMapObject, object), G(Rec_bbs_request_pending_object, bbs)).palette_record;
    R5 = object;
    R6 = bbs;
    RETURN_TO_CALLER();
}

/* ── freeMapObject_80A55CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 value, mask_or_addr, flag_word, offset_or_mask, object;
    bool z, n, c, v;
} call_FreeOverworldMapObject_result;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result call_FreeOverworldMapObject_sub_80A55CC(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result){
        result.value,
        result.mask_or_addr,
        result.flag_word,
        result.offset_or_mask,
        ((u32)(uintptr_t)r5),
        ((u32)result.flags_a + (u32)result.flags_b == 0),
        ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0),
        ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a),
        (((~((u32)result.flags_a ^ (u32)result.flags_b) &
           ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >>
          31) != 0)};
}

/* Frees an overworld map object through FreeOverworldMapObject and hands back
 * the two values the release leaves for the caller. */

FreeMapObjectResult free_map_object(OverworldMapObject *object) {
    call_FreeOverworldMapObject_result freed = call_FreeOverworldMapObject_sub_80A55CC(object);
    return (FreeMapObjectResult){freed.flag_word, freed.object};
}

Next freeMapObject_80A55CC(void) {
    FreeMapObjectResult res = free_map_object(G(OverworldMapObject, R5));
    R2 = res.r2;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_updateBobbingCameraAndPlayChime_80A55D4 ── */
u32 pick_bbs_msg_for_map_group(void);
ProjectionResult project_object_to_screen_sub_8003694(Rec_project_object_to_screen_sub_8003694_obj_ptr *obj_ptr);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 in_region, sound_param, camera;
    GameState *bbs;
} call_sub_80A5690_result;
struct sub_80A5690_result test_camera_in_map_regions(OverworldMapObject *camera, GameState *param_r6);
/* generated wrapper: ow_testCameraInMapRegions_80A5690 calls its typed function test_camera_in_map_regions directly (C values, no guest registers) */
static inline call_sub_80A5690_result call_sub_80A5690(OverworldMapObject *cam, GameState *bbs) {
    struct sub_80A5690_result result = test_camera_in_map_regions(cam, bbs);
    return (call_sub_80A5690_result){result.inside, result.half_width, ((u32)(uintptr_t)cam), bbs};
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

enum {
    BOB_TIMER_FRAMES = 0x12, /* frames until the next bob cycle */
    BOB_PHASE_FINISHED = 1,  /* idle until the timer restarts the bob */

    BOB_AXIS_PLUS_X = 0,
    BOB_AXIS_PLUS_Y = 1,
    BOB_AXIS_MINUS_X = 2, /* any other axis value moves along -Y */

    BBS_SLOT_CHIME_SUPPRESSED = 2,
    BBS_CHIME_COOLDOWN_FRAMES = 10,

    SFX_BBS_CHIME = 0x17F,
    EVENT_FLAG_4EB_GROUP = 0x4,
    EVENT_FLAG_4EB_INDEX = 0xEB
};

/* Advances the bobbing BBS camera by one frame. */
void update_bobbing_camera_and_play_chime(OverworldMapObject *cam, GameState *bbs) {
    /* Count the bob timer down; when it runs out, reload it and restart the bob phase. */
    if (--cam->ExtraWord2c == 0) {
        cam->ExtraWord2c = BOB_TIMER_FRAMES;
        cam->Param3 = 0;
    }
    if (cam->Param3 == BOB_PHASE_FINISHED) {
        return;
    }

    /* Step the bob by the amount the message picker returns. */
    u32 step = pick_bbs_msg_for_map_group();

    switch (cam->Param4) { /* bob axis */
    case BOB_AXIS_PLUS_X:
        cam->X = cam->X + step;
        break;
    case BOB_AXIS_PLUS_Y:
        cam->Y = cam->Y + step;
        break;
    case BOB_AXIS_MINUS_X:
        cam->X = cam->X - step;
        break;
    default:
        cam->Y = cam->Y - step;
        break;
    }

    /* Outside the map's hotspot regions, the camera position must also project off screen. */
    call_sub_80A5690_result region = call_sub_80A5690(cam, bbs);
    u32 sound_param = region.sound_param;
    if (region.in_region != 1) {
        ProjectionResult projection =
            project_object_to_screen_sub_8003694((Rec_project_object_to_screen_sub_8003694_obj_ptr *)&cam->X);
        sound_param = projection.visible;
        if (projection.visible != 0) {
            /* Still on screen: queue the move for a later frame. */
            cam->Param2 = 1;
            return;
        }
    }

    /* Event flag 0x4EB, or the suppressing BBS state, removes the object. */
    if (!call_TestEventFlagFromImmediate_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(EVENT_FLAG_4EB_GROUP,
                                                                                        EVENT_FLAG_4EB_INDEX) ||
        bbs->ChatboxMessageSlot == BBS_SLOT_CHIME_SUPPRESSED) {
        cam->CurState = CUR_STATE_DESTROY;
        return;
    }

    /* Apply a queued move: the target offsets become current and the bob phase ends. */
    if (cam->Param2 == 0) {
        return;
    }
    cam->X = cam->Timer;       /* queued X offset */
    cam->Y = cam->ExtraWord28; /* queued Y offset */
    cam->Param2 = 0;
    cam->Param3 = BOB_PHASE_FINISHED;

    /* Play the chime unless it is still cooling down. */
    if (bbs->BGMusicIndicator != 0) {
        return;
    }
    play_sound_effect(SFX_BBS_CHIME, sound_param);
    bbs->BGMusicIndicator = BBS_CHIME_COOLDOWN_FRAMES;
}

/* Thin adapter. The original pops r4-r7 on exit, so the values the callees left in
 * those registers are discarded and the entry values are restored. */
Next reqBBS_updateBobbingCameraAndPlayChime_80A55D4(void) {
    u32 entry_r4 = R4, entry_r7 = R7;
    u32 cam = R5, bbs = R6;
    update_bobbing_camera_and_play_chime(G(OverworldMapObject, cam), G(GameState, bbs));
    R4 = entry_r4;
    R5 = cam;
    R6 = bbs;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── ow_testCameraInMapRegions_80A5690 ── */
HotspotBoundary get_hotspot_boundary_for_map_group(GameState *game_state);

enum {
    SPECIAL_REGION_MAP_GROUP = 0x85, /* this map group has a region list of its own */
    SPECIAL_REGION_LIST = 2,
    REGION_CENTER_OFFSET = 8, /* the centres lie this far left of and below the listed points */
    FIXED_POINT_SHIFT = 16
};

/* The bobbing object keeps the number of regions in this byte; layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u8 RegionCount;
} RegionTestObject;

static u32 axis_distance(s32 a, s32 b) {
    return a >= b ? a - b : b - a;
}

/* Test whether the object is inside one of the map's regions. param_r6 holds the map number
 * that picks the regions' size. */
struct sub_80A5690_result test_camera_in_map_regions(OverworldMapObject *camera, GameState *param_r6) {
    const GameState *game_state = eToolkit.GameStatePtr;
    u32 list = game_state->MapGroup == SPECIAL_REGION_MAP_GROUP ? SPECIAL_REGION_LIST : game_state->MapNumber;
    const Rec_test_camera_in_map_regions_regionTable *regions =
        ((const Rec_test_camera_in_map_regions_regionTable *const *)(uintptr_t)A_off_80A5714)[list];
    s32 region_count = ((const u8 *)(uintptr_t)A_dword_80A5720)[list];
    struct sub_80A5690_result result = {0};
    s32 region = 0;

    ((RegionTestObject *)camera)->RegionCount = region_count;
    do {
        s32 center_x = (regions[region].unk_00 - REGION_CENTER_OFFSET) << FIXED_POINT_SHIFT;
        s32 center_y = (regions[region].unk_02 + REGION_CENTER_OFFSET) << FIXED_POINT_SHIFT;
        HotspotBoundary half_size = get_hotspot_boundary_for_map_group(param_r6);

        result.half_width = half_size.first << FIXED_POINT_SHIFT;
        result.inside = (s32)axis_distance(center_x, camera->X) <= (s32)result.half_width &&
                        (s32)axis_distance(center_y, camera->Y) <= (s32)(half_size.second << FIXED_POINT_SHIFT);
        region++;
    } while (!result.inside && region < region_count);
    return result;
}

/* ow_testCameraInMapRegions_80A5690(r5 = object, r6 = game state) -> r0 = inside, r2 */
Next ow_testCameraInMapRegions_80A5690(void) {
    struct sub_80A5690_result result = test_camera_in_map_regions(G(OverworldMapObject, R5), G(GameState, R6));
    R0 = result.inside;
    R2 = result.half_width;
    RETURN_TO_CALLER();
}

/* ── owMap_getHotspotBoundaryForMapGroup_80A5724 ── */
/* Two hotspot boundary values for the current map. The map number picks an
 * entry in two 4-entry tables: one gives the first boundary, the other the
 * second. */

HotspotBoundary get_hotspot_boundary_for_map_group(GameState *game_state) {
    u32 map_number = game_state->MapNumber;
    HotspotBoundary boundary;
    boundary.first = dword_80A573C[map_number];
    boundary.second = dword_80A5740[map_number];
    return boundary;
}

/* Game state pointer in, the two boundary values out (first, then second). */
Next owMap_getHotspotBoundaryForMapGroup_80A5724(void) {
    HotspotBoundary boundary = get_hotspot_boundary_for_map_group(G(GameState, R6));
    R0 = boundary.first;
    R1 = boundary.second;
    RETURN_TO_CALLER();
}

/* ── checkBbsReqFlag_80A5744 ── */
u32 check_player_script_trigger_reqBBS_81409E4(void);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum {
    BBS_REQUEST_VALUE_BASE = 0xC0, /* BBS request values are offset by this amount */
    BBS_REQ_FLAG_GROUP = 4,        /* event flag EVENT_4EA: group */
    BBS_REQ_FLAG_INDEX = 0xEA      /* event flag EVENT_4EA: index */
};

/* checkBbsReqFlag_80A5744: if the saved BBS request byte is nonzero, take the live BBS request
 * value (minus the base) and compare it with the saved byte of the other object. If they differ,
 * set event flag EVENT_4EA. */
void check_bbs_req_flag(OverworldNPCObject *saved_obj, OverworldNPCObject *compare_obj) {
    if (saved_obj->MovementDistance == 0) {
        return;
    }
    u32 request_value = check_player_script_trigger_reqBBS_81409E4();
    if (request_value - BBS_REQUEST_VALUE_BASE == compare_obj->MovementDistance) {
        return;
    }
    story_flag_set_from_immediate(BBS_REQ_FLAG_GROUP, BBS_REQ_FLAG_INDEX);
}

/* Thin adapter: the first object in R5, the second in R6. No outputs or flags are set. */
Next checkBbsReqFlag_80A5744(void) {
    check_bbs_req_flag(G(OverworldNPCObject, R5), G(OverworldNPCObject, R6));
    RETURN_TO_CALLER();
}

/* ── pickBBSMsgForMapGroup_80A5764 ── */
DivideResult_reqBBS_81409D0 random_byte_divide(u32 divisor_raw);

enum {
    BBS_MSG_CHOICES = 4, /* each map group table holds this many message words */
};

/* The BBS word table depends on the current map group: the overworld group reads from
 * byte_80A579C, every other group reads from byte_80A578C. */
static u32 *bbs_table_for_current_map_group(void) {
    if (eToolkit.GameStatePtr->MapGroup == MAP_GROUP_OVERWORLD) {
        return byte_80A579C;
    }
    return byte_80A578C;
}

/* Pick one of the current map group's BBS message words at random. */
u32 pick_bbs_msg_for_map_group(void) {
    /* The ROM table has no typed declaration: only its label address is known. */
    const u32 *messages = bbs_table_for_current_map_group();
    u32 choice = random_byte_divide(BBS_MSG_CHOICES).remainder;

    return messages[choice];
}

/* Only the message id is a result; the other registers keep their entry values. */
Next pickBBSMsgForMapGroup_80A5764(void) {
    R0 = pick_bbs_msg_for_map_group();
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchAICustomOp_80A57AC ── */
u32 initPlayerBeastOutShrine(OverworldMapObject *obj, Rec_copy_position_offset_player *ai_state, u32 camera_moved_in,
                             u32 setup_context);
SpriteUpdateResult updateBeastOutPwrAtk(OverworldMapObject *obj, Rec_copy_position_offset_player *owner,
                                        u32 camera_moved_in);
UnscalableResult release_map_object_on_custom_op(OverworldMapObject *map_object);

/* Object states, as byte offsets into the original handler table. */
enum { SHRINE_STATE_INIT = 0, SHRINE_STATE_UPDATE = 4, SHRINE_STATE_RELEASE = 8 };

/* Run the Beast-Out shrine object's handler for its current state. The owner is the shared
 * unk_2011A90 record, which the object follows. palette_record receives the palette record of the
 * sprite update; releasing the object leaves it alone. */
static void dispatch_shrine_object_state(OverworldMapObject *obj, Rec_copy_position_offset_player *owner,
                                         u32 camera_moved, u32 setup_context, u32 *palette_record) {
    switch (obj->CurState) {
    case SHRINE_STATE_INIT:
        *palette_record = initPlayerBeastOutShrine(obj, owner, camera_moved, setup_context);
        break;
    case SHRINE_STATE_UPDATE:
        *palette_record = updateBeastOutPwrAtk(obj, owner, camera_moved).palette_record;
        break;
    case SHRINE_STATE_RELEASE:
        release_map_object_on_custom_op(obj);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* battleObject_dispatchAICustomOp_80A57AC(r5 = object): r6 is left holding the owner record's address, and the
 * caller's return address is restored afterward. */
Next battleObject_dispatchAICustomOp_80A57AC(void) {
    u32 caller_r5 = R5, caller_r7 = R7;
    u32 returnAddr = LR, savedR4 = R4;
    R6 = A_unk_2011A90;
    dispatch_shrine_object_state(G(OverworldMapObject, R5), G(Rec_copy_position_offset_player, R6), R4, R7, &R2);
    R4 = savedR4;
    LR = returnAddr;
    R5 = caller_r5, R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPlayerBeastOutShrine_80A57D0 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initPlayerBeastOutShrine_80A57D0(u32 animationIndex,
                                                                                          ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initPlayerBeastOutShrine_80A57D0(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 apply_layer_effect_to_ow_object(LayerPoint *object);

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline void call_sprite_setPriority_8002E14_battleObject_initPlayerBeastOutShrine_80A57D0(u32 priority,
                                                                                                 ObjectHeader *object) {
    set_sprite_priority_sprite_setPriority_8002E14(priority, object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_initPlayerBeastOutShrine_80A57D0(u32 palette,
                                                                                        ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

void set_player_direction_and_anim_from_ai_state(OverworldMapObject *player_obj,
                                                 Rec_copy_position_offset_player *ai_state);

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battleObject_initPlayerBeastOutShrine_80A57D0(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void restore_object_facing_player(OverworldMapObject *object);

SpriteUpdateResult updateBeastOutPwrAtk(OverworldMapObject *obj, Rec_copy_position_offset_player *owner,
                                        u32 camera_moved_in);

enum {
    SHRINE_PLAYER_SPRITE_LOAD_FLAGS = 0x80,
    SHRINE_PLAYER_SPRITE_CATEGORY = 0x18,
    SHRINE_PLAYER_SPRITE_INDEX = 0x3C,
    SHRINE_RESTORE_POSITION_EVENT_FLAG = 0x5F2
};

/* battleObject_initPlayerBeastOutShrine_80A57D0 (080A57D0-080A5828):
 * Sets up the player's sprite in the Beast Out shrine, clears the object's state fields,
 * then runs the first Beast Out Power Attack tick.
 * Returns the address of the palette record that tick ends with. */

u32 initPlayerBeastOutShrine(OverworldMapObject *obj, Rec_copy_position_offset_player *ai_state, u32 camera_moved_in,
                             u32 setup_context) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags = OBJECT_FLAG_ACTIVE;

    load_object_sprite_sprite_load(SHRINE_PLAYER_SPRITE_LOAD_FLAGS, SHRINE_PLAYER_SPRITE_CATEGORY,
                                   SHRINE_PLAYER_SPRITE_INDEX, header);
    call_sprite_setAnimation_battleObject_initPlayerBeastOutShrine_80A57D0(0, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    call_sprite_noShadow_battleObject_initPlayerBeastOutShrine_80A57D0(header);

    /* the draw layer is decided from the object's coordinates */
    u32 priority = apply_layer_effect_to_ow_object((LayerPoint *)&obj->X);
    call_sprite_setPriority_8002E14_battleObject_initPlayerBeastOutShrine_80A57D0(priority, header);
    call_sprite_setPalette_battleObject_initPlayerBeastOutShrine_80A57D0(0, header);

    set_player_direction_and_anim_from_ai_state(obj, ai_state);

    obj->ExtraWord30 = 0;
    obj->Param3 = 0;
    obj->CurAction = 0;

    /* the flag number is passed as its high and low bytes; Z is clear when the flag is set */
    bool flagClear = call_TestEventFlagFromImmediate_battleObject_initPlayerBeastOutShrine_80A57D0(
        SHRINE_RESTORE_POSITION_EVENT_FLAG >> 8, SHRINE_RESTORE_POSITION_EVENT_FLAG & 0xFF);
    if (!flagClear) {
        restore_object_facing_player(obj);
    }

    obj->CurState = CUR_STATE_UPDATE;

    SpriteUpdateResult update = updateBeastOutPwrAtk(obj, ai_state, camera_moved_in);
    return update.palette_record;
}

Next battleObject_initPlayerBeastOutShrine_80A57D0(void) {
    u32 camera_moved = R4, object = R5, ai_state = R6, context = R7;
    R2 = initPlayerBeastOutShrine(G(OverworldMapObject, R5), G(Rec_copy_position_offset_player, R6), R4, R7);
    R4 = camera_moved;
    R5 = object;
    R6 = ai_state;
    R7 = context;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateBeastOutPwrAtk_80A5828 ── */
void copy_actor_index_to_battle_flags(BattleObject *actor_addr);
/* generated wrapper: battle_copyActorIndexToBattleFlags_80A5A5C calls its typed function copy_actor_index_to_battle_flags directly (C values, no guest registers) */
static inline void call_battle_copyActorIndexToBattleFlags_80A5A5C(BattleObject *actor_addr) {
    copy_actor_index_to_battle_flags(actor_addr);
}

u32 follow_player_step(OverworldMapObject *obj, Rec_copy_position_offset_player *player);
void pan_camera_to_beast_out_target(OverworldMapObject *object, Rec_copy_position_offset_player *beast_obj,
                                    u32 moved_in);
void set_player_direction_and_anim_from_ai_state(OverworldMapObject *player_obj,
                                                 Rec_copy_position_offset_player *ai_state);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum { ATTACK_STEP_IDLE = 0, ATTACK_STEP_PLAYBACK = 1, ATTACK_STEP_FINISH = 3, STARTUP_PENDING = 0, STARTUP_DONE = 1 };

/* Update the Beast Out Power Attack object each frame, driven by the owner's attack step.
 * The object's CurAction byte records whether the start-up copy has been done. */
SpriteUpdateResult updateBeastOutPwrAtk(OverworldMapObject *obj, Rec_copy_position_offset_player *owner,
                                        u32 camera_moved_in) {
    u8 step = owner->unk_07;

    if (step == ATTACK_STEP_IDLE) {
        /* Idle: refresh player position, direction and animation. */
        set_player_direction_and_anim_from_ai_state(obj, owner);
    } else if (step == ATTACK_STEP_FINISH) {
        /* Finishing: leave the object active only and return the owner to idle. */
        obj->Flags = OBJECT_FLAG_ACTIVE;
        owner->unk_07 = ATTACK_STEP_IDLE;
    } else if (step == ATTACK_STEP_PLAYBACK) {
        u8 startup = obj->CurAction;

        /* First frame: take the start position from the owner and show the object. */
        if (startup == STARTUP_PENDING) {
            obj->X = owner->unk_88;
            obj->Y = owner->unk_8C;
            obj->Z = owner->unk_90;
            obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
            startup = STARTUP_DONE;
            obj->CurAction = startup;
        }

        /* Advance the playback; zero means it has finished. */
        if (follow_player_step(obj, owner) == 0) {
            /* Reset the attack step and start-up phase, then go idle. */
            owner->unk_07 = ATTACK_STEP_IDLE;
            obj->CurAction = STARTUP_PENDING;
            set_player_direction_and_anim_from_ai_state(obj, owner);
        }
    } else {
        /* Other steps: pan the camera to the Beast Out target. */
        pan_camera_to_beast_out_target(obj, owner, camera_moved_in);
    }

    /* Every step: refresh the battle-side flags, then update the sprite. */
    call_battle_copyActorIndexToBattleFlags_80A5A5C((BattleObject *)obj);
    return sprite_update_frame((ObjectHeader *)obj);
}

Next battleObject_updateBeastOutPwrAtk_80A5828(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    SpriteUpdateResult update =
        updateBeastOutPwrAtk(G(OverworldMapObject, entry_r5), G(Rec_copy_position_offset_player, entry_r6), entry_r4);
    R2 = update.palette_record;
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── ow_releaseMapObjectOnCustomOp_80A5888 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release a map object through the custom op path: free its slot and return what
 * the release leaves behind for the caller. */
UnscalableResult release_map_object_on_custom_op(OverworldMapObject *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
}

Next ow_releaseMapObjectOnCustomOp_80A5888(void) {
    UnscalableResult released = release_map_object_on_custom_op(G(OverworldMapObject, R5));
    R2 = released.flag_word;
    R3 = released.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battle_setPlayerDirectionAndAnimFromAIState_80A5890 ── */
void set_direction_anim_from_player_offset(OverworldMapObject *obj);

/* Copy the position triple held in the AI state into the overworld player
 * object, then update the player's facing direction and animation from it. */
void set_player_direction_and_anim_from_ai_state(OverworldMapObject *player_obj,
                                                 Rec_copy_position_offset_player *ai_state) {
    /* Read all three words before writing, as the original does. */
    u32 x = ai_state->unk_7C;
    u32 y = ai_state->unk_80;
    u32 z = ai_state->unk_84;

    player_obj->X = x;
    player_obj->Y = y;
    player_obj->Z = z;

    set_direction_anim_from_player_offset(player_obj);
}

/* battle_setPlayerDirectionAndAnimFromAIState_80A5890: r4 r5 r6 r10 lr */
Next battle_setPlayerDirectionAndAnimFromAIState_80A5890(void) {
    set_player_direction_and_anim_from_ai_state(G(OverworldMapObject, R5), G(Rec_copy_position_offset_player, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_panCameraToBeastOutTarget_80A58AC ── */
u32 camera_stepShared(Rec_camera_stepShared_obj *obj, u32 step, u32 movedIn);
OffsetTriple copy_position_offset(Rec_copy_position_offset_player *player, OverworldMapObject *dest);

enum {
    BEAST_OUT_PAN_STEP = 0x10000, /* 1.0 in 16.16 fixed point */
    CAMERA_STILL_MOVING = 1
};

/* Copy the beast-out target position from the beast object into the camera's
 * target, step the camera toward it, and once the camera reports arrival,
 * clear the beast object's pan flag and copy the player's position offset into
 * the camera position. moved_in is passed through to the camera step. */
void pan_camera_to_beast_out_target(OverworldMapObject *object, Rec_copy_position_offset_player *beast_obj,
                                    u32 moved_in) {
    /* the same memory, seen with the camera stepper's layout */
    Rec_camera_stepShared_obj *camera = (Rec_camera_stepShared_obj *)object;

    u32 target_x = beast_obj->unk_88;
    u32 target_y = beast_obj->unk_8C;
    u32 target_z = beast_obj->unk_90;
    camera->unk_24 = target_x;
    camera->unk_28 = target_y;
    camera->unk_2C = target_z;

    if (camera_stepShared(camera, BEAST_OUT_PAN_STEP, moved_in) == CAMERA_STILL_MOVING) {
        return; /* keep panning */
    }

    /* Arrived: clear the pan flag and latch the position offset */
    beast_obj->unk_07 = 0;
    OffsetTriple offset = copy_position_offset(beast_obj, object);
    object->X = offset.a;
    object->Y = offset.b;
    object->Z = offset.c;
}

/* battleObject_panCameraToBeastOutTarget_80A58AC: r4 r5 r6 r7 -> r10, r11 */
Next battleObject_panCameraToBeastOutTarget_80A58AC(void) {
    pan_camera_to_beast_out_target(G(OverworldMapObject, R5), G(Rec_copy_position_offset_player, R6), R4);
    RETURN_TO_CALLER();
}

/* ── owPlayer_setupPrologue_80A58E0 ── */
u32 pick_direction_value(OverworldMapObject *obj);
void owplayer_reapply_direction_anim(OWPlayerObject *player);
OffsetTriple copy_position_offset(Rec_copy_position_offset_player *player, OverworldMapObject *dest);
u32 camera_stepShared(Rec_camera_stepShared_obj *obj, u32 step, u32 movedIn);

/* One frame of an object that follows the player: it turns to the player's place and takes a step there, whose length
 * depends on the direction. Returns 0 once it is there. */
u32 follow_player_step(OverworldMapObject *obj, Rec_copy_position_offset_player *player) {
    copy_position_offset(player, obj);
    owplayer_reapply_direction_anim((OWPlayerObject *)obj);
    return camera_stepShared((Rec_camera_stepShared_obj *)obj, pick_direction_value(obj), 0);
}

/* owPlayer_setupPrologue_80A58E0(r5 = object, r6 = player's record) -> r0 = not there yet */
Next owPlayer_setupPrologue_80A58E0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = follow_player_step(G(OverworldMapObject, R5), G(Rec_copy_position_offset_player, R6));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── camera_stepTowardsTarget ── */
s32 check_z_coord_modifiers(SourceCoords *object);

enum { CAMERA_HEIGHT_SHIFT = 16 }; /* whole pixels to 16.16 */

/* One axis of the camera's approach to its target. The position moves by `step` toward
 * `target`, but only when the remaining distance is at least `step`; otherwise it stays put.
 * Returns true and the new position in *newPos if it moved. */
static bool camera_axisStep(s32 pos, s32 target, s32 step, s32 *newPos) {
    if (pos == target) {
        return false;
    }
    if (pos < target) {
        if ((s32)(target - (u32)pos) < step) {
            return false;
        }
        *newPos = pos + (u32)step;
    } else {
        if ((pos - target) < step) {
            return false;
        }
        *newPos = pos - step;
    }
    return true;
}

/* Shared body of camera_stepTowardsTarget and its loc_80A58FA entry.
 * obj: camera object; step: distance to move per call; movedIn: moved flag so far (r4).
 * Returns the moved flag. */
u32 camera_stepShared(Rec_camera_stepShared_obj *obj, u32 step, u32 movedIn) {
    u32 moved = movedIn;
    s32 newPos;

    /* X axis: position at +0xC, target at +0x24. Moving also sets the moved byte at +6. */
    if (camera_axisStep(obj->unk_0C, obj->unk_24, step, &newPos)) {
        obj->unk_0C = newPos;
        obj->unk_06 = 1;
        moved = 1;
    }

    /* Y axis: position at +0x10, target at +0x28. */
    if (camera_axisStep(obj->unk_10, obj->unk_28, step, &newPos)) {
        obj->unk_10 = newPos;
        /* Refresh the derived value at +0x14 and +0x20 from the Z coordinate modifiers. */
        u32 height = check_z_coord_modifiers((SourceCoords *)&obj->unk_0C) << CAMERA_HEIGHT_SHIFT;
        obj->unk_14 = height;
        obj->unk_20 = height;
        /* The original sets r4 = 1 before this path and returns r4, so the moved flag is 1
         * here. Use the constant rather than the callee's r4, which is not the moved flag. */
        moved = 1;
    }
    return moved;
}

/* camera_stepTowardsTarget(r0 = step) -> r0 = moved flag. Uses the camera object in r5. */
Next camera_stepTowardsTarget(void) {
    R0 = camera_stepShared(G(Rec_camera_stepShared_obj, R5), R0, 0);
    RETURN_TO_CALLER();
}

/* Entry at loc_80A58FA: the step is already in r2 and the moved flag in r4. */
Next loc_80A58FA(void) {
    R0 = camera_stepShared(G(Rec_camera_stepShared_obj, R5), R2, R4);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── owPlayer_copyPositionOffset ── */

/* Copy the three position-offset words from the player to the destination.
 * All three reads happen before any write, as in the original. Returns the
 * values read, which the caller receives in r0..r2. */
OffsetTriple copy_position_offset(Rec_copy_position_offset_player *player, OverworldMapObject *dest) {
    OffsetTriple v;
    v.a = player->unk_7C;
    v.b = player->unk_80;
    v.c = player->unk_84;
    dest->Timer = v.a;
    dest->ExtraWord28 = v.b;
    dest->ExtraWord2c = v.c;
    return v;
}

Next owPlayer_copyPositionOffset(void) {
    OffsetTriple v = copy_position_offset(G(Rec_copy_position_offset_player, R6), G(OverworldMapObject, R5));
    R0 = v.a;
    R1 = v.b;
    R2 = v.c;
    RETURN_TO_CALLER();
}

/* ── owPlayer_setDirectionAnimThunk ── */
void direction_anim_from_offset(OverworldMapObject *obj, u32 x, u32 y);

/* Turn the overworld player's animation by the offset stored in two of its fields
 * (the header calls them Z and NextX). */
void owplayer_reapply_direction_anim(OWPlayerObject *player) {
    direction_anim_from_offset((OverworldMapObject *)player, player->Z, player->NextX);
}

/* owPlayer_setDirectionAnimThunk(r5 = overworld player object) */
Next owPlayer_setDirectionAnimThunk(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    owplayer_reapply_direction_anim(G(OWPlayerObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── owPlayer_setDirectionAnimFromOffset_80A5974 ── */
u32 angle_octant(u32 dx, u32 dy);
OWPlayerCoords read_ow_player_coords(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

/* owPlayer_setDirectionAnimFromOffset_80A5974: 080A5974-080A59B8 THUMB, bn6f asm29.s:1635
 *
 * Points the OW player's animation at the direction of the offset (x, y) from the
 * object's position (fields +0xC/+0x10) to the player. Octant 0 means no change.
 * The animation index is stored in field +0x30 once it changes.
 */

/* Shared tail (entry 0x080A598E): look up the animation for an octant and switch to it
 * if it differs from the current one. */
void direction_anim_from_octant(OverworldMapObject *obj, u32 octant) {
    u32 anim = byte_80A59B0[octant];
    if (anim == obj->ExtraWord30) {
        return;
    }
    ObjectHeader *header = (ObjectHeader *)obj;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    obj->ExtraWord30 = anim;
}

/* Shared body (entry 0x080A597A): octant of the offset from the object; octant 0 is a no-op. */
void direction_anim_from_offset(OverworldMapObject *obj, u32 x, u32 y) {
    u32 dx = x - obj->X;
    u32 dy = y - obj->Y;
    u32 octant = angle_octant(dx, dy);
    if (octant == 0) {
        return;
    }
    direction_anim_from_octant(obj, octant);
}

/* Head of owPlayer_setDirectionAnimFromOffset_80A5974: fetch the player's coordinates first. */
void set_direction_anim_from_player_offset(OverworldMapObject *obj) {
    OWPlayerCoords coords = read_ow_player_coords();
    direction_anim_from_offset(obj, coords.x, coords.y);
}

/* owPlayer_setDirectionAnimFromOffset_80A5974 (r5 = object).
 * The callees may change r4, and the original restores it from its own push/pop. */
Next owPlayer_setDirectionAnimFromOffset_80A5974(void) {
    u32 saved_r4 = R4;
    set_direction_anim_from_player_offset(G(OverworldMapObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* Entry 0x080A597A (r0 = x, r1 = y, r5 = object). No push of its own; pops the frame
 * the jumper pushed. */
Next loc_80A597A(void) {
    direction_anim_from_offset(G(OverworldMapObject, R5), R0, R1);
    RETURN_POP_FRAME(1u << 4);
}

/* Entry 0x080A598C (r0 = octant, r5 = object). The original pushes {r4,lr} itself at this
 * label and pops it at the end, so r4 is restored and the return goes to the entry lr. */
Next loc_80A598C(void) {
    u32 saved_r4 = R4;
    direction_anim_from_octant(G(OverworldMapObject, R5), R0);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_selectDirectionTableValue_80A59B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AngleResult calc_angle(u32 first, u32 second);
/* generated wrapper: calcAngle_800117C calls its typed function calc_angle directly (C values, no guest registers) */
static inline u32 call_calcAngle_800117C_sub_80A59B8(u32 first, u32 second) {
    return calc_angle(first, second).angle;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_80A59B8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

enum {
    ANGLE_45_DEGREES_battleObject_selectDirectionTableValue_80A59B8 = 0x20, /* a full turn is 256 angle units */
    ANGLE_225_DEGREES_battleObject_selectDirectionTableValue_80A59B8 = 0xA0,
    FACE_AND_MENU_KEYS_MASK = 0xF, /* A, B, Select, Start */
    ONLY_B_HELD = 2,
    ALTERNATE_TABLE_FLAG_HIGH = 0x17, /* event flag 0x1716, as its two bytes */
    ALTERNATE_TABLE_FLAG_LOW = 0x16
};

/* Picks one of two word tables by the angle to the object's target and returns
 * the table value.
 *   - An angle of 45 or 225 degrees selects the second entry of each table.
 *   - B held (alone among A, B, Select, Start), or event flag 0x1716 set,
 *     selects the alternate table and also stores its value in the object. */
u32 pick_direction_value(OverworldMapObject *obj) {
    u32 dx = obj->Timer - obj->X;
    u32 dy = obj->ExtraWord28 - obj->Y;
    u32 angle = call_calcAngle_800117C_sub_80A59B8(dx, dy);

    u32 index = (angle == ANGLE_45_DEGREES_battleObject_selectDirectionTableValue_80A59B8 ||
                 angle == ANGLE_225_DEGREES_battleObject_selectDirectionTableValue_80A59B8)
                    ? 1
                    : 0;
    u32 offset = index << 2;

    Joypad *joypad_ptr = eToolkit.JoypadPtr;
    u32 keys = joypad_ptr->Held & FACE_AND_MENU_KEYS_MASK;

    bool use_alternate = (keys == ONLY_B_HELD);
    if (!use_alternate) {
        /* the wrapper returns true when the flag is clear */
        use_alternate =
            !call_TestEventFlagFromImmediate_sub_80A59B8(ALTERNATE_TABLE_FLAG_HIGH, ALTERNATE_TABLE_FLAG_LOW);
    }

    if (use_alternate) {
        u32 value = byte_80A5A14[offset / sizeof(*byte_80A5A14)];
        obj->ExtraWord34 = value;
        return value;
    }
    return byte_80A5A0C[offset / sizeof(*byte_80A5A0C)];
}

/* battleObject_selectDirectionTableValue_80A59B8(r5 = object, r10 = toolkit) -> r0.
 * The original saves r4 on entry and restores it before returning, so r4 is
 * left untouched here; no flags are part of the result. */
Next battleObject_selectDirectionTableValue_80A59B8(void) {
    R0 = pick_direction_value(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_restoreSavedPosAndFacePlayer_80A5A1C ── */
u32 angle_octant(u32 dx, u32 dy);
OWPlayerCoords read_ow_player_coords(void);
void direction_anim_from_octant(OverworldMapObject *obj, u32 octant);

/* The buffer at byte_2000EC0, layout as this function uses it: the action to
 * give the object, and the saved position (x, y, z words at +0xC8). */
typedef struct {
    u8 action;
    u8 pad_01[0xC7];
    u32 x;
    u32 y;
    u32 z;
} SavedObjectState;

/* Put the object back at the saved position and turn it according to the direction
 * from that position to the overworld player. */
void restore_object_facing_player(OverworldMapObject *object) {
    SavedObjectState *saved = (SavedObjectState *)&byte_2000EC0;
    u32 x = saved->x;
    u32 y = saved->y;
    u32 z = saved->z;

    /* both copies of the object's coordinates */
    object->X = x;
    object->Timer = x;
    object->Y = y;
    object->ExtraWord28 = y;
    object->Z = z;
    object->ExtraWord2c = z;

    OWPlayerCoords player = read_ow_player_coords();
    u32 origin_x = saved->x;
    u32 origin_y = saved->y;
    u32 octant = angle_octant(player.x - origin_x, player.y - origin_y);
    direction_anim_from_octant(object, octant);

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    object->CurAction = saved->action;
}

/* battleObject_restoreSavedPosAndFacePlayer_80A5A1C(r5 = object) */
Next battleObject_restoreSavedPosAndFacePlayer_80A5A1C(void) {
    restore_object_facing_player(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_copyActorIndexToBattleFlags_80A5A5C ── */
/* Copy the actor's current action byte (oBattleObject_CurAction, the BButton value)
 * into the battle flags byte at 0x02000EC0. */
void copy_actor_index_to_battle_flags(BattleObject *actor) {
    u8 currentAction = actor->CurAction;
    byte_2000EC0 = currentAction;
}

/* battle_copyActorIndexToBattleFlags_80A5A5C: 080A5A5C-080A5AD4 THUMB
 * inputs: r5 (actor pointer), lr (return address)
 * outputs: none
 * clobbers: r0 r1 */
Next battle_copyActorIndexToBattleFlags_80A5A5C(void) {
    copy_actor_index_to_battle_flags(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
