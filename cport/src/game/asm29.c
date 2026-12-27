/*
 * asm29.c: readable functions of bn6f asm29.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── ho_80A4984 ── */
u32 init_field_sprite(OverworldMapObject *obj, Rec_apply_entry_palette_entry *cfg);
u32 run_object_event(OverworldMapObject *obj, Rec_apply_entry_palette_entry *entry);
UnscalableResult free_overworld_map_object_tail(OverworldMapObject *object);

/* One entry of the OverworldMapObjects data table. */
typedef u8 MapObjectDataRecord[oMapObjectData_Size];

/* Map object states, as byte offsets into the handler table. */
enum {
    MAP_OBJECT_STATE_INIT = 0,
    MAP_OBJECT_STATE_EVENT = 4,
    MAP_OBJECT_STATE_FREE = 8
};

/* Find the object's data by its ID and run the handler for its current state.
 * data_value starts as the data record size and takes what the init or free
 * handler hands back; event_value takes what the event handler hands back. */
static void dispatch_map_object(OverworldMapObject *map_object, MapObjectDataRecord *object_data_table,
                                u32 *data_value, u32 *event_value) {
    u32 object_id = map_object->Param1;
    Rec_apply_entry_palette_entry *object_data = (Rec_apply_entry_palette_entry *)object_data_table[object_id];
    u32 state = map_object->CurState;

    *data_value = sizeof(MapObjectDataRecord);
    switch (state) {
    case MAP_OBJECT_STATE_INIT:
        *data_value = init_field_sprite(map_object, object_data);
        break;
    case MAP_OBJECT_STATE_EVENT:
        *event_value = run_object_event(map_object, object_data);
        break;
    case MAP_OBJECT_STATE_FREE:
        *data_value = free_overworld_map_object_tail(map_object).pass_or_after;
        break;
    default: /* past the handler table: not a valid state */
        break;
    }
}

/* ho_80A4984(r5 = map object) -> returns to the caller */
Next ho_80A4984(void) {
    u32 return_address = LR;
    dispatch_map_object(G(OverworldMapObject, R5), G(MapObjectDataRecord, A_OverworldMapObjects), &R2, &R6);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_initFromParams_80A49B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_sub_80A49B0(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A49B0(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sub_80A49B0(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
    return object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A49B0(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result call_checkZCoordModifiers_8031612(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_sub_80A49B0;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_sub_80A49B0 call_applyLayerEffectToOWObject_8035694_sub_80A49B0(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_sub_80A49B0){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sub_80A49B0;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_sub_80A49B0 call_sprite_setPriority_8002E14_sub_80A49B0(u32 r0, OverworldMapObject *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, (ObjectHeader *)r5);
    return (call_sprite_setPriority_8002E14_result_sub_80A49B0){ result.attributes, result.priorityMask };
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_80A49B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2, r5; } call_event_80A4A08_result;
/* register form: generated wrapper: event_80A4A08 has no typed C interface yet */
static inline call_event_80A4A08_result call_event_80A4A08(OverworldMapObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(event_80A4A08);
    return (call_event_80A4A08_result){ R2, R5 };
}

/* Configuration block layout (r7), byte offsets for readability: */
#define CFG_SPRITE_ID      0   /* u8: first sprite resource argument */
#define CFG_SPRITE_ARG     1   /* u8: second sprite resource argument */
#define CFG_ANIM_INDEX     2   /* u8: initial animation frame         */
#define CFG_Z_MOD_FLAG     3   /* u8: 0xFF → apply Z modifiers       */
#define CFG_UNK0x2C        4   /* u32: value for sprite_setUnk0x2c    */
#define CFG_PALETTE_INDEX  8   /* u8: sprite palette slot             */

/* Object (r5) field offsets used by this function: */
#define OBJ_Z_COORD      0x14  /* u32: Z position / height           */
#define OBJ_Z_SUBSTRUCT  0x0C  /* start of substruct for Z/layer calcs */
#define OBJ_LAYER        8    /* u8: draw layer                      */
#define OBJ_SHADOW       7    /* u8: shadow flag                     */
#define OBJ_FLAGS        6    /* u8: misc flags                      */

/* Initialize a field/battle sprite from the config block at `cfg`:
 * load the sprite resource, set animation and palette, optionally
 * apply Z-coordinate modifiers and layer effects, clear shadow flags,
 * and run the post-init event.  Returns the r2 produced by the event. */
u32 init_field_sprite(OverworldMapObject *obj, Rec_apply_entry_palette_entry *cfg) {
    /* Load the sprite (category 0x80, two resource IDs from config). */
    ObjectHeader *sl = call_sprite_load_sub_80A49B0(0x80,
                                                   cfg->unk_00,
                                                   cfg->unk_01,
                                                   ((ObjectHeader *)obj));
    obj = (OverworldMapObject *)sl;   /* sprite_load may return a different object pointer */

    /* Set the initial animation index from config byte 2. */
    call_sprite_setAnimation_sub_80A49B0(cfg->unk_02, ((ObjectHeader *)obj));

    /* Load animation data; this also updates obj and may return r2. */
    u32 la = call_sprite_loadAnimationData_sub_80A49B0((u32)(uintptr_t)obj);
    obj = G(OverworldMapObject, la);

    /* Disable the sprite's shadow rendering. */
    call_sprite_noShadow_sub_80A49B0(((ObjectHeader *)obj));

    u32 r0;

    /* If byte 3 is 0xFF, temporarily adjust the Z coordinate
     * through the tile/layer-modifier pass. */
    if (cfg->unk_03 == 0xFF) {
        u32 saved_z = (u32)obj->Z;

        /* Query the Z modifier for the substruct at obj+0xC. */
        call_checkZCoordModifiers_8031612_result cz =
            call_checkZCoordModifiers_8031612((u32)(uintptr_t)obj + OBJ_Z_SUBSTRUCT);
        obj = G(OverworldMapObject, cz.r5);
        r0  = cz.r0 << 16;
        obj->Z = r0;

        /* Apply the layer effect using the modified Z. */
        call_applyLayerEffectToOWObject_8035694_result_sub_80A49B0 ae =
            call_applyLayerEffectToOWObject_8035694_sub_80A49B0((u32)(uintptr_t)obj + OBJ_Z_SUBSTRUCT);
        obj = G(OverworldMapObject, ae.r5);
        obj->Z = saved_z;  /* restore the real Z */

        r0 = ae.r0;
    } else {
        /* No Z adjustment: r0 is just the config byte we compared. */
        r0 = cfg->unk_03;
    }

    /* Set sprite priority (obj passed so the callee reads its data). */
    call_sprite_setPriority_8002E14_sub_80A49B0(r0, obj);

    /* Write the 32-bit field at config offset 4 into object word 0x2C. */
    call_sprite_setUnk0x2c(cfg->unk_04, ((ObjectHeader *)obj));

    /* Set the palette index from config byte 8. */
    call_sprite_setPalette_sub_80A49B0(cfg->unk_08, (u32)(uintptr_t)obj);

    /* Clear flags and shadow; mark the object's layer. */
    obj->CurState = 4;
    obj->Param3 = 0;
    obj->Param4 = 0;

    /* Fire the post-init event and return its r2. */
    call_event_80A4A08_result ev = call_event_80A4A08(obj, (uintptr_t)cfg);
    return ev.r2;
}

/* battleObject_initFromParams_80A49B0(r5 = sprite object, r7 = config block, r10 = [layer ctx]) -> r2 */
Next battleObject_initFromParams_80A49B0(void) {
    R2 = init_field_sprite(G(OverworldMapObject, R5), G(Rec_apply_entry_palette_entry, R7));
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

typedef struct { u32 r1, r2; } call_sprite_forceWhitePalette_result;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result call_sprite_forceWhitePalette(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result){ R1, R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_event_80A4A08(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_event_80A4A08(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result_event_80A4A08;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_event_80A4A08 call_sprite_loadAnimationData_event_80A4A08(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_event_80A4A08){ R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_event_80A4A08;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_event_80A4A08 call_sprite_update_event_80A4A08(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_event_80A4A08){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle-object event record offsets (r7). */
#define oEventRecord_Animation       0x2   /* u8: animation id for sprite_setAnimation */
#define oEventRecord_Palette         0x8   /* u8: palette used while EVENT_171C is clear */
#define oEventRecord_PaletteWhenFlag 0x9   /* u8: palette used while EVENT_171C is set */
#define oEventRecord_GateFlag        0xA   /* u16: flag that must be set to apply the entry */
#define oEventRecord_FlagA           0xC   /* u16: flag set on entry, cleared when applied */
#define oEventRecord_FlagB           0xE   /* u16: second flag, same handling as FlagA */

/* Battle-object offsets (r5). */
#define oEventObj_Phase      0x0   /* u8: 1 while the entry is pending, 3 once applied */
#define oEventObj_AnimFlags  0x6   /* u8: pending animation request bits */
#define oEventObj_Active     0x7   /* u8: 1 once the entry is applied, else 0 */

/* register form: the original leaves the palette in r4, an output of this function;
 * the later sprite calls may overwrite it or leave it in place, so it must be set before them */
static void keep_palette_in_r4(u32 palette) {
    R4 = palette;
}

/* Set both entry flags that are nonzero. */
static void set_entry_flags(Rec_apply_entry_palette_entry *entry) {
    u32 flag_a = entry->unk_0C;
    if (flag_a != 0)
        call_SetEventFlag_event_80A4A08(flag_a);
    u32 flag_b = entry->unk_0E;
    if (flag_b != 0)
        call_SetEventFlag_event_80A4A08(flag_b);
}

/* Clear both entry flags that are nonzero. */
static void clear_entry_flags(Rec_apply_entry_palette_entry *entry) {
    u32 flag_a = entry->unk_0C;
    if (flag_a != 0)
        call_ClearEventFlag_event_80A4A08(flag_a);
    u32 flag_b = entry->unk_0E;
    if (flag_b != 0)
        call_ClearEventFlag_event_80A4A08(flag_b);
}

/* Pick the palette (EVENT_171C selects the alternate one) and apply it.
 * A palette of 0xFF means "force white" first. */
static void apply_entry_palette(u32 obj, Rec_apply_entry_palette_entry *entry) {
    u32 palette = entry->unk_09;
    if (call_TestEventFlagFromImmediate_event_80A4A08(0x17, 0x1C))   /* EVENT_171C: Z set = clear */
        palette = entry->unk_08;
    keep_palette_in_r4(palette);
    if (palette == 0xFF)
        call_sprite_forceWhitePalette(obj);
    call_sprite_setPalette_event_80A4A08(palette, obj);
}

/* Apply an event record to a battle object. Returns the phase the object ends in
 * (1 = still pending, 3 = applied), which the original leaves in r6. */
u32 run_object_event(OverworldMapObject *obj, Rec_apply_entry_palette_entry *entry) {
    u32 phase = 1;

    obj->Param4 = 0;
    obj->Flags = phase;
    set_entry_flags(entry);

    /* A gated entry stays pending until its gate flag is set. */
    u32 gate = entry->unk_0A;
    bool gated_out = (gate != 0) && call_TestEventFlag_event_80A4A08(gate);

    if (!gated_out) {
        phase = 3;
        obj->Param4 = 1;
        obj->Flags = phase;
        clear_entry_flags(entry);
        apply_entry_palette((uintptr_t)obj, entry);
    }

    /* Switch animation when a request is pending for the active state. */
    if ((obj->Param3 & obj->Param4) != 0) {
        obj->Param3 = obj->Param4;
        call_sprite_setAnimation_event_80A4A08(entry->unk_02, ((ObjectHeader *)obj));
        obj = G(OverworldMapObject, call_sprite_loadAnimationData_event_80A4A08((uintptr_t)obj).r5);
    }

    call_sprite_update_event_80A4A08(obj);
    return phase;
}

/* event_80A4A08: r5 = battle object, r7 = event record; r6 = resulting phase. */
Next event_80A4A08(void) {
    R6 = run_object_event(G(OverworldMapObject, R5), G(Rec_apply_entry_palette_entry, R7));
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
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchState4Handler_80A4A98 ── */
void battle_object_enter_state4_latch_tile_pos(OverworldMapObject *obj);
void tick_spawner(Rec_pick_spawn_position_obj *obj);
UnscalableResult free_overworld_object(OverworldMapObject *objectPtr);

/* CurState is used directly as a byte offset into the three-entry handler table. */
enum {
    STATE_LATCH_TILE_POS = 0,
    STATE_TICK_SPAWNER = 4,
    STATE_FREE_OBJECT = 8
};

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
        *pass_value = free_overworld_object(obj).pass_or_after;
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
typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_80A4ACC;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80A4ACC call_GetPositiveSignedRNG_sub_80A4ACC(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80A4ACC){ R0, R2, R3, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r6; } call_SpawnOverworldMapObject_result;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result call_SpawnOverworldMapObject_sub_80A4ACC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r1, r2, r3, r10; bool z, n, c, v; } call_PlaySoundEffect_result_sub_80A4ACC;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80A4ACC call_PlaySoundEffect_sub_80A4ACC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80A4ACC){ R1, R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_explosionSpawnerTick_80A4ACC: periodic spawner. Counts down two timers in the object at r5.
 * When the spawn timer runs out it reloads it, spawns a map object at a
 * randomised position near the object's origin, and when the sound timer runs
 * out it reloads that and plays the hit sound (if the reload is non-zero). */

#define OBJ_SPAWN_TIMER   0x24  /* u32 countdown until the next spawn */
#define OBJ_SOUND_TIMER   0x28  /* u32 countdown until the next hit sound */
#define OBJ_SPAWN_RELOAD  0x05  /* u8: value the spawn countdown restarts from */
#define OBJ_SOUND_RELOAD  0x06  /* u8: value the sound countdown restarts from; 0 = silent */
#define OBJ_TABLE_SELECT  0x07  /* u8: bits 6-7 pick a coordinate table, bits 0-5 an entry */
#define OBJ_ORIGIN        0x0C  /* three u32 words: x, y, z origin of the spawn */
#define SPAWN_LAYER       2
#define SPAWN_FLAGS       0x140000

/* Counts a timer down. Returns true once it has run out (value <= 1, signed);
 * otherwise stores the decremented value and returns false. */
static bool countdown_done(u32 *timer_addr) {
    s32 remaining = *timer_addr;
    if (remaining <= 1)
        return true;
    *timer_addr = remaining - 1;
    return false;
}

/* Table value plus a random offset in -7..8 (one nibble of the random word),
 * moved into the high half-word. */
static u32 jitter_axis(s32 table_value, u32 random, u32 nibble_shift) {
    s32 offset = ((random >> nibble_shift) & 0xF) - 7;
    return (table_value + offset) << 16;
}

/* Spawn position = random jitter around a table entry, plus the coordinates
 * from the selected table, plus the object's origin. */
static void pick_spawn_position(Rec_pick_spawn_position_obj *obj, u32 *x, u32 *y, u32 *z) {
    u32 select = obj->unk_07;

    /* Each table entry is {base address, entry size}; the low 6 bits pick the entry. */
    const Rec_off_80A4B88 *table = &off_80A4B88[((select >> 6) & 3)];
    u32 coords_size = table->unk_04;
    Rec_pick_spawn_position_coords *coords = G(Rec_pick_spawn_position_coords, table->unk_00 + (select & 0x3F) * coords_size);

    /* Remainder of a random number divided by 8 picks a row of signed base offsets. */
    s32 slot = (s32)call_GetPositiveSignedRNG_sub_80A4ACC().r0 % 8;
    const Rec_byte_80A4BA4 *offsets = &byte_80A4BA4[slot];
    s32 base_x = offsets->unk_00;
    s32 base_y = offsets->unk_02;
    s32 base_z = offsets->unk_04;

    /* Second random number supplies the three jitter nibbles. */
    u32 jitter = call_GetPositiveSignedRNG_sub_80A4ACC().r0;

    *x = jitter_axis(base_x, jitter, 0) + coords->unk_00 + obj->unk_0C;
    *y = jitter_axis(base_y, jitter, 8) + coords->unk_04 + obj->unk_10;
    *z = jitter_axis(base_z, jitter, 16) + coords->unk_08 + obj->unk_14;
}

void tick_spawner(Rec_pick_spawn_position_obj *obj) {
    if (!countdown_done(&obj->unk_24))
        return;
    obj->unk_24 = obj->unk_05;

    u32 x, y, z;
    pick_spawn_position(obj, &x, &y, &z);
    call_SpawnOverworldMapObject_result spawn =
        call_SpawnOverworldMapObject_sub_80A4ACC(SPAWN_LAYER, x, y, z, SPAWN_FLAGS);

    if (!countdown_done(&obj->unk_28))
        return;
    u32 sound_reload = obj->unk_06;
    obj->unk_28 = sound_reload;
    if (sound_reload != 0)
        call_PlaySoundEffect_sub_80A4ACC(SOUND_HIT_BOMB_1, spawn.r2);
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
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── menu_stateDispatch_80A4BDC ── */
/* Calls the handler whose address the table gives. Table entries carry the
 * Thumb bit, which the call honours. The callee sees the battle object in R5. */
static void call_state_handler_menu_stateDispatch_80A4BDC(u32 handler_addr) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler_addr);
}

/* Looks up the handler for the menu object's state byte and runs it. */
static void run_menu_state(BattleObject *menu_object) {
    u8 state = menu_object->CurState;
    /* Table of state handler addresses, indexed by the pre-multiplied state byte */
    u32 handler_addr = off_80A4BF0[state / sizeof(*off_80A4BF0)];
    call_state_handler_menu_stateDispatch_80A4BDC(handler_addr);
}

/* menu_stateDispatch_80A4BDC: 080A4BDC-080A4BFC THUMB, bn6f asm29.s:325 */
Next menu_stateDispatch_80A4BDC(void) {
    u32 caller_lr = LR;            /* the call overwrites LR; the original pops it back */
    run_menu_state(G(BattleObject, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── sprite_setupEffect_80A4BFC ── */
/* register form: calls sprite_load outside this file, which has no typed C interface yet */
static void call_sprite_load(u32 tile_count, u32 tile_slot, u32 pal_slot) {
    R0 = tile_count;
    R1 = tile_slot;
    R2 = pal_slot;
    GUEST_CALL(sprite_load);
}

/* register form: calls checkZCoordModifiers_8031612 outside this file, which has no typed C interface yet */
static u32 call_checkZCoordModifiers(u32 coord_ptr) {
    R0 = coord_ptr;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return R0;
}

/* register form: calls applyLayerEffectToOWObject_8035694 outside this file, which has no typed C interface yet */
static void call_applyLayerEffectToOWObject(u32 coord_ptr) {
    R0 = coord_ptr;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void call_sprite_setPriority(void) {
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_sprite_setAnimation(u32 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_sprite_loadAnimationData(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void call_sprite_noShadow(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void call_sprite_setPalette(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_tickWithFlagReset_80A4C46 outside this file, which has no typed C interface yet */
static void call_sprite_tickWithFlagReset(void) {
    GUEST_CALL(sprite_tickWithFlagReset_80A4C46);
}

/* Sprite setup for a shockwave / effect overworld object: writes the "loaded" state byte,
 * loads the sprite graphics into VRAM, applies Z-coordinate and layer-effect transforms to
 * the object's coord triple, configures priority/animation/palette, then kicks off the
 * per-frame tick. Returns the original Z value loaded from offset 0x14, which the caller
 * observes in r6 (the assembly clobbers r6 with that load). */
static u32 setup_effect_sprite(OverworldMapObject *obj) {
    /* state byte = 3 ("sprite loaded") */
    obj->Flags = 3;

    /* sprite_load(tile_count = 0x80, tile_slot, palette_slot) */
    call_sprite_load(0x80, obj->Param3, obj->Param4);

    /* The two transform calls operate on the coord triple at obj+0xC and read a "Z bias"
     * from obj+0x14. The original saves r6 = [obj+0x14], runs checkZCoordModifiers (returns
     * a value to shift <<16 and write into obj+0x14), runs applyLayerEffectToOWObject (which
     * reads the shifted value), then restores [obj+0x14] to the saved value. */
    u32 saved_z = obj->Z;
    u32 z_mod   = call_checkZCoordModifiers((uintptr_t)obj + 0xC);
    obj->Z = z_mod << 16;
    call_applyLayerEffectToOWObject((uintptr_t)obj + 0xC);
    obj->Z = saved_z;

    /* Priority, animation, palette configuration. */
    call_sprite_setPriority();
    call_sprite_setAnimation(obj->Param1);
    call_sprite_loadAnimationData();
    call_sprite_noShadow();
    call_sprite_setPalette(obj->Param2);

    /* animation-step field = 4 */
    obj->CurState = 4;

    call_sprite_tickWithFlagReset();

    return saved_z;
}

/* sprite_setupEffect_80A4BFC: sprite setup for a shockwave/effect overworld object (writes the
 * state byte, loads the sprite, applies Z/layer transforms, sets up animation+palette,
 * kicks off the per-frame tick). r5 holds the object pointer; r6 is clobbered with
 * the original Z value loaded from offset 0x14. */
Next sprite_setupEffect_80A4BFC(void) {
    R6 = setup_effect_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_tickWithFlagReset_80A4C46 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    FRAME_PARAM_RESET_STATE = 0x80,
    SPRITE_RESET_STATE = 8
};

/* Reset the object's state on flagged frames before advancing its animation. */
SpriteUpdateResult sprite_tick_with_flag_reset(ObjectHeader *header, OverworldMapObject *object) {
    u32 frame_flags = read_sprite_frame_params(header).attr_flags;

    if (frame_flags & FRAME_PARAM_RESET_STATE)
        object->CurState = SPRITE_RESET_STATE;

    return sprite_update_frame(header);
}

/* sprite_tickWithFlagReset_80A4C46(r5 = object) -> r2 r4 r5 (r2 left by the sprite update) */
Next sprite_tickWithFlagReset_80A4C46(void) {
    SpriteUpdateResult update = sprite_tick_with_flag_reset(G(ObjectHeader, R5), G(OverworldMapObject, R5));
    R2 = update.r2;
    RETURN_TO_CALLER();
}

/* ── ow_freeOverworldMapObject_80A4C5C ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release an overworld map object. Returns the third value of the release:
 * the pass-through value (unscaled) or the flag word after the clear (scaled). */
static u32 free_overworld_map_object_ow_freeOverworldMapObject_80A4C5C(OverworldMapObject *mapObject) {
    UnscalableResult freed = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)mapObject);
    return freed.pass_or_after;
}

Next ow_freeOverworldMapObject_80A4C5C(void) {
    R2 = free_overworld_map_object_ow_freeOverworldMapObject_80A4C5C(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_stateDispatchStep_80A51C4 ── */
/* Calls a state's update handler at handler_addr with the registers the handlers expect:
 * r0 = handler address, r1 = state index, r7 = the NPC's state-table entry.
 * The handler is looked up at run time, so it can only be reached through its address. */
static void call_state_handler_npc_stateDispatchStep_80A51C4(u32 handler_addr, u32 state, u32 state_entry) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler_addr;
    R1 = state;
    R7 = state_entry;
    GUEST_CALL_ADDR(handler_addr);
}

/* Runs the current state's update handler for one NPC.
 * npc+4 is the NPC kind, which selects a 16-byte entry in the state table.
 * npc+8 is the current state, used as a byte offset into the handler table. */
static void npc_dispatch_state_step(OverworldMapObject *npc) {
    u32 kind = npc->Param1;
    u32 state = npc->CurState;
    u32 state_entry = A_byte_80A4C64 + 0x10 * kind;
    u32 handler_addr = off_80A51E0[state / sizeof(*off_80A51E0)];
    call_state_handler_npc_stateDispatchStep_80A51C4(handler_addr, state, state_entry);
}

/* Entry point. The original pushes lr on entry and pops it as its return address,
 * so the handler's use of lr does not matter: save the caller's lr and restore it
 * before returning. */
Next npc_stateDispatchStep_80A51C4(void) {
    u32 return_to = LR;
    npc_dispatch_state_step(G(OverworldMapObject, R5));
    LR = return_to;
    RETURN_TO_CALLER();
}

/* ── mapEntry_update_80A51F8 ── */
/* ---------- register-form helpers for game functions with no typed C interface yet ---------- */

/* register form: calls TestEventFlag outside this file, which has no typed C interface yet */
static bool test_event_flag_sub_80A51F8(u16 flag) {
    R0 = flag;
    GUEST_CALL(TestEventFlag);
    return !ZERO_FLAG();
}

/* register form: calls sprite_load outside this file, which has no typed C interface yet */
static void sprite_load_register(int sprite_id, int a2, int a3) {
    R0 = sprite_id;
    R1 = a2;
    R2 = a3;
    GUEST_CALL(sprite_load);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void sprite_setPriority_register(u8 priority) {
    R0 = priority;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_setAnimation_register(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_loadAnimationData_register(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_noShadow_register(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setUnk0x2c outside this file, which has no typed C interface yet */
static void sprite_setUnk0x2c_register(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setUnk0x2c);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void sprite_setPalette_register(int palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls ClearEventFlag outside this file, which has no typed C interface yet */
static void clear_event_flag_register(u16 flag) {
    R0 = flag;
    GUEST_CALL(ClearEventFlag);
}

/* register form: calls SetEventFlag outside this file, which has no typed C interface yet */
static void set_event_flag_register(u16 flag) {
    R0 = flag;
    GUEST_CALL(SetEventFlag);
}

/* register form: calls mapEntry_onUpdate_80A5268 outside this file, which has no typed C interface yet */
/* leftover unused: mapEntry_onUpdate_80A5268's r0 (it becomes mapEntry_update_80A51F8's r0 and flags, which its callers
 * do not read) */
static u32 call_sub_80A5268(void) {
    GUEST_CALL(mapEntry_onUpdate_80A5268);
    return R0;
}

/* register form: calls overworld_freeMapObjectWrapper_80A5350 outside this file, which has no typed C interface yet */
/* leftover unused: overworld_freeMapObjectWrapper_80A5350's r0 (it becomes mapEntry_update_80A51F8's r0 and flags, which its callers
 * do not read) */
static u32 call_sub_80A5350(void) {
    GUEST_CALL(overworld_freeMapObjectWrapper_80A5350);
    return R0;
}

/* ---------- typed function ---------- */

/* Entry-controller update. If the entry's trigger flag is set, load the sprite for it,
 * clear its two associated flags, and call mapEntry_onUpdate_80A5268. Otherwise set those flags,
 * mark the entry hidden, and call overworld_freeMapObjectWrapper_80A5350.
 * The output r0/flags come from whichever tail subroutine was called. */
static u32 update_entry(OverworldMapObject *ctrl_addr, Rec_update_entry_entry_addr *entry_addr) {
    u16 trigger   = entry_addr->unk_00;
    u8  sprite_a2 = entry_addr->unk_06;
    u8  sprite_a3 = entry_addr->unk_07;
    u8  priority  = entry_addr->unk_0C;
    u8  animation = entry_addr->unk_08;
    u8  unk0x2c   = entry_addr->unk_0A;
    u8  palette   = entry_addr->unk_0B;
    u16 flag2     = entry_addr->unk_02;
    u16 flag4     = entry_addr->unk_04;

    if (test_event_flag_sub_80A51F8(trigger)) {
        /* trigger set -> show the entry */
        ctrl_addr->Flags = 3;

        sprite_load_register(0x80, sprite_a2, sprite_a3);
        sprite_setPriority_register(priority);
        sprite_setAnimation_register(animation);
        sprite_loadAnimationData_register();
        sprite_noShadow_register();
        sprite_setUnk0x2c_register(unk0x2c << 24);
        sprite_setPalette_register(palette);

        clear_event_flag_register(flag2);
        clear_event_flag_register(flag4);

        ctrl_addr->CurState = 4;
        return call_sub_80A5268();
    } else {
        /* trigger clear -> hide the entry */
        set_event_flag_register(flag2);
        set_event_flag_register(flag4);
        ctrl_addr->CurState = 0x10;
        return call_sub_80A5350();
    }
}

/* ---------- thin adapter ---------- */

Next mapEntry_update_80A51F8(void) {
    R0 = update_entry(G(OverworldMapObject, R5), G(Rec_update_entry_entry_addr, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── mapEntry_onUpdate_80A5268 ── */
/* Sub-object struct accessed via r7:
 *   +0x0: u16 flag_a
 *   +0x2: u16 flag_b
 *   +0x4: u16 flag_c
 *   +0x7: u8  state
 *   +0x8: u8  anim_a
 *   +0x9: u8  anim_b
 *   +0xE: u16 sound_id
 *
 * Parent struct (r5) fields written:
 *   +0x08: u8  next_sub_state
 *   +0x24: u32 zero
 */

/* register form: calls TestEventFlag outside this file, which has no typed C interface yet */
static bool test_event_flag_sub_80A5268(u16 flag) {
    R0 = flag;
    GUEST_CALL(TestEventFlag);
    return !ZERO_FLAG();          /* Z set => flag clear */
}

/* register form: calls SetEventFlag outside this file, which has no typed C interface yet */
static void set_event_flag(u16 flag) {
    R0 = flag;
    GUEST_CALL(SetEventFlag);
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_effect_sub_80A5268(u16 sound_id) {
    R0 = sound_id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_set_anim(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_load_animation_data(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_update outside this file, which has no typed C interface yet */
static void sprite_update_fn(void) {
    GUEST_CALL(sprite_update);
}

/* register form: calls screenFade_80062C8 outside this file, which has no typed C interface yet */
static u32 screen_fade_80062C8(void) {
    GUEST_CALL(screenFade_80062C8);
    return R0;
}

/* Sub-object step dispatch. r7 is the sub-object, r5 the parent; reads sub-state to
 * drive animation/sound updates and writes the next sub-state to the parent. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void sub_80A5268_impl(Rec_sub_80A5268_impl_r7 *r7, OverworldMapObject *r5, u32 entry_r2) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    R5 = (u32)(uintptr_t)r5;
    u16 flag_a = r7->unk_00;
    if (test_event_flag_sub_80A5268(flag_a))
        goto done;

    /* Common fade tick: if bit 1 of the fade result is clear, fall into the
     * state-driven branches below. */
    {
        u32 fade = screen_fade_80062C8();
        if (!((fade >> 2) & 1)) {
            u8 sub_state = r7->unk_07;
            if (sub_state == 1) {
                u8 anim_a = r7->unk_08;
                u8 anim_b = r7->unk_09;
                sprite_set_anim(anim_b);
                sprite_load_animation_data();
                set_event_flag(r7->unk_04);
                r5->Timer = 0;
                r5->CurState = 0x0C;
                goto done;
            } else {
                u16 sound = r7->unk_0E;
                if (sound != 0xFFFF)
                    play_sound_effect_sub_80A5268(sound);
            }
        }
    }

    /* Shared tail: set flag_c, then branch on anim_b vs anim_a. */
    set_event_flag(r7->unk_04);
    {
        u8 anim_a = r7->unk_08;
        u8 anim_b = r7->unk_09;
        if (anim_b == anim_a) {
            set_event_flag(r7->unk_02);
            r5->CurState = 0x10;
        } else {
            sprite_set_anim(anim_b);
            sprite_load_animation_data();
            r5->CurState = 0x08;
        }
    }

done:
    sprite_update_fn();
    R5 = kept_r5;
}

/* mapEntry_onUpdate_80A5268(r2, r4, r5=parent, r6, r7=sub, r10, lr) -> preserved */
Next mapEntry_onUpdate_80A5268(void) {
    /* r7/r5 are inputs the typed function consumes; lr is left as-is by the original
     * (`pop {pc}` returns via the saved lr). No other output is computed here. */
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
    FRAME_FLAG_EVENT = 0x80,            /* bit of the current frame's parameters that signals the event */
    SPRITE_STATE_EVENT_SIGNALED = 0x10  /* stored in the sprite once its event flag has been raised */
};

/* Per-frame sprite update. If the current frame's parameters have FRAME_FLAG_EVENT set, raise the
 * event flag named in the record and mark the sprite as done. Then run the regular sprite update
 * and return its result. */
static SpriteUpdateResult update_sprite_frame(OverworldMapObject *sprite, Rec_update_sprite_frame_record *record) {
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
    R2 = update.r2;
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
    ROAR_ANIM_DONE_MASK = 0x80,  /* frame parameter bit: animation finished */
    ROAR_STATE_DONE = 0x10,      /* object state written when the roar ends */

    ROAR_START_FRAME = 0x32,
    ROAR_MIDDLE_FRAME = 0x4A,
    ROAR_END_FRAME = 0x5D,

    ROAR_START_SOUND = 0x14C,    /* roar starts */
    ROAR_MIDDLE_SOUND = 0xE6,    /* roar mid-section */
    ROAR_END_SOUND = 0x99        /* roar ends */
};

static SpriteUpdateResult beast_roar_cutscene_tick(OverworldMapObject *obj, Rec_beast_roar_cutscene_tick_params *params) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);

    if (frame.attr_flags & ROAR_ANIM_DONE_MASK) {
        call_SetEventFlag_object_beastRoarCutsceneTick(params->unk_02);
        obj->CurState = ROAR_STATE_DONE;
    } else {
        u32 timer = ++obj->Timer;

        /* the animation index of the current frame goes along as the sound parameter */
        if (timer == ROAR_START_FRAME)
            play_sound_effect(ROAR_START_SOUND, frame.anim_index);
        else if (timer == ROAR_MIDDLE_FRAME)
            play_sound_effect(ROAR_MIDDLE_SOUND, frame.anim_index);
        else if (timer == ROAR_END_FRAME)
            play_sound_effect(ROAR_END_SOUND, frame.anim_index);
    }

    return sprite_update_frame((ObjectHeader *)obj);
}

/* object_beastRoarCutsceneTick (0x080A5304): r5 = object, r7 = parameter block */
Next object_beastRoarCutsceneTick(void) {
    SpriteUpdateResult update = beast_roar_cutscene_tick(G(OverworldMapObject, R5), G(Rec_beast_roar_cutscene_tick_params, R7));
    R2 = update.r2;
    RETURN_TO_CALLER();
}

/* ── overworld_freeMapObjectWrapper_80A5350 ── */
/* overworld_freeMapObjectWrapper_80A5350: thin wrapper that calls FreeOverworldMapObject and pops PC.
 * Register contract:
 *   inputs:  r5 lr
 *   outputs: nz c v r0 r1 r2 r3 r5 lr
 *   clobbers: -
 *   preserved: r5
 *
 * The original just tail-calls FreeOverworldMapObject (passing lr through) and
 * returns via `pop {pc}`. Since lr is the caller-supplied return address, the
 * typed function can simply invoke the outer helper with no arguments and let
 * the GUEST_CALL sequence leave whatever FreeOverworldMapObject leaves in the
 * registers/flags. */

/* register form: calls FreeOverworldMapObject outside this file, which has no typed C interface yet */
static void call_FreeOverworldMapObject(void) {
    GUEST_CALL(FreeOverworldMapObject);
}

Next overworld_freeMapObjectWrapper_80A5350(void) {
    call_FreeOverworldMapObject();
    RETURN_TO_CALLER();
}

/* ── dispatchModeHandler_80A5428 ── */
/* Result registers of the mode handler. dispatchModeHandler_80A5428's contract exposes
 * r2/r5/r10/r11: r5 and r10 are passed through to the handler and come
 * back possibly updated, r2 and r11 are results the handler leaves
 * behind. A handler that never touches r2/r11 keeps the value the
 * caller had, which falls out naturally from reading the live
 * registers after the call. */
struct HandlerResult {
    u32 r2;
    u32 r5;
    u32 r10;
    u32 r11;
};

/* register form: the mode handlers are reached through the jump table at
 * off_80A543C ("mov lr, pc / bx r0"), so no generated wrapper covers
 * them. The helper seeds r0 = table entry, r1 = mode byte and r5/r10
 * exactly as the original leaves them at the call, performs that single
 * call, then collects the handler's r2/r5/r10/r11. */
static struct HandlerResult dispatch_mode_handler(u32 handlerAddr, u32 mode,
                                                  u32 objectPtr, u32 r10val) {
    struct HandlerResult out;

    R0 = handlerAddr;
    R1 = mode;
    R5 = objectPtr;
    R10 = r10val;
    GUEST_CALL_ADDR(handlerAddr);

    out.r2 = R2;
    out.r5 = R5;
    out.r10 = R10;
    out.r11 = R11;
    return out;
}

/* Pick the handler for this object's current state. The state byte is
 * added to the table address directly (no scaling), then the loaded
 * entry is called with the entry and the state as arguments.
 * objectAddr is the same object as obj, as the handler expects its guest address. */
static struct HandlerResult dispatch_mode(BattleObject *obj, u32 objectAddr) {
    u32 mode = obj->CurState;
    /* Mode handler jump table, indexed by the unscaled state byte */
    u32 handler = off_80A543C[mode / sizeof(*off_80A543C)];
    return dispatch_mode_handler(handler, mode, objectAddr, A_eToolkit);
}

/* dispatchModeHandler_80A5428: dispatch to the mode handler of the object in r5
 * (the toolkit rides along). Results: r2 r5 r10 r11 as the handler leaves them. */
Next dispatchModeHandler_80A5428(void) {
    struct HandlerResult res = dispatch_mode(G(BattleObject, R5), R5);
    R2 = res.r2;
    R5 = res.r5;
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── sub_80A5448 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapEntryPair lookup_map_entry_pair(BattleObject *object);
typedef struct { Rec_setup_sprite_from_map_table *first_entry; Rec_setup_sprite_from_map_entry *second_entry; } call_lookupMapEntryPair_80A54A4_result;
/* generated wrapper: lookupMapEntryPair_80A54A4 calls its typed function lookup_map_entry_pair directly (C values, no guest registers) */
static inline call_lookupMapEntryPair_80A54A4_result call_lookupMapEntryPair_80A54A4(u32 object) {
    MapEntryPair result = lookup_map_entry_pair(G(BattleObject, object));
    return (call_lookupMapEntryPair_80A54A4_result){ result.first_entry, result.second_entry };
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
static inline u32 call_sprite_loadAnimationData_sub_80A5448(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
    return object;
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

typedef struct { u32 update_value; } call_sub_80A5494_result;
SpriteUpdateResult sprite_update_tail(ObjectHeader *header);
/* generated wrapper: sprite_runUpdateTrampoline_80A5494 calls its typed function sprite_update_tail directly (C values, no guest registers) */
static inline call_sub_80A5494_result call_sub_80A5494(ObjectHeader *r5) {
    SpriteUpdateResult result = sprite_update_tail(r5);
    return (call_sub_80A5494_result){ result.r2 };
}

/* Results of sub_80A5448 that the adapter writes back to guest registers. */

/* Sets up a battle object's sprite from its map entry pair.
 * The result holds the value from the final sprite update, the two caller values handed back as they
 * went in, and the object's address as the caller passed it. */
SpriteSetupResult setup_sprite_from_map(OverworldMapObject *object, u32 caller_first_value, u32 caller_second_value) {
    enum {
        SPRITE_LOAD_FLAGS_sub_80A5448 = 0x80,
        SPRITE_OAM_PRIORITY = 2,
        STATE_AFTER_SPRITE_SETUP = 4
    };
    Rec_setup_sprite_from_map_table *table;     /* map entry table */
    Rec_setup_sprite_from_map_entry *entry;     /* map entry pair */
    u32 anim_id;
    call_lookupMapEntryPair_80A54A4_result lookup;
    ObjectHeader *sprite;                       /* the object as sprite_load hands it back */
    BattleObject *fields;                       /* same object, for its parameter and state bytes */
    call_sub_80A5494_result last;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
    lookup = call_lookupMapEntryPair_80A54A4((uintptr_t)object);
    table = lookup.first_entry;
    entry = lookup.second_entry;

    /* Store the entry's two 16-bit values, shifted to the top half of each word. */
    object->X = entry->unk_00 << 16;
    object->Y = entry->unk_02 << 16;
    object->Z = 0;

    sprite = call_sprite_load_sub_80A5448(SPRITE_LOAD_FLAGS_sub_80A5448, table->unk_00, table->unk_01, (ObjectHeader *)object);
    fields = (BattleObject *)sprite;

    anim_id = table->unk_02;
    fields->Param2 = anim_id;
    call_sprite_setAnimation_sub_80A5448(anim_id, sprite);

    /* The wrapper hands back the same object, so the pointer stays valid. */
    call_sprite_loadAnimationData_sub_80A5448((uintptr_t)sprite);
    call_sprite_noShadow_sub_80A5448(sprite);
    call_sprite_setPriority_8002E14(SPRITE_OAM_PRIORITY, sprite);

    fields->Param2 = table->unk_03;
    fields->CurState = STATE_AFTER_SPRITE_SETUP;

    last = call_sub_80A5494(sprite);

    return (SpriteSetupResult){ last.update_value, caller_first_value, (uintptr_t)object, caller_second_value };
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
    R2 = sprite_update_tail(G(ObjectHeader, R5)).r2;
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
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── lookupMapEntryPair_80A54A4 ── */
/* Two results of lookupMapEntryPair_80A54A4: the entries from both tables. */

enum {
    OVERWORLD_TABLE_SLOT = 2,   /* map group 0x85 always reads table slot 2 */
    SELECTOR_ENTRY_BYTES = 4    /* bytes per selector entry */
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
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD)
        table_slot = OVERWORLD_TABLE_SLOT;
    else
        table_slot = game_state->MapNumber;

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
/* battleObject_panelSnapshotBufferInit_80A54F0 (0x080A54F0)
 *
 * Dispatches to one of three per-object handlers, chosen by the byte at
 * the object's CurState field. The table at A_off_80A5504 holds the handler
 * addresses at byte offsets 0, 4 and 8. The handler runs with the panel
 * snapshot buffer address preloaded and returns to the caller of this
 * function.
 *
 * The callee's register effects are the output contract. The push/pop pair
 * is not reproduced, since the function returns through RETURN_TO_CALLER().
 */

/* Table of handler addresses, indexed by the byte offset stored in the object's state. */
static u32 panel_snapshot_handler_for(BattleObject *obj) {
    u32 tableOffset = obj->CurState;   /* the state byte is already a byte offset into the table */
    return off_80A5504[tableOffset / sizeof(*off_80A5504)];   /* ROM handler table */
}

/* Calls the selected handler through its code address (register form:
 * the handler's own register outputs are left in place). */
static void panel_snapshot_call_handler(u32 handler) {
    GUEST_CALL_ADDR(handler);
}

static void panel_snapshot_dispatch(BattleObject *obj) {
    u32 handler = panel_snapshot_handler_for(obj);
    panel_snapshot_call_handler(handler);
}

/* sub_80A54F0(r5 = object, r10, lr) -> r2 r4 r5 r6 r10 r11 (set by callee) */
Next battleObject_panelSnapshotBufferInit_80A54F0(void) {
    R6 = A_unk_2013960;             /* handler expects the snapshot buffer address set before the call */
    panel_snapshot_dispatch(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_bbsObjectInit_80A5514 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline OverworldMapObject *call_sprite_load_sub_80A5514(u32 flags2, u32 category, u32 index, OverworldMapObject *object) {
    load_object_sprite_sprite_load(flags2, category, index, ((ObjectHeader *)object));
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A5514(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sub_80A5514(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
    return object;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A5514(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r0, r4, r5; Rec_ow_obj_spawn_setup_cur_r6 *r6; u32 r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_sub_80A5514;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_sub_80A5514 call_applyLayerEffectToOWObject_8035694_sub_80A5514(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_sub_80A5514){ R0, R4, R5, G(Rec_ow_obj_spawn_setup_cur_r6, R6), R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; } call_sprite_setPriority_8002E14_result_sub_80A5514;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_sub_80A5514 call_sprite_setPriority_8002E14_sub_80A5514(u32 r0, OverworldMapObject *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, (ObjectHeader *)r5);
    return (call_sprite_setPriority_8002E14_result_sub_80A5514){ result.sprite };
}

typedef struct { u32 r3, r4, r5; Rec_ow_obj_spawn_setup_cur_r6 *r6; u32 r7, r10; } call_PlaySoundEffect_result_sub_80A5514;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80A5514 call_PlaySoundEffect_sub_80A5514(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80A5514){ R3, R4, R5, G(Rec_ow_obj_spawn_setup_cur_r6, R6), R7, R10 };
}

typedef struct { u32 r2, r10, r11; } call_sub_80A5588_result;
/* register form: generated wrapper: owMapObject_bbsObjectUpdate_80A5588 has no typed C interface yet */
static inline call_sub_80A5588_result call_sub_80A5588(OverworldMapObject *r5, Rec_ow_obj_spawn_setup_cur_r6 *r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = (u32)(uintptr_t)r6;
    GUEST_CALL(owMapObject_bbsObjectUpdate_80A5588);
    return (call_sub_80A5588_result){ R2, R10, R11 };
}

/* Spawn/setup an overworld object: assign a sprite (with special id for map group 0x85),
 * load graphics + animation, apply layer effects and priority, remember position,
 * play the entry sound (unless the "no-sound" flag is set), then advance sub-state
 * to 4 and tail-dispatch to the per-state handler owMapObject_bbsObjectUpdate_80A5588.
 *
 * The original's pop restores r4-r7 (including r5, r6), so the caller-visible r5 is
 * always the input value regardless of what the callees do to it. */


sub_80A5514_result ow_obj_spawn_setup(OverworldMapObject *ow_obj, Rec_ow_obj_spawn_setup_src_obj *src_obj, Toolkit *toolkit) {
    /* State byte -> "spawning" (3). */
    ow_obj->Flags = 3;

    /* Pick sprite id: map group 0x85 gets 0x4E, all others get 0x0B. */
    GameState *game_state = toolkit->GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 sprite_id = (map_group == MAP_GROUP_OVERWORLD) ? 0x4E : 0x0B;

    /* Load the sprite (layer 0x80, tile 0x1C). Returns updated handle in r5. */
    OverworldMapObject *sl = call_sprite_load_sub_80A5514(0x80, 0x1C, sprite_id, ow_obj);
    OverworldMapObject *cur_r5 = sl;

    /* Set animation index from the source object's byte 5. */
    call_sprite_setAnimation_sub_80A5514(src_obj->unk_05, ((ObjectHeader *)cur_r5));

    /* Load animation data (updates handle), then remove the shadow. */
    u32 lad = call_sprite_loadAnimationData_sub_80A5514((u32)(uintptr_t)cur_r5);
    cur_r5 = G(OverworldMapObject, lad);
    call_sprite_noShadow_sub_80A5514(((ObjectHeader *)cur_r5));

    /* Apply layer effect to the sprite handle at cur_r5+0xC; may rewrite r5, r6, r10. */
    call_applyLayerEffectToOWObject_8035694_result_sub_80A5514 al =
        call_applyLayerEffectToOWObject_8035694_sub_80A5514((u32)(uintptr_t)cur_r5 + 0xC);
    cur_r5 = G(OverworldMapObject, al.r5);
    Rec_ow_obj_spawn_setup_cur_r6 *cur_r6 = al.r6;

    /* Set sprite draw priority (r0 and r5 consumed; no relevant outputs tracked). */
    call_sprite_setPriority_8002E14_sub_80A5514(al.r0, cur_r5);

    /* Store the current position as the "previous position" pair. */
    cur_r5->Timer = (u32)cur_r5->X;
    cur_r5->ExtraWord28 = (u32)cur_r5->Y;

    /* Reset animation frame counters, set state timeout, copy animation index. */
    cur_r5->Param2 = 0;
    cur_r5->Param3 = 0;
    cur_r5->ExtraWord2c = 0x12;
    cur_r5->Param4 = cur_r6->unk_05;

    /* If "no-sound" flag bit 0 is clear, play the generic entry sound (0x17F). */
    if ((cur_r5->Param1 & 1) == 0) {
        call_PlaySoundEffect_result_sub_80A5514 se = call_PlaySoundEffect_sub_80A5514(0x17F, 1);
        cur_r5 = G(OverworldMapObject, se.r5);
        cur_r6 = se.r6;
        /* For a completely unflagged object, start the source's countdown timer. */
        if (cur_r5->Param1 == 0)
            cur_r6->unk_0F = 0x0A;
    }

    /* Advance sub-state to 4. */
    cur_r5->CurState = 4;

    /* Tail-dispatch to per-state handler; original pop restores r5. */
    call_sub_80A5588_result h = call_sub_80A5588(cur_r5, cur_r6);

    sub_80A5514_result res;
    res.r2 = h.r2;
    res.r5 = (uintptr_t)ow_obj;
    res.r10 = h.r10;
    res.r11 = h.r11;
    return res;
}

/* owMapObject_bbsObjectInit_80A5514(r5 = ow_object, r6 = source_object, r10 = toolkit) -> r2 r5 r10 r11 */
Next owMapObject_bbsObjectInit_80A5514(void) {
    sub_80A5514_result res = ow_obj_spawn_setup(G(OverworldMapObject, R5), G(Rec_ow_obj_spawn_setup_src_obj, R6), G(Toolkit, R10));
    R2 = res.r2;
    R5 = res.r5;
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── owMapObject_bbsObjectUpdate_80A5588 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result_owMapObject_bbsObjectUpdate_80A5588;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F40 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result_owMapObject_bbsObjectUpdate_80A5588 call_cutscene_checkOriginalCutsceneScriptPos_8036F40_owMapObject_bbsObjectUpdate_80A5588(void) {
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F40);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result_owMapObject_bbsObjectUpdate_80A5588){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_owMapObject_bbsObjectUpdate_80A5588;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F58 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_owMapObject_bbsObjectUpdate_80A5588 call_cutscene_checkOriginalCutsceneScriptPos_8036F58_owMapObject_bbsObjectUpdate_80A5588(void) {
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F58);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_owMapObject_bbsObjectUpdate_80A5588){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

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

void update_bobbing_camera_and_play_chime(OverworldMapObject *cam, GameState *bbs);
typedef struct { OverworldMapObject *cam; u32 bbs; } call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4_result;
/* generated wrapper: reqBBS_updateBobbingCameraAndPlayChime_80A55D4 calls its typed function update_bobbing_camera_and_play_chime directly (C values, no guest registers) */
static inline call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4_result call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(OverworldMapObject *cam, GameState *bbs) {
    update_bobbing_camera_and_play_chime(cam, bbs);
    return (call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4_result){ cam, (u32)(uintptr_t)bbs };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r4, r5, r6, r10, r11; } call_checkBbsReqFlag_80A5744_result;
/* register form: generated wrapper: checkBbsReqFlag_80A5744 has no typed C interface yet */
static inline call_checkBbsReqFlag_80A5744_result call_checkBbsReqFlag_80A5744(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(checkBbsReqFlag_80A5744);
    return (call_checkBbsReqFlag_80A5744_result){ R4, R5, R6, R10, R11 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_owMapObject_bbsObjectUpdate_80A5588;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_owMapObject_bbsObjectUpdate_80A5588 call_sprite_update_owMapObject_bbsObjectUpdate_80A5588(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_owMapObject_bbsObjectUpdate_80A5588){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* owMapObject_bbsObjectUpdate_80A5588: per-frame BBS object update.
 * Returns early if a cutscene, the chat box, or the player is busy. Otherwise
 * it runs the bobbing camera and chime, checks the BBS request if it is still
 * pending, and always ends with sprite_update. The registers the callees
 * leave behind (r4, r10, r11, r2) are kept by the guest state, so the adapter
 * writes no outputs. */

/* Returns true when the BBS request should be checked this frame: neither
 * BBS event flag is set and the object's state byte at +8 is not 2. */
static bool bbs_request_pending(Rec_bbs_request_pending_object *object) {
    /* EVENT_4EA (bank 4, flag 0xEA): set means no request */
    if (!call_TestEventFlagFromImmediate(4, 0xEA))
        return false;
    /* EVENT_4EB (bank 4, flag 0xEB): set means no request */
    if (!call_TestEventFlagFromImmediate(4, 0xEB))
        return false;
    /* Object state byte at +8 must not be 2 */
    return object->unk_08 != 2;
}

void bbs_object_update(OverworldMapObject *r5, u32 object) {
    /* Bail out if any cutscene, chat box, or player-busy check is active */
    if (!call_cutscene_checkOriginalCutsceneScriptPos_8036F40_owMapObject_bbsObjectUpdate_80A5588().z)
        return;
    if (!call_cutscene_checkOriginalCutsceneScriptPos_8036F58_owMapObject_bbsObjectUpdate_80A5588().z)
        return;
    if (!call_chatbox_mask_eFlags2009F38(0x80))   /* 0x80: chat box flag */
        return;
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462())
        return;

    /* Bobbing camera and chime; it returns the updated r5 and r6 */
    call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4_result chime =
        call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(r5, G(GameState, object));
    r5 = chime.cam;
    object = chime.bbs;

    /* Check the pending BBS request if it is still wanted */
    if (bbs_request_pending(G(Rec_bbs_request_pending_object, object))) {
        call_checkBbsReqFlag_80A5744_result request =
            call_checkBbsReqFlag_80A5744((uintptr_t)r5, object);
        r5 = G(OverworldMapObject, request.r5);
        object = request.r6;
    }

    call_sprite_update_owMapObject_bbsObjectUpdate_80A5588(r5);
}

/* Thin adapter: r5 and r6 are the inputs. The typed function returns nothing,
 * and the callees leave their outputs in the guest registers. */
Next owMapObject_bbsObjectUpdate_80A5588(void) {
    bbs_object_update(G(OverworldMapObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── freeMapObject_80A55CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, mask_or_addr, pass_or_after, offset_or_mask, object; bool z, n, c, v; } call_FreeOverworldMapObject_result;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result call_FreeOverworldMapObject_sub_80A55CC(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result){ result.value, result.mask_or_addr, result.pass_or_after, result.offset_or_mask, ((u32)(uintptr_t)r5), ((u32)result.flags_a + (u32)result.flags_b == 0), ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0), ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a), (((~((u32)result.flags_a ^ (u32)result.flags_b) & ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >> 31) != 0) };
}

/* Frees an overworld map object through FreeOverworldMapObject and hands back
 * the two values the release leaves for the caller. */

FreeMapObjectResult free_map_object(OverworldMapObject *object) {
    call_FreeOverworldMapObject_result freed = call_FreeOverworldMapObject_sub_80A55CC(object);
    return (FreeMapObjectResult){ freed.pass_or_after, freed.object };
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
typedef struct { u32 in_region, sound_param, camera; GameState *bbs; } call_sub_80A5690_result;
struct sub_80A5690_result test_camera_in_map_regions(OverworldMapObject *camera, GameState *param_r6);
/* generated wrapper: ow_testCameraInMapRegions_80A5690 calls its typed function test_camera_in_map_regions directly (C values, no guest registers) */
static inline call_sub_80A5690_result call_sub_80A5690(OverworldMapObject *cam, GameState *bbs) {
    struct sub_80A5690_result result = test_camera_in_map_regions(cam, bbs);
    return (call_sub_80A5690_result){ result.r0, result.r2, ((u32)(uintptr_t)cam), bbs };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

enum {
    BOB_TIMER_FRAMES          = 0x12,  /* frames until the next bob cycle */
    BOB_PHASE_FINISHED        = 1,     /* idle until the timer restarts the bob */

    BOB_AXIS_PLUS_X           = 0,
    BOB_AXIS_PLUS_Y           = 1,
    BOB_AXIS_MINUS_X          = 2,     /* any other axis value moves along -Y */

    BBS_SLOT_CHIME_SUPPRESSED = 2,
    BBS_CHIME_COOLDOWN_FRAMES = 10,

    SFX_BBS_CHIME             = 0x17F,
    EVENT_FLAG_4EB_GROUP      = 0x4,
    EVENT_FLAG_4EB_INDEX      = 0xEB
};

/* Advances the bobbing BBS camera by one frame. */
void update_bobbing_camera_and_play_chime(OverworldMapObject *cam, GameState *bbs) {
    /* Count the bob timer down; when it runs out, reload it and restart the bob phase. */
    if (--cam->ExtraWord2c == 0) {
        cam->ExtraWord2c = BOB_TIMER_FRAMES;
        cam->Param3 = 0;
    }
    if (cam->Param3 == BOB_PHASE_FINISHED)
        return;

    /* Step the bob by the amount the message picker returns. */
    u32 step = pick_bbs_msg_for_map_group();

    switch (cam->Param4) {  /* bob axis */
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
        ProjectionResult projection = project_object_to_screen_sub_8003694(
            (Rec_project_object_to_screen_sub_8003694_obj_ptr *)&cam->X);
        sound_param = projection.visible;
        if (projection.visible != 0) {
            /* Still on screen: queue the move for a later frame. */
            cam->Param2 = 1;
            return;
        }
    }

    /* Event flag 0x4EB, or the suppressing BBS state, removes the object. */
    if (!call_TestEventFlagFromImmediate_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(EVENT_FLAG_4EB_GROUP, EVENT_FLAG_4EB_INDEX)
        || bbs->ChatboxMessageSlot == BBS_SLOT_CHIME_SUPPRESSED) {
        cam->CurState = CUR_STATE_DESTROY;
        return;
    }

    /* Apply a queued move: the target offsets become current and the bob phase ends. */
    if (cam->Param2 == 0)
        return;
    cam->X = cam->Timer;        /* queued X offset */
    cam->Y = cam->ExtraWord28;  /* queued Y offset */
    cam->Param2 = 0;
    cam->Param3 = BOB_PHASE_FINISHED;

    /* Play the chime unless it is still cooling down. */
    if (bbs->BGMusicIndicator != 0)
        return;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
HotspotBoundary get_hotspot_boundary_for_map_group(GameState *game_state);
typedef struct { u32 first; u32 second; } call_sub_80A5724_result;
/* generated wrapper: owMap_getHotspotBoundaryForMapGroup_80A5724 calls its typed function get_hotspot_boundary_for_map_group directly (C values, no guest registers) */
static inline call_sub_80A5724_result call_sub_80A5724(GameState *game_state) {
    HotspotBoundary result = get_hotspot_boundary_for_map_group(game_state);
    return (call_sub_80A5724_result){ result.first, result.second };
}

/* ow_testCameraInMapRegions_80A5690: Test whether the camera position (stored at r5+0xC, r5+0x10)
 * falls within any rectangular region associated with the current map group.
 * Region tables are indexed by a per-map-group selector. For each region
 * entry, the center (x-8, y+8) is scaled to 16.16 fixed-point, the axis
 * distances to the camera are computed, and owMap_getHotspotBoundaryForMapGroup_80A5724 provides a per-axis
 * radius threshold (also scaled to 16.16). The camera is "inside" that
 * region if both distances are at most the corresponding thresholds.
 *
 * Returns r0 = 1 (inside) or 0 (outside); r2 = the last X threshold
 * computed (leftover from the region loop). */


struct sub_80A5690_result test_camera_in_map_regions(OverworldMapObject *camera, GameState *param_r6) {
    /* Determine which region table to use for this map. */
    GameState *gameState = G(GameState, LD32((u32)(uintptr_t)&eToolkit + oToolkit_GameStatePtr));
    u32 regionIndex;
    if (LD8((u32)(uintptr_t)gameState + oGameState_MapGroup) == 0x85)
        regionIndex = 2;
    else
        regionIndex = LD8((u32)(uintptr_t)gameState + 5);

    /* Load the region coordinate table and its entry count. */
    Rec_test_camera_in_map_regions_regionTable *regionTable = G(Rec_test_camera_in_map_regions_regionTable, LD32(A_off_80A5714 + regionIndex * 4));
    u32 entryCount  = LD8(A_dword_80A5720 + regionIndex);
    ST8((u32)(uintptr_t)camera + 6, entryCount);

    /* Camera position in 16.16 fixed-point. */
    s32 camX = (s32)LD32((u32)(uintptr_t)camera + 0xC);
    s32 camY = (s32)LD32((u32)(uintptr_t)camera + 0x10);

    u32 lastThresholdX = 0;

    /* Do-while loop: always executes the body at least once. */
    for (u32 i = 0; ; i++) {
        /* Region center scaled to 16.16, with -8/+8 offset baked in. */
        s32 boxX = ((s32)(s16)LDS16((u32)(uintptr_t)regionTable + i * 4) - 8) << 16;
        s32 boxY = ((s32)(s16)LDS16((u32)(uintptr_t)regionTable + i * 4 + 2) + 8) << 16;

        /* Absolute axis distance from region center to camera. */
        s32 dx = (boxX >= camX) ? boxX - camX : camX - boxX;
        s32 dy = (boxY >= camY) ? boxY - camY : camY - boxY;

        /* register form: owMap_getHotspotBoundaryForMapGroup_80A5724 reads its distance parameters from
         * the guest stack at [SP] and [SP+4]; C has no equivalent way to
         * place arguments below the frame pointer for a stack-padded callee. */
        u32 savedSP = SP;
        SP = savedSP - 8;
        ST32(SP,     (u32)dx);
        ST32(SP + 4, (u32)dy);
        call_sub_80A5724_result thresh = call_sub_80A5724(param_r6);
        dx = (s32)LD32(SP);
        dy = (s32)LD32(SP + 4);
        SP = savedSP;

        /* Scale thresholds to 16.16 and test containment. */
        u32 scaledX = (thresh.first) << 16;
        u32 scaledY = (thresh.second) << 16;
        lastThresholdX = scaledX;

        if ((s32)dx <= (s32)scaledX && (s32)dy <= (s32)scaledY)
            return (struct sub_80A5690_result){1, lastThresholdX};

        /* Advance loop counter; exit when all entries checked. */
        if (i + 1 >= (s32)entryCount)
            return (struct sub_80A5690_result){0, lastThresholdX};
    }
}

/* ow_testCameraInMapRegions_80A5690(r5 = camera, r6, r10 = toolkit, lr) -> r0, r2; preserves r5, r6 */
Next ow_testCameraInMapRegions_80A5690(void) {
    struct sub_80A5690_result res = test_camera_in_map_regions(G(OverworldMapObject, R5), G(GameState, R6));
    R0 = res.r0;
    R2 = res.r2;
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
    BBS_REQUEST_VALUE_BASE = 0xC0,  /* BBS request values are offset by this amount */
    BBS_REQ_FLAG_GROUP = 4,         /* event flag EVENT_4EA: group */
    BBS_REQ_FLAG_INDEX = 0xEA       /* event flag EVENT_4EA: index */
};

/* checkBbsReqFlag_80A5744: if the saved BBS request byte is nonzero, take the live BBS request
 * value (minus the base) and compare it with the saved byte of the other object. If they differ,
 * set event flag EVENT_4EA. */
void check_bbs_req_flag(OverworldNPCObject *saved_obj, OverworldNPCObject *compare_obj) {
    if (saved_obj->MovementDistance == 0)
        return;
    u32 request_value = check_player_script_trigger_reqBBS_81409E4();
    if (request_value - BBS_REQUEST_VALUE_BASE == compare_obj->MovementDistance)
        return;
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
    if (eToolkit.GameStatePtr->MapGroup == MAP_GROUP_OVERWORLD)
        return byte_80A579C;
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
/* Calls through a code address read from a table. Register form: the table
 * slot address and the table index come in as the first two parameters and are
 * placed in r0 and r1 for the callee. The handler address is read from the
 * slot (the table is indexed unscaled, as the original does), and the call goes
 * through that address with lr set to the return point, as bx-based dispatch
 * does. */
static void call_guest_addr(u32 target, u32 index) {
    /* register form: no struct for the custom-op handler table */
    target = LD32(target + index);
    GUEST_CALL_ADDR(target);
}

/* Look up the AI custom-op handler for this AI data by its B-button ability
 * byte and call it. The handler receives the AI data and the table index, and
 * leaves its results in the guest registers. */
static void dispatch_ai_custom_op(AIData *aiData) {
    u32 abilityIndex = aiData->BLeftAbility;
    call_guest_addr(A_off_80A57C0, abilityIndex);
}

/* Dispatch the AI custom op for the AI data in r5. r6 is set to the
 * shared unk_2011A90 buffer before the handler runs, and the caller's return
 * address is restored afterward. */
Next battleObject_dispatchAICustomOp_80A57AC(void) {
    u32 returnAddr = LR;
    R6 = A_unk_2011A90;
    dispatch_ai_custom_op(G(AIData, R5));
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPlayerBeastOutShrine_80A57D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initPlayerBeastOutShrine_80A57D0;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initPlayerBeastOutShrine_80A57D0 call_sprite_load_battleObject_initPlayerBeastOutShrine_80A57D0(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initPlayerBeastOutShrine_80A57D0){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initPlayerBeastOutShrine_80A57D0(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initPlayerBeastOutShrine_80A57D0;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initPlayerBeastOutShrine_80A57D0 call_sprite_loadAnimationData_battleObject_initPlayerBeastOutShrine_80A57D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initPlayerBeastOutShrine_80A57D0){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initPlayerBeastOutShrine_80A57D0(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_battleObject_initPlayerBeastOutShrine_80A57D0;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_battleObject_initPlayerBeastOutShrine_80A57D0 call_applyLayerEffectToOWObject_8035694_battleObject_initPlayerBeastOutShrine_80A57D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_battleObject_initPlayerBeastOutShrine_80A57D0){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline void call_sprite_setPriority_8002E14_battleObject_initPlayerBeastOutShrine_80A57D0(u32 priority, u32 object) {
    set_sprite_priority_sprite_setPriority_8002E14(priority, G(ObjectHeader, object));
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initPlayerBeastOutShrine_80A57D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r4, r5; } call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_result_battleObject_initPlayerBeastOutShrine_80A57D0;
/* register form: generated wrapper: battle_setPlayerDirectionAndAnimFromAIState_80A5890 has no typed C interface yet */
static inline call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_result_battleObject_initPlayerBeastOutShrine_80A57D0 call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_battleObject_initPlayerBeastOutShrine_80A57D0(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_setPlayerDirectionAndAnimFromAIState_80A5890);
    return (call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_result_battleObject_initPlayerBeastOutShrine_80A57D0){ R4, R5 };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battleObject_initPlayerBeastOutShrine_80A57D0(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_80A5A1C_result;
/* register form: generated wrapper: battleObject_restoreSavedPosAndFacePlayer_80A5A1C has no typed C interface yet */
static inline call_sub_80A5A1C_result call_sub_80A5A1C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_restoreSavedPosAndFacePlayer_80A5A1C);
    return (call_sub_80A5A1C_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r10, r11; } call_battleObject_updateBeastOutPwrAtk_80A5828_result;
/* register form: generated wrapper: battleObject_updateBeastOutPwrAtk_80A5828 has no typed C interface yet */
static inline call_battleObject_updateBeastOutPwrAtk_80A5828_result call_battleObject_updateBeastOutPwrAtk_80A5828(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_updateBeastOutPwrAtk_80A5828);
    return (call_battleObject_updateBeastOutPwrAtk_80A5828_result){ R2, R10, R11 };
}

/* battleObject_initPlayerBeastOutShrine_80A57D0 (080A57D0-080A5828):
 * Sets up the player's sprite, then clears the object's state fields.
 * Returns the registers the callers expect. */


BeastOutInitResult initPlayerBeastOutShrine(OverworldMapObject *obj) {
    u32 ctx4, ctx6, ctx7;

    obj->Flags = 1;                                    /* mark the object active */

    call_sprite_load_result_battleObject_initPlayerBeastOutShrine_80A57D0 loaded = call_sprite_load_battleObject_initPlayerBeastOutShrine_80A57D0(0x80, 0x18, 0x3C, (uintptr_t)obj);
    ctx4 = loaded.r4;
    obj = G(OverworldMapObject, loaded.r5);

    call_sprite_setAnimation_battleObject_initPlayerBeastOutShrine_80A57D0(0, ((ObjectHeader *)obj));

    call_sprite_loadAnimationData_result_battleObject_initPlayerBeastOutShrine_80A57D0 anim = call_sprite_loadAnimationData_battleObject_initPlayerBeastOutShrine_80A57D0((uintptr_t)obj);
    ctx4 = anim.r4;
    obj = G(OverworldMapObject, anim.r5);

    call_sprite_noShadow_battleObject_initPlayerBeastOutShrine_80A57D0(((ObjectHeader *)obj));

    /* applies to the object's sub-part at offset 0xC */
    call_applyLayerEffectToOWObject_8035694_result_battleObject_initPlayerBeastOutShrine_80A57D0 layer =
        call_applyLayerEffectToOWObject_8035694_battleObject_initPlayerBeastOutShrine_80A57D0((uintptr_t)obj + 0xC);
    ctx4 = layer.r4;
    obj = G(OverworldMapObject, layer.r5);
    ctx6 = layer.r6;
    ctx7 = layer.r7;

    call_sprite_setPriority_8002E14_battleObject_initPlayerBeastOutShrine_80A57D0(layer.r0, (uintptr_t)obj);
    call_sprite_setPalette_battleObject_initPlayerBeastOutShrine_80A57D0(0, (uintptr_t)obj);

    call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_result_battleObject_initPlayerBeastOutShrine_80A57D0 dir =
        call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_battleObject_initPlayerBeastOutShrine_80A57D0(ctx4, (uintptr_t)obj, ctx6);
    ctx4 = dir.r4;
    obj = G(OverworldMapObject, dir.r5);

    obj->ExtraWord30 = 0;
    obj->Param3 = 0;
    obj->CurAction = 0;

    /* event flag 0x5F2: high byte in r0, low byte in r1 */
    bool flagTest =
        call_TestEventFlagFromImmediate_battleObject_initPlayerBeastOutShrine_80A57D0(0x5, 0xF2);
    if (!flagTest) {                              /* flag set: Z is clear */
        call_sub_80A5A1C_result beastOut = call_sub_80A5A1C((uintptr_t)obj);
        ctx4 = beastOut.r4;
        obj = G(OverworldMapObject, beastOut.r5);
        ctx6 = beastOut.r6;
        ctx7 = beastOut.r7;
    }

    obj->CurState = 4;

    call_battleObject_updateBeastOutPwrAtk_80A5828_result pwr =
        call_battleObject_updateBeastOutPwrAtk_80A5828(ctx4, (uintptr_t)obj, ctx6, ctx7);

    BeastOutInitResult out = { pwr.r2, ctx4, (uintptr_t)obj, ctx6, pwr.r10, pwr.r11 };
    return out;
}

Next battleObject_initPlayerBeastOutShrine_80A57D0(void) {
    BeastOutInitResult res = initPlayerBeastOutShrine(G(OverworldMapObject, R5));
    R2 = res.r2; R4 = res.r4; R5 = res.r5; R6 = res.r6; R10 = res.r10; R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateBeastOutPwrAtk_80A5828 ── */
void copy_actor_index_to_battle_flags(BattleObject *actor_addr);
/* generated wrapper: battle_copyActorIndexToBattleFlags_80A5A5C calls its typed function copy_actor_index_to_battle_flags directly (C values, no guest registers) */
static inline void call_battle_copyActorIndexToBattleFlags_80A5A5C(BattleObject *actor_addr) {
    copy_actor_index_to_battle_flags(actor_addr);
}

u32 run_setup_and_enter(u32 r4, u32 r5, u32 r6, u32 r7, u32 return_addr);
void pan_camera_to_beast_out_target(OverworldMapObject *object, Rec_copy_position_offset_player *beast_obj, u32 moved_in);
void set_player_direction_and_anim_from_ai_state(OverworldMapObject *player_obj, Rec_copy_position_offset_player *ai_state);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    ATTACK_STEP_IDLE = 0,
    ATTACK_STEP_PLAYBACK = 1,
    ATTACK_STEP_FINISH = 3,
    STARTUP_PENDING = 0,
    STARTUP_DONE = 1,
    SETUP_RETURN_ADDRESS = 0x080A585D  /* code address following the call of the setup routine */
};

/* Update the Beast Out Power Attack object each frame, driven by the owner's attack step.
 * The object's CurAction byte records whether the start-up copy has been done. */
static SpriteUpdateResult updateBeastOutPwrAtk(OverworldMapObject *obj, Rec_copy_position_offset_player *owner,
                                               u32 camera_moved_in, u32 setup_context) {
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

        /* Advance the playback step. */
        if (run_setup_and_enter(startup, (uintptr_t)obj, (uintptr_t)owner, setup_context,
                                SETUP_RETURN_ADDRESS) == 0) {
            /* Playback finished: reset the step and start-up phase, then go idle. */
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
    SpriteUpdateResult update = updateBeastOutPwrAtk(G(OverworldMapObject, entry_r5), G(Rec_copy_position_offset_player, entry_r6), entry_r4, entry_r7);
    R2 = update.r2;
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

/* ow_releaseMapObjectOnCustomOp_80A5888(r5 = map object) -> r1, r2, r3 */
Next ow_releaseMapObjectOnCustomOp_80A5888(void) {
    UnscalableResult released = release_map_object_on_custom_op(G(OverworldMapObject, R5));
    R1 = released.mask_or_addr;
    R2 = released.pass_or_after;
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

/* battle_setPlayerDirectionAndAnimFromAIState_80A5890: r4 r5 r6 r10 lr -> r4 r5 */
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

    if (camera_stepShared(camera, BEAST_OUT_PAN_STEP, moved_in) == CAMERA_STILL_MOVING)
        return; /* keep panning */

    /* Arrived: clear the pan flag and latch the position offset */
    beast_obj->unk_07 = 0;
    OffsetTriple offset = copy_position_offset(beast_obj, object);
    object->X = offset.a;
    object->Y = offset.b;
    object->Z = offset.c;
}

/* battleObject_panCameraToBeastOutTarget_80A58AC: r4 r5 r6 r7 -> r5 r10 r11 */
Next battleObject_panCameraToBeastOutTarget_80A58AC(void) {
    pan_camera_to_beast_out_target(G(OverworldMapObject, R5), G(Rec_copy_position_offset_player, R6), R4);
    RETURN_TO_CALLER();
}

/* ── owPlayer_setupPrologue_80A58E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: owPlayer_copyPositionOffset has no typed C interface yet */
static inline void call_sub_80A5954(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(owPlayer_copyPositionOffset);
}

typedef struct { u32 r4, r5; } call_sub_80A596C_result;
/* register form: generated wrapper: owPlayer_setDirectionAnimThunk has no typed C interface yet */
static inline call_sub_80A596C_result call_sub_80A596C(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(owPlayer_setDirectionAnimThunk);
    return (call_sub_80A596C_result){ R4, R5 };
}

typedef struct { u32 r0, r4; } call_sub_80A59B8_result;
/* register form: generated wrapper: battleObject_selectDirectionTableValue_80A59B8 has no typed C interface yet */
static inline call_sub_80A59B8_result call_sub_80A59B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_selectDirectionTableValue_80A59B8);
    return (call_sub_80A59B8_result){ R0, R4 };
}

/*
 * owPlayer_setupPrologue_80A58E0 - battle setup prologue shared with the routine that follows.
 *
 * It saves r4-r7 and its return address on the stack (the shared continuation
 * at loc_80A58FA pops that same frame when it finishes), then runs three
 * initialisation steps:
 *   1. owPlayer_copyPositionOffset with the incoming r5/r6,
 *   2. owPlayer_setDirectionAnimThunk with its counter argument r4 cleared to 0,
 *   3. battleObject_selectDirectionTableValue_80A59B8 with the r5 value step 2 produced.
 * Finally it copies the step 3 result into r2 and branches into the shared
 * body at loc_80A58FA, which produces the outgoing r0/r5/r6/r8-r12 and
 * returns straight to owPlayer_setupPrologue_80A58E0's caller through the saved lr.
 */

/* Address of the shared continuation body (the disassembly's loc_80A58FA;
 * given directly as a constant because that label has no A_ macro here). */
#define LOC_80A58FA 0x080A58FAu

/* Branch into the shared continuation at loc_80A58FA.
 * register form: the continuation is only ever entered by a bare branch in
 * the original, so it has to be invoked through its code address; it reads
 * the result pair r0/r2 and the counters r4/r5, and it pops the frame the
 * setup pushed in order to return to owPlayer_setupPrologue_80A58E0's caller. */
static u32 enter_shared_body(u32 result, u32 counter, u32 value5) {
    R0 = result;
    R2 = result;
    R4 = counter;
    R5 = value5;
    GUEST_CALL_ADDR(LOC_80A58FA);
    return R0;
}

/* register form: the pushed r4-r7/lr frame has to sit on the guest stack,
 * because the shared body at loc_80A58FA pops it to return to the caller. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 run_setup_and_enter(u32 r4, u32 r5, u32 r6, u32 r7, u32 return_addr) {
    /* the guest calls below take these registers from here */
    R4 = r4;
    R6 = r6;
    R7 = r7;
    /* push {r4-r7,lr} - kept for the shared body's epilogue. */
    SP -= 20;
    ST32(SP, r4);
    ST32(SP + 4, r5);
    ST32(SP + 8, r6);
    ST32(SP + 12, r7);
    ST32(SP + 16, return_addr);

    /* Step 1 works on r5/r6 as passed in. */
    call_sub_80A5954(r5, r6);

    /* Step 2 starts with its counter argument r4 cleared to 0; it updates
     * r4/r5, and step 3 continues from the r5 it leaves behind. */
    call_sub_80A596C_result step2 = call_sub_80A596C(0, r5);

    /* Step 3 yields the value the shared body receives in r0 (the original
     * copies it to r2 with "mov r2, r0"); its r4 is live at the branch. */
    call_sub_80A59B8_result step3 = call_sub_80A59B8(step2.r5);

    return enter_shared_body(step3.r0, step3.r4, step2.r5);
}

Next owPlayer_setupPrologue_80A58E0(void) {
    R0 = run_setup_and_enter(R4, R5, R6, R7, LR);
    RETURN_TO_CALLER();
}

/* ── camera_stepTowardsTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result_camera_stepTowardsTarget;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_camera_stepTowardsTarget call_checkZCoordModifiers_8031612_camera_stepTowardsTarget(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_camera_stepTowardsTarget){ R0, R4, R5, R8, R9, R10, R11, R12 };
}

/* One axis of the camera's approach to its target. The position moves by `step` toward
 * `target`, but only when the remaining distance is at least `step`; otherwise it stays put.
 * Returns true and the new position in *newPos if it moved. */
static bool camera_axisStep(s32 pos, s32 target, s32 step, s32 *newPos) {
    if (pos == target)
        return false;
    if (pos < target) {
        if ((s32)(target - (u32)pos) < step)
            return false;
        *newPos = pos + (u32)step;
    } else {
        if ((pos - target) < step)
            return false;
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
        call_checkZCoordModifiers_8031612_result_camera_stepTowardsTarget z = call_checkZCoordModifiers_8031612_camera_stepTowardsTarget((u32)(uintptr_t)obj + 0xC);
        obj->unk_14 = z.r0 << 16;
        obj->unk_20 = z.r0 << 16;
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
/* Offsets: the source vector lives in the owPlayer object (r6) at 0x7C..0x84,
 * and is copied to the destination object (r5) at 0x24..0x2C. */
#define OWPLAYER_OFFSET_VEC_A 0x7C
#define OWPLAYER_OFFSET_VEC_B 0x80
#define OWPLAYER_OFFSET_VEC_C 0x84
#define DEST_OFFSET_VEC_A     0x24
#define DEST_OFFSET_VEC_B     0x28
#define DEST_OFFSET_VEC_C     0x2C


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
/* Address of loc_80A597A: the shared body of the set-direction-animation code.
 * The label has no A_ macro, so it is spelled out here. */
#define LOC_SET_DIRECTION_ANIM_BODY 0x080A597Au

/* register form: loc_80A597A is the middle of another routine. It expects the
 * {r4, lr} frame this thunk pushes and pops it itself (pop {r4,pc}), so that
 * frame has to be built on the guest stack, as the original does, before
 * jumping into the shared code. r4 comes back through that pop. r5..r12 are
 * saved here and written back after the call so they end as the original
 * leaves them. */
static void run_set_direction_anim_body(u32 direction, u32 animation) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    u32 saved_r9 = R9, saved_r10 = R10, saved_r11 = R11, saved_r12 = R12;

    SP -= 8;
    ST32(SP, R4);
    ST32(SP + 4, LR);
    R0 = direction;
    R1 = animation;
    GUEST_CALL_ADDR(LOC_SET_DIRECTION_ANIM_BODY);

    R5 = saved_r5;   R6 = saved_r6;   R7 = saved_r7;   R8 = saved_r8;
    R9 = saved_r9;   R10 = saved_r10; R11 = saved_r11; R12 = saved_r12;
}

/* Re-apply the overworld player's current facing direction and animation
 * through the shared set-direction-animation code.
 * The header names these two fields oOWPlayerObject_Z and oOWPlayerObject_NextX,
 * which do not match a facing direction and an animation. The names are kept
 * as the header has them; check them against the game before relying on them. */
static void owplayer_reapply_direction_anim(OWPlayerObject *player) {
    u32 direction = player->Z;
    u32 animation = player->NextX;
    run_set_direction_anim_body(direction, animation);
}

/* owPlayer_setDirectionAnimThunk(r5 = overworld player object) */
Next owPlayer_setDirectionAnimThunk(void) {
    owplayer_reapply_direction_anim(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── owPlayer_setDirectionAnimFromOffset_80A5974 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_ReadOWPlayerObjectCoords_result_owPlayer_setDirectionAnimFromOffset_80A5974;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_owPlayer_setDirectionAnimFromOffset_80A5974 call_ReadOWPlayerObjectCoords_owPlayer_setDirectionAnimFromOffset_80A5974(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_owPlayer_setDirectionAnimFromOffset_80A5974){ R0, R1 };
}

/* register form: generated wrapper: battle_calcAngleOctant_800118A has no typed C interface yet */
static inline u32 call_battle_calcAngleOctant_800118A_owPlayer_setDirectionAnimFromOffset_80A5974(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_calcAngleOctant_800118A);
    return R0;
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_owPlayer_setDirectionAnimFromOffset_80A5974(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_owPlayer_setDirectionAnimFromOffset_80A5974;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_owPlayer_setDirectionAnimFromOffset_80A5974 call_sprite_loadAnimationData_owPlayer_setDirectionAnimFromOffset_80A5974(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_owPlayer_setDirectionAnimFromOffset_80A5974){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_owPlayer_setDirectionAnimFromOffset_80A5974(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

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
    if (anim == obj->ExtraWord30)
        return;
    call_sprite_setAnimation_owPlayer_setDirectionAnimFromOffset_80A5974(anim, (uintptr_t)obj);
    call_sprite_loadAnimationData_owPlayer_setDirectionAnimFromOffset_80A5974((uintptr_t)obj);
    call_sprite_noShadow_owPlayer_setDirectionAnimFromOffset_80A5974((uintptr_t)obj);
    obj->ExtraWord30 = anim;
}

/* Shared body (entry 0x080A597A): octant of the offset from the object; octant 0 is a no-op. */
static void direction_anim_from_offset(OverworldMapObject *obj, u32 x, u32 y) {
    u32 dx = x - obj->X;
    u32 dy = y - obj->Y;
    u32 octant = call_battle_calcAngleOctant_800118A_owPlayer_setDirectionAnimFromOffset_80A5974(dx, dy);
    if (octant == 0)
        return;
    direction_anim_from_octant(obj, octant);
}

/* Head of owPlayer_setDirectionAnimFromOffset_80A5974: fetch the player's coordinates first. */
void set_direction_anim_from_player_offset(OverworldMapObject *obj) {
    call_ReadOWPlayerObjectCoords_result_owPlayer_setDirectionAnimFromOffset_80A5974 coords = call_ReadOWPlayerObjectCoords_owPlayer_setDirectionAnimFromOffset_80A5974();
    direction_anim_from_offset(obj, coords.r0, coords.r1);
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
    ANGLE_45_DEGREES_battleObject_selectDirectionTableValue_80A59B8 = 0x20,      /* a full turn is 256 angle units */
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
static u32 pick_direction_value(OverworldMapObject *obj) {
    u32 dx = obj->Timer - obj->X;
    u32 dy = obj->ExtraWord28 - obj->Y;
    u32 angle = call_calcAngle_800117C_sub_80A59B8(dx, dy);

    u32 index = (angle == ANGLE_45_DEGREES_battleObject_selectDirectionTableValue_80A59B8 || angle == ANGLE_225_DEGREES_battleObject_selectDirectionTableValue_80A59B8) ? 1 : 0;
    u32 offset = index << 2;

    Joypad *joypad_ptr = eToolkit.JoypadPtr;
    u32 keys = joypad_ptr->Held & FACE_AND_MENU_KEYS_MASK;

    bool use_alternate = (keys == ONLY_B_HELD);
    if (!use_alternate) {
        /* the wrapper returns true when the flag is clear */
        use_alternate = !call_TestEventFlagFromImmediate_sub_80A59B8(ALTERNATE_TABLE_FLAG_HIGH,
                                                                    ALTERNATE_TABLE_FLAG_LOW);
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

/* ── battle_beastOutDispatch_80A5AD4 ── */
/* battle_beastOutDispatch_80A5AD4: 080A5AD4-080A5AF8 THUMB, bn6f asm29.s:1766
 * Runs the beast-out handler selected by the state byte of the battle object.
 * The handler table is indexed by that byte, as in the original (not scaled by 4).
 * The handler sets the output registers. */

/* register form: the handler is reached through a code address (mov lr, pc; bx r0).
 * It runs with r0 = handler address, r1 = state offset, r6 = work area. */
void call_beast_out_handler(u32 handler, u32 state, u32 work_area) {
    R0 = handler;
    R1 = state;
    R6 = work_area;
    GUEST_CALL_ADDR(handler);
}

static void beast_out_dispatch(BattleObject *object) {
    /* the current state byte selects the handler */
    u32 state = object->CurState;
    /* Beast-out handler table, entries are Thumb addresses (bit 0 set) */
    u32 handler = off_80A5AE8[state / sizeof(*off_80A5AE8)];
    call_beast_out_handler(handler, state, A_unk_2011A90);
}

/* battle_beastOutDispatch_80A5AD4: inputs r5 (battle object), r10, lr */
Next battle_beastOutDispatch_80A5AD4(void) {
    beast_out_dispatch(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastOutInit_80A5AF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_beastOutInit_mapEntry *r0; u32 r2; } call_battle_beastOutGetMapEntry_result;
/* register form: generated wrapper: battle_beastOutGetMapEntry has no typed C interface yet */
static inline call_battle_beastOutGetMapEntry_result call_battle_beastOutGetMapEntry(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_beastOutGetMapEntry);
    return (call_battle_beastOutGetMapEntry_result){ G(Rec_beastOutInit_mapEntry, R0), R2 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_beastOutInit_80A5AF8;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_beastOutInit_80A5AF8 call_sprite_load_battle_beastOutInit_80A5AF8(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_beastOutInit_80A5AF8){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_beastOutInit_80A5AF8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_beastOutInit_80A5AF8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_beastOutInit_80A5AF8 call_sprite_loadAnimationData_battle_beastOutInit_80A5AF8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_beastOutInit_80A5AF8){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_beastOutInit_80A5AF8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_battle_beastOutInit_80A5AF8;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_battle_beastOutInit_80A5AF8 call_applyLayerEffectToOWObject_8035694_battle_beastOutInit_80A5AF8(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_battle_beastOutInit_80A5AF8){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_battle_beastOutInit_80A5AF8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

u32 beast_out_check_unlock_flag(OverworldMapObject *obj);
/* generated wrapper: battle_beastOutCheckUnlockFlag calls its typed function beast_out_check_unlock_flag directly (C values, no guest registers) */
static inline void call_battle_beastOutCheckUnlockFlag(OverworldMapObject *obj) {
    beast_out_check_unlock_flag(obj);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battle_beastOutInit_80A5AF8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void load_beast_out_form_params(OverworldMapObject *object, Rec_load_beast_out_form_params_dest *dest);
typedef struct { u32 object; u32 dest; } call_battle_loadBeastOutFormParams_result;
/* generated wrapper: battle_loadBeastOutFormParams calls its typed function load_beast_out_form_params directly (C values, no guest registers) */
static inline call_battle_loadBeastOutFormParams_result call_battle_loadBeastOutFormParams(u32 object, u32 dest) {
    load_beast_out_form_params(G(OverworldMapObject, object), G(Rec_load_beast_out_form_params_dest, dest));
    return (call_battle_loadBeastOutFormParams_result){ object, dest };
}

beast_out_regs beast_out_tick_battle_beastOutTick_80A5B70(u32 entry_r4, u32 entry_r5, u32 entry_r6);
/* generated wrapper: battle_beastOutTick_80A5B70 calls its typed function beast_out_tick_battle_beastOutTick_80A5B70 directly (C values, no guest registers) */
static inline void call_battle_beastOutTick_80A5B70(u32 r5, u32 r6) {
    beast_out_tick_battle_beastOutTick_80A5B70(0, r5, r6);
}

/* Registers battle_beastOutInit hands back. The original pops r4-r6 from its
 * stack frame, so the caller sees their entry values again. */
typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
} BeastOutInitRegs;

/* Sets up the beast-out object at beastOut with the form parameter arg6.
 * savedR4 is the caller's r4, returned unchanged.
 * r4 holds the map entry pointer across the callees (they preserve it), so the
 * port tracks it in mapEntry instead of reading the r4 that a wrapper returns. */
static BeastOutInitRegs beastOutInit(u32 savedR4, OverworldMapObject *beastOut, u32 arg6) {
    BeastOutInitRegs regs = { savedR4, (uintptr_t)beastOut, arg6 };
    Rec_beastOutInit_mapEntry *mapEntry;
    OverworldMapObject *obj = beastOut;   /* object pointer, follows the r5 the callees leave */
    Rec_load_beast_out_form_params_dest *param = G(Rec_load_beast_out_form_params_dest, arg6);     /* form parameter, follows the r6 the callees leave */
    u32 formId;

    obj->Flags = 3;          /* beast-out phase = 3 */

    mapEntry = call_battle_beastOutGetMapEntry((uintptr_t)obj).r0;
    if (mapEntry == 0)
        return regs;      /* no map entry for this beast-out: nothing else to set up */

    /* Copy the three 16-bit header words into the upper halves of the object's words. */
    obj->X = mapEntry->unk_00 << 16;
    obj->Y = mapEntry->unk_02 << 16;
    obj->Z = mapEntry->unk_04 << 16;

    {
        call_sprite_load_result_battle_beastOutInit_80A5AF8 loaded = call_sprite_load_battle_beastOutInit_80A5AF8(0x80, 0x18, 0x3C, (uintptr_t)obj);
        obj = G(OverworldMapObject, loaded.r5);
    }

    /* Form id from the map entry drives the animation and the stored field. */
    formId = mapEntry->unk_06;
    obj->Param2 = formId;
    obj->ExtraWord34 = formId;
    call_sprite_setAnimation_battle_beastOutInit_80A5AF8(formId, ((ObjectHeader *)obj));

    {
        call_sprite_loadAnimationData_result_battle_beastOutInit_80A5AF8 anim = call_sprite_loadAnimationData_battle_beastOutInit_80A5AF8((uintptr_t)obj);
        obj = G(OverworldMapObject, anim.r5);
    }
    call_sprite_noShadow_battle_beastOutInit_80A5AF8(((ObjectHeader *)obj));

    {
        call_applyLayerEffectToOWObject_8035694_result_battle_beastOutInit_80A5AF8 layer =
            call_applyLayerEffectToOWObject_8035694_battle_beastOutInit_80A5AF8((uintptr_t)obj + 0x0C);
        obj = G(OverworldMapObject, layer.r5);
        param = G(Rec_load_beast_out_form_params_dest, layer.r6);
        call_sprite_setPriority_8002E14_battle_beastOutInit_80A5AF8(layer.r0, (uintptr_t)obj);
    }

    /* Map entry byte 7 becomes the object's byte 6; the object is then marked active. */
    obj->Param3 = mapEntry->unk_07;
    obj->Param4 = 1;
    obj->Timer = 0;

    call_battle_beastOutCheckUnlockFlag(obj);

    /* Load the form parameters only if event flag 0x5F2 (EVENT_5F2) is set.
     * The flag test returns Z set when the flag is clear. */
    {
        bool flagTest =
            call_TestEventFlagFromImmediate_battle_beastOutInit_80A5AF8(5, 0xF2);
        if (!flagTest) {
            call_battle_loadBeastOutFormParams_result form =
                call_battle_loadBeastOutFormParams((uintptr_t)obj, (uintptr_t)param);
            obj = G(OverworldMapObject, form.object);
            param = G(Rec_load_beast_out_form_params_dest, form.dest);
        }
    }

    obj->CurState = 4;      /* beast-out phase = 4 */
    call_battle_beastOutTick_80A5B70((uintptr_t)obj, (uintptr_t)param);
    return regs;
}

/* battle_beastOutInit_80A5AF8: r5 = object, r6 = form parameter; r4, r5, r6 restored.
 * The callees overwrite lr, so the caller's return address is saved on entry and
 * put back before returning. */
Next battle_beastOutInit_80A5AF8(void) {
    u32 returnAddr = LR;
    BeastOutInitRegs regs = beastOutInit(R4, G(OverworldMapObject, R5), R6);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTick_80A5B70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7, r10, r11; } call_battle_ai_checkBeastOutTrigger_80A5C74_result;
u32 battle_ai_checkBeastOutTrigger(OverworldMapObject *obj);
/* register form: generated wrapper: battle_ai_checkBeastOutTrigger_80A5C74 runs its typed function battle_ai_checkBeastOutTrigger directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_ai_checkBeastOutTrigger_80A5C74_result call_battle_ai_checkBeastOutTrigger_80A5C74(AIData *r5) {
    R5 = (u32)(uintptr_t)r5;
    R0 = battle_ai_checkBeastOutTrigger(G(OverworldMapObject, R5));
    return (call_battle_ai_checkBeastOutTrigger_80A5C74_result){ R0, R5, R6, R7, R10, R11 };
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_battle_beastOutTick_80A5B70(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

typedef struct { u32 r0; OverworldMapObject *r5; u32 r6; } call_battle_aiBeastSPageStep_80A5C9C_result;
/* register form: generated wrapper: battle_aiBeastSPageStep_80A5C9C has no typed C interface yet */
static inline call_battle_aiBeastSPageStep_80A5C9C_result call_battle_aiBeastSPageStep_80A5C9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_aiBeastSPageStep_80A5C9C);
    return (call_battle_aiBeastSPageStep_80A5C9C_result){ R0, G(OverworldMapObject, R5), R6 };
}

typedef struct { u32 r5; } call_sprite_syncAnimation_result;
u32 sync_animation(u32 sprite);
/* generated wrapper: sprite_syncAnimation calls its typed function sync_animation directly (C values, no guest registers) */
static inline call_sprite_syncAnimation_result call_sprite_syncAnimation(ObjectHeader *r5) {
    u32 result = sync_animation((u32)(uintptr_t)r5);
    return (call_sprite_syncAnimation_result){ result };
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battle_beastOutTick_80A5B70(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void set_event_flag_from_index(OverworldMapObject *entry);
/* generated wrapper: e_setFlagFromIndexTable calls its typed function set_event_flag_from_index directly (C values, no guest registers) */
static inline void call_e_setFlagFromIndexTable_battle_beastOutTick_80A5B70(OverworldMapObject *entry) {
    set_event_flag_from_index(entry);
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
}

typedef struct { u32 r0, r5, r6, r10, r11; } call_sprite_initFromObject_result;
/* register form: generated wrapper: sprite_initFromObject has no typed C interface yet */
static inline call_sprite_initFromObject_result call_sprite_initFromObject(u32 r4, Rec_copy_anim_target_from_object_sprite *r5, u32 r6) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(sprite_initFromObject);
    return (call_sprite_initFromObject_result){ R0, R5, R6, R10, R11 };
}

BeastOutRegs beast_out_update_sub_80A5EC8(u32 obj, u32 other);
typedef struct { u32 value; u32 value2; } call_sub_80A5EC8_result;
/* generated wrapper: battle_beastOutLogoutAnimStep_80A5EC8 calls its typed function beast_out_update_sub_80A5EC8 directly (C values, no guest registers) */
static inline call_sub_80A5EC8_result call_sub_80A5EC8(u32 obj, u32 other) {
    BeastOutRegs result = beast_out_update_sub_80A5EC8(obj, other);
    return (call_sub_80A5EC8_result){ result.r5, result.r6 };
}

void load_ai_data_entry(OverworldMapObject *battleObject, Rec_load_ai_data_entry_aiData *aiData);
/* generated wrapper: battleObject_loadAIDataEntry_80A6014 calls its typed function load_ai_data_entry directly (C values, no guest registers) */
static inline OverworldMapObject *call_battleObject_loadAIDataEntry_80A6014(OverworldMapObject *battleObject, Rec_load_ai_data_entry_aiData *aiData) {
    load_ai_data_entry(battleObject, aiData);
    return battleObject;
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_battle_beastOutTick_80A5B70;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_beastOutTick_80A5B70 call_sprite_update_battle_beastOutTick_80A5B70(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_beastOutTick_80A5B70){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event flags used by the beast-out sequence, as (group, index) pairs:
 * EVENT_PET_DISABLED = (0x17, 0x07), EVENT_L_MESSAGE_ACTIVE = (0x17, 0x28),
 * EVENT_5F2 = (0x05, 0xF2), EVENT_5F3 = (0x05, 0xF3), EVENT_5F4 = (0x05, 0xF4). */


/* One tick of the beast-out sequence. The original pushes and pops r4-r6, so
 * they come back as they went in; the callees' updated object and AI pointers
 * are used only inside this function. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
beast_out_regs beast_out_tick_battle_beastOutTick_80A5B70(u32 entry_r4, u32 entry_r5, u32 entry_r6) {
    u32 kept_r5 = R5, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    R6 = entry_r6;
    u32 beast = entry_r5;          /* battle object (r5) */
    u32 ai = entry_r6;             /* beast-out AI record (r6) */
    u32 mode = LD8(ai + 5);        /* sequence stage (r4) */
    u32 timer;

    if (mode == 3) {
        /* Stage 3 is handled by battle_beastOutLogoutAnimStep_80A5EC8 alone. */
        call_sub_80A5EC8_result stage = call_sub_80A5EC8(beast, ai);
        beast = stage.value;
        ai = stage.value2;
    } else if (mode != 0 && LD32(beast + 0x24) == 1) {
        /* Sequence was cancelled or ended: clear the message flags first. */
        call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, EVENT_FLAG_BEAST_OUT_ACTIVE);   /* EVENT_PET_DISABLED */
        call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, EVENT_FLAG_BEAST_OUT_END);   /* EVENT_L_MESSAGE_ACTIVE */
        if (mode == 1) {
            ST8(beast, 1);
            ST8(beast + 7, 0);
            ST8(ai + 5, 0);
            ST32(beast + 0x24, 0);
        } else if (mode == 2) {
            call_sprite_initFromObject_result init =
                call_sprite_initFromObject(mode, G(Rec_copy_anim_target_from_object_sprite, beast), ai);
            beast = init.r5;
            ai = init.r6;
            if (init.r0 != 1) {
                ST32(beast + 0x24, 0);
                ST8(ai + 5, 0);
            }
        }
    } else if (LD8(beast + 7) != 0) {
        /* Idle: possibly start a beast-out, then advance the page step. */
        bool run_page_step;

        timer = LD8(beast + 9);
        run_page_step = (timer != 0);
        if (timer == 0) {
            call_battle_ai_checkBeastOutTrigger_80A5C74_result check =
                call_battle_ai_checkBeastOutTrigger_80A5C74(G(AIData, beast));
            beast = check.r5;
            ai = check.r6;
            if (check.r0 != 0 && LD32(beast + 0x24) != 0) {
                call_SetEventFlagFromImmediate_battle_beastOutTick_80A5B70(0x17, 0x07);   /* EVENT_PET_DISABLED */
                call_SetEventFlagFromImmediate_battle_beastOutTick_80A5B70(0x17, 0x28);   /* EVENT_L_MESSAGE_ACTIVE */
                timer = timer + 1;
                ST8(beast + 9, timer);
                run_page_step = true;
            }
        }

        if (run_page_step) {
            call_battle_aiBeastSPageStep_80A5C9C_result page =
                call_battle_aiBeastSPageStep_80A5C9C(beast);
            beast = (uintptr_t)page.r5;
            ai = page.r6;

            if (page.r0 == 1) {
                /* Stage ready: copy the record across and raise the event flags. */
                u32 prev_stage = LD8(beast + 6);

                ST8(beast + 9, 0);
                ST8(ai + 8, LD8(ai + 6));
                ST8(ai + 6, prev_stage);
                ST8(ai + 0xD, prev_stage + 1);
                ST32(ai + 0x88, LD32(beast + 0xC));
                ST32(ai + 0x8C, LD32(beast + 0x10));
                ST32(ai + 0x90, LD32(beast + 0x14));

                if (!call_TestEventFlagFromImmediate_battle_beastOutTick_80A5B70(0x05, 0xF2)) {
                    /* EVENT_5F2 is set: only raise EVENT_5F4. */
                    call_SetEventFlagFromImmediate_battle_beastOutTick_80A5B70(0x05, 0xF4);
                } else {
                    call_SetEventFlagFromImmediate_battle_beastOutTick_80A5B70(0x05, 0xF3);
                    call_e_setFlagFromIndexTable_battle_beastOutTick_80A5B70(G(OverworldMapObject, beast));
                    call_reqBBS_setFlag_e17b0f7_8140A00();
                }
            } else if (page.r0 != 2) {
                /* Sequence finished: reset the object and clear the message flags. */
                beast = call_sprite_syncAnimation(G(ObjectHeader, beast)).r5;
                ST32(beast + 0x24, 0);
                ST8(beast + 9, 0);
                call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, EVENT_FLAG_BEAST_OUT_ACTIVE);   /* EVENT_PET_DISABLED */
                call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, EVENT_FLAG_BEAST_OUT_END);   /* EVENT_L_MESSAGE_ACTIVE */
            }
        }
    }

    beast = (uintptr_t)call_battleObject_loadAIDataEntry_80A6014(G(OverworldMapObject, beast), G(Rec_load_ai_data_entry_aiData, ai));
    call_sprite_update_battle_beastOutTick_80A5B70(beast);
    beast_out_regs closed_result = (beast_out_regs){ entry_r4, entry_r5, entry_r6 };
    R5 = kept_r5;
    R6 = kept_r6;
    return closed_result;
}

Next battle_beastOutTick_80A5B70(void) {
    beast_out_regs out = beast_out_tick_battle_beastOutTick_80A5B70(R4, R5, R6);
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── overworldMapObject_freeWrapper_80A5C6C ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free an overworld map object and pass on the release result. */
static UnscalableResult free_overworld_map_object_sub_80A5C6C(OverworldMapObject *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
}

Next overworldMapObject_freeWrapper_80A5C6C(void) {
    UnscalableResult res = free_overworld_map_object_sub_80A5C6C(G(OverworldMapObject, R5));
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battle_ai_checkBeastOutTrigger_80A5C74 ── */
u32 reqBBS_81409F4_typed(void);
/* generated wrapper: reqBBS_81409F4 calls its typed function reqBBS_81409F4_typed directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409F4(void) {
    return reqBBS_81409F4_typed();
}

typedef struct {
    u32 triggerValue;
    u32 triggerType;
    u32 object;
    u32 trigger;
    u32 position;
    u32 shape;
    u32 toolkit;
    u32 triggerData;
    u32 scratch;
} call_checkCoordinateTrigger_8031a7a_result_battle_ai_checkBeastOutTrigger_80A5C74;

/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result_battle_ai_checkBeastOutTrigger_80A5C74 call_checkCoordinateTrigger_8031a7a_battle_ai_checkBeastOutTrigger_80A5C74(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result_battle_ai_checkBeastOutTrigger_80A5C74){ R0, R2, R5, R7, R8, R9, R10, R11, R12 };
}

enum { BEAST_OUT_TRIGGER_THRESHOLD = 0xC0 };

/* Activate Beast Out when the current interaction value matches the AI's trigger. */
u32 battle_ai_checkBeastOutTrigger(OverworldMapObject *obj) {
    AIData *ai = (AIData *)(uintptr_t)obj;
    u32 interaction = call_reqBBS_81409F4();

    if ((s32)interaction < BEAST_OUT_TRIGGER_THRESHOLD)
        return 0;

    u32 triggerValue = call_checkCoordinateTrigger_8031a7a_battle_ai_checkBeastOutTrigger_80A5C74(
        (uintptr_t)&ai->AiDifficultyTier).triggerValue;
    if (interaction != triggerValue)
        return 0;

    ai->JoypadPressed = 1;
    return 1;
}

Next battle_ai_checkBeastOutTrigger_80A5C74(void) {
    R0 = battle_ai_checkBeastOutTrigger(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiBeastSPageStep_80A5C9C ── */
void update_anim_facing_player(u32 aim_arg_a, u32 aim_arg_b);

void lock_player_for_non_npc_dialogue(void);
/* generated wrapper: owPlayer_lockPlayerForNonNPCDialogue_809E0B0 calls its typed function lock_player_for_non_npc_dialogue directly (C values, no guest registers) */
static inline void call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0(void) {
    lock_player_for_non_npc_dialogue();
}

void face_owplayer_toward_object(OverworldMapObject *target_obj);
/* generated wrapper: owPlayer_faceTowardTargetObject_80A5E44 calls its typed function face_owplayer_toward_object directly (C values, no guest registers) */
static inline void call_sub_80A5E44(OverworldMapObject *target_obj) {
    face_owplayer_toward_object(target_obj);
}

void run_whoami_text_script(u32 archive_idx, u32 script_idx);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_aiBeastSPageStep_80A5C9C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

void unlock_player_after_nonnpc_dialogue(void);
/* generated wrapper: owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 calls its typed function unlock_player_after_nonnpc_dialogue directly (C values, no guest registers) */
static inline void call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122(void) {
    unlock_player_after_nonnpc_dialogue();
}


enum {
    STEP_START_DIALOGUE = 0,     /* phase in which the text script has not been started yet */
    STEP_RUNNING = 2,            /* returned while the dialogue is still going */
    CHATBOX_FLAG_ACTIVE = 0x80,  /* chatbox flag that is set while we keep waiting */
    WHOAMI_PAGE_ARCHIVE = 0      /* Who Am I script archive used for this page */
};

/* One step of the Beast's "S page" dialogue.
 * Step 0: face the player, lock the player and start the text script.
 * Later steps: wait for the chatbox to finish, then unlock the player and
 * return 1 if the chatbox state is 0, else 0. While waiting, returns 2.
 * The object is handed back unchanged alongside that value. */
BeastSPageStepResult beast_s_page_step(OverworldMapObject *obj) {
    u32 step = obj->CurPhase;

    if (step == STEP_START_DIALOGUE) {
        update_anim_facing_player(step, (uintptr_t)obj);
        call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0();
        call_sub_80A5E44(obj);
        run_whoami_text_script(WHOAMI_PAGE_ARCHIVE, obj->Param3);
        obj->CurPhase = step + 1;

        return (BeastSPageStepResult){ STEP_RUNNING, obj };
    }

    if (!call_chatbox_mask_eFlags2009F38_battle_aiBeastSPageStep_80A5C9C(CHATBOX_FLAG_ACTIVE)) {
        /* chatbox flag still set: keep waiting */
        return (BeastSPageStepResult){ STEP_RUNNING, obj };
    }

    {
        u32 state = call_chatbox_GetState_8045F4C();
        bool done = state == 0;
        obj->CurPhase = STEP_START_DIALOGUE;
        call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122();
        return (BeastSPageStepResult){ done, obj };
    }
}

/* battle_aiBeastSPageStep_80A5C9C(r5 = AI object) -> r0 result, r5
 * r4 is preserved (the original pushes/pops it), so restore it after the callees. */
Next battle_aiBeastSPageStep_80A5C9C(void) {
    u32 saved_r4 = R4;
    BeastSPageStepResult res = beast_s_page_step(G(OverworldMapObject, R5));
    R0 = res.r0;
    R5 = (u32)(uintptr_t)res.r5;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sprite_updateAnimFacingPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 target_x; u32 target_y; } call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer call_ReadOWPlayerObjectCoords_sprite_updateAnimFacingPlayer(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer){ result.x, result.y };
}

void update_anim_by_angle_to_target(u32 targetX, u32 targetY, OverworldMapObject *sprite);
/* generated wrapper: sprite_updateAnimByAngleToTarget calls its typed function update_anim_by_angle_to_target directly (C values, no guest registers) */
static inline void call_sprite_updateAnimByAngleToTarget(u32 targetX, u32 targetY, u32 unused_r4, u32 sprite) {
    update_anim_by_angle_to_target(targetX, targetY, G(OverworldMapObject, sprite));
}

/* Turn the sprite toward the player: fetch the player's object coordinates
 * and aim this sprite's animation by the angle to that target.
 * The two aim arguments are passed straight through to the aiming routine. */
void update_anim_facing_player(u32 aim_arg_a, u32 aim_arg_b) {
    call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer player = call_ReadOWPlayerObjectCoords_sprite_updateAnimFacingPlayer();
    call_sprite_updateAnimByAngleToTarget(player.target_x, player.target_y, aim_arg_a, aim_arg_b);
}

/* sprite_updateAnimFacingPlayer(aim arguments 4 and 5, player object) -> aim arguments 4 and 5 (unchanged by this routine) */
Next sprite_updateAnimFacingPlayer(void) {
    update_anim_facing_player(R4, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_syncAnimation ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_syncAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4; ObjectHeader *r5; } call_sprite_loadAnimationData_result_sprite_syncAnimation;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_syncAnimation call_sprite_loadAnimationData_sprite_syncAnimation(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_syncAnimation){ R2, R4, G(ObjectHeader, R5) };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_syncAnimation(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Sync a sprite's playing animation with its requested animation index.
 * If the byte at +5 (requested animation) differs from the word at +0x34
 * (current animation), switch to it, reload its data, and disable the shadow.
 * Records the requested index as the new current animation.
 * Returns the sprite pointer (r5), which callees may update. */
u32 sync_animation(u32 sprite) {
    u32 animation = LD8(sprite + 5);
    if (animation == LD32(sprite + 0x34))
        return sprite;

    call_sprite_setAnimation_sprite_syncAnimation(animation, G(ObjectHeader, sprite));
    call_sprite_loadAnimationData_result_sprite_syncAnimation loaded = call_sprite_loadAnimationData_sprite_syncAnimation(sprite);
    sprite = (u32)(uintptr_t)loaded.r5;
    call_sprite_noShadow_sprite_syncAnimation(G(ObjectHeader, sprite));

    ST32(sprite + 0x34, animation);
    return sprite;
}

/* sprite_syncAnimation(r5 = sprite) -> r5 */
Next sprite_syncAnimation(void) {
    R5 = sync_animation(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastOutGetMapEntry ── */
/* battle_beastOutGetMapEntry: 080A5D0C-080A5D48 THUMB, bn6f asm29.s:2073
 * Looks up the Beast Out data entry for an object on the current map.
 * Entry = table[row] + the object's first parameter * 8. Row = map number on map group 0x81, else 3. */
enum {
    BEAST_OUT_DEFAULT_ROW = 3,  /* table row for every other map group */
    BEAST_OUT_ENTRY_SIZE = 8    /* bytes per map entry */
};


BeastOutMapEntry beast_out_get_map_entry(BattleObject *object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 row;

    /* Only map group 0x81 selects a row by map number. */
    if (game_state->MapGroup == MAP_GROUP_BEAST_OUT)
        row = game_state->MapNumber;
    else
        row = BEAST_OUT_DEFAULT_ROW;
    u32 table_offset = row << 2;  /* table of 32-bit pointers */

    /* The object's first parameter byte picks a record within the row. */
    u32 record_offset = object->Param1 * BEAST_OUT_ENTRY_SIZE;

    BeastOutMapEntry result;

    result.entry = (Rec_beastOutInit_mapEntry *)(off_80A5D38[row] + record_offset);
    result.table_offset = table_offset;
    return result;
}

Next battle_beastOutGetMapEntry(void) {
    BeastOutMapEntry e = beast_out_get_map_entry(G(BattleObject, R5));
    R0 = (u32)(uintptr_t)e.entry;
    R2 = e.table_offset;
    RETURN_TO_CALLER();
}

/* ── sprite_initFromObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; ObjectHeader *r5; u32 r6, r10, r11; } call_sub_80A5D80_result;
/* register form: generated wrapper: sprite_stepXYTowardTarget_80A5D80 has no typed C interface yet */
static inline call_sub_80A5D80_result call_sub_80A5D80(u32 r4, Rec_copy_anim_target_from_object_sprite *r5, u32 r6) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(sprite_stepXYTowardTarget_80A5D80);
    return (call_sub_80A5D80_result){ R0, G(ObjectHeader, R5), R6, R10, R11 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_initFromObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4; ObjectHeader *r5; } call_sprite_loadAnimationData_result_sprite_initFromObject;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_initFromObject call_sprite_loadAnimationData_sprite_initFromObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_initFromObject){ R2, R4, G(ObjectHeader, R5) };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_initFromObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Result of sprite_initFromObject: the adapter writes these to r0, r5, r6, r10, r11. */

/* Copy the object's animation data into a sprite and start its animation.
 * Does nothing (returns 1) if sprite_stepXYTowardTarget_80A5D80 reports a nonzero result. */
SpriteInitResult_sprite_initFromObject sprite_initFromObject_typed(u32 arg4, Rec_copy_anim_target_from_object_sprite *spriteIn, u32 objectIn) {
    SpriteInitResult_sprite_initFromObject out;
    call_sub_80A5D80_result probe = call_sub_80A5D80(arg4, spriteIn, objectIn);

    /* sprite_stepXYTowardTarget_80A5D80 may hand back different sprite and object pointers; use those from here on. */
    u32 sprite = (u32)(uintptr_t)probe.r5;
    u32 object = probe.r6;
    out.r5 = sprite;
    out.r6 = object;
    out.r10 = probe.r10;
    out.r11 = probe.r11;

    if (probe.r0 != 0) {
        out.r0 = 1;
        return out;
    }

    /* Copy three data words from the object into the sprite. */
    u32 dataA = LD32(object + 0x88);
    u32 dataB = LD32(object + 0x8C);
    u32 dataC = LD32(object + 0x90);
    ST32(sprite + 0x0C, dataA);
    ST32(sprite + 0x10, dataB);
    ST32(sprite + 0x14, dataC);

    /* Copy the object's byte at +8 into the sprite's byte at +6. */
    ST8(sprite + 0x06, LD8(object + 0x08));

    /* Read the sprite's animation byte, keep a word copy at +0x34, and start that animation. */
    u8 animId = LD8(sprite + 0x05);
    ST32(sprite + 0x34, (u32)animId);
    call_sprite_setAnimation_sprite_initFromObject((u32)animId, G(ObjectHeader, sprite));

    /* Load animation data and turn off the shadow. The loader may change r5, so use its result. */
    call_sprite_loadAnimationData_result_sprite_initFromObject loaded = call_sprite_loadAnimationData_sprite_initFromObject(sprite);
    call_sprite_noShadow_sprite_initFromObject(loaded.r5);

    out.r0 = 0;
    out.r5 = (u32)(uintptr_t)loaded.r5;
    return out;
}

/* sprite_initFromObject: r4 r5 r6 -> r0 r5 r6 r10 r11 */
Next sprite_initFromObject(void) {
    SpriteInitResult_sprite_initFromObject res = sprite_initFromObject_typed(R4, G(Rec_copy_anim_target_from_object_sprite, R5), R6);
    R0 = res.r0;
    R5 = res.r5;
    R6 = res.r6;
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── sprite_stepXYTowardTarget_80A5D80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_anim_target_from_object(Rec_copy_anim_target_from_object_sprite *sprite, Rec_copy_anim_target_from_object_object *object);
/* generated wrapper: sprite_setAnimTargetFromObject calls its typed function copy_anim_target_from_object directly (C values, no guest registers) */
static inline void call_sprite_setAnimTargetFromObject(Rec_copy_anim_target_from_object_sprite *sprite, Rec_copy_anim_target_from_object_object *object) {
    copy_anim_target_from_object(sprite, object);
}

typedef struct { Rec_copy_anim_target_from_object_sprite *r5; } call_sprite_updateAnimTowardTarget_result;
void update_anim_toward_target(Rec_update_anim_toward_target_object *object, u32 entry_r4);
/* generated wrapper: sprite_updateAnimTowardTarget calls its typed function update_anim_toward_target directly (C values, no guest registers) */
static inline call_sprite_updateAnimTowardTarget_result call_sprite_updateAnimTowardTarget(u32 r4, Rec_update_anim_toward_target_object *r5) {
    update_anim_toward_target(r5, r4);
    return (call_sprite_updateAnimTowardTarget_result){ G(Rec_copy_anim_target_from_object_sprite, ((u32)(uintptr_t)r5)) };
}

typedef struct { u32 r0, r4, r5, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result_sub_80A5D80;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_sub_80A5D80 call_checkZCoordModifiers_8031612_sub_80A5D80(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_sub_80A5D80){ R0, R4, R5, R8, R9, R10, R11, R12 };
}

/* Turns an angle toward its target by one full turn (0x10000) when the shorter
 * way round crosses the wrap point. *wrapped reports whether it changed. */
static u32 nudge_across_wrap(u32 value, u32 target, bool *wrapped) {
    const u32 FULL_TURN = 0x10000;
    *wrapped = false;
    if (value == target)
        return value;
    if ((s32)value < (s32)target) {
        if ((s32)(target - value) < (s32)FULL_TURN)
            return value;
        *wrapped = true;
        return value + FULL_TURN;
    }
    if ((s32)(value - target) < (s32)FULL_TURN)
        return value;
    *wrapped = true;
    return value - FULL_TURN;
}

/* What the caller needs back: the changed flag (r0), the object pointer (r5),
 * and r11, which is only changed when the z-coordinate callee runs. */

/* Keeps the object's two angles (+0xC and +0x10) on the short arc toward their
 * targets (+0x28 and +0x2C). If the second angle wrapped, the z-coordinate is
 * re-derived from its modifiers. The changed flag is kept locally, because the
 * callee's r4 is not the flag. */
AngleSyncResult sync_object_angles(u32 entry_r4, u32 obj, Rec_copy_anim_target_from_object_object *entry_r6, u32 entry_r11) {
    AngleSyncResult out = { 0, 0, entry_r11 };
    bool wrapped;

    call_sprite_setAnimTargetFromObject(G(Rec_copy_anim_target_from_object_sprite, obj), entry_r6);
    obj = (u32)(uintptr_t)call_sprite_updateAnimTowardTarget(entry_r4, G(Rec_update_anim_toward_target_object, obj)).r5;
    out.obj = G(ObjectHeader, obj);

    /* First angle: +0xC, target +0x28 */
    u32 angle = nudge_across_wrap(LD32(obj + 0xC), LD32(obj + 0x28), &wrapped);
    if (wrapped) {
        ST32(obj + 0xC, angle);
        out.changed = 1;
    }

    /* Second angle: +0x10, target +0x2C */
    u32 pitch = nudge_across_wrap(LD32(obj + 0x10), LD32(obj + 0x2C), &wrapped);
    if (!wrapped)
        return out;

    ST32(obj + 0x10, pitch);
    out.changed = 1;

    /* Re-derive the z-coordinate from the modifiers at +0xC. The callee leaves
     * its object pointer in r5, and the original stores through that register. */
    call_checkZCoordModifiers_8031612_result_sub_80A5D80 z = call_checkZCoordModifiers_8031612_sub_80A5D80(obj + 0xC);
    u32 zPosition = z.r0 << 16;
    ST32(z.r5 + 0x14, zPosition);
    ST32(z.r5 + 0x20, zPosition);
    out.obj = G(ObjectHeader, z.r5);
    out.r11 = z.r11;
    return out;
}

/* sprite_stepXYTowardTarget_80A5D80: r4 = entry flag input, r5 = object, r6 = entry target, r11 -> r0 = changed flag */
Next sprite_stepXYTowardTarget_80A5D80(void) {
    AngleSyncResult s = sync_object_angles(R4, R5, G(Rec_copy_anim_target_from_object_object, R6), R11);
    R0 = s.changed;
    R5 = (u32)(uintptr_t)s.obj;
    R11 = s.r11;
    RETURN_TO_CALLER();
}

/* ── sprite_setAnimTargetFromObject ── */
/* Object field offsets: the three target words the object keeps at 0x7C, 0x80 and 0x84. */
#define OBJECT_ANIM_TARGET_0 0x7C
#define OBJECT_ANIM_TARGET_1 0x80
#define OBJECT_ANIM_TARGET_2 0x84

/* Sprite field offsets: the animation target block that the three words are copied into. */
#define SPRITE_ANIM_TARGET_0 0x28
#define SPRITE_ANIM_TARGET_1 0x2C
#define SPRITE_ANIM_TARGET_2 0x30

/* Copy the animation target (three words) from the object into the sprite. */
void copy_anim_target_from_object(Rec_copy_anim_target_from_object_sprite *sprite, Rec_copy_anim_target_from_object_object *object) {
    sprite->unk_28 = object->unk_7C;
    sprite->unk_2C = object->unk_80;
    sprite->unk_30 = object->unk_84;
}

/* sprite_setAnimTargetFromObject(r5 = sprite, r6 = object) -> nothing */
Next sprite_setAnimTargetFromObject(void) {
    copy_anim_target_from_object(G(Rec_copy_anim_target_from_object_sprite, R5), G(Rec_copy_anim_target_from_object_object, R6));
    RETURN_TO_CALLER();
}

/* ── sprite_updateAnimTowardTarget ── */
/* register form: this function only pushes {r4, lr} and loads two words before branching
 * into loc_80A5E0A, which pops that frame itself, so the guest stack and LR must be set up
 * by hand for the shared body; C locals cannot stand in for the frame. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_anim_toward_target(Rec_update_anim_toward_target_object *object, u32 entry_r4) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = (u32)(uintptr_t)object;
    u32 first_word = LD32((u32)(uintptr_t)object + 0x28);
    u32 second_word = LD32((u32)(uintptr_t)object + 0x2C);
    u32 return_address = LR;

    SP -= 8;
    ST32(SP, R4);
    ST32(SP + 4, return_address);

    R0 = first_word;
    R1 = second_word;
    GUEST_CALL(loc_80A5E0A);   /* shared animation update; releases the frame */

    LR = return_address;
    R5 = kept_r5;
}

/* sprite_updateAnimTowardTarget(r5 = object) -> r5 (as left by the shared body) */
Next sprite_updateAnimTowardTarget(void) {
    update_anim_toward_target(G(Rec_update_anim_toward_target_object, R5), R4);
    RETURN_TO_CALLER();
}

/* ── sprite_updateAnimByAngleToTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_calcAngleOctant_800118A has no typed C interface yet */
static inline u32 call_battle_calcAngleOctant_800118A_sprite_updateAnimByAngleToTarget(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_calcAngleOctant_800118A);
    return R0;
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sprite_updateAnimByAngleToTarget(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sprite_updateAnimByAngleToTarget;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_updateAnimByAngleToTarget call_sprite_loadAnimationData_sprite_updateAnimByAngleToTarget(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_updateAnimByAngleToTarget){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sprite_updateAnimByAngleToTarget(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* sprite_updateAnimByAngleToTarget / loc_80A5E0A: choose the animation for the
 * direction from the sprite to a target point. The table maps each angle octant
 * to an animation id; octant 0 means "no change". The shared body is entered from
 * both labels, so it has no guest-stack use of its own. */
#define oSprite_PosX         0x0C
#define oSprite_PosY         0x10
#define oSprite_CurrentAnim  0x34

void update_anim_by_angle_to_target(u32 targetX, u32 targetY, OverworldMapObject *sprite) {
    /* Vector from the sprite to the target */
    u32 dx = targetX - sprite->X;
    u32 dy = targetY - sprite->Y;

    u32 octant = call_battle_calcAngleOctant_800118A_sprite_updateAnimByAngleToTarget(dx, dy);
    if (octant == 0)
        return;

    u32 anim = byte_80A5E3C[octant];
    if (anim == sprite->ExtraWord34)
        return;

    /* Switch animation and refresh the sprite's data and shadow */
    call_sprite_setAnimation_sprite_updateAnimByAngleToTarget(anim, (uintptr_t)sprite);
    call_sprite_loadAnimationData_sprite_updateAnimByAngleToTarget((uintptr_t)sprite);
    call_sprite_noShadow_sprite_updateAnimByAngleToTarget((uintptr_t)sprite);
    sprite->ExtraWord34 = anim;
}

/* Entry at 080A5E08: the push of {r4, lr} is the frame of the typed body's caller,
 * so a normal return is enough. */
Next sprite_updateAnimByAngleToTarget(void) {
    update_anim_by_angle_to_target(R0, R1, G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* Entry at 080A5E0A: the caller already pushed {r4, lr}; pop them on return. */
Next loc_80A5E0A(void) {
    update_anim_by_angle_to_target(R0, R1, G(OverworldMapObject, R5));
    RETURN_POP_FRAME(1u << 4);
}

/* ── owPlayer_faceTowardTargetObject_80A5E44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result_sub_80A5E44;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_sub_80A5E44 call_ReadOWPlayerObjectCoords_sub_80A5E44(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_sub_80A5E44){ result.x, result.y };
}

u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A_sub_80A5E44(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

u32 set_ow_player_facing_direction(u8 facing);
/* generated wrapper: SetOWPlayerFacingDirection calls its typed function set_ow_player_facing_direction directly (C values, no guest registers) */
static inline void call_SetOWPlayerFacingDirection(u32 facing) {
    set_ow_player_facing_direction((u8)facing);
}

/* Turn the overworld player toward a target object. Computes the angle from
 * the player's position to the target, reduces it to one of 8 octants, and
 * if the target is not exactly on the player (octant 0 means no offset), sets
 * the player's animation and facing for that octant. The original restores r4
 * from the stack on every path, so r4 is left unchanged. */
void face_owplayer_toward_object(OverworldMapObject *target_obj) {
    call_ReadOWPlayerObjectCoords_result_sub_80A5E44 player = call_ReadOWPlayerObjectCoords_sub_80A5E44();

    u32 target_x = target_obj->X;
    u32 target_y = target_obj->Y;
    u32 dx = target_x - player.x;
    u32 dy = target_y - player.y;

    u32 octant = call_battle_calcAngleOctant_800118A_sub_80A5E44(dx, dy);
    if (octant == 0)
        return;

    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(
        byte_80A5E7C[octant]);
    call_SetOWPlayerFacingDirection(byte_80A5E84[octant]);
}

/* owPlayer_faceTowardTargetObject_80A5E44: inputs r5 (target object), r10 (player, via wrappers); returns nothing. */
Next owPlayer_faceTowardTargetObject_80A5E44(void) {
    face_owplayer_toward_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_setFlagFromIndexTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_e_setFlagFromIndexTable(u32 flag) {
    story_flag_set(flag);
}

/* Set the event flag whose id is looked up in the table at byte_80A5EB8.
 * The table index is the byte at offset 4 of the entry that r5 points to.
 * The table holds 32-bit flag ids, so the index is scaled by 4. */
void set_event_flag_from_index(OverworldMapObject *entry) {
    u32 table_index = entry->Param1;
    u32 flag_id = byte_80A5EB8[table_index];
    call_SetEventFlag_e_setFlagFromIndexTable(flag_id);
}

/* e_setFlagFromIndexTable: r5 = entry pointer, r4 and r10 are left unchanged. */
Next e_setFlagFromIndexTable(void) {
    set_event_flag_from_index(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── clearFlagFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag_clearFlagFromTable(u32 flag) {
    story_flag_clear(flag);
}

/* Clear the event flag named by the table entry that the record at r5 points to.
 * Each entry is a 32-bit word in byte_80A5EB8; the record's byte at +4 selects the entry. */
void clear_flag_from_table(Rec_clear_flag_from_table_record *record) {
    u32 table_index = record->unk_04;
    u32 flag_bits = byte_80A5EB8[table_index];
    call_ClearEventFlag_clearFlagFromTable(flag_bits);
}

/* clearFlagFromTable(r5 = record) -> no outputs */
Next clearFlagFromTable(void) {
    clear_flag_from_table(G(Rec_clear_flag_from_table_record, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastOutLogoutAnimStep_80A5EC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_80A5EC8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 beast_out_check_unlock_flag(OverworldMapObject *obj);
/* generated wrapper: battle_beastOutCheckUnlockFlag calls its typed function beast_out_check_unlock_flag directly (C values, no guest registers) */
static inline u32 call_battle_beastOutCheckUnlockFlag_sub_80A5EC8(OverworldMapObject *obj) {
    return beast_out_check_unlock_flag(obj);
}

void set_event_flag_from_index(OverworldMapObject *entry);
/* generated wrapper: e_setFlagFromIndexTable calls its typed function set_event_flag_from_index directly (C values, no guest registers) */
static inline void call_e_setFlagFromIndexTable_sub_80A5EC8(OverworldMapObject *entry) {
    set_event_flag_from_index(entry);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_80A5EC8(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

LogoutSpawnResult spawn_logout_object(u32 r4, Rec_spawn_logout_object_r5 *r5);
typedef struct { Rec_spawn_logout_object_r5 *value; u32 value2; } call_ow_spawnLogoutObject_result;
/* generated wrapper: ow_spawnLogoutObject calls its typed function spawn_logout_object directly (C values, no guest registers) */
static inline call_ow_spawnLogoutObject_result call_ow_spawnLogoutObject(u32 r4, Rec_spawn_logout_object_r5 *r5) {
    LogoutSpawnResult result = spawn_logout_object(r4, r5);
    return (call_ow_spawnLogoutObject_result){ result.r5, result.r6 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A5EC8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_80A5EC8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80A5EC8 call_sprite_loadAnimationData_sub_80A5EC8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80A5EC8){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A5EC8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void clear_flag_from_table(Rec_clear_flag_from_table_record *record);
/* generated wrapper: clearFlagFromTable calls its typed function clear_flag_from_table directly (C values, no guest registers) */
static inline void call_clearFlagFromTable(Rec_clear_flag_from_table_record *record) {
    clear_flag_from_table(record);
}

BeastOutMapEntry beast_out_get_map_entry(BattleObject *object);
/* generated wrapper: battle_beastOutGetMapEntry calls its typed function beast_out_get_map_entry directly (C values, no guest registers) */
static inline Rec_beastOutInit_mapEntry *call_battle_beastOutGetMapEntry_sub_80A5EC8(BattleObject *object) {
    return beast_out_get_map_entry(object).entry;
}

/* Final object pointers after the beast-out update. The spawn and sprite
 * calls can change r5 and r6, so the adapter writes both back. */

/* Beast-out object update (battle_beastOutLogoutAnimStep_80A5EC8).
 * obj = r5 (the beast-out object), other = r6 (the object whose +5 is cleared).
 * Returns the final r5/r6 values. */
BeastOutRegs beast_out_update_sub_80A5EC8(u32 obj, u32 other) {
    /* Event 5F1 already set: nothing to do. */
    if (!call_TestEventFlagFromImmediate_sub_80A5EC8(5, 0xF1))
        return (BeastOutRegs){obj, other};

    /* Not unlocked yet: just set the index-table flag and stop. */
    if (call_battle_beastOutCheckUnlockFlag_sub_80A5EC8(G(OverworldMapObject, obj)) == 0) {
        call_e_setFlagFromIndexTable_sub_80A5EC8(G(OverworldMapObject, obj));
        return (BeastOutRegs){obj, other};
    }

    /* Only the object in its idle state (+7 == 0) runs the intro/reset sequence. */
    if (LD8(obj + 7) == 0) {
        s32 count = LD8(obj + 0xB);

        /* First time (count <= 0): spawn the logout object and start its animation. */
        if (count <= 0) {
            call_SetEventFlagFromImmediate_sub_80A5EC8(5, 0xE0);
            call_ow_spawnLogoutObject_result spawned =
                call_ow_spawnLogoutObject((u32)count, G(Rec_spawn_logout_object_r5, obj));
            obj = (u32)(uintptr_t)spawned.value;
            other = spawned.value2;

            ST8(obj, 3);
            call_sprite_setAnimation_sub_80A5EC8(LD8(obj + 5) + 0x19, G(ObjectHeader, obj));
            call_sprite_loadAnimationData_result_sub_80A5EC8 anim = call_sprite_loadAnimationData_sub_80A5EC8(obj);
            obj = anim.r5;
            count = (s32)anim.r4 + 1;
            call_sprite_noShadow_sub_80A5EC8(G(ObjectHeader, obj));
            ST8(obj + 0xB, count);
        }

        /* Event 5E0 already set: leave the object alone. */
        if (!call_TestEventFlagFromImmediate_sub_80A5EC8(5, 0xE0))
            return (BeastOutRegs){obj, other};

        /* Reset sequence: record the animation id, restart it, and clear the counters. */
        u32 anim_id = LD8(obj + 5);
        ST32(obj + 0x34, anim_id);
        call_sprite_setAnimation_sub_80A5EC8(anim_id, G(ObjectHeader, obj));
        obj = call_sprite_loadAnimationData_sub_80A5EC8(obj).r5;
        call_sprite_noShadow_sub_80A5EC8(G(ObjectHeader, obj));
        ST8(obj + 0xB, 0);
        ST8(other + 5, 0);
        ST8(obj + 7, 1);
        call_clearFlagFromTable(G(Rec_clear_flag_from_table_record, obj));
    }

    /* Copy the map entry's byte 7 into this object's +6. */
    Rec_beastOutInit_mapEntry *entry = call_battle_beastOutGetMapEntry_sub_80A5EC8(G(BattleObject, obj));
    ST8(obj + 6, entry->unk_07);
    return (BeastOutRegs){obj, other};
}

/* battle_beastOutLogoutAnimStep_80A5EC8: thin adapter. r5 and r6 are the inputs and outputs.
 * The generated wrappers change r4, so it is saved on entry and restored. */
Next battle_beastOutLogoutAnimStep_80A5EC8(void) {
    u32 saved_r4 = R4;
    BeastOutRegs regs = beast_out_update_sub_80A5EC8(R5, R6);
    R5 = regs.r5;
    R6 = regs.r6;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── getMapGroupVariant ── */
/* Map groups equal to MAP_GROUP_SPECIAL take their variant index from the game state
 * at offset 5; every other group uses the fixed slot 3, which is the table's final
 * entry. The index selects a byte from the variant table at A_byte_80A5F64. */
#define MAP_GROUP_SPECIAL         0x81
#define GAME_STATE_VARIANT_OFFSET 5
#define VARIANT_SLOT_DEFAULT      3

static u8 get_map_group_variant(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;
    u32 index;

    if (map_group == MAP_GROUP_SPECIAL)
        index = game_state->MapNumber;
    else
        index = VARIANT_SLOT_DEFAULT;

    return byte_80A5F64[index];
}

Next getMapGroupVariant(void) {
    R0 = get_map_group_variant();
    RETURN_TO_CALLER();
}

/* ── ow_spawnLogoutObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r6; } call_SpawnOverworldMapObject_result_ow_spawnLogoutObject;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_ow_spawnLogoutObject call_SpawnOverworldMapObject_ow_spawnLogoutObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_ow_spawnLogoutObject){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_ow_spawnLogoutObject;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ow_spawnLogoutObject call_PlaySoundEffect_ow_spawnLogoutObject(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ow_spawnLogoutObject){ R2, R4, R5, R6, R7, R10 };
}

/* Spawns the logout object for the overworld: loads its position from the
 * object block at r5 (+0xC/+0x10/+0x14), then plays the log-out sound.
 * The original pops r5 back to its entry value before the sound call, so
 * the function returns that saved r5 as its r5 output. */

LogoutSpawnResult spawn_logout_object(u32 r4, Rec_spawn_logout_object_r5 *r5) {
    /* Object kind 0x14 at the position stored in the block pointed to by r5. */
    call_SpawnOverworldMapObject_result_ow_spawnLogoutObject spawned = call_SpawnOverworldMapObject_ow_spawnLogoutObject(
        0x14,
        r5->unk_0C,
        r5->unk_10,
        r5->unk_14,
        r4);

    /* Play the log-out sound; the sound call gets the object's r2 from the spawn. */
    call_PlaySoundEffect_result_ow_spawnLogoutObject sound = call_PlaySoundEffect_ow_spawnLogoutObject(SOUND_LOG_OUT_76, spawned.r2);

    /* r5 is restored to its value on entry, as the original's push/pop does. */
    LogoutSpawnResult result = { sound.r4, r5, sound.r6, sound.r10 };
    return result;
}

/* ow_spawnLogoutObject: r4 r5 -> r4 r5 r6 r10 */
Next ow_spawnLogoutObject(void) {
    LogoutSpawnResult result = spawn_logout_object(R4, G(Rec_spawn_logout_object_r5, R5));
    R4 = result.r4;
    R5 = (u32)(uintptr_t)result.r5;
    R6 = result.r6;
    R10 = result.r10;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutCheckUnlockFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_battle_beastOutCheckUnlockFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

void set_event_flag_from_index(OverworldMapObject *entry);
/* generated wrapper: e_setFlagFromIndexTable calls its typed function set_event_flag_from_index directly (C values, no guest registers) */
static inline void call_e_setFlagFromIndexTable(OverworldMapObject *entry) {
    set_event_flag_from_index(entry);
}

enum {
    BEAST_OUT_FIRST_REMAPPED_SLOT = 0x32,
    BEAST_OUT_SLOT_REMAP_OFFSET = 0x28
};

/* Apply the Beast Out unlock once its story flag is set.
 * Returns 1 while the flag is clear, 0 after the unlock has been applied. */
u32 beast_out_check_unlock_flag(OverworldMapObject *obj) {
    /* The upper range of form slots shares earlier flag table entries. */
    u32 slot = obj->Param3;
    if (slot >= BEAST_OUT_FIRST_REMAPPED_SLOT)
        slot -= BEAST_OUT_SLOT_REMAP_OFFSET;

    u16 flag_id = byte_80A5FB4[slot];
    if (call_TestEventFlag_battle_beastOutCheckUnlockFlag(flag_id))
        return 1;

    obj->Flags = OBJECT_FLAG_ACTIVE;
    call_e_setFlagFromIndexTable(obj);
    obj->Param4 = 0;
    return 0;
}

Next battle_beastOutCheckUnlockFlag(void) {
    R0 = beast_out_check_unlock_flag(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_loadBeastOutFormParams ── */
void set_event_flag_from_index(OverworldMapObject *entry);

/* The table at byte_2000EC0, layout as this function uses it: one byte per Beast
 * Out form in each column, indexed by the object's Param1. */
enum { BEAST_OUT_FORM_COUNT = 4 };

typedef struct {
    u8 pad_00[0x0A];
    u8 Timer[BEAST_OUT_FORM_COUNT];   /* 0x0A */
    u8 Param4[BEAST_OUT_FORM_COUNT];  /* 0x0E: 0 = activate the object and set the form's flag */
    u8 Param3[BEAST_OUT_FORM_COUNT];  /* 0x12 */
} BeastOutFormTable;

/* Load the Beast Out form parameters into the object and copy three saved words
 * into the destination structure. */
void load_beast_out_form_params(OverworldMapObject *object, Rec_load_beast_out_form_params_dest *dest) {
    BeastOutFormTable *table = (BeastOutFormTable *)&byte_2000EC0;
    u32 form = object->Param1;

    object->Timer = table->Timer[form];

    u8 param4 = table->Param4[form];
    object->Param4 = param4;
    if (param4 == 0) {
        object->Flags = OBJECT_FLAG_ACTIVE;
        set_event_flag_from_index(object);
    }

    object->Param3 = table->Param3[form];

    dest->unk_88 = dword_2000F94;
    dest->unk_8C = dword_2000F98;
    dest->unk_90 = dword_2000F9C;
}

/* battle_loadBeastOutFormParams(r5 = object, r6 = destination) */
Next battle_loadBeastOutFormParams(void) {
    load_beast_out_form_params(G(OverworldMapObject, R5), G(Rec_load_beast_out_form_params_dest, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_loadAIDataEntry_80A6014 ── */
/* Byte offsets of the three per-slot AI bytes, counted from the start of the AI table at byte_2000EC0. */
enum {
    AI_SLOT_TIMER_OFFSET = 0x0A,   /* low byte of the object's Timer (word at +0x24) */
    AI_SLOT_PARAM4_OFFSET = 0x0E,  /* object Param4 */
    AI_SLOT_PARAM3_OFFSET = 0x12,  /* object Param3 */
};

/* Record a battle object's AI data in the shared AI table at byte_2000EC0.
 * Per object slot (index = object Param1):
 *   +0x0A + slot <- low byte of the object's Timer
 *   +0x0E + slot <- object Param4
 *   +0x12 + slot <- object Param3
 * Then three words from the AI data block (+0x88, +0x8C, +0x90) are copied
 * into the table's global words dword_2000F94/F98/F9C. */
void load_ai_data_entry(OverworldMapObject *battleObject, Rec_load_ai_data_entry_aiData *aiData) {
    u8 *ai_table = &byte_2000EC0;
    u32 slot = battleObject->Param1;

    ai_table[AI_SLOT_TIMER_OFFSET + slot] = battleObject->Timer;
    ai_table[AI_SLOT_PARAM4_OFFSET + slot] = battleObject->Param4;
    ai_table[AI_SLOT_PARAM3_OFFSET + slot] = battleObject->Param3;

    dword_2000F94 = aiData->unk_88;
    dword_2000F98 = aiData->unk_8C;
    dword_2000F9C = aiData->unk_90;
}

/* battleObject_loadAIDataEntry_80A6014(r5 = battle object, r6 = AI data); r5 unchanged */
Next battleObject_loadAIDataEntry_80A6014(void) {
    load_ai_data_entry(G(OverworldMapObject, R5), G(Rec_load_ai_data_entry_aiData, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchRunActionByState_80A6A16 ── */
/* The map object's state byte is the byte offset of its handler in the
 * original's three-entry handler table. */
enum {
    STATE_LOAD_SPRITE = 0,
    STATE_RUN_SUBACTIONS = 4,
    STATE_FREE_OBJECT_battleObject_dispatchRunActionByState_80A6A16 = 8
};

void battleObject_loadSprite(OverworldMapObject *obj);
void battleObject_runActionSubroutineDispatch(u32 entry_r5);
UnscalableResult free_map_object_and_return(ObjectHeader *map_object);

/* Run the handler selected by the map object's state byte. Freeing the object
 * also hands back the third value of the free routine through freed_value;
 * the other handlers leave it alone. */
static void battleObject_runActionByState(BattleObject *obj, u32 *freed_value) {
    switch (obj->CurState) {
    case STATE_LOAD_SPRITE:
        battleObject_loadSprite((OverworldMapObject *)obj);
        break;
    case STATE_RUN_SUBACTIONS:
        battleObject_runActionSubroutineDispatch((uintptr_t)obj);
        break;
    case STATE_FREE_OBJECT_battleObject_dispatchRunActionByState_80A6A16:
        *freed_value = free_map_object_and_return((ObjectHeader *)obj).pass_or_after;
        break;
    default:
        break; /* past the handler table: never happens */
    }
}

/* battleObject_dispatchRunActionByState_80A6A16 (080A6A16):
 * takes the map object in r5 and returns to the caller. */
Next battleObject_dispatchRunActionByState_80A6A16(void) {
    battleObject_runActionByState(G(BattleObject, R5), &R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_subactionLoadSprite ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
struct AnimPtrResult set_anim_ptr_from_id(BattleObject *object, u32 slot_id);
void battleObject_runActionSubroutineDispatch(u32 entry_r5);

enum {
    MAP_OBJECT_SPRITE_LOAD_FLAGS = 0x80,
    /* second state byte once the sprite is set up (an overworld map object, so not the NPC state name) */
    MAP_OBJECT_STATE_SPRITE_LOADED = 4,
    /* slot id whose animation pointer is set; the action script runner is entered with it too */
    MAP_OBJECT_ANIM_PTR_SLOT = 0x24,
};

/* What the sprite setup leaves for the action script handlers. */
typedef struct {
    u32 spriteFlags;      /* new sprite flags, with the shadow removed */
    u32 *animPtrTable;    /* table the animation pointer was taken from */
    u32 paletteAddress;   /* palette table pointer from the animation load */
    ObjectSprite *sprite; /* the object's sprite block */
} MapObjectSpriteSetup;

/* Marks the object active and visible, loads its sprite and animation data from
 * its parameters, removes the shadow and sets its animation pointer. */
static MapObjectSpriteSetup battleObject_setUpSprite(OverworldMapObject *obj) {
    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(MAP_OBJECT_SPRITE_LOAD_FLAGS, obj->Param2, obj->Param3, (ObjectHeader *)obj);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, obj->Param4);
    AnimLoadResult anim = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    SpriteNoShadowResult noShadow = set_sprite_no_shadow((ObjectHeader *)obj);
    obj->CurState = MAP_OBJECT_STATE_SPRITE_LOADED;

    struct AnimPtrResult animPtr = set_anim_ptr_from_id((BattleObject *)obj, MAP_OBJECT_ANIM_PTR_SLOT);

    return (MapObjectSpriteSetup){ noShadow.flags, animPtr.table, anim.sum, noShadow.sprite };
}

/* battleObject_subactionLoadSprite: 080A6A34-080A6A62 THUMB, bn6f asm29.s:2969
 * Sets up the object's sprite, then runs the action-subroutine dispatch. */
void battleObject_loadSprite(OverworldMapObject *obj) {
    battleObject_setUpSprite(obj);
    battleObject_runActionSubroutineDispatch((uintptr_t)obj);
}

/* sub_80A6A34(r5 = battle object) */
Next battleObject_subactionLoadSprite(void) {
    MapObjectSpriteSetup setup = battleObject_setUpSprite(G(OverworldMapObject, R5));
    R0 = setup.spriteFlags;    /* the script handlers read what the setup leaves behind */
    R1 = (u32)(uintptr_t)setup.animPtrTable;
    R2 = setup.paletteAddress;
    R3 = (u32)(uintptr_t)setup.sprite;
    R6 = MAP_OBJECT_ANIM_PTR_SLOT;
    battleObject_runActionSubroutineDispatch(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runActionSubroutineDispatch_80A6A62 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_getFromListPair_80A6E78 has no typed C interface yet */
static inline u16 *call_battleObject_getFromListPair_80A6E78_battleObject_runActionSubroutineDispatch_80A6A62(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_getFromListPair_80A6E78);
    return G(u16, R0);
}

typedef struct { u32 zCoord, heldZWord, object, scratchA, scratchB, scratchC, scratchD, toolkit, scratchE, scratchF; } call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62 call_checkZCoordModifiers_8031612_battleObject_runActionSubroutineDispatch_80A6A62(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 spritePriority, heldZWord; Rec_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62_object *object; u32 scratchA, scratchB, scratchC, scratchD, toolkit, scratchE, scratchF; } call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62 call_applyLayerEffectToOWObject_8035694_battleObject_runActionSubroutineDispatch_80A6A62(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62){ R0, R4, G(Rec_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62_object, R5), R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_battleObject_runActionSubroutineDispatch_80A6A62(u32 r0, Rec_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62_object *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

typedef struct { u32 result, scratchA, scratchB, scratchC, scratchD, object; bool z, n, c, v; } call_sprite_update_result_battleObject_runActionSubroutineDispatch_80A6A62;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_runActionSubroutineDispatch_80A6A62 call_sprite_update_battleObject_runActionSubroutineDispatch_80A6A62(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_runActionSubroutineDispatch_80A6A62){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_runActionSubroutineDispatch_80A6A62 (080A6A62-080A6B08, THUMB, bn6f asm29.s:2994)
 *
 * Runs the battle object's action handlers from two action lists, then applies the Z-coordinate
 * modifiers and the layer effect to its position word (+0x14) and refreshes its sprite.
 *
 * The jump-table handlers run on the live guest registers and may change r4-r7 (the list state)
 * and r5 (the object). Later list steps and the final stores read those values back, so the code
 * uses the guest registers directly (register form) instead of copying them into locals.
 */

/* Calls the handler at address r0 with r1 = the jump table (mov lr, pc; bx r0).
 * Returns the Z flag the handler leaves, which decides whether the list walk continues. */
static bool call_action_handler_battleObject_runActionSubroutineDispatch_80A6A62(u32 r0, u32 r1) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(r0);
    return ZERO_FLAG();
}

/* Handler address for a list entry: its first halfword is a byte offset into the jump table. */
static u32 action_handler_for(u16 *entry) {
    return JumpTable_80A6ABC[(*entry) / sizeof(*JumpTable_80A6ABC)];
}

/* First list (r4 = 9, r6 = 0x24, r7 = 0x3C): keep running handlers while Z stays clear.
 * register form: the list state (r4, r6, r7) and the object (r5) are guest registers that the
 * handlers change, and each step reads them as the previous handler left them. */
static void run_first_action_list(void) {
    bool z;
    R4 = 9;
    R6 = 0x24;
    R7 = 0x3C;
    do {
        u16 *entry = call_battleObject_getFromListPair_80A6E78_battleObject_runActionSubroutineDispatch_80A6A62(R5, R6);
        z = call_action_handler_battleObject_runActionSubroutineDispatch_80A6A62(action_handler_for(entry), A_JumpTable_80A6ABC);
    } while (!z);
}

/* Second list (r4 = 0xA, r6 = 0x28, r7 = 0x3E): stop at an empty entry or when Z is set.
 * register form: same guest-register list state as the first list. */
static void run_second_action_list(void) {
    R4 = 0xA;
    R6 = 0x28;
    R7 = 0x3E;
    for (;;) {
        u16 *entry = call_battleObject_getFromListPair_80A6E78_battleObject_runActionSubroutineDispatch_80A6A62(R5, R6);
        if (entry == 0)
            return;
        if (call_action_handler_battleObject_runActionSubroutineDispatch_80A6A62(action_handler_for(entry), A_JumpTable_80A6ABC))
            return;
    }
}

/* Applies the Z-coordinate modifiers and the layer effect to the object's Z word, then
 * refreshes its sprite. The object is read after the lists, since handlers may change it.
 * register form: no C form exists. The old Z word must be live in r4 while the two callees run
 * (their wrappers cannot pass it) and may be left in r4 for the caller, and the handlers can
 * replace the object in r5. A void(void) function with only C values cannot carry either one. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void battleObject_runActionSubroutineDispatch(u32 entry_r5) {
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    run_first_action_list();
    run_second_action_list();

    R4 = LD32(R5 + 0x14); /* object's Z position word, held across the callees */
    call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62 height =
        call_checkZCoordModifiers_8031612_battleObject_runActionSubroutineDispatch_80A6A62(R5 + 0xC); /* +0xC: position */
    ST32(height.object + 0x14, height.zCoord << 16); /* temporary Z for the layer check */

    call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62 layer =
        call_applyLayerEffectToOWObject_8035694_battleObject_runActionSubroutineDispatch_80A6A62(height.object + 0xC); /* +0xC: position */
    ST32((u32)(uintptr_t)layer.object + 0x14, layer.heldZWord); /* restore the Z position word */

    call_sprite_setPriority_8002E14_battleObject_runActionSubroutineDispatch_80A6A62(layer.spritePriority, layer.object);
    call_sprite_update_battleObject_runActionSubroutineDispatch_80A6A62(R5);
}

Next battleObject_runActionSubroutineDispatch_80A6A62(void) {
    battleObject_runActionSubroutineDispatch(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_freeMapObject_80A6B08 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release the battle object's overworld map object. The result is whatever
 * the release leaves behind, which is passed back to the caller. */
UnscalableResult free_map_object_and_return(ObjectHeader *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject(map_object);
}

/* battleObject_freeMapObject_80A6B08(r5 = map object) -> r1 r2 r3, lr unchanged */
Next battleObject_freeMapObject_80A6B08(void) {
    UnscalableResult result = free_map_object_and_return(G(ObjectHeader, R5));
    R1 = result.mask_or_addr;
    R2 = result.pass_or_after;
    R3 = result.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battleObject_sineEaseMoveStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_getFromListPair_80A6E78 has no typed C interface yet */
static inline u32 call_battleObject_getFromListPair_80A6E78_battleObject_sineEaseMoveStep(OverworldMapObject *r5, u32 r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(battleObject_getFromListPair_80A6E78);
    return R0;
}

typedef struct { u32 r1; bool c, v; } call_addToWordAt_80A6E70_result_battleObject_sineEaseMoveStep;
/* register form: generated wrapper: addToWordAt_80A6E70 has no typed C interface yet */
static inline call_addToWordAt_80A6E70_result_battleObject_sineEaseMoveStep call_addToWordAt_80A6E70_battleObject_sineEaseMoveStep(u32 r0, u32 r5, u32 r6) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(addToWordAt_80A6E70);
    return (call_addToWordAt_80A6E70_result_battleObject_sineEaseMoveStep){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject offsets used by the sine-eased move */
#define SINE_POS_X       0x0C   /* current position (16.16 fixed point) */
#define SINE_POS_Y       0x10
#define SINE_POS_Z       0x14
#define SINE_TARGET_X    0x18   /* destination, whole units << 16 */
#define SINE_TARGET_Y    0x1C
#define SINE_TARGET_Z    0x20
#define SINE_START_X     0x2C   /* position when the move began */
#define SINE_START_Y     0x30
#define SINE_START_Z     0x34
#define SINE_STEP        0x38   /* progress subtracted from the timer each frame */

#define SINE_FULL_TIME   0x4000 /* the move timer starts at (roughly) this value */
#define SINE_TABLE_TOP   0x40   /* sine table index is SINE_TABLE_TOP - timer / 256 */

/* Two operands whose ADDS (SET_FLAGS_ADD) leaves C and V as requested. */
typedef struct {
    u32 a;
    u32 b;
} AddOperands;

typedef struct {
    u32 r0;                 /* 0 while the move runs, 1 on the frame it ends */
    u32 r1;
    u32 r2;                 /* the flag byte while moving, 0 when finished */
    AddOperands carry_src;  /* source of the C and V flags */
} SineStepResult;

/* Operands for SET_FLAGS_ADD whose carry and overflow equal c and v. */
static AddOperands operands_for_carry_overflow(bool c, bool v) {
    AddOperands ops;
    if (c) {
        if (v) { ops.a = 0x80000000u; ops.b = 0x80000000u; }
        else   { ops.a = 0xFFFFFFFFu; ops.b = 1u; }
    } else {
        if (v) { ops.a = 0x7FFFFFFFu; ops.b = 1u; }
        else   { ops.a = 0u; ops.b = 0u; }
    }
    return ops;
}

/* BIOS Div (svc 6): returns numerator / denominator. */
static u32 bios_div(u32 numerator, u32 denominator) {
    /* register form: the BIOS call also writes r3, which the original gets back
     * from its stack, so restore it here */
    u32 saved_r3 = R3;
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    R3 = saved_r3;
    return R0;
}

/* Eased displacement along one axis: the distance to the target (in 1/256 units)
 * scaled by the sine table value. */
static u32 eased_offset(u32 target, u32 start, s32 sine) {
    s32 distance = (s32)(target - start) >> 8;
    return (u32)distance * (u32)sine;
}

/* First frame of a move (the active flag was 0): mark it active, record the
 * destination from the pair entry, and set up the timer. */
static void begin_sine_move(u32 flag_offset, OverworldMapObject *obj, u32 pair_index, u32 timer_offset) {
    ST8((u32)(uintptr_t)obj + flag_offset, 1);

    u32 pair = call_battleObject_getFromListPair_80A6E78_battleObject_sineEaseMoveStep(obj, pair_index);
    obj->TargetX = (u32)LDS16(pair + 2) << 16;
    obj->TargetY = (u32)LDS16(pair + 4) << 16;
    obj->TargetZ = (u32)LDS16(pair + 6) << 16;

    u32 speed = LD16(pair + 8);
    ST16((u32)(uintptr_t)obj + timer_offset, speed);   /* provisional; replaced below, as in the original */

    u32 step = bios_div(SINE_FULL_TIME, speed);     /* progress per frame */
    u32 remainder = SINE_FULL_TIME - step * speed;  /* SINE_FULL_TIME % speed */
    obj->ExtraWord38 = step;
    ST16((u32)(uintptr_t)obj + timer_offset, SINE_FULL_TIME - remainder);

    /* the move starts from wherever the object is now */
    obj->ExtraWord2c = (u32)obj->X;
    obj->ExtraWord30 = (u32)obj->Y;
    obj->ExtraWord34 = (u32)obj->Z;
}

/* One frame of the sine-eased move for battle object `obj`. */
static SineStepResult sine_ease_move_step(u32 unchanged_r1, u32 flag_offset, OverworldMapObject *obj,
                                          u32 pair_index, u32 timer_offset) {
    SineStepResult res;
    u32 entry_flag = LD8((u32)(uintptr_t)obj + flag_offset);
    if (entry_flag == 0)
        begin_sine_move(flag_offset, obj, pair_index, timer_offset);

    u32 timer = LD16((u32)(uintptr_t)obj + timer_offset);
    u32 step = obj->ExtraWord38;

    if ((s32)timer > (s32)step) {
        /* still moving: count the timer down and place the object on the curve */
        u32 remaining = timer - step;
        ST16((u32)(uintptr_t)obj + timer_offset, remaining);

        u32 table_index = (SINE_TABLE_TOP - (remaining >> 8)) << 1;
        s32 sine = (s32)(s16)math_sinTable[table_index / sizeof(*math_sinTable)];

        u32 start_x = obj->ExtraWord2c;
        u32 start_y = obj->ExtraWord30;
        u32 start_z = obj->ExtraWord34;
        u32 dx = eased_offset((u32)obj->TargetX, start_x, sine);
        u32 dy = eased_offset((u32)obj->TargetY, start_y, sine);
        u32 dz = eased_offset((u32)obj->TargetZ, start_z, sine);
        obj->X = start_x + dx;
        obj->Y = start_y + dy;
        obj->Z = start_z + dz;

        res.r0 = 0;
        res.r1 = unchanged_r1;
        res.r2 = entry_flag;
        /* the original's last flag-setting add is dx + start_x */
        res.carry_src.a = dx;
        res.carry_src.b = start_x;
        return res;
    }

    /* finished: snap to the target, clear the active flag and timer, then run
     * the completion step */
    obj->X = (u32)obj->TargetX;
    obj->Y = (u32)obj->TargetY;
    obj->Z = (u32)obj->TargetZ;
    ST8((u32)(uintptr_t)obj + flag_offset, 0);
    ST16((u32)(uintptr_t)obj + timer_offset, 0);

    call_addToWordAt_80A6E70_result_battleObject_sineEaseMoveStep done = call_addToWordAt_80A6E70_battleObject_sineEaseMoveStep(0x0A, (u32)(uintptr_t)obj, pair_index);
    res.r0 = 1;
    res.r1 = done.r1;
    res.r2 = 0;
    /* the callee's flags are the last ones the original sets */
    res.carry_src = operands_for_carry_overflow(done.c, done.v);
    return res;
}

/* sine-eased move step: r1 = unchanged, r4 = active-flag offset, r5 = object,
 * r6 = pair index, r7 = timer offset */
Next battleObject_sineEaseMoveStep(void) {
    SineStepResult step = sine_ease_move_step(R1, R4, G(OverworldMapObject, R5), R6, R7);
    R0 = step.r0;
    R1 = step.r1;
    R2 = step.r2;
    SET_FLAGS_ADD(step.carry_src.a, step.carry_src.b);  /* C and V */
    SET_FLAGS_NZ(R0);                                   /* N and Z */
    RETURN_TO_CALLER();
}

/* ── battleObject_updateHopToListEntry_80A6BD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_start_hop_entry *call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_start_hop_entry, battleObject_loadListPairEntry(listBase, pairOffset));
}

typedef struct { u32 r1; bool c, v; } call_addToWordAt_80A6E70_result_sub_80A6BD8;
/* register form: generated wrapper: addToWordAt_80A6E70 has no typed C interface yet */
static inline call_addToWordAt_80A6E70_result_sub_80A6BD8 call_addToWordAt_80A6E70_sub_80A6BD8(u32 r0, u32 r5, u32 r6) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(addToWordAt_80A6E70);
    return (call_addToWordAt_80A6E70_result_sub_80A6BD8){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define BIOS_DIV_sub_80A6BD8 6
#define HOP_TIMER_FULL 0x4000   /* the countdown runs from here to 0 over one hop */

/* register form: BIOS Div takes r0/r1 and also overwrites r3, which this function must preserve */
static s32 bios_div_sub_80A6BD8(s32 numerator, s32 denominator) {
    u32 savedR3 = R3;
    u32 quotient;

    R0 = (u32)numerator;
    R1 = (u32)denominator;
    swi_call(BIOS_DIV_sub_80A6BD8);
    quotient = R0;
    R3 = savedR3;
    return (s32)quotient;
}

/* Load the current list entry (target x/y, z acceleration, duration in frames)
 * and set up the per-frame velocities and countdown for the hop. */
static void start_hop(OverworldMapObject *obj, u32 list, u32 timerOffset) {
    Rec_start_hop_entry *entry;
    s32 frames, step, remainder;

    entry = call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(obj, list);
    obj->TargetX = entry->unk_02 << 16;   /* target x */
    obj->TargetY = entry->unk_04 << 16;   /* target y */
    obj->TargetZ = entry->unk_06 << 14;   /* z acceleration */

    /* countdown step per frame; the start value is trimmed by the division remainder */
    frames = entry->unk_08;
    ST16((uintptr_t)obj + timerOffset, frames);
    step = bios_div_sub_80A6BD8(HOP_TIMER_FULL, frames);
    obj->ExtraWord38 = step;
    remainder = HOP_TIMER_FULL - step * frames;
    ST16((uintptr_t)obj + timerOffset, HOP_TIMER_FULL - remainder);
    obj->ExtraWord34 = 0;                             /* z velocity */

    /* x velocity */
    entry = call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(obj, list);
    frames = entry->unk_08;
    obj->ExtraWord2c = bios_div_sub_80A6BD8(obj->TargetX - obj->X, frames);

    /* y velocity */
    entry = call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(obj, list);
    frames = entry->unk_08;
    obj->ExtraWord30 = bios_div_sub_80A6BD8(obj->TargetY - obj->Y, frames);
}

/* Advance the object's hop by one frame, starting it first if needed.
 * Returns true on the frame it lands (and moves on to the next list entry). */
static bool update_hop(OverworldMapObject *obj, u32 list, u32 stateOffset, u32 timerOffset) {
    s32 timer, step;

    if (LD8((uintptr_t)obj + stateOffset) == 0) {
        ST8((uintptr_t)obj + stateOffset, 1);
        start_hop(obj, list, timerOffset);
    }

    timer = LD16((uintptr_t)obj + timerOffset);
    step = obj->ExtraWord38;

    if (timer > step) {
        /* still in the air (the original also does an unused sine table lookup here) */
        ST16((uintptr_t)obj + timerOffset, timer - step);
        obj->X = obj->X + obj->ExtraWord2c;      /* x */
        obj->Y = obj->Y + obj->ExtraWord30;    /* y */
        obj->Z = obj->ExtraWord34 + obj->Z;    /* z */
        obj->ExtraWord34 = obj->ExtraWord34 + obj->TargetZ;    /* z velocity */
        return false;
    }

    /* landing: snap x/y to the target and apply the last z step */
    {
        u32 targetX = obj->TargetX;
        u32 targetY = obj->TargetY;
        obj->X = targetX;
        obj->Y = targetY;
    }
    obj->Z = obj->ExtraWord34 + obj->Z;
    ST8((uintptr_t)obj + stateOffset, 0);
    ST16((uintptr_t)obj + timerOffset, 0);
    call_addToWordAt_80A6E70_sub_80A6BD8(0xA, (uintptr_t)obj, list);   /* step past this 10-byte list entry */
    return true;
}

/* battleObject_updateHopToListEntry_80A6BD8(r4 = state byte offset, r5 = object, r6 = list, r7 = timer offset) -> nz */
Next battleObject_updateHopToListEntry_80A6BD8(void) {
    bool landed = update_hop(G(OverworldMapObject, R5), R6, R4, R7);
    SET_FLAGS_NZ((u32)landed);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickListEntryWait_80A6CA4 ── */
enum {
    LIST_ENTRY_SIZE = 4   /* bytes the list position advances per entry */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_tick_list_entry_wait_entry *call_battleObject_getFromListPair_80A6E78_sub_80A6CA4(OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_tick_list_entry_wait_entry, battleObject_loadListPairEntry(listBase, pairOffset));
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6CA4(u32 addend, OverworldMapObject *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

/* One frame of a timed wait. `owner` holds a "timer running" byte at startedOffset and a
 * halfword countdown at timerOffset. The duration is the halfword at +2 of the current
 * list entry. Returns 1 once the wait has expired (after resetting the timer and advancing
 * the list position by one entry), else 0. */
static u32 tick_list_entry_wait(u32 startedOffset, OverworldMapObject *owner, u32 listSelector, u32 timerOffset) {
    u8 *ownerBytes = (u8 *)owner;
    u8 *started = &ownerBytes[startedOffset];
    u16 *timer = (u16 *)&ownerBytes[timerOffset];

    /* first frame of the wait: load the duration */
    if (*started == 0) {
        *started = 1;
        Rec_tick_list_entry_wait_entry *entry = call_battleObject_getFromListPair_80A6E78_sub_80A6CA4(owner, listSelector);
        *timer = entry->unk_02;
    }

    if ((*timer)-- != 0)
        return 0;

    /* expired: clear the timer state and move on to the next entry */
    *started = 0;
    *timer = 0;
    call_addToWordAt_80A6E70_sub_80A6CA4(LIST_ENTRY_SIZE, owner, listSelector);
    return 1;
}

/* battleObject_tickListEntryWait_80A6CA4(r4 = started-byte offset, r5 = owner, r6 = list selector,
 * r7 = timer offset) -> Z clear when the wait is over */
Next battleObject_tickListEntryWait_80A6CA4(void) {
    u32 expired = tick_list_entry_wait(R4, G(OverworldMapObject, R5), R6, R7);
    SET_FLAGS_NZ(expired);
    RETURN_TO_CALLER();
}

/* ── battleObject_copyPositionToStruct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_copy_position_to_struct_obj *call_battleObject_getFromListPair_80A6E78(OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_copy_position_to_struct_obj, battleObject_loadListPairEntry(listBase, pairOffset));
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70(u32 addend, OverworldMapObject *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

enum {
    POSITION_ENTRY_SIZE = 8 /* bytes per position entry in the list */
};

/* Copies the three signed 16-bit coordinates of the current list entry into the
 * object's X, Y and Z as 16.16 fixed-point values, then advances the list
 * cursor past that entry. */
static void copy_position_to_struct(OverworldMapObject *dst, u32 pairArg) {
    Rec_copy_position_to_struct_obj *obj = call_battleObject_getFromListPair_80A6E78(dst, pairArg);

    dst->X = obj->unk_02 << 16;
    dst->Y = obj->unk_04 << 16;
    dst->Z = obj->unk_06 << 16;

    call_addToWordAt_80A6E70(POSITION_ENTRY_SIZE, dst, pairArg);
}

/* battleObject_copyPositionToStruct: 080A6CD4-080A6CFC THUMB
 * inputs: r5 (destination struct), r6 (pair argument), lr
 * outputs: nz (set from the constant 1 the original returns in r0) */
Next battleObject_copyPositionToStruct(void) {
    copy_position_to_struct(G(OverworldMapObject, R5), R6);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_spawnCurNaviNpc ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_ow_spawnCurNaviNpc(void) {
    return read_cur_pet_navi().navi;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_ow_spawnCurNaviNpc(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_spawnCurNaviNpc(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_ow_spawnCurNaviNpc(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

ShadowClearResult clear_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_removeShadow calls its typed function clear_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_removeShadow_ow_spawnCurNaviNpc(ObjectHeader *object) {
    clear_shadow_flags(object);
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; u32 z; } call_ReadOWPlayerObjectCoords_result_ow_spawnCurNaviNpc;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_ow_spawnCurNaviNpc call_ReadOWPlayerObjectCoords_ow_spawnCurNaviNpc(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_ow_spawnCurNaviNpc){ result.x, result.y, result.z };
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_ow_spawnCurNaviNpc(u32 addend, ObjectHeader *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

enum {
    NAVI_SPRITE_LOAD_FLAGS = 0x80,
    NAVI_SPRITE_CATEGORY = 0x18,
    NAVI_NPC_WORD_ADVANCE = 2, /* added to the object's word at the caller's offset */
};

/* Spawn the NPC of the current PET Navi where the overworld player stands.
 * npc is the object being set up; wordOffset selects the word of that object
 * which is advanced at the end (addToWordAt_80A6E70). Always returns 1. */
static u32 spawn_cur_navi_npc(OverworldMapObject *npc, u32 wordOffset) {
    u32 navi = call_GetCurPETNavi_ow_spawnCurNaviNpc();
    u32 spriteIndex = PETNaviToNPCSpriteTable[navi];
    ObjectHeader *header = (ObjectHeader *)npc;

    /* load the Navi's overworld sprite: first animation set up, no shadow */
    call_sprite_load_ow_spawnCurNaviNpc(NAVI_SPRITE_LOAD_FLAGS, NAVI_SPRITE_CATEGORY, spriteIndex, header);
    call_sprite_setAnimation_ow_spawnCurNaviNpc(1, header);
    call_sprite_loadAnimationData_ow_spawnCurNaviNpc(header);
    call_sprite_removeShadow_ow_spawnCurNaviNpc(header);

    /* place it on the player */
    call_ReadOWPlayerObjectCoords_result_ow_spawnCurNaviNpc player = call_ReadOWPlayerObjectCoords_ow_spawnCurNaviNpc();
    npc->X = player.x;
    npc->Y = player.y;
    npc->Z = player.z;

    call_addToWordAt_80A6E70_ow_spawnCurNaviNpc(NAVI_NPC_WORD_ADVANCE, header, wordOffset);
    return 1;
}

/* ow_spawnCurNaviNpc(r5 = NPC object, r6 = word offset) -> nz */
Next ow_spawnCurNaviNpc(void) {
    R0 = spawn_cur_navi_npc(G(OverworldMapObject, R5), R6);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_actionSetSpriteAnimPtr_80A6D38 ── */
struct AnimPtrResult set_anim_ptr_from_id(BattleObject *object, u32 slot_id);

/* Results of the set-animation sub-action. */
struct SetAnimResult {
    u32 status;      /* always 1 */
    u32 *table;      /* animation pointer table returned by the lookup */
    u32 flag_probe;  /* the lookup's value that determines the carry and overflow flags */
};

/* Object sub-action: point the object's sprite at the animation selected by the id, then report 1. */
static struct SetAnimResult set_anim_and_return_one(BattleObject *object, u32 slot_id) {
    struct AnimPtrResult anim = set_anim_ptr_from_id(object, slot_id);
    struct SetAnimResult result;

    result.status = 1;
    result.table = anim.table;
    result.flag_probe = anim.flag_probe;
    return result;
}

/* battleObject_actionSetSpriteAnimPtr_80A6D38(r5 = object, r6 = anim id) -> r0 = 1, r1/C/V from the lookup */
Next battleObject_actionSetSpriteAnimPtr_80A6D38(void) {
    struct SetAnimResult result = set_anim_and_return_one(G(BattleObject, R5), R6);
    R0 = result.status;
    R1 = (u32)(uintptr_t)result.table;
    SET_FLAGS_ADD(result.flag_probe, 1);  /* C, V */
    SET_FLAGS_NZ(R0);                     /* N, Z */
    RETURN_TO_CALLER();
}

/* ── battleObject_playAnimFromListPair_80A6D42 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_play_anim_from_list_pair_battle_object *call_battleObject_getFromListPair_80A6E78_battleObject_playAnimFromListPair_80A6D42(ObjectHeader *listBase, u32 pairOffset) {
    return G(Rec_play_anim_from_list_pair_battle_object, battleObject_loadListPairEntry((OverworldMapObject *)listBase, pairOffset));
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_playAnimFromListPair_80A6D42(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline u32 call_addToWordAt_80A6E70_battleObject_playAnimFromListPair_80A6D42(u32 addend, u32 r5, u32 r6) {
    return add_to_word(G(u32, r5 + r6), addend);
}

enum {
    COUNTER_STEP = 4    /* amount the object's counter word advances per call */
};

typedef struct {
    u32 success;        /* always 1 */
    u32 counter;        /* the advanced counter word */
    u32 palette_sum;    /* palette table pointer left by the animation loader */
    u32 subframe;       /* current sub-frame header pointer from the animation loader */
} play_anim_from_list_pair_result;

/* Look up the battle object entry in the list pair, start the animation it names
 * on the object, load the animation data, then advance the counter word found
 * counter_offset bytes into the object. */
static play_anim_from_list_pair_result play_anim_from_list_pair(ObjectHeader *object, u32 counter_offset) {
    Rec_play_anim_from_list_pair_battle_object *entry = call_battleObject_getFromListPair_80A6E78_battleObject_playAnimFromListPair_80A6D42(object, counter_offset);
    u16 anim_id = entry->unk_02;

    call_sprite_setAnimation_battleObject_playAnimFromListPair_80A6D42(anim_id, object);

    AnimLoadResult loaded = load_sprite_animation_data_sprite_loadAnimationData(object);
    u32 counter = call_addToWordAt_80A6E70_battleObject_playAnimFromListPair_80A6D42(COUNTER_STEP, (uintptr_t)object, counter_offset);

    return (play_anim_from_list_pair_result){ 1, counter, loaded.sum, loaded.subframe };
}

/* battleObject_playAnimFromListPair_80A6D42(r5 = object, r6 = word offset) -> r0 = 1, r1 = advanced word */
Next battleObject_playAnimFromListPair_80A6D42(void) {
    play_anim_from_list_pair_result result = play_anim_from_list_pair(G(ObjectHeader, R5), R6);
    R0 = result.success;
    R1 = result.counter;
    R2 = result.palette_sum;
    R3 = result.subframe;
    SET_FLAGS_ADD(result.counter - COUNTER_STEP, COUNTER_STEP);   /* C and V of the callee's add */
    SET_FLAGS_NZ(R0);                                             /* mov r0, #1 */
    RETURN_TO_CALLER();
}

/* ── sprite_setupScalableObjectScale ── */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline BattleObject *call_battleObject_getFromListPair_80A6E78_sprite_setupScalableObjectScale(u32 r5, u32 r6) {
    u32 result = battleObject_loadListPairEntry(G(OverworldMapObject, r5), r6);
    return G(BattleObject, result);
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sprite_setupScalableObjectScale(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

void sprite_make_scalable(ObjectHeader *obj, u32 obj_addr);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);

enum {
    SCALABLE_AFFINE_TAG = 0,
    SCALABLE_FOLLOWUP_STATE_ADDEND = 6
};

/* Make the object's sprite scalable and apply the initial scale stored in its
 * list-pair entry. Always returns 1, which the callers test through the flags. */
static u32 setup_scalable_object_scale(ObjectHeader *object, u32 object_addr, u32 list_arg) {
    sprite_make_scalable(object, object_addr);

    BattleObject *entry = call_battleObject_getFromListPair_80A6E78_sprite_setupScalableObjectScale(object_addr, list_arg);
    u32 scale_y = entry->Param1;
    u32 scale_x = entry->Type;

    apply_scale_parameters(SCALABLE_AFFINE_TAG, scale_x, scale_y, object);

    /* add the follow-up state value to a word in the entry selected by the object and list argument */
    call_addToWordAt_80A6E70_sprite_setupScalableObjectScale(SCALABLE_FOLLOWUP_STATE_ADDEND, object_addr, list_arg);

    return 1;
}

/* sprite_setupScalableObjectScale(r5 = object, r6 = list argument) -> nz, r5 */
Next sprite_setupScalableObjectScale(void) {
    u32 object_addr = R5;
    R0 = setup_scalable_object_scale(G(ObjectHeader, object_addr), object_addr, R6);
    R5 = object_addr;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_unscaleSpriteAndAdvance_80A6D7A ── */
/* The sprite is made unscalable, then the chosen counter word moves on by this much. */
enum { UNSCALE_ADVANCE_AMOUNT = 2 };

UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);
u32 add_to_word(u32 *word, u32 addend);

/* Make the object's sprite unscalable, then add UNSCALE_ADVANCE_AMOUNT to the counter word
 * that lies word_offset bytes into the object.
 * Returns 1; callers branch on the flags this value leaves. */
static u32 make_unscalable_and_advance(OverworldMapObject *object, u32 word_offset, u32 pass_through) {
    sprite_makeUnscalable_body((ObjectHeader *)object, pass_through);
    /* the caller chooses which word of the object is the counter */
    add_to_word((u32 *)((u8 *)object + word_offset), UNSCALE_ADVANCE_AMOUNT);
    return 1;
}

/* battleObject_unscaleSpriteAndAdvance_80A6D7A(object, word offset) -> nz */
Next battleObject_unscaleSpriteAndAdvance_80A6D7A(void) {
    u32 result = make_unscalable_and_advance(G(OverworldMapObject, R5), R6, R2);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── battleObject_loadListEntryScript_80A6D8A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_load_list_entry_script_entry *call_battleObject_getFromListPair_80A6E78_sub_80A6D8A(OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_load_list_entry_script_entry, battleObject_loadListPairEntry(listBase, pairOffset));
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6D8A(u32 addend, OverworldMapObject *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

enum {
    LIST_ENTRY_BYTES = 4   /* the list position advances by one word per entry */
};

/* Load the script for the current entry of the list pair: store the entry's id
 * and the matching script pointer in the state block, then advance the list
 * position by one word. Always returns 1 (callers branch on it being nonzero). */
static u32 load_list_entry_script(OverworldMapObject *state, u32 lists) {
    Rec_load_list_entry_script_entry *entry = call_battleObject_getFromListPair_80A6E78_sub_80A6D8A(state, lists);
    u32 script_id = entry->unk_02;

    state->Param2 = script_id;   /* only the low byte of the id is kept */
    /* the table index uses the full halfword id */
    state->ExtraWord28 = off_80A619C[script_id];

    call_addToWordAt_80A6E70_sub_80A6D8A(LIST_ENTRY_BYTES, state, lists);
    return 1;
}

/* battleObject_loadListEntryScript_80A6D8A(state block, list pair) -> nz */
Next battleObject_loadListEntryScript_80A6D8A(void) {
    u32 loaded = load_list_entry_script(G(OverworldMapObject, R5), R6);
    SET_FLAGS_NZ(loaded);
    RETURN_TO_CALLER();
}

/* ── battleObject_resetActionStateForKind_80A6DAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6DAC(u32 addend, OverworldMapObject *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

/* Addend that the object-kind 0x24 path adds to its word. */
enum { WORD_ADDEND_FOR_KIND_24 = 2 };

/* The one object kind that gets the extra word add. */
enum { KIND_WITH_WORD_ADD = 0x24 };

/* Reset the object's Param2 byte and NameIDAndChip word. For KIND_WITH_WORD_ADD,
 * also add WORD_ADDEND_FOR_KIND_24 to the word at the object's address.
 * Returns true if that was done. */
static bool reset_object_and_add_for_kind_24(BattleObject *object, OverworldMapObject *object_addr, u32 kind) {
    object->Param2 = 0;
    object->NameIDAndChip = 0;

    /* only this object kind gets the extra word add */
    if (kind != KIND_WITH_WORD_ADD)
        return false;

    call_addToWordAt_80A6E70_sub_80A6DAC(WORD_ADDEND_FOR_KIND_24, object_addr, kind);
    return true;
}

/* battleObject_resetActionStateForKind_80A6DAC(r5 = object, r6 = kind) -> Z clear if the add was done */
Next battleObject_resetActionStateForKind_80A6DAC(void) {
    u32 added = reset_object_and_add_for_kind_24(G(BattleObject, R5), G(OverworldMapObject, R5), R6);
    SET_FLAGS_NZ(added);
    RETURN_TO_CALLER();
}

/* ── battleObject_setAlphaAndAdvanceStep_80A6DC6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_battleObject_setAlphaAndAdvanceStep_battleObject *call_battleObject_getFromListPair_80A6E78_battleObject_setAlphaAndAdvanceStep_80A6DC6(OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_battleObject_setAlphaAndAdvanceStep_battleObject, battleObject_loadListPairEntry(listBase, pairOffset));
}

void set_sprite_alpha_blend(u32 alpha_level, ObjectHeader *object);
/* generated wrapper: sprite_setAlpha_8002c7a calls its typed function set_sprite_alpha_blend directly (C values, no guest registers) */
static inline void call_sprite_setAlpha_8002c7a(u32 alpha_level, u32 object) {
    set_sprite_alpha_blend(alpha_level, G(ObjectHeader, object));
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline u32 call_addToWordAt_80A6E70_battleObject_setAlphaAndAdvanceStep_80A6DC6(u32 addend, OverworldMapObject *r5, u32 r6) {
    return add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

enum {
    STEP_WORD_ADVANCE = 4   /* amount added to the object's step word per call */
};

/* Look up the battle object from the list pair, apply the alpha value stored at
 * its +2 field to the object's sprite, then advance the object's step word.
 * Returns the advanced step word. */
static u32 battleObject_setAlphaAndAdvanceStep(OverworldMapObject *listPairA, u32 listPairB) {
    Rec_battleObject_setAlphaAndAdvanceStep_battleObject *battleObject = call_battleObject_getFromListPair_80A6E78_battleObject_setAlphaAndAdvanceStep_80A6DC6(listPairA, listPairB);
    u16 alpha = battleObject->unk_02;
    call_sprite_setAlpha_8002c7a(alpha, (uintptr_t)listPairA);
    return call_addToWordAt_80A6E70_battleObject_setAlphaAndAdvanceStep_80A6DC6(STEP_WORD_ADVANCE, listPairA, listPairB);
}

/* battleObject_setAlphaAndAdvanceStep_80A6DC6(r5, r6) -> r0 = 1, r1 = new step word,
 * C/V from the step addition */
Next battleObject_setAlphaAndAdvanceStep_80A6DC6(void) {
    R1 = battleObject_setAlphaAndAdvanceStep(G(OverworldMapObject, R5), R6);
    R0 = 1;
    SET_FLAGS_ADD(R1 - STEP_WORD_ADVANCE, STEP_WORD_ADVANCE);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearAlphaAndAdvanceStep_80A6DDC ── */
SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
u32 add_to_word(u32 *word, u32 addend);

enum {
    STEP_ADVANCE = 2, /* amount added to the step counter to reach the next step */
};

typedef struct {
    u32 step_word; /* the step counter word after advancing */
    u32 sprite;    /* address of the object's sprite block */
} ClearAlphaStepResult;

/* battleObject_clearAlphaAndAdvanceStep_80A6DDC (080A6DDC):
 * Clears the object's alpha blending, then adds 2 to the word holding the
 * object's step counter (at step_offset bytes into the object), which advances
 * it to the next step. */
static ClearAlphaStepResult battleObject_clearAlphaAndAdvanceStep(ObjectHeader *object, u32 object_addr, u32 step_offset) {
    ClearAlphaStepResult result;

    result.sprite = disable_sprite_alpha(object, object_addr).sprite;
    result.step_word = add_to_word((u32 *)((u8 *)object + step_offset), STEP_ADVANCE);
    return result;
}

/* battleObject_clearAlphaAndAdvanceStep_80A6DDC(r5 = object, r6 = step counter offset)
 * -> r0 = 1, r1 = advanced word, r3 = sprite block, C/V of the add */
Next battleObject_clearAlphaAndAdvanceStep_80A6DDC(void) {
    ClearAlphaStepResult res = battleObject_clearAlphaAndAdvanceStep(G(ObjectHeader, R5), R5, R6);
    R1 = res.step_word;
    R3 = res.sprite;
    R0 = 1;
    SET_FLAGS_ADD(R1 - STEP_ADVANCE, STEP_ADVANCE); /* C/V from advancing the step */
    SET_FLAGS_NZ(1);                                /* N/Z from the final mov r0, #1 */
    RETURN_TO_CALLER();
}

/* ── battleObject_setStateByteAndAdvance_80A6DEC ── */
enum {
    OBJECT_FLAGS_ACTIVE_VISIBLE = 3, /* header flags stored into the object */
    STEP_ADVANCE_battleObject_setStateByteAndAdvance_80A6DEC = 2                 /* amount added to the object's step word */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline u32 call_addToWordAt_80A6E70_battleObject_setStateByteAndAdvance_80A6DEC(u32 addend, OverworldMapObject *r5, u32 r6) {
    return add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

/* battleObject_setStateByteAndAdvance_80A6DEC: stores 3 into the object's first header byte,
 * then adds 2 to the word at the given offset within the object and hands the new word back
 * through advanced_word. Returns 1. */
static u32 set_state_byte_and_advance(OverworldMapObject *obj, u32 word_offset, u32 *advanced_word) {
    obj->Flags = OBJECT_FLAGS_ACTIVE_VISIBLE;
    *advanced_word = call_addToWordAt_80A6E70_battleObject_setStateByteAndAdvance_80A6DEC(STEP_ADVANCE_battleObject_setStateByteAndAdvance_80A6DEC, obj, word_offset);
    return 1;
}

/* battleObject_setStateByteAndAdvance_80A6DEC(r5 = object, r6 = offset of the word within it)
 * -> r0 = 1, r1 = advanced word; C and V are those of the callee's addition */
Next battleObject_setStateByteAndAdvance_80A6DEC(void) {
    u32 advanced_word;
    R0 = set_state_byte_and_advance(G(OverworldMapObject, R5), R6, &advanced_word);
    R1 = advanced_word;
    SET_FLAGS_ADD(advanced_word - STEP_ADVANCE_battleObject_setStateByteAndAdvance_80A6DEC, STEP_ADVANCE_battleObject_setStateByteAndAdvance_80A6DEC);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_actionSetByte0AndAdd2_80A6DFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6DFC(u32 addend, ObjectHeader *r5, u32 r6) {
    add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

enum { ACTION_WORD_INCREMENT = 2 };

/* Activate the object and advance the selected action word. */
static u32 set_state_and_add_two(ObjectHeader *obj, u32 wordOffset) {
    obj->Flags = OBJECT_FLAG_ACTIVE;
    call_addToWordAt_80A6E70_sub_80A6DFC(ACTION_WORD_INCREMENT, obj, wordOffset);
    return 1;
}

/* battleObject_actionSetByte0AndAdd2_80A6DFC(r5 = object, r6 = word offset) -> flags NZ (r0 = 1) */
Next battleObject_actionSetByte0AndAdd2_80A6DFC(void) {
    R0 = set_state_and_add_two(G(ObjectHeader, R5), R6);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_playSoundEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_battleObject_play_sound_effect_entry *call_battleObject_getFromListPair_80A6E78_battleObject_playSoundEffect(OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_battleObject_play_sound_effect_entry, battleObject_loadListPairEntry(listBase, pairOffset));
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_playSoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline u32 call_addToWordAt_80A6E70_battleObject_playSoundEffect(u32 addend, OverworldMapObject *r5, u32 r6) {
    return add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

#define SOUND_LIST_WORD_STEP 4

/* battleObject_playSoundEffect (080A6E0C): play the sound effect stored in a battle object's list entry,
 * then add 4 to the counter word for the same list position.
 * Returns 1 and passes back the updated word; the adapter sets N/Z from the result,
 * and C/V come from the addition in the last callee. */
static u32 battleObject_play_sound_effect(OverworldMapObject *list_index, u32 pair_index, u32 sound_param, u32 *word_after) {
    Rec_battleObject_play_sound_effect_entry *entry = call_battleObject_getFromListPair_80A6E78_battleObject_playSoundEffect(list_index, pair_index);
    u32 sound_id = entry->unk_02;                       /* sound id stored at entry+2 */
    call_PlaySoundEffect_battleObject_playSoundEffect(sound_id, sound_param);
    *word_after = call_addToWordAt_80A6E70_battleObject_playSoundEffect(SOUND_LIST_WORD_STEP, list_index, pair_index);  /* add 4 to the word */
    return 1;
}

/* battleObject_playSoundEffect(r2 = sound param, r5 = list index, r6 = pair index) -> r0 = 1, r1 = updated word */
Next battleObject_playSoundEffect(void) {
    u32 word_after;
    R0 = battleObject_play_sound_effect(G(OverworldMapObject, R5), R6, R2, &word_after);
    R1 = word_after;
    SET_FLAGS_ADD(word_after - SOUND_LIST_WORD_STEP, SOUND_LIST_WORD_STEP);  /* C/V of the callee's add */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_actionSetSpriteMosaic_80A6E22 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline Rec_apply_object_mosaic_object *call_battleObject_getFromListPair_80A6E78_sub_80A6E22(OverworldMapObject *listBase, u32 pairOffset) {
    return G(Rec_apply_object_mosaic_object, battleObject_loadListPairEntry(listBase, pairOffset));
}

MosaicRegs set_mosaic_size(u32 sizeX, u32 sizeY, ObjectHeader *object);

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline u32 call_addToWordAt_80A6E70_sub_80A6E22(u32 addend, OverworldMapObject *r5, u32 r6) {
    return add_to_word(G(u32, (u32)(uintptr_t)r5 + r6), addend);
}

/* What battleObject_actionSetSpriteMosaic_80A6E22 leaves behind: its return value, the advanced word
 * and what setting the mosaic size returned. */
typedef struct {
    u32 status;
    u32 advanced_word;
    MosaicRegs mosaic;
} apply_object_mosaic_result;

#define MOSAIC_WORD_STEP 4

/* Set the mosaic width and height of the object's sprite to the size byte of the current list entry,
 * then advance the list position word (at list_offset in the object) past that entry.
 * Returns status 1 and the new word. */
static apply_object_mosaic_result apply_object_mosaic(OverworldMapObject *map_object, u32 list_offset) {
    Rec_apply_object_mosaic_object *entry = call_battleObject_getFromListPair_80A6E78_sub_80A6E22(map_object, list_offset);
    u32 mosaic_size = entry->unk_02;

    MosaicRegs mosaic = set_mosaic_size(mosaic_size, mosaic_size, (ObjectHeader *)map_object);

    u32 advanced_word = call_addToWordAt_80A6E70_sub_80A6E22(MOSAIC_WORD_STEP, map_object, list_offset);
    return (apply_object_mosaic_result){ 1, advanced_word, mosaic };
}

/* battleObject_actionSetSpriteMosaic_80A6E22(r5 = object, r6 = list position offset) -> r0 = 1, r1 = new word,
 * r2/r3 as left by the mosaic call, C/V from the word addition, N/Z from r0 */
Next battleObject_actionSetSpriteMosaic_80A6E22(void) {
    apply_object_mosaic_result result = apply_object_mosaic(G(OverworldMapObject, (u32)R5), (u32)R6);
    R0 = result.status;
    R1 = result.advanced_word;
    R2 = result.mosaic.r2;
    R3 = result.mosaic.r3;
    SET_FLAGS_ADD(result.advanced_word - MOSAIC_WORD_STEP, MOSAIC_WORD_STEP);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_clearMosaicAndAdd2_80A6E3A ── */
enum {
    MOSAIC_CLEAR_WORD_ADDEND = 2 /* added to the object's word once the mosaic is off */
};

ClearMosaicResult clear_sprite_mosaic(ObjectHeader *header, u32 object_address);
u32 add_to_word(u32 *word, u32 addend);

typedef struct {
    u32 sprite_address; /* address of the sprite sub-object */
    u32 word_value;     /* value handed back by the add */
} ClearMosaicAndAddResult;

/* Clear the object's sprite mosaic effect, then add 2 to the given word of the object. */
static ClearMosaicAndAddResult clear_mosaic_and_add_word(ObjectHeader *header, u32 object_address, u32 *word) {
    ClearMosaicResult mosaic = clear_sprite_mosaic(header, object_address);
    u32 word_value = add_to_word(word, MOSAIC_CLEAR_WORD_ADDEND);
    return (ClearMosaicAndAddResult){ mosaic.sprite_address, word_value };
}

/* sprite_clearMosaicAndAdd2_80A6E3A(r5 = object, r6 = offset of the word in the object) -> r0 = 1, r1 = value from the add,
 * r3 = sprite address, c/v from the add, nz from r0 */
Next sprite_clearMosaicAndAdd2_80A6E3A(void) {
    ClearMosaicAndAddResult result = clear_mosaic_and_add_word(G(ObjectHeader, R5), R5, G(u32, R5 + R6));
    R0 = 1;
    R1 = result.word_value;
    R3 = result.sprite_address;
    SET_FLAGS_ADD(MOSAIC_CLEAR_WORD_ADDEND, result.word_value);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_emptyReturnZero_80A6E4A ── */
/* Does nothing and returns 0. The original sets r0 = 0 (which also sets Z and clears N)
 * and returns to its caller. */
static u32 empty_return_zero(void) {
    return 0;
}

/* battle_emptyReturnZero_80A6E4A(lr) -> nz (r0 = 0) */
Next battle_emptyReturnZero_80A6E4A(void) {
    R0 = empty_return_zero();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_setAnimPtrFromId ── */
/* sprite_setAnimPtrFromId: 080A6E50-080A6E70 THUMB, bn6f asm29.s:3548
 *
 * Stores the animation pointer for the object into the word slot of the object
 * that the slot id selects (the slot id is a byte offset into the object).
 * For the first slot the index comes from byte Param1 of the object and the
 * table is PtrTable_80A6050. Otherwise the index comes from byte Param2 and the
 * table is off_80A619C.
 *
 * Final flags: C is always 0, since the index scaling shifts a byte and so carries
 * out 0. V is the signed overflow of the compare of the slot id with the first
 * slot. The adapter reproduces both with an add of a probe value and 1: the
 * largest signed value gives V=1, C=0; zero gives V=0, C=0.
 */

enum {
    PARAM1_ANIM_SLOT = 0x24,            /* slot that is indexed by Param1 */
    SIGNED_OVERFLOW_PROBE = 0x7FFFFFFF  /* adding 1 to it sets V and leaves C clear */
};

struct AnimPtrResult set_anim_ptr_from_id(BattleObject *object, u32 slot_id) {
    struct AnimPtrResult result;
    u32 anim_index;
    u32 anim_ptr;
    u32 diff;
    u32 overflow;
    u32 *object_words;

    if (slot_id == PARAM1_ANIM_SLOT) {
        anim_index = object->Param1;
        result.table = PtrTable_80A6050;
    } else {
        anim_index = object->Param2;
        result.table = off_80A619C;
    }

    /* Each table entry is a 32-bit pointer. */
    anim_ptr = result.table[anim_index];
    object_words = (u32 *)object;
    object_words[slot_id / sizeof(u32)] = anim_ptr;

    /* Signed overflow of the slot id compare, as it would set V. */
    diff = slot_id - PARAM1_ANIM_SLOT;
    overflow = ((slot_id ^ PARAM1_ANIM_SLOT) & (slot_id ^ diff)) >> 31;
    result.flag_probe = overflow ? SIGNED_OVERFLOW_PROBE : 0;
    return result;
}

/* sprite_setAnimPtrFromId(object, slot id) -> table address, sets C and V */
Next sprite_setAnimPtrFromId(void) {
    struct AnimPtrResult result = set_anim_ptr_from_id(G(BattleObject, R5), R6);
    R1 = (u32)(uintptr_t)result.table;
    SET_FLAGS_ADD(result.flag_probe, 1);
    RETURN_TO_CALLER();
}

/* ── addToWordAt_80A6E70 ── */
/* Add an amount to a word-sized value in place.
 * Returns the value it held before the addition. */
u32 add_to_word(u32 *word, u32 addend) {
    u32 old = *word;
    *word = old + addend;
    return old;
}

/* addToWordAt_80A6E70(r0 = addend, r5 = base, r6 = offset) -> r1 = old value, flags C/V */
Next addToWordAt_80A6E70(void) {
    u32 addend = R0;
    u32 old = add_to_word(G(u32, R5 + R6), addend);
    R1 = old;
    SET_FLAGS_ADD(addend, old);
    RETURN_TO_CALLER();
}

/* ── battleObject_getFromListPair_80A6E78 ── */
/* Read the 32-bit entry that lies pairOffset bytes into a battle object list node.
 * Returns the loaded word; no flags are set. */
u32 battleObject_loadListPairEntry(OverworldMapObject *listBase, u32 pairOffset) {
    /* the caller picks which entry of the node to read, as a byte offset */
    const u8 *nodeBytes = (const u8 *)listBase;

    return *(const u32 *)&nodeBytes[pairOffset];
}

/* battleObject_getFromListPair_80A6E78(r5 = list base, r6 = pair offset) -> r0 */
Next battleObject_getFromListPair_80A6E78(void) {
    R0 = battleObject_loadListPairEntry(G(OverworldMapObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battle_ai_dispatchBeastSp_80A6E98 ── */
/* Calls the beast-SP handler at `target` (the original's `mov lr, pc; bx r0`).
 * Sets r0 = target, r1 = the table index, and r6 = unk_2011A90 as the original does. */
static void call_beast_sp_handler(u32 target, u32 offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = target;
    R1 = offset;
    R6 = A_unk_2011A90;
    GUEST_CALL_ADDR(target);
}

/* Looks up the handler for this object's current state in the handler table
 * and calls it. The handler is one of:
 * battleObject_initBeastSpEnemy, battleObject_updateAnimation, battleObject_releaseMapObjectSlot_80A6F70. */
static void battle_ai_dispatchBeastSp(BattleObject *obj) {
    u32 offset = obj->CurState;
    u32 target = off_80A6EAC[offset / sizeof(*off_80A6EAC)]; /* ROM handler jump table, indexed by byte offset */
    call_beast_sp_handler(target, offset);
}

/* battle_ai_dispatchBeastSp_80A6E98: r5 = battle object. Clobbers the scratch registers. */
Next battle_ai_dispatchBeastSp_80A6E98(void) {
    battle_ai_dispatchBeastSp(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastSpEnemy_80A6EBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_init_beast_sp_enemy_r4 *r4; u32 r5; } call_sprite_load_result_battleObject_initBeastSpEnemy_80A6EBC;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initBeastSpEnemy_80A6EBC call_sprite_load_battleObject_initBeastSpEnemy_80A6EBC(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initBeastSpEnemy_80A6EBC){ G(Rec_init_beast_sp_enemy_r4, R4), R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initBeastSpEnemy_80A6EBC(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2; Rec_init_beast_sp_enemy_r4 *r4; u32 r5; } call_sprite_loadAnimationData_result_battleObject_initBeastSpEnemy_80A6EBC;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initBeastSpEnemy_80A6EBC call_sprite_loadAnimationData_battleObject_initBeastSpEnemy_80A6EBC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initBeastSpEnemy_80A6EBC){ R2, G(Rec_init_beast_sp_enemy_r4, R4), R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initBeastSpEnemy_80A6EBC(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r0; Rec_init_beast_sp_enemy_r4 *r4; u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result call_applyLayerEffectToOWObject_8035694(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result){ R0, G(Rec_init_beast_sp_enemy_r4, R4), R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_battleObject_initBeastSpEnemy_80A6EBC;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_initBeastSpEnemy_80A6EBC call_sprite_setPriority_8002E14_battleObject_initBeastSpEnemy_80A6EBC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_initBeastSpEnemy_80A6EBC){ R1, R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initBeastSpEnemy_80A6EBC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

u32 lookup_map_table_value(BattleObject *obj);
/* generated wrapper: battleObject_resolveMapTableEntry_80A70C0 calls its typed function lookup_map_table_value directly (C values, no guest registers) */
static inline Rec_init_beast_sp_enemy_r4 *call_sub_80A70C0(BattleObject *obj) {
    return G(Rec_init_beast_sp_enemy_r4, lookup_map_table_value(obj));
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battleObject_initBeastSpEnemy_80A6EBC(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { Rec_init_beast_sp_enemy_r4 *r4; u32 r5, r6, r7; } call_battle_loadBeastSpEnemyStats_result;
/* register form: generated wrapper: battle_loadBeastSpEnemyStats has no typed C interface yet */
static inline call_battle_loadBeastSpEnemyStats_result call_battle_loadBeastSpEnemyStats(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_loadBeastSpEnemyStats);
    return (call_battle_loadBeastSpEnemyStats_result){ G(Rec_init_beast_sp_enemy_r4, R4), R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r10; } call_battleObject_updateAnimation_80A6F2C_result;
/* register form: generated wrapper: battleObject_updateAnimation_80A6F2C has no typed C interface yet */
static inline call_battleObject_updateAnimation_80A6F2C_result call_battleObject_updateAnimation_80A6F2C(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_updateAnimation_80A6F2C);
    return (call_battleObject_updateAnimation_80A6F2C_result){ R2, R4, R5, R10 };
}

/* Initialize a Beast-type overworld enemy sprite: load graphics/animation,
 * apply layer effect, set priority and palette, then copy position data from
 * the beast parameter block (if available), optionally load battle stats for
 * event flag 0x5E5, and spawn the object via the animation update. */
void init_beast_sp_enemy(Rec_init_beast_sp_enemy_r4 *r4, OverworldMapObject *r5, u32 r6, u32 r7, u32 r10) {
    /* Mark sprite state as "loading" (3). */
    r5->Flags = 3;

    /* Load sprite graphics: VRAM slot 0x80, palette 0x1C, slot 0x2F. */
    call_sprite_load_result_battleObject_initBeastSpEnemy_80A6EBC sl = call_sprite_load_battleObject_initBeastSpEnemy_80A6EBC(0x80, 0x1C, 0x2F, (u32)(uintptr_t)r5);
    r4 = sl.r4;
    r5 = G(OverworldMapObject, sl.r5);

    /* Set initial animation frame to 0. */
    call_sprite_setAnimation_battleObject_initBeastSpEnemy_80A6EBC(0, ((ObjectHeader *)r5));

    /* Load the full animation sequence data. */
    call_sprite_loadAnimationData_result_battleObject_initBeastSpEnemy_80A6EBC lan = call_sprite_loadAnimationData_battleObject_initBeastSpEnemy_80A6EBC((u32)(uintptr_t)r5);
    r4 = lan.r4;
    r5 = G(OverworldMapObject, lan.r5);

    /* Disable shadow rendering for this sprite. */
    call_sprite_noShadow_battleObject_initBeastSpEnemy_80A6EBC(((ObjectHeader *)r5));

    /* Apply the overworld layer-effect to the object field at sprite + 0xC. */
    call_applyLayerEffectToOWObject_8035694_result lye =
        call_applyLayerEffectToOWObject_8035694((u32)(uintptr_t)r5 + 0xC);
    r4 = lye.r4;
    r5 = G(OverworldMapObject, lye.r5);
    r6 = lye.r6;
    r7 = lye.r7;

    /* Set OAM draw priority. */
    call_sprite_setPriority_8002E14_battleObject_initBeastSpEnemy_80A6EBC(lye.r0, (u32)(uintptr_t)r5);

    /* Assign palette index 1. */
    call_sprite_setPalette_battleObject_initBeastSpEnemy_80A6EBC(1, (u32)(uintptr_t)r5);

    /* Retrieve the beast parameter block (position table pointer). */
    Rec_init_beast_sp_enemy_r4 *params = call_sub_80A70C0(G(BattleObject, r5));
    if (params == 0)
        return;  /* No data available – exit early. */

    /* Store X and Y positions (16-bit, shifted into upper halfword). */
    r4 = params;
    r5->X = (u32)r4->unk_00 << 16;
    r5->Y = (u32)r4->unk_02 << 16;

    /* Zero-initialize remaining movement/animation fields. */
    r5->Z = 0;
    r5->ExtraWord2c = 0;
    r5->ExtraWord34 = 0;
    r5->Param3 = 0;

    /* Behavior code 0x11 = Beast-type enemy. */
    r5->ExtraWord38 = 0x11;

    /* Load battle-specific stats only when event flag 0x5E5 is set
     * (TestEventFlagFromImmediate returns Z clear ⇒ flag set). */
    if (!call_TestEventFlagFromImmediate_battleObject_initBeastSpEnemy_80A6EBC(5, 0xE5)) {
        call_battle_loadBeastSpEnemyStats_result st = call_battle_loadBeastSpEnemyStats((u32)(uintptr_t)r5);
        r4 = st.r4;
        r5 = G(OverworldMapObject, st.r5);
        r6 = st.r6;
        r7 = st.r7;
    }

    /* Mark animation state = 4 and spawn the object. */
    r5->CurState = 4;
    call_battleObject_updateAnimation_80A6F2C((u32)(uintptr_t)r4, (u32)(uintptr_t)r5, r6, r7);
}

/* battleObject_initBeastSpEnemy_80A6EBC(r4, r5, r6, r7, r10, lr) */
Next battleObject_initBeastSpEnemy_80A6EBC(void) {
    u32 saved_r4 = R4, saved_r5 = R5;  /* pop {r4-r7,pc} restores these */
    init_beast_sp_enemy(G(Rec_init_beast_sp_enemy_r4, R4), G(OverworldMapObject, R5), R6, R7, R10);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateAnimation_80A6F2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result_battleObject_updateAnimation_80A6F2C;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F40 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result_battleObject_updateAnimation_80A6F2C call_cutscene_checkOriginalCutsceneScriptPos_8036F40_battleObject_updateAnimation_80A6F2C(void) {
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F40);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result_battleObject_updateAnimation_80A6F2C){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_battleObject_updateAnimation_80A6F2C;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F58 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_battleObject_updateAnimation_80A6F2C call_cutscene_checkOriginalCutsceneScriptPos_8036F58_battleObject_updateAnimation_80A6F2C(void) {
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F58);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_battleObject_updateAnimation_80A6F2C){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38_battleObject_updateAnimation_80A6F2C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5, r10; } call_sub_80A7160_result;
/* register form: generated wrapper: reqBBS_stepTwoAnimSequence_80A7160 has no typed C interface yet */
static inline call_sub_80A7160_result call_sub_80A7160(u32 r2, u32 r5, Rec_battleObject_updateAnimationBody_record *r6) {
    R2 = r2;
    R5 = r5;
    R6 = (u32)(uintptr_t)r6;
    GUEST_CALL(reqBBS_stepTwoAnimSequence_80A7160);
    return (call_sub_80A7160_result){ R5, R10 };
}

typedef struct { u32 r5, r6; } call_battleObject_stepBeastOut_80A6F78_result;
/* register form: generated wrapper: battleObject_stepBeastOut_80A6F78 has no typed C interface yet */
static inline call_battleObject_stepBeastOut_80A6F78_result call_battleObject_stepBeastOut_80A6F78(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_stepBeastOut_80A6F78);
    return (call_battleObject_stepBeastOut_80A6F78_result){ R5, R6 };
}

typedef struct { u32 r5; } call_battle_beastOut_checkPlayerInBoxTrigger_80A70FC_result;
/* register form: generated wrapper: battle_beastOut_checkPlayerInBoxTrigger_80A70FC has no typed C interface yet */
static inline call_battle_beastOut_checkPlayerInBoxTrigger_80A70FC_result call_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_beastOut_checkPlayerInBoxTrigger_80A70FC);
    return (call_battle_beastOut_checkPlayerInBoxTrigger_80A70FC_result){ R5 };
}

typedef struct { u32 r4, r5; } call_sprite_update_result_battleObject_updateAnimation_80A6F2C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_updateAnimation_80A6F2C call_sprite_update_battleObject_updateAnimation_80A6F2C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_updateAnimation_80A6F2C){ R4, R5 };
}

typedef struct { u32 r2; } call_battleObject_copyPwrAtkFieldsToTempBuffer_80A7238_result;
/* register form: generated wrapper: battleObject_copyPwrAtkFieldsToTempBuffer_80A7238 has no typed C interface yet */
static inline call_battleObject_copyPwrAtkFieldsToTempBuffer_80A7238_result call_battleObject_copyPwrAtkFieldsToTempBuffer_80A7238(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_copyPwrAtkFieldsToTempBuffer_80A7238);
    return (call_battleObject_copyPwrAtkFieldsToTempBuffer_80A7238_result){ R2 };
}

/* battleObject_updateAnimation_80A6F2C (0x080A6F2C) and its shared tail at loc_80A6F66.
 * The original pushes r4-r7/lr on entry and pops them at the end, so r4-r6 come back
 * as they went in. The only value this code returns is r2, from the power/attack copy. */

/* Shared tail (loc_80A6F66): run the sprite update, then copy the power/attack fields.
 * object = r5. Returns r2 from the copy. */
static u32 battleObject_animTail(OverworldMapObject *object) {
    call_sprite_update_result_battleObject_updateAnimation_80A6F2C sprite = call_sprite_update_battleObject_updateAnimation_80A6F2C((u32)(uintptr_t)object);
    return call_battleObject_copyPwrAtkFieldsToTempBuffer_80A7238(sprite.r5).r2;
}

/* Animation step for one battle object: object = r5, record = r6. Returns r2. */
u32 battleObject_updateAnimationBody(u32 object, Rec_battleObject_updateAnimationBody_record *record) {
    /* Skip the animation step while a cutscene script or the chatbox is active. */
    if (!call_cutscene_checkOriginalCutsceneScriptPos_8036F40_battleObject_updateAnimation_80A6F2C().z)
        return battleObject_animTail(G(OverworldMapObject, object));

    call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_battleObject_updateAnimation_80A6F2C script_pos =
        call_cutscene_checkOriginalCutsceneScriptPos_8036F58_battleObject_updateAnimation_80A6F2C();
    if (!script_pos.z)
        return battleObject_animTail(G(OverworldMapObject, object));

    if (!call_chatbox_mask_eFlags2009F38_battleObject_updateAnimation_80A6F2C(0x80).z)
        return battleObject_animTail(G(OverworldMapObject, object));

    u8 type = record->unk_09;
    if (type == 1) {
        /* Special state: if the object has a target, run reqBBS_stepTwoAnimSequence_80A7160;
         * otherwise switch the object's state to 8. */
        if (LD32(object + 0x34) != 0) {
            object = call_sub_80A7160(script_pos.r2, object, record).r5;
        } else {
            ST8(object + 8, 8);
        }
        return battleObject_animTail(G(OverworldMapObject, object));
    }

    /* Any other type: step the beast out, then check the player's trigger box. */
    call_battleObject_stepBeastOut_80A6F78_result step =
        call_battleObject_stepBeastOut_80A6F78(object);
    object = call_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(step.r5, step.r6).r5;
    return battleObject_animTail(G(OverworldMapObject, object));
}

/* battleObject_updateAnimation_80A6F2C: r5 = object, r6 = record. The original's own
 * push/pop restores r4-r6, so only r2 is written. */
Next battleObject_updateAnimation_80A6F2C(void) {
    R2 = battleObject_updateAnimationBody(R5, G(Rec_battleObject_updateAnimationBody_record, R6));
    RETURN_TO_CALLER();
}

/* Entry at loc_80A6F66: r5 = object. The caller's pushed frame is popped here. */
Next loc_80A6F66(void) {
    R2 = battleObject_animTail(G(OverworldMapObject, R5));
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── battleObject_releaseMapObjectSlot_80A6F70 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free the overworld map object slot and hand back what the free routine reports. */
UnscalableResult free_map_object_slot(OverworldMapObject *object_slot) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object_slot);
}

/* Free the overworld map object slot used by a battle object. */
void release_map_object_slot(OverworldMapObject *object_slot) {
    free_map_object_slot(object_slot);
}

/* battleObject_releaseMapObjectSlot_80A6F70(r5 = slot, lr = return) -> r1-r3, nz, c, v, lr */
Next battleObject_releaseMapObjectSlot_80A6F70(void) {
    u32 return_addr = LR;
    UnscalableResult freed = free_map_object_slot(G(OverworldMapObject, R5));
    R1 = freed.mask_or_addr;
    R2 = freed.pass_or_after;
    R3 = freed.offset_or_mask;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepBeastOut_80A6F78 ── */
void set_charge_params_from_table(BattleObject *obj_addr);
void update_beast_out_sprite(OverworldMapObject *obj);
u32 pick_beast_sp_face(OverworldMapObject *obj);

/* Moves one coordinate toward its target by step. Returns true if it moved.
 * Does nothing if already at the target or if the remaining distance is smaller than step. */
static bool step_coordinate_toward_target(s32 *coordinate, s32 target, s32 step) {
    s32 position = *coordinate;

    if (position == target)
        return false;

    if (position < target) {
        if (target - position < step)
            return false;
        position += step;
    } else {
        if (position - target < step)
            return false;
        position -= step;
    }

    *coordinate = position;
    return true;
}

/* Beast-out movement step. Each axis moves toward its target by the step size the
 * Beast SP face picker returns. If an axis would overshoot, it is left alone.
 * If neither axis moved, the phase counter (Param3) advances.
 * Here the Timer word holds the X target and ExtraWord28 the Y target. */
static void battleObject_stepBeastOut(OverworldMapObject *obj) {
    set_charge_params_from_table((BattleObject *)obj);
    update_beast_out_sprite(obj);

    s32 step = pick_beast_sp_face(obj);

    bool moved_x = step_coordinate_toward_target(&obj->X, obj->Timer, step);
    bool moved_y = step_coordinate_toward_target(&obj->Y, obj->ExtraWord28, step);

    if (!moved_x && !moved_y)
        obj->Param3++;
}

/* battleObject_stepBeastOut_80A6F78(r5 = object) -> no results; r5/r6 are preserved. */
Next battleObject_stepBeastOut_80A6F78(void) {
    battleObject_stepBeastOut(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setObjectChargeParamsFromTable_80A6FDC ── */
/* Charge-parameter table, indexed as table[kind][variant][step], where the
 * object's Param2 is the kind, Param1 the variant and Param3 the step. A value
 * of CHARGE_LIST_END in a at a step marks the end of that list: the step
 * counter in the object resets to 0 and the lookup is retried. */
#define CHARGE_LIST_END      0xFF

/* One step of a charge list, layout as this function uses it. */
typedef struct {
    u16 a;
    u16 b;
} ChargeParamEntry;

/* Loads the charge parameters for the object's current kind, variant and step
 * into the object. If the step points at the list terminator, the step is
 * reset to 0 and the lookup is repeated. */
void set_charge_params_from_table(BattleObject *obj) {
    for (;;) {
        /* Each word of a kind's table is the address of one variant's list. */
        ChargeParamEntry **variantLists = (ChargeParamEntry **)off_80A7010[obj->Param2];
        ChargeParamEntry *list = variantLists[obj->Param1];
        ChargeParamEntry *entry = &list[obj->Param3];

        u16 paramA = entry->a;
        if (paramA == CHARGE_LIST_END) {
            obj->Param3 = 0;  /* wrap to start of list and retry */
            continue;
        }

        u16 paramB = entry->b;
        /* The words at the HP and NameID offsets receive param a and b << 16
         * (the first is one word store starting at HP). */
        *(u32 *)&obj->HP = paramA << 16;
        obj->NameIDAndChip = paramB << 16;
        return;
    }
}

/* Entry point: takes the battle object. No outputs. */
Next battle_setObjectChargeParamsFromTable_80A6FDC(void) {
    set_charge_params_from_table(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateBeastOutSprite_80A704C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_updateBeastOutSprite_80A704C(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_updateBeastOutSprite_80A704C(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_updateBeastOutSprite_80A704C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Turns a beast-out sprite to face its target: looks up the animation for the
 * angle from the reference point (fields 0xC/0x10) to the position (0x24/0x28)
 * and, if it differs from the current one (0x2C), switches to it. */
void update_beast_out_sprite(OverworldMapObject *obj) {
    u32 dx = obj->Timer - obj->X;
    u32 dy = obj->ExtraWord28 - obj->Y;

    u32 octant = call_battle_calcAngleOctant_800118A(dx, dy);
    if (octant == 0)
        return;

    /* Animation id for this octant, from the table at byte_80A7084. */
    u8 anim = byte_80A7084[octant];
    if (anim == obj->ExtraWord2c)
        return;

    call_sprite_setAnimation_battleObject_updateBeastOutSprite_80A704C(anim, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battleObject_updateBeastOutSprite_80A704C((uintptr_t)obj);
    call_sprite_noShadow_battleObject_updateBeastOutSprite_80A704C((ObjectHeader *)obj);
    obj->ExtraWord2c = anim;
}

/* battleObject_updateBeastOutSprite_80A704C: r5 = battle object; r5 is preserved. */
Next battleObject_updateBeastOutSprite_80A704C(void) {
    update_beast_out_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_pickBeastSpFace_80A708C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AngleResult calc_angle(u32 first, u32 second);
/* generated wrapper: calcAngle_800117C calls its typed function calc_angle directly (C values, no guest registers) */
static inline u32 call_calcAngle_800117C(u32 first, u32 second) {
    return calc_angle(first, second).angle;
}

/* Angles (256 units per full turn) that select the alternate face. */
enum {
    ALT_FACE_ANGLE = 0x20,          /* an eighth of a turn */
    ALT_FACE_OPPOSITE_ANGLE = 0xA0  /* half a turn further */
};

/* Picks the face word for a beast-SP object from the angle between two
 * coordinate pairs. The two alternate-face angles select table entry 1,
 * anything else selects entry 0. The chosen word is stored on the object
 * and returned. */
u32 pick_beast_sp_face(OverworldMapObject *obj) {
    u32 dx = obj->Timer - obj->X;
    u32 dy = obj->ExtraWord28 - obj->Y;
    u32 angle = call_calcAngle_800117C(dx, dy);

    u32 index = 0;
    if (angle == ALT_FACE_ANGLE || angle == ALT_FACE_OPPOSITE_ANGLE)
        index = 1;

    u32 face = byte_80A70B8[index];
    obj->ExtraWord30 = face;
    return face;
}

/* battleObject_pickBeastSpFace_80A708C: r5 = object -> r0 = picked face word.
 * The store to the object happens inside the typed function. */
Next battleObject_pickBeastSpFace_80A708C(void) {
    R0 = pick_beast_sp_face(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_resolveMapTableEntry_80A70C0 ── */
enum {
    DEFAULT_MAP_SLOT = 3,
    MAP_TABLE_ROW_SIZE = 4
};

/* Beast Out maps use their map number. Other maps share the default slot. */
u32 lookup_map_table_value(BattleObject *obj) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_index;

    if (game_state->MapGroup == MAP_GROUP_BEAST_OUT)
        map_index = game_state->MapNumber;
    else
        map_index = DEFAULT_MAP_SLOT;

    obj->Param2 = map_index;

    u32 table_entry = off_80A70EC[map_index];
    u32 row_offset = obj->Param1 * MAP_TABLE_ROW_SIZE;
    return table_entry + row_offset;
}

/* battleObject_resolveMapTableEntry_80A70C0(object) -> r0 */
Next battleObject_resolveMapTableEntry_80A70C0(void) {
    R0 = lookup_map_table_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastOut_checkPlayerInBoxTrigger_80A70FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; u32 z; } call_ReadOWPlayerObjectCoords_result_battle_beastOut_checkPlayerInBoxTrigger_80A70FC;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_battle_beastOut_checkPlayerInBoxTrigger_80A70FC call_ReadOWPlayerObjectCoords_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_battle_beastOut_checkPlayerInBoxTrigger_80A70FC){ result.x, result.y, result.z };
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline u32 call_overworldObject_withinBoxCheck_signed_80011D6(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
    return overworld_box_check(x, y, box_x, box_y, size).inside;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

#define BEASTOUT_TRIGGER_BOX_SIZE 0x120000
#define BEASTOUT_EVENT_HI 5
#define BEASTOUT_EVENT_LO 0xF1

/* If the beast-out trigger flag (EVENT_5F1) isn't set yet, check whether the
 * trigger box around the object contains the player (when the player's
 * coordinate flag is 0) or the stored position, and if so set the flag and
 * mark the object as triggered. */
static void check_player_in_box_trigger(OverworldMapObject *obj, Rec_check_player_in_box_trigger_state *state) {
    u32 boxX, boxY;
    bool triggered = false;

    if (!call_TestEventFlagFromImmediate_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(BEASTOUT_EVENT_HI, BEASTOUT_EVENT_LO))
        return;

    call_ReadOWPlayerObjectCoords_result_battle_beastOut_checkPlayerInBoxTrigger_80A70FC player = call_ReadOWPlayerObjectCoords_battle_beastOut_checkPlayerInBoxTrigger_80A70FC();

    if (player.z == 0) {
        boxX = obj->X;
        boxY = obj->Y;
        if (call_overworldObject_withinBoxCheck_signed_80011D6(
                boxX, boxY, player.x, player.y, BEASTOUT_TRIGGER_BOX_SIZE) == 1
            && state->unk_84 == 0) {
            triggered = true;
        }
    }

    if (!triggered) {
        boxX = obj->X;
        boxY = obj->Y;
        if (state->unk_84 != 0)
            return;
        if (call_overworldObject_withinBoxCheck_signed_80011D6(
                boxX, boxY, state->unk_7C, state->unk_80,
                BEASTOUT_TRIGGER_BOX_SIZE) != 1)
            return;
    }

    call_SetEventFlagFromImmediate_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(BEASTOUT_EVENT_HI, BEASTOUT_EVENT_LO);
    obj->ExtraWord34 = 1;
}

/* battle_beastOut_checkPlayerInBoxTrigger_80A70FC(r5 = object, r6 = state)
 * register form: the original pushes/pops r4, but the box-check wrapper
 * overwrites R4, so it is saved here and restored before returning. */
Next battle_beastOut_checkPlayerInBoxTrigger_80A70FC(void) {
    u32 savedR4 = R4;
    check_player_in_box_trigger(G(OverworldMapObject, R5), G(Rec_check_player_in_box_trigger_state, R6));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── reqBBS_stepTwoAnimSequence_80A7160 ── */
/* Stages and constants of the two-animation sequence. */
enum {
    STAGE_SETUP = 0,
    STAGE_WAIT_FRAME = 1,
    STAGE_SPAWN = 2,
    STAGE_COUNTDOWN = 3,
    INTRO_ANIMATION_BASE = 0xA,
    SPAWN_ANIMATION = 9,
    SPAWN_SOUND = 0xE1,
    FRAME_END_FLAG_reqBBS_stepTwoAnimSequence_80A7160 = 0x80,
    OWNER_COUNTDOWN_MARK = 3,     /* stored in the owner's unk_07 while counting down */
    OWNER_FINISHED_MARK_05 = 3,   /* stored in the owner's byte 0x05 when the sequence ends */
    OWNER_FINISHED_MARK_09 = 2    /* stored in the owner's unk_09 when the sequence ends */
};

/* The owner's fields that LogoScreenState does not name; layout as this function uses it. */
typedef struct {
    u8 pad_00[7];
    u8 unk_07;
    u8 pad_08[1];
    u8 unk_09;
    u8 pad_0A[0x72];
    s32 X;
    s32 Y;
    s32 Z;
} BbsSequenceOwner;

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A7160(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sub_80A7160(u32 object) {
    return load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object)).sum;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A7160(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_sub_80A7160(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80A7160(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void tick_object_sfx_timer(OverworldMapObject *object, u32 sfx_r2);
/* generated wrapper: object_timerCountdownPlaySfx calls its typed function tick_object_sfx_timer directly (C values, no guest registers) */
static inline void call_object_timerCountdownPlaySfx(u32 sfx_r2, u32 object) {
    tick_object_sfx_timer(G(OverworldMapObject, object), sfx_r2);
}

BbsClearResult bbs_clear_request_flag(void);
/* generated wrapper: reqBBS_clearFlag_8140A0C calls its typed function bbs_clear_request_flag directly (C values, no guest registers) */
static inline void call_reqBBS_clearFlag_8140A0C_sub_80A7160(void) {
    bbs_clear_request_flag();
}

void release_map_object_slot(OverworldMapObject *object_slot);
/* generated wrapper: battleObject_releaseMapObjectSlot_80A6F70 calls its typed function release_map_object_slot directly (C values, no guest registers) */
static inline void call_battleObject_releaseMapObjectSlot_80A6F70(OverworldMapObject *object_slot) {
    release_map_object_slot(object_slot);
}

/* One step of a map object's intro/exit sequence. The stage is the object's current action:
 *   setup:      set up the first animation
 *   wait frame: wait for the sprite's frame flag
 *   spawn:      copy the owner's position, play the spawn animation and sound
 *   countdown:  count down, then release the object's map slot */
static void battle_object_step(OverworldMapObject *obj, LogoScreenState *owner, u32 timer_arg)
{
    ObjectHeader *header = (ObjectHeader *)obj;
    BbsSequenceOwner *owner_fields = (BbsSequenceOwner *)owner;
    u8 stage = obj->CurAction;

    if (stage == STAGE_SETUP) {
        call_sprite_setAnimation_sub_80A7160(obj->ExtraWord2c + INTRO_ANIMATION_BASE, header);
        call_sprite_loadAnimationData_sub_80A7160((uintptr_t)obj);
        call_sprite_noShadow_sub_80A7160(header);
        obj->CurAction = stage + 1;
        return;
    }

    if (stage == STAGE_WAIT_FRAME) {
        /* Wait until the sprite reports its frame is ready. */
        if ((call_sprite_getFrameParameters_sub_80A7160(header) & FRAME_END_FLAG_reqBBS_stepTwoAnimSequence_80A7160) == 0)
            return;
        stage = STAGE_SPAWN;
        obj->CurAction = stage;
    }

    if (stage == STAGE_SPAWN) {
        /* Copy the owner's position into the object, then start the spawn animation. */
        s32 pos_x = owner_fields->X;
        s32 pos_y = owner_fields->Y;
        s32 pos_z = owner_fields->Z;
        obj->X = pos_x;
        obj->Y = pos_y;
        obj->Z = pos_z;

        call_sprite_setAnimation_sub_80A7160(SPAWN_ANIMATION, header);
        u32 anim_data = call_sprite_loadAnimationData_sub_80A7160((uintptr_t)obj);
        call_sprite_noShadow_sub_80A7160(header);
        call_PlaySoundEffect_sub_80A7160(SPAWN_SOUND, anim_data);

        obj->CurAction = STAGE_COUNTDOWN;
        return;
    }

    /* Countdown stage and later: count down, then release the object. */
    owner_fields->unk_07 = OWNER_COUNTDOWN_MARK;
    call_object_timerCountdownPlaySfx(timer_arg, (uintptr_t)obj);
    if ((call_sprite_getFrameParameters_sub_80A7160(header) & FRAME_END_FLAG_reqBBS_stepTwoAnimSequence_80A7160) == 0)
        return;

    owner->AltFadeFlag = OWNER_FINISHED_MARK_05;
    call_reqBBS_clearFlag_8140A0C_sub_80A7160();
    obj->CurAction = STAGE_SETUP;
    obj->ExtraWord34 = 0;
    owner_fields->unk_09 = OWNER_FINISHED_MARK_09;
    call_battleObject_releaseMapObjectSlot_80A6F70(obj);
}

/* reqBBS_stepTwoAnimSequence_80A7160: r2 = timer argument, r5 = map object, r6 = owner object. Preserves r5 and r10. */
Next reqBBS_stepTwoAnimSequence_80A7160(void) {
    battle_object_step(G(OverworldMapObject, R5), G(LogoScreenState, R6), R2);
    RETURN_TO_CALLER();
}

/* ── object_timerCountdownPlaySfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_timerCountdownPlaySfx(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define OBJECT_SFX_TIMER        0x38  /* frames left on the object's sound timer; 0 = off */
#define OBJECT_TIMER_SFX        0xE2  /* sound effect played when the timer runs out */

/* Tick the object's sound timer, if it is running. On its last frame, play the sound.
 * PlaySoundEffect leaves r0 holding the sound ID, and the original decrements that,
 * so the timer restarts at OBJECT_TIMER_SFX - 1 and the sound repeats. */
void tick_object_sfx_timer(OverworldMapObject *object, u32 sfx_r2) {
    u32 timer = object->ExtraWord38;

    if (timer == 0)
        return;

    if (timer == 1) {
        call_PlaySoundEffect_object_timerCountdownPlaySfx(OBJECT_TIMER_SFX, sfx_r2);
        timer = OBJECT_TIMER_SFX;
    }

    object->ExtraWord38 = timer - 1;
}

/* object_timerCountdownPlaySfx(r5 = object, r2 = passed on to PlaySoundEffect) */
Next object_timerCountdownPlaySfx(void) {
    tick_object_sfx_timer(G(OverworldMapObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_loadBeastSpEnemyStats ── */
enum {
    PARAM3_ENTRIES = 15,   /* room between the two byte arrays */
    BEAST_SP_SLOTS = 6
};

/* Beast SP enemy stats at byte_2000EC0, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x17];
    u8 Param3[PARAM3_ENTRIES];
    u8 ExtraWord34[BEAST_SP_SLOTS];
    u32 X[BEAST_SP_SLOTS];
    u32 Y[BEAST_SP_SLOTS];
} BeastSpStatsTable;

/* battle_loadBeastSpEnemyStats (0x080A7208): fills in the beast SP enemy
 * stats of the battle object at obj from the table at byte_2000EC0,
 * indexed by the object's slot number in byte 4. */
void load_beast_sp_enemy_stats(OverworldMapObject *obj) {
    const BeastSpStatsTable *stats = (const BeastSpStatsTable *)&byte_2000EC0;
    u32 slot;

    obj->Param2 = byte_2000ED6;  /* shared by all slots */

    slot = obj->Param1;
    obj->Param3 = stats->Param3[slot];
    obj->ExtraWord34 = stats->ExtraWord34[slot];
    obj->X = stats->X[slot];
    obj->Y = stats->Y[slot];
}

/* Thin adapter: takes the battle object and preserves the caller's registers. */
Next battle_loadBeastSpEnemyStats(void) {
    load_beast_sp_enemy_stats(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_copyPwrAtkFieldsToTempBuffer_80A7238 ── */
/* Layout of the temp buffer at byte_2000EC0 as this function uses it: one
 * table per copied field, each indexed by the object's slot. */
typedef struct {
    u8 pad_00[0x17];
    u8 Param3[0xF];
    u8 XCoord[6];
    u32 DirectionWord[6];  /* the word starting at DirectionAngle */
    u32 AnimWord[6];       /* the word starting at CurAnim */
} PwrAtkTempBuffer;

/* Copies a battle object's power/attack fields into the temp buffer at
 * byte_2000EC0, indexed by the object's slot (Param1). Returns the last value
 * loaded from the object (the word at CurAnim). */
u32 copy_pwr_atk_fields_to_temp_buffer(BattleObject *obj) {
    PwrAtkTempBuffer *buffer = (PwrAtkTempBuffer *)&byte_2000EC0;
    u32 slot = obj->Param1;
    u32 anim_word;

    byte_2000ED6 = obj->Param2;
    buffer->Param3[slot] = obj->Param3;
    buffer->XCoord[slot] = obj->XCoord;
    buffer->DirectionWord[slot] = *(u32 *)&obj->DirectionAngle;
    anim_word = *(u32 *)&obj->CurAnim;
    buffer->AnimWord[slot] = anim_word;
    return anim_word;
}

/* battleObject_copyPwrAtkFieldsToTempBuffer_80A7238: 080A7238-080A72B4 THUMB
 *   inputs:  r5 lr
 *   outputs: r2
 *   clobbers: nz c v r0 r1 r3
 *   preserved: r4 r5 r6 r7 */
Next battleObject_copyPwrAtkFieldsToTempBuffer_80A7238(void) {
    R2 = copy_pwr_atk_fields_to_temp_buffer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchAIData_80A72B4 ── */
/* battleObject_dispatchAIData_80A72B4 (080A72B4): runs the AI handler selected by the
 * map object's state byte. The state is a byte offset into the handler table. */

void spawn_beast_out(OverworldMapObject *object, u32 actionContext);
void battle_object_update_from_cur_action(OverworldMapObject *obj, u32 action);
UnscalableResult release_map_object_sub_80A7398(OverworldMapObject *map_object);

enum {
    AI_STATE_SPAWN_BEAST_OUT = 0,
    AI_STATE_UPDATE = 4,
    AI_STATE_RELEASE = 8
};

/* Every handler that takes a context gets the AI block. Only the release handler
 * stores a value in *flag_word_after: the flag word after its bit is cleared. */
static void battleObject_dispatchAIData(OverworldMapObject *battleObject, u32 *flag_word_after) {
    switch (battleObject->CurState) {
    case AI_STATE_SPAWN_BEAST_OUT:
        spawn_beast_out(battleObject, A_unk_2011A90);
        break;
    case AI_STATE_UPDATE:
        battle_object_update_from_cur_action(battleObject, A_unk_2011A90);
        break;
    case AI_STATE_RELEASE: {
        UnscalableResult released = release_map_object_sub_80A7398(battleObject);
        *flag_word_after = released.pass_or_after;
        break;
    }
    default: /* past the handler table: out of domain */
        break;
    }
}

/* battleObject_dispatchAIData_80A72B4(r5 = battle object) */
Next battleObject_dispatchAIData_80A72B4(void) {
    u32 entryR4 = R4;
    u32 object = R5;
    R6 = A_unk_2011A90;
    battleObject_dispatchAIData(G(OverworldMapObject, R5), &R2);
    R4 = entryR4;
    R5 = object;
    R6 = A_unk_2011A90;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutSpawn_80A72D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 lookup_map_table_entry(BattleObject *entity);
/* generated wrapper: battleObject_lookupBeastOutRow_80A75A4 calls its typed function lookup_map_table_entry directly (C values, no guest registers) */
static inline Rec_spawn_beast_out_row *call_battleObject_lookupBeastOutRow_80A75A4(u32 entity) {
    return G(Rec_spawn_beast_out_row, lookup_map_table_entry(G(BattleObject, entity)));
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_beastOutSpawn_80A72D8;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_beastOutSpawn_80A72D8 call_sprite_load_battleObject_beastOutSpawn_80A72D8(u32 r0, u32 r1, u32 r2, OverworldMapObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_beastOutSpawn_80A72D8){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastOutSpawn_80A72D8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_beastOutSpawn_80A72D8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_beastOutSpawn_80A72D8 call_sprite_loadAnimationData_battleObject_beastOutSpawn_80A72D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_beastOutSpawn_80A72D8){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_beastOutSpawn_80A72D8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_battleObject_beastOutSpawn_80A72D8;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_battleObject_beastOutSpawn_80A72D8 call_applyLayerEffectToOWObject_8035694_battleObject_beastOutSpawn_80A72D8(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_battleObject_beastOutSpawn_80A72D8){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_battleObject_beastOutSpawn_80A72D8;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_beastOutSpawn_80A72D8 call_sprite_setPriority_8002E14_battleObject_beastOutSpawn_80A72D8(u32 r0, OverworldMapObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_beastOutSpawn_80A72D8){ R1, R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_beastOutSpawn_80A72D8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

void copy_map_group_extents(OverworldMapObject *obj);
/* generated wrapper: battleObject_loadMapGroupExtents_80A7514 calls its typed function copy_map_group_extents directly (C values, no guest registers) */
static inline void call_battleObject_loadMapGroupExtents_80A7514(OverworldMapObject *obj) {
    copy_map_group_extents(obj);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 refresh_battle_object_sprite(OverworldMapObject *obj);
/* generated wrapper: battleObject_loadFieldsFrom2000EC0_80A76E8 calls its typed function refresh_battle_object_sprite directly (C values, no guest registers) */
static inline void call_sub_80A76E8(OverworldMapObject *obj) {
    refresh_battle_object_sprite(obj);
}

typedef struct { u32 r2, r4, r5, r6, r10; } call_battleObject_updateFromCurAction_80A7354_result;
/* register form: generated wrapper: battleObject_updateFromCurAction_80A7354 has no typed C interface yet */
static inline call_battleObject_updateFromCurAction_80A7354_result call_battleObject_updateFromCurAction_80A7354(OverworldMapObject *r5, u32 r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(battleObject_updateFromCurAction_80A7354);
    return (call_battleObject_updateFromCurAction_80A7354_result){ R2, R4, R5, R6, R10 };
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void spawn_beast_out(OverworldMapObject *object, u32 actionContext) {
    object->Flags = 3;
    Rec_spawn_beast_out_row *row = call_battleObject_lookupBeastOutRow_80A75A4((u32)(uintptr_t)object);

    /* Load the Beast Out sprite and its initial animation. */
    call_sprite_load_battleObject_beastOutSpawn_80A72D8(0x80, 0x1C, 0x2F, object);
    u32 animation = row->unk_04;
    object->Param2 = animation;
    call_sprite_setAnimation_battleObject_beastOutSpawn_80A72D8(animation, (ObjectHeader *)object);
    call_sprite_loadAnimationData_battleObject_beastOutSpawn_80A72D8((u32)(uintptr_t)object);
    call_sprite_noShadow_battleObject_beastOutSpawn_80A72D8((ObjectHeader *)object);

    u32 priority = call_applyLayerEffectToOWObject_8035694_battleObject_beastOutSpawn_80A72D8((u32)(uintptr_t)object + 0xC).r0;
    call_sprite_setPriority_8002E14_battleObject_beastOutSpawn_80A72D8(priority, object);
    call_sprite_setPalette_battleObject_beastOutSpawn_80A72D8(0, (u32)(uintptr_t)object);

    /* Convert the spawn coordinates to 16.16 fixed point. */
    object->X = (u32)row->unk_00 << 16;
    object->Y = (u32)row->unk_02 << 16;
    object->Z = 0;
    object->ExtraWord2c = row->unk_06;
    object->ExtraWord30 = row->unk_07;
    call_battleObject_loadMapGroupExtents_80A7514(object);

    object->Timer = 0;
    object->ExtraWord34 = 0x11;
    if (!call_TestEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(EVENT_5E5 >> 8, EVENT_5E5 & 0xFF))
        call_sub_80A76E8(object);

    /* Run the first action immediately and mark the spawn complete. */
    object->CurState = 4;
    call_battleObject_updateFromCurAction_80A7354(object, actionContext);
    call_SetEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(EVENT_5FF >> 8, EVENT_5FF & 0xFF);
}

Next battleObject_beastOutSpawn_80A72D8(void) {
    spawn_beast_out(G(OverworldMapObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateFromCurAction_80A7354 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result_battleObject_updateFromCurAction_80A7354;
u32 cutscene_isAtOriginalScriptPos(u32 toolkit);
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F40 runs its typed function cutscene_isAtOriginalScriptPos directly (the adapter's statements, no GUEST_CALL) */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result_battleObject_updateFromCurAction_80A7354 call_cutscene_checkOriginalCutsceneScriptPos_8036F40_battleObject_updateFromCurAction_80A7354(void) {
    R2 = cutscene_isAtOriginalScriptPos(R10);
    SET_FLAGS_NZ(R2);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result_battleObject_updateFromCurAction_80A7354){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_battleObject_updateFromCurAction_80A7354;
u32 cutscene_checkOriginalCutsceneScriptPos(void);
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F58 runs its typed function cutscene_checkOriginalCutsceneScriptPos directly (the adapter's statements, no GUEST_CALL) */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_battleObject_updateFromCurAction_80A7354 call_cutscene_checkOriginalCutsceneScriptPos_8036F58_battleObject_updateFromCurAction_80A7354(void) {
    R2 = cutscene_checkOriginalCutsceneScriptPos();
    SET_FLAGS_NZ(R2);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_battleObject_updateFromCurAction_80A7354){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battleObject_updateFromCurAction_80A7354(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r5, r6, r10; } call_req_stepBoardCutsceneAnim_result;
/* register form: generated wrapper: req_stepBoardCutsceneAnim has no typed C interface yet */
static inline call_req_stepBoardCutsceneAnim_result call_req_stepBoardCutsceneAnim(u32 r2, OverworldMapObject *r5, Rec_event_5F1_trigger_state *r6) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    R6 = (u32)(uintptr_t)r6;
    GUEST_CALL(req_stepBoardCutsceneAnim);
    return (call_req_stepBoardCutsceneAnim_result){ R5, R6, R10 };
}

typedef struct { OverworldMapObject *r5; u32 r6; } call_battleObject_beastStepUpdate_80A73A0_result;
void beast_step_update(AIData *obj);
/* register form: generated wrapper: battleObject_beastStepUpdate_80A73A0 runs its typed function beast_step_update directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_beastStepUpdate_80A73A0_result call_battleObject_beastStepUpdate_80A73A0(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    beast_step_update(G(AIData, R5));
    return (call_battleObject_beastStepUpdate_80A73A0_result){ G(OverworldMapObject, R5), R6 };
}

void event_5F1_trigger(OverworldMapObject *obj, Rec_event_5F1_trigger_state *state);
typedef struct { OverworldMapObject *obj; Rec_event_5F1_trigger_state *state; } call_owMapObject_event5F1Trigger_80A75DC_result;
/* generated wrapper: owMapObject_event5F1Trigger_80A75DC calls its typed function event_5F1_trigger directly (C values, no guest registers) */
static inline call_owMapObject_event5F1Trigger_80A75DC_result call_owMapObject_event5F1Trigger_80A75DC(OverworldMapObject *obj, Rec_event_5F1_trigger_state *state) {
    event_5F1_trigger(obj, state);
    return (call_owMapObject_event5F1Trigger_80A75DC_result){ obj, state };
}

typedef struct { u32 r2, r4; AIData *r5; } call_sprite_update_result_battleObject_updateFromCurAction_80A7354;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_updateFromCurAction_80A7354 call_sprite_update_battleObject_updateFromCurAction_80A7354(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_updateFromCurAction_80A7354){ R2, R4, G(AIData, R5) };
}

void store_ai_template_stats(AIData *src, AIData *tmpl);
/* generated wrapper: battle_beastsp_setAITemplateStats_80A775C calls its typed function store_ai_template_stats directly (C values, no guest registers) */
static inline void call_battle_beastsp_setAITemplateStats_80A775C(AIData *src, AIData *tmpl) {
    store_ai_template_stats(src, tmpl);
}

/* battleObject_updateFromCurAction_80A7354: 080A7354-080A7398 THUMB, bn6f asm29.s:4250
 *
 * Per-frame update of a battle object's current action. The action runs only when no
 * cutscene script is active and the chatbox flag is clear. Otherwise it is skipped.
 * The sprite and AI template refresh runs on every path.
 *
 * The original pops r4-r7 at exit, so r4, r5 and r6 return to their entry values.
 * r2 and r10 are left by the last callee that writes them.
 */

#define CHATBOX_FLAG_80          0x80  /* chatbox_mask_eFlags2009F38 mask */
#define ACTION_STATE_ACTIVE      1     /* byte at action+9 */
#define OBJ_STATE_ACTION_DONE    8     /* byte written to obj+8 when no anim is pending */

/* Sprite refresh and AI template update: the tail that every path of the action runs. */
static void refresh_object_sprite_and_ai(OverworldMapObject *obj, AIData *action) {
    call_sprite_update_result_battleObject_updateFromCurAction_80A7354 sprite = call_sprite_update_battleObject_updateFromCurAction_80A7354(obj);
    call_battle_beastsp_setAITemplateStats_80A775C(sprite.r5, action);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void battle_object_update_from_cur_action_inner(OverworldMapObject *obj, u32 action) {
    /* Skip the action while a cutscene script is still running. */
    call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result_battleObject_updateFromCurAction_80A7354 cutsceneA =
        call_cutscene_checkOriginalCutsceneScriptPos_8036F40_battleObject_updateFromCurAction_80A7354();
    if (!cutsceneA.z) {
        refresh_object_sprite_and_ai(obj, G(AIData, action));
        return;
    }

    /* Skip the action while the second cutscene check is blocked. */
    call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_battleObject_updateFromCurAction_80A7354 cutsceneB =
        call_cutscene_checkOriginalCutsceneScriptPos_8036F58_battleObject_updateFromCurAction_80A7354();
    if (!cutsceneB.z) {
        refresh_object_sprite_and_ai(obj, G(AIData, action));
        return;
    }

    /* Skip the action while the chatbox flag is set. */
    bool chatbox =
        call_chatbox_mask_eFlags2009F38_battleObject_updateFromCurAction_80A7354(CHATBOX_FLAG_80);
    if (!chatbox) {
        refresh_object_sprite_and_ai(obj, G(AIData, action));
        return;
    }

    u8 actionState = LD8(action + 9);
    if (actionState == ACTION_STATE_ACTIVE) {
        if (obj->Timer != 0) {
            /* A board cutscene animation is pending: step it. */
            call_req_stepBoardCutsceneAnim_result anim =
                call_req_stepBoardCutsceneAnim(cutsceneB.r2, obj, G(Rec_event_5F1_trigger_state, action));
            obj = G(OverworldMapObject, anim.r5);
            action = anim.r6;
        } else {
            obj->CurState = OBJ_STATE_ACTION_DONE;
        }
    } else {
        /* Any other action state: run the beast step, then the event trigger. */
        call_battleObject_beastStepUpdate_80A73A0_result beast =
            call_battleObject_beastStepUpdate_80A73A0(obj);
        obj = beast.r5;
        action = beast.r6;

        call_owMapObject_event5F1Trigger_80A75DC_result event =
            call_owMapObject_event5F1Trigger_80A75DC(obj, G(Rec_event_5F1_trigger_state, action));
        obj = event.obj;
        action = (u32)(uintptr_t)event.state;
    }

    refresh_object_sprite_and_ai(obj, G(AIData, action));
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void battle_object_update_from_cur_action(OverworldMapObject *obj, u32 action) {
    u32 kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R6 = action;
    battle_object_update_from_cur_action_inner(obj, action);
    R6 = kept_r6;
}

/* Thin adapter: r5 = battle object, r6 = action. Writes nothing back except the
 * entry values of r4, r5 and r6, which the original restores from its stack. */
Next battleObject_updateFromCurAction_80A7354(void) {
    u32 entryR4 = R4;
    u32 entryR5 = R5;
    u32 entryR6 = R6;
    battle_object_update_from_cur_action(G(OverworldMapObject, R5), R6);
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── overworld_freeMapObjectWrapper_80A7398 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release the overworld map object and hand back what the release routine computed. */
UnscalableResult release_map_object_sub_80A7398(OverworldMapObject *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
}

/* Free an overworld map object; this is only a forwarder to FreeOverworldMapObject. */
void free_overworld_map_object_sub_80A7398(OverworldMapObject *map_object) {
    release_map_object_sub_80A7398(map_object);
}

/* overworld_freeMapObjectWrapper_80A7398(r5 = map object) -> r1-r3 as FreeOverworldMapObject computes them */
Next overworld_freeMapObjectWrapper_80A7398(void) {
    UnscalableResult released = release_map_object_sub_80A7398(G(OverworldMapObject, R5));
    R1 = released.mask_or_addr;
    R2 = released.pass_or_after;
    R3 = released.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastStepUpdate_80A73A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ProjectionResult project_object_to_screen_sub_8003694(Rec_project_object_to_screen_sub_8003694_obj_ptr *obj_ptr);
/* generated wrapper: cameraProjectObject_8003694 calls its typed function project_object_to_screen_sub_8003694 directly (C values, no guest registers) */
static inline u32 call_sub_8003694(u32 obj_ptr) {
    return project_object_to_screen_sub_8003694(G(Rec_project_object_to_screen_sub_8003694_obj_ptr, obj_ptr)).visible;
}

u32 battleObject_panelsMatch(OverworldMapObject *obj);
/* generated wrapper: battleObject_checkPanelMatch_80A743C calls its typed function battleObject_panelsMatch directly (C values, no guest registers) */
static inline u32 call_battleObject_checkPanelMatch_80A743C(AIData *obj) {
    return battleObject_panelsMatch(G(OverworldMapObject, (u32)(uintptr_t)obj));
}

void ow_face_player_set_anim(OverworldNPCObject *actor);
/* generated wrapper: ow_facePlayerSetAnim calls its typed function ow_face_player_set_anim directly (C values, no guest registers) */
static inline void call_ow_facePlayerSetAnim(u32 actor) {
    ow_face_player_set_anim(G(OverworldNPCObject, actor));
}

void copy_map_group_extents(OverworldMapObject *obj);
/* generated wrapper: battleObject_loadMapGroupExtents_80A7514 calls its typed function copy_map_group_extents directly (C values, no guest registers) */
static inline void call_sub_80A7514(AIData *obj) {
    copy_map_group_extents(G(OverworldMapObject, (u32)(uintptr_t)obj));
}

void set_anim_from_dir_table(OverworldNPCObject *object);
/* generated wrapper: ow_setAnimFromDirTable calls its typed function set_anim_from_dir_table directly (C values, no guest registers) */
static inline void call_ow_setAnimFromDirTable(u32 object) {
    set_anim_from_dir_table(G(OverworldNPCObject, object));
}

u32 select_ai_ptr_from_table(AIData *battle_obj);
/* generated wrapper: battle_ai_selectAIPtrFromTable_80A7590 calls its typed function select_ai_ptr_from_table directly (C values, no guest registers) */
static inline u32 call_battle_ai_selectAIPtrFromTable_80A7590(AIData *battle_obj) {
    return select_ai_ptr_from_table(battle_obj);
}

/* battleObject_beastStepUpdate_80A73A0 (080A73A0-080A743C): per-frame update of a beast
 * battle object. It refreshes the animation-variant flag, advances the step counter and
 * animation when the object is at its target position, then moves the object along its
 * current axis by the AI-selected step, clamped to its target.
 *
 * Fields of the map object as used here: Param2 is the movement mode, Param3 the number
 * of targets reached, Param4 the animation-variant flag. */

enum {
    BEAST_MOVE_PLUS_X = 0,
    BEAST_MOVE_PLUS_Y = 1,
    BEAST_MOVE_MINUS_X = 2,      /* any higher mode moves -Y */
    BEAST_STEPS_FOR_VARIANT = 3
};

/* Sets the anim-variant flag: on when the object is visible to the camera and has taken
 * enough steps. */
static void beast_update_anim_variant(AIData *obj) {
    OverworldMapObject *object = (OverworldMapObject *)obj;
    u8 variant = 0;

    if (call_sub_8003694((uintptr_t)&object->X) != 0 &&
        object->Param3 >= BEAST_STEPS_FOR_VARIANT)
        variant = 1;
    object->Param4 = variant;
}

/* Called when the object is at its target position: count the step and play the
 * matching animation. A variant object also resets its step counter. */
static void beast_on_panel_match(AIData *obj) {
    OverworldMapObject *object = (OverworldMapObject *)obj;

    object->Param3++;

    if (object->Param4 == 0) {
        call_ow_facePlayerSetAnim((uintptr_t)obj);
        call_sub_80A7514(obj);
    } else {
        call_ow_setAnimFromDirTable((uintptr_t)obj);
        call_sub_80A7514(obj);
        object->Param3 = 0;
    }
}

/* Moves the object along its axis by moveStep. Forward moves stop at the target as an
 * upper limit, backward moves stop at it as a lower limit. */
static void beast_advance_position(OverworldMapObject *object, s32 moveStep) {
    s32 limitX = object->TargetX;
    s32 limitY = object->TargetY;
    u8 mode = object->Param2;

    if (mode == BEAST_MOVE_PLUS_X) {
        s32 x = object->X + moveStep;
        if (x >= limitX)
            x = limitX;
        object->X = x;
    } else if (mode == BEAST_MOVE_PLUS_Y) {
        s32 y = object->Y + moveStep;
        if (y >= limitY)
            y = limitY;
        object->Y = y;
    } else if (mode == BEAST_MOVE_MINUS_X) {
        s32 x = object->X - moveStep;
        if (x <= limitX)
            x = limitX;
        object->X = x;
    } else {
        s32 y = object->Y - moveStep;
        if (y <= limitY)
            y = limitY;
        object->Y = y;
    }
}

void beast_step_update(AIData *obj) {
    beast_update_anim_variant(obj);

    if (call_battleObject_checkPanelMatch_80A743C(obj) == 1)
        beast_on_panel_match(obj);

    s32 moveStep = call_battle_ai_selectAIPtrFromTable_80A7590(obj);
    beast_advance_position((OverworldMapObject *)obj, moveStep);
}

/* The object pointer is only read, and the other saved registers come back unchanged. */
Next battleObject_beastStepUpdate_80A73A0(void) {
    beast_step_update(G(AIData, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_checkPanelMatch_80A743C ── */
/* Returns 1 when the object's position (X, Y) has reached its target
 * (TargetX, TargetY), else 0. The exported interface passes the object
 * as a u32 address, so it is converted to the struct pointer here. */
u32 battleObject_panelsMatch(OverworldMapObject *obj) {
    OverworldMapObject *object = obj;

    if (object->TargetX != object->X)
        return 0;
    if (object->TargetY != object->Y)
        return 0;
    return 1;
}

/* battleObject_checkPanelMatch_80A743C: returns 1 if the object is at its target, else 0 */
Next battleObject_checkPanelMatch_80A743C(void) {
    R0 = battleObject_panelsMatch(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_facePlayerSetAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result_ow_facePlayerSetAnim;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_ow_facePlayerSetAnim call_ReadOWPlayerObjectCoords_ow_facePlayerSetAnim(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_ow_facePlayerSetAnim){ result.x, result.y };
}

u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A_ow_facePlayerSetAnim(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

u8 *map_dir_anim_table_entry(OverworldNPCObject *overworld_object_addr);
/* generated wrapper: ow_getMapDirAnimTableEntry calls its typed function map_dir_anim_table_entry directly (C values, no guest registers) */
static inline u8 *call_ow_getMapDirAnimTableEntry(OverworldNPCObject *overworld_object_addr) {
    return map_dir_anim_table_entry(overworld_object_addr);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_facePlayerSetAnim(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_ow_facePlayerSetAnim(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_facePlayerSetAnim(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Animation table entries are (animation index, facing) byte pairs. An animation index
 * of 0xFF marks an entry to skip. The table holds 4 pairs, so the slot wraps from 7 to 0. */
#define OW_ANIM_SKIP_ENTRY   0xFF
#define OW_ANIM_LAST_SLOT    7

/* Turn the object to face the player and switch to the matching animation.
 * The sprite is only reloaded if the animation differs from the current one. */
void ow_face_player_set_anim(OverworldNPCObject *actor) {
    /* Direction from this object to the player, reduced to an octant. */
    const OverworldMapObject *position = (const OverworldMapObject *)actor;
    call_ReadOWPlayerObjectCoords_result_ow_facePlayerSetAnim player = call_ReadOWPlayerObjectCoords_ow_facePlayerSetAnim();
    u32 dx = player.x - position->X;
    u32 dy = player.y - position->Y;
    u32 octant = call_battle_calcAngleOctant_800118A_ow_facePlayerSetAnim(dx, dy);

    /* Octant 0 keeps the object's current direction; otherwise it maps to octant - 1. */
    u32 dir_index;
    if (octant == 0)
        dir_index = actor->MovementDistance;
    else
        dir_index = octant - 1;
    u32 slot = dir_index << 1;


    const u8 *table = call_ow_getMapDirAnimTableEntry(actor);

    /* Read (animation, facing) pairs from the slot until a usable entry is found. */
    u32 anim;
    u32 facing;
    do {
        anim = table[slot];
        slot++;
        facing = table[slot];
        if (slot == OW_ANIM_LAST_SLOT)
            slot = 0;
        else
            slot++;
    } while (anim == OW_ANIM_SKIP_ENTRY);

    actor->NextX = facing;

    /* Only reload the sprite when the animation actually changes. */
    if (anim == actor->MovementDistance)
        return;
    call_sprite_setAnimation_ow_facePlayerSetAnim(anim, (ObjectHeader *)actor);
    call_sprite_loadAnimationData_ow_facePlayerSetAnim((ObjectHeader *)actor);
    call_sprite_noShadow_ow_facePlayerSetAnim((ObjectHeader *)actor);
    actor->MovementDistance = anim;
}

/* ow_facePlayerSetAnim: turn the given overworld object toward the player. */
Next ow_facePlayerSetAnim(void) {
    ow_face_player_set_anim(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_setAnimFromDirTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *map_dir_anim_table_entry(OverworldNPCObject *overworld_object);
/* generated wrapper: ow_getMapDirAnimTableEntry calls its typed function map_dir_anim_table_entry directly (C values, no guest registers) */
static inline u8 *call_ow_getMapDirAnimTableEntry_ow_setAnimFromDirTable(OverworldNPCObject *overworld_object_addr) {
    return map_dir_anim_table_entry(overworld_object_addr);
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result_ow_setAnimFromDirTable;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_ow_setAnimFromDirTable call_ReadOWPlayerObjectCoords_ow_setAnimFromDirTable(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_ow_setAnimFromDirTable){ result.x, result.y };
}

u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A_ow_setAnimFromDirTable(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_setAnimFromDirTable(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_ow_setAnimFromDirTable(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_setAnimFromDirTable(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

enum {
    DIR_ANIM_NONE = 0xFF,                       /* empty entry of the direction table */
    DIRECTION_COUNT_ow_setAnimFromDirTable = 4,                        /* entries in the direction table */
    LAST_DIRECTION_ENTRY = DIRECTION_COUNT_ow_setAnimFromDirTable - 1
};

/* One entry of the map's direction table, layout as this function uses it */
typedef struct { u8 animation; u8 param; } DirAnimEntry;

/* Choose the object's next animation from the map's direction table, indexed by
 * its current animation. An empty entry means "pick by where the player is". */
void set_anim_from_dir_table(OverworldNPCObject *object) {
    u32 current = object->MovementDistance;
    /* the table address is returned as a number */
    const DirAnimEntry *table = (DirAnimEntry *)call_ow_getMapDirAnimTableEntry_ow_setAnimFromDirTable(object);
    u32 animation = table[current].animation;
    u32 param = table[current].param;

    if (animation == DIR_ANIM_NONE) {
        call_ReadOWPlayerObjectCoords_result_ow_setAnimFromDirTable player = call_ReadOWPlayerObjectCoords_ow_setAnimFromDirTable();
        const OverworldMapObject *map_object = (const OverworldMapObject *)object;
        u32 dx = player.x - map_object->X;
        u32 dy = player.y - map_object->Y;
        u32 octant = call_battle_calcAngleOctant_800118A_ow_setAnimFromDirTable(dx, dy);
        u32 entry;

        if (octant == 0)
            entry = current;
        else if ((s32)octant < DIRECTION_COUNT_ow_setAnimFromDirTable)
            entry = octant;
        else
            entry = 0;

        /* search from that entry, wrapping around, for one that has an animation */
        do {
            animation = table[entry].animation;
            param = table[entry].param;
            if (entry == LAST_DIRECTION_ENTRY)
                entry = 0;
            else
                entry++;
        } while (animation == DIR_ANIM_NONE);
    }

    object->NextX = param;

    /* restart the sprite only if the animation changes */
    if (animation != object->MovementDistance) {
        call_sprite_setAnimation_ow_setAnimFromDirTable(animation, (ObjectHeader *)object);
        call_sprite_loadAnimationData_ow_setAnimFromDirTable((ObjectHeader *)object);
        call_sprite_noShadow_ow_setAnimFromDirTable((ObjectHeader *)object);
        object->MovementDistance = animation;
    }
}

/* ow_setAnimFromDirTable(r5 = overworld object) */
Next ow_setAnimFromDirTable(void) {
    set_anim_from_dir_table(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_loadMapGroupExtents_80A7514 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_copy_map_group_extents_entry *map_group_table_entry(OverworldMapObject *object);
/* generated wrapper: get_mapGroupTableEntry calls its typed function map_group_table_entry directly (C values, no guest registers) */
static inline Rec_copy_map_group_extents_entry *call_get_mapGroupTableEntry(OverworldMapObject *object) {
    return map_group_table_entry(object);
}

/* Copies the two halfwords of this object's map group table entry into its
 * target X and Y, each shifted up to the top 16 bits of a word. */
void copy_map_group_extents(OverworldMapObject *obj) {
    Rec_copy_map_group_extents_entry *entry = call_get_mapGroupTableEntry(obj);

    u32 target_x = entry->unk_00 << 16;
    u32 target_y = entry->unk_02 << 16;

    /* Not finished: this cast remains because other files call this function
     * with the object as a u32. Removing it needs the parameter and those
     * callers changed to OverworldMapObject * together. */
    OverworldMapObject *object = obj;
    object->TargetX = target_x;
    object->TargetY = target_y;
}

/* battleObject_loadMapGroupExtents_80A7514(object) -> nothing */
Next battleObject_loadMapGroupExtents_80A7514(void) {
    copy_map_group_extents(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_getMapDirAnimTableEntry ── */
enum { DEFAULT_DIR_ANIM_TABLE_INDEX = 3 };

/* Beast Out maps select their direction-animation table by map number.
 * All other maps share the default table. */
u8 *map_dir_anim_table_entry(OverworldNPCObject *overworld_object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;
    u32 anim_set;

    if (map_group == MAP_GROUP_BEAST_OUT)
        anim_set = game_state->MapNumber;
    else
        anim_set = DEFAULT_DIR_ANIM_TABLE_INDEX;

    u8 *table_entry = off_80A754C[anim_set];
    u32 object_offset = overworld_object->NextX;
    return table_entry + (object_offset << 3);
}

/* ow_getMapDirAnimTableEntry(r5 = object) -> r0 */
Next ow_getMapDirAnimTableEntry(void) {
    R0 = (u32)(uintptr_t)map_dir_anim_table_entry(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── get_mapGroupTableEntry ── */
/* Map-group table lookup. In map group 0x81 the table is chosen by the current
 * map number; every other group uses the same fixed table. The object's word at
 * +0x30 is the index of the entry in that table. */
enum {
    OTHER_MAP_GROUPS_TABLE_INDEX = 3
};

Rec_copy_map_group_extents_entry *map_group_table_entry(OverworldMapObject *object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 table_index;
    Rec_copy_map_group_extents_entry *table;

    if (map_group == MAP_GROUP_BEAST_OUT)
        table_index = game_state->MapNumber;
    else
        table_index = OTHER_MAP_GROUPS_TABLE_INDEX;

    table = off_80A7580[table_index];
    return &table[object->ExtraWord30];
}

/* get_mapGroupTableEntry(r5 = object, r10 = toolkit) -> r0 */
Next get_mapGroupTableEntry(void) {
    R0 = (u32)(uintptr_t)map_group_table_entry(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_ai_selectAIPtrFromTable_80A7590 ── */
/* AI fields of the object, layout as this function uses it (both are full words). */
typedef struct {
    u8 pad_00[0x28];
    u32 AiRoutine;
    u32 AiIndex;
} AiSelectRecord;

/* Look up the AI routine pointer for the object's AI index in the table at
 * byte_8140C60, store it in the object's AI routine slot, and return it. */
u32 select_ai_ptr_from_table(AIData *battle_obj) {
    AiSelectRecord *ai = (AiSelectRecord *)battle_obj;
    const u32 *ai_table = byte_8140C60;
    u32 ai_routine = ai_table[ai->AiIndex];
    ai->AiRoutine = ai_routine;
    return ai_routine;
}

/* battle_ai_selectAIPtrFromTable_80A7590(r5 = battle object) -> r0 = AI pointer */
Next battle_ai_selectAIPtrFromTable_80A7590(void) {
    R0 = select_ai_ptr_from_table(G(AIData, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_lookupBeastOutRow_80A75A4 ── */
enum {
    BEAST_OUT_DEFAULT_SLOT = 3,
    BEAST_OUT_ROW_SIZE = 8
};

/* Select the map's Beast Out table and return the object's row address. */
u32 lookup_map_table_entry(BattleObject *entity) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 slot;

    if (game_state->MapGroup == MAP_GROUP_BEAST_OUT)
        slot = game_state->MapNumber;
    else
        slot = BEAST_OUT_DEFAULT_SLOT;

    const u32 *table = off_80A75CC;
    u32 base = table[slot];
    u32 row_offset = entity->Param1 * BEAST_OUT_ROW_SIZE;

    return base + row_offset;
}

/* battleObject_lookupBeastOutRow_80A75A4(r5 = entity) -> r0 */
Next battleObject_lookupBeastOutRow_80A75A4(void) {
    R0 = lookup_map_table_entry(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_event5F1Trigger_80A75DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_event5F1Trigger_80A75DC(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; u32 z; } call_ReadOWPlayerObjectCoords_result_owMapObject_event5F1Trigger_80A75DC;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_owMapObject_event5F1Trigger_80A75DC call_ReadOWPlayerObjectCoords_owMapObject_event5F1Trigger_80A75DC(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_owMapObject_event5F1Trigger_80A75DC){ result.x, result.y, result.z };
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline u32 call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_event5F1Trigger_80A75DC(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
    return overworld_box_check(x, y, box_x, box_y, size).inside;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_owMapObject_event5F1Trigger_80A75DC(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

#define EVENT_5F1_HI 5
#define EVENT_5F1_LO 0xF1
#define TRIGGER_BOX_SIZE_owMapObject_event5F1Trigger_80A75DC 0x120000
#define OBJ_POS_X 0xC
#define OBJ_POS_Y 0x10
#define OBJ_TRIGGERED 0x24
#define STATE_ACTIVE_FLAG 0x84
#define STATE_AREA_X 0x7C
#define STATE_AREA_Y 0x80

/* Sets event 5F1 and marks the map object as triggered. */
static void fire_event_5F1(OverworldMapObject *obj) {
    call_SetEventFlagFromImmediate_owMapObject_event5F1Trigger_80A75DC(EVENT_5F1_HI, EVENT_5F1_LO);
    obj->Timer = 1;
}

/* Fires event 5F1 once, when the player is inside the trigger box around the map object,
 * or the object is inside the box stored in the state block. */
void event_5F1_trigger(OverworldMapObject *obj, Rec_event_5F1_trigger_state *state) {
    if (!call_TestEventFlagFromImmediate_owMapObject_event5F1Trigger_80A75DC(EVENT_5F1_HI, EVENT_5F1_LO))
        return;                                   /* already set */

    call_ReadOWPlayerObjectCoords_result_owMapObject_event5F1Trigger_80A75DC player = call_ReadOWPlayerObjectCoords_owMapObject_event5F1Trigger_80A75DC();

    if (player.z == 0) {
        /* Player coordinates valid: is the player within the box around the object? */
        u32 hit = call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_event5F1Trigger_80A75DC(
            obj->X, obj->Y,
            player.x, player.y, TRIGGER_BOX_SIZE_owMapObject_event5F1Trigger_80A75DC);
        if (hit == 1 && state->unk_84 == 0) {
            fire_event_5F1(obj);
            return;
        }
    }

    /* Otherwise check the object against the area stored in the state block. */
    u32 x = obj->X;
    u32 y = obj->Y;
    if (state->unk_84 != 0)
        return;
    u32 areaX = state->unk_7C;
    u32 areaY = state->unk_80;
    if (call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_event5F1Trigger_80A75DC(x, y, areaX, areaY, TRIGGER_BOX_SIZE_owMapObject_event5F1Trigger_80A75DC) == 1)
        fire_event_5F1(obj);
}

/* owMapObject_event5F1Trigger_80A75DC(r5 = map object, r6 = state block)
 * r4 is preserved (the original pushes and pops it). */
Next owMapObject_event5F1Trigger_80A75DC(void) {
    u32 saved_r4 = R4;
    event_5F1_trigger(G(OverworldMapObject, R5), G(Rec_event_5F1_trigger_state, R6));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── req_stepBoardCutsceneAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_req_stepBoardCutsceneAnim(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
typedef struct { u32 sum; u32 object; } call_sprite_loadAnimationData_result_req_stepBoardCutsceneAnim;
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline call_sprite_loadAnimationData_result_req_stepBoardCutsceneAnim call_sprite_loadAnimationData_req_stepBoardCutsceneAnim(u32 object) {
    AnimLoadResult result = load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
    return (call_sprite_loadAnimationData_result_req_stepBoardCutsceneAnim){ result.sum, object };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_req_stepBoardCutsceneAnim(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_req_stepBoardCutsceneAnim(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

typedef struct { u32 r4, r5, r10; } call_PlaySoundEffect_result_req_stepBoardCutsceneAnim;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_req_stepBoardCutsceneAnim call_PlaySoundEffect_req_stepBoardCutsceneAnim(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_req_stepBoardCutsceneAnim){ R4, R5, R10 };
}

typedef struct { Rec_tick_delayed_sfx_object *r5; u32 r6, r10; } call_object_playDelayedSfx_result;
/* register form: generated wrapper: object_playDelayedSfx has no typed C interface yet */
static inline call_object_playDelayedSfx_result call_object_playDelayedSfx(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(object_playDelayedSfx);
    return (call_object_playDelayedSfx_result){ G(Rec_tick_delayed_sfx_object, R5), R6, R10 };
}

typedef struct { u32 r4, r5; } call_reqBBS_clearFlag_8140A0C_result;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result call_reqBBS_clearFlag_8140A0C_req_stepBoardCutsceneAnim(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result){ R4, R5 };
}

void free_overworld_map_object_sub_80A7398(OverworldMapObject *map_object);
/* generated wrapper: overworld_freeMapObjectWrapper_80A7398 calls its typed function free_overworld_map_object_sub_80A7398 directly (C values, no guest registers) */
static inline void call_sub_80A7398(OverworldMapObject *r5) {
    free_overworld_map_object_sub_80A7398(r5);
}

/* req_stepBoardCutsceneAnim, one step per call.
 * obj: the animated object (r5), ctx: the cutscene context (r6), r2: the caller's r2 on entry.
 * The object's step counter is at obj+9. The original pops r4-r7 on return, so the
 * adapter leaves r5, r6 and r10 as they were on entry. The callees preserve r4, so the
 * original's r4 after any call is the step value read at entry; the code uses that local. */
void step_board_cutscene_anim(u32 obj, u32 ctx, u32 r2) {
    u32 step = LD8(obj + 9);

    if (step == 0) {
        /* Start the cutscene pose: animation (obj+5) + 10. */
        call_sprite_setAnimation_req_stepBoardCutsceneAnim(LD8(obj + 5) + 0xA, G(ObjectHeader, obj));
        call_sprite_loadAnimationData_result_req_stepBoardCutsceneAnim load = call_sprite_loadAnimationData_req_stepBoardCutsceneAnim(obj);
        obj = load.object;
        call_sprite_noShadow_req_stepBoardCutsceneAnim(G(ObjectHeader, obj));
        ST8(obj + 9, step + 1);
        return;
    }

    if (step == 1) {
        /* Wait until the current frame reports its flag (bit 0x80), then advance. */
        u32 frame = call_sprite_getFrameParameters_req_stepBoardCutsceneAnim(G(ObjectHeader, obj));
        if ((frame & 0x80) == 0)
            return;
        step = 2;
        ST8(obj + 9, step);
        /* Falls through into step 2 in the same call. */
    }

    if (step == 2) {
        /* Copy three words from the context into the object, then show animation 9
         * and play sound effect 0xE1. All three context words are read before any write. */
        u32 word0 = LD32(ctx + 0x7C);
        u32 word1 = LD32(ctx + 0x80);
        u32 word2 = LD32(ctx + 0x84);
        ST32(obj + 0xC, word0);
        ST32(obj + 0x10, word1);
        ST32(obj + 0x14, word2);

        call_sprite_setAnimation_req_stepBoardCutsceneAnim(9, G(ObjectHeader, obj));
        call_sprite_loadAnimationData_result_req_stepBoardCutsceneAnim load = call_sprite_loadAnimationData_req_stepBoardCutsceneAnim(obj);
        obj = load.object;
        call_sprite_noShadow_req_stepBoardCutsceneAnim(G(ObjectHeader, obj));
        call_PlaySoundEffect_result_req_stepBoardCutsceneAnim sound = call_PlaySoundEffect_req_stepBoardCutsceneAnim(0xE1, load.sum);
        obj = sound.r5;
        ST8(obj + 9, step + 1);
        return;
    }

    /* Final step: start the delayed sfx, wait for the frame flag, then hand off. */
    ST8(ctx + 7, 3);
    call_object_playDelayedSfx_result delayed = call_object_playDelayedSfx(r2, obj);
    obj = (u32)(uintptr_t)delayed.r5;
    ctx = delayed.r6;

    u32 frame = call_sprite_getFrameParameters_req_stepBoardCutsceneAnim(G(ObjectHeader, obj));
    if ((frame & 0x80) == 0)
        return;

    ST8(ctx + 5, 3);
    call_reqBBS_clearFlag_8140A0C_result cleared = call_reqBBS_clearFlag_8140A0C_req_stepBoardCutsceneAnim();
    obj = cleared.r5;
    ST8(obj + 9, 0);
    ST32(obj + 0x24, 0);
    ST8(ctx + 9, 2);
    call_sub_80A7398(G(OverworldMapObject, obj));
}

/* req_stepBoardCutsceneAnim: r5 = object, r6 = context, r2 = entry value (r10 is the toolkit). */
Next req_stepBoardCutsceneAnim(void) {
    step_board_cutscene_anim(R5, R6, R2);
    RETURN_TO_CALLER();
}

/* ── object_playDelayedSfx ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SFX_DELAYED_PLAY = 0xE2  /* sound effect played when the delay runs out */
};

/* Counts down an object's delayed-sound timer and plays the sound when the timer is at 1.
 * A timer of 0 is idle. On the frame the sound plays, the timer is not set to 0:
 * it is left at the sound ID minus 1, because the original decrements the value
 * that still holds the ID after the call. */
void tick_delayed_sfx(OverworldMapObject *object, u32 sound_param) {
    u32 countdown = object->ExtraWord34;

    if (countdown == 0)
        return;

    if (countdown == 1) {
        play_sound_effect(SFX_DELAYED_PLAY, sound_param);
        object->ExtraWord34 = SFX_DELAYED_PLAY - 1;
    } else {
        object->ExtraWord34 = countdown - 1;
    }
}

/* object_playDelayedSfx(r2 = sound param, r5 = object); r5, r6 and r10 are left as they were */
Next object_playDelayedSfx(void) {
    tick_delayed_sfx(G(OverworldMapObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_loadFieldsFrom2000EC0_80A76E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_map_group_extents(OverworldMapObject *obj);
/* generated wrapper: battleObject_loadMapGroupExtents_80A7514 calls its typed function copy_map_group_extents directly (C values, no guest registers) */
static inline void call_battleObject_loadMapGroupExtents_80A7514_sub_80A76E8(OverworldMapObject *obj) {
    copy_map_group_extents(obj);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A76E8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline OverworldMapObject *call_sprite_loadAnimationData_sub_80A76E8(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return ((OverworldMapObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A76E8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_sub_80A76E8(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

#define EVENT_5E5_BANK 5
#define EVENT_5E5_FLAG 0xE5

enum {
    OBJECT_TYPE_COUNT = 3,  /* entries in each per-type column */
    PLACEMENT_COUNT = 6     /* entries in each placement column */
};

enum {
    SPECIAL_MAP_GROUP = 0x81,          /* the one map group with its own clearing type */
    CLEARING_TYPE_IN_SPECIAL_MAP = 1,  /* object type that clears the event there */
    CLEARING_TYPE_ELSEWHERE = 2        /* object type that clears the event in other map groups */
};

/* Object settings at byte_2000EC0, layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u8 PlacementBase;                      /* added to the type to pick a placement */
    u8 pad_07[0x13];
    u8 ExtraWord2c[OBJECT_TYPE_COUNT];     /* by type */
    u8 Param2[OBJECT_TYPE_COUNT];          /* by type: animation index */
    u8 Param3[OBJECT_TYPE_COUNT];          /* by type */
    u8 ExtraWord30[OBJECT_TYPE_COUNT];     /* by type */
    u8 Timer[PLACEMENT_COUNT];             /* by placement */
    u32 X[PLACEMENT_COUNT];                /* by placement */
    u32 Y[PLACEMENT_COUNT];                /* by placement */
} FieldObjectSettings;

/* Fills a map object's fields from the settings at byte_2000EC0, loads its
 * map-group extents and animation with no shadow, and clears event flag 0x5E5
 * when the object's type is the one for the current map group. */
u32 refresh_battle_object_sprite(OverworldMapObject *obj) {
    FieldObjectSettings *settings = (FieldObjectSettings *)&byte_2000EC0;

    /* Per-type settings. */
    u32 type = obj->Param1;
    obj->ExtraWord2c = settings->ExtraWord2c[type];
    obj->Param2 = settings->Param2[type];
    obj->Param3 = settings->Param3[type];
    obj->ExtraWord30 = settings->ExtraWord30[type];

    /* Placement settings, offset by the stored base. */
    u32 placement = settings->PlacementBase + type;
    obj->Timer = settings->Timer[placement];
    obj->X = settings->X[placement];
    obj->Y = settings->Y[placement];

    call_battleObject_loadMapGroupExtents_80A7514_sub_80A76E8(obj);
    call_sprite_setAnimation_sub_80A76E8(obj->Param2, (ObjectHeader *)obj);
    /* Loading the animation data hands the object pointer back. */
    obj = call_sprite_loadAnimationData_sub_80A76E8((ObjectHeader *)obj);
    call_sprite_noShadow_sub_80A76E8((ObjectHeader *)obj);

    /* The type that clears the event depends on the map group. */
    u32 clearing_type = CLEARING_TYPE_ELSEWHERE;
    u32 map_group = eToolkit.GameStatePtr->MapGroup;
    if (map_group == SPECIAL_MAP_GROUP)
        clearing_type = CLEARING_TYPE_IN_SPECIAL_MAP;

    if (obj->Param1 == clearing_type)
        call_ClearEventFlagFromImmediate_sub_80A76E8(EVENT_5E5_BANK, EVENT_5E5_FLAG);

    return (uintptr_t)obj;
}

/* battleObject_loadFieldsFrom2000EC0_80A76E8(r5 = battle object) -> r5 (r6 is untouched) */
Next battleObject_loadFieldsFrom2000EC0_80A76E8(void) {
    R5 = refresh_battle_object_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastsp_setAITemplateStats_80A775C ── */
/* Sizes of the per-fighter arrays in the AI template buffer. */
enum {
    TEMPLATE_SLOTS = 3,    /* entries indexed by slot */
    TEMPLATE_ENTRIES = 6   /* entries indexed by turn counter + slot */
};

/* Per-fighter AI template buffer at byte_2000EC0, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1A];
    u8 TimeStopMirrorHeld[TEMPLATE_SLOTS];
    u8 APwrAtk[TEMPLATE_SLOTS];
    u8 BButton[TEMPLATE_SLOTS];
    u8 JoypadFrozen[TEMPLATE_SLOTS];
    u8 JoypadPressed[TEMPLATE_ENTRIES];
    u32 AiDifficultyTier[TEMPLATE_ENTRIES];
    u32 CounterHealDamage[TEMPLATE_ENTRIES];
} AITemplateBuffer;

/* The words of an AI data record that are copied whole, layout as this function reads them. */
typedef struct {
    u8 pad_00[0x0C];
    u32 AiDifficultyTier;
    u32 CounterHealDamage;
    u8 pad_14[0x10];
    u32 JoypadPressed;
    u8 pad_28[0x04];
    u32 TimeStopMirrorHeld;
    u32 JoypadFrozen;
} AITemplateSourceWords;

/* Copy one AI template's stats into the per-fighter template buffer.
 * src: AI data record of the battle object; tmpl: AI template. */
void store_ai_template_stats(AIData *src, AIData *tmpl) {
    AITemplateBuffer *buffer = (AITemplateBuffer *)&byte_2000EC0;
    const AITemplateSourceWords *words = (const AITemplateSourceWords *)src;
    u32 slot = src->NaviBonusIndex;
    u32 index = tmpl->SelfDestructTurnCounter + slot;

    buffer->TimeStopMirrorHeld[slot] = words->TimeStopMirrorHeld;
    buffer->APwrAtk[slot] = src->APwrAtk;
    buffer->BButton[slot] = src->BButton;
    buffer->JoypadFrozen[slot] = words->JoypadFrozen;
    buffer->JoypadPressed[index] = words->JoypadPressed;

    buffer->AiDifficultyTier[index] = words->AiDifficultyTier;
    buffer->CounterHealDamage[index] = words->CounterHealDamage;
}

/* 080A775C: inputs r5 (battle object record), r6 (AI template); no outputs. */
Next battle_beastsp_setAITemplateStats_80A775C(void) {
    store_ai_template_stats(G(AIData, R5), G(AIData, R6));
    RETURN_TO_CALLER();
}

/* ── ow_dispatchObjectHandler_80A77A8 ── */
/* Jump table at off_80A77BC, indexed by the type byte stored at object+08.
 * Each entry is a routine called with r0 = its own table address and
 * r1 = the type byte (exactly what the original's `mov lr, pc; bx r0`
 * leaves in the registers). */
static void call_table_handler(u32 handler, u32 selection) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = selection;
    GUEST_CALL_ADDR(handler);
}

/* Dispatch the per-type routine for the object in r5. The routine's results
 * are whatever it leaves in r2-r5 and r8-r12; since the call goes through
 * the real register file, those pass straight through to the caller. */
static void sub_80A77A8_dispatch(OverworldMapObject *object) {
    u32 selection = object->CurState;
    u32 handler = off_80A77BC[selection / sizeof(*off_80A77BC)];
    call_table_handler(handler, selection);
}

/* ow_dispatchObjectHandler_80A77A8(r5 = object) -> r2 r3 r4 r5 r8 r9 r10 r11 r12 from the callee */
Next ow_dispatchObjectHandler_80A77A8(void) {
    sub_80A77A8_dispatch(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setupObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_sprite_setupObjectSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sprite_setupObjectSprite call_sprite_load_sprite_setupObjectSprite(u32 r0, u32 r1, u32 r2, OverworldMapObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sprite_setupObjectSprite){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_setupObjectSprite(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sprite_setupObjectSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_setupObjectSprite call_sprite_loadAnimationData_sprite_setupObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_setupObjectSprite){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_setupObjectSprite(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sprite_setupObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_sprite_setupObjectSprite(u32 r0, OverworldMapObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_setupObjectSprite;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_setupObjectSprite call_sprite_update_sprite_setupObjectSprite(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_setupObjectSprite){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_setupObjectSprite: flag the object, load its sprite graphics, animation,
 * palette and priority, then refresh the sprite. obj is the object pointer, which
 * the original keeps in r5 for the whole routine. */
void setup_object_sprite_sprite_setupObjectSprite(OverworldMapObject *obj) {
    /* Mark the object as active (state 3). */
    obj->Flags = 3;

    /* Load the sprite graphics, using the object's byte at +7 as the third argument. */
    call_sprite_load_sprite_setupObjectSprite(0x80, 0x1C, obj->Param4, obj);

    /* Select the animation stored at +4. */
    call_sprite_setAnimation_sprite_setupObjectSprite(obj->Param1, (uintptr_t)obj);
    call_sprite_loadAnimationData_sprite_setupObjectSprite((uintptr_t)obj);

    /* This sprite has no shadow. */
    call_sprite_noShadow_sprite_setupObjectSprite((uintptr_t)obj);

    /* Apply the palette at +5 and the priority at +6. */
    call_sprite_setPalette_sprite_setupObjectSprite(obj->Param2, (uintptr_t)obj);
    call_sprite_setPriority_8002E14_sprite_setupObjectSprite(obj->Param3, obj);

    /* Mark setup as complete (state 4), then refresh the sprite. */
    obj->CurState = 4;
    call_sprite_update_sprite_setupObjectSprite(obj);
}

/* sprite_setupObjectSprite: no results of its own; the last callee's registers remain. */
Next sprite_setupObjectSprite(void) {
    setup_object_sprite_sprite_setupObjectSprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_tickAnimationWithEndEvent_80A77FC ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    FRAME_FLAG_ANIMATION_END = 0x80,
    SPRITE_EVENT_ANIMATION_END = 8
};

/* Signal the end of the animation cycle before updating the sprite. */
SpriteUpdateResult tick_animation_with_end_event(OverworldMapObject *obj)
{
    struct sprite_frame_params_sprite_getFrameParameters frame =
        read_sprite_frame_params((ObjectHeader *)obj);

    if (frame.attr_flags & FRAME_FLAG_ANIMATION_END)
        obj->CurState = SPRITE_EVENT_ANIMATION_END;

    return sprite_update_frame((ObjectHeader *)obj);
}

Next sprite_tickAnimationWithEndEvent_80A77FC(void)
{
    SpriteUpdateResult update = tick_animation_with_end_event(G(OverworldMapObject, R5));
    R2 = update.r2;
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObject ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Frees an overworld map object through FreeOverworldMapObject and hands back
 * the pass-through value that the release leaves for the caller. */
u32 free_overworld_map_object_ow_freeMapObject(OverworldMapObject *map_object) {
    UnscalableResult released =
        free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
    return released.pass_or_after;
}

/* ow_freeMapObject(r5 = map object) -> r2 as left by FreeOverworldMapObject, r5 unchanged */
Next ow_freeMapObject(void) {
    R2 = free_overworld_map_object_ow_freeMapObject(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchOnSubtype_80A781C ── */
/* Table of per-subtype setup routines. The original indexes it by the byte
 * subtype (not by word), so each lookup reads a word at table + subtype. */

/* Calls the setup routine at a thumb code address. The routine works on the
 * current battle object and returns to us. */
static void call_subtype_handler(u32 handler_address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler_address);
}

/* Looks up the setup routine for this object's state and runs it. */
static void dispatch_on_subtype(BattleObject *object) {
    u8 subtype = object->CurState;
    u32 handler_address = off_80A7830[subtype / sizeof(*off_80A7830)]; /* ROM handler table indexed by byte */
    call_subtype_handler(handler_address);
}

/* battleObject_dispatchOnSubtype_80A781C: 080A781C-080A783C THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r2 r4 r5 r6 r10 r11
 *   clobbers (unused by callers): nz c v r0 r1 r3 r7 r8 r9 r12 lr
 *   preserved: - */
Next battleObject_dispatchOnSubtype_80A781C(void) {
    dispatch_on_subtype(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setupBeastOutFalzar ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
typedef struct { u32 result; OverworldMapObject *object; } call_sprite_load_result_sprite_setupBeastOutFalzar;
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline call_sprite_load_result_sprite_setupBeastOutFalzar call_sprite_load_sprite_setupBeastOutFalzar(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    u32 result = load_object_sprite_sprite_load(flags2, category, index, object);
    return (call_sprite_load_result_sprite_setupBeastOutFalzar){ result, ((OverworldMapObject *)object) };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_setupBeastOutFalzar(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4; OverworldMapObject *r5; } call_sprite_loadAnimationData_result_sprite_setupBeastOutFalzar;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_setupBeastOutFalzar call_sprite_loadAnimationData_sprite_setupBeastOutFalzar(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_setupBeastOutFalzar){ R2, R4, G(OverworldMapObject, R5) };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_setupBeastOutFalzar(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sprite_setupBeastOutFalzar(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2, r4, r5, r6; } call_sprite_setupBeastOutSprite_80A786C_result;
/* register form: generated wrapper: sprite_setupBeastOutSprite_80A786C has no typed C interface yet */
static inline call_sprite_setupBeastOutSprite_80A786C_result call_sprite_setupBeastOutSprite_80A786C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_setupBeastOutSprite_80A786C);
    return (call_sprite_setupBeastOutSprite_80A786C_result){ R2, R4, R5, R6 };
}

/* Result registers of sprite_setupBeastOutFalzar: r2, r4, r5, r6. */

/* Set up a Beast Out Falzar sprite at the given sprite state block.
 * Loads the sprite graphics, sets the default animation and palette,
 * disables the shadow, and finishes the Beast Out sprite setup. */
BeastOutFalzarResult setup_beast_out_falzar(OverworldMapObject *sprite) {
    /* Mark the sprite state as Beast Out (3). */
    sprite->Flags = 3;

    /* Load the sprite graphics; the call returns the updated block pointer. */
    call_sprite_load_result_sprite_setupBeastOutFalzar loaded = call_sprite_load_sprite_setupBeastOutFalzar(0x80, 0x1C, 0x47, ((ObjectHeader *)sprite));
    sprite = loaded.object;

    /* Keep the animation id stored at +4, and copy the loaded value to +5. */
    u32 anim_id = sprite->Param1;
    sprite->Param2 = loaded.result;
    call_sprite_setAnimation_sprite_setupBeastOutFalzar(anim_id, ((ObjectHeader *)sprite));

    /* Load animation data and turn off the shadow. */
    call_sprite_loadAnimationData_result_sprite_setupBeastOutFalzar anim = call_sprite_loadAnimationData_sprite_setupBeastOutFalzar((uintptr_t)sprite);
    sprite = anim.r5;
    call_sprite_noShadow_sprite_setupBeastOutFalzar(((ObjectHeader *)sprite));

    /* Use palette 0, then mark the sprite state as 4 at +8. */
    call_sprite_setPalette_sprite_setupBeastOutFalzar(0, (uintptr_t)sprite);
    sprite->CurState = 4;

    /* Finish the Beast Out sprite setup and return its registers. */
    call_sprite_setupBeastOutSprite_80A786C_result beast =
        call_sprite_setupBeastOutSprite_80A786C((uintptr_t)sprite);
    BeastOutFalzarResult result = { beast.r2, beast.r4, beast.r5, beast.r6 };
    return result;
}

/* sprite_setupBeastOutFalzar: r5 = sprite state block -> r2 r4 r5 r6 */
Next sprite_setupBeastOutFalzar(void) {
    BeastOutFalzarResult res = setup_beast_out_falzar(G(OverworldMapObject, R5));
    R2 = res.r2;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── sprite_setupBeastOutSprite_80A786C ── */
SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
BeastSpDmg load_beast_sp_dmg(void);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    BEAST_FLAGS_HIDDEN = 1,
    BEAST_FLAGS_SHOWN = 3,
    BEAST_SPRITE_PRIORITY = 2,
    BEAST_COUNT_MAX = 16, /* the loader caps the count at this value */
};


/* Set up the Beast Out sprite object from the current battle data:
 * position, animation, visibility, alpha and priority, then update it once. */
BeastOutSpriteSetup setup_beast_out_sprite(OverworldMapObject *sprite) {
    BeastSpDmg beast = load_beast_sp_dmg();

    sprite->X = beast.value_00;
    sprite->Y = beast.value_04;
    sprite->Z = beast.value_08;
    sprite->Param1 = beast.value_0C; /* animation to show */

    /* a count of 0 stays hidden; 0 and the maximum are drawn without alpha blending */
    u32 count = beast.count;
    u32 flags = (count == 0) ? BEAST_FLAGS_HIDDEN : BEAST_FLAGS_SHOWN;
    if (count == 0 || count == BEAST_COUNT_MAX)
        disable_sprite_alpha((ObjectHeader *)sprite, (uintptr_t)sprite);
    sprite->Flags = flags;

    set_sprite_priority_sprite_setPriority_8002E14(BEAST_SPRITE_PRIORITY, (ObjectHeader *)sprite);

    /* restart the animation only if it changed */
    u32 anim = sprite->Param1;
    if (anim != sprite->Param2) {
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, anim);
        /* the value recorded below is the palette offset the loader returns */
        anim = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite).palette_offset;
    }
    sprite->Param2 = anim;

    SpriteUpdateResult update = sprite_update_frame((ObjectHeader *)sprite);

    return (BeastOutSpriteSetup){ flags, update };
}

/* sprite_setupBeastOutSprite_80A786C(r5 = sprite object)
 * r4 is left holding the object flags, r2 as the sprite update leaves it. */
Next sprite_setupBeastOutSprite_80A786C(void) {
    BeastOutSpriteSetup setup = setup_beast_out_sprite(G(OverworldMapObject, R5));
    R2 = setup.update.r2;
    R4 = setup.flags;
    RETURN_TO_CALLER();
}

/* ── battleObject_freeMapObjectHandler_80A78AE ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free the overworld map object tied to a battle object. */
UnscalableResult free_map_object_handler(OverworldMapObject *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
}

/* battleObject_freeMapObjectHandler_80A78AE: 080A78AE-080A78B8 THUMB inputs: r5 lr */
Next battleObject_freeMapObjectHandler_80A78AE(void) {
    UnscalableResult res = free_map_object_handler(G(OverworldMapObject, R5));
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battle_aiDispatchByAIDataBLeftAbility_80A78B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6; } call_battle_getAIDataPtr_8142068_result;
/* register form: generated wrapper: battle_getAIDataPtr_8142068 has no typed C interface yet */
static inline call_battle_getAIDataPtr_8142068_result call_battle_getAIDataPtr_8142068(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getAIDataPtr_8142068);
    return (call_battle_getAIDataPtr_8142068_result){ R6 };
}

/* Calls the handler at code address `handler` (Thumb, bit 0 set) with r0 = handler, r1 = index. */
/* register form: the target is a data-driven code address, so no wrapper can cover it */
static void call_dispatch_handler(u32 handler, u32 index) {
    GUEST_CALL_ADDR(handler);
}

/* Looks up this AI data's entry in a handler table and runs it.
 * The table index is the raw byte at obj+8, used as a byte offset (as the original does). */
static void dispatch_ai_data_left_ability(OverworldMapObject *obj) {
    /* Fetch this object's AI data pointer (result left in r6; the adapter restores r6). */
    call_battle_getAIDataPtr_8142068(obj->Param1);

    /* Pick the handler for this object's dispatch index and call it. */
    u32 index = obj->CurState;
    u32 handler = off_80A78D0[index / sizeof(*off_80A78D0)];
    call_dispatch_handler(handler, index);
}

/* battle_aiDispatchByAIDataBLeftAbility_80A78B8: 080A78B8-080A78E0 THUMB
 * Inputs: r5 (object), r10, lr. Outputs: r4-r7 restored to entry values, as the original's pop does. */
Next battle_aiDispatchByAIDataBLeftAbility_80A78B8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    dispatch_ai_data_left_ability(G(OverworldMapObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpInit ── */
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void beastsp_stepper(u32 obj, u32 src);

enum {
    BEAST_SP_SPRITE_PRIORITY = 2,         /* OAM priority given to the beast sprite */
    BEAST_SP_STATE_RUNNING = 4,           /* initial CurState of the beast object */
    BEAST_SP_SPRITE_LOAD_FLAGS = 0x80,    /* sprite load flags for the beast sprite */
    BEAST_SP_SPRITE_CATEGORY = 0x1C,      /* sprite category of the beast sprite */
    BEAST_SP_SPRITE_INDEX = 0x49          /* index of the beast sprite in its category */
};

/* Set up a Beast SP sprite object: load its sprite and the animation matching the
 * owner's type, set it to draw without a shadow, then run the first Beast SP step. */
void beast_sp_init(BattleObject *object, BattleObject *owner) {
    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);

    load_object_sprite_sprite_load(BEAST_SP_SPRITE_LOAD_FLAGS, BEAST_SP_SPRITE_CATEGORY,
                                   BEAST_SP_SPRITE_INDEX, (ObjectHeader *)object);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, owner->Type);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    set_sprite_priority_sprite_setPriority_8002E14(BEAST_SP_SPRITE_PRIORITY, (ObjectHeader *)object);

    /* Both HP halves are cleared together. */
    object->HP = 0;
    object->MaxHP = 0;
    object->CurState = BEAST_SP_STATE_RUNNING;

    beastsp_stepper((uintptr_t)object, (uintptr_t)owner);
}

/* battle_beastSpInit(r5 = object, r6 = owner); r2, r10 and r11 are left by the stepper */
Next battle_beastSpInit(void) {
    u32 object = R5;
    beast_sp_init(G(BattleObject, object), G(BattleObject, R6));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpStepper_80A7912 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_battle_getAIDataForEnemyIndex_8142050_result;
/* register form: generated wrapper: battle_getAIDataForEnemyIndex_8142050 has no typed C interface yet */
static inline call_battle_getAIDataForEnemyIndex_8142050_result call_battle_getAIDataForEnemyIndex_8142050(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getAIDataForEnemyIndex_8142050);
    return (call_battle_getAIDataForEnemyIndex_8142050_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r6, r10; } call_battle_checkBeastSpTrigger_80A7BC0_result;
/* register form: generated wrapper: battle_checkBeastSpTrigger_80A7BC0 has no typed C interface yet */
static inline call_battle_checkBeastSpTrigger_80A7BC0_result call_battle_checkBeastSpTrigger_80A7BC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkBeastSpTrigger_80A7BC0);
    return (call_battle_checkBeastSpTrigger_80A7BC0_result){ R5, R6, R10 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_battle_beastSpStepper_80A7912;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_beastSpStepper_80A7912 call_sprite_update_battle_beastSpStepper_80A7912(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_beastSpStepper_80A7912){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_beastSpStepper_80A7912
 * Copies the saved state block (src+8..+0x10) into the object (obj+0xC..+0x14),
 * runs the step routine for each AI script byte until one returns with Z set,
 * copies the state back to the block, then updates the sprite.
 * obj = r5 (battle object, enemy index at +4), src = r6 (state block). */

/* Guest r4-r7 as a set. The original pushes them on entry and pops them on exit. */
typedef struct {
    u32 r4, r5, r6, r7;
} BeastSpRegs;

/* register form: reads the guest r4-r7 as the caller left them; the original's push
 * saves them, and C cannot name the guest registers except through this helper */
static BeastSpRegs beastsp_read_regs(void) {
    BeastSpRegs regs = { R4, R5, R6, R7 };
    return regs;
}

/* register form: writes the guest r4-r7 back; the original's pop restores them */
static void beastsp_write_regs(BeastSpRegs regs) {
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
}

/* register form: the step routine takes and returns its state in r4-r7, so the
 * state passes through the guest registers. Returns true when Z is clear (loop again). */
static bool beastsp_run_step(u32 handler, u32 op, u32 *state_r4, u32 *obj, u32 *src, u32 *cursor) {
    R0 = handler;
    R1 = op;
    R4 = *state_r4;
    R5 = *obj;
    R6 = *src;
    R7 = *cursor;
    GUEST_CALL_ADDR(handler);
    bool z = ZERO_FLAG();
    *state_r4 = R4;
    *obj = R5;
    *src = R6;
    *cursor = R7;
    return !z;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void beastsp_stepper(u32 obj, u32 src) {
    u32 kept_r5 = R5, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R5 = obj;
    R6 = src;
    BeastSpRegs entry = beastsp_read_regs();
    u32 state_r4 = 0;
    u32 cursor = 0;
    bool again;

    /* Copy the three state words from the block into the object. */
    ST32(obj + 0xC, LD32(src + 8));
    ST32(obj + 0x10, LD32(src + 0xC));
    ST32(obj + 0x14, LD32(src + 0x10));

    do {
        /* Fetch the AI data for this object's enemy index. */
        call_battle_getAIDataForEnemyIndex_8142050_result ai =
            call_battle_getAIDataForEnemyIndex_8142050(LD8(obj + 4));
        state_r4 = ai.r4;
        obj = ai.r5;
        src = ai.r6;
        cursor = ai.r7;

        /* The byte at src advances the script cursor; the byte at the cursor
         * selects the step routine from the table. */
        cursor += LD8(src);
        u32 op = LD8(cursor);
        u32 handler = off_80A7950[op / sizeof(*off_80A7950)];
        again = beastsp_run_step(handler, op, &state_r4, &obj, &src, &cursor);
    } while (again);

    /* Check for the Beast Out trigger, then copy the state back to the block. */
    call_battle_checkBeastSpTrigger_80A7BC0_result trigger =
        call_battle_checkBeastSpTrigger_80A7BC0(obj);
    obj = trigger.r5;
    src = trigger.r6;
    ST32(src + 8, LD32(obj + 0xC));
    ST32(src + 0xC, LD32(obj + 0x10));
    ST32(src + 0x10, LD32(obj + 0x14));

    call_sprite_update_battle_beastSpStepper_80A7912(obj);

    /* The original pops r4-r7 back to their entry values. */
    beastsp_write_regs(entry);
    R5 = kept_r5;
    R6 = kept_r6;
}

Next battle_beastSpStepper_80A7912(void) {
    beastsp_stepper(R5, R6);
    RETURN_TO_CALLER();
}

/* ── ow_objectBrightenToWhiteUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_ow_objectBrightenToWhiteUpdate(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

typedef struct { u32 object; } call_FreeOverworldMapObject_result_ow_objectBrightenToWhiteUpdate;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_ow_objectBrightenToWhiteUpdate call_FreeOverworldMapObject_ow_objectBrightenToWhiteUpdate(OverworldMapObject *r5) {
    free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_ow_objectBrightenToWhiteUpdate){ ((u32)(uintptr_t)r5) };
}

typedef struct { u32 value0, value1, value2, value3; bool z, n, c, v; } call_sprite_update_result_ow_objectBrightenToWhiteUpdate;
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline call_sprite_update_result_ow_objectBrightenToWhiteUpdate call_sprite_update_ow_objectBrightenToWhiteUpdate(OverworldMapObject *r5) {
    SpriteUpdateResult result = sprite_update_frame(((ObjectHeader *)r5));
    return (call_sprite_update_result_ow_objectBrightenToWhiteUpdate){ result.r0, result.r1, result.r2, result.r3, (result.r1 == 0), ((s32)result.r1 < 0), ((u32)result.carry_overflow + (u32)result.carry_overflow < (u32)result.carry_overflow), (((~((u32)result.carry_overflow ^ (u32)result.carry_overflow) & ((u32)result.carry_overflow ^ ((u32)result.carry_overflow + (u32)result.carry_overflow))) >> 31) != 0) };
}

enum {
    FADE_TABLE_END_ow_objectBrightenToWhiteUpdate = 0xFF  /* fade step that marks the end of the fade */
};

/* Overworld map-object color fade toward white (called once per frame).
 * The frame counter (advanced by 1 each call) indexes two tables at half rate:
 * the fade step table, whose end marker means the fade is finished and the object is freed,
 * and the level table, which gives the shader brightness. While fading, the step is
 * added to the object's height (high half of Z), and the shader is set to
 * the level in all three color channels. Returns the third value of the sprite update. */
u32 ow_brighten_to_white_step(OverworldMapObject *object) {
    u32 frame_index = object->Timer >> 1;
    u8 fade_step = byte_80A79B0[frame_index];

    if (fade_step != FADE_TABLE_END_ow_objectBrightenToWhiteUpdate) {
        object->Z += fade_step << 16;

        u32 level = byte_80A79C4[frame_index];
        u32 color = level | (level << 5) | (level << 10);
        call_sprite_setColorShader_ow_objectBrightenToWhiteUpdate(color, (ObjectHeader *)object);
    } else {
        /* The timer and sprite updates below still apply to the freed object. */
        call_FreeOverworldMapObject_ow_objectBrightenToWhiteUpdate(object);
    }

    object->Timer++;
    return call_sprite_update_ow_objectBrightenToWhiteUpdate(object).value2;
}

/* ow_objectBrightenToWhiteUpdate(r5 = object) -> r2 */
Next ow_objectBrightenToWhiteUpdate(void) {
    R2 = ow_brighten_to_white_step(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_freeObjectWrapper ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Frees an overworld map object. Returns what FreeOverworldMapObject leaves
 * behind, unchanged. */
UnscalableResult free_overworld_map_object_ow_freeObjectWrapper(ObjectHeader *object) {
    return free_overworld_map_object_FreeOverworldMapObject(object);
}

/* ow_freeObjectWrapper: 080A79D4-080A79DC, bn6f asm29.s:5350 Forwards to FreeOverworldMapObject. */
Next ow_freeObjectWrapper(void) {
    UnscalableResult res = free_overworld_map_object_ow_freeObjectWrapper(G(ObjectHeader, R5));
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── object_startFacingStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_startFacingStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r5; } call_sprite_loadAnimationData_result_object_startFacingStep;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_startFacingStep call_sprite_loadAnimationData_object_startFacingStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_startFacingStep){ R5 };
}

/* register form: generated wrapper: addToByteAtR6_80A7BA2 has no typed C interface yet */
static inline void call_sub_80A7BA2(u32 r0, u32 r6) {
    R0 = r0;
    R6 = r6;
    GUEST_CALL(addToByteAtR6_80A7BA2);
}

/* object_startFacingStep: 0x080A79DC
 * Begin a facing step for a battle object: pick the animation for the new
 * facing direction, compute the scaled step offset from the direction table,
 * seed the object's timer with a BIOS Div, and snapshot the start position. */

#define DIV_FIXED_POINT 0x4000u

/* register form: BIOS Div via svc 6 — dividend in R0, divisor in R1;
 * returns the quotient (R0) and reports the remainder (R1) through *rem */
static u32 bios_div_rem(u32 dividend, u32 divisor, u32 *rem) {
    R0 = dividend;
    R1 = divisor;
    swi_call(6);
    *rem = R1;
    return R0;
}

/* r5 = sprite context, r6 = battle object, r7 = step descriptor. Returns 1. */
static u32 start_facing_step(OverworldMapObject *sprite, Rec_start_facing_step_object *object, Rec_start_facing_step_step *step) {
    /* Face the direction given by the descriptor and load its animation */
    u32 anim = step->unk_01;
    object->unk_02 = anim;

    call_sprite_setAnimation_object_startFacingStep(anim, (u32)(uintptr_t)sprite);
    call_sprite_loadAnimationData_object_startFacingStep((u32)(uintptr_t)sprite);

    /* Step offset for this direction, taken from the signed byte pair at
     * byte_80A7A38[dir*2], shifted into the high half and scaled by the
     * descriptor's step length, then offset by the sprite's position */
    u32 dir = object->unk_02;
    const Rec_byte_80A7A38 *entry = &byte_80A7A38[dir];
    u32 scale = step->unk_03;
    u32 step_dx = (u32)entry->unk_00 << 16;
    u32 step_dy = (u32)entry->unk_01 << 16;
    object->unk_1C = step_dx * scale + (u32)(u32)sprite->X;
    object->unk_20 = step_dy * scale + (u32)(u32)sprite->Y;

    /* BIOS Div(0x4000, flip): the quotient seeds the object's timer and
     * 0x4000 minus the remainder becomes the Z-sort halfword */
    u32 flip = step->unk_02;
    u32 rem;
    u32 quotient = bios_div_rem(DIV_FIXED_POINT, flip, &rem);
    object->unk_24 = quotient;
    object->unk_06 = DIV_FIXED_POINT - rem;

    /* Remember where the step starts */
    object->unk_14 = (u32)sprite->X;
    object->unk_18 = (u32)sprite->Y;

    /* Refresh the object's sprite state (mode 4) */
    call_sub_80A7BA2(4, (u32)(uintptr_t)object);

    return 1;
}

/* object_startFacingStep(r5 = sprite, r6 = object, r7 = step) -> r0 = 1, NZ set */
Next object_startFacingStep(void) {
    R0 = start_facing_step(G(OverworldMapObject, R5), G(Rec_start_facing_step_object, R6), G(Rec_start_facing_step_step, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── camera_sineEasePanStep ── */
u32 battle_input_blocked(void);
u32 add_to_byte(u8 *counter, u32 addend);

/* Pan record, layout as this function uses it. */
typedef struct {
    u8 State;          /* 0x00: advanced by one when the pan finishes */
    u8 pad_01[5];
    u16 TimeLeft;      /* 0x06: counts down to 0 */
    u8 pad_08[0xC];
    s32 StartX;        /* 0x14 */
    s32 StartY;        /* 0x18 */
    s32 TargetX;       /* 0x1C */
    s32 TargetY;       /* 0x20 */
    s32 TimeStep;      /* 0x24: subtracted from TimeLeft each tick */
} CameraPanRecord;

enum {
    SINE_QUARTER_TURN = 0x40  /* sine table index of 90 degrees */
};

/* camera_sineEasePanStep: one tick of a sinusoidal ease-out pan from the start position
 * to the target position. Does nothing while input is blocked or the battle is busy.
 * Returns 1 on the tick where the pan finishes and the position snaps to the target,
 * else 0. */
static u32 step_camera_pan(Rec_step_camera_pan_ent *ent, CameraPanRecord *pan) {
    if (battle_input_blocked())
        return 0;

    s32 remaining = pan->TimeLeft - pan->TimeStep;

    if (remaining <= 0) {
        /* Easing finished: snap to the target and advance the state. */
        ent->unk_0C = pan->TargetX;
        ent->unk_10 = pan->TargetY;
        add_to_byte(&pan->State, 1);
        return 1;
    }

    pan->TimeLeft = remaining;

    /* The ease factor rises along a quarter sine as the time left (8.8 fixed point) runs out. */
    s16 ease = math_sinTable[SINE_QUARTER_TURN - (remaining >> 8)];

    /* Offset from the start = (distance / 256) * ease factor. */
    s32 offset_x = ((pan->TargetX - pan->StartX) >> 8) * ease;
    s32 offset_y = ((pan->TargetY - pan->StartY) >> 8) * ease;

    ent->unk_0C = offset_x + pan->StartX;
    ent->unk_10 = offset_y + pan->StartY;

    return 0;
}

/* camera_sineEasePanStep(r5 = moved object, r6 = pan record) -> nz */
Next camera_sineEasePanStep(void) {
    u32 finished = step_camera_pan(G(Rec_step_camera_pan_ent, R5), G(CameraPanRecord, R6));
    SET_FLAGS_NZ(finished);
    RETURN_TO_CALLER();
}

/* ── battle_beastspDelayCountdown ── */
u32 add_to_byte(u8 *counter, u32 addend);
/* generated wrapper: addToByteAtR6_80A7BA2 calls its typed function add_to_byte directly (C values, no guest registers) */
static inline void call_addToByteAtR6_80A7BA2(u32 addend, u8 *counter) {
    add_to_byte(counter, addend);
}

u32 battle_input_blocked(void);

/* Beast-SP delay countdown (battle_beastspDelayCountdown, 0x080A7AA4). */
enum {
    COUNTDOWN_IDLE = 0,
    COUNTDOWN_RUNNING = 1,
    EXPIRED_STEP_ADVANCE = 2   /* added to the step byte when the countdown expires */
};

/* Beast-SP countdown state, layout as this function uses it. */
typedef struct {
    u8 Step;       /* 0x00: advanced when the countdown expires */
    u8 pad_01[2];
    u8 Phase;      /* 0x03: idle or running */
    u16 Timer;     /* 0x04: frames left in the countdown */
} BeastspCountdownState;

/* Ticks the countdown unless input is blocked.
 * Returns 1 only on the call where the countdown runs out, else 0. */
static u32 beastsp_delay_countdown(BeastspCountdownState *countdown, Rec_beastsp_delay_countdown_params *params) {
    if (battle_input_blocked() != 0)   /* input blocked: do nothing */
        return 0;

    /* Idle: start a new countdown using the delay from the parameter block. */
    if (countdown->Phase == COUNTDOWN_IDLE) {
        countdown->Timer = params->unk_01;
        countdown->Phase = COUNTDOWN_RUNNING;
    }

    /* Tick the timer. It expires when it was already 0 before this tick. */
    s32 timer = countdown->Timer - 1;
    countdown->Timer = timer;
    if (timer >= 0)
        return 0;

    /* Countdown finished: go idle and advance the step. */
    countdown->Phase = COUNTDOWN_IDLE;
    call_addToByteAtR6_80A7BA2(EXPIRED_STEP_ADVANCE, &countdown->Step);
    return 1;
}

/* Thin adapter: the flags come from the expired result (Z set when 0, clear
 * when 1), as the original's MOVS does. */
Next battle_beastspDelayCountdown(void) {
    u32 expired = beastsp_delay_countdown(G(BeastspCountdownState, R6),
                                          G(Rec_beastsp_delay_countdown_params, R7));
    SET_FLAGS_NZ(expired);
    RETURN_TO_CALLER();
}

/* ── battle_beastSpStep_clearByteAndFinish_80A7AD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_byte_at(u32 address, u32 value);
/* generated wrapper: storeByteAt_r6_80A7B9E calls its typed function store_byte_at directly (C values, no guest registers) */
static inline void call_storeByteAt_r6_80A7B9E_battle_beastSpStep_clearByteAndFinish_80A7AD4(u32 value, u32 address) {
    store_byte_at(address, value);
}

/* Clear the step's state byte, then return 1 to report the sp-step as finished. */
static u32 beast_sp_step_clear_byte_and_finish(u32 state_byte_address) {
    call_storeByteAt_r6_80A7B9E_battle_beastSpStep_clearByteAndFinish_80A7AD4(0, state_byte_address);
    return 1;
}

/* battle_beastSpStep_clearByteAndFinish_80A7AD4: 080A7AD4-080A7AE0 THUMB, bn6f asm29.s:5504
 * inputs: r6 lr; outputs: nz r0 r4 r5 r6 r7 lr; preserved: r4 r5 r6 r7 */
Next battle_beastSpStep_clearByteAndFinish_80A7AD4(void) {
    R0 = beast_sp_step_clear_byte_and_finish(R6);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_aiScript_storeOperandOffset_80A7AE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_u32_unaligned(u8 *addr);
/* generated wrapper: readU32Unaligned calls its typed function read_u32_unaligned directly (C values, no guest registers) */
static inline u32 call_readU32Unaligned(u8 *addr) {
    return read_u32_unaligned(addr);
}

u32 battle_ai_data_for_enemy_index(u32 enemy_index);

void store_byte_at(u32 address, u32 value);
/* generated wrapper: storeByteAt_r6_80A7B9E calls its typed function store_byte_at directly (C values, no guest registers) */
static inline void call_storeByteAt_r6_80A7B9E(u32 value, u32 address) {
    store_byte_at(address, value);
}

/* Script command: read the 32-bit operand that follows the command byte, take
 * its offset from the AI data base of the enemy, and store that offset as a
 * byte at the given AI offset slot. Always returns 1. */
static u32 store_enemy_ai_operand_offset(BattleObject *object, Rec_store_enemy_ai_operand_offset_script *script,
                                         u32 offset_slot_addr) {
    u32 operand = call_readU32Unaligned(&script->unk_01);
    u32 ai_base = battle_ai_data_for_enemy_index(object->Param1);

    call_storeByteAt_r6_80A7B9E(operand - ai_base, offset_slot_addr);
    return 1;
}

/* battle_aiScript_storeOperandOffset_80A7AE0(r5 = object, r6 = AI offset slot, r7 = script pointer); r4, r6 and r7 are preserved */
Next battle_aiScript_storeOperandOffset_80A7AE0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R0 = store_enemy_ai_operand_offset(G(BattleObject, R5), G(Rec_store_enemy_ai_operand_offset_script, R7), R6);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_enemySprite_setupFromRecord_80A7AFA ── */
u32 read_signed_halfword(u8 *addr);
u32 get_shifted_enemy_table_byte(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 add_to_byte(u8 *counter, u32 addend);

/* Enemy sprite record in a script, layout as this function uses it. The halfwords are unaligned. */
typedef struct {
    u8 unk_00;
    u8 X[2];
    u8 Y[2];
    u8 Animation[2];
} EnemySpriteRecord;

/* State of the script that sets up the sprite, layout as this function uses it. */
typedef struct {
    u8 ScriptOffset;
    u8 pad_01[1];
    u8 Animation;
} EnemySpriteScriptState;

enum {
    ENEMY_SPRITE_RECORD_SIZE = 7,
};

/* Places the enemy sprite from the record (the height comes from the enemy table),
 * remembers and loads the record's animation, then moves the script past the record. */
static void setup_enemy_sprite(OverworldMapObject *sprite, EnemySpriteScriptState *state, EnemySpriteRecord *record) {
    u32 animation;

    sprite->X = read_signed_halfword(record->X) << 16;
    sprite->Y = read_signed_halfword(record->Y) << 16;
    sprite->Z = get_shifted_enemy_table_byte();

    animation = read_signed_halfword(record->Animation);
    state->Animation = animation;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
    add_to_byte(&state->ScriptOffset, ENEMY_SPRITE_RECORD_SIZE);
}

/* battle_enemySprite_setupFromRecord_80A7AFA(r5 = sprite, r6 = script state, r7 = source record) -> r5 r6, nz set from r0 = 1 */
Next battle_enemySprite_setupFromRecord_80A7AFA(void) {
    u32 sprite = R5;
    u32 state = R6;
    setup_enemy_sprite(G(OverworldMapObject, sprite), G(EnemySpriteScriptState, state), G(EnemySpriteRecord, R7));
    R5 = sprite;
    R6 = state;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── battle_checkEnemyInAttackRangeAndTrigger_80A7B32 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_step_camera_pan_ent *r5; u8 *r6; Rec_beastsp_delay_countdown_params *r7; bool z, n; } call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_checkEnemyInAttackRangeAndTrigger_80A7B32;
/* register form: generated wrapper: battle_isInputAllowedOrBattleBusy_80A7C58 has no typed C interface yet */
static inline call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_checkEnemyInAttackRangeAndTrigger_80A7B32 call_battle_isInputAllowedOrBattleBusy_80A7C58_battle_checkEnemyInAttackRangeAndTrigger_80A7B32(void) {
    GUEST_CALL(battle_isInputAllowedOrBattleBusy_80A7C58);
    return (call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_checkEnemyInAttackRangeAndTrigger_80A7B32){ G(Rec_step_camera_pan_ent, R5), G(u8, R6), G(Rec_beastsp_delay_countdown_params, R7), ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 add_to_byte(u8 *counter, u32 addend);
/* generated wrapper: addToByteAtR6_80A7BA2 calls its typed function add_to_byte directly (C values, no guest registers) */
static inline void call_addToByteAtR6_80A7BA2_battle_checkEnemyInAttackRangeAndTrigger_80A7B32(u32 addend, u8 *counter) {
    add_to_byte(counter, addend);
}

/* Result of the range check: 'found' is the value for r0, and r5/r6 are the caller's
 * values, which the original restores from the stack on every path. */
typedef struct {
    u32 found;
    u32 r5;
    u32 r6;
} EnemyRangeCheck;

/* True when an enemy is within range of the player, using
 * distance^2 < 2 * range^2, where range is the attack's byte at +1.
 * Triggers the attack-counter update and returns found = 1 in that case.
 * 'toolkit' is r10 on entry. */
static EnemyRangeCheck battle_checkEnemyInRange(u32 entry_r5, u32 entry_r6) {
    EnemyRangeCheck out = { 0, entry_r5, entry_r6 };
    call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_checkEnemyInAttackRangeAndTrigger_80A7B32 gate =
        call_battle_isInputAllowedOrBattleBusy_80A7C58_battle_checkEnemyInAttackRangeAndTrigger_80A7B32();

    /* Input not allowed or battle busy: nothing to check. The original's second
     * bne after the loads can never be taken, since the flags are unchanged. */
    if (!gate.z)
        return out;

    Rec_step_camera_pan_ent *enemy = gate.r5;
    Rec_beastsp_delay_countdown_params *attack = gate.r7;
    u8 *trigger = gate.r6;
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    /* Per-axis offsets in 16.16 fixed point, taken as whole pixels. */
    u32 dx = (s32)(enemy->unk_0C - player->X) >> 16;
    u32 dy = (s32)(enemy->unk_10 - player->Y) >> 16;
    u32 dist_sq = dx * dx + dy * dy;

    u32 range = attack->unk_01;
    u32 threshold = 2 * range * range;

    if ((s32)dist_sq >= (s32)threshold)
        return out;

    call_addToByteAtR6_80A7BA2_battle_checkEnemyInAttackRangeAndTrigger_80A7B32(2, trigger);
    out.found = 1;
    return out;
}

/* battle_checkEnemyInAttackRangeAndTrigger_80A7B32(r5 r6 r10) -> r0, r5, r6 (r5/r6 unchanged), nz */
Next battle_checkEnemyInAttackRangeAndTrigger_80A7B32(void) {
    EnemyRangeCheck result = battle_checkEnemyInRange(R5, R6);
    R0 = result.found;
    R5 = result.r5;
    R6 = result.r6;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── readU32Unaligned ── */
/* Number of bytes in the unaligned u32 and the bit width of one byte. */
enum {
    UNALIGNED_U32_BYTES = 4,
    BITS_PER_BYTE = 8,
};

/* Read a little-endian u32 from a byte address that may be unaligned.
 * Bytes are loaded in order from the lowest address upward, and byte i
 * goes into bits 8*i..8*i+7 of the result. */
u32 read_u32_unaligned(u8 *addr) {
    u32 value = 0;
    for (u32 i = 0; i < UNALIGNED_U32_BYTES; i++) {
        value |= addr[i] << (i * BITS_PER_BYTE);
    }
    return value;
}

/* readU32Unaligned(r0 = address) -> r1 */
Next readU32Unaligned(void) {
    R1 = read_u32_unaligned(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── getSignedHalfword ── */
/* Read a little-endian signed 16-bit value at addr, sign-extended to 32 bits.
 * addr holds the low byte and the byte after it holds the high byte. */
u32 read_signed_halfword(u8 *addr) {
    u16 low_byte = addr[0];
    u16 high_byte = addr[1];
    u16 halfword = low_byte | (high_byte << 8);
    return (s16)halfword;
}

/* getSignedHalfword(address) -> sign-extended halfword in the result register;
 * the address register is left unchanged. */
Next getSignedHalfword(void) {
    R1 = read_signed_halfword(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── storeByteAt_r6_80A7B9E ── */
/* Store one byte into memory at [r6]: a simple setter for an object field. */
void store_byte_at(u32 address, u32 value) {
    ST8(address, value);
}

/* storeByteAt_r6_80A7B9E(r0 = value, r6 = destination address) -> returns to caller */
Next storeByteAt_r6_80A7B9E(void) {
    store_byte_at(R6, R0);
    RETURN_TO_CALLER();
}

/* ── addToByteAtR6_80A7BA2 ── */
/* Returns the full sum, which the original leaves in the result register. */
u32 add_to_byte(u8 *counter, u32 addend) {
    u32 sum = *counter + addend;
    *counter = sum;
    return sum;
}

Next addToByteAtR6_80A7BA2(void) {
    u32 sum = add_to_byte(G(u8, R6), R0);
    RETURN_TO_CALLER();
}

/* ── setBitsInByteAtR6Plus1_80A7BAA ── */
/* Record holding a flag byte; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Flags;
} SetBitsInR6Byte1Record;

/* Set the given bits in the record's flag byte. */
static void set_record_flag_bits(SetBitsInR6Byte1Record *record, u32 bits) {
    record->Flags |= bits;
}

/* setBitsInByteAtR6Plus1_80A7BAA(r0 = bits, r6 = record) -> nothing */
Next setBitsInByteAtR6Plus1_80A7BAA(void) {
    set_record_flag_bits(G(SetBitsInR6Byte1Record, R6), R0);
    RETURN_TO_CALLER();
}

/* ── clearBitsInByte1OfR6_80A7BB2 ── */
/* Clear the bits set in mask from the byte at object+1 (the original leaves r0 and r6 unchanged). */
static void clear_byte1_bits(Rec_clear_byte1_bits_object *object, u32 mask) {
    u8 flags = object->unk_01;
    object->unk_01 = flags & ~mask;
}

/* clearBitsInByte1OfR6_80A7BB2(r0 = bit mask, r6 = object) -> nothing */
Next clearBitsInByte1OfR6_80A7BB2(void) {
    clear_byte1_bits(G(Rec_clear_byte1_bits_object, R6), R0);
    RETURN_TO_CALLER();
}

/* ── testByteAtR6Plus1_80A7BBA ── */
/* Reads the byte at [base + 1]. The caller's r0 mask is tested against it, but
 * callers do not use the resulting flags, so only the byte itself is returned. */
static u32 read_status_byte(Rec_read_status_byte_base *base) {
    return base->unk_01;
}

/* testByteAtR6Plus1_80A7BBA(r0 = mask, r6 = base) -> r1 = byte at [r6 + 1]; flags clobbered */
Next testByteAtR6Plus1_80A7BBA(void) {
    R1 = read_status_byte(G(Rec_read_status_byte_base, R6));
    RETURN_TO_CALLER();
}

/* ── battle_checkBeastSpTrigger_80A7BC0 ── */
u32 battle_input_blocked(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FlagSumResult sum_flag_counts_and_store(u32 last_flag_address);

u32 map_group_id_base(u32 local_index);
/* generated wrapper: beast_getMapGroupIdBase calls its typed function map_group_id_base directly (C values, no guest registers) */
static inline u32 call_beast_getMapGroupIdBase(u32 local_index) {
    return map_group_id_base(local_index);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_battle_checkBeastSpTrigger_80A7BC0(u32 flag) {
    story_flag_set(flag);
}

AIDataVersionFields read_ai_data_version_fields(void);
/* generated wrapper: battle_getAIDataVersionFields_81418E4 calls its typed function read_ai_data_version_fields directly (C values, no guest registers) */
static inline u32 call_battle_getAIDataVersionFields_81418E4(void) {
    return read_ai_data_version_fields().field14;
}

u32 find_enemy_index_for_map_group(void);
/* generated wrapper: battle_getEnemyIndexFromMapGroup_8142080 calls its typed function find_enemy_index_for_map_group directly (C values, no guest registers) */
static inline u32 call_battle_getEnemyIndexFromMapGroup_8142080(void) {
    return find_enemy_index_for_map_group();
}

u32 count_set_event_flags(u32 table_index);
/* generated wrapper: getSetFlagCount calls its typed function count_set_event_flags directly (C values, no guest registers) */
static inline u32 call_getSetFlagCount(u32 table_index) {
    return count_set_event_flags(table_index);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

enum {
    TRIGGER_STATE_FIRED = 8
};

/* Beast-area special trigger check.
 *
 * Does nothing unless input is allowed and the battle is idle, the player is at
 * the trigger's height and the player is inside the trigger's bounding box.
 * Then it sets the trigger's event flag for this map group, marks the trigger
 * as fired and plays a sound. If the number of set flags matches the AI-data
 * version field, it also sets the cutscene event flag and starts the Beast
 * cutscene. */
static void check_beast_sp_trigger(Rec_step_camera_pan_ent *trigger)
{
    if (battle_input_blocked() != 0)
        return;

    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    /* the player must be at the trigger's height */
    if (trigger->unk_14 != player->Z)
        return;

    /* Player position relative to the trigger, shifted by the box origin,
     * must lie within the box size. */
    s32 rel_x = (player->X + dword_80A7C44)
              - trigger->unk_0C;
    s32 rel_y = (s32)(player->Y + dword_80A7C48)
              - (s32)trigger->unk_10;
    if (rel_x < 0)
        return;
    if (rel_y < 0)
        return;
    if (rel_x > (s32)dword_80A7C4C)
        return;
    if (rel_y > (s32)dword_80A7C50)
        return;

    /* set the event flag of this trigger in the current map group */
    u32 event_flag = call_beast_getMapGroupIdBase(trigger->unk_04);
    call_SetEventFlag_battle_checkBeastSpTrigger_80A7BC0(event_flag);

    trigger->unk_08 = TRIGGER_STATE_FIRED;

    /* activation sound; the sound parameter is the X offset inside the box */
    play_sound_effect(SOUND_UNK_73, rel_x);

    /* the number of set flags must match the AI-data version field */
    sum_flag_counts_and_store(rel_y);
    u32 required_flag_count = call_battle_getAIDataVersionFields_81418E4();
    u32 enemy_index = call_battle_getEnemyIndexFromMapGroup_8142080();
    if (call_getSetFlagCount(enemy_index) != required_flag_count)
        return;

    call_SetEventFlagFromImmediate(EVENT_1731 >> 8, EVENT_1731 & 0xFF);

    /* launch the Beast-area cutscene, with the enemy index as its parameter */
    u32 cutscene_param = call_battle_getEnemyIndexFromMapGroup_8142080();
    call_StartCutscene(A_beastSpTriggerCutscene_8089DD8, cutscene_param);
}

/* battle_checkBeastSpTrigger_80A7BC0(r5 = trigger, r10 = toolkit, lr)
 * → r5 r6 r10 preserved */
Next battle_checkBeastSpTrigger_80A7BC0(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    check_beast_sp_trigger(G(Rec_step_camera_pan_ent, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_isInputAllowedOrBattleBusy_80A7C58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_isInputAllowedOrBattleBusy_80A7C58(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462_battle_isInputAllowedOrBattleBusy_80A7C58(void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_isInputAllowedOrBattleBusy_80A7C58(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u8 read_elevator_hover_flag(void);
/* generated wrapper: owMapObject_isHoveringElevator_0809E3A2 calls its typed function read_elevator_hover_flag directly (C values, no guest registers) */
static inline bool call_owMapObject_isHoveringElevator_0809E3A2(void) {
    u8 result = read_elevator_hover_flag();
    return ((u32)result) == 0;
}

enum {
    CHATBOX_INPUT_LOCK_FLAG = 0x80 /* chatbox event flag that locks out input */
};

/* Is battle input blocked?
 * Returns 1 as soon as any check says the game is busy, else 0. */
u32 battle_input_blocked(void) {
    /* The chatbox input lock flag is up. */
    if (!call_chatbox_mask_eFlags2009F38_battle_isInputAllowedOrBattleBusy_80A7C58(CHATBOX_INPUT_LOCK_FLAG))
        return 1;
    /* A cutscene script is running. */
    if (!call_IsCutsceneScriptNonNull())
        return 1;
    /* The player is busy or a cutscene is active. */
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462_battle_isInputAllowedOrBattleBusy_80A7C58())
        return 1;
    /* The screen fade check reports equality. */
    if (call_IsScreenFadeActive_battle_isInputAllowedOrBattleBusy_80A7C58())
        return 1;
    /* Blocked when the elevator check reports zero, i.e. not hovering according to its summary. */
    if (call_owMapObject_isHoveringElevator_0809E3A2())
        return 1;
    return 0;
}

/* battle_isInputAllowedOrBattleBusy_80A7C58: no register inputs beyond lr.
 * Outputs N/Z from the result, as the original's final tst does. */
Next battle_isInputAllowedOrBattleBusy_80A7C58(void) {
    u32 busy = battle_input_blocked();
    SET_FLAGS_NZ(busy);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurAction_80A7C84 ── */
/* Entry registers the dispatcher must hand back unchanged: the original
 * restores r4-r7 and lr from its push/pop around the handler call. */
typedef struct {
    u32 r4, r5, r6, r7, lr;
} ActionRegs;

/* Jump to a battle-object action handler through its code address.
 * Handlers may change any register, so the caller restores what it needs. */
static void call_action_handler(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Look up the current action handler for this object and run it.
 * The action index is an unscaled byte at object offset 8, as in the original. */
static ActionRegs dispatch_cur_action(u32 r4, OverworldMapObject *r5, u32 r6, u32 r7, u32 lr) {
    u32 action = r5->CurState;
    u32 handler = off_80A7C98[action / sizeof(*off_80A7C98)];
    ActionRegs saved = { r4, (uintptr_t)r5, r6, r7, lr };
    call_action_handler(handler);
    return saved;
}

/* battleObject_dispatchCurAction_80A7C84: 080A7C84-080A7CA4 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r2 r4 r5 r6 r10 r11
 *   clobbers (unused by callers): nz c v r0 r1 r3 r8 r9 r12 lr
 *   preserved: r4 r5 r6 r7 */
Next battleObject_dispatchCurAction_80A7C84(void) {
    ActionRegs saved = dispatch_cur_action(R4, G(OverworldMapObject, R5), R6, R7, LR);
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    LR = saved.lr;
    RETURN_TO_CALLER();
}

/* ── spawnBeastSpEncounterObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_spawnBeastSpEncounterObject(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_spawnBeastSpEncounterObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_spawnBeastSpEncounterObject(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_spawnBeastSpEncounterObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_spawnBeastSpEncounterObject;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_spawnBeastSpEncounterObject call_sprite_setPriority_8002E14_spawnBeastSpEncounterObject(u32 r0, ObjectHeader *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, r5);
    return (call_sprite_setPriority_8002E14_result_spawnBeastSpEncounterObject){ result.attributes, result.priorityMask };
}

typedef struct { bool v; } call_sprite_setPalette_result_spawnBeastSpEncounterObject;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_spawnBeastSpEncounterObject call_sprite_setPalette_spawnBeastSpEncounterObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_spawnBeastSpEncounterObject){ OVERFLOW_FLAG() };
}

MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
/* generated wrapper: SpawnOverworldMapObject calls its typed function spawn_overworld_map_object directly (C values, no guest registers) */
static inline void call_SpawnOverworldMapObject(u32 index, u32 x, u32 y, u32 z, u32 objectId) {
    spawn_overworld_map_object(index, x, y, z, objectId, false);
}

typedef struct { u32 r2; } call_owMapObject_updateBeastSpEncounter_80A7CEA_result;
SpriteUpdateResult update_beast_sp_encounter(OverworldMapObject *object);
/* generated wrapper: owMapObject_updateBeastSpEncounter_80A7CEA calls its typed function update_beast_sp_encounter directly (C values, no guest registers) */
static inline call_owMapObject_updateBeastSpEncounter_80A7CEA_result call_owMapObject_updateBeastSpEncounter_80A7CEA(ObjectHeader *r5) {
    SpriteUpdateResult result = update_beast_sp_encounter(((OverworldMapObject *)r5));
    return (call_owMapObject_updateBeastSpEncounter_80A7CEA_result){ result.r2 };
}

/* spawnBeastSpEncounterObject: 080A7CA4-080A7CEA
 * Sets up the Beast SP encounter map object at obj: tags it, loads and configures
 * its sprite, places it on the overworld, then runs its encounter update.
 * saved_r4 is the caller's r4, which the original restores after the placement call.
 * Returns the r2 value from that update. */
u32 spawn_beast_sp_encounter_object(ObjectHeader *obj, u32 saved_r4) {
    ST8((u32)(uintptr_t)obj, 3);                                    /* object type 3 */

    call_sprite_load_spawnBeastSpEncounterObject(0x80, 0x1C, 0x4B, obj);        /* load sprite graphics */
    call_sprite_setAnimation_spawnBeastSpEncounterObject(0, obj);
    call_sprite_loadAnimationData_spawnBeastSpEncounterObject((u32)(uintptr_t)obj);
    call_sprite_noShadow_spawnBeastSpEncounterObject(obj);
    call_sprite_setPriority_8002E14_spawnBeastSpEncounterObject(2, obj);
    call_sprite_setPalette_spawnBeastSpEncounterObject(1, (u32)(uintptr_t)obj);

    /* Place the object at the position stored in its record (+0xC, +0x10, +0x14). */
    call_SpawnOverworldMapObject(0, LD32((u32)(uintptr_t)obj + 0xC), LD32((u32)(uintptr_t)obj + 0x10),
                                 LD32((u32)(uintptr_t)obj + 0x14), 0x7A);
    /* register form: the placement call's 5th argument (0x7A) stays in r4 after the
     * wrapper returns; the original pops the saved value back, so restore it here. */
    R4 = saved_r4;

    ST8((u32)(uintptr_t)obj + 8, 4);                                /* encounter state 4 */
    return call_owMapObject_updateBeastSpEncounter_80A7CEA(obj).r2;
}

/* spawnBeastSpEncounterObject(r5 = object, r4 = preserved) -> r2 */
Next spawnBeastSpEncounterObject(void) {
    R2 = spawn_beast_sp_encounter_object(G(ObjectHeader, R5), R4);
    RETURN_TO_CALLER();
}

/* ── owMapObject_updateBeastSpEncounter_80A7CEA ── */
OverworldMapObject *check_bounds_and_start_beast_sp_encounter(OverworldMapObject *mapObject);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Beast SP encounter tick for an overworld map object.
 * First checks the trigger box and starts the encounter if the conditions hold,
 * then runs the standard sprite update on the object that check hands back. */
SpriteUpdateResult update_beast_sp_encounter(OverworldMapObject *object) {
    OverworldMapObject *checked_object = check_bounds_and_start_beast_sp_encounter(object);
    return sprite_update_frame((ObjectHeader *)checked_object);
}

/* owMapObject_updateBeastSpEncounter_80A7CEA: object in; the palette record address of the sprite update comes out */
Next owMapObject_updateBeastSpEncounter_80A7CEA(void) {
    R2 = update_beast_sp_encounter(G(OverworldMapObject, R5)).r2;
    RETURN_TO_CALLER();
}

/* ── ow_releaseMapObjectCallback ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release an overworld map object and pass on what the release reports. */
UnscalableResult release_map_object_ow_releaseMapObjectCallback(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

/* ow_releaseMapObjectCallback(r5 = map object). */
Next ow_releaseMapObjectCallback(void) {
    UnscalableResult res = release_map_object_ow_releaseMapObjectCallback(G(OverworldMapObject, R5));
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE ── */
enum {
    CHATBOX_ENCOUNTER_BLOCK_MASK = 0x80,
    /* the two bytes of event flag 0x1731 */
    BEAST_SP_ENCOUNTER_EVENT_HIGH = 0x17,
    BEAST_SP_ENCOUNTER_EVENT_LOW = 0x31
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

u32 get_shifted_enemy_table_byte(void);
/* generated wrapper: battle_getShiftedEnemyTableByte_81420B0 calls its typed function get_shifted_enemy_table_byte directly (C values, no guest registers) */
static inline u32 call_battle_getShiftedEnemyTableByte_81420B0_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(void) {
    return get_shifted_enemy_table_byte();
}

OverworldMapObject *check_bounds_and_start_beast_sp_encounter(OverworldMapObject *mapObject) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;

    /* Check the inclusive encounter area centered on the map object. */
    u32 halfWidth = dword_80A7D78;
    u32 halfHeight = dword_80A7D7C;
    u32 playerX = player->X + halfWidth;
    u32 playerY = player->Y + halfHeight;
    u32 objectX = mapObject->X;
    u32 objectY = mapObject->Y;

    if ((s32)playerX < (s32)objectX || (s32)playerY < (s32)objectY)
        return mapObject;

    u32 width = dword_80A7D80;
    u32 height = dword_80A7D84;
    if ((s32)(playerX - objectX) > (s32)width ||
        (s32)(playerY - objectY) > (s32)height)
        return mapObject;

    /* Wait until the player is free to start the encounter. */
    if (!call_chatbox_mask_eFlags2009F38_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(CHATBOX_ENCOUNTER_BLOCK_MASK) ||
        !call_IsCutsceneScriptNonNull_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE() ||
        !call_owPlayer_isBusyOrCutsceneActive_809E462_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE() ||
        call_IsScreenFadeActive())
        return mapObject;

    call_SetEventFlagFromImmediate_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(BEAST_SP_ENCOUNTER_EVENT_HIGH,
                                                                                           BEAST_SP_ENCOUNTER_EVENT_LOW);

    /* Select the encounter cutscene based on the player's elevation. */
    u32 playerZ = player->Z;
    if (mapObject->Z == playerZ) {
        call_StartCutscene_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(A_owBeastSpEncounterCutscene_8089E44, (uintptr_t)mapObject);
    } else if (call_battle_getShiftedEnemyTableByte_81420B0_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE() == playerZ) {
        call_StartCutscene_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(A_owBeastSpEncounterCutsceneTwo_8089FD8, (uintptr_t)mapObject);
    }

    return mapObject;
}

Next owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(void) {
    R5 = (u32)(uintptr_t)check_bounds_and_start_beast_sp_encounter(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runAIDispatchWithCurState_80A7D90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 battleObject;
    BattleObject *actor;
} call_battleObject_getByIndex_81428C2_result;

/* register form: generated wrapper: battleObject_getByIndex_81428C2 has no typed C interface yet */
static inline call_battleObject_getByIndex_81428C2_result call_battleObject_getByIndex_81428C2(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_81428C2);
    return (call_battleObject_getByIndex_81428C2_result){ R0, G(BattleObject, R5) };
}

/* Call the AI handler at code address `handler`. The handler takes the state index
 * in r1, the battle object in r7 and the object reference in r5, which C cannot
 * pass as parameters.
 * Register form: r1, r5 and r7 are set directly before the guest call. */
static void call_ai_handler_battleObject_runAIDispatchWithCurState_80A7D90(u32 handler, u32 index, u32 battleObj, u32 objRef) {
    R1 = index;
    R5 = objRef;
    R7 = battleObj;
    GUEST_CALL_ADDR(handler);
}

/* Run the AI handler selected by the actor's current state. */
static void battleObject_runAIDispatch(BattleObject *actor, const u8 *handlerTable) {
    call_battleObject_getByIndex_81428C2_result found =
        call_battleObject_getByIndex_81428C2(actor->Param1);

    BattleObject *currentActor = (BattleObject *)(uintptr_t)found.actor;
    u32 stateOffset = currentActor->CurState;

    /* The state is a byte offset into the handler table. */
    u32 handler = *(const u32 *)&handlerTable[stateOffset];

    call_ai_handler_battleObject_runAIDispatchWithCurState_80A7D90(
        handler, stateOffset, found.battleObject, (uintptr_t)found.actor);
}

/* Preserve the caller's saved registers across the AI handler. */
Next battleObject_runAIDispatchWithCurState_80A7D90(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    battleObject_runAIDispatch(G(BattleObject, R5), G(u8, A_off_80A7DAC));
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSP_init_80A7DB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_beastSP_init_80A7DB8;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_beastSP_init_80A7DB8 call_sprite_load_battleObject_beastSP_init_80A7DB8(u32 r0, u32 r1, u32 r2, OverworldMapObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_beastSP_init_80A7DB8){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastSP_init_80A7DB8(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_beastSP_init_80A7DB8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_beastSP_init_80A7DB8 call_sprite_loadAnimationData_battleObject_beastSP_init_80A7DB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_beastSP_init_80A7DB8){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_beastSP_init_80A7DB8(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

OverworldMapObject *apply_form_palette(OverworldMapObject *sprite, Rec_apply_form_palette_work *work);
/* generated wrapper: sprite_applyFormPalette_80A8020 calls its typed function apply_form_palette directly (C values, no guest registers) */
static inline void call_sprite_applyFormPalette_80A8020_battleObject_beastSP_init_80A7DB8(OverworldMapObject *sprite, Rec_apply_form_palette_work *work) {
    apply_form_palette(sprite, work);
}

typedef struct { u32 r0, r1, r4, r5, r6, r7; } call_GetSoulWeaponCursorCameraCoords_result_battleObject_beastSP_init_80A7DB8;
/* register form: generated wrapper: GetSoulWeaponCursorCameraCoords has no typed C interface yet */
static inline call_GetSoulWeaponCursorCameraCoords_result_battleObject_beastSP_init_80A7DB8 call_GetSoulWeaponCursorCameraCoords_battleObject_beastSP_init_80A7DB8(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetSoulWeaponCursorCameraCoords);
    return (call_GetSoulWeaponCursorCameraCoords_result_battleObject_beastSP_init_80A7DB8){ R0, R1, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result_battleObject_beastSP_init_80A7DB8;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_battleObject_beastSP_init_80A7DB8 call_checkZCoordModifiers_8031612_battleObject_beastSP_init_80A7DB8(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_battleObject_beastSP_init_80A7DB8){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_battleObject_beastSP_init_80A7DB8;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_battleObject_beastSP_init_80A7DB8 call_applyLayerEffectToOWObject_8035694_battleObject_beastSP_init_80A7DB8(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_battleObject_beastSP_init_80A7DB8){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_sprite_setPriority_8002E14_result_battleObject_beastSP_init_80A7DB8;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_beastSP_init_80A7DB8 call_sprite_setPriority_8002E14_battleObject_beastSP_init_80A7DB8(u32 r0, OverworldMapObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_beastSP_init_80A7DB8){ R2, R3 };
}

typedef struct { u32 r2, r10, r11; } call_battleObject_beastSP_battlerUpdate_80A7E14_result;
/* register form: generated wrapper: battleObject_beastSP_battlerUpdate_80A7E14 has no typed C interface yet */
static inline call_battleObject_beastSP_battlerUpdate_80A7E14_result call_battleObject_beastSP_battlerUpdate_80A7E14(OverworldMapObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(battleObject_beastSP_battlerUpdate_80A7E14);
    return (call_battleObject_beastSP_battlerUpdate_80A7E14_result){ R2, R10, R11 };
}

void init_beast_sp(OverworldMapObject *object, Rec_apply_form_palette_work *battler) {
    u32 position = (uintptr_t)object + 0x0C;

    /* Load the beast sprite with the battler's animation and form palette. */
    object->Flags = 3;
    call_sprite_load_battleObject_beastSP_init_80A7DB8(0x80, 0x1C, 0x4E, object);
    call_sprite_setAnimation_battleObject_beastSP_init_80A7DB8(battler->unk_03, (uintptr_t)object);
    call_sprite_loadAnimationData_battleObject_beastSP_init_80A7DB8((uintptr_t)object);
    call_sprite_noShadow_battleObject_beastSP_init_80A7DB8((uintptr_t)object);
    call_sprite_applyFormPalette_80A8020_battleObject_beastSP_init_80A7DB8(object, battler);

    /* Place the sprite at the cursor and adjust its height and draw priority. */
    call_GetSoulWeaponCursorCameraCoords_result_battleObject_beastSP_init_80A7DB8 coords =
        call_GetSoulWeaponCursorCameraCoords_battleObject_beastSP_init_80A7DB8(battler->unk_04);
    object->X = coords.r0;
    object->Y = coords.r1;
    object->Z = 250u << 16;

    u32 height = call_checkZCoordModifiers_8031612_battleObject_beastSP_init_80A7DB8(position).r0;
    object->Z = height << 16;

    u32 priority = call_applyLayerEffectToOWObject_8035694_battleObject_beastSP_init_80A7DB8(position).r0;
    call_sprite_setPriority_8002E14_battleObject_beastSP_init_80A7DB8(priority, object);

    /* Enter the active state and run the first update immediately. */
    object->CurState = 4;
    call_battleObject_beastSP_battlerUpdate_80A7E14(object, (u32)(uintptr_t)battler);
}

Next battleObject_beastSP_init_80A7DB8(void) {
    init_beast_sp(G(OverworldMapObject, R5), G(Rec_apply_form_palette_work, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_freeOverworldMapObject_80A7E0C ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free an overworld map object, handing back what the release leaves behind. */
UnscalableResult free_overworld_map_object(ObjectHeader *object) {
    return free_overworld_map_object_FreeOverworldMapObject(object);
}

Next battleObject_freeOverworldMapObject_80A7E0C(void) {
    UnscalableResult res = free_overworld_map_object(G(ObjectHeader, R5));
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSP_battlerUpdate_80A7E14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_battleObject_beastSP_battlerUpdate_80A7E14;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_beastSP_battlerUpdate_80A7E14 call_sprite_update_battleObject_beastSP_battlerUpdate_80A7E14(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_beastSP_battlerUpdate_80A7E14){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

static void call_beast_sp_phase(u32 handler, u32 phaseOffset, u32 battler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = phaseOffset;
    R5 = battler;
    R7 = state;
    GUEST_CALL_ADDR(handler);
}

void update_beast_sp_battler(OverworldMapObject *battler, Rec_apply_form_palette_work *state) {
    /* The action phase is a byte offset into the handler table. */
    u32 phaseOffset = state->unk_06;
    u32 handler = off_80A7E2C[phaseOffset / sizeof(*off_80A7E2C)];

    call_beast_sp_phase(handler, phaseOffset, (u32)(uintptr_t)battler, (uintptr_t)state);
    call_sprite_update_battleObject_beastSP_battlerUpdate_80A7E14(battler);
}

Next battleObject_beastSP_battlerUpdate_80A7E14(void) {
    update_beast_sp_battler(G(OverworldMapObject, R5), G(Rec_apply_form_palette_work, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_clearActionPhaseUnk09_80A7E44 ── */
/* Byte offset of the unk09 field inside a battle object (unnamed in the disassembly). */
#define BATTLE_OBJECT_ACTION_PHASE_UNK09 9

/* Clears the unk09 byte of the battle object at objAddr. */
static void battleObject_clearActionPhaseUnk09(OverworldMapObject *objAddr) {
    objAddr->CurAction = 0;
}

/* battleObject_clearActionPhaseUnk09_80A7E44(r5 = battle object) -> r5 unchanged */
Next battleObject_clearActionPhaseUnk09_80A7E44(void) {
    battleObject_clearActionPhaseUnk09(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchAIActionByAction_80A7E4C ── */
/* battle_dispatchAIActionByAction_80A7E4C
 *
 * Dispatches to one of three AI-action handlers (ow_animWaitStep,
 * object_waitThenSetAnim, battle_aiEntry_updateStateFromLevel_80A7EBE) chosen by a byte-offset into a
 * jump table at A_off_80A7E60.  The byte at [r5+9] holds the table
 * byte-offset directly (0, 4, or 8), not an index.
 *
 * The handler runs with the live guest register file and leaves its
 * results in r8-r12 / r10.  r4-r7 are saved and restored around the
 * call (the original's push {r4-r7,lr} / pop {r4-r7,pc}), so only
 * r5 survives as both an unchanged output and a preserved register.
 */

struct AIActionOut {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
};

/* register form: the three handlers are reachable only through a jump-table
 * address (no typed wrapper exists), they read/write the live register file,
 * and their results land in r8-r12 which GUEST_CALL_ADDR cannot return.
 * r4 and r6 are saved across the call because the original's push/pop
 * protects them but a guest-register call does not. */
static struct AIActionOut ai_dispatch_by_kind(OverworldMapObject *object, u32 arg7, u32 arg10) {
    u32 table_off = LD8((u32)(uintptr_t)object + 9);               /* byte offset (0/4/8) */
    u32 handler   = LD32(A_off_80A7E60 + table_off); /* thumb code address  */

    u32 save_r4 = R4;
    u32 save_r6 = R6;

    /* Set up the registers the handler expects to find live */
    R5  = (u32)(uintptr_t)object;
    R7  = arg7;
    R10 = arg10;

    GUEST_CALL_ADDR(handler);

    /* Restore preserved registers (original's pop {r4-r7}) */
    R4 = save_r4;
    R5 = (u32)(uintptr_t)object;
    R6 = save_r6;
    R7 = arg7;

    struct AIActionOut out;
    out.r5  = (u32)(uintptr_t)object;           /* restored to the entry value */
    out.r8  = R8;
    out.r9  = R9;
    out.r10 = R10;
    out.r11 = R11;
    out.r12 = R12;
    return out;
}

/* battle_dispatchAIActionByAction_80A7E4C(r5 = object, r7, r10) -> r5, r8-r12 */
Next battle_dispatchAIActionByAction_80A7E4C(void) {
    struct AIActionOut out = ai_dispatch_by_kind(G(OverworldMapObject, R5), R7, R10);
    R5  = out.r5;
    R8  = out.r8;
    R9  = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── ow_animWaitStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

u32 ow_anim_variant_to_anim_id(u32 variant);

OverworldMapObject *apply_form_palette(OverworldMapObject *sprite, Rec_apply_form_palette_work *work);

enum {
    WAIT_ANIM_OFFSET = 4,   /* added to the stored facing to get its wait animation */
    WAIT_TIMER_FRAMES = 30  /* about half a second */
};

/* ow_animWaitStep: 080A7E6C-080A7EA4 THUMB, bn6f asm29.s:5932
 *
 * Plays the wait animation for the current facing, counts the wait
 * counter down by one step (or clears it when the facing matches),
 * and re-applies the form palette while frames remain.
 */
static void ow_animWaitStep_run(OverworldMapObject *sprite, Rec_apply_form_palette_work *state) {
    /* Start the wait animation for the stored facing. */
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, state->unk_03 + WAIT_ANIM_OFFSET);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);

    /* Hold the sprite's wait timer. */
    sprite->Timer = WAIT_TIMER_FRAMES;

    /* Look up the animation for the player's facing. */
    u32 facing_anim = ow_anim_variant_to_anim_id(call_GetOWPlayerFacingDirection());

    /* If it matches the stored facing, use the whole counter as the
     * step, so the counter drops to zero. */
    s32 step = 1;
    if (facing_anim == state->unk_03)
        step = state->unk_02;

    /* Count the wait counter down; only the low byte is stored. */
    s32 wait_left = state->unk_02 - step;
    state->unk_02 = wait_left;

    /* While frames remain, re-apply the form palette. */
    if (wait_left > 0)
        sprite = apply_form_palette(sprite, state);

    sprite->CurAction = CUR_ACTION_WAIT_ANIM;
}

/* ow_animWaitStep (080A7E6C): no register outputs, no flags.
 * The caller's r6 is preserved across the call. */
Next ow_animWaitStep(void) {
    u32 caller_r6 = R6;
    ow_animWaitStep_run(G(OverworldMapObject, R5), G(Rec_apply_form_palette_work, R7));
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── object_waitThenSetAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_waitThenSetAnim(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_loadAnimationData_object_waitThenSetAnim(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return object;
}

enum {
    ACTION_AFTER_ANIM_SWITCH = 8   /* action the object takes once the new animation is loaded */
};

/* Count the wait timer down one frame. While it stays positive, do nothing.
 * When it runs out, start the animation named in anim_source and set the
 * object's action. */
static void wait_then_set_anim(OverworldMapObject *obj, Rec_wait_then_set_anim_anim_source *anim_source) {
    u32 old_timer = obj->Timer;
    obj->Timer = old_timer - 1u;

    /* Still waiting while the decremented timer is above zero, compared as
     * signed without wraparound: the old value was greater than 1. */
    if ((s32)old_timer > 1)
        return;

    u8 anim_id = anim_source->unk_03;
    call_sprite_setAnimation_object_waitThenSetAnim(anim_id, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_object_waitThenSetAnim((ObjectHeader *)obj);
    obj->CurAction = ACTION_AFTER_ANIM_SWITCH;
}

/* object_waitThenSetAnim: inputs r5 (object), r7 (animation source); no outputs. */
Next object_waitThenSetAnim(void) {
    wait_then_set_anim(G(OverworldMapObject, R5), G(Rec_wait_then_set_anim_anim_source, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiEntry_updateStateFromLevel_80A7EBE ── */
enum {
    STATE_LEVEL_POSITIVE = 0,
    STATE_LEVEL_ZERO = 8
};

/* Select the next controller state from the level byte, then reset the
 * owner's current action so the new state starts at its first action. */
static void update_entry_state(BattleObject *owner, AIState *entry) {
    u8 level = entry->SubState;

    if (level != 0) {
        entry->StepCounter = STATE_LEVEL_POSITIVE;
    } else {
        entry->StepCounter = STATE_LEVEL_ZERO;
    }
    owner->CurAction = 0;
}

Next battle_aiEntry_updateStateFromLevel_80A7EBE(void) {
    update_entry_state(G(BattleObject, R5), G(AIState, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_aiBeastOutStage_80A7EDA ── */
/* register form: The stage handler is an indirect guest call that may
 * clobber the object's saved registers. */
static void call_beast_out_handler_battleObject_aiBeastOutStage_80A7EDA(u32 handler, u32 stage) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;

    R0 = handler;
    R1 = stage;
    GUEST_CALL_ADDR(handler);

    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
}

static void update_beast_out_stage(OverworldMapObject *object) {
    /* The stage is a byte offset into the animation handler table. */
    u32 stage = object->CurAction;
    u32 handler = off_80A7EEC[stage / sizeof(*off_80A7EEC)];
    call_beast_out_handler_battleObject_aiBeastOutStage_80A7EDA(handler, stage);
}

Next battleObject_aiBeastOutStage_80A7EDA(void) {
    update_beast_out_stage(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_playAnimAndState ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SFX_OBJECT_ANIM = 0x17D,          /* sound effect played when an object starts this animation */
    OBJECT_ANIM_ID_BASE = 0xC,        /* animation id = owner's list index + this base */
    OBJECT_ACTION_ANIM_START = 4      /* action: object animation start */
};

/* Start the object's animation, load its frames, play its sound effect, and set its action
 * to the animation start. The animation id is the owner's list index plus OBJECT_ANIM_ID_BASE. */
void object_play_anim_and_state(BattleObject *object, ObjectHeader *anim_owner) {
    u32 anim_index = anim_owner->ListIndex + OBJECT_ANIM_ID_BASE;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, anim_index);
    AnimLoadResult loaded = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);

    /* the sound parameter is the palette table pointer that the animation load leaves behind */
    play_sound_effect(SFX_OBJECT_ANIM, loaded.sum);

    object->CurAction = OBJECT_ACTION_ANIM_START;
}

/* object_playAnimAndState: r5 = object, r7 = animation owner; r10 is left unchanged */
Next object_playAnimAndState(void) {
    object_play_anim_and_state(G(BattleObject, R5), G(ObjectHeader, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_setPalette8IfFrameFlagSet_80A7F14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_sub_80A7F14(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

enum {
    FRAME_FLAG_USE_PALETTE_8 = 0x80,
    /* CurAction holds a palette value here, not a delay or movement flag. */
    SPRITE_PALETTE_8 = 8
};

/* Apply palette 8 when requested by the current animation frame. */
void mark_sprite_palette_flag(OverworldMapObject *sprite) {
    u32 frame_flags = call_sprite_getFrameParameters_sub_80A7F14((ObjectHeader *)sprite);

    if (frame_flags & FRAME_FLAG_USE_PALETTE_8)
        sprite->CurAction = SPRITE_PALETTE_8;
}

/* sprite_setPalette8IfFrameFlagSet_80A7F14(r5 = sprite object) -> nothing */
Next sprite_setPalette8IfFrameFlagSet_80A7F14(void) {
    mark_sprite_palette_flag(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_objectFinishEventAndFree ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 soulWeapons_formDataOffset(u32 base);
/* generated wrapper: soulWeapons_getFormDataOffset calls its typed function soulWeapons_formDataOffset directly (C values, no guest registers) */
static inline u32 call_soulWeapons_getFormDataOffset(u32 base) {
    return soulWeapons_formDataOffset(base);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_ow_objectFinishEventAndFree(u32 flag) {
    story_flag_set(flag);
}

void decrement_scenario_effect_counter(void);

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_objectFinishEventAndFree;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_ow_objectFinishEventAndFree call_FreeOverworldMapObject_ow_objectFinishEventAndFree(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_ow_objectFinishEventAndFree){ result.value, result.mask_or_addr, result.pass_or_after, result.offset_or_mask, ((u32)result.flags_a + (u32)result.flags_b == 0), ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0), ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a), (((~((u32)result.flags_a ^ (u32)result.flags_b) & ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >> 31) != 0) };
}

/* Event flag base for per-object "finished" flags: flag = base + object type. */
#define OBJECT_EVENT_FLAG_BASE 0x1650

/* Clears the slot's state, sets the event flags for this object's type, counts
 * down the scenario effect counter, and frees the overworld map object. */
void finish_object_event_and_free(OverworldMapObject *object, Rec_finish_object_event_and_free_slot *slot) {
    slot->unk_04 = 0;
    slot->unk_06 = 0;

    u32 form_flag = call_soulWeapons_getFormDataOffset(object->Param1);
    call_SetEventFlag_ow_objectFinishEventAndFree(form_flag);

    decrement_scenario_effect_counter();
    call_SetEventFlag_ow_objectFinishEventAndFree(OBJECT_EVENT_FLAG_BASE + object->Param1);
    call_FreeOverworldMapObject_ow_objectFinishEventAndFree(object);
}

/* ow_objectFinishEventAndFree(r5 = object, r7 = slot) */
Next ow_objectFinishEventAndFree(void) {
    finish_object_event_and_free(G(OverworldMapObject, R5), G(Rec_finish_object_event_and_free_slot, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpDispatchSubState_80A7F58 ── */
void beginBeastSpTargetAnim(OverworldMapObject *obj_addr, Rec_beginBeastSpTargetAnim_src *src);
CountdownResult_battleObject_beastSpCountdownThenAdvance_80A7FAC countdown_then_advance(OverworldMapObject *obj_addr);
RepeatResult count_animation_repeats(OverworldMapObject *object_addr, Rec_count_animation_repeats_state *state);

/* Beast-SP sub-states, as byte offsets into the original's handler table. */
enum {
    STEP_BEGIN_TARGET_ANIM = 0,
    STEP_COUNTDOWN_THEN_ADVANCE = 4,
    STEP_COUNT_ANIMATION_REPEATS = 8
};

/* Runs the Beast-SP handler for the object's current sub-state. */
static void dispatch_beast_sp_sub_state(OverworldMapObject *obj,
                                        Rec_beginBeastSpTargetAnim_src *target_src,
                                        Rec_count_animation_repeats_state *repeat_state) {
    switch (obj->CurAction) {
    case STEP_BEGIN_TARGET_ANIM:
        beginBeastSpTargetAnim(obj, target_src);
        break;
    case STEP_COUNTDOWN_THEN_ADVANCE:
        countdown_then_advance(obj);
        break;
    case STEP_COUNT_ANIMATION_REPEATS:
        count_animation_repeats(obj, repeat_state);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* battleObject_beastSpDispatchSubState_80A7F58(r5 = Beast-SP object, r7 = data its handlers use) */
Next battleObject_beastSpDispatchSubState_80A7F58(void) {
    dispatch_beast_sp_sub_state(G(OverworldMapObject, R5),
                                G(Rec_beginBeastSpTargetAnim_src, R7),
                                G(Rec_count_animation_repeats_state, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpBeginTargetAnim_80A7F78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void append_scenario_effect_entry(u32 index);
/* generated wrapper: scenarioEffect_appendByteTableValue_8142204 calls its typed function append_scenario_effect_entry directly (C values, no guest registers) */
static inline void call_sub_8142204(u32 index) {
    append_scenario_effect_entry(index);
}

u32 get_player_coords_and_process(void);
/* generated wrapper: ow_getPlayerTileMapIndex_8142990 calls its typed function get_player_coords_and_process directly (C values, no guest registers) */
static inline u32 call_ow_getPlayerTileMapIndex_8142990(void) {
    return get_player_coords_and_process();
}

u32 cursor_map_tile_index(u32 cursorXFixed, u32 cursorYFixed);
/* generated wrapper: ow_getCursorMapTileIndex calls its typed function cursor_map_tile_index directly (C values, no guest registers) */
static inline u32 call_ow_getCursorMapTileIndex(u32 cursorXFixed, u32 cursorYFixed) {
    return cursor_map_tile_index(cursorXFixed, cursorYFixed);
}

u32 soul_weapon_cursor_dir8(u32 cursor_entry, u32 target_entry);
/* generated wrapper: getSoulWeaponCursorDir8 calls its typed function soul_weapon_cursor_dir8 directly (C values, no guest registers) */
static inline u32 call_getSoulWeaponCursorDir8(u32 cursor_entry, u32 target_entry) {
    return soul_weapon_cursor_dir8(cursor_entry, target_entry);
}

u32 ow_anim_variant_to_anim_id(u32 variant);
/* generated wrapper: ow_animVariantToAnimId calls its typed function ow_anim_variant_to_anim_id directly (C values, no guest registers) */
static inline u32 call_ow_animVariantToAnimId_battleObject_beastSpBeginTargetAnim_80A7F78(u32 variant) {
    return ow_anim_variant_to_anim_id(variant);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastSpBeginTargetAnim_80A7F78(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_beastSpBeginTargetAnim_80A7F78(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
}

/* Begin the Beast-SP target animation: face the object according to the direction of its cursor
 * relative to the player's tile, then start a half-second wait. */
void beginBeastSpTargetAnim(OverworldMapObject *obj, Rec_beginBeastSpTargetAnim_src *src) {
    /* Append the source object's table value to the scenario effect list. */
    call_sub_8142204(src->unk_02);

    /* Locate the player and the object's cursor on the overworld map tile grid. */
    u32 playerTile = call_ow_getPlayerTileMapIndex_8142990();
    u32 cursorTile = call_ow_getCursorMapTileIndex(obj->X,
                                                   obj->Y);

    /* Direction from the cursor toward the player, then the matching animation. */
    u32 dir = call_getSoulWeaponCursorDir8(cursorTile, playerTile);
    u32 animId = call_ow_animVariantToAnimId_battleObject_beastSpBeginTargetAnim_80A7F78(dir);

    /* Store the animation id, play it, and load its frame data. */
    obj->Param4 = animId;
    call_sprite_setAnimation_battleObject_beastSpBeginTargetAnim_80A7F78(animId, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battleObject_beastSpBeginTargetAnim_80A7F78((uintptr_t)obj);

    /* Wait while the animation plays before the object advances. */
    obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
}

/* battleObject_beastSpBeginTargetAnim_80A7F78: r5 = battle object, r7 = source object. */
Next battleObject_beastSpBeginTargetAnim_80A7F78(void) {
    beginBeastSpTargetAnim(G(OverworldMapObject, R5), G(Rec_beginBeastSpTargetAnim_src, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpCountdownThenAdvance_80A7FAC ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* battleObject_beastSpCountdownThenAdvance_80A7FAC: 080A7FAC-080A7FD4 THUMB.
 * Counts down the object's timer. While the count stays positive, do nothing.
 * When it runs out, play the beast's special-attack animation and sound,
 * reset the timer and advance the object's action. */

enum {
    BEAST_SPECIAL_ANIM_OFFSET = 8,      /* added to the base animation index */
    BEAST_COUNTDOWN_RESET     = 4,      /* frames until the next step */
    BEAST_NEXT_ACTION         = 8,
    SFX_BEAST_SPECIAL         = 0x12A
};

/* Operand pairs whose comparison yields a given carry/overflow combination. */
#define CMP_LHS_CARRY_AND_OVERFLOW 0x80000000u  /* compared with 1 */
#define CMP_LHS_CARRY_ONLY         8u           /* compared with 0 */
#define CMP_RHS_NEITHER            0x80000001u  /* compared against 0 */

static void pick_flag_pair(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry) {
        if (overflow) {
            *lhs = CMP_LHS_CARRY_AND_OVERFLOW; *rhs = 1;
        } else {
            *lhs = CMP_LHS_CARRY_ONLY; *rhs = 0;
        }
    } else {
        *lhs = 0; *rhs = CMP_RHS_NEITHER;
    }
}

CountdownResult_battleObject_beastSpCountdownThenAdvance_80A7FAC countdown_then_advance(OverworldMapObject *obj_addr) {
    CountdownResult_battleObject_beastSpCountdownThenAdvance_80A7FAC res;
    u32 before = obj_addr->Timer;
    obj_addr->Timer = before - 1;

    /* Signed test of the count before the decrement, so the most negative value counts as expired. */
    if ((s32)before > 1) {
        res.flagLhs = before;
        res.flagRhs = 1;
        return res;
    }

    /* Countdown finished: play the special animation and sound, then advance. */
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj_addr, obj_addr->Param4 + BEAST_SPECIAL_ANIM_OFFSET);
    u32 sound_param = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj_addr).sum;
    SoundQueueFlags sound = play_sound_effect(SFX_BEAST_SPECIAL, sound_param);

    obj_addr->Timer = BEAST_COUNTDOWN_RESET;
    obj_addr->CurAction = BEAST_NEXT_ACTION;

    /* Carry and overflow of the addition that queuing the sound ends with. */
    u32 sum = sound.lhs + sound.rhs;
    bool carry = sum < sound.lhs;
    bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
    pick_flag_pair(carry, overflow, &res.flagLhs, &res.flagRhs);
    return res;
}

/* Adapter. The object pointer must be the entry value on exit. */
Next battleObject_beastSpCountdownThenAdvance_80A7FAC(void) {
    OverworldMapObject *obj = G(OverworldMapObject, R5);
    CountdownResult_battleObject_beastSpCountdownThenAdvance_80A7FAC res = countdown_then_advance(obj);
    R5 = (u32)(uintptr_t)obj;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpCountdownSfxThenSetAnim_80A7FD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct { u32 attr_flags; u32 anim_index; bool c; bool v; } call_sprite_getFrameParameters_result_sub_80A7FD4;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_sub_80A7FD4 call_sprite_getFrameParameters_sub_80A7FD4(u32 object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(G(ObjectHeader, object));
    return (call_sprite_getFrameParameters_result_sub_80A7FD4){ result.attr_flags, result.anim_index, true, false };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80A7FD4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A7FD4(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
typedef struct { u32 palette_row; bool c; bool v; } call_sprite_loadAnimationData_result_sub_80A7FD4;
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline call_sprite_loadAnimationData_result_sub_80A7FD4 call_sprite_loadAnimationData_sub_80A7FD4(u32 object) {
    AnimLoadResult result = load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
    return (call_sprite_loadAnimationData_result_sub_80A7FD4){ result.palette_row, (u32)result.flag_a + (u32)result.flag_b < (u32)result.flag_a, ((~((u32)result.flag_a ^ (u32)result.flag_b) & ((u32)result.flag_a ^ ((u32)result.flag_a + (u32)result.flag_b))) >> 31) != 0 };
}

#define FRAME_END_FLAG        0x80          /* bit in the frame parameters: animation frame is the last one */
#define SFX_REPEAT            (0x2B + 0xFF) /* sound played each time the animation ends */
#define STATE_STEP_DONE       0x10          /* next step of the caller's state */

/* addends used to reproduce the flags of an addition */
#define SIGN_BIT_ONLY         0x80000000u   /* most negative word: added to itself gives zero with overflow */
#define ALL_BITS_SET          0xFFFFFFFFu   /* minus one as a word */


/* Operands whose addition gives Z set, N clear and the given carry/overflow.
 * (Z with V but no carry cannot come from an addition; the callees' address
 * arithmetic does not overflow.) */
static RepeatResult zero_result(u32 value, u32 detail, bool carry, bool overflow) {
    RepeatResult result = { value, detail, 0, 0 };
    if (carry) {
        result.flag_a = overflow ? SIGN_BIT_ONLY : 1;
        result.flag_b = overflow ? SIGN_BIT_ONLY : ALL_BITS_SET;
    }
    return result;
}

/* Each time the object's animation ends, play a sound and use up one repeat.
 * Once the repeats run out, restart the animation and advance the state. */
RepeatResult count_animation_repeats(OverworldMapObject *object_addr, Rec_count_animation_repeats_state *state) {
    OverworldMapObject *object = object_addr;
    call_sprite_getFrameParameters_result_sub_80A7FD4 frame = call_sprite_getFrameParameters_sub_80A7FD4((uintptr_t)object_addr);
    if ((frame.attr_flags & FRAME_END_FLAG) == 0)
        return zero_result(frame.attr_flags, FRAME_END_FLAG, frame.c, frame.v);

    call_PlaySoundEffect_sub_80A7FD4(SFX_REPEAT, frame.anim_index);

    u32 repeats = object->Timer;
    object->Timer = repeats - 1;
    if ((s32)repeats >= 1) {
        /* Adding -1 sets the same flags as subtracting 1. */
        RepeatResult waiting = { repeats - 1, FRAME_END_FLAG, repeats, ALL_BITS_SET };
        return waiting;
    }

    call_sprite_setAnimation_sub_80A7FD4(object->Param4, ((ObjectHeader *)object_addr));
    call_sprite_loadAnimationData_result_sub_80A7FD4 loaded = call_sprite_loadAnimationData_sub_80A7FD4((uintptr_t)object_addr);
    state->unk_06 = STATE_STEP_DONE;
    object->CurAction = 0;
    return zero_result(0, loaded.palette_row, loaded.c, loaded.v);
}

Next battleObject_beastSpCountdownSfxThenSetAnim_80A7FD4(void) {
    RepeatResult result = count_animation_repeats(G(OverworldMapObject, R5), G(Rec_count_animation_repeats_state, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_noop_80A8006 ── */
/* battleObject_noop_80A8006: a bare register save/restore that returns straight to the caller.
 * The original pushes r4-r7 and lr, then pops r4-r7 and pc. The saved values are
 * restored unchanged, so the net effect is a plain return: nothing is computed
 * and r4-r7 come back exactly as they went in. */
static void return_preserving_registers(void) {
    /* Nothing to do: the callee-saved registers already hold their caller's values. */
}

/* battleObject_noop_80A8006(lr = return address) -> r4-r7 preserved, return to lr */
Next battleObject_noop_80A8006(void) {
    return_preserving_registers();
    RETURN_TO_CALLER();
}

/* ── sprite_restartAnimation ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_restartAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
typedef struct { u32 object; bool c; bool v; } call_sprite_loadAnimationData_result_sprite_restartAnimation;
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline call_sprite_loadAnimationData_result_sprite_restartAnimation call_sprite_loadAnimationData_sprite_restartAnimation(ObjectHeader *object) {
    AnimLoadResult result = load_sprite_animation_data_sprite_loadAnimationData(object);
    return (call_sprite_loadAnimationData_result_sprite_restartAnimation){ (u32)(uintptr_t)object, (u32)result.flag_a + (u32)result.flag_b < (u32)result.flag_a, ((~((u32)result.flag_a ^ (u32)result.flag_b) & ((u32)result.flag_a ^ ((u32)result.flag_a + (u32)result.flag_b))) >> 31) != 0 };
}

/* sprite_restartAnimation: restart a sprite's animation. Starts the animation whose id is stored at
 * anim+3, reloads the sprite's animation data, then clears anim+6 and the object's current action
 * byte. Returns the object. */
static u32 restart_animation(ObjectHeader *sprite, Rec_restart_animation_anim *anim) {
    call_sprite_setAnimation_sprite_restartAnimation(anim->unk_03, sprite);
    call_sprite_loadAnimationData_result_sprite_restartAnimation load = call_sprite_loadAnimationData_sprite_restartAnimation(sprite);

    anim->unk_06 = 0;
    ((OverworldMapObject *)sprite)->CurAction = 0;

    return load.object;
}

Next sprite_restartAnimation(void) {
    u32 res = restart_animation(G(ObjectHeader, R5), G(Rec_restart_animation_anim, R7));
    R5 = res;
    RETURN_TO_CALLER();
}

/* ── sprite_applyFormPalette_80A8020 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result call_sprite_setPalette_sub_80A8020(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_applyFormPalette_80A8020 -- apply the sprite palette matching a work struct's current form.
 *
 * r7 points to a struct whose byte at +2 holds a form index.  That index is
 * looked up in the byte table at off_80A8034 to get a palette number, which
 * sprite_setPalette applies to the sprite data described by r5.
 * Both r5 and r7 are outputs but the original leaves them unchanged
 * (it merely saves/restores them around the call).
 */
OverworldMapObject *apply_form_palette(OverworldMapObject *sprite, Rec_apply_form_palette_work *work) {
    u32 formIndex = work->unk_02;                       /* ldrb r0, [r7,#2]   */
    u32 palette   = off_80A8034[formIndex];      /* ldrb r0, [r1,r0]   */
    call_sprite_setPalette_sub_80A8020(palette, (uintptr_t)sprite);             /* bl sprite_setPalette (r0 = palette, r5 = sprite) */
    return sprite;                                       /* r5 passes through unchanged */
}

/* sprite_applyFormPalette_80A8020(r5 = sprite, r7 = work struct) -> r5 r7 unchanged */
Next sprite_applyFormPalette_80A8020(void) {
    R5 = (u32)(uintptr_t)apply_form_palette(G(OverworldMapObject, R5), G(Rec_apply_form_palette_work, R7));
    RETURN_TO_CALLER();
}

/* ── ow_animVariantToAnimId ── */
/* Map an overworld animation variant index to its animation ID
 * using the byte table at byte_80A8044. */
u32 ow_anim_variant_to_anim_id(u32 variant) {
    return byte_80A8044[variant];
}

/* ow_animVariantToAnimId(r0 = variant index) -> r0 = animation ID */
Next ow_animVariantToAnimId(void) {
    R0 = ow_anim_variant_to_anim_id(R0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchCustomJumptableByIndex_80A8208 ── */
/* Custom jumptable dispatch for a battle object (0x080A8208).
 *
 * The object's current state selects an entry from a three-way handler table
 * (setup beast sprite / update sprite / delete); the selected handler is
 * called with the object and the shared work area (unk_2000B40). Whatever the
 * handler leaves in its output registers is this function's output, so those
 * registers must pass straight through. */

/* register form: dispatch through a jumptable address. The callee's results
 * in r2-r5/r8-r12 are our caller's outputs and no typed call form can carry
 * them, so the guest register file itself must carry them across the call. */
static void run_jumptable_handler(u32 handler, u32 index, u32 object) {
    R0 = handler;                       /* the original calls with r0 = target */
    R1 = index;
    R5 = object;
    R6 = A_unk_2000B40;                 /* work area the handlers expect */
    GUEST_CALL_ADDR(handler);
}

static void dispatch_object_handler(BattleObject *obj, u32 object_address) {
    u32 state = obj->CurState;
    u32 handler = off_80A821C[state / sizeof(*off_80A821C)];   /* State handler jumptable */
    run_jumptable_handler(handler, state, object_address);
}

Next battle_dispatchCustomJumptableByIndex_80A8208(void) {
    dispatch_object_handler(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_setupBeastSprite ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

u32 swap_map_event_flags(BattleObject *objPtr);

u32 check_set_priority_by_event_flag(BattleObject *battle_object);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

u32 map_area_data_entry(BattleObject *battle_object);
/* generated wrapper: getMapAreaDataTableEntry_80A82A4 calls its typed function map_area_data_entry directly (C values, no guest registers) */
static inline Rec_setup_beast_sprite_attr *call_sub_80A82A4(BattleObject *battle_object) {
    return G(Rec_setup_beast_sprite_attr, map_area_data_entry(battle_object));
}

battleObject_update_result battleObject_updateSpriteAndMaybeReloadAnim(u32 caller_saved, BattleObject *obj);

enum {
    BEAST_SPRITE_LOAD_FLAGS_battleObject_setupBeastSprite = 0x80,      /* sprite_load: load flags */
    BEAST_SPRITE_CATEGORY_battleObject_setupBeastSprite = 0x1C,        /* sprite_load: sprite category */
    BEAST_SPRITE_INDEX_battleObject_setupBeastSprite = 0x56,           /* sprite_load: sprite within the category */
    BEAST_SPRITE_PRIORITY_battleObject_setupBeastSprite = 2            /* OAM priority of the sprite */
};

/*
 * Set up the sprite of a Beast map object: load its graphics, pick the
 * animation from the map's event flags, place it at the position listed for
 * the current map area and run the first sprite update.
 * Returns the first value the sprite update leaves for the caller.
 */
u32 setup_beast_sprite(OverworldMapObject *object)
{
    ObjectHeader *header = (ObjectHeader *)object;
    BattleObject *shared_object = (BattleObject *)object;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(BEAST_SPRITE_LOAD_FLAGS_battleObject_setupBeastSprite, BEAST_SPRITE_CATEGORY_battleObject_setupBeastSprite, BEAST_SPRITE_INDEX_battleObject_setupBeastSprite, header);
    swap_map_event_flags(shared_object);

    /* The event flag result is both stored and used as the animation index. */
    u32 animation = check_set_priority_by_event_flag(shared_object);
    object->Param2 = animation;
    set_sprite_animation_sprite_setAnimation(header, animation);

    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_priority_sprite_setPriority_8002E14(BEAST_SPRITE_PRIORITY_battleObject_setupBeastSprite, header);

    /* The map area's record holds the position; each half-word becomes the
     * integer part of a 16.16 coordinate. */
    Rec_setup_beast_sprite_attr *position = call_sub_80A82A4(shared_object);
    object->X = position->unk_00 << 16;
    object->Y = position->unk_02 << 16;
    object->Z = position->unk_04 << 16;

    object->CurState = CUR_STATE_UPDATE;

    return battleObject_updateSpriteAndMaybeReloadAnim((uintptr_t)position, shared_object).update_a;
}

/* battleObject_setupBeastSprite(r5 = object, r10 = game state) -> r2 */
Next battleObject_setupBeastSprite(void)
{
    R2 = setup_beast_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteAndMaybeReloadAnim_80A827C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_set_priority_by_event_flag(BattleObject *battle_object);
/* generated wrapper: battleObject_checkSetPriorityByEventFlag_80A82DC calls its typed function check_set_priority_by_event_flag directly (C values, no guest registers) */
static inline u32 call_battleObject_checkSetPriorityByEventFlag_80A82DC_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(BattleObject *battle_object) {
    return check_set_priority_by_event_flag(battle_object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 out_a, out_b, out_c, out_d; bool zero, negative, carry, overflow; } call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C;
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C call_sprite_update_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(BattleObject *r5) {
    SpriteUpdateResult result = sprite_update_frame(((ObjectHeader *)r5));
    return (call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C){ result.r0, result.r1, result.r2, result.r3, (result.r1 == 0), ((s32)result.r1 < 0), ((u32)result.carry_overflow + (u32)result.carry_overflow < (u32)result.carry_overflow), (((~((u32)result.carry_overflow ^ (u32)result.carry_overflow) & ((u32)result.carry_overflow ^ ((u32)result.carry_overflow + (u32)result.carry_overflow))) >> 31) != 0) };
}

/* Update a battle object's sprite. If the event-flag-driven priority differs
 * from the animation ID stored on the object (Param2), switch to that animation,
 * reload the animation data and clear the shadow before ticking the sprite.
 *
 * Returns two of sprite_update's outputs, the caller's saved value and the
 * address of the object whose sprite was ticked (both passed through). */
battleObject_update_result battleObject_updateSpriteAndMaybeReloadAnim(u32 caller_saved, BattleObject *obj) {
    /* Animation dictated by the current event flags. */
    u32 priority = call_battleObject_checkSetPriorityByEventFlag_80A82DC_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(obj);

    if (priority != obj->Param2) {
        /* Priority changed: set new animation, reload its data, clear shadow. */
        call_sprite_setAnimation_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(priority, (ObjectHeader *)obj);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
        call_sprite_noShadow_battleObject_updateSpriteAndMaybeReloadAnim_80A827C((ObjectHeader *)obj);
    }

    /* Always advance the sprite (position, frame, collision, etc.). */
    call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C updated = call_sprite_update_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(obj);

    battleObject_update_result result = { updated.out_c, updated.out_d, caller_saved, (uintptr_t)obj };
    return result;
}

/* battleObject_updateSpriteAndMaybeReloadAnim_80A827C(r5 = battle object,
 *   r4 = saved value, r10 = toolkit ptr) -> r2 r3 r4 r5 */
Next battleObject_updateSpriteAndMaybeReloadAnim_80A827C(void) {
    battleObject_update_result res = battleObject_updateSpriteAndMaybeReloadAnim(R4, G(BattleObject, R5));
    R2 = res.update_a;
    R3 = res.update_b;
    R4 = res.saved;
    R5 = res.sprite_data;
    RETURN_TO_CALLER();
}

/* ── deleteOverworldMapObject ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Remove an object from the overworld map by releasing its slot.
 * What the release leaves behind is handed back to the caller unchanged. */
UnscalableResult free_overworld_map_object_deleteOverworldMapObject(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

Next deleteOverworldMapObject(void) {
    UnscalableResult res = free_overworld_map_object_deleteOverworldMapObject(G(OverworldMapObject, R5));
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── getMapAreaDataTableEntry_80A82A4 ── */
enum {
    OVERWORLD_AREA_INDEX = 3,
    MAP_AREA_RECORD_SIZE = 8
};

/* Return the object's data record for the current map area. */
u32 map_area_data_entry(BattleObject *battle_object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 area_index;

    /* The overworld uses a fixed table entry regardless of map number. */
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD)
        area_index = OVERWORLD_AREA_INDEX;
    else
        area_index = game_state->MapNumber;

    u32 table_base = (uintptr_t)off_80A82CC[area_index];
    u32 record_index = battle_object->Param1;
    return table_base + record_index * MAP_AREA_RECORD_SIZE;
}

/* getMapAreaDataTableEntry_80A82A4(r5 = battle object pointer) -> r0 */
Next getMapAreaDataTableEntry_80A82A4(void) {
    R0 = map_area_data_entry(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_checkSetPriorityByEventFlag_80A82DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_battleObject_checkSetPriorityByEventFlag_80A82DC(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_battleObject_checkSetPriorityByEventFlag_80A82DC;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_battleObject_checkSetPriorityByEventFlag_80A82DC call_sprite_setPriority_8002E14_battleObject_checkSetPriorityByEventFlag_80A82DC(u32 r0, BattleObject *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, (ObjectHeader *)r5);
    return (call_sprite_setPriority_8002E14_result_battleObject_checkSetPriorityByEventFlag_80A82DC){ result.priorityMask };
}

enum {
    SHARED_FLAG_LIST = 3,       /* event flag list used by every map of the special map group */
    RAISED_SPRITE_PRIORITY = 3  /* OAM priority given to the object when its flag is set */
};

/* battleObject_checkSetPriorityByEventFlag_80A82DC: 080A82DC-080A8324 THUMB
 *
 * Picks the event flag for this object from a per-map table. If that flag is
 * set, the object's sprite priority is raised to 3.
 * Returns 1 if the flag was set, else 0.
 *
 * Map group 0x85 always uses table row 3; other groups use the map number as the row.
 */
u32 check_set_priority_by_event_flag(BattleObject *battle_object) {
    GameState *game_state = eToolkit.GameStatePtr;

    u32 list_index;
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD)
        list_index = SHARED_FLAG_LIST;
    else
        list_index = game_state->MapNumber;

    /* Each row is a list of u16 event flags; Param1 selects the entry. */

    const u16 *event_flags = off_80A8314[list_index];
    u32 event_flag = event_flags[battle_object->Param1];

    u32 priority_raised = 0;
    if (!call_TestEventFlag_battleObject_checkSetPriorityByEventFlag_80A82DC(event_flag)) {
        priority_raised = 1;
        call_sprite_setPriority_8002E14_battleObject_checkSetPriorityByEventFlag_80A82DC(RAISED_SPRITE_PRIORITY, battle_object);
    }
    return priority_raised;
}

/* battleObject_checkSetPriorityByEventFlag_80A82DC
 * inputs: r5 (battle object), r10 (toolkit); outputs: r0 (1 if raised, else 0) */
Next battleObject_checkSetPriorityByEventFlag_80A82DC(void) {
    R0 = check_set_priority_by_event_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_swapMapEventFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_ow_swapMapEventFlags(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_ow_swapMapEventFlags(u32 flag) {
    story_flag_set(flag);
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag(u32 flag) {
    story_flag_clear(flag);
}

enum {
    OVERWORLD_GROUP_FLAG_TABLE_INDEX = 3 /* flag-pair list shared by every map of that group */
};

/*
 * Swap one map event flag for its counterpart.
 *
 * The object's first parameter selects a flag pair in the map's lists. The
 * lists are picked by map: MAP_GROUP_OVERWORLD always uses the same entry,
 * anything else uses the map number. If the "current" flag of the pair is set
 * the "target" one is cleared, otherwise the target one is set. When the gate
 * flag EVENT_9D6 is clear, nothing is touched.
 *
 * Returns the object's address unchanged.
 */
u32 swap_map_event_flags(BattleObject *objPtr) {
    /* Gate: do nothing unless EVENT_9D6 is set. */
    if (call_TestEventFlagFromImmediate_ow_swapMapEventFlags(EVENT_9D6 >> 8, EVENT_9D6 & 0xFF))
        return (uintptr_t)objPtr;

    GameState *gameState = eToolkit.GameStatePtr;
    u32 tableIndex;
    if (gameState->MapGroup == MAP_GROUP_OVERWORLD)
        tableIndex = OVERWORLD_GROUP_FLAG_TABLE_INDEX;
    else
        tableIndex = gameState->MapNumber;

    u32 pairIndex = objPtr->Param1;


    u32 currentFlag = off_80A8374[tableIndex][pairIndex];
    u32 targetFlag = off_80A8384[tableIndex][pairIndex];

    /* Toggle: current flag set -> clear the target, clear -> set it. */
    if (call_TestEventFlag(currentFlag))
        call_SetEventFlag_ow_swapMapEventFlags(targetFlag);
    else
        call_ClearEventFlag(targetFlag);

    return (uintptr_t)objPtr;
}

/* ow_swapMapEventFlags(r5 = work object, r10 = toolkit) -> r5 (unchanged) */
Next ow_swapMapEventFlags(void) {
    R5 = swap_map_event_flags(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_runStateHandler ── */
void ow_initBeastEventActor_impl(OverworldMapObject *actor_ptr, u32 spawn_desc, u32 r10);
npc_guard_regs npc_update_guarded_body(u32 r4, OverworldMapObject *r5, Rec_get_dir_scale_mover *r6);
void cleanup_npc_after_cutscene(OverworldMapObject *npc);

/* The actor's state is a byte offset into the handler table. */
enum {
    STATE_INIT_npc_runStateHandler = 0,
    STATE_UPDATE_npc_runStateHandler = 4,
    STATE_CLEANUP = 8
};

/* Runs the handler for the actor's current state. Every handler works with the
 * record at unk_2000B40, whose address is returned for the caller. */
static u32 npc_run_state_handler(OverworldMapObject *actor, u32 carried_value) {
    switch (actor->CurState) {
    case STATE_INIT_npc_runStateHandler:
        ow_initBeastEventActor_impl(actor, A_unk_2000B40, A_eToolkit);
        break;
    case STATE_UPDATE_npc_runStateHandler:
        npc_update_guarded_body(carried_value, actor, (Rec_get_dir_scale_mover *)&unk_2000B40);
        break;
    case STATE_CLEANUP:
        cleanup_npc_after_cutscene(actor);
        break;
    default:
        /* past the end of the handler table: not a valid state */
        break;
    }
    return A_unk_2000B40;
}

/* npc_runStateHandler: 080A8394-080A83B8 THUMB, bn6f asm29.s:6529
 * inputs:  r5 r10 lr
 * outputs: r2 r4 r5 r6 r10 r11
 * clobbers (unused by callers): nz c v r0 r1 r3 r7 r8 r9 r12 lr
 * preserved: - */
Next npc_runStateHandler(void) {
    u32 carried_value = R4;
    u32 object = R5;
    R6 = A_unk_2000B40; /* the handlers run with the record's address already loaded */
    R6 = npc_run_state_handler(G(OverworldMapObject, R5), carried_value);
    R4 = carried_value;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ow_initBeastEventActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_ow_initBeastEventActor;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ow_initBeastEventActor call_sprite_load_ow_initBeastEventActor(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_ow_initBeastEventActor){ R4, R5 };
}

typedef struct { u32 r5; Rec_get_dir_scale_mover *r6; } call_ow_computePointFromPlayerAngle_result;
/* register form: generated wrapper: ow_computePointFromPlayerAngle has no typed C interface yet */
static inline call_ow_computePointFromPlayerAngle_result call_ow_computePointFromPlayerAngle(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_computePointFromPlayerAngle);
    return (call_ow_computePointFromPlayerAngle_result){ R5, G(Rec_get_dir_scale_mover, R6) };
}

typedef struct { u32 r4, r5; } call_sprite_setAnimFromArgs_result;
/* register form: generated wrapper: sprite_setAnimFromArgs has no typed C interface yet */
static inline call_sprite_setAnimFromArgs_result call_sprite_setAnimFromArgs(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_setAnimFromArgs);
    return (call_sprite_setAnimFromArgs_result){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_initBeastEventActor(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_ow_initBeastEventActor;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_initBeastEventActor call_sprite_loadAnimationData_ow_initBeastEventActor(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_initBeastEventActor){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_initBeastEventActor(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r0, r4, r5; Rec_get_dir_scale_mover *r6; u32 r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_ow_initBeastEventActor;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_ow_initBeastEventActor call_applyLayerEffectToOWObject_8035694_ow_initBeastEventActor(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_ow_initBeastEventActor){ R0, R4, R5, G(Rec_get_dir_scale_mover, R6), R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_ow_initBeastEventActor;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_ow_initBeastEventActor call_sprite_setPriority_8002E14_ow_initBeastEventActor(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_ow_initBeastEventActor){ R2 };
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_initBeastEventActor(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_ow_initBeastEventActor(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

npc_guard_regs npc_update_guarded_body(u32 r4, OverworldMapObject *r5, Rec_get_dir_scale_mover *r6);
/* generated wrapper: npc_updateGuarded calls its typed function npc_update_guarded_body directly (C values, no guest registers) */
static inline void call_npc_updateGuarded(u32 r5, u32 r6) {
    npc_update_guarded_body(0, G(OverworldMapObject, r5), G(Rec_get_dir_scale_mover, r6));
}

/* Actor state: BEAST_EVENT = 3, ACTOR_ACTIVE = 4 */
#define STATE_BEAST_EVENT  3
#define STATE_ACTOR_ACTIVE 4

/* Event flag page/offset for the beast-actor gate and the spawn-once guard */
#define FLAG_BEAST_GATE_PAGE    9
#define FLAG_BEAST_GATE_OFFSET  0xFF
#define FLAG_BEAST_SPAWN_PAGE   9
#define FLAG_BEAST_SPAWN_OFFSET 0xD7

/* Layout offsets within the overworld NPC/actor struct */
#define oActor_State         0
#define oActor_AnimId        4
#define oActor_Active        8
#define oActor_Spawned       9
#define oActor_PositionX    0xc
#define oActor_PositionY    0x10
#define oActor_VelAccum     0x14

/* Field offsets in the tilemap / spawn descriptor pointed to by r6 */
#define oSpawn_TilemapX     0x16
#define oSpawn_TilemapY     0x18

/*
 * Initialize a beast event actor: load its sprite, compute a spawn position
 * relative to the player, configure the layer effect, and mark it active.
 * If the one-time-spawn guard flag is clear, write the computed position into
 * the actor and set the spawned byte; then always transition to active state.
 */
void ow_initBeastEventActor_impl(OverworldMapObject *actor_ptr, u32 spawn_desc, u32 r10) {
    actor_ptr->Flags = STATE_BEAST_EVENT;

    /* Load sprite graphics for this actor (sheet 0x80, frame 0x1c, anim 0x52) */
    call_sprite_load_ow_initBeastEventActor(0x80, 0x1C, 0x52, (u32)(uintptr_t)actor_ptr);
    /* sprite_load returns a possibly-adjusted actor pointer in r5 */
    actor_ptr = G(OverworldMapObject, call_sprite_load_ow_initBeastEventActor(0x80, 0x1C, 0x52, (u32)(uintptr_t)actor_ptr).r5);

    /* Compute world position offset from the player's facing angle */
    call_ow_computePointFromPlayerAngle_result pos =
        call_ow_computePointFromPlayerAngle((u32)(uintptr_t)actor_ptr);
    actor_ptr = G(OverworldMapObject, pos.r5);
    spawn_desc = (u32)(uintptr_t)pos.r6;

    /* Configure animation from the loaded sprite args */
    actor_ptr = G(OverworldMapObject, call_sprite_setAnimFromArgs((u32)(uintptr_t)actor_ptr, spawn_desc).r5);

    /* Apply the default animation ID stored at offset 4 */
    call_sprite_setAnimation_ow_initBeastEventActor(actor_ptr->Param1, ((ObjectHeader *)actor_ptr));

    /* Load per-animation frame data */
    actor_ptr = G(OverworldMapObject, call_sprite_loadAnimationData_ow_initBeastEventActor((u32)(uintptr_t)actor_ptr).r5);

    /* Disable the shadow sprite for this actor */
    call_sprite_noShadow_ow_initBeastEventActor(((ObjectHeader *)actor_ptr));

    /* Apply the overworld layer-effect descriptor (pointer to the position
     * sub-struct at offset 0xc) */
    call_applyLayerEffectToOWObject_8035694_result_ow_initBeastEventActor fx =
        call_applyLayerEffectToOWObject_8035694_ow_initBeastEventActor((u32)(uintptr_t)actor_ptr + oActor_PositionX);
    actor_ptr = G(OverworldMapObject, fx.r5);
    spawn_desc = (u32)(uintptr_t)fx.r6;

    /* Set the sprite's draw priority from the layer result */
    call_sprite_setPriority_8002E14_ow_initBeastEventActor(fx.r0, (u32)(uintptr_t)actor_ptr);

    /* Clear the beast-gate event flag so this actor type won't re-gate */
    call_ClearEventFlagFromImmediate_ow_initBeastEventActor(FLAG_BEAST_GATE_PAGE, FLAG_BEAST_GATE_OFFSET);

    /*
     * If the one-time spawn guard (EVENT_9D7) is NOT set, write the final
     * tilemap position into the actor and mark it spawned; then clear the
     * guard so this path executes only once per game session.
     */
    bool guard =
        call_TestEventFlagFromImmediate_ow_initBeastEventActor(FLAG_BEAST_SPAWN_PAGE, FLAG_BEAST_SPAWN_OFFSET);

    if (!guard) {
        u32 tx = LD16(spawn_desc + oSpawn_TilemapX) << 16;
        u32 ty = LD16(spawn_desc + oSpawn_TilemapY) << 16;
        actor_ptr->X = tx;
        actor_ptr->Y = ty;
        actor_ptr->Z = 0;
        actor_ptr->CurAction = 1;
        call_ClearEventFlagFromImmediate_ow_initBeastEventActor(FLAG_BEAST_SPAWN_PAGE, FLAG_BEAST_SPAWN_OFFSET);
    }

    /* Mark the actor active and run its guarded-update routine */
    actor_ptr->CurState = STATE_ACTOR_ACTIVE;
    call_npc_updateGuarded((u32)(uintptr_t)actor_ptr, spawn_desc);
}

/* ow_initBeastEventActor(r5 = actor ptr, r6 = spawn descriptor, r10, lr) -> r2 r3 r4 r5 r8-r12 */
Next ow_initBeastEventActor(void) {
    ow_initBeastEventActor_impl(G(OverworldMapObject, R5), R6, R10);
    RETURN_TO_CALLER();
}

/* ── npc_updateGuarded ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_npc_updateGuarded(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull_npc_updateGuarded(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462_npc_updateGuarded(void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_npc_updateGuarded(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { bool z, n; } call_TestPETMenuDataFlag_result;
/* register form: generated wrapper: TestPETMenuDataFlag has no typed C interface yet */
static inline call_TestPETMenuDataFlag_result call_TestPETMenuDataFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestPETMenuDataFlag);
    return (call_TestPETMenuDataFlag_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 sub_80A856C_decrement(OverworldMapObject *obj);
/* generated wrapper: obj_decrementFixedCounterBy4_80A856C calls its typed function sub_80A856C_decrement directly (C values, no guest registers) */
static inline bool call_obj_decrementFixedCounterBy4_80A856C(u32 obj) {
    u32 result = sub_80A856C_decrement(G(OverworldMapObject, obj));
    return result == 0;
}

void npc_stepTowardTarget(OverworldMapObject *npc, Rec_get_dir_scale_mover *args);
typedef struct { OverworldMapObject *npc; Rec_get_dir_scale_mover *args; } call_npc_stepTowardTargetPos_result;
/* generated wrapper: npc_stepTowardTargetPos calls its typed function npc_stepTowardTarget directly (C values, no guest registers) */
static inline call_npc_stepTowardTargetPos_result call_npc_stepTowardTargetPos(OverworldMapObject *npc, Rec_get_dir_scale_mover *args) {
    npc_stepTowardTarget(npc, args);
    return (call_npc_stepTowardTargetPos_result){ npc, args };
}

void run_player_proximity_trigger(OverworldMapObject *npc);
/* generated wrapper: npc_playerProximityEventTrigger calls its typed function run_player_proximity_trigger directly (C values, no guest registers) */
static inline void call_npc_playerProximityEventTrigger(OverworldMapObject *r5) {
    run_player_proximity_trigger(r5);
}

void sync_screen_pos_to_camera(OverworldMapObject *src, Rec_sync_screen_pos_to_camera_dst *dst);
/* generated wrapper: npc_syncScreenPosToCamera calls its typed function sync_screen_pos_to_camera directly (C values, no guest registers) */
static inline void call_npc_syncScreenPosToCamera(OverworldMapObject *src, Rec_sync_screen_pos_to_camera_dst *dst) {
    sync_screen_pos_to_camera(src, dst);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_npc_updateGuarded;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_npc_updateGuarded call_sprite_update_npc_updateGuarded(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_npc_updateGuarded){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* npc_updateGuarded (080A8424): guarded NPC update.
 * Event 9FF puts the NPC in state 1 and skips the update. Otherwise, when no
 * cutscene, player action, chat box, or PET menu blocks it, the NPC steps toward
 * its target and fires proximity events. The sprite is always synced to the
 * camera and updated. Returns the r4/r5/r6 values the original restores on exit.
 * r2 is left by the sprite_update call. */

/* Registers the original restores from its push/pop on exit. */

/* True when no cutscene, player action, chat box, or PET menu blocks the NPC. */
static bool npc_gates_open(void) {
    if (!call_IsCutsceneScriptNonNull_npc_updateGuarded())
        return false;
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462_npc_updateGuarded())
        return false;
    if (!call_chatbox_mask_eFlags2009F38_npc_updateGuarded(0x80))
        return false;
    if (!call_TestEventFlagFromImmediate_npc_updateGuarded(0x09, 0xD4))   /* movflag EVENT_9D4 */
        return false;
    if (!call_TestPETMenuDataFlag(1).z)
        return false;
    return true;
}

/* The byte at +9 is a counter. A nonzero counter lets the NPC step. At zero,
 * try the fixed-step decrement; on success, bump the counter and step. */
static bool npc_counter_allows_step(OverworldMapObject *r5) {
    u8 counter = r5->CurAction;
    if (counter != 0)
        return true;
    if (!call_obj_decrementFixedCounterBy4_80A856C((uintptr_t)r5))
        return false;
    r5->CurAction = counter + 1;
    return true;
}

npc_guard_regs npc_update_guarded_body(u32 r4, OverworldMapObject *r5, Rec_get_dir_scale_mover *r6) {
    npc_guard_regs entry = { r4, (uintptr_t)r5, (u32)(uintptr_t)r6 };
    OverworldMapObject *sync_r5 = r5;
    Rec_get_dir_scale_mover *sync_r6 = r6;

    if (!call_TestEventFlagFromImmediate_npc_updateGuarded(0x09, 0xFF)) {   /* movflag EVENT_9FF */
        /* Event 9FF is set: switch the NPC to state 1 and skip the update */
        r5->CurState = 8;
        r5->Param4 = 1;
    } else if (npc_gates_open() && npc_counter_allows_step(r5)) {
        /* Step toward the target, then fire proximity events at the new position */
        call_npc_stepTowardTargetPos_result step = call_npc_stepTowardTargetPos(r5, r6);
        sync_r5 = step.npc;
        sync_r6 = step.args;
        call_npc_playerProximityEventTrigger(sync_r5);
    }

    call_npc_syncScreenPosToCamera(sync_r5, G(Rec_sync_screen_pos_to_camera_dst, sync_r6));
    call_sprite_update_npc_updateGuarded(sync_r5);
    return entry;
}

Next npc_updateGuarded(void) {
    npc_guard_regs saved = npc_update_guarded_body(R4, G(OverworldMapObject, R5), G(Rec_get_dir_scale_mover, R6));
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    RETURN_TO_CALLER();
}

/* ── ow_cleanupNpcAfterCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F70 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result call_cutscene_checkOriginalCutsceneScriptPos_8036F70(u32 r0) {
    R0 = r0;
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F70);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 set_jack_out_lock_state(u8 lock_state);
/* generated wrapper: gameState_setUnk09_8001172 calls its typed function set_jack_out_lock_state directly (C values, no guest registers) */
static inline void call_gameState_setUnk09_8001172(u32 lock_state) {
    set_jack_out_lock_state((u8)lock_state);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_cleanupNpcAfterCutscene(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

BbsClearResult bbs_clear_request_flag(void);
/* generated wrapper: reqBBS_clearFlag_8140A0C calls its typed function bbs_clear_request_flag directly (C values, no guest registers) */
static inline void call_reqBBS_clearFlag_8140A0C(void) {
    bbs_clear_request_flag();
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_cleanupNpcAfterCutscene;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_cleanupNpcAfterCutscene call_FreeOverworldMapObject_ow_cleanupNpcAfterCutscene(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_cleanupNpcAfterCutscene){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clean up the overworld NPC once its cutscene has run to the end: count down
 * a short delay, then clear the event flags the scene set and free the map
 * object. Every register output (r2-r5) is whatever the callees leave behind,
 * so the adapter itself writes nothing. */

/* npc: the overworld map object being cleaned up (r5 on entry) */
void cleanup_npc_after_cutscene(OverworldMapObject *npc) {
    /* Only proceed when the cutscene script is back at its original position.
     * checkOriginalCutsceneScriptPos sets Z when it is. */
    if (!call_cutscene_checkOriginalCutsceneScriptPos_8036F70(A_byte_808C74C).z)
        return;

    /* The object sticks around a few more frames before the cleanup runs. */
    u32 framesLeft = npc->Param4;
    npc->Param4 = framesLeft - 1;
    if (framesLeft - 1 != 0)
        return;

    call_gameState_setUnk09_8001172(0);

    /* Clear the flags the cutscene raised. */
    call_ClearEventFlagFromImmediate_ow_cleanupNpcAfterCutscene(9, 0xD8);  /* EVENT_9D8 */
    call_ClearEventFlagFromImmediate_ow_cleanupNpcAfterCutscene(9, 0xFF);  /* EVENT_9FF */
    call_ClearEventFlagFromImmediate_ow_cleanupNpcAfterCutscene(9, 0xD9);  /* EVENT_9D9 */

    call_reqBBS_clearFlag_8140A0C();
    call_FreeOverworldMapObject_ow_cleanupNpcAfterCutscene(npc);
}

/* ow_cleanupNpcAfterCutscene(r5 = map object, r10 = context) -> r2 r3 r4 r5
 * The typed function leaves r2/r3/r4/r5 exactly as the callees (or the entry
 * state, on the early-return paths) leave them, so no output writes here. */
Next ow_cleanupNpcAfterCutscene(void) {
    cleanup_npc_after_cutscene(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_computePointFromPlayerAngle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_random_fade_level(void);
/* generated wrapper: getRandomFadeLevel calls its typed function get_random_fade_level directly (C values, no guest registers) */
static inline u32 call_getRandomFadeLevel(void) {
    return get_random_fade_level();
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; u32 z; } call_ReadOWPlayerObjectCoords_result_ow_computePointFromPlayerAngle;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_ow_computePointFromPlayerAngle call_ReadOWPlayerObjectCoords_ow_computePointFromPlayerAngle(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_ow_computePointFromPlayerAngle){ result.x, result.y, result.z };
}

/* Radius of the orbit point: 0x6000 (0x60 << 8) in fixed point. */
#define OW_POINT_RADIUS 0x6000u

/* Z offset added to the computed point: 0x800000 (0x80 << 16). */
#define OW_POINT_Z_BIAS 0x800000u

/* Store the point at angle (random fade level) around the player's position into the
 * object at obj: X at +0xC, Y at +0x10, Z at +0x14. */
void compute_point_from_player_angle(OverworldMapObject *obj) {
    u32 fade_level = call_getRandomFadeLevel();
    u32 table_index = fade_level << 1;   /* halfword table index */

    s32 cos_value = math_cosTable[table_index / sizeof(*math_cosTable)];
    s32 sin_value = (s16)math_sinTable[table_index / sizeof(*math_sinTable)];

    /* Scale the unit cos/sin by the radius (low 32 bits, as mul does). */
    u32 offset_x = cos_value * OW_POINT_RADIUS;
    u32 offset_y = sin_value * OW_POINT_RADIUS;

    /* Player's current overworld position. */
    call_ReadOWPlayerObjectCoords_result_ow_computePointFromPlayerAngle player = call_ReadOWPlayerObjectCoords_ow_computePointFromPlayerAngle();

    obj->X = player.x + offset_x;
    obj->Y = player.y + offset_y;
    obj->Z = player.z + OW_POINT_Z_BIAS;
}

/* ow_computePointFromPlayerAngle(r5 = object) -> r5, r6 unchanged */
Next ow_computePointFromPlayerAngle(void) {
    compute_point_from_player_angle(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── getRandomFadeLevel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DivideResult_reqBBS_81409D0 random_byte_divide(u32 divisor_raw);
/* generated wrapper: reqBBS_81409D0 calls its typed function random_byte_divide directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409D0_getRandomFadeLevel(u32 divisor_raw) {
    return random_byte_divide(divisor_raw).remainder;
}

enum { FADE_LEVEL_COUNT = 8 };

/* Pick one of the eight preset fade/blend intensity levels (0x00..0xFF) at
 * random: the random helper yields 0..7, which indexes the level table. */
u32 get_random_fade_level(void) {
    u32 level_index = call_reqBBS_81409D0_getRandomFadeLevel(FADE_LEVEL_COUNT);
    return byte_80A8510[level_index];
}

/* getRandomFadeLevel() -> r0 = fade level from byte_80A8510[index] */
Next getRandomFadeLevel(void) {
    R0 = get_random_fade_level();
    RETURN_TO_CALLER();
}

/* ── battle_getDirTowardPoint ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A_battle_getDirTowardPoint(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

/* battle_getDirTowardPoint: 080A8518-080A8548 THUMB
 *   inputs:  r0 (point X), r1 (point Y), r5 (object pointer)
 *   outputs: r0 (direction index)
 *   preserved: r4
 * Returns the direction from the object toward the point. If the point is
 * exactly at the object's reference position (octant 0), returns the object's
 * fallback direction byte; otherwise maps the octant through a lookup table. */

#define DIR_OBJ_REF_X        0xC  /* object word: reference X, 16.16 fixed */
#define DIR_OBJ_REF_Y        0x10 /* object word: reference Y, 16.16 fixed */
#define DIR_OBJ_FALLBACK     0x4  /* object byte: direction when on target */

u32 dir_toward_point(u32 point_x, u32 point_y, OverworldMapObject *obj) {
    /* Offset from the object's reference position to the point, 16.16 fixed. */
    u32 dx = (point_x << 16) - obj->X;
    u32 dy = (point_y << 16) - obj->Y;

    u32 octant = call_battle_calcAngleOctant_800118A_battle_getDirTowardPoint(dx, dy);
    if (octant == 0)
        return obj->Param1;

    return byte_80A8540[octant];
}

Next battle_getDirTowardPoint(void) {
    R0 = dir_toward_point(R0, R1, G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setAnimFromArgs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 dir_toward_point(u32 point_x, u32 point_y, OverworldMapObject *obj);
/* generated wrapper: battle_getDirTowardPoint calls its typed function dir_toward_point directly (C values, no guest registers) */
static inline u32 call_battle_getDirTowardPoint(u32 point_x, u32 point_y, OverworldMapObject *obj) {
    return dir_toward_point(point_x, point_y, obj);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_setAnimFromArgs(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sprite_setAnimFromArgs(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_setAnimFromArgs(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

/* Offsets in the argument block (r6): the point the object should face. */
#define ARGS_TARGET_X 0x1A
#define ARGS_TARGET_Y 0x1C

/* Offset in the object (r5): the animation currently set on its sprite. */
#define OBJECT_CUR_ANIM 0x04

/* Turn the object's sprite toward the target point in `args`.
 * The direction is used as the animation number, and the animation is only
 * restarted (without a shadow) when the direction has changed. */
void set_anim_toward_target(OverworldMapObject *object, Rec_get_dir_scale_mover *args) {
    u32 target_x = args->unk_1A;
    u32 target_y = args->unk_1C;
    u32 direction = call_battle_getDirTowardPoint(target_x, target_y, object);

    if (direction == object->Param1)
        return;

    call_sprite_setAnimation_sprite_setAnimFromArgs(direction, (uintptr_t)object);
    call_sprite_loadAnimationData_sprite_setAnimFromArgs((uintptr_t)object);
    call_sprite_noShadow_sprite_setAnimFromArgs((uintptr_t)object);
    object->Param1 = direction;
}

/* sprite_setAnimFromArgs(r5 = object, r6 = argument block) */
Next sprite_setAnimFromArgs(void) {
    set_anim_toward_target(G(OverworldMapObject, R5), G(Rec_get_dir_scale_mover, R6));
    RETURN_TO_CALLER();
}

/* ── obj_decrementFixedCounterBy4_80A856C ── */
enum {
    Z_DROP_STEP = 4 << 16 /* 4.0 in 16.16 fixed point */
};

/* Lower the map object's Z by 4.0, store the raw result (it may go below zero),
 * and return it clamped at 0, so a zero result means Z has reached the floor. */
u32 sub_80A856C_decrement(OverworldMapObject *obj_addr) {
    OverworldMapObject *obj = obj_addr;
    s32 z = obj->Z - Z_DROP_STEP;

    obj->Z = z;

    if (z > 0)
        return z;
    return 0;
}

/* obj_decrementFixedCounterBy4_80A856C(r5 = object, lr = return address) -> flags nz */
Next obj_decrementFixedCounterBy4_80A856C(void) {
    R0 = sub_80A856C_decrement(G(OverworldMapObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── getDirScale ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AngleResult calc_angle(u32 first, u32 second);
/* generated wrapper: calcAngle_800117C calls its typed function calc_angle directly (C values, no guest registers) */
static inline u32 call_calcAngle_800117C_getDirScale(u32 first, u32 second) {
    return calc_angle(first, second).angle;
}

/* Angles are a byte, 256 steps to a full turn. These two opposite diagonals
 * use the other scale. */
enum {
    ANGLE_45_DEGREES = 0x20,
    ANGLE_225_DEGREES = 0xA0
};

/* Entries of the scale table byte_80A85AC: { 0x00024000, 0x00012000 }. */
enum {
    SCALE_ENTRY_NORMAL,
    SCALE_ENTRY_DIAGONAL
};

/* getDirScale: 080A8580-080A85B4 THUMB, bn6f asm29.s:6806.
 *
 * Picks a scale value from a two-entry table, based on the angle from the
 * anchor point (16.16 fixed-point position) to the mover (whole-number
 * position). The 45 and 225 degree diagonals use the second entry.
 */
u32 get_dir_scale(OverworldMapObject *anchor, Rec_get_dir_scale_mover *mover) {
    /* Mover position in the same 16.16 format as the anchor. */
    u32 mover_x = mover->unk_1A << 16;
    u32 mover_y = mover->unk_1C << 16;

    u32 dx = mover_x - anchor->X;
    u32 dy = mover_y - anchor->Y;

    u32 angle = call_calcAngle_800117C_getDirScale(dx, dy);

    u32 entry;
    if (angle == ANGLE_45_DEGREES || angle == ANGLE_225_DEGREES)
        entry = SCALE_ENTRY_DIAGONAL;
    else
        entry = SCALE_ENTRY_NORMAL;

    return byte_80A85AC[entry];
}

/* getDirScale(r5 = anchor, r6 = mover, lr = return) -> r0 = scale.
 * r4 is restored to its entry value by the original's pop, so it is not written here. */
Next getDirScale(void) {
    R0 = get_dir_scale(G(OverworldMapObject, R5), G(Rec_get_dir_scale_mover, R6));
    RETURN_TO_CALLER();
}

/* ── npc_stepTowardTargetPos ── */
void set_anim_toward_target(OverworldMapObject *object, Rec_get_dir_scale_mover *args);
u32 get_dir_scale(OverworldMapObject *anchor, Rec_get_dir_scale_mover *mover);

/* Take a full step only if it won't overshoot the target on this axis. */
static bool npc_stepAxis(u32 *posAddr, u16 *targetAddr, u32 step) {
    u32 pos = *posAddr;
    u32 target = *targetAddr << 16;

    if (pos == target)
        return false;

    if ((s32)pos < (s32)target) {
        if ((s32)(target - pos) < (s32)step)
            return false;
        pos += step;
    } else {
        if ((s32)(pos - target) < (s32)step)
            return false;
        pos -= step;
    }

    *posAddr = pos;
    return true;
}

/* Face the NPC toward its target, move it one step there and record whether it moved. */
void npc_stepTowardTarget(OverworldMapObject *npc, Rec_get_dir_scale_mover *args) {
    set_anim_toward_target(npc, args);
    u32 step = get_dir_scale(npc, args);

    /* Both axes can advance during the same frame. */
    bool movedX = npc_stepAxis((u32 *)&npc->X, &args->unk_1A, step);
    bool movedY = npc_stepAxis((u32 *)&npc->Y, &args->unk_1C, step);
    args->unk_0C = movedX || movedY;
}

Next npc_stepTowardTargetPos(void) {
    u32 savedR4 = R4;
    u32 npc = R5;
    u32 args = R6;
    npc_stepTowardTarget(G(OverworldMapObject, npc), G(Rec_get_dir_scale_mover, args));
    R4 = savedR4;
    R5 = npc;
    R6 = args;
    RETURN_TO_CALLER();
}

/* ── npc_playerProximityEventTrigger ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_npc_playerProximityEventTrigger(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result_npc_playerProximityEventTrigger;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_npc_playerProximityEventTrigger call_ReadOWPlayerObjectCoords_npc_playerProximityEventTrigger(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_npc_playerProximityEventTrigger){ result.x, result.y };
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline u32 call_overworldObject_withinBoxCheck_signed_80011D6_npc_playerProximityEventTrigger(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
    return overworld_box_check(x, y, box_x, box_y, size).inside;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_npc_playerProximityEventTrigger(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* Proximity event trigger for an overworld NPC (r5 = NPC object pointer).
 *
 * While the "player advanced forward" story flag is still clear, check whether
 * the player stands inside the NPC's event box (its x/y fields at +0xC/+0x10,
 * half-extent 8 << 16 subpixels). On a hit, raise the NPC's talk event flag
 * (bank 9, index 0xD9) and arm the object: state byte +8 = 8, script byte
 * +7 = 0x50. r10 (flag bank base) is only used by the flag wrappers. */

#define EVENT_BANK_PLAYER_ADVANCE_FORWARD 0x17
#define EVENT_IDX_PLAYER_ADVANCE_FORWARD  0x17

#define EVENT_BANK_NPC_TALK 9
#define EVENT_IDX_NPC_TALK  0xD9

#define PROXIMITY_HALF_SIZE   (8u << 16)  /* box half-extent passed in r4 */
#define NPC_STATE_TALK        8           /* byte +8: hand the NPC to the talk handler */
#define NPC_SCRIPT_TALK       0x50        /* byte +7: talk script id */
#define WITHIN_BOX_RESULT_HIT 1

void run_player_proximity_trigger(OverworldMapObject *npc)
{
    /* register form: the box-check wrapper passes its half-extent in guest r4
     * and the callee clobbers r4, but this routine preserves r4 (push/pop in
     * the original), so back it up and restore it around that call. */
    u32 saved_r4 = R4;

    /* TestEventFlagFromImmediate leaves Z clear when the flag is set. */
    if (!call_TestEventFlagFromImmediate_npc_playerProximityEventTrigger(EVENT_BANK_PLAYER_ADVANCE_FORWARD,
                                         EVENT_IDX_PLAYER_ADVANCE_FORWARD))
        return;

    /* Player position vs. the NPC's event box. */
    call_ReadOWPlayerObjectCoords_result_npc_playerProximityEventTrigger player = call_ReadOWPlayerObjectCoords_npc_playerProximityEventTrigger();

    u32 inBox =
        call_overworldObject_withinBoxCheck_signed_80011D6_npc_playerProximityEventTrigger(
            LD32((u32)(uintptr_t)npc + 0xC), LD32((u32)(uintptr_t)npc + 0x10),
            player.x, player.y, PROXIMITY_HALF_SIZE);
    R4 = saved_r4;  /* restore the register the original push/pop keeps */

    if (inBox != WITHIN_BOX_RESULT_HIT)
        return;

    /* Player is in range: mark the event as seen and arm the NPC. */
    call_SetEventFlagFromImmediate_npc_playerProximityEventTrigger(EVENT_BANK_NPC_TALK, EVENT_IDX_NPC_TALK);
    ST8((u32)(uintptr_t)npc + 8, NPC_STATE_TALK);
    ST8((u32)(uintptr_t)npc + 7, NPC_SCRIPT_TALK);
}

/* npc_playerProximityEventTrigger(r5 = NPC object, r10 = flag base) -> nothing */
Next npc_playerProximityEventTrigger(void) {
    run_player_proximity_trigger(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_syncScreenPosToCamera ── */
/* Copy an NPC's fixed-point screen position into its on-screen coordinates:
 * take the two 32-bit values at [src+0xC] and [src+0x10], drop the low
 * 16 fractional bits, and store the integer parts as halfwords at
 * [dst+0x16] (x) and [dst+0x18] (y). */
void sync_screen_pos_to_camera(OverworldMapObject *src, Rec_sync_screen_pos_to_camera_dst *dst) {
    s32 x = (u32)src->X >> 16;
    s32 y = (u32)src->Y >> 16;
    dst->unk_16 = x;
    dst->unk_18 = y;
}

/* npc_syncScreenPosToCamera(r5 = source object, r6 = destination) -> nothing */
Next npc_syncScreenPosToCamera(void) {
    sync_screen_pos_to_camera(G(OverworldMapObject, R5), G(Rec_sync_screen_pos_to_camera_dst, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchUpdateByCurAction_80A8654 ── */
/* the handlers of off_80A8668 (typed functions, called directly) */
SpriteUpdateResult beast_sp_setup(OverworldMapObject *beast, u32 soundParam);
SpriteUpdateResult battle_beastSP_updateOrInit(OverworldMapObject *beast, u32 soundParam);
UnscalableResult forward_to_FreeOverworldMapObject(OverworldMapObject *object);

/* Values of the current state byte: byte offsets into the handler table off_80A8668. */
enum {
    STATE_BEAST_SP_INIT_SPRITE = 0,
    STATE_BEAST_SP_UPDATE = 4,
    STATE_FREE_OBJECT_battleObject_dispatchUpdateByCurAction_80A8654 = 8,
};

/* What the dispatched handler hands back. */
typedef struct {
    SpriteUpdateResult spriteUpdate;  /* filled by the two Beast SP handlers */
    u32 soundParam;                   /* the sound parameter when no Beast SP handler ran */
    bool ranBeastSpHandler;
} BeastSpDispatchResult;

/* Run the handler for the object's current state: set up the Beast SP sprite, update it,
 * or free the object. The Beast SP handlers also take the sound parameter. */
static BeastSpDispatchResult dispatch_cur_action_battleObject_dispatchUpdateByCurAction_80A8654(BattleObject *obj, u32 soundParam) {
    BeastSpDispatchResult result = { .soundParam = soundParam };

    switch (obj->CurState) {
    case STATE_BEAST_SP_INIT_SPRITE:
        result.spriteUpdate = beast_sp_setup((OverworldMapObject *)obj, soundParam);
        result.ranBeastSpHandler = true;
        break;
    case STATE_BEAST_SP_UPDATE:
        result.spriteUpdate = battle_beastSP_updateOrInit((OverworldMapObject *)obj, soundParam);
        result.ranBeastSpHandler = true;
        break;
    case STATE_FREE_OBJECT_battleObject_dispatchUpdateByCurAction_80A8654:
        result.soundParam = forward_to_FreeOverworldMapObject((OverworldMapObject *)obj).pass_or_after;
        break;
    default: /* no other state has a handler in the table */
        break;
    }
    return result;
}

/* battleObject_dispatchUpdateByCurAction_80A8654: 080A8654-080A8674 THUMB, bn6f asm29.s:6942
 * inputs: r2 r5 r10 lr; outputs: r2 r4 r5 r6 r10 r11; preserved: r4 r5 r6 r7 */
Next battleObject_dispatchUpdateByCurAction_80A8654(void) {
    BeastSpDispatchResult result = dispatch_cur_action_battleObject_dispatchUpdateByCurAction_80A8654(G(BattleObject, R5), R2);
    u32 soundParams[] = { result.soundParam, result.spriteUpdate.r2 };
    R2 = soundParams[result.ranBeastSpHandler];
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSp_initSprite_80A8674 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_sub_80A8674(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A8674(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A8674(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void beastSP_initOrUpdate(OverworldMapObject *beast, u32 soundParam);
SpriteUpdateResult battle_beastSP_updateOrInit(OverworldMapObject *beast, u32 soundParam);

enum {
    BEAST_SPRITE_LOAD_FLAGS = 0x80,
    BEAST_SPRITE_CATEGORY = 0x10,
    BEAST_SPRITE_INDEX = 0x27,
};

/* Sets up the beast SP object: initialises it, loads its sprite, plays animation 0,
 * turns off the shadow, sets the object's state, clears its timer,
 * then runs the first battle update and returns what that update produced. */
SpriteUpdateResult beast_sp_setup(OverworldMapObject *beast, u32 soundParam) {
    ObjectHeader *spriteObject = (ObjectHeader *)beast;

    beastSP_initOrUpdate(beast, soundParam);

    /* Load the sprite graphics and start animation 0. */
    call_sprite_load_sub_80A8674(BEAST_SPRITE_LOAD_FLAGS, BEAST_SPRITE_CATEGORY, BEAST_SPRITE_INDEX,
                                 spriteObject);
    call_sprite_setAnimation_sub_80A8674(0, spriteObject);

    /* The animation loader's sum is what the battle update receives as its sound parameter. */
    AnimLoadResult anim = load_sprite_animation_data_sprite_loadAnimationData(spriteObject);
    call_sprite_noShadow_sub_80A8674(spriteObject);

    beast->CurState = CUR_STATE_UPDATE;
    beast->Timer = 0;

    return battle_beastSP_updateOrInit(beast, anim.sum);
}

/* Adapter: the beast object and sound param come from the registers; the update's result goes back. */
Next battleObject_beastSp_initSprite_80A8674(void) {
    u32 object = R5;
    SpriteUpdateResult sprite = beast_sp_setup(G(OverworldMapObject, R5), R2);
    R2 = sprite.r2;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastSP_updateOrInit_80A86A0 ── */
void beastSP_initOrUpdate(OverworldMapObject *beast, u32 soundParam);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Tick the BeastSP secondary object: run its init-or-update step, then advance
 * its sprite. Returns what the sprite update produced. */
SpriteUpdateResult battle_beastSP_updateOrInit(OverworldMapObject *beast, u32 soundParam) {
    beastSP_initOrUpdate(beast, soundParam);
    return sprite_update_frame((ObjectHeader *)beast);
}

/* battle_beastSP_updateOrInit_80A86A0 (r2 r5 lr -> r2 r11) */
Next battle_beastSP_updateOrInit_80A86A0(void) {
    SpriteUpdateResult sprite = battle_beastSP_updateOrInit(G(OverworldMapObject, R5), R2);
    R2 = sprite.r2;
    RETURN_TO_CALLER();
}

/* ── battleObject_freeOverworldMapObject_80A86AC ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release the overworld map object and hand back what the release produced. */
UnscalableResult forward_to_FreeOverworldMapObject(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

Next battleObject_freeOverworldMapObject_80A86AC(void) {
    UnscalableResult res = forward_to_FreeOverworldMapObject(G(OverworldMapObject, R5));
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── beastSP_initOrUpdate_80A86B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 *scenario_effect_state_addr(void);
/* generated wrapper: battleObject_scenarioEffectStateAddr_81421D8 calls its typed function scenario_effect_state_addr directly (C values, no guest registers) */
static inline u32 call_battleObject_scenarioEffectStateAddr_81421D8(void) {
    return (u32)(uintptr_t)scenario_effect_state_addr();
}

u32 read_scenario_effect_state_byte(void);
/* generated wrapper: battle_getScenarioEffectStateField_81421D0 calls its typed function read_scenario_effect_state_byte directly (C values, no guest registers) */
static inline u32 call_battle_getScenarioEffectStateField_81421D0(void) {
    return read_scenario_effect_state_byte();
}

u32 read_scenario_effect_byte(u8 *effect_state_address);
/* generated wrapper: battle_checkScenarioEffectActive_8142190 calls its typed function read_scenario_effect_byte directly (C values, no guest registers) */
static inline bool call_battle_checkScenarioEffectActive_8142190(u32 r0) {
    u32 result = read_scenario_effect_byte(G(u8, A_eScenarioEffectState2000780 + 0x10 + r0));
    return result == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CursorCameraPos soul_weapon_cursor_camera_pos(u32 packed_tiles);
typedef struct { u32 x; u32 y; } call_GetSoulWeaponCursorCameraCoords_result;
/* generated wrapper: GetSoulWeaponCursorCameraCoords calls its typed function soul_weapon_cursor_camera_pos directly (C values, no guest registers) */
static inline call_GetSoulWeaponCursorCameraCoords_result call_GetSoulWeaponCursorCameraCoords(u32 packed_tiles) {
    CursorCameraPos result = soul_weapon_cursor_camera_pos(packed_tiles);
    return (call_GetSoulWeaponCursorCameraCoords_result){ result.x, result.y };
}

OWPlayerCoords read_ow_player_coords(void);
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline u32 call_ReadOWPlayerObjectCoords(void) {
    return read_ow_player_coords().z;
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_beastSP_initOrUpdate_80A86B4;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_beastSP_initOrUpdate_80A86B4 call_applyLayerEffectToOWObject_8035694_beastSP_initOrUpdate_80A86B4(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_beastSP_initOrUpdate_80A86B4){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; } call_sprite_setPriority_8002E14_result_beastSP_initOrUpdate_80A86B4;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_beastSP_initOrUpdate_80A86B4 call_sprite_setPriority_8002E14_beastSP_initOrUpdate_80A86B4(u32 r0, OverworldMapObject *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, (ObjectHeader *)r5);
    return (call_sprite_setPriority_8002E14_result_beastSP_initOrUpdate_80A86B4){ result.sprite };
}

MapObjectChipCount count_map_objects_with_chip(u32 chip, u32 saved_first, u32 saved_second);
/* generated wrapper: owMapObject_countByChipOrSomething_8142B04 calls its typed function count_map_objects_with_chip directly (C values, no guest registers) */
static inline bool call_owMapObject_countByChipOrSomething_8142B04(u32 chip) {
    MapObjectChipCount result = count_map_objects_with_chip(chip, 0, 0);
    return result.count == 0;
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_beastSP_initOrUpdate_80A86B4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* beastSP_initOrUpdate: sets the beast's phase byte and position from the scenario
 * effect state, plays the activation sound once, then updates its palette.
 * soundParam is r2 on entry; it is passed unchanged to PlaySoundEffect. */
void beastSP_initOrUpdate(OverworldMapObject *beast, u32 soundParam) {
    u32 phase = 1;

    u32 stateBase = call_battleObject_scenarioEffectStateAddr_81421D8();
    u32 slotOffset = (u32)beast->Param1 << 2;
    u32 stateValue = LD32(stateBase + slotOffset);

    if (stateValue != 0) {
        u32 effectField = call_battle_getScenarioEffectStateField_81421D0();
        if (!call_battle_checkScenarioEffectActive_8142190(effectField)) {
            phase = 3;
            /* First activation only: beast state 0 and flag not yet set */
            if (beast->Param1 == 0 && beast->Timer == 0) {
                beast->Timer = 1;
                call_PlaySoundEffect(0xBD, soundParam);
            }
        }
    }

    beast->Flags = phase;

    /* Position the beast at the soul weapon cursor, then apply the layer effect */
    call_GetSoulWeaponCursorCameraCoords_result cursor =
        call_GetSoulWeaponCursorCameraCoords(stateValue);
    beast->X = cursor.x;
    beast->Y = cursor.y;
    beast->Z = call_ReadOWPlayerObjectCoords();

    u32 layerResult = call_applyLayerEffectToOWObject_8035694_beastSP_initOrUpdate_80A86B4((u32)(uintptr_t)beast + 0xC).r0;
    call_sprite_setPriority_8002E14_beastSP_initOrUpdate_80A86B4(layerResult, beast);

    /* Bump the high halfword of the stored position word by 12 */
    beast->Z = (u32)(u32)beast->Z + 0x000C0000;

    /* Palette 4 by default, palette 5 when the overworld map object check fails */
    u32 palette = 4;
    if (!call_owMapObject_countByChipOrSomething_8142B04(stateValue))
        palette = 5;
    call_sprite_setPalette_beastSP_initOrUpdate_80A86B4(palette, (u32)(uintptr_t)beast);
}

/* Entry point: r2 = sound parameter, r5 = beast object. No results to return. */
Next beastSP_initOrUpdate_80A86B4(void) {
    beastSP_initOrUpdate(G(OverworldMapObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectByType_80A8728 ── */
/* battle_dispatchObjectByType_80A8728 -- per-type handler dispatch for a battle object.
 *
 * The object's type byte selects a handler from the jump table at
 * off_80A873C.  The handler is called as an ordinary subroutine: it gets
 * the table entry in the first argument register, the type byte in the
 * second, the object still in its register, and the toolkit untouched.
 * Whatever the handler leaves in the scratch registers flows straight
 * through to the caller; the saved registers are restored after the call.
 */

/* Call the selected handler through its table address.
 * register form: the handler's live register state exists only in the guest
 * register file, so the original's push/pop {r4-r7} around the call has to
 * be reproduced by writing those guest registers directly. */
void call_type_handler(u32 handler, u32 type, u32 r10)
{
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;   /* push {r4-r7} */

    R0 = handler;                  /* the table entry stays in r0 for the callee */
    R1 = type;                     /* ... and the type byte in r1 */
    R10 = r10;
    GUEST_CALL_ADDR(handler);      /* mov lr, pc; bx r0 */

    R4 = r4;                       /* pop {r4-r7}: whatever the handler did */
    R5 = r5;                       /* to them is not visible to the caller */
    R6 = r6;
    R7 = r7;
}

/* Look up the handler for the object's type and run it. */
static void dispatch_object_type(BattleObject *obj)
{
    u32 type = obj->CurState;
    /* Handler jump table, indexed by the raw type byte */
    u32 handler = off_80A873C[type / sizeof(*off_80A873C)];
    call_type_handler(handler, type, A_eToolkit);
}

/* battle_dispatchObjectByType_80A8728() */
Next battle_dispatchObjectByType_80A8728(void) {
    dispatch_object_type(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── overworldObject_spawnFromScenarioEffectIndex_80A8748 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_scenario_effect_state_byte(void);
/* generated wrapper: battle_getScenarioEffectStateField_81421D0 calls its typed function read_scenario_effect_state_byte directly (C values, no guest registers) */
static inline u32 call_battle_getScenarioEffectStateField_81421D0_overworldObject_spawnFromScenarioEffectIndex_80A8748(void) {
    return read_scenario_effect_state_byte();
}

typedef struct { u32 r4, r5; } call_sprite_load_result_overworldObject_spawnFromScenarioEffectIndex_80A8748;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_overworldObject_spawnFromScenarioEffectIndex_80A8748 call_sprite_load_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 r0, u32 r1, u32 r2, OverworldMapObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_overworldObject_spawnFromScenarioEffectIndex_80A8748){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_overworldObject_spawnFromScenarioEffectIndex_80A8748;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_overworldObject_spawnFromScenarioEffectIndex_80A8748 call_sprite_loadAnimationData_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_overworldObject_spawnFromScenarioEffectIndex_80A8748){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_overworldObject_spawnFromScenarioEffectIndex_80A8748(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r2; } call_ReadOWPlayerObjectCoords_result_overworldObject_spawnFromScenarioEffectIndex_80A8748;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_overworldObject_spawnFromScenarioEffectIndex_80A8748 call_ReadOWPlayerObjectCoords_overworldObject_spawnFromScenarioEffectIndex_80A8748(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_overworldObject_spawnFromScenarioEffectIndex_80A8748){ R2 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_overworldObject_spawnFromScenarioEffectIndex_80A8748;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_overworldObject_spawnFromScenarioEffectIndex_80A8748 call_applyLayerEffectToOWObject_8035694_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_overworldObject_spawnFromScenarioEffectIndex_80A8748){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_sprite_setPriority_8002E14_result_overworldObject_spawnFromScenarioEffectIndex_80A8748;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_overworldObject_spawnFromScenarioEffectIndex_80A8748 call_sprite_setPriority_8002E14_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 r0, OverworldMapObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_overworldObject_spawnFromScenarioEffectIndex_80A8748){ R2, R3 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_overworldObject_spawnFromScenarioEffectIndex_80A8748;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_overworldObject_spawnFromScenarioEffectIndex_80A8748 call_PlaySoundEffect_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_overworldObject_spawnFromScenarioEffectIndex_80A8748){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_overworldObject_spawnFromScenarioEffectIndex_80A8748;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_overworldObject_spawnFromScenarioEffectIndex_80A8748 call_sprite_update_overworldObject_spawnFromScenarioEffectIndex_80A8748(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_overworldObject_spawnFromScenarioEffectIndex_80A8748){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Scenario-effect table, 4 bytes per state (byte_80A87B0):
 *   [0] first sprite_load argument, [1] second sprite_load argument,
 *   [2] animation index, [3] priority, shifted into the object's +0x14 word.
 * Sound table (byte_80A87C8): one halfword per state, 0 means no sound. */
#define SCENARIO_EFFECT_ENTRY_SIZE 4
#define SCENARIO_EFFECT_SPRITE_FLAG 0x80

/* Spawn an overworld object for a scenario effect: set its state, load its sprite
 * and animation, place it, apply its layer and priority, play its sound if it has
 * one, then update the sprite. */
void spawn_scenario_effect_object(OverworldMapObject *obj) {
    u32 state;
    const Rec_byte_80A87B0 *entry;
    u32 sound_id;
    u32 layer_result;
    u32 priority_r2;

    /* Use the byte at +4 if it is set, otherwise ask the battle for the state. */
    state = obj->Param1;
    if (state == 0)
        state = call_battle_getScenarioEffectStateField_81421D0_overworldObject_spawnFromScenarioEffectIndex_80A8748();

    obj->Flags = 3;

    entry = &byte_80A87B0[state];
    call_sprite_load_overworldObject_spawnFromScenarioEffectIndex_80A8748(SCENARIO_EFFECT_SPRITE_FLAG, entry->unk_00, entry->unk_01, obj);
    call_sprite_setAnimation_overworldObject_spawnFromScenarioEffectIndex_80A8748(entry->unk_02, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_overworldObject_spawnFromScenarioEffectIndex_80A8748((u32)(uintptr_t)obj);
    call_sprite_noShadow_overworldObject_spawnFromScenarioEffectIndex_80A8748((ObjectHeader *)obj);

    /* Position the object at the player's coordinates. */
    obj->Z = call_ReadOWPlayerObjectCoords_overworldObject_spawnFromScenarioEffectIndex_80A8748().r2;

    layer_result = call_applyLayerEffectToOWObject_8035694_overworldObject_spawnFromScenarioEffectIndex_80A8748((u32)(uintptr_t)obj + 0xC).r0;
    priority_r2 = call_sprite_setPriority_8002E14_overworldObject_spawnFromScenarioEffectIndex_80A8748(layer_result, obj).r2;

    /* Add the entry's priority shift to the object's +0x14 word. */
    obj->Z = (u32)(u32)obj->Z + ((u32)entry->unk_03 << 16);

    /* Play the state's sound effect, if it has one. */
    sound_id = byte_80A87C8[state];
    if (sound_id != 0)
        call_PlaySoundEffect_overworldObject_spawnFromScenarioEffectIndex_80A8748(sound_id, priority_r2);

    obj->CurState = 4;
    call_sprite_update_overworldObject_spawnFromScenarioEffectIndex_80A8748(obj);
}

/* overworldObject_spawnFromScenarioEffectIndex_80A8748: 080A8748-080A87D2 THUMB, bn6f asm29.s:7084
 *   inputs:  r5 (object) r10 lr
 *   outputs: r2 r10 r11 (left by the last callees; not written here)
 *   clobbers: nz c v r0 r1 r3 lr
 *   preserved: r4 r5 r6 r7 r8 r9 r12 */
Next overworldObject_spawnFromScenarioEffectIndex_80A8748(void) {
    spawn_scenario_effect_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_applyFrameAttrMode8 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    FRAME_ATTR_SET_STATE = 0x80,    /* frame attribute bit that requests the state change */
    STATE_REQUESTED_BY_FRAME = 8    /* object state set when a frame requests it */
};

/* If the current animation frame asks for it, switch the object's state, then update its sprite.
 * Returns what the sprite update reports. */
SpriteUpdateResult apply_frame_attr_mode8(OverworldMapObject *obj) {
    u32 attrFlags = read_sprite_frame_params((ObjectHeader *)obj).attr_flags;

    if (attrFlags & FRAME_ATTR_SET_STATE)
        obj->CurState = STATE_REQUESTED_BY_FRAME;

    return sprite_update_frame((ObjectHeader *)obj);
}

/* sprite_applyFrameAttrMode8: r5 = object -> r2 (palette record address from sprite_update) */
Next sprite_applyFrameAttrMode8(void) {
    SpriteUpdateResult update = apply_frame_attr_mode8(G(OverworldMapObject, R5));
    R2 = update.r2;
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObjectThunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, mask_or_address, pass_or_after, offset_or_mask; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_freeMapObjectThunk;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_ow_freeMapObjectThunk call_FreeOverworldMapObject_ow_freeMapObjectThunk(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_ow_freeMapObjectThunk){ result.value, result.mask_or_addr, result.pass_or_after, result.offset_or_mask, ((u32)result.flags_a + (u32)result.flags_b == 0), ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0), ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a), (((~((u32)result.flags_a ^ (u32)result.flags_b) & ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >> 31) != 0) };
}

/* Frees an overworld map object. Passes on the one value the release leaves
 * behind for the caller; its other results are not used. */
u32 free_map_object_ow_freeMapObjectThunk(OverworldMapObject *object) {
    return call_FreeOverworldMapObject_ow_freeMapObjectThunk(object).pass_or_after;
}

/* ow_freeMapObjectThunk: r5 = object -> r2 = value left by the release */
Next ow_freeMapObjectThunk(void) {
    R2 = free_map_object_ow_freeMapObjectThunk(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_npcDispatchLifecycleState_80A87F0 ── */
/* NPC lifecycle state byte, at offset 8 of the NPC object. */
#define NPC_LIFECYCLE_STATE 8

/* Calls a lifecycle handler at a code address with the original's register setup:
 * r0 = handler address, r1 = state, r5 = NPC object, r6 = the overworld pointer. */
static void run_lifecycle_handler(u32 handler, u32 npc, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    R5 = npc;
    R6 = A_unk_2011A90;
    GUEST_CALL_ADDR(handler);
}

/* Runs the handler selected by the NPC's lifecycle state. The table is indexed by
 * the raw state byte as a byte offset, as the original does (no scaling). */
static void npc_dispatch_lifecycle(Rec_npc_dispatch_lifecycle_npc *npc) {
    u32 state = npc->unk_08;
    u32 handler = off_80A8804[state / sizeof(*off_80A8804)];
    run_lifecycle_handler(handler, (u32)(uintptr_t)npc, state);
}

/* ow_npcDispatchLifecycleState_80A87F0(r5 = NPC object) */
Next ow_npcDispatchLifecycleState_80A87F0(void) {
    npc_dispatch_lifecycle(G(Rec_npc_dispatch_lifecycle_npc, R5));
    RETURN_TO_CALLER();
}

/* ── ow_npcLoadSpriteAndInit_80A8814 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(u32 object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteUpdateResult finish_sprite_load(OverworldMapObject *sprite);

enum {
    NPC_SPRITE_LOAD_FLAGS = 0x80,
    NPC_SPRITE_CATEGORY = 0x1C,
    NPC_SPRITE_INDEX = 0,
    /* This is an OverworldMapObject, so the OverworldNPCObject state names are not used. */
    MAP_OBJECT_STATE_READY_ow_npcLoadSpriteAndInit_80A8814 = 4
};

/* Set up an overworld NPC's sprite: activate the object, load its sprite and animation
 * without a shadow, pick the layer it draws on, then mark it ready and finish the load. */
SpriteUpdateResult ow_npc_load_sprite_and_init(OverworldMapObject *obj) {
    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(NPC_SPRITE_LOAD_FLAGS, NPC_SPRITE_CATEGORY, NPC_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    /* The layer is chosen from the object's coordinates and becomes the sprite priority. */
    u32 priority = apply_layer_effect_to_ow_object((uintptr_t)&obj->Coords);
    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)obj);

    obj->CurState = MAP_OBJECT_STATE_READY_ow_npcLoadSpriteAndInit_80A8814;
    return finish_sprite_load(obj);
}

/* Adapter: r5 = object pointer. The flags are clobbered by this function, so they are not set here. */
Next ow_npcLoadSpriteAndInit_80A8814(void) {
    SpriteUpdateResult done = ow_npc_load_sprite_and_init(G(OverworldMapObject, R5));
    R1 = done.r1;
    R2 = done.r2;
    R3 = done.r3;
    RETURN_TO_CALLER();
}

/* ── sprite_finishLoad ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    SPRITE_FRAME_FLIP_FLAG = 0x80, /* bit of the current frame's attribute flags */
    /* state of a sprite whose first frame has that flag; the shared names for this value
     * mean "destroy" (battle object) and "in chatbox" (NPC), neither of which is meant here */
    MAP_OBJECT_STATE_FLIP_FRAME = 8,
};

/* Finish loading a sprite: if its current frame has the flip flag, switch the
 * object to the matching state, then run a sprite update and return its results. */
SpriteUpdateResult finish_sprite_load(OverworldMapObject *sprite) {
    u32 attr_flags = read_sprite_frame_params((ObjectHeader *)sprite).attr_flags;
    if (attr_flags & SPRITE_FRAME_FLIP_FLAG)
        sprite->CurState = MAP_OBJECT_STATE_FLIP_FRAME;
    return sprite_update_frame((ObjectHeader *)sprite);
}

Next sprite_finishLoad(void) {
    SpriteUpdateResult update = finish_sprite_load(G(OverworldMapObject, R5));
    R1 = update.r1;
    R2 = update.r2;
    R3 = update.r3;
    RETURN_TO_CALLER();
}

/* ── ow_clearEventFlagAndFreeObject ── */
/* ow_clearEventFlagAndFreeObject: 080A8860-080A8870 THUMB, bn6f asm29.s:7443
 * Clears event flag EVENT_5E0, then frees the overworld map object.
 * Returns what freeing the object leaves behind. */
#define EVENT_5E0_BANK 5
#define EVENT_5E0_FLAG_ID 0xE0

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

UnscalableResult clear_event_flag_and_free_object(OverworldMapObject *object) {
    story_flag_clear_from_immediate(EVENT_5E0_BANK, EVENT_5E0_FLAG_ID);
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

Next ow_clearEventFlagAndFreeObject(void) {
    UnscalableResult freed = clear_event_flag_and_free_object(G(OverworldMapObject, R5));
    R1 = freed.mask_or_addr;
    R2 = freed.pass_or_after;
    R3 = freed.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── dispatchTableCall ── */
void init_removable_object(ObjectHeader *object);
void update_removable_object(u32 r2, OverworldMapObject *object);
void update_rising_fade_effect(OverworldMapObject *obj);
void release_map_object_slot_ow_npcReleaseMapObjectSlot_80A8980(OverworldMapObject *map_object_slot);

/* CurState of a removable overworld object, kept as a byte offset into the handler list. */
enum {
    STATE_INIT = 0,
    STATE_UPDATE = 4,
    STATE_RISE_AND_FADE = 8,
    STATE_RELEASE = 12
};

/* Run the handler for the object's current state. The update step also takes the
 * value the dispatcher was entered with. */
static void dispatch_object_state(u32 update_arg, OverworldMapObject *object) {
    switch (object->CurState) {
    case STATE_INIT:
        init_removable_object((ObjectHeader *)object);
        break;
    case STATE_UPDATE:
        update_removable_object(update_arg, object);
        break;
    case STATE_RISE_AND_FADE:
        update_rising_fade_effect(object);
        break;
    case STATE_RELEASE:
        release_map_object_slot_ow_npcReleaseMapObjectSlot_80A8980(object);
        break;
    default: /* no other state exists */
        break;
    }
}

/* dispatchTableCall(r2 = passed on to the update step, r5 = object) */
Next dispatchTableCall(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_object_state(R2, G(OverworldMapObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_initRemovableObject_80A8894 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A8894(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A8894(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(u32 object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteUpdateResult refresh_removable_object(u32 removal_sound_arg, OverworldMapObject *object);

enum {
    REMOVABLE_SPRITE_LOAD_FLAGS = 0x80,
    REMOVABLE_SPRITE_CATEGORY = 0x1C,
    REMOVABLE_STATE_UPDATE = 4          /* state table byte offset of the per-frame update */
};

/* Spawn position copy kept in the object, starting at ExtraWord2c (layout as this function uses it) */
typedef struct {
    s32 X;
    s32 Y;
} RemovableSpawnPosition;

/* First-frame setup of a removable overworld object: load its sprite, apply the
 * map layer effect and priority, remember where it spawned, then update it once.
 * Returns what that first update produced. */
static SpriteUpdateResult set_up_removable_object(ObjectHeader *object) {
    OverworldMapObject *removable = (OverworldMapObject *)object;
    RemovableSpawnPosition *spawn;
    SpritePriorityResult priority;
    u32 layer_priority;
    s32 x, y;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    /* the object type (second spawn parameter) selects the sprite */
    load_object_sprite_sprite_load(REMOVABLE_SPRITE_LOAD_FLAGS, REMOVABLE_SPRITE_CATEGORY,
                                   byte_80A88E0[removable->Param2], object);
    call_sprite_setAnimation_sub_80A8894(0, object);
    load_sprite_animation_data_sprite_loadAnimationData(object);
    call_sprite_noShadow_sub_80A8894(object);

    layer_priority = apply_layer_effect_to_ow_object((uintptr_t)&removable->X);
    priority = set_sprite_priority_sprite_setPriority_8002E14(layer_priority, object);

    removable->ExtraWord28 = 0;
    x = removable->X;
    y = removable->Y;
    spawn = (RemovableSpawnPosition *)&removable->ExtraWord2c;
    spawn->X = x;
    spawn->Y = y;
    removable->Timer = 0;
    removable->CurState = REMOVABLE_STATE_UPDATE;

    return refresh_removable_object(priority.priorityMask, removable);
}

void init_removable_object(ObjectHeader *object) {
    set_up_removable_object(object);
}

/* ow_initRemovableObject_80A8894(r5 = removable object); r2 comes from the first update, r10 and r11 are left as the callees set them */
Next ow_initRemovableObject_80A8894(void) {
    /* the sprite routines may overwrite r4-r7, which callers expect to keep */
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    R2 = set_up_removable_object(G(ObjectHeader, r5)).r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── ow_updateRemovableObject_80A88E2 ── */
void remove_map_object(OverworldMapObject *object, u32 sound_r2);
InteractionAreaPacked create_ow_object_interaction_area(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags, u32 interactionFlagMask, u32 *interactionFlags);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    REMOVABLE_OBJECT_AREA_RADIUS_AND_REACH = 0x80A
};

/* Remove the current instance of a removable overworld object, register its interaction area
 * at its position again (tied to the word holding its sprite status), reset that word and
 * update its sprite. Returns the result of the sprite update. */
SpriteUpdateResult refresh_removable_object(u32 removal_sound_arg, OverworldMapObject *object) {
    remove_map_object(object, removal_sound_arg);

    create_ow_object_interaction_area(object->X, object->Y, object->Z,
                                      REMOVABLE_OBJECT_AREA_RADIUS_AND_REACH,
                                      OW_OBJECT_INTERACTION_AREA_FLAG_0x40000,
                                      OW_OBJECT_INTERACTION_AREA_FLAG_0x10000,
                                      &object->ExtraWord28);

    /* cleared after the area is created, which was given this field's address */
    object->ExtraWord28 = 0;
    return sprite_update_frame((ObjectHeader *)object);
}

/* The same update for C callers that need no result. */
void update_removable_object(u32 removal_sound_arg, OverworldMapObject *object) {
    refresh_removable_object(removal_sound_arg, object);
}

/* ow_updateRemovableObject_80A88E2(r2, r5 = overworld object) -> r2, r10 */
Next ow_updateRemovableObject_80A88E2(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R2 = refresh_removable_object(R2, G(OverworldMapObject, R5)).r2;
    R4 = saved_r4;   /* the original preserves these; the removal's code may reuse them */
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_riseAndFadeEffectTick_80A8918 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_sub_80A8918(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

typedef struct { u32 r5; } call_FreeOverworldMapObject_result_sub_80A8918;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_sub_80A8918 call_FreeOverworldMapObject_sub_80A8918(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_sub_80A8918){ R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_sub_80A8918;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80A8918 call_sprite_update_sub_80A8918(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_80A8918){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets in the overworld map object that this effect uses */
#define FX_RISE_POS 0x14   /* position coordinate (16.16) that the effect moves */
#define FX_TIMER    0x24   /* frames since the effect started */

/* Marks the last step in the movement table: the effect is over */
#define FX_END 0xFF

/* One frame of an overworld effect object that moves while its color shader
 * ramps up. Each table entry lasts two frames. When the movement table ends,
 * the object frees itself. */
void update_rising_fade_effect(OverworldMapObject *obj) {
    u32 step = obj->Timer >> 1;
    u32 rise = byte_80A895C[step];

    if (rise != FX_END) {
        obj->Z = obj->Z + (rise << 16);

        /* same intensity on all three 5-bit color channels (a shade of gray) */
        u32 level = byte_80A8970[(obj->Timer >> 1)];
        u32 color = level | (level << 5) | (level << 10);
        call_sprite_setColorShader_sub_80A8918(color, ((ObjectHeader *)obj));
    } else {
        obj = G(OverworldMapObject, call_FreeOverworldMapObject_sub_80A8918(obj).r5);
    }

    /* the timer and sprite still advance on the frame the object is freed */
    obj->Timer = obj->Timer + 1;
    call_sprite_update_sub_80A8918(obj);
}

/* ow_riseAndFadeEffectTick_80A8918(r5 = overworld map object) -> r2 (as left by sprite_update) */
Next ow_riseAndFadeEffectTick_80A8918(void) {
    update_rising_fade_effect(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_npcReleaseMapObjectSlot_80A8980 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free the overworld map object held by a map object slot and hand back what the
 * free routine reports, which this function's callers can see. */
static UnscalableResult free_slot_map_object(OverworldMapObject *map_object_slot) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object_slot);
}

/* Release a map object slot by freeing its overworld map object. */
void release_map_object_slot_ow_npcReleaseMapObjectSlot_80A8980(OverworldMapObject *map_object_slot) {
    free_slot_map_object(map_object_slot);
}

/* ow_npcReleaseMapObjectSlot_80A8980 (0x080A8980) */
Next ow_npcReleaseMapObjectSlot_80A8980(void) {
    UnscalableResult freed = free_slot_map_object(G(OverworldMapObject, R5));
    R1 = freed.mask_or_addr;
    R2 = freed.pass_or_after;
    R3 = freed.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── ow_removeObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShadowClearResult clear_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_removeShadow calls its typed function clear_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_removeShadow_ow_removeObject(ObjectHeader *object) {
    clear_shadow_flags(object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ow_removeObject(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

event_flag_ids_result event_flag_ids_for_area(u32 base);
typedef struct { u32 first_flag_id; u32 second_flag_id; } call_ow_getEventFlagIds_result;
/* generated wrapper: ow_getEventFlagIds calls its typed function event_flag_ids_for_area directly (C values, no guest registers) */
static inline call_ow_getEventFlagIds_result call_ow_getEventFlagIds(u32 base) {
    event_flag_ids_result result = event_flag_ids_for_area(base);
    return (call_ow_getEventFlagIds_result){ result.first_flag_id, result.second_flag_id };
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_ow_removeObject(u32 flag) {
    story_flag_set(flag);
}

void add_byte_saturating_at_5(u32 addend);
/* generated wrapper: e_addByteSaturatingAt5 calls its typed function add_byte_saturating_at_5 directly (C values, no guest registers) */
static inline void call_e_addByteSaturatingAt5(u32 addend) {
    add_byte_saturating_at_5(addend);
}

/* Fields of the overworld map object (r5). */
#define OBJ_EVENT_FLAG_INDEX   0x04   /* index passed to ow_getEventFlagIds */
#define OBJ_REMOVAL_KIND       0x05   /* zero or non-zero: which way it is removed */
#define OBJ_STATE_ow_removeObject              0x08
#define OBJ_FLAGS_ow_removeObject              0x28

#define OBJ_FLAG_REMOVABLE     0x10000
#define OBJ_STATE_REMOVED      8
#define OBJ_REMOVE_ALT_SOUND   0x1A4

/* Remove an overworld map object: drop its shadow, mark it removed, play a
 * sound and set the event flag that records it. Does nothing unless the object
 * is flagged as removable. `sound_r2` is handed on to PlaySoundEffect. */
void remove_map_object(OverworldMapObject *object, u32 sound_r2) {
    if (!(object->ExtraWord28 & OBJ_FLAG_REMOVABLE))
        return;

    bool alternate = object->Param2 != 0;

    call_sprite_removeShadow_ow_removeObject((ObjectHeader *)object);
    object->CurState = OBJ_STATE_REMOVED;
    call_PlaySoundEffect_ow_removeObject(alternate ? OBJ_REMOVE_ALT_SOUND : SOUND_UNK_73, sound_r2);

    /* each event flag index maps to a pair of flags, one per removal kind */
    call_ow_getEventFlagIds_result flags =
        call_ow_getEventFlagIds(object->Param1);

    if (alternate) {
        call_SetEventFlag_ow_removeObject(flags.second_flag_id);
        call_e_addByteSaturatingAt5(1);
    } else {
        call_SetEventFlag_ow_removeObject(flags.first_flag_id);
    }
}

/* ow_removeObject(r5 = map object, r2 = passed to PlaySoundEffect) */
Next ow_removeObject(void) {
    /* ow_getEventFlagIds overwrites r4, r6 and r7, which our callers expect to keep */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    remove_map_object(G(OverworldMapObject, R5), R2);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_dispatchMovingObjectState_80A89DC ── */
void init_moving_object(OverworldMapObject *obj);
void step_moving_object(u32 object);
void free_moving_object_state(OverworldMapObject *r5);

/* State byte of a moving object: a byte offset into its handler table. */
enum {
    MOVING_STATE_INIT = 0,
    MOVING_STATE_MOVE = 4,
    MOVING_STATE_FREE = 8,
};

/* Run the overworld moving object's current state: spawn setup, step the object and free it at the end,
 * or free it. */
static void dispatch_moving_object_state(OverworldMapObject *object, u32 object_address) {
    switch (object->CurState) {
    case MOVING_STATE_INIT:
        init_moving_object(object);
        break;
    case MOVING_STATE_MOVE:
        step_moving_object(object_address);
        break;
    case MOVING_STATE_FREE:
        free_moving_object_state(object);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* ow_dispatchMovingObjectState_80A89DC(r5 = moving object) */
Next ow_dispatchMovingObjectState_80A89DC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_moving_object_state(G(OverworldMapObject, R5), R5);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_initFlyingObjectSpawn_80A89FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A89FC(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A89FC(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

void update_movement_angle(OverworldMapObject *object);
/* generated wrapper: object_updateMovementAngle calls its typed function update_movement_angle directly (C values, no guest registers) */
static inline void call_object_updateMovementAngle_sub_80A89FC(OverworldMapObject *object) {
    update_movement_angle(object);
}

void step_moving_object(u32 object);
/* generated wrapper: ow_stepMovingObjectAndFreeAtEnd_80A8A50 calls its typed function step_moving_object directly (C values, no guest registers) */
static inline void call_ow_stepMovingObjectAndFreeAtEnd_80A8A50(OverworldMapObject *object) {
    step_moving_object((u32)(uintptr_t)object);
}

enum {
    FLYING_OBJECT_SPRITE_LOAD_FLAGS = 0x80,
    FLYING_OBJECT_SPRITE_CATEGORY = 0x1C,
    FLYING_OBJECT_SPRITE_INDEX = 0x6A,
    ANGLE_HALF_DIRECTION = 0x10,    /* half of one of the 8 sectors of the 256-step angle */
    DIRECTION_MASK = 7,             /* 8 facing directions */
    MOVING_OBJECT_STATE_MOVE = 4,   /* state of this map object once spawned; the shared names belong to other object types */
    SPAWN_ADVANCE_STEPS = 4         /* movement angle steps taken before the first move */
};

/* Spawn setup for a moving overworld object: load its sprite, face it along its
 * angle, advance its movement angle a few steps, then run its first movement step. */
void init_moving_object(OverworldMapObject *obj) {
    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(FLYING_OBJECT_SPRITE_LOAD_FLAGS, FLYING_OBJECT_SPRITE_CATEGORY,
                                   FLYING_OBJECT_SPRITE_INDEX, (ObjectHeader *)obj);

    /* round the 256-step angle (Param1) to the nearest of 8 directions */
    u32 direction = ((obj->Param1 + ANGLE_HALF_DIRECTION) >> 5) & DIRECTION_MASK;
    call_sprite_setAnimation_sub_80A89FC(byte_80A8A48[direction], (uintptr_t)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    call_sprite_noShadow_sub_80A89FC((uintptr_t)obj);

    obj->Timer = 0;
    obj->CurState = MOVING_OBJECT_STATE_MOVE;

    for (int i = 0; i < SPAWN_ADVANCE_STEPS; i++)
        call_object_updateMovementAngle_sub_80A89FC(obj);

    call_ow_stepMovingObjectAndFreeAtEnd_80A8A50(obj);
}

/* ow_initFlyingObjectSpawn_80A89FC(r5 = object) */
Next ow_initFlyingObjectSpawn_80A89FC(void) {
    init_moving_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_stepMovingObjectAndFreeAtEnd_80A8A50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void update_movement_angle(OverworldMapObject *object);
/* generated wrapper: object_updateMovementAngle calls its typed function update_movement_angle directly (C values, no guest registers) */
static inline OverworldMapObject *call_object_updateMovementAngle(OverworldMapObject *object) {
    update_movement_angle(object);
    return object;
}

typedef struct { OverworldMapObject *r5; } call_FreeOverworldMapObject_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50 call_FreeOverworldMapObject_ow_stepMovingObjectAndFreeAtEnd_80A8A50(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50){ G(OverworldMapObject, R5) };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50 call_applyLayerEffectToOWObject_8035694_ow_stepMovingObjectAndFreeAtEnd_80A8A50(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_ow_stepMovingObjectAndFreeAtEnd_80A8A50(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50 call_sprite_update_ow_stepMovingObjectAndFreeAtEnd_80A8A50(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Field offsets of the moving overworld object (names inferred from use) */
#define MOVING_OBJECT_FRAMES_LEFT 0x06  /* s16: the object is freed once this runs out */
#define MOVING_OBJECT_COORDS      0x0C  /* position, used to pick the map layer */

/* Per-frame step of a moving overworld object: move it, free its map object when
 * its time is up, then give its sprite the priority of the layer it is on and
 * animate it (also on the frame it is freed). */
void step_moving_object(u32 object) {
    object = (uintptr_t)call_object_updateMovementAngle(G(OverworldMapObject, object));

    if (LDS16(object + MOVING_OBJECT_FRAMES_LEFT) <= 0)
        object = (uintptr_t)call_FreeOverworldMapObject_ow_stepMovingObjectAndFreeAtEnd_80A8A50(G(OverworldMapObject, object)).r5;

    call_applyLayerEffectToOWObject_8035694_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50 layer =
        call_applyLayerEffectToOWObject_8035694_ow_stepMovingObjectAndFreeAtEnd_80A8A50(object + MOVING_OBJECT_COORDS);

    call_sprite_setPriority_8002E14_ow_stepMovingObjectAndFreeAtEnd_80A8A50(layer.r0, layer.r5);
    call_sprite_update_ow_stepMovingObjectAndFreeAtEnd_80A8A50(layer.r5);
}

/* ow_stepMovingObjectAndFreeAtEnd_80A8A50(r5 = object); r2, r10, r11 are left by the callees */
Next ow_stepMovingObjectAndFreeAtEnd_80A8A50(void) {
    step_moving_object(R5);
    RETURN_TO_CALLER();
}

/* ── ow_freeMovingObjectState_80A8A74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_freeMovingObjectState_80A8A74;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_freeMovingObjectState_80A8A74 call_FreeOverworldMapObject_ow_freeMovingObjectState_80A8A74(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_freeMovingObjectState_80A8A74){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_freeMovingObjectState_80A8A74: tail-style pass-through to FreeOverworldMapObject.
 * The callee's results (r0-r3 and the N/Z/C/V flags) are left in place by the call,
 * and the callee preserves r4-r7, so this function computes nothing of its own. */
void free_moving_object_state(OverworldMapObject *r5) {
    call_FreeOverworldMapObject_ow_freeMovingObjectState_80A8A74(r5);
}

/* ow_freeMovingObjectState_80A8A74 (080A8A74): r5 -> FreeOverworldMapObject; returns to caller. */
Next ow_freeMovingObjectState_80A8A74(void) {
    free_moving_object_state(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateMovementAngle ── */
/* Advance the object one frame along its heading and tick its movement timer.
 * Param1 is the heading angle, Param2 the speed, and the halfword at Param3
 * the number of movement frames remaining. X and Y are fixed-point. */
void update_movement_angle(OverworldMapObject *object) {
    /* the shared interface passes the object's address as a number */
    OverworldMapObject *mover = object;
    s32 sine = (s16)math_sinTable[mover->Param1];
    s32 cosine = math_cosTable[mover->Param1];
    u32 speed = mover->Param2;

    /* X follows the sine, Y follows the cosine */
    u32 step_x = (sine * speed) << 6;
    u32 step_y = (cosine * speed) << 6;

    mover->X += step_x;
    mover->Y += step_y;

    /* count down, but never take the timer below zero */
    s16 *timer = (s16 *)&mover->Param3;
    s32 frames_left = *timer;
    if (frames_left >= 1)
        *timer = frames_left - 1;
}

/* object_updateMovementAngle(r5 = object) */
Next object_updateMovementAngle(void) {
    update_movement_angle(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowUpdateObjectFromRecord_80A8AB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u8 *r0; u32 r4; Rec_update_cybercrow_obj *r5; u32 r6; } call_ow_cybercrowGetCrowRecord_result;
/* register form: generated wrapper: ow_cybercrowGetCrowRecord has no typed C interface yet */
static inline call_ow_cybercrowGetCrowRecord_result call_ow_cybercrowGetCrowRecord(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_cybercrowGetCrowRecord);
    return (call_ow_cybercrowGetCrowRecord_result){ G(u8, R0), R4, G(Rec_update_cybercrow_obj, R5), R6 };
}

/* Call one of the CyberCrow state handlers through its code address.
 * r1 and r2 hold what the original has there at the call (the state's table offset and the
 * crow's third position word). r7 holds the crow record, as in the original, and is put back
 * afterwards because this function preserves it. */
static void call_cybercrow_state_handler(u32 handler, u32 state, u32 pos_z, u32 record) { /* register form: calls through a guest code address (noted by the tool) */
    u32 saved_r7 = R7;
    R0 = handler;
    R1 = state;
    R2 = pos_z;
    R7 = record;
    GUEST_CALL_ADDR(handler);
    R7 = saved_r7;
}

/* Update one overworld CyberCrow: load its position from the crow record into the object,
 * run the handler for its current state, then save the position back to the record.
 * Returns the final third position word, which the original leaves in r2. */
static u32 update_cybercrow(OverworldMapObject *object) {
    call_ow_cybercrowGetCrowRecord_result crow = call_ow_cybercrowGetCrowRecord(object->Param1);
    u32 record = (uintptr_t)crow.r0;
    Rec_update_cybercrow_obj *obj = crow.r5;

    u32 x = LD32(record + 8);
    u32 y = LD32(record + 0xC);
    u32 z = LD32(record + 0x10);
    obj->unk_0C = x;
    obj->unk_10 = y;
    obj->unk_14 = z;

    /* the state byte is a byte offset into the handler table */
    u32 state = obj->unk_08;
    call_cybercrow_state_handler(off_80A8AE8[state / sizeof(*off_80A8AE8)], state, z, record);

    x = obj->unk_0C;
    y = obj->unk_10;
    z = obj->unk_14;
    ST32(record + 8, x);
    ST32(record + 0xC, y);
    ST32(record + 0x10, z);
    return z;
}

/* ow_cybercrowUpdateObjectFromRecord_80A8AB4(r5 = CyberCrow object) */
Next ow_cybercrowUpdateObjectFromRecord_80A8AB4(void) {
    R2 = update_cybercrow(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowInitObject_80A8AF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_sub_80A8AF4(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

u32 dir_to_anim_index(BattleObject *object_addr);
/* generated wrapper: sprite_dirToAnimIndex calls its typed function dir_to_anim_index directly (C values, no guest registers) */
static inline u32 call_sprite_dirToAnimIndex_sub_80A8AF4(BattleObject *object_addr) {
    return dir_to_anim_index(object_addr);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A8AF4(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sub_80A8AF4(ObjectHeader *object) {
    return load_sprite_animation_data_sprite_loadAnimationData(object).sum;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A8AF4(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void dispatch_cybercrow_behavior(ObjectHeader *cybercrow, u32 arg4, u32 obj, u32 arg6, u32 arg7, u32 ctx2, OverworldMapObject *crow, u8 *activeFlagAddr_addr);
/* generated wrapper: ow_cybercrowDispatchBehavior_80A8B2C calls its typed function dispatch_cybercrow_behavior directly (C values, no guest registers) */
static inline void call_ow_cybercrowDispatchBehavior_80A8B2C(u32 ctx2, u32 arg4, u32 r5, u32 arg6, u32 r7) {
    dispatch_cybercrow_behavior(G(ObjectHeader, r7), arg4, r5, arg6, r7, ctx2, G(OverworldMapObject, r5), (u8 *)(uintptr_t)r7);
}

enum {
    CROW_INITIAL_FLAGS = 3,
    CROW_INITIAL_STATE = 4,
    CROW_INITIAL_TIMER = 0
};

/* sprite_load arguments for the Cybercrow's sprite */
enum {
    CROW_SPRITE_LOAD_MODE = 0x80,
    CROW_SPRITE_CATEGORY  = 0x1C,
    CROW_SPRITE_INDEX     = 0x66
};

/* Values the initialisation hands back to its caller */

/* Initialise the overworld Cybercrow: load its sprite, face it the right way
 * without a shadow, then run its behaviour for the first time.
 * The two context values and the behaviour object are read by the callees. */
CybercrowInitResult init_cybercrow(u32 caller_context, OverworldMapObject *crow, u32 dispatch_context,
                                          BattleObject *behavior) {
    ObjectHeader *crow_header = (ObjectHeader *)crow;

    crow->Flags = CROW_INITIAL_FLAGS;

    call_sprite_load_sub_80A8AF4(CROW_SPRITE_LOAD_MODE, CROW_SPRITE_CATEGORY, CROW_SPRITE_INDEX, crow_header);

    u32 anim_index = call_sprite_dirToAnimIndex_sub_80A8AF4(behavior);
    crow->Param4 = anim_index;
    call_sprite_setAnimation_sub_80A8AF4(anim_index, crow_header);

    /* the dispatcher receives the sum left by the animation data load */
    u32 anim_data_sum = call_sprite_loadAnimationData_sub_80A8AF4(crow_header);
    call_sprite_noShadow_sub_80A8AF4(crow_header);

    crow->Timer = CROW_INITIAL_TIMER;
    crow->CurState = CROW_INITIAL_STATE;

    call_ow_cybercrowDispatchBehavior_80A8B2C(anim_data_sum, caller_context, (uintptr_t)crow, dispatch_context,
                                              (uintptr_t)behavior);

    CybercrowInitResult result = { caller_context, (uintptr_t)behavior };
    return result;
}

/* ow_cybercrowInitObject_80A8AF4(r4, r5 = Cybercrow object, r6, r7) */
Next ow_cybercrowInitObject_80A8AF4(void) {
    CybercrowInitResult result = init_cybercrow(R4, G(OverworldMapObject, R5), R6, G(BattleObject, R7));
    R4 = result.callerContext;
    R7 = result.behaviorAddr;
    RETURN_TO_CALLER();
}

/* ── ow_freeCybercrowObject_80A8B24 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free the Cybercrow overworld map object. Returns the sprite offset or flag bit
 * mask that the release leaves behind, which callers of this function receive. */
u32 free_cybercrow_map_object(OverworldMapObject *map_object) {
    UnscalableResult freed = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
    return freed.offset_or_mask;
}

/* ow_freeCybercrowObject_80A8B24(r5 = map object) -> r3 */
Next ow_freeCybercrowObject_80A8B24(void) {
    R3 = free_cybercrow_map_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowDispatchBehavior_80A8B2C ── */
/* the handlers of off_80A8B40 (typed functions, called directly) */
void update_cybercrow_orbit(u32 r4, u32 obj, u32 r6, u32 r7);
CybercrowStepResult cybercrow_step(u32 ctx2, u32 ctx4, u32 obj, u32 ctx6, u32 state);
void update_cybercrow_sub_80A8C08(u32 r4, OverworldMapObject *crow, u32 r6, u8 *activeFlagAddr_addr);
/* Selectors of off_80A8B40 (a byte offset; the ROM words, in order: 0x080a8b4d, 0x080a8bbd, 0x080a8c09). */
enum {
    RUN_OBJECT_CYBERCROW_ORBIT_UPDATE = 0,
    RUN_SUB_80A8BBC = 4,
    RUN_OW_CYBERCROW_ORBIT_AND_HOVER_STEP_80A8C08 = 8,
};

/* Run the cybercrow's current behaviour. Byte 1 of its object header is the behaviour,
 * stored as a byte offset into the handler table (orbit update and two others). */
void dispatch_cybercrow_behavior(ObjectHeader *cybercrow, u32 arg4, u32 obj, u32 arg6, u32 arg7, u32 ctx2, OverworldMapObject *crow, u8 *activeFlagAddr_addr) {
    u32 behaviorOffset = cybercrow->Index;
    /* ROM table of cybercrow behaviour handler addresses, indexed by byte offset */

    switch (behaviorOffset) {
    case RUN_OBJECT_CYBERCROW_ORBIT_UPDATE:
        update_cybercrow_orbit(arg4, obj, arg6, arg7);
        break;
    case RUN_SUB_80A8BBC:
        cybercrow_step(ctx2, arg4, obj, arg6, arg7);
        break;
    case RUN_OW_CYBERCROW_ORBIT_AND_HOVER_STEP_80A8C08:
        update_cybercrow_sub_80A8C08(arg4, crow, arg6, activeFlagAddr_addr);
        break;
    default:   /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf000b5f0) */
        break;
    }
}

/* ow_cybercrowDispatchBehavior_80A8B2C(r7 = cybercrow object); r2, r4-r6 and r10 pass to the handler */
Next ow_cybercrowDispatchBehavior_80A8B2C(void) {
    dispatch_cybercrow_behavior(G(ObjectHeader, R7), R4, R5, R6, R7, R2, G(OverworldMapObject, R5), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── object_cybercrowOrbitUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; bool z, n; } call_ow_cybercrowIsUpdateBlocked_80A8DF0_result;
/* register form: generated wrapper: ow_cybercrowIsUpdateBlocked_80A8DF0 has no typed C interface yet */
static inline call_ow_cybercrowIsUpdateBlocked_80A8DF0_result call_ow_cybercrowIsUpdateBlocked_80A8DF0(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ow_cybercrowIsUpdateBlocked_80A8DF0);
    return (call_ow_cybercrowIsUpdateBlocked_80A8DF0_result){ R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5, r7, r10; } call_npc_triggerCutscene_result;
/* register form: generated wrapper: npc_triggerCutscene has no typed C interface yet */
static inline call_npc_triggerCutscene_result call_npc_triggerCutscene(u32 r2, u32 r4, u32 r5, u32 r6, u32 r7) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(npc_triggerCutscene);
    return (call_npc_triggerCutscene_result){ R5, R7, R10 };
}

typedef struct { u32 r5, r7; } call_ow_cybercrowCountdownWhileNearPlayer_80A8D42_result;
/* register form: generated wrapper: ow_cybercrowCountdownWhileNearPlayer_80A8D42 has no typed C interface yet */
static inline call_ow_cybercrowCountdownWhileNearPlayer_80A8D42_result call_ow_cybercrowCountdownWhileNearPlayer_80A8D42(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ow_cybercrowCountdownWhileNearPlayer_80A8D42);
    return (call_ow_cybercrowCountdownWhileNearPlayer_80A8D42_result){ R5, R7 };
}

typedef struct { u32 r5, r7; } call_sub_80A8CCC_result;
/* register form: generated wrapper: ow_cybercrowWobbleHeadingTick_80A8CCC has no typed C interface yet */
static inline call_sub_80A8CCC_result call_sub_80A8CCC(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ow_cybercrowWobbleHeadingTick_80A8CCC);
    return (call_sub_80A8CCC_result){ R5, R7 };
}

AngleStep step_angle_toward_target(s32 maxStep, Rec_step_angle_toward_target_mover *mover, Rec_step_angle_toward_target_state *state);
typedef struct { u32 angle; u32 mover; } call_ow_stepAngleTowardTarget_result;
/* generated wrapper: ow_stepAngleTowardTarget calls its typed function step_angle_toward_target directly (C values, no guest registers) */
static inline call_ow_stepAngleTowardTarget_result call_ow_stepAngleTowardTarget(u32 r0, u32 mover, u32 state) {
    AngleStep result = step_angle_toward_target((s32)r0, G(Rec_step_angle_toward_target_mover, mover), G(Rec_step_angle_toward_target_state, state));
    return (call_ow_stepAngleTowardTarget_result){ result.angle, mover };
}

OWPlayerCoords read_ow_player_coords(void);
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline u32 call_ReadOWPlayerObjectCoords_object_cybercrowOrbitUpdate(void) {
    return read_ow_player_coords().z;
}

typedef struct { u32 r5, r7, r8, r9, r10, r11, r12; } call_ow_refreshObjectSpritePriority_result;
/* register form: generated wrapper: ow_refreshObjectSpritePriority has no typed C interface yet */
static inline call_ow_refreshObjectSpritePriority_result call_ow_refreshObjectSpritePriority(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_refreshObjectSpritePriority);
    return (call_ow_refreshObjectSpritePriority_result){ R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_sprite_dirToAnimIndex_result;
/* register form: generated wrapper: sprite_dirToAnimIndex has no typed C interface yet */
static inline call_sprite_dirToAnimIndex_result call_sprite_dirToAnimIndex(u32 r7) {
    R7 = r7;
    GUEST_CALL(sprite_dirToAnimIndex);
    return (call_sprite_dirToAnimIndex_result){ R0, R4, R5, R6, R7 };
}

void change_sprite_animation(u32 animation, BattleObject *object);
/* generated wrapper: sprite_changeAnimation calls its typed function change_sprite_animation directly (C values, no guest registers) */
static inline u32 call_sprite_changeAnimation(u32 animation, u32 object) {
    change_sprite_animation(animation, G(BattleObject, object));
    return object;
}

typedef struct { Rec_enqueue_object_interaction_area_object *r5; } call_ow_enqueueObjectInteractionArea_result;
/* register form: generated wrapper: ow_enqueueObjectInteractionArea has no typed C interface yet */
static inline call_ow_enqueueObjectInteractionArea_result call_ow_enqueueObjectInteractionArea(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_enqueueObjectInteractionArea);
    return (call_ow_enqueueObjectInteractionArea_result){ G(Rec_enqueue_object_interaction_area_object, R5) };
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline void call_sprite_update_object_cybercrowOrbitUpdate(u32 header) {
    sprite_update_frame(G(ObjectHeader, header));
}

/* Overworld object position fields (16.16 fixed point) */
enum {
    CROW_X = 0x0C,
    CROW_Y = 0x10,
    CROW_Z = 0x14
};

enum {
    CROW_ANGLE_STEP_PARAM = 0x85,      /* argument for ow_stepAngleTowardTarget */
    CROW_STEP_SPEED = 8,               /* multiplier for the cos/sin of the heading */
    CROW_HEIGHT_ABOVE_PLAYER = 0x14 << 16
};

/* Per-frame update of the Cybercrow: unless blocked, run its trigger and timers,
 * steer it around, hover it above the player's height and refresh its sprite.
 * The sprite is always advanced. */
void update_cybercrow_orbit(u32 r4, u32 obj, u32 r6, u32 r7) {
    call_ow_cybercrowIsUpdateBlocked_80A8DF0_result blocked =
        call_ow_cybercrowIsUpdateBlocked_80A8DF0(r4, obj, r6, r7);
    obj = blocked.r5;

    if (blocked.z) {
        call_npc_triggerCutscene_result cutscene =
            call_npc_triggerCutscene(blocked.r2, blocked.r4, blocked.r5, blocked.r6, blocked.r7);
        call_ow_cybercrowCountdownWhileNearPlayer_80A8D42_result countdown =
            call_ow_cybercrowCountdownWhileNearPlayer_80A8D42(cutscene.r5, cutscene.r7);
        call_sub_80A8CCC_result state = call_sub_80A8CCC(countdown.r5, countdown.r7);

        /* turn toward the target; the heading's integer part indexes the trig tables */
        call_ow_stepAngleTowardTarget_result heading =
            call_ow_stepAngleTowardTarget(CROW_ANGLE_STEP_PARAM, state.r5, state.r7);
        u32 table_offset = ((heading.angle >> 8) & 0xFF) * 2;
        s32 cos_value = math_cosTable[table_offset / sizeof(*math_cosTable)];
        s32 sin_value = (s16)math_sinTable[table_offset / sizeof(*math_sinTable)];
        u32 step_x = (cos_value * CROW_STEP_SPEED) << 5;
        u32 step_y = (sin_value * CROW_STEP_SPEED) << 5;
        obj = heading.mover;

        ST32(obj + CROW_X, LD32(obj + CROW_X) - step_x);
        ST32(obj + CROW_Y, LD32(obj + CROW_Y) - step_y);

        /* keep a fixed height above the player */
        u32 player = call_ReadOWPlayerObjectCoords_object_cybercrowOrbitUpdate();
        ST32(obj + CROW_Z, CROW_HEIGHT_ABOVE_PLAYER + player);

        /* face the direction of travel */
        call_ow_refreshObjectSpritePriority_result priority =
            call_ow_refreshObjectSpritePriority(obj);
        call_sprite_dirToAnimIndex_result anim = call_sprite_dirToAnimIndex(priority.r7);
        u32 changed =
            call_sprite_changeAnimation(anim.r0, anim.r5);
        obj = (u32)(uintptr_t)call_ow_enqueueObjectInteractionArea(changed).r5;
    }

    call_sprite_update_object_cybercrowOrbitUpdate(obj);
}

Next object_cybercrowOrbitUpdate(void) {
    update_cybercrow_orbit(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowTurnUntilAligned_80A8BBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; bool z, n; } call_ow_cybercrowIsUpdateBlocked_80A8DF0_result_sub_80A8BBC;
/* register form: generated wrapper: ow_cybercrowIsUpdateBlocked_80A8DF0 has no typed C interface yet */
static inline call_ow_cybercrowIsUpdateBlocked_80A8DF0_result_sub_80A8BBC call_ow_cybercrowIsUpdateBlocked_80A8DF0_sub_80A8BBC(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ow_cybercrowIsUpdateBlocked_80A8DF0);
    return (call_ow_cybercrowIsUpdateBlocked_80A8DF0_result_sub_80A8BBC){ R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5, r7, r10; } call_npc_triggerCutscene_result_sub_80A8BBC;
/* register form: generated wrapper: npc_triggerCutscene has no typed C interface yet */
static inline call_npc_triggerCutscene_result_sub_80A8BBC call_npc_triggerCutscene_sub_80A8BBC(u32 r2, u32 r4, u32 r5, u32 r6, u32 r7) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(npc_triggerCutscene);
    return (call_npc_triggerCutscene_result_sub_80A8BBC){ R5, R7, R10 };
}

AngleStep step_angle_toward_target(s32 maxStep, Rec_step_angle_toward_target_mover *mover, Rec_step_angle_toward_target_state *state);
typedef struct { u32 step; u32 mover; u32 state; } call_ow_stepAngleTowardTarget_result_sub_80A8BBC;
/* generated wrapper: ow_stepAngleTowardTarget calls its typed function step_angle_toward_target directly (C values, no guest registers) */
static inline call_ow_stepAngleTowardTarget_result_sub_80A8BBC call_ow_stepAngleTowardTarget_sub_80A8BBC(u32 r0, u32 mover, u32 state) {
    AngleStep result = step_angle_toward_target((s32)r0, G(Rec_step_angle_toward_target_mover, mover), G(Rec_step_angle_toward_target_state, state));
    return (call_ow_stepAngleTowardTarget_result_sub_80A8BBC){ result.step, mover, state };
}

typedef struct { u32 r4, r5, r7; } call_init_setRandomTimer_result_sub_80A8BBC;
/* register form: generated wrapper: init_setRandomTimer has no typed C interface yet */
static inline call_init_setRandomTimer_result_sub_80A8BBC call_init_setRandomTimer_sub_80A8BBC(u32 r0) {
    R0 = r0;
    GUEST_CALL(init_setRandomTimer);
    return (call_init_setRandomTimer_result_sub_80A8BBC){ R4, R5, R7 };
}

typedef struct { u32 r4, r5, r7; } call_ow_cybercrowRearmRandomCountdown_8143220_result;
/* register form: generated wrapper: ow_cybercrowRearmRandomCountdown_8143220 has no typed C interface yet */
static inline call_ow_cybercrowRearmRandomCountdown_8143220_result call_ow_cybercrowRearmRandomCountdown_8143220(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_cybercrowRearmRandomCountdown_8143220);
    return (call_ow_cybercrowRearmRandomCountdown_8143220_result){ R4, R5, R7 };
}

typedef struct { u32 r5, r7, r8, r9, r10, r11, r12; } call_ow_refreshObjectSpritePriority_result_sub_80A8BBC;
/* register form: generated wrapper: ow_refreshObjectSpritePriority has no typed C interface yet */
static inline call_ow_refreshObjectSpritePriority_result_sub_80A8BBC call_ow_refreshObjectSpritePriority_sub_80A8BBC(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_refreshObjectSpritePriority);
    return (call_ow_refreshObjectSpritePriority_result_sub_80A8BBC){ R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_sprite_dirToAnimIndex_result_sub_80A8BBC;
/* register form: generated wrapper: sprite_dirToAnimIndex has no typed C interface yet */
static inline call_sprite_dirToAnimIndex_result_sub_80A8BBC call_sprite_dirToAnimIndex_sub_80A8BBC(u32 r7) {
    R7 = r7;
    GUEST_CALL(sprite_dirToAnimIndex);
    return (call_sprite_dirToAnimIndex_result_sub_80A8BBC){ R0, R4, R5, R6, R7 };
}

void change_sprite_animation(u32 animation, BattleObject *object);
/* generated wrapper: sprite_changeAnimation calls its typed function change_sprite_animation directly (C values, no guest registers) */
static inline u32 call_sprite_changeAnimation_sub_80A8BBC(u32 animation, u32 object) {
    change_sprite_animation(animation, G(BattleObject, object));
    return object;
}

Rec_enqueue_object_interaction_area_object *enqueue_object_interaction_area(Rec_enqueue_object_interaction_area_object *object);
/* generated wrapper: ow_enqueueObjectInteractionArea calls its typed function enqueue_object_interaction_area directly (C values, no guest registers) */
static inline Rec_enqueue_object_interaction_area_object *call_ow_enqueueObjectInteractionArea_sub_80A8BBC(Rec_enqueue_object_interaction_area_object *object) {
    return enqueue_object_interaction_area(object);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
typedef struct { u32 value; u32 value2; u32 value3; u32 value4; } call_sprite_update_result_sub_80A8BBC;
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline call_sprite_update_result_sub_80A8BBC call_sprite_update_sub_80A8BBC(u32 header) {
    SpriteUpdateResult result = sprite_update_frame(G(ObjectHeader, header));
    return (call_sprite_update_result_sub_80A8BBC){ result.r0, result.r1, result.r2, result.r3 };
}

/* Turn limit from the literal at off_80A8C04: the turn step is compared against it after << 8. */
#define CYBERCROW_TURN_LIMIT 0x400

/* sprite_update's r0-r3, plus r4-r7 as the caller passed them in (the original's pop restores them). */

/* True when |turnStep << 8| is at most CYBERCROW_TURN_LIMIT, using a signed compare. */
static bool turn_is_within_limit(u32 turnStep) {
    u32 shifted = turnStep << 8;
    u32 magnitude = ((s32)shifted < 0) ? 0u - shifted : shifted;
    return (s32)magnitude <= CYBERCROW_TURN_LIMIT;
}

/* Per-frame step of one cybercrow object. obj (r5) is the object, state (r7) its sprite state.
 * When the update is not blocked: run the cutscene trigger, turn toward the target, re-arm the
 * random countdown if the turn is slow enough, then refresh the sprite and its animation.
 * sprite_update always runs last. */
CybercrowStepResult cybercrow_step(u32 ctx2, u32 ctx4, u32 obj, u32 ctx6, u32 state) {
    CybercrowStepResult out;
    const u32 keep4 = ctx4, keep5 = obj, keep6 = ctx6, keep7 = state;

    call_ow_cybercrowIsUpdateBlocked_80A8DF0_result_sub_80A8BBC check =
        call_ow_cybercrowIsUpdateBlocked_80A8DF0_sub_80A8BBC(ctx4, obj, ctx6, state);
    ctx2 = check.r2; ctx4 = check.r4; obj = check.r5; ctx6 = check.r6; state = check.r7;

    /* Z set means the update may run; the original's bne skips this block otherwise. */
    if (check.z) {
        call_npc_triggerCutscene_result_sub_80A8BBC cutscene =
            call_npc_triggerCutscene_sub_80A8BBC(ctx2, ctx4, obj, ctx6, state);
        obj = cutscene.r5; state = cutscene.r7;

        call_ow_stepAngleTowardTarget_result_sub_80A8BBC turn =
            call_ow_stepAngleTowardTarget_sub_80A8BBC(CYBERCROW_TURN_LIMIT, obj, state);
        obj = turn.mover; state = turn.state;

        /* Turn has settled: clear the state byte at +1 and re-arm the random countdown. */
        if (turn_is_within_limit(turn.step)) {
            ST8(state + 1, 0);
            call_init_setRandomTimer_result_sub_80A8BBC timer = call_init_setRandomTimer_sub_80A8BBC(LD8(obj + 4));
            ctx4 = timer.r4; obj = timer.r5; state = timer.r7;
            call_ow_cybercrowRearmRandomCountdown_8143220_result rearm =
                call_ow_cybercrowRearmRandomCountdown_8143220(LD8(obj + 4));
            ctx4 = rearm.r4; obj = rearm.r5; state = rearm.r7;
        }

        /* Refresh priority and animation for the sprite, and queue its interaction area. */
        call_ow_refreshObjectSpritePriority_result_sub_80A8BBC priority =
            call_ow_refreshObjectSpritePriority_sub_80A8BBC(obj);
        obj = priority.r5; state = priority.r7;

        call_sprite_dirToAnimIndex_result_sub_80A8BBC anim = call_sprite_dirToAnimIndex_sub_80A8BBC(state);
        ctx4 = anim.r4; obj = anim.r5; ctx6 = anim.r6; state = anim.r7;

        u32 changed = call_sprite_changeAnimation_sub_80A8BBC(anim.r0, obj);
        obj = changed;

        Rec_enqueue_object_interaction_area_object *queued =
            call_ow_enqueueObjectInteractionArea_sub_80A8BBC(G(Rec_enqueue_object_interaction_area_object, obj));
        obj = (u32)(uintptr_t)queued;
    }

    call_sprite_update_result_sub_80A8BBC update = call_sprite_update_sub_80A8BBC(obj);
    out.r0 = update.value; out.r1 = update.value2; out.r2 = update.value3; out.r3 = update.value4;
    out.r4 = keep4; out.r5 = keep5; out.r6 = keep6; out.r7 = keep7;
    return out;
}

/* ow_cybercrowTurnUntilAligned_80A8BBC(r2, r4, r5, r6, r7) -> r0-r3, r4-r7 unchanged.
 * Flags are not set here: the last flag-setting instruction is inside sprite_update,
 * and the wrapper leaves the flags it produced in place. */
Next ow_cybercrowTurnUntilAligned_80A8BBC(void) {
    CybercrowStepResult out = cybercrow_step(R2, R4, R5, R6, R7);
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R3 = out.r3;
    R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowOrbitAndHoverStep_80A8C08 ── */
u32 cybercrow_update_blocked_head(void);
AngleResult calc_angle(u32 first, u32 second);
OWPlayerCoords read_ow_player_coords(void);
SubEntryAttr read_sub_entry_attr(ObjectHeader *obj);
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
void refresh_object_sprite_priority(OverworldMapObject *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    CROW_FLEE_SPEED = 0x80,         /* scale applied to the heading's cosine/sine */
    CROW_HOVER_HEIGHT = 0x140000    /* height kept above the player (16.16 fixed point) */
};

/* Fly the cybercrow directly away from the overworld player. */
static void cybercrow_flee_from_player(OverworldMapObject *crow) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;

    /* heading from the player to the crow */
    u32 dy = crow->Y - player->Y;
    u32 dx = crow->X - player->X;
    u32 angle = calc_angle(dy, dx).angle & 0xFF;

    s32 cosine = math_cosTable[angle];
    s32 sine = (s16)math_sinTable[angle];
    u32 stepX = (cosine * CROW_FLEE_SPEED) << 5;
    u32 stepY = (sine * CROW_FLEE_SPEED) << 5;

    crow->X += stepX;
    crow->Y += stepY;
}

/* Per-frame update of a fleeing cybercrow. Unless updates are blocked, move it, and free the
 * object (clearing its active byte) when its hidden-flag check finds the flag clear. The sprite is
 * animated either way. */
void update_cybercrow_sub_80A8C08(u32 unused_first, OverworldMapObject *crow, u32 unused_third, u8 *activeFlagAddr_addr) {
    (void)unused_first;
    (void)unused_third;

    if (cybercrow_update_blocked_head() == 0) {
        cybercrow_flee_from_player(crow);

        crow->Z = CROW_HOVER_HEIGHT + read_ow_player_coords().z;

        if (read_sub_entry_attr((ObjectHeader *)crow).hidden == 0) {
            *activeFlagAddr_addr = 0;
            free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)crow);
        }
        refresh_object_sprite_priority(crow);
    }
    sprite_update_frame((ObjectHeader *)crow);
}

/* ow_cybercrowOrbitAndHoverStep_80A8C08(r5 = crow object, r7 = its active byte, r10 = toolkit) */
Next ow_cybercrowOrbitAndHoverStep_80A8C08(void) {
    update_cybercrow_sub_80A8C08(R4, G(OverworldMapObject, R5), R6, G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_dirToAnimIndex ── */
/* Angle rounding and quadrant mask for the facing-direction conversion. */
enum {
    ANGLE_ROUNDING_BIAS = 0x20,   /* half a quarter turn (64 steps / 2): rounds to nearest quadrant */
    DIRECTION_QUADRANT_MASK = 3   /* four quadrants per turn */
};

/* Pick one of the four directional animations for a sprite.
 * The halfword at +4 of the object is its angle (high byte: 256 steps per turn).
 * The angle is rounded to the nearest quarter turn, and the ROM table maps
 * that quadrant to an animation index (2, 3, 0, 1). */
u32 dir_to_anim_index(BattleObject *object) {
    /* The angle is the high byte of the halfword at oBattleObject_Params (+4). */
    u32 angle = (object->Params & 0xFFFF) >> 8;
    u32 quadrant = ((angle + ANGLE_ROUNDING_BIAS) >> 6) & DIRECTION_QUADRANT_MASK;

    return dword_80A8C94[quadrant];
}

/* sprite_dirToAnimIndex(r7 = object) -> r0 = animation index */
Next sprite_dirToAnimIndex(void) {
    R0 = dir_to_anim_index(G(BattleObject, R7));
    RETURN_TO_CALLER();
}

/* ── ow_refreshObjectSpritePriority ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result_ow_refreshObjectSpritePriority;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_ow_refreshObjectSpritePriority call_checkZCoordModifiers_8031612_ow_refreshObjectSpritePriority(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_ow_refreshObjectSpritePriority){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_ow_refreshObjectSpritePriority;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_ow_refreshObjectSpritePriority call_applyLayerEffectToOWObject_8035694_ow_refreshObjectSpritePriority(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_ow_refreshObjectSpritePriority){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_ow_refreshObjectSpritePriority;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_ow_refreshObjectSpritePriority call_sprite_setPriority_8002E14_ow_refreshObjectSpritePriority(u32 r0, OverworldMapObject *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, (ObjectHeader *)r5);
    return (call_sprite_setPriority_8002E14_result_ow_refreshObjectSpritePriority){ result.priorityMask };
}

/* Recompute an overworld object's sprite priority from the layer it stands on.
 * The word at +0x14 is swapped out temporarily so the layer effect is applied using the
 * height found by the Z-coordinate modifier check, then the original value is restored. */
void refresh_object_sprite_priority(OverworldMapObject *object) {
    u32 coords = (uintptr_t)object + 0xC;
    u32 saved_z = object->Z;

    u32 modified_z = call_checkZCoordModifiers_8031612_ow_refreshObjectSpritePriority(coords).r0;
    object->Z = modified_z << 16;

    u32 priority = call_applyLayerEffectToOWObject_8035694_ow_refreshObjectSpritePriority(coords).r0;
    object->Z = saved_z;

    call_sprite_setPriority_8002E14_ow_refreshObjectSpritePriority(priority, object);
}

/* ow_refreshObjectSpritePriority(r5 = overworld object) */
Next ow_refreshObjectSpritePriority(void) {
    refresh_object_sprite_priority(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_changeAnimation ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_changeAnimation(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sprite_changeAnimation(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
}

/* Switch the object's sprite to `animation`, unless it is already the current one
 * (so a running animation is not restarted). Param4 remembers which animation
 * the object last switched to. */
void change_sprite_animation(u32 animation, BattleObject *object) {
    if (animation == object->Param4)
        return;

    object->Param4 = animation;
    call_sprite_setAnimation_sprite_changeAnimation(animation, (uintptr_t)object);
    call_sprite_loadAnimationData_sprite_changeAnimation((uintptr_t)object);
}

/* sprite_changeAnimation(r0 = animation, r5 = object); r5 is left unchanged */
Next sprite_changeAnimation(void) {
    change_sprite_animation(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowWobbleHeadingTick_80A8CCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r7; } call_GetRNG_result_sub_80A8CCC;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_sub_80A8CCC call_GetRNG_sub_80A8CCC(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_sub_80A8CCC){ R0, R2, R3, R7 };
}

/* register form: generated wrapper: ow_cybercrowRearmRandomCountdown_8143220 has no typed C interface yet */
static inline void call_sub_8143220_sub_80A8CCC(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_cybercrowRearmRandomCountdown_8143220);
}

enum {
    SWI_DIV = 6,
    STATE_COUNTDOWN = 2,  /* effect state in which the timer runs */
    JITTER_RANGE = 0x60,
};

/* BIOS Div, keeping only the signed remainder. */
static u32 bios_div_remainder_sub_80A8CCC(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc SWI_DIV) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(SWI_DIV);
    return R1;
}

/* A random offset of up to 0x5F whole units (8.8 fixed point), in either direction. */
static u32 random_jitter(void) {
    u32 magnitude = bios_div_remainder_sub_80A8CCC(call_GetRNG_sub_80A8CCC().r0, JITTER_RANGE) << 8;

    /* Half of the 8 possible rolls flip the direction. */
    if ((call_GetRNG_sub_80A8CCC().r0 & 7) < 4)
        return 0 - magnitude;
    return magnitude;
}

/* Effect update. While in the countdown state, wait for the timer to run out,
 * then shift the effect's value at +4 by a random amount. Outside the wait,
 * call ow_cybercrowRearmRandomCountdown_8143220 with the object's byte at +4. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void update_jittering_effect_inner(OverworldMapObject *object, Rec_update_jittering_effect_effect *effect) {
    if (effect->unk_00 == STATE_COUNTDOWN) {
        s32 timer = effect->unk_02 - 1;
        effect->unk_02 = timer;
        if (timer > 0)
            return;

        u32 jitter = random_jitter();
        effect->unk_04 = effect->unk_04 + jitter;
    }

    call_sub_8143220_sub_80A8CCC(object->Param1);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_jittering_effect(OverworldMapObject *object, Rec_update_jittering_effect_effect *effect) {
    u32 kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R7 = (u32)(uintptr_t)effect;
    update_jittering_effect_inner(object, effect);
    R7 = kept_r7;
}

/* ow_cybercrowWobbleHeadingTick_80A8CCC(r5 = object, r7 = effect state) */
Next ow_cybercrowWobbleHeadingTick_80A8CCC(void) {
    update_jittering_effect(G(OverworldMapObject, R5), G(Rec_update_jittering_effect_effect, R7));
    RETURN_TO_CALLER();
}

/* ── ow_stepAngleTowardTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AngleResult calc_angle(u32 first, u32 second);
/* generated wrapper: calcAngle_800117C calls its typed function calc_angle directly (C values, no guest registers) */
static inline u32 call_calcAngle_800117C_ow_stepAngleTowardTarget(u32 first, u32 second) {
    return calc_angle(first, second).angle;
}

/* Overworld object fields: world position on the ground plane (fixed point). */
enum {
    OW_OBJECT_X = 0x1C,        /* player object */
    OW_OBJECT_Y = 0x20,
    OW_MOVER_X = 0x0C,         /* the object doing the turning (r5) */
    OW_MOVER_Y = 0x10,
    OW_MOVER_STATE_ANGLE = 0x04 /* u16 heading in the state block (r7), 8.8 fixed point */
};


/* Turn the object's heading toward the angle defined by its offset from the
 * overworld player, moving by at most maxStep per call. */
AngleStep step_angle_toward_target(s32 maxStep, Rec_step_angle_toward_target_mover *mover, Rec_step_angle_toward_target_state *state) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    u32 playerY = player->Y;
    u32 playerX = player->X;
    u32 dy = mover->unk_10 - playerY;
    u32 dx = mover->unk_0C - playerX;

    u32 targetAngle = call_calcAngle_800117C_ow_stepAngleTowardTarget(dy, dx) << 8;

    /* Signed 16-bit difference, so the turn takes the shorter way round. */
    s32 diff = (s16)(targetAngle - state->unk_04);

    s32 magnitude = diff < 0 ? -diff : diff;
    if (magnitude > maxStep)
        magnitude = maxStep;

    AngleStep result;
    result.step = diff < 0 ? 0u - magnitude : magnitude;
    result.angle = state->unk_04 + result.step;
    state->unk_04 = result.angle;
    return result;
}

/* ow_stepAngleTowardTarget(r0 = max step, r5 = object, r7 = state, r10 = toolkit)
 * -> r0 = new angle, r1 = applied step */
Next ow_stepAngleTowardTarget(void) {
    AngleStep result = step_angle_toward_target((s32)R0, G(Rec_step_angle_toward_target_mover, R5), G(Rec_step_angle_toward_target_state, R7));
    R0 = result.angle;
    R1 = result.step;
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowCountdownWhileNearPlayer_80A8D42 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hypot_fixed12(s32 x, s32 y);
/* generated wrapper: calc_hypotFixed12 calls its typed function hypot_fixed12 directly (C values, no guest registers) */
static inline u32 call_calc_hypotFixed12(u32 r0, u32 r1) {
    return hypot_fixed12((s32)r0, (s32)r1);
}

/* register form: generated wrapper: init_setRandomTimer has no typed C interface yet */
static inline void call_init_setRandomTimer_ow_cybercrowCountdownWhileNearPlayer_80A8D42(u32 r0) {
    R0 = r0;
    GUEST_CALL(init_setRandomTimer);
}

/* The countdown only runs while the player is closer than this (16.16 fixed point). */
#define CYBERCROW_PLAYER_RANGE (0x14 << 16)

enum {
    CROW_OBJ_TIMER_ARG = 0x04,    /* byte given to init_setRandomTimer */
    CROW_OBJ_X = 0x0C,
    CROW_OBJ_Y = 0x10,
    CROW_PLAYER_X = 0x1C,
    CROW_PLAYER_Y = 0x20,
    CROW_STATE_ACTION = 0x01,
    CROW_STATE_TIMER = 0x06,      /* u16 frames left */
    CROW_ACTION_TIMER_EXPIRED = 4,
};

/* While the overworld player is near the cybercrow, count its timer down and
 * switch to the next action when it runs out. If the player is out of range,
 * set a new random timer instead. */
void cybercrow_countdown_near_player(Rec_cybercrow_countdown_near_player_crow *crow, Rec_cybercrow_countdown_near_player_state *state) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    u32 player_y = player->Y;
    u32 player_x = player->X;
    u32 dy = crow->unk_10 - player_y;
    u32 dx = crow->unk_0C - player_x;
    s32 distance = call_calc_hypotFixed12(dy, dx);

    if (distance < CYBERCROW_PLAYER_RANGE) {
        s32 frames_left = (s32)state->unk_06 - 1;

        state->unk_06 = frames_left;
        if (frames_left <= 0)
            state->unk_01 = CROW_ACTION_TIMER_EXPIRED;
    } else {
        call_init_setRandomTimer_ow_cybercrowCountdownWhileNearPlayer_80A8D42(crow->unk_04);
    }
}

/* ow_cybercrowCountdownWhileNearPlayer_80A8D42(r5 = cybercrow object, r7 = its state, r10 = toolkit) */
Next ow_cybercrowCountdownWhileNearPlayer_80A8D42(void) {
    cybercrow_countdown_near_player(G(Rec_cybercrow_countdown_near_player_crow, R5), G(Rec_cybercrow_countdown_near_player_state, R7));
    RETURN_TO_CALLER();
}

/* ── ow_enqueueObjectInteractionArea ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InteractionAreaPacked create_ow_object_interaction_area(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags, u32 interactionFlagMask, u32 *interactionFlags);
/* generated wrapper: createOWObjectInteractionArea_80037ac calls its typed function create_ow_object_interaction_area directly (C values, no guest registers) */
static inline void call_createOWObjectInteractionArea_80037ac(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags, u32 interactionFlagMask, u32 interactionFlags) {
    create_ow_object_interaction_area(x, y, z, radiusAndReach, flags, interactionFlagMask, G(u32, interactionFlags));
}

/* Overworld object fields used here */
#define OBJECT_X_OFFSET            0x0C
#define OBJECT_Y_OFFSET            0x10
#define OBJECT_Z_OFFSET            0x14
#define OBJECT_AREA_VALUE_OFFSET   0x24

/* The area sits 20.0 (16.16 fixed point) below the object's Z */
#define AREA_Z_DROP                (0x14 << 16)
/* Size argument of the interaction area */
#define AREA_SIZE                  0x808

/* Register the object's interaction area for this frame, handing over the
 * address of its +0x24 word, then clear that word. Returns the object. */
Rec_enqueue_object_interaction_area_object *enqueue_object_interaction_area(Rec_enqueue_object_interaction_area_object *object) {
    u32 x = object->unk_0C;
    u32 y = object->unk_10;
    u32 z = object->unk_14 - AREA_Z_DROP;

    call_createOWObjectInteractionArea_80037ac(
        x, y, z, AREA_SIZE,
        OW_OBJECT_INTERACTION_AREA_FLAG_0x40000,
        OW_OBJECT_INTERACTION_AREA_FLAG_0x10000,
        (uintptr_t)object + OBJECT_AREA_VALUE_OFFSET);

    object->unk_24 = 0;
    return object;
}

/* ow_enqueueObjectInteractionArea(r5 = overworld object) -> r5 (unchanged) */
Next ow_enqueueObjectInteractionArea(void) {
    u32 saved_r4 = R4;   /* the call's arguments overwrite r4 and r6 */
    u32 saved_r6 = R6;
    R5 = (u32)(uintptr_t)enqueue_object_interaction_area(G(Rec_enqueue_object_interaction_area_object, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── npc_triggerCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; ObjectHeader *r5; bool z, n; } call_check_playerCanAdvanceForward_8034C36_result;
/* register form: generated wrapper: check_playerCanAdvanceForward_8034C36 has no typed C interface yet */
static inline call_check_playerCanAdvanceForward_8034C36_result call_check_playerCanAdvanceForward_8034C36(void) {
    GUEST_CALL(check_playerCanAdvanceForward_8034C36);
    return (call_check_playerCanAdvanceForward_8034C36_result){ R4, G(ObjectHeader, R5), ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool z, n; } call_checkSubEntryHiddenFlag_8002E04_result;
/* register form: generated wrapper: checkSubEntryHiddenFlag_8002E04 has no typed C interface yet */
static inline call_checkSubEntryHiddenFlag_8002E04_result call_checkSubEntryHiddenFlag_8002E04(u32 r5) {
    R5 = r5;
    GUEST_CALL(checkSubEntryHiddenFlag_8002E04);
    return (call_checkSubEntryHiddenFlag_8002E04_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r4, r5; } call_ow_crowLessonGetAreaIndex_8143088_result;
/* register form: generated wrapper: ow_crowLessonGetAreaIndex_8143088 has no typed C interface yet */
static inline call_ow_crowLessonGetAreaIndex_8143088_result call_ow_crowLessonGetAreaIndex_8143088(void) {
    GUEST_CALL(ow_crowLessonGetAreaIndex_8143088);
    return (call_ow_crowLessonGetAreaIndex_8143088_result){ R0, R4, R5 };
}

typedef struct { u32 r1, r2, r3, r5; } call_StartCutscene_result;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result call_StartCutscene_npc_triggerCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result){ R1, R2, R3, R5 };
}

typedef struct { u32 r2, r3, r4; Rec_PlaySoundEffect_result_npc_triggerCutscene_r5 *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_npc_triggerCutscene;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_npc_triggerCutscene call_PlaySoundEffect_npc_triggerCutscene(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_npc_triggerCutscene){ R2, R3, R4, G(Rec_PlaySoundEffect_result_npc_triggerCutscene_r5, R5), R6, R7, R10 };
}

typedef struct { u32 r4, r5, r7; } call_init_setRandomTimer_result;
/* register form: generated wrapper: init_setRandomTimer has no typed C interface yet */
static inline call_init_setRandomTimer_result call_init_setRandomTimer(u32 r0) {
    R0 = r0;
    GUEST_CALL(init_setRandomTimer);
    return (call_init_setRandomTimer_result){ R4, R5, R7 };
}

/* register form: generated wrapper: ow_cybercrowRearmRandomCountdown_8143220 has no typed C interface yet */
static inline void call_sub_8143220(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_cybercrowRearmRandomCountdown_8143220);
}

/* Sound played when the cutscene starts (0x23 + 0xFF) */
#define SOUND_TRIGGER_CUTSCENE 0x122
#define CUTSCENE_SCRIPT_808C315 0x808C315
#define NPC_CUTSCENE_FLAG 0x10000

/* register form: loc_80A8E0A is a branch target that shares this function's
 * stack frame and is expected to end with pop {r4-r7,pc}, so the frame has to
 * be on the guest stack when it runs.
 * NOTE: its body was not available for this conversion. The return through the
 * saved LR slot under GUEST_CALL is unverified and needs checking in testing. */
static void run_hidden_entry_path(u32 saved_r5, u32 saved_r7) {
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, saved_r5);
    ST32(SP + 8, R6);
    ST32(SP + 12, saved_r7);
    ST32(SP + 16, LR);
    GUEST_CALL(loc_80A8E0A);
}

/* If the player can advance into the object ahead, start its cutscene.
 * entry_r5 and entry_r7 are the caller's values, needed by the shared-frame path. */
static void trigger_npc_cutscene(u32 entry_r5, u32 entry_r7) {
    call_check_playerCanAdvanceForward_8034C36_result ahead =
        call_check_playerCanAdvanceForward_8034C36();
    if (ahead.z)
        return;

    u32 npc = (uintptr_t)ahead.r5;
    if (call_checkSubEntryHiddenFlag_8002E04(npc).z) {
        run_hidden_entry_path(entry_r5, entry_r7);
        return;
    }
    if (!(LD32(npc + 0x24) & NPC_CUTSCENE_FLAG))
        return;

    call_ow_crowLessonGetAreaIndex_8143088_result area =
        call_ow_crowLessonGetAreaIndex_8143088();
    call_StartCutscene_result cutscene =
        call_StartCutscene_npc_triggerCutscene(CUTSCENE_SCRIPT_808C315, area.r0);
    call_PlaySoundEffect_result_npc_triggerCutscene sound =
        call_PlaySoundEffect_npc_triggerCutscene(SOUND_TRIGGER_CUTSCENE, cutscene.r2);

    /* each callee hands back the object pointer in r5 */
    call_init_setRandomTimer_result timer =
        call_init_setRandomTimer(sound.r5->unk_04);
    call_sub_8143220(LD8(timer.r5 + 4));
}

Next npc_triggerCutscene(void) {
    u32 saved_r5 = R5;
    u32 saved_r7 = R7;
    trigger_npc_cutscene(saved_r5, saved_r7);
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowIsUpdateBlocked_80A8DF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result_ow_cybercrowIsUpdateBlocked_80A8DF0;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_ow_cybercrowIsUpdateBlocked_80A8DF0 call_chatbox_mask_eFlags2009F38_ow_cybercrowIsUpdateBlocked_80A8DF0(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_ow_cybercrowIsUpdateBlocked_80A8DF0){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result_ow_cybercrowIsUpdateBlocked_80A8DF0;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F70 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result_ow_cybercrowIsUpdateBlocked_80A8DF0 call_cutscene_checkOriginalCutsceneScriptPos_8036F70_ow_cybercrowIsUpdateBlocked_80A8DF0(u32 r0) {
    R0 = r0;
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F70);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result_ow_cybercrowIsUpdateBlocked_80A8DF0){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_IsCutsceneScriptNonNull_result;
/* register form: generated wrapper: IsCutsceneScriptNonNull has no typed C interface yet */
static inline call_IsCutsceneScriptNonNull_result call_IsCutsceneScriptNonNull_ow_cybercrowIsUpdateBlocked_80A8DF0(void) {
    GUEST_CALL(IsCutsceneScriptNonNull);
    return (call_IsCutsceneScriptNonNull_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_owPlayer_isBusyOrCutsceneActive_809E462_result;
/* register form: generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 has no typed C interface yet */
static inline call_owPlayer_isBusyOrCutsceneActive_809E462_result call_owPlayer_isBusyOrCutsceneActive_809E462_ow_cybercrowIsUpdateBlocked_80A8DF0(void) {
    GUEST_CALL(owPlayer_isBusyOrCutsceneActive_809E462);
    return (call_owPlayer_isBusyOrCutsceneActive_809E462_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_IsScreenFadeActive_result_ow_cybercrowIsUpdateBlocked_80A8DF0;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_ow_cybercrowIsUpdateBlocked_80A8DF0 call_IsScreenFadeActive_ow_cybercrowIsUpdateBlocked_80A8DF0(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_ow_cybercrowIsUpdateBlocked_80A8DF0){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Cybercrow update gate (080A8DF0). Returns 1 when the update is held back, else 0.
 * The shared tail takes the running "blocked" value, so the loc_80A8E0A entry
 * passes in the caller's r4. */

/* Shared tail (from loc_80A8E0A): a busy player or active cutscene keeps the block;
 * otherwise the block stays only while the screen fade is not active. */
static u32 cybercrow_block_tail(u32 blocked) {
    if (!call_owPlayer_isBusyOrCutsceneActive_809E462_ow_cybercrowIsUpdateBlocked_80A8DF0().z)
        return blocked;
    if (call_IsScreenFadeActive_ow_cybercrowIsUpdateBlocked_80A8DF0().z)
        return blocked;
    return 0;
}

/* Head of ow_cybercrowIsUpdateBlocked_80A8DF0: the chatbox flag 0x80 blocks outright,
 * and so does a cutscene script position check that fails together with a null script
 * check; otherwise the shared tail decides. */
u32 cybercrow_update_blocked_head(void) {
    const u32 blocked = 1;
    if (!call_chatbox_mask_eFlags2009F38_ow_cybercrowIsUpdateBlocked_80A8DF0(0x80).z)
        return blocked;
    if (call_cutscene_checkOriginalCutsceneScriptPos_8036F70_ow_cybercrowIsUpdateBlocked_80A8DF0(A_byte_808C2F0).z
        && !call_IsCutsceneScriptNonNull_ow_cybercrowIsUpdateBlocked_80A8DF0().z)
        return blocked;
    return cybercrow_block_tail(blocked);
}

Next ow_cybercrowIsUpdateBlocked_80A8DF0(void) {
    R0 = cybercrow_update_blocked_head();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

Next loc_80A8E0A(void) {
    R0 = cybercrow_block_tail(R4);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── owMapObject_weatherTornado_80A8E74 ── */
/* owMapObject_weatherTornado_80A8E74 — Mr. Weather comp tornado (map object type 0x1A).
 *
 * Pure state dispatcher: the object's state byte at +8 (0, 4, 8, 0xC) indexes a table
 * of Thumb handlers (init / active / caught / free-when-animation-ends) and the call
 * is a tail call — the push {lr} / pop {pc} pair makes the chosen handler return
 * straight to this map object's caller. The handler runs with:
 *   r5  = the map object,
 *   r6  = address of eWeatherCompState (its shared state variable),
 *   r10 = the caller's context value, passed through untouched.
 * Everything the handler leaves in r2-r5 and r8-r12 (plus r0/r1 and the flags) is
 * what the callers of this function observe, so those registers must flow through. */

/* register form: dispatch goes through a computed handler address, and it is a tail
 * call — the handler's register side effects (r2-r5, r8-r12) are this function's
 * outputs and cannot be expressed as a C return value. */
static void weather_tornado_dispatch(OverworldMapObject *object, u32 context) {
    R5 = (u32)(uintptr_t)object;
    R10 = context;
    R6 = A_eWeatherCompState;
    /* Handler = table entry selected by the object's state byte. */
    GUEST_CALL_ADDR(LD32(A_off_80A8E88 + LD8((u32)(uintptr_t)object + 8)));
}

Next owMapObject_weatherTornado_80A8E74(void) {
    weather_tornado_dispatch(G(OverworldMapObject, R5), R10);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_init_80A8E9C ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_owMapObject_weatherTornado_init_80A8E9C(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_owMapObject_weatherTornado_init_80A8E9C(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

void load_tornado_home(OverworldMapObject *obj);
/* generated wrapper: owMapObject_weatherTornado_loadHome_80A90B0 calls its typed function load_tornado_home directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_loadHome_80A90B0(u32 obj) {
    load_tornado_home(G(OverworldMapObject, obj));
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_weatherTornado_init_80A8E9C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 test_tornado_caught_flag(OverworldMapObject *map_object);
/* generated wrapper: owMapObject_weatherTornado_isCaught_80A91D4 calls its typed function test_tornado_caught_flag directly (C values, no guest registers) */
static inline bool call_owMapObject_weatherTornado_isCaught_80A91D4(u32 map_object) {
    u32 result = test_tornado_caught_flag(G(OverworldMapObject, map_object));
    return result == 0;
}

void restore_tornado_state(TornadoMapObject *object, TornadoSaveState *save);
/* generated wrapper: owMapObject_weatherTornado_restoreState_80A9268 calls its typed function restore_tornado_state directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_restoreState_80A9268(OverworldMapObject *object, u32 save) {
    restore_tornado_state(G(TornadoMapObject, (u32)(uintptr_t)object), G(TornadoSaveState, save));
}

void load_tornado_params(OverworldMapObject *obj);
/* generated wrapper: owMapObject_weatherTornado_loadParams_80A908C calls its typed function load_tornado_params directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_loadParams_80A908C(u32 obj) {
    load_tornado_params(G(OverworldMapObject, obj));
}

void tornado_active_logic(OverworldMapObject *obj, u32 data);
/* generated wrapper: owMapObject_weatherTornado_active_80A8F08 calls its typed function tornado_active_logic directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_active_80A8F08(u32 obj, u32 data) {
    tornado_active_logic(G(OverworldMapObject, obj), data);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(u32 object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 free_weather_tornado_map_object(OverworldMapObject *tornado);

enum {
    TORNADO_STATE_ACTIVE_owMapObject_weatherTornado_init_80A8E9C = 4,
    TORNADO_STATE_CAUGHT = 0xC,
    TORNADO_SPRITE_FLAGS = 0x80,        /* sprite_load arguments for the tornado sprite */
    TORNADO_SPRITE_CATEGORY = 0x1C,
    TORNADO_SPRITE_INDEX = 0x6C,
    TORNADO_ANIMATION_IDLE = 0x18
};

#define EVENT_BFB_PAGE   0xB
#define EVENT_BFB_OFFSET 0xFB   /* no named field: low byte of flag 0xBFB */

/* Initialize the weather-tornado overworld map object: load its sprite and
 * animation data, pick its draw layer, set its home position, then set up its
 * wandering state based on event flag BFB and whether the player already
 * caught it. leftover receives the priority bit mask, which the later steps may
 * replace, or the free routine's result if the tornado was already caught. */
static void owMapObject_weatherTornado_init_impl(OverworldMapObject *tornado, u32 save, ObjectHeader *header, OverworldNPCObject *state, u32 *leftover) {
    header->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);

    /* Load tornado sprite */
    load_object_sprite_sprite_load(TORNADO_SPRITE_FLAGS, TORNADO_SPRITE_CATEGORY, TORNADO_SPRITE_INDEX, header);

    /* Set animation */
    call_sprite_setAnimation_owMapObject_weatherTornado_init_80A8E9C(TORNADO_ANIMATION_IDLE, (uintptr_t)tornado);

    /* Load the animation sequence data and clear the shadow flag */
    load_sprite_animation_data_sprite_loadAnimationData(header);
    call_sprite_noShadow_owMapObject_weatherTornado_init_80A8E9C((uintptr_t)tornado);

    /* Pick the draw layer from the map coordinates and use it as the sprite priority */
    u32 layer = apply_layer_effect_to_ow_object((uintptr_t)&tornado->X);
    *leftover = set_sprite_priority_sprite_setPriority_8002E14(layer, header).priorityMask;

    /* Place the tornado at its saved home map coordinates */
    call_owMapObject_weatherTornado_loadHome_80A90B0((uintptr_t)tornado);

    if (call_TestEventFlagFromImmediate_owMapObject_weatherTornado_init_80A8E9C(EVENT_BFB_PAGE, EVENT_BFB_OFFSET)) {
        /* Flag BFB not set: tornado starts dormant */
        *(u8 *)&tornado->ExtraWord28 = 0;   /* only the low byte is written */
        state->CurAction = 0;
        tornado->MoveTimer = 1;
    } else if (call_owMapObject_weatherTornado_isCaught_80A91D4((uintptr_t)tornado)) {
        /* Not caught: restore its previously saved wandering state */
        call_owMapObject_weatherTornado_restoreState_80A9268(tornado, save);
    } else {
        /* Already caught: enter the caught state and free the object */
        state->CurState = TORNADO_STATE_CAUGHT;
        *leftover = free_weather_tornado_map_object(tornado);
        return;
    }

    /* Dormant / not-caught paths: load parameters, mark active, begin movement */
    call_owMapObject_weatherTornado_loadParams_80A908C((uintptr_t)tornado);
    state->CurState = TORNADO_STATE_ACTIVE_owMapObject_weatherTornado_init_80A8E9C;
    call_owMapObject_weatherTornado_active_80A8F08((uintptr_t)tornado, save);
}

/* owMapObject_weatherTornado_init_80A8E9C(r5 = obj, r6 = save block) -> r2, r5 */
Next owMapObject_weatherTornado_init_80A8E9C(void) {
    u32 object = R5;
    owMapObject_weatherTornado_init_impl(G(OverworldMapObject, object), R6, G(ObjectHeader, object), G(OverworldNPCObject, object), &R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_active_80A8F08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_weatherTornado_active_80A8F08(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_owMapObject_weatherTornado_caught_80A8FA0_result;
/* register form: generated wrapper: owMapObject_weatherTornado_caught_80A8FA0 has no typed C interface yet */
static inline call_owMapObject_weatherTornado_caught_80A8FA0_result call_owMapObject_weatherTornado_caught_80A8FA0(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(owMapObject_weatherTornado_caught_80A8FA0);
    return (call_owMapObject_weatherTornado_caught_80A8FA0_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result;
u32 cutscene_isAtOriginalScriptPos(u32 toolkit);
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F40 runs its typed function cutscene_isAtOriginalScriptPos directly (the adapter's statements, no GUEST_CALL) */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result call_cutscene_checkOriginalCutsceneScriptPos_8036F40(void) {
    R2 = cutscene_isAtOriginalScriptPos(R10);
    SET_FLAGS_NZ(R2);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result;
u32 cutscene_checkOriginalCutsceneScriptPos(void);
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F58 runs its typed function cutscene_checkOriginalCutsceneScriptPos directly (the adapter's statements, no GUEST_CALL) */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result call_cutscene_checkOriginalCutsceneScriptPos_8036F58(void) {
    R2 = cutscene_checkOriginalCutsceneScriptPos();
    SET_FLAGS_NZ(R2);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_owMapObject_weatherTornado_active_80A8F08(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { OverworldMapObject *r5; u32 r6, r8, r9, r10, r11, r12; } call_owMapObject_weatherTornado_moveOrPause_80A8F48_result;
void tornado_move_or_pause(OverworldMapObject *r5, u8 *r6, u32 r10);
/* register form: generated wrapper: owMapObject_weatherTornado_moveOrPause_80A8F48 runs its typed function tornado_move_or_pause directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_weatherTornado_moveOrPause_80A8F48_result call_owMapObject_weatherTornado_moveOrPause_80A8F48(OverworldMapObject *r5, u8 *r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = (u32)(uintptr_t)r6;
    tornado_move_or_pause(G(OverworldMapObject, R5), G(u8, R6), R10);
    return (call_owMapObject_weatherTornado_moveOrPause_80A8F48_result){ G(OverworldMapObject, R5), R6, R8, R9, R10, R11, R12 };
}

void tornado_check_hit_player(OverworldMapObject *object);
/* generated wrapper: owMapObject_weatherTornado_checkHitPlayer_80A91A4 calls its typed function tornado_check_hit_player directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_checkHitPlayer_80A91A4(u32 object) {
    tornado_check_hit_player(G(OverworldMapObject, object));
}

typedef struct { OverworldMapObject *r5; u32 r6, r8, r9, r10, r11, r12; } call_owMapObject_weatherTornado_setPriority_80A91F4_result;
void tornado_set_priority(ObjectHeader *obj);
/* register form: generated wrapper: owMapObject_weatherTornado_setPriority_80A91F4 runs its typed function tornado_set_priority directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_weatherTornado_setPriority_80A91F4_result call_owMapObject_weatherTornado_setPriority_80A91F4(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    tornado_set_priority(G(ObjectHeader, R5));
    return (call_owMapObject_weatherTornado_setPriority_80A91F4_result){ G(OverworldMapObject, R5), R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5; } call_sprite_update_result_owMapObject_weatherTornado_active_80A8F08;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_owMapObject_weatherTornado_active_80A8F08 call_sprite_update_owMapObject_weatherTornado_active_80A8F08(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_owMapObject_weatherTornado_active_80A8F08){ R3, R4, R5 };
}

typedef struct { u32 r2; } call_owMapObject_weatherTornado_saveState_80A9218_result;
u32 tornado_save_state(Rec_tornado_save_state_map_obj *map_obj, TornadoSaveBuffer *save_buf);
/* register form: generated wrapper: owMapObject_weatherTornado_saveState_80A9218 runs its typed function tornado_save_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_weatherTornado_saveState_80A9218_result call_owMapObject_weatherTornado_saveState_80A9218(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    R2 = tornado_save_state(G(Rec_tornado_save_state_map_obj, R5), G(TornadoSaveBuffer, R6));
    return (call_owMapObject_weatherTornado_saveState_80A9218_result){ R2 };
}

/* Event flag constants for TestEventFlagFromImmediate (group 0xB, index 0xEF). */
#define EVENT_BEF  0xBu
#define EVENT_BEF_INDEX 0xEFu

/* Chatbox/dialog mask flag that suppresses tornado movement while talking. */
#define CHATBOX_FLAG 0x80u

/* Tornado state byte written when the "tornado caught" event has fired. */
#define TORNADO_CAUGHT_STATE 8u

/* Advance the weather-tornado overworld object by one frame.
 * Dispatches between "caught" animation, cutscene/chatbox suppression,
 * and normal move-or-pause behavior, then refreshes sprite and state.
 *
 * obj  = pointer to the tornado's overworld map object (r5)
 * data = companion object / data pointer (r6)
 *
 * All guest output registers (r2, r3, r11, …) are left in place by the
 * last wrapper call in the sequence; this helper computes the values needed
 * for internal routing only. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void tornado_active_logic(OverworldMapObject *obj, u32 data) {
    u32 kept_r5 = R5, kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)obj;
    R6 = data;
    OverworldMapObject *cur_r5 = obj;
    u8 *cur_r6 = G(u8, data);

    /* If the "tornado caught before" event has fired, switch to caught state. */
    bool flag = call_TestEventFlagFromImmediate_owMapObject_weatherTornado_active_80A8F08(EVENT_BEF, EVENT_BEF_INDEX);
    if (!flag) {
        obj->CurState = TORNADO_CAUGHT_STATE;
        call_owMapObject_weatherTornado_caught_80A8FA0_result caught =
            call_owMapObject_weatherTornado_caught_80A8FA0((uintptr_t)cur_r5, (uintptr_t)cur_r6);
        cur_r5 = G(OverworldMapObject, caught.r5);
        cur_r6 = G(u8, caught.r6);
    } else {
        /* Not yet caught: suppress movement during a cutscene or chatbox. */
        call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result c1 =
            call_cutscene_checkOriginalCutsceneScriptPos_8036F40();
        if (c1.z) {
            call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result c2 =
                call_cutscene_checkOriginalCutsceneScriptPos_8036F58();
            if (c2.z) {
                bool chat =
                    call_chatbox_mask_eFlags2009F38_owMapObject_weatherTornado_active_80A8F08(CHATBOX_FLAG);
                if (chat) {
                    /* Free to animate: move or pause the tornado normally. */
                    call_owMapObject_weatherTornado_moveOrPause_80A8F48_result mp =
                        call_owMapObject_weatherTornado_moveOrPause_80A8F48(cur_r5, cur_r6);
                    cur_r5 = mp.r5;
                    cur_r6 = G(u8, mp.r6);
                    call_owMapObject_weatherTornado_checkHitPlayer_80A91A4((uintptr_t)cur_r5);
                }
            }
        }
    }

    /* Common frame-end: set draw priority, refresh sprite, persist state. */
    call_owMapObject_weatherTornado_setPriority_80A91F4_result sp =
        call_owMapObject_weatherTornado_setPriority_80A91F4(cur_r5);
    call_sprite_update_result_owMapObject_weatherTornado_active_80A8F08 su = call_sprite_update_owMapObject_weatherTornado_active_80A8F08(sp.r5);
    call_owMapObject_weatherTornado_saveState_80A9218(su.r5, sp.r6);
    R5 = kept_r5;
    R6 = kept_r6;
}

/* owMapObject_weatherTornado_active_80A8F08(r5 = obj, r6 = data, r10 = ambient) -> r2 r3 r11 */
Next owMapObject_weatherTornado_active_80A8F08(void) {
    tornado_active_logic(G(OverworldMapObject, R5), R6);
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
    if (--tornado->PauseTimer == 0)
        tornado->CurAction = 0;    /* phase: moving */
}

/* Advance one frame of the weather tornado: step along, check for obstacles,
 * re-pick a direction when blocked, and manage the short pause between moves.
 * The last argument is not used. */
void tornado_move_or_pause(OverworldMapObject *tornado, u8 *weather_table, u32 unused) {
    (void)unused;
    u32 phase = tornado->CurAction;

    /* Any non-zero phase is the pause between moves. */
    if (phase != 0) {
        tornado_pause_countdown(tornado);
        return;
    }

    if (--tornado->MoveTimer != 0) {
        /* Still moving: take a step, then test for collision. */
        step_tornado_position(tornado);
        if (!weather_tornado_is_blocked(tornado))
            return;

        /* Blocked: restart the move timer and choose a new direction. */
        tornado->MoveTimer = tornado->MoveTimerInit;
        repick_direction(tornado, weather_table);
        return;
    }

    /* Move finished: pick a fresh direction and decide whether to pause. */
    tornado->MoveTimer = tornado->MoveTimerInit;
    weather_tornado_pick_direction((Rec_weather_tornado_pick_direction_obj *)tornado, weather_table);
    if (tornado_pause_due((Rec_tornado_pause_due_obj *)tornado) == 0)
        return;

    /* Start the pause: enter the next phase, load the countdown and tick it once. */
    tornado->CurAction = phase + 1;
    tornado->PauseTimer = tornado->PauseTimerInit;
    tornado_pause_countdown(tornado);
}

/* owMapObject_weatherTornado_moveOrPause_80A8F48(r5 = tornado, r6 = weather table) */
Next owMapObject_weatherTornado_moveOrPause_80A8F48(void) {
    tornado_move_or_pause(G(OverworldMapObject, R5), G(u8, R6), 0);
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
void tornado_active_logic(OverworldMapObject *obj, u32 data);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    TORNADO_STATE_ACTIVE = 0x4,
    TORNADO_STATE_CAUGHT_ANIM = 0xC,
    TORNADO_ANIM_CAUGHT = 0x19,
    TORNADO_SOUND_CAUGHT = 0x160,
    TORNADO_EVENT_FLAG = 0xBEF   /* EVENT_BEF */
};

/* Weather tornado map object, "caught" state.
 * Once the tornado is caught, switch to its caught animation (no shadow), play the
 * sound and move on to waiting for the animation to end. Otherwise, go back to the
 * active state unless the tornado's event flag is set.
 * The sprite is updated on every path; returns the result of that update. */
SpriteUpdateResult weather_tornado_caught(OverworldMapObject *tornado, u32 data) {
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
        EventFlagByte flag = story_flag_test_from_immediate(TORNADO_EVENT_FLAG >> 8,
                                                            TORNADO_EVENT_FLAG & 0xFF);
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
    R2 = weather_tornado_caught(G(OverworldMapObject, R5), R6).r2;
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
static SpriteUpdateResult update_weather_tornado(ObjectHeader *object) {
    u32 frame_parameters = read_sprite_frame_params(object).attr_flags;
    if (frame_parameters & TORNADO_FRAME_ANIM_END)
        free_overworld_map_object_FreeOverworldMapObject(object);
    return sprite_update_frame(object);
}

/* Entry point for other files, which pass the weather tornado map object as a number. */
void free_weather_tornado_when_anim_ends(ObjectHeader *object) {
    update_weather_tornado(object);
}

/* owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(r5 = overworld map object) -> r2 = palette record */
Next owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(void) {
    R2 = update_weather_tornado(G(ObjectHeader, R5)).r2;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_free_80A8FFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 status, mask_or_address, release_value, offset_or_mask; bool z, n, c, v; } call_FreeOverworldMapObject_result_owMapObject_weatherTornado_free_80A8FFC;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_owMapObject_weatherTornado_free_80A8FFC call_FreeOverworldMapObject_owMapObject_weatherTornado_free_80A8FFC(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_owMapObject_weatherTornado_free_80A8FFC){ result.value, result.mask_or_addr, result.pass_or_after, result.offset_or_mask, ((u32)result.flags_a + (u32)result.flags_b == 0), ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0), ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a), (((~((u32)result.flags_a ^ (u32)result.flags_b) & ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >> 31) != 0) };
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
    SLOT_MARKER_ORIGIN = 0x19,  /* where the markers start; each marker holds its own position */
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
        if (dir < LAST_DIRECTION)
            dir++;
        else
            dir = 0;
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
    TORNADO_DOWN_LEFT  = 0,
    TORNADO_LEFT       = 1,
    TORNADO_DOWN_RIGHT = 2,
    TORNADO_UP         = 3,
    TORNADO_UP_LEFT    = 4,
    TORNADO_RIGHT      = 5,
    TORNADO_UP_RIGHT   = 6,
    TORNADO_DOWN       = 7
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
static inline Rec_load_tornado_params_params *call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadParams_80A908C(OverworldMapObject *object) {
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
    Rec_load_tornado_params_params *params = call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadParams_80A908C(obj);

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
static inline Rec_load_tornado_params_params *call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadHome_80A90B0(OverworldMapObject *object) {
    return weather_tornado_get_params(object);
}

enum {
    TORNADO_HOME_Z = 0x40   /* Z coordinate a weather tornado starts at, in whole units */
};

/* Load the tornado's home position: fetch the weather-tornado params for the map
 * object, copy its home X/Y coordinates into the object as 16.16 fixed point,
 * and set its starting Z (also 16.16). */
void load_tornado_home(OverworldMapObject *obj) {
    Rec_load_tornado_params_params *params = call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadHome_80A90B0(obj);

    obj->X = params->unk_08 << 16;   /* home X */
    obj->Y = params->unk_0A << 16;   /* home Y */
    obj->Z = TORNADO_HOME_Z << 16;
}

Next owMapObject_weatherTornado_loadHome_80A90B0(void) {
    load_tornado_home(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_isBlocked_80A90CC ── */
/* Trigger value the coordinate table returns for a tile holding a tornado. */
#define TORNADO_TRIGGER_VALUE 0xC0
/* Distance in bytes from the object's coordinate to the probed tile. No struct is
 * known for this coordinate in this part, so no oStruct_Field name is used. */
#define TRIGGER_PROBE_DELTA 0xC

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 triggerValue;   /* trigger value under the probed position */
    u32 triggerType;    /* trigger type of the hit */
    u32 leftoverA;      /* callee leftover, not used here */
    u32 leftoverB;
    u32 leftoverC;
    u32 leftoverD;
    u32 leftoverE;
    u32 leftoverF;
    u32 leftoverG;
    u32 leftoverH;
    u32 leftoverI;
} call_checkCoordinateTrigger_8031a7a_result;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result call_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Weather tornado map-object blocking check.
 * Asks the coordinate-trigger table about the tile TRIGGER_PROBE_DELTA bytes
 * past the object's coordinate; that trigger returns TORNADO_TRIGGER_VALUE when
 * a tornado is standing there, which means the object's move is blocked.
 * Returns 1 (blocked) or 0 (free). The callee's leftover values are not used. */
u32 weather_tornado_is_blocked(OverworldMapObject *objectCoord) {
    u32 triggerValue = call_checkCoordinateTrigger_8031a7a((u32)(uintptr_t)objectCoord + TRIGGER_PROBE_DELTA).triggerValue;
    return triggerValue == TORNADO_TRIGGER_VALUE;
}

/* inputs: the object's base coordinate (passed through to the trigger check)
 * outputs: 0/1 result, nz from that value */
Next owMapObject_weatherTornado_isBlocked_80A90CC(void) {
    u32 blocked = weather_tornado_is_blocked(G(OverworldMapObject, R5));
    SET_FLAGS_NZ(blocked);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_repickDirection_80A90E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; u8 *r6; u32 r7; } call_reqBBS_81409D0_result_owMapObject_weatherTornado_repickDirection_80A90E4;
/* register form: generated wrapper: reqBBS_81409D0 has no typed C interface yet */
static inline call_reqBBS_81409D0_result_owMapObject_weatherTornado_repickDirection_80A90E4 call_reqBBS_81409D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_81409D0);
    return (call_reqBBS_81409D0_result_owMapObject_weatherTornado_repickDirection_80A90E4){ R0, G(u8, R6), R7 };
}

void step_tornado_position(OverworldMapObject *obj);
/* generated wrapper: owMapObject_weatherTornado_step_80A9038 calls its typed function step_tornado_position directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_step_80A9038_owMapObject_weatherTornado_repickDirection_80A90E4(OverworldMapObject *obj) {
    step_tornado_position(obj);
}

typedef struct { u32 r5; u8 *r6; u32 r8, r9, r10, r11, r12; bool z, n; } call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_repickDirection_80A90E4;
/* register form: generated wrapper: owMapObject_weatherTornado_isBlocked_80A90CC has no typed C interface yet */
static inline call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_repickDirection_80A90E4 call_owMapObject_weatherTornado_isBlocked_80A90CC_owMapObject_weatherTornado_repickDirection_80A90E4(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_weatherTornado_isBlocked_80A90CC);
    return (call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_repickDirection_80A90E4){ R5, G(u8, R6), R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Pick a new movement direction for a weather tornado: roll randomly, step,
 * retry until the target tile is walkable, then update the per-weather
 * direction history and bump the spawn counter. */
void repick_direction(OverworldMapObject *tornado, u8 *weather_table) {
    u32 r5 = (uintptr_t)tornado;
    u8 *r6 = weather_table;

    for (;;) {
        /* Roll a direction in [0, 8); reqBBS also clobbers r6/r7 */
        call_reqBBS_81409D0_result_owMapObject_weatherTornado_repickDirection_80A90E4 roll = call_reqBBS_81409D0(8);
        u32 new_dir = roll.r0;
        r6 = roll.r6;

        /* Stash current direction as "previous" */
        u32 cur_dir = LD8(r5 + 5);
        ST8(r5 + 6, cur_dir);
        if (new_dir == cur_dir)
            continue;

        /* Commit new direction and back up position */
        ST8(r5 + 5, new_dir);
        ST32(r5 + 0x18, LD32(r5 + 0xC));
        ST32(r5 + 0x1C, LD32(r5 + 0x10));

        /* Advance one tile */
        call_owMapObject_weatherTornado_step_80A9038_owMapObject_weatherTornado_repickDirection_80A90E4(G(OverworldMapObject, r5));

        /* Check walkability – z=1 means free (exit loop) */
        call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_repickDirection_80A90E4 blk =
            call_owMapObject_weatherTornado_isBlocked_80A90CC_owMapObject_weatherTornado_repickDirection_80A90E4(r5);
        r5 = blk.r5;
        r6 = blk.r6;

        if (blk.z)
            break;

        /* Blocked: restore position and previous direction, re-roll */
        ST32(r5 + 0xC, LD32(r5 + 0x18));
        ST32(r5 + 0x10, LD32(r5 + 0x1C));
        ST8(r5 + 5, LD8(r5 + 6));
    }

    /* Shift direction history for this weather slot:
     * table[0x31+w] → table[0x19+w], then table[0x31+w] = previous dir. */
    u32 weather = LD8(r5 + 4);
    r6[weather + 25] = r6[weather + 49];
    r6[weather + 49] = LD8(r5 + 6);

    /* Increment spawn counter */
    ST8(r5 + 0x28, LD8(r5 + 0x28) + 1);
}

/* owMapObject_weatherTornado_repickDirection(r5=tornado, r6=weather_table,
 * r10=context) -> r8 r9 r10 r11 r12 left from isBlocked wrapper */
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
        obj->unk_28 = 0;   /* reset the countdown */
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
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD)
        map_index = OVERWORLD_GROUP_TABLE_ENTRY;
    else
        map_index = game_state->MapNumber;

    /* The ROM table holds one pointer to a record array per map. */
    Rec_load_tornado_params_params *const *table =
        (Rec_load_tornado_params_params *const *)off_80A9194;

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
static inline bool call_TestEventFlagFromImmediate_owMapObject_weatherTornado_checkHitPlayer_80A91A4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result_owMapObject_weatherTornado_checkHitPlayer_80A91A4;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_owMapObject_weatherTornado_checkHitPlayer_80A91A4 call_ReadOWPlayerObjectCoords_owMapObject_weatherTornado_checkHitPlayer_80A91A4(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_owMapObject_weatherTornado_checkHitPlayer_80A91A4){ result.x, result.y };
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline u32 call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherTornado_checkHitPlayer_80A91A4(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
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
#define FLAG_BANK_EVENT_B  0x0Bu
#define FLAG_IDX_BE4       0xE4u   /* tornado weather active */
#define FLAG_IDX_BE6       0xE6u   /* player hit by tornado  */

/* Half-extent passed to the box test, as written by the original (0x14 << 16). */
#define TORNADO_BOX_HALF_EXTENT  0x140000u

/* Set FLAG_IDX_BE6 when the player's position falls inside the tornado's box
 * (the object's bounds at +0xC/+0x10 with half-extent 0x140000), provided the
 * tornado weather event (BE4) is set. */
void tornado_check_hit_player(OverworldMapObject *object) {
    /* No tornado weather active: nothing to check. */
    if (call_TestEventFlagFromImmediate_owMapObject_weatherTornado_checkHitPlayer_80A91A4(FLAG_BANK_EVENT_B, FLAG_IDX_BE4))
        return;

    call_ReadOWPlayerObjectCoords_result_owMapObject_weatherTornado_checkHitPlayer_80A91A4 player = call_ReadOWPlayerObjectCoords_owMapObject_weatherTornado_checkHitPlayer_80A91A4();

    u32 hit =
        call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherTornado_checkHitPlayer_80A91A4(
            object->X,          /* box left/top bound  */
            object->Y,         /* box right/bottom bound */
            player.x, player.y,
            TORNADO_BOX_HALF_EXTENT);

    if (hit == 1)
        call_SetEventFlagFromImmediate_owMapObject_weatherTornado_checkHitPlayer_80A91A4(FLAG_BANK_EVENT_B, FLAG_IDX_BE6);
}

/* inputs: r5 r10 lr; outputs: none (flags clobbered); r4 ends as it started (the
 * original pushes and pops it; it passes the box half-extent in r4) */
Next owMapObject_weatherTornado_checkHitPlayer_80A91A4(void) {
    u32 saved_r4 = R4;   /* register form: original's push {r4,lr} */
    tornado_check_hit_player(G(OverworldMapObject, R5));
    R4 = saved_r4;       /* register form: original's pop {r4,pc} */
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_isCaught_80A91D4 ── */
EventFlagByte story_flag_test(u32 flag);

/* Test whether this weather tornado has already been caught, by checking its
 * event flag. Returns the flag's bit within its byte: non-zero when the flag
 * is set. */
u32 test_tornado_caught_flag(OverworldMapObject *map_object) {
    u32 tornado_index = map_object->Param1;                 /* which tornado this is (0-2) */
    u32 caught_flag = byte_80A91EC[tornado_index];          /* u16 flag table */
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
u32 apply_layer_effect_to_ow_object(u32 object);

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
    if (call_TestEventFlagFromImmediate_owMapObject_weatherTornado_setPriority_80A91F4(TORNADO_EVENT_BANK, TORNADO_EVENT_FLAG_owMapObject_weatherTornado_setPriority_80A91F4)) {
        /* Flag clear: the tornado is not overlaying, so let the layer effect decide. */
        u32 coords = (u32)(uintptr_t)obj + __builtin_offsetof(OverworldMapObject, Coords);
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
    TORNADO_SLOT_COUNT = 3,   /* entries in each per-slot array */
    COORD_WHOLE_SHIFT = 16    /* whole part of a 16.16 coordinate */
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
    u32 slot = map_obj->unk_04;  /* slot index within the save buffer */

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
/* Weather tornado saves keep one entry per tornado in each array. */
enum {
    TORNADO_COUNT = 3
};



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
 * r5 holds a battle object; the byte at offset +8 selects the current weather
 * state and indexes the handler table off_80A92CC:
 *   0: sprite_initBeastSp   1: boss_updateStateByStoryFlags_80A931C
 *   2: ow_sprite_refreshLayerAndPriority_80A9360          3: freeOverworldMapObject_trampoline_80A93D0
 * Before the call, r6 is loaded with the address of the shared state block
 * eWeatherCompState, and r10 is passed through to the handler untouched. */

/* register form: the handler is chosen at run time from the jump table
 * off_80A92CC, and it expects the object in r5, the shared state block
 * address in r6 and r10 passed through — none of which typed parameters
 * can express. r0 keeps the raw table entry exactly as the original's
 * `mov lr, pc; bx r0` leaves it. */
static void weather_dispatch_handler(OverworldMapObject *object, u32 r10_value) {
    u32 state = LD8((u32)(uintptr_t)object + 8);
    u32 handler = LD32(A_off_80A92CC + state);

    R0 = handler;             /* table entry (Thumb address), as in the original */
    R1 = state;               /* the state byte the dispatch was based on */
    R5 = (u32)(uintptr_t)object;              /* object work area, also visible to the handler */
    R6 = A_eWeatherCompState; /* shared weather state block */
    R10 = r10_value;          /* passed through to every handler */
    GUEST_CALL_ADDR(handler);
}

/* Typed body: everything the callers observe (r2-r5, r8-r12) is whatever the
 * chosen handler leaves behind, so there is nothing to compute or return. */
static void sub_80A92B8_body(OverworldMapObject *object, u32 r10_value) {
    weather_dispatch_handler(object, r10_value);
}

/* battle_weatherCompDispatch_80A92B8(r5 = object, r10) -> r2 r3 r4 r5 r8 r9 r10 r11 r12 */
Next battle_weatherCompDispatch_80A92B8(void) {
    sub_80A92B8_body(G(OverworldMapObject, R5), R10);
    RETURN_TO_CALLER();
}

/* ── sprite_initBeastSp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result call_sprite_load_sprite_initBeastSp(u32 r0, u32 r1, u32 r2, OverworldMapObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_initBeastSp(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sprite_initBeastSp;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_initBeastSp call_sprite_loadAnimationData_sprite_initBeastSp(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_initBeastSp){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_initBeastSp(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sprite_initBeastSp;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sprite_initBeastSp call_sprite_setPriority_8002E14_sprite_initBeastSp(u32 r0, OverworldMapObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sprite_initBeastSp){ R1, R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sprite_initBeastSp(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

SavedRegs_sub_80A931C sub_80A931C_body(OverworldMapObject *obj, u32 context, u32 r4, u32 r6, u32 r7);
/* generated wrapper: boss_updateStateByStoryFlags_80A931C calls its typed function sub_80A931C_body directly (C values, no guest registers) */
static inline void call_sub_80A931C(u32 obj) {
    sub_80A931C_body(G(OverworldMapObject, obj), A_eToolkit, 0, 0, 0);
}

/* Initialise the Beast Out sprite state (r5) for its owning object (r6).
 *
 * Everything this function leaves behind for its caller (r2/r3/r8-r12) comes
 * from the final call to boss_updateStateByStoryFlags_80A931C, whose wrapper leaves those registers in
 * place; r10 passes straight through to that helper unchanged. r4-r7 are
 * saved and restored by the original's push/pop, so they end up exactly as
 * they entered and need no handling here. */
void init_beast_out_sprite(OverworldMapObject *sprite, Rec_init_beast_out_sprite_owner *owner) {
    /* Sprite kind: Beast Out. */
    sprite->Flags = 3;

    /* Load the Beast Out graphics (128x28 tiles, 0x6C-byte stride). */
    call_sprite_load_sprite_initBeastSp(0x80, 0x1C, 0x6C, sprite);

    /* Animation, animation data and shadow removal all come from the sprite. */
    call_sprite_setAnimation_sprite_initBeastSp(sprite->Param1, (uintptr_t)sprite);
    call_sprite_loadAnimationData_sprite_initBeastSp((uintptr_t)sprite);
    call_sprite_noShadow_sprite_initBeastSp((uintptr_t)sprite);

    /* Priority from the sprite state, palette from the owning object. */
    call_sprite_setPriority_8002E14_sprite_initBeastSp(sprite->Param2, sprite);
    call_sprite_setPalette_sprite_initBeastSp(owner->unk_1C, (uintptr_t)sprite);

    /* Reset the animation counters and set the frame delay. */
    sprite->Param3 = 0;
    sprite->Param4 = 0;
    sprite->Timer = 0;
    sprite->CurState = 4;

    /* Beast Out specific finish-up; its register results belong to our caller. */
    call_sub_80A931C((uintptr_t)sprite);
}

/* sprite_initBeastSp(r5 = sprite state, r6 = owning object, r10 = context)
 * -> r2 r3 r4 r5 r8 r9 r10 r11 r12 (all left by boss_updateStateByStoryFlags_80A931C, except r4/r5
 * which the original restores to their entry values) */
Next sprite_initBeastSp(void) {
    init_beast_out_sprite(G(OverworldMapObject, R5), G(Rec_init_beast_out_sprite_owner, R6));
    RETURN_TO_CALLER();
}

/* ── boss_updateStateByStoryFlags_80A931C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_80A931C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r1, r2, r3; } call_sprite_setPriority_8002E14_result_sub_80A931C;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_80A931C call_sprite_setPriority_8002E14_sub_80A931C(u32 r0, OverworldMapObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_80A931C){ R1, R2, R3 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80A931C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80A931C call_PlaySoundEffect_sub_80A931C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80A931C){ R1, R2, R4, R5, R6, R7, R10 };
}

void refresh_overworld_sprite(ObjectHeader *sprite);
/* generated wrapper: ow_sprite_refreshLayerAndPriority_80A9360 calls its typed function refresh_overworld_sprite directly (C values, no guest registers) */
static inline void call_sub_80A9360(u32 sprite) {
    refresh_overworld_sprite(G(ObjectHeader, sprite));
}

typedef struct { u32 r5; } call_sub_80A93D0_result;
/* register form: generated wrapper: freeOverworldMapObject_trampoline_80A93D0 has no typed C interface yet */
static inline call_sub_80A93D0_result call_sub_80A93D0(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(freeOverworldMapObject_trampoline_80A93D0);
    return (call_sub_80A93D0_result){ R5 };
}

void reset_sprite_unk2c(ObjectHeader *object_state);
/* generated wrapper: sprite_setUnk2cToE000000_80A93D8 calls its typed function reset_sprite_unk2c directly (C values, no guest registers) */
static inline void call_sub_80A93D8(u32 object_state) {
    reset_sprite_unk2c(G(ObjectHeader, object_state));
}

void animate_oscillation(OverworldMapObject *obj);
/* generated wrapper: battle_animOscillatePos_80A93E8 calls its typed function animate_oscillation directly (C values, no guest registers) */
static inline void call_sub_80A93E8(OverworldMapObject *obj) {
    animate_oscillation(obj);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_sub_80A931C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80A931C call_sprite_update_sub_80A931C(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_80A931C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-frame update for the boss actor (r5 = object, r10 = toolkit context).
 *
 * Three mutually exclusive cases, chosen by story flags:
 *   - EVENT_BE6 set: the "hit" reaction — lift the sprite's priority,
 *     store state 8, play the hit sound and run the hit sub-step.
 *   - EVENT_BE4 set: store state 12 and run that sub-step instead.
 *   - neither: run the two idle sub-steps.
 * sprite_update runs afterwards on every path.
 *
 * The original pushes r4-r7 on entry and pops them on the way out, so those
 * four registers must end with their entry values even though the callees
 * trash the live copies; the entry values are returned to the adapter so it
 * can put them back. */

SavedRegs_sub_80A931C sub_80A931C_body(OverworldMapObject *obj, u32 context, u32 r4, u32 r6, u32 r7) {
    SavedRegs_sub_80A931C saved;

    saved.r4 = r4;
    saved.r5 = (uintptr_t)obj;
    saved.r6 = r6;
    saved.r7 = r7;

    /* TestEventFlagFromImmediate: Z clear when the flag is set. */
    if (!call_TestEventFlagFromImmediate_sub_80A931C(0xB, 0xE6)) {        /* EVENT_BE6 */
        /* Hit reaction: priority 3, state 8, hit sound, hit sub-step. */
        call_sprite_setPriority_8002E14_result_sub_80A931C prio =
            call_sprite_setPriority_8002E14_sub_80A931C(3, obj);
        obj->CurState = 8;
        /* r2 is whatever sprite_setPriority left behind, as in the original. */
        call_PlaySoundEffect_sub_80A931C(SOUND_HIT_6B, prio.r2);
        call_sub_80A9360((uintptr_t)obj);
    } else if (!call_TestEventFlagFromImmediate_sub_80A931C(0xB, 0xE4)) { /* EVENT_BE4 */
        obj->CurState = 0xC;
        call_sub_80A93D0(obj);
    } else {
        call_sub_80A93D8((uintptr_t)obj);
        call_sub_80A93E8(obj);
    }

    call_sprite_update_sub_80A931C(obj);
    return saved;
}

/* boss_updateStateByStoryFlags_80A931C(r5 = object, r10 = context) -> r2 r3 r4 r5 r8 r9 r10 r11 r12
 * (r2/r3 and r8-r12 are whatever the callees leave behind; r4-r7 are
 * restored to their entry values, as the original's pop does). */
Next boss_updateStateByStoryFlags_80A931C(void) {
    SavedRegs_sub_80A931C saved = sub_80A931C_body(G(OverworldMapObject, R5), R10, R4, R6, R7);
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── ow_sprite_refreshLayerAndPriority_80A9360 ── */
void reset_sprite_unk2c(ObjectHeader *object_state);
u32 advance_grey_fade(OverworldMapObject *object);
u32 apply_layer_effect_to_ow_object(u32 object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Refresh one overworld map object's sprite: reset its unk2c state, step its
 * grey fade, pick the layer from its coordinates, set the sprite priority to
 * that layer, then update the sprite. Returns what the sprite update leaves. */
SpriteUpdateResult refresh_layer_and_sprite(ObjectHeader *sprite) {
    OverworldMapObject *object = (OverworldMapObject *)sprite;

    reset_sprite_unk2c(sprite);
    advance_grey_fade(object);

    u32 priority = apply_layer_effect_to_ow_object((uintptr_t)&object->Coords);

    set_sprite_priority_sprite_setPriority_8002E14(priority, sprite);
    return sprite_update_frame(sprite);
}

void refresh_overworld_sprite(ObjectHeader *sprite) {
    refresh_layer_and_sprite(sprite);
}

/* ow_sprite_refreshLayerAndPriority_80A9360(r5 = sprite) -> r1-r3 (left by the sprite update) */
Next ow_sprite_refreshLayerAndPriority_80A9360(void) {
    SpriteUpdateResult update = refresh_layer_and_sprite(G(ObjectHeader, R5));
    R1 = update.r1;
    R2 = update.r2;
    R3 = update.r3;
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
#define FADE_COUNTER_OFFSET  0x24
#define FADE_STATE_OFFSET_sub_80A937C    8
#define FADE_STATE_DESPAWN   0x0C
#define FADE_RAMP_END        0xFF
#define EVENT_BE7_GROUP      0x0B
#define EVENT_BE7_INDEX      0xE7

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
static inline call_FreeOverworldMapObject_result_sub_80A93D0 call_FreeOverworldMapObject_sub_80A93D0(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_sub_80A93D0){ result.value, result.mask_or_addr, result.pass_or_after, result.offset_or_mask, r5, ((u32)result.flags_a + (u32)result.flags_b == 0), ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0), ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a), (((~((u32)result.flags_a ^ (u32)result.flags_b) & ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >> 31) != 0) };
}

/* The original does this with push {lr} / bl / pop {pc}, i.e. a tail call. */

/* Perform the forwarded call and hand back everything FreeOverworldMapObject
 * left in the registers and flags. */
call_FreeOverworldMapObject_result_sub_80A93D0 free_overworld_map_object_via(OverworldMapObject *mapObject)
{
    return call_FreeOverworldMapObject_sub_80A93D0(mapObject);
}

Next freeOverworldMapObject_trampoline_80A93D0(void) {
    call_FreeOverworldMapObject_result_sub_80A93D0 res = free_overworld_map_object_via(G(OverworldMapObject, R5));

    R1 = res.r1;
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
#define oBattleObject_AnimPhase    6
#define oBattleObject_AnimCounter  7
#define oBattleObject_AnimPosition 0x14
#define ANIM_PHASE_COUNT           0x18
#define ANIM_STEP                  (1 << 14)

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
 * its handler in the jump table at off_80A9444. The table's handlers, in order:
 *   owMapObject_mrWeatherInit_80A9458  (spawn/init)
 *   object_mrWeatherStep_80A94DC       (per-frame step)
 *   object_fadeSpriteToWhiteStep       (extra state)
 *   owMapObject_freeThunk              (despawn/free)
 * A handler is entered with its own address, the state number, the object,
 * the address of eWeatherCompState and the toolkit. Whatever it leaves behind
 * is also this routine's output.
 */

/* register form: dispatches through the state jump table address; the callee
 * leaves this routine's outputs (r2-r5, r8-r12) directly in the registers. */
static void run_weather_handler(u32 handler, u32 state, u32 objectPtr, u32 r10In) {
    R0 = handler;              /* handlers are entered with their own address in r0 */
    R1 = state;
    R5 = objectPtr;
    R6 = A_eWeatherCompState;  /* handler argument: the weather component's state block */
    R10 = r10In;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the weather object's current state. The object is given
 * both as a struct (to read its state) and as the address the handler expects. */
static void weather_state_dispatch(const BattleObject *weatherObject, u32 objectAddress) {
    /* the state byte sits where the common object layout keeps CurState */
    u32 state = weatherObject->CurState;
    /* Handler jump table in ROM. */
    u32 handler = off_80A9444[state / sizeof(*off_80A9444)];
    run_weather_handler(handler, state, objectAddress, A_eToolkit);
}

/* weatherMapObjectStateDispatch_80A9430(r5 = weather object) */
Next weatherMapObjectStateDispatch_80A9430(void) {
    weather_state_dispatch(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── owMapObject_mrWeatherInit_80A9458 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_owMapObject_mrWeatherInit_80A9458;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_owMapObject_mrWeatherInit_80A9458 call_sprite_load_owMapObject_mrWeatherInit_80A9458(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_owMapObject_mrWeatherInit_80A9458){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_owMapObject_mrWeatherInit_80A9458(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_owMapObject_mrWeatherInit_80A9458;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_owMapObject_mrWeatherInit_80A9458 call_sprite_loadAnimationData_owMapObject_mrWeatherInit_80A9458(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_owMapObject_mrWeatherInit_80A9458){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_owMapObject_mrWeatherInit_80A9458(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_owMapObject_mrWeatherInit_80A9458(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

u32 map_table_address(BattleObject *objPtr);
/* generated wrapper: map_getPerMapTableRowPtr_80A9570 calls its typed function map_table_address directly (C values, no guest registers) */
static inline Rec_init_mrWeather_object_row *call_map_getPerMapTableRowPtr_80A9570(BattleObject *objPtr) {
    return G(Rec_init_mrWeather_object_row, map_table_address(objPtr));
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_owMapObject_mrWeatherInit_80A9458(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_owMapObject_mrWeatherInit_80A9458(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

typedef struct { u32 r5, r6, r10, r11; } call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_result_owMapObject_mrWeatherInit_80A9458;
/* register form: generated wrapper: owMapObject_updateLayerPriorityForPlayerZ_80A95EC has no typed C interface yet */
static inline call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_result_owMapObject_mrWeatherInit_80A9458 call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_owMapObject_mrWeatherInit_80A9458(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_updateLayerPriorityForPlayerZ_80A95EC);
    return (call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_result_owMapObject_mrWeatherInit_80A9458){ R5, R6, R10, R11 };
}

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

u32 weather_step(u32 map_object, u32 object_index);
/* generated wrapper: object_mrWeatherStep_80A94DC calls its typed function weather_step directly (C values, no guest registers) */
static inline void call_object_mrWeatherStep_80A94DC(u32 map_object, u32 object_index) {
    weather_step(map_object, object_index);
}

/* Sets up a Mr. Weather map object: loads its sprite, copies its per-map
 * table row, clears and checks the event flags, then runs the object's
 * step function (or frees it when the flag condition is met).
 * object: the map object pointer (r5). step_arg: r6, passed to the step. */
void init_mrWeather_object(OverworldMapObject *object, u32 step_arg) {
    Rec_init_mrWeather_object_row *row;
    u32 palette;
    u32 has_shadow;
    bool event_set;

    /* Mark the object as Mr. Weather before its sprite is loaded. */
    object->Flags = 3;

    /* Load the sprite and set up its animation, shadow and priority. */
    object = G(OverworldMapObject, call_sprite_load_owMapObject_mrWeatherInit_80A9458(0x80, 0x1C, 0x6B, (u32)(uintptr_t)object).r5);
    call_sprite_setAnimation_owMapObject_mrWeatherInit_80A9458(0, ((ObjectHeader *)object));
    object = G(OverworldMapObject, call_sprite_loadAnimationData_owMapObject_mrWeatherInit_80A9458((u32)(uintptr_t)object).r5);
    call_sprite_noShadow_owMapObject_mrWeatherInit_80A9458(((ObjectHeader *)object));
    call_sprite_setPriority_8002E14_owMapObject_mrWeatherInit_80A9458(2, (u32)(uintptr_t)object);

    /* Copy this object's row from the per-map table. The 16-bit fields
     * are stored in the top half of each 32-bit word. */
    row = call_map_getPerMapTableRowPtr_80A9570(G(BattleObject, object));
    object->X = (u32)row->unk_00 << 16;
    object->Y = (u32)row->unk_02 << 16;
    object->Z = (u32)row->unk_04 << 16;
    palette = row->unk_07;
    object->Param1 = palette;
    call_sprite_setPalette_owMapObject_mrWeatherInit_80A9458(palette, (u32)(uintptr_t)object);

    /* A nonzero shadow flag adds a shadow and updates the layer priority. */
    has_shadow = row->unk_06;
    object->Param4 = has_shadow;
    if (has_shadow != 0) {
        call_sprite_hasShadow_owMapObject_mrWeatherInit_80A9458(((ObjectHeader *)object));
        call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_result_owMapObject_mrWeatherInit_80A9458 layer =
            call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_owMapObject_mrWeatherInit_80A9458((u32)(uintptr_t)object);
        object = G(OverworldMapObject, layer.r5);
        step_arg = layer.r6;
    }

    /* Clear event flag BFC and reset the timer at +0x24. */
    call_ClearEventFlagFromImmediate_owMapObject_mrWeatherInit_80A9458(0x0B, 0xFC);
    object->Timer = 0;

    /* If flag BFB is set and the check at owMapObject_mrWeatherReadEventFlag_80A9628 fails, free the
     * object (state 0x0C). Otherwise enter the step state (4). */
    event_set = !call_TestEventFlagFromImmediate_owMapObject_mrWeatherInit_80A9458(0x0B, 0xFB);
    if (event_set && !call_sub_80A9628(object)) {
        object->CurState = 0x0C;
        call_owMapObject_freeThunk_owMapObject_mrWeatherInit_80A9458(object);
        return;
    }
    object->CurState = 4;
    call_object_mrWeatherStep_80A94DC((u32)(uintptr_t)object, step_arg);
}

/* owMapObject_mrWeatherInit_80A9458 (0x080A9458). Inputs: r5 = object, r6 = step arg.
 * The original's pop restores r4-r6 on return, so they are saved and written back. */
Next owMapObject_mrWeatherInit_80A9458(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    init_mrWeather_object(G(OverworldMapObject, R5), R6);
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6;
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

typedef struct { OverworldMapObject *map_object; u32 toolkit; } call_object_mrWeatherProximityTrigger_80A95A8_result;
/* register form: generated wrapper: object_mrWeatherProximityTrigger_80A95A8 has no typed C interface yet */
static inline call_object_mrWeatherProximityTrigger_80A95A8_result call_object_mrWeatherProximityTrigger_80A95A8(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(object_mrWeatherProximityTrigger_80A95A8);
    return (call_object_mrWeatherProximityTrigger_80A95A8_result){ G(OverworldMapObject, R5), R10 };
}

typedef struct { u32 map_object, aux_1, aux_2, aux_3, toolkit, layer_priority, aux_4; } call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_result;
/* register form: generated wrapper: owMapObject_updateLayerPriorityForPlayerZ_80A95EC has no typed C interface yet */
static inline call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_result call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_updateLayerPriorityForPlayerZ_80A95EC);
    return (call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_result){ R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 sprite_out0, sprite_out1, sprite_out2, sprite_out3; bool z, n, c, v; } call_sprite_update_result_object_mrWeatherStep_80A94DC;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_mrWeatherStep_80A94DC call_sprite_update_object_mrWeatherStep_80A94DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_mrWeatherStep_80A94DC){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Weather event gate flag: page 11, offset 0xFC (EVENT_BFC) */
#define WEATHER_EVENT_PAGE   0xB
#define WEATHER_EVENT_OFFSET 0xFC

/* Advance the weather proximity object:
 * – if the event gate flag is active, test the player's proximity zone;
 * – recompute draw-layer priority from the player's world-Z;
 * – update the object's sprite frame.
 * Returns the map object, which the proximity trigger may have changed. */
u32 weather_step(u32 map_object, u32 object_index) {
    /* Z set => event flag is active => run proximity trigger */
    bool event_flag =
        call_TestEventFlagFromImmediate_object_mrWeatherStep_80A94DC(WEATHER_EVENT_PAGE, WEATHER_EVENT_OFFSET);

    if (event_flag) {
        call_object_mrWeatherProximityTrigger_80A95A8_result trigger =
            call_object_mrWeatherProximityTrigger_80A95A8(map_object, object_index);
        map_object = (uintptr_t)trigger.map_object;
    }

    /* Refresh the draw priority from the layer the player stands on */
    call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_result layer =
        call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC(map_object);
    map_object = layer.map_object;

    /* Advance the object's sprite frame */
    call_sprite_update_object_mrWeatherStep_80A94DC(map_object);

    return map_object;
}

/* object_mrWeatherStep_80A94DC(map object, object index) -> map object */
Next object_mrWeatherStep_80A94DC(void) {
    /* The other output registers are left as the callees set them. */
    R5 = weather_step(R5, R6);
    RETURN_TO_CALLER();
}

/* ── object_fadeSpriteToWhiteStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader(u32 color_shader, u32 header) {
    set_color_shader(color_shader, G(ObjectHeader, header));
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
static inline call_sprite_update_result_object_fadeSpriteToWhiteStep call_sprite_update_object_fadeSpriteToWhiteStep(OverworldMapObject *r5) {
    SpriteUpdateResult result = sprite_update_frame(((ObjectHeader *)r5));
    return (call_sprite_update_result_object_fadeSpriteToWhiteStep){ result.r0, result.r1, result.r2, result.r3, (result.r1 == 0), ((s32)result.r1 < 0), ((u32)result.carry_overflow + (u32)result.carry_overflow < (u32)result.carry_overflow), (((~((u32)result.carry_overflow ^ (u32)result.carry_overflow) & ((u32)result.carry_overflow ^ ((u32)result.carry_overflow + (u32)result.carry_overflow))) >> 31) != 0) };
}

/* Per-frame data for the "fade to white" sprite effect. */
#define FADE_TO_WHITE_TABLE       byte_80A9544   /* 16 bytes: Y-shift delta per frame; 0xFF = done */
#define FADE_TO_WHITE_COLOR_TABLE byte_80A9558   /* 16 bytes: intensity (RGB5 replicated) per frame */

#define FADE_COMPLETE_MARKER 0xFF

/* Object step counter at +0x24 (frames 0..N, divided by 2 for table index) */
#define oSprite_fadeStep   0x24
/* Object Y position (fixed-point) at +0x14; delta is added in the upper halfword */
#define oSprite_Y          0x14

/* EVENT_BFC = 0x0B, sub-flag = 0xFC (the fade trigger flag for this sprite) */
#define FADE_EVENT_BANK    0x0B
#define FADE_EVENT_FLAG    0xFC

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
        call_sprite_setColorShader(color, (uintptr_t)obj);
    }

    /* Advance the step counter and update the sprite (produces r2/r3 outputs) */
    obj->Timer = obj->Timer + 1;
    return call_sprite_update_object_fadeSpriteToWhiteStep(obj);
}

/* object_fadeSpriteToWhiteStep(r5 = sprite obj, r10 = event bank) -> r2 r3 r4 r5 */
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
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── map_getPerMapTableRowPtr_80A9570 ── */
enum {
    OVERWORLD_TABLE_INDEX = 3,
    MAP_TABLE_ROW_SIZE_map_getPerMapTableRowPtr_80A9570 = 8
};

/* The overworld uses the fourth table. Other maps use their map number. */
u32 map_table_address(BattleObject *objPtr) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 tableIndex = gameState->MapGroup == MAP_GROUP_OVERWORLD
                     ? OVERWORLD_TABLE_INDEX
                     : gameState->MapNumber;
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
typedef struct { u32 x; u32 y; u32 z; } call_ReadOWPlayerObjectCoords_result_object_mrWeatherProximityTrigger_80A95A8;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_object_mrWeatherProximityTrigger_80A95A8 call_ReadOWPlayerObjectCoords_object_mrWeatherProximityTrigger_80A95A8(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_object_mrWeatherProximityTrigger_80A95A8){ result.x, result.y, result.z };
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
typedef struct { u32 inside; u32 extent; } call_overworldObject_withinBoxCheck_signed_80011D6_result_object_mrWeatherProximityTrigger_80A95A8;
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline call_overworldObject_withinBoxCheck_signed_80011D6_result_object_mrWeatherProximityTrigger_80A95A8 call_overworldObject_withinBoxCheck_signed_80011D6_object_mrWeatherProximityTrigger_80A95A8(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
    BoxCheckResult result = overworld_box_check(x, y, box_x, box_y, size);
    return (call_overworldObject_withinBoxCheck_signed_80011D6_result_object_mrWeatherProximityTrigger_80A95A8){ result.inside, result.extent };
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
static inline void call_sprite_removeShadow(u32 object) {
    clear_shadow_flags(G(ObjectHeader, object));
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);


#define EVENT_BFC_FLAG_HI 0xB
#define EVENT_BFC_FLAG_LO 0xFC
#define SFX_MR_WEATHER_TRIGGER 0x1A4
#define TRIGGER_BOX_SIZE (0xC << 16)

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
    if (player.z != obj->Z)
        return;

    box = call_overworldObject_withinBoxCheck_signed_80011D6_object_mrWeatherProximityTrigger_80A95A8(
        obj->X, obj->Y, player.x, player.y, TRIGGER_BOX_SIZE);
    if (box.inside != 1)
        return;

    call_SetEventFlagFromImmediate_object_mrWeatherProximityTrigger_80A95A8(EVENT_BFC_FLAG_HI, EVENT_BFC_FLAG_LO);
    menuState->unk_04 = obj->Param1;
    call_setFlagFromMenuSelection_80A9614(obj);
    call_sprite_removeShadow((uintptr_t)obj);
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
u32 apply_layer_effect_to_ow_object(u32 object);

enum {
    PLAYER_GROUND_Z_SPRITE_PRIORITY = 3, /* object's sprite priority while the player's Z is 0 */
};

/* Update an overworld map object's sprite priority from the player's current
 * Z position. */
void update_map_object_layer_priority(OverworldMapObject *object) {
    /* Objects whose parameter byte is clear are skipped entirely. */
    if (object->Param4 == 0)
        return;

    if (read_ow_player_coords().z == 0) {
        set_sprite_priority_sprite_setPriority_8002E14(PLAYER_GROUND_Z_SPRITE_PRIORITY, (ObjectHeader *)object);
        return;
    }

    /* Otherwise the layer at the object's coordinates decides its priority. */
    u32 priority = apply_layer_effect_to_ow_object((uintptr_t)&object->X);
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

    if (call_TestEventFlag_sub_80A9628(flag_id))        /* TestEventFlag: Z set when the flag is clear */
        return 0;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80A9680;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80A9680 call_sprite_load_sub_80A9680(u32 r0, u32 r1, u32 r2, OverworldMapObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sub_80A9680){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A9680(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_80A9680;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80A9680 call_sprite_loadAnimationData_sub_80A9680(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80A9680){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A9680(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_sub_80A9680;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_sub_80A9680 call_applyLayerEffectToOWObject_8035694_sub_80A9680(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_sub_80A9680){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sub_80A9680;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_80A9680 call_sprite_setPriority_8002E14_sub_80A9680(u32 r0, OverworldMapObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_80A9680){ R1, R2 };
}

typedef struct { u32 r2, r5, r6; } call_owMapObject_weatherOrb_recordPlace_80A97F4_result;
/* register form: generated wrapper: owMapObject_weatherOrb_recordPlace_80A97F4 has no typed C interface yet */
static inline call_owMapObject_weatherOrb_recordPlace_80A97F4_result call_owMapObject_weatherOrb_recordPlace_80A97F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_weatherOrb_recordPlace_80A97F4);
    return (call_owMapObject_weatherOrb_recordPlace_80A97F4_result){ R2, R5, R6 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80A9680;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80A9680 call_PlaySoundEffect_sub_80A9680(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80A9680){ R2, R4, R5, R6, R7, R10 };
}

void weather_orb_step_fade_out_when_due(OverworldMapObject *mapObject, Rec_check_ring_closed_state *context);
/* generated wrapper: owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8 calls its typed function weather_orb_step_fade_out_when_due directly (C values, no guest registers) */
static inline void call_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(OverworldMapObject *mapObject, u32 context) {
    weather_orb_step_fade_out_when_due(mapObject, G(Rec_check_ring_closed_state, context));
}

enum {
    WEATHER_ORB_FLAGS          = 3,      /* written to the object's first byte */
    WEATHER_ORB_ANIMATION      = 8,
    WEATHER_ORB_APPEAR_SOUND   = 0x1B3,
    WEATHER_ORB_NEXT_STATE     = 4
};

/* Set up a weather orb map object: load its sprite, place it on its layer,
 * play its sound and move on to the next state. */
void init_weather_orb(OverworldMapObject *orb) {
    orb->Flags = WEATHER_ORB_FLAGS;

    call_sprite_load_sub_80A9680(0x80, 0x1C, 0x6B, orb);
    call_sprite_setAnimation_sub_80A9680(WEATHER_ORB_ANIMATION, (uintptr_t)orb);
    call_sprite_loadAnimationData_sub_80A9680((uintptr_t)orb);
    call_sprite_noShadow_sub_80A9680((uintptr_t)orb);

    /* the layer effect is chosen from the data at orb+0xC; its result is the sprite priority */
    u32 priority = call_applyLayerEffectToOWObject_8035694_sub_80A9680((uintptr_t)orb + 0xC).r0;
    call_sprite_setPriority_8002E14_sub_80A9680(priority, orb);

    orb->Timer = 0;
    call_owMapObject_weatherOrb_recordPlace_80A97F4_result place =
        call_owMapObject_weatherOrb_recordPlace_80A97F4((uintptr_t)orb);

    call_PlaySoundEffect_sub_80A9680(WEATHER_ORB_APPEAR_SOUND, place.r2);

    orb->CurState = WEATHER_ORB_NEXT_STATE;
    call_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(orb, place.r6);
}

/* owMapObject_weatherOrb_spawnInit_80A9680(r5 = weather orb object); the output registers are left by the callees */
Next owMapObject_weatherOrb_spawnInit_80A9680(void) {
    init_weather_orb(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8 ── */
void check_ring_closed(OverworldMapObject *obj, Rec_check_ring_closed_state *state);
u32 weather_orb_is_due_to_fade_out(OverworldMapObject *mapObject, Rec_weather_orb_is_due_to_fade_out_counterData *counterData);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void fade_white_update(OverworldMapObject *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    WEATHER_ORB_STATE_FADING = 8,
    WEATHER_ORB_ANIM_FADE_OUT = 7
};

/* Per-frame step of a weather orb: once it is due, switch it to its fade-out
 * state and animation and start the white fade. The sprite is updated either way.
 * `mapObject` is the orb's map object; `state` is the weather comp state used by
 * the orb's checks. Returns what the sprite update produced. */
static SpriteUpdateResult step_orb_and_update_sprite(OverworldMapObject *mapObject, Rec_check_ring_closed_state *state) {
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
    /* the callers hand the state's address over as a number */
    step_orb_and_update_sprite(mapObject, context);
}

/* owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(r5 = map object, r6 = weather comp state) */
Next owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(void) {
    u32 r4 = R4, r5 = R5, r6 = R6;  /* callees may change these; the caller keeps its own */
    R2 = step_orb_and_update_sprite(G(OverworldMapObject, r5), G(Rec_check_ring_closed_state, r6)).r2;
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
    R2 = update.r2;
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObjectAndClearFlags_80A96FC ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

/* What freeing a map object leaves behind for the caller. */
typedef struct {
    u32 flag_mask;     /* bit of the last cleared event flag in its byte */
    u32 freed_value;   /* third result of freeing the map object */
    u32 flag_address;  /* address of the last cleared event flag's byte */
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

    return (FreedMapObjectLeftovers){ last_cleared.mask, freed.pass_or_after, last_cleared.address };
}

void free_map_object_and_clear_flags(OverworldMapObject *obj) {
    free_and_clear_flags(obj);
}

/* ow_freeMapObjectAndClearFlags_80A96FC(r5 = overworld map object) -> r1, r2, r3 */
Next ow_freeMapObjectAndClearFlags_80A96FC(void) {
    FreedMapObjectLeftovers left = free_and_clear_flags(G(OverworldMapObject, R5));
    R1 = left.flag_mask;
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
#define WEATHER_ORB_FLAG_BE5   0xE5   /* EVENT_BE5: while clear, the orb is due to fade */
#define WEATHER_ORB_FLAG_BE8   0xE8   /* EVENT_BE8: once set, the orb is due to fade */

/* First value of the byte at counterData+6 that selects an individual orb. */
#define WEATHER_ORB_FIRST_INDEX 0x19

/* Returns 1 if this weather orb map object should fade out, else 0. */
u32 weather_orb_is_due_to_fade_out(OverworldMapObject *mapObject, Rec_weather_orb_is_due_to_fade_out_counterData *counterData) {
    if (call_TestEventFlagFromImmediate_owMapObject_weatherOrb_isDueToFadeOut_80A971C(WEATHER_ORB_FLAG_GROUP, WEATHER_ORB_FLAG_BE5))
        return 1;
    if (!call_TestEventFlagFromImmediate_owMapObject_weatherOrb_isDueToFadeOut_80A971C(WEATHER_ORB_FLAG_GROUP, WEATHER_ORB_FLAG_BE8))
        return 1;

    /* Otherwise, only the orb whose number matches the current count fades. */
    u32 count = counterData->unk_06;
    if (count < WEATHER_ORB_FIRST_INDEX)
        return 0;
    return count - WEATHER_ORB_FIRST_INDEX == mapObject->Param1;
}

/* owMapObject_weatherOrb_isDueToFadeOut(r5 = map object, r6 = counter data) -> Z clear if due */
Next owMapObject_weatherOrb_isDueToFadeOut_80A971C(void) {
    u32 isDue = weather_orb_is_due_to_fade_out(G(OverworldMapObject, R5), G(Rec_weather_orb_is_due_to_fade_out_counterData, R6));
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
    FADE_TABLE_END = 0xFF,   /* terminator of the brightness table */
    FADE_DONE_STATE = 0x0C   /* object state entered once the fade has finished */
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
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords_owMapObject_weatherOrb_checkRingClosed_80A979C(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result){ result.x, result.y };
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
typedef struct { u32 inside; u32 extent; } call_overworldObject_withinBoxCheck_signed_80011D6_result;
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline call_overworldObject_withinBoxCheck_signed_80011D6_result call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherOrb_checkRingClosed_80A979C(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
    BoxCheckResult result = overworld_box_check(x, y, box_x, box_y, size);
    return (call_overworldObject_withinBoxCheck_signed_80011D6_result){ result.inside, result.extent };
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
    RING_MIN_STEP       = 5,         /* no ring can close before this step */
    RING_INDEX_STEP     = 0x19,      /* from this step on, the expected ring index is step - 0x19 */
    RING_BOX_RANGE      = 0x120000,  /* 18.0 in 16.16 fixed point */
    SOUND_RING_CLOSED   = 0xD7
};

/* Weather orb map object: when the player is at this ring object while its turn
 * is up, flag the ring as closed (EVENT_BE8) and play a sound.
 * obj is the map object; state holds the progress step at offset 6. */
void check_ring_closed(OverworldMapObject *obj, Rec_check_ring_closed_state *state) {
    u32 step;
    u32 ring_index;
    u32 expected_index;
    u32 obj_x, obj_y;

    if (!call_TestEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(EVENT_BE8 >> 8, EVENT_BE8 & 0xFF))
        return;                                   /* already closed */
    if (state->unk_06 < RING_MIN_STEP)
        return;

    ring_index = obj->Param1;
    step = state->unk_06;
    expected_index = 0;
    if (step >= RING_INDEX_STEP)
        expected_index = step - RING_INDEX_STEP;
    if (ring_index != expected_index)
        return;

    if (call_TestEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(EVENT_BE4 >> 8, EVENT_BE4 & 0xFF))
        return;

    call_ReadOWPlayerObjectCoords_result player = call_ReadOWPlayerObjectCoords_owMapObject_weatherOrb_checkRingClosed_80A979C();
    obj_x = obj->X;
    obj_y = obj->Y;
    call_overworldObject_withinBoxCheck_signed_80011D6_result box =
        call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherOrb_checkRingClosed_80A979C(obj_x, obj_y, player.x, player.y,
                                                           RING_BOX_RANGE);
    if (box.inside != 1)
        return;

    call_SetEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(EVENT_BE8 >> 8, EVENT_BE8 & 0xFF);
    /* the sound routine also takes r2: it is still what the box check left there */
    call_PlaySoundEffect_owMapObject_weatherOrb_checkRingClosed_80A979C(SOUND_RING_CLOSED, box.extent);
}

/* owMapObject_weatherOrb_checkRingClosed_80A979C(r5 = map object, r6 = state) */
Next owMapObject_weatherOrb_checkRingClosed_80A979C(void) {
    u32 saved_r4 = R4;   /* the box check takes its range in r4; callers expect r4 kept */
    check_ring_closed(G(OverworldMapObject, R5), G(Rec_check_ring_closed_state, R6));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherOrb_recordPlace_80A97F4 ── */
#define WEATHER_ORB_PLACE_SLOTS 25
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

/* ── owMapObject_storyExplosionDispatch_80A9824 ── */
enum {
    OBJECT_STATE_OFFSET_sub_80A9824 = 8 /* object's current state, stored as a byte offset (0, 4, 8) */
};

/* Call a state handler through its code address. The handler also sees its own
 * address in r0 and the state offset in r1, as the original leaves them. */
static void run_state_handler(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Story explosion object update: dispatch to the handler for its current state
 * (begin phase, owMapObject_storyExplosionSpawnTick_80A9858 or owMapObject_storyExplosionFree_80A98CC). Registers and flags are left as
 * the handler returns them. */
static void update_story_explosion_sub_80A9824(Rec_update_story_explosion_sub_80A9824_object *object) {
    u32 state = object->unk_08;
    u32 handler = off_80A9838[state / sizeof(*off_80A9838)];

    run_state_handler(handler, state);
}

/* owMapObject_storyExplosionDispatch_80A9824(r5 = object) */
Next owMapObject_storyExplosionDispatch_80A9824(void) {
    update_story_explosion_sub_80A9824(G(Rec_update_story_explosion_sub_80A9824_object, R5));
    RETURN_TO_CALLER();
}

/* ── object_storyExplosionBeginPhase4 ── */
EmitterResult update_explosion_emitter(Rec_story_explosion_begin_phase4_object *emitter);

enum {
    EXPLOSION_STATE_PHASE4 = 4
};

/* Begin phase 4 of the story explosion object: set its state, latch two byte
 * fields into word fields, then run its update (spawns explosion puffs). */
void story_explosion_begin_phase4(Rec_story_explosion_begin_phase4_object *object) {
    object->unk_08 = EXPLOSION_STATE_PHASE4;
    object->unk_24 = object->unk_05;
    object->unk_28 = object->unk_06;
    update_explosion_emitter(object);
}

/* object_storyExplosionBeginPhase4 (0x080A9844): r5 = object */
Next object_storyExplosionBeginPhase4(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    story_explosion_begin_phase4(G(Rec_story_explosion_begin_phase4_object, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── owMapObject_storyExplosionSpawnTick_80A9858 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r7; } call_GetPositiveSignedRNG_result_sub_80A9858;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80A9858 call_GetPositiveSignedRNG_sub_80A9858(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80A9858){ R0, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r6; } call_SpawnOverworldMapObject_result_sub_80A9858;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_sub_80A9858 call_SpawnOverworldMapObject_sub_80A9858(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_sub_80A9858){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r1, r2, r3, r10; bool z, n, c, v; } call_PlaySoundEffect_result_sub_80A9858;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80A9858 call_PlaySoundEffect_sub_80A9858(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80A9858){ R1, R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SPAWNED_OBJECT_TYPE   2
#define SPAWNED_OBJECT_PARAM  0x140000

static EmitterResult counted_down(u32 timer) {
    EmitterResult result = { timer - 1, timer, 0xFFFFFFFF };
    return result;
}

static EmitterResult with_flags(u32 r0, bool n, bool z, bool c, bool v) {
    EmitterResult result = { r0, 0, 1 };   /* no flags set */

    if (z) {
        if (v) {
            result.flagLhs = 0x80000000;
            result.flagRhs = 0x80000000;
        } else {
            result.flagLhs = c ? 1 : 0;
            result.flagRhs = c ? 0xFFFFFFFF : 0;
        }
    } else if (n) {
        if (v) {
            result.flagLhs = 0x7FFFFFFF;
            result.flagRhs = 1;
        } else {
            result.flagLhs = c ? 0xFFFFFFFF : 0;
            result.flagRhs = 0xFFFFFFFF;
        }
    } else if (c) {
        result.flagLhs = v ? 0x80000000 : 2;
        result.flagRhs = v ? 0x80000001 : 0xFFFFFFFF;
    }
    return result;
}

/* Periodically spawn a map object near the emitter, with a bomb-hit sound every few spawns. */
EmitterResult update_explosion_emitter(Rec_story_explosion_begin_phase4_object *emitter) {
    u32 spawnTimer = emitter->unk_24;
    if ((s32)spawnTimer > 1) {
        emitter->unk_24 = spawnTimer - 1;
        return counted_down(spawnTimer);
    }
    emitter->unk_24 = emitter->unk_05;   /* reload spawn period */

    u32 rng = call_GetPositiveSignedRNG_sub_80A9858().r0;

    /* integer parts of the emitter's coordinates */
    s32 x = emitter->unk_0E;
    s32 y = emitter->unk_12;
    s32 z = emitter->unk_16;
    z -= LD8(A_eStruct200a6a0 + 0xD);

    /* jitter x and y by -7..+8 */
    x += (s32)(rng & 0xF) - 7;
    y += (s32)((rng >> 8) & 0xF) - 7;

    u32 spawnR2 = call_SpawnOverworldMapObject_sub_80A9858(SPAWNED_OBJECT_TYPE, (u32)x << 16, (u32)y << 16,
                                               (u32)z << 16, SPAWNED_OBJECT_PARAM).r2;

    u32 soundTimer = emitter->unk_28;
    if ((s32)soundTimer > 1) {
        emitter->unk_28 = soundTimer - 1;
        return counted_down(soundTimer);
    }
    emitter->unk_28 = emitter->unk_06;   /* reload sound period */

    call_PlaySoundEffect_result_sub_80A9858 sound = call_PlaySoundEffect_sub_80A9858(SOUND_HIT_BOMB_1, spawnR2);
    return with_flags(SOUND_HIT_BOMB_1, sound.n, sound.z, sound.c, sound.v);
}

Next owMapObject_storyExplosionSpawnTick_80A9858(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    EmitterResult result = update_explosion_emitter(G(Rec_story_explosion_begin_phase4_object, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── owMapObject_storyExplosionFree_80A98CC ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free an overworld map object used by the story explosion: a plain forward to
 * FreeOverworldMapObject, whose results are handed back to the caller. */
UnscalableResult free_overworld_map_object_and_return(OverworldMapObject *object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)object);
}

/* owMapObject_storyExplosionFree_80A98CC(r5 = map object) -> results of FreeOverworldMapObject */
Next owMapObject_storyExplosionFree_80A98CC(void) {
    UnscalableResult res = free_overworld_map_object_and_return(G(OverworldMapObject, R5));
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── object_storyExplosionUpdate ── */
void init_story_explosion(OverworldMapObject *explosion);
TimerTick_sub_80A9908 emitter_tick(OverworldMapObject *obj);
UnscalableResult forward_free_overworld_map_object(OverworldMapObject *map_object);

/* The state is a byte offset into the handler table off_80A98E8. */
enum {
    STATE_INIT_object_storyExplosionUpdate = 0,
    STATE_EMIT = 4,
    STATE_FREE_object_storyExplosionUpdate = 8
};

/* Runs the handler for the explosion's current state.
 * state_or_mask receives the state before the handler runs; freeing the object
 * then replaces it and also fills pass_or_after and offset_or_mask. */
static void update_story_explosion(Rec_update_story_explosion_object *object, u32 *state_or_mask,
                                   u32 *pass_or_after, u32 *offset_or_mask) {
    u8 state = object->unk_08;
    *state_or_mask = state;

    switch (state) {
    case STATE_INIT_object_storyExplosionUpdate:
        init_story_explosion((OverworldMapObject *)object);
        break;
    case STATE_EMIT:
        emitter_tick((OverworldMapObject *)object);
        break;
    case STATE_FREE_object_storyExplosionUpdate: {
        UnscalableResult freed = forward_free_overworld_map_object((OverworldMapObject *)object);
        *state_or_mask = freed.mask_or_addr;
        *pass_or_after = freed.pass_or_after;
        *offset_or_mask = freed.offset_or_mask;
        break;
    }
    default: /* past the end of the table: never happens */
        break;
    }
}

/* object_storyExplosionUpdate(r5 = object) */
Next object_storyExplosionUpdate(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r8 = R8;
    update_story_explosion(G(Rec_update_story_explosion_object, R5), &R1, &R2, &R3);
    (R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R8 = entry_r8);
    RETURN_TO_CALLER();
}

/* ── object_storyExplosionInit ── */
TimerTick_sub_80A9908 emitter_tick(OverworldMapObject *obj);

/* Marks the story explosion as active, copies two byte-sized spawn parameters
 * into its working slots, then runs the first tick of the explosion emitter. */
void init_story_explosion(OverworldMapObject *explosion) {
    explosion->CurState = CUR_STATE_UPDATE;
    explosion->Timer = explosion->Param2;
    explosion->ExtraWord28 = explosion->Param3;
    emitter_tick(explosion);
}

/* object_storyExplosionInit(r5 = explosion object); r1-r3 are left as the
 * emitter tick left them. */
Next object_storyExplosionInit(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_r8 = R8;
    init_story_explosion(G(OverworldMapObject, R5));
    (R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7, R8 = entry_r8);
    RETURN_TO_CALLER();
}

/* ── owMapObject_explosionEmitterTableSpawn_80A9908 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_80A9908;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80A9908 call_GetPositiveSignedRNG_sub_80A9908(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80A9908){ R0, R2, R3, R7 };
}

typedef struct { u32 r1, r2, r3; } call_SpawnOverworldMapObject_result_sub_80A9908;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_sub_80A9908 call_SpawnOverworldMapObject_sub_80A9908(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_sub_80A9908){ R1, R2, R3 };
}

/* owMapObject_explosionEmitterTableSpawn_80A9908: 080A9908-080A9A04 THUMB, bn6f asm29.s:9905
 * Emitter tick: two countdown timers on the emitter object (r5). Each time the first
 * timer runs out it reloads, spawns one object at a jittered point near the emitter,
 * and ticks the second timer. */

#define oEmitter_TableSelect       0x04  /* byte: spawn table (0 or 4) */
#define oEmitter_SpawnTimerReload  0x05  /* byte: reload value for the spawn timer */
#define oEmitter_RepeatTimerReload 0x06  /* byte: reload value for the repeat timer */
#define oEmitter_BaseX             0x0C  /* word: position added to every spawn */
#define oEmitter_BaseY             0x10  /* word */
#define oEmitter_BaseZ             0x14  /* word */
#define oEmitter_SpawnTimer        0x24  /* word: ticks every call, spawns when it runs out */
#define oEmitter_RepeatTimer       0x28  /* word: ticks only on spawn calls */

#define SPAWN_ARG_CLASS 0x20u
#define SPAWN_ARG_PARAM 0x02140001u  /* r4 passed to SpawnOverworldMapObject */


/* Tick the timer at obj+timer_field down by one. When it runs out, it reloads from the
 * byte at obj+reload_field. The new value is stored back either way. */
static TimerTick_sub_80A9908 tick_timer_sub_80A9908(OverworldMapObject *obj, u32 timer_field, u32 reload_field) {
    TimerTick_sub_80A9908 t;
    s32 old = (s32)LD32((u32)(uintptr_t)obj + timer_field);
    t.expired = (old <= 1);
    if (t.expired)
        t.value = LD8((u32)(uintptr_t)obj + reload_field);
    else
        t.value = (u32)old - 1;
    ST32((u32)(uintptr_t)obj + timer_field, t.value);
    return t;
}

/* Random offset in -7..8 taken from the 4-bit field of an RNG roll at the given bit shift. */
static s32 roll_nibble_jitter(u32 roll, u32 shift) {
    return (s32)((roll >> shift) & 0xF) - 7;
}

/* Spawn one object near the emitter. The first roll picks one of 8 entries (6 bytes each)
 * from a spawn table. The second roll jitters each axis of that entry, and the emitter's
 * base position is added. */
static void spawn_near_emitter(OverworldMapObject *obj) {
    u32 table_roll = call_GetPositiveSignedRNG_sub_80A9908().r0;
    s32 slot = (s32)table_roll % 8;  /* BIOS Div remainder: same sign rules as C % */
    Rec_spawn_near_emitter_entry *table = G(Rec_spawn_near_emitter_entry, LD32(A_off_80A999C + (u32)obj->Param1));
    Rec_spawn_near_emitter_entry *entry = &table[slot];

    u32 jitter_roll = call_GetPositiveSignedRNG_sub_80A9908().r0;
    s32 dx = (u32)entry->unk_00 + roll_nibble_jitter(jitter_roll, 0);
    s32 dy = (u32)entry->unk_02 + roll_nibble_jitter(jitter_roll, 8);
    s32 dz = (u32)entry->unk_04 + roll_nibble_jitter(jitter_roll, 16);

    u32 x = ((u32)dx << 16) + (u32)(u32)obj->X;
    u32 y = ((u32)dy << 16) + (u32)(u32)obj->Y;
    u32 z = ((u32)dz << 16) + (u32)(u32)obj->Z;

    call_SpawnOverworldMapObject_sub_80A9908(SPAWN_ARG_CLASS, x, y, z, SPAWN_ARG_PARAM);
}

/* One emitter tick. Returns the timer that was ticked last. */
TimerTick_sub_80A9908 emitter_tick(OverworldMapObject *obj) {
    TimerTick_sub_80A9908 spawn_timer = tick_timer_sub_80A9908(obj, oEmitter_SpawnTimer, oEmitter_SpawnTimerReload);
    if (!spawn_timer.expired)
        return spawn_timer;

    spawn_near_emitter(obj);
    return tick_timer_sub_80A9908(obj, oEmitter_RepeatTimer, oEmitter_RepeatTimerReload);
}

/* owMapObject_explosionEmitterTableSpawn_80A9908(r5 = emitter) -> r0 = new value of the last ticked timer, flags from it.
 * The generated wrappers clobber r4..r8, so the entry values are saved first and written
 * back afterwards, as the original's push/pop does. */
Next owMapObject_explosionEmitterTableSpawn_80A9908(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_r8 = R8;
    TimerTick_sub_80A9908 last = emitter_tick(G(OverworldMapObject, R5));
    (R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7, R8 = entry_r8);
    RETURN_TO_CALLER();
}

/* ── owMapObject_storyExplosionFree_80A9A04 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Story explosion cleanup: releases the explosion's overworld map object. The
 * callee's results are handed back to the caller unchanged. */
UnscalableResult forward_free_overworld_map_object(OverworldMapObject *map_object) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)map_object);
}

Next owMapObject_storyExplosionFree_80A9A04(void) {
    UnscalableResult res = forward_free_overworld_map_object(G(OverworldMapObject, R5));
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchAnimStateHandler ── */
/* Animation-state dispatcher for overworld map objects. The object's state byte
 * is a byte offset into the handler table (not scaled), so the states are
 * multiples of 4. */

enum {
    STATE_UPDATE_SPRITE = 0,
    STATE_ANIMATE = 4,
    STATE_FREE = 8
};

/* Leftover mask after freeing: every bit of the leftover values is replaced. */
#define REPLACE_ALL_BITS 0xFFFFFFFF

u32 update_ow_object_sprite(OverworldMapObject *sprite_addr);
void sprite_advanceAnimation(OverworldMapObject *sprite);
UnscalableResult free_overworld_map_object_sub_80A9A96(OverworldMapObject *map_object);

/* Run the handler for this object's animation state. Only the sprite update
 * produces a new value; the other states hand back the one passed in. */
static u32 dispatch_anim_state_handler(OverworldMapObject *object, u32 update_value, HandlerLeftovers *left) {
    UnscalableResult freed;

    switch (object->CurState) {
    case STATE_UPDATE_SPRITE:
        update_value = update_ow_object_sprite(object);
        break;
    case STATE_ANIMATE:
        sprite_advanceAnimation(object);
        break;
    case STATE_FREE:
        freed = free_overworld_map_object_sub_80A9A96(object);
        *left = (HandlerLeftovers){ freed.mask_or_addr, freed.pass_or_after, freed.offset_or_mask, REPLACE_ALL_BITS };
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }
    return update_value;
}

/* sprite_dispatchAnimStateHandler(r5 = object, r6 = value kept unless the sprite is updated) -> r6 */
Next sprite_dispatchAnimStateHandler(void) {
    HandlerLeftovers left = { 0 };
    R6 = dispatch_anim_state_handler(G(OverworldMapObject, R5), R6, &left);
    R1 = (R1 & ~left.done_mask) | left.second;
    R2 = (R2 & ~left.done_mask) | left.third;
    R3 = (R3 & ~left.done_mask) | left.fourth;
    RETURN_TO_CALLER();
}

/* ── ow_updateObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_ow_updateObjectSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ow_updateObjectSprite call_sprite_load_ow_updateObjectSprite(u32 r0, u32 r1, u32 r2, OverworldMapObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_ow_updateObjectSprite){ R4, R5 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result_ow_updateObjectSprite;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_ow_updateObjectSprite call_checkZCoordModifiers_8031612_ow_updateObjectSprite(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_ow_updateObjectSprite){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_ow_updateObjectSprite;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_ow_updateObjectSprite call_applyLayerEffectToOWObject_8035694_ow_updateObjectSprite(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_ow_updateObjectSprite){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_ow_updateObjectSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_ow_updateObjectSprite call_sprite_setPriority_8002E14_ow_updateObjectSprite(u32 r0, OverworldMapObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_ow_updateObjectSprite){ R2 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_updateObjectSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_ow_updateObjectSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_updateObjectSprite call_sprite_loadAnimationData_ow_updateObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_updateObjectSprite){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_ow_updateObjectSprite;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_ow_updateObjectSprite call_sprite_noShadow_ow_updateObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_ow_updateObjectSprite){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_ow_updateObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_animateCheckAttributeFlag_result;
/* register form: generated wrapper: sprite_animateCheckAttributeFlag has no typed C interface yet */
static inline call_sprite_animateCheckAttributeFlag_result call_sprite_animateCheckAttributeFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_animateCheckAttributeFlag);
    return (call_sprite_animateCheckAttributeFlag_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the overworld object sprite struct (guest r5) */
#define OWSPR_FLAGS        0x00
#define OWSPR_ANIMATION    0x04
#define OWSPR_PALETTE      0x05
#define OWSPR_CATEGORY     0x06
#define OWSPR_INDEX        0x07
#define OWSPR_ANIM_STATE   0x08
#define OWSPR_COORDS       0x0C
#define OWSPR_Z            0x14

/* Load and set up the sprite of an overworld object, then run its first animation frame.
 * Returns the object's Z coordinate (the original leaves it in r6). */
u32 update_ow_object_sprite(OverworldMapObject *sprite_addr) {
    OverworldMapObject *sprite = sprite_addr;
    u32 z;
    u32 groundZ;
    u32 layerResult;

    sprite->Flags = 3;
    call_sprite_load_ow_updateObjectSprite(0x80, sprite->Param3, sprite->Param4, sprite_addr);

    /* Apply the layer effect as if the object stood at the height given by the
     * map's Z modifiers, then restore its real Z coordinate. */
    z = (u32)sprite->Z;
    groundZ = call_checkZCoordModifiers_8031612_ow_updateObjectSprite((u32)(uintptr_t)sprite_addr + OWSPR_COORDS).r0;
    sprite->Z = groundZ << 16;
    layerResult = call_applyLayerEffectToOWObject_8035694_ow_updateObjectSprite((u32)(uintptr_t)sprite_addr + OWSPR_COORDS).r0;
    sprite->Z = z;

    call_sprite_setPriority_8002E14_ow_updateObjectSprite(layerResult, sprite_addr);
    call_sprite_setAnimation_ow_updateObjectSprite(sprite->Param1, ((ObjectHeader *)sprite_addr));
    call_sprite_loadAnimationData_ow_updateObjectSprite((u32)(uintptr_t)sprite_addr);
    call_sprite_noShadow_ow_updateObjectSprite((u32)(uintptr_t)sprite_addr);
    call_sprite_setPalette_ow_updateObjectSprite(sprite->Param2, (u32)(uintptr_t)sprite_addr);

    sprite->CurState = 4;
    /* r0-r5 and the flags are left as this last call sets them */
    call_sprite_animateCheckAttributeFlag((u32)(uintptr_t)sprite_addr);

    return z;
}

/* ow_updateObjectSprite(r5 = overworld object sprite) */
Next ow_updateObjectSprite(void) {
    R6 = update_ow_object_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_animateCheckAttributeFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_sprite_getFrameParameters_result_sprite_animateCheckAttributeFlag;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sprite_animateCheckAttributeFlag call_sprite_getFrameParameters_sprite_animateCheckAttributeFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sprite_animateCheckAttributeFlag){ R0 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_animateCheckAttributeFlag;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_animateCheckAttributeFlag call_sprite_update_sprite_animateCheckAttributeFlag(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_animateCheckAttributeFlag){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Animation tick for a sprite: advance its animation word by one step (upper half-word),
 * flag the sprite state when the current frame's attribute bit is set, then update the sprite. */
#define SPRITE_ANIM_WORD        0x14    /* sprite field: animation word, step in bits 16+ */
#define SPRITE_ANIM_STEP        0x20000 /* one animation step */
#define SPRITE_STATE            8       /* sprite field: state byte */
#define SPRITE_STATE_FLAGGED    8       /* state value set when the frame attribute bit is on */
#define FRAME_ATTRIBUTE_BIT     0x80    /* bit in the frame parameters that flags the sprite */

void sprite_advanceAnimation(OverworldMapObject *sprite) {
    /* Step the animation word forward. */
    sprite->Z = (u32)(u32)sprite->Z + SPRITE_ANIM_STEP;

    /* If the current frame carries the attribute bit, set the sprite's state. */
    u32 frameParams = call_sprite_getFrameParameters_sprite_animateCheckAttributeFlag((u32)(uintptr_t)sprite).r0;
    if (frameParams & FRAME_ATTRIBUTE_BIT)
        sprite->CurState = SPRITE_STATE_FLAGGED;

    /* Finish with the regular sprite update; its result and flags are left as they are. */
    call_sprite_update_sprite_animateCheckAttributeFlag(sprite);
}

/* sprite_animateCheckAttributeFlag: r5 = sprite. Results and flags come from sprite_update. */
Next sprite_animateCheckAttributeFlag(void) {
    sprite_advanceAnimation(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_stateFree_80A9A96 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline UnscalableResult call_FreeOverworldMapObject_sub_80A9A96(OverworldMapObject *r5) {
    return free_overworld_map_object_FreeOverworldMapObject(((ObjectHeader *)r5));
}

/* Frees the overworld map object whose pointer is in r5. FreeOverworldMapObject
 * leaves r0-r3, r5 and the flags as its own return state, and the wrapper call
 * keeps them in the guest registers, so nothing is copied back here. */
UnscalableResult free_overworld_map_object_sub_80A9A96(OverworldMapObject *map_object) {
    return call_FreeOverworldMapObject_sub_80A9A96(map_object);
}

/* owMapObject_stateFree_80A9A96(r5 = map object) -> r0-r3, r5, flags as FreeOverworldMapObject left them */
Next owMapObject_stateFree_80A9A96(void) {
    UnscalableResult result = free_overworld_map_object_sub_80A9A96(G(OverworldMapObject, R5));
    R1 = result.mask_or_addr;
    R2 = result.pass_or_after;
    R3 = result.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectBehaviorStep_80A9B70 ── */
/* Per-object behavior dispatch. The object's first parameter byte selects a
 * behavior record in byte_80A9AA0. Its current state is a byte offset into the
 * handler table at off_80A9B8C. The handler receives its own code address,
 * that offset, the record address and the object.
 */

#define BEHAVIOR_RECORD_SIZE 0x10

/* Calls one behavior handler through its code address.
 * register form: the handler reads r0, r1 and r7 directly, so they are set
 * from the parameters right before the call.
 */
void call_object_handler(u32 handler, u32 offset, u32 record) {
    R0 = handler;
    R1 = offset;
    R7 = record;
    GUEST_CALL_ADDR(handler);
}

/* Run the current behavior step of a battle object. */
static void dispatch_object_behavior_step(BattleObject *obj) {
    u32 record = A_byte_80A9AA0 + BEHAVIOR_RECORD_SIZE * obj->Param1;

    u32 handler_offset = obj->CurState;
    u32 handler = off_80A9B8C[handler_offset / sizeof(*off_80A9B8C)];

    call_object_handler(handler, handler_offset, record);
}

/* battle_dispatchObjectBehaviorStep_80A9B70 (r5 = object) */
Next battle_dispatchObjectBehaviorStep_80A9B70(void) {
    dispatch_object_behavior_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_spawnObjectFromConfig_80A9B9C ── */
/* ow_spawnObjectFromConfig_80A9B9C — bring a freshly spawned overworld object live.
 *
 * r5 = object state block, r7 = spawn config table entry. The routine:
 *   - marks the object "spawning" (state 3) and clears its timer (+0x24),
 *   - resolves the spawn flags from the config (+0/+2/+4): on a repeat spawn
 *     the object's event flag is (re)set and the companion flag cleared;
 *     on a first spawn the object is parked in state 1 instead,
 *   - loads the sprite described by the config (+6/+7) and applies the
 *     animation (+8), unk0x2c (+0xA), palette (+0xB), priority (+0xC, with
 *     0xFF meaning "derive from the object's layer/z") and flip (+0xD),
 *   - marks the object active (state 4 at +8) and calls eventFlagNpcUpdate_80A9C26 to finish.
 *
 * Everything the original leaves behind in r0-r3, r6 and the flags on exit is
 * produced by its last callee (eventFlagNpcUpdate_80A9C26), so it stays in the guest registers
 * untouched; r4/r5/r7-r12 are never written.
 */

/* register form: calls TestEventFlag outside this file, which has no typed C interface yet */
static u32 event_flag_set_sub_80A9B9C(u16 flag) {
    R0 = flag;
    GUEST_CALL(TestEventFlag);
    return !ZERO_FLAG();          /* TestEventFlag: Z set when the flag is clear */
}

/* register form: calls SetEventFlag outside this file, which has no typed C interface yet */
static void set_event_flag_sub_80A9B9C(u16 flag) {
    R0 = flag;
    GUEST_CALL(SetEventFlag);
}

/* register form: calls ClearEventFlag outside this file, which has no typed C interface yet */
static void clear_event_flag_sub_80A9B9C(u16 flag) {
    R0 = flag;
    GUEST_CALL(ClearEventFlag);
}

/* register form: calls sprite_load outside this file, which has no typed C interface yet */
static void load_object_sprite(u32 kind, u32 resourceId, u32 spriteIndex) {
    R0 = kind;
    R1 = resourceId;
    R2 = spriteIndex;
    GUEST_CALL(sprite_load);
}

/* register form: calls checkZCoordModifiers_8031612 outside this file, which has no typed C
 * interface yet; the original keeps the object's current z in r6 across this call, so it is
 * synced here to match the register state the callee was written against */
static u32 z_coord_modifiers(u32 physics, u32 savedZ) {
    R0 = physics;
    R6 = savedZ;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return R0;
}

/* register form: calls applyLayerEffectToOWObject_8035694 outside this file, which has no
 * typed C interface yet; its r0 return is the derived sprite priority */
static u32 apply_layer_effect(u32 physics) {
    R0 = physics;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return R0;
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C
 * interface yet */
static void set_sprite_priority(u32 priority) {
    R0 = priority;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void set_sprite_animation(u32 animation) {
    R0 = animation;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void load_sprite_animation_data(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_shadow_off(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setUnk0x2c outside this file, which has no typed C interface yet */
static void set_sprite_unk0x2c(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setUnk0x2c);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void set_sprite_palette(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setFlip outside this file, which has no typed C interface yet */
static void set_sprite_flip(u32 flip) {
    R0 = flip;
    GUEST_CALL(sprite_setFlip);
}

/* register form: calls eventFlagNpcUpdate_80A9C26 outside this file, which has no typed C interface yet.
 * It continues initialising the object still held in r5 (with r6/r7 alongside) and is the
 * last call of the original, so its r0-r2 leftovers and flags are this function's outputs. */
static void finish_object_init(void) {
    GUEST_CALL(eventFlagNpcUpdate_80A9C26);
}

/* Initialise a just-spawned overworld object from its config entry. */
static void spawn_ow_object(OverworldMapObject *obj, Rec_spawn_ow_object_cfg *cfg) {
    u32 priority;

    obj->Flags = 3;                      /* state 3: being initialised */
    obj->Timer = 0;              /* clear the object's timer/counter */

    if (event_flag_set_sub_80A9B9C(cfg->unk_00)) {
        /* Spawn already ran before: (re)set this object's event flag and
         * clear the companion flag at +4. */
        set_event_flag_sub_80A9B9C(cfg->unk_02);
        clear_event_flag_sub_80A9B9C(cfg->unk_04);
    } else {
        /* First spawn: put the object away in state 1 and clear its event flag. */
        obj->Flags = 1;
        clear_event_flag_sub_80A9B9C(cfg->unk_02);
    }

    load_object_sprite(0x80, cfg->unk_06, cfg->unk_07);

    priority = cfg->unk_0C;
    if (priority == 0xFF) {
        /* Priority 0xFF: derive it from the object's position. The computed z
         * is parked in the object's z field while the layer effect runs, then
         * the original value is put back. */
        u32 savedZ = obj->Z;
        obj->Z = z_coord_modifiers((uintptr_t)obj + 0xC, savedZ) << 16;
        priority = apply_layer_effect((uintptr_t)obj + 0xC);
        obj->Z = savedZ;
    }
    set_sprite_priority(priority);

    set_sprite_animation(cfg->unk_08);
    load_sprite_animation_data();
    sprite_shadow_off();
    set_sprite_unk0x2c((u32)cfg->unk_0A << 24);
    set_sprite_palette(cfg->unk_0B);
    set_sprite_flip(cfg->unk_0D);

    obj->CurState = 4;                  /* state 4: active */
    finish_object_init();
}

Next ow_spawnObjectFromConfig_80A9B9C(void) {
    spawn_ow_object(G(OverworldMapObject, R5), G(Rec_spawn_ow_object_cfg, R7));
    RETURN_TO_CALLER();
}

/* ── eventFlagNpcUpdate_80A9C26 ── */
/* ------------------------------------------------------------------ */
/* Register-form helpers: thin wrappers for game functions that have  */
/* no typed C interface yet.                                          */
/* ------------------------------------------------------------------ */

/* register form: calls TestEventFlag outside this file, which has no typed C interface yet */
static u32 test_event_flag(u32 flag) {
    R0 = flag;
    GUEST_CALL(TestEventFlag);
    return !ZERO_FLAG();          /* TestEventFlag: Z set if the flag is clear */
}

/* register form: calls SetEventFlag outside this file, which has no typed C interface yet */
static void set_event_flag_sub_80A9C26(u32 flags) {
    R0 = flags;
    GUEST_CALL(SetEventFlag);
}

/* register form: calls ClearEventFlag outside this file, which has no typed C interface yet */
static void clear_event_flag_sub_80A9C26(u32 flags) {
    R0 = flags;
    GUEST_CALL(ClearEventFlag);
}

/* register form: calls npc_isPlayerNearPos outside this file, which has no typed C interface yet */
static u32 event_npc_check(void) {
    /* r0 is deliberately NOT set here: the original passes along whatever
     * r0 the preceding TestEventFlag call left behind. */
    GUEST_CALL(npc_isPlayerNearPos);
    return R0;
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_set_animation_sub_80A9C26(u32 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_load_animation_data_sub_80A9C26(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_no_shadow_sub_80A9C26(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_effect_eventFlagNpcUpdate_80A9C26(u32 id) {
    R0 = id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls sprite_update outside this file, which has no typed C interface yet */
static void run_sprite_update(void) {
    GUEST_CALL(sprite_update);
}

/* ------------------------------------------------------------------ */
/* Event-flag driven object update.                                   */
/*                                                                    */
/* `script` (r7 in the original) points at a three-word flag record:  */
/*   +0: trigger flag that selects between the two states,            */
/*   +2: flag kept in sync with the object's idle/active state,       */
/*   +4: flag cleared once the object switches to its active state.   */
/*                                                                    */
/* `obj` (r5 in the original) is the object: +0 is its state byte,    */
/* +0x24 a word tracking whether the active animation is showing.     */
/* ------------------------------------------------------------------ */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_event_flag_object(OverworldMapObject *obj, Rec_update_event_flag_object_script *script) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)obj;
    u32 trigger_flag = script->unk_00;

    if (test_event_flag(trigger_flag)) {
        /* Trigger flag on: object enters state 3, raise the sync flag,
         * retire the one-shot flag. */
        obj->Flags = 3;
        set_event_flag_sub_80A9C26(script->unk_02);
        clear_event_flag_sub_80A9C26(script->unk_04);
    } else {
        /* Trigger flag off: object rests in state 1, sync flag cleared. */
        obj->Flags = 1;
        clear_event_flag_sub_80A9C26(script->unk_02);
    }

    if (test_event_flag(script->unk_00)) {
        if (event_npc_check() != 0) {
            /* Condition met: play the "appear" animation (with sound)
             * once, when not already showing it. */
            if (obj->Timer == 0) {
                obj->Timer = 1;
                sprite_set_animation_sub_80A9C26(3);
                sprite_load_animation_data_sub_80A9C26();
                sprite_no_shadow_sub_80A9C26();
                play_sound_effect_eventFlagNpcUpdate_80A9C26(0x1D8);   /* 0xD9 + 0xFF */
            }
        } else {
            /* Condition gone: play the "disappear" animation once, when
             * the active one is still up. */
            if (obj->Timer != 0) {
                sprite_set_animation_sub_80A9C26(5);
                sprite_load_animation_data_sub_80A9C26();
                sprite_no_shadow_sub_80A9C26();
                obj->Timer = 0;
            }
        }
    }

    run_sprite_update();
    R5 = kept_r5;
}

/* eventFlagNpcUpdate_80A9C26(r5 = object, r7 = flag script record)
 *
 * All register outputs (r0-r3 and nz/c/v) are whatever the final
 * sprite_update call leaves behind, and r4/r6/r10/lr are untouched,
 * so the adapter only forwards r5/r7 and returns. */
Next eventFlagNpcUpdate_80A9C26(void) {
    update_event_flag_object(G(OverworldMapObject, R5), G(Rec_update_event_flag_object_script, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_freeOverworldMapObject_80A9CA6 ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Behaviour step of a battle object: frees the overworld map object it refers to
 * and passes on whatever the release routine produced. */
static UnscalableResult free_overworld_map_object_for_battle_object(ObjectHeader *mapObject) {
    return free_overworld_map_object_FreeOverworldMapObject(mapObject);
}

/* battleObject_freeOverworldMapObject_80A9CA6(r5 = overworld map object) */
Next battleObject_freeOverworldMapObject_80A9CA6(void) {
    UnscalableResult res = free_overworld_map_object_for_battle_object(G(ObjectHeader, R5));
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── npc_isPlayerNearPos ── */
/* Returns 1 if the NPC at npc_ptr belongs to the player and its grid position
   is within the threshold of the player's position. Returns 0 otherwise. */
s32 npc_is_player_near(OverworldMapObject *npc_ptr)
{
    /* Ownership check: player[0x24] must equal npc[0x14] + table entry at +8 */
    s32 player_owner = eOWPlayerObject.Z;
    s32 npc_owner_adj = npc_ptr->Z + dword_80A9D00.unk_08;
    if (player_owner != npc_owner_adj)
        return 0;

    /* Player subpixel position */
    s32 player_x = eOWPlayerObject.X;
    s32 player_y = eOWPlayerObject.Y;

    /* NPC coords adjusted by the subpixel grid offsets stored in the data table */
    s32 npc_x = npc_ptr->X + dword_80A9D00.unk_00;
    s32 npc_y = npc_ptr->Y + dword_80A9D00.unk_04;

    /* Absolute difference in each axis */
    s32 dx = player_x - npc_x;
    if (dx < 0) dx = -dx;

    s32 dy = player_y - npc_y;
    if (dy < 0) dy = -dy;

    /* Both must be within the threshold (table entry at +0xC = 0x100000) */
    s32 limit = dword_80A9D00.unk_0C;
    if (dx > limit || dy > limit)
        return 0;

    return 1;
}

/* npc_isPlayerNearPos(r5 = NPC pointer) -> r0 = 1 if near, 0 otherwise */
Next npc_isPlayerNearPos(void) {
    R0 = (u32)npc_is_player_near(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_dispatchSpriteObjectState_80A9D10 ── */
/* Overworld sprite-object dispatcher. The object's state byte selects one of
 * three routines from the jump table:
 * 0 = ow_initSpriteObject, 1 = ow_spriteObjectUpdate, 2 = ow_stateFreeMapObject_80A9DB8.
 * The selected routine receives the toolkit and the object and leaves its
 * results in the guest registers; the object pointer survives the call
 * (the original pushes and pops it around the dispatch). */

/* Call the routine selected by the object's state byte.
 * register form: the target is reached through the game's jump table with
 * mov lr, pc / bx, and r4-r7 must be restored around the callee exactly as
 * the original's push {r4-r7} / pop {r4-r7} does; C cannot express that
 * around an indirect guest call without touching the registers directly. */
static u32 call_object_routine(u32 kind, u32 arg2, u32 arg5, u32 arg10) {
    u32 target = LD32(A_off_80A9D24 + kind);
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    R0 = target;               /* the original jumps with the table entry in r0 */
    R1 = kind;
    R2 = arg2;
    R5 = arg5;
    R10 = arg10;
    GUEST_CALL_ADDR(target);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return R0;
}

/* Run the routine for one overworld sprite object. */
static void run_object_routine(u32 extraArg, BattleObject *object, u32 objectAddr) {
    u32 kind = object->CurState;
    call_object_routine(kind, extraArg, objectAddr, A_eToolkit);
}

/* ow_dispatchSpriteObjectState_80A9D10(r2, r5 = object, r10 = toolkit) -> r2 r3 r4 r5 r8 r9 r10 r11 r12
 * The selected routine's register results are already in the guest registers
 * after the dispatch call, and the object pointer comes back unchanged, so the
 * adapter has nothing to write. */
Next ow_dispatchSpriteObjectState_80A9D10(void) {
    run_object_routine(R2, G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── ow_initSpriteObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; OverworldMapObject *r5; } call_ow_applyCutsceneDirOffset_result_ow_initSpriteObject;
/* register form: generated wrapper: ow_applyCutsceneDirOffset has no typed C interface yet */
static inline call_ow_applyCutsceneDirOffset_result_ow_initSpriteObject call_ow_applyCutsceneDirOffset_ow_initSpriteObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_applyCutsceneDirOffset);
    return (call_ow_applyCutsceneDirOffset_result_ow_initSpriteObject){ R1, R2, R3, G(OverworldMapObject, R5) };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_ow_initSpriteObject;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ow_initSpriteObject call_sprite_load_ow_initSpriteObject(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_ow_initSpriteObject){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_initSpriteObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_ow_initSpriteObject;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_initSpriteObject call_sprite_loadAnimationData_ow_initSpriteObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_initSpriteObject){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_initSpriteObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_ow_initSpriteObject;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_ow_initSpriteObject call_applyLayerEffectToOWObject_8035694_ow_initSpriteObject(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_ow_initSpriteObject){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_sprite_setPriority_8002E14_result_ow_initSpriteObject;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_ow_initSpriteObject call_sprite_setPriority_8002E14_ow_initSpriteObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_ow_initSpriteObject){ R2, R3 };
}

typedef struct { u32 r2, r8, r10, r11; } call_ow_spriteObjectUpdate_result;
/* register form: generated wrapper: ow_spriteObjectUpdate has no typed C interface yet */
static inline call_ow_spriteObjectUpdate_result call_ow_spriteObjectUpdate(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(ow_spriteObjectUpdate);
    return (call_ow_spriteObjectUpdate_result){ R2, R8, R10, R11 };
}

/* Initialize an overworld sprite object: mark active, set position, load
 * graphics/animation, apply layer effects, set behavior parameters,
 * then run the first update tick. */
void ow_init_sprite(u32 r5) {
    ST8(r5, 1);  /* mark sprite as active */

    /* Retrieve cutscene-adjusted position and facing */
    call_ow_applyCutsceneDirOffset_result_ow_initSpriteObject pos = call_ow_applyCutsceneDirOffset_ow_initSpriteObject(r5);
    r5 = (uintptr_t)pos.r5;

    /* Store position: current at +0xC, previous at +0x30 */
    ST32(r5 + 0xC, pos.r1);
    ST32(r5 + 0x10, pos.r2);
    ST32(r5 + 0x14, pos.r3);
    ST32(r5 + 0x30, pos.r1);
    ST32(r5 + 0x34, pos.r2);
    ST32(r5 + 0x38, pos.r3);

    /* Load sprite tileset: tile 0x80, dimensions 0x1C x 0x9E */
    call_sprite_load_result_ow_initSpriteObject loaded = call_sprite_load_ow_initSpriteObject(0x80, 0x1C, 0x9E, r5);
    r5 = loaded.r5;

    /* Set initial animation and load its frame data */
    call_sprite_setAnimation_ow_initSpriteObject(0, G(ObjectHeader, r5));
    call_sprite_loadAnimationData_result_ow_initSpriteObject anim = call_sprite_loadAnimationData_ow_initSpriteObject(r5);
    r5 = anim.r5;

    /* Disable shadow rendering for this object */
    call_sprite_noShadow_ow_initSpriteObject(G(ObjectHeader, r5));

    /* Apply the overworld map layer effect to the position fields */
    call_applyLayerEffectToOWObject_8035694_result_ow_initSpriteObject layer =
        call_applyLayerEffectToOWObject_8035694_ow_initSpriteObject(r5 + 0xC);
    r5 = layer.r5;

    /* Set the object's draw priority based on map layer */
    call_sprite_setPriority_8002E14_result_ow_initSpriteObject prio =
        call_sprite_setPriority_8002E14_ow_initSpriteObject(layer.r0, r5);

    /* Initialize frame animation counters */
    ST16(r5 + 0x24, 0);
    ST16(r5 + 0x26, 0);
    ST32(r5 + 0x28, 0x2AAAA);
    ST32(r5 + 0x2C, 0x16C1);

    /* Set movement mode (4) and clear sub-flag */
    ST8(r5 + 8, 4);
    ST8(r5 + 9, 0);

    /* Perform the first per-frame update */
    call_ow_spriteObjectUpdate(prio.r2, r5);
}

Next ow_initSpriteObject(void) {
    ow_init_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── ow_spriteObjectUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_ow_spriteObjectUpdate call_sprite_update(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_ow_spriteObjectUpdate){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_spriteObjectUpdate — per-frame update for one overworld sprite object.
 *
 * The object's current action byte selects which state handler to run, looked
 * up in the jump table at off_80A9DA4 (object_timerStateTick,
 * beastsp_updateMotion, object_tick8SetState, e_decelRiseUpdate,
 * cutscene_setStateActive_80A9EB6). After the state handler returns,
 * sprite_update advances the object's animation frame.
 *
 * The state handlers run on the live guest state: whatever they leave in the
 * high registers is part of this routine's contract.
 */

/* register form: the handler is reached through a jump table and its r8-r12
 * side effects must pass straight through to this routine's callers, so the
 * dispatch has to run on the live guest register file rather than through a
 * typed wrapper. */
u32 run_object_state_handler(u32 handler, u32 state, u32 r2, u32 r5) {
    u32 saved_r8 = R8;      /* the original preserves r8 across the dispatch */
    R0 = handler;           /* handlers are entered with r0 = handler address */
    R1 = state;             /* r1 = the state byte that selected the handler */
    R2 = r2;
    R5 = r5;
    GUEST_CALL_ADDR(handler);
    R8 = saved_r8;
    return R0;
}

/* Run the object's current state handler, then advance its sprite animation. */
call_sprite_update_result_ow_spriteObjectUpdate sprite_object_update(OverworldNPCObject *object, u32 object_addr, u32 handler_arg) {
    u32 action = object->CurAction;
    u32 handler = off_80A9DA4[action / sizeof(*off_80A9DA4)];   /* the action byte is a byte offset into the jump table */

    run_object_state_handler(handler, action, handler_arg, object_addr);
    return call_sprite_update(object_addr);
}

Next ow_spriteObjectUpdate(void) {
    call_sprite_update_result_ow_spriteObjectUpdate res = sprite_object_update(G(OverworldNPCObject, R5), R5, R2);
    R2 = res.passed_on;
    R3 = res.leftover;
    RETURN_TO_CALLER();
}

/* ── ow_stateFreeMapObject_80A9DB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8 call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9DB8(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8){ result.mask_or_addr, result.pass_or_after, result.offset_or_mask};
}

/* Free the overworld map object whose id is in r5 (the original pushes and pops
 * r4-r7/lr around the call, so those registers come back unchanged). Returns the
 * callee's results and flags as it left them. */
call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8 free_overworld_map_object_ow_stateFreeMapObject_80A9DB8(OverworldMapObject *object_id) {
    return call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9DB8(object_id);
}

Next ow_stateFreeMapObject_80A9DB8(void) {
    call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8 res = free_overworld_map_object_ow_stateFreeMapObject_80A9DB8(G(OverworldMapObject, R5));
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── object_timerStateTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_timerStateTick(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_object_timerStateTick(u32 object) {
    return load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object)).sum;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_timerStateTick(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    APPEAR_FRAME = 5,           /* frame of the wait on which the object is made visible */
    WAIT_FRAMES = 30,           /* length of the whole wait */
    SOUND_WAIT_OVER = 0x123,    /* sound effect played when the wait ends */
    ACTION_AFTER_WAIT = 4       /* action entered when the wait ends */
};

/* Tick for an object sitting in a timed waiting state.
 *
 * The object counts frames in its timer. On frame APPEAR_FRAME it is flagged
 * active and visible; once the count reaches WAIT_FRAMES the wait is over: the
 * timer restarts, the sprite switches to animation 1, its shadow is removed,
 * a sound plays (unless the object's first spawn parameter suppresses it) and
 * the object moves on to its next action. */
void timer_state_tick(OverworldMapObject *obj) {
    u32 timer = obj->Timer16 + 1;
    obj->Timer16 = timer;

    if (timer == APPEAR_FRAME) {
        obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
        return;
    }
    if (timer < WAIT_FRAMES)
        return;                        /* not done waiting yet */

    /* wait finished: restart the timer and reset the sprite */
    obj->Timer16 = 0;
    call_sprite_setAnimation_object_timerStateTick(1, (ObjectHeader *)obj);
    u32 anim = call_sprite_loadAnimationData_object_timerStateTick((uintptr_t)obj);
    call_sprite_noShadow_object_timerStateTick((ObjectHeader *)obj);

    if (obj->Param1 == 0)              /* a set parameter suppresses the sound */
        play_sound_effect(SOUND_WAIT_OVER, anim);

    obj->CurAction = ACTION_AFTER_WAIT;
}

/* object_timerStateTick: 080A9DC0-080A9DFE THUMB, bn6f asm29.s:9999
 *   inputs:  r5 lr   outputs: r5 r10   clobbers: nz c v r0-r3 lr
 *   preserved: r4 r5 r6 r7 r10 */
Next object_timerStateTick(void) {
    u32 obj = R5;
    timer_state_tick(G(OverworldMapObject, obj));
    R5 = obj;
    RETURN_TO_CALLER();
}

/* ── beastsp_updateMotion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_beastsp_updateMotion(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_beastsp_updateMotion(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

/* Beast sprite motion update: moves the sprite along Z with a changing speed and advances
 * its tick timer, switching animation at tick 12 and ending the cycle at tick 30. */

enum {
    BEASTSP_ANIM_SWITCH_TICK = 12,
    BEASTSP_TIMER_RESET_TICK = 30,
    BEASTSP_SWITCH_ANIMATION = 2,
    BEASTSP_CYCLE_END_ACTION = 8,
    BEASTSP_SWITCH_SOUND_EFFECT = 0x135
};

void beastsp_updateMotion_body(u32 sound_param, OverworldMapObject *sprite) {
    /* Apply the Z speed, then slow it by the deceleration */
    sprite->Z = sprite->Z + sprite->ExtraWord28;
    sprite->ExtraWord28 = sprite->ExtraWord28 - sprite->ExtraWord2c;

    /* Advance the 16-bit tick counter */
    u32 tick = sprite->Timer16 + 1;
    sprite->Timer16 = tick;

    if (tick == BEASTSP_ANIM_SWITCH_TICK) {
        /* Switch animation, with a sound when the first parameter is zero */
        if (sprite->Param1 == 0) {
            play_sound_effect(BEASTSP_SWITCH_SOUND_EFFECT, sound_param);
        }
        call_sprite_setAnimation_beastsp_updateMotion(BEASTSP_SWITCH_ANIMATION, (ObjectHeader *)sprite);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
        call_sprite_noShadow_beastsp_updateMotion((ObjectHeader *)sprite);
    } else if (tick >= BEASTSP_TIMER_RESET_TICK) {
        /* Reset the timer and move on to the next action */
        sprite->Timer16 = 0;
        sprite->CurAction = BEASTSP_CYCLE_END_ACTION;
    }
}

/* beastsp_updateMotion(r5 = sprite, r2 = sound param) */
Next beastsp_updateMotion(void) {
    beastsp_updateMotion_body(R2, G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_tick8SetState ── */
/* object_tick8SetState: 080A9E48-080A9E5E THUMB, bn6f asm29.s:10266 */

enum {
    TICK_PERIOD = 8,          /* frames before the object changes action */
    STATE_AFTER_PERIOD = 0x0C /* action number written when the period elapses;
                                 named for its role here, not for what the action does */
};

/* Advance the object's 16-bit tick counter by one frame. When the counter
 * reaches TICK_PERIOD, reset it and move the object to its next action.
 * The counter is in the field the battle object layout calls HP.
 * The sum is kept at full width so a wrap from 0xFFFF still counts as
 * reaching the period, matching the original's 32-bit compare. */
void tick_object_timer_object_tick8SetState(BattleObject *obj) {
    u32 ticks = obj->HP + 1;
    obj->HP = ticks;
    if (ticks < TICK_PERIOD)
        return;
    obj->HP = 0;
    obj->CurAction = STATE_AFTER_PERIOD;
}

/* object_tick8SetState(object base) -> object base unchanged */
Next object_tick8SetState(void) {
    tick_object_timer_object_tick8SetState(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_decelRiseUpdate ── */
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
OverworldMapObject *clear_cutscene_entry_flags(OverworldMapObject *mapObject);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_e_decelRiseUpdate(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_e_decelRiseUpdate(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

enum {
    RISE_FRAMES = 0x1e,            /* the rise lasts until the timer passes this */
    RISE_LAND_ANIM = 5,            /* animation shown on landing */
    RISE_STATE_LANDED = 0x10,      /* action once landed */
    RISE_LANDING_SOUND = 0xAE + 0xFF
};

/* Advance the height and decelerate every frame. When the rise timer expires,
 * switch to the landing animation (flip + animation + reload), remove the shadow,
 * clear the cutscene's entry event flags, teleport to the backup coordinates,
 * optionally play the landing sound, and mark the object as landed.
 * ExtraWord28 is the vertical velocity, ExtraWord2c the per-frame deceleration,
 * ExtraWord30/34/38 the backup X/Y/Z. Param1 == 0 asks for the landing sound,
 * Param2 is the sprite flip mode. */
void decel_rise_update(OverworldMapObject *obj) {
    obj->Z += obj->ExtraWord28;
    obj->ExtraWord28 -= obj->ExtraWord2c;

    u32 timer = obj->Timer16 + 1;
    obj->Timer16 = timer;
    if (timer <= RISE_FRAMES)
        return;

    /* Timer expired: begin the landing sequence */
    obj->Timer16 = 0;

    set_sprite_flip_sprite_setFlip(obj->Param2, (uintptr_t)obj);
    call_sprite_setAnimation_e_decelRiseUpdate(RISE_LAND_ANIM, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);

    call_sprite_noShadow_e_decelRiseUpdate((ObjectHeader *)obj);
    obj = clear_cutscene_entry_flags(obj);

    /* Teleport to the backup coordinates */
    obj->X = obj->ExtraWord30;
    obj->Y = obj->ExtraWord34;
    obj->Z = obj->ExtraWord38;

    if (obj->Param1 == 0) {
        play_sound_effect(RISE_LANDING_SOUND, obj->ExtraWord34);
    }

    obj->CurAction = RISE_STATE_LANDED;
}

/* e_decelRiseUpdate(r5 = object pointer, r10 = state) -> r5, r10 */
Next e_decelRiseUpdate(void) {
    decel_rise_update(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── cutscene_setStateActive_80A9EB6 ── */
/* Marks the cutscene state as active. The byte at offset 8 of eCutsceneState
 * is the active flag. The header has no name for it yet and keeps it inside
 * pad_08, so it is written through that array member. Touches nothing else. */
void mark_cutscene_state_active(void) {
    eCutsceneState.pad_08[0] = 1;
}

/* cutscene_setStateActive_80A9EB6: sets eCutsceneState+8 to 1 (cutscene running).
 * r4-r7 and r5 (listed as an output) are preserved untouched. */
Next cutscene_setStateActive_80A9EB6(void) {
    mark_cutscene_state_active();
    RETURN_TO_CALLER();
}

/* ── ow_logoutDispatchState ── */
/* Dispatch a logout sub-state by the byte at [object+8] into a 3-entry
 * jump table at off_80A9EE0:
 *   0 → ow_startLogoutEffect
 *   4 → sprite_frameTickMarkState8_80A9F30
 *   8 → ow_releaseMapObject
 * The original guards r4–r7 with push/pop around the indirect call. */

#define LOGOUT_STATE_OFFSET  8   /* byte offset of state index inside the object (r5) */
#define LOGOUT_TABLE         A_off_80A9EE0

static void logout_dispatch(OverworldMapObject *object_ptr) {
    u32 state_index = LD8((u32)(uintptr_t)object_ptr + LOGOUT_STATE_OFFSET);
    u32 target_addr = LD32(LOGOUT_TABLE + state_index);

    /* register form: preserve r4-r7 across the indirect jump-table call,
       matching the original's push/pop {r4-r7,lr} guard */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    GUEST_CALL_ADDR(target_addr);
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
}

Next ow_logoutDispatchState(void) {
    logout_dispatch(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_startLogoutEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; } call_ow_applyCutsceneDirOffset_result_ow_startLogoutEffect;
/* register form: generated wrapper: ow_applyCutsceneDirOffset has no typed C interface yet */
static inline call_ow_applyCutsceneDirOffset_result_ow_startLogoutEffect call_ow_applyCutsceneDirOffset_ow_startLogoutEffect(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_applyCutsceneDirOffset);
    return (call_ow_applyCutsceneDirOffset_result_ow_startLogoutEffect){ R1, R2, R3, R5 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_ow_startLogoutEffect;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ow_startLogoutEffect call_sprite_load_ow_startLogoutEffect(u32 r0, u32 r1, u32 r2, OverworldMapObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_ow_startLogoutEffect){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_startLogoutEffect(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_ow_startLogoutEffect;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_startLogoutEffect call_sprite_loadAnimationData_ow_startLogoutEffect(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_startLogoutEffect){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_startLogoutEffect(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_ow_startLogoutEffect;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_ow_startLogoutEffect call_applyLayerEffectToOWObject_8035694_ow_startLogoutEffect(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_ow_startLogoutEffect){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3; } call_sprite_setPriority_8002E14_result_ow_startLogoutEffect;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_ow_startLogoutEffect call_sprite_setPriority_8002E14_ow_startLogoutEffect(u32 r0, OverworldMapObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_ow_startLogoutEffect){ R1, R2, R3 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_ow_startLogoutEffect;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ow_startLogoutEffect call_PlaySoundEffect_ow_startLogoutEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ow_startLogoutEffect){ R4, R5, R6, R7, R10 };
}

void sprite_frame_tick(BattleObject *obj);
/* generated wrapper: sprite_frameTickMarkState8_80A9F30 calls its typed function sprite_frame_tick directly (C values, no guest registers) */
static inline void call_sub_80A9F30(u32 obj) {
    sprite_frame_tick(G(BattleObject, obj));
}

/* Start the internet "log out" overworld effect: positions the logout
 * sprite, loads its visuals, plays the sound, advances the state machine. */
static void ow_startLogoutEffect_impl(OverworldMapObject *r5, u32 r10) {
    /* state = LOGOUT_START (3) */
    r5->Flags = 3;

    /* Compute the screen-anchored position via the cutscene direction offset */
    call_ow_applyCutsceneDirOffset_result_ow_startLogoutEffect dir = call_ow_applyCutsceneDirOffset_ow_startLogoutEffect((uintptr_t)r5);
    r5->X = dir.r1;
    r5->Y = dir.r2;
    r5->Z = dir.r3;

    /* Instantiate the logout sprite (0x80 / 0x1C on layer 0) */
    call_sprite_load_ow_startLogoutEffect(0x80, 0x1C, 0, r5);
    call_sprite_setAnimation_ow_startLogoutEffect(0, (uintptr_t)r5);
    call_sprite_loadAnimationData_ow_startLogoutEffect((uintptr_t)r5);
    call_sprite_noShadow_ow_startLogoutEffect((uintptr_t)r5);

    /* Map the sprite onto the overworld depth layer */
    call_applyLayerEffectToOWObject_8035694_result_ow_startLogoutEffect layer =
        call_applyLayerEffectToOWObject_8035694_ow_startLogoutEffect((uintptr_t)r5 + 0xC);

    /* Set rendering priority based on the mapped position */
    call_sprite_setPriority_8002E14_result_ow_startLogoutEffect prio =
        call_sprite_setPriority_8002E14_ow_startLogoutEffect(layer.r0, r5);

    /* Play the "log out" sound (SFX 0x76) */
    call_PlaySoundEffect_ow_startLogoutEffect(SOUND_LOG_OUT_76, prio.r2);

    /* state = LOGOUT_DONE (4) */
    r5->CurState = 4;

    /* Advance the state machine */
    call_sub_80A9F30((uintptr_t)r5);
}

/* ow_startLogoutEffect(r5 = OW object, r10 = battle-state ptr) */
Next ow_startLogoutEffect(void) {
    ow_startLogoutEffect_impl(G(OverworldMapObject, R5), R10);
    RETURN_TO_CALLER();
}

/* ── sprite_frameTickMarkState8_80A9F30 ── */
/* Frame flag: when set, the object is marked for this frame. */
#define FRAME_FLAG_MARK_OBJECT 0x80
/* Object state written when the object is marked. */
#define OBJECT_STATE_MARKED 8

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Per-frame sprite work for one object:
 *  - read the current animation frame's flags; when the mark flag is set,
 *    the object's state becomes OBJECT_STATE_MARKED;
 *  - then advance the sprite animator and hand back what it reports. */
static SpriteUpdateResult tick_sprite_and_mark(BattleObject *obj) {
    u32 frame_flags = read_sprite_frame_params((ObjectHeader *)obj).attr_flags;

    if ((frame_flags & FRAME_FLAG_MARK_OBJECT) != 0)
        obj->CurState = OBJECT_STATE_MARKED;

    return sprite_update_frame((ObjectHeader *)obj);
}

/* Per-frame sprite tick for callers that do not use the animator's results. */
void sprite_frame_tick(BattleObject *obj) {
    tick_sprite_and_mark(obj);
}

/* sprite_frameTickMarkState8_80A9F30(r5 = object) -> r2 = address of the palette record; r8 is restored */
Next sprite_frameTickMarkState8_80A9F30(void) {
    u32 preserved_r8 = R8;
    SpriteUpdateResult update = tick_sprite_and_mark(G(BattleObject, R5));
    R2 = update.r2;
    R8 = preserved_r8;
    RETURN_TO_CALLER();
}

/* ── ow_releaseMapObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* FreeOverworldMapObject has no typed interface yet, so its four results are named by position. */
typedef struct { u32 status, detail1, detail2, detail3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_releaseMapObject;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result_ow_releaseMapObject call_FreeOverworldMapObject_ow_releaseMapObject(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)r5);
    return (call_FreeOverworldMapObject_result_ow_releaseMapObject){ result.value, result.mask_or_addr, result.pass_or_after, result.offset_or_mask, ((u32)result.flags_a + (u32)result.flags_b == 0), ((s32)((u32)result.flags_a + (u32)result.flags_b) < 0), ((u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a), (((~((u32)result.flags_a ^ (u32)result.flags_b) & ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >> 31) != 0) };
}

/* Release a map object slot on the overworld: hand the object to
 * FreeOverworldMapObject, which frees it and reports the release status and
 * related values. The caller only uses detail2 and detail3, which are
 * whatever FreeOverworldMapObject produced. */
static call_FreeOverworldMapObject_result_ow_releaseMapObject release_map_object(OverworldMapObject *object) {
    return call_FreeOverworldMapObject_ow_releaseMapObject(object);
}

/* ow_releaseMapObject(r5 = map object) -> r2 r3 from FreeOverworldMapObject */
Next ow_releaseMapObject(void) {
    call_FreeOverworldMapObject_result_ow_releaseMapObject released = release_map_object(G(OverworldMapObject, R5));
    R2 = released.detail2;
    R3 = released.detail3;
    RETURN_TO_CALLER();
}

/* ── ow_runObjectStateHandler ── */
/* The handlers of off_80A9F6C, called directly. */
ApproachStepResult init_object_sprite_ow_initObjectSprite(ObjectHeader *obj);
ApproachStepResult update_approach_object(OverworldMapObject *object);
UnscalableResult free_overworld_map_object_ow_stateFreeMapObject_80A9FFC(OverworldMapObject *objectSlot);

/* CurState is a byte offset into the handler table. */
enum {
    RUN_OW_INIT_OBJECT_SPRITE = 0,
    RUN_OW_UPDATE_APPROACH_OBJECT = 4,
    RUN_OW_STATE_FREE_MAP_OBJECT_80A9FFC = 8,
};

/* Run the current overworld state. Freeing the object leaves the approach step unchanged. */
static void run_object_state_handler_ow_runObjectStateHandler(
    OverworldMapObject *object, ObjectHeader *header,
    ApproachStepResult *approach, u32 *pass_or_after,
    u32 *mask_or_addr, u32 *offset_or_mask) {
    switch (object->CurState) {
    case RUN_OW_INIT_OBJECT_SPRITE:
        *approach = init_object_sprite_ow_initObjectSprite(header);
        break;

    case RUN_OW_UPDATE_APPROACH_OBJECT:
        *approach = update_approach_object(object);
        break;

    case RUN_OW_STATE_FREE_MAP_OBJECT_80A9FFC: {
        UnscalableResult freed =
            free_overworld_map_object_ow_stateFreeMapObject_80A9FFC(object);
        *mask_or_addr = freed.mask_or_addr;
        *pass_or_after = freed.pass_or_after;
        *offset_or_mask = freed.offset_or_mask;
        break;
    }

    default:
        /* Outside the three valid handler table entries. */
        break;
    }
}

/* ow_runObjectStateHandler(r5 = overworld object) */
Next ow_runObjectStateHandler(void) {
    ApproachStepResult approach = { .step = R4, .sprite.r2 = R2 };
    HandlerLeftovers left = { R1, R2, R3 };
    run_object_state_handler_ow_runObjectStateHandler(
        G(OverworldMapObject, R5), G(ObjectHeader, R5),
        &approach, &approach.sprite.r2, &left.second, &left.fourth);
    R1 = left.second;
    R2 = approach.sprite.r2;
    R3 = left.fourth;
    R4 = approach.step;
    RETURN_TO_CALLER();
}

/* ── ow_initObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_ow_initObjectSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ow_initObjectSprite call_sprite_load_ow_initObjectSprite(u32 r0, u32 r1, u32 r2, ObjectHeader *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_ow_initObjectSprite){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_initObjectSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_ow_initObjectSprite(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_initObjectSprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_ow_initObjectSprite;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_ow_initObjectSprite call_sprite_setPriority_8002E14_ow_initObjectSprite(u32 r0, ObjectHeader *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, r5);
    return (call_sprite_setPriority_8002E14_result_ow_initObjectSprite){ result.attributes, result.priorityMask };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_ow_initObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

u32 get_approach_target(u32 index);
/* generated wrapper: ow_getApproachTarget calls its typed function get_approach_target directly (C values, no guest registers) */
static inline u32 call_ow_getApproachTarget(u32 index) {
    return get_approach_target(index);
}

ApproachStepResult update_approach_object(OverworldMapObject *object);

/* Fields of the overworld approach object being initialized. */
enum {
    OBJ_FLAGS_ow_initObjectSprite       = 0x00,
    OBJ_TARGET_ID   = 0x04,
    OBJ_SPRITE_ID   = 0x05,
    OBJ_ANIMATION   = 0x06,
    OBJ_PRIORITY    = 0x07,
    OBJ_STATE       = 0x08,
    OBJ_TARGET      = 0x14,   /* result of ow_getApproachTarget */
    OBJ_FIELD_24    = 0x24
};

/* Set up an overworld approach object: load and configure its sprite, look up
 * what it approaches, then run its first update. */
ApproachStepResult init_object_sprite_ow_initObjectSprite(ObjectHeader *obj) {
    obj->Flags = 3;

    /* sprite with no shadow, using palette 0 */
    call_sprite_load_ow_initObjectSprite(0x80, 0x1C, LD8((uintptr_t)obj + OBJ_SPRITE_ID), obj);
    call_sprite_setAnimation_ow_initObjectSprite(LD8((uintptr_t)obj + OBJ_ANIMATION), obj);
    call_sprite_loadAnimationData_ow_initObjectSprite((uintptr_t)obj);
    call_sprite_noShadow_ow_initObjectSprite(obj);
    call_sprite_setPriority_8002E14_ow_initObjectSprite(LD8((uintptr_t)obj + OBJ_PRIORITY), obj);
    call_sprite_setPalette_ow_initObjectSprite(0, (uintptr_t)obj);

    ST32((uintptr_t)obj + OBJ_TARGET, call_ow_getApproachTarget(LD8((uintptr_t)obj + OBJ_TARGET_ID)));
    ST32((uintptr_t)obj + OBJ_FIELD_24, 0);
    ST8((uintptr_t)obj + OBJ_STATE, 4);

    return update_approach_object((OverworldMapObject *)obj);
}

/* ow_initObjectSprite(r5 = object) */
Next ow_initObjectSprite(void) {
    ApproachStepResult result = init_object_sprite_ow_initObjectSprite(G(ObjectHeader, R5));
    R2 = result.sprite.r2;
    R4 = result.step;
    RETURN_TO_CALLER();
}

/* ── ow_updateApproachObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_approach_target(u32 index);
/* generated wrapper: ow_getApproachTarget calls its typed function get_approach_target directly (C values, no guest registers) */
static inline u32 call_ow_getApproachTarget_ow_updateApproachObject(u32 index) {
    return get_approach_target(index);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_ow_updateApproachObject(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_updateApproachObject(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline SpriteUpdateResult call_sprite_update_ow_updateApproachObject(OverworldMapObject *r5) {
    return sprite_update_frame(((ObjectHeader *)r5));
}

/* Event flag 0x1640, split into the two immediates the flag routines take */
#define APPROACH_ARRIVED_FLAG_HI 0x16
#define APPROACH_ARRIVED_FLAG_LO 0x40

enum {
    APPROACH_OBJECT_KIND   = 0x04,   /* selects the approach target */
    APPROACH_OBJECT_POS    = 0x14,   /* 16.16 fixed-point coordinate */
    APPROACH_KIND_FLAGGED  = 8,      /* the kind that reports through the event flag */
    APPROACH_FLAGGED_COORD = 0x20,   /* whole-pixel coordinate at which the flag stays set */
    APPROACH_STEP_ow_updateApproachObject          = 0x10000 /* one pixel per update */
};

/* Move an overworld object one pixel towards its target, then animate its sprite.
 * For kind 8, the event flag is left set only while the object is at coordinate 0x20. */
ApproachStepResult update_approach_object(OverworldMapObject *object) {
    u32 step = 1;   /* stays 1 when the object is already at its target */
    u32 target = call_ow_getApproachTarget_ow_updateApproachObject(object->Param1);
    u32 position = object->Z;

    if (target != position) {
        if ((s32)target > (s32)position)
            step = APPROACH_STEP_ow_updateApproachObject;
        else
            step = 0u - APPROACH_STEP_ow_updateApproachObject;
        object->Z = position + step;
    }

    if (object->Param1 == APPROACH_KIND_FLAGGED) {
        call_SetEventFlagFromImmediate_ow_updateApproachObject(APPROACH_ARRIVED_FLAG_HI, APPROACH_ARRIVED_FLAG_LO);
        if (((u32)object->Z >> 16) != APPROACH_FLAGGED_COORD)
            call_ClearEventFlagFromImmediate_ow_updateApproachObject(APPROACH_ARRIVED_FLAG_HI, APPROACH_ARRIVED_FLAG_LO);
    }

    return (ApproachStepResult){ step, call_sprite_update_ow_updateApproachObject(object) };
}

/* ow_updateApproachObject(r5 = overworld object) */
Next ow_updateApproachObject(void) {
    ApproachStepResult result = update_approach_object(G(OverworldMapObject, R5));
    R2 = result.sprite.r2;
    R4 = result.step;
    RETURN_TO_CALLER();
}

/* ── ow_stateFreeMapObject_80A9FFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline UnscalableResult call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9FFC(OverworldMapObject *r5) {
    return free_overworld_map_object_FreeOverworldMapObject(((ObjectHeader *)r5));
}

/* ow_stateFreeMapObject_80A9FFC: state handler that frees an overworld map object.
 * The original pushes lr, calls FreeOverworldMapObject with r5, then pops pc,
 * so r0-r3, r5, the flags and the return target are whatever that callee leaves. */
UnscalableResult free_overworld_map_object_ow_stateFreeMapObject_80A9FFC(OverworldMapObject *objectSlot) {
    return call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9FFC(objectSlot);
}

Next ow_stateFreeMapObject_80A9FFC(void) {
    UnscalableResult result = free_overworld_map_object_ow_stateFreeMapObject_80A9FFC(G(OverworldMapObject, R5));
    R1 = result.mask_or_addr;
    R2 = result.pass_or_after;
    R3 = result.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── copyOamEntry_80AA004 ── */
/* Copy 16 bytes from the indexed entry in the oam-related table at byte_80AA01C
 * into the chip/pet header buffer at byte_2001130. Index is the low nybble of r0;
 * each entry is 16 bytes. */
void copy_oam_template(u32 index) {
    /* register form: calls CopyBytes outside this file, which has no typed C interface yet */
    R0 = A_byte_80AA01C + (index << 4);
    R1 = A_byte_2001130;
    R2 = 0x10;
    GUEST_CALL(CopyBytes);
}

Next copyOamEntry_80AA004(void) {
    copy_oam_template(R0);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_getApproachTarget ── */
/* Look up the signed byte at the given index of the table at byte_2001130
 * and return it shifted into the upper halfword (an integer in 16.16 fixed point). */
u32 get_approach_target(u32 index) {
    /* The approach target table has no header definition */
    s32 target = byte_2001130[index];

    return target << 16;
}

/* ow_getApproachTarget(r0 = index) -> r0 */
Next ow_getApproachTarget(void) {
    R0 = get_approach_target(R0);
    RETURN_TO_CALLER();
}

/* ── object_dispatchStep ── */
/* The object's current step is a byte offset into the handler table. */
enum {
    STEP_INIT_SPRITE = 0,
    STEP_APPROACH_TARGET = 4,
    STEP_FREE_OBJECT = 8
};

ApproachStepResult init_object_sprite_object_initSprite(ObjectHeader *obj);
ApproachStepResult step_approach_target(OverworldMapObject *object);
void free_overworld_map_object_ow_stateFreeMapObject_80AA0FC(OverworldMapObject *mapObject);

/* Run the handler for the object's current step: sprite initialisation,
 * approaching the target, or freeing the map object.
 * Only the first two produce a new approach result; otherwise the one passed in is returned. */
static ApproachStepResult dispatch_object_step(OverworldMapObject *object, ApproachStepResult approach) {
    switch (object->CurState) {
    case STEP_INIT_SPRITE:
        approach = init_object_sprite_object_initSprite((ObjectHeader *)object);
        break;
    case STEP_APPROACH_TARGET:
        approach = step_approach_target(object);
        break;
    case STEP_FREE_OBJECT:
        free_overworld_map_object_ow_stateFreeMapObject_80AA0FC(object);
        break;
    default:
        break; /* past the handler table: never happens */
    }
    return approach;
}

Next object_dispatchStep(void) {
    HandlerLeftovers left = { R1, R2, R3 };
    ApproachStepResult entry = { .step = R4, .sprite.r2 = R2 };
    ApproachStepResult result = dispatch_object_step(G(OverworldMapObject, R5), entry);
    R1 = left.second, R2 = result.sprite.r2, R3 = left.fourth;
    R4 = result.step;
    RETURN_TO_CALLER();
}

/* ── object_initSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_object_initSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_object_initSprite call_sprite_load_object_initSprite(u32 r0, u32 r1, u32 r2, ObjectHeader *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_object_initSprite){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_object_initSprite(u32 object) {
    load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, object));
}

ShadowClearResult clear_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_removeShadow calls its typed function clear_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_removeShadow_object_initSprite(ObjectHeader *object) {
    clear_shadow_flags(object);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_object_initSprite;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_object_initSprite call_sprite_setPriority_8002E14_object_initSprite(u32 r0, ObjectHeader *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, r5);
    return (call_sprite_setPriority_8002E14_result_object_initSprite){ result.attributes, result.priorityMask };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_object_initSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

u32 get_palette_work_byte_shifted(u32 offset);
/* generated wrapper: object_readPaletteWorkByteShifted_80AA134 calls its typed function get_palette_work_byte_shifted directly (C values, no guest registers) */
static inline u32 call_sub_80AA134(u32 offset) {
    return get_palette_work_byte_shifted(offset);
}

ApproachStepResult step_approach_target(OverworldMapObject *object);

/* Field offsets of the overworld object set up here (r5 in the original). */
enum {
    InitObj_Flags          = 0x00,
    InitObj_Param          = 0x04,  /* input to object_readPaletteWorkByteShifted_80AA134 */
    InitObj_SpriteIndex    = 0x05,
    InitObj_Animation      = 0x06,
    InitObj_SpritePriority = 0x07,
    InitObj_State          = 0x08,
    InitObj_ParamResult    = 0x14,  /* what object_readPaletteWorkByteShifted_80AA134 returned */
    InitObj_Unk24          = 0x24
};

enum {
    INIT_OBJ_FLAGS_VALUE     = 3,
    INIT_OBJ_STATE_VALUE     = 4,
    INIT_OBJ_SPRITE_LOAD_ARG = 0x80,
    INIT_OBJ_SPRITE_CATEGORY = 0x1C
};

/* Set up a newly spawned object: load its sprite, apply its animation, priority
 * and default palette without a shadow, then take the first approach step. */
ApproachStepResult init_object_sprite_object_initSprite(ObjectHeader *obj) {
    u32 param_result;

    obj->Flags = INIT_OBJ_FLAGS_VALUE;

    call_sprite_load_object_initSprite(INIT_OBJ_SPRITE_LOAD_ARG, INIT_OBJ_SPRITE_CATEGORY,
                     LD8((uintptr_t)obj + InitObj_SpriteIndex), obj);
    call_sprite_setAnimation_object_initSprite(LD8((uintptr_t)obj + InitObj_Animation), obj);
    call_sprite_loadAnimationData_object_initSprite((uintptr_t)obj);
    call_sprite_removeShadow_object_initSprite(obj);
    call_sprite_setPriority_8002E14_object_initSprite(LD8((uintptr_t)obj + InitObj_SpritePriority), obj);
    call_sprite_setPalette_object_initSprite(0, (uintptr_t)obj);

    param_result = call_sub_80AA134(LD8((uintptr_t)obj + InitObj_Param));
    ST32((uintptr_t)obj + InitObj_ParamResult, param_result);
    ST32((uintptr_t)obj + InitObj_Unk24, 0);
    ST8((uintptr_t)obj + InitObj_State, INIT_OBJ_STATE_VALUE);

    return step_approach_target((OverworldMapObject *)obj);
}

/* object_initSprite(r5 = object) -> r2, r4 as left by object_stepApproachTarget */
Next object_initSprite(void) {
    ApproachStepResult result = init_object_sprite_object_initSprite(G(ObjectHeader, R5));
    R2 = result.sprite.r2;
    R4 = result.step;
    RETURN_TO_CALLER();
}

/* ── object_stepApproachTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_palette_work_byte_shifted(u32 offset);
/* generated wrapper: object_readPaletteWorkByteShifted_80AA134 calls its typed function get_palette_work_byte_shifted directly (C values, no guest registers) */
static inline u32 call_sub_80AA134_object_stepApproachTarget(u32 offset) {
    return get_palette_work_byte_shifted(offset);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_object_stepApproachTarget(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_object_stepApproachTarget(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline SpriteUpdateResult call_sprite_update_object_stepApproachTarget(OverworldMapObject *r5) {
    return sprite_update_frame(((ObjectHeader *)r5));
}

/* Object fields */
enum {
    OBJECT_APPROACH_STATE    = 0x04,  /* byte: selects the target; 0 also drives the event flag */
    OBJECT_APPROACH_POSITION = 0x14   /* 16.16 fixed-point coordinate */
};

/* The two argument bytes of `movflag EVENT_1640` */
enum {
    APPROACH_FLAG_HI = 0x16,
    APPROACH_FLAG_LO = 0x40
};

#define APPROACH_STEP       0x10000  /* one whole unit per call, in 16.16 */
#define APPROACH_FLAG_PIXEL 0x20     /* whole-unit position at which the flag stays set */

/* Move the object one unit toward the target for its current state, update the
 * arrival flag in state 0, then update its sprite.
 * Returns what the original leaves in r4: the signed step that was applied,
 * or 1 if the object was already at the target. */
ApproachStepResult step_approach_target(OverworldMapObject *object) {
    s32 target = call_sub_80AA134_object_stepApproachTarget(object->Param1);
    s32 position = object->Z;
    u32 step = 1;

    if (target != position) {
        step = target > position ? APPROACH_STEP : -APPROACH_STEP;
        object->Z = position + step;
    }

    if (object->Param1 == 0) {
        /* The flag is set first, then cleared again unless the object is at the spot. */
        call_SetEventFlagFromImmediate_object_stepApproachTarget(APPROACH_FLAG_HI, APPROACH_FLAG_LO);
        if (((u32)object->Z >> 16) != APPROACH_FLAG_PIXEL)
            call_ClearEventFlagFromImmediate_object_stepApproachTarget(APPROACH_FLAG_HI, APPROACH_FLAG_LO);
    }

    return (ApproachStepResult){ step, call_sprite_update_object_stepApproachTarget(object) };
}

/* object_stepApproachTarget(r5 = object) -> r4 = step (r2 comes from sprite_update) */
Next object_stepApproachTarget(void) {
    ApproachStepResult result = step_approach_target(G(OverworldMapObject, R5));
    R2 = result.sprite.r2;
    R4 = result.step;
    RETURN_TO_CALLER();
}

/* ── ow_stateFreeMapObject_80AA0FC ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Release the overworld map object's slot and hand back what the release reports. */
static UnscalableResult release_map_object_ow_stateFreeMapObject_80AA0FC(OverworldMapObject *mapObject) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)mapObject);
}

/* State handler: free the overworld map object. Nothing else is computed here. */
void free_overworld_map_object_ow_stateFreeMapObject_80AA0FC(OverworldMapObject *mapObject) {
    release_map_object_ow_stateFreeMapObject_80AA0FC(mapObject);
}

/* ow_stateFreeMapObject_80AA0FC(r5 = map object) -> returns to the caller */
Next ow_stateFreeMapObject_80AA0FC(void) {
    UnscalableResult released = release_map_object_ow_stateFreeMapObject_80AA0FC(G(OverworldMapObject, R5));
    R1 = released.mask_or_addr;
    R2 = released.pass_or_after;
    R3 = released.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── palette_copyTableRow_80AA104 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 remainingCount, cursorAddr; bool carry, overflow; } call_CopyBytes_result;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result call_CopyBytes(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size of one palette-table row in bytes. */
enum { PALETTE_ROW_BYTES = 8 };

/* Copy the 8-byte palette-table row selected by rowIndex (row = 8 bytes)
 * into the palette copy work buffer. Always returns 0 (the original sets r0 = 0). */
u32 copy_palette_table_row(u32 rowIndex) {
    u32 rowAddr = A_byte_80AA11C + rowIndex * PALETTE_ROW_BYTES;
    call_CopyBytes(rowAddr, A_paletteCopyWorkBuffer, PALETTE_ROW_BYTES);
    return 0;
}

/* palette_copyTableRow_80AA104(r0 = row index) -> r0 = 0 */
Next palette_copyTableRow_80AA104(void) {
    R0 = copy_palette_table_row(R0);
    RETURN_TO_CALLER();
}

/* ── object_readPaletteWorkByteShifted_80AA134 ── */
/* Read a signed byte from the palette copy work buffer and return it
 * shifted into the upper halfword (value << 16). */
u32 get_palette_work_byte_shifted(u32 offset) {
    s32 value = paletteCopyWorkBuffer[offset];

    return value << 16;
}

/* object_readPaletteWorkByteShifted_80AA134(r0 = byte offset into paletteCopyWorkBuffer) -> r0 */
Next object_readPaletteWorkByteShifted_80AA134(void) {
    R0 = get_palette_work_byte_shifted(R0);
    RETURN_TO_CALLER();
}

/* ── ow_dispatchRevealObjectState_80AA140 ── */
/* the handlers of off_80AA154 (typed functions, called directly) */
void init_ow_object_sprite(OverworldMapObject *object);
void reveal_object_on_flag(ObjectHeader *obj);
void update_object_free_on_frame_flag(ObjectHeader *object);
/* Byte at +8 of the object: current state, stored as a byte offset into the handler table
 * (0 = ow_initRevealObjectSprite_80AA160, 4 = object_revealOnFlag, 8 = object_updateFreeOnFrameFlag). */
#define REVEAL_OBJECT_STATE 8

/* Selectors of off_80AA154 (a byte offset; the ROM words, in order: 0x080aa161, 0x080aa195, 0x080aa1c9). */
enum {
    RUN_OW_INIT_REVEAL_OBJECT_SPRITE_80AA160 = 0,
    RUN_OBJECT_REVEAL_ON_FLAG = 4,
    RUN_OBJECT_UPDATE_FREE_ON_FRAME_FLAG = 8,
};

/* Run the handler for the reveal object's current state. */
static void dispatch_reveal_object_state(OverworldMapObject *object, ObjectHeader *obj, ObjectHeader *object_2) {
    u32 state = object->CurState;

    switch (state) {
    case RUN_OW_INIT_REVEAL_OBJECT_SPRITE_80AA160:
        init_ow_object_sprite(object);
        break;
    case RUN_OBJECT_REVEAL_ON_FLAG:
        reveal_object_on_flag(obj);
        break;
    case RUN_OBJECT_UPDATE_FREE_ON_FRAME_FLAG:
        update_object_free_on_frame_flag(object_2);
        break;
    default:   /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2003b5f0) */
        break;
    }
}

/* ow_dispatchRevealObjectState_80AA140(r5 = object) */
Next ow_dispatchRevealObjectState_80AA140(void) {
    dispatch_reveal_object_state(G(OverworldMapObject, R5), G(ObjectHeader, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── ow_initRevealObjectSprite_80AA160 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80AA160;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80AA160 call_sprite_load_sub_80AA160(u32 r0, u32 r1, u32 r2, OverworldMapObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sub_80AA160){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80AA160(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_80AA160;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80AA160 call_sprite_loadAnimationData_sub_80AA160(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80AA160){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80AA160(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_sub_80AA160;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_sub_80AA160 call_applyLayerEffectToOWObject_8035694_sub_80AA160(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_sub_80AA160){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3; } call_sprite_setPriority_8002E14_result_sub_80AA160;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_80AA160 call_sprite_setPriority_8002E14_sub_80AA160(u32 r0, OverworldMapObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_80AA160){ R1, R2, R3 };
}

void reveal_object_on_flag(ObjectHeader *obj);
/* generated wrapper: object_revealOnFlag calls its typed function reveal_object_on_flag directly (C values, no guest registers) */
static inline void call_object_revealOnFlag(u32 obj) {
    reveal_object_on_flag(G(ObjectHeader, obj));
}

#define OBJ_FLAGS_OFFSET        0x00
#define OBJ_STATE_OFFSET        0x08
#define OBJ_LAYER_DATA_OFFSET   0x0C  /* part of the object handed to the layer effect */

#define OBJ_INIT_FLAGS          3
#define OBJ_INIT_STATE          4
#define OBJ_INIT_ANIMATION      2

/* Set up an overworld object's sprite: load it, start its animation without a
 * shadow, place it on the right layer, then reveal it if its flag allows. */
void init_ow_object_sprite(OverworldMapObject *object) {
    object->Flags = OBJ_INIT_FLAGS;

    call_sprite_load_sub_80AA160(0x80, 0x1C, 0x82, object);
    call_sprite_setAnimation_sub_80AA160(OBJ_INIT_ANIMATION, (uintptr_t)object);
    call_sprite_loadAnimationData_sub_80AA160((uintptr_t)object);
    call_sprite_noShadow_sub_80AA160((uintptr_t)object);

    /* The layer effect picks the priority that the sprite is then given. */
    u32 priority = call_applyLayerEffectToOWObject_8035694_sub_80AA160((uintptr_t)object + OBJ_LAYER_DATA_OFFSET).r0;
    call_sprite_setPriority_8002E14_sub_80AA160(priority, object);

    object->CurState = OBJ_INIT_STATE;
    call_object_revealOnFlag((uintptr_t)object);
}

/* ow_initRevealObjectSprite_80AA160(r5 = overworld object) */
Next ow_initRevealObjectSprite_80AA160(void) {
    init_ow_object_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_revealOnFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntryFlagPair groundman_entry_flag_pair(u32 add_value);
/* generated wrapper: groundmanMinigame_getEntryFlagPair_8143B5E calls its typed function groundman_entry_flag_pair directly (C values, no guest registers) */
static inline u32 call_groundmanMinigame_getEntryFlagPair_8143B5E(u32 add_value) {
    return groundman_entry_flag_pair(add_value).first;
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_object_revealOnFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_revealOnFlag(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    REVEAL_OBJ_ANIM_REVEALED  = 1,
    REVEAL_OBJ_STATE_REVEALED = 8,
    REVEAL_SHAKE_INTENSITY    = 2,
    REVEAL_SHAKE_DURATION     = 0x14,
    REVEAL_SOUND              = 0x17B
};

/* Once the object's event flag is set, switch it to its revealed animation with a screen
 * shake and sound effect. The sprite is updated either way, and that update is returned. */
static SpriteUpdateResult reveal_object_and_update(ObjectHeader *obj) {
    OverworldMapObject *map_object = (OverworldMapObject *)obj;
    /* Param1: which GroundMan minigame entry this object belongs to */
    u32 flag = call_groundmanMinigame_getEntryFlagPair_8143B5E(map_object->Param1);

    if (!call_TestEventFlag_object_revealOnFlag(flag)) {   /* the flag is set */
        call_sprite_setAnimation_object_revealOnFlag(REVEAL_OBJ_ANIM_REVEALED, obj);
        load_sprite_animation_data_sprite_loadAnimationData(obj);

        /* the sound effect takes the value that the shake setup returns as its parameter */
        u32 sound_param = camera_initShakeEffect(REVEAL_SHAKE_INTENSITY, REVEAL_SHAKE_DURATION);
        play_sound_effect(REVEAL_SOUND, sound_param);

        map_object->CurState = REVEAL_OBJ_STATE_REVEALED;
    }

    return sprite_update_frame(obj);
}

void reveal_object_on_flag(ObjectHeader *obj) {
    reveal_object_and_update(obj);
}

/* object_revealOnFlag(r5 = object); r2 is left as the sprite update sets it */
Next object_revealOnFlag(void) {
    R2 = reveal_object_and_update(G(ObjectHeader, R5)).r2;
    RETURN_TO_CALLER();
}

/* ── object_updateFreeOnFrameFlag ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Frame-parameter bit that asks for the object to be freed. */
#define FRAME_FLAG_FREE_OBJECT 0x80

/* Free the overworld map object if its current animation frame carries the
 * free flag, then advance its sprite (this still happens on the freeing frame). */
static SpriteUpdateResult free_on_frame_flag_and_update_sprite(ObjectHeader *object) {

    ObjectHeader *header = object;

    if (read_sprite_frame_params(header).attr_flags & FRAME_FLAG_FREE_OBJECT)
        free_overworld_map_object_FreeOverworldMapObject(object);

    return sprite_update_frame(header);
}

void update_object_free_on_frame_flag(ObjectHeader *object) {
    free_on_frame_flag_and_update_sprite(object);
}

/* object_updateFreeOnFrameFlag(object in the R5 register) -> R2 as left by sprite_update */
Next object_updateFreeOnFrameFlag(void) {
    R2 = free_on_frame_flag_and_update_sprite(G(ObjectHeader, R5)).r2;
    RETURN_TO_CALLER();
}

/* ── object_dispatchStateHandler_80AA1E0 ── */
void npc_init_sprite_and_save_home_pos(OverworldMapObject *npc_addr);
void update_object_on_timer(OverworldMapObject *object);
void update_sprite_frame_sub_80AA282(OverworldMapObject *sprite);
void wait_timer_step_object_waitTimerUpdate(u32 object);

/* The state byte is a byte offset into the handler table, so the states step by 4. */
enum {
    STATE_INIT_sub_80AA1E0 = 0,
    STATE_FALL = 4,
    STATE_ARM_WAIT = 8,
    STATE_WAIT = 12
};

/* Run the handler for this map object's current state. */
static void run_object_state(OverworldMapObject *object, u32 object_addr) {
    switch (object->CurState) {
    case STATE_INIT_sub_80AA1E0:
        npc_init_sprite_and_save_home_pos(object);
        break;
    case STATE_FALL:
        update_object_on_timer(object);
        break;
    case STATE_ARM_WAIT:
        update_sprite_frame_sub_80AA282(object);
        break;
    case STATE_WAIT:
        wait_timer_step_object_waitTimerUpdate(object_addr);
        break;
    default:
        break; /* past the end of the table: never happens */
    }
}

Next object_dispatchStateHandler_80AA1E0(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    run_object_state(G(OverworldMapObject, R5), R5);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── npc_initSpriteAndSaveHomePos_80AA204 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_npc_initSpriteAndSaveHomePos_80AA204(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

void update_object_on_timer(OverworldMapObject *object);
/* generated wrapper: object_updateOnTimerExpire calls its typed function update_object_on_timer directly (C values, no guest registers) */
static inline void call_object_updateOnTimerExpire(OverworldMapObject *object) {
    update_object_on_timer(object);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(u32 object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

enum {
    NPC_SPRITE_LOAD_FLAGS_npc_initSpriteAndSaveHomePos_80AA204 = 0x80,
    NPC_SPRITE_CATEGORY_npc_initSpriteAndSaveHomePos_80AA204 = 0x1C,
    NPC_SPRITE_INDEX_npc_initSpriteAndSaveHomePos_80AA204 = 0x82,
    NPC_INITIAL_ANIMATION = 0
};

/* NPC initialisation: load its sprite, apply the layer effect for where it
 * stands, remember its spawn point as "home" and move on to the update state. */
void npc_init_sprite_and_save_home_pos(OverworldMapObject *npc_addr) {
    ObjectHeader *header = (ObjectHeader *)npc_addr;

    npc_addr->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(NPC_SPRITE_LOAD_FLAGS_npc_initSpriteAndSaveHomePos_80AA204, NPC_SPRITE_CATEGORY_npc_initSpriteAndSaveHomePos_80AA204, NPC_SPRITE_INDEX_npc_initSpriteAndSaveHomePos_80AA204, header);
    call_sprite_setAnimation_npc_initSpriteAndSaveHomePos_80AA204(NPC_INITIAL_ANIMATION, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* the layer effect is chosen from the object's coordinates */
    u32 priority = apply_layer_effect_to_ow_object((uintptr_t)&npc_addr->X);
    set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)npc_addr);

    /* home position = spawn position */
    s32 x = npc_addr->X;
    s32 y = npc_addr->Y;
    s32 z = npc_addr->Z;
    npc_addr->ExtraWord28 = x;
    npc_addr->ExtraWord2c = y;
    npc_addr->ExtraWord30 = z;

    npc_addr->Timer = 0;
    npc_addr->CurState = CUR_STATE_UPDATE;

    /* what this leaves behind is also what this function returns */
    call_object_updateOnTimerExpire(npc_addr);
}

/* npc_initSpriteAndSaveHomePos_80AA204(r5 = NPC object) */
Next npc_initSpriteAndSaveHomePos_80AA204(void) {
    npc_init_sprite_and_save_home_pos(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateOnTimerExpire ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_updateOnTimerExpire(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r3, r4, r5; bool c, v; } call_sprite_loadAnimationData_result_object_updateOnTimerExpire;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_updateOnTimerExpire call_sprite_loadAnimationData_object_updateOnTimerExpire(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_updateOnTimerExpire){ R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result_object_updateOnTimerExpire;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result_object_updateOnTimerExpire call_camera_initShakeEffect_80302a8_object_updateOnTimerExpire(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result_object_updateOnTimerExpire){ R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_updateOnTimerExpire;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_updateOnTimerExpire call_PlaySoundEffect_object_updateOnTimerExpire(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_updateOnTimerExpire){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_object_updateOnTimerExpire;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_updateOnTimerExpire call_sprite_update_object_updateOnTimerExpire(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_updateOnTimerExpire){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Counts the object's timer down by 5.0 (16.16 fixed point) each frame. When it runs out,
 * it resets the timer, starts the expire animation, shakes the camera, plays two sound
 * effects and sets the object's state byte to 8. Then it always updates the sprite. */
#define OBJ_TIMER_FIELD   0x14
#define OBJ_STATE_FIELD   0x08
#define TIMER_STEP        (5u << 16)

void update_object_on_timer(OverworldMapObject *object) {
    u32 timer = (u32)object->Z;
    object->Z = timer - TIMER_STEP;

    /* Timer still running (signed compare, as the original's bge) */
    if ((s32)timer >= (s32)TIMER_STEP) {
        call_sprite_update_object_updateOnTimerExpire(object);
        return;
    }

    /* Timer expired: reset it and play the expire effects */
    object->Z = 0;
    call_sprite_setAnimation_object_updateOnTimerExpire(1, ((ObjectHeader *)object));
    object = G(OverworldMapObject, call_sprite_loadAnimationData_object_updateOnTimerExpire((u32)(uintptr_t)object).r5);

    /* Each sound/shake call passes r2 on to the next, as the original does */
    u32 effect_r2 = call_camera_initShakeEffect_80302a8_object_updateOnTimerExpire(1, 10).r2;
    effect_r2 = call_PlaySoundEffect_object_updateOnTimerExpire(0xDA, effect_r2).r2;
    object = G(OverworldMapObject, call_PlaySoundEffect_object_updateOnTimerExpire(0xC0, effect_r2).r5);

    object->CurState = 8;
    call_sprite_update_object_updateOnTimerExpire(object);
}

/* The original pops r4-r7 on return, so restore the entry values of the preserved registers
 * after the callees have changed them. The flags and r0-r3 are left by sprite_update. */
Next object_updateOnTimerExpire(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7, entry_r5 = R5;
    update_object_on_timer(G(OverworldMapObject, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80AA282 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
RngStep advance_rng_GetRNG(void);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    FRAME_FLAG_LANDING     = 0x80, /* frame attribute: the falling object has landed */
    WAIT_TIMER_RANDOM_MASK = 0x1F,
    WAIT_TIMER_MIN_FRAMES  = 8,    /* the landing wait is 8..39 frames */
    STATE_LANDING_WAIT     = 0x0C
};

/* On a landing frame, arm a random wait timer and move the object to the
 * waiting state. The sprite is then updated on every call. */
static SpriteUpdateResult arm_landing_wait_and_update_sprite(OverworldMapObject *sprite) {
    u32 frame_flags = read_sprite_frame_params((ObjectHeader *)sprite).attr_flags;

    if (frame_flags & FRAME_FLAG_LANDING) {
        sprite->Flags = OBJECT_FLAG_ACTIVE;
        u32 random = advance_rng_GetRNG().result;
        sprite->Timer = (random & WAIT_TIMER_RANDOM_MASK) + WAIT_TIMER_MIN_FRAMES;
        sprite->CurState = STATE_LANDING_WAIT;
    }

    return sprite_update_frame((ObjectHeader *)sprite);
}

void update_sprite_frame_sub_80AA282(OverworldMapObject *sprite) {
    arm_landing_wait_and_update_sprite(sprite);
}

/* sub_80AA282(r5 = sprite) -> r1..r3: left by sprite_update */
Next sub_80AA282(void) {
    SpriteUpdateResult update = arm_landing_wait_and_update_sprite(G(OverworldMapObject, R5));
    R1 = update.r1;
    R2 = update.r2;
    R3 = update.r3;
    RETURN_TO_CALLER();
}

/* ── object_waitTimerUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_waitTimerUpdate(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result_object_waitTimerUpdate;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_waitTimerUpdate call_sprite_loadAnimationData_object_waitTimerUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_waitTimerUpdate){ R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_object_waitTimerUpdate;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_waitTimerUpdate call_sprite_update_object_waitTimerUpdate(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_waitTimerUpdate){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_waitTimerUpdate: 080AA2A8-080AA2D8 THUMB, bn6f asm29.s:11205
 * Counts down the object's wait timer. When it runs out, switches the object
 * to its post-wait state, reloads its animation, and copies the saved
 * position words into the active slots. Always ends by running sprite_update. */

#define OBJECT_STATE         0x00  /* state byte; 3 = wait finished */
#define OBJECT_NEXT_STATE    0x08  /* state byte entered after the wait (4) */
#define OBJECT_ACTIVE_WORDS  0x0C  /* three words the next state reads */
#define OBJECT_SAVED_WORDS   0x28  /* three words saved for the next state */
#define OBJECT_WAIT_TIMER    0x24  /* frames left to wait */

void wait_timer_step_object_waitTimerUpdate(u32 object) {
    s32 frames_before = (s32)LD32(object + OBJECT_WAIT_TIMER);
    ST32(object + OBJECT_WAIT_TIMER, (u32)frames_before - 1u);

    /* Still waiting: just update the sprite. */
    if (frames_before <= 1) {
        /* Wait over: enter the wait-finished state and reload the animation. */
        ST8(object + OBJECT_STATE, 3);
        call_sprite_setAnimation_object_waitTimerUpdate(0, G(ObjectHeader, object));
        object = call_sprite_loadAnimationData_object_waitTimerUpdate(object).r5;

        /* Copy the saved words into the active slots. */
        ST32(object + OBJECT_ACTIVE_WORDS + 0, LD32(object + OBJECT_SAVED_WORDS + 0));
        ST32(object + OBJECT_ACTIVE_WORDS + 4, LD32(object + OBJECT_SAVED_WORDS + 4));
        ST32(object + OBJECT_ACTIVE_WORDS + 8, LD32(object + OBJECT_SAVED_WORDS + 8));

        ST8(object + OBJECT_NEXT_STATE, 4);
    }

    call_sprite_update_object_waitTimerUpdate(G(OverworldMapObject, object));
}

/* object_waitTimerUpdate(r5 = object) */
Next object_waitTimerUpdate(void) {
    wait_timer_step_object_waitTimerUpdate(R5);
    RETURN_TO_CALLER();
}

/* ── battle_object_dispatchSpriteState3_80AA2D8 ── */
/* Sprite-state-3 selector values (the state byte steps by 4, indexing the jump table). */
enum {
    SPRITE_STATE3_INIT = 0,
    SPRITE_STATE3_UPDATE = 4,
    SPRITE_STATE3_DONE = 8
};

/* register form: calls object_initSpriteState3 outside this file, which has no typed C interface yet */
static void call_init_sprite_state3(void) {
    GUEST_CALL(object_initSpriteState3_80AA2F8);
}

/* register form: calls ow_npc_updateSpriteForCutscene_80AA322 outside this file, which has no typed C interface yet */
static void call_sprite_state3_update(void) {
    GUEST_CALL(ow_npc_updateSpriteForCutscene_80AA322);
}

/* register form: calls ow_deleteMapObject outside this file, which has no typed C interface yet */
static void call_sprite_state3_done(void) {
    GUEST_CALL(ow_deleteMapObject);
}

/* Jump-table dispatch for sprite-state-3: pick the handler from the object's
 * current state byte (init, update or done) and call it. */
static void dispatch_sprite_state3(BattleObject *obj) {
    u32 state = obj->CurState;
    if (state == SPRITE_STATE3_INIT)
        call_init_sprite_state3();
    else if (state == SPRITE_STATE3_UPDATE)
        call_sprite_state3_update();
    else if (state == SPRITE_STATE3_DONE)
        call_sprite_state3_done();
}

/* battle_object_dispatchSpriteState3_80AA2D8(r5 = battle object) -> tail-dispatch to a sprite-state-3 handler */
Next battle_object_dispatchSpriteState3_80AA2D8(void) {
    dispatch_sprite_state3(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initSpriteState3_80AA2F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_object_initSpriteState3_80AA2F8(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initSpriteState3_80AA2F8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_initSpriteState3_80AA2F8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
void refresh_npc_sprite(void);

/* object_initSpriteState3_80AA2F8: 080AA2F8-080AA322 THUMB.
 * Sets up an overworld map object: marks it active and visible, loads its sprite,
 * starts animation 0 with its animation data and no shadow, moves it to state 4,
 * then runs the follow-up NPC sprite refresh. */

enum {
    MAP_SPRITE_LOAD_FLAGS = 0x80,
    MAP_SPRITE_CATEGORY = 0x1C,
    MAP_SPRITE_INDEX = 0x98,
    /* state of an overworld map object once its sprite is set up (the shared
     * state names are for battle and NPC objects) */
    MAP_OBJECT_STATE_READY = 4,
    /* mode the NPC sprite refresh runs in after this setup */
    NPC_REFRESH_MODE_INIT = 1
};

void init_sprite_state3(OverworldMapObject *object) {
    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    call_sprite_load_object_initSpriteState3_80AA2F8(MAP_SPRITE_LOAD_FLAGS, MAP_SPRITE_CATEGORY,
                                                     MAP_SPRITE_INDEX, (ObjectHeader *)object);

    /* Start on animation 0. */
    object->Param1 = 0;
    call_sprite_setAnimation_object_initSpriteState3_80AA2F8(0, (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    call_sprite_noShadow_object_initSpriteState3_80AA2F8((ObjectHeader *)object);

    object->CurState = MAP_OBJECT_STATE_READY;
    refresh_npc_sprite();
}

/* object_initSpriteState3_80AA2F8(r5 = object) -> r2 r10 r11 as the sprite refresh leaves them */
Next object_initSpriteState3_80AA2F8(void) {
    u32 entry_r4 = R4;
    R4 = NPC_REFRESH_MODE_INIT;   /* the sprite refresh takes its mode here */
    init_sprite_state3(G(OverworldMapObject, R5));
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── ow_npc_updateSpriteForCutscene_80AA322 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; Rec_refresh_npc_sprite_record *r5; bool z, n; } call_sub_81279A8_result;
/* register form: generated wrapper: story_checkEventGate_81279A8 has no typed C interface yet */
static inline call_sub_81279A8_result call_sub_81279A8(void) {
    GUEST_CALL(story_checkEventGate_81279A8);
    return (call_sub_81279A8_result){ R4, G(Rec_refresh_npc_sprite_record, R5), ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result_sub_80AA322;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F70 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result_sub_80AA322 call_cutscene_checkOriginalCutsceneScriptPos_8036F70_sub_80AA322(u32 r0) {
    R0 = r0;
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F70);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result_sub_80AA322){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_sub_80AA322;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_sub_80AA322 call_applyLayerEffectToOWObject_8035694_sub_80AA322(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_sub_80AA322){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_sub_80AA322(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_sub_80AA322;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80AA322 call_sprite_update_sub_80AA322(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_80AA322){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* story_checkEventGate_81279A8 leaves r4 and r5 alone on some paths, and its wrapper takes no r4 argument.
 * The gate's state code therefore depends on r4 being 1 when it is called, so the adapter sets it.
 * The gate also returns the sprite record in r5, which the original uses for every store. */
void refresh_npc_sprite(void) {
    call_sub_81279A8_result gate = call_sub_81279A8();
    Rec_refresh_npc_sprite_record *record = gate.r5;
    u32 state = gate.r4;

    /* Only when the gate sets Z do the two cutscene scripts get a say. */
    if (gate.z &&
        call_cutscene_checkOriginalCutsceneScriptPos_8036F70_sub_80AA322(A_homePagesNpcCutsceneScript_8088514).z &&
        call_cutscene_checkOriginalCutsceneScriptPos_8036F70_sub_80AA322(A_homePagesFirstVisitCutsceneScript_8088708).z)
        state = 3;

    record->unk_00 = state;

    /* Read all three NPC words before writing any of them, as the original does. */
    u32 npc_word0 = eOverworldNPCObjects[9];
    u32 npc_word1 = eOverworldNPCObjects[10];
    u32 npc_word2 = eOverworldNPCObjects[11];
    record->unk_0C = npc_word0;
    record->unk_10 = npc_word1;
    record->unk_14 = npc_word2;

    /* The layer effect returns the sprite pointer in r5, which the next two calls use. */
    call_applyLayerEffectToOWObject_8035694_result_sub_80AA322 layer =
        call_applyLayerEffectToOWObject_8035694_sub_80AA322((u32)(uintptr_t)record + 0xC);
    call_sprite_setPriority_8002E14_sub_80AA322(layer.r0, layer.r5);
    call_sprite_update_sub_80AA322(layer.r5);
}

/* ow_npc_updateSpriteForCutscene_80AA322: no register inputs are read directly. r2, r10 and r11 are left behind
 * by the callees' wrappers, so the adapter writes no outputs and sets no flags. */
Next ow_npc_updateSpriteForCutscene_80AA322(void) {
    u32 entry_r4 = R4;
    R4 = 1;                      /* the original's "mov r4, #1" before the gate call */
    refresh_npc_sprite();
    R4 = entry_r4;               /* the original restores r4 from the stack on return */
    RETURN_TO_CALLER();
}

/* ── ow_deleteMapObject ── */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);

/* Free an overworld map object and hand back what the free routine reports. */
UnscalableResult free_map_object_ow_deleteMapObject(OverworldMapObject *mapObject) {
    return free_overworld_map_object_FreeOverworldMapObject((ObjectHeader *)mapObject);
}

/* Delete an overworld map object, for callers that need no result. */
void delete_overworld_map_object(OverworldMapObject *mapObject) {
    free_map_object_ow_deleteMapObject(mapObject);
}

/* ow_deleteMapObject(r5 = map object) -> r1-r3 as FreeOverworldMapObject leaves them */
Next ow_deleteMapObject(void) {
    UnscalableResult freed = free_map_object_ow_deleteMapObject(G(OverworldMapObject, R5));
    R1 = freed.mask_or_addr;
    R2 = freed.pass_or_after;
    R3 = freed.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── npc_dispatchHandlerBySelector_80AA374 ── */
/* the handlers of off_80AA388 (typed functions, called directly) */
void init_copybot_state(OverworldMapObject *state);
void update_timed_sequence(OverworldMapObject *object);
UnscalableResult release_overworld_object(OverworldMapObject *objectId);
/* Jump-table dispatch: the current state byte of the object is a byte offset
 * into a table of handler code addresses. */

/* Selectors of off_80AA388 (a byte offset; the ROM words, in order: 0x080aa395, 0x080aa403, 0x080aa4b9). */
enum {
    RUN_COPY_BOT_INIT_WORK_AREA_80AA394 = 0,
    RUN_OVERWORLD_OBJECT_TICK_TIMED_SEQUENCE_80AA402 = 4,
    RUN_NPC_RELEASE_OVERWORLD_OBJECT_80AA4B8 = 8,
};

/* The release handler's leftover values replace the previous ones in every bit. */
#define REPLACE_ALL_BITS 0xFFFFFFFF

/* Look up the handler for the object's current state and call it. */
static void dispatch_record_handler(BattleObject *obj, OverworldMapObject *state, HandlerLeftovers *left) {
    UnscalableResult freed;
    u32 stateOffset = obj->CurState;
    /* Table of handler addresses, indexed by byte offset */
    switch (stateOffset) {
    case RUN_COPY_BOT_INIT_WORK_AREA_80AA394:
        init_copybot_state(state);
        break;
    case RUN_OVERWORLD_OBJECT_TICK_TIMED_SEQUENCE_80AA402:
        update_timed_sequence(state);
        break;
    case RUN_NPC_RELEASE_OVERWORLD_OBJECT_80AA4B8:
        freed = release_overworld_object(state);
        *left = (HandlerLeftovers){ freed.mask_or_addr, freed.pass_or_after, freed.offset_or_mask, REPLACE_ALL_BITS };
        break;
    default:   /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2003b5f0) */
        break;
    }
}

/* npc_dispatchHandlerBySelector_80AA374(r5 = object) */
Next npc_dispatchHandlerBySelector_80AA374(void) {
    HandlerLeftovers left = { 0 };
    dispatch_record_handler(G(BattleObject, R5), G(OverworldMapObject, R5), &left);
    R1 = (R1 & ~left.done_mask) | left.second;
    R2 = (R2 & ~left.done_mask) | left.third;
    R3 = (R3 & ~left.done_mask) | left.fourth;
    RETURN_TO_CALLER();
}

/* ── copyBot_initWorkArea_80AA394 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_80AA394(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 setup_object_sprite_overworldObject_loadSprite_80AA3C2(u32 entry_index, OverworldMapObject *object);
void update_timed_sequence(OverworldMapObject *object);

enum {
    COPYBOT_MODE_ACTIVE = 0,       /* EVENT_COPYBOT_ACTIVE is set */
    COPYBOT_MODE_INACTIVE = 2,     /* EVENT_COPYBOT_ACTIVE is clear */
    COPYBOT_SPRITE_ENTRY = 0,      /* sprite entry loaded at start */
    COPYBOT_TIMER_FRAMES = 0x5A,   /* starting timer of the Copy Bot */
    COPYBOT_STATE_UPDATE = 4       /* state of this map object; the shared names belong to battle and NPC objects */
};

/* Start the Copy Bot state block. Picks the mode from the EVENT_COPYBOT_ACTIVE
 * flag, loads the sprite, writes the starting timer and state fields, then
 * runs the first tick of the timed sequence. */
void init_copybot_state(OverworldMapObject *state) {
    state->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    u32 mode = COPYBOT_MODE_ACTIVE;
    if (call_TestEventFlagFromImmediate_sub_80AA394(EVENT_COPYBOT_ACTIVE >> 8, EVENT_COPYBOT_ACTIVE & 0xFF))
        mode = COPYBOT_MODE_INACTIVE;
    state->Param2 = mode;

    setup_object_sprite_overworldObject_loadSprite_80AA3C2(COPYBOT_SPRITE_ENTRY, state);

    state->Timer = COPYBOT_TIMER_FRAMES;
    state->ExtraWord28 = 1;
    state->CurState = COPYBOT_STATE_UPDATE;

    update_timed_sequence(state);
}

/* copyBot_initWorkArea_80AA394(r5 = state block) */
Next copyBot_initWorkArea_80AA394(void) {
    u32 saved_r4 = R4;
    init_copybot_state(G(OverworldMapObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── overworldObject_loadSprite_80AA3C2 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
u32 apply_layer_effect_to_ow_object(u32 object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

enum {
    SPRITE_ENTRY_SIZE   = 8,     /* bytes per entry of byte_80AA430 */
    SPRITE_ENTRY_RESULT = 4,     /* entry byte handed back to the caller */
    NO_SPRITE_CATEGORY  = 0xFF,
    FULL_ANIM_CATEGORY  = 0x18,  /* this category uses the animation number unhalved */
    SPRITE_LOAD_FLAGS   = 0x80   /* flags the overworld object's sprite is loaded with */
};

/* Load and set up the sprite of an overworld object from entry `entry_index` of
 * byte_80AA430. Returns the entry's byte 4, or 0xFF if the entry names no sprite.
 * `priority_mask` receives the mask from setting the sprite priority and is left
 * alone if there is no sprite. */
u32 setup_sprite_from_entry(u32 entry_index, OverworldMapObject *object, u32 *priority_mask) {
    const u8 *entry = &byte_80AA430[entry_index * SPRITE_ENTRY_SIZE];
    const u8 *sprite = entry + object->Param2;   /* { category, index } */
    u32 category = *sprite;

    if (category == NO_SPRITE_CATEGORY)
        return category;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS, category, sprite[1], (ObjectHeader *)object);

    u32 animation = object->Param1;
    if (*sprite != FULL_ANIM_CATEGORY)
        animation >>= 1;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_shadow_flags((ObjectHeader *)object);

    /* give the sprite the priority of the map layer the object stands on */
    u32 priority = apply_layer_effect_to_ow_object((uintptr_t)&object->X);
    *priority_mask = set_sprite_priority_sprite_setPriority_8002E14(priority, (ObjectHeader *)object).priorityMask;

    return entry[SPRITE_ENTRY_RESULT];
}

/* Set up an overworld object's sprite, for callers that only need the entry's result byte. */
u32 setup_object_sprite_overworldObject_loadSprite_80AA3C2(u32 entry_index, OverworldMapObject *object) {
    u32 priority_mask = 0;
    return setup_sprite_from_entry(entry_index, object, &priority_mask);
}

/* overworldObject_loadSprite_80AA3C2(r0 = sprite entry index, r5 = overworld object) -> r1, r2 */
Next overworldObject_loadSprite_80AA3C2(void) {
    u32 priority_mask = R2;
    R1 = setup_sprite_from_entry(R0, G(OverworldMapObject, R5), &priority_mask);
    R2 = priority_mask;
    RETURN_TO_CALLER();
}

/* ── overworldObject_tickTimedSequence_80AA402 ── */
u32 setup_sprite_from_entry(u32 entry_index, OverworldMapObject *object, u32 *priority_mask);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    SEQ_END = 0xFF,          /* step duration that marks the end of the sequence */
    SEQ_STEP_SOUND = 0x1CE,  /* sound effect played on each new step */
};

/* Count down the current step's timer. When it runs out, load the sprite for the next step:
 * unless the sequence has ended, play a sound and advance the step index.
 * The timer is reloaded with the step's duration (or the end marker).
 * The sprite is updated every frame. */
static SpriteUpdateResult tick_timed_sequence(OverworldMapObject *object, u32 priority_mask) {
    s32 timer = object->Timer;

    object->Timer = timer - 1;
    if (timer < 1) {
        u32 duration = setup_sprite_from_entry(object->ExtraWord28, object, &priority_mask);

        if (duration != SEQ_END) {
            play_sound_effect(SEQ_STEP_SOUND, priority_mask);
            object->ExtraWord28++;
        }
        object->Timer = duration;
    }

    return sprite_update_frame((ObjectHeader *)object);
}

/* One frame of the object's timed sequence, for C callers that have no priority mask to hand on. */
void update_timed_sequence(OverworldMapObject *object) {
    tick_timed_sequence(object, 0);
}

/* overworldObject_tickTimedSequence_80AA402(r5 = object, r2 = priority mask) -> r2 as the sprite update leaves it */
Next overworldObject_tickTimedSequence_80AA402(void) {
    u32 saved_r4 = R4;   /* the callees can change r4; the caller expects it kept */
    R2 = tick_timed_sequence(G(OverworldMapObject, R5), R2).r2;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── npc_releaseOverworldObject_80AA4B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(ObjectHeader *object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline UnscalableResult call_FreeOverworldMapObject_npc_releaseOverworldObject_80AA4B8(OverworldMapObject *r5) {
    return free_overworld_map_object_FreeOverworldMapObject(((ObjectHeader *)r5));
}

/* Frees the map object in `objectId`. The free routine's results and flags
 * are left in the registers by the call, as the original leaves them. */
UnscalableResult release_overworld_object(OverworldMapObject *objectId) {
    return call_FreeOverworldMapObject_npc_releaseOverworldObject_80AA4B8(objectId);
}

/* npc_releaseOverworldObject_80AA4B8(r5 = object id); returns to the caller. */
Next npc_releaseOverworldObject_80AA4B8(void) {
    UnscalableResult result = release_overworld_object(G(OverworldMapObject, R5));
    R1 = result.mask_or_addr;
    R2 = result.pass_or_after;
    R3 = result.offset_or_mask;
    RETURN_TO_CALLER();
}

/* ── battle_tryEncounter_80AA4C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

PositiveRngResult step_positive_rng(void);
typedef struct { u32 value; u32 seed_shl1; } call_GetPositiveSignedRNG_result_battle_tryEncounter_80AA4C0;
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline call_GetPositiveSignedRNG_result_battle_tryEncounter_80AA4C0 call_GetPositiveSignedRNG_battle_tryEncounter_80AA4C0(void) {
    PositiveRngResult result = step_positive_rng();
    return (call_GetPositiveSignedRNG_result_battle_tryEncounter_80AA4C0){ result.value, result.seed_shl1 };
}

typedef struct { Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *r0; u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_pickBattleSettingsEntry_80AA5F4_result;
/* register form: generated wrapper: pickBattleSettingsEntry_80AA5F4 has no typed C interface yet */
static inline call_pickBattleSettingsEntry_80AA5F4_result call_pickBattleSettingsEntry_80AA5F4(u32 r2) {
    R2 = r2;
    GUEST_CALL(pickBattleSettingsEntry_80AA5F4);
    return (call_pickBattleSettingsEntry_80AA5F4_result){ G(Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings, R0), R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings(Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *battle_settings);
/* generated wrapper: GetBattleSettingsUnk01FromBattleSettings calls its typed function get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings directly (C values, no guest registers) */
static inline u32 call_GetBattleSettingsUnk01FromBattleSettings(Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *battle_settings) {
    return get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings(battle_settings);
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

/* battle_tryEncounter_80AA4C0 (0x080AA4C0): roll for a random battle on a step.
 * Returns the chosen BattleSettings pointer, or 0 if no battle starts.
 * Also returns the final r2, which the original leaves set by its last
 * instruction or by the last battle-settings pick. */


static EncounterResult make_result(Rec_get_battle_effects_from_settings_settings *result, u32 out_r2) {
    EncounterResult res = { result, out_r2 };
    return res;
}

EncounterResult try_encounter(u32 entry_r2) {
    GameState *game_state = eToolkit.GameStatePtr;
    S2001c04 *encounter = eToolkit.S2001c04_Ptr;
    u32 out_r2 = entry_r2;

    /* Random encounters only happen in map groups 0x80 and up. */
    u8 map_group = game_state->MapGroup;
    if (map_group < MAP_GROUP_REAL_WORLD_START)
        return make_result(0, out_r2);

    /* A roll is made every 0x40 steps. */
    u32 step_acc = encounter->EncounterStepAccumulator;
    u32 roll_value = encounter->LastEncounterCheckSteps;
    out_r2 = roll_value;
    if ((s32)(step_acc - roll_value) < 0x40)
        return make_result(0, out_r2);
    encounter->LastEncounterCheckSteps = step_acc;

    /* Look up the encounter class for this map. */
    u32 area = map_group - 0x80;
    u8 map_number = game_state->MapNumber;
    u8 encounter_class = LD8(A_overworldEncounterClassTable + ((area << 4) + map_number));
    out_r2 = encounter_class;
    if (encounter_class == 7)
        return make_result(0, out_r2);

    /* Stat 0x28 of the current NAVI cancels this class. */
    u32 navi = call_GetCurPETNavi();
    u32 stat28 = call_GetCurPETNaviStatsByte(navi, 0x28);
    u32 effective_class = encounter_class;
    if (stat28 != 0)
        effective_class = 0;
    out_r2 = effective_class;

    /* Per-class threshold, indexed by accumulated steps (capped at 0x10). */
    u32 step_bucket = step_acc >> 6;
    if (step_bucket >= 0x11)
        step_bucket = 0x10;
    u8 threshold = LD8(A_overworldEncounterThresholdTable_8020C5C + (step_bucket << 3) + effective_class);

    /* Roll 0..31; the encounter fails if the roll meets the threshold. */
    u32 rng = call_GetRNG();
    out_r2 = rng & 0x1F;
    if ((s32)out_r2 >= threshold)
        return make_result(0, out_r2);

    /* Gated encounters can reuse a battle that was already set up. */
    if (encounter->EncounterGateFlag != 0) {
        call_GetPositiveSignedRNG_result_battle_tryEncounter_80AA4C0 gated = call_GetPositiveSignedRNG_battle_tryEncounter_80AA4C0();
        out_r2 = gated.seed_shl1;
        if ((gated.value & 1) == 0) {
            u32 battle_data = encounter->OptCurBattleDataPtr;
            if (battle_data != 0 && (battle_data >> 24) == 8) {
                ST32((u32)(uintptr_t)game_state + oGameState_CurBattleDataPtr, battle_data);
                return make_result(G(Rec_get_battle_effects_from_settings_settings, battle_data), out_r2);
            }
        }
    }

    /* The fixed slot in dword_2000B30 is tried once, then marked used. */
    Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *settings = 0;
    bool have_settings = false;
    if (dword_2000B30.unk_02 == 0 && (u32)dword_2000B30.unk_00_u16 >= 8) {
        call_pickBattleSettingsEntry_80AA5F4_result slot_pick =
            call_pickBattleSettingsEntry_80AA5F4(0x40);
        out_r2 = slot_pick.r2;
        if (slot_pick.r0 != 0) {
            dword_2000B30.unk_02 = 1;
            out_r2 = 1;
            settings = slot_pick.r0;
            have_settings = true;
        }
    }

    /* Otherwise, a roll whose remainder mod 12 is 6 tries class 0x20. */
    if (!have_settings) {
        call_GetPositiveSignedRNG_result_battle_tryEncounter_80AA4C0 twelfth = call_GetPositiveSignedRNG_battle_tryEncounter_80AA4C0();
        out_r2 = twelfth.seed_shl1;
        if ((s32)twelfth.value % 12 == 6) {
            call_pickBattleSettingsEntry_80AA5F4_result class_pick =
                call_pickBattleSettingsEntry_80AA5F4(0x20);
            out_r2 = class_pick.r2;
            if (class_pick.r0 != 0) {
                settings = class_pick.r0;
                have_settings = true;
            }
        }
    }

    /* Fall back to the class chosen by stat 0x27, then class 0x1F. */
    if (!have_settings) {
        u32 navi27 = call_GetCurPETNavi();
        u32 stat27 = call_GetCurPETNaviStatsByte(navi27, 0x27);
        out_r2 = stat27;
        call_pickBattleSettingsEntry_80AA5F4_result fallback_pick =
            call_pickBattleSettingsEntry_80AA5F4(stat27);
        out_r2 = fallback_pick.r2;
        settings = fallback_pick.r0;
        if (settings == 0) {
            fallback_pick = call_pickBattleSettingsEntry_80AA5F4(0x1F);
            out_r2 = fallback_pick.r2;
            settings = fallback_pick.r0;
        }
    }

    /* Record the chosen battle. */
    ST32((u32)(uintptr_t)game_state + oGameState_CurBattleDataPtr, (u32)(uintptr_t)settings);

    /* Without the gate flag, stat 0x1E can still cancel the battle. */
    if (encounter->SneakRunStepsLeft == 0) {
        u32 navi1e = call_GetCurPETNavi();
        u32 stat1e = call_GetCurPETNaviStatsByte(navi1e, 0x1E);
        if (stat1e == 0)
            return make_result(G(Rec_get_battle_effects_from_settings_settings, (u32)(uintptr_t)settings), out_r2);
    }

    /* Accept the battle unless the step counter has passed its limit. */
    u32 unk01 = call_GetBattleSettingsUnk01FromBattleSettings(settings);
    u32 navi3e = call_GetCurPETNavi();
    u32 hword = call_GetCurPETNaviStatsHword(navi3e, 0x3E);
    s32 quotient = (s32)(hword + 4) / 5;
    if (quotient <= (s32)unk01)
        return make_result(G(Rec_get_battle_effects_from_settings_settings, (u32)(uintptr_t)settings), out_r2);

    /* Reset the step counters after a battle is cancelled. */
    encounter->EncounterStepAccumulator = 0;
    encounter->LastEncounterCheckSteps = 0;
    return make_result(0, out_r2);
}

Next battle_tryEncounter_80AA4C0(void) {
    EncounterResult res = try_encounter(R2);
    R0 = (u32)(uintptr_t)res.result;
    R2 = res.out_r2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chooseRandomEncounterMaybe_80aa5e4 ── */
PickResult_pickBattleSettingsEntry_80AA5F4 pick_battle_settings_entry(u32 filter, u32 r4, u32 r5, u32 r6, u32 r7);

enum {
    /* bitmask of the battle settings entries allowed for this random encounter */
    RANDOM_ENCOUNTER_FILTER = 0x1F
};

/* Pick a random encounter for the current map, make it the current battle data and return its entry.
 * The first three values are carried through the pick for the caller. */
u32 choose_random_encounter_maybe(u32 kept_first, u32 kept_second, u32 kept_third) {
    GameState *game_state = eToolkit.GameStatePtr;
    /* the pick runs with the game state address as its last carried value */
    PickResult_pickBattleSettingsEntry_80AA5F4 picked = pick_battle_settings_entry(
        RANDOM_ENCOUNTER_FILTER, kept_first, kept_second, kept_third, (uintptr_t)game_state);

    /* the picker returns the entry's address as a number */
    game_state->CurBattleDataPtr = picked.entry;
    return (uintptr_t)picked.entry;
}

/* chooseRandomEncounterMaybe_80aa5e4 (080AA5E4): no arguments beyond the toolkit, no flags. */
Next chooseRandomEncounterMaybe_80aa5e4(void) {
    u32 saved_first = R4, saved_second = R5, saved_third = R6, saved_fourth = R7;
    R2 = RANDOM_ENCOUNTER_FILTER;
    R0 = choose_random_encounter_maybe(saved_first, saved_second, saved_third);
    R4 = saved_first;
    R5 = saved_second;
    R6 = saved_third;
    R7 = saved_fourth;
    RETURN_TO_CALLER();
}

/* ── pickBattleSettingsEntry_80AA5F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_pickBattleSettingsEntry_80AA5F4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatchGameHandlerByIndex_80AA6A4_result;
/* register form: generated wrapper: dispatchGameHandlerByIndex_80AA6A4 has no typed C interface yet */
static inline call_dispatchGameHandlerByIndex_80AA6A4_result call_dispatchGameHandlerByIndex_80AA6A4(u32 r0, u32 r7) {
    R0 = r0;
    R7 = r7;
    GUEST_CALL(dispatchGameHandlerByIndex_80AA6A4);
    return (call_dispatchGameHandlerByIndex_80AA6A4_result){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r4, r6, r7; } call_battle_getEnemyIconFlags_80AA824_result;
/* register form: generated wrapper: battle_getEnemyIconFlags_80AA824 has no typed C interface yet */
static inline call_battle_getEnemyIconFlags_80AA824_result call_battle_getEnemyIconFlags_80AA824(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getEnemyIconFlags_80AA824);
    return (call_battle_getEnemyIconFlags_80AA824_result){ R0, R2, R4, R6, R7 };
}

/* pickBattleSettingsEntry_80AA5F4 (080AA5F4-080AA6A4, bn6f).
 *
 * Picks one entry from the current map's battle-settings list. The list is
 * chosen by story-event flags, filtered by the caller's mask (r2), and the
 * winner is chosen by the current frame counter.
 *
 * Scratch candidate storage is a C array, not guest stack memory. Nothing
 * outside this function reads the original's frame, and its address is never
 * passed to a callee.
 *
 * The original saves r4-r7 with push and restores them with pop, so the
 * caller sees their entry values. The callee wrappers may change them, so the
 * entry values are passed in and returned unchanged. */

#define PICK_CANDIDATE_CAP 29   /* the original's 0xEC-byte frame holds 29 eight-byte slots */
#define PICK_ENTRY_SIZE    0x10 /* list entries are 16 bytes */
#define PICK_END_MARKER    0xFF /* first byte of the terminating entry */
#define PICK_HANDLER_OFF   7    /* offset of the handler index byte within an entry */


/* Returns the address of the table-pointer slot for the active event set. */
static u32 settings_slot_for_events(void) {
    /* movflag EVENT_67F: r0 = 6, r1 = 0x7F. The flag is set when Z is clear. */
    if (!call_TestEventFlagFromImmediate_pickBattleSettingsEntry_80AA5F4(6, 0x7F))
        return A_off_8020178;
    /* movflag EVENT_680 */
    if (!call_TestEventFlagFromImmediate_pickBattleSettingsEntry_80AA5F4(6, 0x80))
        return A_off_8020180;
    /* movflag EVENT_681 */
    if (!call_TestEventFlagFromImmediate_pickBattleSettingsEntry_80AA5F4(6, 0x81))
        return A_off_8020188;
    return A_off_8020170;
}

/* filter:   the caller's mask (original r2).
 * toolkit:  the global toolkit pointer (original r10).
 * r4..r7:   the caller's register values, returned unchanged.
 * The chosen entry address goes in .entry, or 0 if no entry qualifies. */
PickResult_pickBattleSettingsEntry_80AA5F4 pick_battle_settings_entry(u32 filter,
                                             u32 r4, u32 r5, u32 r6, u32 r7) {
    PickResult_pickBattleSettingsEntry_80AA5F4 res = { 0, r4, r5, r6, r7 };

    u32 slot = settings_slot_for_events();
    GameState *gameState = eToolkit.GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;

    /* Groups 0x80 and up use the second table, with the group index rebased. */
    if (mapGroup >= MAP_GROUP_REAL_WORLD_START) {
        mapGroup -= MAP_GROUP_REAL_WORLD_START;
        slot += 4;
    }

    /* Two-level lookup: table -> group list -> entry list for this map. */
    u32 *groupList = G(u32, LD32(LD32(slot) + mapGroup * 4));
    u32 entry = groupList[mapNumber];

    /* Collect entries whose handler dispatch succeeds and whose icon flags
     * overlap the filter. Each candidate has weight 1. */
    u32 candidates[PICK_CANDIDATE_CAP];
    u32 count = 0;
    for (; LD8(entry) != PICK_END_MARKER; entry += PICK_ENTRY_SIZE) {
        u8 handlerIndex = LD8(entry + PICK_HANDLER_OFF);
        if (call_dispatchGameHandlerByIndex_80AA6A4(handlerIndex, entry).r0 == 0)
            continue;
        if ((call_battle_getEnemyIconFlags_80AA824(entry).r0 & filter) == 0)
            continue;
        if (count < PICK_CANDIDATE_CAP)
            candidates[count++] = entry;
    }

    if (count == 0)
        return res;

    /* Every candidate has weight 1, so the frame counter modulo the count
     * selects the same index the original's remainder loop would. */
    u32 frame = iCurrFrame;
    res.entry = G(BattleState, candidates[frame % count]);
    return res;
}

/* pickBattleSettingsEntry_80AA5F4(r2 = filter, r10 = toolkit, r4-r7 kept) -> r0 */
Next pickBattleSettingsEntry_80AA5F4(void) {
    PickResult_pickBattleSettingsEntry_80AA5F4 res = pick_battle_settings_entry(R2, R4, R5, R6, R7);
    R0 = (u32)(uintptr_t)res.entry;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── dispatchGameHandlerByIndex_80AA6A4 ── */
/* Jump-table dispatcher. Picks one of 12 handlers indexed by R0 from
 * JumpTable80AA6B8, then tail-calls it. r2..r12/lr are forwarded to the
 * handler and the handler's result comes back in r0 (the original lists
 * r0 and r2..r12 as outputs; r1 is clobbered by the lookup+indirect call). */

/* register form: calls an indexed game handler outside this file. The
 * handler addresses live in the game's static jump table at A_JumpTable80AA6B8
 * and each entry is a Thumb target (already includes the +1 thumb bit).
 * We resolve the address here, set R0 to it, and tail-call via the address
 * just like the original's `mov lr, pc; bx r0` followed by `pop {pc}`. */
static void dispatch_handler(u32 index) {
    u32 target = LD32(A_JumpTable80AA6B8 + (index << 2));
    GUEST_CALL_ADDR(target);
}

/* dispatchGameHandlerByIndex_80AA6A4(r0 = handler index) -> r0 (handler's return value),
 *                                    r2..r12 forwarded from handler */
Next dispatchGameHandlerByIndex_80AA6A4(void) {
    dispatch_handler(R0);
    RETURN_TO_CALLER();
}

/* ── alwaysTrue_80AA6E8 ── */
/* alwaysTrue_80AA6E8: returns 1 unconditionally. */
static u32 always_true(void) {
    return 1;
}

/* alwaysTrue_80AA6E8(void) -> r0 = 1 (flags clobbered, not part of the contract) */
Next alwaysTrue_80AA6E8(void) {
    R0 = always_true();
    RETURN_TO_CALLER();
}

/* ── battle_checkVersionBossSpawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battle_checkVersionBossSpawn(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
/* generated wrapper: GetVerActorTyAndAIIdx_80182B4 calls its typed function get_enemy_info_GetVerActorTyAndAIIdx_80182B4 directly (C values, no guest registers) */
static inline Rec_check_version_boss_spawn_info *call_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx) {
    u32 offset;
    Rec_check_version_boss_spawn_info *result = G(Rec_check_version_boss_spawn_info, get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_idx, &offset));
    return result;
}

u32 spawn_slot_byte(u32 slot);
/* generated wrapper: battle_getSpawnSlotByte calls its typed function spawn_slot_byte directly (C values, no guest registers) */
static inline u32 call_battle_getSpawnSlotByte(u32 slot) {
    return spawn_slot_byte(slot);
}

enum {
    BOSS_SPAWN_EVENT_FLAG = 0x1D8,  /* story flag that enables the boss spawn */
    ENTRY_KIND_ENEMY = 0x10,
    ENTRY_KIND_END = 0xF0,
    ENTRY_KIND_MASK = 0xFE,         /* bit 0 of the kind byte is ignored */
    ENEMY_INDEX_HIGH_MASK = 0xF,    /* top 4 bits of the 12-bit enemy index */
    BOSS_MIN_ACTOR_TYPE = 4
};


/* Scans the enemy list of `table` for a version-0 boss actor whose spawn slot
 * passes the limit for its actor type. Returns 1 if the check passes, else 0. */
static u32 check_version_boss_spawn(Rec_check_version_boss_spawn_table *table) {
    u32 result = 0;
    u32 boss_type = 0;   /* actor type of the last matching enemy (0 if none) */
    u32 boss_slot = 0;   /* spawn slot byte of that enemy */

    /* The event flag must be set, otherwise there is no boss spawn. */
    if (call_TestEventFlagFromImmediate_battle_checkVersionBossSpawn(BOSS_SPAWN_EVENT_FLAG >> 8,
                                                                    BOSS_SPAWN_EVENT_FLAG & 0xFF))
        return result;

    EnemySpawnEntry *entry = table->unk_0C;
    for (;;) {
        u32 kind = entry->Kind & ENTRY_KIND_MASK;
        if (kind == ENTRY_KIND_END)
            break;

        if (kind == ENTRY_KIND_ENEMY) {
            u32 enemy_index = entry->EnemyIndexLow + ((entry->EnemyIndexHigh & ENEMY_INDEX_HIGH_MASK) << 8);
            Rec_check_version_boss_spawn_info *info = call_GetVerActorTyAndAIIdx_80182B4(enemy_index);

            /* Only version 0 enemies with a boss-range actor type qualify. */
            if (info->unk_01 == 0) {
                u32 actor_type = info->unk_00;
                if (actor_type >= BOSS_MIN_ACTOR_TYPE) {
                    boss_type = actor_type;
                    boss_slot = info->unk_02;
                }
            }
        }

        entry++;
    }

    if (boss_type < BOSS_MIN_ACTOR_TYPE)
        return result;

    /* The slot must be at or above the per-type limit. */
    u32 slot_byte = call_battle_getSpawnSlotByte(boss_slot);
    u32 limit = word_80AA754[boss_type - BOSS_MIN_ACTOR_TYPE];
    if (slot_byte >= limit)
        result = 1;

    return result;
}

/* battle_checkVersionBossSpawn: takes the table pointer and returns 0 or 1.
 * The original's push/pop restores the registers it works in, so they are left untouched. */
Next battle_checkVersionBossSpawn(void) {
    R0 = check_version_boss_spawn(G(Rec_check_version_boss_spawn_table, R7));
    RETURN_TO_CALLER();
}

/* ── isHalfword2000B30AtLeast8_80AA756 ── */
enum {
    COUNTER_THRESHOLD = 8 /* the counter value from which the check reports true */
};

/* Result of the counter check: whether the threshold is reached, and the
 * counter value that was compared. */
typedef struct {
    u32 result;  /* 1 if the counter has reached the threshold, else 0 */
    u32 count;   /* the counter halfword */
} CounterCheck;

/* Reads the battle counter at dword_2000B30 and reports whether it has reached the threshold. */
static CounterCheck check_counter_at_least_eight(void) {
    CounterCheck out;
    u16 count = dword_2000B30.unk_00_u16;

    out.count = count;
    if (count < COUNTER_THRESHOLD) {
        out.result = 0;
    } else {
        out.result = 1;
    }
    return out;
}

Next isHalfword2000B30AtLeast8_80AA756(void) {
    CounterCheck check = check_counter_at_least_eight();
    R0 = check.result;
    R2 = check.count;
    RETURN_TO_CALLER();
}

/* ── isEventFlag212Set_80AA764 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_isEventFlag212Set_80AA764(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Event flag 0x212 is passed to TestEventFlagFromImmediate as two bytes. */
enum {
    EVENT_212_FLAG_HIGH_BYTE = 0x2,
    EVENT_212_FLAG_LOW_BYTE = 0x12,
};

/* isEventFlag212Set_80AA764: returns 1 if event flag 0x212 is set, else 0.
 * TestEventFlagFromImmediate sets Z when the flag is clear. The original
 * pops r4 back to its entry value, so r4 is never written here. */
static u32 is_event_flag_212_set(void) {
    if (call_TestEventFlagFromImmediate_isEventFlag212Set_80AA764(EVENT_212_FLAG_HIGH_BYTE, EVENT_212_FLAG_LOW_BYTE))
        return 0;
    return 1;
}

/* isEventFlag212Set_80AA764 -> r0 = 1 if flag 0x212 is set, else 0; r4 unchanged */
Next isEventFlag212Set_80AA764(void) {
    R0 = is_event_flag_212_set();
    RETURN_TO_CALLER();
}

/* ── isEventFlag213Set_80AA778 ── */
/* Event flag EVENT_213 as TestEventFlagFromImmediate takes it: bank and index. */
enum {
    EVENT_213_FLAG_BANK = 2,
    EVENT_213_FLAG_INDEX = 0x13,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_80AA778(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Returns 1 if event flag EVENT_213 is set, else 0.
 * (Z is clear when the flag is set.) */
static u32 check_event_213(void) {
    if (!call_TestEventFlagFromImmediate_sub_80AA778(EVENT_213_FLAG_BANK, EVENT_213_FLAG_INDEX))
        return 1;                       /* flag set */
    return 0;                           /* flag clear */
}

/* isEventFlag213Set_80AA778() -> r0 = EVENT_213 state; r4 is preserved (pushed/popped). */
Next isEventFlag213Set_80AA778(void) {
    R0 = check_event_213();
    RETURN_TO_CALLER();
}

/* ── tryEvent214LuckyRoll_80AA78C ── */
/* Event 214 is passed to TestEventFlagFromImmediate as two bytes. */
enum {
    EVENT_214_FLAG_HIGH_BYTE = 2,
    EVENT_214_FLAG_LOW_BYTE = 0x14,
    LUCKY_ROLL_MAX = 0xC0,   /* roll at or below this succeeds: ~75% chance */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_tryEvent214LuckyRoll_80AA78C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

PositiveRngResult step_positive_rng(void);

typedef struct {
    u32 succeeded;
    u32 rng_seed_shl1; /* shifted old seed left behind by the RNG step */
} LuckyRollResult;

/* Event 214 lucky roll: succeeds only if EVENT_214 is set and the low byte
 * of the positive-signed RNG roll is at most LUCKY_ROLL_MAX.
 * succeeded is 1 on success, 0 otherwise. rng_seed_shl1 keeps the value passed
 * in when the RNG is not stepped. */
static LuckyRollResult lucky_roll_succeeds(u32 rng_seed_shl1) {
    LuckyRollResult result = { 0, rng_seed_shl1 };

    /* true when the event flag is clear */
    bool event_flag_clear =
        call_TestEventFlagFromImmediate_tryEvent214LuckyRoll_80AA78C(EVENT_214_FLAG_HIGH_BYTE, EVENT_214_FLAG_LOW_BYTE);
    if (event_flag_clear)
        return result;

    PositiveRngResult rng = step_positive_rng();
    result.rng_seed_shl1 = rng.seed_shl1;

    u32 roll = rng.value & 0xFF;
    if (roll <= LUCKY_ROLL_MAX)
        result.succeeded = 1;

    return result;
}

/* tryEvent214LuckyRoll_80AA78C: returns 1 if the lucky roll succeeded, else 0.
 * The original's saved registers are restored by its pop, so they are not written here. */
Next tryEvent214LuckyRoll_80AA78C(void) {
    LuckyRollResult result = lucky_roll_succeeds(R2);
    R0 = result.succeeded;
    R2 = result.rng_seed_shl1;
    RETURN_TO_CALLER();
}

/* ── get_eventFlag215AsBool ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_get_eventFlag215AsBool(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Read the story/scene event flag EVENT_215 (bank in the high byte, index in the
 * low byte) and return it as a plain boolean: 1 when the flag is set, 0 when not.
 * TestEventFlagFromImmediate leaves Z clear when the flag is set. */
static bool read_event_flag_215(void) {
    if (call_TestEventFlagFromImmediate_get_eventFlag215AsBool(EVENT_215 >> 8, EVENT_215 & 0xFF))
        return false;   /* flag clear */
    return true;        /* flag set */
}

/* get_eventFlag215AsBool() -> r0 = flag as 0/1 (r4 is saved and restored) */
Next get_eventFlag215AsBool(void) {
    R0 = read_event_flag_215();
    RETURN_TO_CALLER();
}

/* ── isEventFlag216Set ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_isEventFlag216Set(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* EVENT_216 is flag bank 2, index 0x16 (the "movflag EVENT_216" of the original). */
enum {
    EVENT_216_BANK = 2,
    EVENT_216_INDEX = 0x16,
};

typedef struct {
    u32 is_set;       /* 1 if the flag is set, else 0 */
    u32 passthrough;  /* passed through unchanged (the original only borrows this register) */
} EventFlag216Result;

/* Returns whether event flag 216 is currently set. */
static EventFlag216Result check_event_flag_216(u32 passthrough) {
    EventFlag216Result result;

    /* TestEventFlagFromImmediate: Z is clear when the flag is set. */
    bool is_set = !call_TestEventFlagFromImmediate_isEventFlag216Set(EVENT_216_BANK, EVENT_216_INDEX);

    result.is_set = is_set ? 1u : 0u;
    result.passthrough = passthrough;
    return result;
}

/* isEventFlag216Set() -> r0 = flag state, r4 = passthrough */
Next isEventFlag216Set(void) {
    EventFlag216Result result = check_event_flag_216(R4);
    R0 = result.is_set;
    R4 = result.passthrough;
    RETURN_TO_CALLER();
}

/* ── checkEventFlag217 ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

/* The two bytes of the story flag number 0x217, as the flag test takes them. */
enum {
    EVENT_FLAG_217_HIGH = 0x02,
    EVENT_FLAG_217_LOW = 0x17
};

typedef struct {
    u32 is_set;            /* 1 if event flag 217 is set, else 0 */
    u32 flag_byte_address; /* address of the byte that holds the flag, as the flag test reports it */
} EventFlag217Check;

/* Checks whether story/event flag 217 is set. */
static EventFlag217Check check_event_flag_217(void) {
    EventFlagByte flag = story_flag_test_from_immediate(EVENT_FLAG_217_HIGH, EVENT_FLAG_217_LOW);
    EventFlag217Check check;

    check.is_set = (flag.value & flag.mask) != 0;
    check.flag_byte_address = flag.address;
    return check;
}

/* checkEventFlag217: returns r0 = 1 if EVENT_217 is set, else 0. r4 is preserved. */
Next checkEventFlag217(void) {
    EventFlag217Check check = check_event_flag_217();
    R0 = check.is_set;
    R3 = check.flag_byte_address;
    RETURN_TO_CALLER();
}

/* ── e_isEvent218Set ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_e_isEvent218Set(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Whether story event flag 0x218 is set: 1 if set, 0 if clear. */
static u32 is_event_218_set(void) {
    /* The flag number is passed as two immediates: high byte, then low byte.
     * TestEventFlagFromImmediate leaves Z set when the flag is clear. */
    if (call_TestEventFlagFromImmediate_e_isEvent218Set(EVENT_218 >> 8, EVENT_218 & 0xFF))
        return 0;
    return 1;
}

/* e_isEvent218Set() -> r0 */
Next e_isEvent218Set(void) {
    R0 = is_event_218_set();
    RETURN_TO_CALLER();
}

/* ── get_eventFlag219 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_get_eventFlag219(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Is event flag 219 set? Returns 1 if it is, 0 if not. */
static u32 is_event_flag_219_set(void) {
    /* TestEventFlagFromImmediate takes the flag number split into high and low bytes;
     * Z is clear when the flag is set. */
    if (call_TestEventFlagFromImmediate_get_eventFlag219(EVENT_219 >> 8, EVENT_219 & 0xFF))
        return 0;
    return 1;
}

/* get_eventFlag219() -> r0 (r4 is saved and restored, so it is left untouched) */
Next get_eventFlag219(void) {
    R0 = is_event_flag_219_set();
    RETURN_TO_CALLER();
}

/* ── get_eventFlag222 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_get_eventFlag222(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Whether event flag 0x222 is set: 1 if so, 0 if not. */
static u32 is_event_222_set(void) {
    /* The flag number is passed split into its high and low bytes.
     * TestEventFlag leaves Z clear when the flag is set. */
    if (call_TestEventFlagFromImmediate_get_eventFlag222(EVENT_222 >> 8, EVENT_222 & 0xFF))
        return 0;
    return 1;
}

/* get_eventFlag222() -> r0 (r4 is left as on entry) */
Next get_eventFlag222(void) {
    R0 = is_event_222_set();
    RETURN_TO_CALLER();
}

/* ── battle_getEnemyIconFlags_80AA824 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Struct2Lookup lookup_enemy_struct2(u32 enemy_idx);
/* generated wrapper: enemy_getStruct2 calls its typed function lookup_enemy_struct2 directly (C values, no guest registers) */
static inline u32 call_enemy_getStruct2(u32 enemy_idx) {
    return (u32)(uintptr_t)lookup_enemy_struct2(enemy_idx).r0;
}

/* Result of the enemy-icon walk: final accumulator (→r0) and last ORR term (→r2). */

/* Walk the per-enemy state entry list, accumulating icon bits.
 *   Seed: if byte at obj+7 == 2, start flags at 0x40.
 *   Each entry's first byte & 0xF0 selects:
 *     0xF0 → terminator; return accumulated flags.
 *     0x10 → enemy_getStruct2 lookup; OR (1 << nibble) into flags.
 *            If struct byte[2] >= 4, short-circuit return 0x20.
 *     else → advance entry by 4, keep scanning.
 * r2 tracks the most recent `1 << shift` value (unchanged from input if
 * the 0x10 case is never reached). */
struct enemy_icon_walk_result sub_80AA824_impl(Rec_sub_80AA824_impl_obj *obj, u32 r2_in) {
    u32 flags = (obj->unk_07 == 2) ? 0x40u : 0u;
    u32 entry = (u32)(uintptr_t)obj->unk_0C;
    u32 r2 = r2_in;

    for (;;) {
        u32 kind = LD8(entry) & 0xF0u;
        if (kind == 0xF0u)
            return (struct enemy_icon_walk_result){ flags, r2 };

        if (kind != 0x10u) {
            entry += 4;
            continue;
        }

        /* Build struct index: byte[+2] + (nibble from byte[+3]) << 8 */
        u32 idx = LD8(entry + 2) + ((LD8(entry + 3) << 28) >> 20);
        u32 e   = call_enemy_getStruct2(idx);

        u32 shift = (LD16(e) >> 12) & 0xFu;
        r2 = 1u << shift;
        flags |= r2;

        if (LD8(e + 2) >= 4)
            return (struct enemy_icon_walk_result){ 0x20u, r2 };

        entry += 4;
    }
}

/* battle_getEnemyIconFlags_80AA824(r0 = enemy object ptr, r2 = in/out flag word) -> r0, r2 */
Next battle_getEnemyIconFlags_80AA824(void) {
    struct enemy_icon_walk_result res = sub_80AA824_impl(G(Rec_sub_80AA824_impl_obj, R0), R2);
    R0 = res.r0;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── nullsub_80AA86E ── */
/* nullsub_80AA86E: a no-op return stub. The original pushes r4 and lr, then pops
 * them straight back into r4 and pc, so the only effect is a return to the
 * caller with r4 unchanged. The literal pool after the code is data, not code. */
static void return_without_effect(void) {
    /* Nothing to do: r4 is preserved and the return is done by the adapter. */
}

/* nullsub_80AA86E(lr = return address) -> r4 unchanged */
Next nullsub_80AA86E(void) {
    return_without_effect();
    RETURN_TO_CALLER();
}

/* ── battle_rollRandomItemDrops_80AA88C ── */
/* register form: calls GetPositiveSignedRNG outside this file, which has no typed C interface yet */
static u32 get_positive_rng(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return R0;
}

/* register form: calls resolveEnemyAiRecord_80AED50 outside this file, which has no typed C interface yet */
static u32 item_table_for(u32 kind) {
    R0 = kind;
    GUEST_CALL(resolveEnemyAiRecord_80AED50);
    return R0;
}

/*
 * Pick a random item drop for one of the four battle-state slots at
 * battle+0x90: for each non-empty slot, look up its item table, roll an
 * entry with the RNG, and remember the last slot that yielded a real item
 * (0xFFFF = none). The chosen slot then receives the item id and a
 * "item waiting" flag. Returns the final loop counter (4), since the
 * callers only see the flags of the loop's terminating comparison.
 */
u32 roll_random_drop(void) {
    u32 rng = get_positive_rng();
    u32 chosen_state = 0;
    u32 chosen_item = 0;

    u32 slot = (uintptr_t)eToolkit.BattleStatePtr + 0x90;

    u32 i;
    for (i = 0; i < 4; i++) {
        BattleState *state = G(BattleState, LD32(slot));
        if (state != 0) {
            u32 table = item_table_for(state->CountdownTimer);

            rng >>= 4;
            u32 index = rng & 0x1E;   /* halfword-aligned table offset */
            rng >>= 5;

            u32 item = LD16(table + index);
            if (item != 0xFFFF) {
                chosen_state = (uintptr_t)state;
                chosen_item = item;
            }
        }
        slot += 4;
    }

    if (chosen_state != 0) {
        ST16(chosen_state + 0x2A, chosen_item);   /* Unk_2A: rolled item id */
        ST8(chosen_state + 0x1A, 1);              /* Unk_1A: drop pending */
    }

    return i;
}

/* battle_rollRandomItemDrops_80AA88C(r10 = toolkit) -> flags c/v from the loop exit compare */
Next battle_rollRandomItemDrops_80AA88C(void) {
    SET_FLAGS_CMP(roll_random_drop(), 4);
    RETURN_TO_CALLER();
}

/* ── battle_rollRewardAndBonus_80AA8E0 ── */
ChipAttrResult pick_chip_attr(u16 *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);

/* The rolled chip attribute and the battle's second reward bonus (both 0 when nothing is rolled),
 * with the carry and overflow left for the caller. */

/* Rolls the chip reward when count is nonzero and reads the battle state's Reward2Bonus.
 * With count 0 the carry and overflow passed in are returned unchanged. */
RewardRollResult roll_reward_and_bonus(u16 *source, u32 count, u32 roll_param_a, u32 roll_param_b,
                                              u32 roll_param_c, u32 roll_param_d,
                                              bool carry, bool overflow) {
    RewardRollResult result = { 0, 0, carry, overflow };

    if (count != 0) {
        ChipAttrResult pick = pick_chip_attr(source, count, roll_param_a, roll_param_b, roll_param_c, roll_param_d);
        u32 sum = pick.flag_a + pick.flag_b;

        result.chip_attr = pick.value;
        result.bonus = eToolkit.BattleStatePtr->Reward2Bonus;
        /* The flags are those of the addition the roll ends with. */
        result.carry = sum < pick.flag_a;
        result.overflow = ((~(pick.flag_a ^ pick.flag_b) & (pick.flag_a ^ sum)) >> 31) != 0;
    }

    return result;
}

/* battle_rollRewardAndBonus_80AA8E0(r0..r5, r10) -> r0 = chip attribute, r1 = bonus, C/V */
Next battle_rollRewardAndBonus_80AA8E0(void) {
    RewardRollResult result = roll_reward_and_bonus(G(u16, R0), R1, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.chip_attr;
    R1 = result.bonus;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_pickChipAttr_80AA910 ── */
/* register form: calls GetBattleNaviStatsByte outside this file, which has no typed C interface yet */
static u32 call_navi_stats_byte(u32 navi, u32 index) {
    R0 = navi;
    R1 = index;
    GUEST_CALL(GetBattleNaviStatsByte);
    return R0;
}

/* register form: calls battle_pickRandomRewardId_80AAA3C outside this file, which has no typed C interface yet */
static u32 call_select_navi(u16 *a0, u32 a1, u32 mode) {
    R0 = (u32)(uintptr_t)a0;
    R1 = a1;
    R2 = mode;
    GUEST_CALL(battle_pickRandomRewardId_80AAA3C);
    return R0;
}

/* register form: calls battle_getRewardTableRow_80AAE98 outside this file, which has no typed C interface yet */
static u32 call_get_navi_base(void) {
    GUEST_CALL(battle_getRewardTableRow_80AAE98);
    return R0;
}

/* register form: calls battle_pickRandomTaggedTableEntry_80AAB04 outside this file, which has no typed C interface yet */
static u32 call_apply_chip(u32 base, u32 a1, u32 a2) {
    R0 = base;
    R1 = a1;
    R2 = a2;
    GUEST_CALL(battle_pickRandomTaggedTableEntry_80AAB04);
    return R0;
}

/* register form: calls damage_jitter_80AAA98 outside this file, which has no typed C interface yet;
 * R4 must carry base (caller's r4 is preserved by GUEST_CALL, set it for the callee) */
static u32 call_attr_offset(u32 a0, u32 a1, u32 a2, u32 mode, u32 base) {
    u32 saved_r4 = R4;
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = mode;
    R4 = base;
    GUEST_CALL(damage_jitter_80AAA98);
    u32 result = R0;
    R4 = saved_r4;
    return result;
}

/* register form: calls GetPositiveSignedRNG outside this file, which has no typed C interface yet;
 * R7 carries the offset parameter the RNG uses */
static u32 call_positive_rng(u32 offset) {
    u32 saved_r7 = R7;
    R7 = offset;
    GUEST_CALL(GetPositiveSignedRNG);
    u32 result = R0;
    R7 = saved_r7;
    return result;
}

/* register form: BIOS SWI 6 (divide R0 by R1; remainder in R1) */
static u32 call_divmod_remainder(u32 numerator, u32 modulus) {
    R0 = numerator;
    R1 = modulus;
    swi_call(6);
    return R1;
}

/* Scan two consecutive u16 entries at (base + byte_off) stepping back by 2.
 * An entry is valid if bits 15:14 are zero. Valid entries collected into pool[].
 * Returns how many were found (0, 1, or 2). */
static u32 scan_attr_pair(u32 base, u32 byte_off, u16 pool[2]) {
    u32 count = 0;
    u32 addr = base + byte_off;
    for (u32 i = 0; i < 2; i++) {
        u16 val = LD16(addr);
        if ((val >> 14) == 0)
            pool[count++] = val;
        addr -= 2;
    }
    return count;
}


/*
 * battle_pickChipAttr_80AA910: pick a chip attribute for the active navi based on stats byte 0x26.
 *
 * Bit 0 → mode A: apply chip via battle_pickRandomTaggedTableEntry_80AAB04.
 * Bit 1 clear → mode B: read one attribute by computed offset.
 * Bit 1 set → mode C: scan attribute table columns for valid entries (bits 15:14 == 0),
 *   then pick one at random via GetPositiveSignedRNG + SWI divide.
 */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
ChipAttrResult pick_chip_attr(u16 *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    /* the guest calls below take these registers from here */
    R0 = (u32)(uintptr_t)a0;
    ChipAttrResult res;
    res.flag_a = 0;
    res.flag_b = 0;

    u32 stats = call_navi_stats_byte(a5, 0x26);

    /* Mode A: apply chip directly */
    if (stats & 1) {
        call_select_navi(a0, a1, 0);
        u32 base = call_get_navi_base();
        res.value = call_apply_chip(base, a3, a4);
        return res;
    }

    /* Mode B: single attribute by computed offset */
    if (!(stats & 2)) {
        call_select_navi(a0, a1, 0);
        u32 base = call_get_navi_base();
        u32 off = call_attr_offset(a2, a3, a4, 0, base);
        res.value = LD16(base + off);
        return res;
    }

    /* Mode C: random attribute selection via column scan */
    if (call_select_navi(a0, a1, 1) == 0) {
        res.value = -1;
        return res;
    }

    u32 base = call_get_navi_base();
    u32 offset = call_attr_offset(a2, a3, a4, 2, base);

    if ((s32)offset >= 0x14) {
        base += 0x14;
        offset -= 0x14;
    }

    u16 pool[2];
    u32 saved_offset = offset;
    u32 found_count = 0;

    /* Backward scan: from offset down by 4 to the last col >= 0.
     * asm: scan, then "sub r2, #4; bge loop", so a col of 0..3 is still scanned. */
    for (s32 col = saved_offset; col >= 0; col -= 4) {
        found_count = scan_attr_pair(base, col, pool);
        if (found_count != 0)
            break;
    }

    if (found_count == 0) {
        /* Backward scan exhausted: if saved_offset >= 0x12, give up */
        if ((s32)saved_offset >= 0x12) {
            res.value = -1;
            return res;
        }

        /* Forward scan: from saved_offset up by 4 while < 0x14 */
        for (u32 col = saved_offset; (s32)col < 0x14; col += 4) {
            found_count = scan_attr_pair(base, col, pool);
            if (found_count != 0)
                break;
        }

        if (found_count == 0) {
            res.value = -1;
            return res;
        }
    }

    /* Pick a random entry from the pool */
    u32 rng = call_positive_rng(saved_offset);
    u32 remainder = call_divmod_remainder(rng, found_count);

    res.value = pool[remainder];
    res.flag_a = remainder;
    res.flag_b = remainder;
    return res;
}

/* battle_pickChipAttr_80AA910(r0=a0, r1=a1, r2=a2, r3=a3, r4=a4, r5=a5) -> r0; outputs c,v; clobbers nz,r1-r3,lr */
Next battle_pickChipAttr_80AA910(void) {
    ChipAttrResult cr = pick_chip_attr(G(u16, R0), R1, R2, R3, R4, R5);
    R0 = cr.value;
    SET_FLAGS_ADD(cr.flag_a, cr.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_collectRewardRarityMask ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 *get_reward_table_row(u32 row_index);
/* generated wrapper: battle_getRewardTableRow_80AAE98 calls its typed function get_reward_table_row directly (C values, no guest registers) */
static inline u16 *call_battle_getRewardTableRow_80AAE98(u32 row_index) {
    return get_reward_table_row(row_index);
}

enum {
    REWARD_ROW_ENTRIES = 0x14,
    REWARD_RARITY_SHIFT = 14 /* top two bits of a reward entry */
};

/* Returns a mask with bit N set if any entry of the selected reward table row
 * has rarity N (0-3). */
static u32 collect_reward_rarity_mask(u32 rowSelector) {
    /* the row lookup returns the address of the row's halfword entries as a number */
    const u16 *entries = call_battle_getRewardTableRow_80AAE98(rowSelector);
    u32 mask = 0;

    for (s32 i = 0; i < REWARD_ROW_ENTRIES; i++) {
        u32 rarity = entries[i] >> REWARD_RARITY_SHIFT;
        mask |= 1u << rarity;
    }
    return mask;
}

/* battle_collectRewardRarityMask(r0 = row selector) -> r0 = rarity mask */
Next battle_collectRewardRarityMask(void) {
    R0 = collect_reward_rarity_mask(R0);
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomRewardId_80AAA3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_GetPositiveSignedRNG_result_sub_80AAA3C;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80AAA3C call_GetPositiveSignedRNG_sub_80AAA3C(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80AAA3C){ R0, R2, R3 };
}

typedef struct { u32 r0; u16 *r4; } call_battle_collectRewardRarityMask_result;
/* register form: generated wrapper: battle_collectRewardRarityMask has no typed C interface yet */
static inline call_battle_collectRewardRarityMask_result call_battle_collectRewardRarityMask(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_collectRewardRarityMask);
    return (call_battle_collectRewardRarityMask_result){ R0, G(u16, R4) };
}

#define BIOS_DIV 6

/* Guest stack frame: 0xC bytes of locals with the saved registers right above them. */
#define REWARD_FRAME_SIZE 0x20
#define FRAME_CANDIDATES  0x00  /* u16 list of eligible rewards; long lists run past the locals */
#define FRAME_CURRENT     0x04  /* reward being tested (overlaps candidates[2..3]) */
#define FRAME_NUM_FOUND   0x08  /* number of candidates (overlaps candidates[4..5]) */
#define FRAME_SAVED_R4    0x0C  /* overlaps candidates[6..7] */
#define FRAME_SAVED_R5    0x10
#define FRAME_SAVED_R6    0x14
#define FRAME_SAVED_R7    0x18
#define FRAME_SAVED_LR    0x1C

/* BIOS Div: returns the remainder of value / divisor. */
static u32 bios_mod(u32 value, u32 divisor) { /* register form: a BIOS call (svc BIOS_DIV) (noted by the tool) */
    R0 = value;
    R1 = divisor;
    swi_call(BIOS_DIV);
    return R1;
}

/* Pick a random reward from a list of `count` u16 entries.
 * With `filtered` set, only entries whose rarity mask has bit 0 are eligible;
 * returns 0 if none is. */
/* register form: the candidate list lives in a guest stack frame and can overflow into the
 * saved r4-r7, which the original then restores with the overwritten values. The list
 * pointer is also carried in r4 through battle_collectRewardRarityMask. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 pick_random_reward(u16 *list, s32 count, u32 filtered) {
    /* the guest calls below take these registers from here */
    R2 = filtered;
    u32 reward = 0;

    SP -= REWARD_FRAME_SIZE;
    ST32(SP + FRAME_SAVED_R4, R4);
    ST32(SP + FRAME_SAVED_R5, R5);
    ST32(SP + FRAME_SAVED_R6, R6);
    ST32(SP + FRAME_SAVED_R7, R7);
    ST32(SP + FRAME_SAVED_LR, LR);

    if (!filtered) {
        u32 index = bios_mod(call_GetPositiveSignedRNG_sub_80AAA3C().r0, (u32)count);
        reward = LD16((u32)(uintptr_t)list + index * 2);
    } else {
        ST32(SP + FRAME_NUM_FOUND, 0);

        /* collect the eligible rewards */
        s32 i = 0;
        do {
            u32 entry = LD16((u32)(uintptr_t)list + (u32)i * 2);
            ST32(SP + FRAME_CURRENT, entry);

            R4 = (u32)(uintptr_t)list;
            call_battle_collectRewardRarityMask_result rarity =
                call_battle_collectRewardRarityMask(entry);
            list = rarity.r4;

            if (rarity.r0 & 1) {
                u32 current = LD32(SP + FRAME_CURRENT);
                u32 found = LD32(SP + FRAME_NUM_FOUND);
                ST16(SP + FRAME_CANDIDATES + found * 2, current);
                ST32(SP + FRAME_NUM_FOUND, found + 1);
            }
            i++;
        } while (i < count);

        /* choose one of them at random */
        if (LD32(SP + FRAME_NUM_FOUND) != 0) {
            u32 random = call_GetPositiveSignedRNG_sub_80AAA3C().r0;
            u32 index = bios_mod(random, LD32(SP + FRAME_NUM_FOUND));
            reward = LD16(SP + FRAME_CANDIDATES + index * 2);
        }
    }

    /* reload from the frame: the candidate list may have overwritten these */
    R4 = LD32(SP + FRAME_SAVED_R4);
    R5 = LD32(SP + FRAME_SAVED_R5);
    R6 = LD32(SP + FRAME_SAVED_R6);
    R7 = LD32(SP + FRAME_SAVED_R7);
    SP += REWARD_FRAME_SIZE;
    return reward;
}

/* battle_pickRandomRewardId_80AAA3C(r0 = reward list, r1 = entry count, r2 = filter by rarity) -> r0 = reward */
Next battle_pickRandomRewardId_80AAA3C(void) {
    R0 = pick_random_reward(G(u16, R0), (s32)R1, R2);
    RETURN_TO_CALLER();
}

/* ── damage_jitter_80AAA98 ── */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_get_positive_signed_rng(void) {
    return step_positive_rng().value;
}

/* Tuning constants for the damage jitter. */
enum {
    JITTER_CAP = 0x14,              /* jitter cap when the bonus does not exceed the threshold */
    BONUS_THRESHOLD_SCALE = 3,      /* threshold = (raw_mag >> 3) * 3 */
    RNG_STEP_UNIT = 2,              /* the RNG bit adds 0 or 2 */
    FORCED_JITTER_STEP = 2,         /* forced-jitter mode uses a fixed step of 2 */
    RNG_LOOKUP_MASK = 0xF,          /* lookup nibble taken from the RNG */
    DAMAGE_MODE_LOOKUP = 0,         /* table lookup + jitter + bonus */
    DAMAGE_MODE_JITTER = 1,         /* jitter + cap only */
    DAMAGE_MODE_FORCED = 2,         /* forced jitter, then table lookup */
};

/* Damage jitter for one hit.
 *   param1   base index of the lookup table row
 *   bonus    signed value compared against the threshold
 *   raw_mag  drives the threshold cap
 *   mode     DAMAGE_MODE_* selector
 * Returns the jittered damage value. */
u32 damage_jitter(u32 param1, s32 bonus, u32 raw_mag, u32 mode) {
    u32 cap = JITTER_CAP;
    u32 mag_units = raw_mag >> 3;
    u32 threshold = mag_units * BONUS_THRESHOLD_SCALE;

    if (bonus > (s32)threshold)
        cap = 0;

    u32 rng = call_get_positive_signed_rng();
    u32 step = ((rng >> 8) & 1u) * RNG_STEP_UNIT;
    u32 lookup = (rng >> 16) & RNG_LOOKUP_MASK;

    for (;;) {
        switch (mode) {
        case DAMAGE_MODE_LOOKUP:
            return byte_8020B9C[(param1 << 4) + lookup] + step + cap;
        case DAMAGE_MODE_JITTER:
            return step + cap;
        case DAMAGE_MODE_FORCED:
            step = FORCED_JITTER_STEP;
            mode = DAMAGE_MODE_LOOKUP;
            continue;
        default:
            /* unknown mode: the original loops forever here */
            continue;
        }
    }
}

/* Adapter: reads the arguments, calls the typed function, writes the result back. */
Next damage_jitter_80AAA98(void) {
    R0 = damage_jitter(R0, (s32)R1, R2, R3);
    /* Flags follow ADD r0, #0 as in the original's last flag-setting instruction. */
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomTaggedTableEntry_80AAB04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_sub_80AAB04(void) {
    return step_positive_rng().value;
}

/* Entry-scan constants for battle_pickRandomTaggedTableEntry_80AAB04. */
enum {
    TAGGED_SCAN_SLOTS      = 10, /* entries per table; the second table follows the first */
    TAGGED_KIND_SHIFT      = 14, /* top two bits of an entry hold its kind */
    TAGGED_KIND_WANTED     = 1,
    TAGGED_THRESHOLD_SCALE = 3   /* threshold is this many times an eighth of the source */
};

/* Result of the pick: the chosen halfword, plus the operand of the original's final
 * ADDS, which sets the C and V flags the callers read. */

/* Scans the 10-entry table (or the second table when `level` is at or below the
 * threshold derived from `threshold_source`) and picks one RNG-chosen entry.
 * Entries with kind TAGGED_KIND_WANTED are collected; if there are none, one of the
 * table's first two entries is returned. The RNG value is non-negative. */
TaggedPick pick_tagged_table_entry(u16 *table, s32 level, u32 threshold_source) {
    s32 threshold = (threshold_source >> 3) * TAGGED_THRESHOLD_SCALE;
    if (level <= threshold)
        table += TAGGED_SCAN_SLOTS;

    u16 tagged[TAGGED_SCAN_SLOTS];
    u32 tagged_count = 0;
    for (u32 i = 0; i < TAGGED_SCAN_SLOTS; i++) {
        u16 entry = table[i];
        if ((entry >> TAGGED_KIND_SHIFT) == TAGGED_KIND_WANTED)
            tagged[tagged_count++] = entry;
    }

    u32 rng = call_GetPositiveSignedRNG_sub_80AAB04();
    TaggedPick pick;
    if (tagged_count == 0) {
        /* Nothing tagged: take one of the first two table entries. */
        pick.add_operand = rng & 1;
        pick.value = table[pick.add_operand];
    } else {
        /* Same as the BIOS Div remainder (rng % count) for non-negative rng. */
        pick.add_operand = rng % tagged_count;
        pick.value = tagged[pick.add_operand];
    }
    return pick;
}

/* battle_pickRandomTaggedTableEntry_80AAB04(r0 = table addr, r1 = level, r2 = threshold source) -> r0
 * Flags: C and V come from the final ADDS of the picked index (always clear here). */
Next battle_pickRandomTaggedTableEntry_80AAB04(void) {
    TaggedPick pick = pick_tagged_table_entry(G(u16, R0), (s32)R1, R2);
    R0 = pick.value;
    SET_FLAGS_ADD(pick.add_operand, pick.add_operand);
    RETURN_TO_CALLER();
}

/* ── rand_pickTable2bit ── */
/* Column mask: each table row holds 16 entries. */
enum { TABLE_COLUMN_MASK = 0xF };


RngStep advance_rng_GetRNG(void);

/* Pick a 2-bit value from a 16-entry row of the table at byte_8020B9C.
 * The row is selected by table_row; the column by the low nibble of a random number.
 * Returns the stored byte shifted down to 2 bits. */
TablePick pick_table_2bit(u32 table_row) {
    RngStep rng = advance_rng_GetRNG();
    u32 column = rng.result & TABLE_COLUMN_MASK;
    u32 entry = byte_8020B9C[(table_row << 4) + column];
    return (TablePick){ entry >> 2, rng.signBit };
}

/* rand_pickTable2bit(r0 = row) -> r0, r3 */
Next rand_pickTable2bit(void) {
    TablePick pick = pick_table_2bit(R0);
    R0 = pick.value;
    R3 = pick.rng_sign_bit;
    RETURN_TO_CALLER();
}

/* ── util_nandByteArray40_80AAB88 ── */
/* Bitwise NAND of two 40-byte arrays: dst[i] = ~(a[i] | b[i]) for i in [0, 40).
 * The original's push/pop restores r5-r7, so r6/r7 keep their entry values. */
#define NAND_ARRAY_LEN 0x28

void nand_byte_array40(u8 *src_a, u8 *src_b, u8 *dst) {
    for (u32 i = 0; i < NAND_ARRAY_LEN; i++) {
        u8 a = src_a[i];
        u8 b = src_b[i];
        dst[i] = ~(a | b);
    }
}

/* util_nandByteArray40_80AAB88(r0 = src_a, r1 = src_b, r2 = dst) */
Next util_nandByteArray40_80AAB88(void) {
    nand_byte_array40(G(u8, R0), G(u8, R1), G(u8, R2));   /* r6/r7 are left as the caller set them */
    RETURN_TO_CALLER();
}

/* ── chip_rollMarkedChipWithCode_80AABA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_rand_pickTable2bit_result_sub_80AABA4;
/* register form: generated wrapper: rand_pickTable2bit has no typed C interface yet */
static inline call_rand_pickTable2bit_result_sub_80AABA4 call_rand_pickTable2bit_sub_80AABA4(u32 r0) {
    R0 = r0;
    GUEST_CALL(rand_pickTable2bit);
    return (call_rand_pickTable2bit_result_sub_80AABA4){ R0, R3 };
}

typedef struct { u32 r0; } call_getChip8021DA8_result_sub_80AABA4;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_sub_80AABA4 call_getChip8021DA8_sub_80AABA4(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_sub_80AABA4){ R0 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_80AABA4;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_80AABA4 call_GetPositiveSignedRNG_sub_80AABA4(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_80AABA4){ R0, R2, R3, R7 };
}

#define CHIP_COUNT        0x140
#define CLASS_LIST_SIZE   0x100   /* bytes of chip-id list per class */
#define CHIP_CODE_SLOTS   4
#define CODE_ASTERISK     0x1A
#define CODE_UNUSED       0xFF
#define CHIP_FLAG_ELIGIBLE 8
#define NO_CHIP_RESULT    0x201

/* stack frame: 0x10 bytes of locals below the saved r4-r7 and lr */
#define FRAME_SIZE        0x24
#define FRAME_CLASS       0x00    /* rolled class */
#define FRAME_COUNTS      0x04    /* 8 bytes: eligible chips per class */
#define FRAME_CHIP        0x0C    /* chosen chip id */
#define FRAME_SAVED_R4_sub_80AABA4    0x10
#define FRAME_SAVED_R5_sub_80AABA4    0x14
#define FRAME_SAVED_R6_sub_80AABA4    0x18
#define FRAME_SAVED_R7_sub_80AABA4    0x1C
#define FRAME_SAVED_LR_sub_80AABA4    0x20

typedef struct {
    u32 remainder;
    u32 abs_quotient;
} BiosDivResult;

/* BIOS Div (svc 6): r1 = remainder, r3 = |quotient| */
static BiosDivResult bios_div_sub_80AABA4(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    BiosDivResult result;
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    result.remainder = R1;
    result.abs_quotient = R3;
    return result;
}


/* Pick a random eligible chip the player has marked, with one of its codes.
 * The class is rolled from a table; empty classes fall back to lower ones. */
/* register form: the per-class counters live on the guest stack, and a rolled
 * class outside 0..7 reads past them into the saved registers and the caller's
 * stack, so the frame has to be at the original's guest addresses. */
RandomChipResult pick_random_chip(u32 table) {
    RandomChipResult result;
    u32 frame, counts, i, last_r2, last_r3, chip_class;

    SP -= FRAME_SIZE;
    frame = SP;
    counts = frame + FRAME_COUNTS;
    ST32(frame + FRAME_SAVED_R4_sub_80AABA4, R4);
    ST32(frame + FRAME_SAVED_R5_sub_80AABA4, R5);
    ST32(frame + FRAME_SAVED_R6_sub_80AABA4, R6);
    ST32(frame + FRAME_SAVED_R7_sub_80AABA4, R7);
    ST32(frame + FRAME_SAVED_LR_sub_80AABA4, LR);

    call_rand_pickTable2bit_result_sub_80AABA4 roll = call_rand_pickTable2bit_sub_80AABA4(table);
    ST32(frame + FRAME_CLASS, roll.r0);
    ST32(counts, 0);
    ST32(counts + 4, 0);
    last_r2 = 0;
    last_r3 = roll.r3;

    /* build one list of chip ids per class from the MSB-first bitfield */
    for (i = 0; i < CHIP_COUNT; i++) {
        u32 mask = 0x80 >> (i & 7);
        u32 data, cls, count;

        last_r2 = mask;
        if (!(LD8(A_unk_2036750 + (i >> 3)) & mask))
            continue;

        data = call_getChip8021DA8_sub_80AABA4(i).r0;
        last_r2 = CHIP_FLAG_ELIGIBLE;
        if (!(LD8(data + 9) & CHIP_FLAG_ELIGIBLE))
            continue;

        cls = LD8(data + 5);
        count = LD8(counts + cls);
        ST16(A_dword_2033000 + cls * CLASS_LIST_SIZE + count * 2, i);
        ST8(counts + cls, count + 1);
        last_r2 = counts;
        last_r3 = count + 1;
    }

    if ((LD32(counts) | LD32(counts + 4)) == 0) {
        result.chip_and_code = NO_CHIP_RESULT;
        result.r1 = 0;
        result.r2 = last_r2;
        result.r3 = last_r3;
        result.none_found = true;
    } else {
        u32 slot_count, chip, data, code, code_count;
        bool found = true;

        /* search downwards from the rolled class */
        chip_class = LD32(frame + FRAME_CLASS);
        while (LD8(counts + chip_class) == 0) {
            if ((s32)chip_class < 1) {
                found = false;
                break;
            }
            chip_class--;
        }

        /* the original's second search; it hangs if this finds nothing */
        if (!found) {
            chip_class = LD32(frame + FRAME_CLASS);
            for (;;) {
                chip_class += 4;
                if (LD8(frame + chip_class) != 0)
                    break;
                chip_class++;
                if ((s32)chip_class >= 5) {
                    for (;;) {
                    }
                }
            }
        }
        ST32(frame + FRAME_CLASS, chip_class);

        call_GetPositiveSignedRNG_result_sub_80AABA4 rng = call_GetPositiveSignedRNG_sub_80AABA4();
        chip_class = LD32(frame + FRAME_CLASS);
        slot_count = LD8(counts + chip_class);
        BiosDivResult slot = bios_div_sub_80AABA4(rng.r0, slot_count);
        chip = LD16(A_dword_2033000 + chip_class * CLASS_LIST_SIZE + slot.remainder * 2);
        ST32(frame + FRAME_CHIP, chip);
        data = call_getChip8021DA8_sub_80AABA4(chip).r0;

        /* count the chip's lettered codes */
        for (code_count = 0; code_count < CHIP_CODE_SLOTS; code_count++) {
            u32 entry = LD8(data + code_count);
            if (entry == CODE_ASTERISK || entry == CODE_UNUSED)
                break;
        }

        code = CODE_ASTERISK;
        result.r2 = 0;
        result.r3 = code_count;

        /* choose one of them; a chip with none gets the asterisk code */
        if (code_count != 0) {
            call_GetPositiveSignedRNG_result_sub_80AABA4 code_rng = call_GetPositiveSignedRNG_sub_80AABA4();
            BiosDivResult pick = bios_div_sub_80AABA4(code_rng.r0, code_count);
            code = LD8(data + pick.remainder);
            result.r2 = code_rng.r2;
            result.r3 = pick.abs_quotient;
        }

        chip = LD32(frame + FRAME_CHIP);
        result.chip_and_code = (code << 9) | chip;
        result.r1 = chip;
        result.none_found = false;
    }

    R4 = LD32(frame + FRAME_SAVED_R4_sub_80AABA4);
    R5 = LD32(frame + FRAME_SAVED_R5_sub_80AABA4);
    R6 = LD32(frame + FRAME_SAVED_R6_sub_80AABA4);
    R7 = LD32(frame + FRAME_SAVED_R7_sub_80AABA4);
    SP += FRAME_SIZE;
    return result;
}

/* chip_rollMarkedChipWithCode_80AABA4(r0 = class roll table) -> r0 = chip | code << 9; C set if no chip was eligible */
Next chip_rollMarkedChipWithCode_80AABA4(void) {
    RandomChipResult result = pick_random_chip(R0);
    R0 = result.chip_and_code;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_CMP(result.none_found, 1);    /* C = none found, V clear */
    RETURN_TO_CALLER();
}

/* ── battle_rollRandomChipDrop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_battle_rollRandomChipDrop(void) {
    return step_positive_rng().value;
}

u32 scan_marked_chips(void);
typedef struct { u32 result; bool c; bool v; } call_sub_80AAE36_result;
/* generated wrapper: chip_hasNoMarkedFlag8Chip_80AAE36 calls its typed function scan_marked_chips directly (C values, no guest registers) */
static inline call_sub_80AAE36_result call_sub_80AAE36(void) {
    u32 result = scan_marked_chips();
    return (call_sub_80AAE36_result){ result, (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

void pack_sort_and_reinit_chip_aux_data(void);
/* generated wrapper: pack_sortAndReinitChipAuxData calls its typed function pack_sort_and_reinit_chip_aux_data directly (C values, no guest registers) */
static inline void call_pack_sortAndReinitChipAuxData(void) {
    pack_sort_and_reinit_chip_aux_data();
}

void tally_owned_chips_by_attr(OwnedChipAttrTally *tally);
/* generated wrapper: get_tallyOwnedChipsByAttr calls its typed function tally_owned_chips_by_attr directly (C values, no guest registers) */
static inline void call_get_tallyOwnedChipsByAttr(u32 tally) {
    tally_owned_chips_by_attr(G(OwnedChipAttrTally, tally));
}

TablePick pick_table_2bit(u32 table_row);
/* generated wrapper: rand_pickTable2bit calls its typed function pick_table_2bit directly (C values, no guest registers) */
static inline u32 call_rand_pickTable2bit(u32 table_row) {
    return pick_table_2bit(table_row).value;
}

ChipBonus pick_random_chip_bonus(u32 bonusKind, s32 matchesToSkip);
typedef struct { u32 chipId; u32 bonus; bool v; } call_getRandomChipBonusOfKindFromTable_result;
/* generated wrapper: getRandomChipBonusOfKindFromTable calls its typed function pick_random_chip_bonus directly (C values, no guest registers) */
static inline call_getRandomChipBonusOfKindFromTable_result call_getRandomChipBonusOfKindFromTable(u32 bonusKind, u32 r1) {
    ChipBonus result = pick_random_chip_bonus(bonusKind, (s32)r1);
    return (call_getRandomChipBonusOfKindFromTable_result){ result.chipId, result.bonus, ((~((u32)0 ^ (u32)result.slot) & ((u32)0 ^ ((u32)0 + (u32)result.slot))) >> 31) != 0 };
}

/* battle_rollRandomChipDrop (bn6f, 080AAC8C-080AAD04)
 * Rolls the chip drop after a battle. Returns 0xFFFF when the roll gives nothing,
 * 0 when no owned chip is in range, otherwise a packed chip-bonus reward.
 * The original's C and V flags depend on the path, so the result also carries
 * CMP operands that leave the same flags. */

#define NO_DROP_VALUE 0xFFFF

/* Operand values used to produce a chosen carry/overflow pair from a compare. */
#define S32_MIN_BITS 0x80000000u
#define S32_MAX_BITS 0x7FFFFFFFu
#define MINUS_ONE_BITS 0xFFFFFFFFu

enum {
    GATED_ROLL_LIMIT = 8,   /* rolls below this (out of 256) must also pass the chip gate */
    TALLY_SLOTS = 6         /* entries in the owned-chip tally */
};

typedef struct {
    u32 value;    /* the drop returned to the caller */
    u32 cmp_lhs;  /* CMP operands that leave the original's C and V flags */
    u32 cmp_rhs;
} ChipDropResult;

/* CMP a, b sets C = (a >= b) unsigned and V = signed overflow of a - b.
 * Pick operands that produce the requested carry and overflow. */
static ChipDropResult chip_drop_result(u32 value, bool carry, bool overflow) {
    ChipDropResult res;
    res.value = value;
    if (carry) {
        res.cmp_lhs = overflow ? S32_MIN_BITS : 1u;
        res.cmp_rhs = overflow ? 1u : 0u;
    } else {
        res.cmp_lhs = overflow ? S32_MAX_BITS : 0u;
        res.cmp_rhs = overflow ? MINUS_ONE_BITS : 1u;
    }
    return res;
}

/* frame: stack scratch area. The first word holds the drop table row, and the
 * owned-chip tally filled by get_tallyOwnedChipsByAttr starts at the second word. */
static ChipDropResult roll_chip_drop(u32 table_row, u32 *frame) {
    u16 *tally = (u16 *)&frame[1];
    *frame = table_row;

    /* A low roll must also pass the marked-chip gate. */
    u32 roll = call_GetPositiveSignedRNG_battle_rollRandomChipDrop() & 0xFF;
    if (roll < GATED_ROLL_LIMIT) {
        call_sub_80AAE36_result gate = call_sub_80AAE36();
        if (gate.result == 0)
            return chip_drop_result(NO_DROP_VALUE, gate.c, gate.v);
    }

    /* Pick a chip category, then find a non-empty tally slot near it. */
    call_pack_sortAndReinitChipAuxData();
    call_get_tallyOwnedChipsByAttr((uintptr_t)tally);
    s32 first_slot = call_rand_pickTable2bit(*frame);

    s32 slot = first_slot;
    bool searching_up = false;          /* true once the search has turned around */
    u16 owned_count;
    for (;;) {
        owned_count = tally[slot];
        if (owned_count != 0)
            break;
        if (!searching_up) {
            /* Walk down toward the start of the tally. */
            if (slot > 0) {
                slot--;
                continue;
            }
            /* Reached the start: walk up from the original slot. */
            searching_up = true;
            slot = first_slot;
            continue;
        }
        if (++slot >= TALLY_SLOTS)
            return chip_drop_result(0, false, false);   /* no owned chip in range */
    }

    /* Choose one of the owned chips in that category at random and fetch its bonus. */
    s32 rng = call_GetPositiveSignedRNG_battle_rollRandomChipDrop();
    /* BIOS Div: the remainder selects the chip. */
    u32 matches_to_skip = rng % owned_count;
    call_getRandomChipBonusOfKindFromTable_result drop =
        call_getRandomChipBonusOfKindFromTable(slot, matches_to_skip);

    /* The reward packs the bonus above the chip ID; the shift's carry is bit 23 of the bonus. */
    bool carry = ((drop.bonus >> 23) & 1) != 0;
    return chip_drop_result(drop.chipId | (drop.bonus << 9), carry, drop.v);
}

/* The original's push/pop of r4, r6, r7 is not reproduced. Those registers are
 * restored by the original on return, so the adapter leaves them alone. */
Next battle_rollRandomChipDrop(void) {
    /* register form: the 0x20-byte frame is reserved on the guest stack, as in the original,
     * and its address is passed to the typed core, which stores and reads the scratch slots */
    SP -= 0x20;
    ChipDropResult res = roll_chip_drop(R0, G(u32, SP));
    SP += 0x20;
    R0 = res.value;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── getRandomChipBonusOfKindFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ R0 };
}

typedef struct { u32 r0, r2, r3; } call_GetPositiveSignedRNG_result_getRandomChipBonusOfKindFromTable;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_getRandomChipBonusOfKindFromTable call_GetPositiveSignedRNG_getRandomChipBonusOfKindFromTable(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_getRandomChipBonusOfKindFromTable){ R0, R2, R3 };
}

/* getRandomChipBonusOfKindFromTable: 080AAD04-080AAD70 THUMB, bn6f asm29.s:12834
 *
 * Finds the (skip+1)-th chip whose kind byte (offset 5) equals bonusKind, then
 * picks at random one of the nonzero bonus slots of that chip's 4-byte row and
 * returns the chip id plus the chip data byte at that slot.
 */

#define CHIP_ID_LIMIT      0x140
#define CHIP_KIND_OFFSET   5
#define CHIP_ROW_STRIDE    0xC
#define CHIP_ROW_SLOTS     4


/* register form: SWI 6 (Div) takes numerator in r0 and denominator in r1,
 * and returns the quotient in r0. */
static u32 bios_div_quotient(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

ChipBonus pick_random_chip_bonus(u32 bonusKind, s32 matchesToSkip) {
    u32 chipId = 1;
    Rec_dword_203300C *record = dword_203300C;   /* chip flag record for chipId */
    u32 chipPtr = 0;                /* the value the original leaves in r0 */

    /* Scan for the (matchesToSkip+1)-th chip of the requested kind. */
    for (; chipId < CHIP_ID_LIMIT; chipId++, record += 1) {
        chipPtr = record->unk_00;
        if (chipPtr == 0)
            continue;
        chipPtr = call_getChip8021DA8(chipId).r0;
        if (LD8(chipPtr + CHIP_KIND_OFFSET) != bonusKind)
            continue;
        if (matchesToSkip < 1)
            break;
        matchesToSkip--;
    }

    /* Collect the indices of the nonzero bonus slots in this chip's row.
     * The original keeps these in a stack scratch buffer; a local array holds
     * the same values for the reads below. */
    u32 row = A_dword_2033000 + CHIP_ROW_STRIDE * chipId;
    u32 slots[CHIP_ROW_SLOTS];
    u32 slotCount = 0;
    for (u32 i = 0; i < CHIP_ROW_SLOTS; i++) {
        if (LD8(row + i) != 0) {
            slots[slotCount] = i;
            slotCount++;
        }
    }

    /* Random pick among the nonzero slots: roll % slotCount, where the
     * remainder comes from the BIOS divide (truncating, sign of the numerator). */
    u32 roll = call_GetPositiveSignedRNG_getRandomChipBonusOfKindFromTable().r0;
    s32 quotient = bios_div_quotient(roll, slotCount);
    s32 remainder = roll - quotient * (s32)slotCount;

    u32 slot = slots[remainder];
    u32 bonus = LD8(chipPtr + slot);

    ChipBonus result;
    result.chipId = chipId;
    result.bonus = bonus;
    result.slot = slot;
    return result;
}

/* Thin adapter: r0 = bonus kind, r1 = matches to skip -> r0 = chip id, r1 = bonus.
 * The original's last flag-setting op is ADDS 0 + slot, so V is set from that. */
Next getRandomChipBonusOfKindFromTable(void) {
    ChipBonus picked = pick_random_chip_bonus(R0, (s32)R1);
    R0 = picked.chipId;
    R1 = picked.bonus;
    SET_FLAGS_ADD(0, picked.slot);
    RETURN_TO_CALLER();
}

/* ── get_tallyOwnedChipsByAttr ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_tally_owned_chips_by_attr_chip_data *call_getChip8021DA8_get_tallyOwnedChipsByAttr(u32 which_chip) {
    return G(Rec_tally_owned_chips_by_attr_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* get_tallyOwnedChipsByAttr: 080AAD70-080AADA6 THUMB, bn6f asm29.s:12900
 * Zeroes the three u32 counters at the output pointer, then for each owned
 * chip slot (1..0x13F) adds 1 to the u16 counter for that chip's attribute.
 * Slots with a zero flag word or an attribute of 0xFF are skipped. */

#define OWNED_CHIP_SLOT_FIRST   1
#define OWNED_CHIP_SLOT_END     0x140   /* exclusive upper bound on chip index */
#define OWNED_CHIP_SLOT_STRIDE  0xC     /* bytes per entry in the slot table */
#define CHIP_ATTR_OFFSET        5       /* attribute byte inside ChipData */
#define CHIP_ATTR_NONE          0xFF

void tally_owned_chips_by_attr(OwnedChipAttrTally *tally) {
    /* Clear the three u32 counters. */
    ST32((u32)(uintptr_t)tally, 0);
    ST32((u32)(uintptr_t)tally + 4, 0);
    ST32((u32)(uintptr_t)tally + 8, 0);

    Rec_dword_203300C *slot = dword_203300C;
    for (u32 chip = OWNED_CHIP_SLOT_FIRST; chip < OWNED_CHIP_SLOT_END;
         chip++, slot += 1) {
        /* Skip slots that are not owned. */
        if (slot->unk_00 == 0)
            continue;

        Rec_tally_owned_chips_by_attr_chip_data *chip_data = call_getChip8021DA8_get_tallyOwnedChipsByAttr(chip);
        u8 attr = chip_data->unk_05;
        if (attr == CHIP_ATTR_NONE)
            continue;

        /* Each attribute counter is a u16 at tally + attr * 2. */
        u16 *counter = G(u16, (u32)(uintptr_t)tally + attr * 2);
        *counter = (u32)*counter + 1;
    }
}

/* get_tallyOwnedChipsByAttr(r0 = tally pointer) */
Next get_tallyOwnedChipsByAttr(void) {
    tally_owned_chips_by_attr(G(OwnedChipAttrTally, R0));
    RETURN_TO_CALLER();
}

/* ── pack_sortAndReinitChipAuxData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
/* generated wrapper: TakeChips calls its typed function take_chips directly (C values, no guest registers) */
static inline void call_TakeChips(u32 chip_idx, u32 chip_code, u32 amount) {
    take_chips(chip_idx, chip_code, amount);
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords_pack_sortAndReinitChipAuxData(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

PackAddResult pack_add_chip_set_library_flag(u32 chip_idx, u32 search_item, u32 count);
/* generated wrapper: pack_addChipByIdSetLibraryFlag_8021B2A calls its typed function pack_add_chip_set_library_flag directly (C values, no guest registers) */
static inline void call_pack_addChipByIdSetLibraryFlag_8021B2A(u32 chip_idx, u32 search_item, u32 count) {
    pack_add_chip_set_library_flag(chip_idx, search_item, count);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_reinit_chip_aux_data_chip *call_getChip8021DA8_pack_sortAndReinitChipAuxData(u32 which_chip) {
    return G(Rec_reinit_chip_aux_data_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Chip list entries are 16-bit: low 9 bits are the chip index, high 7 bits the search item. */
#define CHIP_LIST_ENTRIES_PER_SLOT 0x1E   /* 30 halfwords per slot; slot count is at S2001c04 + 5 */
#define CHIP_AUX_STRIDE            0x0C   /* size of one chip aux record */
#define CHIP_AUX_RECORD_COUNT      0x140  /* 0xA0 * 2 records */

/* Number of list entries: 30 per slot, times the slot count byte. */
static u32 chip_list_entry_count(void) {
    S2001c04 *slot_count_block = eToolkit.S2001c04_Ptr;
    return CHIP_LIST_ENTRIES_PER_SLOT * LD8((uintptr_t)slot_count_block + 5);
}

static u32 chip_list_cursor(void) {
    return (u32)(uintptr_t)eToolkit.S_Chip_2002178_Ptr;
}

/* Take every chip in the list from the pool. The entry count is never zero in practice;
 * the do-while matches the original's first-iteration-always behavior exactly. */
static void take_chips_from_list(void) {
    u32 cursor = chip_list_cursor();
    u32 remaining = chip_list_entry_count();
    do {
        u32 entry = LD16(cursor);
        call_TakeChips(entry & 0x1FF, entry >> 9, 1);
        cursor += 2;
    } while (--remaining != 0);
}

/* Re-add every chip in the list to the pool, setting its library flag. */
static void add_chips_from_list(void) {
    u32 cursor = chip_list_cursor();
    u32 remaining = chip_list_entry_count();
    do {
        u32 entry = LD16(cursor);
        call_pack_addChipByIdSetLibraryFlag_8021B2A(entry & 0x1FF, entry >> 9, 1);
        cursor += 2;
    } while (--remaining != 0);
}

/* Clear the aux record of every chip that is not kept: type 2 chips, chips with
 * flag 0x20 set, and chips 0x137..0x139. */
static void reinit_chip_aux_data(void) {
    u32 record = A_dword_2033000;
    for (s32 chip_index = 0; chip_index < CHIP_AUX_RECORD_COUNT; chip_index++) {
        Rec_reinit_chip_aux_data_chip *chip = call_getChip8021DA8_pack_sortAndReinitChipAuxData(chip_index);
        bool keep = true;

        if (chip->unk_07 == 2)
            keep = false;
        else if (chip->unk_09 & 0x20)
            keep = false;
        else if (chip_index == 0x137 || chip_index == 0x138 || chip_index == 0x139)
            keep = false;

        if (!keep)
            ST32(record, 0);
        record += CHIP_AUX_STRIDE;
    }
}

/* Rebuild the chip pool packing and reset the chip aux data. */
void pack_sort_and_reinit_chip_aux_data(void) {
    take_chips_from_list();

    /* Copy the toolkit's buffer into the working table (0xF00 bytes). */
    call_CopyWords_pack_sortAndReinitChipAuxData((u32)(uintptr_t)eToolkit.Unk2002230_Ptr, A_dword_2033000, 0xF00);

    add_chips_from_list();
    reinit_chip_aux_data();
}

Next pack_sortAndReinitChipAuxData(void) {
    pack_sort_and_reinit_chip_aux_data();
    RETURN_TO_CALLER();
}

/* ── chip_hasNoMarkedFlag8Chip_80AAE36 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_scan_marked_chips_chip *call_getChip8021DA8_sub_80AAE36(u32 which_chip) {
    return G(Rec_scan_marked_chips_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Chip flag byte (ChipData +9): bit 3 marks a chip. Its bit in the table at
 * unk_2036750 (one bit per chip index, MSB first within each byte) is checked. */
#define CHIP_MARKED_BIT       0x8u
#define CHIP_INDEX_END        0x140u
#define CHIP_BITMAP_FIRST_BIT 0x80u   /* bitmap mask of the first chip in a byte */
#define CHIP_BITMAP_BIT_MASK  0x7u    /* chip index -> position within its bitmap byte */

/* Scan chip indices 1..0x13F. A marked chip whose table bit is set ends the scan.
 * Returns 0 if such a chip was found, else 1. */
u32 scan_marked_chips(void) {
    for (u32 idx = 1; idx < CHIP_INDEX_END; idx++) {
        Rec_scan_marked_chips_chip *chip = call_getChip8021DA8_sub_80AAE36(idx);
        u32 flags = chip->unk_09;
        if ((flags & CHIP_MARKED_BIT) == 0)
            continue;

        u32 table_byte = unk_2036750[(idx >> 3)];
        u32 table_bit = CHIP_BITMAP_FIRST_BIT >> (idx & CHIP_BITMAP_BIT_MASK);
        if (table_byte & table_bit)
            return 0;
    }
    return 1;
}

/* chip_hasNoMarkedFlag8Chip_80AAE36(lr) -> r0, c, v
 * r0 = 0 or 1 as above. The original's last flag setter is CMP r0, #1 on the
 * 1 path (C=1, V=0) and the register-shift LSR on the 0 path (C=0, V unchanged,
 * which is 0 except when the first index returns, where it is the entry V).
 * SET_FLAGS_CMP(result, 1) reproduces C and V=0 on every path. */
Next chip_hasNoMarkedFlag8Chip_80AAE36(void) {
    u32 result = scan_marked_chips();
    R0 = result;
    SET_FLAGS_CMP(result, 1);
    RETURN_TO_CALLER();
}

/* ── battle_getRewardTableRow_80AAE98 ── */
/* Each battle reward table row occupies 0x28 bytes. */
enum { REWARD_TABLE_ROW_BYTES = 0x28 };

/* Address of the reward table row for the given enemy index. */
u16 *get_reward_table_row(u32 row_index) {
    return (u16 *)(byte_80AAEA8 + row_index * REWARD_TABLE_ROW_BYTES);
}

Next battle_getRewardTableRow_80AAE98(void) {
    R0 = (u32)(uintptr_t)get_reward_table_row(R0);
    RETURN_TO_CALLER();
}
