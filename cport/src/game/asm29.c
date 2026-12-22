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
/* Call the handler for a map object's current state through the jump table.
 * The handler is entered as the original does: r0 = its address, r1 = the
 * table offset, r2 = the map object data size, r7 = this object's data.
 * Its effects on r2 r4 r5 r6 r10 r11 are left in place, and LR is restored
 * afterwards so the adapter can return to the original caller. */
/* register form: the call goes through a code address read from a jump table,
 * and LR must be restored after the callee returns. */
static void call_object_handler_ho_80A4984(u32 handler, u32 ptr_offset, u32 data_size, u32 object_data) {
    u32 caller_lr = LR;
    R0 = handler;
    R1 = ptr_offset;
    R2 = data_size;
    R7 = object_data;
    GUEST_CALL_ADDR(handler);
    LR = caller_lr;
}

/* Look up the object's handler from its state byte and run it on the object. */
static void dispatch_map_object(OverworldMapObject *map_object) {
    u32 object_id = map_object->Param1;
    u32 object_data = A_OverworldMapObjects + object_id * oMapObjectData_Size;
    u32 ptr_offset = map_object->CurState;
    u32 handler = jt_80A49A0[ptr_offset / sizeof(*jt_80A49A0)];
    call_object_handler_ho_80A4984(handler, ptr_offset, oMapObjectData_Size, object_data);
}

/* ho_80A4984(r5 = map object) -> returns to the caller */
Next ho_80A4984(void) {
    dispatch_map_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initFromParams_80A49B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline u32 call_sprite_load_sub_80A49B0(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A49B0(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_80A49B0;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80A49B0 call_sprite_loadAnimationData_sub_80A49B0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80A49B0){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A49B0(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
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
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_80A49B0 call_sprite_setPriority_8002E14_sub_80A49B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_80A49B0){ R1, R2 };
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c(u32 script_param, u32 header) {
    store_script_param(G(ObjectHeader, header), script_param);
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_80A49B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2, r5; } call_event_80A4A08_result;
/* register form: generated wrapper: event_80A4A08 has no typed C interface yet */
static inline call_event_80A4A08_result call_event_80A4A08(u32 r5, u32 r7) {
    R5 = r5;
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
static u32 init_field_sprite(u32 obj, u32 cfg) {
    /* Load the sprite (category 0x80, two resource IDs from config). */
    u32 sl = call_sprite_load_sub_80A49B0(0x80,
                                                   LD8(cfg + CFG_SPRITE_ID),
                                                   LD8(cfg + CFG_SPRITE_ARG),
                                                   obj);
    obj = sl;   /* sprite_load may return a different object pointer */

    /* Set the initial animation index from config byte 2. */
    call_sprite_setAnimation_sub_80A49B0(LD8(cfg + CFG_ANIM_INDEX), obj);

    /* Load animation data; this also updates obj and may return r2. */
    call_sprite_loadAnimationData_result_sub_80A49B0 la = call_sprite_loadAnimationData_sub_80A49B0(obj);
    obj = la.r5;

    /* Disable the sprite's shadow rendering. */
    call_sprite_noShadow_sub_80A49B0(obj);

    u32 r0;

    /* If byte 3 is 0xFF, temporarily adjust the Z coordinate
     * through the tile/layer-modifier pass. */
    if (LD8(cfg + CFG_Z_MOD_FLAG) == 0xFF) {
        u32 saved_z = LD32(obj + OBJ_Z_COORD);

        /* Query the Z modifier for the substruct at obj+0xC. */
        call_checkZCoordModifiers_8031612_result cz =
            call_checkZCoordModifiers_8031612(obj + OBJ_Z_SUBSTRUCT);
        obj = cz.r5;
        r0  = cz.r0 << 16;
        ST32(obj + OBJ_Z_COORD, r0);

        /* Apply the layer effect using the modified Z. */
        call_applyLayerEffectToOWObject_8035694_result_sub_80A49B0 ae =
            call_applyLayerEffectToOWObject_8035694_sub_80A49B0(obj + OBJ_Z_SUBSTRUCT);
        obj = ae.r5;
        ST32(obj + OBJ_Z_COORD, saved_z);  /* restore the real Z */

        r0 = ae.r0;
    } else {
        /* No Z adjustment: r0 is just the config byte we compared. */
        r0 = LD8(cfg + CFG_Z_MOD_FLAG);
    }

    /* Set sprite priority (obj passed so the callee reads its data). */
    call_sprite_setPriority_8002E14_sub_80A49B0(r0, obj);

    /* Write the 32-bit field at config offset 4 into object word 0x2C. */
    call_sprite_setUnk0x2c(LD32(cfg + CFG_UNK0x2C), obj);

    /* Set the palette index from config byte 8. */
    call_sprite_setPalette_sub_80A49B0(LD8(cfg + CFG_PALETTE_INDEX), obj);

    /* Clear flags and shadow; mark the object's layer. */
    ST8(obj + OBJ_LAYER,  4);
    ST8(obj + OBJ_FLAGS,  0);
    ST8(obj + OBJ_SHADOW, 0);

    /* Fire the post-init event and return its r2. */
    call_event_80A4A08_result ev = call_event_80A4A08(obj, cfg);
    return ev.r2;
}

/* battleObject_initFromParams_80A49B0(r5 = sprite object, r7 = config block, r10 = [layer ctx]) -> r2 */
Next battleObject_initFromParams_80A49B0(void) {
    R2 = init_field_sprite(R5, R7);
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
static inline void call_sprite_setAnimation_event_80A4A08(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static inline call_sprite_update_result_event_80A4A08 call_sprite_update_event_80A4A08(u32 r5) {
    R5 = r5;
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

/* Set both entry flags that are nonzero. */
static void set_entry_flags(u32 entry) {
    u32 flag_a = LD16(entry + oEventRecord_FlagA);
    if (flag_a != 0)
        call_SetEventFlag_event_80A4A08(flag_a);
    u32 flag_b = LD16(entry + oEventRecord_FlagB);
    if (flag_b != 0)
        call_SetEventFlag_event_80A4A08(flag_b);
}

/* Clear both entry flags that are nonzero. */
static void clear_entry_flags(u32 entry) {
    u32 flag_a = LD16(entry + oEventRecord_FlagA);
    if (flag_a != 0)
        call_ClearEventFlag_event_80A4A08(flag_a);
    u32 flag_b = LD16(entry + oEventRecord_FlagB);
    if (flag_b != 0)
        call_ClearEventFlag_event_80A4A08(flag_b);
}

/* Pick the palette (EVENT_171C selects the alternate one) and apply it.
 * A palette of 0xFF means "force white" first. */
static void apply_entry_palette(u32 obj, u32 entry) {
    u32 palette = LD8(entry + oEventRecord_PaletteWhenFlag);
    if (call_TestEventFlagFromImmediate_event_80A4A08(0x17, 0x1C))   /* EVENT_171C: Z set = clear */
        palette = LD8(entry + oEventRecord_Palette);
    if (palette == 0xFF)
        call_sprite_forceWhitePalette(obj);
    call_sprite_setPalette_event_80A4A08(palette, obj);
}

/* Apply an event record to a battle object. Returns the phase the object ends in
 * (1 = still pending, 3 = applied), which the original leaves in r6. */
static u32 run_object_event(u32 obj, u32 entry) {
    u32 phase = 1;

    ST8(obj + oEventObj_Active, 0);
    ST8(obj + oEventObj_Phase, phase);
    set_entry_flags(entry);

    /* A gated entry stays pending until its gate flag is set. */
    u32 gate = LD16(entry + oEventRecord_GateFlag);
    bool gated_out = (gate != 0) && call_TestEventFlag_event_80A4A08(gate);

    if (!gated_out) {
        phase = 3;
        ST8(obj + oEventObj_Active, 1);
        ST8(obj + oEventObj_Phase, phase);
        clear_entry_flags(entry);
        apply_entry_palette(obj, entry);
    }

    /* Switch animation when a request is pending for the active state. */
    if ((LD8(obj + oEventObj_AnimFlags) & LD8(obj + oEventObj_Active)) != 0) {
        ST8(obj + oEventObj_AnimFlags, LD8(obj + oEventObj_Active));
        call_sprite_setAnimation_event_80A4A08(LD8(entry + oEventRecord_Animation), obj);
        obj = call_sprite_loadAnimationData_event_80A4A08(obj).r5;
    }

    call_sprite_update_event_80A4A08(obj);
    return phase;
}

/* event_80A4A08: r5 = battle object, r7 = event record; r6 = resulting phase. */
Next event_80A4A08(void) {
    R6 = run_object_event(R5, R7);
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObjectTailcall ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_freeMapObjectTailcall;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_freeMapObjectTailcall call_FreeOverworldMapObject_ow_freeMapObjectTailcall(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_freeMapObjectTailcall){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tail call: free the overworld map object in r5 and return to our caller.
 * FreeOverworldMapObject leaves r0-r3, r5 and the flags as its result, so nothing is
 * passed back here. The original's push {lr}/pop {pc} is the return to the caller. */
static void free_overworld_map_object_tail(u32 object) {
    call_FreeOverworldMapObject_ow_freeMapObjectTailcall(object);
}

/* ow_freeMapObjectTailcall: r5 = map object -> (tail call to FreeOverworldMapObject) */
Next ow_freeMapObjectTailcall(void) {
    free_overworld_map_object_tail(R5);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchState4Handler_80A4A98 ── */
/* register form: calls battle_objectEnterState4LatchTilePos_80A4AB8 outside this file,
 * which has no typed C interface yet */
static void call_latch_tile_pos(void) {
    GUEST_CALL(battle_objectEnterState4LatchTilePos_80A4AB8);
}

/* register form: calls ow_explosionSpawnerTick_80A4ACC outside this file, which has no typed C interface yet */
static void call_state_handler_4acc(void) {
    GUEST_CALL(ow_explosionSpawnerTick_80A4ACC);
}

/* register form: calls ow_freeObject outside this file, which has no typed C interface yet */
static void call_state_handler_4bd4(void) {
    GUEST_CALL(ow_freeObject);
}

/* Dispatch to the battle-object state handler selected by the byte at [r5+8].
 * The table at 0x080A4AAC has 3 word entries at offsets 0, 4, 8; the byte
 * stored in the object is used directly as the offset into the table. */
static void dispatch_battle_state(OverworldMapObject *r5) {
    u8 state_offset = r5->CurState;
    if (state_offset == 0)
        call_latch_tile_pos();
    else if (state_offset == 4)
        call_state_handler_4acc();
    else
        call_state_handler_4bd4();
}

/* battle_dispatchState4Handler_80A4A98(r5 = battle object ptr) -> all registers, flags (passed through / set by callee) */
Next battle_dispatchState4Handler_80A4A98(void) {
    dispatch_battle_state(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectEnterState4LatchTilePos_80A4AB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r10; } call_ow_explosionSpawnerTick_80A4ACC_result;
/* register form: generated wrapper: ow_explosionSpawnerTick_80A4ACC has no typed C interface yet */
static inline call_ow_explosionSpawnerTick_80A4ACC_result call_ow_explosionSpawnerTick_80A4ACC(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_explosionSpawnerTick_80A4ACC);
    return (call_ow_explosionSpawnerTick_80A4ACC_result){ R2, R4, R5, R6, R10 };
}

/* battle_objectEnterState4LatchTilePos_80A4AB8: put the object in state 4, copy two
 * tile-position bytes into 32-bit fields, then run the shared latch routine
 * (ow_explosionSpawnerTick_80A4ACC). The callee leaves its results in the registers, so nothing is returned here. */
static void battle_object_enter_state4_latch_tile_pos(OverworldMapObject *obj) {
    obj->CurState = 4;                     /* state = 4 */
    obj->Timer = obj->Param2;      /* copy tile X byte into a 32-bit field */
    obj->ExtraWord28 = obj->Param3;      /* copy tile Y byte into a 32-bit field */
    call_ow_explosionSpawnerTick_80A4ACC((u32)(uintptr_t)obj);
}

Next battle_objectEnterState4LatchTilePos_80A4AB8(void) {
    battle_object_enter_state4_latch_tile_pos(G(OverworldMapObject, R5));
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
static bool countdown_done(u32 timer_addr) {
    s32 remaining = LD32(timer_addr);
    if (remaining <= 1)
        return true;
    ST32(timer_addr, remaining - 1);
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
static void pick_spawn_position(u32 obj, u32 *x, u32 *y, u32 *z) {
    u32 select = LD8(obj + OBJ_TABLE_SELECT);

    /* Each table entry is {base address, entry size}; the low 6 bits pick the entry. */
    const Rec_off_80A4B88 *table = &off_80A4B88[((select >> 6) & 3)];
    u32 coords_size = table->unk_04;
    u32 coords = table->unk_00 + (select & 0x3F) * coords_size;

    /* Remainder of a random number divided by 8 picks a row of signed base offsets. */
    s32 slot = (s32)call_GetPositiveSignedRNG_sub_80A4ACC().r0 % 8;
    const Rec_byte_80A4BA4 *offsets = &byte_80A4BA4[slot];
    s32 base_x = offsets->unk_00;
    s32 base_y = offsets->unk_02;
    s32 base_z = offsets->unk_04;

    /* Second random number supplies the three jitter nibbles. */
    u32 jitter = call_GetPositiveSignedRNG_sub_80A4ACC().r0;

    *x = jitter_axis(base_x, jitter, 0) + LD32(coords) + LD32(obj + OBJ_ORIGIN);
    *y = jitter_axis(base_y, jitter, 8) + LD32(coords + 4) + LD32(obj + OBJ_ORIGIN + 4);
    *z = jitter_axis(base_z, jitter, 16) + LD32(coords + 8) + LD32(obj + OBJ_ORIGIN + 8);
}

static void tick_spawner(u32 obj) {
    if (!countdown_done(obj + OBJ_SPAWN_TIMER))
        return;
    ST32(obj + OBJ_SPAWN_TIMER, LD8(obj + OBJ_SPAWN_RELOAD));

    u32 x, y, z;
    pick_spawn_position(obj, &x, &y, &z);
    call_SpawnOverworldMapObject_result spawn =
        call_SpawnOverworldMapObject_sub_80A4ACC(SPAWN_LAYER, x, y, z, SPAWN_FLAGS);

    if (!countdown_done(obj + OBJ_SOUND_TIMER))
        return;
    u32 sound_reload = LD8(obj + OBJ_SOUND_RELOAD);
    ST32(obj + OBJ_SOUND_TIMER, sound_reload);
    if (sound_reload != 0)
        call_PlaySoundEffect_sub_80A4ACC(SOUND_HIT_BOMB_1, spawn.r2);
}

/* Entry point. The original pops r4, r5 and r6 back to their entry values on
 * exit, and the callees can change them, so all three are restored here. */
Next ow_explosionSpawnerTick_80A4ACC(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6;
    tick_spawner(entry_r5);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── ow_freeObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_freeObject;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_freeObject call_FreeOverworldMapObject_ow_freeObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_freeObject){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free the overworld map object at objectPtr. The original tail-calls
 * FreeOverworldMapObject, so its results (r0-r3, r5, and the flags) stay in
 * the registers for the caller. */
static void free_overworld_object(u32 objectPtr) {
    call_FreeOverworldMapObject_ow_freeObject(objectPtr);
}

/* ow_freeObject(r5 = object) -> returns to lr; r0-r3, r5 and flags come from FreeOverworldMapObject */
Next ow_freeObject(void) {
    free_overworld_object(R5);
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
    u32 saved_z = (u32)obj->Z;
    u32 z_mod   = call_checkZCoordModifiers((u32)(uintptr_t)obj + 0xC);
    obj->Z = z_mod << 16;
    call_applyLayerEffectToOWObject((u32)(uintptr_t)obj + 0xC);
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
typedef struct {
    u32 frameParameters;
} call_sprite_getFrameParameters_result_sprite_tickWithFlagReset_80A4C46;

/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sprite_tickWithFlagReset_80A4C46 call_sprite_getFrameParameters_sprite_tickWithFlagReset_80A4C46(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sprite_tickWithFlagReset_80A4C46){ R0 };
}

typedef struct {
    u32 updateResult, updateArg, updateData, updateScratch, spriteData, object;
    bool z, n, c, v;
} call_sprite_update_result_sprite_tickWithFlagReset_80A4C46;

/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_tickWithFlagReset_80A4C46 call_sprite_update_sprite_tickWithFlagReset_80A4C46(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_tickWithFlagReset_80A4C46){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    FRAME_PARAM_RESET_STATE = 0x80,
    SPRITE_RESET_STATE = 8
};

/* Reset the object's state on flagged frames before advancing its animation. */
static void sprite_tick_with_flag_reset(BattleObject *obj, u32 objectAddress) {
    u32 frameParams = call_sprite_getFrameParameters_sprite_tickWithFlagReset_80A4C46(objectAddress).frameParameters;

    if (frameParams & FRAME_PARAM_RESET_STATE)
        obj->CurState_CurAction = SPRITE_RESET_STATE;

    call_sprite_update_sprite_tickWithFlagReset_80A4C46(objectAddress);
}

/* sprite_tickWithFlagReset_80A4C46(r5 = object) -> r2 r4 r5 (left by sprite_update) */
Next sprite_tickWithFlagReset_80A4C46(void) {
    sprite_tick_with_flag_reset(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── ow_freeOverworldMapObject_80A4C5C ── */
/* ow_freeOverworldMapObject_80A4C5C: tail-call wrapper that frees the current overworld map object
 * and returns to the caller. The data at byte_80A4C64 immediately follows
 * this routine in the ROM and is consumed by other functions. */
Next ow_freeOverworldMapObject_80A4C5C(void) {
    GUEST_CALL(FreeOverworldMapObject);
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

/* register form: calls sub_80A5350 outside this file, which has no typed C interface yet */
/* leftover unused: sub_80A5350's r0 (it becomes mapEntry_update_80A51F8's r0 and flags, which its callers
 * do not read) */
static u32 call_sub_80A5350(void) {
    GUEST_CALL(sub_80A5350);
    return R0;
}

/* ---------- typed function ---------- */

/* Entry-controller update. If the entry's trigger flag is set, load the sprite for it,
 * clear its two associated flags, and call mapEntry_onUpdate_80A5268. Otherwise set those flags,
 * mark the entry hidden, and call sub_80A5350.
 * The output r0/flags come from whichever tail subroutine was called. */
static u32 update_entry(OverworldMapObject *ctrl_addr, u32 entry_addr) {
    u16 trigger   = LD16(entry_addr);
    u8  sprite_a2 = LD8(entry_addr + 6);
    u8  sprite_a3 = LD8(entry_addr + 7);
    u8  priority  = LD8(entry_addr + 0xC);
    u8  animation = LD8(entry_addr + 8);
    u8  unk0x2c   = LD8(entry_addr + 0xA);
    u8  palette   = LD8(entry_addr + 0xB);
    u16 flag2     = LD16(entry_addr + 2);
    u16 flag4     = LD16(entry_addr + 4);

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
    R0 = update_entry(G(OverworldMapObject, R5), R7);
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
static void sub_80A5268_impl(u32 r7, OverworldMapObject *r5) {
    u16 flag_a = LD16(r7 + 0x0);
    if (test_event_flag_sub_80A5268(flag_a))
        goto done;

    /* Common fade tick: if bit 1 of the fade result is clear, fall into the
     * state-driven branches below. */
    {
        u32 fade = screen_fade_80062C8();
        if (!((fade >> 2) & 1)) {
            u8 sub_state = LD8(r7 + 0x7);
            if (sub_state == 1) {
                u8 anim_a = LD8(r7 + 0x8);
                u8 anim_b = LD8(r7 + 0x9);
                sprite_set_anim(anim_b);
                sprite_load_animation_data();
                set_event_flag(LD16(r7 + 0x4));
                r5->Timer = 0;
                r5->CurState = 0x0C;
                goto done;
            } else {
                u16 sound = LD16(r7 + 0xE);
                if (sound != 0xFFFF)
                    play_sound_effect_sub_80A5268(sound);
            }
        }
    }

    /* Shared tail: set flag_c, then branch on anim_b vs anim_a. */
    set_event_flag(LD16(r7 + 0x4));
    {
        u8 anim_a = LD8(r7 + 0x8);
        u8 anim_b = LD8(r7 + 0x9);
        if (anim_b == anim_a) {
            set_event_flag(LD16(r7 + 0x2));
            r5->CurState = 0x10;
        } else {
            sprite_set_anim(anim_b);
            sprite_load_animation_data();
            r5->CurState = 0x08;
        }
    }

done:
    sprite_update_fn();
}

/* mapEntry_onUpdate_80A5268(r2, r4, r5=parent, r6, r7=sub, r10, lr) -> preserved */
Next mapEntry_onUpdate_80A5268(void) {
    /* r7/r5 are inputs the typed function consumes; lr is left as-is by the original
     * (`pop {pc}` returns via the saved lr). No other output is computed here. */
    sub_80A5268_impl(R7, G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_signalEventAtAnimEnd_80A52E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_sprite_getFrameParameters_result;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result call_sprite_getFrameParameters(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result){ R0, R2 };
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sub_80A52E4;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80A52E4 call_sprite_update_sub_80A52E4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_80A52E4){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit 7 of the frame parameter word from sprite_getFrameParameters. */
#define FRAME_FLAG_EVENT 0x80u

/* npc_signalEventAtAnimEnd_80A52E4: per-frame sprite update. If the current frame's parameters have
 * FRAME_FLAG_EVENT set, raise the event flag named at record+2 and mark the
 * sprite's byte at +8 with 0x10. Then run the regular sprite update. */
static void update_sprite_frame(OverworldMapObject *sprite, u32 record) {
    call_sprite_getFrameParameters_result frame = call_sprite_getFrameParameters((u32)(uintptr_t)sprite);

    if (frame.r0 & FRAME_FLAG_EVENT) {
        u32 event_id = LD16(record + 2);
        call_SetEventFlag(event_id);
        sprite->CurState = 0x10;
    }

    call_sprite_update_sub_80A52E4((u32)(uintptr_t)sprite);
}

/* npc_signalEventAtAnimEnd_80A52E4: r5 = sprite, r7 = record. Outputs r2 r4 r5 are left by sprite_update. */
Next npc_signalEventAtAnimEnd_80A52E4(void) {
    update_sprite_frame(G(OverworldMapObject, R5), R7);
    RETURN_TO_CALLER();
}

/* ── object_beastRoarCutsceneTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_sprite_getFrameParameters_result_object_beastRoarCutsceneTick;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_object_beastRoarCutsceneTick call_sprite_getFrameParameters_object_beastRoarCutsceneTick(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_object_beastRoarCutsceneTick){ R0, R2, R3 };
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_object_beastRoarCutsceneTick(u32 flag) {
    story_flag_set(flag);
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_beastRoarCutsceneTick;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_beastRoarCutsceneTick call_PlaySoundEffect_object_beastRoarCutsceneTick(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_beastRoarCutsceneTick){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_object_beastRoarCutsceneTick;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_beastRoarCutsceneTick call_sprite_update_object_beastRoarCutsceneTick(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_beastRoarCutsceneTick){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Beast roar cutscene object: each tick, either wait for the animation to finish
 * (then set the event flag and mark the object done) or advance the timer and
 * play the roar sound effects at fixed frames. Always ends by updating the sprite. */

#define ROAR_ANIM_DONE_MASK   0x80    /* frame parameter bit: animation finished */
#define ROAR_STATE_DONE       0x10    /* object state written when the roar ends */
#define OBJ_STATE_OFF         0x08    /* u8 state field */
#define OBJ_TIMER_OFF         0x24    /* u32 frame timer */
#define PARAMS_EVENT_FLAG_OFF 0x02    /* u16 event flag id in the parameter block */

#define ROAR_SFX_FRAME_32     0x14C   /* roar starts */
#define ROAR_SFX_FRAME_4A     0xE6    /* roar mid-section */
#define ROAR_SFX_FRAME_5D     0x99    /* roar ends */
#define ROAR_TIMER_START      0x32
#define ROAR_TIMER_MID        0x4A
#define ROAR_TIMER_END        0x5D

static void beast_roar_cutscene_tick(OverworldMapObject *obj, u32 params) {
    call_sprite_getFrameParameters_result_object_beastRoarCutsceneTick frame = call_sprite_getFrameParameters_object_beastRoarCutsceneTick((u32)(uintptr_t)obj);

    if (frame.r0 & ROAR_ANIM_DONE_MASK) {
        call_SetEventFlag_object_beastRoarCutsceneTick(LD16(params + PARAMS_EVENT_FLAG_OFF));
        obj->CurState = ROAR_STATE_DONE;
    } else {
        u32 timer = obj->Timer + 1;
        obj->Timer = timer;

        if (timer == ROAR_TIMER_START)
            call_PlaySoundEffect_object_beastRoarCutsceneTick(ROAR_SFX_FRAME_32, frame.r2);
        else if (timer == ROAR_TIMER_MID)
            call_PlaySoundEffect_object_beastRoarCutsceneTick(ROAR_SFX_FRAME_4A, frame.r2);
        else if (timer == ROAR_TIMER_END)
            call_PlaySoundEffect_object_beastRoarCutsceneTick(ROAR_SFX_FRAME_5D, frame.r2);
    }

    call_sprite_update_object_beastRoarCutsceneTick((u32)(uintptr_t)obj);
}

/* object_beastRoarCutsceneTick (0x080A5304): r5 = object, r7 = parameter block */
Next object_beastRoarCutsceneTick(void) {
    beast_roar_cutscene_tick(G(OverworldMapObject, R5), R7);
    RETURN_TO_CALLER();
}

/* ── sub_80A5350 ── */
/* sub_80A5350: thin wrapper that calls FreeOverworldMapObject and pops PC.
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

Next sub_80A5350(void) {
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
typedef struct { u32 first_entry; u32 second_entry; } call_lookupMapEntryPair_80A54A4_result;
/* generated wrapper: lookupMapEntryPair_80A54A4 calls its typed function lookup_map_entry_pair directly (C values, no guest registers) */
static inline call_lookupMapEntryPair_80A54A4_result call_lookupMapEntryPair_80A54A4(u32 object) {
    MapEntryPair result = lookup_map_entry_pair(G(BattleObject, object));
    return (call_lookupMapEntryPair_80A54A4_result){ result.first_entry, result.second_entry };
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline u32 call_sprite_load_sub_80A5448(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A5448(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData_sub_80A5448(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A5448(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

typedef struct { u32 r2; } call_sub_80A5494_result;
/* register form: generated wrapper: sprite_runUpdateTrampoline_80A5494 has no typed C interface yet */
static inline call_sub_80A5494_result call_sub_80A5494(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_runUpdateTrampoline_80A5494);
    return (call_sub_80A5494_result){ R2 };
}

/* Results of sub_80A5448 that the adapter writes back to guest registers. */
typedef struct {
    u32 r2, r4, r5, r6;
} SpriteSetupResult;

/* Sets up a battle object's sprite from its map entry pair.
 * r2 is the result of the final sprite_runUpdateTrampoline_80A5494 call. r4 and r6 come back as they went in,
 * and r5 comes back as the caller passed it, since the original pops them from the stack.
 * Callees may leave r5 changed, so later steps use the value sprite_load returned. */
static SpriteSetupResult setup_sprite_from_map(OverworldMapObject *object, u32 saved_r4, u32 saved_r6) {
    SpriteSetupResult result;
    u32 cur;                /* r5 as the callees leave it */
    u32 table;              /* r7: map entry table */
    u32 entry;              /* r4: map entry pair */
    u32 anim_id;
    call_lookupMapEntryPair_80A54A4_result lookup;
    u32 loaded;
    call_sprite_loadAnimationData_result anim;
    call_sub_80A5494_result last;

    object->Flags = 3;
    lookup = call_lookupMapEntryPair_80A54A4((u32)(uintptr_t)object);
    table = lookup.first_entry;
    entry = lookup.second_entry;

    /* Store the entry's two 16-bit values, shifted to the top half of each word. */
    object->X = LD16(entry) << 16;
    object->Y = LD16(entry + 2) << 16;
    object->Z = 0;

    loaded = call_sprite_load_sub_80A5448(0x80, LD8(table), LD8(table + 1), (u32)(uintptr_t)object);
    cur = loaded;

    anim_id = LD8(table + 2);
    ST8(cur + 5, anim_id);
    call_sprite_setAnimation_sub_80A5448(anim_id, cur);

    anim = call_sprite_loadAnimationData_sub_80A5448(cur);
    cur = anim.r5;
    call_sprite_noShadow_sub_80A5448(cur);
    call_sprite_setPriority_8002E14(2, cur);

    ST8(cur + 5, LD8(table + 3));
    ST8(cur + 8, 4);

    last = call_sub_80A5494(cur);

    result.r2 = last.r2;
    result.r4 = saved_r4;
    result.r5 = (u32)(uintptr_t)object;
    result.r6 = saved_r6;
    return result;
}

/* sub_80A5448: r5 = object, returns r2 = result of sprite_runUpdateTrampoline_80A5494. r4 and r6 are passed
 * in and returned unchanged, because the wrapper calls overwrite them. */
Next sub_80A5448(void) {
    SpriteSetupResult res = setup_sprite_from_map(G(OverworldMapObject, R5), R4, R6);
    R2 = res.r2;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── sprite_runUpdateTrampoline_80A5494 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sub_80A5494;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80A5494 call_sprite_update_sub_80A5494(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_80A5494){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_runUpdateTrampoline_80A5494: 080A5494-080A549C (bn6f asm29.s:856).
 * Tail-calls sprite_update with r5 unchanged. The callee leaves its results in
 * r0-r5 and the flags, so nothing is returned here. */
static void sprite_update_tail(u32 r5) {
    (void)call_sprite_update_sub_80A5494(r5);
}

/* inputs: r5, lr; outputs: r2 r4 r5; preserved: r4 r5 */
Next sprite_runUpdateTrampoline_80A5494(void) {
    sprite_update_tail(R5);
    RETURN_TO_CALLER();
}

/* ── ow_releaseOverworldMapObject_80A549C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_releaseOverworldMapObject_80A549C;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_releaseOverworldMapObject_80A549C call_FreeOverworldMapObject_ow_releaseOverworldMapObject_80A549C(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_releaseOverworldMapObject_80A549C){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Releases an overworld map object by delegating to FreeOverworldMapObject.
 * The callee's results (r0-r3, r5) and condition flags are left in place for the caller. */
static void release_overworld_map_object(u32 objectRef) {
    call_FreeOverworldMapObject_ow_releaseOverworldMapObject_80A549C(objectRef);
}

/* ow_releaseOverworldMapObject_80A549C(r5 = object ref) -> r0-r3, r5, flags as set by FreeOverworldMapObject */
Next ow_releaseOverworldMapObject_80A549C(void) {
    release_overworld_map_object(R5);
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

    pair.first_entry = off_80A54D8[table_slot] + entry_index_offset;
    pair.second_entry = off_80A54E4[table_slot] + entry_index_offset;
    return pair;
}

/* lookupMapEntryPair_80A54A4: the object -> two table entries */
Next lookupMapEntryPair_80A54A4(void) {
    MapEntryPair pair = lookup_map_entry_pair(G(BattleObject, R5));
    R0 = pair.first_entry;
    R1 = pair.second_entry;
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
static inline u32 call_sprite_load_sub_80A5514(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A5514(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_80A5514;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80A5514 call_sprite_loadAnimationData_sub_80A5514(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80A5514){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A5514(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_sub_80A5514;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_sub_80A5514 call_applyLayerEffectToOWObject_8035694_sub_80A5514(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_sub_80A5514){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; } call_sprite_setPriority_8002E14_result_sub_80A5514;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_80A5514 call_sprite_setPriority_8002E14_sub_80A5514(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_80A5514){ R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80A5514;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80A5514 call_PlaySoundEffect_sub_80A5514(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80A5514){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r10, r11; } call_sub_80A5588_result;
/* register form: generated wrapper: owMapObject_bbsObjectUpdate_80A5588 has no typed C interface yet */
static inline call_sub_80A5588_result call_sub_80A5588(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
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

typedef struct {
    u32 r2;
    u32 r5;
    u32 r10;
    u32 r11;
} sub_80A5514_result;

static sub_80A5514_result ow_obj_spawn_setup(OverworldMapObject *ow_obj, u32 src_obj, Toolkit *toolkit) {
    /* State byte -> "spawning" (3). */
    ow_obj->Flags = 3;

    /* Pick sprite id: map group 0x85 gets 0x4E, all others get 0x0B. */
    GameState *game_state = toolkit->GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 sprite_id = (map_group == MAP_GROUP_OVERWORLD) ? 0x4E : 0x0B;

    /* Load the sprite (layer 0x80, tile 0x1C). Returns updated handle in r5. */
    u32 sl = call_sprite_load_sub_80A5514(0x80, 0x1C, sprite_id, (u32)(uintptr_t)ow_obj);
    u32 cur_r5 = sl;

    /* Set animation index from the source object's byte 5. */
    call_sprite_setAnimation_sub_80A5514(LD8(src_obj + 5), cur_r5);

    /* Load animation data (updates handle), then remove the shadow. */
    call_sprite_loadAnimationData_result_sub_80A5514 lad = call_sprite_loadAnimationData_sub_80A5514(cur_r5);
    cur_r5 = lad.r5;
    call_sprite_noShadow_sub_80A5514(cur_r5);

    /* Apply layer effect to the sprite handle at cur_r5+0xC; may rewrite r5, r6, r10. */
    call_applyLayerEffectToOWObject_8035694_result_sub_80A5514 al =
        call_applyLayerEffectToOWObject_8035694_sub_80A5514(cur_r5 + 0xC);
    cur_r5 = al.r5;
    u32 cur_r6 = al.r6;

    /* Set sprite draw priority (r0 and r5 consumed; no relevant outputs tracked). */
    call_sprite_setPriority_8002E14_sub_80A5514(al.r0, cur_r5);

    /* Store the current position as the "previous position" pair. */
    ST32(cur_r5 + 0x24, LD32(cur_r5 + 0x0C));
    ST32(cur_r5 + 0x28, LD32(cur_r5 + 0x10));

    /* Reset animation frame counters, set state timeout, copy animation index. */
    ST8(cur_r5 + 5, 0);
    ST8(cur_r5 + 6, 0);
    ST32(cur_r5 + 0x2C, 0x12);
    ST8(cur_r5 + 7, LD8(cur_r6 + 5));

    /* If "no-sound" flag bit 0 is clear, play the generic entry sound (0x17F). */
    if ((LD8(cur_r5 + 4) & 1) == 0) {
        call_PlaySoundEffect_result_sub_80A5514 se = call_PlaySoundEffect_sub_80A5514(0x17F, 1);
        cur_r5 = se.r5;
        cur_r6 = se.r6;
        /* For a completely unflagged object, start the source's countdown timer. */
        if (LD8(cur_r5 + 4) == 0)
            ST8(cur_r6 + 0xF, 0x0A);
    }

    /* Advance sub-state to 4. */
    ST8(cur_r5 + 8, 4);

    /* Tail-dispatch to per-state handler; original pop restores r5. */
    call_sub_80A5588_result h = call_sub_80A5588(cur_r5, cur_r6);

    sub_80A5514_result res;
    res.r2 = h.r2;
    res.r5 = (u32)(uintptr_t)ow_obj;
    res.r10 = h.r10;
    res.r11 = h.r11;
    return res;
}

/* owMapObject_bbsObjectInit_80A5514(r5 = ow_object, r6 = source_object, r10 = toolkit) -> r2 r5 r10 r11 */
Next owMapObject_bbsObjectInit_80A5514(void) {
    sub_80A5514_result res = ow_obj_spawn_setup(G(OverworldMapObject, R5), R6, G(Toolkit, R10));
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

void update_bobbing_camera_and_play_chime(u32 cam, u32 bbs);
typedef struct { u32 cam; u32 bbs; } call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4_result;
/* generated wrapper: reqBBS_updateBobbingCameraAndPlayChime_80A55D4 calls its typed function update_bobbing_camera_and_play_chime directly (C values, no guest registers) */
static inline call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4_result call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(u32 cam, u32 bbs) {
    update_bobbing_camera_and_play_chime(cam, bbs);
    return (call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4_result){ cam, bbs };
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
static inline call_sprite_update_result_owMapObject_bbsObjectUpdate_80A5588 call_sprite_update_owMapObject_bbsObjectUpdate_80A5588(u32 r5) {
    R5 = r5;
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
static bool bbs_request_pending(u32 object) {
    /* EVENT_4EA (bank 4, flag 0xEA): set means no request */
    if (!call_TestEventFlagFromImmediate(4, 0xEA))
        return false;
    /* EVENT_4EB (bank 4, flag 0xEB): set means no request */
    if (!call_TestEventFlagFromImmediate(4, 0xEB))
        return false;
    /* Object state byte at +8 must not be 2 */
    return LD8(object + 8) != 2;
}

static void bbs_object_update(u32 r5, u32 object) {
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
        call_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(r5, object);
    r5 = chime.cam;
    object = chime.bbs;

    /* Check the pending BBS request if it is still wanted */
    if (bbs_request_pending(object)) {
        call_checkBbsReqFlag_80A5744_result request =
            call_checkBbsReqFlag_80A5744(r5, object);
        r5 = request.r5;
        object = request.r6;
    }

    call_sprite_update_owMapObject_bbsObjectUpdate_80A5588(r5);
}

/* Thin adapter: r5 and r6 are the inputs. The typed function returns nothing,
 * and the callees leave their outputs in the guest registers. */
Next owMapObject_bbsObjectUpdate_80A5588(void) {
    bbs_object_update(R5, R6);
    RETURN_TO_CALLER();
}

/* ── freeMapObject_80A55CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result call_FreeOverworldMapObject_sub_80A55CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frees an overworld map object: passes the object index in r5 straight
 * through to FreeOverworldMapObject and keeps its r2/r5 results. */
typedef struct {
    u32 r2;
    u32 r5;
} FreeMapObjectResult;

static FreeMapObjectResult free_map_object(u32 object_index) {
    call_FreeOverworldMapObject_result res = call_FreeOverworldMapObject_sub_80A55CC(object_index);
    FreeMapObjectResult out;
    out.r2 = res.r2;
    out.r5 = res.r5;
    return out;
}

Next freeMapObject_80A55CC(void) {
    FreeMapObjectResult res = free_map_object(R5);
    R2 = res.r2;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── reqBBS_updateBobbingCameraAndPlayChime_80A55D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6; } call_pickBBSMsgForMapGroup_80A5764_result;
/* register form: generated wrapper: pickBBSMsgForMapGroup_80A5764 has no typed C interface yet */
static inline call_pickBBSMsgForMapGroup_80A5764_result call_pickBBSMsgForMapGroup_80A5764(void) {
    GUEST_CALL(pickBBSMsgForMapGroup_80A5764);
    return (call_pickBBSMsgForMapGroup_80A5764_result){ R0, R5, R6 };
}

typedef struct { u32 r0, r2, r5, r6; } call_sub_80A5690_result;
/* register form: generated wrapper: ow_testCameraInMapRegions_80A5690 has no typed C interface yet */
static inline call_sub_80A5690_result call_sub_80A5690(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(ow_testCameraInMapRegions_80A5690);
    return (call_sub_80A5690_result){ R0, R2, R5, R6 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9; } call_sub_8003694_result_reqBBS_updateBobbingCameraAndPlayChime_80A55D4;
/* register form: generated wrapper: cameraProjectObject_8003694 has no typed C interface yet */
static inline call_sub_8003694_result_reqBBS_updateBobbingCameraAndPlayChime_80A55D4 call_sub_8003694_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(u32 r0) {
    R0 = r0;
    GUEST_CALL(cameraProjectObject_8003694);
    return (call_sub_8003694_result_reqBBS_updateBobbingCameraAndPlayChime_80A55D4){ R2, R4, R5, R6, R7, R8, R9 };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r2, r6, r10; } call_PlaySoundEffect_result_reqBBS_updateBobbingCameraAndPlayChime_80A55D4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_reqBBS_updateBobbingCameraAndPlayChime_80A55D4 call_PlaySoundEffect_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_reqBBS_updateBobbingCameraAndPlayChime_80A55D4){ R2, R6, R10 };
}

/* Field offsets for the bobbing camera object (r5) and the BBS object (r6). */
#define BOBBING_PENDING_OFS       0x05  /* u8: a queued move waits to be applied */
#define BOBBING_PHASE_OFS         0x06  /* u8: 1 = bob finished, idle until the timer restarts it */
#define BOBBING_AXIS_OFS          0x07  /* u8: 0 = +X, 1 = +Y, 2 = -X, 3 = -Y */
#define BOBBING_STATE_OFS         0x08  /* u8: set to 8 when the bob ends on the chime path */
#define BOBBING_X_OFS             0x0C  /* s32: current X offset */
#define BOBBING_Y_OFS             0x10  /* s32: current Y offset */
#define BOBBING_TARGET_X_OFS      0x24  /* s32: queued X offset */
#define BOBBING_TARGET_Y_OFS      0x28  /* s32: queued Y offset */
#define BOBBING_TIMER_OFS         0x2C  /* u32: frames until the next bob cycle */
#define BOBBING_TIMER_RELOAD      0x12

#define BBS_STATE_OFS             0x08  /* u8 on the BBS object: 2 = chime suppressed */
#define BBS_CHIME_COOLDOWN_OFS    0x0F  /* u8 on the BBS object */
#define BBS_CHIME_COOLDOWN_FRAMES 10

#define SFX_BBS_CHIME             0x17F
#define EVENT_FLAG_4EB_GROUP      0x4
#define EVENT_FLAG_4EB_INDEX      0xEB

/* Advances the bobbing camera by one frame. Callees may return new object
 * pointers in r5/r6, so every use below reads the most recent values. */
void update_bobbing_camera_and_play_chime(u32 cam, u32 bbs) {
    /* Count the bob timer down; when it runs out, reload it and restart the bob phase. */
    u32 timer = LD32(cam + BOBBING_TIMER_OFS) - 1;
    ST32(cam + BOBBING_TIMER_OFS, timer);
    if (timer == 0) {
        ST32(cam + BOBBING_TIMER_OFS, BOBBING_TIMER_RELOAD);
        ST8(cam + BOBBING_PHASE_OFS, 0);
    }
    if (LD8(cam + BOBBING_PHASE_OFS) == 1)
        return;

    /* Step the bob by the amount the message picker returns. */
    call_pickBBSMsgForMapGroup_80A5764_result pick = call_pickBBSMsgForMapGroup_80A5764();
    u32 step = pick.r0;
    cam = pick.r5;
    bbs = pick.r6;

    u8 axis = LD8(cam + BOBBING_AXIS_OFS);
    if (axis == 0)
        ST32(cam + BOBBING_X_OFS, LD32(cam + BOBBING_X_OFS) + step);
    else if (axis == 1)
        ST32(cam + BOBBING_Y_OFS, LD32(cam + BOBBING_Y_OFS) + step);
    else if (axis == 2)
        ST32(cam + BOBBING_X_OFS, LD32(cam + BOBBING_X_OFS) - step);
    else
        ST32(cam + BOBBING_Y_OFS, LD32(cam + BOBBING_Y_OFS) - step);

    /* Check whether the camera has reached its position. */
    call_sub_80A5690_result pos = call_sub_80A5690(cam, bbs);
    cam = pos.r5;
    bbs = pos.r6;
    u32 r2 = pos.r2;
    if (pos.r0 != 1) {
        call_sub_8003694_result_reqBBS_updateBobbingCameraAndPlayChime_80A55D4 helper = call_sub_8003694_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(cam + BOBBING_X_OFS);
        cam = helper.r5;
        bbs = helper.r6;
        r2 = helper.r2;
        if (r2 != 0) {
            /* Not settled: queue the move for a later frame. */
            ST8(cam + BOBBING_PENDING_OFS, 1);
            return;
        }
    }

    /* Event flag 0x4EB, or BBS state 2, ends the bob on the chime path. */
    if (!call_TestEventFlagFromImmediate_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(EVENT_FLAG_4EB_GROUP, EVENT_FLAG_4EB_INDEX)
        || LD8(bbs + BBS_STATE_OFS) == 2) {
        ST8(cam + BOBBING_STATE_OFS, 8);
        return;
    }

    /* Apply a queued move: the target offsets become current and the bob restarts. */
    if (LD8(cam + BOBBING_PENDING_OFS) == 0)
        return;
    ST32(cam + BOBBING_X_OFS, LD32(cam + BOBBING_TARGET_X_OFS));
    ST32(cam + BOBBING_Y_OFS, LD32(cam + BOBBING_TARGET_Y_OFS));
    ST8(cam + BOBBING_PENDING_OFS, 0);
    ST8(cam + BOBBING_PHASE_OFS, 1);

    /* Play the chime unless it is still cooling down. */
    if (LD8(bbs + BBS_CHIME_COOLDOWN_OFS) != 0)
        return;
    call_PlaySoundEffect_result_reqBBS_updateBobbingCameraAndPlayChime_80A55D4 snd = call_PlaySoundEffect_reqBBS_updateBobbingCameraAndPlayChime_80A55D4(SFX_BBS_CHIME, r2);
    bbs = snd.r6;
    ST8(bbs + BBS_CHIME_COOLDOWN_OFS, BBS_CHIME_COOLDOWN_FRAMES);
}

/* Thin adapter. The original pops r4-r7 on exit, so the values the callees left in
 * those registers are discarded and the entry values are restored. */
Next reqBBS_updateBobbingCameraAndPlayChime_80A55D4(void) {
    u32 entry_r4 = R4, entry_r7 = R7;
    u32 cam = R5, bbs = R6;
    update_bobbing_camera_and_play_chime(cam, bbs);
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
static inline call_sub_80A5724_result call_sub_80A5724(u32 game_state) {
    HotspotBoundary result = get_hotspot_boundary_for_map_group(G(GameState, game_state));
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

struct sub_80A5690_result {
    u32 r0;   /* 1 = found inside a region, 0 = not found */
    u32 r2;   /* last scaled X threshold (internal, visible to caller) */
};

static struct sub_80A5690_result test_camera_in_map_regions(u32 camera, u32 param_r6, u32 toolkit) {
    /* Determine which region table to use for this map. */
    u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
    u32 regionIndex;
    if (LD8(gameState + oGameState_MapGroup) == 0x85)
        regionIndex = 2;
    else
        regionIndex = LD8(gameState + 5);

    /* Load the region coordinate table and its entry count. */
    u32 regionTable = LD32(A_off_80A5714 + regionIndex * 4);
    u32 entryCount  = LD8(A_dword_80A5720 + regionIndex);
    ST8(camera + 6, entryCount);

    /* Camera position in 16.16 fixed-point. */
    s32 camX = (s32)LD32(camera + 0xC);
    s32 camY = (s32)LD32(camera + 0x10);

    u32 lastThresholdX = 0;

    /* Do-while loop: always executes the body at least once. */
    for (u32 i = 0; ; i++) {
        /* Region center scaled to 16.16, with -8/+8 offset baked in. */
        s32 boxX = ((s32)(s16)LDS16(regionTable + i * 4) - 8) << 16;
        s32 boxY = ((s32)(s16)LDS16(regionTable + i * 4 + 2) + 8) << 16;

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
    struct sub_80A5690_result res = test_camera_in_map_regions(R5, R6, R10);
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
/* register form: typed entry of reqBBS_81409E4 (polls the player's script array for a touch trigger);
 * the callee takes the toolkit in the toolkit register and leaves its other results in registers. */
u32 check_player_script_trigger(u32 toolkit_addr) {
    R10 = toolkit_addr;
    GUEST_CALL(reqBBS_81409E4);
    return R0;
}

/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_checkBbsReqFlag_80A5744(u32 flag_group, u32 flag_index) {
    R0 = flag_group;
    R1 = flag_index;
    GUEST_CALL(SetEventFlagFromImmediate);
}

enum {
    BBS_REQUEST_VALUE_BASE = 0xC0,  /* BBS request values are offset by this amount */
    BBS_REQ_FLAG_GROUP = 4,         /* event flag EVENT_4EA: group */
    BBS_REQ_FLAG_INDEX = 0xEA       /* event flag EVENT_4EA: index */
};

/* checkBbsReqFlag_80A5744: if the saved BBS request byte is nonzero, take the live BBS request
 * value (minus the base) and compare it with the saved byte of the other object. If they differ,
 * set event flag EVENT_4EA. Registers are unchanged on return. */
static void check_bbs_req_flag(OverworldNPCObject *saved_obj, OverworldNPCObject *compare_obj) {
    if (saved_obj->MovementDistance == 0)
        return;
    u32 request_value = check_player_script_trigger(A_eToolkit);
    if (request_value - BBS_REQUEST_VALUE_BASE == compare_obj->MovementDistance)
        return;
    call_SetEventFlagFromImmediate_checkBbsReqFlag_80A5744(BBS_REQ_FLAG_GROUP, BBS_REQ_FLAG_INDEX);
}

/* Thin adapter: the first object in R5, the second in R6. No outputs or flags are set. */
Next checkBbsReqFlag_80A5744(void) {
    check_bbs_req_flag(G(OverworldNPCObject, R5), G(OverworldNPCObject, R6));
    RETURN_TO_CALLER();
}

/* ── pickBBSMsgForMapGroup_80A5764 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 index, table_base; } call_reqBBS_81409D0_result_pickBBSMsgForMapGroup_80A5764;
/* register form: generated wrapper: reqBBS_81409D0 has no typed C interface yet */
static inline call_reqBBS_81409D0_result_pickBBSMsgForMapGroup_80A5764 call_reqBBS_81409D0_pickBBSMsgForMapGroup_80A5764(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_81409D0);
    return (call_reqBBS_81409D0_result_pickBBSMsgForMapGroup_80A5764){ R0, R7 };
}

/* The BBS word table depends on the current map group: group 0x85 reads from
 * byte_80A579C, every other group reads from byte_80A578C. */
static u32 bbs_table_for_current_map_group(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;

    if (map_group == MAP_GROUP_OVERWORLD)
        return A_byte_80A579C;
    return A_byte_80A578C;
}

/* The message id is the word at table_base + index * 4. */
static u32 bbs_msg_from_table(u32 table_base, u32 index) {
    return LD32(table_base + index * 4);
}

/* register form: reqBBS_81409D0 takes its table base from the guest table-base
 * register and may leave that register as it was on entry. The generated wrapper
 * has no argument for that register, so the table must be loaded into it before
 * the call and the caller's value restored after it, as the original's pop does.
 * No C form exists yet, so this function keeps its register use. The toolkit
 * parameter is always A_eToolkit; the table lookup reads it directly. */
static u32 pick_bbs_msg_for_map_group(u32 toolkit, u32 caller_table_base) {
    u32 table;
    call_reqBBS_81409D0_result_pickBBSMsgForMapGroup_80A5764 req;

    (void)toolkit;
    table = bbs_table_for_current_map_group();
    R7 = table;
    req = call_reqBBS_81409D0_pickBBSMsgForMapGroup_80A5764(4);
    R7 = caller_table_base;
    return bbs_msg_from_table(req.table_base, req.index);
}

/* Only the message id is a result; the other registers keep their entry values. */
Next pickBBSMsgForMapGroup_80A5764(void) {
    R0 = pick_bbs_msg_for_map_group(R10, R7);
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
static inline void call_sprite_setAnimation_battleObject_initPlayerBeastOutShrine_80A57D0(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static inline void call_sprite_noShadow_battleObject_initPlayerBeastOutShrine_80A57D0(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_battleObject_initPlayerBeastOutShrine_80A57D0;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_battleObject_initPlayerBeastOutShrine_80A57D0 call_applyLayerEffectToOWObject_8035694_battleObject_initPlayerBeastOutShrine_80A57D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_battleObject_initPlayerBeastOutShrine_80A57D0){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_battleObject_initPlayerBeastOutShrine_80A57D0;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_initPlayerBeastOutShrine_80A57D0 call_sprite_setPriority_8002E14_battleObject_initPlayerBeastOutShrine_80A57D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_initPlayerBeastOutShrine_80A57D0){ R1, R2 };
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

typedef struct {
    u32 r2, r4, r5, r6, r10, r11;
} BeastOutInitResult;

static BeastOutInitResult initPlayerBeastOutShrine(u32 obj) {
    u32 ctx4, ctx6, ctx7;

    ST8(obj, 1);                                    /* mark the object active */

    call_sprite_load_result_battleObject_initPlayerBeastOutShrine_80A57D0 loaded = call_sprite_load_battleObject_initPlayerBeastOutShrine_80A57D0(0x80, 0x18, 0x3C, obj);
    ctx4 = loaded.r4;
    obj = loaded.r5;

    call_sprite_setAnimation_battleObject_initPlayerBeastOutShrine_80A57D0(0, obj);

    call_sprite_loadAnimationData_result_battleObject_initPlayerBeastOutShrine_80A57D0 anim = call_sprite_loadAnimationData_battleObject_initPlayerBeastOutShrine_80A57D0(obj);
    ctx4 = anim.r4;
    obj = anim.r5;

    call_sprite_noShadow_battleObject_initPlayerBeastOutShrine_80A57D0(obj);

    /* applies to the object's sub-part at offset 0xC */
    call_applyLayerEffectToOWObject_8035694_result_battleObject_initPlayerBeastOutShrine_80A57D0 layer =
        call_applyLayerEffectToOWObject_8035694_battleObject_initPlayerBeastOutShrine_80A57D0(obj + 0xC);
    ctx4 = layer.r4;
    obj = layer.r5;
    ctx6 = layer.r6;
    ctx7 = layer.r7;

    call_sprite_setPriority_8002E14_battleObject_initPlayerBeastOutShrine_80A57D0(layer.r0, obj);
    call_sprite_setPalette_battleObject_initPlayerBeastOutShrine_80A57D0(0, obj);

    call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_result_battleObject_initPlayerBeastOutShrine_80A57D0 dir =
        call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_battleObject_initPlayerBeastOutShrine_80A57D0(ctx4, obj, ctx6);
    ctx4 = dir.r4;
    obj = dir.r5;

    ST32(obj + 0x30, 0);
    ST8(obj + 6, 0);
    ST8(obj + 9, 0);

    /* event flag 0x5F2: high byte in r0, low byte in r1 */
    bool flagTest =
        call_TestEventFlagFromImmediate_battleObject_initPlayerBeastOutShrine_80A57D0(0x5, 0xF2);
    if (!flagTest) {                              /* flag set: Z is clear */
        call_sub_80A5A1C_result beastOut = call_sub_80A5A1C(obj);
        ctx4 = beastOut.r4;
        obj = beastOut.r5;
        ctx6 = beastOut.r6;
        ctx7 = beastOut.r7;
    }

    ST8(obj + 8, 4);

    call_battleObject_updateBeastOutPwrAtk_80A5828_result pwr =
        call_battleObject_updateBeastOutPwrAtk_80A5828(ctx4, obj, ctx6, ctx7);

    BeastOutInitResult out = { pwr.r2, ctx4, obj, ctx6, pwr.r10, pwr.r11 };
    return out;
}

Next battleObject_initPlayerBeastOutShrine_80A57D0(void) {
    BeastOutInitResult res = initPlayerBeastOutShrine(R5);
    R2 = res.r2; R4 = res.r4; R5 = res.r5; R6 = res.r6; R10 = res.r10; R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateBeastOutPwrAtk_80A5828 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r8, r9, r10, r11, r12; } call_sub_80A58E0_result;
/* register form: generated wrapper: owPlayer_setupPrologue_80A58E0 has no typed C interface yet */
static inline call_sub_80A58E0_result call_sub_80A58E0(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(owPlayer_setupPrologue_80A58E0);
    return (call_sub_80A58E0_result){ R0, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_80A58AC_result;
/* register form: generated wrapper: battleObject_panCameraToBeastOutTarget_80A58AC has no typed C interface yet */
static inline call_sub_80A58AC_result call_sub_80A58AC(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_panCameraToBeastOutTarget_80A58AC);
    return (call_sub_80A58AC_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5; } call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_result;
/* register form: generated wrapper: battle_setPlayerDirectionAndAnimFromAIState_80A5890 has no typed C interface yet */
static inline call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_result call_battle_setPlayerDirectionAndAnimFromAIState_80A5890(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_setPlayerDirectionAndAnimFromAIState_80A5890);
    return (call_battle_setPlayerDirectionAndAnimFromAIState_80A5890_result){ R4, R5 };
}

void copy_actor_index_to_battle_flags(BattleObject *actor_addr);
/* generated wrapper: battle_copyActorIndexToBattleFlags_80A5A5C calls its typed function copy_actor_index_to_battle_flags directly (C values, no guest registers) */
static inline void call_battle_copyActorIndexToBattleFlags_80A5A5C(BattleObject *actor_addr) {
    copy_actor_index_to_battle_flags(actor_addr);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_battleObject_updateBeastOutPwrAtk_80A5828;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_updateBeastOutPwrAtk_80A5828 call_sprite_update_battleObject_updateBeastOutPwrAtk_80A5828(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_updateBeastOutPwrAtk_80A5828){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Update the BeastOutPwrAtk battle-object state machine each frame.
 * obj   (r5): object pointer — byte 0 is state, byte 9 is the start-up phase counter.
 * owner (r6): owner/parent pointer — byte 7 is the dispatch selector.
 * r4, r7: passed through to child routines; r10 is the battle index. */
static void updateBeastOutPwrAtk(u32 r4, u32 obj, u32 owner, u32 r7) {
    (void)r7;
    u8 dispatch = LD8(owner + 7);
    u32 cur = obj;

    if (dispatch == 0) {
        /* Idle: refresh player direction / animation. */
        cur = call_battle_setPlayerDirectionAndAnimFromAIState_80A5890(r4, cur, owner).r5;
    } else if (dispatch == 3) {
        /* Finishing: put the object into state 1, clear the dispatch byte. */
        ST8(cur, 1);
        ST8(owner + 7, 0);
    } else if (dispatch == 1) {
        /* Start-up: on the first frame copy three words from owner into the object. */
        if (LD8(cur + 9) == 0) {
            ST32(cur + 0xC, LD32(owner + 0x88));
            ST32(cur + 0x10, LD32(owner + 0x8C));
            ST32(cur + 0x14, LD32(owner + 0x90));
            ST8(cur, 3);            /* state → 3 (playing) */
            ST8(cur + 9, 1);        /* mark phase as done */
        }
        /* Advance the playback step. */
        call_sub_80A58E0_result step = call_sub_80A58E0(r4, cur, owner, r7);
        if (step.r0 == 0) {
            /* Playback finished: reset dispatch & phase, fall into idle path. */
            ST8(step.r6 + 7, 0);
            ST8(step.r5 + 9, 0);
            cur = call_battle_setPlayerDirectionAndAnimFromAIState_80A5890(
                      r4, step.r5, step.r6).r5;
        } else {
            cur = step.r5;
        }
    } else {
        /* Other dispatch values: generic play routine. */
        cur = call_sub_80A58AC(r4, cur, owner, r7).r5;
    }

    /* Tail common to every path: refresh linked data, then update the sprite. */
    call_battle_copyActorIndexToBattleFlags_80A5A5C(G(BattleObject, cur));
    call_sprite_update_battleObject_updateBeastOutPwrAtk_80A5828(cur);
}

Next battleObject_updateBeastOutPwrAtk_80A5828(void) {
    updateBeastOutPwrAtk(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ow_releaseMapObjectOnCustomOp_80A5888 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_releaseMapObjectOnCustomOp_80A5888;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_releaseMapObjectOnCustomOp_80A5888 call_FreeOverworldMapObject_ow_releaseMapObjectOnCustomOp_80A5888(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_releaseMapObjectOnCustomOp_80A5888){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Release a map object through the custom op path: FreeOverworldMapObject does the
 * work, and its results (r0-r3, r5, flags) stay in the guest registers. */
static void release_map_object_on_custom_op(u32 map_object) {
    call_FreeOverworldMapObject_ow_releaseMapObjectOnCustomOp_80A5888(map_object);
}

/* ow_releaseMapObjectOnCustomOp_80A5888(r5 = map object) */
Next ow_releaseMapObjectOnCustomOp_80A5888(void) {
    release_map_object_on_custom_op(R5);
    RETURN_TO_CALLER();
}

/* ── battle_setPlayerDirectionAndAnimFromAIState_80A5890 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_owPlayer_setDirectionAnimFromOffset_80A5974_result;
/* register form: generated wrapper: owPlayer_setDirectionAnimFromOffset_80A5974 has no typed C interface yet */
static inline call_owPlayer_setDirectionAnimFromOffset_80A5974_result call_owPlayer_setDirectionAnimFromOffset_80A5974(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(owPlayer_setDirectionAnimFromOffset_80A5974);
    return (call_owPlayer_setDirectionAnimFromOffset_80A5974_result){ R4, R5 };
}

/* battle_setPlayerDirectionAndAnimFromAIState_80A5890
 * Copies three words of AI state (ai_state+0x7C..0x84) into the player object
 * (player_obj+0xC..0x14), then calls owPlayer_setDirectionAnimFromOffset with
 * anim_arg and player_obj. Returns that call's r4/r5 results. */
static call_owPlayer_setDirectionAnimFromOffset_80A5974_result
set_player_direction_and_anim_from_ai_state(u32 anim_arg, OverworldMapObject *player_obj, u32 ai_state) {
    /* Read all three words before writing, as the original does. */
    u32 word0 = LD32(ai_state + 0x7C);
    u32 word1 = LD32(ai_state + 0x80);
    u32 word2 = LD32(ai_state + 0x84);

    player_obj->X = word0;
    player_obj->Y = word1;
    player_obj->Z = word2;

    /* Pass anim_arg and player_obj through to the direction/animation setter. */
    return call_owPlayer_setDirectionAnimFromOffset_80A5974(anim_arg, (u32)(uintptr_t)player_obj);
}

/* battle_setPlayerDirectionAndAnimFromAIState_80A5890: r4 r5 r6 r10 lr -> r4 r5 */
Next battle_setPlayerDirectionAndAnimFromAIState_80A5890(void) {
    call_owPlayer_setDirectionAnimFromOffset_80A5974_result res =
        set_player_direction_and_anim_from_ai_state(R4, G(OverworldMapObject, R5), R6);
    R4 = res.r4;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_panCameraToBeastOutTarget_80A58AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r10, r11; } call_camera_stepTowardsTarget_result;
/* register form: generated wrapper: camera_stepTowardsTarget has no typed C interface yet */
static inline call_camera_stepTowardsTarget_result call_camera_stepTowardsTarget(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(camera_stepTowardsTarget);
    return (call_camera_stepTowardsTarget_result){ R0, R5, R6, R10, R11 };
}

OffsetTriple copy_position_offset(u32 player, OverworldMapObject *dest);
typedef struct { u32 a; u32 b; u32 c; } call_owPlayer_copyPositionOffset_result;
/* generated wrapper: owPlayer_copyPositionOffset calls its typed function copy_position_offset directly (C values, no guest registers) */
static inline call_owPlayer_copyPositionOffset_result call_owPlayer_copyPositionOffset(u32 dest, u32 player) {
    OffsetTriple result = copy_position_offset(player, G(OverworldMapObject, dest));
    return (call_owPlayer_copyPositionOffset_result){ result.a, result.b, result.c };
}

/* Copy the beast-out target position from the battle object into the pan
 * state, step the camera toward it, and once the camera reports arrival (1),
 * stop the object's pan flag and copy the player's position offset back into
 * the pan state. r4 and r7 are passed through to camera_stepTowardsTarget. */
static void pan_camera_to_beast_out_target(u32 r4, u32 pan_state, u32 beast_obj, u32 r7) {
    /* Target position: three words at beast_obj + 0x88 / 0x8C / 0x90 */
    u32 target_x = LD32(beast_obj + 0x88);
    u32 target_y = LD32(beast_obj + 0x8C);
    u32 target_z = LD32(beast_obj + 0x90);
    ST32(pan_state + 0x24, target_x);
    ST32(pan_state + 0x28, target_y);
    ST32(pan_state + 0x2C, target_z);

    /* Step the camera by 1.0 (16.16 fixed point) toward the target */
    call_camera_stepTowardsTarget_result cam =
        call_camera_stepTowardsTarget(0x10000, r4, pan_state, beast_obj, r7);
    if (cam.r0 == 1)
        return;  /* camera still moving: keep panning */

    /* Arrived: clear the object's flag byte and latch the position offset */
    ST8(cam.r6 + 7, 0);
    call_owPlayer_copyPositionOffset_result off =
        call_owPlayer_copyPositionOffset(cam.r5, cam.r6);
    ST32(cam.r5 + 0xC, off.a);
    ST32(cam.r5 + 0x10, off.b);
    ST32(cam.r5 + 0x14, off.c);
}

/* battleObject_panCameraToBeastOutTarget_80A58AC: r4 r5 r6 r7 -> r5 r10 r11 */
Next battleObject_panCameraToBeastOutTarget_80A58AC(void) {
    pan_camera_to_beast_out_target(R4, R5, R6, R7);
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
static u32 run_setup_and_enter(u32 r4, u32 r5, u32 r6, u32 r7, u32 return_addr) {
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
        if ((s32)((u32)target - (u32)pos) < step)
            return false;
        *newPos = (s32)((u32)pos + (u32)step);
    } else {
        if ((s32)((u32)pos - (u32)target) < step)
            return false;
        *newPos = (s32)((u32)pos - (u32)step);
    }
    return true;
}

/* Shared body of camera_stepTowardsTarget and its loc_80A58FA entry.
 * obj: camera object; step: distance to move per call; movedIn: moved flag so far (r4).
 * Returns the moved flag. */
static u32 camera_stepShared(u32 obj, u32 step, u32 movedIn) {
    u32 moved = movedIn;
    s32 newPos;

    /* X axis: position at +0xC, target at +0x24. Moving also sets the moved byte at +6. */
    if (camera_axisStep((s32)LD32(obj + 0xC), (s32)LD32(obj + 0x24), (s32)step, &newPos)) {
        ST32(obj + 0xC, (u32)newPos);
        ST8(obj + 6, 1);
        moved = 1;
    }

    /* Y axis: position at +0x10, target at +0x28. */
    if (camera_axisStep((s32)LD32(obj + 0x10), (s32)LD32(obj + 0x28), (s32)step, &newPos)) {
        ST32(obj + 0x10, (u32)newPos);
        /* Refresh the derived value at +0x14 and +0x20 from the Z coordinate modifiers. */
        call_checkZCoordModifiers_8031612_result_camera_stepTowardsTarget z = call_checkZCoordModifiers_8031612_camera_stepTowardsTarget(obj + 0xC);
        ST32(obj + 0x14, z.r0 << 16);
        ST32(obj + 0x20, z.r0 << 16);
        /* The original sets r4 = 1 before this path and returns r4, so the moved flag is 1
         * here. Use the constant rather than the callee's r4, which is not the moved flag. */
        moved = 1;
    }
    return moved;
}

/* camera_stepTowardsTarget(r0 = step) -> r0 = moved flag. Uses the camera object in r5. */
Next camera_stepTowardsTarget(void) {
    R0 = camera_stepShared(R5, R0, 0);
    RETURN_TO_CALLER();
}

/* Entry at loc_80A58FA: the step is already in r2 and the moved flag in r4. */
Next loc_80A58FA(void) {
    R0 = camera_stepShared(R5, R2, R4);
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
OffsetTriple copy_position_offset(u32 player, OverworldMapObject *dest) {
    OffsetTriple v;
    v.a = LD32(player + OWPLAYER_OFFSET_VEC_A);
    v.b = LD32(player + OWPLAYER_OFFSET_VEC_B);
    v.c = LD32(player + OWPLAYER_OFFSET_VEC_C);
    dest->Timer = v.a;
    dest->ExtraWord28 = v.b;
    dest->ExtraWord2c = v.c;
    return v;
}

Next owPlayer_copyPositionOffset(void) {
    OffsetTriple v = copy_position_offset(R6, G(OverworldMapObject, R5));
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
static void direction_anim_from_octant(u32 obj, u32 octant) {
    u32 anim = LD8(A_byte_80A59B0 + octant);
    if (anim == LD32(obj + 0x30))
        return;
    call_sprite_setAnimation_owPlayer_setDirectionAnimFromOffset_80A5974(anim, obj);
    call_sprite_loadAnimationData_owPlayer_setDirectionAnimFromOffset_80A5974(obj);
    call_sprite_noShadow_owPlayer_setDirectionAnimFromOffset_80A5974(obj);
    ST32(obj + 0x30, anim);
}

/* Shared body (entry 0x080A597A): octant of the offset from the object; octant 0 is a no-op. */
static void direction_anim_from_offset(u32 obj, u32 x, u32 y) {
    u32 dx = x - LD32(obj + 0xC);
    u32 dy = y - LD32(obj + 0x10);
    u32 octant = call_battle_calcAngleOctant_800118A_owPlayer_setDirectionAnimFromOffset_80A5974(dx, dy);
    if (octant == 0)
        return;
    direction_anim_from_octant(obj, octant);
}

/* Head of owPlayer_setDirectionAnimFromOffset_80A5974: fetch the player's coordinates first. */
static void set_direction_anim_from_player_offset(u32 obj) {
    call_ReadOWPlayerObjectCoords_result_owPlayer_setDirectionAnimFromOffset_80A5974 coords = call_ReadOWPlayerObjectCoords_owPlayer_setDirectionAnimFromOffset_80A5974();
    direction_anim_from_offset(obj, coords.r0, coords.r1);
}

/* owPlayer_setDirectionAnimFromOffset_80A5974 (r5 = object).
 * The callees may change r4, and the original restores it from its own push/pop. */
Next owPlayer_setDirectionAnimFromOffset_80A5974(void) {
    u32 saved_r4 = R4;
    set_direction_anim_from_player_offset(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* Entry 0x080A597A (r0 = x, r1 = y, r5 = object). No push of its own; pops the frame
 * the jumper pushed. */
Next loc_80A597A(void) {
    direction_anim_from_offset(R5, R0, R1);
    RETURN_POP_FRAME(1u << 4);
}

/* Entry 0x080A598C (r0 = octant, r5 = object). The original pushes {r4,lr} itself at this
 * label and pops it at the end, so r4 is restored and the return goes to the entry lr. */
Next loc_80A598C(void) {
    u32 saved_r4 = R4;
    direction_anim_from_octant(R5, R0);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_selectDirectionTableValue_80A59B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_calcAngle_800117C_result_sub_80A59B8;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result_sub_80A59B8 call_calcAngle_800117C_sub_80A59B8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result_sub_80A59B8){ R0 };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_80A59B8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Picks one of two word tables by angle and writes the alternate entry to
 * obj+0x34 when the alternate case applies. Returns the table value.
 *   - Angle 0x20 or 0xA0 selects the second entry of each table.
 *   - Joypad low nibble == 2, or event flag 0x1716 set, selects the alternate table
 *     and stores its value at obj+0x34. */
static u32 pick_direction_value(OverworldMapObject *obj, Toolkit *toolkit) {
    u32 dx = obj->Timer - (u32)(u32)obj->X;
    u32 dy = obj->ExtraWord28 - (u32)(u32)obj->Y;
    u32 angle = call_calcAngle_800117C_sub_80A59B8(dx, dy).r0;

    u32 index = (angle == 0x20 || angle == 0xA0) ? 1 : 0;
    u32 offset = index << 2;

    Joypad *joypad_ptr = toolkit->JoypadPtr;
    u32 keys = joypad_ptr->Held & 0xF;

    bool use_alternate = (keys == 2);
    if (!use_alternate) {
        /* movflag EVENT_1716 loads r0 = 0x17, r1 = 0x16.
         * TestEventFlagFromImmediate: Z clear when the flag is set. */
        use_alternate = !call_TestEventFlagFromImmediate_sub_80A59B8(0x17, 0x16);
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
    R0 = pick_direction_value(G(OverworldMapObject, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battleObject_restoreSavedPosAndFacePlayer_80A5A1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_ReadOWPlayerObjectCoords_result_sub_80A5A1C;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_80A5A1C call_ReadOWPlayerObjectCoords_sub_80A5A1C(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_80A5A1C){ R0, R1 };
}

u32 angle_octant(u32 dx, u32 dy);
/* generated wrapper: battle_calcAngleOctant_800118A calls its typed function angle_octant directly (C values, no guest registers) */
static inline u32 call_battle_calcAngleOctant_800118A_sub_80A5A1C(u32 dx, u32 dy) {
    return angle_octant(dx, dy);
}

/* Saved position in the buffer at byte_2000EC0 (x, y, z words from +0xC8). */
#define SAVED_POS_X (A_dword_2000F88 - A_byte_2000EC0)
#define SAVED_POS_Y (SAVED_POS_X + 4)
#define SAVED_POS_Z (SAVED_POS_X + 8)

/* register form: loc_80A598C has no wrapper. It is given the octant in r0 (with r3 and r4
 * as the original leaves them at the call), works on the object in r5, and may change r4,
 * which this function must preserve. */
static void apply_facing_octant(u32 octant, u32 saved_y, u32 pos_offset) {
    u32 preserved_r4 = R4;
    R0 = octant;
    R3 = saved_y;
    R4 = pos_offset;
    GUEST_CALL(loc_80A598C);
    R4 = preserved_r4;
}

/* Put the object back at the saved position and turn it according to the direction
 * from that position to the overworld player. */
static void restore_object_facing_player(OverworldMapObject *object) {
    u32 buffer = A_byte_2000EC0;
    u32 x = LD32(buffer + SAVED_POS_X);
    u32 y = LD32(buffer + SAVED_POS_Y);
    u32 z = LD32(buffer + SAVED_POS_Z);

    /* both copies of the object's coordinates */
    object->X = x;
    object->Timer = x;
    object->Y = y;
    object->ExtraWord28 = y;
    object->Z = z;
    object->ExtraWord2c = z;

    call_ReadOWPlayerObjectCoords_result_sub_80A5A1C player = call_ReadOWPlayerObjectCoords_sub_80A5A1C();
    u32 origin_x = LD32(buffer + SAVED_POS_X);
    u32 origin_y = LD32(buffer + SAVED_POS_Y);
    u32 octant = call_battle_calcAngleOctant_800118A_sub_80A5A1C(player.r0 - origin_x,
                                                     player.r1 - origin_y);
    apply_facing_octant(octant, origin_y, SAVED_POS_Y);

    object->Flags = 3;
    object->CurAction = LD8(buffer);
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
typedef struct { u32 r0, r2; } call_battle_beastOutGetMapEntry_result;
/* register form: generated wrapper: battle_beastOutGetMapEntry has no typed C interface yet */
static inline call_battle_beastOutGetMapEntry_result call_battle_beastOutGetMapEntry(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_beastOutGetMapEntry);
    return (call_battle_beastOutGetMapEntry_result){ R0, R2 };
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
static inline void call_sprite_setAnimation_battle_beastOutInit_80A5AF8(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static inline void call_sprite_noShadow_battle_beastOutInit_80A5AF8(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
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

typedef struct { u32 r5, r6; } call_battle_loadBeastOutFormParams_result;
/* register form: generated wrapper: battle_loadBeastOutFormParams has no typed C interface yet */
static inline call_battle_loadBeastOutFormParams_result call_battle_loadBeastOutFormParams(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_loadBeastOutFormParams);
    return (call_battle_loadBeastOutFormParams_result){ R5, R6 };
}

typedef struct { u32 r2, r10, r11; } call_battle_beastOutTick_80A5B70_result;
/* register form: generated wrapper: battle_beastOutTick_80A5B70 has no typed C interface yet */
static inline call_battle_beastOutTick_80A5B70_result call_battle_beastOutTick_80A5B70(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_beastOutTick_80A5B70);
    return (call_battle_beastOutTick_80A5B70_result){ R2, R10, R11 };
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
static BeastOutInitRegs beastOutInit(u32 savedR4, u32 beastOut, u32 arg6) {
    BeastOutInitRegs regs = { savedR4, beastOut, arg6 };
    u32 mapEntry;
    u32 obj = beastOut;   /* object pointer, follows the r5 the callees leave */
    u32 param = arg6;     /* form parameter, follows the r6 the callees leave */
    u32 formId;

    ST8(obj, 3);          /* beast-out phase = 3 */

    mapEntry = call_battle_beastOutGetMapEntry(obj).r0;
    if (mapEntry == 0)
        return regs;      /* no map entry for this beast-out: nothing else to set up */

    /* Copy the three 16-bit header words into the upper halves of the object's words. */
    ST32(obj + 0x0C, LD16(mapEntry) << 16);
    ST32(obj + 0x10, LD16(mapEntry + 2) << 16);
    ST32(obj + 0x14, LD16(mapEntry + 4) << 16);

    {
        call_sprite_load_result_battle_beastOutInit_80A5AF8 loaded = call_sprite_load_battle_beastOutInit_80A5AF8(0x80, 0x18, 0x3C, obj);
        obj = loaded.r5;
    }

    /* Form id from the map entry drives the animation and the stored field. */
    formId = LD16(mapEntry + 6);
    ST8(obj + 5, formId);
    ST32(obj + 0x34, formId);
    call_sprite_setAnimation_battle_beastOutInit_80A5AF8(formId, obj);

    {
        call_sprite_loadAnimationData_result_battle_beastOutInit_80A5AF8 anim = call_sprite_loadAnimationData_battle_beastOutInit_80A5AF8(obj);
        obj = anim.r5;
    }
    call_sprite_noShadow_battle_beastOutInit_80A5AF8(obj);

    {
        call_applyLayerEffectToOWObject_8035694_result_battle_beastOutInit_80A5AF8 layer =
            call_applyLayerEffectToOWObject_8035694_battle_beastOutInit_80A5AF8(obj + 0x0C);
        obj = layer.r5;
        param = layer.r6;
        call_sprite_setPriority_8002E14_battle_beastOutInit_80A5AF8(layer.r0, obj);
    }

    /* Map entry byte 7 becomes the object's byte 6; the object is then marked active. */
    ST8(obj + 6, LD8(mapEntry + 7));
    ST8(obj + 7, 1);
    ST32(obj + 0x24, 0);

    call_battle_beastOutCheckUnlockFlag(G(OverworldMapObject, obj));

    /* Load the form parameters only if event flag 0x5F2 (EVENT_5F2) is set.
     * The flag test returns Z set when the flag is clear. */
    {
        bool flagTest =
            call_TestEventFlagFromImmediate_battle_beastOutInit_80A5AF8(5, 0xF2);
        if (!flagTest) {
            call_battle_loadBeastOutFormParams_result form =
                call_battle_loadBeastOutFormParams(obj, param);
            obj = form.r5;
            param = form.r6;
        }
    }

    ST8(obj + 8, 4);      /* beast-out phase = 4 */
    call_battle_beastOutTick_80A5B70(obj, param);
    return regs;
}

/* battle_beastOutInit_80A5AF8: r5 = object, r6 = form parameter; r4, r5, r6 restored.
 * The callees overwrite lr, so the caller's return address is saved on entry and
 * put back before returning. */
Next battle_beastOutInit_80A5AF8(void) {
    u32 returnAddr = LR;
    BeastOutInitRegs regs = beastOutInit(R4, R5, R6);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTick_80A5B70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7, r10, r11; } call_battle_ai_checkBeastOutTrigger_80A5C74_result;
u32 battle_ai_checkBeastOutTrigger(u32 obj);
/* register form: generated wrapper: battle_ai_checkBeastOutTrigger_80A5C74 runs its typed function battle_ai_checkBeastOutTrigger directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_ai_checkBeastOutTrigger_80A5C74_result call_battle_ai_checkBeastOutTrigger_80A5C74(u32 r5) {
    R5 = r5;
    R0 = battle_ai_checkBeastOutTrigger(R5);
    return (call_battle_ai_checkBeastOutTrigger_80A5C74_result){ R0, R5, R6, R7, R10, R11 };
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_battle_beastOutTick_80A5B70(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

typedef struct { u32 r0, r5, r6; } call_battle_aiBeastSPageStep_80A5C9C_result;
/* register form: generated wrapper: battle_aiBeastSPageStep_80A5C9C has no typed C interface yet */
static inline call_battle_aiBeastSPageStep_80A5C9C_result call_battle_aiBeastSPageStep_80A5C9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_aiBeastSPageStep_80A5C9C);
    return (call_battle_aiBeastSPageStep_80A5C9C_result){ R0, R5, R6 };
}

typedef struct { u32 r5; } call_sprite_syncAnimation_result;
/* register form: generated wrapper: sprite_syncAnimation has no typed C interface yet */
static inline call_sprite_syncAnimation_result call_sprite_syncAnimation(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_syncAnimation);
    return (call_sprite_syncAnimation_result){ R5 };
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
static inline call_sprite_initFromObject_result call_sprite_initFromObject(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_initFromObject);
    return (call_sprite_initFromObject_result){ R0, R5, R6, R10, R11 };
}

typedef struct { u32 r5, r6, r10; } call_sub_80A5EC8_result;
/* register form: generated wrapper: sub_80A5EC8 has no typed C interface yet */
static inline call_sub_80A5EC8_result call_sub_80A5EC8(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80A5EC8);
    return (call_sub_80A5EC8_result){ R5, R6, R10 };
}

void load_ai_data_entry(OverworldMapObject *battleObject, u32 aiData);
/* generated wrapper: battleObject_loadAIDataEntry_80A6014 calls its typed function load_ai_data_entry directly (C values, no guest registers) */
static inline u32 call_battleObject_loadAIDataEntry_80A6014(OverworldMapObject *battleObject, u32 aiData) {
    load_ai_data_entry(battleObject, aiData);
    return (u32)(uintptr_t)battleObject;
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

typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
} beast_out_regs;

/* One tick of the beast-out sequence. The original pushes and pops r4-r6, so
 * they come back as they went in; the callees' updated object and AI pointers
 * are used only inside this function. */
static beast_out_regs beast_out_tick(u32 entry_r4, u32 entry_r5, u32 entry_r6) {
    u32 beast = entry_r5;          /* battle object (r5) */
    u32 ai = entry_r6;             /* beast-out AI record (r6) */
    u32 mode = LD8(ai + 5);        /* sequence stage (r4) */
    u32 timer;

    if (mode == 3) {
        /* Stage 3 is handled by sub_80A5EC8 alone. */
        call_sub_80A5EC8_result stage = call_sub_80A5EC8(beast, ai);
        beast = stage.r5;
        ai = stage.r6;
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
                call_sprite_initFromObject(mode, beast, ai);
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
                call_battle_ai_checkBeastOutTrigger_80A5C74(beast);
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
            beast = page.r5;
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
                beast = call_sprite_syncAnimation(beast).r5;
                ST32(beast + 0x24, 0);
                ST8(beast + 9, 0);
                call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, EVENT_FLAG_BEAST_OUT_ACTIVE);   /* EVENT_PET_DISABLED */
                call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, EVENT_FLAG_BEAST_OUT_END);   /* EVENT_L_MESSAGE_ACTIVE */
            }
        }
    }

    beast = call_battleObject_loadAIDataEntry_80A6014(G(OverworldMapObject, beast), ai);
    call_sprite_update_battle_beastOutTick_80A5B70(beast);

    return (beast_out_regs){ entry_r4, entry_r5, entry_r6 };
}

Next battle_beastOutTick_80A5B70(void) {
    beast_out_regs out = beast_out_tick(R4, R5, R6);
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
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
u32 battle_ai_checkBeastOutTrigger(u32 obj) {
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
    R0 = battle_ai_checkBeastOutTrigger(R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiBeastSPageStep_80A5C9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_updateAnimFacingPlayer_result;
/* register form: generated wrapper: sprite_updateAnimFacingPlayer has no typed C interface yet */
static inline call_sprite_updateAnimFacingPlayer_result call_sprite_updateAnimFacingPlayer(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sprite_updateAnimFacingPlayer);
    return (call_sprite_updateAnimFacingPlayer_result){ R4, R5 };
}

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

typedef struct { u32 r4, r5; } call_reqBBS_RunTextScriptWhoAmI_result;
/* register form: generated wrapper: reqBBS_RunTextScriptWhoAmI has no typed C interface yet */
static inline call_reqBBS_RunTextScriptWhoAmI_result call_reqBBS_RunTextScriptWhoAmI(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(reqBBS_RunTextScriptWhoAmI);
    return (call_reqBBS_RunTextScriptWhoAmI_result){ R4, R5 };
}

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

typedef struct {
    u32 r0;
    u32 r5;
} BeastSPageStepResult;

#define BEAST_PAGE_STEP_OFFSET 0xA   /* step counter in the AI object */
#define BEAST_PAGE_TEXT_ARG    6     /* text script argument byte in the AI object */
#define CHATBOX_FLAG_ACTIVE    0x80
#define STEP_RUNNING           2     /* returned while the dialogue is still going */

/* One step of the Beast's "S page" dialogue.
 * Step 0: face the player, lock the player and start the text script.
 * Later steps: wait for the chatbox to finish, then unlock the player and
 * return 1 if the chatbox state is 0, else 0. While waiting, returns 2. */
static BeastSPageStepResult beast_s_page_step(OverworldMapObject *obj) {
    BeastSPageStepResult res;
    u32 step = obj->CurPhase;

    if (step == 0) {
        u32 r4, r5;

        call_sprite_updateAnimFacingPlayer_result face = call_sprite_updateAnimFacingPlayer(step, (u32)(uintptr_t)obj);
        r5 = face.r5;
        call_owPlayer_lockPlayerForNonNPCDialogue_809E0B0();
        call_sub_80A5E44(G(OverworldMapObject, r5));
        call_reqBBS_RunTextScriptWhoAmI_result script =
            call_reqBBS_RunTextScriptWhoAmI(0, LD8(r5 + BEAST_PAGE_TEXT_ARG));
        r4 = script.r4;
        r5 = script.r5;
        ST8(r5 + BEAST_PAGE_STEP_OFFSET, r4 + 1);

        res.r0 = STEP_RUNNING;
        res.r5 = r5;
        return res;
    }

    res.r5 = (u32)(uintptr_t)obj;
    if (!call_chatbox_mask_eFlags2009F38_battle_aiBeastSPageStep_80A5C9C(CHATBOX_FLAG_ACTIVE)) {
        /* chatbox flag still set: keep waiting */
        res.r0 = STEP_RUNNING;
        return res;
    }

    {
        u32 state = call_chatbox_GetState_8045F4C();
        u32 done = (state == 0) ? 1 : 0;
        obj->CurPhase = 0;
        call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122();
        res.r0 = done;
    }
    return res;
}

/* battle_aiBeastSPageStep_80A5C9C(r5 = AI object) -> r0 result, r5
 * r4 is preserved (the original pushes/pops it), so restore it after the callees. */
Next battle_aiBeastSPageStep_80A5C9C(void) {
    u32 saved_r4 = R4;
    BeastSPageStepResult res = beast_s_page_step(G(OverworldMapObject, R5));
    R0 = res.r0;
    R5 = res.r5;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sprite_updateAnimFacingPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 target_x, target_y; } call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer call_ReadOWPlayerObjectCoords_sprite_updateAnimFacingPlayer(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer){ R0, R1 };
}

/* register form: generated wrapper: sprite_updateAnimByAngleToTarget has no typed C interface yet */
static inline void call_sprite_updateAnimByAngleToTarget(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sprite_updateAnimByAngleToTarget);
}

/* Turn the sprite toward the player: fetch the player's object coordinates
 * and aim this sprite's animation by the angle to that target.
 * The two aim arguments are passed straight through to the aiming routine. */
static void update_anim_facing_player(u32 aim_arg_a, u32 aim_arg_b) {
    call_ReadOWPlayerObjectCoords_result_sprite_updateAnimFacingPlayer player = call_ReadOWPlayerObjectCoords_sprite_updateAnimFacingPlayer();
    call_sprite_updateAnimByAngleToTarget(player.target_x, player.target_y, aim_arg_a, aim_arg_b);
}

/* sprite_updateAnimFacingPlayer(aim arguments 4 and 5, player object) -> aim arguments 4 and 5 (unchanged by this routine) */
Next sprite_updateAnimFacingPlayer(void) {
    update_anim_facing_player(R4, R5);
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

typedef struct {
    u32 entry;        /* address of the 8-byte map entry */
    u32 table_offset; /* byte offset of the row in the pointer table (row * 4) */
} BeastOutMapEntry;

static BeastOutMapEntry beast_out_get_map_entry(BattleObject *object) {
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
    result.entry = off_80A5D38[row] + record_offset;
    result.table_offset = table_offset;
    return result;
}

Next battle_beastOutGetMapEntry(void) {
    BeastOutMapEntry e = beast_out_get_map_entry(G(BattleObject, R5));
    R0 = e.entry;
    R2 = e.table_offset;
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

void update_anim_by_angle_to_target(u32 targetX, u32 targetY, u32 sprite) {
    /* Vector from the sprite to the target */
    u32 dx = targetX - LD32(sprite + oSprite_PosX);
    u32 dy = targetY - LD32(sprite + oSprite_PosY);

    u32 octant = call_battle_calcAngleOctant_800118A_sprite_updateAnimByAngleToTarget(dx, dy);
    if (octant == 0)
        return;

    u32 anim = LD8(A_byte_80A5E3C + octant);
    if (anim == LD32(sprite + oSprite_CurrentAnim))
        return;

    /* Switch animation and refresh the sprite's data and shadow */
    call_sprite_setAnimation_sprite_updateAnimByAngleToTarget(anim, sprite);
    call_sprite_loadAnimationData_sprite_updateAnimByAngleToTarget(sprite);
    call_sprite_noShadow_sprite_updateAnimByAngleToTarget(sprite);
    ST32(sprite + oSprite_CurrentAnim, anim);
}

/* Entry at 080A5E08: the push of {r4, lr} is the frame of the typed body's caller,
 * so a normal return is enough. */
Next sprite_updateAnimByAngleToTarget(void) {
    update_anim_by_angle_to_target(R0, R1, R5);
    RETURN_TO_CALLER();
}

/* Entry at 080A5E0A: the caller already pushed {r4, lr}; pop them on return. */
Next loc_80A5E0A(void) {
    update_anim_by_angle_to_target(R0, R1, R5);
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

    u32 target_x = (u32)target_obj->X;
    u32 target_y = (u32)target_obj->Y;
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
static void clear_flag_from_table(u32 record) {
    u32 table_index = (u32)LD8(record + 4);
    u32 flag_bits = LD32(A_byte_80A5EB8 + (table_index << 2));
    call_ClearEventFlag_clearFlagFromTable(flag_bits);
}

/* clearFlagFromTable(r5 = record) -> no outputs */
Next clearFlagFromTable(void) {
    clear_flag_from_table(R5);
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
    u32 game_state = LD32(A_eToolkit + oToolkit_GameStatePtr);
    u8 map_group = LD8(game_state + oGameState_MapGroup);
    u32 index;

    if (map_group == MAP_GROUP_SPECIAL)
        index = LD8(game_state + GAME_STATE_VARIANT_OFFSET);
    else
        index = VARIANT_SLOT_DEFAULT;

    return LD8(A_byte_80A5F64 + index);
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
typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r10;
} LogoutSpawnResult;

static LogoutSpawnResult spawn_logout_object(u32 r4, u32 r5) {
    /* Object kind 0x14 at the position stored in the block pointed to by r5. */
    call_SpawnOverworldMapObject_result_ow_spawnLogoutObject spawned = call_SpawnOverworldMapObject_ow_spawnLogoutObject(
        0x14,
        LD32(r5 + 0xC),
        LD32(r5 + 0x10),
        LD32(r5 + 0x14),
        r4);

    /* Play the log-out sound; the sound call gets the object's r2 from the spawn. */
    call_PlaySoundEffect_result_ow_spawnLogoutObject sound = call_PlaySoundEffect_ow_spawnLogoutObject(SOUND_LOG_OUT_76, spawned.r2);

    /* r5 is restored to its value on entry, as the original's push/pop does. */
    LogoutSpawnResult result = { sound.r4, r5, sound.r6, sound.r10 };
    return result;
}

/* ow_spawnLogoutObject: r4 r5 -> r4 r5 r6 r10 */
Next ow_spawnLogoutObject(void) {
    LogoutSpawnResult result = spawn_logout_object(R4, R5);
    R4 = result.r4;
    R5 = result.r5;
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
static inline void call_e_setFlagFromIndexTable(u32 entry) {
    set_event_flag_from_index(G(OverworldMapObject, entry));
}

/* battle_beastOutCheckUnlockFlag: picks the beast-out unlock flag for this object's
 * slot. If that flag is set and the object is not yet marked unlocked, it sets the
 * unlock flag, marks the object, and clears its pending byte.
 * Returns 1 if the flag is still unset, 0 if the unlock was just applied. */
u32 beast_out_check_unlock_flag(OverworldMapObject *obj) {
    /* Slots 0x32 and up are remapped into the table range. */
    u32 slot = obj->Param3;
    if (slot >= 0x32)
        slot -= 0x28;

    /* Table of u16 flag IDs (byte_80A5FB4), indexed by slot * 2. */
    u16 flag_id = byte_80A5FB4[slot];

    /* TestEventFlag: Z clear when the flag is set. */
    if (call_TestEventFlag_battle_beastOutCheckUnlockFlag(flag_id))
        return 1;

    obj->Flags = 1;
    call_e_setFlagFromIndexTable((u32)(uintptr_t)obj);
    obj->Param4 = 0;
    return 0;
}

/* battle_beastOutCheckUnlockFlag(r5 = object) -> r0 */
Next battle_beastOutCheckUnlockFlag(void) {
    R0 = beast_out_check_unlock_flag(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_loadBeastOutFormParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; } call_e_setFlagFromIndexTable_result_battle_loadBeastOutFormParams;
/* register form: generated wrapper: e_setFlagFromIndexTable has no typed C interface yet */
static inline call_e_setFlagFromIndexTable_result_battle_loadBeastOutFormParams call_e_setFlagFromIndexTable_battle_loadBeastOutFormParams(u32 r5) {
    R5 = r5;
    GUEST_CALL(e_setFlagFromIndexTable);
    return (call_e_setFlagFromIndexTable_result_battle_loadBeastOutFormParams){ R4 };
}

/* Offsets into the table at byte_2000EC0. These are byte arrays indexed by the
 * object's byte at +4. */
enum {
    BEAST_PARAM_WORD24_TABLE = 0x0A,
    BEAST_PARAM_BYTE7_TABLE  = 0x0E,
    BEAST_PARAM_BYTE6_TABLE  = 0x12
};

/* register form: e_setFlagFromIndexTable must be entered with the form index in r4,
 * which its wrapper does not set; the caller's r4 is put back afterwards.
 * Returns the index as the callee leaves it in r4. */
static u32 set_flag_for_form(u32 object, u32 index) {
    u32 caller_r4 = R4;
    R4 = index;
    u32 index_after = call_e_setFlagFromIndexTable_battle_loadBeastOutFormParams(object).r4;
    R4 = caller_r4;
    return index_after;
}

/* Load the Beast Out form parameters into the object at `object` and copy
 * three saved words into the structure at `dest`. */
static void load_beast_out_form_params(OverworldMapObject *object, u32 dest) {
    const u32 params = A_byte_2000EC0;
    u32 index = object->Param1;

    object->Timer = LD8(params + BEAST_PARAM_WORD24_TABLE + index);

    u32 byte7 = LD8(params + BEAST_PARAM_BYTE7_TABLE + index);
    object->Param4 = byte7;
    if (byte7 == 0) {
        object->Flags = 1;
        index = set_flag_for_form((u32)(uintptr_t)object, index);
    }

    object->Param3 = LD8(params + BEAST_PARAM_BYTE6_TABLE + index);

    ST32(dest + 0x88, dword_2000F94);
    ST32(dest + 0x8C, dword_2000F98);
    ST32(dest + 0x90, dword_2000F9C);
}

/* battle_loadBeastOutFormParams(r5 = object, r6 = destination) */
Next battle_loadBeastOutFormParams(void) {
    load_beast_out_form_params(G(OverworldMapObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_loadAIDataEntry_80A6014 ── */
/* Record a battle object's AI data in the shared AI table at byte_2000EC0.
 * Per object slot (index = object byte 4):
 *   +0x0A + slot <- low byte of the object's word at +0x24
 *   +0x0E + slot <- object byte 7
 *   +0x12 + slot <- object byte 6
 * Then three words from the AI data block (+0x88, +0x8C, +0x90) are copied
 * into the table's global words dword_2000F94/F98/F9C. */
void load_ai_data_entry(OverworldMapObject *battleObject, u32 aiData) {
    const u32 table = A_byte_2000EC0;
    u32 slot = battleObject->Param1;

    ST8(table + 0x0A + slot, battleObject->Timer);
    ST8(table + 0x0E + slot, battleObject->Param4);
    ST8(table + 0x12 + slot, battleObject->Param3);

    dword_2000F94 = LD32(aiData + 0x88);
    dword_2000F98 = LD32(aiData + 0x8C);
    dword_2000F9C = LD32(aiData + 0x90);
}

/* battleObject_loadAIDataEntry_80A6014(r5 = battle object, r6 = AI data); r5 unchanged */
Next battleObject_loadAIDataEntry_80A6014(void) {
    load_ai_data_entry(G(OverworldMapObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchRunActionByState_80A6A16 ── */
/* Table of action handlers, indexed by the battle object's current state byte.
 * The original indexes with a byte offset, not a word index, so the
 * index is used unscaled here to keep the same reads. */

/* register form: the handler is reached through a code address
 * (mov lr, pc; bx r0). R0/R1 carry the handler's arguments, and LR
 * holds the caller's return address, which is saved and restored. */
static void call_action_handler_battleObject_dispatchRunActionByState_80A6A16(u32 handler, u32 state) {
    u32 caller_lr = LR;
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
    LR = caller_lr;
}

/* Run the action handler selected by the battle object's state byte. */
static void battleObject_runActionByState(BattleObject *obj) {
    u32 state = obj->CurState;
    /* ROM table of action handlers, indexed by the raw state byte */
    u32 handler = off_80A6A28[state / sizeof(*off_80A6A28)];
    call_action_handler_battleObject_dispatchRunActionByState_80A6A16(handler, state);
}

/* battleObject_dispatchRunActionByState_80A6A16 (080A6A16):
 * takes the battle object in r5 and returns to the caller. */
Next battleObject_dispatchRunActionByState_80A6A16(void) {
    battleObject_runActionByState(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_subactionLoadSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_subactionLoadSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_subactionLoadSprite call_sprite_load_battleObject_subactionLoadSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_subactionLoadSprite){ R4, R5 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_subactionLoadSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_subactionLoadSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_subactionLoadSprite call_sprite_loadAnimationData_battleObject_subactionLoadSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_subactionLoadSprite){ R2, R4, R5 };
}

typedef struct { u32 r3; } call_sprite_noShadow_result;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result call_sprite_noShadow_battleObject_subactionLoadSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result){ R3 };
}

typedef struct { u32 r1; bool c, v; } call_sprite_setAnimPtrFromId_result;
/* register form: generated wrapper: sprite_setAnimPtrFromId has no typed C interface yet */
static inline call_sprite_setAnimPtrFromId_result call_sprite_setAnimPtrFromId(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_setAnimPtrFromId);
    return (call_sprite_setAnimPtrFromId_result){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r10, r11; } call_battleObject_runActionSubroutineDispatch_80A6A62_result;
/* register form: generated wrapper: battleObject_runActionSubroutineDispatch_80A6A62 has no typed C interface yet */
static inline call_battleObject_runActionSubroutineDispatch_80A6A62_result call_battleObject_runActionSubroutineDispatch_80A6A62(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_runActionSubroutineDispatch_80A6A62);
    return (call_battleObject_runActionSubroutineDispatch_80A6A62_result){ R2, R4, R5, R6, R10, R11 };
}

/* battleObject_subactionLoadSprite: 080A6A34-080A6A62 THUMB, bn6f asm29.s:2969
 * Sets the object's state to 3, loads its sprite and animation data, clears the
 * shadow, then runs the action-subroutine dispatch. The callee wrappers leave
 * the output registers (r2 r4 r5 r6 r10 r11) set, so nothing is returned here. */
static void battleObject_loadSprite(u32 obj) {
    ST8(obj, 3);                                        /* state = 3 */

    call_sprite_load_result_battleObject_subactionLoadSprite loaded =
        call_sprite_load_battleObject_subactionLoadSprite(0x80, LD8(obj + 5), LD8(obj + 6), obj);
    obj = loaded.r5;

    call_sprite_setAnimation_battleObject_subactionLoadSprite(LD8(obj + 7), obj);
    call_sprite_loadAnimationData_result_battleObject_subactionLoadSprite anim = call_sprite_loadAnimationData_battleObject_subactionLoadSprite(obj);
    obj = anim.r5;

    call_sprite_noShadow_battleObject_subactionLoadSprite(obj);
    ST8(obj + 8, 4);                                    /* second state byte = 4 */

    call_sprite_setAnimPtrFromId(obj, 0x24);
    call_battleObject_runActionSubroutineDispatch_80A6A62(obj);
}

/* sub_80A6A34(r5 = battle object) */
Next battleObject_subactionLoadSprite(void) {
    battleObject_loadSprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runActionSubroutineDispatch_80A6A62 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_getFromListPair_80A6E78 has no typed C interface yet */
static inline u32 call_battleObject_getFromListPair_80A6E78_battleObject_runActionSubroutineDispatch_80A6A62(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_getFromListPair_80A6E78);
    return R0;
}

typedef struct { u32 zCoord, heldZWord, object, scratchA, scratchB, scratchC, scratchD, toolkit, scratchE, scratchF; } call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62 call_checkZCoordModifiers_8031612_battleObject_runActionSubroutineDispatch_80A6A62(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 spritePriority, heldZWord, object, scratchA, scratchB, scratchC, scratchD, toolkit, scratchE, scratchF; } call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62 call_applyLayerEffectToOWObject_8035694_battleObject_runActionSubroutineDispatch_80A6A62(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_battleObject_runActionSubroutineDispatch_80A6A62(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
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
static u32 action_handler_for(u32 entry) {
    return JumpTable_80A6ABC[(LD16(entry)) / sizeof(*JumpTable_80A6ABC)];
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
        u32 entry = call_battleObject_getFromListPair_80A6E78_battleObject_runActionSubroutineDispatch_80A6A62(R5, R6);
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
        u32 entry = call_battleObject_getFromListPair_80A6E78_battleObject_runActionSubroutineDispatch_80A6A62(R5, R6);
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
static void battleObject_runActionSubroutineDispatch(void) {
    run_first_action_list();
    run_second_action_list();

    R4 = LD32(R5 + 0x14); /* object's Z position word, held across the callees */
    call_checkZCoordModifiers_8031612_result_battleObject_runActionSubroutineDispatch_80A6A62 height =
        call_checkZCoordModifiers_8031612_battleObject_runActionSubroutineDispatch_80A6A62(R5 + 0xC); /* +0xC: position */
    ST32(height.object + 0x14, height.zCoord << 16); /* temporary Z for the layer check */

    call_applyLayerEffectToOWObject_8035694_result_battleObject_runActionSubroutineDispatch_80A6A62 layer =
        call_applyLayerEffectToOWObject_8035694_battleObject_runActionSubroutineDispatch_80A6A62(height.object + 0xC); /* +0xC: position */
    ST32(layer.object + 0x14, layer.heldZWord); /* restore the Z position word */

    call_sprite_setPriority_8002E14_battleObject_runActionSubroutineDispatch_80A6A62(layer.spritePriority, layer.object);
    call_sprite_update_battleObject_runActionSubroutineDispatch_80A6A62(R5);
}

Next battleObject_runActionSubroutineDispatch_80A6A62(void) {
    battleObject_runActionSubroutineDispatch();
    RETURN_TO_CALLER();
}

/* ── battleObject_sineEaseMoveStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_getFromListPair_80A6E78 has no typed C interface yet */
static inline u32 call_battleObject_getFromListPair_80A6E78_battleObject_sineEaseMoveStep(u32 r5, u32 r6) {
    R5 = r5;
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
static void begin_sine_move(u32 flag_offset, u32 obj, u32 pair_index, u32 timer_offset) {
    ST8(obj + flag_offset, 1);

    u32 pair = call_battleObject_getFromListPair_80A6E78_battleObject_sineEaseMoveStep(obj, pair_index);
    ST32(obj + SINE_TARGET_X, (u32)LDS16(pair + 2) << 16);
    ST32(obj + SINE_TARGET_Y, (u32)LDS16(pair + 4) << 16);
    ST32(obj + SINE_TARGET_Z, (u32)LDS16(pair + 6) << 16);

    u32 speed = LD16(pair + 8);
    ST16(obj + timer_offset, speed);   /* provisional; replaced below, as in the original */

    u32 step = bios_div(SINE_FULL_TIME, speed);     /* progress per frame */
    u32 remainder = SINE_FULL_TIME - step * speed;  /* SINE_FULL_TIME % speed */
    ST32(obj + SINE_STEP, step);
    ST16(obj + timer_offset, SINE_FULL_TIME - remainder);

    /* the move starts from wherever the object is now */
    ST32(obj + SINE_START_X, LD32(obj + SINE_POS_X));
    ST32(obj + SINE_START_Y, LD32(obj + SINE_POS_Y));
    ST32(obj + SINE_START_Z, LD32(obj + SINE_POS_Z));
}

/* One frame of the sine-eased move for battle object `obj`. */
static SineStepResult sine_ease_move_step(u32 unchanged_r1, u32 flag_offset, u32 obj,
                                          u32 pair_index, u32 timer_offset) {
    SineStepResult res;
    u32 entry_flag = LD8(obj + flag_offset);
    if (entry_flag == 0)
        begin_sine_move(flag_offset, obj, pair_index, timer_offset);

    u32 timer = LD16(obj + timer_offset);
    u32 step = LD32(obj + SINE_STEP);

    if ((s32)timer > (s32)step) {
        /* still moving: count the timer down and place the object on the curve */
        u32 remaining = timer - step;
        ST16(obj + timer_offset, remaining);

        u32 table_index = (SINE_TABLE_TOP - (remaining >> 8)) << 1;
        s32 sine = (s32)LDS16(A_math_sinTable + table_index);

        u32 start_x = LD32(obj + SINE_START_X);
        u32 start_y = LD32(obj + SINE_START_Y);
        u32 start_z = LD32(obj + SINE_START_Z);
        u32 dx = eased_offset(LD32(obj + SINE_TARGET_X), start_x, sine);
        u32 dy = eased_offset(LD32(obj + SINE_TARGET_Y), start_y, sine);
        u32 dz = eased_offset(LD32(obj + SINE_TARGET_Z), start_z, sine);
        ST32(obj + SINE_POS_X, start_x + dx);
        ST32(obj + SINE_POS_Y, start_y + dy);
        ST32(obj + SINE_POS_Z, start_z + dz);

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
    ST32(obj + SINE_POS_X, LD32(obj + SINE_TARGET_X));
    ST32(obj + SINE_POS_Y, LD32(obj + SINE_TARGET_Y));
    ST32(obj + SINE_POS_Z, LD32(obj + SINE_TARGET_Z));
    ST8(obj + flag_offset, 0);
    ST16(obj + timer_offset, 0);

    call_addToWordAt_80A6E70_result_battleObject_sineEaseMoveStep done = call_addToWordAt_80A6E70_battleObject_sineEaseMoveStep(0x0A, obj, pair_index);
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
    SineStepResult step = sine_ease_move_step(R1, R4, R5, R6, R7);
    R0 = step.r0;
    R1 = step.r1;
    R2 = step.r2;
    SET_FLAGS_ADD(step.carry_src.a, step.carry_src.b);  /* C and V */
    SET_FLAGS_NZ(R0);                                   /* N and Z */
    RETURN_TO_CALLER();
}

/* ── battleObject_updateHopToListEntry_80A6BD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(u32 listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline u32 call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(u32 listBase, u32 pairOffset) {
    return battleObject_loadListPairEntry(listBase, pairOffset);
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
static void start_hop(u32 obj, u32 list, u32 timerOffset) {
    u32 entry;
    s32 frames, step, remainder;

    entry = call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(obj, list);
    ST32(obj + 0x18, LDS16(entry + 2) << 16);   /* target x */
    ST32(obj + 0x1C, LDS16(entry + 4) << 16);   /* target y */
    ST32(obj + 0x20, LDS16(entry + 6) << 14);   /* z acceleration */

    /* countdown step per frame; the start value is trimmed by the division remainder */
    frames = LD16(entry + 8);
    ST16(obj + timerOffset, frames);
    step = bios_div_sub_80A6BD8(HOP_TIMER_FULL, frames);
    ST32(obj + 0x38, step);
    remainder = HOP_TIMER_FULL - step * frames;
    ST16(obj + timerOffset, HOP_TIMER_FULL - remainder);
    ST32(obj + 0x34, 0);                             /* z velocity */

    /* x velocity */
    entry = call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(obj, list);
    frames = LD16(entry + 8);
    ST32(obj + 0x2C, bios_div_sub_80A6BD8(LD32(obj + 0x18) - LD32(obj + 0xC), frames));

    /* y velocity */
    entry = call_battleObject_getFromListPair_80A6E78_sub_80A6BD8(obj, list);
    frames = LD16(entry + 8);
    ST32(obj + 0x30, bios_div_sub_80A6BD8(LD32(obj + 0x1C) - LD32(obj + 0x10), frames));
}

/* Advance the object's hop by one frame, starting it first if needed.
 * Returns true on the frame it lands (and moves on to the next list entry). */
static bool update_hop(u32 obj, u32 list, u32 stateOffset, u32 timerOffset) {
    s32 timer, step;

    if (LD8(obj + stateOffset) == 0) {
        ST8(obj + stateOffset, 1);
        start_hop(obj, list, timerOffset);
    }

    timer = LD16(obj + timerOffset);
    step = LD32(obj + 0x38);

    if (timer > step) {
        /* still in the air (the original also does an unused sine table lookup here) */
        ST16(obj + timerOffset, timer - step);
        ST32(obj + 0xC, LD32(obj + 0xC) + LD32(obj + 0x2C));      /* x */
        ST32(obj + 0x10, LD32(obj + 0x10) + LD32(obj + 0x30));    /* y */
        ST32(obj + 0x14, LD32(obj + 0x34) + LD32(obj + 0x14));    /* z */
        ST32(obj + 0x34, LD32(obj + 0x34) + LD32(obj + 0x20));    /* z velocity */
        return false;
    }

    /* landing: snap x/y to the target and apply the last z step */
    {
        u32 targetX = LD32(obj + 0x18);
        u32 targetY = LD32(obj + 0x1C);
        ST32(obj + 0xC, targetX);
        ST32(obj + 0x10, targetY);
    }
    ST32(obj + 0x14, LD32(obj + 0x34) + LD32(obj + 0x14));
    ST8(obj + stateOffset, 0);
    ST16(obj + timerOffset, 0);
    call_addToWordAt_80A6E70_sub_80A6BD8(0xA, obj, list);   /* step past this 10-byte list entry */
    return true;
}

/* battleObject_updateHopToListEntry_80A6BD8(r4 = state byte offset, r5 = object, r6 = list, r7 = timer offset) -> nz */
Next battleObject_updateHopToListEntry_80A6BD8(void) {
    bool landed = update_hop(R5, R6, R4, R7);
    SET_FLAGS_NZ((u32)landed);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickListEntryWait_80A6CA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(u32 listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline u32 call_battleObject_getFromListPair_80A6E78_sub_80A6CA4(u32 listBase, u32 pairOffset) {
    return battleObject_loadListPairEntry(listBase, pairOffset);
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6CA4(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* One frame of a timed wait. `owner` holds a "timer running" byte at startedOffset and a
 * halfword countdown at timerOffset. The duration is the halfword at +2 of the current
 * list entry. Returns 1 once the wait has expired (after resetting the timer and adding 4
 * to the list position), else 0. */
static u32 tick_list_entry_wait(u32 startedOffset, u32 owner, u32 listSelector, u32 timerOffset) {
    u32 startedAddr = owner + startedOffset;
    u32 timerAddr = owner + timerOffset;

    /* first frame of the wait: load the duration */
    if (LD8(startedAddr) == 0) {
        ST8(startedAddr, 1);
        u32 entry = call_battleObject_getFromListPair_80A6E78_sub_80A6CA4(owner, listSelector);
        ST16(timerAddr, LD16(entry + 2));
    }

    u32 framesLeft = LD16(timerAddr);
    ST16(timerAddr, framesLeft - 1);
    if (framesLeft != 0)
        return 0;

    /* expired: clear the timer state and move on to the next entry */
    ST8(startedAddr, 0);
    ST16(timerAddr, 0);
    call_addToWordAt_80A6E70_sub_80A6CA4(4, owner, listSelector);
    return 1;
}

/* battleObject_tickListEntryWait_80A6CA4(r4 = started-byte offset, r5 = owner, r6 = list selector,
 * r7 = timer offset) -> Z clear when the wait is over */
Next battleObject_tickListEntryWait_80A6CA4(void) {
    u32 expired = tick_list_entry_wait(R4, R5, R6, R7);
    SET_FLAGS_NZ(expired);
    RETURN_TO_CALLER();
}

/* ── battleObject_copyPositionToStruct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(u32 listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline u32 call_battleObject_getFromListPair_80A6E78(u32 listBase, u32 pairOffset) {
    return battleObject_loadListPairEntry(listBase, pairOffset);
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* Copies the object's three signed 16-bit position halves (offsets +2, +4, +6)
 * into the destination struct at +0xC, +0x10, +0x14, shifted into the high half-word.
 * Then calls addToWordAt_80A6E70 with 8 as its first argument. */
static void copy_position_to_struct(OverworldMapObject *dst, u32 pairArg) {
    u32 obj = call_battleObject_getFromListPair_80A6E78((u32)(uintptr_t)dst, pairArg);

    dst->X = LDS16(obj + 2) << 16;
    dst->Y = LDS16(obj + 4) << 16;
    dst->Z = LDS16(obj + 6) << 16;

    call_addToWordAt_80A6E70(8, (u32)(uintptr_t)dst, pairArg);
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
static inline void call_sprite_load_ow_spawnCurNaviNpc(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_spawnCurNaviNpc(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_ow_spawnCurNaviNpc;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_spawnCurNaviNpc call_sprite_loadAnimationData_ow_spawnCurNaviNpc(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_spawnCurNaviNpc){ R2, R4, R5 };
}

ShadowClearResult clear_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_removeShadow calls its typed function clear_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_removeShadow_ow_spawnCurNaviNpc(u32 object) {
    clear_shadow_flags(G(ObjectHeader, object));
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
static inline void call_addToWordAt_80A6E70_ow_spawnCurNaviNpc(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* Position words of the overworld object */
enum {
    NAVI_NPC_X = 0xC,
    NAVI_NPC_Y = 0x10,
    NAVI_NPC_Z = 0x14,
};

/* Spawn the NPC of the current PET Navi where the overworld player stands.
 * npc is the object being set up; script is passed through to the final
 * pointer advance (addToWordAt_80A6E70). Always returns 1. */
static u32 spawn_cur_navi_npc(u32 npc, u32 script) {
    u32 navi = call_GetCurPETNavi_ow_spawnCurNaviNpc();
    u32 spriteIndex = PETNaviToNPCSpriteTable[navi];

    /* load the Navi's overworld sprite: first animation set up, no shadow */
    call_sprite_load_ow_spawnCurNaviNpc(0x80, 0x18, spriteIndex, npc);
    call_sprite_setAnimation_ow_spawnCurNaviNpc(1, npc);
    call_sprite_loadAnimationData_ow_spawnCurNaviNpc(npc);
    call_sprite_removeShadow_ow_spawnCurNaviNpc(npc);

    /* place it on the player */
    call_ReadOWPlayerObjectCoords_result_ow_spawnCurNaviNpc player = call_ReadOWPlayerObjectCoords_ow_spawnCurNaviNpc();
    ST32(npc + NAVI_NPC_X, player.x);
    ST32(npc + NAVI_NPC_Y, player.y);
    ST32(npc + NAVI_NPC_Z, player.z);

    call_addToWordAt_80A6E70_ow_spawnCurNaviNpc(2, npc, script);
    return 1;
}

/* ow_spawnCurNaviNpc(r5 = NPC object, r6) -> nz */
Next ow_spawnCurNaviNpc(void) {
    R0 = spawn_cur_navi_npc(R5, R6);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_playAnimFromListPair_80A6D42 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(u32 listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline u32 call_battleObject_getFromListPair_80A6E78_battleObject_playAnimFromListPair_80A6D42(u32 listBase, u32 pairOffset) {
    return battleObject_loadListPairEntry(listBase, pairOffset);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_playAnimFromListPair_80A6D42(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r3, r4, r5; } call_sprite_loadAnimationData_result_battleObject_playAnimFromListPair_80A6D42;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_playAnimFromListPair_80A6D42 call_sprite_loadAnimationData_battleObject_playAnimFromListPair_80A6D42(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_playAnimFromListPair_80A6D42){ R2, R3, R4, R5 };
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_battleObject_playAnimFromListPair_80A6D42(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* Look up a battle object from the list pair, set its animation from the
 * object's animation id (halfword at +2), load the animation data, then
 * add 4 to the word at the list entry. Always returns 1 (the original sets r0 = 1). */
static u32 play_anim_from_list_pair(u32 r5, u32 r6) {
    u32 battle_object = call_battleObject_getFromListPair_80A6E78_battleObject_playAnimFromListPair_80A6D42(r5, r6);
    u16 anim_id = LD16(battle_object + 2);

    call_sprite_setAnimation_battleObject_playAnimFromListPair_80A6D42((u32)anim_id, r5);

    /* Use the r5 returned by the loader: the original passes that value on. */
    call_sprite_loadAnimationData_result_battleObject_playAnimFromListPair_80A6D42 loaded = call_sprite_loadAnimationData_battleObject_playAnimFromListPair_80A6D42(r5);
    call_addToWordAt_80A6E70_battleObject_playAnimFromListPair_80A6D42(4, loaded.r5, r6);

    return 1;
}

/* battleObject_playAnimFromListPair_80A6D42(r5 = list pair, r6 = list index) -> r0 = 1 */
Next battleObject_playAnimFromListPair_80A6D42(void) {
    R0 = play_anim_from_list_pair(R5, R6);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_setupScalableObjectScale ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 object, scratch; } call_sprite_makeScalable_result;
/* register form: generated wrapper: sprite_makeScalable has no typed C interface yet */
static inline call_sprite_makeScalable_result call_sprite_makeScalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeScalable);
    return (call_sprite_makeScalable_result){ R5, R7 };
}

u32 battleObject_loadListPairEntry(u32 listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline BattleObject *call_battleObject_getFromListPair_80A6E78_sprite_setupScalableObjectScale(u32 r5, u32 r6) {
    u32 result = battleObject_loadListPairEntry(r5, r6);
    return G(BattleObject, result);
}

typedef struct { u32 out_a, out_b, out_c, object, list_base, out_d; } call_sprite_setScaleParameters_result;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result call_sprite_setScaleParameters(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result){ R2, R3, R4, R5, R6, R7 };
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sprite_setupScalableObjectScale(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

enum {
    SCALABLE_FOLLOWUP_STATE_ADDEND = 6
};

/* Make the object's sprite scalable and apply the initial scale stored in its
 * list-pair entry. Always returns 1, which the callers test through the flags.
 * *final_object receives the object value left after the scale call. */
static u32 setup_scalable_object_scale(u32 object, u32 list_arg, u32 *final_object) {
    call_sprite_makeScalable_result sprite = call_sprite_makeScalable(object);

    BattleObject *entry = call_battleObject_getFromListPair_80A6E78_sprite_setupScalableObjectScale(sprite.object, list_arg);
    u32 scale_y = entry->Param1;
    u32 scale_x = entry->Type;

    call_sprite_setScaleParameters_result scaled =
        call_sprite_setScaleParameters(0, scale_x, scale_y, sprite.object);

    /* add the follow-up state value to a word in the entry selected by the object and list argument */
    call_addToWordAt_80A6E70_sprite_setupScalableObjectScale(SCALABLE_FOLLOWUP_STATE_ADDEND, scaled.object, scaled.list_base);

    *final_object = scaled.object;
    return 1;
}

/* sprite_setupScalableObjectScale(r5 = object, r6 = list argument) -> nz, r5 */
Next sprite_setupScalableObjectScale(void) {
    u32 final_object;
    R0 = setup_scalable_object_scale(R5, R6, &final_object);
    R5 = final_object;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_unscaleSpriteAndAdvance_80A6D7A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
#define UNSCALE_ADVANCE_AMOUNT 2  /* amount the unscale step adds to the counter word */

typedef struct { u32 scale_bits, flag_word, object; } call_sprite_makeUnscalable_result;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result call_sprite_makeUnscalable(u32 object) {
    R5 = object;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result){ R2, R3, R5 };
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6D7A(u32 addend, u32 base, u32 offset) {
    add_to_word(G(u32, base + offset), addend);
}

/* Make the object's sprite unscalable, then add UNSCALE_ADVANCE_AMOUNT to the word that
 * addToWordAt_80A6E70 picks from the object and the word offset.
 * Returns 1; callers branch on the flags this value leaves. */
static u32 make_unscalable_and_add_two(u32 object, u32 word_offset) {
    call_sprite_makeUnscalable(object);
    call_addToWordAt_80A6E70_sub_80A6D7A(UNSCALE_ADVANCE_AMOUNT, object, word_offset);
    return 1;
}

/* battleObject_unscaleSpriteAndAdvance_80A6D7A(object, word offset) -> nz */
Next battleObject_unscaleSpriteAndAdvance_80A6D7A(void) {
    u32 result = make_unscalable_and_add_two(R5, R6);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── battleObject_loadListEntryScript_80A6D8A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(u32 listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline u32 call_battleObject_getFromListPair_80A6E78_sub_80A6D8A(u32 listBase, u32 pairOffset) {
    return battleObject_loadListPairEntry(listBase, pairOffset);
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6D8A(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* Load the script for the current entry of the list pair: store the entry's id
 * and the matching script pointer in the state block, then advance the list
 * position by one word. Always returns 1 (callers branch on it being nonzero). */
static u32 load_list_entry_script(OverworldMapObject *state, u32 lists) {
    u32 entry = call_battleObject_getFromListPair_80A6E78_sub_80A6D8A((u32)(uintptr_t)state, lists);
    u32 script_id = LD16(entry + 2);

    state->Param2 = script_id;   /* only the low byte of the id is kept */
    /* the table index uses the full halfword id */
    state->ExtraWord28 = off_80A619C[script_id];

    call_addToWordAt_80A6E70_sub_80A6D8A(4, (u32)(uintptr_t)state, lists);
    return 1;
}

/* battleObject_loadListEntryScript_80A6D8A(r5 = state block, r6 = list pair) -> nz */
Next battleObject_loadListEntryScript_80A6D8A(void) {
    u32 loaded = load_list_entry_script(G(OverworldMapObject, R5), R6);
    SET_FLAGS_NZ(loaded);
    RETURN_TO_CALLER();
}

/* ── battleObject_resetActionStateForKind_80A6DAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6DAC(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* Addend that the object-kind 0x24 path adds to its word. */
enum { WORD_ADDEND_FOR_KIND_24 = 2 };

/* The one object kind that gets the extra word add. */
enum { KIND_WITH_WORD_ADD = 0x24 };

/* Reset the object's Param2 byte and NameIDAndChip word. For KIND_WITH_WORD_ADD,
 * also add WORD_ADDEND_FOR_KIND_24 to the word at the object's address.
 * Returns true if that was done. */
static bool reset_object_and_add_for_kind_24(BattleObject *object, u32 object_addr, u32 kind) {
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
    u32 added = reset_object_and_add_for_kind_24(G(BattleObject, R5), R5, R6);
    SET_FLAGS_NZ(added);
    RETURN_TO_CALLER();
}

/* ── battleObject_setAlphaAndAdvanceStep_80A6DC6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(u32 listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline u32 call_battleObject_getFromListPair_80A6E78_battleObject_setAlphaAndAdvanceStep_80A6DC6(u32 listBase, u32 pairOffset) {
    return battleObject_loadListPairEntry(listBase, pairOffset);
}

void set_sprite_alpha_blend(u32 alpha_level, u32 object);
/* generated wrapper: sprite_setAlpha_8002c7a calls its typed function set_sprite_alpha_blend directly (C values, no guest registers) */
static inline void call_sprite_setAlpha_8002c7a(u32 alpha_level, u32 object) {
    set_sprite_alpha_blend(alpha_level, object);
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_battleObject_setAlphaAndAdvanceStep_80A6DC6(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* Look up the battle object from the list pair, apply the alpha value stored at
 * its +2 field to its sprite, then advance the object's step word by 4. */
static void battleObject_setAlphaAndAdvanceStep(u32 listPairA, u32 listPairB) {
    u32 battleObject = call_battleObject_getFromListPair_80A6E78_battleObject_setAlphaAndAdvanceStep_80A6DC6(listPairA, listPairB);
    u16 alpha = LD16(battleObject + 2);
    call_sprite_setAlpha_8002c7a(alpha, listPairA);
    call_addToWordAt_80A6E70_battleObject_setAlphaAndAdvanceStep_80A6DC6(4, listPairA, listPairB);
}

/* battleObject_setAlphaAndAdvanceStep_80A6DC6(r5, r6) -> r0 = 1 */
Next battleObject_setAlphaAndAdvanceStep_80A6DC6(void) {
    battleObject_setAlphaAndAdvanceStep(R5, R6);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearAlphaAndAdvanceStep_80A6DDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_disableAlpha_result;
/* register form: generated wrapper: sprite_disableAlpha has no typed C interface yet */
static inline call_sprite_disableAlpha_result call_sprite_disableAlpha_battleObject_clearAlphaAndAdvanceStep_80A6DDC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_disableAlpha);
    return (call_sprite_disableAlpha_result){ R3 };
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_battleObject_clearAlphaAndAdvanceStep_80A6DDC(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* battleObject_clearAlphaAndAdvanceStep_80A6DDC (080A6DDC):
 * Clears the object's alpha blending, then adds 2 to the word at the
 * object's step counter (addToWordAt_80A6E70 with offset 2), which advances
 * it to the next step. Leaves r1/r3 and the C/V flags as the callees left them. */
static void battleObject_clearAlphaAndAdvanceStep(u32 object, u32 addr) {
    call_sprite_disableAlpha_battleObject_clearAlphaAndAdvanceStep_80A6DDC(object);
    call_addToWordAt_80A6E70_battleObject_clearAlphaAndAdvanceStep_80A6DDC(2, object, addr);
}

/* battleObject_clearAlphaAndAdvanceStep_80A6DDC(r5 = object, r6 = address) -> r0 = 1 */
Next battleObject_clearAlphaAndAdvanceStep_80A6DDC(void) {
    battleObject_clearAlphaAndAdvanceStep(R5, R6);
    R0 = 1;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── battleObject_setStateByteAndAdvance_80A6DEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_battleObject_setStateByteAndAdvance_80A6DEC(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* battleObject_setStateByteAndAdvance_80A6DEC: stores state 3 into the object's state byte,
 * then calls addToWordAt_80A6E70 with r0 = 2. Returns 1, which the original leaves in r0.
 * The carry and overflow flags come from the callee, as in the original. */
static u32 set_state_byte_and_advance(u32 state_byte_addr, u32 word_addr) {
    ST8(state_byte_addr, 3);
    call_addToWordAt_80A6E70_battleObject_setStateByteAndAdvance_80A6DEC(2, state_byte_addr, word_addr);
    return 1;
}

/* battleObject_setStateByteAndAdvance_80A6DEC(r5 = state byte address, r6 = word address) -> r0 = 1 */
Next battleObject_setStateByteAndAdvance_80A6DEC(void) {
    R0 = set_state_byte_and_advance(R5, R6);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80A6DFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_sub_80A6DFC(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* Set the state byte at the start of the r5 work area to 1, add 2 through
 * addToWordAt_80A6E70 (which also takes r6), and return 1. The caller branches
 * on the flags of that nonzero result. */
static u32 set_state_and_add_two(OverworldMapObject *work, u32 r6) {
    work->Flags = 1;
    call_addToWordAt_80A6E70_sub_80A6DFC(2, (u32)(uintptr_t)work, r6);
    return 1;
}

/* sub_80A6DFC(r5 = work area, r6) -> flags NZ (r0 = 1) */
Next sub_80A6DFC(void) {
    R0 = set_state_and_add_two(G(OverworldMapObject, R5), R6);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_playSoundEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_loadListPairEntry(u32 listBase, u32 pairOffset);
/* generated wrapper: battleObject_getFromListPair_80A6E78 calls its typed function battleObject_loadListPairEntry directly (C values, no guest registers) */
static inline u32 call_battleObject_getFromListPair_80A6E78_battleObject_playSoundEffect(u32 listBase, u32 pairOffset) {
    return battleObject_loadListPairEntry(listBase, pairOffset);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleObject_playSoundEffect;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_playSoundEffect call_PlaySoundEffect_battleObject_playSoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_playSoundEffect){ R2, R3, R4, R5, R6, R7, R10 };
}

u32 add_to_word(u32 *word, u32 addend);
/* generated wrapper: addToWordAt_80A6E70 calls its typed function add_to_word directly (C values, no guest registers) */
static inline void call_addToWordAt_80A6E70_battleObject_playSoundEffect(u32 addend, u32 r5, u32 r6) {
    add_to_word(G(u32, r5 + r6), addend);
}

/* battleObject_playSoundEffect (080A6E0C): play the sound effect stored in a battle object's list entry,
 * then bump the counter word at offset 4 for the same list position.
 * Returns 1; the adapter sets N/Z from that result, and C/V come from the last callee. */
static u32 battleObject_play_sound_effect(u32 list_index, u32 pair_index, u32 sound_param) {
    u32 entry = call_battleObject_getFromListPair_80A6E78_battleObject_playSoundEffect(list_index, pair_index);
    u32 sound_id = LD16(entry + 2);                       /* sound id stored at entry+2 */
    call_PlaySoundEffect_battleObject_playSoundEffect(sound_id, sound_param);
    call_addToWordAt_80A6E70_battleObject_playSoundEffect(4, list_index, pair_index);  /* add to the word at offset 4 */
    return 1;
}

/* battleObject_playSoundEffect(r2 = sound param, r5 = list index, r6 = pair index) -> r0 = 1 */
Next battleObject_playSoundEffect(void) {
    R0 = battleObject_play_sound_effect(R5, R6, R2);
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
 * Stores the animation pointer for the object into the slot at object + slot id.
 * If the slot id is 0x24, the index comes from byte Param1 of the object and the
 * table is PtrTable_80A6050. Otherwise the index comes from byte Param2 and the
 * table is off_80A619C.
 *
 * Final flags: C is always 0, since the index scaling shifts a byte and so carries
 * out 0. V is the signed overflow of the earlier compare of the slot id with 0x24.
 * The adapter reproduces both with ADDS of a probe value and 1: probe 0x7FFFFFFF
 * gives V=1, C=0; probe 0 gives V=0, C=0.
 */

struct AnimPtrResult {
    u32 table;       /* returned to the caller as the table address */
    u32 flag_probe;  /* 0x7FFFFFFF if V should be set, else 0 */
};

static struct AnimPtrResult set_anim_ptr_from_id(BattleObject *object, u32 slot_id) {
    struct AnimPtrResult result;
    u32 anim_index;
    u32 anim_ptr;
    u32 diff;
    u32 overflow;

    if (slot_id == 0x24) {
        anim_index = object->Param1;
        result.table = A_PtrTable_80A6050;
    } else {
        anim_index = object->Param2;
        result.table = A_off_80A619C;
    }

    /* Each table entry is a 32-bit pointer. */
    anim_ptr = LD32(result.table + anim_index * 4);
    ST32((u32)(uintptr_t)object + slot_id, anim_ptr);

    /* Signed overflow of slot_id - 0x24, as a compare would set V. */
    diff = slot_id - 0x24;
    overflow = ((slot_id ^ 0x24) & (slot_id ^ diff)) >> 31;
    result.flag_probe = overflow ? 0x7FFFFFFF : 0;
    return result;
}

/* sprite_setAnimPtrFromId(object, slot id) -> table address, sets C and V */
Next sprite_setAnimPtrFromId(void) {
    struct AnimPtrResult result = set_anim_ptr_from_id(G(BattleObject, R5), R6);
    R1 = result.table;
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
/* Load the 32-bit entry at base + index from a battle object list pair.
 * Returns the loaded word; no flags are set. */
u32 battleObject_loadListPairEntry(u32 listBase, u32 pairOffset) {
    return LD32(listBase + pairOffset);
}

/* battleObject_getFromListPair_80A6E78(r5 = list base, r6 = pair offset) -> r0 */
Next battleObject_getFromListPair_80A6E78(void) {
    R0 = battleObject_loadListPairEntry(R5, R6);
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
typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_initBeastSpEnemy_80A6EBC;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_initBeastSpEnemy_80A6EBC call_sprite_load_battleObject_initBeastSpEnemy_80A6EBC(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_initBeastSpEnemy_80A6EBC){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initBeastSpEnemy_80A6EBC(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initBeastSpEnemy_80A6EBC;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initBeastSpEnemy_80A6EBC call_sprite_loadAnimationData_battleObject_initBeastSpEnemy_80A6EBC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initBeastSpEnemy_80A6EBC){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initBeastSpEnemy_80A6EBC(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result call_applyLayerEffectToOWObject_8035694(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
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
static inline u32 call_sub_80A70C0(BattleObject *obj) {
    return lookup_map_table_value(obj);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battleObject_initBeastSpEnemy_80A6EBC(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_loadBeastSpEnemyStats_result;
/* register form: generated wrapper: battle_loadBeastSpEnemyStats has no typed C interface yet */
static inline call_battle_loadBeastSpEnemyStats_result call_battle_loadBeastSpEnemyStats(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_loadBeastSpEnemyStats);
    return (call_battle_loadBeastSpEnemyStats_result){ R4, R5, R6, R7 };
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
static void init_beast_sp_enemy(u32 r4, u32 r5, u32 r6, u32 r7, u32 r10) {
    /* Mark sprite state as "loading" (3). */
    ST8(r5, 3);

    /* Load sprite graphics: VRAM slot 0x80, palette 0x1C, slot 0x2F. */
    call_sprite_load_result_battleObject_initBeastSpEnemy_80A6EBC sl = call_sprite_load_battleObject_initBeastSpEnemy_80A6EBC(0x80, 0x1C, 0x2F, r5);
    r4 = sl.r4;
    r5 = sl.r5;

    /* Set initial animation frame to 0. */
    call_sprite_setAnimation_battleObject_initBeastSpEnemy_80A6EBC(0, r5);

    /* Load the full animation sequence data. */
    call_sprite_loadAnimationData_result_battleObject_initBeastSpEnemy_80A6EBC lan = call_sprite_loadAnimationData_battleObject_initBeastSpEnemy_80A6EBC(r5);
    r4 = lan.r4;
    r5 = lan.r5;

    /* Disable shadow rendering for this sprite. */
    call_sprite_noShadow_battleObject_initBeastSpEnemy_80A6EBC(r5);

    /* Apply the overworld layer-effect to the object field at sprite + 0xC. */
    call_applyLayerEffectToOWObject_8035694_result lye =
        call_applyLayerEffectToOWObject_8035694(r5 + 0xC);
    r4 = lye.r4;
    r5 = lye.r5;
    r6 = lye.r6;
    r7 = lye.r7;

    /* Set OAM draw priority. */
    call_sprite_setPriority_8002E14_battleObject_initBeastSpEnemy_80A6EBC(lye.r0, r5);

    /* Assign palette index 1. */
    call_sprite_setPalette_battleObject_initBeastSpEnemy_80A6EBC(1, r5);

    /* Retrieve the beast parameter block (position table pointer). */
    u32 params = call_sub_80A70C0(G(BattleObject, r5));
    if (params == 0)
        return;  /* No data available – exit early. */

    /* Store X and Y positions (16-bit, shifted into upper halfword). */
    r4 = params;
    ST32(r5 + 0xC, LD16(r4) << 16);
    ST32(r5 + 0x10, LD16(r4 + 2) << 16);

    /* Zero-initialize remaining movement/animation fields. */
    ST32(r5 + 0x14, 0);
    ST32(r5 + 0x2C, 0);
    ST32(r5 + 0x34, 0);
    ST8(r5 + 6, 0);

    /* Behavior code 0x11 = Beast-type enemy. */
    ST32(r5 + 0x38, 0x11);

    /* Load battle-specific stats only when event flag 0x5E5 is set
     * (TestEventFlagFromImmediate returns Z clear ⇒ flag set). */
    if (!call_TestEventFlagFromImmediate_battleObject_initBeastSpEnemy_80A6EBC(5, 0xE5)) {
        call_battle_loadBeastSpEnemyStats_result st = call_battle_loadBeastSpEnemyStats(r5);
        r4 = st.r4;
        r5 = st.r5;
        r6 = st.r6;
        r7 = st.r7;
    }

    /* Mark animation state = 4 and spawn the object. */
    ST8(r5 + 8, 4);
    call_battleObject_updateAnimation_80A6F2C(r4, r5, r6, r7);
}

/* battleObject_initBeastSpEnemy_80A6EBC(r4, r5, r6, r7, r10, lr) */
Next battleObject_initBeastSpEnemy_80A6EBC(void) {
    u32 saved_r4 = R4, saved_r5 = R5;  /* pop {r4-r7,pc} restores these */
    init_beast_sp_enemy(R4, R5, R6, R7, R10);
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
/* register form: generated wrapper: sub_80A7160 has no typed C interface yet */
static inline call_sub_80A7160_result call_sub_80A7160(u32 r2, u32 r5, u32 r6) {
    R2 = r2;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_80A7160);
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
static u32 battleObject_animTail(u32 object) {
    call_sprite_update_result_battleObject_updateAnimation_80A6F2C sprite = call_sprite_update_battleObject_updateAnimation_80A6F2C(object);
    return call_battleObject_copyPwrAtkFieldsToTempBuffer_80A7238(sprite.r5).r2;
}

/* Animation step for one battle object: object = r5, record = r6. Returns r2. */
static u32 battleObject_updateAnimationBody(u32 object, u32 record) {
    /* Skip the animation step while a cutscene script or the chatbox is active. */
    if (!call_cutscene_checkOriginalCutsceneScriptPos_8036F40_battleObject_updateAnimation_80A6F2C().z)
        return battleObject_animTail(object);

    call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_battleObject_updateAnimation_80A6F2C script_pos =
        call_cutscene_checkOriginalCutsceneScriptPos_8036F58_battleObject_updateAnimation_80A6F2C();
    if (!script_pos.z)
        return battleObject_animTail(object);

    if (!call_chatbox_mask_eFlags2009F38_battleObject_updateAnimation_80A6F2C(0x80).z)
        return battleObject_animTail(object);

    u8 type = LD8(record + 9);
    if (type == 1) {
        /* Special state: if the object has a target, run sub_80A7160;
         * otherwise switch the object's state to 8. */
        if (LD32(object + 0x34) != 0) {
            object = call_sub_80A7160(script_pos.r2, object, record).r5;
        } else {
            ST8(object + 8, 8);
        }
        return battleObject_animTail(object);
    }

    /* Any other type: step the beast out, then check the player's trigger box. */
    call_battleObject_stepBeastOut_80A6F78_result step =
        call_battleObject_stepBeastOut_80A6F78(object);
    object = call_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(step.r5, step.r6).r5;
    return battleObject_animTail(object);
}

/* battleObject_updateAnimation_80A6F2C: r5 = object, r6 = record. The original's own
 * push/pop restores r4-r6, so only r2 is written. */
Next battleObject_updateAnimation_80A6F2C(void) {
    R2 = battleObject_updateAnimationBody(R5, R6);
    RETURN_TO_CALLER();
}

/* Entry at loc_80A6F66: r5 = object. The caller's pushed frame is popped here. */
Next loc_80A6F66(void) {
    R2 = battleObject_animTail(R5);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── battleObject_releaseMapObjectSlot_80A6F70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_battleObject_releaseMapObjectSlot_80A6F70;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_battleObject_releaseMapObjectSlot_80A6F70 call_FreeOverworldMapObject_battleObject_releaseMapObjectSlot_80A6F70(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_battleObject_releaseMapObjectSlot_80A6F70){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free the map object slot held in r5. The original is a bare tail forward to
 * FreeOverworldMapObject: r0-r3, r5 and the flags are whatever that call leaves,
 * and lr is restored to the caller's return address on the way out. */
static void release_map_object_slot(u32 object_slot) {
    call_FreeOverworldMapObject_battleObject_releaseMapObjectSlot_80A6F70(object_slot);
}

/* battleObject_releaseMapObjectSlot_80A6F70(r5 = slot, lr = return) -> r0-r3, r5, nz, c, v, lr */
Next battleObject_releaseMapObjectSlot_80A6F70(void) {
    u32 return_addr = LR;
    release_map_object_slot(R5);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepBeastOut_80A6F78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_charge_params_from_table(BattleObject *obj_addr);
/* generated wrapper: battle_setObjectChargeParamsFromTable_80A6FDC calls its typed function set_charge_params_from_table directly (C values, no guest registers) */
static inline void call_battle_setObjectChargeParamsFromTable_80A6FDC(BattleObject *obj_addr) {
    set_charge_params_from_table(obj_addr);
}

typedef struct { u32 r5; } call_battleObject_updateBeastOutSprite_80A704C_result;
/* register form: generated wrapper: battleObject_updateBeastOutSprite_80A704C has no typed C interface yet */
static inline call_battleObject_updateBeastOutSprite_80A704C_result call_battleObject_updateBeastOutSprite_80A704C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateBeastOutSprite_80A704C);
    return (call_battleObject_updateBeastOutSprite_80A704C_result){ R5 };
}

u32 pick_beast_sp_face(OverworldMapObject *obj);
/* generated wrapper: battleObject_pickBeastSpFace_80A708C calls its typed function pick_beast_sp_face directly (C values, no guest registers) */
static inline u32 call_battleObject_pickBeastSpFace_80A708C(OverworldMapObject *obj) {
    return pick_beast_sp_face(obj);
}

/* Beast-out movement step. Each axis (x at +0x0C, y at +0x10) moves toward its
 * target (+0x24, +0x28) by the sprite step returned by battleObject_pickBeastSpFace.
 * If an axis would overshoot, it is left alone. If neither axis moved, the byte
 * at +0x06 is incremented. */
enum {
    BEAST_X_POS      = 0x0C,
    BEAST_Y_POS      = 0x10,
    BEAST_X_TARGET   = 0x24,
    BEAST_Y_TARGET   = 0x28,
    BEAST_IDLE_COUNT = 0x06,
};

/* Moves one coordinate toward its target by step. Returns true if it moved.
 * Does nothing if already at the target or if the remaining distance is smaller than step. */
static bool step_coordinate_toward_target(u32 obj, u32 pos_off, u32 target_off, s32 step) {
    s32 pos = LD32(obj + pos_off);
    s32 target = LD32(obj + target_off);

    if (pos == target)
        return false;

    if (pos < target) {
        if (target - pos < step)
            return false;
        pos += step;
    } else {
        if (pos - target < step)
            return false;
        pos -= step;
    }

    ST32(obj + pos_off, pos);
    return true;
}

static void battleObject_stepBeastOut(u32 obj) {
    call_battle_setObjectChargeParamsFromTable_80A6FDC(G(BattleObject, obj));
    obj = call_battleObject_updateBeastOutSprite_80A704C(obj).r5;

    s32 step = call_battleObject_pickBeastSpFace_80A708C(G(OverworldMapObject, obj));

    bool moved_x = step_coordinate_toward_target(obj, BEAST_X_POS, BEAST_X_TARGET, step);
    bool moved_y = step_coordinate_toward_target(obj, BEAST_Y_POS, BEAST_Y_TARGET, step);

    if (!moved_x && !moved_y)
        ST8(obj + BEAST_IDLE_COUNT, LD8(obj + BEAST_IDLE_COUNT) + 1);
}

/* battleObject_stepBeastOut_80A6F78(r5 = object) -> no results; r5/r6 are preserved. */
Next battleObject_stepBeastOut_80A6F78(void) {
    battleObject_stepBeastOut(R5);
    RETURN_TO_CALLER();
}

/* ── battle_setObjectChargeParamsFromTable_80A6FDC ── */
/* Charge-parameter table, indexed as table[kind][variant][step], where the
 * object's Param2 is the kind, Param1 the variant and Param3 the step. Each
 * entry is an array of two u16 values (a, b). A value of 0xFF in a at a step
 * marks the end of that list: the step counter in the object resets to 0 and
 * the lookup is retried. */
#define CHARGE_LIST_END      0xFF

/* Positions of the two values within a table entry. */
enum charge_param { CHARGE_PARAM_A, CHARGE_PARAM_B };

/* Reads one value of a table entry (a u16 array). */
static u16 read_charge_param(u32 entry, enum charge_param which) {
    return LD16(entry + which * sizeof(u16));
}

/* Loads the charge parameters for the object's current kind, variant and step
 * into the object. If the step points at the list terminator, the step is
 * reset to 0 and the lookup is repeated. */
void set_charge_params_from_table(BattleObject *obj) {
    for (;;) {
        u32 kindTable = off_80A7010[obj->Param2];
        u32 list = LD32(kindTable + (obj->Param1 << 2));
        u32 entry = list + (obj->Param3 << 2);

        u16 paramA = read_charge_param(entry, CHARGE_PARAM_A);
        if (paramA == CHARGE_LIST_END) {
            obj->Param3 = 0;  /* wrap to start of list and retry */
            continue;
        }

        u16 paramB = read_charge_param(entry, CHARGE_PARAM_B);
        /* The words at the HP and NameID offsets receive param a and b << 16. */
        ST32((u32)(uintptr_t)obj + oBattleObject_HP, paramA << 16);
        obj->NameIDAndChip = paramB << 16;
        return;
    }
}

/* Entry point: r5 = battle object. No register outputs. */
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
static inline void call_sprite_setAnimation_battleObject_updateBeastOutSprite_80A704C(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_updateBeastOutSprite_80A704C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_updateBeastOutSprite_80A704C call_sprite_loadAnimationData_battleObject_updateBeastOutSprite_80A704C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_updateBeastOutSprite_80A704C){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_updateBeastOutSprite_80A704C(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

/* Turns a beast-out sprite to face its target: looks up the animation for the
 * angle from the reference point (fields 0xC/0x10) to the position (0x24/0x28)
 * and, if it differs from the current one (0x2C), switches to it. */
static void update_beast_out_sprite(OverworldMapObject *obj) {
    u32 dx = obj->Timer - (u32)(u32)obj->X;
    u32 dy = obj->ExtraWord28 - (u32)(u32)obj->Y;

    u32 octant = call_battle_calcAngleOctant_800118A(dx, dy);
    if (octant == 0)
        return;

    /* Animation id for this octant, from the table at byte_80A7084. */
    u8 anim = byte_80A7084[octant];
    if (anim == obj->ExtraWord2c)
        return;

    call_sprite_setAnimation_battleObject_updateBeastOutSprite_80A704C(anim, (u32)(uintptr_t)obj);
    call_sprite_loadAnimationData_battleObject_updateBeastOutSprite_80A704C((u32)(uintptr_t)obj);
    call_sprite_noShadow_battleObject_updateBeastOutSprite_80A704C((u32)(uintptr_t)obj);
    obj->ExtraWord2c = anim;
}

/* battleObject_updateBeastOutSprite_80A704C: r5 = battle object; r5 is preserved. */
Next battleObject_updateBeastOutSprite_80A704C(void) {
    update_beast_out_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_pickBeastSpFace_80A708C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_calcAngle_800117C_result;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result call_calcAngle_800117C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result){ R0 };
}

/* Picks the face word for a beast-SP object from the angle between two
 * coordinate pairs. Angle 0x20 or 0xA0 selects table entry 1, anything else
 * selects entry 0. The chosen word is stored at obj+0x30 and returned. */
u32 pick_beast_sp_face(OverworldMapObject *obj) {
    u32 dx = obj->Timer - (u32)(u32)obj->X;
    u32 dy = obj->ExtraWord28 - (u32)(u32)obj->Y;
    u32 angle = call_calcAngle_800117C(dx, dy).r0;

    u32 index = 0;
    if (angle == 0x20 || angle == 0xA0)
        index = 1;

    u32 face = byte_80A70B8[index];
    obj->ExtraWord30 = face;
    return face;
}

/* battleObject_pickBeastSpFace_80A708C: r5 = object -> r0 = picked face word.
 * The store to [r5,#0x30] happens inside the typed function. */
Next battleObject_pickBeastSpFace_80A708C(void) {
    R0 = pick_beast_sp_face(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_resolveMapTableEntry_80A70C0 ── */
/* Picks the map slot for the current map (MapNumber on map group 0x81, else 3),
 * stores it on the object, and returns the table entry for that slot plus the
 * object's Param1 byte scaled by 4. */
u32 lookup_map_table_value(BattleObject *obj) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;

    u8 map_index;
    if (map_group == MAP_GROUP_BEAST_OUT)
        map_index = game_state->MapNumber;
    else
        map_index = 3;

    obj->Param2 = map_index;

    u32 table_entry = off_80A70EC[map_index];
    u32 row_offset = (u32)obj->Param1 * 4;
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
static void check_player_in_box_trigger(OverworldMapObject *obj, u32 state) {
    u32 boxX, boxY;
    bool triggered = false;

    if (!call_TestEventFlagFromImmediate_battle_beastOut_checkPlayerInBoxTrigger_80A70FC(BEASTOUT_EVENT_HI, BEASTOUT_EVENT_LO))
        return;

    call_ReadOWPlayerObjectCoords_result_battle_beastOut_checkPlayerInBoxTrigger_80A70FC player = call_ReadOWPlayerObjectCoords_battle_beastOut_checkPlayerInBoxTrigger_80A70FC();

    if (player.z == 0) {
        boxX = (u32)obj->X;
        boxY = (u32)obj->Y;
        if (call_overworldObject_withinBoxCheck_signed_80011D6(
                boxX, boxY, player.x, player.y, BEASTOUT_TRIGGER_BOX_SIZE) == 1
            && LD32(state + 0x84) == 0) {
            triggered = true;
        }
    }

    if (!triggered) {
        boxX = (u32)obj->X;
        boxY = (u32)obj->Y;
        if (LD32(state + 0x84) != 0)
            return;
        if (call_overworldObject_withinBoxCheck_signed_80011D6(
                boxX, boxY, LD32(state + 0x7C), LD32(state + 0x80),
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
    check_player_in_box_trigger(G(OverworldMapObject, R5), R6);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── object_timerCountdownPlaySfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r10; } call_PlaySoundEffect_result_object_timerCountdownPlaySfx;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_timerCountdownPlaySfx call_PlaySoundEffect_object_timerCountdownPlaySfx(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_timerCountdownPlaySfx){ R5, R10 };
}

#define OBJECT_SFX_TIMER        0x38  /* frames left on the object's sound timer; 0 = off */
#define OBJECT_TIMER_SFX        0xE2  /* sound effect played when the timer runs out */

/* Tick the object's sound timer, if it is running. On its last frame, play the sound.
 * PlaySoundEffect leaves r0 holding the sound ID, and the original decrements that,
 * so the timer restarts at OBJECT_TIMER_SFX - 1 and the sound repeats. */
static void tick_object_sfx_timer(u32 object, u32 sfx_r2) {
    u32 timer = LD32(object + OBJECT_SFX_TIMER);

    if (timer == 0)
        return;

    if (timer == 1) {
        call_PlaySoundEffect_object_timerCountdownPlaySfx(OBJECT_TIMER_SFX, sfx_r2);
        timer = OBJECT_TIMER_SFX;
    }

    ST32(object + OBJECT_SFX_TIMER, timer - 1);
}

/* object_timerCountdownPlaySfx(r5 = object, r2 = passed on to PlaySoundEffect) */
Next object_timerCountdownPlaySfx(void) {
    tick_object_sfx_timer(R5, R2);
    RETURN_TO_CALLER();
}

/* ── battle_loadBeastSpEnemyStats ── */
/* battle_loadBeastSpEnemyStats (0x080A7208): fills in the beast SP enemy
 * stats of the battle object at obj from the byte table at byte_2000EC0,
 * indexed by the object's slot number in byte 4. */
static void load_beast_sp_enemy_stats(u32 obj) {
    u32 slot;
    u32 table = A_byte_2000EC0;

    ST8(obj + 5, LD8(A_byte_2000ED6));  /* table[0x16] */

    slot = LD8(obj + 4);
    ST8(obj + 6, LD8(table + 0x17 + slot));
    ST32(obj + 0x34, LD8(table + 0x26 + slot));
    ST32(obj + 0x0C, LD32(table + 0x2C + slot * 4));
    ST32(obj + 0x10, LD32(table + 0x44 + slot * 4));
}

/* Thin adapter: r5 points to the battle object. r4-r7 and lr are preserved. */
Next battle_loadBeastSpEnemyStats(void) {
    load_beast_sp_enemy_stats(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_copyPwrAtkFieldsToTempBuffer_80A7238 ── */
/* Copies a battle object's power/attack fields into the temp buffer at
 * byte_2000EC0, indexed by the object's slot (Param1). Returns the last value
 * loaded from the object (CurAnim). */
static u32 copy_pwr_atk_fields_to_temp_buffer(BattleObject *obj) {
    u32 scratch = A_byte_2000EC0;
    /* The scratch buffer has no bn6f struct, so its per-slot tables are named
     * by their base address and element size. */
    u32 byte_table_17 = scratch + 0x17;
    u32 byte_table_26 = scratch + 0x26;
    u32 word_table_2c = scratch + 0x2C;
    u32 word_table_44 = scratch + 0x44;
    u32 slot = obj->Param1;
    u32 last_loaded;

    byte_2000ED6 = obj->Param2;
    ST8(byte_table_17 + slot, obj->Param3);
    ST8(byte_table_26 + slot, obj->XCoord);
    ST32(word_table_2c + (slot << 2), LD32((u32)(uintptr_t)obj + oBattleObject_DirectionAngle));
    last_loaded = LD32((u32)(uintptr_t)obj + oBattleObject_CurAnim);
    ST32(word_table_44 + (slot << 2), last_loaded);
    return last_loaded;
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
/* battleObject_dispatchAIData_80A72B4 (080A72B4): calls the AI handler selected by
 * the battle object's state byte at +8. Table entries are used as raw byte offsets,
 * as the original does. Returns with the callee's register results left in place. */

/* register form: the handler is reached through a code address (mov lr, pc; bx r0).
 * It takes the table entry as r0, the state byte as r1, and the AI block as r6.
 * LR is saved and restored because the handler's return address overwrites it. */
static void call_ai_handler(u32 handler, u32 state, u32 ai_block) {
    u32 caller_lr = LR;
    R0 = handler;
    R1 = state;
    R6 = ai_block;
    GUEST_CALL_ADDR(handler);
    LR = caller_lr;
}

/* Reads the battle object's AI state and dispatches to the matching handler. */
static void battleObject_dispatchAIData(OverworldMapObject *battleObject) {
    u32 state = battleObject->CurState;
    u32 handler = off_80A72C8[state / sizeof(*off_80A72C8)];
    call_ai_handler(handler, state, A_unk_2011A90);
}

/* battleObject_dispatchAIData_80A72B4(r5 = battle object) */
Next battleObject_dispatchAIData_80A72B4(void) {
    battleObject_dispatchAIData(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutSpawn_80A72D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 lookup_map_table_entry(BattleObject *entity);
/* generated wrapper: battleObject_lookupBeastOutRow_80A75A4 calls its typed function lookup_map_table_entry directly (C values, no guest registers) */
static inline u32 call_battleObject_lookupBeastOutRow_80A75A4(u32 entity) {
    return lookup_map_table_entry(G(BattleObject, entity));
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battleObject_beastOutSpawn_80A72D8;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battleObject_beastOutSpawn_80A72D8 call_sprite_load_battleObject_beastOutSpawn_80A72D8(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battleObject_beastOutSpawn_80A72D8){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastOutSpawn_80A72D8(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static inline void call_sprite_noShadow_battleObject_beastOutSpawn_80A72D8(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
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
static inline call_sprite_setPriority_8002E14_result_battleObject_beastOutSpawn_80A72D8 call_sprite_setPriority_8002E14_battleObject_beastOutSpawn_80A72D8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_beastOutSpawn_80A72D8){ R1, R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_beastOutSpawn_80A72D8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

void copy_map_group_extents(u32 obj);
/* generated wrapper: battleObject_loadMapGroupExtents_80A7514 calls its typed function copy_map_group_extents directly (C values, no guest registers) */
static inline void call_battleObject_loadMapGroupExtents_80A7514(u32 obj) {
    copy_map_group_extents(obj);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r5, r6; } call_sub_80A76E8_result;
/* register form: generated wrapper: sub_80A76E8 has no typed C interface yet */
static inline call_sub_80A76E8_result call_sub_80A76E8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80A76E8);
    return (call_sub_80A76E8_result){ R5, R6 };
}

typedef struct { u32 r2, r4, r5, r6, r10; } call_battleObject_updateFromCurAction_80A7354_result;
/* register form: generated wrapper: battleObject_updateFromCurAction_80A7354 has no typed C interface yet */
static inline call_battleObject_updateFromCurAction_80A7354_result call_battleObject_updateFromCurAction_80A7354(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_updateFromCurAction_80A7354);
    return (call_battleObject_updateFromCurAction_80A7354_result){ R2, R4, R5, R6, R10 };
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

static void spawn_beast_out(OverworldMapObject *object, u32 actionContext) {
    object->Flags = 3;
    u32 row = call_battleObject_lookupBeastOutRow_80A75A4((u32)(uintptr_t)object);

    /* Load the Beast Out sprite and its initial animation. */
    call_sprite_load_battleObject_beastOutSpawn_80A72D8(0x80, 0x1C, 0x2F, (u32)(uintptr_t)object);
    u32 animation = LD16(row + 4);
    object->Param2 = animation;
    call_sprite_setAnimation_battleObject_beastOutSpawn_80A72D8(animation, (u32)(uintptr_t)object);
    call_sprite_loadAnimationData_battleObject_beastOutSpawn_80A72D8((u32)(uintptr_t)object);
    call_sprite_noShadow_battleObject_beastOutSpawn_80A72D8((u32)(uintptr_t)object);

    u32 priority = call_applyLayerEffectToOWObject_8035694_battleObject_beastOutSpawn_80A72D8((u32)(uintptr_t)object + 0xC).r0;
    call_sprite_setPriority_8002E14_battleObject_beastOutSpawn_80A72D8(priority, (u32)(uintptr_t)object);
    call_sprite_setPalette_battleObject_beastOutSpawn_80A72D8(0, (u32)(uintptr_t)object);

    /* Convert the spawn coordinates to 16.16 fixed point. */
    object->X = LD16(row) << 16;
    object->Y = LD16(row + 2) << 16;
    object->Z = 0;
    object->ExtraWord2c = LD8(row + 6);
    object->ExtraWord30 = LD8(row + 7);
    call_battleObject_loadMapGroupExtents_80A7514((u32)(uintptr_t)object);

    object->Timer = 0;
    object->ExtraWord34 = 0x11;
    if (!call_TestEventFlagFromImmediate_battleObject_beastOutSpawn_80A72D8(EVENT_5E5 >> 8, EVENT_5E5 & 0xFF))
        call_sub_80A76E8((u32)(uintptr_t)object);

    /* Run the first action immediately and mark the spawn complete. */
    object->CurState = 4;
    call_battleObject_updateFromCurAction_80A7354((u32)(uintptr_t)object, actionContext);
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
u32 cutscene_checkOriginalCutsceneScriptPos(Toolkit *toolkit);
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F58 runs its typed function cutscene_checkOriginalCutsceneScriptPos directly (the adapter's statements, no GUEST_CALL) */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result_battleObject_updateFromCurAction_80A7354 call_cutscene_checkOriginalCutsceneScriptPos_8036F58_battleObject_updateFromCurAction_80A7354(void) {
    R2 = cutscene_checkOriginalCutsceneScriptPos(G(Toolkit, R10));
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
static inline call_req_stepBoardCutsceneAnim_result call_req_stepBoardCutsceneAnim(u32 r2, u32 r5, u32 r6) {
    R2 = r2;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(req_stepBoardCutsceneAnim);
    return (call_req_stepBoardCutsceneAnim_result){ R5, R6, R10 };
}

typedef struct { u32 r5, r6; } call_battleObject_beastStepUpdate_80A73A0_result;
void beast_step_update(AIData *obj);
/* register form: generated wrapper: battleObject_beastStepUpdate_80A73A0 runs its typed function beast_step_update directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_beastStepUpdate_80A73A0_result call_battleObject_beastStepUpdate_80A73A0(u32 r5) {
    R5 = r5;
    beast_step_update(G(AIData, R5));
    return (call_battleObject_beastStepUpdate_80A73A0_result){ R5, R6 };
}

void event_5F1_trigger(OverworldMapObject *obj, u32 state);
typedef struct { u32 obj; u32 state; } call_owMapObject_event5F1Trigger_80A75DC_result;
/* generated wrapper: owMapObject_event5F1Trigger_80A75DC calls its typed function event_5F1_trigger directly (C values, no guest registers) */
static inline call_owMapObject_event5F1Trigger_80A75DC_result call_owMapObject_event5F1Trigger_80A75DC(u32 obj, u32 state) {
    event_5F1_trigger(G(OverworldMapObject, obj), state);
    return (call_owMapObject_event5F1Trigger_80A75DC_result){ obj, state };
}

typedef struct { u32 r2, r4, r5; } call_sprite_update_result_battleObject_updateFromCurAction_80A7354;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_updateFromCurAction_80A7354 call_sprite_update_battleObject_updateFromCurAction_80A7354(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_updateFromCurAction_80A7354){ R2, R4, R5 };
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
static void refresh_object_sprite_and_ai(u32 obj, AIData *action) {
    call_sprite_update_result_battleObject_updateFromCurAction_80A7354 sprite = call_sprite_update_battleObject_updateFromCurAction_80A7354(obj);
    call_battle_beastsp_setAITemplateStats_80A775C(G(AIData, sprite.r5), action);
}

static void battle_object_update_from_cur_action(u32 obj, u32 action) {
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
        if (LD32(obj + 0x24) != 0) {
            /* A board cutscene animation is pending: step it. */
            call_req_stepBoardCutsceneAnim_result anim =
                call_req_stepBoardCutsceneAnim(cutsceneB.r2, obj, action);
            obj = anim.r5;
            action = anim.r6;
        } else {
            ST8(obj + 8, OBJ_STATE_ACTION_DONE);
        }
    } else {
        /* Any other action state: run the beast step, then the event trigger. */
        call_battleObject_beastStepUpdate_80A73A0_result beast =
            call_battleObject_beastStepUpdate_80A73A0(obj);
        obj = beast.r5;
        action = beast.r6;

        call_owMapObject_event5F1Trigger_80A75DC_result event =
            call_owMapObject_event5F1Trigger_80A75DC(obj, action);
        obj = event.obj;
        action = event.state;
    }

    refresh_object_sprite_and_ai(obj, G(AIData, action));
}

/* Thin adapter: r5 = battle object, r6 = action. Writes nothing back except the
 * entry values of r4, r5 and r6, which the original restores from its stack. */
Next battleObject_updateFromCurAction_80A7354(void) {
    u32 entryR4 = R4;
    u32 entryR5 = R5;
    u32 entryR6 = R6;
    battle_object_update_from_cur_action(R5, R6);
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastStepUpdate_80A73A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ProjectionResult project_object_to_screen_sub_8003694(u32 obj_ptr, Toolkit *toolkit_ptr);
/* generated wrapper: cameraProjectObject_8003694 calls its typed function project_object_to_screen_sub_8003694 directly (C values, no guest registers) */
static inline u32 call_sub_8003694(u32 obj_ptr) {
    return project_object_to_screen_sub_8003694(obj_ptr, &eToolkit).visible;
}

u32 battleObject_panelsMatch(u32 obj);
/* generated wrapper: battleObject_checkPanelMatch_80A743C calls its typed function battleObject_panelsMatch directly (C values, no guest registers) */
static inline u32 call_battleObject_checkPanelMatch_80A743C(u32 obj) {
    return battleObject_panelsMatch(obj);
}

void ow_face_player_set_anim(OverworldNPCObject *actor);
/* generated wrapper: ow_facePlayerSetAnim calls its typed function ow_face_player_set_anim directly (C values, no guest registers) */
static inline void call_ow_facePlayerSetAnim(u32 actor) {
    ow_face_player_set_anim(G(OverworldNPCObject, actor));
}

void copy_map_group_extents(u32 obj);
/* generated wrapper: battleObject_loadMapGroupExtents_80A7514 calls its typed function copy_map_group_extents directly (C values, no guest registers) */
static inline void call_sub_80A7514(u32 obj) {
    copy_map_group_extents(obj);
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
 * battle object. It refreshes the panel-match flag, advances the step counter and
 * animation when the object lands on a matching panel, then moves the object along its
 * current axis by the AI-selected step, clamped to its limits. */

#define BEAST_MOVE_MODE        5     /* u8: 0 = +X, 1 = +Y, 2 = -X, 3 or more = -Y */
#define BEAST_STEP_COUNT       6     /* u8: steps taken on matching panels */
#define BEAST_ANIM_VARIANT     7     /* u8: set when steps >= 3 and on a valid panel */
#define BEAST_POS_X            0x0C  /* s32: X position (also the sub-struct passed to cameraProjectObject_8003694) */
#define BEAST_POS_Y            0x10  /* s32: Y position */
#define BEAST_LIMIT_X          0x18  /* s32: X limit (max when moving +X, min when moving -X) */
#define BEAST_LIMIT_Y          0x1C  /* s32: Y limit (max when moving +Y, min when moving -Y) */
#define BEAST_STEPS_FOR_VARIANT 3

/* Sets the anim-variant flag: on when the object is on a valid panel and has taken
 * enough steps. */
static void beast_update_anim_variant(AIData *obj) {
    u8 variant = 0;
    if (call_sub_8003694((u32)(uintptr_t)obj + BEAST_POS_X) != 0 &&
        (u32)obj->BButton >= BEAST_STEPS_FOR_VARIANT)
        variant = 1;
    obj->BPwrAtk = variant;
}

/* Called when the object sits on a matching panel: count the step and play the
 * matching animation. A variant-1 object also resets its step counter. */
static void beast_on_panel_match(AIData *obj) {
    u8 steps = (u32)obj->BButton + 1;
    obj->BButton = steps;

    if (obj->BPwrAtk == 0) {
        call_ow_facePlayerSetAnim((u32)(uintptr_t)obj);
        call_sub_80A7514((u32)(uintptr_t)obj);
    } else {
        call_ow_setAnimFromDirTable((u32)(uintptr_t)obj);
        call_sub_80A7514((u32)(uintptr_t)obj);
        obj->BButton = 0;
    }
}

/* Moves the object along its axis by aiStep. Forward moves stop at the upper limit,
 * backward moves stop at the lower limit. */
static void beast_advance_position(u32 obj, s32 aiStep) {
    u8 mode = LD8(obj + BEAST_MOVE_MODE);
    s32 limitX = LD32(obj + BEAST_LIMIT_X);
    s32 limitY = LD32(obj + BEAST_LIMIT_Y);

    if (mode == 0) {                       /* +X, clamp to max */
        s32 x = LD32(obj + BEAST_POS_X) + aiStep;
        if (x >= limitX)
            x = limitX;
        ST32(obj + BEAST_POS_X, x);
    } else if (mode == 1) {                /* +Y, clamp to max */
        s32 y = LD32(obj + BEAST_POS_Y) + aiStep;
        if (y >= limitY)
            y = limitY;
        ST32(obj + BEAST_POS_Y, y);
    } else if (mode == 2) {                /* -X, clamp to min */
        s32 x = LD32(obj + BEAST_POS_X) - aiStep;
        if (x <= limitX)
            x = limitX;
        ST32(obj + BEAST_POS_X, x);
    } else {                               /* -Y, clamp to min */
        s32 y = LD32(obj + BEAST_POS_Y) - aiStep;
        if (y <= limitY)
            y = limitY;
        ST32(obj + BEAST_POS_Y, y);
    }
}

void beast_step_update(AIData *obj) {
    beast_update_anim_variant(obj);

    if (call_battleObject_checkPanelMatch_80A743C((u32)(uintptr_t)obj) == 1)
        beast_on_panel_match(obj);

    s32 aiStep = call_battle_ai_selectAIPtrFromTable_80A7590(obj);
    beast_advance_position((u32)(uintptr_t)obj, aiStep);
}

/* r5 is read-only here, and r6 is restored by the original's pop, so the adapter
 * leaves both registers as they are. */
Next battleObject_beastStepUpdate_80A73A0(void) {
    beast_step_update(G(AIData, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_checkPanelMatch_80A743C ── */
/* Returns 1 when the object's two stored position pairs match
 * (words at +0x18/+0x0C and +0x1C/+0x10), else 0. */
u32 battleObject_panelsMatch(u32 obj) {
    /* First pair: +0x18 vs +0x0C */
    if (LD32(obj + 0x18) != LD32(obj + 0x0C))
        return 0;
    /* Second pair: +0x1C vs +0x10 */
    if (LD32(obj + 0x1C) != LD32(obj + 0x10))
        return 0;
    return 1;
}

/* battleObject_checkPanelMatch_80A743C: r5 = battle object -> r0 = 1 if panels match, else 0 */
Next battleObject_checkPanelMatch_80A743C(void) {
    R0 = battleObject_panelsMatch(R5);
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

u32 map_dir_anim_table_entry(OverworldNPCObject *overworld_object_addr);
/* generated wrapper: ow_getMapDirAnimTableEntry calls its typed function map_dir_anim_table_entry directly (C values, no guest registers) */
static inline u32 call_ow_getMapDirAnimTableEntry(OverworldNPCObject *overworld_object_addr) {
    return map_dir_anim_table_entry(overworld_object_addr);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_facePlayerSetAnim(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_ow_facePlayerSetAnim;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_facePlayerSetAnim call_sprite_loadAnimationData_ow_facePlayerSetAnim(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_facePlayerSetAnim){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_facePlayerSetAnim(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

/* Animation table entries are (animation index, facing) byte pairs. An animation index
 * of 0xFF marks an entry to skip. The table holds 4 pairs, so the slot wraps from 7 to 0. */
#define OW_ANIM_SKIP_ENTRY   0xFF
#define OW_ANIM_LAST_SLOT    7

/* Turn the object to face the player and switch to the matching animation.
 * Only the animation is changed if it differs from the current one. */
void ow_face_player_set_anim(OverworldNPCObject *actor) {
    /* Direction from this object to the player, reduced to an octant. */
    call_ReadOWPlayerObjectCoords_result_ow_facePlayerSetAnim player = call_ReadOWPlayerObjectCoords_ow_facePlayerSetAnim();
    u32 dx = player.x - LD32((u32)(uintptr_t)actor + 0xC);
    u32 dy = player.y - LD32((u32)(uintptr_t)actor + 0x10);
    u32 octant = call_battle_calcAngleOctant_800118A_ow_facePlayerSetAnim(dx, dy);

    /* Octant 0 keeps the object's current direction; otherwise it maps to octant - 1. */
    u32 dir_index;
    if (octant == 0)
        dir_index = actor->MovementDistance;
    else
        dir_index = octant - 1;
    u32 slot = dir_index << 1;

    u32 table = call_ow_getMapDirAnimTableEntry(actor);
    u32 table_base = table;

    /* Read (animation, facing) pairs from the slot until a usable entry is found. */
    u32 anim;
    u32 facing;
    do {
        anim = LD8(table_base + slot);
        slot++;
        facing = LD8(table_base + slot);
        if (slot == OW_ANIM_LAST_SLOT)
            slot = 0;
        else
            slot++;
    } while (anim == OW_ANIM_SKIP_ENTRY);

    actor->NextX = facing;

    /* Only reload the sprite when the animation actually changes. */
    if (anim == actor->MovementDistance)
        return;
    call_sprite_setAnimation_ow_facePlayerSetAnim(anim, (u32)(uintptr_t)actor);
    call_sprite_loadAnimationData_ow_facePlayerSetAnim((u32)(uintptr_t)actor);
    call_sprite_noShadow_ow_facePlayerSetAnim((u32)(uintptr_t)actor);
    actor->MovementDistance = anim;
}

/* sub_80A7454 (ow_facePlayerSetAnim): r5 = object pointer; no results, r5 unchanged. */
Next ow_facePlayerSetAnim(void) {
    ow_face_player_set_anim(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_setAnimFromDirTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 map_dir_anim_table_entry(OverworldNPCObject *overworld_object_addr);
/* generated wrapper: ow_getMapDirAnimTableEntry calls its typed function map_dir_anim_table_entry directly (C values, no guest registers) */
static inline u32 call_ow_getMapDirAnimTableEntry_ow_setAnimFromDirTable(OverworldNPCObject *overworld_object_addr) {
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
static inline void call_sprite_setAnimation_ow_setAnimFromDirTable(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_ow_setAnimFromDirTable;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_setAnimFromDirTable call_sprite_loadAnimationData_ow_setAnimFromDirTable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_setAnimFromDirTable){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_setAnimFromDirTable(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

/* Overworld object fields */
#define OW_OBJ_ANIMATION      0x05
#define OW_OBJ_X              0x0C
#define OW_OBJ_Y              0x10
#define OW_OBJ_DIR_ANIM_PARAM 0x30

/* The direction table holds 4 pairs of { animation, parameter } bytes. */
#define DIR_ANIM_NONE        0xFF
#define DIR_ANIM_LAST_BYTE   7

/* Choose the object's next animation from the map's direction table, indexed by
 * its current animation. An empty entry means "pick by where the player is". */
void set_anim_from_dir_table(OverworldNPCObject *object) {
    u32 current = object->MovementDistance;
    u32 table = call_ow_getMapDirAnimTableEntry_ow_setAnimFromDirTable(object);
    u32 animation = LD8(table + current * 2);
    u32 param = LD8(table + current * 2 + 1);

    if (animation == DIR_ANIM_NONE) {
        call_ReadOWPlayerObjectCoords_result_ow_setAnimFromDirTable player = call_ReadOWPlayerObjectCoords_ow_setAnimFromDirTable();
        u32 dx = player.x - LD32((u32)(uintptr_t)object + OW_OBJ_X);
        u32 dy = player.y - LD32((u32)(uintptr_t)object + OW_OBJ_Y);
        u32 octant = call_battle_calcAngleOctant_800118A_ow_setAnimFromDirTable(dx, dy);
        u32 entry;
        u32 offset;

        if (octant == 0)
            entry = current + 1;
        else if ((s32)octant < 4)
            entry = octant;
        else
            entry = 0;

        /* search from that entry, wrapping around, for one that has an animation */
        offset = entry * 2;
        do {
            animation = LD8(table + offset);
            offset++;
            param = LD8(table + offset);
            if (offset == DIR_ANIM_LAST_BYTE)
                offset = 0;
            else
                offset++;
        } while (animation == DIR_ANIM_NONE);
    }

    object->NextX = param;

    /* restart the sprite only if the animation changes */
    if (animation != object->MovementDistance) {
        call_sprite_setAnimation_ow_setAnimFromDirTable(animation, (u32)(uintptr_t)object);
        call_sprite_loadAnimationData_ow_setAnimFromDirTable((u32)(uintptr_t)object);
        call_sprite_noShadow_ow_setAnimFromDirTable((u32)(uintptr_t)object);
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
u32 map_group_table_entry(u32 object, Toolkit *toolkit_addr);
/* generated wrapper: get_mapGroupTableEntry calls its typed function map_group_table_entry directly (C values, no guest registers) */
static inline u32 call_get_mapGroupTableEntry(u32 object) {
    return map_group_table_entry(object, G(Toolkit, A_eToolkit));
}

/* Copies the two halfwords of this object's map group table entry into its
 * 0x18 and 0x1C fields, each shifted up to the top 16 bits of a word.
 * The original calls get_mapGroupTableEntry(obj) and reads the entry at r0. */
void copy_map_group_extents(u32 obj) {
    u32 entry = call_get_mapGroupTableEntry(obj);

    u32 first_half  = LD16(entry) << 16;
    u32 second_half = LD16(entry + 2) << 16;

    ST32(obj + 0x18, first_half);
    ST32(obj + 0x1C, second_half);
}

/* battleObject_loadMapGroupExtents_80A7514(r5 = object) -> nothing */
Next battleObject_loadMapGroupExtents_80A7514(void) {
    copy_map_group_extents(R5);
    RETURN_TO_CALLER();
}

/* ── ow_getMapDirAnimTableEntry ── */
/* Pick the direction-animation table row for the overworld object.
 * Map group 0x81 uses the animation set stored in the game state at
 * oGameState_MapNumber (byte 5); every other group uses set 3. Returns the
 * animation table entry (pointer table word) plus the object's offset at
 * oOverworldNPCObject_NextX (+0x30), scaled by 8. */
u32 map_dir_anim_table_entry(OverworldNPCObject *overworld_object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;

    u32 anim_set;
    if (map_group == MAP_GROUP_BEAST_OUT)
        anim_set = game_state->MapNumber;
    else
        anim_set = 3;

    u32 table_entry = off_80A754C[anim_set];
    u32 object_offset = overworld_object->NextX;
    return (object_offset << 3) + table_entry;
}

/* ow_getMapDirAnimTableEntry(r5 = object) -> r0
 * The toolkit is always A_eToolkit and r4 is preserved, so neither is written here. */
Next ow_getMapDirAnimTableEntry(void) {
    R0 = map_dir_anim_table_entry(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── get_mapGroupTableEntry ── */
/* Map-group table lookup. The table is chosen by the current map group
 * (group 0x81 uses a per-state index byte, other groups use index 3).
 * The entry is then offset by the object's word at +0x30, scaled by 4. */
u32 map_group_table_entry(u32 object, Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 table_index;
    u32 table;
    u32 object_offset;

    if (map_group == MAP_GROUP_BEAST_OUT)
        table_index = game_state->MapNumber;
    else
        table_index = 3;

    table = off_80A7580[table_index];
    object_offset = LD32(object + 0x30);
    return (object_offset << 2) + table;
}

/* get_mapGroupTableEntry(r5 = object, r10 = toolkit) -> r0 */
Next get_mapGroupTableEntry(void) {
    R0 = map_group_table_entry(R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_ai_selectAIPtrFromTable_80A7590 ── */
/* Look up the AI pointer for the battle object's AI index in the table at
 * byte_8140C60, store it in the object's AI pointer field, and return it.
 * The word at 0x080A75A0 is the table's base pointer (&byte_8140C60). */
u32 select_ai_ptr_from_table(AIData *battle_obj) {
    u32 table_index = LD32((uintptr_t)battle_obj + oAIData_TimeStopMirrorHeld); /* AI index */
    u32 table_base = LD32(0x080A75A0);
    u32 ai_ptr = LD32(table_base + (table_index << 2));
    ST32((uintptr_t)battle_obj + oAIData_JoypadReleased, ai_ptr); /* AI pointer slot */
    return ai_ptr;
}

/* battle_ai_selectAIPtrFromTable_80A7590(r5 = battle object) -> r0 = AI pointer */
Next battle_ai_selectAIPtrFromTable_80A7590(void) {
    R0 = select_ai_ptr_from_table(G(AIData, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_lookupBeastOutRow_80A75A4 ── */
/* Map group 0x81 picks the table slot by map number; every other group uses slot 3.
 * Returns that slot's table entry, advanced by 8 bytes per row of the object. */
u32 lookup_map_table_entry(BattleObject *entity) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 slot;

    if (game_state->MapGroup == MAP_GROUP_BEAST_OUT)
        slot = game_state->MapNumber;
    else
        slot = 3;

    const u32 *table = off_80A75CC;
    u32 base = table[slot];
    u32 row_offset = entity->Param1 * 8;   /* the object's row byte */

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
void event_5F1_trigger(OverworldMapObject *obj, u32 state) {
    if (!call_TestEventFlagFromImmediate_owMapObject_event5F1Trigger_80A75DC(EVENT_5F1_HI, EVENT_5F1_LO))
        return;                                   /* already set */

    call_ReadOWPlayerObjectCoords_result_owMapObject_event5F1Trigger_80A75DC player = call_ReadOWPlayerObjectCoords_owMapObject_event5F1Trigger_80A75DC();

    if (player.z == 0) {
        /* Player coordinates valid: is the player within the box around the object? */
        u32 hit = call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_event5F1Trigger_80A75DC(
            (u32)obj->X, (u32)obj->Y,
            player.x, player.y, TRIGGER_BOX_SIZE_owMapObject_event5F1Trigger_80A75DC);
        if (hit == 1 && LD32(state + STATE_ACTIVE_FLAG) == 0) {
            fire_event_5F1(obj);
            return;
        }
    }

    /* Otherwise check the object against the area stored in the state block. */
    u32 x = (u32)obj->X;
    u32 y = (u32)obj->Y;
    if (LD32(state + STATE_ACTIVE_FLAG) != 0)
        return;
    u32 areaX = LD32(state + STATE_AREA_X);
    u32 areaY = LD32(state + STATE_AREA_Y);
    if (call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_event5F1Trigger_80A75DC(x, y, areaX, areaY, TRIGGER_BOX_SIZE_owMapObject_event5F1Trigger_80A75DC) == 1)
        fire_event_5F1(obj);
}

/* owMapObject_event5F1Trigger_80A75DC(r5 = map object, r6 = state block)
 * r4 is preserved (the original pushes and pops it). */
Next owMapObject_event5F1Trigger_80A75DC(void) {
    u32 saved_r4 = R4;
    event_5F1_trigger(G(OverworldMapObject, R5), R6);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── req_stepBoardCutsceneAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_req_stepBoardCutsceneAnim(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_req_stepBoardCutsceneAnim;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_req_stepBoardCutsceneAnim call_sprite_loadAnimationData_req_stepBoardCutsceneAnim(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_req_stepBoardCutsceneAnim){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_req_stepBoardCutsceneAnim(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_req_stepBoardCutsceneAnim(u32 object) {
    return read_sprite_frame_params(G(ObjectHeader, object)).attr_flags;
}

typedef struct { u32 r4, r5, r10; } call_PlaySoundEffect_result_req_stepBoardCutsceneAnim;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_req_stepBoardCutsceneAnim call_PlaySoundEffect_req_stepBoardCutsceneAnim(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_req_stepBoardCutsceneAnim){ R4, R5, R10 };
}

typedef struct { u32 r5, r6, r10; } call_object_playDelayedSfx_result;
/* register form: generated wrapper: object_playDelayedSfx has no typed C interface yet */
static inline call_object_playDelayedSfx_result call_object_playDelayedSfx(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(object_playDelayedSfx);
    return (call_object_playDelayedSfx_result){ R5, R6, R10 };
}

typedef struct { u32 r4, r5; } call_reqBBS_clearFlag_8140A0C_result;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result call_reqBBS_clearFlag_8140A0C_req_stepBoardCutsceneAnim(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result){ R4, R5 };
}

/* register form: generated wrapper: sub_80A7398 has no typed C interface yet */
static inline void call_sub_80A7398(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80A7398);
}

/* req_stepBoardCutsceneAnim, one step per call.
 * obj: the animated object (r5), ctx: the cutscene context (r6), r2: the caller's r2 on entry.
 * The object's step counter is at obj+9. The original pops r4-r7 on return, so the
 * adapter leaves r5, r6 and r10 as they were on entry. The callees preserve r4, so the
 * original's r4 after any call is the step value read at entry; the code uses that local. */
static void step_board_cutscene_anim(u32 obj, u32 ctx, u32 r2) {
    u32 step = LD8(obj + 9);

    if (step == 0) {
        /* Start the cutscene pose: animation (obj+5) + 10. */
        call_sprite_setAnimation_req_stepBoardCutsceneAnim(LD8(obj + 5) + 0xA, obj);
        call_sprite_loadAnimationData_result_req_stepBoardCutsceneAnim load = call_sprite_loadAnimationData_req_stepBoardCutsceneAnim(obj);
        obj = load.r5;
        call_sprite_noShadow_req_stepBoardCutsceneAnim(obj);
        ST8(obj + 9, step + 1);
        return;
    }

    if (step == 1) {
        /* Wait until the current frame reports its flag (bit 0x80), then advance. */
        u32 frame = call_sprite_getFrameParameters_req_stepBoardCutsceneAnim(obj);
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

        call_sprite_setAnimation_req_stepBoardCutsceneAnim(9, obj);
        call_sprite_loadAnimationData_result_req_stepBoardCutsceneAnim load = call_sprite_loadAnimationData_req_stepBoardCutsceneAnim(obj);
        obj = load.r5;
        call_sprite_noShadow_req_stepBoardCutsceneAnim(obj);
        call_PlaySoundEffect_result_req_stepBoardCutsceneAnim sound = call_PlaySoundEffect_req_stepBoardCutsceneAnim(0xE1, load.r2);
        obj = sound.r5;
        ST8(obj + 9, step + 1);
        return;
    }

    /* Final step: start the delayed sfx, wait for the frame flag, then hand off. */
    ST8(ctx + 7, 3);
    call_object_playDelayedSfx_result delayed = call_object_playDelayedSfx(r2, obj);
    obj = delayed.r5;
    ctx = delayed.r6;

    u32 frame = call_sprite_getFrameParameters_req_stepBoardCutsceneAnim(obj);
    if ((frame & 0x80) == 0)
        return;

    ST8(ctx + 5, 3);
    call_reqBBS_clearFlag_8140A0C_result cleared = call_reqBBS_clearFlag_8140A0C_req_stepBoardCutsceneAnim();
    obj = cleared.r5;
    ST8(obj + 9, 0);
    ST32(obj + 0x24, 0);
    ST8(ctx + 9, 2);
    call_sub_80A7398(obj);
}

/* req_stepBoardCutsceneAnim: r5 = object, r6 = context, r2 = entry value (r10 is the toolkit). */
Next req_stepBoardCutsceneAnim(void) {
    step_board_cutscene_anim(R5, R6, R2);
    RETURN_TO_CALLER();
}

/* ── object_playDelayedSfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r10; } call_PlaySoundEffect_result_object_playDelayedSfx;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_playDelayedSfx call_PlaySoundEffect_object_playDelayedSfx(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_playDelayedSfx){ R5, R10 };
}

/* object_playDelayedSfx: counts down an object's delayed-sound timer (+0x34).
 * When the timer is 1, plays sound 0xE2 and then stores the decremented value
 * through the r5 that PlaySoundEffect returns. Otherwise it decrements the
 * timer in place. The object pointer is returned unchanged, since the original
 * pops r5 on exit.
 *
 * On the play path the original stores (r0 after the call) - 1. The snapshot
 * shows r0 still holds SFX_DELAYED_PLAY across the call, so the stored value
 * is SFX_DELAYED_PLAY - 1 (0xE1). */
#define DELAYED_SFX_COUNTDOWN 0x34
#define SFX_DELAYED_PLAY      0xE2

static u32 tick_delayed_sfx(u32 object, u32 sfx_arg) {
    u32 countdown = LD32(object + DELAYED_SFX_COUNTDOWN);

    if (countdown == 0)
        return object;

    if (countdown == 1) {
        /* The store goes through the r5 that PlaySoundEffect returns. */
        call_PlaySoundEffect_result_object_playDelayedSfx sfx = call_PlaySoundEffect_object_playDelayedSfx(SFX_DELAYED_PLAY, sfx_arg);
        ST32(sfx.r5 + DELAYED_SFX_COUNTDOWN, SFX_DELAYED_PLAY - 1);
    } else {
        ST32(object + DELAYED_SFX_COUNTDOWN, countdown - 1);
    }
    return object;
}

/* object_playDelayedSfx(r2 = sfx arg, r5 = object) -> r5 (unchanged), r6, r10 */
Next object_playDelayedSfx(void) {
    R5 = tick_delayed_sfx(R5, R2);
    RETURN_TO_CALLER();
}

/* ── battle_beastsp_setAITemplateStats_80A775C ── */
/* Byte and word fields of the per-fighter AI template buffer at A_byte_2000EC0.
 * The buffer has no named struct in the symbols, so its offsets are defined here. */
#define AI_TPL_SLOT_BYTE_1A   0x1A  /* byte, indexed by slot */
#define AI_TPL_SLOT_BYTE_1D   0x1D  /* byte, indexed by slot */
#define AI_TPL_SLOT_BYTE_20   0x20  /* byte, indexed by slot */
#define AI_TPL_SLOT_BYTE_23   0x23  /* byte, indexed by slot */
#define AI_TPL_INDEX_BYTE_26  0x26  /* byte, indexed by combined index */
#define AI_TPL_WORD_TABLE_2C  0x2C  /* word table, 4 bytes per index */
#define AI_TPL_WORD_TABLE_44  0x44  /* word table, 4 bytes per index */

/* Copy one AI template's stats into the per-fighter template buffer at A_byte_2000EC0.
 * src: AI data record of the battle object; tmpl: AI template. */
void store_ai_template_stats(AIData *src, AIData *tmpl) {
    u32 table = A_byte_2000EC0;
    u32 slot = src->NaviBonusIndex;
    u32 index = tmpl->SelfDestructTurnCounter + slot;

    ST8(table + AI_TPL_SLOT_BYTE_1A + slot, LD32((u32)(uintptr_t)src + oAIData_TimeStopMirrorHeld));
    ST8(table + AI_TPL_SLOT_BYTE_1D + slot, src->APwrAtk);
    ST8(table + AI_TPL_SLOT_BYTE_20 + slot, src->BButton);
    ST8(table + AI_TPL_SLOT_BYTE_23 + slot, LD32((u32)(uintptr_t)src + oAIData_JoypadFrozen));
    ST8(table + AI_TPL_INDEX_BYTE_26 + index, LD32((u32)(uintptr_t)src + oAIData_JoypadPressed));

    /* Word-sized entries are indexed by 4 bytes per index. */
    index <<= 2;
    ST32(table + AI_TPL_WORD_TABLE_2C + index, LD32((u32)(uintptr_t)src + oAIData_AiDifficultyTier));
    ST32(table + AI_TPL_WORD_TABLE_44 + index, LD32((u32)(uintptr_t)src + oAIData_CounterHealDamage));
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
static inline call_sprite_load_result_sprite_setupObjectSprite call_sprite_load_sprite_setupObjectSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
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
static inline void call_sprite_setPriority_8002E14_sprite_setupObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_setupObjectSprite;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_setupObjectSprite call_sprite_update_sprite_setupObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_setupObjectSprite){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_setupObjectSprite: flag the object, load its sprite graphics, animation,
 * palette and priority, then refresh the sprite. obj is the object pointer, which
 * the original keeps in r5 for the whole routine. */
static void setup_object_sprite_sprite_setupObjectSprite(OverworldMapObject *obj) {
    /* Mark the object as active (state 3). */
    obj->Flags = 3;

    /* Load the sprite graphics, using the object's byte at +7 as the third argument. */
    call_sprite_load_sprite_setupObjectSprite(0x80, 0x1C, obj->Param4, (u32)(uintptr_t)obj);

    /* Select the animation stored at +4. */
    call_sprite_setAnimation_sprite_setupObjectSprite(obj->Param1, (u32)(uintptr_t)obj);
    call_sprite_loadAnimationData_sprite_setupObjectSprite((u32)(uintptr_t)obj);

    /* This sprite has no shadow. */
    call_sprite_noShadow_sprite_setupObjectSprite((u32)(uintptr_t)obj);

    /* Apply the palette at +5 and the priority at +6. */
    call_sprite_setPalette_sprite_setupObjectSprite(obj->Param2, (u32)(uintptr_t)obj);
    call_sprite_setPriority_8002E14_sprite_setupObjectSprite(obj->Param3, (u32)(uintptr_t)obj);

    /* Mark setup as complete (state 4), then refresh the sprite. */
    obj->CurState = 4;
    call_sprite_update_sprite_setupObjectSprite((u32)(uintptr_t)obj);
}

/* sprite_setupObjectSprite: no results of its own; the last callee's registers remain. */
Next sprite_setupObjectSprite(void) {
    setup_object_sprite_sprite_setupObjectSprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_tickAnimationWithEndEvent_80A77FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 frameParameters;
} call_sprite_getFrameParameters_result_sub_80A77FC;

/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_80A77FC call_sprite_getFrameParameters_sub_80A77FC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_80A77FC){ R0 };
}

typedef struct {
    u32 updateResult, updateParameter, frameData, frameAttribute;
    u32 savedContext, object;
    bool z, n, c, v;
} call_sprite_update_result_sub_80A77FC;

/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80A77FC call_sprite_update_sub_80A77FC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_80A77FC){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    FRAME_FLAG_ANIMATION_END = 0x80,
    SPRITE_EVENT_ANIMATION_END = 8
};

/* Signal the end of the animation cycle before updating the sprite. */
static void tick_animation_with_end_event(BattleObject *obj, u32 objectAddress)
{
    u32 frameParameters =
        call_sprite_getFrameParameters_sub_80A77FC(objectAddress).frameParameters;

    if (frameParameters & FRAME_FLAG_ANIMATION_END)
        obj->CurState_CurAction = SPRITE_EVENT_ANIMATION_END;

    call_sprite_update_sub_80A77FC(objectAddress);
}

Next sprite_tickAnimationWithEndEvent_80A77FC(void)
{
    tick_animation_with_end_event(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_freeMapObject;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_freeMapObject call_FreeOverworldMapObject_ow_freeMapObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_freeMapObject){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frees the overworld map object whose handle is in r5. This is a tail call to
 * FreeOverworldMapObject: r2 and r5 are whatever that callee leaves behind, and
 * the wrapper call already sets them, so nothing is copied here. */
static void free_overworld_map_object_ow_freeMapObject(u32 map_object) {
    call_FreeOverworldMapObject_ow_freeMapObject(map_object);
}

/* ow_freeMapObject(r5 = map object) -> r2, r5 as left by FreeOverworldMapObject */
Next ow_freeMapObject(void) {
    free_overworld_map_object_ow_freeMapObject(R5);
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
typedef struct { u32 result; u32 object; } call_sprite_load_result_sprite_setupBeastOutFalzar;
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline call_sprite_load_result_sprite_setupBeastOutFalzar call_sprite_load_sprite_setupBeastOutFalzar(u32 flags2, u32 category, u32 index, u32 object) {
    u32 result = load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
    return (call_sprite_load_result_sprite_setupBeastOutFalzar){ result, object };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_setupBeastOutFalzar(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sprite_setupBeastOutFalzar;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_setupBeastOutFalzar call_sprite_loadAnimationData_sprite_setupBeastOutFalzar(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_setupBeastOutFalzar){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_setupBeastOutFalzar(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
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
typedef struct {
    u32 r2, r4, r5, r6;
} BeastOutFalzarResult;

/* Set up a Beast Out Falzar sprite at the given sprite state block.
 * Loads the sprite graphics, sets the default animation and palette,
 * disables the shadow, and finishes the Beast Out sprite setup. */
static BeastOutFalzarResult setup_beast_out_falzar(u32 sprite) {
    /* Mark the sprite state as Beast Out (3). */
    ST8(sprite, 3);

    /* Load the sprite graphics; the call returns the updated block pointer. */
    call_sprite_load_result_sprite_setupBeastOutFalzar loaded = call_sprite_load_sprite_setupBeastOutFalzar(0x80, 0x1C, 0x47, sprite);
    sprite = loaded.object;

    /* Keep the animation id stored at +4, and copy the loaded value to +5. */
    u32 anim_id = LD8(sprite + 4);
    ST8(sprite + 5, loaded.result);
    call_sprite_setAnimation_sprite_setupBeastOutFalzar(anim_id, sprite);

    /* Load animation data and turn off the shadow. */
    call_sprite_loadAnimationData_result_sprite_setupBeastOutFalzar anim = call_sprite_loadAnimationData_sprite_setupBeastOutFalzar(sprite);
    sprite = anim.r5;
    call_sprite_noShadow_sprite_setupBeastOutFalzar(sprite);

    /* Use palette 0, then mark the sprite state as 4 at +8. */
    call_sprite_setPalette_sprite_setupBeastOutFalzar(0, sprite);
    ST8(sprite + 8, 4);

    /* Finish the Beast Out sprite setup and return its registers. */
    call_sprite_setupBeastOutSprite_80A786C_result beast =
        call_sprite_setupBeastOutSprite_80A786C(sprite);
    BeastOutFalzarResult result = { beast.r2, beast.r4, beast.r5, beast.r6 };
    return result;
}

/* sprite_setupBeastOutFalzar: r5 = sprite state block -> r2 r4 r5 r6 */
Next sprite_setupBeastOutFalzar(void) {
    BeastOutFalzarResult res = setup_beast_out_falzar(R5);
    R2 = res.r2;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── sprite_setupBeastOutSprite_80A786C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_battle_loadBeastSpDmg_809BA14_result;
/* register form: generated wrapper: battle_loadBeastSpDmg_809BA14 has no typed C interface yet */
static inline call_battle_loadBeastSpDmg_809BA14_result call_battle_loadBeastSpDmg_809BA14(void) {
    GUEST_CALL(battle_loadBeastSpDmg_809BA14);
    return (call_battle_loadBeastSpDmg_809BA14_result){ R0, R1, R2, R3, R4, R5, R6 };
}

SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
/* generated wrapper: sprite_disableAlpha calls its typed function disable_sprite_alpha directly (C values, no guest registers) */
static inline void call_sprite_disableAlpha(u32 r5) {
    disable_sprite_alpha(G(ObjectHeader, r5), r5);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_sprite_setupBeastOutSprite_80A786C;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sprite_setupBeastOutSprite_80A786C call_sprite_setPriority_8002E14_sprite_setupBeastOutSprite_80A786C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sprite_setupBeastOutSprite_80A786C){ R2 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_setupBeastOutSprite_80A786C(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r0, r4, r5; } call_sprite_loadAnimationData_result_sprite_setupBeastOutSprite_80A786C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_setupBeastOutSprite_80A786C call_sprite_loadAnimationData_sprite_setupBeastOutSprite_80A786C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_setupBeastOutSprite_80A786C){ R0, R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_setupBeastOutSprite_80A786C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_setupBeastOutSprite_80A786C call_sprite_update_sprite_setupBeastOutSprite_80A786C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_setupBeastOutSprite_80A786C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the Beast Out sprite object */
#define BEAST_SPRITE_FLAGS      0x00
#define BEAST_SPRITE_ANIM       0x04
#define BEAST_SPRITE_PREV_ANIM  0x05
#define BEAST_SPRITE_X          0x0C
#define BEAST_SPRITE_Y          0x10
#define BEAST_SPRITE_Z          0x14

#define BEAST_FLAGS_HIDDEN      1
#define BEAST_FLAGS_SHOWN       3
#define BEAST_SPRITE_PRIORITY   2

/* register form: r4 is an output of this function that the later sprite calls
 * may pass through untouched, and none of their wrappers takes it as an argument,
 * so the flags value has to be placed in r4 before they run. */
static void leave_flags_in_r4(u32 flags) {
    R4 = flags;
}

/* Set up the Beast Out sprite object from the current battle data:
 * position, animation, visibility, alpha and priority, then update it once. */
static void setup_beast_out_sprite(OverworldMapObject *sprite) {
    call_battle_loadBeastSpDmg_809BA14_result beast = call_battle_loadBeastSpDmg_809BA14();

    sprite->X = beast.r0;
    sprite->Y = beast.r1;
    sprite->Z = beast.r2;
    sprite->Param1 = beast.r3;

    /* kind 0 stays hidden; kinds 0 and 0x10 are drawn without alpha blending */
    u32 kind = beast.r4;
    u32 flags = (kind == 0) ? BEAST_FLAGS_HIDDEN : BEAST_FLAGS_SHOWN;
    leave_flags_in_r4(flags);
    if (kind == 0 || kind == 0x10)
        call_sprite_disableAlpha((u32)(uintptr_t)sprite);
    sprite->Flags = flags;

    call_sprite_setPriority_8002E14_sprite_setupBeastOutSprite_80A786C(BEAST_SPRITE_PRIORITY, (u32)(uintptr_t)sprite);

    /* restart the animation only if it changed */
    u32 anim = sprite->Param1;
    if (anim != sprite->Param2) {
        call_sprite_setAnimation_sprite_setupBeastOutSprite_80A786C(anim, (u32)(uintptr_t)sprite);
        /* the value recorded below is what the loader leaves in r0 */
        anim = call_sprite_loadAnimationData_sprite_setupBeastOutSprite_80A786C((u32)(uintptr_t)sprite).r0;
    }
    sprite->Param2 = anim;

    call_sprite_update_sprite_setupBeastOutSprite_80A786C((u32)(uintptr_t)sprite);
}

/* sprite_setupBeastOutSprite_80A786C(r5 = sprite object)
 * r2 and r4 are left as the sprite calls leave them. */
Next sprite_setupBeastOutSprite_80A786C(void) {
    setup_beast_out_sprite(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_freeMapObjectHandler_80A78AE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_battleObject_freeMapObjectHandler_80A78AE;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_battleObject_freeMapObjectHandler_80A78AE call_FreeOverworldMapObject_battleObject_freeMapObjectHandler_80A78AE(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_battleObject_freeMapObjectHandler_80A78AE){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free the overworld map object in r5. FreeOverworldMapObject leaves r0-r3, r5 and
 * the flags as they are, so the adapter needs no extra writes. */
static void free_map_object_handler(u32 map_object) {
    call_FreeOverworldMapObject_battleObject_freeMapObjectHandler_80A78AE(map_object);
}

/* battleObject_freeMapObjectHandler_80A78AE: 080A78AE-080A78B8 THUMB
 * inputs: r5 lr; outputs: nz c v r0 r1 r2 r3 r5 lr (as left by FreeOverworldMapObject) */
Next battleObject_freeMapObjectHandler_80A78AE(void) {
    free_map_object_handler(R5);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline u32 call_sprite_load_battle_beastSpInit(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_beastSpInit(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 animData, spriteData, object; } call_sprite_loadAnimationData_result_battle_beastSpInit;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_beastSpInit call_sprite_loadAnimationData_battle_beastSpInit(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_beastSpInit){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_beastSpInit(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 scratch1, scratch2, scratch3; } call_sprite_setPriority_8002E14_result_battle_beastSpInit;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battle_beastSpInit call_sprite_setPriority_8002E14_battle_beastSpInit(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battle_beastSpInit){ R1, R2, R3 };
}

typedef struct { u32 stepValue, toolkit, stepResult; } call_battle_beastSpStepper_80A7912_result;
/* register form: generated wrapper: battle_beastSpStepper_80A7912 has no typed C interface yet */
static inline call_battle_beastSpStepper_80A7912_result call_battle_beastSpStepper_80A7912(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_beastSpStepper_80A7912);
    return (call_battle_beastSpStepper_80A7912_result){ R2, R10, R11 };
}

enum {
    BEAST_SP_SPRITE_PRIORITY = 2, /* OAM priority given to the beast sprite */
    BEAST_SP_STATE_RUNNING = 4,   /* initial CurState of the beast object */
    BEAST_SP_LOAD_ARG_A = 0x80,   /* beast sprite load argument 0 */
    BEAST_SP_LOAD_ARG_B = 0x1C,   /* beast sprite load argument 1 */
    BEAST_SP_LOAD_ARG_C = 0x49    /* beast sprite load argument 2 */
};

/* battle_beastSpInit (080A78E0): set up a beast sprite object, load its
 * animation and priority, then hand off to the stepper. The stepper's
 * results are the function's results; the object address is returned too. */
typedef struct {
    u32 object;
    u32 stepValue;
    u32 toolkit;
    u32 stepResult;
} beast_sp_init_result;

static beast_sp_init_result beast_sp_init(BattleObject *object, BattleObject *owner) {
    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);

    /* Each sprite call can update the object it was given. */
    object = (BattleObject *)(uintptr_t)call_sprite_load_battle_beastSpInit(
        BEAST_SP_LOAD_ARG_A, BEAST_SP_LOAD_ARG_B, BEAST_SP_LOAD_ARG_C, (uintptr_t)object);
    call_sprite_setAnimation_battle_beastSpInit(owner->Type, (uintptr_t)object);
    object = (BattleObject *)(uintptr_t)call_sprite_loadAnimationData_battle_beastSpInit((uintptr_t)object).object;
    call_sprite_noShadow_battle_beastSpInit((uintptr_t)object);
    call_sprite_setPriority_8002E14_battle_beastSpInit(BEAST_SP_SPRITE_PRIORITY, (uintptr_t)object);

    object->HP = 0;
    object->CurState = BEAST_SP_STATE_RUNNING;

    call_battle_beastSpStepper_80A7912_result stepper =
        call_battle_beastSpStepper_80A7912((uintptr_t)object, (uintptr_t)owner);
    beast_sp_init_result result = { (uintptr_t)object, stepper.stepValue, stepper.toolkit, stepper.stepResult };
    return result;
}

/* battle_beastSpInit(r5 = object, r6 = owner) -> r2 r5 r10 r11 */
Next battle_beastSpInit(void) {
    beast_sp_init_result result = beast_sp_init(G(BattleObject, R5), G(BattleObject, R6));
    R5 = result.object;
    R2 = result.stepValue;
    R10 = result.toolkit;
    R11 = result.stepResult;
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

static void beastsp_stepper(u32 obj, u32 src) {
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
}

Next battle_beastSpStepper_80A7912(void) {
    beastsp_stepper(R5, R6);
    RETURN_TO_CALLER();
}

/* ── ow_objectBrightenToWhiteUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_ow_objectBrightenToWhiteUpdate(u32 color_shader, u32 header) {
    set_color_shader(color_shader, G(ObjectHeader, header));
}

typedef struct { u32 r5; } call_FreeOverworldMapObject_result_ow_objectBrightenToWhiteUpdate;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_objectBrightenToWhiteUpdate call_FreeOverworldMapObject_ow_objectBrightenToWhiteUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_objectBrightenToWhiteUpdate){ R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_ow_objectBrightenToWhiteUpdate;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_ow_objectBrightenToWhiteUpdate call_sprite_update_ow_objectBrightenToWhiteUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_ow_objectBrightenToWhiteUpdate){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Overworld map-object color fade toward white (called once per frame).
 * Uses the frame counter at +0x24 (advanced by 1 each call) to index two tables:
 * the fade step table, where 0xFF means the fade is finished and the object is freed,
 * and the level table, which gives the shader brightness. While fading, the step is
 * added to the object's accumulator at +0x14 (high half), and the shader is set to
 * the level in all three color channels. Returns sprite_update's r2. */
static u32 ow_brighten_to_white_step(u32 object) {
    u32 frame_index = LD32(object + 0x24) >> 1;
    u8 fade_step = byte_80A79B0[frame_index];

    if (fade_step != 0xFF) {
        u32 accumulator = LD32(object + 0x14);
        ST32(object + 0x14, accumulator + (fade_step << 16));

        u32 level = byte_80A79C4[frame_index];
        u32 color = level | (level << 5) | (level << 10);
        call_sprite_setColorShader_ow_objectBrightenToWhiteUpdate(color, object);
    } else {
        /* The callee returns r5; continue with that value, as the original does. */
        object = call_FreeOverworldMapObject_ow_objectBrightenToWhiteUpdate(object).r5;
    }

    ST32(object + 0x24, LD32(object + 0x24) + 1);
    return call_sprite_update_ow_objectBrightenToWhiteUpdate(object).r2;
}

/* ow_objectBrightenToWhiteUpdate(r5 = object) -> r2 */
Next ow_objectBrightenToWhiteUpdate(void) {
    R2 = ow_brighten_to_white_step(R5);
    RETURN_TO_CALLER();
}

/* ── ow_freeObjectWrapper ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_freeObjectWrapper;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_freeObjectWrapper call_FreeOverworldMapObject_ow_freeObjectWrapper(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_freeObjectWrapper){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frees the overworld map object whose handle is in r5. Nothing is computed here:
 * FreeOverworldMapObject leaves r0-r3 and the flags as its results, and the
 * wrapper call keeps them. */
static void free_overworld_map_object_ow_freeObjectWrapper(u32 objectHandle) {
    call_FreeOverworldMapObject_ow_freeObjectWrapper(objectHandle);
}

/* ow_freeObjectWrapper: 080A79D4-080A79DC, bn6f asm29.s:5350
 * Tail-forwards to FreeOverworldMapObject. Its r0-r3 and flags are the callee's,
 * and r4-r7 and lr are restored by the callee's return path. */
Next ow_freeObjectWrapper(void) {
    free_overworld_map_object_ow_freeObjectWrapper(R5);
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
static u32 start_facing_step(OverworldMapObject *sprite, u32 object, u32 step) {
    /* Face the direction given by the descriptor and load its animation */
    u32 anim = LD8(step + 1);
    ST8(object + 2, anim);

    call_sprite_setAnimation_object_startFacingStep(anim, (u32)(uintptr_t)sprite);
    call_sprite_loadAnimationData_object_startFacingStep((u32)(uintptr_t)sprite);

    /* Step offset for this direction, taken from the signed byte pair at
     * byte_80A7A38[dir*2], shifted into the high half and scaled by the
     * descriptor's step length, then offset by the sprite's position */
    u32 dir = LD8(object + 2);
    const Rec_byte_80A7A38 *entry = &byte_80A7A38[dir];
    u32 scale = LD8(step + 3);
    u32 step_dx = (u32)entry->unk_00 << 16;
    u32 step_dy = (u32)entry->unk_01 << 16;
    ST32(object + 0x1C, step_dx * scale + (u32)(u32)sprite->X);
    ST32(object + 0x20, step_dy * scale + (u32)(u32)sprite->Y);

    /* BIOS Div(0x4000, flip): the quotient seeds the object's timer and
     * 0x4000 minus the remainder becomes the Z-sort halfword */
    u32 flip = LD8(step + 2);
    u32 rem;
    u32 quotient = bios_div_rem(DIV_FIXED_POINT, flip, &rem);
    ST32(object + 0x24, quotient);
    ST16(object + 6, DIV_FIXED_POINT - rem);

    /* Remember where the step starts */
    ST32(object + 0x14, (u32)sprite->X);
    ST32(object + 0x18, (u32)sprite->Y);

    /* Refresh the object's sprite state (mode 4) */
    call_sub_80A7BA2(4, object);

    return 1;
}

/* object_startFacingStep(r5 = sprite, r6 = object, r7 = step) -> r0 = 1, NZ set */
Next object_startFacingStep(void) {
    R0 = start_facing_step(G(OverworldMapObject, R5), R6, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── camera_sineEasePanStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; bool z, n; } call_battle_isInputAllowedOrBattleBusy_80A7C58_result_camera_sineEasePanStep;
/* register form: generated wrapper: battle_isInputAllowedOrBattleBusy_80A7C58 has no typed C interface yet */
static inline call_battle_isInputAllowedOrBattleBusy_80A7C58_result_camera_sineEasePanStep call_battle_isInputAllowedOrBattleBusy_80A7C58_camera_sineEasePanStep(void) {
    GUEST_CALL(battle_isInputAllowedOrBattleBusy_80A7C58);
    return (call_battle_isInputAllowedOrBattleBusy_80A7C58_result_camera_sineEasePanStep){ R5, R6, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 add_to_byte(u8 *counter, u32 addend);
/* generated wrapper: addToByteAtR6_80A7BA2 calls its typed function add_to_byte directly (C values, no guest registers) */
static inline void call_sub_80A7BA2_camera_sineEasePanStep(u32 addend, u32 counter) {
    add_to_byte(G(u8, counter), addend);
}

/* camera_sineEasePanStep: drives a sinusoidal ease-out pan for a battle object.
 *
 * Calls battle_isInputAllowedOrBattleBusy to get temporary entity/target pointers;
 * uses those for memory reads and writes, but the stack pop restores r5/r6 to
 * their entry values (so they are "preserved outputs"). Returns 0 when the motion
 * is active (or blocked) and 1 when it has completed and the object snapped to target.
 * Flags reflect the return value: mov r0, #N at the end of each path. */

typedef struct {
    u32 flag;  /* 0 or 1; adapter uses this for NZ (from mov r0, #flag) */
} camera_pan_t;

static camera_pan_t step_camera_pan(u32 entity_ptr, u32 target_ptr) {
    camera_pan_t out;

    call_battle_isInputAllowedOrBattleBusy_80A7C58_result_camera_sineEasePanStep busy =
        call_battle_isInputAllowedOrBattleBusy_80A7C58_camera_sineEasePanStep();

    /* Callee provides up-to-date working pointers (not returned to caller;
     * the pop {r4-r7} restores original r5/r6 on every exit). */
    u32 ent = busy.r5;
    u32 tgt = busy.r6;

    if (!busy.z) {
        /* Motion not active / input blocked: return 0. */
        out.flag = 0;
        return out;
    }

    /* Remaining = timer (u16) - expired threshold (u32), signed compare. */
    s32 remaining = LD16(tgt + 6) - LD32(tgt + 0x24);

    if (remaining <= 0) {
        /* Easing finished: snap to final target position and notify. */
        ST32(ent + 0xC, LD32(tgt + 0x1C));
        ST32(ent + 0x10, LD32(tgt + 0x20));
        call_sub_80A7BA2_camera_sineEasePanStep(1, tgt);
        out.flag = 1;
        return out;
    }

    /* Still easing: update timer, compute sinusoidal ease factor. */
    ST16(tgt + 6, remaining);

    /* sinTable index: (64 - remaining/256) * 2 (entries are 16-bit) */
    s32 ease = (s16)math_sinTable[(0x40u - ((u32)remaining >> 8))];

    /* Step = (target - start) >> 8 * ease, then add start back. */
    u32 step_x = ((s32)(LD32(tgt + 0x1C) - LD32(tgt + 0x14)) >> 8) * ease;
    u32 step_y = ((s32)(LD32(tgt + 0x20) - LD32(tgt + 0x18)) >> 8) * ease;

    ST32(ent + 0xC, step_x + LD32(tgt + 0x14));
    ST32(ent + 0x10, step_y + LD32(tgt + 0x18));

    out.flag = 0;
    return out;
}

/* camera_sineEasePanStep(r5=entity, r6=target, r10=busy-check arg) -> r5 r6 nz */
Next camera_sineEasePanStep(void) {
    camera_pan_t res = step_camera_pan(R5, R6);
    /* r5 and r6 are preserved (restored by pop) but listed as outputs. */
    SET_FLAGS_NZ(res.flag);
    RETURN_TO_CALLER();
}

/* ── battle_beastspDelayCountdown ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; bool z, n; } call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_beastspDelayCountdown;
/* register form: generated wrapper: battle_isInputAllowedOrBattleBusy_80A7C58 has no typed C interface yet */
static inline call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_beastspDelayCountdown call_battle_isInputAllowedOrBattleBusy_80A7C58_battle_beastspDelayCountdown(void) {
    GUEST_CALL(battle_isInputAllowedOrBattleBusy_80A7C58);
    return (call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_beastspDelayCountdown){ R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 add_to_byte(u8 *counter, u32 addend);
/* generated wrapper: addToByteAtR6_80A7BA2 calls its typed function add_to_byte directly (C values, no guest registers) */
static inline void call_addToByteAtR6_80A7BA2(u32 addend, u32 counter) {
    add_to_byte(G(u8, counter), addend);
}

/* Beast-SP delay countdown (battle_beastspDelayCountdown, 0x080A7AA4).
 * Fields of the beast-SP object (r6, after the busy check) and its
 * parameter block (r7, after the busy check). */
#define BEASTSP_PHASE_OFS     3   /* u8: 0 = idle, nonzero = counting */
#define BEASTSP_TIMER_OFS     4   /* u16: frames left in the countdown */
#define BEASTSP_PARAM_DELAY   1   /* u8 in the parameter block: starting delay */
#define BEASTSP_FOLLOW_UP     2   /* argument to addToByteAtR6 when the countdown expires */

typedef struct {
    u32 r5;        /* unchanged by this function */
    u32 r6;        /* the object pointer as it was on entry */
    u32 expired;   /* 1 if the countdown finished this call, else 0 */
} BeastspCountdownResult;

/* Ticks the countdown while input is not blocked by a busy battle state.
 * Returns expired = 1 only on the call where the countdown runs out. */
static BeastspCountdownResult beastsp_delay_countdown(u32 r5_in, u32 r6_in) {
    BeastspCountdownResult result = { r5_in, r6_in, 0 };
    call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_beastspDelayCountdown busy =
        call_battle_isInputAllowedOrBattleBusy_80A7C58_battle_beastspDelayCountdown();

    if (!busy.z)                       /* input blocked: do nothing */
        return result;

    u32 obj = busy.r6;
    u32 params = busy.r7;

    /* Idle: start a new countdown using the delay from the parameter block. */
    if (LD8(obj + BEASTSP_PHASE_OFS) == 0) {
        ST16(obj + BEASTSP_TIMER_OFS, LD8(params + BEASTSP_PARAM_DELAY));
        ST8(obj + BEASTSP_PHASE_OFS, 1);
    }

    /* Tick the timer. It expires when it was already 0 before this tick. */
    s32 timer = LD16(obj + BEASTSP_TIMER_OFS) - 1;
    ST16(obj + BEASTSP_TIMER_OFS, timer);
    if (timer >= 0)
        return result;

    /* Countdown finished: go idle and trigger the follow-up action. */
    ST8(obj + BEASTSP_PHASE_OFS, 0);
    call_addToByteAtR6_80A7BA2(BEASTSP_FOLLOW_UP, obj);
    result.expired = 1;
    return result;
}

/* Thin adapter: r5 and r6 are passed through, and the flags come from the
 * expired result (Z set when 0, clear when 1), as the original's MOVS does. */
Next battle_beastspDelayCountdown(void) {
    BeastspCountdownResult result = beastsp_delay_countdown(R5, R6);
    R5 = result.r5;
    R6 = result.r6;
    SET_FLAGS_NZ(result.expired);
    RETURN_TO_CALLER();
}

/* ── battle_beastSpStep_clearByteAndFinish_80A7AD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_byte_at(u32 address, u32 value);
/* generated wrapper: storeByteAt_r6_80A7B9E calls its typed function store_byte_at directly (C values, no guest registers) */
static inline void call_storeByteAt_r6_80A7B9E_battle_beastSpStep_clearByteAndFinish_80A7AD4(u32 value, u32 address) {
    store_byte_at(address, value);
}

/* Clear the byte at the address in r6 (value 0), then finish this sp-step with r0 = 1. */
static u32 beast_sp_step_clear_byte_and_finish(u32 r6) {
    call_storeByteAt_r6_80A7B9E_battle_beastSpStep_clearByteAndFinish_80A7AD4(0, r6);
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
u32 read_u32_unaligned(u32 addr);
/* generated wrapper: readU32Unaligned calls its typed function read_u32_unaligned directly (C values, no guest registers) */
static inline u32 call_readU32Unaligned(u32 addr) {
    return read_u32_unaligned(addr);
}

typedef struct { u32 ai_entry, offset_addr, ai_base; } call_battle_getAIDataForEnemyIndex_8142050_result_sub_80A7AE0;
/* register form: generated wrapper: battle_getAIDataForEnemyIndex_8142050 has no typed C interface yet */
static inline call_battle_getAIDataForEnemyIndex_8142050_result_sub_80A7AE0 call_battle_getAIDataForEnemyIndex_8142050_sub_80A7AE0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getAIDataForEnemyIndex_8142050);
    return (call_battle_getAIDataForEnemyIndex_8142050_result_sub_80A7AE0){ R4, R6, R7 };
}

void store_byte_at(u32 address, u32 value);
/* generated wrapper: storeByteAt_r6_80A7B9E calls its typed function store_byte_at directly (C values, no guest registers) */
static inline void call_storeByteAt_r6_80A7B9E(u32 value, u32 address) {
    store_byte_at(address, value);
}

/* Script command: read the 32-bit operand that follows the command byte, take
 * its offset from the AI data base of the enemy, and store that offset as a
 * byte at the enemy's AI offset slot. Always returns 1. */
static u32 store_enemy_ai_operand_offset(BattleObject *object, u32 script) {
    u32 operand = call_readU32Unaligned(script + 1);
    u8 enemy_index = object->Param1;
    call_battle_getAIDataForEnemyIndex_8142050_result_sub_80A7AE0 ai =
        call_battle_getAIDataForEnemyIndex_8142050_sub_80A7AE0(enemy_index);

    call_storeByteAt_r6_80A7B9E(operand - ai.ai_base, ai.offset_addr);
    return 1;
}

/* battle_aiScript_storeOperandOffset_80A7AE0(r5 = object, r7 = script pointer); r4, r6 and r7 are preserved */
Next battle_aiScript_storeOperandOffset_80A7AE0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R0 = store_enemy_ai_operand_offset(G(BattleObject, R5), R7);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_enemySprite_setupFromRecord_80A7AFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_signed_halfword(u32 addr);
/* generated wrapper: getSignedHalfword calls its typed function read_signed_halfword directly (C values, no guest registers) */
static inline u32 call_getSignedHalfword(u32 addr) {
    return read_signed_halfword(addr);
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_battle_getShiftedEnemyTableByte_81420B0_result;
/* register form: generated wrapper: battle_getShiftedEnemyTableByte_81420B0 has no typed C interface yet */
static inline call_battle_getShiftedEnemyTableByte_81420B0_result call_battle_getShiftedEnemyTableByte_81420B0(void) {
    GUEST_CALL(battle_getShiftedEnemyTableByte_81420B0);
    return (call_battle_getShiftedEnemyTableByte_81420B0_result){ R0, R4, R5, R6, R7 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A7AFA(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r3; } call_sprite_loadAnimationData_result_sub_80A7AFA;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80A7AFA call_sprite_loadAnimationData_sub_80A7AFA(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80A7AFA){ R2, R3 };
}

u32 add_to_byte(u8 *counter, u32 addend);
/* generated wrapper: addToByteAtR6_80A7BA2 calls its typed function add_to_byte directly (C values, no guest registers) */
static inline void call_addToByteAtR6_80A7BA2_sub_80A7AFA(u32 addend, u32 counter) {
    add_to_byte(G(u8, counter), addend);
}

/* Result registers of setup_enemy_sprite: r5 and r6 are restored by the original's pop. */
typedef struct {
    u32 r5;
    u32 r6;
} SpriteSetupRegs;

/* Reads three signed halfwords from the source record and stores the first two,
 * shifted into the top half-word, into the sprite. Then it stores the enemy table
 * byte, picks the animation from the third halfword, and advances the animation.
 * sprite = r5, state = r6, src = r7. Returns r5 and r6 as they were on entry.
 * The callee wrappers may change r5-r7, so the updated values are tracked locally. */
static SpriteSetupRegs setup_enemy_sprite(u32 sprite, u32 state, u32 src) {
    SpriteSetupRegs out = { sprite, state };
    call_battle_getShiftedEnemyTableByte_81420B0_result enemy;
    u32 anim_id;

    ST32(sprite + 0xC, call_getSignedHalfword(src + 1) << 16);
    ST32(sprite + 0x10, call_getSignedHalfword(src + 3) << 16);

    enemy = call_battle_getShiftedEnemyTableByte_81420B0();
    sprite = enemy.r5;
    state = enemy.r6;
    src = enemy.r7;
    ST32(sprite + 0x14, enemy.r0);

    anim_id = call_getSignedHalfword(src + 5);
    ST8(state + 2, anim_id);

    call_sprite_setAnimation_sub_80A7AFA(anim_id, sprite);
    call_sprite_loadAnimationData_sub_80A7AFA(sprite);
    call_addToByteAtR6_80A7BA2_sub_80A7AFA(7, state);

    return out;
}

/* battle_enemySprite_setupFromRecord_80A7AFA(r5 = sprite, r6 = state, r7 = source record) -> r5 r6, nz set from r0 = 1 */
Next battle_enemySprite_setupFromRecord_80A7AFA(void) {
    SpriteSetupRegs regs = setup_enemy_sprite(R5, R6, R7);
    R5 = regs.r5;
    R6 = regs.r6;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── battle_checkEnemyInAttackRangeAndTrigger_80A7B32 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; bool z, n; } call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_checkEnemyInAttackRangeAndTrigger_80A7B32;
/* register form: generated wrapper: battle_isInputAllowedOrBattleBusy_80A7C58 has no typed C interface yet */
static inline call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_checkEnemyInAttackRangeAndTrigger_80A7B32 call_battle_isInputAllowedOrBattleBusy_80A7C58_battle_checkEnemyInAttackRangeAndTrigger_80A7B32(void) {
    GUEST_CALL(battle_isInputAllowedOrBattleBusy_80A7C58);
    return (call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_checkEnemyInAttackRangeAndTrigger_80A7B32){ R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 add_to_byte(u8 *counter, u32 addend);
/* generated wrapper: addToByteAtR6_80A7BA2 calls its typed function add_to_byte directly (C values, no guest registers) */
static inline void call_addToByteAtR6_80A7BA2_battle_checkEnemyInAttackRangeAndTrigger_80A7B32(u32 addend, u32 counter) {
    add_to_byte(G(u8, counter), addend);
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
static EnemyRangeCheck battle_checkEnemyInRange(u32 entry_r5, u32 entry_r6, Toolkit *toolkit) {
    EnemyRangeCheck out = { 0, entry_r5, entry_r6 };
    call_battle_isInputAllowedOrBattleBusy_80A7C58_result_battle_checkEnemyInAttackRangeAndTrigger_80A7B32 gate =
        call_battle_isInputAllowedOrBattleBusy_80A7C58_battle_checkEnemyInAttackRangeAndTrigger_80A7B32();

    /* Input not allowed or battle busy: nothing to check. The original's second
     * bne after the loads can never be taken, since the flags are unchanged. */
    if (!gate.z)
        return out;

    u32 enemy = gate.r5;
    u32 attack = gate.r7;
    u32 trigger = gate.r6;
    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    /* Per-axis offsets in 16.16 fixed point, taken as whole pixels. */
    u32 dx = (s32)(LD32(enemy + 0x0C) - player->X) >> 16;
    u32 dy = (s32)(LD32(enemy + 0x10) - player->Y) >> 16;
    u32 dist_sq = dx * dx + dy * dy;

    u32 range = LD8(attack + 1);
    u32 threshold = 2 * range * range;

    if ((s32)dist_sq >= (s32)threshold)
        return out;

    call_addToByteAtR6_80A7BA2_battle_checkEnemyInAttackRangeAndTrigger_80A7B32(2, trigger);
    out.found = 1;
    return out;
}

/* battle_checkEnemyInAttackRangeAndTrigger_80A7B32(r5 r6 r10) -> r0, r5, r6 (r5/r6 unchanged), nz */
Next battle_checkEnemyInAttackRangeAndTrigger_80A7B32(void) {
    EnemyRangeCheck result = battle_checkEnemyInRange(R5, R6, G(Toolkit, R10));
    R0 = result.found;
    R5 = result.r5;
    R6 = result.r6;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── readU32Unaligned ── */
/* Read a little-endian u32 from a byte address that may be unaligned.
 * Bytes are loaded in order from the lowest address upward, and byte i
 * goes into bits 8*i..8*i+7 of the result. */
u32 read_u32_unaligned(u32 addr) {
    u32 value = 0;
    for (u32 i = 0; i < 4; i++) {
        value |= LD8(addr + i) << (i * 8);
    }
    return value;
}

/* readU32Unaligned(r0 = address) -> r1 */
Next readU32Unaligned(void) {
    R1 = read_u32_unaligned(R0);
    RETURN_TO_CALLER();
}

/* ── getSignedHalfword ── */
/* The address of the byte after addr. Kept as a function so the offset is not a
 * bare number inside a load: addr is a generic address with no struct behind it. */
static u32 byte_after(u32 addr) {
    return addr + 1;
}

/* Read a little-endian signed 16-bit value at addr, sign-extended to 32 bits.
 * addr holds the low byte and the byte after it holds the high byte. */
u32 read_signed_halfword(u32 addr) {
    u16 low_byte = LD8(addr);
    u16 high_byte = LD8(byte_after(addr));
    u16 halfword = low_byte | (high_byte << 8);
    return (s16)halfword;
}

/* getSignedHalfword(address) -> sign-extended halfword in the result register;
 * the address register is left unchanged. */
Next getSignedHalfword(void) {
    R1 = read_signed_halfword(R0);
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
/* Byte-size "add to memory" helper: the byte at counter is loaded, addend is
 * added to it (full 32-bit ADDS, so C/V reflect that addition), and the low
 * byte is written back. Returns the full sum, which the original leaves in
 * the result register. */
u32 add_to_byte(u8 *counter, u32 addend) {
    u32 sum = *counter + addend;
    *counter = sum;
    return sum;
}

/* addToByteAtR6_80A7BA2(r0 = addend, r6 = address of the byte) -> r1 = sum, flags from ADDS */
Next addToByteAtR6_80A7BA2(void) {
    u32 sum = add_to_byte(G(u8, R6), R0);
    R1 = sum;
    /* ADDS r1, r1, r0: recompute the operands from the exact sum so the
     * adapter can set C/V exactly as the original add did. */
    SET_FLAGS_ADD(sum - R0, R0);
    RETURN_TO_CALLER();
}

/* ── battle_checkBeastSpTrigger_80A7BC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; bool z, n; } call_battle_isInputAllowedOrBattleBusy_80A7C58_result;
/* register form: generated wrapper: battle_isInputAllowedOrBattleBusy_80A7C58 has no typed C interface yet */
static inline call_battle_isInputAllowedOrBattleBusy_80A7C58_result call_battle_isInputAllowedOrBattleBusy_80A7C58(void) {
    GUEST_CALL(battle_isInputAllowedOrBattleBusy_80A7C58);
    return (call_battle_isInputAllowedOrBattleBusy_80A7C58_result){ R5, R6, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r4, r5, r7; } call_beast_getMapGroupIdBase_result;
/* register form: generated wrapper: beast_getMapGroupIdBase has no typed C interface yet */
static inline call_beast_getMapGroupIdBase_result call_beast_getMapGroupIdBase(u32 r0) {
    R0 = r0;
    GUEST_CALL(beast_getMapGroupIdBase);
    return (call_beast_getMapGroupIdBase_result){ R0, R4, R5, R7 };
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_battle_checkBeastSpTrigger_80A7BC0(u32 flag) {
    story_flag_set(flag);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_checkBeastSpTrigger_80A7BC0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_checkBeastSpTrigger_80A7BC0 call_PlaySoundEffect_battle_checkBeastSpTrigger_80A7BC0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_checkBeastSpTrigger_80A7BC0){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r3; } call_sub_81418F0_result;
/* register form: generated wrapper: battle_sumBeastSpFlagGroups_81418F0 has no typed C interface yet */
static inline call_sub_81418F0_result call_sub_81418F0(void) {
    GUEST_CALL(battle_sumBeastSpFlagGroups_81418F0);
    return (call_sub_81418F0_result){ R3 };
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

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

/* battle_checkBeastSpTrigger_80A7BC0 – Beast-area special trigger check.
 *
 * Called with r5 = trigger object pointer, r10 = toolkit. Returns early unless
 * input is allowed and the battle is idle, the player's game-state ID matches
 * the trigger's ID, and the player is inside the trigger's bounding box.
 * On success: resolves a map group → event flag, sets it, marks the trigger
 * as fired (byte 8 ← 8), plays a sound effect, validates the AI-data flag
 * count against a version field, sets event 0x1731, and launches the Beast
 * cutscene script.
 *
 * All guest registers are maintained by the generated call wrappers.
 */
static void check_beast_sp_trigger(Toolkit *toolkit)
{
    /* 1. Precondition: input allowed and battle not busy.
     *    bne → if Z is clear (not allowed / busy), return without triggering. */
    call_battle_isInputAllowedOrBattleBusy_80A7C58_result pre
        = call_battle_isInputAllowedOrBattleBusy_80A7C58();
    if (!pre.z)
        return;

    u32 trigger = pre.r5;   /* pointer to the active trigger object */

    /* 2. Toolkit → GameState → OverworldPlayerObject. */
    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    /* 3. Game-state ID must match the trigger's target ID (offset 0x14). */
    if (LD32(trigger + 0x14) != player->Z)
        return;

    /* 4. Bounding-box check:
     *      origin = (dword_80A7C44, dword_80A7C48)    – both 0x80000
     *      half   = (dword_80A7C4C, dword_80A7C50)    – both 0x100000
     *    rel = (player_pos + origin) − trigger_pos;   need 0 ≤ rel ≤ half   */
    s32 rel_x = (s32)(player->X + dword_80A7C44)
              - (s32)LD32(trigger + 0xC);
    s32 rel_y = (s32)(player->Y + dword_80A7C48)
              - (s32)LD32(trigger + 0x10);
    if (rel_x < 0)
        return;
    if (rel_y < 0)
        return;
    if (rel_x > (s32)dword_80A7C4C)
        return;
    if (rel_y > (s32)dword_80A7C50)
        return;

    /* 5. Resolve map-group id from trigger byte id, set the event flag.
     *    The original's `mov r0, r0` is a no-op in register terms: SetEventFlag
     *    receives beast_getMapGroupIdBase's returned r0, not a constant. */
    call_beast_getMapGroupIdBase_result group_id
        = call_beast_getMapGroupIdBase(LD8(trigger + 4));
    call_SetEventFlag_battle_checkBeastSpTrigger_80A7BC0(group_id.r0);

    /* 6. Mark trigger as fired. */
    ST8(trigger + 8, 8);

    /* 7. Activation sound. The original reaches PlaySoundEffect with r2 still
     *    holding rel_x from the bounding-box check (beast_getMapGroupIdBase and
     *    SetEventFlag never touch r2), and sound_8000808 stores r0-r3 into the
     *    new task record, so the value is carried through verbatim. */
    call_PlaySoundEffect_battle_checkBeastSpTrigger_80A7BC0(SOUND_UNK_73, rel_x);

    /* 8. Validate AI-data version fields against the number of set flags. */
    call_sub_81418F0();
    u32 ai_ver
        = call_battle_getAIDataVersionFields_81418E4();

    /*    battle_getEnemyIndexFromMapGroup may touch r4, but we track
     *    the version-field value in a local, matching the original's
     *    r4 flow (mov r4, r2 before the call, preserved by getSetFlagCount). */
    u32 field_count = ai_ver;

    u32 enemy_idx
        = call_battle_getEnemyIndexFromMapGroup_8142080();

    /*    getSetFlagCount receives the enemy-index call's returned r0 (an index
     *    into the flag-group table byte_8142120), not a constant. */
    u32 set_cnt = call_getSetFlagCount(enemy_idx);
    if (set_cnt != field_count)
        return;

    /* 9. Set the cutscene event flag (0x1731) via the immediate helper. */
    call_SetEventFlagFromImmediate(0x17, 0x31);

    /* 10. Launch the Beast-area cutscene. */
    u32 final_grp
        = call_battle_getEnemyIndexFromMapGroup_8142080();
    call_StartCutscene(A_beastSpTriggerCutscene_8089DD8, final_grp);
}

/* battle_checkBeastSpTrigger_80A7BC0(r5 = trigger, r10 = toolkit, lr)
 * → r5 r6 r10 preserved */
Next battle_checkBeastSpTrigger_80A7BC0(void) {
    check_beast_sp_trigger(G(Toolkit, R10));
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
static u32 battle_input_blocked(void) {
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
    ActionRegs saved = { r4, (u32)(uintptr_t)r5, r6, r7, lr };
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
static inline void call_sprite_load_spawnBeastSpEncounterObject(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_spawnBeastSpEncounterObject(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_spawnBeastSpEncounterObject;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_spawnBeastSpEncounterObject call_sprite_loadAnimationData_spawnBeastSpEncounterObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_spawnBeastSpEncounterObject){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_spawnBeastSpEncounterObject(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_spawnBeastSpEncounterObject;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_spawnBeastSpEncounterObject call_sprite_setPriority_8002E14_spawnBeastSpEncounterObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_spawnBeastSpEncounterObject){ R1, R2 };
}

typedef struct { bool v; } call_sprite_setPalette_result_spawnBeastSpEncounterObject;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_spawnBeastSpEncounterObject call_sprite_setPalette_spawnBeastSpEncounterObject(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_spawnBeastSpEncounterObject){ OVERFLOW_FLAG() };
}

/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline void call_SpawnOverworldMapObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
}

typedef struct { u32 r2; } call_owMapObject_updateBeastSpEncounter_80A7CEA_result;
/* register form: generated wrapper: owMapObject_updateBeastSpEncounter_80A7CEA has no typed C interface yet */
static inline call_owMapObject_updateBeastSpEncounter_80A7CEA_result call_owMapObject_updateBeastSpEncounter_80A7CEA(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_updateBeastSpEncounter_80A7CEA);
    return (call_owMapObject_updateBeastSpEncounter_80A7CEA_result){ R2 };
}

/* spawnBeastSpEncounterObject: 080A7CA4-080A7CEA
 * Sets up the Beast SP encounter map object at obj: tags it, loads and configures
 * its sprite, places it on the overworld, then runs its encounter update.
 * saved_r4 is the caller's r4, which the original restores after the placement call.
 * Returns the r2 value from that update. */
static u32 spawn_beast_sp_encounter_object(u32 obj, u32 saved_r4) {
    ST8(obj, 3);                                    /* object type 3 */

    call_sprite_load_spawnBeastSpEncounterObject(0x80, 0x1C, 0x4B, obj);        /* load sprite graphics */
    call_sprite_setAnimation_spawnBeastSpEncounterObject(0, obj);
    call_sprite_loadAnimationData_spawnBeastSpEncounterObject(obj);
    call_sprite_noShadow_spawnBeastSpEncounterObject(obj);
    call_sprite_setPriority_8002E14_spawnBeastSpEncounterObject(2, obj);
    call_sprite_setPalette_spawnBeastSpEncounterObject(1, obj);

    /* Place the object at the position stored in its record (+0xC, +0x10, +0x14). */
    call_SpawnOverworldMapObject(0, LD32(obj + 0xC), LD32(obj + 0x10),
                                 LD32(obj + 0x14), 0x7A);
    /* register form: the placement call's 5th argument (0x7A) stays in r4 after the
     * wrapper returns; the original pops the saved value back, so restore it here. */
    R4 = saved_r4;

    ST8(obj + 8, 4);                                /* encounter state 4 */
    return call_owMapObject_updateBeastSpEncounter_80A7CEA(obj).r2;
}

/* spawnBeastSpEncounterObject(r5 = object, r4 = preserved) -> r2 */
Next spawnBeastSpEncounterObject(void) {
    R2 = spawn_beast_sp_encounter_object(R5, R4);
    RETURN_TO_CALLER();
}

/* ── owMapObject_updateBeastSpEncounter_80A7CEA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 object; } call_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE_result;
/* register form: generated wrapper: owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE has no typed C interface yet */
static inline call_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE_result call_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE);
    return (call_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE_result){ R5 };
}

typedef struct { u32 value0, value1, value2, value3; bool z, n, c, v; } call_sprite_update_result_owMapObject_updateBeastSpEncounter_80A7CEA;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_owMapObject_updateBeastSpEncounter_80A7CEA call_sprite_update_owMapObject_updateBeastSpEncounter_80A7CEA(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_owMapObject_updateBeastSpEncounter_80A7CEA){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Beast SP encounter update for an overworld map object.
 * First checks the object's bounds and starts the encounter if needed, then runs
 * the sprite update on the object as returned by that check.
 * The result value and the flags are whatever the sprite update leaves behind. */
static void update_beast_sp_encounter(u32 object) {
    u32 checked_object = call_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(object).object;
    call_sprite_update_owMapObject_updateBeastSpEncounter_80A7CEA(checked_object);
}

/* owMapObject_updateBeastSpEncounter_80A7CEA: object in; the result value and flags come from sprite_update */
Next owMapObject_updateBeastSpEncounter_80A7CEA(void) {
    update_beast_sp_encounter(R5);
    RETURN_TO_CALLER();
}

/* ── ow_releaseMapObjectCallback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_releaseMapObjectCallback;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_releaseMapObjectCallback call_FreeOverworldMapObject_ow_releaseMapObjectCallback(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_releaseMapObjectCallback){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free the overworld map object in r5. The callee's results (r0-r3 and the
 * flags) are left in place by the call, so nothing is recomputed here. */
static void release_map_object_ow_releaseMapObjectCallback(u32 object) {
    call_FreeOverworldMapObject_ow_releaseMapObjectCallback(object);
}

/* ow_releaseMapObjectCallback(r5 = map object). Returns to the caller with
 * r0-r3 and the flags as FreeOverworldMapObject left them. */
Next ow_releaseMapObjectCallback(void) {
    release_map_object_ow_releaseMapObjectCallback(R5);
    RETURN_TO_CALLER();
}

/* ── owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE ── */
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

u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
}

u32 get_shifted_enemy_table_byte(void);
/* generated wrapper: battle_getShiftedEnemyTableByte_81420B0 calls its typed function get_shifted_enemy_table_byte directly (C values, no guest registers) */
static inline u32 call_battle_getShiftedEnemyTableByte_81420B0_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(void) {
    return get_shifted_enemy_table_byte();
}

static u32 check_bounds_and_start_beast_sp_encounter(u32 mapObject) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;

    /* Check the inclusive encounter area centered on the map object. */
    u32 halfWidth = dword_80A7D78;
    u32 halfHeight = dword_80A7D7C;
    u32 playerX = player->X + halfWidth;
    u32 playerY = player->Y + halfHeight;
    u32 objectX = LD32(mapObject + 0x0C);
    u32 objectY = LD32(mapObject + 0x10);

    if ((s32)playerX < (s32)objectX || (s32)playerY < (s32)objectY)
        return mapObject;

    u32 width = dword_80A7D80;
    u32 height = dword_80A7D84;
    if ((s32)(playerX - objectX) > (s32)width ||
        (s32)(playerY - objectY) > (s32)height)
        return mapObject;

    /* Wait until the player is free to start the encounter. */
    if (!call_chatbox_mask_eFlags2009F38_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(0x80) ||
        !call_IsCutsceneScriptNonNull_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE() ||
        !call_owPlayer_isBusyOrCutsceneActive_809E462_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE() ||
        call_IsScreenFadeActive())
        return mapObject;

    call_SetEventFlagFromImmediate_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(0x17, 0x31); /* EVENT_1731 */

    /* Select the encounter cutscene based on the player's elevation. */
    u32 playerZ = player->Z;
    if (LD32(mapObject + 0x14) == playerZ) {
        call_StartCutscene_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(A_owBeastSpEncounterCutscene_8089E44, mapObject);
    } else if (call_battle_getShiftedEnemyTableByte_81420B0_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE() == playerZ) {
        call_StartCutscene_owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(A_owBeastSpEncounterCutsceneTwo_8089FD8, mapObject);
    }

    return mapObject;
}

Next owMapObject_checkBoundsAndStartBeastSpEncounter_80A7CFE(void) {
    R5 = check_bounds_and_start_beast_sp_encounter(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_runAIDispatchWithCurState_80A7D90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 battleObject;
    u32 actor;
} call_battleObject_getByIndex_81428C2_result;

/* register form: generated wrapper: battleObject_getByIndex_81428C2 has no typed C interface yet */
static inline call_battleObject_getByIndex_81428C2_result call_battleObject_getByIndex_81428C2(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_81428C2);
    return (call_battleObject_getByIndex_81428C2_result){ R0, R5 };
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
        handler, stateOffset, found.battleObject, found.actor);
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
static inline call_sprite_load_result_battleObject_beastSP_init_80A7DB8 call_sprite_load_battleObject_beastSP_init_80A7DB8(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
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

u32 apply_form_palette(u32 sprite, u32 work);
/* generated wrapper: sprite_applyFormPalette_80A8020 calls its typed function apply_form_palette directly (C values, no guest registers) */
static inline void call_sprite_applyFormPalette_80A8020_battleObject_beastSP_init_80A7DB8(u32 sprite, u32 work) {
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
static inline call_sprite_setPriority_8002E14_result_battleObject_beastSP_init_80A7DB8 call_sprite_setPriority_8002E14_battleObject_beastSP_init_80A7DB8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_beastSP_init_80A7DB8){ R2, R3 };
}

typedef struct { u32 r2, r10, r11; } call_battleObject_beastSP_battlerUpdate_80A7E14_result;
/* register form: generated wrapper: battleObject_beastSP_battlerUpdate_80A7E14 has no typed C interface yet */
static inline call_battleObject_beastSP_battlerUpdate_80A7E14_result call_battleObject_beastSP_battlerUpdate_80A7E14(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battleObject_beastSP_battlerUpdate_80A7E14);
    return (call_battleObject_beastSP_battlerUpdate_80A7E14_result){ R2, R10, R11 };
}

static void init_beast_sp(OverworldMapObject *object, u32 battler) {
    u32 position = (u32)(uintptr_t)object + 0x0C;

    /* Load the beast sprite with the battler's animation and form palette. */
    object->Flags = 3;
    call_sprite_load_battleObject_beastSP_init_80A7DB8(0x80, 0x1C, 0x4E, (u32)(uintptr_t)object);
    call_sprite_setAnimation_battleObject_beastSP_init_80A7DB8(LD8(battler + 3), (u32)(uintptr_t)object);
    call_sprite_loadAnimationData_battleObject_beastSP_init_80A7DB8((u32)(uintptr_t)object);
    call_sprite_noShadow_battleObject_beastSP_init_80A7DB8((u32)(uintptr_t)object);
    call_sprite_applyFormPalette_80A8020_battleObject_beastSP_init_80A7DB8((u32)(uintptr_t)object, battler);

    /* Place the sprite at the cursor and adjust its height and draw priority. */
    call_GetSoulWeaponCursorCameraCoords_result_battleObject_beastSP_init_80A7DB8 coords =
        call_GetSoulWeaponCursorCameraCoords_battleObject_beastSP_init_80A7DB8(LD16(battler + 4));
    object->X = coords.r0;
    object->Y = coords.r1;
    object->Z = 250u << 16;

    u32 height = call_checkZCoordModifiers_8031612_battleObject_beastSP_init_80A7DB8(position).r0;
    object->Z = height << 16;

    u32 priority = call_applyLayerEffectToOWObject_8035694_battleObject_beastSP_init_80A7DB8(position).r0;
    call_sprite_setPriority_8002E14_battleObject_beastSP_init_80A7DB8(priority, (u32)(uintptr_t)object);

    /* Enter the active state and run the first update immediately. */
    object->CurState = 4;
    call_battleObject_beastSP_battlerUpdate_80A7E14((u32)(uintptr_t)object, battler);
}

Next battleObject_beastSP_init_80A7DB8(void) {
    init_beast_sp(G(OverworldMapObject, R5), R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_freeOverworldMapObject_80A7E0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_battleObject_freeOverworldMapObject_80A7E0C;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_battleObject_freeOverworldMapObject_80A7E0C call_FreeOverworldMapObject_battleObject_freeOverworldMapObject_80A7E0C(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_battleObject_freeOverworldMapObject_80A7E0C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free the overworld map object for the battle object `object`.
 * The callee's r0..r3 and flags are left as they are: the original's pop does not touch them. */
static void free_overworld_map_object(u32 object) {
    call_FreeOverworldMapObject_battleObject_freeOverworldMapObject_80A7E0C(object);
}

/* battleObject_freeOverworldMapObject_80A7E0C(r5 = object) -> r0..r3, flags as set by FreeOverworldMapObject */
Next battleObject_freeOverworldMapObject_80A7E0C(void) {
    free_overworld_map_object(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSP_battlerUpdate_80A7E14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_battleObject_beastSP_battlerUpdate_80A7E14;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_beastSP_battlerUpdate_80A7E14 call_sprite_update_battleObject_beastSP_battlerUpdate_80A7E14(u32 r5) {
    R5 = r5;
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

static void update_beast_sp_battler(u32 battler, u32 state) {
    /* The action phase is a byte offset into the handler table. */
    u32 phaseOffset = LD8(state + 6);
    u32 handler = off_80A7E2C[phaseOffset / sizeof(*off_80A7E2C)];

    call_beast_sp_phase(handler, phaseOffset, battler, state);
    call_sprite_update_battleObject_beastSP_battlerUpdate_80A7E14(battler);
}

Next battleObject_beastSP_battlerUpdate_80A7E14(void) {
    update_beast_sp_battler(R5, R7);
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
static struct AIActionOut ai_dispatch_by_kind(u32 object, u32 arg7, u32 arg10) {
    u32 table_off = LD8(object + 9);               /* byte offset (0/4/8) */
    u32 handler   = LD32(A_off_80A7E60 + table_off); /* thumb code address  */

    u32 save_r4 = R4;
    u32 save_r6 = R6;

    /* Set up the registers the handler expects to find live */
    R5  = object;
    R7  = arg7;
    R10 = arg10;

    GUEST_CALL_ADDR(handler);

    /* Restore preserved registers (original's pop {r4-r7}) */
    R4 = save_r4;
    R5 = object;
    R6 = save_r6;
    R7 = arg7;

    struct AIActionOut out;
    out.r5  = object;           /* restored to the entry value */
    out.r8  = R8;
    out.r9  = R9;
    out.r10 = R10;
    out.r11 = R11;
    out.r12 = R12;
    return out;
}

/* battle_dispatchAIActionByAction_80A7E4C(r5 = object, r7, r10) -> r5, r8-r12 */
Next battle_dispatchAIActionByAction_80A7E4C(void) {
    struct AIActionOut out = ai_dispatch_by_kind(R5, R7, R10);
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
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_animWaitStep(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r1, r2, r3, r4, r5; } call_sprite_loadAnimationData_result_ow_animWaitStep;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_animWaitStep call_sprite_loadAnimationData_ow_animWaitStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_animWaitStep){ R1, R2, R3, R4, R5 };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

typedef struct { u32 r0, r5, r6, r7; } call_ow_animVariantToAnimId_result;
/* register form: generated wrapper: ow_animVariantToAnimId has no typed C interface yet */
static inline call_ow_animVariantToAnimId_result call_ow_animVariantToAnimId(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_animVariantToAnimId);
    return (call_ow_animVariantToAnimId_result){ R0, R5, R6, R7 };
}

typedef struct { u32 r5; } call_sprite_applyFormPalette_80A8020_result;
/* register form: generated wrapper: sprite_applyFormPalette_80A8020 has no typed C interface yet */
static inline call_sprite_applyFormPalette_80A8020_result call_sprite_applyFormPalette_80A8020(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sprite_applyFormPalette_80A8020);
    return (call_sprite_applyFormPalette_80A8020_result){ R5 };
}

/* ow_animWaitStep: 080A7E6C-080A7EA4 THUMB, bn6f asm29.s:5932
 *
 * Plays the wait animation for the current facing, counts the wait
 * counter down by one step (or by the stored step when the facing
 * matches), and re-applies the form palette while frames remain.
 */
static void ow_animWaitStep_run(u32 sprite, u32 state) {
    /* Start the animation at the state's base index + 4. */
    call_sprite_setAnimation_ow_animWaitStep(LD8(state + 3) + 4, sprite);
    sprite = call_sprite_loadAnimationData_ow_animWaitStep(sprite).r5;

    /* Hold the sprite's wait timer at 0x1E. */
    ST32(sprite + 0x24, 0x1E);

    /* Look up the animation for the player's facing. The callee's
     * returned registers are the values the original continues with. */
    call_ow_animVariantToAnimId_result variant =
        call_ow_animVariantToAnimId(call_GetOWPlayerFacingDirection());
    sprite = variant.r5;
    state = variant.r7;
    u32 step = variant.r6;

    /* If the animation matches the stored base index, use the
     * counter itself as the step, so the counter drops to zero. */
    if (variant.r0 == LD8(state + 3))
        step = LD8(state + 2);

    /* Count the wait counter down by one step (32-bit wrap, as the
     * original's sub does), then store only its low byte. */
    u32 wait_left = LD8(state + 2) - step;
    ST8(state + 2, wait_left);

    /* While frames remain, re-apply the form palette. */
    if ((s32)wait_left > 0)
        sprite = call_sprite_applyFormPalette_80A8020(sprite, state).r5;

    ST8(sprite + 9, 4);
}

/* ow_animWaitStep (080A7E6C): no register outputs, no flags.
 *
 * register form: the original sets r6 = 1 before the facing lookup, and
 * ow_animVariantToAnimId returns r6 unchanged on some paths. A C wrapper
 * only sets its argument registers, so the adapter sets r6 = 1 for the
 * call and restores the caller's r6 afterwards (r6 is preserved). */
Next ow_animWaitStep(void) {
    u32 caller_r6 = R6;
    R6 = 1;
    ow_animWaitStep_run(R5, R7);
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── object_waitThenSetAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_waitThenSetAnim(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_sprite_loadAnimationData_result_object_waitThenSetAnim;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_waitThenSetAnim call_sprite_loadAnimationData_object_waitThenSetAnim(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_waitThenSetAnim){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object fields used by the animation wait (offsets from the object pointer). */
#define OBJ_WAIT_TIMER  0x24   /* frames left before the next animation switch */
#define OBJ_STATE_BYTE  0x09   /* set to 8 once the new animation is loaded */
#define ANIM_ID_OFFSET  0x03   /* animation id byte inside the animation source */

/* Count the wait timer down one frame. While it stays positive, do nothing.
 * When it runs out, start the animation named in anim_source and mark the
 * object's state byte. */
static void wait_then_set_anim(OverworldMapObject *obj, u32 anim_source) {
    u32 old_timer = obj->Timer;
    obj->Timer = old_timer - 1u;

    /* bgt after "sub #1" is taken when (old_timer - 1) > 0 as a signed value,
     * which is exactly old_timer > 1 as a signed value (no wraparound issue). */
    if ((s32)old_timer > 1)
        return;

    u8 anim_id = LD8(anim_source + ANIM_ID_OFFSET);
    call_sprite_setAnimation_object_waitThenSetAnim(anim_id, (u32)(uintptr_t)obj);

    /* Use the object pointer the loader returns, as the original does. */
    call_sprite_loadAnimationData_result_object_waitThenSetAnim loaded = call_sprite_loadAnimationData_object_waitThenSetAnim((u32)(uintptr_t)obj);
    ST8(loaded.r5 + OBJ_STATE_BYTE, 8);
}

/* object_waitThenSetAnim: inputs r5 (object), r7 (animation source); no outputs. */
Next object_waitThenSetAnim(void) {
    wait_then_set_anim(G(OverworldMapObject, R5), R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiEntry_updateStateFromLevel_80A7EBE ── */
/* Updates the AI entry at `entry` from its level byte (stored in the SubState field) and clears
 * the CurAction byte of the owning battle object. Sets the entry's StepCounter byte to 0 if the
 * level is positive, else to 8. Writes happen in the original order. */
static void update_entry_state(BattleObject *owner, AIState *entry) {
    s32 level = entry->SubState;

    if (level != 0) {
        entry->StepCounter = 0;
    } else {
        entry->StepCounter = 8;
    }
    owner->CurAction = 0;
}

/* Adapter: the owner object and the AI entry are passed in; no results, so only the clobbered
 * scratch register and the flags change. */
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_playAnimAndState(u32 anim_index, BattleObject *object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, ((u32)(uintptr_t)object)), (u8)anim_index);
}

typedef struct { u32 anim_table, anim_data, anim_count, anim_extra, object; } call_sprite_loadAnimationData_result_object_playAnimAndState;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_playAnimAndState call_sprite_loadAnimationData_object_playAnimAndState(BattleObject *object) {
    R5 = (u32)(uintptr_t)object;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_playAnimAndState){ R1, R2, R3, R4, R5 };
}

typedef struct { u32 sfx_scratch1, sfx_scratch2, sfx_scratch3; BattleObject *object; u32 toolkit; bool carry, overflow; } call_PlaySoundEffect_result_object_playAnimAndState;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_playAnimAndState call_PlaySoundEffect_object_playAnimAndState(u32 sound_id, u32 sfx_param) {
    R0 = sound_id;
    R2 = sfx_param;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_playAnimAndState){ R1, R2, R3, G(BattleObject, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SFX_OBJECT_ANIM 0x17D              /* sound effect id played when an object starts an animation */
#define OBJECT_ANIM_ID_BASE 0xC            /* animation id = owner's list index + this base */
#define OBJECT_ACTION_ANIM_START 4         /* action: object animation start */

/* Start the object's animation, play its sound effect, and set its action to the animation start.
 * The animation id is the owner's list index plus OBJECT_ANIM_ID_BASE.
 * Returns the toolkit value that PlaySoundEffect leaves behind. */
static u32 object_play_anim_and_state(BattleObject *object, BattleObject *anim_owner) {
    u32 anim_index = anim_owner->ListIndex + OBJECT_ANIM_ID_BASE;

    call_sprite_setAnimation_object_playAnimAndState(anim_index, object);
    call_sprite_loadAnimationData_result_object_playAnimAndState loaded =
        call_sprite_loadAnimationData_object_playAnimAndState(object);

    /* PlaySoundEffect takes the animation data from the load; its object result is the object */
    call_PlaySoundEffect_result_object_playAnimAndState sfx =
        call_PlaySoundEffect_object_playAnimAndState(SFX_OBJECT_ANIM, loaded.anim_data);

    sfx.object->CurAction = OBJECT_ACTION_ANIM_START;
    return sfx.toolkit;
}

/* object_playAnimAndState: r5 = object, r7 = animation owner -> r10 */
Next object_playAnimAndState(void) {
    R10 = object_play_anim_and_state(G(BattleObject, R5), G(BattleObject, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_setPalette8IfFrameFlagSet_80A7F14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_sub_80A7F14(u32 object) {
    return read_sprite_frame_params(G(ObjectHeader, object)).attr_flags;
}

/* Check a sprite's frame parameters and mark the sprite (r5) with the
 * "palette 8" byte at offset 9 when the frame's high flag bit is set. */
static void mark_sprite_palette_flag(OverworldMapObject *sprite) {
    u32 params = call_sprite_getFrameParameters_sub_80A7F14((u32)(uintptr_t)sprite);

    if (params & 0x80)
        sprite->CurAction = 8;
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

typedef struct { u32 r5; } call_e_scenarioEffectDecrementCounter_result;
/* register form: generated wrapper: e_scenarioEffectDecrementCounter has no typed C interface yet */
static inline call_e_scenarioEffectDecrementCounter_result call_e_scenarioEffectDecrementCounter(void) {
    GUEST_CALL(e_scenarioEffectDecrementCounter);
    return (call_e_scenarioEffectDecrementCounter_result){ R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_objectFinishEventAndFree;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_objectFinishEventAndFree call_FreeOverworldMapObject_ow_objectFinishEventAndFree(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_objectFinishEventAndFree){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event flag base for per-object "finished" flags: flag = base + object type. */
#define OBJECT_EVENT_FLAG_BASE 0x1650

/* Clears the slot's state, sets the event flags for this object's type, and frees
 * the overworld map object. The callees return r5 as well; the rest of the
 * original reads r5 from the decrement call's result, so the same is done here. */
static void finish_object_event_and_free(u32 object, u32 slot) {
    ST16(slot + 4, 0);
    ST8(slot + 6, 0);

    u32 form =
        call_soulWeapons_getFormDataOffset(LD8(object + 4));
    call_SetEventFlag_ow_objectFinishEventAndFree(form);

    object = call_e_scenarioEffectDecrementCounter().r5;
    call_SetEventFlag_ow_objectFinishEventAndFree(OBJECT_EVENT_FLAG_BASE + LD8(object + 4));
    call_FreeOverworldMapObject_ow_objectFinishEventAndFree(object);
}

/* ow_objectFinishEventAndFree(r5 = object, r7 = slot) */
Next ow_objectFinishEventAndFree(void) {
    finish_object_event_and_free(R5, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpBeginTargetAnim_80A7F78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_sub_8142204_result;
/* register form: generated wrapper: sub_8142204 has no typed C interface yet */
static inline call_sub_8142204_result call_sub_8142204(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8142204);
    return (call_sub_8142204_result){ R5 };
}

u32 get_player_coords_and_process(void);
/* generated wrapper: ow_getPlayerTileMapIndex_8142990 calls its typed function get_player_coords_and_process directly (C values, no guest registers) */
static inline u32 call_ow_getPlayerTileMapIndex_8142990(void) {
    return get_player_coords_and_process();
}

typedef struct { u32 r0, r4, r5; } call_ow_getCursorMapTileIndex_result;
/* register form: generated wrapper: ow_getCursorMapTileIndex has no typed C interface yet */
static inline call_ow_getCursorMapTileIndex_result call_ow_getCursorMapTileIndex(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ow_getCursorMapTileIndex);
    return (call_ow_getCursorMapTileIndex_result){ R0, R4, R5 };
}

typedef struct { u32 r0, r5; } call_getSoulWeaponCursorDir8_result;
/* register form: generated wrapper: getSoulWeaponCursorDir8 has no typed C interface yet */
static inline call_getSoulWeaponCursorDir8_result call_getSoulWeaponCursorDir8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getSoulWeaponCursorDir8);
    return (call_getSoulWeaponCursorDir8_result){ R0, R5 };
}

u32 ow_anim_variant_to_anim_id(u32 variant);
/* generated wrapper: ow_animVariantToAnimId calls its typed function ow_anim_variant_to_anim_id directly (C values, no guest registers) */
static inline u32 call_ow_animVariantToAnimId_battleObject_beastSpBeginTargetAnim_80A7F78(u32 variant) {
    return ow_anim_variant_to_anim_id(variant);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastSpBeginTargetAnim_80A7F78(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_sprite_loadAnimationData_result_battleObject_beastSpBeginTargetAnim_80A7F78;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_beastSpBeginTargetAnim_80A7F78 call_sprite_loadAnimationData_battleObject_beastSpBeginTargetAnim_80A7F78(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_beastSpBeginTargetAnim_80A7F78){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Begin the beast soul-weapon target animation for a battle object.
 * src:  the object at r7; its byte at +2 selects the beast variant.
 * obj:  the battle object at r5 whose animation state is updated.
 * Returns 4, the value the original leaves in r0 (and sets N/Z from). */
static u32 beginBeastSpTargetAnim(u32 obj, u32 src) {
    /* Look up the variant from the source object. Its result is not
     * used here; the original does not read it either. */
    call_sub_8142204(LD8(src + 2));

    /* Locate the player and the cursor on the overworld map tile grid. */
    u32 playerTile = call_ow_getPlayerTileMapIndex_8142990();
    u32 cursorTile = call_ow_getCursorMapTileIndex(LD32(obj + 0xC),
                                                   LD32(obj + 0x10)).r0;

    /* Direction from the cursor toward the player, then the matching animation. */
    u32 dir = call_getSoulWeaponCursorDir8(cursorTile, playerTile).r0;
    u32 animId = call_ow_animVariantToAnimId_battleObject_beastSpBeginTargetAnim_80A7F78(dir);

    /* Store the animation id, play it, and load its frame data. */
    ST8(obj + 0x7, animId);
    call_sprite_setAnimation_battleObject_beastSpBeginTargetAnim_80A7F78(animId, obj);
    call_sprite_loadAnimationData_battleObject_beastSpBeginTargetAnim_80A7F78(obj);

    /* Initialize the animation timer (30) and the state byte (4). */
    ST32(obj + 0x24, 0x1E);
    ST8(obj + 0x9, 4);
    return 4;
}

/* battleObject_beastSpBeginTargetAnim_80A7F78: r5 = battle object, r7 = source object.
 * Returns r0 = 4 and sets N/Z from it. C and V come from the last callee. */
Next battleObject_beastSpBeginTargetAnim_80A7F78(void) {
    R0 = beginBeastSpTargetAnim(R5, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpCountdownThenAdvance_80A7FAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastSpCountdownThenAdvance_80A7FAC(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r1, r2, r3, r4, r5; } call_sprite_loadAnimationData_result_battleObject_beastSpCountdownThenAdvance_80A7FAC;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_beastSpCountdownThenAdvance_80A7FAC call_sprite_loadAnimationData_battleObject_beastSpCountdownThenAdvance_80A7FAC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_beastSpCountdownThenAdvance_80A7FAC){ R1, R2, R3, R4, R5 };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_battleObject_beastSpCountdownThenAdvance_80A7FAC;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_beastSpCountdownThenAdvance_80A7FAC call_PlaySoundEffect_battleObject_beastSpCountdownThenAdvance_80A7FAC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_beastSpCountdownThenAdvance_80A7FAC){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_beastSpCountdownThenAdvance_80A7FAC: 080A7FAC-080A7FD4 THUMB.
 * Counts down obj->countdown (+0x24). While the count stays positive, do nothing.
 * When it reaches zero, play the beast's special-attack animation and sound,
 * reset the countdown to 4, and advance the object's state (+9) to 8. */

#define BEAST_COUNTDOWN        0x24   /* s32 frames left before the next step */
#define BEAST_ANIM_BASE_FIELD  7      /* u8 animation index base (+8 is the special anim) */
#define BEAST_STATE_FIELD      9      /* u8 battle-object state */
#define BEAST_SPECIAL_ANIM_ADD 8
#define BEAST_COUNTDOWN_RESET  4
#define BEAST_NEXT_STATE       8
#define SFX_BEAST_SPECIAL      0x12A  /* 0x2B + 0xFF */

/* Result for the adapter: the r0 value, plus the operands of the flag-setting
 * compare that reproduces N/Z/C/V. */
typedef struct {
    u32 r0;
    u32 flagLhs;   /* SET_FLAGS_CMP(flagLhs, flagRhs) */
    u32 flagRhs;
} CountdownResult;

/* After the final MOVS #8 the N and Z flags are clear, and C/V are whatever
 * PlaySoundEffect left. Pick a CMP pair with the same outcome: result positive
 * and nonzero, with the requested C and V.
 * Note: C=0 with V=1 cannot be produced by any CMP with a positive result, so
 * that case is approximated by C=0, V=0. */
static void pick_flag_pair(bool c, bool v, u32 *lhs, u32 *rhs) {
    if (c) {
        if (v) {
            *lhs = 0x80000000u; *rhs = 1;   /* C=1, V=1 */
        } else {
            *lhs = 8; *rhs = 0;             /* C=1, V=0 */
        }
    } else {
        *lhs = 0; *rhs = 0x80000001u;       /* C=0, V=0 */
    }
}

static CountdownResult countdown_then_advance(u32 obj) {
    CountdownResult res;
    u32 before = LD32(obj + BEAST_COUNTDOWN);
    u32 remaining = before - 1;
    ST32(obj + BEAST_COUNTDOWN, remaining);

    /* The original's bgt tests N==V && Z==0 from the SUBS, which is signed before > 1.
     * Testing remaining > 0 would differ when before == 0x80000000 (signed overflow). */
    if ((s32)before > 1) {
        res.r0 = remaining;
        res.flagLhs = before;   /* CMP before, 1 has the same flags as SUBS */
        res.flagRhs = 1;
        return res;
    }

    /* Countdown finished: play the special animation and sound, then advance. */
    u32 animIndex = LD8(obj + BEAST_ANIM_BASE_FIELD) + BEAST_SPECIAL_ANIM_ADD;
    call_sprite_setAnimation_battleObject_beastSpCountdownThenAdvance_80A7FAC(animIndex, obj);
    call_sprite_loadAnimationData_result_battleObject_beastSpCountdownThenAdvance_80A7FAC load = call_sprite_loadAnimationData_battleObject_beastSpCountdownThenAdvance_80A7FAC(obj);
    /* The sound effect takes r2 as it is after sprite_loadAnimationData. */
    call_PlaySoundEffect_result_battleObject_beastSpCountdownThenAdvance_80A7FAC snd = call_PlaySoundEffect_battleObject_beastSpCountdownThenAdvance_80A7FAC(SFX_BEAST_SPECIAL, load.r2);

    /* PlaySoundEffect leaves r5 changed, and the original stores through that r5. */
    u32 beast = snd.r5;
    ST32(beast + BEAST_COUNTDOWN, BEAST_COUNTDOWN_RESET);
    ST8(beast + BEAST_STATE_FIELD, BEAST_NEXT_STATE);

    /* Last flag-setting op is MOVS #8 (N=0, Z=0); C and V come from PlaySoundEffect. */
    res.r0 = BEAST_NEXT_STATE;
    pick_flag_pair(snd.c, snd.v, &res.flagLhs, &res.flagRhs);
    return res;
}

/* Adapter. The original pops r4-r7 on exit, so r5 must be the entry value. */
Next battleObject_beastSpCountdownThenAdvance_80A7FAC(void) {
    u32 obj = R5;
    CountdownResult res = countdown_then_advance(obj);
    R0 = res.r0;
    R5 = obj;
    SET_FLAGS_CMP(res.flagLhs, res.flagRhs);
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
u32 apply_form_palette(u32 sprite, u32 work) {
    u32 formIndex = LD8(work + 2);                       /* ldrb r0, [r7,#2]   */
    u32 palette   = off_80A8034[formIndex];      /* ldrb r0, [r1,r0]   */
    call_sprite_setPalette_sub_80A8020(palette, sprite);             /* bl sprite_setPalette (r0 = palette, r5 = sprite) */
    return sprite;                                       /* r5 passes through unchanged */
}

/* sprite_applyFormPalette_80A8020(r5 = sprite, r7 = work struct) -> r5 r7 unchanged */
Next sprite_applyFormPalette_80A8020(void) {
    R5 = apply_form_palette(R5, R7);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_battleObject_setupBeastSprite(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
}

u32 swap_map_event_flags(u32 objPtr, Toolkit *toolkit);
/* generated wrapper: ow_swapMapEventFlags calls its typed function swap_map_event_flags directly (C values, no guest registers) */
static inline void call_ow_swapMapEventFlags(u32 objPtr) {
    swap_map_event_flags(objPtr, G(Toolkit, A_eToolkit));
}

u32 check_set_priority_by_event_flag(Toolkit *toolkit, BattleObject *battle_object);
/* generated wrapper: battleObject_checkSetPriorityByEventFlag_80A82DC calls its typed function check_set_priority_by_event_flag directly (C values, no guest registers) */
static inline u32 call_battleObject_checkSetPriorityByEventFlag_80A82DC_battleObject_setupBeastSprite(BattleObject *battle_object) {
    return check_set_priority_by_event_flag(G(Toolkit, A_eToolkit), battle_object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_setupBeastSprite(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_setupBeastSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_setupBeastSprite call_sprite_loadAnimationData_battleObject_setupBeastSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_setupBeastSprite){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_setupBeastSprite(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_battleObject_setupBeastSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

u32 map_area_data_entry(BattleObject *battle_object);
/* generated wrapper: getMapAreaDataTableEntry_80A82A4 calls its typed function map_area_data_entry directly (C values, no guest registers) */
static inline u32 call_sub_80A82A4(BattleObject *battle_object) {
    return map_area_data_entry(battle_object);
}

typedef struct { u32 r2; } call_battleObject_updateSpriteAndMaybeReloadAnim_80A827C_result;
/* register form: generated wrapper: battleObject_updateSpriteAndMaybeReloadAnim_80A827C has no typed C interface yet */
static inline call_battleObject_updateSpriteAndMaybeReloadAnim_80A827C_result call_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateSpriteAndMaybeReloadAnim_80A827C);
    return (call_battleObject_updateSpriteAndMaybeReloadAnim_80A827C_result){ R2 };
}

/*
 * battleObject_setupBeastSprite – initialise a Beast-type battle object's sprite.
 *
 * Sets the sprite type to 3 (Beast), loads its graphics, queries draw
 * priority from the current map-event flags, configures animation, shadow,
 * and priority, then packs three 16-bit attribute words into the object's
 * OAM-like upper halves.  Finally it updates the sprite (and possibly
 * reloads its animation) and returns the r2 the update routine leaves
 * behind (no original caller reads its r3).
 */

/* Sprite type constant for Beast Link / Full Metal / Regall. */
#define SPRITE_TYPE_BEAST 3

/* Beast graphics: tileset, palette, base tile. */
#define BEAST_TILESET     0x80
#define BEAST_PALETTE     0x1C
#define BEAST_BASE_TILE   0x56

/* Draw-priority layer (2 = mid-ground in the GBA BG/OAM priority table). */
#define BEAST_DRAW_PRIORITY 2

/* Object field offsets used below. */
#define oBeast_Type        0x0   /* u8  sprite type                          */
#define oBeast_EvtPriority 0x5   /* u8  draw priority from event flags       */
#define oBeast_State       0x8   /* u8  lifecycle state (4 = ready)          */
#define oBeast_Attr0       0xC   /* u32 16-bit attr shifted into upper half  */
#define oBeast_Attr1       0x10  /* u32 ditto                                */
#define oBeast_Attr2       0x14  /* u32 ditto                                */

static call_battleObject_updateSpriteAndMaybeReloadAnim_80A827C_result
setup_beast_sprite(BattleObject *object)
{
    /* Mark the object as a Beast sprite. */
    object->Flags = SPRITE_TYPE_BEAST;

    /* Load Beast tileset / palette / base-tile into sprite memory. */
    call_sprite_load_battleObject_setupBeastSprite(BEAST_TILESET, BEAST_PALETTE, BEAST_BASE_TILE, (u32)(uintptr_t)object);

    /* Let the map-event-flag swap helper pick up any pending changes. */
    call_ow_swapMapEventFlags((u32)(uintptr_t)object);

    /* Query whether an event flag overrides the normal draw priority. */
    u32 priority = call_battleObject_checkSetPriorityByEventFlag_80A82DC_battleObject_setupBeastSprite(object);
    object->Param2 = priority;

    /* Start the idle animation (animation id = the queried priority). */
    call_sprite_setAnimation_battleObject_setupBeastSprite(priority, (u32)(uintptr_t)object);

    /* Load animation data, disable shadow, set fixed draw priority. */
    call_sprite_loadAnimationData_battleObject_setupBeastSprite((u32)(uintptr_t)object);
    call_sprite_noShadow_battleObject_setupBeastSprite((u32)(uintptr_t)object);
    call_sprite_setPriority_8002E14_battleObject_setupBeastSprite(BEAST_DRAW_PRIORITY, (u32)(uintptr_t)object);

    /* Retrieve the three-attribute data block for this Beast. */
    u32 attr = call_sub_80A82A4(object);

    /* Each 16-bit attribute is placed into the upper half of a u32 field
     * (the game uses the upper half for tile / position packing). */
    ST32((u32)(uintptr_t)object + oBeast_Attr0, LD16(attr)       << 16);
    ST32((u32)(uintptr_t)object + oBeast_Attr1, LD16(attr + 2)   << 16);
    ST32((u32)(uintptr_t)object + oBeast_Attr2, LD16(attr + 4)   << 16);

    /* Transition to "ready" state. */
    object->CurState = 4;

    /* Final sprite update; r2 is the output our caller expects. */
    return call_battleObject_updateSpriteAndMaybeReloadAnim_80A827C((u32)(uintptr_t)object);
}

/* battleObject_setupBeastSprite(r5 = object, r10 = game state) -> r2 */
Next battleObject_setupBeastSprite(void)
{
    call_battleObject_updateSpriteAndMaybeReloadAnim_80A827C_result result
        = setup_beast_sprite(G(BattleObject, R5));

    R2 = result.r2;

    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteAndMaybeReloadAnim_80A827C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_set_priority_by_event_flag(Toolkit *toolkit, BattleObject *battle_object);
/* generated wrapper: battleObject_checkSetPriorityByEventFlag_80A82DC calls its typed function check_set_priority_by_event_flag directly (C values, no guest registers) */
static inline u32 call_battleObject_checkSetPriorityByEventFlag_80A82DC_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(BattleObject *battle_object) {
    return check_set_priority_by_event_flag(G(Toolkit, A_eToolkit), battle_object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 anim_work, anim_saved, sprite_data; } call_sprite_loadAnimationData_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C call_sprite_loadAnimationData_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 out_a, out_b, out_c, out_d; bool zero, negative, carry, overflow; } call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C call_sprite_update_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Update a battle object's sprite, and if the event-flag-driven priority differs
 * from the animation ID stored on the object (Param2), reload the animation
 * data and clear the shadow before ticking the sprite.
 *
 * Returns sprite_update's two outputs, the saved value (unchanged unless the
 * animation was reloaded) and the sprite data pointer the sprite was ticked with. */
typedef struct { u32 update_a, update_b, saved, sprite_data; } battleObject_update_result;

static battleObject_update_result battleObject_updateSpriteAndMaybeReloadAnim(u32 caller_saved, BattleObject *obj) {
    /* Determine the priority dictated by current event flags. */
    u32 priority = call_battleObject_checkSetPriorityByEventFlag_80A82DC_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(G(BattleObject, (u32)obj));

    /* Compare against the animation ID stored on the object. */
    u32 desired = obj->Param2;

    u32 saved = caller_saved;
    u32 sprite_data = (u32)obj;

    if (priority != desired) {
        /* Priority changed: set new animation, reload its data, clear shadow. */
        call_sprite_setAnimation_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(priority, sprite_data);

        call_sprite_loadAnimationData_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C loaded = call_sprite_loadAnimationData_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(sprite_data);
        saved = loaded.anim_saved;
        sprite_data = loaded.sprite_data;

        call_sprite_noShadow_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(sprite_data);
    }

    /* Always advance the sprite (position, frame, collision, etc.). */
    call_sprite_update_result_battleObject_updateSpriteAndMaybeReloadAnim_80A827C updated = call_sprite_update_battleObject_updateSpriteAndMaybeReloadAnim_80A827C(sprite_data);

    battleObject_update_result result = { updated.out_c, updated.out_d, saved, sprite_data };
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_deleteOverworldMapObject;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_deleteOverworldMapObject call_FreeOverworldMapObject_deleteOverworldMapObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_deleteOverworldMapObject){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* deleteOverworldMapObject: remove an object from the overworld map.
 * The original is a tail-style wrapper: push lr, call FreeOverworldMapObject, pop pc.
 * FreeOverworldMapObject leaves r0-r3, r5 and the flags as its own last instructions set them,
 * so nothing is recomputed here. The only thing the wrapper call clobbers that the caller needs
 * back is lr, which is restored before returning. */

/* FreeOverworldMapObject(object in r5); results and flags are left by the callee. */
static void free_overworld_map_object_deleteOverworldMapObject(u32 object) {
    call_FreeOverworldMapObject_deleteOverworldMapObject(object);
}

Next deleteOverworldMapObject(void) {
    u32 return_addr = LR;              /* caller's lr, saved like the original's push {lr} */
    free_overworld_map_object_deleteOverworldMapObject(R5);
    LR = return_addr;                  /* restore it like the original's pop {pc} */
    RETURN_TO_CALLER();
}

/* ── getMapAreaDataTableEntry_80A82A4 ── */
/* Pointer to the 8-byte data record for the current map area.
 * The area index is map group 0x85's special entry 3, or the map number for
 * every other group. It selects one of four base addresses from the table at
 * off_80A82CC; the result is that base plus 8 times the byte at
 * oBattleObject_Param1 of the battle object. */
u32 map_area_data_entry(BattleObject *battle_object) {
    GameState *game_state = eToolkit.GameStatePtr;

    u32 area_index;
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD)
        area_index = 3;
    else
        area_index = game_state->MapNumber;

    u32 table_base = off_80A82CC[area_index];
    u32 record_index = battle_object->Param1;
    return table_base + record_index * 8;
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
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_checkSetPriorityByEventFlag_80A82DC call_sprite_setPriority_8002E14_battleObject_checkSetPriorityByEventFlag_80A82DC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_checkSetPriorityByEventFlag_80A82DC){ R2 };
}

/* battleObject_checkSetPriorityByEventFlag_80A82DC: 080A82DC-080A8324 THUMB
 *
 * Picks the event flag for this battle object from a per-map table. If that
 * flag is set, the object's priority is raised to 3.
 * Returns 1 if the flag was set, else 0.
 *
 * Map group 0x85 always uses table row 3; other groups use the map number as the row.
 */
u32 check_set_priority_by_event_flag(Toolkit *toolkit, BattleObject *battle_object) {
    GameState *game_state = toolkit->GameStatePtr;

    u32 row_index;
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD)
        row_index = 3;
    else
        row_index = game_state->MapNumber;

    /* Each row is a table of u16 event flags. */
    u32 flag_row = off_80A8314[row_index];

    /* The object's byte at +4 selects the flag within the row (halfword index). */
    u32 flag_slot = (u32)battle_object->Param1 * 2;
    u32 event_flag = LD16(flag_row + flag_slot);

    u32 priority_raised = 0;
    if (!call_TestEventFlag_battleObject_checkSetPriorityByEventFlag_80A82DC(event_flag)) {
        priority_raised = 1;
        call_sprite_setPriority_8002E14_battleObject_checkSetPriorityByEventFlag_80A82DC(3, (u32)(uintptr_t)battle_object);
    }
    return priority_raised;
}

/* battleObject_checkSetPriorityByEventFlag_80A82DC
 * inputs: r5 (battle object), r10 (toolkit); outputs: r0 (1 if raised, else 0) */
Next battleObject_checkSetPriorityByEventFlag_80A82DC(void) {
    R0 = check_set_priority_by_event_flag(G(Toolkit, R10), G(BattleObject, R5));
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

/* Event-flag pair used as the gate for this swap: EVENT_9D6 = flag 0x09D6. */
#define EVENT_9D6 0x09D6

/*
 * Swap one map event flag for its counterpart.
 *
 * r5 points at a work object whose byte at +4 selects a halfword within the
 * flag tables; r10 is the toolkit, through which the current game state is
 * reached. The table is picked by map: group 0x85 (the special map) always
 * uses entry 3, anything else uses the map number. Each entry names a pair of
 * flags: if the "current" one is set the "target" one is cleared, otherwise
 * the target one is set. When the gate flag EVENT_9D6 is clear, nothing is
 * touched.
 *
 * Returns objPtr unchanged (the original leaves r5 alone).
 */
u32 swap_map_event_flags(u32 objPtr, Toolkit *toolkit) {
    /* Gate: do nothing unless EVENT_9D6 is set (Z clear there means set). */
    if (call_TestEventFlagFromImmediate_ow_swapMapEventFlags(EVENT_9D6 >> 8, EVENT_9D6 & 0xFF))
        return objPtr;

    GameState *gameState = toolkit->GameStatePtr;
    u32 tableIndex;
    if (gameState->MapGroup == MAP_GROUP_OVERWORLD)
        tableIndex = 3;
    else
        tableIndex = gameState->MapNumber;

    /* The object byte selects a halfword slot in both flag tables. */
    u32 slotOffset = LD8(objPtr + 4) * 2;

    u32 currentFlag = LD16(off_80A8374[tableIndex] + slotOffset);
    u32 targetFlag  = LD16(off_80A8384[tableIndex] + slotOffset);

    /* Toggle: current flag set -> clear the target, clear -> set it. */
    if (call_TestEventFlag(currentFlag))
        call_SetEventFlag_ow_swapMapEventFlags(targetFlag);
    else
        call_ClearEventFlag(targetFlag);

    return objPtr;
}

/* ow_swapMapEventFlags(r5 = work object, r10 = toolkit) -> r5 (unchanged) */
Next ow_swapMapEventFlags(void) {
    R5 = swap_map_event_flags(R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── npc_runStateHandler ── */
/* Calls the state handler at `handler` through a code address, as the original does:
 * r0 = handler (set by the call), r1 = state byte, r6 = unk_2000B40 (set before the call). */
static void call_state_handler(u32 handler, u32 state_byte) { /* register form: calls through a guest code address (noted by the tool) */
    R1 = state_byte;
    R6 = A_unk_2000B40;
    GUEST_CALL_ADDR(handler);
}

/* Runs the handler for the actor's current state. The state byte at +8 indexes a
 * table of handler addresses (byte offsets, as the original's ldr [r0,r1] does).
 * Returns unk_2000B40, the value the original leaves in r6. */
static u32 npc_run_state_handler(OverworldMapObject *actor) {
    u32 state_byte = actor->CurState;
    u32 handler = off_80A83A8[state_byte / sizeof(*off_80A83A8)];
    call_state_handler(handler, state_byte);
    return A_unk_2000B40;
}

/* npc_runStateHandler: 080A8394-080A83B8 THUMB, bn6f asm29.s:6529
 * inputs:  r5 r10 lr
 * outputs: r2 r4 r5 r6 r10 r11
 * clobbers (unused by callers): nz c v r0 r1 r3 r7 r8 r9 r12 lr
 * preserved: - */
Next npc_runStateHandler(void) {
    R6 = npc_run_state_handler(G(OverworldMapObject, R5));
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

typedef struct { u32 r5, r6; } call_ow_computePointFromPlayerAngle_result;
/* register form: generated wrapper: ow_computePointFromPlayerAngle has no typed C interface yet */
static inline call_ow_computePointFromPlayerAngle_result call_ow_computePointFromPlayerAngle(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_computePointFromPlayerAngle);
    return (call_ow_computePointFromPlayerAngle_result){ R5, R6 };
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
static inline void call_sprite_setAnimation_ow_initBeastEventActor(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static inline void call_sprite_noShadow_ow_initBeastEventActor(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_ow_initBeastEventActor;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_ow_initBeastEventActor call_applyLayerEffectToOWObject_8035694_ow_initBeastEventActor(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_ow_initBeastEventActor){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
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

typedef struct { u32 r2; } call_npc_updateGuarded_result;
/* register form: generated wrapper: npc_updateGuarded has no typed C interface yet */
static inline call_npc_updateGuarded_result call_npc_updateGuarded(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(npc_updateGuarded);
    return (call_npc_updateGuarded_result){ R2 };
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
static void ow_initBeastEventActor_impl(u32 actor_ptr, u32 spawn_desc, u32 r10) {
    ST8(actor_ptr + oActor_State, STATE_BEAST_EVENT);

    /* Load sprite graphics for this actor (sheet 0x80, frame 0x1c, anim 0x52) */
    call_sprite_load_ow_initBeastEventActor(0x80, 0x1C, 0x52, actor_ptr);
    /* sprite_load returns a possibly-adjusted actor pointer in r5 */
    actor_ptr = call_sprite_load_ow_initBeastEventActor(0x80, 0x1C, 0x52, actor_ptr).r5;

    /* Compute world position offset from the player's facing angle */
    call_ow_computePointFromPlayerAngle_result pos =
        call_ow_computePointFromPlayerAngle(actor_ptr);
    actor_ptr = pos.r5;
    spawn_desc = pos.r6;

    /* Configure animation from the loaded sprite args */
    actor_ptr = call_sprite_setAnimFromArgs(actor_ptr, spawn_desc).r5;

    /* Apply the default animation ID stored at offset 4 */
    call_sprite_setAnimation_ow_initBeastEventActor(LD8(actor_ptr + oActor_AnimId), actor_ptr);

    /* Load per-animation frame data */
    actor_ptr = call_sprite_loadAnimationData_ow_initBeastEventActor(actor_ptr).r5;

    /* Disable the shadow sprite for this actor */
    call_sprite_noShadow_ow_initBeastEventActor(actor_ptr);

    /* Apply the overworld layer-effect descriptor (pointer to the position
     * sub-struct at offset 0xc) */
    call_applyLayerEffectToOWObject_8035694_result_ow_initBeastEventActor fx =
        call_applyLayerEffectToOWObject_8035694_ow_initBeastEventActor(actor_ptr + oActor_PositionX);
    actor_ptr = fx.r5;
    spawn_desc = fx.r6;

    /* Set the sprite's draw priority from the layer result */
    call_sprite_setPriority_8002E14_ow_initBeastEventActor(fx.r0, actor_ptr);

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
        ST32(actor_ptr + oActor_PositionX, tx);
        ST32(actor_ptr + oActor_PositionY, ty);
        ST32(actor_ptr + oActor_VelAccum, 0);
        ST8(actor_ptr + oActor_Spawned, 1);
        call_ClearEventFlagFromImmediate_ow_initBeastEventActor(FLAG_BEAST_SPAWN_PAGE, FLAG_BEAST_SPAWN_OFFSET);
    }

    /* Mark the actor active and run its guarded-update routine */
    ST8(actor_ptr + oActor_Active, STATE_ACTOR_ACTIVE);
    call_npc_updateGuarded(actor_ptr, spawn_desc);
}

/* ow_initBeastEventActor(r5 = actor ptr, r6 = spawn descriptor, r10, lr) -> r2 r3 r4 r5 r8-r12 */
Next ow_initBeastEventActor(void) {
    ow_initBeastEventActor_impl(R5, R6, R10);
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

u32 sub_80A856C_decrement(u32 obj);
/* generated wrapper: obj_decrementFixedCounterBy4_80A856C calls its typed function sub_80A856C_decrement directly (C values, no guest registers) */
static inline bool call_obj_decrementFixedCounterBy4_80A856C(u32 obj) {
    u32 result = sub_80A856C_decrement(obj);
    return result == 0;
}

void npc_stepTowardTarget(OverworldMapObject *npc, u32 args);
typedef struct { u32 npc; u32 args; } call_npc_stepTowardTargetPos_result;
/* generated wrapper: npc_stepTowardTargetPos calls its typed function npc_stepTowardTarget directly (C values, no guest registers) */
static inline call_npc_stepTowardTargetPos_result call_npc_stepTowardTargetPos(u32 npc, u32 args) {
    npc_stepTowardTarget(G(OverworldMapObject, npc), args);
    return (call_npc_stepTowardTargetPos_result){ npc, args };
}

/* register form: generated wrapper: npc_playerProximityEventTrigger has no typed C interface yet */
static inline void call_npc_playerProximityEventTrigger(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_playerProximityEventTrigger);
}

void sync_screen_pos_to_camera(OverworldMapObject *src, u32 dst);
/* generated wrapper: npc_syncScreenPosToCamera calls its typed function sync_screen_pos_to_camera directly (C values, no guest registers) */
static inline void call_npc_syncScreenPosToCamera(OverworldMapObject *src, u32 dst) {
    sync_screen_pos_to_camera(src, dst);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_npc_updateGuarded;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_npc_updateGuarded call_sprite_update_npc_updateGuarded(u32 r5) {
    R5 = r5;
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
typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
} npc_guard_regs;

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
    if (!call_obj_decrementFixedCounterBy4_80A856C((u32)(uintptr_t)r5))
        return false;
    r5->CurAction = counter + 1;
    return true;
}

static npc_guard_regs npc_update_guarded_body(u32 r4, OverworldMapObject *r5, u32 r6) {
    npc_guard_regs entry = { r4, (u32)(uintptr_t)r5, r6 };
    u32 sync_r5 = (u32)(uintptr_t)r5;
    u32 sync_r6 = r6;

    if (!call_TestEventFlagFromImmediate_npc_updateGuarded(0x09, 0xFF)) {   /* movflag EVENT_9FF */
        /* Event 9FF is set: switch the NPC to state 1 and skip the update */
        r5->CurState = 8;
        r5->Param4 = 1;
    } else if (npc_gates_open() && npc_counter_allows_step(r5)) {
        /* Step toward the target, then fire proximity events at the new position */
        call_npc_stepTowardTargetPos_result step = call_npc_stepTowardTargetPos((u32)(uintptr_t)r5, r6);
        sync_r5 = step.npc;
        sync_r6 = step.args;
        call_npc_playerProximityEventTrigger(sync_r5);
    }

    call_npc_syncScreenPosToCamera(G(OverworldMapObject, sync_r5), sync_r6);
    call_sprite_update_npc_updateGuarded(sync_r5);
    return entry;
}

Next npc_updateGuarded(void) {
    npc_guard_regs saved = npc_update_guarded_body(R4, G(OverworldMapObject, R5), R6);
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

BbsClearResult bbs_clear_request_flag(Toolkit *toolkit);
/* generated wrapper: reqBBS_clearFlag_8140A0C calls its typed function bbs_clear_request_flag directly (C values, no guest registers) */
static inline void call_reqBBS_clearFlag_8140A0C(void) {
    bbs_clear_request_flag(&eToolkit);
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_cleanupNpcAfterCutscene;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_cleanupNpcAfterCutscene call_FreeOverworldMapObject_ow_cleanupNpcAfterCutscene(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_cleanupNpcAfterCutscene){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clean up the overworld NPC once its cutscene has run to the end: count down
 * a short delay, then clear the event flags the scene set and free the map
 * object. Every register output (r2-r5) is whatever the callees leave behind,
 * so the adapter itself writes nothing. */

/* npc: the overworld map object being cleaned up (r5 on entry) */
static void cleanup_npc_after_cutscene(OverworldMapObject *npc) {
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
    call_FreeOverworldMapObject_ow_cleanupNpcAfterCutscene((u32)(uintptr_t)npc);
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
static void compute_point_from_player_angle(OverworldMapObject *obj) {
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
typedef struct { u32 random_value; } call_reqBBS_81409D0_result;
/* register form: generated wrapper: reqBBS_81409D0 has no typed C interface yet */
static inline call_reqBBS_81409D0_result call_reqBBS_81409D0_getRandomFadeLevel(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_81409D0);
    return (call_reqBBS_81409D0_result){ R0 };
}

enum { FADE_LEVEL_COUNT = 8 };

/* Pick one of the eight preset fade/blend intensity levels (0x00..0xFF) at
 * random: the random helper yields 0..7, which indexes the level table. */
u32 get_random_fade_level(void) {
    u32 level_index = call_reqBBS_81409D0_getRandomFadeLevel(FADE_LEVEL_COUNT).random_value;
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
    u32 dx = (point_x << 16) - (u32)(u32)obj->X;
    u32 dy = (point_y << 16) - (u32)(u32)obj->Y;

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

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sprite_setAnimFromArgs;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_setAnimFromArgs call_sprite_loadAnimationData_sprite_setAnimFromArgs(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_setAnimFromArgs){ R2, R4, R5 };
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
void set_anim_toward_target(OverworldMapObject *object, u32 args) {
    u32 target_x = LD16(args + ARGS_TARGET_X);
    u32 target_y = LD16(args + ARGS_TARGET_Y);
    u32 direction = call_battle_getDirTowardPoint(target_x, target_y, object);

    if (direction == object->Param1)
        return;

    call_sprite_setAnimation_sprite_setAnimFromArgs(direction, (u32)(uintptr_t)object);
    call_sprite_loadAnimationData_sprite_setAnimFromArgs((u32)(uintptr_t)object);
    call_sprite_noShadow_sprite_setAnimFromArgs((u32)(uintptr_t)object);
    object->Param1 = direction;
}

/* sprite_setAnimFromArgs(r5 = object, r6 = argument block) */
Next sprite_setAnimFromArgs(void) {
    set_anim_toward_target(G(OverworldMapObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── obj_decrementFixedCounterBy4_80A856C ── */
/* Decrement the 32-bit counter at [r5+0x14] by 4<<16, store the raw result back,
 * and return the value clamped at 0 so N/Z reflect the clamped counter
 * (r0 itself is a clobber; only the flags are observed by callers). */
u32 sub_80A856C_decrement(u32 obj) {
    u32 counter_addr = obj + 0x14;
    s32 counter = LD32(counter_addr);

    counter -= 4 << 16;
    ST32(counter_addr, counter);

    if (counter > 0)
        return counter;
    return 0;
}

/* obj_decrementFixedCounterBy4_80A856C(r5 = object, lr = return address) -> flags nz */
Next obj_decrementFixedCounterBy4_80A856C(void) {
    R0 = sub_80A856C_decrement(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── getDirScale ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_calcAngle_800117C_result_getDirScale;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result_getDirScale call_calcAngle_800117C_getDirScale(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result_getDirScale){ R0 };
}

/* getDirScale: 080A8580-080A85B4 THUMB, bn6f asm29.s:6806.
 *
 * Picks a scale value from a two-entry table, based on the angle from the
 * anchor point (16.16 fixed position at +0xC/+0x10) to the mover (16-bit
 * position at +0x1A/+0x1C). Angles 0x20 and 0xA0 use the second entry.
 * The table is { 0x00024000, 0x00012000 }.
 *
 * The original pushes r4 on entry and pops it on return, so r4 always comes
 * back as the caller left it. The table index lives only in a local variable.
 */
static u32 get_dir_scale(OverworldMapObject *anchor, u32 mover) {
    /* Mover position in the same 16.16 format as the anchor. */
    u32 mover_x = LD16(mover + 0x1A) << 16;
    u32 mover_y = LD16(mover + 0x1C) << 16;

    u32 dx = mover_x - (u32)(u32)anchor->X;
    u32 dy = mover_y - (u32)(u32)anchor->Y;

    u32 angle = call_calcAngle_800117C_getDirScale(dx, dy).r0;

    /* 0x20 and 0xA0 are the two diagonal-facing angles. */
    u32 index;
    if (angle == 0x20 || angle == 0xA0)
        index = 4;
    else
        index = 0;

    return byte_80A85AC[index / sizeof(*byte_80A85AC)];
}

/* getDirScale(r5 = anchor, r6 = mover, lr = return) -> r0 = scale.
 * r4 is restored to its entry value by the original's pop, so it is not written here. */
Next getDirScale(void) {
    R0 = get_dir_scale(G(OverworldMapObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── npc_stepTowardTargetPos ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_anim_toward_target(OverworldMapObject *object, u32 args);
/* generated wrapper: sprite_setAnimFromArgs calls its typed function set_anim_toward_target directly (C values, no guest registers) */
static inline void call_sprite_setAnimFromArgs_npc_stepTowardTargetPos(OverworldMapObject *object, u32 args) {
    set_anim_toward_target(object, args);
}

typedef struct { u32 r0, r4; } call_getDirScale_result;
/* register form: generated wrapper: getDirScale has no typed C interface yet */
static inline call_getDirScale_result call_getDirScale(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(getDirScale);
    return (call_getDirScale_result){ R0, R4 };
}

/* Take a full step only if it won't overshoot the target on this axis. */
static bool npc_stepAxis(u32 posAddr, u32 targetAddr, u32 step) {
    u32 pos = LD32(posAddr);
    u32 target = LD16(targetAddr) << 16;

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

    ST32(posAddr, pos);
    return true;
}

void npc_stepTowardTarget(OverworldMapObject *npc, u32 args) {
    call_sprite_setAnimFromArgs_npc_stepTowardTargetPos(npc, args);
    u32 step = call_getDirScale((u32)(uintptr_t)npc, args).r0;

    /* Both axes can advance during the same frame. */
    bool movedX = npc_stepAxis((u32)(uintptr_t)npc + 0x0C, args + 0x1A, step);
    bool movedY = npc_stepAxis((u32)(uintptr_t)npc + 0x10, args + 0x1C, step);
    ST32(args + 0x0C, movedX || movedY);
}

Next npc_stepTowardTargetPos(void) {
    u32 savedR4 = R4;
    u32 npc = R5;
    u32 args = R6;
    npc_stepTowardTarget(G(OverworldMapObject, npc), args);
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

static void run_player_proximity_trigger(u32 npc)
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
            LD32(npc + 0xC), LD32(npc + 0x10),
            player.x, player.y, PROXIMITY_HALF_SIZE);
    R4 = saved_r4;  /* restore the register the original push/pop keeps */

    if (inBox != WITHIN_BOX_RESULT_HIT)
        return;

    /* Player is in range: mark the event as seen and arm the NPC. */
    call_SetEventFlagFromImmediate_npc_playerProximityEventTrigger(EVENT_BANK_NPC_TALK, EVENT_IDX_NPC_TALK);
    ST8(npc + 8, NPC_STATE_TALK);
    ST8(npc + 7, NPC_SCRIPT_TALK);
}

/* npc_playerProximityEventTrigger(r5 = NPC object, r10 = flag base) -> nothing */
Next npc_playerProximityEventTrigger(void) {
    run_player_proximity_trigger(R5);
    RETURN_TO_CALLER();
}

/* ── npc_syncScreenPosToCamera ── */
/* Copy an NPC's fixed-point screen position into its on-screen coordinates:
 * take the two 32-bit values at [src+0xC] and [src+0x10], drop the low
 * 16 fractional bits, and store the integer parts as halfwords at
 * [dst+0x16] (x) and [dst+0x18] (y). */
void sync_screen_pos_to_camera(OverworldMapObject *src, u32 dst) {
    s32 x = (u32)(u32)src->X >> 16;
    s32 y = (u32)(u32)src->Y >> 16;
    ST16(dst + 0x16, x);
    ST16(dst + 0x18, y);
}

/* npc_syncScreenPosToCamera(r5 = source object, r6 = destination) -> nothing */
Next npc_syncScreenPosToCamera(void) {
    sync_screen_pos_to_camera(G(OverworldMapObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchUpdateByCurAction_80A8654 ── */
/* Handler table indexed by the current action byte of the battle object.
 * The original indexes it with that byte directly, so the same is done here. */

/* register form: the handler is reached through a code address from the jump table
 * (mov lr, pc; bx rN). The first argument is the handler address, the second is the dispatch index;
 * the other inputs pass through unchanged to the handler. */
static void call_action_handler_battleObject_dispatchUpdateByCurAction_80A8654(u32 handler, u32 index) {
    GUEST_CALL_ADDR(handler);
}

/* Look up the handler for the object's current action and run it.
 * The handler is passed the dispatch index (the current action) as the original does. */
static void dispatch_cur_action_battleObject_dispatchUpdateByCurAction_80A8654(BattleObject *obj) {
    u8 cur_action = obj->CurState;
    /* Handler table in ROM, indexed by the raw action byte */
    u32 handler = off_80A8668[cur_action / sizeof(*off_80A8668)];
    call_action_handler_battleObject_dispatchUpdateByCurAction_80A8654(handler, cur_action);
}

/* battleObject_dispatchUpdateByCurAction_80A8654: 080A8654-080A8674 THUMB, bn6f asm29.s:6942
 * inputs: r2 r5 r10 lr; outputs: r2 r4 r5 r6 r10 r11; preserved: r4 r5 r6 r7 */
Next battleObject_dispatchUpdateByCurAction_80A8654(void) {
    dispatch_cur_action_battleObject_dispatchUpdateByCurAction_80A8654(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSp_initSprite_80A8674 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 object, toolkitPtr, extraValue; } call_beastSP_initOrUpdate_80A86B4_result_sub_80A8674;
/* register form: generated wrapper: beastSP_initOrUpdate_80A86B4 has no typed C interface yet */
static inline call_beastSP_initOrUpdate_80A86B4_result_sub_80A8674 call_beastSP_initOrUpdate_80A86B4_sub_80A8674(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(beastSP_initOrUpdate_80A86B4);
    return (call_beastSP_initOrUpdate_80A86B4_result_sub_80A8674){ R5, R10, R11 };
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline u32 call_sprite_load_sub_80A8674(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A8674(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 animState, animExtra, object; } call_sprite_loadAnimationData_result_sub_80A8674;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80A8674 call_sprite_loadAnimationData_sub_80A8674(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80A8674){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A8674(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 updateStatus, toolkitPtr, updateExtra; } call_battle_beastSP_updateOrInit_80A86A0_result;
/* register form: generated wrapper: battle_beastSP_updateOrInit_80A86A0 has no typed C interface yet */
static inline call_battle_beastSP_updateOrInit_80A86A0_result call_battle_beastSP_updateOrInit_80A86A0(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battle_beastSP_updateOrInit_80A86A0);
    return (call_battle_beastSP_updateOrInit_80A86A0_result){ R2, R10, R11 };
}

/* Results of beast_sp_setup: the beast object from the first init step, and the
 * values left by the final battle update. */
typedef struct {
    u32 object;
    u32 updateStatus;
    u32 toolkitPtr;
    u32 updateExtra;
} BeastSpSetupResult;

/* Sets up the beast sprite object: initialises it, loads sprite 0x80/0x10/0x27,
 * plays animation 0, turns off the shadow, sets the object's state to 4,
 * clears its HP word, then runs the battle-side update. */
static BeastSpSetupResult beast_sp_setup(u32 beast, u32 soundParam) {
    /* Initialise or refresh the beast object. The object it returns is passed back to the caller. */
    call_beastSP_initOrUpdate_80A86B4_result_sub_80A8674 init =
        call_beastSP_initOrUpdate_80A86B4_sub_80A8674(beast, soundParam);
    u32 beastObject = init.object;

    /* Load the sprite graphics and start animation 0. */
    u32 load =
        call_sprite_load_sub_80A8674(0x80, 0x10, 0x27, beastObject);
    u32 spriteObject = load;
    call_sprite_setAnimation_sub_80A8674(0, spriteObject);

    /* Load the animation data. Its animation state feeds the battle update below. */
    call_sprite_loadAnimationData_result_sub_80A8674 anim =
        call_sprite_loadAnimationData_sub_80A8674(spriteObject);
    spriteObject = anim.object;
    call_sprite_noShadow_sub_80A8674(spriteObject);

    /* Object state: state = 4, cleared HP word. */
    G(BattleObject, spriteObject)->CurState = CUR_STATE_UPDATE;
    G(BattleObject, spriteObject)->HP = 0;

    /* Run the battle-side update and keep what it leaves. */
    call_battle_beastSP_updateOrInit_80A86A0_result update =
        call_battle_beastSP_updateOrInit_80A86A0(anim.animState, spriteObject);

    BeastSpSetupResult result = {
        beastObject,
        update.updateStatus,
        update.toolkitPtr,
        update.updateExtra,
    };
    return result;
}

/* Adapter: beast and sound param come from the registers; the results go back to them. */
Next battleObject_beastSp_initSprite_80A8674(void) {
    BeastSpSetupResult res = beast_sp_setup(R2, R5);
    R5 = res.object;
    R2 = res.updateStatus;
    R10 = res.toolkitPtr;
    R11 = res.updateExtra;
    RETURN_TO_CALLER();
}

/* ── battle_beastSP_updateOrInit_80A86A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 spriteStruct;   /* sprite struct pointer the step leaves for the sprite refresh */
    u32 initState;      /* state the step leaves for the caller */
} call_beastSP_initOrUpdate_80A86B4_result;
/* register form: generated wrapper: beastSP_initOrUpdate_80A86B4 has no typed C interface yet */
static inline call_beastSP_initOrUpdate_80A86B4_result call_beastSP_initOrUpdate_80A86B4(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(beastSP_initOrUpdate_80A86B4);
    return (call_beastSP_initOrUpdate_80A86B4_result){ R5, R11 };
}

typedef struct {
    u32 spriteWork;     /* work value the sprite refresh leaves behind */
} call_sprite_update_result_battle_beastSP_updateOrInit_80A86A0;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_beastSP_updateOrInit_80A86A0 call_sprite_update_battle_beastSP_updateOrInit_80A86A0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_beastSP_updateOrInit_80A86A0){ R2 };
}

/* Results of the beastSP init/update step that the caller needs afterwards. */
typedef struct {
    u32 spriteWork;     /* final work value, returned in the second guest register */
    u32 initState;      /* state left by the init/update step */
} beastSP_update_result;

/* Run the beastSP init-or-update step, then refresh the object's sprite.
 * The sprite refresh takes the sprite struct pointer produced by the first step. */
static beastSP_update_result beastSP_updateSpriteAfterInit(u32 beastObj, u32 soundParam) {
    call_beastSP_initOrUpdate_80A86B4_result init = call_beastSP_initOrUpdate_80A86B4(beastObj, soundParam);
    call_sprite_update_result_battle_beastSP_updateOrInit_80A86A0 sprite =
        call_sprite_update_battle_beastSP_updateOrInit_80A86A0(init.spriteStruct);

    return (beastSP_update_result){ sprite.spriteWork, init.initState };
}

/* battle_beastSP_updateOrInit_80A86A0 (r2 r5 lr -> r2 r11) */
Next battle_beastSP_updateOrInit_80A86A0(void) {
    beastSP_update_result result = beastSP_updateSpriteAfterInit(R2, R5);
    R2 = result.spriteWork;
    R11 = result.initState;
    RETURN_TO_CALLER();
}

/* ── beastSP_initOrUpdate_80A86B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scenario_effect_state_addr(void);
/* generated wrapper: battleObject_scenarioEffectStateAddr_81421D8 calls its typed function scenario_effect_state_addr directly (C values, no guest registers) */
static inline u32 call_battleObject_scenarioEffectStateAddr_81421D8(void) {
    return scenario_effect_state_addr();
}

u32 read_scenario_effect_state_byte(void);
/* generated wrapper: battle_getScenarioEffectStateField_81421D0 calls its typed function read_scenario_effect_state_byte directly (C values, no guest registers) */
static inline u32 call_battle_getScenarioEffectStateField_81421D0(void) {
    return read_scenario_effect_state_byte();
}

u32 read_scenario_effect_byte(u32 effect_state_address);
/* generated wrapper: battle_checkScenarioEffectActive_8142190 calls its typed function read_scenario_effect_byte directly (C values, no guest registers) */
static inline bool call_battle_checkScenarioEffectActive_8142190(u32 r0) {
    u32 result = read_scenario_effect_byte(A_eScenarioEffectState2000780 + 0x10 + r0);
    return result == 0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R3, R4, R5, R6, R7, R10 };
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
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_beastSP_initOrUpdate_80A86B4 call_sprite_setPriority_8002E14_beastSP_initOrUpdate_80A86B4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_beastSP_initOrUpdate_80A86B4){ R3 };
}

typedef struct { u32 r4, r5; bool z, n; } call_owMapObject_countByChipOrSomething_8142B04_result;
/* register form: generated wrapper: owMapObject_countByChipOrSomething_8142B04 has no typed C interface yet */
static inline call_owMapObject_countByChipOrSomething_8142B04_result call_owMapObject_countByChipOrSomething_8142B04(u32 r0) {
    R0 = r0;
    GUEST_CALL(owMapObject_countByChipOrSomething_8142B04);
    return (call_owMapObject_countByChipOrSomething_8142B04_result){ R4, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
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
static void beastSP_initOrUpdate(OverworldMapObject *beast, u32 soundParam) {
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
    call_sprite_setPriority_8002E14_beastSP_initOrUpdate_80A86B4(layerResult, (u32)(uintptr_t)beast);

    /* Bump the high halfword of the stored position word by 12 */
    beast->Z = (u32)(u32)beast->Z + 0x000C0000;

    /* Palette 4 by default, palette 5 when the overworld map object check fails */
    u32 palette = 4;
    if (!call_owMapObject_countByChipOrSomething_8142B04(stateValue).z)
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
static inline call_sprite_load_result_overworldObject_spawnFromScenarioEffectIndex_80A8748 call_sprite_load_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_overworldObject_spawnFromScenarioEffectIndex_80A8748){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static inline void call_sprite_noShadow_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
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
static inline call_sprite_setPriority_8002E14_result_overworldObject_spawnFromScenarioEffectIndex_80A8748 call_sprite_setPriority_8002E14_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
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
static inline call_sprite_update_result_overworldObject_spawnFromScenarioEffectIndex_80A8748 call_sprite_update_overworldObject_spawnFromScenarioEffectIndex_80A8748(u32 r5) {
    R5 = r5;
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
static void spawn_scenario_effect_object(OverworldMapObject *obj) {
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
    call_sprite_load_overworldObject_spawnFromScenarioEffectIndex_80A8748(SCENARIO_EFFECT_SPRITE_FLAG, entry->unk_00, entry->unk_01, (u32)(uintptr_t)obj);
    call_sprite_setAnimation_overworldObject_spawnFromScenarioEffectIndex_80A8748(entry->unk_02, (u32)(uintptr_t)obj);
    call_sprite_loadAnimationData_overworldObject_spawnFromScenarioEffectIndex_80A8748((u32)(uintptr_t)obj);
    call_sprite_noShadow_overworldObject_spawnFromScenarioEffectIndex_80A8748((u32)(uintptr_t)obj);

    /* Position the object at the player's coordinates. */
    obj->Z = call_ReadOWPlayerObjectCoords_overworldObject_spawnFromScenarioEffectIndex_80A8748().r2;

    layer_result = call_applyLayerEffectToOWObject_8035694_overworldObject_spawnFromScenarioEffectIndex_80A8748((u32)(uintptr_t)obj + 0xC).r0;
    priority_r2 = call_sprite_setPriority_8002E14_overworldObject_spawnFromScenarioEffectIndex_80A8748(layer_result, (u32)(uintptr_t)obj).r2;

    /* Add the entry's priority shift to the object's +0x14 word. */
    obj->Z = (u32)(u32)obj->Z + ((u32)entry->unk_03 << 16);

    /* Play the state's sound effect, if it has one. */
    sound_id = byte_80A87C8[state];
    if (sound_id != 0)
        call_PlaySoundEffect_overworldObject_spawnFromScenarioEffectIndex_80A8748(sound_id, priority_r2);

    obj->CurState = 4;
    call_sprite_update_overworldObject_spawnFromScenarioEffectIndex_80A8748((u32)(uintptr_t)obj);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 frameParams; } call_sprite_getFrameParameters_result_sprite_applyFrameAttrMode8;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sprite_applyFrameAttrMode8 call_sprite_getFrameParameters_sprite_applyFrameAttrMode8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sprite_applyFrameAttrMode8){ R0 };
}

typedef struct {
    u32 updateResult, updateParam, updateOutput, updateStatus;
    bool z, n, c, v;
} call_sprite_update_result_sprite_applyFrameAttrMode8;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_applyFrameAttrMode8 call_sprite_update_sprite_applyFrameAttrMode8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_applyFrameAttrMode8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    FRAME_ATTR_APPLY_MODE8 = 0x80,
    FRAME_ATTR_MODE = 8
};

/* Apply the frame's requested action mode before updating the sprite. */
static void apply_frame_attr_mode8(BattleObject *obj) {
    u32 frameParams = call_sprite_getFrameParameters_sprite_applyFrameAttrMode8(
        (uintptr_t)obj).frameParams;

    if (frameParams & FRAME_ATTR_APPLY_MODE8)
        obj->CurState_CurAction = FRAME_ATTR_MODE;

    call_sprite_update_sprite_applyFrameAttrMode8((uintptr_t)obj);
}

/* sprite_applyFrameAttrMode8: r5 = object -> r2 (from sprite_update) */
Next sprite_applyFrameAttrMode8(void) {
    apply_frame_attr_mode8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObjectThunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_freeMapObjectThunk;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_freeMapObjectThunk call_FreeOverworldMapObject_ow_freeMapObjectThunk(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_freeMapObjectThunk){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frees the overworld map object whose handle is in r5. Returns the r2 the
 * callee leaves behind; r0, r1 and r3 are scratch and not part of the result. */
static u32 free_map_object_ow_freeMapObjectThunk(u32 object) {
    return call_FreeOverworldMapObject_ow_freeMapObjectThunk(object).r2;
}

/* ow_freeMapObjectThunk: r5 = object -> r2 = callee's r2 */
Next ow_freeMapObjectThunk(void) {
    R2 = free_map_object_ow_freeMapObjectThunk(R5);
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
static void npc_dispatch_lifecycle(u32 npc) {
    u32 state = LD8(npc + NPC_LIFECYCLE_STATE);
    u32 handler = LD32(A_off_80A8804 + state);
    run_lifecycle_handler(handler, npc, state);
}

/* ow_npcDispatchLifecycleState_80A87F0(r5 = NPC object) */
Next ow_npcDispatchLifecycleState_80A87F0(void) {
    npc_dispatch_lifecycle(R5);
    RETURN_TO_CALLER();
}

/* ── ow_npcLoadSpriteAndInit_80A8814 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline u32 call_sprite_load_ow_npcLoadSpriteAndInit_80A8814(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_npcLoadSpriteAndInit_80A8814(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_ow_npcLoadSpriteAndInit_80A8814;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_npcLoadSpriteAndInit_80A8814 call_sprite_loadAnimationData_ow_npcLoadSpriteAndInit_80A8814(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_npcLoadSpriteAndInit_80A8814){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_npcLoadSpriteAndInit_80A8814(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_ow_npcLoadSpriteAndInit_80A8814;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_ow_npcLoadSpriteAndInit_80A8814 call_applyLayerEffectToOWObject_8035694_ow_npcLoadSpriteAndInit_80A8814(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_ow_npcLoadSpriteAndInit_80A8814){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_ow_npcLoadSpriteAndInit_80A8814(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_finishLoad_result;
/* register form: generated wrapper: sprite_finishLoad has no typed C interface yet */
static inline call_sprite_finishLoad_result call_sprite_finishLoad(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_finishLoad);
    return (call_sprite_finishLoad_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_npcLoadSpriteAndInit_80A8814: set up an overworld NPC's sprite.
 * Marks the object as loading (state 3), loads its sprite and animation,
 * applies the layer effect, then marks it ready (state 4) and finishes the load.
 * The original's r5 is replaced by whatever each callee leaves in r5, so the
 * object pointer is tracked through the calls. */
static call_sprite_finishLoad_result ow_npc_load_sprite_and_init(u32 obj) {
    ST8(obj, 3);                                      /* state: loading */

    obj = call_sprite_load_ow_npcLoadSpriteAndInit_80A8814(0x80, 0x1C, 0, obj);    /* load sprite 0x80 with args (0x1C, 0) */
    call_sprite_setAnimation_ow_npcLoadSpriteAndInit_80A8814(0, obj);                 /* start animation 0 */
    obj = call_sprite_loadAnimationData_ow_npcLoadSpriteAndInit_80A8814(obj).r5;      /* load animation frames */
    call_sprite_noShadow_ow_npcLoadSpriteAndInit_80A8814(obj);                        /* no drop shadow */

    call_applyLayerEffectToOWObject_8035694_result_ow_npcLoadSpriteAndInit_80A8814 layer =
        call_applyLayerEffectToOWObject_8035694_ow_npcLoadSpriteAndInit_80A8814(obj + 0xC);   /* layer effect on the sub-object at +0xC */
    obj = layer.r5;
    call_sprite_setPriority_8002E14_ow_npcLoadSpriteAndInit_80A8814(layer.r0, obj);   /* priority taken from the layer result */

    ST8(obj + 8, 4);                                  /* state: ready */
    return call_sprite_finishLoad(obj);
}

/* Adapter: r5 = object pointer. Returns r0..r3 from sprite_finishLoad.
 * The N/Z/C/V flags are the ones sprite_finishLoad left, so they are not set here. */
Next ow_npcLoadSpriteAndInit_80A8814(void) {
    call_sprite_finishLoad_result done = ow_npc_load_sprite_and_init(R5);
    R0 = done.r0;
    R1 = done.r1;
    R2 = done.r2;
    R3 = done.r3;
    RETURN_TO_CALLER();
}

/* ── ow_clearEventFlagAndFreeObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_ow_clearEventFlagAndFreeObject(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_clearEventFlagAndFreeObject;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_clearEventFlagAndFreeObject call_FreeOverworldMapObject_ow_clearEventFlagAndFreeObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_clearEventFlagAndFreeObject){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_clearEventFlagAndFreeObject: 080A8860-080A8870 THUMB, bn6f asm29.s:7443
 * Clears event flag EVENT_5E0, then frees the overworld map object in r5.
 * The callee wrapper leaves the callee's r0-r3, r5 and flags in place. */
#define EVENT_5E0_BANK 5
#define EVENT_5E0_FLAG_ID 0xE0

static void clear_event_flag_and_free_object(u32 object) {
    call_ClearEventFlagFromImmediate_ow_clearEventFlagAndFreeObject(EVENT_5E0_BANK, EVENT_5E0_FLAG_ID);
    call_FreeOverworldMapObject_ow_clearEventFlagAndFreeObject(object);
}

Next ow_clearEventFlagAndFreeObject(void) {
    clear_event_flag_and_free_object(R5);
    RETURN_TO_CALLER();
}

/* ── dispatchTableCall ── */
/* register form: the handler is reached through a code address, and it may overwrite
 * r4-r7, which callers of the dispatcher expect to survive (the original pushes and
 * pops them around the call). r0/r1 hold the handler and table offset, as in the
 * original; r2, r5 and r10 pass straight through to the handler. */
static void call_object_state_handler(u32 handler, u32 stateOffset) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    R0 = handler;
    R1 = stateOffset;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the handler for the object's current state. The byte at object + 8 is the
 * state, stored as a byte offset into the handler table (0, 4, 8 or 12). */
static void dispatch_object_state(u32 object) {
    u32 stateOffset = LD8(object + 8);
    u32 handler = off_80A8884[stateOffset / sizeof(*off_80A8884)];

    call_object_state_handler(handler, stateOffset);
}

/* dispatchTableCall(r5 = object) */
Next dispatchTableCall(void) {
    dispatch_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── ow_initRemovableObject_80A8894 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80A8894;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80A8894 call_sprite_load_sub_80A8894(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sub_80A8894){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A8894(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_80A8894;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80A8894 call_sprite_loadAnimationData_sub_80A8894(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80A8894){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A8894(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_sub_80A8894;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_sub_80A8894 call_applyLayerEffectToOWObject_8035694_sub_80A8894(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_sub_80A8894){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_sub_80A8894;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_80A8894 call_sprite_setPriority_8002E14_sub_80A8894(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_80A8894){ R2 };
}

typedef struct { u32 r2, r10; } call_ow_updateRemovableObject_80A88E2_result;
/* register form: generated wrapper: ow_updateRemovableObject_80A88E2 has no typed C interface yet */
static inline call_ow_updateRemovableObject_80A88E2_result call_ow_updateRemovableObject_80A88E2(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(ow_updateRemovableObject_80A88E2);
    return (call_ow_updateRemovableObject_80A88E2_result){ R2, R10 };
}

/* Field offsets of the removable overworld object (local names, inferred from use here) */
enum {
    REMOVABLE_FLAGS      = 0x00,
    REMOVABLE_TYPE       = 0x05,   /* selects the sprite */
    REMOVABLE_STATE      = 0x08,
    REMOVABLE_POS        = 0x0C,   /* X at +0x0C, Y at +0x10 */
    REMOVABLE_TIMER      = 0x24,
    REMOVABLE_UNK_28     = 0x28,
    REMOVABLE_START_POS  = 0x2C    /* copy of X, Y taken at spawn */
};

/* First-frame setup of a removable overworld object: load its sprite, apply the
 * map layer effect and priority, remember where it spawned, then update it once. */
static void init_removable_object(u32 object) {
    u32 type, sprite_index, x, y;
    call_applyLayerEffectToOWObject_8035694_result_sub_80A8894 layer;
    call_sprite_setPriority_8002E14_result_sub_80A8894 priority;

    ST8(object + REMOVABLE_FLAGS, 3);

    /* sprite category 0x80, index 0x1C, third parameter chosen by object type */
    type = LD8(object + REMOVABLE_TYPE);
    sprite_index = byte_80A88E0[type];
    call_sprite_load_sub_80A8894(0x80, 0x1C, sprite_index, object);
    call_sprite_setAnimation_sub_80A8894(0, object);
    call_sprite_loadAnimationData_sub_80A8894(object);
    call_sprite_noShadow_sub_80A8894(object);

    layer = call_applyLayerEffectToOWObject_8035694_sub_80A8894(object + REMOVABLE_POS);
    priority = call_sprite_setPriority_8002E14_sub_80A8894(layer.r0, object);

    ST32(object + REMOVABLE_UNK_28, 0);
    x = LD32(object + REMOVABLE_POS);
    y = LD32(object + REMOVABLE_POS + 4);
    ST32(object + REMOVABLE_START_POS, x);
    ST32(object + REMOVABLE_START_POS + 4, y);
    ST32(object + REMOVABLE_TIMER, 0);
    ST8(object + REMOVABLE_STATE, 4);

    call_ow_updateRemovableObject_80A88E2(priority.r2, object);
}

/* ow_initRemovableObject_80A8894(r5 = removable object); r2, r10 and r11 are left as the callees set them */
Next ow_initRemovableObject_80A8894(void) {
    /* the sprite routines may overwrite r4-r7, which callers expect to keep */
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    init_removable_object(r5);
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── ow_updateRemovableObject_80A88E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r10; } call_ow_removeObject_result;
/* register form: generated wrapper: ow_removeObject has no typed C interface yet */
static inline call_ow_removeObject_result call_ow_removeObject(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(ow_removeObject);
    return (call_ow_removeObject_result){ R5, R10 };
}

/* register form: generated wrapper: createOWObjectInteractionArea_80037ac has no typed C interface yet */
static inline void call_createOWObjectInteractionArea_80037ac_ow_updateRemovableObject_80A88E2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(createOWObjectInteractionArea_80037ac);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_ow_updateRemovableObject_80A88E2;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_ow_updateRemovableObject_80A88E2 call_sprite_update_ow_updateRemovableObject_80A88E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_ow_updateRemovableObject_80A88E2){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Re-create a removable overworld object: remove its current instance, register its
 * interaction area at its position again, reset the field at +0x28 and update its sprite.
 * The r2 and r10 that callers read are left behind by the callees. */
static void update_removable_object(u32 r2, u32 object) {
    object = call_ow_removeObject(r2, object).r5;

    u32 x = LD32(object + 0xC);
    u32 y = LD32(object + 0x10);
    u32 z = LD32(object + 0x14);
    call_createOWObjectInteractionArea_80037ac_ow_updateRemovableObject_80A88E2(x, y, z, 0x80A,
                                               OW_OBJECT_INTERACTION_AREA_FLAG_0x40000,
                                               OW_OBJECT_INTERACTION_AREA_FLAG_0x10000,
                                               object + 0x28);

    /* cleared after the area is created, which was given this field's address */
    ST32(object + 0x28, 0);
    call_sprite_update_ow_updateRemovableObject_80A88E2(object);
}

/* ow_updateRemovableObject_80A88E2(r2, r5 = overworld object) -> r2, r10 */
Next ow_updateRemovableObject_80A88E2(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    update_removable_object(R2, R5);
    R4 = saved_r4;   /* the original preserves r4-r6; the calls above reuse them */
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ow_riseAndFadeEffectTick_80A8918 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_sub_80A8918(u32 color_shader, u32 header) {
    set_color_shader(color_shader, G(ObjectHeader, header));
}

typedef struct { u32 r5; } call_FreeOverworldMapObject_result_sub_80A8918;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_sub_80A8918 call_FreeOverworldMapObject_sub_80A8918(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_sub_80A8918){ R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_sub_80A8918;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80A8918 call_sprite_update_sub_80A8918(u32 r5) {
    R5 = r5;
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
static void update_rising_fade_effect(u32 obj) {
    u32 step = LD32(obj + FX_TIMER) >> 1;
    u32 rise = byte_80A895C[step];

    if (rise != FX_END) {
        ST32(obj + FX_RISE_POS, LD32(obj + FX_RISE_POS) + (rise << 16));

        /* same intensity on all three 5-bit color channels (a shade of gray) */
        u32 level = byte_80A8970[(LD32(obj + FX_TIMER) >> 1)];
        u32 color = level | (level << 5) | (level << 10);
        call_sprite_setColorShader_sub_80A8918(color, obj);
    } else {
        obj = call_FreeOverworldMapObject_sub_80A8918(obj).r5;
    }

    /* the timer and sprite still advance on the frame the object is freed */
    ST32(obj + FX_TIMER, LD32(obj + FX_TIMER) + 1);
    call_sprite_update_sub_80A8918(obj);
}

/* ow_riseAndFadeEffectTick_80A8918(r5 = overworld map object) -> r2 (as left by sprite_update) */
Next ow_riseAndFadeEffectTick_80A8918(void) {
    update_rising_fade_effect(R5);
    RETURN_TO_CALLER();
}

/* ── ow_npcReleaseMapObjectSlot_80A8980 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_npcReleaseMapObjectSlot_80A8980;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_npcReleaseMapObjectSlot_80A8980 call_FreeOverworldMapObject_ow_npcReleaseMapObjectSlot_80A8980(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_npcReleaseMapObjectSlot_80A8980){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Release a map object slot by freeing its overworld map object.
 * FreeOverworldMapObject leaves r0-r3 and the flags as its own result, and the
 * original does nothing after the call that touches them, so they pass through. */
static void release_map_object_slot_ow_npcReleaseMapObjectSlot_80A8980(u32 map_object_slot) {
    call_FreeOverworldMapObject_ow_npcReleaseMapObjectSlot_80A8980(map_object_slot);
}

/* ow_npcReleaseMapObjectSlot_80A8980 (0x080A8980): saves r4-r7 and lr on entry and
 * restores them on exit, so the callee's changes to them are undone. */
Next ow_npcReleaseMapObjectSlot_80A8980(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    release_map_object_slot_ow_npcReleaseMapObjectSlot_80A8980(saved_r5);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── ow_removeObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShadowClearResult clear_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_removeShadow calls its typed function clear_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_removeShadow_ow_removeObject(u32 object) {
    clear_shadow_flags(G(ObjectHeader, object));
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_ow_removeObject;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ow_removeObject call_PlaySoundEffect_ow_removeObject(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ow_removeObject){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r4, r6, r7; } call_ow_getEventFlagIds_result;
/* register form: generated wrapper: ow_getEventFlagIds has no typed C interface yet */
static inline call_ow_getEventFlagIds_result call_ow_getEventFlagIds(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_getEventFlagIds);
    return (call_ow_getEventFlagIds_result){ R0, R1, R4, R6, R7 };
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
static void remove_map_object(OverworldMapObject *object, u32 sound_r2) {
    if (!(object->ExtraWord28 & OBJ_FLAG_REMOVABLE))
        return;

    bool alternate = object->Param2 != 0;

    call_sprite_removeShadow_ow_removeObject((u32)(uintptr_t)object);
    object->CurState = OBJ_STATE_REMOVED;
    call_PlaySoundEffect_ow_removeObject(alternate ? OBJ_REMOVE_ALT_SOUND : SOUND_UNK_73, sound_r2);

    /* each event flag index maps to a pair of flags, one per removal kind */
    call_ow_getEventFlagIds_result flags =
        call_ow_getEventFlagIds(object->Param1);

    if (alternate) {
        call_SetEventFlag_ow_removeObject(flags.r1);
        call_e_addByteSaturatingAt5(1);
    } else {
        call_SetEventFlag_ow_removeObject(flags.r0);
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
/* Offset of the state byte in a moving object; it already holds a table byte offset (0, 4, 8). */
enum { MOVING_OBJECT_STATE = 0x08 };

/* register form: call through a table address; the state handlers may change r4-r7, which this
 * dispatcher must hand back to its callers untouched (r5 is also the handlers' object pointer). */
static void call_moving_object_handler(u32 handler, u32 state) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run the overworld moving object's current state:
 * 0 = ow_initFlyingObjectSpawn_80A89FC, 4 = step the object and free it at the end, 8 = ow_freeMovingObjectState_80A8A74. */
static void dispatch_moving_object_state(u32 object) {
    u32 state = LD8(object + MOVING_OBJECT_STATE);
    u32 handler = off_80A89F0[state / sizeof(*off_80A89F0)];

    call_moving_object_handler(handler, state);
}

/* ow_dispatchMovingObjectState_80A89DC(r5 = moving object) */
Next ow_dispatchMovingObjectState_80A89DC(void) {
    dispatch_moving_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── ow_initFlyingObjectSpawn_80A89FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80A89FC;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80A89FC call_sprite_load_sub_80A89FC(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sub_80A89FC){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A89FC(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_80A89FC;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80A89FC call_sprite_loadAnimationData_sub_80A89FC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80A89FC){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A89FC(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

void update_movement_angle(u32 object);
/* generated wrapper: object_updateMovementAngle calls its typed function update_movement_angle directly (C values, no guest registers) */
static inline void call_object_updateMovementAngle_sub_80A89FC(u32 object) {
    update_movement_angle(object);
}

void step_moving_object(u32 object);
/* generated wrapper: ow_stepMovingObjectAndFreeAtEnd_80A8A50 calls its typed function step_moving_object directly (C values, no guest registers) */
static inline void call_ow_stepMovingObjectAndFreeAtEnd_80A8A50(u32 object) {
    step_moving_object(object);
}

/* Spawn setup for a moving overworld object: load its sprite, face it along its
 * angle, advance its movement angle a few steps, then run its first movement step.
 * r2/r10/r11 are left as that final step leaves them. */
static void init_moving_object(OverworldMapObject *obj) {
    obj->Flags = 3;                                        /* object flags */

    call_sprite_load_sub_80A89FC(0x80, 0x1C, 0x6A, (u32)(uintptr_t)obj);

    /* round the 256-step angle to the nearest of 8 directions */
    u32 direction = (((u32)obj->Param1 + 0x10) >> 5) & 7;
    call_sprite_setAnimation_sub_80A89FC(byte_80A8A48[direction], (u32)(uintptr_t)obj);
    call_sprite_loadAnimationData_sub_80A89FC((u32)(uintptr_t)obj);
    call_sprite_noShadow_sub_80A89FC((u32)(uintptr_t)obj);

    obj->Timer = 0;
    obj->CurState = 4;

    for (int i = 0; i < 4; i++)
        call_object_updateMovementAngle_sub_80A89FC((u32)(uintptr_t)obj);

    call_ow_stepMovingObjectAndFreeAtEnd_80A8A50((u32)(uintptr_t)obj);
}

/* ow_initFlyingObjectSpawn_80A89FC(r5 = object) */
Next ow_initFlyingObjectSpawn_80A89FC(void) {
    init_moving_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_stepMovingObjectAndFreeAtEnd_80A8A50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void update_movement_angle(u32 object);
/* generated wrapper: object_updateMovementAngle calls its typed function update_movement_angle directly (C values, no guest registers) */
static inline u32 call_object_updateMovementAngle(u32 object) {
    update_movement_angle(object);
    return object;
}

typedef struct { u32 r5; } call_FreeOverworldMapObject_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50 call_FreeOverworldMapObject_ow_stepMovingObjectAndFreeAtEnd_80A8A50(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_stepMovingObjectAndFreeAtEnd_80A8A50){ R5 };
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
    object = call_object_updateMovementAngle(object);

    if (LDS16(object + MOVING_OBJECT_FRAMES_LEFT) <= 0)
        object = call_FreeOverworldMapObject_ow_stepMovingObjectAndFreeAtEnd_80A8A50(object).r5;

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
static inline call_FreeOverworldMapObject_result_ow_freeMovingObjectState_80A8A74 call_FreeOverworldMapObject_ow_freeMovingObjectState_80A8A74(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_freeMovingObjectState_80A8A74){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_freeMovingObjectState_80A8A74: tail-style pass-through to FreeOverworldMapObject.
 * The callee's results (r0-r3 and the N/Z/C/V flags) are left in place by the call,
 * and the callee preserves r4-r7, so this function computes nothing of its own. */
static void free_moving_object_state(u32 r5) {
    call_FreeOverworldMapObject_ow_freeMovingObjectState_80A8A74(r5);
}

/* ow_freeMovingObjectState_80A8A74 (080A8A74): r5 -> FreeOverworldMapObject; returns to caller. */
Next ow_freeMovingObjectState_80A8A74(void) {
    free_moving_object_state(R5);
    RETURN_TO_CALLER();
}

/* ── object_updateMovementAngle ── */
/* Offsets of the moving object's fields used here */
enum {
    MOVER_ANGLE = 0x04,  /* u8: heading, used to index the sine/cosine tables */
    MOVER_SPEED = 0x05,  /* u8: distance multiplier */
    MOVER_TIMER = 0x06,  /* s16: movement frames remaining */
    MOVER_X     = 0x0C,  /* 32-bit fixed-point position */
    MOVER_Y     = 0x10
};

/* Advance the object one frame along its heading and tick its movement timer. */
void update_movement_angle(u32 object) {
    u32 table_offset = LD8(object + MOVER_ANGLE) * 2;   /* tables hold s16 entries */
    s32 sine = (s16)math_sinTable[table_offset / sizeof(*math_sinTable)];
    s32 cosine = math_cosTable[table_offset / sizeof(*math_cosTable)];
    u32 speed = LD8(object + MOVER_SPEED);

    /* X follows the sine, Y follows the cosine */
    u32 step_x = (sine * speed) << 6;
    u32 step_y = (cosine * speed) << 6;

    ST32(object + MOVER_X, LD32(object + MOVER_X) + step_x);
    ST32(object + MOVER_Y, LD32(object + MOVER_Y) + step_y);

    /* count down, but never take the timer below zero */
    s32 frames_left = LDS16(object + MOVER_TIMER);
    if (frames_left >= 1)
        ST16(object + MOVER_TIMER, frames_left - 1);
}

/* object_updateMovementAngle(r5 = object) */
Next object_updateMovementAngle(void) {
    update_movement_angle(R5);
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowUpdateObjectFromRecord_80A8AB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6; } call_ow_cybercrowGetCrowRecord_result;
/* register form: generated wrapper: ow_cybercrowGetCrowRecord has no typed C interface yet */
static inline call_ow_cybercrowGetCrowRecord_result call_ow_cybercrowGetCrowRecord(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_cybercrowGetCrowRecord);
    return (call_ow_cybercrowGetCrowRecord_result){ R0, R4, R5, R6 };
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
    u32 record = crow.r0;
    u32 obj = crow.r5;

    u32 x = LD32(record + 8);
    u32 y = LD32(record + 0xC);
    u32 z = LD32(record + 0x10);
    ST32(obj + 0xC, x);
    ST32(obj + 0x10, y);
    ST32(obj + 0x14, z);

    /* the state byte is a byte offset into the handler table */
    u32 state = LD8(obj + 8);
    call_cybercrow_state_handler(off_80A8AE8[state / sizeof(*off_80A8AE8)], state, z, record);

    x = LD32(obj + 0xC);
    y = LD32(obj + 0x10);
    z = LD32(obj + 0x14);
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
static inline void call_sprite_load_sub_80A8AF4(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
}

u32 dir_to_anim_index(BattleObject *object_addr);
/* generated wrapper: sprite_dirToAnimIndex calls its typed function dir_to_anim_index directly (C values, no guest registers) */
static inline u32 call_sprite_dirToAnimIndex_sub_80A8AF4(BattleObject *object_addr) {
    return dir_to_anim_index(object_addr);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80A8AF4(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_80A8AF4;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80A8AF4 call_sprite_loadAnimationData_sub_80A8AF4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80A8AF4){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80A8AF4(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r10, r11; } call_ow_cybercrowDispatchBehavior_80A8B2C_result;
/* register form: generated wrapper: ow_cybercrowDispatchBehavior_80A8B2C has no typed C interface yet */
static inline call_ow_cybercrowDispatchBehavior_80A8B2C_result call_ow_cybercrowDispatchBehavior_80A8B2C(u32 r2, u32 r4, u32 r5, u32 r6, u32 r7) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ow_cybercrowDispatchBehavior_80A8B2C);
    return (call_ow_cybercrowDispatchBehavior_80A8B2C_result){ R10, R11 };
}

/* Fields of the Cybercrow's overworld object set up here */
enum {
    CROW_FLAGS      = 0x00,
    CROW_ANIM_INDEX = 0x07,
    CROW_STATE      = 0x08,
    CROW_WORD_24    = 0x24
};

enum {
    CROW_INITIAL_FLAGS = 3,
    CROW_INITIAL_STATE = 4
};

/* sprite_load arguments for the Cybercrow's sprite */
enum {
    CROW_SPRITE_LOAD_MODE = 0x80,
    CROW_SPRITE_CATEGORY  = 0x1C,
    CROW_SPRITE_INDEX     = 0x66
};

/* Initialise the overworld Cybercrow: load its sprite, face it the right way
 * without a shadow, then run its behaviour for the first time.
 * r4, r6 and r7 are context that the callees read. */
static void init_cybercrow(u32 r4, u32 crow, u32 r6, BattleObject *r7) {
    ST8(crow + CROW_FLAGS, CROW_INITIAL_FLAGS);

    call_sprite_load_sub_80A8AF4(CROW_SPRITE_LOAD_MODE, CROW_SPRITE_CATEGORY, CROW_SPRITE_INDEX, crow);

    u32 anim_index = call_sprite_dirToAnimIndex_sub_80A8AF4(r7);
    ST8(crow + CROW_ANIM_INDEX, anim_index);
    call_sprite_setAnimation_sub_80A8AF4(anim_index, crow);

    /* the dispatcher receives the r2 left by the animation data load */
    u32 anim_r2 = call_sprite_loadAnimationData_sub_80A8AF4(crow).r2;
    call_sprite_noShadow_sub_80A8AF4(crow);

    ST32(crow + CROW_WORD_24, 0);
    ST8(crow + CROW_STATE, CROW_INITIAL_STATE);

    call_ow_cybercrowDispatchBehavior_80A8B2C(anim_r2, r4, crow, r6, (u32)(uintptr_t)r7);
}

/* ow_cybercrowInitObject_80A8AF4(r4, r5 = Cybercrow object, r6, r7) */
Next ow_cybercrowInitObject_80A8AF4(void) {
    init_cybercrow(R4, R5, R6, G(BattleObject, R7));
    RETURN_TO_CALLER();
}

/* ── ow_freeCybercrowObject_80A8B24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_freeCybercrowObject_80A8B24;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_freeCybercrowObject_80A8B24 call_FreeOverworldMapObject_ow_freeCybercrowObject_80A8B24(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_freeCybercrowObject_80A8B24){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free the Cybercrow overworld map object. The original is a bare tail wrapper:
 * it calls FreeOverworldMapObject and returns. The callee's results and flags
 * are left in place, and r4-r7 and lr are restored by the callee's epilogue. */
static void free_cybercrow_map_object(u32 map_object) {
    call_FreeOverworldMapObject_ow_freeCybercrowObject_80A8B24(map_object);
}

/* ow_freeCybercrowObject_80A8B24(r5 = map object) -> returns to caller (lr) */
Next ow_freeCybercrowObject_80A8B24(void) {
    free_cybercrow_map_object(R5);
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowDispatchBehavior_80A8B2C ── */
/* Run one cybercrow behaviour handler through its code address.
 * register form: the handler is not known to preserve r4-r7, and this function's callers
 * rely on them surviving the dispatch, so they are saved and restored around the call. */
static void call_cybercrow_handler(u32 handler, u32 behaviorOffset) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;

    R0 = handler;
    R1 = behaviorOffset;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the cybercrow's current behaviour. Byte 1 of its object header is the behaviour,
 * stored as a byte offset into the handler table (orbit update and two others). */
static void dispatch_cybercrow_behavior(ObjectHeader *cybercrow) {
    u32 behaviorOffset = cybercrow->Index;
    /* ROM table of cybercrow behaviour handler addresses, indexed by byte offset */
    u32 handler = off_80A8B40[behaviorOffset / sizeof(*off_80A8B40)];

    call_cybercrow_handler(handler, behaviorOffset);
}

/* ow_cybercrowDispatchBehavior_80A8B2C(r7 = cybercrow object); r2, r4-r6 and r10 pass to the handler */
Next ow_cybercrowDispatchBehavior_80A8B2C(void) {
    dispatch_cybercrow_behavior(G(ObjectHeader, R7));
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

typedef struct { u32 r0, r5, r7; } call_ow_stepAngleTowardTarget_result;
/* register form: generated wrapper: ow_stepAngleTowardTarget has no typed C interface yet */
static inline call_ow_stepAngleTowardTarget_result call_ow_stepAngleTowardTarget(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(ow_stepAngleTowardTarget);
    return (call_ow_stepAngleTowardTarget_result){ R0, R5, R7 };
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

typedef struct { u32 r5; } call_sprite_changeAnimation_result;
/* register form: generated wrapper: sprite_changeAnimation has no typed C interface yet */
static inline call_sprite_changeAnimation_result call_sprite_changeAnimation(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_changeAnimation);
    return (call_sprite_changeAnimation_result){ R5 };
}

typedef struct { u32 r5; } call_ow_enqueueObjectInteractionArea_result;
/* register form: generated wrapper: ow_enqueueObjectInteractionArea has no typed C interface yet */
static inline call_ow_enqueueObjectInteractionArea_result call_ow_enqueueObjectInteractionArea(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_enqueueObjectInteractionArea);
    return (call_ow_enqueueObjectInteractionArea_result){ R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_object_cybercrowOrbitUpdate;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_cybercrowOrbitUpdate call_sprite_update_object_cybercrowOrbitUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_cybercrowOrbitUpdate){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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
static void update_cybercrow_orbit(u32 r4, u32 obj, u32 r6, u32 r7) {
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
        u32 table_offset = ((heading.r0 >> 8) & 0xFF) * 2;
        s32 cos_value = math_cosTable[table_offset / sizeof(*math_cosTable)];
        s32 sin_value = (s16)math_sinTable[table_offset / sizeof(*math_sinTable)];
        u32 step_x = (cos_value * CROW_STEP_SPEED) << 5;
        u32 step_y = (sin_value * CROW_STEP_SPEED) << 5;
        obj = heading.r5;

        ST32(obj + CROW_X, LD32(obj + CROW_X) - step_x);
        ST32(obj + CROW_Y, LD32(obj + CROW_Y) - step_y);

        /* keep a fixed height above the player */
        u32 player = call_ReadOWPlayerObjectCoords_object_cybercrowOrbitUpdate();
        ST32(obj + CROW_Z, CROW_HEIGHT_ABOVE_PLAYER + player);

        /* face the direction of travel */
        call_ow_refreshObjectSpritePriority_result priority =
            call_ow_refreshObjectSpritePriority(obj);
        call_sprite_dirToAnimIndex_result anim = call_sprite_dirToAnimIndex(priority.r7);
        call_sprite_changeAnimation_result changed =
            call_sprite_changeAnimation(anim.r0, anim.r5);
        obj = call_ow_enqueueObjectInteractionArea(changed.r5).r5;
    }

    call_sprite_update_object_cybercrowOrbitUpdate(obj);
}

Next object_cybercrowOrbitUpdate(void) {
    update_cybercrow_orbit(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowOrbitAndHoverStep_80A8C08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool z, n; } call_ow_cybercrowIsUpdateBlocked_80A8DF0_result_sub_80A8C08;
/* register form: generated wrapper: ow_cybercrowIsUpdateBlocked_80A8DF0 has no typed C interface yet */
static inline call_ow_cybercrowIsUpdateBlocked_80A8DF0_result_sub_80A8C08 call_ow_cybercrowIsUpdateBlocked_80A8DF0_sub_80A8C08(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ow_cybercrowIsUpdateBlocked_80A8DF0);
    return (call_ow_cybercrowIsUpdateBlocked_80A8DF0_result_sub_80A8C08){ R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_calcAngle_800117C_result_sub_80A8C08;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result_sub_80A8C08 call_calcAngle_800117C_sub_80A8C08(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result_sub_80A8C08){ R0 };
}

OWPlayerCoords read_ow_player_coords(void);
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline u32 call_ReadOWPlayerObjectCoords_sub_80A8C08(void) {
    return read_ow_player_coords().z;
}

typedef struct { bool z, n; } call_checkSubEntryHiddenFlag_8002E04_result_sub_80A8C08;
/* register form: generated wrapper: checkSubEntryHiddenFlag_8002E04 has no typed C interface yet */
static inline call_checkSubEntryHiddenFlag_8002E04_result_sub_80A8C08 call_checkSubEntryHiddenFlag_8002E04_sub_80A8C08(u32 r5) {
    R5 = r5;
    GUEST_CALL(checkSubEntryHiddenFlag_8002E04);
    return (call_checkSubEntryHiddenFlag_8002E04_result_sub_80A8C08){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5; } call_FreeOverworldMapObject_result_sub_80A8C08;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_sub_80A8C08 call_FreeOverworldMapObject_sub_80A8C08(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_sub_80A8C08){ R5 };
}

void refresh_object_sprite_priority(OverworldMapObject *object);
/* generated wrapper: ow_refreshObjectSpritePriority calls its typed function refresh_object_sprite_priority directly (C values, no guest registers) */
static inline void call_ow_refreshObjectSpritePriority_sub_80A8C08(u32 object) {
    refresh_object_sprite_priority(G(OverworldMapObject, object));
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_sub_80A8C08;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80A8C08 call_sprite_update_sub_80A8C08(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_80A8C08){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Overworld object position fields (16.16 fixed point) */
#define CROW_X_sub_80A8C08 0x0C
#define CROW_Y_sub_80A8C08 0x10
#define CROW_Z_sub_80A8C08 0x14
#define PLAYER_OBJECT_X 0x1C
#define PLAYER_OBJECT_Y 0x20

#define CROW_HOVER_HEIGHT 0x140000  /* height kept above the player */

/* Fly the cybercrow directly away from the overworld player. */
static void cybercrow_flee_from_player(Toolkit *toolkit, OverworldMapObject *crow) {
    GameState *gameState = toolkit->GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;

    /* heading from the player to the crow */
    u32 dy = (u32)(u32)crow->Y - player->Y;
    u32 dx = (u32)(u32)crow->X - player->X;
    u32 angle = call_calcAngle_800117C_sub_80A8C08(dy, dx).r0 & 0xFF;

    s32 cosine = math_cosTable[angle];
    s32 sine = (s16)math_sinTable[angle];
    u32 stepX = (cosine * 0x80) << 5;
    u32 stepY = (sine * 0x80) << 5;

    crow->X = (u32)(u32)crow->X + stepX;
    crow->Y = (u32)(u32)crow->Y + stepY;
}

/* Per-frame update of a fleeing cybercrow. Unless updates are blocked, move it, and free the
 * object (clearing its active byte) when its hidden-flag check returns Z set. The sprite is
 * animated either way. */
static void update_cybercrow_sub_80A8C08(u32 r4, OverworldMapObject *crow, u32 r6, u32 activeFlagAddr, Toolkit *toolkit) {
    if (call_ow_cybercrowIsUpdateBlocked_80A8DF0_sub_80A8C08(r4, (u32)(uintptr_t)crow, r6, activeFlagAddr).z) {
        cybercrow_flee_from_player(toolkit, crow);

        u32 playerZ = call_ReadOWPlayerObjectCoords_sub_80A8C08();
        crow->Z = CROW_HOVER_HEIGHT + playerZ;

        if (call_checkSubEntryHiddenFlag_8002E04_sub_80A8C08((u32)(uintptr_t)crow).z) {
            ST8(activeFlagAddr, 0);
            call_FreeOverworldMapObject_sub_80A8C08((u32)(uintptr_t)crow);
        }
        call_ow_refreshObjectSpritePriority_sub_80A8C08((u32)(uintptr_t)crow);
    }
    call_sprite_update_sub_80A8C08((u32)(uintptr_t)crow);
}

/* ow_cybercrowOrbitAndHoverStep_80A8C08(r5 = crow object, r7 = its active byte, r10 = toolkit) */
Next ow_cybercrowOrbitAndHoverStep_80A8C08(void) {
    update_cybercrow_sub_80A8C08(R4, G(OverworldMapObject, R5), R6, R7, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── sprite_dirToAnimIndex ── */
/* Pick one of the four directional animations for a sprite.
 * The halfword at +4 of the object is its angle (high byte: 256 steps per turn).
 * The angle is rounded to the nearest quarter turn, and the ROM table maps
 * that quadrant to an animation index (2, 3, 0, 1). */
u32 dir_to_anim_index(BattleObject *object) {
    /* The angle halfword sits at oBattleObject_Params (+4) of the object. */
    u32 angle = LD16((uintptr_t)object + oBattleObject_Params) >> 8;
    u32 quadrant = ((angle + 0x20) >> 6) & 3;   /* + 0x20: round to nearest */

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
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_ow_refreshObjectSpritePriority call_sprite_setPriority_8002E14_ow_refreshObjectSpritePriority(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_ow_refreshObjectSpritePriority){ R2 };
}

/* Recompute an overworld object's sprite priority from the layer it stands on.
 * The word at +0x14 is swapped out temporarily so the layer effect is applied using the
 * height found by the Z-coordinate modifier check, then the original value is restored. */
void refresh_object_sprite_priority(OverworldMapObject *object) {
    u32 coords = (u32)(uintptr_t)object + 0xC;
    u32 saved_z = (u32)object->Z;

    u32 modified_z = call_checkZCoordModifiers_8031612_ow_refreshObjectSpritePriority(coords).r0;
    object->Z = modified_z << 16;

    u32 priority = call_applyLayerEffectToOWObject_8035694_ow_refreshObjectSpritePriority(coords).r0;
    object->Z = saved_z;

    call_sprite_setPriority_8002E14_ow_refreshObjectSpritePriority(priority, (u32)(uintptr_t)object);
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

/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline void call_sprite_loadAnimationData_sprite_changeAnimation(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
}

/* Switch the object's sprite to `animation`, unless it is already the current one
 * (so a running animation is not restarted). Param4 remembers which animation
 * the object last switched to. */
static void change_sprite_animation(u32 animation, BattleObject *object) {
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
static void update_jittering_effect(OverworldMapObject *object, u32 effect) {
    if (LD8(effect) == STATE_COUNTDOWN) {
        s32 timer = (s32)LD16(effect + 2) - 1;
        ST16(effect + 2, timer);
        if (timer > 0)
            return;

        u32 jitter = random_jitter();
        ST16(effect + 4, LD16(effect + 4) + jitter);
    }

    call_sub_8143220_sub_80A8CCC(object->Param1);
}

/* ow_cybercrowWobbleHeadingTick_80A8CCC(r5 = object, r7 = effect state) */
Next ow_cybercrowWobbleHeadingTick_80A8CCC(void) {
    update_jittering_effect(G(OverworldMapObject, R5), R7);
    RETURN_TO_CALLER();
}

/* ── ow_stepAngleTowardTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_calcAngle_800117C_result_ow_stepAngleTowardTarget;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result_ow_stepAngleTowardTarget call_calcAngle_800117C_ow_stepAngleTowardTarget(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result_ow_stepAngleTowardTarget){ R0, R2 };
}

/* Overworld object fields: world position on the ground plane (fixed point). */
enum {
    OW_OBJECT_X = 0x1C,        /* player object */
    OW_OBJECT_Y = 0x20,
    OW_MOVER_X = 0x0C,         /* the object doing the turning (r5) */
    OW_MOVER_Y = 0x10,
    OW_MOVER_STATE_ANGLE = 0x04 /* u16 heading in the state block (r7), 8.8 fixed point */
};

typedef struct {
    u32 angle; /* new heading (only the low 16 bits are stored) */
    u32 step;  /* signed change applied to the heading */
} AngleStep;

/* Turn the object's heading toward the angle defined by its offset from the
 * overworld player, moving by at most maxStep per call. */
static AngleStep step_angle_toward_target(s32 maxStep, u32 mover, u32 state, Toolkit *toolkit) {
    GameState *gameState = toolkit->GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    u32 playerY = LD32((uintptr_t)player + OW_OBJECT_Y);
    u32 playerX = LD32((uintptr_t)player + OW_OBJECT_X);
    u32 dy = LD32(mover + OW_MOVER_Y) - playerY;
    u32 dx = LD32(mover + OW_MOVER_X) - playerX;

    u32 targetAngle = call_calcAngle_800117C_ow_stepAngleTowardTarget(dy, dx).r0 << 8;

    /* Signed 16-bit difference, so the turn takes the shorter way round. */
    s32 diff = (s16)(targetAngle - LD16(state + OW_MOVER_STATE_ANGLE));

    s32 magnitude = diff < 0 ? -diff : diff;
    if (magnitude > maxStep)
        magnitude = maxStep;

    AngleStep result;
    result.step = diff < 0 ? 0u - magnitude : magnitude;
    result.angle = LD16(state + OW_MOVER_STATE_ANGLE) + result.step;
    ST16(state + OW_MOVER_STATE_ANGLE, result.angle);
    return result;
}

/* ow_stepAngleTowardTarget(r0 = max step, r5 = object, r7 = state, r10 = toolkit)
 * -> r0 = new angle, r1 = applied step */
Next ow_stepAngleTowardTarget(void) {
    AngleStep result = step_angle_toward_target((s32)R0, R5, R7, G(Toolkit, R10));
    R0 = result.angle;
    R1 = result.step;
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowCountdownWhileNearPlayer_80A8D42 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_calc_hypotFixed12_result;
/* register form: generated wrapper: calc_hypotFixed12 has no typed C interface yet */
static inline call_calc_hypotFixed12_result call_calc_hypotFixed12(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calc_hypotFixed12);
    return (call_calc_hypotFixed12_result){ R0, R2, R3 };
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
static void cybercrow_countdown_near_player(Toolkit *toolkit, u32 crow, u32 state) {
    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    u32 player_y = LD32((uintptr_t)player + CROW_PLAYER_Y);
    u32 player_x = LD32((uintptr_t)player + CROW_PLAYER_X);
    u32 dy = LD32(crow + CROW_OBJ_Y) - player_y;
    u32 dx = LD32(crow + CROW_OBJ_X) - player_x;
    s32 distance = call_calc_hypotFixed12(dy, dx).r0;

    if (distance < CYBERCROW_PLAYER_RANGE) {
        s32 frames_left = (s32)LD16(state + CROW_STATE_TIMER) - 1;

        ST16(state + CROW_STATE_TIMER, frames_left);
        if (frames_left <= 0)
            ST8(state + CROW_STATE_ACTION, CROW_ACTION_TIMER_EXPIRED);
    } else {
        call_init_setRandomTimer_ow_cybercrowCountdownWhileNearPlayer_80A8D42(LD8(crow + CROW_OBJ_TIMER_ARG));
    }
}

/* ow_cybercrowCountdownWhileNearPlayer_80A8D42(r5 = cybercrow object, r7 = its state, r10 = toolkit) */
Next ow_cybercrowCountdownWhileNearPlayer_80A8D42(void) {
    cybercrow_countdown_near_player(G(Toolkit, R10), R5, R7);
    RETURN_TO_CALLER();
}

/* ── ow_enqueueObjectInteractionArea ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: createOWObjectInteractionArea_80037ac has no typed C interface yet */
static inline void call_createOWObjectInteractionArea_80037ac(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(createOWObjectInteractionArea_80037ac);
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
static u32 enqueue_object_interaction_area(u32 object) {
    u32 x = LD32(object + OBJECT_X_OFFSET);
    u32 y = LD32(object + OBJECT_Y_OFFSET);
    u32 z = LD32(object + OBJECT_Z_OFFSET) - AREA_Z_DROP;

    call_createOWObjectInteractionArea_80037ac(
        x, y, z, AREA_SIZE,
        OW_OBJECT_INTERACTION_AREA_FLAG_0x40000,
        OW_OBJECT_INTERACTION_AREA_FLAG_0x10000,
        object + OBJECT_AREA_VALUE_OFFSET);

    ST32(object + OBJECT_AREA_VALUE_OFFSET, 0);
    return object;
}

/* ow_enqueueObjectInteractionArea(r5 = overworld object) -> r5 (unchanged) */
Next ow_enqueueObjectInteractionArea(void) {
    u32 saved_r4 = R4;   /* the call's arguments overwrite r4 and r6 */
    u32 saved_r6 = R6;
    R5 = enqueue_object_interaction_area(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── npc_triggerCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; bool z, n; } call_check_playerCanAdvanceForward_8034C36_result;
/* register form: generated wrapper: check_playerCanAdvanceForward_8034C36 has no typed C interface yet */
static inline call_check_playerCanAdvanceForward_8034C36_result call_check_playerCanAdvanceForward_8034C36(void) {
    GUEST_CALL(check_playerCanAdvanceForward_8034C36);
    return (call_check_playerCanAdvanceForward_8034C36_result){ R4, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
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

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_npc_triggerCutscene;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_npc_triggerCutscene call_PlaySoundEffect_npc_triggerCutscene(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_npc_triggerCutscene){ R2, R3, R4, R5, R6, R7, R10 };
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

    u32 npc = ahead.r5;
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
        call_init_setRandomTimer(LD8(sound.r5 + 4));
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
static u32 cybercrow_update_blocked_head(void) {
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
static void weather_tornado_dispatch(u32 object, u32 context) {
    R5 = object;
    R10 = context;
    R6 = A_eWeatherCompState;
    /* Handler = table entry selected by the object's state byte. */
    GUEST_CALL_ADDR(LD32(A_off_80A8E88 + LD8(object + 8)));
}

Next owMapObject_weatherTornado_80A8E74(void) {
    weather_tornado_dispatch(R5, R10);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_init_80A8E9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_owMapObject_weatherTornado_init_80A8E9C;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_owMapObject_weatherTornado_init_80A8E9C call_sprite_load_owMapObject_weatherTornado_init_80A8E9C(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_owMapObject_weatherTornado_init_80A8E9C){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_owMapObject_weatherTornado_init_80A8E9C(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_owMapObject_weatherTornado_init_80A8E9C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_owMapObject_weatherTornado_init_80A8E9C call_sprite_loadAnimationData_owMapObject_weatherTornado_init_80A8E9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_owMapObject_weatherTornado_init_80A8E9C){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_owMapObject_weatherTornado_init_80A8E9C(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 layer_priority, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_owMapObject_weatherTornado_init_80A8E9C;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_owMapObject_weatherTornado_init_80A8E9C call_applyLayerEffectToOWObject_8035694_owMapObject_weatherTornado_init_80A8E9C(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_owMapObject_weatherTornado_init_80A8E9C){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_owMapObject_weatherTornado_init_80A8E9C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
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

typedef struct { bool z, n; } call_owMapObject_weatherTornado_isCaught_80A91D4_result;
/* register form: generated wrapper: owMapObject_weatherTornado_isCaught_80A91D4 has no typed C interface yet */
static inline call_owMapObject_weatherTornado_isCaught_80A91D4_result call_owMapObject_weatherTornado_isCaught_80A91D4(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_weatherTornado_isCaught_80A91D4);
    return (call_owMapObject_weatherTornado_isCaught_80A91D4_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; } call_sub_80A8FFC_result;
/* register form: generated wrapper: owMapObject_weatherTornado_free_80A8FFC has no typed C interface yet */
static inline call_sub_80A8FFC_result call_sub_80A8FFC(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_weatherTornado_free_80A8FFC);
    return (call_sub_80A8FFC_result){ R2 };
}

void restore_tornado_state(u32 object, u32 save);
/* generated wrapper: owMapObject_weatherTornado_restoreState_80A9268 calls its typed function restore_tornado_state directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_restoreState_80A9268(u32 object, u32 save) {
    restore_tornado_state(object, save);
}

void load_tornado_params(OverworldMapObject *obj);
/* generated wrapper: owMapObject_weatherTornado_loadParams_80A908C calls its typed function load_tornado_params directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_loadParams_80A908C(OverworldMapObject *obj) {
    load_tornado_params(obj);
}

typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_owMapObject_weatherTornado_active_80A8F08_result;
/* register form: generated wrapper: owMapObject_weatherTornado_active_80A8F08 has no typed C interface yet */
static inline call_owMapObject_weatherTornado_active_80A8F08_result call_owMapObject_weatherTornado_active_80A8F08(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(owMapObject_weatherTornado_active_80A8F08);
    return (call_owMapObject_weatherTornado_active_80A8F08_result){ R2, R8, R9, R10, R11, R12 };
}

/* Initialize the weather-tornado overworld map object: load its sprite and
 * animation data, apply the map-layer palette tint, set its home position,
 * then configure its wandering state based on event-flag BFB and whether
 * the player already caught it. Returns the object address (the entry
 * leaves it in the object register). */

enum {
    TORNADO_STATE_ACTIVE_owMapObject_weatherTornado_init_80A8E9C = 4,
    TORNADO_STATE_CAUGHT = 0xC,
    TORNADO_LAYER_EFFECT_OFFSET = 0xC,  /* no struct: sub-object passed to the layer effect */
    TORNADO_SPRITE_ARG0 = 0x80,         /* sprite_load arguments for the tornado sprite */
    TORNADO_SPRITE_ARG1 = 0x1C,
    TORNADO_SPRITE_ARG2 = 0x6C,
    TORNADO_ANIMATION_IDLE = 0x18
};

#define EVENT_BFB_PAGE   0xB
#define EVENT_BFB_OFFSET 0xFB   /* no named field: low byte of flag 0xBFB */

static u32 owMapObject_weatherTornado_init_impl(OverworldMapObject *obj_addr, u32 sibling, ObjectHeader *header, OverworldNPCObject *obj) {
    header->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);

    /* Load tornado sprite */
    call_sprite_load_owMapObject_weatherTornado_init_80A8E9C(TORNADO_SPRITE_ARG0, TORNADO_SPRITE_ARG1, TORNADO_SPRITE_ARG2, (u32)(uintptr_t)obj_addr);

    /* Set animation */
    call_sprite_setAnimation_owMapObject_weatherTornado_init_80A8E9C(TORNADO_ANIMATION_IDLE, (u32)(uintptr_t)obj_addr);

    /* Load the animation sequence data and clear the shadow flag */
    call_sprite_loadAnimationData_owMapObject_weatherTornado_init_80A8E9C((u32)(uintptr_t)obj_addr);
    call_sprite_noShadow_owMapObject_weatherTornado_init_80A8E9C((u32)(uintptr_t)obj_addr);

    /* Tint the sprite palette for the current overworld map layer */
    call_applyLayerEffectToOWObject_8035694_result_owMapObject_weatherTornado_init_80A8E9C layer_effect =
        call_applyLayerEffectToOWObject_8035694_owMapObject_weatherTornado_init_80A8E9C((u32)(uintptr_t)obj_addr + TORNADO_LAYER_EFFECT_OFFSET);
    /* Apply the priority the layer-effect routine selected */
    call_sprite_setPriority_8002E14_owMapObject_weatherTornado_init_80A8E9C(layer_effect.layer_priority, (u32)(uintptr_t)obj_addr);

    /* Place the tornado at its saved home map coordinates */
    call_owMapObject_weatherTornado_loadHome_80A90B0(obj_addr);

    /* Test event flag BFB - Z set means the flag has NOT been set yet */
    bool flag_result =
        call_TestEventFlagFromImmediate_owMapObject_weatherTornado_init_80A8E9C(EVENT_BFB_PAGE, EVENT_BFB_OFFSET);

    if (flag_result) {
        /* Flag not set: tornado starts dormant */
        obj->Y = 0;
        obj->CurAction = 0;
        obj->X = 1;
    } else {
        /* Flag was set: has the player already caught this tornado? */
        call_owMapObject_weatherTornado_isCaught_80A91D4_result caught_result =
            call_owMapObject_weatherTornado_isCaught_80A91D4((u32)(uintptr_t)obj_addr);
        if (caught_result.z) {
            /* Not caught: restore its previously saved wandering state */
            call_owMapObject_weatherTornado_restoreState_80A9268((u32)(uintptr_t)obj_addr, sibling);
        } else {
            /* Already caught: enter the caught state and finish */
            obj->CurState = TORNADO_STATE_CAUGHT;
            call_sub_80A8FFC((u32)(uintptr_t)obj_addr);
            return (u32)(uintptr_t)obj_addr;
        }
    }

    /* Dormant / not-caught paths: load parameters, mark active, begin movement */
    call_owMapObject_weatherTornado_loadParams_80A908C(obj_addr);
    obj->CurState = TORNADO_STATE_ACTIVE_owMapObject_weatherTornado_init_80A8E9C;
    call_owMapObject_weatherTornado_active_80A8F08((u32)(uintptr_t)obj_addr, sibling);
    return (u32)(uintptr_t)obj_addr;
}

/* owMapObject_weatherTornado_init_80A8E9C(r5 = obj, r6 = sibling) -> r5 */
Next owMapObject_weatherTornado_init_80A8E9C(void) {
    R5 = owMapObject_weatherTornado_init_impl(G(OverworldMapObject, R5), R6, G(ObjectHeader, R5), G(OverworldNPCObject, R5));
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
u32 cutscene_checkOriginalCutsceneScriptPos(Toolkit *toolkit);
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F58 runs its typed function cutscene_checkOriginalCutsceneScriptPos directly (the adapter's statements, no GUEST_CALL) */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result call_cutscene_checkOriginalCutsceneScriptPos_8036F58(void) {
    R2 = cutscene_checkOriginalCutsceneScriptPos(G(Toolkit, R10));
    SET_FLAGS_NZ(R2);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_owMapObject_weatherTornado_active_80A8F08(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r5, r6, r8, r9, r10, r11, r12; } call_owMapObject_weatherTornado_moveOrPause_80A8F48_result;
void tornado_move_or_pause(u32 r5, u32 r6, u32 r10);
/* register form: generated wrapper: owMapObject_weatherTornado_moveOrPause_80A8F48 runs its typed function tornado_move_or_pause directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_weatherTornado_moveOrPause_80A8F48_result call_owMapObject_weatherTornado_moveOrPause_80A8F48(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    tornado_move_or_pause(R5, R6, R10);
    return (call_owMapObject_weatherTornado_moveOrPause_80A8F48_result){ R5, R6, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: owMapObject_weatherTornado_checkHitPlayer_80A91A4 has no typed C interface yet */
static inline void call_owMapObject_weatherTornado_checkHitPlayer_80A91A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_weatherTornado_checkHitPlayer_80A91A4);
}

typedef struct { u32 r5, r6, r8, r9, r10, r11, r12; } call_owMapObject_weatherTornado_setPriority_80A91F4_result;
void tornado_set_priority(u32 obj);
/* register form: generated wrapper: owMapObject_weatherTornado_setPriority_80A91F4 runs its typed function tornado_set_priority directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_weatherTornado_setPriority_80A91F4_result call_owMapObject_weatherTornado_setPriority_80A91F4(u32 r5) {
    R5 = r5;
    tornado_set_priority(R5);
    return (call_owMapObject_weatherTornado_setPriority_80A91F4_result){ R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5; } call_sprite_update_result_owMapObject_weatherTornado_active_80A8F08;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_owMapObject_weatherTornado_active_80A8F08 call_sprite_update_owMapObject_weatherTornado_active_80A8F08(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_owMapObject_weatherTornado_active_80A8F08){ R3, R4, R5 };
}

typedef struct { u32 r2; } call_owMapObject_weatherTornado_saveState_80A9218_result;
u32 tornado_save_state(u32 map_obj, u32 save_buf);
/* register form: generated wrapper: owMapObject_weatherTornado_saveState_80A9218 runs its typed function tornado_save_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_owMapObject_weatherTornado_saveState_80A9218_result call_owMapObject_weatherTornado_saveState_80A9218(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    R2 = tornado_save_state(R5, R6);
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
static void tornado_active_logic(OverworldMapObject *obj, u32 data) {
    u32 cur_r5 = (u32)(uintptr_t)obj;
    u32 cur_r6 = data;

    /* If the "tornado caught before" event has fired, switch to caught state. */
    bool flag = call_TestEventFlagFromImmediate_owMapObject_weatherTornado_active_80A8F08(EVENT_BEF, EVENT_BEF_INDEX);
    if (!flag) {
        obj->CurState = TORNADO_CAUGHT_STATE;
        call_owMapObject_weatherTornado_caught_80A8FA0_result caught =
            call_owMapObject_weatherTornado_caught_80A8FA0(cur_r5, cur_r6);
        cur_r5 = caught.r5;
        cur_r6 = caught.r6;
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
                    cur_r6 = mp.r6;
                    call_owMapObject_weatherTornado_checkHitPlayer_80A91A4(cur_r5);
                }
            }
        }
    }

    /* Common frame-end: set draw priority, refresh sprite, persist state. */
    call_owMapObject_weatherTornado_setPriority_80A91F4_result sp =
        call_owMapObject_weatherTornado_setPriority_80A91F4(cur_r5);
    call_sprite_update_result_owMapObject_weatherTornado_active_80A8F08 su = call_sprite_update_owMapObject_weatherTornado_active_80A8F08(sp.r5);
    call_owMapObject_weatherTornado_saveState_80A9218(su.r5, sp.r6);
}

/* owMapObject_weatherTornado_active_80A8F08(r5 = obj, r6 = data, r10 = ambient) -> r2 r3 r11 */
Next owMapObject_weatherTornado_active_80A8F08(void) {
    tornado_active_logic(G(OverworldMapObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_moveOrPause_80A8F48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_tornado_position(OverworldMapObject *obj);
/* generated wrapper: owMapObject_weatherTornado_step_80A9038 calls its typed function step_tornado_position directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_step_80A9038_owMapObject_weatherTornado_moveOrPause_80A8F48(OverworldMapObject *obj) {
    step_tornado_position(obj);
}

typedef struct { u32 r5, r6, r8, r9, r10, r11, r12; bool z, n; } call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_moveOrPause_80A8F48;
/* register form: generated wrapper: owMapObject_weatherTornado_isBlocked_80A90CC has no typed C interface yet */
static inline call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_moveOrPause_80A8F48 call_owMapObject_weatherTornado_isBlocked_80A90CC_owMapObject_weatherTornado_moveOrPause_80A8F48(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_weatherTornado_isBlocked_80A90CC);
    return (call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_moveOrPause_80A8F48){ R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void repick_direction(u32 tornado, u32 weather_table);
/* generated wrapper: owMapObject_weatherTornado_repickDirection_80A90E4 calls its typed function repick_direction directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_repickDirection_80A90E4(u32 tornado, u32 weather_table) {
    repick_direction(tornado, weather_table);
}

void weather_tornado_pick_direction(u32 obj, u32 weather);
/* generated wrapper: owMapObject_weatherTornado_pickDirection_80A9004 calls its typed function weather_tornado_pick_direction directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_pickDirection_80A9004(u32 obj, u32 weather) {
    weather_tornado_pick_direction(obj, weather);
}

u32 tornado_pause_due(u32 obj);
/* generated wrapper: owMapObject_weatherTornado_isPauseDue_80A9150 calls its typed function tornado_pause_due directly (C values, no guest registers) */
static inline bool call_owMapObject_weatherTornado_isPauseDue_80A9150(u32 obj) {
    u32 result = tornado_pause_due(obj);
    return result == 0;
}

/* Field offsets within the weather-tornado map object */
#define TORNADO_PHASE        9
#define TORNADO_MOVE_TIMER   0x24
#define TORNADO_PAUSE_TIMER  0x25
#define TORNADO_MOVE_INIT    0x26
#define TORNADO_PAUSE_INIT   0x27

/* Decrement the pause countdown; reset the phase when it reaches zero. */
static void tornado_pause_countdown(OverworldMapObject *obj) {
    u32 remaining = (u32)obj->PauseTimer - 1;
    obj->PauseTimer = remaining;
    if (remaining == 0)
        obj->CurAction = 0;
}

/* Advance one frame of the weather-tornado: step along, check for obstacles,
 * re-pick a direction when blocked, and manage the short pause between moves.
 *
 * r10 is received but consumed implicitly by the isBlocked / repickDirection
 * wrappers (they read R10 from the register file). */
void tornado_move_or_pause(u32 r5, u32 r6, u32 r10) {
    (void)r10;
    u32 phase = LD8(r5 + TORNADO_PHASE);

    /* Phase 1+: we are in the pause-between-moves countdown. */
    if (phase != 0) {
        tornado_pause_countdown(G(OverworldMapObject, r5));
        return;
    }

    /* Phase 0: decrement the move-along timer. */
    u32 timer = LD8(r5 + TORNADO_MOVE_TIMER) - 1;
    ST8(r5 + TORNADO_MOVE_TIMER, timer);

    if (timer != 0) {
        /* Still walking – take a step, then test for collision. */
        call_owMapObject_weatherTornado_step_80A9038_owMapObject_weatherTornado_moveOrPause_80A8F48(G(OverworldMapObject, r5));
        call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_moveOrPause_80A8F48 blocked =
            call_owMapObject_weatherTornado_isBlocked_80A90CC_owMapObject_weatherTornado_moveOrPause_80A8F48(r5);
        if (blocked.z)
            return;                       /* path clear – continue next frame */

        /* Blocked: restore timer, choose a new direction. */
        r5 = blocked.r5;
        ST8(r5 + TORNADO_MOVE_TIMER, LD8(r5 + TORNADO_MOVE_INIT));
        call_owMapObject_weatherTornado_repickDirection_80A90E4(r5, blocked.r6);
        return;
    }

    /* Timer expired – pick a fresh direction and decide whether to pause. */
    ST8(r5 + TORNADO_MOVE_TIMER, LD8(r5 + TORNADO_MOVE_INIT));
    call_owMapObject_weatherTornado_pickDirection_80A9004(r5, r6);
    bool pause =
        call_owMapObject_weatherTornado_isPauseDue_80A9150(r5);
    if (pause)
        return;                           /* keep moving immediately */

    /* Start the inter-move pause: enter phase 1, load countdown, tick once. */
    phase = phase + 1;
    ST8(r5 + TORNADO_PHASE, phase);
    ST8(r5 + TORNADO_PAUSE_TIMER, LD8(r5 + TORNADO_PAUSE_INIT));
    tornado_pause_countdown(G(OverworldMapObject, r5));
}

/* owMapObject_weatherTornado_moveOrPause_80A8F48(r5, r6, r10)
 * Outputs r5 r6 r8 r9 r10 r11 r12 are left in place by the callees. */
Next owMapObject_weatherTornado_moveOrPause_80A8F48(void) {
    tornado_move_or_pause(R5, R6, R10);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_caught_80A8FA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_owMapObject_weatherTornado_isCaught_80A91D4_result_owMapObject_weatherTornado_caught_80A8FA0;
/* register form: generated wrapper: owMapObject_weatherTornado_isCaught_80A91D4 has no typed C interface yet */
static inline call_owMapObject_weatherTornado_isCaught_80A91D4_result_owMapObject_weatherTornado_caught_80A8FA0 call_owMapObject_weatherTornado_isCaught_80A91D4_owMapObject_weatherTornado_caught_80A8FA0(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_weatherTornado_isCaught_80A91D4);
    return (call_owMapObject_weatherTornado_isCaught_80A91D4_result_owMapObject_weatherTornado_caught_80A8FA0){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_owMapObject_weatherTornado_caught_80A8FA0(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_owMapObject_weatherTornado_caught_80A8FA0;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_owMapObject_weatherTornado_caught_80A8FA0 call_sprite_loadAnimationData_owMapObject_weatherTornado_caught_80A8FA0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_owMapObject_weatherTornado_caught_80A8FA0){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_owMapObject_weatherTornado_caught_80A8FA0(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_owMapObject_weatherTornado_caught_80A8FA0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_owMapObject_weatherTornado_caught_80A8FA0 call_PlaySoundEffect_owMapObject_weatherTornado_caught_80A8FA0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_owMapObject_weatherTornado_caught_80A8FA0){ R4, R5, R6, R7, R10 };
}

void free_weather_tornado_when_anim_ends(u32 object);
/* generated wrapper: owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4 calls its typed function free_weather_tornado_when_anim_ends directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(u32 object) {
    free_weather_tornado_when_anim_ends(object);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_weatherTornado_caught_80A8FA0(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r4, r5, r6, r10, r11; } call_owMapObject_weatherTornado_active_80A8F08_result_owMapObject_weatherTornado_caught_80A8FA0;
/* register form: generated wrapper: owMapObject_weatherTornado_active_80A8F08 has no typed C interface yet */
static inline call_owMapObject_weatherTornado_active_80A8F08_result_owMapObject_weatherTornado_caught_80A8FA0 call_owMapObject_weatherTornado_active_80A8F08_owMapObject_weatherTornado_caught_80A8FA0(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(owMapObject_weatherTornado_active_80A8F08);
    return (call_owMapObject_weatherTornado_active_80A8F08_result_owMapObject_weatherTornado_caught_80A8FA0){ R4, R5, R6, R10, R11 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_owMapObject_weatherTornado_caught_80A8FA0;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_owMapObject_weatherTornado_caught_80A8FA0 call_sprite_update_owMapObject_weatherTornado_caught_80A8FA0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_owMapObject_weatherTornado_caught_80A8FA0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    TORNADO_STATE_OFFSET = 8,
    TORNADO_STATE_ACTIVE = 0x4,
    TORNADO_STATE_CAUGHT_ANIM = 0xC,
    TORNADO_ANIM_CAUGHT = 0x19,
    TORNADO_SOUND_CAUGHT = 0x160,
    TORNADO_EVENT_FLAG = 0xBEF   /* EVENT_BEF */
};

/* Weather tornado map object, "caught" state.
 * Once the tornado is caught, switch to its caught animation (no shadow), play the
 * sound and move on to waiting for the animation to end. Otherwise, go back to the
 * active state unless the tornado's event flag is set. */
static void weather_tornado_caught(u32 object, u32 r6) {
    if (!call_owMapObject_weatherTornado_isCaught_80A91D4_owMapObject_weatherTornado_caught_80A8FA0(object).z) {
        call_sprite_setAnimation_owMapObject_weatherTornado_caught_80A8FA0(TORNADO_ANIM_CAUGHT, object);
        u32 anim_r2 = call_sprite_loadAnimationData_owMapObject_weatherTornado_caught_80A8FA0(object).r2;  /* still in r2 for the sound call */
        call_sprite_noShadow_owMapObject_weatherTornado_caught_80A8FA0(object);
        ST8(object + TORNADO_STATE_OFFSET, TORNADO_STATE_CAUGHT_ANIM);
        call_PlaySoundEffect_owMapObject_weatherTornado_caught_80A8FA0(TORNADO_SOUND_CAUGHT, anim_r2);
        call_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(object);
    } else if (call_TestEventFlagFromImmediate_owMapObject_weatherTornado_caught_80A8FA0(TORNADO_EVENT_FLAG >> 8,
                                               TORNADO_EVENT_FLAG & 0xFF)) {
        /* event flag is clear */
        ST8(object + TORNADO_STATE_OFFSET, TORNADO_STATE_ACTIVE);
        call_owMapObject_weatherTornado_active_80A8F08_owMapObject_weatherTornado_caught_80A8FA0(object, r6);
    }

    call_sprite_update_owMapObject_weatherTornado_caught_80A8FA0(object);
}

/* owMapObject_weatherTornado_caught_80A8FA0(r5 = map object, r6) */
Next owMapObject_weatherTornado_caught_80A8FA0(void) {
    weather_tornado_caught(R5, R6);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 frame_parameters; } call_sprite_getFrameParameters_result_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4 call_sprite_getFrameParameters_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4){ R0 };
}

typedef struct { u32 object; } call_FreeOverworldMapObject_result_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4 call_FreeOverworldMapObject_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4){ R5 };
}

typedef struct { u32 out0, out1, out2, out3, out4, out5; bool zero, negative, carry, overflow; } call_sprite_update_result_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4 call_sprite_update_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frame-parameter bit set on the last frame of an animation. */
#define TORNADO_FRAME_ANIM_END 0x80

/* Weather tornado map object: free it once its animation ends.
 * The sprite is still updated on the frame in which the object is freed. */
void free_weather_tornado_when_anim_ends(u32 object) {
    u32 frame_parameters = call_sprite_getFrameParameters_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(object).frame_parameters;
    if (frame_parameters & TORNADO_FRAME_ANIM_END)
        object = call_FreeOverworldMapObject_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(object).object;
    call_sprite_update_owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(object);
}

/* owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(r5 = overworld map object) */
Next owMapObject_weatherTornado_freeWhenAnimEnds_80A8FE4(void) {
    free_weather_tornado_when_anim_ends(R5);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_free_80A8FFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_owMapObject_weatherTornado_free_80A8FFC;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_owMapObject_weatherTornado_free_80A8FFC call_FreeOverworldMapObject_owMapObject_weatherTornado_free_80A8FFC(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_owMapObject_weatherTornado_free_80A8FFC){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* owMapObject_weatherTornado_free_80A8FFC: frees a weather tornado map object.
 * Forwards to FreeOverworldMapObject and returns its r2 result. */
static u32 free_weather_tornado_map_object(u32 object_r5) {
    return call_FreeOverworldMapObject_owMapObject_weatherTornado_free_80A8FFC(object_r5).r2;
}

/* owMapObject_weatherTornado_free_80A8FFC(r5 = object) -> r2 */
Next owMapObject_weatherTornado_free_80A8FFC(void) {
    R2 = free_weather_tornado_map_object(R5);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_pickDirection_80A9004 ── */
/* Tornado weather map object: pick a new blowing direction.
 * r5 = the tornado map object, r6 = eWeatherCompState.
 * Draws a random direction (0..7); if it matches the previous direction it is
 * stepped one on (7 wraps to 0). The result is stored as obj+5 and recorded in
 * the weather state's "last direction" slot; obj+0x28 counts the re-picks. */

/* reqBBS_81409D0(a1) -> random value: no generated wrapper covers this call,
 * so use a register-form helper that sets R0, calls, and returns R0. */
static u32 call_reqBBS_81409D0_owMapObject_weatherTornado_pickDirection_80A9004(u32 a1) { /* register form: calls reqBBS_81409D0, which has no typed C interface yet (noted by the tool) */
    R0 = a1;
    GUEST_CALL(reqBBS_81409D0);
    return R0;
}

void weather_tornado_pick_direction(u32 obj, u32 weather) {
    u32 random = call_reqBBS_81409D0_owMapObject_weatherTornado_pickDirection_80A9004(8);
    u32 slot = LD8(obj + 4);

    /* previous direction, kept in the weather state at 0x31 + slot */
    u32 lastIndex = 0x31 + slot;
    u32 prevDir = LD8(weather + lastIndex);

    /* mirror entry at 0x19 + slot is written back with its own index */
    u32 mirrorIndex = 0x19 + slot;
    ST8(weather + mirrorIndex, mirrorIndex);

    u32 dir = random;
    if (dir == prevDir) {
        /* same direction as last time: move one step on, 7 -> 0 */
        if ((s32)dir < 7)
            dir = dir + 1;
        else
            dir = 0;
    }

    ST8(weather + lastIndex, dir);
    ST8(obj + 5, dir);

    ST8(obj + 0x28, LD8(obj + 0x28) + 1);
}

Next owMapObject_weatherTornado_pickDirection_80A9004(void) {
    weather_tornado_pick_direction(R5, R6);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_step_80A9038 ── */
/* Weather tornado map object offsets */
#define oTornado_Mode        0x05
#define oTornado_PosX        0x0C
#define oTornado_PosY        0x10
#define oTornado_Step        0x2C
#define oTornado_AltStep     0x30

/* Advance the tornado's position by one step.
 * The mode byte at +5 selects a movement direction:
 *   0=down-left  1=left  2=down-right(diag)  3=up
 *   4=up-left(diag)  5=right  6=up-right(diag,else)  7=down
 * Modes 0–1,3–5,7 use the primary step size; 2 and default
 * use the alternate diagonal step size at +0x30. */
void step_tornado_position(OverworldMapObject *obj) {
    u32 step     = obj->ExtraWord2c;
    u8  mode     = obj->Param2;
    u32 x        = (u32)obj->X;
    u32 y        = (u32)obj->Y;

    switch (mode) {
    case 0: x += step; y -= step; break;
    case 1: x += step;             break;
    case 3: y += step;             break;
    case 4: x -= step; y += step;  break;
    case 5: x -= step;             break;
    case 7: y -= step;             break;
    default: {
        u32 diag = obj->ExtraWord30;
        if (mode == 2) {
            x += diag;
            y += diag;
        } else {
            x -= diag;
            y -= diag;
        }
        break;
    }
    }

    obj->X = x;
    obj->Y = y;
}

/* owMapObject_weatherTornado_step_80A9038(r5 = object ptr) */
Next owMapObject_weatherTornado_step_80A9038(void) {
    step_tornado_position(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_loadParams_80A908C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 weather_tornado_get_params(OverworldMapObject *object, Toolkit *toolkit_addr);
/* generated wrapper: owMapObject_weatherTornado_getParams_80A916C calls its typed function weather_tornado_get_params directly (C values, no guest registers) */
static inline u32 call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadParams_80A908C(OverworldMapObject *object) {
    return weather_tornado_get_params(object, G(Toolkit, A_eToolkit));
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
    u32 params = call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadParams_80A908C(obj);

    u32 timer = LD32(params);
    obj->ExtraWord2c = timer;
    obj->ExtraWord30 = timer >> 1;

    obj->MoveTimerInit = LD16(params + 4);
    obj->PauseTimerInit = LD16(params + 6);
    obj->Param4 = LD16(params + 0xC);
}

Next owMapObject_weatherTornado_loadParams_80A908C(void) {
    load_tornado_params(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_loadHome_80A90B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 weather_tornado_get_params(OverworldMapObject *object, Toolkit *toolkit_addr);
/* generated wrapper: owMapObject_weatherTornado_getParams_80A916C calls its typed function weather_tornado_get_params directly (C values, no guest registers) */
static inline u32 call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadHome_80A90B0(OverworldMapObject *object) {
    return weather_tornado_get_params(object, G(Toolkit, A_eToolkit));
}

/* Load the tornado's home position: fetch the weather-tornado params for the map
 * object, copy its home X/Y coordinates into the object as 16.16 fixed point,
 * and start its timer/counter at 0x40 (also 16.16).
 *   r5 = map object, r10 = context (passed through to getParams) */
void load_tornado_home(OverworldMapObject *obj) {
    u32 params = call_owMapObject_weatherTornado_getParams_80A916C_owMapObject_weatherTornado_loadHome_80A90B0(obj);

    obj->X = LD16(params + 0x8) << 16;   /* home X */
    obj->Y = LD16(params + 0xA) << 16;   /* home Y */
    obj->Z = 0x40 << 16;                      /* initial state value */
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
static u32 weather_tornado_is_blocked(u32 objectCoord) {
    u32 triggerValue = call_checkCoordinateTrigger_8031a7a(objectCoord + TRIGGER_PROBE_DELTA).triggerValue;
    return triggerValue == TORNADO_TRIGGER_VALUE;
}

/* inputs: the object's base coordinate (passed through to the trigger check)
 * outputs: 0/1 result, nz from that value */
Next owMapObject_weatherTornado_isBlocked_80A90CC(void) {
    u32 blocked = weather_tornado_is_blocked(R5);
    R0 = blocked;
    SET_FLAGS_NZ(blocked);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_repickDirection_80A90E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6, r7; } call_reqBBS_81409D0_result_owMapObject_weatherTornado_repickDirection_80A90E4;
/* register form: generated wrapper: reqBBS_81409D0 has no typed C interface yet */
static inline call_reqBBS_81409D0_result_owMapObject_weatherTornado_repickDirection_80A90E4 call_reqBBS_81409D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_81409D0);
    return (call_reqBBS_81409D0_result_owMapObject_weatherTornado_repickDirection_80A90E4){ R0, R6, R7 };
}

void step_tornado_position(OverworldMapObject *obj);
/* generated wrapper: owMapObject_weatherTornado_step_80A9038 calls its typed function step_tornado_position directly (C values, no guest registers) */
static inline void call_owMapObject_weatherTornado_step_80A9038_owMapObject_weatherTornado_repickDirection_80A90E4(OverworldMapObject *obj) {
    step_tornado_position(obj);
}

typedef struct { u32 r5, r6, r8, r9, r10, r11, r12; bool z, n; } call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_repickDirection_80A90E4;
/* register form: generated wrapper: owMapObject_weatherTornado_isBlocked_80A90CC has no typed C interface yet */
static inline call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_repickDirection_80A90E4 call_owMapObject_weatherTornado_isBlocked_80A90CC_owMapObject_weatherTornado_repickDirection_80A90E4(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_weatherTornado_isBlocked_80A90CC);
    return (call_owMapObject_weatherTornado_isBlocked_80A90CC_result_owMapObject_weatherTornado_repickDirection_80A90E4){ R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Pick a new movement direction for a weather tornado: roll randomly, step,
 * retry until the target tile is walkable, then update the per-weather
 * direction history and bump the spawn counter. */
void repick_direction(u32 tornado, u32 weather_table) {
    u32 r5 = tornado;
    u32 r6 = weather_table;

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
    ST8(r6 + 0x19 + weather, LD8(r6 + 0x31 + weather));
    ST8(r6 + 0x31 + weather, LD8(r5 + 6));

    /* Increment spawn counter */
    ST8(r5 + 0x28, LD8(r5 + 0x28) + 1);
}

/* owMapObject_weatherTornado_repickDirection(r5=tornado, r6=weather_table,
 * r10=context) -> r8 r9 r10 r11 r12 left from isBlocked wrapper */
Next owMapObject_weatherTornado_repickDirection_80A90E4(void) {
    repick_direction(R5, R6);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_isPauseDue_80A9150 ── */
/* Check whether a tornado map object has finished its pause timer.
 * The object keeps a countdown at +0x28; when it has counted down to the
 * threshold stored at +7, the timer is reset to 0 and the caller is told to
 * pause. Returns 1 when the pause fires, 0 otherwise; flags reflect the result
 * (the original's `tst r0, r0`). */
u32 tornado_pause_due(u32 obj) {
    u8 timer = LD8(obj + 0x28);
    u8 threshold = LD8(obj + 7);

    if (timer >= threshold) {
        ST8(obj + 0x28, 0);   /* reset the countdown */
        return 1;
    }
    return 0;
}

/* owMapObject_weatherTornado_isPauseDue_80A9150(r5 = object) -> r0, nz */
Next owMapObject_weatherTornado_isPauseDue_80A9150(void) {
    R0 = tornado_pause_due(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_getParams_80A916C ── */
/* Weather tornado overworld map object: return the address of the parameter
 * record for the current map. The map table (byte_81436B4...) is indexed by
 * map number, except that map group 0x85 (underground) always uses entry 3.
 * Each table entry points to an array of 0x10-byte records; the byte at
 * [object+4] selects which one. */
u32 weather_tornado_get_params(OverworldMapObject *object, Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;

    u32 map_index;
    if (game_state->MapGroup == MAP_GROUP_OVERWORLD)
        map_index = 3;
    else
        map_index = game_state->MapNumber;

    /* The word at off_80A9190 holds the table address, which is off_80A9194. */
    const u32 *table = off_80A9194;
    u32 record = table[map_index];

    u32 slot = (u32)object->Param1 * 0x10;
    return record + slot;
}

/* inputs: r5 = map object, r10 = toolkit; outputs: r0 = parameter record */
Next owMapObject_weatherTornado_getParams_80A916C(void) {
    R0 = weather_tornado_get_params(G(OverworldMapObject, R5), G(Toolkit, R10));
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
static void tornado_check_hit_player(OverworldMapObject *object) {
    /* No tornado weather active: nothing to check. */
    if (call_TestEventFlagFromImmediate_owMapObject_weatherTornado_checkHitPlayer_80A91A4(FLAG_BANK_EVENT_B, FLAG_IDX_BE4))
        return;

    call_ReadOWPlayerObjectCoords_result_owMapObject_weatherTornado_checkHitPlayer_80A91A4 player = call_ReadOWPlayerObjectCoords_owMapObject_weatherTornado_checkHitPlayer_80A91A4();

    u32 hit =
        call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherTornado_checkHitPlayer_80A91A4(
            (u32)object->X,          /* box left/top bound  */
            (u32)object->Y,         /* box right/bottom bound */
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_TestEventFlag_result_owMapObject_weatherTornado_isCaught_80A91D4;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_owMapObject_weatherTornado_isCaught_80A91D4 call_TestEventFlag_owMapObject_weatherTornado_isCaught_80A91D4(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_owMapObject_weatherTornado_isCaught_80A91D4){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Byte in the overworld map object that says which tornado this is (0-2). */
#define TORNADO_OBJECT_INDEX 0x4

/* Test whether this weather tornado has already been caught, by checking its
 * event flag. The answer is left in TestEventFlag's N/Z flags (Z clear when
 * the flag is set). */
static void test_tornado_caught_flag(OverworldMapObject *map_object) {
    u32 tornado_index = map_object->Param1;
    u32 caught_flag = byte_80A91EC[tornado_index];  /* u16 flag table */

    call_TestEventFlag_owMapObject_weatherTornado_isCaught_80A91D4(caught_flag);
}

/* owMapObject_weatherTornado_isCaught_80A91D4(r5 = map object) -> nz */
Next owMapObject_weatherTornado_isCaught_80A91D4(void) {
    test_tornado_caught_flag(G(OverworldMapObject, R5));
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

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_owMapObject_weatherTornado_setPriority_80A91F4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

typedef struct {
    u32 priority;      /* layer-effect result: sprite priority */
    u32 scratch_1;     /* left behind by the layer-effect code */
    u32 object;        /* layer-effect result: object pointer */
    u32 scratch_2, scratch_3, scratch_4, scratch_5, scratch_6, scratch_7, scratch_8;
} call_applyLayerEffectToOWObject_8035694_result_owMapObject_weatherTornado_setPriority_80A91F4;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_owMapObject_weatherTornado_setPriority_80A91F4 call_applyLayerEffectToOWObject_8035694_owMapObject_weatherTornado_setPriority_80A91F4(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_owMapObject_weatherTornado_setPriority_80A91F4){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* EVENT_BE6 (bank 11, flag 0xE6) marks the tornado as a foreground overlay.
 * The layer record sits 0xC bytes into the object. */
enum {
    TORNADO_EVENT_BANK = 0xB,
    TORNADO_EVENT_FLAG_owMapObject_weatherTornado_setPriority_80A91F4 = 0xE6,
    TORNADO_LAYER_RECORD_OFFSET = 0xC
};

/* Weather "tornado" overworld map object: sprite priority update.
 *
 * When the BE6 overlay flag is set, the sprite is forced to priority 1
 * (in front of the map). Otherwise the priority comes from the generic
 * layer-effect code, which is pointed at the object's layer record and
 * returns both the priority and the object pointer for the sprite call. */
void tornado_set_priority(u32 obj) {
    if (call_TestEventFlagFromImmediate_owMapObject_weatherTornado_setPriority_80A91F4(TORNADO_EVENT_BANK, TORNADO_EVENT_FLAG_owMapObject_weatherTornado_setPriority_80A91F4)) {
        /* Flag clear: the tornado is not overlaying, so let the layer effect decide. */
        call_applyLayerEffectToOWObject_8035694_result_owMapObject_weatherTornado_setPriority_80A91F4 effect =
            call_applyLayerEffectToOWObject_8035694_owMapObject_weatherTornado_setPriority_80A91F4(obj + TORNADO_LAYER_RECORD_OFFSET);
        call_sprite_setPriority_8002E14_owMapObject_weatherTornado_setPriority_80A91F4(effect.priority, effect.object);
    } else {
        /* Flag set: the tornado overlays the map, so force high sprite priority. */
        call_sprite_setPriority_8002E14_owMapObject_weatherTornado_setPriority_80A91F4(1, obj);
    }
}

/* owMapObject_weatherTornado_setPriority_80A91F4(object = R5)
 * -> the object's sprite priority is updated */
Next owMapObject_weatherTornado_setPriority_80A91F4(void) {
    tornado_set_priority(R5);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_saveState_80A9218 ── */
/* Copy weather tornado map object state fields into the save buffer,
 * indexed by the object's slot number. Returns the halfword stride (slot * 2). */
u32 tornado_save_state(u32 map_obj, u32 save_buf) {
    u32 slot = LD8(map_obj + 4);  /* slot index within the save buffer */

    /* Five byte-sized state fields */
    ST8(save_buf + 0x28 + slot, LD8(map_obj + 9));
    ST8(save_buf + 0x31 + slot, LD8(map_obj + 5));
    ST8(save_buf + 0x37 + slot, LD8(map_obj + 0x24));
    ST8(save_buf + 0x3A + slot, LD8(map_obj + 0x25));
    ST8(save_buf + 0x3D + slot, LD8(map_obj + 0x28));

    /* Two 32-bit fields stored as their upper halfword (16-bit sign-extended shift) */
    ST16(save_buf + 0x40 + slot * 2, LD32(map_obj + 0xC) >> 16);
    ST16(save_buf + 0x46 + slot * 2, LD32(map_obj + 0x10) >> 16);

    return slot * 2;
}

/* owMapObject_weatherTornado_saveState(r5 = map obj, r6 = save buf) -> r2 */
Next owMapObject_weatherTornado_saveState_80A9218(void) {
    R2 = tornado_save_state(R5, R6);
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherTornado_restoreState_80A9268 ── */
/* Weather tornado map object fields restored here (offsets within the object). */
enum {
    TORNADO_OBJ_SLOT      = 0x04,  /* u8: which tornado's saved slot this is */
    TORNADO_OBJ_FIELD_05  = 0x05,
    TORNADO_OBJ_FIELD_09  = 0x09,
    TORNADO_OBJ_X         = 0x0C,  /* s32, 16.16 fixed point */
    TORNADO_OBJ_Y         = 0x10,  /* s32, 16.16 fixed point */
    TORNADO_OBJ_FIELD_24  = 0x24,
    TORNADO_OBJ_FIELD_25  = 0x25,
    TORNADO_OBJ_FIELD_28  = 0x28
};

/* Saved-state block: one array per field, indexed by tornado slot. */
enum {
    TORNADO_SAVE_FIELD_09 = 0x28,  /* u8[] */
    TORNADO_SAVE_FIELD_05 = 0x31,  /* u8[] */
    TORNADO_SAVE_FIELD_24 = 0x37,  /* u8[] */
    TORNADO_SAVE_FIELD_25 = 0x3A,  /* u8[] */
    TORNADO_SAVE_FIELD_28 = 0x3D,  /* u8[] */
    TORNADO_SAVE_X        = 0x40,  /* s16[], whole units */
    TORNADO_SAVE_Y        = 0x46   /* s16[], whole units */
};

/* Reload a weather tornado's state and position from its saved slot. */
void restore_tornado_state(u32 object, u32 save) {
    u32 slot = LD8(object + TORNADO_OBJ_SLOT);
    s32 x, y;

    ST8(object + TORNADO_OBJ_FIELD_09, LD8(save + TORNADO_SAVE_FIELD_09 + slot));
    ST8(object + TORNADO_OBJ_FIELD_05, LD8(save + TORNADO_SAVE_FIELD_05 + slot));
    ST8(object + TORNADO_OBJ_FIELD_24, LD8(save + TORNADO_SAVE_FIELD_24 + slot));
    ST8(object + TORNADO_OBJ_FIELD_25, LD8(save + TORNADO_SAVE_FIELD_25 + slot));
    ST8(object + TORNADO_OBJ_FIELD_28, LD8(save + TORNADO_SAVE_FIELD_28 + slot));

    /* Positions are saved as whole units; widen them back to 16.16. */
    x = LDS16(save + TORNADO_SAVE_X + slot * 2);
    ST32(object + TORNADO_OBJ_X, x << 16);
    y = LDS16(save + TORNADO_SAVE_Y + slot * 2);
    ST32(object + TORNADO_OBJ_Y, y << 16);
}

/* owMapObject_weatherTornado_restoreState_80A9268(r5 = map object, r6 = saved state) */
Next owMapObject_weatherTornado_restoreState_80A9268(void) {
    restore_tornado_state(R5, R6);
    RETURN_TO_CALLER();
}

/* ── battle_weatherCompDispatch_80A92B8 ── */
/* Weather-comparison state machine dispatcher (0x080A92B8).
 *
 * r5 holds a battle object; the byte at offset +8 selects the current weather
 * state and indexes the handler table off_80A92CC:
 *   0: sprite_initBeastSp   1: boss_updateStateByStoryFlags_80A931C
 *   2: sub_80A9360          3: freeOverworldMapObject_trampoline_80A93D0
 * Before the call, r6 is loaded with the address of the shared state block
 * eWeatherCompState, and r10 is passed through to the handler untouched. */

/* register form: the handler is chosen at run time from the jump table
 * off_80A92CC, and it expects the object in r5, the shared state block
 * address in r6 and r10 passed through — none of which typed parameters
 * can express. r0 keeps the raw table entry exactly as the original's
 * `mov lr, pc; bx r0` leaves it. */
static void weather_dispatch_handler(u32 object, u32 r10_value) {
    u32 state = LD8(object + 8);
    u32 handler = LD32(A_off_80A92CC + state);

    R0 = handler;             /* table entry (Thumb address), as in the original */
    R1 = state;               /* the state byte the dispatch was based on */
    R5 = object;              /* object work area, also visible to the handler */
    R6 = A_eWeatherCompState; /* shared weather state block */
    R10 = r10_value;          /* passed through to every handler */
    GUEST_CALL_ADDR(handler);
}

/* Typed body: everything the callers observe (r2-r5, r8-r12) is whatever the
 * chosen handler leaves behind, so there is nothing to compute or return. */
static void sub_80A92B8_body(u32 object, u32 r10_value) {
    weather_dispatch_handler(object, r10_value);
}

/* battle_weatherCompDispatch_80A92B8(r5 = object, r10) -> r2 r3 r4 r5 r8 r9 r10 r11 r12 */
Next battle_weatherCompDispatch_80A92B8(void) {
    sub_80A92B8_body(R5, R10);
    RETURN_TO_CALLER();
}

/* ── sprite_initBeastSp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result call_sprite_load_sprite_initBeastSp(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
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
static inline call_sprite_setPriority_8002E14_result_sprite_initBeastSp call_sprite_setPriority_8002E14_sprite_initBeastSp(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sprite_initBeastSp){ R1, R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sprite_initBeastSp(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_sub_80A931C_result;
/* register form: generated wrapper: boss_updateStateByStoryFlags_80A931C has no typed C interface yet */
static inline call_sub_80A931C_result call_sub_80A931C(u32 r5) {
    R5 = r5;
    GUEST_CALL(boss_updateStateByStoryFlags_80A931C);
    return (call_sub_80A931C_result){ R2, R8, R9, R10, R11, R12 };
}

/* Initialise the Beast Out sprite state (r5) for its owning object (r6).
 *
 * Everything this function leaves behind for its caller (r2/r3/r8-r12) comes
 * from the final call to boss_updateStateByStoryFlags_80A931C, whose wrapper leaves those registers in
 * place; r10 passes straight through to that helper unchanged. r4-r7 are
 * saved and restored by the original's push/pop, so they end up exactly as
 * they entered and need no handling here. */
static void init_beast_out_sprite(OverworldMapObject *sprite, u32 owner) {
    /* Sprite kind: Beast Out. */
    sprite->Flags = 3;

    /* Load the Beast Out graphics (128x28 tiles, 0x6C-byte stride). */
    call_sprite_load_sprite_initBeastSp(0x80, 0x1C, 0x6C, (u32)(uintptr_t)sprite);

    /* Animation, animation data and shadow removal all come from the sprite. */
    call_sprite_setAnimation_sprite_initBeastSp(sprite->Param1, (u32)(uintptr_t)sprite);
    call_sprite_loadAnimationData_sprite_initBeastSp((u32)(uintptr_t)sprite);
    call_sprite_noShadow_sprite_initBeastSp((u32)(uintptr_t)sprite);

    /* Priority from the sprite state, palette from the owning object. */
    call_sprite_setPriority_8002E14_sprite_initBeastSp(sprite->Param2, (u32)(uintptr_t)sprite);
    call_sprite_setPalette_sprite_initBeastSp(LD8(owner + 0x1C), (u32)(uintptr_t)sprite);

    /* Reset the animation counters and set the frame delay. */
    sprite->Param3 = 0;
    sprite->Param4 = 0;
    sprite->Timer = 0;
    sprite->CurState = 4;

    /* Beast Out specific finish-up; its register results belong to our caller. */
    call_sub_80A931C((u32)(uintptr_t)sprite);
}

/* sprite_initBeastSp(r5 = sprite state, r6 = owning object, r10 = context)
 * -> r2 r3 r4 r5 r8 r9 r10 r11 r12 (all left by boss_updateStateByStoryFlags_80A931C, except r4/r5
 * which the original restores to their entry values) */
Next sprite_initBeastSp(void) {
    init_beast_out_sprite(G(OverworldMapObject, R5), R6);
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
static inline call_sprite_setPriority_8002E14_result_sub_80A931C call_sprite_setPriority_8002E14_sub_80A931C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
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

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_80A9360_result;
/* register form: generated wrapper: sub_80A9360 has no typed C interface yet */
static inline call_sub_80A9360_result call_sub_80A9360(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80A9360);
    return (call_sub_80A9360_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_sub_80A93D0_result;
/* register form: generated wrapper: freeOverworldMapObject_trampoline_80A93D0 has no typed C interface yet */
static inline call_sub_80A93D0_result call_sub_80A93D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(freeOverworldMapObject_trampoline_80A93D0);
    return (call_sub_80A93D0_result){ R5 };
}

void reset_sprite_unk2c(u32 object_state);
/* generated wrapper: sprite_setUnk2cToE000000_80A93D8 calls its typed function reset_sprite_unk2c directly (C values, no guest registers) */
static inline void call_sub_80A93D8(u32 object_state) {
    reset_sprite_unk2c(object_state);
}

void animate_oscillation(OverworldMapObject *obj);
/* generated wrapper: battle_animOscillatePos_80A93E8 calls its typed function animate_oscillation directly (C values, no guest registers) */
static inline void call_sub_80A93E8(OverworldMapObject *obj) {
    animate_oscillation(obj);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_sub_80A931C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80A931C call_sprite_update_sub_80A931C(u32 r5) {
    R5 = r5;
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
typedef struct {
    u32 r4; /* entry r4, to restore before returning */
    u32 r5; /* entry r5, to restore before returning */
    u32 r6; /* entry r6, to restore before returning */
    u32 r7; /* entry r7, to restore before returning */
} SavedRegs_sub_80A931C;

static SavedRegs_sub_80A931C sub_80A931C_body(OverworldMapObject *obj, u32 context, u32 r4, u32 r6, u32 r7) {
    SavedRegs_sub_80A931C saved;

    saved.r4 = r4;
    saved.r5 = (u32)(uintptr_t)obj;
    saved.r6 = r6;
    saved.r7 = r7;

    /* TestEventFlagFromImmediate: Z clear when the flag is set. */
    if (!call_TestEventFlagFromImmediate_sub_80A931C(0xB, 0xE6)) {        /* EVENT_BE6 */
        /* Hit reaction: priority 3, state 8, hit sound, hit sub-step. */
        call_sprite_setPriority_8002E14_result_sub_80A931C prio =
            call_sprite_setPriority_8002E14_sub_80A931C(3, (u32)(uintptr_t)obj);
        obj->CurState = 8;
        /* r2 is whatever sprite_setPriority left behind, as in the original. */
        call_PlaySoundEffect_sub_80A931C(SOUND_HIT_6B, prio.r2);
        call_sub_80A9360((u32)(uintptr_t)obj);
    } else if (!call_TestEventFlagFromImmediate_sub_80A931C(0xB, 0xE4)) { /* EVENT_BE4 */
        obj->CurState = 0xC;
        call_sub_80A93D0((u32)(uintptr_t)obj);
    } else {
        call_sub_80A93D8((u32)(uintptr_t)obj);
        call_sub_80A93E8(obj);
    }

    call_sprite_update_sub_80A931C((u32)(uintptr_t)obj);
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

/* ── freeOverworldMapObject_trampoline_80A93D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_sub_80A93D0;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_sub_80A93D0 call_FreeOverworldMapObject_sub_80A93D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_sub_80A93D0){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/*
 * freeOverworldMapObject_trampoline_80A93D0 is a pure trampoline: it forwards the map-object handle in r5
 * straight to FreeOverworldMapObject and lets everything the callee leaves
 * behind (r0-r3, r5, the N/Z/C/V flags and lr) reach its caller unchanged.
 * The original does this with push {lr} / bl / pop {pc}, i.e. a tail call.
 */

/* Perform the forwarded call and hand back everything FreeOverworldMapObject
 * left in the registers and flags. */
static call_FreeOverworldMapObject_result_sub_80A93D0 free_overworld_map_object_via(u32 mapObject)
{
    return call_FreeOverworldMapObject_sub_80A93D0(mapObject);
}

/* freeOverworldMapObject_trampoline_80A93D0(r5 = map object) -> r0 r1 r2 r3 r5, nz c v */
Next freeOverworldMapObject_trampoline_80A93D0(void) {
    call_FreeOverworldMapObject_result_sub_80A93D0 res = free_overworld_map_object_via(R5);

    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    /* nz/c/v and lr are already exactly as FreeOverworldMapObject left them,
     * so there is nothing more to set before returning. */
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk2cToE000000_80A93D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sub_80A93D8(u32 script_param, u32 header) {
    store_script_param(G(ObjectHeader, header), script_param);
}

/* Value written into the sprite record's field 0x2C when an object is reset. */
#define SPRITE_UNK2C_DEFAULT 0x0E000000

/* Reset some sprite field to SPRITE_UNK2C_DEFAULT for the object whose state is passed in.
 * (sprite_setUnk0x2c takes the value in r0 and the object pointer in r5.) */
void reset_sprite_unk2c(u32 object_state) {
    call_sprite_setUnk0x2c_sub_80A93D8(SPRITE_UNK2C_DEFAULT, object_state);
}

/* sprite_setUnk2cToE000000_80A93D8(r5 = object state) -> - */
Next sprite_setUnk2cToE000000_80A93D8(void) {
    reset_sprite_unk2c(R5);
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
            obj->Z = (u32)(u32)obj->Z - ANIM_STEP;
        } else {
            obj->Param3 = 1;
            obj->Param4 = 0;
        }
    } else {
        if (counter < ANIM_PHASE_COUNT) {
            obj->Z = (u32)(u32)obj->Z + ANIM_STEP;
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
static inline void call_sprite_setAnimation_owMapObject_mrWeatherInit_80A9458(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static inline void call_sprite_noShadow_owMapObject_mrWeatherInit_80A9458(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_owMapObject_mrWeatherInit_80A9458(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

u32 map_table_address(BattleObject *objPtr);
/* generated wrapper: map_getPerMapTableRowPtr_80A9570 calls its typed function map_table_address directly (C values, no guest registers) */
static inline u32 call_map_getPerMapTableRowPtr_80A9570(BattleObject *objPtr) {
    return map_table_address(objPtr);
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_owMapObject_mrWeatherInit_80A9458(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_owMapObject_mrWeatherInit_80A9458(u32 object) {
    set_sprite_shadow_flags(G(ObjectHeader, object));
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
static inline bool call_sub_80A9628(u32 object) {
    u32 result = is_object_event_flag_set(G(OverworldMapObject, object));
    return result == 0;
}

void free_overworld_map_object_owMapObject_freeThunk(u32 object);
/* generated wrapper: owMapObject_freeThunk calls its typed function free_overworld_map_object_owMapObject_freeThunk directly (C values, no guest registers) */
static inline void call_owMapObject_freeThunk_owMapObject_mrWeatherInit_80A9458(u32 object) {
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
static void init_mrWeather_object(u32 object, u32 step_arg) {
    u32 row;
    u32 palette;
    u32 has_shadow;
    bool event_set;

    /* Mark the object as Mr. Weather before its sprite is loaded. */
    ST8(object, 3);

    /* Load the sprite and set up its animation, shadow and priority. */
    object = call_sprite_load_owMapObject_mrWeatherInit_80A9458(0x80, 0x1C, 0x6B, object).r5;
    call_sprite_setAnimation_owMapObject_mrWeatherInit_80A9458(0, object);
    object = call_sprite_loadAnimationData_owMapObject_mrWeatherInit_80A9458(object).r5;
    call_sprite_noShadow_owMapObject_mrWeatherInit_80A9458(object);
    call_sprite_setPriority_8002E14_owMapObject_mrWeatherInit_80A9458(2, object);

    /* Copy this object's row from the per-map table. The 16-bit fields
     * are stored in the top half of each 32-bit word. */
    row = call_map_getPerMapTableRowPtr_80A9570(G(BattleObject, object));
    ST32(object + 0x0C, LD16(row) << 16);
    ST32(object + 0x10, LD16(row + 2) << 16);
    ST32(object + 0x14, LD16(row + 4) << 16);
    palette = LD8(row + 7);
    ST8(object + 4, palette);
    call_sprite_setPalette_owMapObject_mrWeatherInit_80A9458(palette, object);

    /* A nonzero shadow flag adds a shadow and updates the layer priority. */
    has_shadow = LD8(row + 6);
    ST8(object + 7, has_shadow);
    if (has_shadow != 0) {
        call_sprite_hasShadow_owMapObject_mrWeatherInit_80A9458(object);
        call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_result_owMapObject_mrWeatherInit_80A9458 layer =
            call_owMapObject_updateLayerPriorityForPlayerZ_80A95EC_owMapObject_mrWeatherInit_80A9458(object);
        object = layer.r5;
        step_arg = layer.r6;
    }

    /* Clear event flag BFC and reset the timer at +0x24. */
    call_ClearEventFlagFromImmediate_owMapObject_mrWeatherInit_80A9458(0x0B, 0xFC);
    ST32(object + 0x24, 0);

    /* If flag BFB is set and the check at owMapObject_mrWeatherReadEventFlag_80A9628 fails, free the
     * object (state 0x0C). Otherwise enter the step state (4). */
    event_set = !call_TestEventFlagFromImmediate_owMapObject_mrWeatherInit_80A9458(0x0B, 0xFB);
    if (event_set && !call_sub_80A9628(object)) {
        ST8(object + 8, 0x0C);
        call_owMapObject_freeThunk_owMapObject_mrWeatherInit_80A9458(object);
        return;
    }
    ST8(object + 8, 4);
    call_object_mrWeatherStep_80A94DC(object, step_arg);
}

/* owMapObject_mrWeatherInit_80A9458 (0x080A9458). Inputs: r5 = object, r6 = step arg.
 * The original's pop restores r4-r6 on return, so they are saved and written back. */
Next owMapObject_mrWeatherInit_80A9458(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    init_mrWeather_object(R5, R6);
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

typedef struct { u32 map_object; u32 toolkit; } call_object_mrWeatherProximityTrigger_80A95A8_result;
/* register form: generated wrapper: object_mrWeatherProximityTrigger_80A95A8 has no typed C interface yet */
static inline call_object_mrWeatherProximityTrigger_80A95A8_result call_object_mrWeatherProximityTrigger_80A95A8(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(object_mrWeatherProximityTrigger_80A95A8);
    return (call_object_mrWeatherProximityTrigger_80A95A8_result){ R5, R10 };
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
        map_object = trigger.map_object;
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

void free_overworld_map_object_owMapObject_freeThunk(u32 object);
/* generated wrapper: owMapObject_freeThunk calls its typed function free_overworld_map_object_owMapObject_freeThunk directly (C values, no guest registers) */
static inline void call_owMapObject_freeThunk(u32 object) {
    free_overworld_map_object_owMapObject_freeThunk(object);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_object_fadeSpriteToWhiteStep;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_fadeSpriteToWhiteStep call_sprite_update_object_fadeSpriteToWhiteStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_fadeSpriteToWhiteStep){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-frame data for the "fade to white" sprite effect. */
#define FADE_TO_WHITE_TABLE       A_byte_80A9544   /* 16 bytes: Y-shift delta per frame; 0xFF = done */
#define FADE_TO_WHITE_COLOR_TABLE A_byte_80A9558   /* 16 bytes: intensity (RGB5 replicated) per frame */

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
static call_sprite_update_result_object_fadeSpriteToWhiteStep fade_to_white_step(OverworldMapObject *obj) {
    u32 step = obj->Timer;
    u32 frame = step >> 1;
    u32 delta = LD8(FADE_TO_WHITE_TABLE + frame);

    if (delta == FADE_COMPLETE_MARKER) {
        /* Fade finished – clear the triggering event flag and free the thunk */
        call_ClearEventFlagFromImmediate_object_fadeSpriteToWhiteStep(FADE_EVENT_BANK, FADE_EVENT_FLAG);
        call_owMapObject_freeThunk((u32)(uintptr_t)obj);
    } else {
        /* Shift Y upward: delta lands in bits [31:16] of the fixed-point Y field */
        obj->Z = (u32)(u32)obj->Z + (delta << 16);

        /* Build a white/gray RGB5 color (each channel gets the same intensity) */
        u32 intensity = LD8(FADE_TO_WHITE_COLOR_TABLE + frame);
        u32 color = intensity | (intensity << 5) | (intensity << 10);
        call_sprite_setColorShader(color, (u32)(uintptr_t)obj);
    }

    /* Advance the step counter and update the sprite (produces r2/r3 outputs) */
    obj->Timer = obj->Timer + 1;
    return call_sprite_update_object_fadeSpriteToWhiteStep((u32)(uintptr_t)obj);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_owMapObject_freeThunk;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_owMapObject_freeThunk call_FreeOverworldMapObject_owMapObject_freeThunk(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_owMapObject_freeThunk){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* owMapObject_freeThunk: tail-thunk around FreeOverworldMapObject.
 *
 * The original just pushes its return address, BLs FreeOverworldMapObject with
 * the map-object pointer passed through in r5, and pops the return address
 * back into PC. Every output of this thunk (r0-r3, r5, nz/c/v) is exactly
 * what FreeOverworldMapObject leaves behind, so the generated wrapper's call
 * already produces all of it in the guest state; nothing is computed here.
 * LR is only the return channel (pop {pc} returns to the caller's address),
 * so it is left to the return mechanism. */

/* Run FreeOverworldMapObject on the object pointer from r5. */
void free_overworld_map_object_owMapObject_freeThunk(u32 object) {
    (void)call_FreeOverworldMapObject_owMapObject_freeThunk(object);
}

Next owMapObject_freeThunk(void) {
    free_overworld_map_object_owMapObject_freeThunk(R5);
    RETURN_TO_CALLER();
}

/* ── map_getPerMapTableRowPtr_80A9570 ── */
/* map_getPerMapTableRowPtr_80A9570: returns the address of an 8-byte-per-row table for the current
 * map, offset by the row index stored in the object's Param1 byte.
 *   index = (mapGroup == 0x85) ? 3 : mapNumber  ->  pick one of four tables
 *   result = table_base + 8 * row_index
 */
u32 map_table_address(BattleObject *objPtr) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 tableIndex = (gameState->MapGroup == MAP_GROUP_OVERWORLD)
                       ? 3
                       : gameState->MapNumber;
    u32 tableBase = off_80A9598[tableIndex];
    u32 rowIndex = objPtr->Param1;
    return tableBase + rowIndex * 8;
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

typedef struct { u32 r2, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_mrWeatherProximityTrigger_80A95A8;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_mrWeatherProximityTrigger_80A95A8 call_PlaySoundEffect_object_mrWeatherProximityTrigger_80A95A8(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_mrWeatherProximityTrigger_80A95A8){ R2, R5, R6, R7, R10 };
}

typedef struct {
    u32 r5;
    u32 r10;
} MrWeatherTriggerResult;

#define EVENT_BFC_FLAG_HI 0xB
#define EVENT_BFC_FLAG_LO 0xFC
#define SFX_MR_WEATHER_TRIGGER 0x1A4
#define TRIGGER_BOX_SIZE (0xC << 16)

/* Mr. Weather's proximity trigger: when the player is on the same floor
 * (coords.r2 matches the object's field 0x14) and inside the trigger box,
 * set event flag BFC, copy the object's value to the menu state, remove its
 * shadow, switch the object to state 8 and play the sound effect.
 * r5 and r10 are returned unchanged unless PlaySoundEffect changes them. */
static MrWeatherTriggerResult mr_weather_proximity_trigger(OverworldMapObject *obj, u32 menuState, u32 r10) {
    MrWeatherTriggerResult out;
    call_ReadOWPlayerObjectCoords_result_object_mrWeatherProximityTrigger_80A95A8 player;
    call_overworldObject_withinBoxCheck_signed_80011D6_result_object_mrWeatherProximityTrigger_80A95A8 box;
    call_PlaySoundEffect_result_object_mrWeatherProximityTrigger_80A95A8 snd;

    out.r5 = (u32)(uintptr_t)obj;
    out.r10 = r10;

    player = call_ReadOWPlayerObjectCoords_object_mrWeatherProximityTrigger_80A95A8();
    if (player.z != (u32)obj->Z)
        return out;

    box = call_overworldObject_withinBoxCheck_signed_80011D6_object_mrWeatherProximityTrigger_80A95A8(
        (u32)obj->X, (u32)obj->Y, player.x, player.y, TRIGGER_BOX_SIZE);
    if (box.inside != 1)
        return out;

    call_SetEventFlagFromImmediate_object_mrWeatherProximityTrigger_80A95A8(EVENT_BFC_FLAG_HI, EVENT_BFC_FLAG_LO);
    ST8(menuState + 4, obj->Param1);
    call_setFlagFromMenuSelection_80A9614(obj);
    call_sprite_removeShadow((u32)(uintptr_t)obj);
    obj->CurState = 8;
    snd = call_PlaySoundEffect_object_mrWeatherProximityTrigger_80A95A8(SFX_MR_WEATHER_TRIGGER, box.extent);

    out.r5 = snd.r5;
    out.r10 = snd.r10;
    return out;
}

/* object_mrWeatherProximityTrigger_80A95A8(r5 = object, r6 = menu state, r10) -> r5, r10
 * r4 is preserved (the original pushes and pops it). */
Next object_mrWeatherProximityTrigger_80A95A8(void) {
    u32 savedR4 = R4;
    MrWeatherTriggerResult res = mr_weather_proximity_trigger(G(OverworldMapObject, R5), R6, R10);
    R5 = res.r5;
    R10 = res.r10;
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── owMapObject_updateLayerPriorityForPlayerZ_80A95EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline u32 call_ReadOWPlayerObjectCoords_owMapObject_updateLayerPriorityForPlayerZ_80A95EC(void) {
    return read_ow_player_coords().z;
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result call_sprite_setPriority_8002E14_owMapObject_updateLayerPriorityForPlayerZ_80A95EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result){ R2 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_owMapObject_updateLayerPriorityForPlayerZ_80A95EC;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_owMapObject_updateLayerPriorityForPlayerZ_80A95EC call_applyLayerEffectToOWObject_8035694_owMapObject_updateLayerPriorityForPlayerZ_80A95EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_owMapObject_updateLayerPriorityForPlayerZ_80A95EC){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Update an overworld map object's sprite layer/priority from the player's
 * current Z position. r5 holds the map object; r10 is context the callees
 * read themselves (it comes out unchanged). */
static void update_map_object_layer_priority(OverworldMapObject *object) {
    /* Objects whose flag byte at +7 is clear are skipped entirely. */
    if (object->Param4 == 0)
        return;

    /* Ask where the player is standing; r2 is the player's layer. */
    u32 playerLayer = call_ReadOWPlayerObjectCoords_owMapObject_updateLayerPriorityForPlayerZ_80A95EC();

    if (playerLayer == 0) {
        /* Player on the low layer: the object simply gets priority 3. */
        call_sprite_setPriority_8002E14_owMapObject_updateLayerPriorityForPlayerZ_80A95EC(3, (u32)(uintptr_t)object);
        return;
    }

    /* Otherwise let the object's sprite (+0xC) pick up the tile's layer
     * effect, then set its priority to the value that call produced. */
    u32 priority = call_applyLayerEffectToOWObject_8035694_owMapObject_updateLayerPriorityForPlayerZ_80A95EC((u32)(uintptr_t)object + 0xC).r0;
    call_sprite_setPriority_8002E14_owMapObject_updateLayerPriorityForPlayerZ_80A95EC(priority, (u32)(uintptr_t)object);
}

/* owMapObject_updateLayerPriorityForPlayerZ_80A95EC
 * inputs: r5 (map object), r10; outputs: r5 r6 r8 r9 r10 r11 r12 are the
 * values the callees leave behind, so the adapter writes nothing itself. */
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

/* Set the event flag selected by the player's current menu selection:
 * r5 points to a work area whose +4 byte is the selection index, which
 * indexes a table of flag IDs at byte_80A9648. SetEventFlag also reads r10. */
void set_selected_event_flag(OverworldMapObject *work) {
    u32 index = (u32)work->Param1 * 2;
    u16 flag_id = byte_80A9648[index / sizeof(*byte_80A9648)];
    call_SetEventFlag_sub_80A9614(flag_id);   /* r10 (some flag context) stays as on entry */
}

/* setFlagFromMenuSelection_80A9614(r5 = work area, r10 = flag context) -> - */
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
/* Byte at +8 of the weather object: current state, stored as a byte offset into the handler table. */
#define WEATHER_OBJECT_STATE 0x8

/* Register form: the state handler is reached through a code address from the jump table.
 * Handlers expect r6 = weather state block (r5, the weather object, is already in place). */
static void call_weather_state_handler(u32 handler, u32 stateOffset, u32 weatherState) {
    R0 = handler;
    R1 = stateOffset;
    R6 = weatherState;
    GUEST_CALL_ADDR(handler);
}

/* Run one frame of the overworld weather object's current state. */
static void update_weather_object(OverworldMapObject *weatherObject) {
    u32 stateOffset = weatherObject->CurState;
    u32 handler = off_80A966C[stateOffset / sizeof(*off_80A966C)];

    call_weather_state_handler(handler, stateOffset, A_eWeatherCompState);
}

/* owMapObject_weatherTickCurrentState_80A9658(r5 = weather object) */
Next owMapObject_weatherTickCurrentState_80A9658(void) {
    update_weather_object(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherOrb_spawnInit_80A9680 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80A9680;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80A9680 call_sprite_load_sub_80A9680(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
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
static inline call_sprite_setPriority_8002E14_result_sub_80A9680 call_sprite_setPriority_8002E14_sub_80A9680(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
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

void weather_orb_step_fade_out_when_due(u32 mapObject, u32 context);
/* generated wrapper: owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8 calls its typed function weather_orb_step_fade_out_when_due directly (C values, no guest registers) */
static inline void call_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(u32 mapObject, u32 context) {
    weather_orb_step_fade_out_when_due(mapObject, context);
}

enum {
    WEATHER_ORB_FLAGS          = 3,      /* written to the object's first byte */
    WEATHER_ORB_ANIMATION      = 8,
    WEATHER_ORB_APPEAR_SOUND   = 0x1B3,
    WEATHER_ORB_NEXT_STATE     = 4
};

/* Set up a weather orb map object: load its sprite, place it on its layer,
 * play its sound and move on to the next state. */
static void init_weather_orb(OverworldMapObject *orb) {
    orb->Flags = WEATHER_ORB_FLAGS;

    call_sprite_load_sub_80A9680(0x80, 0x1C, 0x6B, (u32)(uintptr_t)orb);
    call_sprite_setAnimation_sub_80A9680(WEATHER_ORB_ANIMATION, (u32)(uintptr_t)orb);
    call_sprite_loadAnimationData_sub_80A9680((u32)(uintptr_t)orb);
    call_sprite_noShadow_sub_80A9680((u32)(uintptr_t)orb);

    /* the layer effect is chosen from the data at orb+0xC; its result is the sprite priority */
    u32 priority = call_applyLayerEffectToOWObject_8035694_sub_80A9680((u32)(uintptr_t)orb + 0xC).r0;
    call_sprite_setPriority_8002E14_sub_80A9680(priority, (u32)(uintptr_t)orb);

    orb->Timer = 0;
    call_owMapObject_weatherOrb_recordPlace_80A97F4_result place =
        call_owMapObject_weatherOrb_recordPlace_80A97F4((u32)(uintptr_t)orb);

    call_PlaySoundEffect_sub_80A9680(WEATHER_ORB_APPEAR_SOUND, place.r2);

    orb->CurState = WEATHER_ORB_NEXT_STATE;
    call_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8((u32)(uintptr_t)orb, place.r6);
}

/* owMapObject_weatherOrb_spawnInit_80A9680(r5 = weather orb object); the output registers are left by the callees */
Next owMapObject_weatherOrb_spawnInit_80A9680(void) {
    init_weather_orb(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 mapObject, context, toolkit; } call_owMapObject_weatherOrb_checkRingClosed_80A979C_result;
/* register form: generated wrapper: owMapObject_weatherOrb_checkRingClosed_80A979C has no typed C interface yet */
static inline call_owMapObject_weatherOrb_checkRingClosed_80A979C_result call_owMapObject_weatherOrb_checkRingClosed_80A979C(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(owMapObject_weatherOrb_checkRingClosed_80A979C);
    return (call_owMapObject_weatherOrb_checkRingClosed_80A979C_result){ R5, R6, R10 };
}

u32 weather_orb_is_due_to_fade_out(OverworldMapObject *mapObject, u32 counterData);
/* generated wrapper: owMapObject_weatherOrb_isDueToFadeOut_80A971C calls its typed function weather_orb_is_due_to_fade_out directly (C values, no guest registers) */
static inline bool call_owMapObject_weatherOrb_isDueToFadeOut_80A971C(u32 mapObject, u32 counterData) {
    u32 result = weather_orb_is_due_to_fade_out(G(OverworldMapObject, mapObject), counterData);
    return result == 0;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 spriteDataA, spriteDataB, mapObject; } call_sprite_loadAnimationData_result_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8 call_sprite_loadAnimationData_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 fadeResult, mapObject; } call_object_fadeWhiteUpdate_result_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8;
/* register form: generated wrapper: object_fadeWhiteUpdate has no typed C interface yet */
static inline call_object_fadeWhiteUpdate_result_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8 call_object_fadeWhiteUpdate_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_fadeWhiteUpdate);
    return (call_object_fadeWhiteUpdate_result_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8){ R4, R5 };
}

typedef struct { u32 resultA, resultB, resultC, resultD; bool zero, negative, carry, overflow; } call_sprite_update_result_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8 call_sprite_update_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define WEATHER_ORB_STATE_FADING 8
#define WEATHER_ORB_ANIM_FADE_OUT 7

/* Per-frame step of a weather orb: once it is due, switch it to its fade-out
 * state and animation and start the white fade. The sprite is updated either way.
 * `mapObject` is the orb's map object; `context` is passed on to the orb's checks. */
void weather_orb_step_fade_out_when_due(u32 mapObject, u32 context) {
    call_owMapObject_weatherOrb_checkRingClosed_80A979C_result ring =
        call_owMapObject_weatherOrb_checkRingClosed_80A979C(mapObject, context);
    mapObject = ring.mapObject;

    /* Z clear when the orb is due to fade out */
    if (!call_owMapObject_weatherOrb_isDueToFadeOut_80A971C(mapObject, ring.context)) {
        /* state byte of the orb (battle-object layout assumed for this map object) */
        BattleObject *orb = (BattleObject *)mapObject;
        orb->CurState = WEATHER_ORB_STATE_FADING;
        call_sprite_setAnimation_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(WEATHER_ORB_ANIM_FADE_OUT, mapObject);
        mapObject = call_sprite_loadAnimationData_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(mapObject).mapObject;
        call_sprite_noShadow_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(mapObject);
        mapObject = call_object_fadeWhiteUpdate_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(mapObject).mapObject;
    }

    call_sprite_update_owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(mapObject);
}

/* owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(r5 = map object, r6) */
Next owMapObject_weatherOrb_stepFadeOutWhenDue_80A96C8(void) {
    u32 r4 = R4, r5 = R5, r6 = R6;  /* callees may change these; the caller keeps its own */
    weather_orb_step_fade_out_when_due(r5, r6);
    R4 = r4;
    R5 = r5;
    R6 = r6;
    RETURN_TO_CALLER();
}

/* ── object_updateFadeWhite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 colorRamp, object; } call_object_fadeWhiteUpdate_result;
/* register form: generated wrapper: object_fadeWhiteUpdate has no typed C interface yet */
static inline call_object_fadeWhiteUpdate_result call_object_fadeWhiteUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_fadeWhiteUpdate);
    return (call_object_fadeWhiteUpdate_result){ R4, R5 };
}

typedef struct { u32 out0, out1, out2, out3, out4, object; bool zero, negative, carry, overflow; } call_sprite_update_result_object_updateFadeWhite;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_updateFadeWhite call_sprite_update_object_updateFadeWhite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_updateFadeWhite){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance a battle object's white fade, then its sprite animation.
 * Returns the object as the sprite update left it; the callees' other outputs are left as they are. */
static u32 update_fade_white(u32 object) {
    call_object_fadeWhiteUpdate_result fade = call_object_fadeWhiteUpdate(object);
    call_sprite_update_result_object_updateFadeWhite sprite = call_sprite_update_object_updateFadeWhite(fade.object);
    return sprite.object;
}

/* object_updateFadeWhite(battle object in R5) -> R5 */
Next object_updateFadeWhite(void) {
    R5 = update_fade_white(R5);
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObjectAndClearFlags_80A96FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5; } call_FreeOverworldMapObject_result_sub_80A96FC;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_sub_80A96FC call_FreeOverworldMapObject_sub_80A96FC(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_sub_80A96FC){ R2, R5 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_ClearEventFlagFromImmediate_result_sub_80A96FC;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_sub_80A96FC call_ClearEventFlagFromImmediate_sub_80A96FC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_sub_80A96FC){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* movflag: an event flag number is passed as its high byte (r0) and low byte (r1). */
static void clear_event_flag(u32 flag) {
    call_ClearEventFlagFromImmediate_sub_80A96FC(flag >> 8, flag & 0xFF);
}

/* Free the overworld map object at obj, then clear its related event flags
 * (which also re-enables the PET). */
static void free_map_object_and_clear_flags(u32 obj) {
    call_FreeOverworldMapObject_sub_80A96FC(obj);

    clear_event_flag(EVENT_BE8);
    clear_event_flag(EVENT_PET_DISABLED);
    clear_event_flag(EVENT_1739);
}

/* ow_freeMapObjectAndClearFlags_80A96FC(r5 = overworld map object)
 * r0-r3 and the flags are left as the callees set them. */
Next ow_freeMapObjectAndClearFlags_80A96FC(void) {
    free_map_object_and_clear_flags(R5);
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
u32 weather_orb_is_due_to_fade_out(OverworldMapObject *mapObject, u32 counterData) {
    if (call_TestEventFlagFromImmediate_owMapObject_weatherOrb_isDueToFadeOut_80A971C(WEATHER_ORB_FLAG_GROUP, WEATHER_ORB_FLAG_BE5))
        return 1;
    if (!call_TestEventFlagFromImmediate_owMapObject_weatherOrb_isDueToFadeOut_80A971C(WEATHER_ORB_FLAG_GROUP, WEATHER_ORB_FLAG_BE8))
        return 1;

    /* Otherwise, only the orb whose number matches the current count fades. */
    u32 count = LD8(counterData + 6);
    if (count < WEATHER_ORB_FIRST_INDEX)
        return 0;
    return count - WEATHER_ORB_FIRST_INDEX == mapObject->Param1;
}

/* owMapObject_weatherOrb_isDueToFadeOut(r5 = map object, r6 = counter data) -> Z clear if due */
Next owMapObject_weatherOrb_isDueToFadeOut_80A971C(void) {
    u32 isDue = weather_orb_is_due_to_fade_out(G(OverworldMapObject, R5), R6);
    SET_FLAGS_NZ(isDue);
    RETURN_TO_CALLER();
}

/* ── object_fadeWhiteUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_object_fadeWhiteUpdate(u32 color_shader, u32 header) {
    set_color_shader(color_shader, G(ObjectHeader, header));
}

typedef struct { u32 r5; } call_sub_80A96FC_result;
/* register form: generated wrapper: ow_freeMapObjectAndClearFlags_80A96FC has no typed C interface yet */
static inline call_sub_80A96FC_result call_sub_80A96FC(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_freeMapObjectAndClearFlags_80A96FC);
    return (call_sub_80A96FC_result){ R5 };
}

typedef struct { u32 r4, r5; } call_sprite_update_result_object_fadeWhiteUpdate;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_fadeWhiteUpdate call_sprite_update_object_fadeWhiteUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_fadeWhiteUpdate){ R4, R5 };
}

/* Offsets in the fading object (r5) */
#define FADE_STATE_OFFSET   0x08   /* u8: current state of the object */
#define FADE_TIMER_OFFSET   0x24   /* u32: frames since the fade started */

#define FADE_TABLE_END      0xFF   /* terminator of the brightness table */
#define FADE_DONE_STATE     0x0C

/* One step of an object's fade to white: tint the sprite with a gray color that
 * gets brighter every two frames (byte_80A978C), then advance the timer and
 * update the sprite. At the end of the table the object changes state instead. */
static void fade_white_update(u32 object) {
    u32 step = LD32(object + FADE_TIMER_OFFSET) >> 1;
    u32 level = byte_80A978C[step];

    if (level != FADE_TABLE_END) {
        /* same intensity in all three BGR555 channels */
        u32 color = level | (level << 5) | (level << 10);
        call_sprite_setColorShader_object_fadeWhiteUpdate(color, object);
    } else {
        ST8(object + FADE_STATE_OFFSET, FADE_DONE_STATE);
        object = call_sub_80A96FC(object).r5;
    }

    ST32(object + FADE_TIMER_OFFSET, LD32(object + FADE_TIMER_OFFSET) + 1);
    call_sprite_update_object_fadeWhiteUpdate(object);
}

/* object_fadeWhiteUpdate(r5 = object); r4 and r5 are left as the callees leave them */
Next object_fadeWhiteUpdate(void) {
    fade_white_update(R5);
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
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result_owMapObject_weatherOrb_checkRingClosed_80A979C;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_owMapObject_weatherOrb_checkRingClosed_80A979C call_ReadOWPlayerObjectCoords_owMapObject_weatherOrb_checkRingClosed_80A979C(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_owMapObject_weatherOrb_checkRingClosed_80A979C){ result.x, result.y };
}

BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size);
/* generated wrapper: overworldObject_withinBoxCheck_signed_80011D6 calls its typed function overworld_box_check directly (C values, no guest registers) */
static inline u32 call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherOrb_checkRingClosed_80A979C(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
    return overworld_box_check(x, y, box_x, box_y, size).inside;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

typedef struct { u32 r2, r5, r6, r7, r10; } call_PlaySoundEffect_result_owMapObject_weatherOrb_checkRingClosed_80A979C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_owMapObject_weatherOrb_checkRingClosed_80A979C call_PlaySoundEffect_owMapObject_weatherOrb_checkRingClosed_80A979C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_owMapObject_weatherOrb_checkRingClosed_80A979C){ R2, R5, R6, R7, R10 };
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
static void check_ring_closed(OverworldMapObject *obj, u32 state) {
    u32 step;
    u32 ring_index;
    u32 expected_index;
    u32 obj_x, obj_y;

    if (!call_TestEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(EVENT_BE8 >> 8, EVENT_BE8 & 0xFF))
        return;                                   /* already closed */
    if (LD8(state + 6) < RING_MIN_STEP)
        return;

    ring_index = obj->Param1;
    step = LD8(state + 6);
    expected_index = 0;
    if (step >= RING_INDEX_STEP)
        expected_index = step - RING_INDEX_STEP;
    if (ring_index != expected_index)
        return;

    if (call_TestEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(EVENT_BE4 >> 8, EVENT_BE4 & 0xFF))
        return;

    call_ReadOWPlayerObjectCoords_result_owMapObject_weatherOrb_checkRingClosed_80A979C player = call_ReadOWPlayerObjectCoords_owMapObject_weatherOrb_checkRingClosed_80A979C();
    obj_x = (u32)obj->X;
    obj_y = (u32)obj->Y;
    if (call_overworldObject_withinBoxCheck_signed_80011D6_owMapObject_weatherOrb_checkRingClosed_80A979C(obj_x, obj_y, player.x, player.y,
                                                           RING_BOX_RANGE) != 1)
        return;

    call_SetEventFlagFromImmediate_owMapObject_weatherOrb_checkRingClosed_80A979C(EVENT_BE8 >> 8, EVENT_BE8 & 0xFF);
    /* the second argument (r2) is only passed through by the sound routine */
    call_PlaySoundEffect_owMapObject_weatherOrb_checkRingClosed_80A979C(SOUND_RING_CLOSED, 0);
}

/* owMapObject_weatherOrb_checkRingClosed_80A979C(r5 = map object, r6 = state) */
Next owMapObject_weatherOrb_checkRingClosed_80A979C(void) {
    u32 saved_r4 = R4;   /* the box check takes its range in r4; callers expect r4 kept */
    check_ring_closed(G(OverworldMapObject, R5), R6);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── owMapObject_weatherOrb_recordPlace_80A97F4 ── */
#define WEATHER_ORB_PLACE_SLOTS 25
#define WEATHER_ORB_PLACE_Y_TABLE 0x3C /* byte offset of the Y table; the X table is at 0 */

/* Fields of the overworld map object */
#define MAP_OBJECT_SLOT 0x04 /* u8 */
#define MAP_OBJECT_X    0x0C /* 16.16 fixed point */
#define MAP_OBJECT_Y    0x10 /* 16.16 fixed point */

/* Remember where this weather orb is: store its whole-pixel X and Y in the
 * place table entry for its slot. Returns the byte offset of the Y entry
 * (the original leaves it in r2). */
static u32 record_weather_orb_place(OverworldMapObject *object) {
    u32 slot = object->Param1 % WEATHER_ORB_PLACE_SLOTS;
    u32 x_offset = slot * 2;
    u32 y_offset = WEATHER_ORB_PLACE_Y_TABLE + slot * 2;

    byte_2011B30[x_offset / sizeof(*byte_2011B30)] = (u32)(u32)object->X >> 16;
    byte_2011B30[y_offset / sizeof(*byte_2011B30)] = (u32)(u32)object->Y >> 16;

    return y_offset;
}

/* owMapObject_weatherOrb_recordPlace_80A97F4(r5 = map object) -> r2 */
Next owMapObject_weatherOrb_recordPlace_80A97F4(void) {
    R2 = record_weather_orb_place(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_storyExplosionBeginPhase4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r10; bool z, n, c, v; } call_sub_80A9858_result;
/* register form: generated wrapper: sub_80A9858 has no typed C interface yet */
static inline call_sub_80A9858_result call_sub_80A9858(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80A9858);
    return (call_sub_80A9858_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Begin phase 4 of the story explosion object: set its state to 4 and copy two
 * byte fields into word fields, then hand off to sub_80A9858. The flags and
 * the result registers come from that callee, as in the original. */
static void story_explosion_begin_phase4(u32 object) {
    ST8(object + 8, 4);                          /* state = phase 4 */
    ST32(object + 0x24, LD8(object + 5));        /* widen field at +5 into +0x24 */
    ST32(object + 0x28, LD8(object + 6));        /* widen field at +6 into +0x28 */
    call_sub_80A9858(object);                    /* finish the phase in the callee */
}

/* object_storyExplosionBeginPhase4 (0x080A9844): r5 = object */
Next object_storyExplosionBeginPhase4(void) {
    story_explosion_begin_phase4(R5);
    RETURN_TO_CALLER();
}

/* ── object_storyExplosionUpdate ── */
/* Calls the explosion handler at handler_addr with the original's register state:
 * r0 = handler address, r1 = state index (the original leaves the byte it loaded in r1),
 * r5 = object (untouched). The handler's r0 result is left in R0. */
static void call_explosion_handler(u32 handler_addr, u32 state_index) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler_addr;
    R1 = state_index;
    GUEST_CALL_ADDR(handler_addr);
}

/* Looks up the handler for the object's current state and calls it.
 * The state byte at object+8 is a byte offset into the handler table, not a scaled index. */
static void update_story_explosion(u32 object) {
    u32 state_index = LD8(object + 8);
    u32 handler_addr = LD32(A_off_80A98E8 + state_index);
    call_explosion_handler(handler_addr, state_index);
}

/* object_storyExplosionUpdate(r5 = object) */
Next object_storyExplosionUpdate(void) {
    update_story_explosion(R5);
    RETURN_TO_CALLER();
}

/* ── object_storyExplosionInit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8; bool z, n, c, v; } call_sub_80A9908_result;
/* register form: generated wrapper: sub_80A9908 has no typed C interface yet */
static inline call_sub_80A9908_result call_sub_80A9908(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80A9908);
    return (call_sub_80A9908_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_storyExplosionInit(r5 = explosion object) -> r0
 * Marks the object as an active explosion (state 4), copies two byte-sized
 * fields from the object's spawn data into its working slots, then runs the
 * shared sub-object setup and returns its r0. */
static u32 init_story_explosion(u32 explosion) {
    ST8(explosion + 8, 4);                           /* state = active */
    ST32(explosion + 0x24, LD8(explosion + 5));      /* copy spawn byte 5 */
    ST32(explosion + 0x28, LD8(explosion + 6));      /* copy spawn byte 6 */
    return call_sub_80A9908(explosion).r0;
}

/* object_storyExplosionInit: r5 = object -> r0; flags and r1-r8 are left as the
 * shared setup left them (the original does nothing to them after the bl). */
Next object_storyExplosionInit(void) {
    R0 = init_story_explosion(R5);
    RETURN_TO_CALLER();
}

/* ── ow_updateObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_ow_updateObjectSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ow_updateObjectSprite call_sprite_load_ow_updateObjectSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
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
static inline call_sprite_setPriority_8002E14_result_ow_updateObjectSprite call_sprite_setPriority_8002E14_ow_updateObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_ow_updateObjectSprite){ R2 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_updateObjectSprite(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static u32 update_ow_object_sprite(u32 sprite) {
    u32 z;
    u32 groundZ;
    u32 layerResult;

    ST8(sprite + OWSPR_FLAGS, 3);
    call_sprite_load_ow_updateObjectSprite(0x80, LD8(sprite + OWSPR_CATEGORY), LD8(sprite + OWSPR_INDEX), sprite);

    /* Apply the layer effect as if the object stood at the height given by the
     * map's Z modifiers, then restore its real Z coordinate. */
    z = LD32(sprite + OWSPR_Z);
    groundZ = call_checkZCoordModifiers_8031612_ow_updateObjectSprite(sprite + OWSPR_COORDS).r0;
    ST32(sprite + OWSPR_Z, groundZ << 16);
    layerResult = call_applyLayerEffectToOWObject_8035694_ow_updateObjectSprite(sprite + OWSPR_COORDS).r0;
    ST32(sprite + OWSPR_Z, z);

    call_sprite_setPriority_8002E14_ow_updateObjectSprite(layerResult, sprite);
    call_sprite_setAnimation_ow_updateObjectSprite(LD8(sprite + OWSPR_ANIMATION), sprite);
    call_sprite_loadAnimationData_ow_updateObjectSprite(sprite);
    call_sprite_noShadow_ow_updateObjectSprite(sprite);
    call_sprite_setPalette_ow_updateObjectSprite(LD8(sprite + OWSPR_PALETTE), sprite);

    ST8(sprite + OWSPR_ANIM_STATE, 4);
    /* r0-r5 and the flags are left as this last call sets them */
    call_sprite_animateCheckAttributeFlag(sprite);

    return z;
}

/* ow_updateObjectSprite(r5 = overworld object sprite) */
Next ow_updateObjectSprite(void) {
    R6 = update_ow_object_sprite(R5);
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
static void spawn_ow_object(OverworldMapObject *obj, u32 cfg) {
    u32 priority;

    obj->Flags = 3;                      /* state 3: being initialised */
    obj->Timer = 0;              /* clear the object's timer/counter */

    if (event_flag_set_sub_80A9B9C(LD16(cfg))) {
        /* Spawn already ran before: (re)set this object's event flag and
         * clear the companion flag at +4. */
        set_event_flag_sub_80A9B9C(LD16(cfg + 2));
        clear_event_flag_sub_80A9B9C(LD16(cfg + 4));
    } else {
        /* First spawn: put the object away in state 1 and clear its event flag. */
        obj->Flags = 1;
        clear_event_flag_sub_80A9B9C(LD16(cfg + 2));
    }

    load_object_sprite(0x80, LD8(cfg + 6), LD8(cfg + 7));

    priority = LD8(cfg + 0xC);
    if (priority == 0xFF) {
        /* Priority 0xFF: derive it from the object's position. The computed z
         * is parked in the object's z field while the layer effect runs, then
         * the original value is put back. */
        u32 savedZ = (u32)obj->Z;
        obj->Z = z_coord_modifiers((u32)(uintptr_t)obj + 0xC, savedZ) << 16;
        priority = apply_layer_effect((u32)(uintptr_t)obj + 0xC);
        obj->Z = savedZ;
    }
    set_sprite_priority(priority);

    set_sprite_animation(LD8(cfg + 8));
    load_sprite_animation_data();
    sprite_shadow_off();
    set_sprite_unk0x2c(LD8(cfg + 0xA) << 24);
    set_sprite_palette(LD8(cfg + 0xB));
    set_sprite_flip(LD8(cfg + 0xD));

    obj->CurState = 4;                  /* state 4: active */
    finish_object_init();
}

Next ow_spawnObjectFromConfig_80A9B9C(void) {
    spawn_ow_object(G(OverworldMapObject, R5), R7);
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
static void play_sound_effect(u32 id) {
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
static void update_event_flag_object(OverworldMapObject *obj, u32 script) {
    u32 trigger_flag = LD16(script);

    if (test_event_flag(trigger_flag)) {
        /* Trigger flag on: object enters state 3, raise the sync flag,
         * retire the one-shot flag. */
        obj->Flags = 3;
        set_event_flag_sub_80A9C26(LD16(script + 2));
        clear_event_flag_sub_80A9C26(LD16(script + 4));
    } else {
        /* Trigger flag off: object rests in state 1, sync flag cleared. */
        obj->Flags = 1;
        clear_event_flag_sub_80A9C26(LD16(script + 2));
    }

    if (test_event_flag(LD16(script))) {
        if (event_npc_check() != 0) {
            /* Condition met: play the "appear" animation (with sound)
             * once, when not already showing it. */
            if (obj->Timer == 0) {
                obj->Timer = 1;
                sprite_set_animation_sub_80A9C26(3);
                sprite_load_animation_data_sub_80A9C26();
                sprite_no_shadow_sub_80A9C26();
                play_sound_effect(0x1D8);   /* 0xD9 + 0xFF */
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
}

/* eventFlagNpcUpdate_80A9C26(r5 = object, r7 = flag script record)
 *
 * All register outputs (r0-r3 and nz/c/v) are whatever the final
 * sprite_update call leaves behind, and r4/r6/r10/lr are untouched,
 * so the adapter only forwards r5/r7 and returns. */
Next eventFlagNpcUpdate_80A9C26(void) {
    update_event_flag_object(G(OverworldMapObject, R5), R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_freeOverworldMapObject_80A9CA6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_battleObject_freeOverworldMapObject_80A9CA6;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_battleObject_freeOverworldMapObject_80A9CA6 call_FreeOverworldMapObject_battleObject_freeOverworldMapObject_80A9CA6(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_battleObject_freeOverworldMapObject_80A9CA6){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_freeOverworldMapObject_80A9CA6 (0x080A9CA6): frees the overworld map
 * object that the battle object refers to. The original is a bare tail call:
 * push {lr}; bl FreeOverworldMapObject; pop {pc}. Registers and flags are left
 * as FreeOverworldMapObject leaves them, so nothing is read back from the result. */
static void free_overworld_map_object_for_battle_object(u32 mapObjectId) {
    call_FreeOverworldMapObject_battleObject_freeOverworldMapObject_80A9CA6(mapObjectId);
}

/* battleObject_freeOverworldMapObject_80A9CA6(r5 = map object id) */
Next battleObject_freeOverworldMapObject_80A9CA6(void) {
    free_overworld_map_object_for_battle_object(R5);
    RETURN_TO_CALLER();
}

/* ── npc_isPlayerNearPos ── */
/* Returns 1 if the NPC at npc_ptr belongs to the player and its grid position
   is within the threshold of the player's position. Returns 0 otherwise. */
static s32 npc_is_player_near(OverworldMapObject *npc_ptr)
{
    /* Ownership check: player[0x24] must equal npc[0x14] + table entry at +8 */
    s32 player_owner = eOWPlayerObject.Z;
    s32 npc_owner_adj = (u32)(u32)npc_ptr->Z + dword_80A9D00.unk_08;
    if (player_owner != npc_owner_adj)
        return 0;

    /* Player subpixel position */
    s32 player_x = eOWPlayerObject.X;
    s32 player_y = eOWPlayerObject.Y;

    /* NPC coords adjusted by the subpixel grid offsets stored in the data table */
    s32 npc_x = (u32)(u32)npc_ptr->X + dword_80A9D00.unk_00;
    s32 npc_y = (u32)(u32)npc_ptr->Y + dword_80A9D00.unk_04;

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
typedef struct { u32 r1, r2, r3, r5; } call_ow_applyCutsceneDirOffset_result_ow_initSpriteObject;
/* register form: generated wrapper: ow_applyCutsceneDirOffset has no typed C interface yet */
static inline call_ow_applyCutsceneDirOffset_result_ow_initSpriteObject call_ow_applyCutsceneDirOffset_ow_initSpriteObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_applyCutsceneDirOffset);
    return (call_ow_applyCutsceneDirOffset_result_ow_initSpriteObject){ R1, R2, R3, R5 };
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
static inline void call_sprite_setAnimation_ow_initSpriteObject(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static inline void call_sprite_noShadow_ow_initSpriteObject(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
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
static void ow_init_sprite(u32 r5) {
    ST8(r5, 1);  /* mark sprite as active */

    /* Retrieve cutscene-adjusted position and facing */
    call_ow_applyCutsceneDirOffset_result_ow_initSpriteObject pos = call_ow_applyCutsceneDirOffset_ow_initSpriteObject(r5);
    r5 = pos.r5;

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
    call_sprite_setAnimation_ow_initSpriteObject(0, r5);
    call_sprite_loadAnimationData_result_ow_initSpriteObject anim = call_sprite_loadAnimationData_ow_initSpriteObject(r5);
    r5 = anim.r5;

    /* Disable shadow rendering for this object */
    call_sprite_noShadow_ow_initSpriteObject(r5);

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
typedef struct { u32 status, detail, passed_on, leftover; bool z, n, c, v; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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
static call_sprite_update_result sprite_object_update(OverworldNPCObject *object, u32 object_addr, u32 handler_arg) {
    u32 action = object->CurAction;
    u32 handler = off_80A9DA4[action / sizeof(*off_80A9DA4)];   /* the action byte is a byte offset into the jump table */

    run_object_state_handler(handler, action, handler_arg, object_addr);
    return call_sprite_update(object_addr);
}

Next ow_spriteObjectUpdate(void) {
    call_sprite_update_result res = sprite_object_update(G(OverworldNPCObject, R5), R5, R2);
    R2 = res.passed_on;
    R3 = res.leftover;
    RETURN_TO_CALLER();
}

/* ── ow_stateFreeMapObject_80A9DB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8 call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9DB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free the overworld map object whose id is in r5 (the original pushes and pops
 * r4-r7/lr around the call, so those registers come back unchanged). Returns the
 * callee's results and flags as it left them. */
static call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8 free_overworld_map_object_ow_stateFreeMapObject_80A9DB8(u32 object_id) {
    return call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9DB8(object_id);
}

/* ow_stateFreeMapObject_80A9DB8(r5 = object id) -> r0..r3, nz, c, v
 * Thin adapter: the callee's flags are left in place by the call, and nothing
 * here alters them, so they pass through unchanged. */
Next ow_stateFreeMapObject_80A9DB8(void) {
    call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9DB8 res = free_overworld_map_object_ow_stateFreeMapObject_80A9DB8(R5);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── object_timerStateTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_timerStateTick(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_timerStateTick;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_timerStateTick call_sprite_loadAnimationData_object_timerStateTick(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_timerStateTick){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_timerStateTick(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_object_timerStateTick;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_timerStateTick call_PlaySoundEffect_object_timerStateTick(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_timerStateTick){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tick for an object sitting in a timed waiting state.
 *
 * The object counts frames in the halfword at +0x24. On count 5 it briefly
 * drops into sub-state 3; once the count reaches 30 the wait is over: the
 * counter restarts, the sprite switches to animation 1, its shadow is removed,
 * sound 0x123 plays (unless the flag byte at +4 suppresses it) and the object
 * enters state 4.
 *
 * r5 (the object pointer) is preserved: it is both an input and an output.
 * r10 passes through: it is returned unchanged unless PlaySoundEffect runs,
 * in which case the value that call leaves behind is the function's r10.
 * r2 at the PlaySoundEffect call is not set by this routine itself; it is
 * whatever sprite_loadAnimationData left behind, so it is taken from that
 * call's result. */
static u32 timer_state_tick(OverworldMapObject *obj, u32 r10) {
    u32 timer = (u32)obj->Timer16 + 1;
    obj->Timer16 = timer;

    if (timer == 5) {
        /* short mid-phase beat: park in sub-state 3 and keep waiting */
        obj->Flags = 3;
        return r10;
    }
    if (timer < 30)
        return r10;                    /* not done waiting yet */

    /* wait finished: restart the counter and reset the sprite */
    obj->Timer16 = 0;
    call_sprite_setAnimation_object_timerStateTick(1, (u32)(uintptr_t)obj);
    call_sprite_loadAnimationData_result_object_timerStateTick anim = call_sprite_loadAnimationData_object_timerStateTick((u32)(uintptr_t)obj);
    call_sprite_noShadow_object_timerStateTick((u32)(uintptr_t)obj);

    if (obj->Param1 == 0) {           /* flag byte suppresses the sound */
        call_PlaySoundEffect_result_object_timerStateTick snd = call_PlaySoundEffect_object_timerStateTick(0x123, anim.r2);
        r10 = snd.r10;
    }

    obj->CurAction = 4;                   /* enter state 4 */
    return r10;
}

/* object_timerStateTick: 080A9DC0-080A9DFE THUMB, bn6f asm29.s:9999
 *   inputs:  r5 lr   outputs: r5 r10   clobbers: nz c v r0-r3 lr
 *   preserved: r4 r5 r6 r7 r10 */
Next object_timerStateTick(void) {
    u32 obj = R5;
    u32 r10_out = timer_state_tick(G(OverworldMapObject, obj), R10);
    R5 = obj;
    R10 = r10_out;
    RETURN_TO_CALLER();
}

/* ── beastsp_updateMotion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_beastsp_updateMotion;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_beastsp_updateMotion call_PlaySoundEffect_beastsp_updateMotion(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_beastsp_updateMotion){ R2, R4, R5, R6, R7, R10 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_beastsp_updateMotion(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_beastsp_updateMotion;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_beastsp_updateMotion call_sprite_loadAnimationData_beastsp_updateMotion(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_beastsp_updateMotion){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_beastsp_updateMotion(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

/* Beast sprite motion update: advances the animation timer, switches animation at tick 12,
 * resets the timer at tick 30. Returns updated sprite pointer and r10. */

#define BEASTSP_ANIM_SWITCH_TICK   12
#define BEASTSP_TIMER_RESET_TICK   30
#define BEASTSP_NEW_ANIM_INDEX     2
#define BEASTSP_NEW_STATE_BYTE     8
#define BEASTSP_SOUND_EFFECT_ID    0x135  /* 0x36 + 0xff */

typedef struct {
    u32 sprite;
    u32 r10;
} beastsp_updateMotion_result;

static beastsp_updateMotion_result beastsp_updateMotion_body(u32 r2, u32 sprite, u32 r10) {
    /* Accumulate time delta into position, subtract duration from time offset */
    ST32(sprite + 0x14, LD32(sprite + 0x14) + LD32(sprite + 0x28));
    ST32(sprite + 0x28, LD32(sprite + 0x28) - LD32(sprite + 0x2C));

    /* Advance the 16-bit tick counter */
    u32 tick = LD16(sprite + 0x24) + 1;
    ST16(sprite + 0x24, tick);

    if (tick == BEASTSP_ANIM_SWITCH_TICK) {
        /* Transition animation: optionally play sound, then reload sprite animation */
        if (LD8(sprite + 4) == 0) {
            call_PlaySoundEffect_result_beastsp_updateMotion snd = call_PlaySoundEffect_beastsp_updateMotion(BEASTSP_SOUND_EFFECT_ID, r2);
            sprite = snd.r5;
            r10 = snd.r10;
        }
        call_sprite_setAnimation_beastsp_updateMotion(BEASTSP_NEW_ANIM_INDEX, sprite);
        call_sprite_loadAnimationData_result_beastsp_updateMotion anim = call_sprite_loadAnimationData_beastsp_updateMotion(sprite);
        sprite = anim.r5;
        call_sprite_noShadow_beastsp_updateMotion(sprite);
    } else if (tick >= BEASTSP_TIMER_RESET_TICK) {
        /* Reset timer and set transition state */
        ST16(sprite + 0x24, 0);
        ST8(sprite + 9, BEASTSP_NEW_STATE_BYTE);
    }

    beastsp_updateMotion_result res = { sprite, r10 };
    return res;
}

/* beastsp_updateMotion(r5 = sprite, r2 = sound param) -> r5, r10 */
Next beastsp_updateMotion(void) {
    beastsp_updateMotion_result res = beastsp_updateMotion_body(R2, R5, R10);
    R5 = res.sprite;
    R10 = res.r10;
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
static void tick_object_timer(BattleObject *obj) {
    u32 ticks = obj->HP + 1;
    obj->HP = ticks;
    if (ticks < TICK_PERIOD)
        return;
    obj->HP = 0;
    obj->CurAction = STATE_AFTER_PERIOD;
}

/* object_tick8SetState(object base) -> object base unchanged */
Next object_tick8SetState(void) {
    tick_object_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_decelRiseUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sprite_setFlip_result_e_decelRiseUpdate;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_e_decelRiseUpdate call_sprite_setFlip_e_decelRiseUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_e_decelRiseUpdate){ R2 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_e_decelRiseUpdate(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_e_decelRiseUpdate;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_e_decelRiseUpdate call_sprite_loadAnimationData_e_decelRiseUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_e_decelRiseUpdate){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_e_decelRiseUpdate(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r5; } call_sub_809C940_result;
/* register form: generated wrapper: cutscene_clearEntryEventFlags_809C940 has no typed C interface yet */
static inline call_sub_809C940_result call_sub_809C940(void) {
    GUEST_CALL(cutscene_clearEntryEventFlags_809C940);
    return (call_sub_809C940_result){ R5 };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_e_decelRiseUpdate;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_e_decelRiseUpdate call_PlaySoundEffect_e_decelRiseUpdate(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_e_decelRiseUpdate){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets into the decelerating-rise object (r5) */
#define oRise_PosX    0x0c
#define oRise_PosY    0x10
#define oRise_PosZ    0x14
#define oRise_SndFlag 0x04   /* 0 = play landing sound */
#define oRise_FlipDir 0x05   /* sprite flip byte */
#define oRise_State   0x09   /* behaviour state */
#define oRise_Timer   0x24   /* u16 frame counter */
#define oRise_VelZ    0x28   /* current vertical velocity */
#define oRise_Decel   0x2c   /* per-frame velocity reduction */
#define oRise_BackupX 0x30
#define oRise_BackupY 0x34
#define oRise_BackupZ 0x38

#define RISE_TIMER_MAX  0x1e
#define RISE_LAND_ANIM  5
#define RISE_STATE_LAND 0x10
#define RISE_SND_ID     (0xAE + 0xFF)

/* Advance position and decelerate every frame. When the 30-frame timer expires,
 * switch to the landing animation (flip + anim 5 + reload), remove the shadow,
 * recompute the sprite base via cutscene_clearEntryEventFlags_809C940, teleport to backup coordinates,
 * optionally play the landing sound, and mark state as landed. */
static void decel_rise_update(u32 obj) {
    /* pos_z += vel_z */
    ST32(obj + oRise_PosZ, LD32(obj + oRise_PosZ) + LD32(obj + oRise_VelZ));
    /* vel_z -= decel */
    ST32(obj + oRise_VelZ, LD32(obj + oRise_VelZ) - LD32(obj + oRise_Decel));

    /* Increment timer (u16 storage, u32 comparison) */
    u32 timer = LD16(obj + oRise_Timer) + 1;
    ST16(obj + oRise_Timer, timer);
    if (timer <= RISE_TIMER_MAX)
        return;

    /* Timer expired – begin landing sequence */
    ST16(obj + oRise_Timer, 0);

    u32 flip = LD8(obj + oRise_FlipDir);
    call_sprite_setFlip_e_decelRiseUpdate(flip, obj);
    call_sprite_setAnimation_e_decelRiseUpdate(RISE_LAND_ANIM, obj);
    obj = call_sprite_loadAnimationData_e_decelRiseUpdate(obj).r5;

    call_sprite_noShadow_e_decelRiseUpdate(obj);
    obj = call_sub_809C940().r5;

    /* Teleport to backup coordinates */
    ST32(obj + oRise_PosX, LD32(obj + oRise_BackupX));
    ST32(obj + oRise_PosY, LD32(obj + oRise_BackupY));
    ST32(obj + oRise_PosZ, LD32(obj + oRise_BackupZ));

    /* Play landing sound when trigger flag is clear */
    if (LD8(obj + oRise_SndFlag) == 0) {
        obj = call_PlaySoundEffect_e_decelRiseUpdate(RISE_SND_ID, LD32(obj + oRise_BackupY)).r5;
    }

    /* Mark state as landed */
    ST8(obj + oRise_State, RISE_STATE_LAND);
}

/* e_decelRiseUpdate(r5 = object pointer, r10 = state) -> r5, r10 */
Next e_decelRiseUpdate(void) {
    decel_rise_update(R5);
    RETURN_TO_CALLER();
}

/* ── cutscene_setStateActive_80A9EB6 ── */
/* Marks the cutscene state as active. The byte at offset 8 of eCutsceneState
 * is the active flag. The header has no name for it yet and keeps it inside
 * pad_08, so it is written through that array member. Touches nothing else. */
static void mark_cutscene_state_active(void) {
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

static void logout_dispatch(u32 object_ptr) {
    u32 state_index = LD8(object_ptr + LOGOUT_STATE_OFFSET);
    u32 target_addr = LD32(LOGOUT_TABLE + state_index);

    /* register form: preserve r4-r7 across the indirect jump-table call,
       matching the original's push/pop {r4-r7,lr} guard */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    GUEST_CALL_ADDR(target_addr);
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
}

Next ow_logoutDispatchState(void) {
    logout_dispatch(R5);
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
static inline call_sprite_load_result_ow_startLogoutEffect call_sprite_load_ow_startLogoutEffect(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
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
static inline call_sprite_setPriority_8002E14_result_ow_startLogoutEffect call_sprite_setPriority_8002E14_ow_startLogoutEffect(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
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
    call_ow_applyCutsceneDirOffset_result_ow_startLogoutEffect dir = call_ow_applyCutsceneDirOffset_ow_startLogoutEffect((u32)(uintptr_t)r5);
    r5->X = dir.r1;
    r5->Y = dir.r2;
    r5->Z = dir.r3;

    /* Instantiate the logout sprite (0x80 / 0x1C on layer 0) */
    call_sprite_load_ow_startLogoutEffect(0x80, 0x1C, 0, (u32)(uintptr_t)r5);
    call_sprite_setAnimation_ow_startLogoutEffect(0, (u32)(uintptr_t)r5);
    call_sprite_loadAnimationData_ow_startLogoutEffect((u32)(uintptr_t)r5);
    call_sprite_noShadow_ow_startLogoutEffect((u32)(uintptr_t)r5);

    /* Map the sprite onto the overworld depth layer */
    call_applyLayerEffectToOWObject_8035694_result_ow_startLogoutEffect layer =
        call_applyLayerEffectToOWObject_8035694_ow_startLogoutEffect((u32)(uintptr_t)r5 + 0xC);

    /* Set rendering priority based on the mapped position */
    call_sprite_setPriority_8002E14_result_ow_startLogoutEffect prio =
        call_sprite_setPriority_8002E14_ow_startLogoutEffect(layer.r0, (u32)(uintptr_t)r5);

    /* Play the "log out" sound (SFX 0x76) */
    call_PlaySoundEffect_ow_startLogoutEffect(SOUND_LOG_OUT_76, prio.r2);

    /* state = LOGOUT_DONE (4) */
    r5->CurState = 4;

    /* Advance the state machine */
    call_sub_80A9F30((u32)(uintptr_t)r5);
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

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 frame_flags; } call_sprite_getFrameParameters_result_sub_80A9F30;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_80A9F30 call_sprite_getFrameParameters_sub_80A9F30(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_80A9F30){ R0 };
}

typedef struct { u32 word0, word1, word2, word3; bool z, n, c, v; } call_sprite_update_result_sub_80A9F30;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80A9F30 call_sprite_update_sub_80A9F30(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_80A9F30){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-frame sprite work for one object:
 *  - read the current animation frame's flags; when the mark flag is set,
 *    the object's state becomes OBJECT_STATE_MARKED;
 *  - then advance the sprite animator.
 * The sprite animator's leftover results are not used here. */
void sprite_frame_tick(BattleObject *obj) {
    u32 frame_flags = call_sprite_getFrameParameters_sub_80A9F30((u32)obj).frame_flags;

    if ((frame_flags & FRAME_FLAG_MARK_OBJECT) != 0)
        obj->CurState = OBJECT_STATE_MARKED;

    call_sprite_update_sub_80A9F30((u32)obj);
}

/* sprite_frameTickMarkState8_80A9F30(object pointer in the object register) -> no results; the saved register is restored */
Next sprite_frameTickMarkState8_80A9F30(void) {
    u32 preserved_r8 = R8;
    sprite_frame_tick(G(BattleObject, R5));
    R8 = preserved_r8;
    RETURN_TO_CALLER();
}

/* ── ow_releaseMapObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* FreeOverworldMapObject has no typed interface yet, so its four results are named by position. */
typedef struct { u32 status, detail1, detail2, detail3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_releaseMapObject;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_releaseMapObject call_FreeOverworldMapObject_ow_releaseMapObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_releaseMapObject){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Release a map object slot on the overworld: hand the object to
 * FreeOverworldMapObject, which frees it and reports the release status and
 * related values. The caller only uses detail2 and detail3, which are
 * whatever FreeOverworldMapObject produced. */
static call_FreeOverworldMapObject_result_ow_releaseMapObject release_map_object(u32 object) {
    return call_FreeOverworldMapObject_ow_releaseMapObject(object);
}

/* ow_releaseMapObject(r5 = map object) -> r2 r3 from FreeOverworldMapObject */
Next ow_releaseMapObject(void) {
    call_FreeOverworldMapObject_result_ow_releaseMapObject released = release_map_object(R5);
    R2 = released.detail2;
    R3 = released.detail3;
    RETURN_TO_CALLER();
}

/* ── ow_runObjectStateHandler ── */
/* Byte offset of the object's state within the overworld object. The value is
 * already scaled to a word offset (0, 4, 8) into the handler table. */
#define OBJECT_STATE_OFFSET 8

/* register form: calls a state handler through its code address. The handler works
 * on the object in r5; r0/r1 hold the handler address and state, as in the original. */
static void call_state_handler_ow_runObjectStateHandler(u32 handler, u32 state) {
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Run the overworld object's current state handler:
 * ow_initObjectSprite, ow_updateApproachObject or ow_stateFreeMapObject_80A9FFC. */
static void run_object_state_handler_ow_runObjectStateHandler(OverworldMapObject *object) {
    u32 state = object->CurState;
    u32 handler = off_80A9F6C[state / sizeof(*off_80A9F6C)];

    call_state_handler_ow_runObjectStateHandler(handler, state);
}

/* ow_runObjectStateHandler(r5 = overworld object); outputs are whatever the handler leaves */
Next ow_runObjectStateHandler(void) {
    run_object_state_handler_ow_runObjectStateHandler(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_initObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_ow_initObjectSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ow_initObjectSprite call_sprite_load_ow_initObjectSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_ow_initObjectSprite){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_initObjectSprite(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_ow_initObjectSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_initObjectSprite call_sprite_loadAnimationData_ow_initObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_initObjectSprite){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_initObjectSprite(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_ow_initObjectSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_ow_initObjectSprite call_sprite_setPriority_8002E14_ow_initObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_ow_initObjectSprite){ R1, R2 };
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

typedef struct { u32 r2, r4, r5; } call_ow_updateApproachObject_result;
/* register form: generated wrapper: ow_updateApproachObject has no typed C interface yet */
static inline call_ow_updateApproachObject_result call_ow_updateApproachObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_updateApproachObject);
    return (call_ow_updateApproachObject_result){ R2, R4, R5 };
}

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
static void init_object_sprite_ow_initObjectSprite(u32 obj) {
    ST8(obj + OBJ_FLAGS_ow_initObjectSprite, 3);

    /* sprite with no shadow, using palette 0 */
    call_sprite_load_ow_initObjectSprite(0x80, 0x1C, LD8(obj + OBJ_SPRITE_ID), obj);
    call_sprite_setAnimation_ow_initObjectSprite(LD8(obj + OBJ_ANIMATION), obj);
    call_sprite_loadAnimationData_ow_initObjectSprite(obj);
    call_sprite_noShadow_ow_initObjectSprite(obj);
    call_sprite_setPriority_8002E14_ow_initObjectSprite(LD8(obj + OBJ_PRIORITY), obj);
    call_sprite_setPalette_ow_initObjectSprite(0, obj);

    ST32(obj + OBJ_TARGET, call_ow_getApproachTarget(LD8(obj + OBJ_TARGET_ID)));
    ST32(obj + OBJ_FIELD_24, 0);
    ST8(obj + OBJ_STATE, 4);

    /* its r2 and r4 results are also this function's outputs */
    call_ow_updateApproachObject(obj);
}

/* ow_initObjectSprite(r5 = object) */
Next ow_initObjectSprite(void) {
    init_object_sprite_ow_initObjectSprite(R5);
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

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_ow_updateApproachObject;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_ow_updateApproachObject call_sprite_update_ow_updateApproachObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_ow_updateApproachObject){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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

/* register form: sprite_update can return with r4 untouched, and r4 is an output of this
 * function, so the step value must be live in r4 across the call (the wrapper only passes r5). */
static void update_sprite_keeping_step(u32 object, u32 step) {
    R4 = step;
    call_sprite_update_ow_updateApproachObject(object);
}

/* Move an overworld object one pixel towards its target, then animate its sprite.
 * For kind 8, the event flag is left set only while the object is at coordinate 0x20. */
static void update_approach_object(u32 object) {
    u32 step = 1;   /* stays 1 when the object is already at its target */
    u32 target = call_ow_getApproachTarget_ow_updateApproachObject(LD8(object + APPROACH_OBJECT_KIND));
    u32 position = LD32(object + APPROACH_OBJECT_POS);

    if (target != position) {
        if ((s32)target > (s32)position)
            step = APPROACH_STEP_ow_updateApproachObject;
        else
            step = 0u - APPROACH_STEP_ow_updateApproachObject;
        ST32(object + APPROACH_OBJECT_POS, position + step);
    }

    if (LD8(object + APPROACH_OBJECT_KIND) == APPROACH_KIND_FLAGGED) {
        call_SetEventFlagFromImmediate_ow_updateApproachObject(APPROACH_ARRIVED_FLAG_HI, APPROACH_ARRIVED_FLAG_LO);
        if ((LD32(object + APPROACH_OBJECT_POS) >> 16) != APPROACH_FLAGGED_COORD)
            call_ClearEventFlagFromImmediate_ow_updateApproachObject(APPROACH_ARRIVED_FLAG_HI, APPROACH_ARRIVED_FLAG_LO);
    }

    /* r2 and r4 are left as sprite_update leaves them */
    update_sprite_keeping_step(object, step);
}

/* ow_updateApproachObject(r5 = overworld object) */
Next ow_updateApproachObject(void) {
    update_approach_object(R5);
    RETURN_TO_CALLER();
}

/* ── ow_stateFreeMapObject_80A9FFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9FFC;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9FFC call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9FFC(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80A9FFC){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_stateFreeMapObject_80A9FFC: state handler that frees an overworld map object.
 * The original pushes lr, calls FreeOverworldMapObject with r5, then pops pc,
 * so r0-r3, r5, the flags and the return target are whatever that callee leaves. */
static void free_overworld_map_object_ow_stateFreeMapObject_80A9FFC(u32 objectSlot) {
    call_FreeOverworldMapObject_ow_stateFreeMapObject_80A9FFC(objectSlot);
}

Next ow_stateFreeMapObject_80A9FFC(void) {
    free_overworld_map_object_ow_stateFreeMapObject_80A9FFC(R5);
    RETURN_TO_CALLER();
}

/* ── copyOamEntry_80AA004 ── */
/* Copy 16 bytes from the indexed entry in the oam-related table at byte_80AA01C
 * into the chip/pet header buffer at byte_2001130. Index is the low nybble of r0;
 * each entry is 16 bytes. */
static void copy_oam_template(u32 index) {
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
/* Offset of the object's current step: a byte offset into the handler table (0, 4, 8). */
#define OBJECT_STEP_OFFSET 8

/* Call a step handler through its address, with r0 and r1 as the original leaves them. */
static void call_step_handler(u32 handler, u32 step) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = step;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current step:
 * sprite initialisation, approaching the target, or ow_stateFreeMapObject_80AA0FC.
 * The handlers work on the object that is still in r5. */
static void dispatch_object_step(OverworldMapObject *object) {
    u32 step = object->CurState;
    u32 handler = off_80AA06C[step / sizeof(*off_80AA06C)];

    call_step_handler(handler, step);
}

Next object_dispatchStep(void) {
    dispatch_object_step(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_object_initSprite;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_object_initSprite call_sprite_load_object_initSprite(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_object_initSprite){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initSprite(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_initSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initSprite call_sprite_loadAnimationData_object_initSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initSprite){ R2, R4, R5 };
}

ShadowClearResult clear_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_removeShadow calls its typed function clear_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_removeShadow_object_initSprite(u32 object) {
    clear_shadow_flags(G(ObjectHeader, object));
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_object_initSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initSprite call_sprite_setPriority_8002E14_object_initSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initSprite){ R1, R2 };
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

typedef struct { u32 r2, r4, r5; } call_object_stepApproachTarget_result;
/* register form: generated wrapper: object_stepApproachTarget has no typed C interface yet */
static inline call_object_stepApproachTarget_result call_object_stepApproachTarget(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_stepApproachTarget);
    return (call_object_stepApproachTarget_result){ R2, R4, R5 };
}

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
static void init_object_sprite(u32 obj) {
    u32 param_result;

    ST8(obj + InitObj_Flags, INIT_OBJ_FLAGS_VALUE);

    call_sprite_load_object_initSprite(INIT_OBJ_SPRITE_LOAD_ARG, INIT_OBJ_SPRITE_CATEGORY,
                     LD8(obj + InitObj_SpriteIndex), obj);
    call_sprite_setAnimation_object_initSprite(LD8(obj + InitObj_Animation), obj);
    call_sprite_loadAnimationData_object_initSprite(obj);
    call_sprite_removeShadow_object_initSprite(obj);
    call_sprite_setPriority_8002E14_object_initSprite(LD8(obj + InitObj_SpritePriority), obj);
    call_sprite_setPalette_object_initSprite(0, obj);

    param_result = call_sub_80AA134(LD8(obj + InitObj_Param));
    ST32(obj + InitObj_ParamResult, param_result);
    ST32(obj + InitObj_Unk24, 0);
    ST8(obj + InitObj_State, INIT_OBJ_STATE_VALUE);

    /* its r2 and r4 results are also this function's outputs */
    call_object_stepApproachTarget(obj);
}

/* object_initSprite(r5 = object) -> r2, r4 as left by object_stepApproachTarget */
Next object_initSprite(void) {
    init_object_sprite(R5);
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

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_object_stepApproachTarget;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_stepApproachTarget call_sprite_update_object_stepApproachTarget(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_stepApproachTarget){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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
static u32 step_approach_target(u32 object) {
    s32 target = call_sub_80AA134_object_stepApproachTarget(LD8(object + OBJECT_APPROACH_STATE));
    s32 position = LD32(object + OBJECT_APPROACH_POSITION);
    u32 step = 1;

    if (target != position) {
        step = target > position ? APPROACH_STEP : -APPROACH_STEP;
        ST32(object + OBJECT_APPROACH_POSITION, position + step);
    }

    if (LD8(object + OBJECT_APPROACH_STATE) == 0) {
        /* The flag is set first, then cleared again unless the object is at the spot. */
        call_SetEventFlagFromImmediate_object_stepApproachTarget(APPROACH_FLAG_HI, APPROACH_FLAG_LO);
        if ((LD32(object + OBJECT_APPROACH_POSITION) >> 16) != APPROACH_FLAG_PIXEL)
            call_ClearEventFlagFromImmediate_object_stepApproachTarget(APPROACH_FLAG_HI, APPROACH_FLAG_LO);
    }

    /* sprite_update leaves r2 for our caller and preserves the step in r4. */
    call_sprite_update_object_stepApproachTarget(object);
    return step;
}

/* object_stepApproachTarget(r5 = object) -> r4 = step (r2 comes from sprite_update) */
Next object_stepApproachTarget(void) {
    R4 = step_approach_target(R5);
    RETURN_TO_CALLER();
}

/* ── ow_stateFreeMapObject_80AA0FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80AA0FC;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80AA0FC call_FreeOverworldMapObject_ow_stateFreeMapObject_80AA0FC(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_stateFreeMapObject_80AA0FC){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free the overworld map object in r5. Nothing else is computed here:
 * FreeOverworldMapObject leaves r0-r3, r5, the flags and lr as they are. */
static void free_overworld_map_object_ow_stateFreeMapObject_80AA0FC(u32 mapObject) {
    call_FreeOverworldMapObject_ow_stateFreeMapObject_80AA0FC(mapObject);
}

/* ow_stateFreeMapObject_80AA0FC(r5 = map object) -> returns to the caller */
Next ow_stateFreeMapObject_80AA0FC(void) {
    free_overworld_map_object_ow_stateFreeMapObject_80AA0FC(R5);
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
/* Byte at +8 of the object: current state, stored as a byte offset into the handler table
 * (0 = ow_initRevealObjectSprite_80AA160, 4 = object_revealOnFlag, 8 = object_updateFreeOnFrameFlag). */
#define REVEAL_OBJECT_STATE 8

/* register form: the state handler is reached through a code address and may overwrite r4-r7,
 * which this function's callers expect to survive (the original pushes and pops them). */
static void call_reveal_state_handler(u32 handler, u32 state) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run the handler for the reveal object's current state. */
static void dispatch_reveal_object_state(OverworldMapObject *object) {
    u32 state = object->CurState;
    u32 handler = off_80AA154[state / sizeof(*off_80AA154)];

    call_reveal_state_handler(handler, state);
}

/* ow_dispatchRevealObjectState_80AA140(r5 = object) */
Next ow_dispatchRevealObjectState_80AA140(void) {
    dispatch_reveal_object_state(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_initRevealObjectSprite_80AA160 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80AA160;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80AA160 call_sprite_load_sub_80AA160(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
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
static inline call_sprite_setPriority_8002E14_result_sub_80AA160 call_sprite_setPriority_8002E14_sub_80AA160(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_80AA160){ R1, R2, R3 };
}

void reveal_object_on_flag(u32 obj);
/* generated wrapper: object_revealOnFlag calls its typed function reveal_object_on_flag directly (C values, no guest registers) */
static inline void call_object_revealOnFlag(u32 obj) {
    reveal_object_on_flag(obj);
}

#define OBJ_FLAGS_OFFSET        0x00
#define OBJ_STATE_OFFSET        0x08
#define OBJ_LAYER_DATA_OFFSET   0x0C  /* part of the object handed to the layer effect */

#define OBJ_INIT_FLAGS          3
#define OBJ_INIT_STATE          4
#define OBJ_INIT_ANIMATION      2

/* Set up an overworld object's sprite: load it, start its animation without a
 * shadow, place it on the right layer, then reveal it if its flag allows. */
static void init_ow_object_sprite(OverworldMapObject *object) {
    object->Flags = OBJ_INIT_FLAGS;

    call_sprite_load_sub_80AA160(0x80, 0x1C, 0x82, (u32)(uintptr_t)object);
    call_sprite_setAnimation_sub_80AA160(OBJ_INIT_ANIMATION, (u32)(uintptr_t)object);
    call_sprite_loadAnimationData_sub_80AA160((u32)(uintptr_t)object);
    call_sprite_noShadow_sub_80AA160((u32)(uintptr_t)object);

    /* The layer effect picks the priority that the sprite is then given. */
    u32 priority = call_applyLayerEffectToOWObject_8035694_sub_80AA160((u32)(uintptr_t)object + OBJ_LAYER_DATA_OFFSET).r0;
    call_sprite_setPriority_8002E14_sub_80AA160(priority, (u32)(uintptr_t)object);

    object->CurState = OBJ_INIT_STATE;
    call_object_revealOnFlag((u32)(uintptr_t)object);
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
static inline void call_sprite_setAnimation_object_revealOnFlag(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r3, r4, r5; bool c, v; } call_sprite_loadAnimationData_result_object_revealOnFlag;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_revealOnFlag call_sprite_loadAnimationData_object_revealOnFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_revealOnFlag){ R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result call_camera_initShakeEffect_80302a8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result){ R2 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_object_revealOnFlag;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_revealOnFlag call_PlaySoundEffect_object_revealOnFlag(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_revealOnFlag){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_object_revealOnFlag;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_revealOnFlag call_sprite_update_object_revealOnFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_revealOnFlag){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the map object handled here */
enum {
    REVEAL_OBJ_ENTRY_INDEX = 4,   /* which GroundMan minigame entry this object belongs to */
    REVEAL_OBJ_STATE       = 8
};

enum {
    REVEAL_OBJ_ANIM_REVEALED  = 1,
    REVEAL_OBJ_STATE_REVEALED = 8,
    REVEAL_SHAKE_INTENSITY    = 2,
    REVEAL_SHAKE_DURATION     = 0x14,
    REVEAL_SOUND              = 0x17B
};

/* Once the object's event flag is set, switch it to its revealed animation with a screen
 * shake and sound effect. The sprite is updated either way. */
void reveal_object_on_flag(u32 obj) {
    u32 entry = LD8(obj + REVEAL_OBJ_ENTRY_INDEX);
    u32 flag = call_groundmanMinigame_getEntryFlagPair_8143B5E(entry);

    if (!call_TestEventFlag_object_revealOnFlag(flag)) {   /* Z clear when the flag is set */
        call_sprite_setAnimation_object_revealOnFlag(REVEAL_OBJ_ANIM_REVEALED, obj);
        call_sprite_loadAnimationData_object_revealOnFlag(obj);

        /* PlaySoundEffect also takes the r2 that the shake setup leaves behind */
        u32 shake_r2 = call_camera_initShakeEffect_80302a8(REVEAL_SHAKE_INTENSITY,
                                                           REVEAL_SHAKE_DURATION).r2;
        call_PlaySoundEffect_object_revealOnFlag(REVEAL_SOUND, shake_r2);

        ST8(obj + REVEAL_OBJ_STATE, REVEAL_OBJ_STATE_REVEALED);
    }

    call_sprite_update_object_revealOnFlag(obj);
}

/* object_revealOnFlag(r5 = object); r2 is left as the last callee set it */
Next object_revealOnFlag(void) {
    reveal_object_on_flag(R5);
    RETURN_TO_CALLER();
}

/* ── object_updateFreeOnFrameFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 frame_params; } call_sprite_getFrameParameters_result_object_updateFreeOnFrameFlag;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_object_updateFreeOnFrameFlag call_sprite_getFrameParameters_object_updateFreeOnFrameFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_object_updateFreeOnFrameFlag){ R0 };
}

typedef struct { u32 object; } call_FreeOverworldMapObject_result_object_updateFreeOnFrameFlag;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_object_updateFreeOnFrameFlag call_FreeOverworldMapObject_object_updateFreeOnFrameFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_object_updateFreeOnFrameFlag){ R5 };
}

typedef struct { u32 ret0, ret1, ret2, ret3; bool z, n, c, v; } call_sprite_update_result_object_updateFreeOnFrameFlag;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_updateFreeOnFrameFlag call_sprite_update_object_updateFreeOnFrameFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_updateFreeOnFrameFlag){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frame-parameter bit that asks for the object to be freed. */
#define FRAME_FLAG_FREE_OBJECT 0x80

/* Free the overworld map object if its current animation frame carries the
 * free flag, then advance its sprite (this still happens on the freeing frame). */
static void update_object_free_on_frame_flag(u32 object) {
    u32 frame_params = call_sprite_getFrameParameters_object_updateFreeOnFrameFlag(object).frame_params;

    if (frame_params & FRAME_FLAG_FREE_OBJECT)
        object = call_FreeOverworldMapObject_object_updateFreeOnFrameFlag(object).object;

    call_sprite_update_object_updateFreeOnFrameFlag(object);
}

/* object_updateFreeOnFrameFlag(object in the R5 register) -> R2 as left by sprite_update */
Next object_updateFreeOnFrameFlag(void) {
    update_object_free_on_frame_flag(R5);
    RETURN_TO_CALLER();
}

/* ── npc_initSpriteAndSaveHomePos_80AA204 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_npc_initSpriteAndSaveHomePos_80AA204;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_npc_initSpriteAndSaveHomePos_80AA204 call_sprite_load_npc_initSpriteAndSaveHomePos_80AA204(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_npc_initSpriteAndSaveHomePos_80AA204){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_npc_initSpriteAndSaveHomePos_80AA204(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_npc_initSpriteAndSaveHomePos_80AA204;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_npc_initSpriteAndSaveHomePos_80AA204 call_sprite_loadAnimationData_npc_initSpriteAndSaveHomePos_80AA204(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_npc_initSpriteAndSaveHomePos_80AA204){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow_npc_initSpriteAndSaveHomePos_80AA204(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_npc_initSpriteAndSaveHomePos_80AA204;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_npc_initSpriteAndSaveHomePos_80AA204 call_applyLayerEffectToOWObject_8035694_npc_initSpriteAndSaveHomePos_80AA204(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_npc_initSpriteAndSaveHomePos_80AA204){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_npc_initSpriteAndSaveHomePos_80AA204(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

void update_object_on_timer(u32 object);
/* generated wrapper: object_updateOnTimerExpire calls its typed function update_object_on_timer directly (C values, no guest registers) */
static inline void call_object_updateOnTimerExpire(u32 object) {
    update_object_on_timer(object);
}

/* NPC object fields (offsets from the object in r5) */
#define NPC_FLAGS          0x00
#define NPC_STATE          0x08
#define NPC_POSITION       0x0C  /* x, y, z words */
#define NPC_TIMER          0x24
#define NPC_HOME_POSITION  0x28  /* x, y, z words */

/* NPC initialisation: load its sprite, apply the layer effect for where it
 * stands, remember its spawn point as "home" and move on to state 4. */
static void npc_init_sprite_and_save_home_pos(u32 npc) {
    ST8(npc + NPC_FLAGS, 3);

    call_sprite_load_npc_initSpriteAndSaveHomePos_80AA204(0x80, 0x1C, 0x82, npc);
    call_sprite_setAnimation_npc_initSpriteAndSaveHomePos_80AA204(0, npc);
    call_sprite_loadAnimationData_npc_initSpriteAndSaveHomePos_80AA204(npc);
    call_sprite_hasShadow_npc_initSpriteAndSaveHomePos_80AA204(npc);

    u32 priority = call_applyLayerEffectToOWObject_8035694_npc_initSpriteAndSaveHomePos_80AA204(npc + NPC_POSITION).r0;
    call_sprite_setPriority_8002E14_npc_initSpriteAndSaveHomePos_80AA204(priority, npc);

    u32 x = LD32(npc + NPC_POSITION);
    u32 y = LD32(npc + NPC_POSITION + 4);
    u32 z = LD32(npc + NPC_POSITION + 8);
    ST32(npc + NPC_HOME_POSITION, x);
    ST32(npc + NPC_HOME_POSITION + 4, y);
    ST32(npc + NPC_HOME_POSITION + 8, z);

    ST32(npc + NPC_TIMER, 0);
    ST8(npc + NPC_STATE, 4);

    /* its r0-r3 and flags are also what this function returns */
    call_object_updateOnTimerExpire(npc);
}

/* npc_initSpriteAndSaveHomePos_80AA204(r5 = NPC object) */
Next npc_initSpriteAndSaveHomePos_80AA204(void) {
    npc_init_sprite_and_save_home_pos(R5);
    RETURN_TO_CALLER();
}

/* ── object_updateOnTimerExpire ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_updateOnTimerExpire(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static inline call_sprite_update_result_object_updateOnTimerExpire call_sprite_update_object_updateOnTimerExpire(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_updateOnTimerExpire){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Counts the object's timer down by 5.0 (16.16 fixed point) each frame. When it runs out,
 * it resets the timer, starts the expire animation, shakes the camera, plays two sound
 * effects and sets the object's state byte to 8. Then it always updates the sprite. */
#define OBJ_TIMER_FIELD   0x14
#define OBJ_STATE_FIELD   0x08
#define TIMER_STEP        (5u << 16)

void update_object_on_timer(u32 object) {
    u32 timer = LD32(object + OBJ_TIMER_FIELD);
    ST32(object + OBJ_TIMER_FIELD, timer - TIMER_STEP);

    /* Timer still running (signed compare, as the original's bge) */
    if ((s32)timer >= (s32)TIMER_STEP) {
        call_sprite_update_object_updateOnTimerExpire(object);
        return;
    }

    /* Timer expired: reset it and play the expire effects */
    ST32(object + OBJ_TIMER_FIELD, 0);
    call_sprite_setAnimation_object_updateOnTimerExpire(1, object);
    object = call_sprite_loadAnimationData_object_updateOnTimerExpire(object).r5;

    /* Each sound/shake call passes r2 on to the next, as the original does */
    u32 effect_r2 = call_camera_initShakeEffect_80302a8_object_updateOnTimerExpire(1, 10).r2;
    effect_r2 = call_PlaySoundEffect_object_updateOnTimerExpire(0xDA, effect_r2).r2;
    object = call_PlaySoundEffect_object_updateOnTimerExpire(0xC0, effect_r2).r5;

    ST8(object + OBJ_STATE_FIELD, 8);
    call_sprite_update_object_updateOnTimerExpire(object);
}

/* The original pops r4-r7 on return, so restore the entry values of the preserved registers
 * after the callees have changed them. The flags and r0-r3 are left by sprite_update. */
Next object_updateOnTimerExpire(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7, entry_r5 = R5;
    update_object_on_timer(entry_r5);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── object_waitTimerUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_waitTimerUpdate(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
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
static inline call_sprite_update_result_object_waitTimerUpdate call_sprite_update_object_waitTimerUpdate(u32 r5) {
    R5 = r5;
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

static void wait_timer_step(u32 object) {
    s32 frames_before = (s32)LD32(object + OBJECT_WAIT_TIMER);
    ST32(object + OBJECT_WAIT_TIMER, (u32)frames_before - 1u);

    /* Still waiting: just update the sprite. */
    if (frames_before <= 1) {
        /* Wait over: enter the wait-finished state and reload the animation. */
        ST8(object + OBJECT_STATE, 3);
        call_sprite_setAnimation_object_waitTimerUpdate(0, object);
        object = call_sprite_loadAnimationData_object_waitTimerUpdate(object).r5;

        /* Copy the saved words into the active slots. */
        ST32(object + OBJECT_ACTIVE_WORDS + 0, LD32(object + OBJECT_SAVED_WORDS + 0));
        ST32(object + OBJECT_ACTIVE_WORDS + 4, LD32(object + OBJECT_SAVED_WORDS + 4));
        ST32(object + OBJECT_ACTIVE_WORDS + 8, LD32(object + OBJECT_SAVED_WORDS + 8));

        ST8(object + OBJECT_NEXT_STATE, 4);
    }

    call_sprite_update_object_waitTimerUpdate(object);
}

/* object_waitTimerUpdate(r5 = object) */
Next object_waitTimerUpdate(void) {
    wait_timer_step(R5);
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
static inline u32 call_sprite_load_object_initSpriteState3_80AA2F8(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initSpriteState3_80AA2F8(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_initSpriteState3_80AA2F8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initSpriteState3_80AA2F8 call_sprite_loadAnimationData_object_initSpriteState3_80AA2F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initSpriteState3_80AA2F8){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_initSpriteState3_80AA2F8(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r2, r10, r11; } call_ow_npc_updateSpriteForCutscene_80AA322_result;
/* register form: generated wrapper: ow_npc_updateSpriteForCutscene_80AA322 has no typed C interface yet */
static inline call_ow_npc_updateSpriteForCutscene_80AA322_result call_ow_npc_updateSpriteForCutscene_80AA322(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_npc_updateSpriteForCutscene_80AA322);
    return (call_ow_npc_updateSpriteForCutscene_80AA322_result){ R2, R10, R11 };
}

/* object_initSpriteState3_80AA2F8: 080AA2F8-080AA322 THUMB.
 * Sets up a sprite-state-3 object at r5: stores type 3, loads sprite 0x80/0x1C/0x98,
 * clears the anim field, loads animation data and shadow state, stores 4 in the
 * final field, then runs the follow-up init (ow_npc_updateSpriteForCutscene_80AA322).
 * Returns the follow-up init's r2, r10 and r11. */

typedef struct {
    u32 r2;
    u32 r10;
    u32 r11;
} ObjectInitResult;

/* Field offsets within the object (names not yet known). */
#define SPRITE3_TYPE_OFFSET      0x00
#define SPRITE3_ANIM_OFF_OFFSET  0x04
#define SPRITE3_FINAL_OFFSET     0x08

static ObjectInitResult init_sprite_state3(u32 object) {
    /* Object type 3. */
    ST8(object + SPRITE3_TYPE_OFFSET, 3);

    /* Load the sprite. sprite_load may change r5, so keep the returned value. */
    u32 load = call_sprite_load_object_initSpriteState3_80AA2F8(0x80, 0x1C, 0x98, object);
    object = load;

    /* Clear the animation-off flag, then set up the animation. */
    ST8(object + SPRITE3_ANIM_OFF_OFFSET, 0);
    call_sprite_setAnimation_object_initSpriteState3_80AA2F8(0, object);

    /* Load animation data; keep the returned object pointer. */
    call_sprite_loadAnimationData_result_object_initSpriteState3_80AA2F8 anim = call_sprite_loadAnimationData_object_initSpriteState3_80AA2F8(object);
    object = anim.r5;

    call_sprite_noShadow_object_initSpriteState3_80AA2F8(object);

    /* Final state marker, then the follow-up init. */
    ST8(object + SPRITE3_FINAL_OFFSET, 4);
    call_ow_npc_updateSpriteForCutscene_80AA322_result follow = call_ow_npc_updateSpriteForCutscene_80AA322(object);

    ObjectInitResult result;
    result.r2 = follow.r2;
    result.r10 = follow.r10;
    result.r11 = follow.r11;
    return result;
}

/* object_initSpriteState3_80AA2F8(r5 = object, r10 = passed through) -> r2 r10 r11 */
Next object_initSpriteState3_80AA2F8(void) {
    ObjectInitResult result = init_sprite_state3(R5);
    R2 = result.r2;
    R10 = result.r10;
    R11 = result.r11;
    RETURN_TO_CALLER();
}

/* ── ow_npc_updateSpriteForCutscene_80AA322 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; bool z, n; } call_sub_81279A8_result;
/* register form: generated wrapper: story_checkEventGate_81279A8 has no typed C interface yet */
static inline call_sub_81279A8_result call_sub_81279A8(void) {
    GUEST_CALL(story_checkEventGate_81279A8);
    return (call_sub_81279A8_result){ R4, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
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
static void refresh_npc_sprite(void) {
    call_sub_81279A8_result gate = call_sub_81279A8();
    u32 record = gate.r5;
    u32 state = gate.r4;

    /* Only when the gate sets Z do the two cutscene scripts get a say. */
    if (gate.z &&
        call_cutscene_checkOriginalCutsceneScriptPos_8036F70_sub_80AA322(A_homePagesNpcCutsceneScript_8088514).z &&
        call_cutscene_checkOriginalCutsceneScriptPos_8036F70_sub_80AA322(A_homePagesFirstVisitCutsceneScript_8088708).z)
        state = 3;

    ST8(record, state);

    /* Read all three NPC words before writing any of them, as the original does. */
    u32 npc_word0 = eOverworldNPCObjects[9];
    u32 npc_word1 = eOverworldNPCObjects[10];
    u32 npc_word2 = eOverworldNPCObjects[11];
    ST32(record + 0xC, npc_word0);
    ST32(record + 0x10, npc_word1);
    ST32(record + 0x14, npc_word2);

    /* The layer effect returns the sprite pointer in r5, which the next two calls use. */
    call_applyLayerEffectToOWObject_8035694_result_sub_80AA322 layer =
        call_applyLayerEffectToOWObject_8035694_sub_80AA322(record + 0xC);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_ow_deleteMapObject;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_ow_deleteMapObject call_FreeOverworldMapObject_ow_deleteMapObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_ow_deleteMapObject){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Free an overworld map object. The original is a bare tail into
 * FreeOverworldMapObject, so the callee's r0-r3 and flags pass straight through. */
static void delete_overworld_map_object(u32 mapObject) {
    call_FreeOverworldMapObject_ow_deleteMapObject(mapObject);
}

/* ow_deleteMapObject(r5 = map object) -> returns via lr */
Next ow_deleteMapObject(void) {
    delete_overworld_map_object(R5);
    RETURN_TO_CALLER();
}

/* ── npc_dispatchHandlerBySelector_80AA374 ── */
/* Jump-table dispatch: the current state byte of the object is a byte offset
 * into a table of handler code addresses. Each handler is called with the
 * handler address and that offset. */

/* register form: the handler is arbitrary code reached through a table address.
 * The original's pop restores r4-r7 and lr after the call, so the helper saves
 * and restores them around GUEST_CALL_ADDR. */
static void call_table_handler_sub_80AA374(u32 handler, u32 index) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
}

/* Look up the handler for the object's current state and call it. */
static void dispatch_record_handler(BattleObject *obj) {
    u32 stateOffset = obj->CurState;
    /* Table of handler addresses, indexed by byte offset */
    u32 handler = off_80AA388[stateOffset / sizeof(*off_80AA388)];
    call_table_handler_sub_80AA374(handler, stateOffset);
}

/* npc_dispatchHandlerBySelector_80AA374(r5 = object) */
Next npc_dispatchHandlerBySelector_80AA374(void) {
    dispatch_record_handler(G(BattleObject, R5));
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

typedef struct { u32 r2, r5, r10, r11; } call_sub_80AA3C2_result;
/* register form: generated wrapper: overworldObject_loadSprite_80AA3C2 has no typed C interface yet */
static inline call_sub_80AA3C2_result call_sub_80AA3C2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(overworldObject_loadSprite_80AA3C2);
    return (call_sub_80AA3C2_result){ R2, R5, R10, R11 };
}

typedef struct { u32 r2, r10, r11; } call_sub_80AA402_result;
/* register form: generated wrapper: overworldObject_tickTimedSequence_80AA402 has no typed C interface yet */
static inline call_sub_80AA402_result call_sub_80AA402(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(overworldObject_tickTimedSequence_80AA402);
    return (call_sub_80AA402_result){ R2, R10, R11 };
}

/* Start the Copy Bot state block at r5. Sets the mode byte from the
 * EVENT_COPYBOT_ACTIVE flag, runs the two sub-steps, then writes the fixed
 * timer and state fields. */
static void init_copybot_state(OverworldMapObject *state) {
    state->Flags = 3;

    /* TestEventFlagFromImmediate: Z clear when the flag is set */
    u32 mode = 0;
    if (call_TestEventFlagFromImmediate_sub_80AA394(0x17, 0x29))
        mode = 2;
    state->Param2 = mode;

    call_sub_80AA3C2_result first = call_sub_80AA3C2(0, (u32)(uintptr_t)state);
    u32 base = first.r5;  /* base pointer as the callee left it */

    ST32(base + 0x24, 0x5A);
    ST32(base + 0x28, 1);
    ST8(base + 8, 4);

    call_sub_80AA402(first.r2, base);
}

/* copyBot_initWorkArea_80AA394(r5 = state block) */
Next copyBot_initWorkArea_80AA394(void) {
    init_copybot_state(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── overworldObject_loadSprite_80AA3C2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80AA3C2;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80AA3C2 call_sprite_load_sub_80AA3C2(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sub_80AA3C2){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80AA3C2(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_80AA3C2;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80AA3C2 call_sprite_loadAnimationData_sub_80AA3C2(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80AA3C2){ R2, R4, R5 };
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow(u32 object) {
    set_sprite_shadow_flags(G(ObjectHeader, object));
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_sub_80AA3C2;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_sub_80AA3C2 call_applyLayerEffectToOWObject_8035694_sub_80AA3C2(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_sub_80AA3C2){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_sprite_setPriority_8002E14_result_sub_80AA3C2;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_80AA3C2 call_sprite_setPriority_8002E14_sub_80AA3C2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_80AA3C2){ R2, R3 };
}

#define SPRITE_ENTRY_SIZE       8     /* bytes per entry of byte_80AA430 */
#define SPRITE_ENTRY_RESULT     4     /* entry byte handed back to the caller in r1 */
#define NO_SPRITE_CATEGORY      0xFF
#define FULL_ANIM_CATEGORY      0x18  /* this category uses the animation number unhalved */

#define OBJECT_ANIMATION        0x4
#define OBJECT_SPRITE_VARIANT   0x5   /* byte offset of the sprite pair within the entry */
#define OBJECT_LAYER_POSITION   0xC   /* passed to the layer effect lookup */

/* Load and set up the sprite of an overworld object from entry `entry_index` of
 * byte_80AA430. Returns the entry's byte 4, or 0xFF if the entry names no sprite. */
static u32 setup_object_sprite(u32 entry_index, OverworldMapObject *object) {
    const u8 *entry = &byte_80AA430[entry_index * SPRITE_ENTRY_SIZE];
    const u8 *sprite = entry + (u32)object->Param2;   /* { category, index } */
    u32 category = *sprite;

    if (category == NO_SPRITE_CATEGORY)
        return category;

    call_sprite_load_sub_80AA3C2(0x80, category, sprite[1], (u32)(uintptr_t)object);

    u32 animation = object->Param1;
    if (*sprite != FULL_ANIM_CATEGORY)
        animation >>= 1;

    call_sprite_setAnimation_sub_80AA3C2(animation, (u32)(uintptr_t)object);
    call_sprite_loadAnimationData_sub_80AA3C2((u32)(uintptr_t)object);
    call_sprite_hasShadow((u32)(uintptr_t)object);

    /* give the sprite the priority of the map layer the object stands on */
    u32 priority = call_applyLayerEffectToOWObject_8035694_sub_80AA3C2((u32)(uintptr_t)object + OBJECT_LAYER_POSITION).r0;
    call_sprite_setPriority_8002E14_sub_80AA3C2(priority, (u32)(uintptr_t)object);

    return entry[4];
}

/* overworldObject_loadSprite_80AA3C2(r0 = sprite entry index, r5 = overworld object) -> r1 */
Next overworldObject_loadSprite_80AA3C2(void) {
    R1 = setup_object_sprite(R0, G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── overworldObject_tickTimedSequence_80AA402 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r5, r10, r11; } call_sub_80AA3C2_result_sub_80AA402;
/* register form: generated wrapper: overworldObject_loadSprite_80AA3C2 has no typed C interface yet */
static inline call_sub_80AA3C2_result_sub_80AA402 call_sub_80AA3C2_sub_80AA402(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(overworldObject_loadSprite_80AA3C2);
    return (call_sub_80AA3C2_result_sub_80AA402){ R1, R2, R5, R10, R11 };
}

typedef struct { u32 r1, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80AA402;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80AA402 call_PlaySoundEffect_sub_80AA402(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80AA402){ R1, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_sub_80AA402;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_80AA402 call_sprite_update_sub_80AA402(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_80AA402){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the object in r5 that drive this timed sequence. */
#define SEQ_TIMER 0x24      /* frames left before the next step */
#define SEQ_STEP  0x28      /* index of the next step */
#define SEQ_END   0xFF      /* step value that marks the end of the sequence */

#define SEQ_STEP_SOUND (0xCF + 0xFF)  /* sound effect played on each new step */

/* Count down the current step's timer. When it runs out, look up the next step:
 * unless the sequence has ended, play a sound and advance the step index.
 * The sprite is updated every frame. */
static void update_timed_sequence(OverworldMapObject *object) {
    s32 timer = object->Timer;

    object->Timer = timer - 1;
    if (timer < 1) {
        /* r1 = the step's duration, or SEQ_END */
        call_sub_80AA3C2_result_sub_80AA402 next = call_sub_80AA3C2_sub_80AA402(object->ExtraWord28, (u32)(uintptr_t)object);

        if (next.r1 != SEQ_END) {
            call_PlaySoundEffect_sub_80AA402(SEQ_STEP_SOUND, next.r2);
            object->ExtraWord28 = object->ExtraWord28 + 1;
        }
        object->Timer = next.r1;
    }

    call_sprite_update_sub_80AA402((u32)(uintptr_t)object);
}

/* overworldObject_tickTimedSequence_80AA402(r5 = object); r2, r10 and r11 are left as the callees set them */
Next overworldObject_tickTimedSequence_80AA402(void) {
    u32 saved_r4 = R4;   /* the sound call can change r4; the caller expects it kept */
    update_timed_sequence(G(OverworldMapObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── npc_releaseOverworldObject_80AA4B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_FreeOverworldMapObject_result_npc_releaseOverworldObject_80AA4B8;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_npc_releaseOverworldObject_80AA4B8 call_FreeOverworldMapObject_npc_releaseOverworldObject_80AA4B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_npc_releaseOverworldObject_80AA4B8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frees the map object in `objectId`. The free routine's results and flags
 * are left in the registers by the call, as the original leaves them. */
static void release_overworld_object(u32 objectId) {
    call_FreeOverworldMapObject_npc_releaseOverworldObject_80AA4B8(objectId);
}

/* npc_releaseOverworldObject_80AA4B8(r5 = object id); returns to the caller. */
Next npc_releaseOverworldObject_80AA4B8(void) {
    release_overworld_object(R5);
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

typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_pickBattleSettingsEntry_80AA5F4_result;
/* register form: generated wrapper: pickBattleSettingsEntry_80AA5F4 has no typed C interface yet */
static inline call_pickBattleSettingsEntry_80AA5F4_result call_pickBattleSettingsEntry_80AA5F4(u32 r2) {
    R2 = r2;
    GUEST_CALL(pickBattleSettingsEntry_80AA5F4);
    return (call_pickBattleSettingsEntry_80AA5F4_result){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings(u32 battle_settings);
/* generated wrapper: GetBattleSettingsUnk01FromBattleSettings calls its typed function get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings directly (C values, no guest registers) */
static inline u32 call_GetBattleSettingsUnk01FromBattleSettings(u32 battle_settings) {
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

typedef struct {
    u32 result;   /* r0 */
    u32 out_r2;   /* r2 */
} EncounterResult;

static EncounterResult make_result(u32 result, u32 out_r2) {
    EncounterResult res = { result, out_r2 };
    return res;
}

static EncounterResult try_encounter(Toolkit *toolkit, u32 entry_r2) {
    GameState *game_state = toolkit->GameStatePtr;
    S2001c04 *encounter = toolkit->S2001c04_Ptr;
    u32 out_r2 = entry_r2;

    /* Random encounters only happen in map groups 0x80 and up. */
    u8 map_group = game_state->MapGroup;
    if (map_group < MAP_GROUP_REAL_WORLD_START)
        return make_result(0, out_r2);

    /* A roll is made every 0x40 steps. */
    u32 step_acc = encounter->EncounterStepAccumulator;
    u32 roll_value = encounter->EncounterRollValue;
    out_r2 = roll_value;
    if ((s32)(step_acc - roll_value) < 0x40)
        return make_result(0, out_r2);
    encounter->EncounterRollValue = step_acc;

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
                return make_result(battle_data, out_r2);
            }
        }
    }

    /* The fixed slot in dword_2000B30 is tried once, then marked used. */
    u32 settings = 0;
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
    ST32((u32)(uintptr_t)game_state + oGameState_CurBattleDataPtr, settings);

    /* Without the gate flag, stat 0x1E can still cancel the battle. */
    if (encounter->EncounterGate == 0) {
        u32 navi1e = call_GetCurPETNavi();
        u32 stat1e = call_GetCurPETNaviStatsByte(navi1e, 0x1E);
        if (stat1e == 0)
            return make_result(settings, out_r2);
    }

    /* Accept the battle unless the step counter has passed its limit. */
    u32 unk01 = call_GetBattleSettingsUnk01FromBattleSettings(settings);
    u32 navi3e = call_GetCurPETNavi();
    u32 hword = call_GetCurPETNaviStatsHword(navi3e, 0x3E);
    s32 quotient = (s32)(hword + 4) / 5;
    if (quotient <= (s32)unk01)
        return make_result(settings, out_r2);

    /* Reset the step counters after a battle is cancelled. */
    encounter->EncounterStepAccumulator = 0;
    encounter->EncounterRollValue = 0;
    return make_result(0, out_r2);
}

Next battle_tryEncounter_80AA4C0(void) {
    EncounterResult res = try_encounter(G(Toolkit, R10), R2);
    R0 = res.result;
    R2 = res.out_r2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chooseRandomEncounterMaybe_80aa5e4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_pickBattleSettingsEntry_80AA5F4_result_chooseRandomEncounterMaybe_80aa5e4;
/* register form: generated wrapper: pickBattleSettingsEntry_80AA5F4 has no typed C interface yet */
static inline call_pickBattleSettingsEntry_80AA5F4_result_chooseRandomEncounterMaybe_80aa5e4 call_pickBattleSettingsEntry_80AA5F4_chooseRandomEncounterMaybe_80aa5e4(u32 r2) {
    R2 = r2;
    GUEST_CALL(pickBattleSettingsEntry_80AA5F4);
    return (call_pickBattleSettingsEntry_80AA5F4_result_chooseRandomEncounterMaybe_80aa5e4){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Pick a random battle settings entry (index 0x1F) and store it as the current battle data.
 * The callee's registers are left as the original leaves them: r0 holds the picked entry. */
static void choose_random_encounter_maybe(void) {
    u32 game_state = LD32(A_eToolkit + oToolkit_GameStatePtr);
    u32 battle_settings = call_pickBattleSettingsEntry_80AA5F4_chooseRandomEncounterMaybe_80aa5e4(0x1F).r0;
    ST32(game_state + oGameState_CurBattleDataPtr, battle_settings);
}

/* chooseRandomEncounterMaybe_80aa5e4 (080AA5E4): no arguments beyond the toolkit, no flags. */
Next chooseRandomEncounterMaybe_80aa5e4(void) {
    choose_random_encounter_maybe();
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

typedef struct {
    u32 entry;   /* result in r0 */
    u32 r4;      /* entry values of r4-r7, restored on return */
    u32 r5;
    u32 r6;
    u32 r7;
} PickResult;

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
static PickResult pick_battle_settings_entry(u32 filter, Toolkit *toolkit,
                                             u32 r4, u32 r5, u32 r6, u32 r7) {
    PickResult res = { 0, r4, r5, r6, r7 };

    u32 slot = settings_slot_for_events();
    GameState *gameState = toolkit->GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;

    /* Groups 0x80 and up use the second table, with the group index rebased. */
    if (mapGroup >= MAP_GROUP_REAL_WORLD_START) {
        mapGroup -= MAP_GROUP_REAL_WORLD_START;
        slot += 4;
    }

    /* Two-level lookup: table -> group list -> entry list for this map. */
    u32 groupList = LD32(LD32(slot) + mapGroup * 4);
    u32 entry = LD32(groupList + mapNumber * 4);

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
    res.entry = candidates[frame % count];
    return res;
}

/* pickBattleSettingsEntry_80AA5F4(r2 = filter, r10 = toolkit, r4-r7 kept) -> r0 */
Next pickBattleSettingsEntry_80AA5F4(void) {
    PickResult res = pick_battle_settings_entry(R2, G(Toolkit, R10), R4, R5, R6, R7);
    R0 = res.entry;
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

typedef struct { u32 r0; } call_GetVerActorTyAndAIIdx_80182B4_result;
/* register form: generated wrapper: GetVerActorTyAndAIIdx_80182B4 has no typed C interface yet */
static inline call_GetVerActorTyAndAIIdx_80182B4_result call_GetVerActorTyAndAIIdx_80182B4(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (call_GetVerActorTyAndAIIdx_80182B4_result){ R0 };
}

/* register form: generated wrapper: battle_getSpawnSlotByte has no typed C interface yet */
static inline u32 call_battle_getSpawnSlotByte(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getSpawnSlotByte);
    return R0;
}

/* Enemy-table entry kinds (bit 0 of the kind byte is ignored). */
#define ENTRY_KIND_ENEMY 0x10
#define ENTRY_KIND_END   0xF0
#define ENTRY_KIND_MASK  0xFE
#define BOSS_MIN_ACTOR_TYPE 4

/* Scans the enemy table at `table` for a version-0 boss actor whose spawn slot
 * passes the table limit. Returns 1 if the check passes, else 0. */
static u32 check_version_boss_spawn(u32 table) {
    u32 result = 0;
    u32 boss_type = 0;   /* actor type of the last matching enemy (0 if none) */
    u32 boss_slot = 0;   /* spawn slot byte of that enemy */

    /* Event flag 0x1D8 must be set, otherwise there is no boss spawn. */
    if (call_TestEventFlagFromImmediate_battle_checkVersionBossSpawn(1, 0xD8))
        return result;

    u32 entry = LD32(table + 0xC);
    for (;;) {
        u32 kind = LD8(entry) & ENTRY_KIND_MASK;
        if (kind == ENTRY_KIND_END)
            break;

        if (kind == ENTRY_KIND_ENEMY) {
            /* 12-bit enemy index: low byte plus the low nibble of the next byte. */
            u32 enemy_index = LD8(entry + 2) + ((LD8(entry + 3) & 0xF) << 8);
            u32 info = call_GetVerActorTyAndAIIdx_80182B4(enemy_index).r0;

            /* Only version 0 enemies with a boss-range actor type qualify. */
            if (LD8(info + 1) == 0) {
                u32 actor_type = LD8(info);
                if (actor_type >= BOSS_MIN_ACTOR_TYPE) {
                    boss_type = actor_type;
                    boss_slot = LD8(info + 2);
                }
            }
        }

        entry += 4;
    }

    if ((s32)boss_type < BOSS_MIN_ACTOR_TYPE)
        return result;

    /* The slot must be at or above the per-type limit from the table at word_80AA754. */
    {
        u32 slot_byte = call_battle_getSpawnSlotByte(boss_slot);
        u32 limit = word_80AA754[(boss_type - BOSS_MIN_ACTOR_TYPE)];
        if ((s32)slot_byte >= (s32)limit)
            result = 1;
    }

    return result;
}

/* battle_checkVersionBossSpawn: r7 = table pointer -> r0 = 0 or 1.
 * r4-r7 are restored by the original's push/pop, so they are left untouched. */
Next battle_checkVersionBossSpawn(void) {
    R0 = check_version_boss_spawn(R7);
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

typedef struct { u32 seed, temp_a, temp_b, temp_c; } call_GetPositiveSignedRNG_result;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result call_GetPositiveSignedRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result){ R0, R2, R3, R7 };
}

/* Event 214 lucky roll: succeeds only if EVENT_214 is set and the low byte
 * of the positive-signed RNG roll is at most LUCKY_ROLL_MAX.
 * Returns 1 on success, 0 otherwise. */
static u32 lucky_roll_succeeds(void) {
    /* TestEventFlagFromImmediate: Z clear when the flag is set */
    bool event_flag =
        call_TestEventFlagFromImmediate_tryEvent214LuckyRoll_80AA78C(EVENT_214_FLAG_HIGH_BYTE, EVENT_214_FLAG_LOW_BYTE);
    if (event_flag)
        return 0;

    u32 roll = call_GetPositiveSignedRNG().seed & 0xFF;
    if (roll > LUCKY_ROLL_MAX)
        return 0;

    return 1;
}

/* tryEvent214LuckyRoll_80AA78C: returns 1 if the lucky roll succeeded, else 0.
 * The original's saved registers are restored by its pop, so they are not written here. */
Next tryEvent214LuckyRoll_80AA78C(void) {
    R0 = lucky_roll_succeeds();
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate_checkEventFlag217(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Returns 1 if event flag 217 is set, else 0.
 * TestEventFlagFromImmediate: Z clear when the flag is set. */
static u32 is_event_flag_217_set(void) {
    call_TestEventFlagFromImmediate_result test = call_TestEventFlagFromImmediate_checkEventFlag217(2, 0x17); /* movflag EVENT_217 */
    if (test.z)
        return 0;
    return 1;
}

/* checkEventFlag217: returns r0 = 1 if EVENT_217 is set, else 0. r4 is preserved. */
Next checkEventFlag217(void) {
    u32 is_set = is_event_flag_217_set();
    R0 = is_set;
    SET_FLAGS_NZ(R0);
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
    return lookup_enemy_struct2(enemy_idx).r0;
}

/* Result of the enemy-icon walk: final accumulator (→r0) and last ORR term (→r2). */
struct enemy_icon_walk_result {
    u32 r0;
    u32 r2;
};

/* Walk the per-enemy state entry list, accumulating icon bits.
 *   Seed: if byte at obj+7 == 2, start flags at 0x40.
 *   Each entry's first byte & 0xF0 selects:
 *     0xF0 → terminator; return accumulated flags.
 *     0x10 → enemy_getStruct2 lookup; OR (1 << nibble) into flags.
 *            If struct byte[2] >= 4, short-circuit return 0x20.
 *     else → advance entry by 4, keep scanning.
 * r2 tracks the most recent `1 << shift` value (unchanged from input if
 * the 0x10 case is never reached). */
static struct enemy_icon_walk_result sub_80AA824_impl(u32 obj, u32 r2_in) {
    u32 flags = (LD8(obj + 7) == 2) ? 0x40u : 0u;
    u32 entry = LD32(obj + 0xC);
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
    struct enemy_icon_walk_result res = sub_80AA824_impl(R0, R2);
    R0 = res.r0;
    R2 = res.r2;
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
u32 roll_random_drop(Toolkit *toolkit) {
    u32 rng = get_positive_rng();
    u32 chosen_state = 0;
    u32 chosen_item = 0;

    u32 slot = (uintptr_t)toolkit->BattleStatePtr + 0x90;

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
    SET_FLAGS_CMP(roll_random_drop(G(Toolkit, R10)), 4);
    RETURN_TO_CALLER();
}

/* ── battle_rollRewardAndBonus_80AA8E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool c, v; } call_battle_pickChipAttr_80AA910_result;
/* register form: generated wrapper: battle_pickChipAttr_80AA910 has no typed C interface yet */
static inline call_battle_pickChipAttr_80AA910_result call_battle_pickChipAttr_80AA910(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_pickChipAttr_80AA910);
    return (call_battle_pickChipAttr_80AA910_result){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of battle_rollRewardAndBonus_80AA8E0: r0 = chip attribute (or 0), r1 = Reward2Bonus (or 0), and the
 * r4/r7 values the original restores from its push. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r4;
    u32 r7;
} ChipAttrResult_battle_rollRewardAndBonus_80AA8E0;

/* Stack slots of the caller's frame that the callee reads and writes. */
#define FRAME_PICK_RESULT 0x1C
#define FRAME_BONUS       0x20

/* Runs battle_pickChipAttr when r1 != 0 and reads the battle state's Reward2Bonus.
 * sp is the frame base the callee sees, so the argument copies land where the
 * original stores them. */
static ChipAttrResult_battle_rollRewardAndBonus_80AA8E0 pick_chip_attr_frame(u32 r0, u32 r1, u32 r2, u32 r3,
                                           u32 r4, u32 r5, Toolkit *battleCtx,
                                           u32 r7, u32 sp) {
    ChipAttrResult_battle_rollRewardAndBonus_80AA8E0 out;
    u32 pickResult = 0;
    u32 bonus = 0;

    ST32(sp + FRAME_PICK_RESULT, 0);
    ST32(sp + FRAME_BONUS, 0);

    if (r1 != 0) {
        /* Keep copies of the arguments in the frame, as the original does. */
        ST32(sp + 0x00, r0);
        ST32(sp + 0x04, r1);
        ST32(sp + 0x08, r2);
        ST32(sp + 0x0C, r3);
        ST32(sp + 0x10, r4);
        ST32(sp + 0x14, r5);

        pickResult = call_battle_pickChipAttr_80AA910(r0, r1, r2, r3, r4, r5).r0;
        ST32(sp + FRAME_PICK_RESULT, pickResult);

        bonus = battleCtx->BattleStatePtr->Reward2Bonus;
        ST32(sp + FRAME_BONUS, bonus);
    }

    /* r4 and r7 are restored from the original's push/pop, so they return unchanged.
     * The C/V flags need no handling: the wrapper leaves the callee's flags in place,
     * and on the r1 == 0 path nothing sets them (tst r1, r1 only sets N/Z). */
    out.r0 = pickResult;
    out.r1 = bonus;
    out.r4 = r4;
    out.r7 = r7;
    return out;
}

/* battle_rollRewardAndBonus_80AA8E0(r0..r5, r10) -> r0, r1; r4, r7 preserved; C/V from the callee path */
Next battle_rollRewardAndBonus_80AA8E0(void) {
    /* register form: the callee reads its stack arguments through SP, so the caller's
     * 0x40-byte frame must be live (SP-relative) while the callee runs. */
    SP -= 0x40;
    ChipAttrResult_battle_rollRewardAndBonus_80AA8E0 res = pick_chip_attr_frame(R0, R1, R2, R3, R4, R5, G(Toolkit, R10), R7, SP);
    SP += 0x40;
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R7 = res.r7;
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
static u32 call_select_navi(u32 a0, u32 a1, u32 mode) {
    R0 = a0;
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

/* register form: calls sub_80AAB04 outside this file, which has no typed C interface yet */
static u32 call_apply_chip(u32 base, u32 a1, u32 a2) {
    R0 = base;
    R1 = a1;
    R2 = a2;
    GUEST_CALL(sub_80AAB04);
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

typedef struct {
    u32 value;
    u32 flag_a;
    u32 flag_b;
} ChipAttrResult;

/*
 * battle_pickChipAttr_80AA910: pick a chip attribute for the active navi based on stats byte 0x26.
 *
 * Bit 0 → mode A: apply chip via sub_80AAB04.
 * Bit 1 clear → mode B: read one attribute by computed offset.
 * Bit 1 set → mode C: scan attribute table columns for valid entries (bits 15:14 == 0),
 *   then pick one at random via GetPositiveSignedRNG + SWI divide.
 */
static ChipAttrResult pick_chip_attr(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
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
    ChipAttrResult cr = pick_chip_attr(R0, R1, R2, R3, R4, R5);
    R0 = cr.value;
    SET_FLAGS_ADD(cr.flag_a, cr.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_collectRewardRarityMask ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_getRewardTableRow_80AAE98 has no typed C interface yet */
static inline u32 call_battle_getRewardTableRow_80AAE98(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getRewardTableRow_80AAE98);
    return R0;
}

#define REWARD_ROW_ENTRIES 0x14
#define REWARD_RARITY_SHIFT 14   /* top two bits of a reward entry */

/* Returns a mask with bit N set if any entry of the selected reward table row
 * has rarity N (0-3). */
static u32 collect_reward_rarity_mask(u32 rowSelector) {
    u32 row = call_battle_getRewardTableRow_80AAE98(rowSelector);
    u32 mask = 0;

    for (s32 i = 0; i < REWARD_ROW_ENTRIES; i++) {
        u32 rarity = LD16(row + i * 2) >> REWARD_RARITY_SHIFT;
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

typedef struct { u32 r0, r4; } call_battle_collectRewardRarityMask_result;
/* register form: generated wrapper: battle_collectRewardRarityMask has no typed C interface yet */
static inline call_battle_collectRewardRarityMask_result call_battle_collectRewardRarityMask(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_collectRewardRarityMask);
    return (call_battle_collectRewardRarityMask_result){ R0, R4 };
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
static u32 pick_random_reward(u32 list, s32 count, u32 filtered) {
    u32 reward = 0;

    SP -= REWARD_FRAME_SIZE;
    ST32(SP + FRAME_SAVED_R4, R4);
    ST32(SP + FRAME_SAVED_R5, R5);
    ST32(SP + FRAME_SAVED_R6, R6);
    ST32(SP + FRAME_SAVED_R7, R7);
    ST32(SP + FRAME_SAVED_LR, LR);

    if (!filtered) {
        u32 index = bios_mod(call_GetPositiveSignedRNG_sub_80AAA3C().r0, (u32)count);
        reward = LD16(list + index * 2);
    } else {
        ST32(SP + FRAME_NUM_FOUND, 0);

        /* collect the eligible rewards */
        s32 i = 0;
        do {
            u32 entry = LD16(list + (u32)i * 2);
            ST32(SP + FRAME_CURRENT, entry);

            R4 = list;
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
    R0 = pick_random_reward(R0, (s32)R1, R2);
    RETURN_TO_CALLER();
}

/* ── damage_jitter_80AAA98 ── */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_get_positive_signed_rng(void) {
    return step_positive_rng().value;
}

/* Damage jitter for one hit.
 *   param1     base/lookup index (r0)
 *   bonus      signed value compared against (r2/8)*3 (r1)
 *   raw_mag    drives the (r2/8)*3 cap (r2)
 *   mode       0 = lookup+jitter+bonus, 1 = jitter+bonus, 2 = force jitter=2 then mode 0
 * Returns the result left in r0 (the original's last ADDS path's final add). */
static u32 damage_jitter(u32 param1, s32 bonus, u32 raw_mag, u32 mode) {
    u32 cap = 0x14;
    u32 mag_shifted = raw_mag >> 3;
    u32 cmp_value = mag_shifted * 3;            /* (r2/8) + (r2/8) + (r2/8) */

    /* cmp r1, r3 ; ble +2 ; mov r0,#0 — branch on signed */
    if (bonus > (s32)cmp_value)
        cap = 0;

    u32 rng = call_get_positive_signed_rng();
    u32 step = ((rng >> 8) & 1u) * 2u;          /* (rng>>8) & 1, then doubled */
    u32 lookup = (rng >> 16) & 0xFu;           /* next byte & 0xF */

    for (;;) {
        switch (mode) {
        case 0: {
            u8 base = LD8(A_byte_8020B9C + (param1 << 4) + lookup);
            /* original computes add,add,add (last is ADDS r0,r0,r1 -> r0 = base+step+cap) */
            return base + step + cap;
        }
        case 1: {
            /* step + cap; the original's last op here is ADDS r0,r0,r1 */
            return step + cap;
        }
        case 2: {
            step = 2;
            mode = 0;
            continue;
        }
        default:
            /* original: b loc_80AAAFA (infinite loop on any other value) */
            continue;
        }
    }
}

/* damage_jitter_80AAA98(r0=param1, r1=bonus, r2=raw_mag, r3=mode, r4=preserved) -> c v r0 r4 */
Next damage_jitter_80AAA98(void) {
    u32 out_r0 = damage_jitter(R0, (s32)R1, R2, R3);
    R0 = out_r0;
    /* Original's last flag-setting instruction on every exit path is
     * ADD(S) r0, r0, r1 (the final step's bonus add). With r1=0 here
     * (the prior add consumed the bonus into r0 then b exit), the flags
     * equal those of ADD r0, #0. */
    SET_FLAGS_ADD(R0, 0);
    /* R4 preserved (typed function never touches it). */
    RETURN_TO_CALLER();
}

/* ── rand_pickTable2bit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r7; } call_GetRNG_result_rand_pickTable2bit;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_rand_pickTable2bit call_GetRNG_rand_pickTable2bit(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_rand_pickTable2bit){ R0, R3, R7 };
}

/* Pick a 2-bit value from a 16-entry row of the table at byte_8020B9C.
 * The row is selected by table_row; the column by the low nibble of a random number.
 * Returns the stored byte shifted down to 2 bits. */
static u32 pick_table_2bit(u32 table_row) {
    u32 rng = call_GetRNG_rand_pickTable2bit().r0;
    u32 column = rng & 0xF;
    u32 entry = LD8(A_byte_8020B9C + (table_row << 4) + column);
    return entry >> 2;
}

/* rand_pickTable2bit(r0 = row) -> r0 */
Next rand_pickTable2bit(void) {
    R0 = pick_table_2bit(R0);
    RETURN_TO_CALLER();
}

/* ── util_nandByteArray40_80AAB88 ── */
/* Bitwise NAND of two 40-byte arrays: dst[i] = ~(a[i] | b[i]) for i in [0, 40).
 * The original's push/pop restores r5-r7, so r6/r7 keep their entry values. */
#define NAND_ARRAY_LEN 0x28

void nand_byte_array40(u32 src_a, u32 src_b, u32 dst) {
    for (u32 i = 0; i < NAND_ARRAY_LEN; i++) {
        u8 a = LD8(src_a + i);
        u8 b = LD8(src_b + i);
        ST8(dst + i, ~(a | b));
    }
}

/* util_nandByteArray40_80AAB88(r0 = src_a, r1 = src_b, r2 = dst) */
Next util_nandByteArray40_80AAB88(void) {
    nand_byte_array40(R0, R1, R2);   /* r6/r7 are left as the caller set them */
    RETURN_TO_CALLER();
}

/* ── battle_rollRandomChipDrop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_battle_rollRandomChipDrop(void) {
    return step_positive_rng().value;
}

typedef struct { u32 r0; bool c, v; } call_sub_80AAE36_result;
/* register form: generated wrapper: sub_80AAE36 has no typed C interface yet */
static inline call_sub_80AAE36_result call_sub_80AAE36(void) {
    GUEST_CALL(sub_80AAE36);
    return (call_sub_80AAE36_result){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void pack_sort_and_reinit_chip_aux_data(void);
/* generated wrapper: pack_sortAndReinitChipAuxData calls its typed function pack_sort_and_reinit_chip_aux_data directly (C values, no guest registers) */
static inline void call_pack_sortAndReinitChipAuxData(void) {
    pack_sort_and_reinit_chip_aux_data();
}

void tally_owned_chips_by_attr(u32 tally);
/* generated wrapper: get_tallyOwnedChipsByAttr calls its typed function tally_owned_chips_by_attr directly (C values, no guest registers) */
static inline void call_get_tallyOwnedChipsByAttr(u32 tally) {
    tally_owned_chips_by_attr(tally);
}

typedef struct { u32 r0; } call_rand_pickTable2bit_result;
/* register form: generated wrapper: rand_pickTable2bit has no typed C interface yet */
static inline call_rand_pickTable2bit_result call_rand_pickTable2bit(u32 r0) {
    R0 = r0;
    GUEST_CALL(rand_pickTable2bit);
    return (call_rand_pickTable2bit_result){ R0 };
}

typedef struct { u32 r0, r1; bool v; } call_getRandomChipBonusOfKindFromTable_result;
/* register form: generated wrapper: getRandomChipBonusOfKindFromTable has no typed C interface yet */
static inline call_getRandomChipBonusOfKindFromTable_result call_getRandomChipBonusOfKindFromTable(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getRandomChipBonusOfKindFromTable);
    return (call_getRandomChipBonusOfKindFromTable_result){ R0, R1, OVERFLOW_FLAG() };
}

/* battle_rollRandomChipDrop (bn6f, 080AAC8C-080AAD04)
 * Rolls the chip drop after a battle. Returns 0xFFFF when the roll gives nothing,
 * 0 when no owned chip is in range, otherwise a packed chip-bonus reward.
 * The original's C and V flags depend on the path, so the result also carries
 * CMP operands that leave the same flags. */

#define NO_DROP_VALUE 0xFFFF

typedef struct {
    u32 value;    /* r0 on return */
    u32 cmp_lhs;  /* CMP operands that leave the original's C and V flags */
    u32 cmp_rhs;
} ChipDropResult;

/* CMP a, b sets C = (a >= b) unsigned and V = signed overflow of a - b.
 * Pick operands that produce the requested carry and overflow. */
static ChipDropResult chip_drop_result(u32 value, bool carry, bool overflow) {
    ChipDropResult res;
    res.value = value;
    if (carry) {
        res.cmp_lhs = overflow ? 0x80000000u : 1u;
        res.cmp_rhs = overflow ? 1u : 0u;
    } else {
        res.cmp_lhs = overflow ? 0x7FFFFFFFu : 0u;
        res.cmp_rhs = overflow ? 0xFFFFFFFFu : 1u;
    }
    return res;
}

/* frame: 0x20-byte stack scratch area. frame+0 holds the argument,
 * frame+4 is the owned-chip tally buffer filled by get_tallyOwnedChipsByAttr. */
static ChipDropResult roll_chip_drop(u32 arg, u32 frame) {
    u32 tally = frame + 4;
    ST32(frame, arg);

    /* A low roll (< 8 of 256) must also pass the sub_80AAE36 gate. */
    u32 roll = call_GetPositiveSignedRNG_battle_rollRandomChipDrop() & 0xFF;
    if (roll < 8) {
        call_sub_80AAE36_result gate = call_sub_80AAE36();
        if (gate.r0 == 0)
            return chip_drop_result(NO_DROP_VALUE, gate.c, gate.v);
    }

    /* Pick a table category, then find a non-empty tally slot near it. */
    call_pack_sortAndReinitChipAuxData();
    call_get_tallyOwnedChipsByAttr(tally);
    u32 kind = call_rand_pickTable2bit(LD32(frame)).r0;
    u32 origin = kind * 2;              /* byte offset of the 16-bit entry */

    u32 offset = origin;
    bool searching_up = false;          /* true once the search has wrapped */
    u32 count;
    for (;;) {
        count = LD16(tally + offset);
        if (count != 0)
            break;
        if (!searching_up) {
            /* Walk down toward the start of the tally. */
            if ((s32)offset >= 2) {
                offset -= 2;
                continue;
            }
            /* Reached the start: walk up from the original slot. */
            searching_up = true;
            offset = origin;
            continue;
        }
        offset += 2;
        if ((s32)offset > 10)
            return chip_drop_result(0, false, false);   /* no owned chip in range */
    }

    /* Choose one of the `count` owned chips at random and fetch its bonus. */
    u32 index = offset >> 1;
    u32 rng = call_GetPositiveSignedRNG_battle_rollRandomChipDrop();
    /* BIOS Div(rng, count): the remainder selects the chip. */
    u32 pick = (u32)((s32)rng % (s32)count);
    call_getRandomChipBonusOfKindFromTable_result bonus =
        call_getRandomChipBonusOfKindFromTable(index, pick);

    /* The original packs the second result as (r1 << 9) | r0; its LSL sets C from bit 23. */
    bool carry = ((bonus.r1 >> 23) & 1) != 0;
    return chip_drop_result(bonus.r0 | (bonus.r1 << 9), carry, bonus.v);
}

/* The original's push/pop of r4, r6, r7 is not reproduced. Those registers are
 * restored by the original on return, so the adapter leaves them alone. */
Next battle_rollRandomChipDrop(void) {
    /* register form: the 0x20-byte frame is reserved on the guest stack, as in the original,
     * and its address is passed to the typed core, which stores and reads the scratch slots */
    SP -= 0x20;
    ChipDropResult res = roll_chip_drop(R0, SP);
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

typedef struct {
    u32 chipId;     /* r0 on return: the chip found, or CHIP_ID_LIMIT if none */
    u32 bonus;      /* r1 on return: chip data byte at the picked slot */
    u32 slot;       /* the slot index picked from the row; only used to set V */
} ChipBonus;

/* register form: SWI 6 (Div) takes numerator in r0 and denominator in r1,
 * and returns the quotient in r0. */
static u32 bios_div_quotient(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

static ChipBonus pick_random_chip_bonus(u32 bonusKind, s32 matchesToSkip) {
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
static inline u32 call_getChip8021DA8_get_tallyOwnedChipsByAttr(u32 which_chip) {
    return chip_data_ptr_getChip8021DA8(which_chip).addr;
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

void tally_owned_chips_by_attr(u32 tally) {
    /* Clear the three u32 counters. */
    ST32(tally, 0);
    ST32(tally + 4, 0);
    ST32(tally + 8, 0);

    Rec_dword_203300C *slot = dword_203300C;
    for (u32 chip = OWNED_CHIP_SLOT_FIRST; chip < OWNED_CHIP_SLOT_END;
         chip++, slot += 1) {
        /* Skip slots that are not owned. */
        if (slot->unk_00 == 0)
            continue;

        u32 chip_data = call_getChip8021DA8_get_tallyOwnedChipsByAttr(chip);
        u8 attr = LD8(chip_data + CHIP_ATTR_OFFSET);
        if (attr == CHIP_ATTR_NONE)
            continue;

        /* Each attribute counter is a u16 at tally + attr * 2. */
        u32 counter = tally + attr * 2;
        ST16(counter, LD16(counter) + 1);
    }
}

/* get_tallyOwnedChipsByAttr(r0 = tally pointer) */
Next get_tallyOwnedChipsByAttr(void) {
    tally_owned_chips_by_attr(R0);
    RETURN_TO_CALLER();
}

/* ── pack_sortAndReinitChipAuxData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
/* generated wrapper: TakeChips calls its typed function take_chips directly (C values, no guest registers) */
static inline void call_TakeChips(u32 chip_idx, u32 chip_code, u32 amount) {
    take_chips(chip_idx, chip_code, amount);
}

typedef struct { u32 r3; } call_CopyWords_result_pack_sortAndReinitChipAuxData;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_pack_sortAndReinitChipAuxData call_CopyWords_pack_sortAndReinitChipAuxData(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_pack_sortAndReinitChipAuxData){ R3 };
}

PackAddResult pack_add_chip_set_library_flag(u32 chip_idx, u32 search_item, u32 count);
/* generated wrapper: pack_addChipByIdSetLibraryFlag_8021B2A calls its typed function pack_add_chip_set_library_flag directly (C values, no guest registers) */
static inline void call_pack_addChipByIdSetLibraryFlag_8021B2A(u32 chip_idx, u32 search_item, u32 count) {
    pack_add_chip_set_library_flag(chip_idx, search_item, count);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u32 call_getChip8021DA8_pack_sortAndReinitChipAuxData(u32 which_chip) {
    return chip_data_ptr_getChip8021DA8(which_chip).addr;
}

/* Chip list entries are 16-bit: low 9 bits are the chip index, high 7 bits the search item. */
#define CHIP_LIST_ENTRIES_PER_SLOT 0x1E   /* 30 halfwords per slot; slot count is at S2001c04 + 5 */
#define CHIP_AUX_STRIDE            0x0C   /* size of one chip aux record */
#define CHIP_AUX_RECORD_COUNT      0x140  /* 0xA0 * 2 records */

/* Number of list entries: 30 per slot, times the slot count byte. */
static u32 chip_list_entry_count(void) {
    u32 slot_count_block = LD32(A_eToolkit + oToolkit_S2001c04_Ptr);
    return CHIP_LIST_ENTRIES_PER_SLOT * LD8(slot_count_block + 5);
}

static u32 chip_list_cursor(void) {
    return LD32(A_eToolkit + oToolkit_S_Chip_2002178_Ptr);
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
        u32 chip = call_getChip8021DA8_pack_sortAndReinitChipAuxData((u32)chip_index);
        bool keep = true;

        if (LD8(chip + 7) == 2)
            keep = false;
        else if (LD8(chip + 9) & 0x20)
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
    call_CopyWords_pack_sortAndReinitChipAuxData(LD32(A_eToolkit + oToolkit_Unk2002230_Ptr), A_dword_2033000, 0xF00);

    add_chips_from_list();
    reinit_chip_aux_data();
}

Next pack_sortAndReinitChipAuxData(void) {
    pack_sort_and_reinit_chip_aux_data();
    RETURN_TO_CALLER();
}

/* ── battle_getRewardTableRow_80AAE98 ── */
/* battle_getRewardTableRow_80AAE98(r0 = index): return &byte_80AAEA8[index * 0x28] (each entry is 0x28 bytes). */
Next battle_getRewardTableRow_80AAE98(void) {
    R0 = (u32)R0 * 0x28 + (u32)A_byte_80AAEA8;
    RETURN_TO_CALLER();
}
