/*
 * ow_player.c: readable functions of bn6f ow_player.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── owPlayer_main ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_owPlayer_main(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 flagByte, eventState; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_owPlayer_main;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_owPlayer_main call_TestEventFlagFromImmediate_owPlayer_main(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_owPlayer_main){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 navi, gameState; } call_GetCurPETNavi_result_owPlayer_main;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_owPlayer_main call_GetCurPETNavi_owPlayer_main(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_owPlayer_main){ R0, R3 };
}

typedef struct { u32 statValue, naviStats; bool c, v; } call_GetCurPETNaviStatsByte_result;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result call_GetCurPETNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 flagByte; bool c, v; } call_SetEventFlagFromImmediate_result_owPlayer_main;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_owPlayer_main call_SetEventFlagFromImmediate_owPlayer_main(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_owPlayer_main){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_owPlayer_main(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 animData, loaderScratch, loaderState, spritePtr; } call_sprite_loadAnimationData_result_owPlayer_main;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_owPlayer_main call_sprite_loadAnimationData_owPlayer_main(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_owPlayer_main){ R1, R2, R4, R5 };
}

typedef struct { u32 spritePtr, scaledOffset; } call_sprite_makeScalable_result;
/* register form: generated wrapper: sprite_makeScalable has no typed C interface yet */
static inline call_sprite_makeScalable_result call_sprite_makeScalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeScalable);
    return (call_sprite_makeScalable_result){ R5, R7 };
}

typedef struct { u32 affineParam, affineScratch, spriteOffset, spritePtr, affineTable, affineIndex; } call_sprite_setScaleParameters_result;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result call_sprite_setScaleParameters(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result){ R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 spriteFlags, spriteScratch, spritePtr; } call_sprite_makeUnscalable_result;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result call_sprite_makeUnscalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result){ R1, R2, R5 };
}

/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline void call_sprite_zeroColorShader(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
}

typedef struct { u32 triggerValue, triggerType, triggerScratch, triggerPtr, triggerObject, shapeData, shapeTemp, coordX, coordY, toolkitAddr, triggerIndex, triggerLimit; } call_checkCoordinateTrigger_8031a7a_result;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result call_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result){ R0, R1, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline void call_sprite_setColorShader(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 updateResult, spriteState, updateScratch, workAddr, loopCount, spritePtr; bool z, n, c, v; } call_sprite_update_result_owPlayer_main;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_owPlayer_main call_sprite_update_owPlayer_main(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_owPlayer_main){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Map "trigger" under the player that tints the sprite, and the tint it applies. */
#define OW_TINT_TRIGGER       0x3C
#define OW_TINT_TRIGGER_COLOR 0xA108

/* Event flags are passed to the event-flag functions as two bytes (high, low). */
enum {
    SLIP_RUN_FLAG_HIGH = 0x17,         /* the Slip Run flag (1716) */
    SLIP_RUN_FLAG_LOW = 0x16,
    SLIP_RUN_BLOCK_FLAG_HIGH = 0x0B,   /* flag that disables the Slip Run check (BE4) */
    SLIP_RUN_BLOCK_FLAG_LOW = 0xE4,
    SLIP_RUN_STATE_FLAG_HIGH = 0x17,   /* in-Slip-Run state flag (173D) */
    SLIP_RUN_STATE_FLAG_LOW = 0x3D
};

/* Run the handler for the player object's current state (spawn, update or despawn). */
static void run_player_state_handler(u32 handler, u32 stateOffset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = stateOffset;
    GUEST_CALL_ADDR(handler);
}

/* Flag a Slip Run: set when the current PET navi has the Slip Run stat and is on an internet map.
 * Skipped entirely while the block flag is set. */
static void update_slip_run_flag(void) {
    GameState *state;
    u32 navi;

    call_ClearEventFlagFromImmediate_owPlayer_main(SLIP_RUN_FLAG_HIGH, SLIP_RUN_FLAG_LOW);

    if (!call_TestEventFlagFromImmediate_owPlayer_main(SLIP_RUN_BLOCK_FLAG_HIGH, SLIP_RUN_BLOCK_FLAG_LOW).z)
        return;

    navi = call_GetCurPETNavi_owPlayer_main().navi;
    if (call_GetCurPETNaviStatsByte(navi, offsetof(NaviStats, SlipRun)).statValue == 0)
        return;

    state = eToolkit.GameStatePtr;
    if (state->MapGroup < INTERNET_MAP_GROUP_START)
        return;

    call_SetEventFlagFromImmediate_owPlayer_main(SLIP_RUN_FLAG_HIGH, SLIP_RUN_FLAG_LOW);
}

/* Apply the navi's rotation/squash on internet maps; default values need no scaling.
 * spritePtr and scratchValue follow what the callees leave behind. */
static void apply_navi_scaling(u32 playerAddr, u32 *spritePtr, u32 *scratchValue) {
    u32 rotation, horizontal, vertical;

    *spritePtr = call_sprite_makeScalable(playerAddr).spritePtr;

    rotation = eStruct2000aa0.OWPlayerNaviRotation;
    horizontal = eStruct2000aa0.OWPlayerNaviHorizontalCompress;
    vertical = eStruct2000aa0.OWPlayerNaviVerticalCompress;

    if (rotation != DEFAULT_OW_PLAYER_NAVI_ROTATION
            || horizontal != DEFAULT_OW_PLAYER_NAVI_HORIZONTAL_COMPRESS
            || vertical != DEFAULT_OW_PLAYER_NAVI_VERTICAL_COMPRESS) {
        call_sprite_setScaleParameters_result scaled =
            call_sprite_setScaleParameters(rotation, horizontal, vertical, playerAddr);
        *spritePtr = scaled.spritePtr;
        *scratchValue = scaled.affineScratch;
    } else {
        call_sprite_makeUnscalable_result unscaled = call_sprite_makeUnscalable(playerAddr);
        *spritePtr = unscaled.spritePtr;
        *scratchValue = unscaled.spriteScratch;
    }
}

/* A navi color shader (internet maps only) takes priority over the map's tint trigger. */
static void apply_player_color_shader(OWPlayerObject *player, bool onInternet, u32 *spritePtr, u32 *scratchValue) {
    u32 playerAddr = (uintptr_t)player;
    u32 shader = 0;
    call_checkCoordinateTrigger_8031a7a_result trigger;

    if (onInternet)
        shader = eStruct2000aa0.OWPlayerNaviColorShader;

    if (shader != 0) {
        call_sprite_setColorShader(shader, playerAddr);
        return;
    }

    call_sprite_zeroColorShader(playerAddr);
    trigger = call_checkCoordinateTrigger_8031a7a((uintptr_t)&player->Coords);
    *spritePtr = trigger.triggerObject;
    *scratchValue = trigger.triggerScratch;
    if (trigger.triggerValue == OW_TINT_TRIGGER)
        call_sprite_setColorShader(OW_TINT_TRIGGER_COLOR, playerAddr);
}

/* Per-frame update of the overworld player object.
 * Returns the game state pointer, which the original leaves behind for its caller.
 * spritePtr and scratchValue return the values the callees leave in their registers. */
static GameState *update_ow_player(OWPlayerObject *player, u32 *spritePtr, u32 *scratchValue) {
    OWPlayerObject *playerAddr = player;
    u32 stateOffset, animation;
    GameState *state;
    bool onInternet;

    *spritePtr = (u32)(uintptr_t)playerAddr;

    update_slip_run_flag();

    stateOffset = player->Unk_08;
    /* Player state handler jump table */
    run_player_state_handler(off_809D25C[stateOffset / sizeof(*off_809D25C)], stateOffset);

    /* restart the sprite animation only when the selection changes */
    animation = player->AnimationSelect;
    if (animation != player->AnimationSelectUpdate) {
        call_sprite_loadAnimationData_result_owPlayer_main loaded;

        player->AnimationSelectUpdate = animation;
        call_sprite_setAnimation_owPlayer_main(animation, (u32)(uintptr_t)playerAddr);
        loaded = call_sprite_loadAnimationData_owPlayer_main((u32)(uintptr_t)playerAddr);
        *spritePtr = loaded.spritePtr;
        *scratchValue = loaded.loaderScratch;
    }

    state = eToolkit.GameStatePtr;
    onInternet = state->MapGroup >= INTERNET_MAP_GROUP_START;
    if (onInternet)
        apply_navi_scaling((u32)(uintptr_t)playerAddr, spritePtr, scratchValue);
    apply_player_color_shader(player, onInternet, spritePtr, scratchValue);

    call_sprite_setPalette(eStruct2000aa0.OWPlayerNaviPaletteIndex, (u32)(uintptr_t)playerAddr);

    /* during a Slip Run the sprite only animates while the player is busy or in a cutscene */
    if (call_TestEventFlagFromImmediate_owPlayer_main(SLIP_RUN_STATE_FLAG_HIGH, SLIP_RUN_STATE_FLAG_LOW).z
            || eToolkit.GameStatePtr->OWPlayerBusyOrCutscene != 0) {
        call_sprite_update_result_owPlayer_main updated = call_sprite_update_owPlayer_main(playerAddr);
        *spritePtr = updated.spritePtr;
        *scratchValue = updated.updateScratch;
    }

    return state;
}

/* owPlayer_main(player object in R5) */
/* register form: a callee leaves a stack address in r8, so the callees must run at the
 * original's stack depth (one word pushed) */
Next owPlayer_main(void) {
    u32 spritePtr;
    u32 scratchValue = R2;
    SP -= 4;
    R6 = (u32)(uintptr_t)update_ow_player(G(OWPlayerObject, R5), &spritePtr, &scratchValue);
    SP += 4;
    R5 = spritePtr;
    R2 = scratchValue;
    RETURN_TO_CALLER();
}

/* ── owPlayer_spawnInit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owPlayer_spawnInit(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r4, r5; } call_sprite_load_result;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result call_sprite_load(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result){ R4, R5 };
}

typedef struct { u32 r3; } call_sprite_noShadow_result;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result call_sprite_noShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result){ R3 };
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_owPlayer_update_809D348_result;
/* register form: generated wrapper: owPlayer_update_809D348 has no typed C interface yet */
static inline call_owPlayer_update_809D348_result call_owPlayer_update_809D348(u32 r3, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(owPlayer_update_809D348);
    return (call_owPlayer_update_809D348_result){ R5, R8, R9, R10, R11, R12 };
}

/* owPlayer_spawnInit: 0809D270-0809D348
 * Sets up the overworld player object: picks its sprite, loads it, resets the
 * movement state and runs the first position update. */

/* Picks the overworld sprite and animation for the player. Returns the sprite id;
 * *anim_out receives the animation index. */
static u32 choose_player_sprite(Toolkit *toolkit, u32 *anim_out) {
    u32 pet_navi = call_GetCurPETNavi();
    u32 sprite = PETNaviToNPCSpriteTable[pet_navi];
    u32 anim = 0x18;
    bool use_internet_table = true;
    GameState *game_state = toolkit->GameStatePtr;
    u32 map_group = game_state->MapGroup;

    if (map_group < INTERNET_MAP_GROUP_START) {
        /* Outside the internet, the copybot event decides the sprite. */
        sprite = 0x37;
        if (call_TestEventFlagFromImmediate_owPlayer_spawnInit(0x17, 0x29)) {
            /* Flag clear: use the default sprite and skip the table. */
            sprite = 0;
            use_internet_table = false;
        }
    }

    if (use_internet_table) {
        /* Internet sprite table, indexed by the 1-based entry in eStruct2000aa0. */
        u32 index = eStruct2000aa0.Sprite_04;
        if (index != 0) {
            const Rec_byte_809D338 *entry = &byte_809D338[(index - 1)];
            anim = entry->unk_00;
            sprite = entry->unk_01;
        }
    }

    *anim_out = anim;
    return sprite;
}

typedef struct {
    u32 r4;
    u32 lr;
} spawn_result;

/* Body of owPlayer_spawnInit. r8, r9, r11 and r12 are passed to the update
 * routine, whose wrapper leaves its results in the guest registers. */
static spawn_result owPlayer_spawnInit_body(u32 obj, Toolkit *toolkit, u32 r4_entry,
                                            u32 lr_entry, u32 r8, u32 r9,
                                            u32 r11, u32 r12) {
    u32 anim_id;
    u32 sprite_id;
    call_sprite_load_result loaded;
    spawn_result restored;

    /* register form: the original pushes {r4, lr} and owPlayer_update_809D348
     * reads SP (r8 is derived from it), so the same 8-byte frame must exist
     * for the whole function. */
    SP -= 8;
    ST32(SP, r4_entry);
    ST32(SP + 4, lr_entry);

    ST8(obj + oObjectHeader_Flags, OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE);

    sprite_id = choose_player_sprite(toolkit, &anim_id);
    loaded = call_sprite_load(0x80, anim_id, sprite_id, obj);
    obj = loaded.r5;

    ST8(obj + oOWPlayerObject_AnimationSelect, 0);
    ST8(obj + oOWPlayerObject_AnimationSelectUpdate, 0xFF);
    call_sprite_noShadow(obj);

    ST32(LD32((u32)(uintptr_t)toolkit + oToolkit_GameStatePtr) + oGameState_OverworldPlayerObjectPtr, obj);
    ST8(obj + oOWPlayerObject_Unk_08, 4);

    /* Zero 0x20 bytes at object + 0x48 */
    call_ZeroFillByWord(obj + 0x48, 0x20);

    ST8(obj + oOWPlayerObject_InteractionLocked, TRUE);
    ST8(obj + oOWPlayerObject_wallCollision_0c, TRUE);
    ST8(obj + oOWPlayerObject_LayerIndexOverride, 0);

    /* Keep only the low three bits of the facing direction. */
    ST8(obj + oOWPlayerObject_FacingDirection,
        LD8(obj + oOWPlayerObject_FacingDirection) & 7);

    ST8(obj + oOWPlayerObject_Unk_11, 0xFF);
    ST16(obj + 0x4C, 0);
    ST16(obj + 0x4E, 0);
    ST32(obj + oOWPlayerObject_Unk_38, 0);
    ST32(obj + oOWPlayerObject_Unk_3c, 0);
    ST32(obj + oOWPlayerObject_Unk_40, 0);
    ST32(obj + oOWPlayerObject_Unk_44, 0);
    ST8(obj + oOWPlayerObject_Unk_0d, 0);
    ST8(obj + oOWPlayerObject_Unk_0e, 0);
    ST8(obj + oOWPlayerObject_Unk_0f, 0);
    ST16(obj + oOWPlayerObject_Unk_18, 0);
    ST8(LD32((u32)(uintptr_t)toolkit + oToolkit_GameStatePtr) + oGameState_OWPlayerBusyOrCutscene, 0);

    /* Next position starts at the current position. */
    {
        u32 x = LD32(obj + oOWPlayerObject_X);
        u32 y = LD32(obj + oOWPlayerObject_Y);
        u32 z = LD32(obj + oOWPlayerObject_Z);
        ST32(obj + oOWPlayerObject_NextX, x);
        ST32(obj + oOWPlayerObject_NextY, y);
        ST32(obj + oOWPlayerObject_NextZ, z);
    }

    /* r3 is 0x4E here (last set before the stores above); r4 is the
     * value sprite_load returned. */
    call_owPlayer_update_809D348(0x4E, loaded.r4, obj, anim_id, r8, r9, r11, r12);

    /* Pop {r4, lr}: restore the saved values from the frame. */
    restored.r4 = LD32(SP);
    restored.lr = LD32(SP + 4);
    SP += 8;
    return restored;
}

Next owPlayer_spawnInit(void) {
    spawn_result result = owPlayer_spawnInit_body(R5, G(Toolkit, R10), R4, LR, R8, R9, R11, R12);
    R4 = result.r4;
    LR = result.lr;
    RETURN_TO_CALLER();
}

/* ── owPlayer_update_809D348 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_clampPlayerPosition_809E3D6_result_owPlayer_update_809D348;
/* register form: generated wrapper: clampPlayerPosition_809E3D6 has no typed C interface yet */
static inline call_clampPlayerPosition_809E3D6_result_owPlayer_update_809D348 call_clampPlayerPosition_809E3D6_owPlayer_update_809D348(void) {
    GUEST_CALL(clampPlayerPosition_809E3D6);
    return (call_clampPlayerPosition_809E3D6_result_owPlayer_update_809D348){ R5 };
}

typedef struct { u32 r0, r5, r8, r9, r10, r11, r12; } call_checkCollision_8030b6a_result_owPlayer_update_809D348;
/* register form: generated wrapper: checkCollision_8030b6a has no typed C interface yet */
static inline call_checkCollision_8030b6a_result_owPlayer_update_809D348 call_checkCollision_8030b6a_owPlayer_update_809D348(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCollision_8030b6a);
    return (call_checkCollision_8030b6a_result_owPlayer_update_809D348){ R0, R5, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_owPlayer_update_809D348(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

typedef struct { u32 r3; } call_ClearEventFlagFromImmediate_result_owPlayer_update_809D348;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_owPlayer_update_809D348 call_ClearEventFlagFromImmediate_owPlayer_update_809D348(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_owPlayer_update_809D348){ R3 };
}

/* register form: generated wrapper: ow_initSlipRunDirs has no typed C interface yet */
static inline void call_ow_initSlipRunDirs(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_initSlipRunDirs);
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_overworld_CheckPlayerAdvanceForwardTrigger_809E46E_result;
/* register form: generated wrapper: overworld_CheckPlayerAdvanceForwardTrigger_809E46E has no typed C interface yet */
static inline call_overworld_CheckPlayerAdvanceForwardTrigger_809E46E_result call_overworld_CheckPlayerAdvanceForwardTrigger_809E46E(void) {
    GUEST_CALL(overworld_CheckPlayerAdvanceForwardTrigger_809E46E);
    return (call_overworld_CheckPlayerAdvanceForwardTrigger_809E46E_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5; } call_owPlayerInputTick_809DB60_result;
/* register form: generated wrapper: owPlayerInputTick_809DB60 has no typed C interface yet */
static inline call_owPlayerInputTick_809DB60_result call_owPlayerInputTick_809DB60(u32 r5) {
    R5 = r5;
    GUEST_CALL(owPlayerInputTick_809DB60);
    return (call_owPlayerInputTick_809DB60_result){ R4, R5 };
}

typedef struct { bool z, n; } call_owMapObject_isHoveringElevator_0809E3A2_result_owPlayer_update_809D348;
/* register form: generated wrapper: owMapObject_isHoveringElevator_0809E3A2 has no typed C interface yet */
static inline call_owMapObject_isHoveringElevator_0809E3A2_result_owPlayer_update_809D348 call_owMapObject_isHoveringElevator_0809E3A2_owPlayer_update_809D348(void) {
    GUEST_CALL(owMapObject_isHoveringElevator_0809E3A2);
    return (call_owMapObject_isHoveringElevator_0809E3A2_result_owPlayer_update_809D348){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result_owPlayer_update_809D348;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_owPlayer_update_809D348 call_checkZCoordModifiers_8031612_owPlayer_update_809D348(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_owPlayer_update_809D348){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: owPlayer_809E0C8 has no typed C interface yet */
static inline void call_owPlayer_809E0C8(void) {
    GUEST_CALL(owPlayer_809E0C8);
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result_owPlayer_update_809D348;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result_owPlayer_update_809D348 call_applyLayerEffectToOWObject_8035694_owPlayer_update_809D348(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result_owPlayer_update_809D348){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; } call_sprite_setPriority_8002E14_result_owPlayer_update_809D348;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_owPlayer_update_809D348 call_sprite_setPriority_8002E14_owPlayer_update_809D348(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_owPlayer_update_809D348){ R3 };
}

/* register form: generated wrapper: owPlayer_isMoving_809DFA0 has no typed C interface yet */
static inline u32 call_owPlayer_isMoving_809DFA0_owPlayer_update_809D348(u32 r5) {
    R5 = r5;
    GUEST_CALL(owPlayer_isMoving_809DFA0);
    return R0;
}

/* register form: generated wrapper: owPlayer_checkJumpLandingAccumulateFacing_809DFC0 has no typed C interface yet */
static inline void call_owPlayer_checkJumpLandingAccumulateFacing_809DFC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(owPlayer_checkJumpLandingAccumulateFacing_809DFC0);
}

/* register form: generated wrapper: owPlayer_resetSneakRunAndCheckBButton_809DE98 has no typed C interface yet */
static inline void call_owPlayer_resetSneakRunAndCheckBButton_809DE98(void) {
    GUEST_CALL(owPlayer_resetSneakRunAndCheckBButton_809DE98);
}

/* Event flags, as the (high byte, low byte) pairs that movflag loads */
enum {
    FLAG_HI_17 = 0x17,
    FLAG_LO_EVENT_1716 = 0x16,
    FLAG_LO_EVENT_1718 = 0x18,
    FLAG_LO_IN_SLIPRUN_STATE = 0x3D,
    FLAG_LO_EVENT_173E = 0x3E,
    FLAG_LO_EVENT_173F = 0x3F,
    FLAG_HI_0B = 0x0B,
    FLAG_LO_EVENT_BE4 = 0xE4
};

/* register form: the build provides no typed wrapper for TestEventFlagFromImmediate,
 * which answers in the Z flag (clear when the event flag is set). */
static bool is_event_flag_set(u32 flagHi, u32 flagLo) {
    R0 = flagHi;
    R1 = flagLo;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();
}

/* register form: the build provides no typed wrapper for IsCutsceneScriptNonNull. */
static u32 cutscene_script_status(void) {
    GUEST_CALL(IsCutsceneScriptNonNull);
    return R0;
}

/* register form: call through the state table (an entry of off_809D450).
 * Returns r5, the player object pointer as the handler leaves it. */
static u32 call_player_state_handler(u32 stateOffset, u32 previousUnk0d, u32 z, u32 handler) {
    R0 = stateOffset;
    R1 = previousUnk0d;
    R2 = z;
    R7 = handler;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Count a counter down by `step`, stopping at zero. An empty counter is left alone. */
static void count_down_to_zero(u32 counterAddr, u32 step) {
    u32 counter = LD32(counterAddr);

    if (counter == 0)
        return;
    ST32(counterAddr, (s32)counter >= (s32)step ? counter - step : 0);
}

/* Per-frame update of the overworld player object. */
static void update_ow_player_owPlayer_update_809D348(u32 player) {
    u32 gameState = LD32(A_eToolkit + oToolkit_GameStatePtr);
    u32 stateOffset, x, y, z, previousUnk0d, layerArg;

    /* reset per-frame fields and shift the Unk_0d history along */
    ST8(gameState + oGameState_CoordInteractionTriggered, 0);
    ST8(player + oOWPlayerObject_Unk_13, 0);
    ST8(player + oOWPlayerObject_Unk_13, 0);
    ST8(player + oOWPlayerObject_Unk_0f, LD8(player + oOWPlayerObject_Unk_0e));
    previousUnk0d = LD8(player + oOWPlayerObject_Unk_0d);
    ST8(player + oOWPlayerObject_Unk_0e, previousUnk0d);
    ST8(player + oOWPlayerObject_Unk_0d, 0);

    /* the next position starts as the current one */
    x = LD32(player + oOWPlayerObject_X);
    y = LD32(player + oOWPlayerObject_Y);
    z = LD32(player + oOWPlayerObject_Z);
    ST32(player + oOWPlayerObject_NextX, x);
    ST32(player + oOWPlayerObject_NextY, y);
    ST32(player + oOWPlayerObject_NextZ, z);

    stateOffset = LD8(player + oOWPlayerObject_JumptableIndex_09);
    player = call_player_state_handler(stateOffset, previousUnk0d, z,
                                       LD32(A_off_809D450 + stateOffset));

    /* after a wall hit, clamp the position; if still colliding, abort any slip run */
    if (LD8(player + oOWPlayerObject_wallCollision_0c) != 0) {
        player = call_clampPlayerPosition_809E3D6_owPlayer_update_809D348().r5;
        call_checkCollision_8030b6a_result_owPlayer_update_809D348 collision =
            call_checkCollision_8030b6a_owPlayer_update_809D348(player + oOWPlayerObject_Coords);
        player = collision.r5;

        if (collision.r0 != 0 && is_event_flag_set(FLAG_HI_17, FLAG_LO_EVENT_1716)) {
            if (is_event_flag_set(FLAG_HI_17, FLAG_LO_IN_SLIPRUN_STATE))
                call_SetEventFlagFromImmediate_owPlayer_update_809D348(FLAG_HI_17, FLAG_LO_EVENT_173F);
            call_ClearEventFlagFromImmediate_owPlayer_update_809D348(FLAG_HI_17, FLAG_LO_IN_SLIPRUN_STATE);
            call_ClearEventFlagFromImmediate_owPlayer_update_809D348(FLAG_HI_17, FLAG_LO_EVENT_173E);
            call_ow_initSlipRunDirs(player);
        }
    }

    player = call_overworld_CheckPlayerAdvanceForwardTrigger_809E46E().r5;
    player = call_owPlayerInputTick_809DB60(player).r5;

    /* while interaction-locked on a hovering elevator, follow the floor height */
    if (call_owMapObject_isHoveringElevator_0809E3A2_owPlayer_update_809D348().z
        && LD8(player + oOWPlayerObject_InteractionLocked) != 0
        && !is_event_flag_set(FLAG_HI_0B, FLAG_LO_EVENT_BE4)) {
        call_checkZCoordModifiers_8031612_result_owPlayer_update_809D348 floor =
            call_checkZCoordModifiers_8031612_owPlayer_update_809D348(player + oOWPlayerObject_Coords);
        player = floor.r5;
        ST32(player + oOWPlayerObject_Z, floor.r0 << 16);
    }

    if (is_event_flag_set(FLAG_HI_17, FLAG_LO_EVENT_1718)) {
        call_ClearEventFlagFromImmediate_owPlayer_update_809D348(FLAG_HI_17, FLAG_LO_EVENT_1718);
        call_owPlayer_809E0C8();
    }

    /* apply the map layer's effect unless the layer is overridden */
    layerArg = LD8(player + oOWPlayerObject_LayerIndexOverride);
    if (layerArg == 0) {
        call_applyLayerEffectToOWObject_8035694_result_owPlayer_update_809D348 layer =
            call_applyLayerEffectToOWObject_8035694_owPlayer_update_809D348(player + oOWPlayerObject_Coords);
        layerArg = layer.r0;
        player = layer.r5;
    }
    call_sprite_setPriority_8002E14_owPlayer_update_809D348(layerArg, player);

    /* moving outside a cutscene advances a step total and runs down two counters */
    if (call_owPlayer_isMoving_809DFA0_owPlayer_update_809D348(player) != 0 && cutscene_script_status() == 0) {
        u32 step = LD8(player + oOWPlayerObject_Unk_13);
        u32 stepData = LD32(A_eToolkit + oToolkit_S2001c04_Ptr);

        ST16(stepData + 0x12, LD16(stepData + 0x12) + step);
        count_down_to_zero(stepData + 0x24, step);
        count_down_to_zero(stepData + 0x28, step);
    }

    call_owPlayer_checkJumpLandingAccumulateFacing_809DFC0(player);
    call_owPlayer_resetSneakRunAndCheckBButton_809DE98();
}

/* owPlayer_update_809D348(r5 = player object) */
Next owPlayer_update_809D348(void) {
    SP -= 4;   /* the original keeps lr here, and a callee leaves a stack address in r8 */
    update_ow_player_owPlayer_update_809D348(R5);
    SP += 4;
    RETURN_TO_CALLER();
}

/* ── ow_player_perFrameSubstateDispatcher_809D470 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; OWPlayerObject *r5; u32 r8, r9, r10, r11, r12; } call_owMapObject_handlePlayerInteract_809D9E0_result_ow_player_perFrameSubstateDispatcher_809D470;
/* register form: generated wrapper: owMapObject_handlePlayerInteract_809D9E0 has no typed C interface yet */
static inline call_owMapObject_handlePlayerInteract_809D9E0_result_ow_player_perFrameSubstateDispatcher_809D470 call_owMapObject_handlePlayerInteract_809D9E0_ow_player_perFrameSubstateDispatcher_809D470(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_handlePlayerInteract_809D9E0);
    return (call_owMapObject_handlePlayerInteract_809D9E0_result_ow_player_perFrameSubstateDispatcher_809D470){ R2, G(OWPlayerObject, R5), R8, R9, R10, R11, R12 };
}

typedef struct { bool z, n; } call_event_TestPlayerAdvanceForward_809DB50_result_ow_player_perFrameSubstateDispatcher_809D470;
/* register form: generated wrapper: event_TestPlayerAdvanceForward_809DB50 has no typed C interface yet */
static inline call_event_TestPlayerAdvanceForward_809DB50_result_ow_player_perFrameSubstateDispatcher_809D470 call_event_TestPlayerAdvanceForward_809DB50_ow_player_perFrameSubstateDispatcher_809D470(void) {
    GUEST_CALL(event_TestPlayerAdvanceForward_809DB50);
    return (call_event_TestPlayerAdvanceForward_809DB50_result_ow_player_perFrameSubstateDispatcher_809D470){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: owPlayer_setJumptableIndex09AndOthers_809e004 has no typed C interface yet */
static inline void call_owPlayer_setJumptableIndex09AndOthers_809e004_ow_player_perFrameSubstateDispatcher_809D470(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(owPlayer_setJumptableIndex09AndOthers_809e004);
}

/* register form: generated wrapper: overworldObj_testStateBit10_809DAF8 has no typed C interface yet */
static inline u32 call_overworldObj_testStateBit10_809DAF8_ow_player_perFrameSubstateDispatcher_809D470(u32 r5) {
    R5 = r5;
    GUEST_CALL(overworldObj_testStateBit10_809DAF8);
    return R0;
}

typedef struct { u32 r0; OWPlayerObject *r5; u32 r10; } call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result_ow_player_perFrameSubstateDispatcher_809D470;
/* register form: generated wrapper: owPlayer_checkSliprunRewardAndPlaySfx_809DB02 has no typed C interface yet */
static inline call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result_ow_player_perFrameSubstateDispatcher_809D470 call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_ow_player_perFrameSubstateDispatcher_809D470(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(owPlayer_checkSliprunRewardAndPlaySfx_809DB02);
    return (call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result_ow_player_perFrameSubstateDispatcher_809D470){ R0, G(OWPlayerObject, R5), R10 };
}

typedef struct { u32 r0, r2; OWPlayerObject *r5; u32 r8, r9, r10, r11, r12; } call_ow_gatePendingTileInteraction_809DED4_result_ow_player_perFrameSubstateDispatcher_809D470;
/* register form: generated wrapper: ow_gatePendingTileInteraction_809DED4 has no typed C interface yet */
static inline call_ow_gatePendingTileInteraction_809DED4_result_ow_player_perFrameSubstateDispatcher_809D470 call_ow_gatePendingTileInteraction_809DED4_ow_player_perFrameSubstateDispatcher_809D470(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_gatePendingTileInteraction_809DED4);
    return (call_ow_gatePendingTileInteraction_809DED4_result_ow_player_perFrameSubstateDispatcher_809D470){ R0, R2, G(OWPlayerObject, R5), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; u8 *r7; } call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_ow_player_perFrameSubstateDispatcher_809D470;
/* register form: generated wrapper: owPlayer_isJumptableIndex09At0x10_0809DF28 has no typed C interface yet */
static inline call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_ow_player_perFrameSubstateDispatcher_809D470 call_owPlayer_isJumptableIndex09At0x10_0809DF28_ow_player_perFrameSubstateDispatcher_809D470(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(owPlayer_isJumptableIndex09At0x10_0809DF28);
    return (call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_ow_player_perFrameSubstateDispatcher_809D470){ R0, G(u8, R7) };
}

/* Player action states, passed to owPlayer_setJumptableIndex09AndOthers_809e004,
 * named after the check that triggers each one. */
enum {
    PLAYER_ACTION_STATE_BIT10        = 0x04,
    PLAYER_ACTION_SLIPRUN            = 0x08,
    PLAYER_ACTION_TILE_INTERACTION   = 0x0C,
    PLAYER_ACTION_10                 = 0x10,
    PLAYER_ACTION_ADVANCE_FORWARD    = 0x14,
};

/* Size of the original's saved {r4, lr} stack frame */
#define DISPATCHER_FRAME_SIZE 8

/* Per-frame update of the overworld player's current action: handle map object
 * interaction, set up the animation on the first frame, then switch to the
 * first other action whose condition holds. */
static void update_player_action(OWPlayerObject *player) {
    call_owMapObject_handlePlayerInteract_809D9E0_result_ow_player_perFrameSubstateDispatcher_809D470 interact =
        call_owMapObject_handlePlayerInteract_809D9E0_ow_player_perFrameSubstateDispatcher_809D470((u32)(uintptr_t)player);
    player = interact.r5;

    /* first frame: face the current direction */
    if (player->ActionSubState == 0) {
        player->AnimationSelect = player->FacingDirection;
        player->ActionSubState = 4;
    }

    if (!call_event_TestPlayerAdvanceForward_809DB50_ow_player_perFrameSubstateDispatcher_809D470().z) {
        call_owPlayer_setJumptableIndex09AndOthers_809e004_ow_player_perFrameSubstateDispatcher_809D470(PLAYER_ACTION_ADVANCE_FORWARD, (u32)(uintptr_t)player);
        return;
    }

    if (call_overworldObj_testStateBit10_809DAF8_ow_player_perFrameSubstateDispatcher_809D470((u32)(uintptr_t)player) != 0) {
        call_owPlayer_setJumptableIndex09AndOthers_809e004_ow_player_perFrameSubstateDispatcher_809D470(PLAYER_ACTION_STATE_BIT10, (u32)(uintptr_t)player);
        return;
    }

    call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result_ow_player_perFrameSubstateDispatcher_809D470 sliprun =
        call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_ow_player_perFrameSubstateDispatcher_809D470(interact.r2, (u32)(uintptr_t)player);
    player = sliprun.r5;
    if (sliprun.r0 != 0) {
        call_owPlayer_setJumptableIndex09AndOthers_809e004_ow_player_perFrameSubstateDispatcher_809D470(PLAYER_ACTION_SLIPRUN, (u32)(uintptr_t)player);
        return;
    }

    call_ow_gatePendingTileInteraction_809DED4_result_ow_player_perFrameSubstateDispatcher_809D470 tile =
        call_ow_gatePendingTileInteraction_809DED4_ow_player_perFrameSubstateDispatcher_809D470((u32)(uintptr_t)player);
    player = tile.r5;
    if (tile.r0 != 0) {
        call_owPlayer_setJumptableIndex09AndOthers_809e004_ow_player_perFrameSubstateDispatcher_809D470(PLAYER_ACTION_TILE_INTERACTION, (u32)(uintptr_t)player);
        return;
    }

    call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_ow_player_perFrameSubstateDispatcher_809D470 check =
        call_owPlayer_isJumptableIndex09At0x10_0809DF28_ow_player_perFrameSubstateDispatcher_809D470(player);
    if (check.r0 != 0) {
        check.r7[1] = 0; /* clear a byte in the record the check points to */
        call_owPlayer_setJumptableIndex09AndOthers_809e004_ow_player_perFrameSubstateDispatcher_809D470(PLAYER_ACTION_10, (u32)(uintptr_t)player);
    }
}

/* ow_player_perFrameSubstateDispatcher_809D470(r5 = overworld player object) */
/* register form: callees leave stack addresses in the output register r8, so SP
 * must be as deep during the calls as in the original (8-byte frame). */
Next ow_player_perFrameSubstateDispatcher_809D470(void) {
    SP -= DISPATCHER_FRAME_SIZE;
    update_player_action(G(OWPlayerObject, R5));
    SP += DISPATCHER_FRAME_SIZE;
    RETURN_TO_CALLER();
}

/* ── owPlayer_tickPerFrame_809D4DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; OWPlayerObject *r5; u32 r8, r9, r10, r11, r12; } call_owMapObject_handlePlayerInteract_809D9E0_result;
/* register form: generated wrapper: owMapObject_handlePlayerInteract_809D9E0 has no typed C interface yet */
static inline call_owMapObject_handlePlayerInteract_809D9E0_result call_owMapObject_handlePlayerInteract_809D9E0(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_handlePlayerInteract_809D9E0);
    return (call_owMapObject_handlePlayerInteract_809D9E0_result){ R0, R2, G(OWPlayerObject, R5), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; u8 *r7; } call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_owPlayer_tickPerFrame_809D4DC;
/* register form: generated wrapper: owPlayer_isJumptableIndex09At0x10_0809DF28 has no typed C interface yet */
static inline call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_owPlayer_tickPerFrame_809D4DC call_owPlayer_isJumptableIndex09At0x10_0809DF28_owPlayer_tickPerFrame_809D4DC(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(owPlayer_isJumptableIndex09At0x10_0809DF28);
    return (call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_owPlayer_tickPerFrame_809D4DC){ R0, G(u8, R7) };
}

/* register form: generated wrapper: owPlayer_setJumptableIndex09AndOthers_809e004 has no typed C interface yet */
static inline void call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_tickPerFrame_809D4DC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(owPlayer_setJumptableIndex09AndOthers_809e004);
}

typedef struct { u32 r0, r2; OWPlayerObject *r5; u32 r8, r9, r10, r11, r12; } call_ow_gatePendingTileInteraction_809DED4_result;
/* register form: generated wrapper: ow_gatePendingTileInteraction_809DED4 has no typed C interface yet */
static inline call_ow_gatePendingTileInteraction_809DED4_result call_ow_gatePendingTileInteraction_809DED4(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_gatePendingTileInteraction_809DED4);
    return (call_ow_gatePendingTileInteraction_809DED4_result){ R0, R2, G(OWPlayerObject, R5), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; OWPlayerObject *r5; u32 r10; } call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result;
/* register form: generated wrapper: owPlayer_checkSliprunRewardAndPlaySfx_809DB02 has no typed C interface yet */
static inline call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(owPlayer_checkSliprunRewardAndPlaySfx_809DB02);
    return (call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result){ R0, G(OWPlayerObject, R5), R10 };
}

typedef struct { bool z, n; } call_event_TestPlayerAdvanceForward_809DB50_result;
/* register form: generated wrapper: event_TestPlayerAdvanceForward_809DB50 has no typed C interface yet */
static inline call_event_TestPlayerAdvanceForward_809DB50_result call_event_TestPlayerAdvanceForward_809DB50(void) {
    GUEST_CALL(event_TestPlayerAdvanceForward_809DB50);
    return (call_event_TestPlayerAdvanceForward_809DB50_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: overworldObj_testStateBit10_809DAF8 has no typed C interface yet */
static inline u32 call_overworldObj_testStateBit10_809DAF8(u32 r5) {
    R5 = r5;
    GUEST_CALL(overworldObj_testStateBit10_809DAF8);
    return R0;
}

/* Values passed to owPlayer_setJumptableIndex09AndOthers_809e004 (the player's next action) */
enum {
    OW_PLAYER_ACTION_0 = 0x00,
    OW_PLAYER_ACTION_SLIPRUN = 0x08,
    OW_PLAYER_ACTION_TILE_INTERACTION = 0x0C,
    OW_PLAYER_ACTION_10 = 0x10,
    OW_PLAYER_ACTION_ADVANCE_FORWARD = 0x14
};

/* Run the handler for the current action sub-state. Returns r5 as the handler leaves it. */
static OWPlayerObject *run_substate_handler(u32 substate, u32 previousDirection, u32 player, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = substate;
    R1 = previousDirection;
    R5 = player;
    R7 = handler;
    GUEST_CALL_ADDR(handler);
    return G(OWPlayerObject, R5);
}

/* Per-frame update of the overworld player: handle map object interaction, then pick
 * the next action if something calls for a change. */
static void tick_ow_player(OWPlayerObject *player) {
    call_owMapObject_handlePlayerInteract_809D9E0_result interact =
        call_owMapObject_handlePlayerInteract_809D9E0((u32)(uintptr_t)player);
    player = interact.r5;

    if (interact.r0 != 0) {
        u32 facing = player->FacingDirection;
        u32 previousDirection = player->Unk_11;

        /* turning restarts the sub-state */
        if (facing != previousDirection)
            player->ActionSubState = 0;

        /* sub-state is a byte offset into the handler table */
        u32 substate = player->ActionSubState;
        u32 handler = off_809D554[substate / sizeof(*off_809D554)];
        player = run_substate_handler(substate, previousDirection, (u32)(uintptr_t)player, handler);
    }

    call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_owPlayer_tickPerFrame_809D4DC pending =
        call_owPlayer_isJumptableIndex09At0x10_0809DF28_owPlayer_tickPerFrame_809D4DC(player);
    if (pending.r0 != 0) {
        pending.r7[1] = 0;
        call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_tickPerFrame_809D4DC(OW_PLAYER_ACTION_10, (u32)(uintptr_t)player);
        return;
    }

    call_ow_gatePendingTileInteraction_809DED4_result tile =
        call_ow_gatePendingTileInteraction_809DED4((u32)(uintptr_t)player);
    player = tile.r5;
    if (tile.r0 != 0) {
        call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_tickPerFrame_809D4DC(OW_PLAYER_ACTION_TILE_INTERACTION, (u32)(uintptr_t)player);
        return;
    }

    call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result sliprun =
        call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02(tile.r2, (u32)(uintptr_t)player);
    player = sliprun.r5;
    if (sliprun.r0 != 0) {
        call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_tickPerFrame_809D4DC(OW_PLAYER_ACTION_SLIPRUN, (u32)(uintptr_t)player);
    } else if (!call_event_TestPlayerAdvanceForward_809DB50().z) {
        call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_tickPerFrame_809D4DC(OW_PLAYER_ACTION_ADVANCE_FORWARD, (u32)(uintptr_t)player);
        return;
    } else if (call_overworldObj_testStateBit10_809DAF8((u32)(uintptr_t)player) == 0) {
        call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_tickPerFrame_809D4DC(OW_PLAYER_ACTION_0, (u32)(uintptr_t)player);
        return;
    }

    /* the original rewrites this byte with its own value */
    player->Unk_13 = player->Unk_13;
}

/* owPlayer_tickPerFrame_809D4DC(r5 = overworld player object) */
/* register form: a callee leaves a stack address in r8 (an output), so the callees must run
 * with SP at the same depth as in the original, one word down for its `push {lr}`. */
Next owPlayer_tickPerFrame_809D4DC(void) {
    SP -= 4;
    tick_ow_player(G(OWPlayerObject, R5));
    SP += 4;
    RETURN_TO_CALLER();
}

/* ── ow_setPlayerAnimByDirection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_ow_setPlayerAnimByDirection(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Set the player's overworld animation for its facing direction.
 * The animation table depends on whether the Internet map flag applies (map group
 * at or above INTERNET_MAP_GROUP_START) and on event 1716. A non-zero script
 * timer replaces the table with the OW routine pointer. Each facing has a
 * 12-byte entry: animation data pointer, a second word, and an animation byte. */
static void set_player_anim_by_direction(OWPlayerObject *playerObj, Toolkit *toolkit) {
    GameState *gameState = toolkit->GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    u32 naviOffset = 0;
    u32 animTable;
    Rec_set_player_anim_by_direction_entry *base;
    u32 facing;
    Rec_set_player_anim_by_direction_entry *entry;

    if (mapGroup >= INTERNET_MAP_GROUP_START)
        naviOffset = eStruct2000aa0.OWPlayerNaviInternetFlag;

    facing = playerObj->FacingDirection;

    /* EVENT_1716 is passed as r0 = 0x17, r1 = 0x16. Z clear means the flag is set. */
    animTable = A_off_809D5B0;
    if (!call_TestEventFlagFromImmediate_ow_setPlayerAnimByDirection(0x17, 0x16))
        animTable = A_off_809D5BC;

    base = G(Rec_set_player_anim_by_direction_entry, LD32(animTable + naviOffset));

    /* A running script timer overrides the table with the OW routine pointer. */
    if (eStruct200ace0.ScriptTimer != 0)
        base = G(Rec_set_player_anim_by_direction_entry, eStruct200ace0.OWRoutinePointer);

    entry = G(Rec_set_player_anim_by_direction_entry, (u32)(uintptr_t)base + facing * 12);
    playerObj->Unk_38 = entry->unk_04;
    playerObj->Unk_3c = entry->unk_08;
    playerObj->AnimationSelect = entry->unk_00;
    playerObj->ActionSubState = 4;
}

/* ow_setPlayerAnimByDirection: r5 = player object, r10 = toolkit. r5 is preserved.
 * r3 and r4 are preserved by the original (push/pop around the bl), so the adapter
 * restores the values they had on entry. */
Next ow_setPlayerAnimByDirection(void) {
    /* register form: the TestEventFlagFromImmediate call may clobber r3 and r4, which the original saves and restores around its bl */
    u32 savedR3 = R3, savedR4 = R4;
    set_player_anim_by_direction(G(OWPlayerObject, R5), G(Toolkit, R10));
    R3 = savedR3;
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── owPlayer_applyCountdownUpdate_809D5C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 owPlayer_TickCountdownOrWait(OWPlayerObject *player);
/* generated wrapper: owPlayer_TickCountdownOrWait_809DDCC calls its typed function owPlayer_TickCountdownOrWait directly (C values, no guest registers) */
static inline u32 call_owPlayer_TickCountdownOrWait_809DDCC_owPlayer_applyCountdownUpdate_809D5C4(u32 player) {
    return owPlayer_TickCountdownOrWait(G(OWPlayerObject, player));
}

typedef struct { u32 r1, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result call_checkZCoordModifiers_8031612(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result){ R1, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owPlayer_applyCountdownUpdate_809D5C4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Applies one frame of the countdown-driven position update.
 * While the countdown is running, the player moves by its per-frame deltas,
 * scaled by 2 when a Z-coordinate modifier applies. Once it finishes, the
 * player snaps to the pending target position. */
static void apply_countdown_update(OWPlayerObject *obj) {
    if (call_owPlayer_TickCountdownOrWait_809DDCC_owPlayer_applyCountdownUpdate_809D5C4((uintptr_t)obj) == 0) {
        /* Countdown finished: snap to the pending target position. */
        u32 next_x = obj->NextX;
        u32 next_y = obj->NextY;
        u32 next_z = obj->NextZ;
        obj->X = next_x;
        obj->Y = next_y;
        obj->Z = next_z;
        return;
    }

    /* Default: state 1, no delta shift. */
    u32 shift = 0;
    u8 state = 1;

    if (call_checkZCoordModifiers_8031612((uintptr_t)obj + 0x1C).r1 == 1) {
        /* Modifier active: double the step unless EVENT_1716 is set,
         * which cancels the doubling. The flag is passed as two bytes. */
        shift = 1;
        state = 2;
        if (!call_TestEventFlagFromImmediate_owPlayer_applyCountdownUpdate_809D5C4(0x17, 0x16)) {
            shift = 0;
            state = 1;
        }
    }

    obj->Unk_13 = state;

    u32 x_delta = obj->Unk_38 << shift;
    obj->X = obj->X + x_delta;

    u32 y_delta = obj->Unk_3c << shift;
    obj->Y = obj->Y + y_delta;
}

/* owPlayer_applyCountdownUpdate_809D5C4: r5 = object pointer. */
Next owPlayer_applyCountdownUpdate_809D5C4(void) {
    apply_countdown_update(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── owPlayer_runSlipRunOrEngine_0809D61A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2; OWPlayerObject *r5; u32 r8, r9, r10, r11, r12; } call_owMapObject_handlePlayerInteract_809D9E0_result_owPlayer_runSlipRunOrEngine_0809D61A;
/* register form: generated wrapper: owMapObject_handlePlayerInteract_809D9E0 has no typed C interface yet */
static inline call_owMapObject_handlePlayerInteract_809D9E0_result_owPlayer_runSlipRunOrEngine_0809D61A call_owMapObject_handlePlayerInteract_809D9E0_owPlayer_runSlipRunOrEngine_0809D61A(u32 r5) {
    R5 = r5;
    GUEST_CALL(owMapObject_handlePlayerInteract_809D9E0);
    return (call_owMapObject_handlePlayerInteract_809D9E0_result_owPlayer_runSlipRunOrEngine_0809D61A){ R0, R2, G(OWPlayerObject, R5), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; u8 *r7; } call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_owPlayer_runSlipRunOrEngine_0809D61A;
/* register form: generated wrapper: owPlayer_isJumptableIndex09At0x10_0809DF28 has no typed C interface yet */
static inline call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_owPlayer_runSlipRunOrEngine_0809D61A call_owPlayer_isJumptableIndex09At0x10_0809DF28_owPlayer_runSlipRunOrEngine_0809D61A(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(owPlayer_isJumptableIndex09At0x10_0809DF28);
    return (call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_owPlayer_runSlipRunOrEngine_0809D61A){ R0, G(u8, R7) };
}

/* register form: generated wrapper: owPlayer_setJumptableIndex09AndOthers_809e004 has no typed C interface yet */
static inline void call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_runSlipRunOrEngine_0809D61A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(owPlayer_setJumptableIndex09AndOthers_809e004);
}

void end_sliprun_state(void);
/* generated wrapper: endSlipRunState_809DE30 calls its typed function end_sliprun_state directly (C values, no guest registers) */
static inline void call_endSlipRunState_809DE30(void) {
    end_sliprun_state();
}

typedef struct { u32 r0, r2; OWPlayerObject *r5; u32 r8, r9, r10, r11, r12; } call_ow_gatePendingTileInteraction_809DED4_result_owPlayer_runSlipRunOrEngine_0809D61A;
/* register form: generated wrapper: ow_gatePendingTileInteraction_809DED4 has no typed C interface yet */
static inline call_ow_gatePendingTileInteraction_809DED4_result_owPlayer_runSlipRunOrEngine_0809D61A call_ow_gatePendingTileInteraction_809DED4_owPlayer_runSlipRunOrEngine_0809D61A(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_gatePendingTileInteraction_809DED4);
    return (call_ow_gatePendingTileInteraction_809DED4_result_owPlayer_runSlipRunOrEngine_0809D61A){ R0, R2, G(OWPlayerObject, R5), R8, R9, R10, R11, R12 };
}

typedef struct { bool z, n; } call_event_TestPlayerAdvanceForward_809DB50_result_owPlayer_runSlipRunOrEngine_0809D61A;
/* register form: generated wrapper: event_TestPlayerAdvanceForward_809DB50 has no typed C interface yet */
static inline call_event_TestPlayerAdvanceForward_809DB50_result_owPlayer_runSlipRunOrEngine_0809D61A call_event_TestPlayerAdvanceForward_809DB50_owPlayer_runSlipRunOrEngine_0809D61A(void) {
    GUEST_CALL(event_TestPlayerAdvanceForward_809DB50);
    return (call_event_TestPlayerAdvanceForward_809DB50_result_owPlayer_runSlipRunOrEngine_0809D61A){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: overworldObj_testStateBit10_809DAF8 has no typed C interface yet */
static inline u32 call_overworldObj_testStateBit10_809DAF8_owPlayer_runSlipRunOrEngine_0809D61A(u32 r5) {
    R5 = r5;
    GUEST_CALL(overworldObj_testStateBit10_809DAF8);
    return R0;
}

typedef struct { u32 r0; OWPlayerObject *r5; u32 r10; } call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result_owPlayer_runSlipRunOrEngine_0809D61A;
/* register form: generated wrapper: owPlayer_checkSliprunRewardAndPlaySfx_809DB02 has no typed C interface yet */
static inline call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result_owPlayer_runSlipRunOrEngine_0809D61A call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_owPlayer_runSlipRunOrEngine_0809D61A(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(owPlayer_checkSliprunRewardAndPlaySfx_809DB02);
    return (call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result_owPlayer_runSlipRunOrEngine_0809D61A){ R0, G(OWPlayerObject, R5), R10 };
}

/* register form: generated wrapper: oowExitSlipRun_809DDF0 has no typed C interface yet */
static inline void call_oowExitSlipRun_809DDF0(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(oowExitSlipRun_809DDF0);
}

#define EVENT_1716_HI              0x17
#define EVENT_1716_LO              0x16
#define EVENT_IN_SLIPRUN_STATE_HI  0x17
#define EVENT_IN_SLIPRUN_STATE_LO  0x3D

/* Player action states passed to owPlayer_setJumptableIndex09AndOthers_809e004 */
#define OW_PLAYER_ACTION_IDLE          0x00
#define OW_PLAYER_ACTION_STATE_BIT10   0x04
#define OW_PLAYER_ACTION_TILE_EVENT    0x0C
#define OW_PLAYER_ACTION_INDEX09_0x10  0x10
#define OW_PLAYER_ACTION_ADVANCE_FWD   0x14

/* Run one slip-run sub-state handler through the table at off_809D6B0
 * (ldr r7,[r7,r0]; mov lr,pc; bx r7). r0 = sub-state offset, r5 = player, r7 = handler. */
static void run_sliprun_substate_handler(u32 handler, u32 substate, u32 player) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = substate;
    R5 = player;
    R7 = handler;
    GUEST_CALL_ADDR(handler);
}

/* One frame of the player's slip-run logic: run the current slip-run sub-state
 * (when slip-running, or when a map-object interaction asks for it), then pick
 * the next player action state. */
static void run_sliprun_or_engine(OWPlayerObject *player, u32 return_addr) {
    bool run_substate;

    /* register form: the original's push {lr} keeps SP 4 lower during all the
     * calls, and callees leave SP-derived values in r8..r12 (outputs) */
    SP -= 4;
    ST32(SP, return_addr);

    /* While EVENT_1716 and the slip-run state flag are both set, go straight
     * to the sub-state handler; otherwise let map objects react first. */
    bool event_1716_set = !call_TestEventFlagFromImmediate(EVENT_1716_HI, EVENT_1716_LO).z;
    bool in_sliprun = event_1716_set &&
        !call_TestEventFlagFromImmediate(EVENT_IN_SLIPRUN_STATE_HI, EVENT_IN_SLIPRUN_STATE_LO).z;

    if (in_sliprun) {
        run_substate = true;
    } else {
        call_owMapObject_handlePlayerInteract_809D9E0_result_owPlayer_runSlipRunOrEngine_0809D61A interact =
            call_owMapObject_handlePlayerInteract_809D9E0_owPlayer_runSlipRunOrEngine_0809D61A((u32)(uintptr_t)player);
        player = interact.r5;
        run_substate = interact.r0 != 0;
        if (run_substate) {
            /* Facing changed: restart the slip-run sub-state */
            if (LD8((u32)(uintptr_t)player + oOWPlayerObject_FacingDirection) != LD8((u32)(uintptr_t)player + oOWPlayerObject_Unk_11))
                ST8((u32)(uintptr_t)player + oOWPlayerObject_ActionSubState, 0);
        }
    }

    if (run_substate) {
        u32 substate = LD8((u32)(uintptr_t)player + oOWPlayerObject_ActionSubState);
        u32 handler = LD32(A_off_809D6B0 + substate);
        run_sliprun_substate_handler(handler, substate, (u32)(uintptr_t)player);
    }

    /* Choose the next action state */
    call_owPlayer_isJumptableIndex09At0x10_0809DF28_result_owPlayer_runSlipRunOrEngine_0809D61A idx09 =
        call_owPlayer_isJumptableIndex09At0x10_0809DF28_owPlayer_runSlipRunOrEngine_0809D61A(player);
    if (idx09.r0 != 0) {
        ST8((u32)(uintptr_t)idx09.r7 + 1, 0);
        call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_runSlipRunOrEngine_0809D61A(OW_PLAYER_ACTION_INDEX09_0x10, (u32)(uintptr_t)player);
        call_endSlipRunState_809DE30();
    } else {
        call_ow_gatePendingTileInteraction_809DED4_result_owPlayer_runSlipRunOrEngine_0809D61A tile =
            call_ow_gatePendingTileInteraction_809DED4_owPlayer_runSlipRunOrEngine_0809D61A((u32)(uintptr_t)player);
        player = tile.r5;
        if (tile.r0 != 0) {
            call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_runSlipRunOrEngine_0809D61A(OW_PLAYER_ACTION_TILE_EVENT, (u32)(uintptr_t)player);
        } else if (!call_event_TestPlayerAdvanceForward_809DB50_owPlayer_runSlipRunOrEngine_0809D61A().z) {
            call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_runSlipRunOrEngine_0809D61A(OW_PLAYER_ACTION_ADVANCE_FWD, (u32)(uintptr_t)player);
            call_endSlipRunState_809DE30();
        } else {
            bool exit_sliprun;
            if (call_overworldObj_testStateBit10_809DAF8_owPlayer_runSlipRunOrEngine_0809D61A((u32)(uintptr_t)player) != 0) {
                call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_runSlipRunOrEngine_0809D61A(OW_PLAYER_ACTION_STATE_BIT10, (u32)(uintptr_t)player);
                exit_sliprun = true;
            } else {
                /* r2 here is what ow_gatePendingTileInteraction left */
                call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_result_owPlayer_runSlipRunOrEngine_0809D61A reward =
                    call_owPlayer_checkSliprunRewardAndPlaySfx_809DB02_owPlayer_runSlipRunOrEngine_0809D61A(tile.r2, (u32)(uintptr_t)player);
                player = reward.r5;
                exit_sliprun = reward.r0 != 0;
                if (!exit_sliprun)
                    call_owPlayer_setJumptableIndex09AndOthers_809e004_owPlayer_runSlipRunOrEngine_0809D61A(OW_PLAYER_ACTION_IDLE, (u32)(uintptr_t)player);
            }
            if (exit_sliprun)
                call_oowExitSlipRun_809DDF0(player);
        }
    }

    SP += 4;
}

/* owPlayer_runSlipRunOrEngine_0809D61A(r5 = player object); r5,r8-r12 left by callees */
Next owPlayer_runSlipRunOrEngine_0809D61A(void) {
    run_sliprun_or_engine(G(OWPlayerObject, R5), LR);
    RETURN_TO_CALLER();
}

/* ── calledWhenUsingSlipRun_809D6BC ── */
/* Per-direction overworld animation tables.  Each table holds two array
 * pointers, selected by the byte at eStruct2000aa0+3 (0 outside internet
 * map groups); each array holds one 12-byte entry per facing direction. */

typedef struct {
    u32 r0_out;        /* always 4: also stored to oOWPlayerObject_ActionSubState */
    u32 r1_out;        /* eStruct2000aa0 group byte in internet maps, else 0 */
    u32 r3_out;        /* caller's r3, passed through untouched */
    u32 r6_out;        /* game state pointer */
    u32 anim_array;    /* base of the selected per-direction animation array */
    u32 entry_offset;  /* facing direction * 12 (entry stride) */
} FacingAnimResult;

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_test_event_flag(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return !((result.value & result.mask) == 0);
}

/* Apply the overworld player animation for the current facing direction
 * (r5 = OW player object, r10 = toolkit).  While EVENT_1716 is set the
 * SlipRun variant of the table is used instead of the default one, unless
 * EVENT_173F is also set. */
static FacingAnimResult load_facing_anim(u32 r3, OWPlayerObject *player, Toolkit *toolkit) {
    FacingAnimResult out;

    out.r3_out = r3;

    GameState *game_state = toolkit->GameStatePtr;
    out.r6_out = (uintptr_t)game_state;

    /* The extra group byte only applies to internet map groups. */
    u32 group_byte = 0;
    if (game_state->MapGroup >= INTERNET_MAP_GROUP_START)
        group_byte = eStruct2000aa0.OWPlayerNaviInternetFlag;
    out.r1_out = group_byte;

    u32 facing = player->FacingDirection;

    /* Pick the table: default unless EVENT_1716 says we are in the
     * SlipRun sequence and EVENT_173F does not override it. */
    u32 table_addr = A_off_809D71C;
    if (call_test_event_flag(EVENT_1716)) {
        if (call_test_event_flag(EVENT_IN_SLIPRUN_STATE) || !call_test_event_flag(EVENT_173F))
            table_addr = A_off_809D728;
    }

    Rec_load_facing_anim_entry *anim_array = G(Rec_load_facing_anim_entry, LD32(table_addr + group_byte));
    Rec_load_facing_anim_entry *entry = G(Rec_load_facing_anim_entry, (u32)(uintptr_t)anim_array + facing * 12);

    player->Unk_38 = entry->unk_04;
    player->Unk_3c = entry->unk_08;
    player->AnimationSelect = entry->unk_00;
    player->ActionSubState = 4;

    out.r0_out = 4;
    out.anim_array = (u32)(uintptr_t)anim_array;
    out.entry_offset = facing * 12;
    return out;
}

/* calledWhenUsingSlipRun_809D6BC(r3, r4, r5 = OW player object, r10 = toolkit)
 * Leaves r0 = 4, r1 = group byte, r3 = input r3, r6 = game state pointer,
 * r7 = address of the selected animation entry.  r4 and r5 pass through
 * untouched (the flag-test callee preserves them).  Flags end as N=0 Z=0
 * with C/V from the final address addition. */
Next calledWhenUsingSlipRun_809D6BC(void) {
    FacingAnimResult out = load_facing_anim(R3, G(OWPlayerObject, R5), G(Toolkit, R10));
    R0 = out.r0_out;
    R1 = out.r1_out;
    R3 = out.r3_out;
    R6 = out.r6_out;
    R7 = out.anim_array + out.entry_offset;
    SET_FLAGS_ADD(out.anim_array, out.entry_offset);
    RETURN_TO_CALLER();
}

/* ── owPlayer_ApplyKnockbackOrSnapToTarget_809D730 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 owPlayer_TickCountdownOrWait(OWPlayerObject *player);
/* generated wrapper: owPlayer_TickCountdownOrWait_809DDCC calls its typed function owPlayer_TickCountdownOrWait directly (C values, no guest registers) */
static inline u32 call_owPlayer_TickCountdownOrWait_809DDCC(OWPlayerObject *player) {
    return owPlayer_TickCountdownOrWait(player);
}

/* Per-tick state value while an overworld player is being knocked back. */
enum { OW_PLAYER_STATE_KNOCKBACK = 2 };

/* Knockback with a countdown: while the countdown runs, move the player by the
 * knockback offsets and set the state byte to knockback. When it ends, snap the
 * player to the next position. Returns the player's address, which the countdown
 * leaves in place. */
static u32 apply_knockback_or_snap(OWPlayerObject *player, OWPlayerObject *player_addr) {
    if (call_owPlayer_TickCountdownOrWait_809DDCC(player_addr) != 0) {
        u32 new_x = player->X + player->Unk_38;
        u32 new_y = player->Y + player->Unk_3c;
        player->X = new_x;
        player->Y = new_y;
        player->Unk_13 = OW_PLAYER_STATE_KNOCKBACK;
    } else {
        player->X = player->NextX;
        player->Y = player->NextY;
        player->Z = player->NextZ;
    }
    return (uintptr_t)player_addr;
}

/* owPlayer_ApplyKnockbackOrSnapToTarget_809D730(r5 = player object) -> r5 */
Next owPlayer_ApplyKnockbackOrSnapToTarget_809D730(void) {
    R5 = apply_knockback_or_snap(G(OWPlayerObject, R5), G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_player_processAction_809D75E ── */
/* Offsets within the animation/event struct at eStruct200ace0 (0x200ACE0). */
#define oAnimState_TransitionFlag      0x01
#define oAnimState_PendingAnimation    0x1C
#define PENDING_ANIM_NONE              0xFF

/* register form: computed dispatch to player action handler via jump table;
 * the handler modifies caller-visible registers r0-r6 and r8-r12 */
static void ow_player_dispatch_action(OWPlayerObject *player_obj) {
    u32 idx = LD8((u32)(uintptr_t)player_obj + oOWPlayerObject_ActionSubState);
    R5 = (u32)(uintptr_t)player_obj;
    switch (idx) {
        case 0: GUEST_CALL(owPlayer_triggerNpcChat); break;
        case 4: GUEST_CALL(ow_player_setCounterTalkStateAfterNpcInteract_809D7C8); break;
        case 8: GUEST_CALL(owPlayerObject_clearStateUnk10_809D7D8); break;
    }
}

/* register form: calls owPlayer_isJumptableIndex09At0x10_0809DF28 outside this file, which has no typed C interface yet */
static u32 call_scene_transition_check(void) {
    R0 = PENDING_ANIM_NONE;
    R7 = A_eStruct200ace0;
    GUEST_CALL(owPlayer_isJumptableIndex09At0x10_0809DF28);
    /* Original next instruction: tst r0,r0 (sets N,Z; C,V unchanged from callee) */
    SET_FLAGS_NZ(R0);
    return R0;
}

/* register form: calls owPlayer_setJumptableIndex09AndOthers_809e004 outside this file */
static u32 call_set_jumptable(u32 index, u32 game_state) {
    R0 = index;
    R7 = game_state;
    GUEST_CALL(owPlayer_setJumptableIndex09AndOthers_809e004);
    return R0;
}

/* Process one player overworld action: dispatch the type-specific handler,
 * consume any pending animation it requested, then attempt a scene transition. */
static u32 ow_player_process_action(OWPlayerObject *player_obj, Toolkit *toolkit) {
    /* Run the action handler (dispatch via jump table) */
    ow_player_dispatch_action(player_obj);

    /* Consume pending animation written by the handler, if any */
    u32 pending = LD8(A_eStruct200ace0 + oAnimState_PendingAnimation);
    if (pending != PENDING_ANIM_NONE) {
        player_obj->AnimationSelect = pending;
        ST8(A_eStruct200ace0 + oAnimState_PendingAnimation, PENDING_ANIM_NONE);
    }

    /* Check whether a scene transition should begin */
    u32 transition = call_scene_transition_check();
    if (transition == 0)
        return 0;

    /* Begin scene transition: set flag, clear state, queue jumptable */
    ST8(A_eStruct200ace0 + oAnimState_TransitionFlag, 2);
    GameState *game_state = toolkit->GameStatePtr;
    game_state->OWPlayerBusyOrCutscene = 0;
    player_obj->Unk_07 = 0;

    return call_set_jumptable(0x10, (uintptr_t)game_state);
}

/* ow_player_processAction_809D75E(r5 = player object, r10 = toolkit) -> r0, nz, c, v */
Next ow_player_processAction_809D75E(void) {
    R0 = ow_player_process_action(G(OWPlayerObject, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_triggerNpcChat ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_IsCutsceneScriptNonNull_result;
/* register form: generated wrapper: IsCutsceneScriptNonNull has no typed C interface yet */
static inline call_IsCutsceneScriptNonNull_result call_IsCutsceneScriptNonNull_owPlayer_triggerNpcChat(void) {
    GUEST_CALL(IsCutsceneScriptNonNull);
    return (call_IsCutsceneScriptNonNull_result){ R0 };
}

/* register form: the original pushes lr and then branches (not bl) to loc_809D7E2,
 * which pops that stack slot itself. */
static void continue_at_loc_809D7E2(void) {
    SP -= 4;
    ST32(SP, LR);
    GUEST_CALL(loc_809D7E2);
}

/* Start an NPC chat from the overworld player. While a cutscene script is
 * running, continues at loc_809D7E2 instead (its body is not part of this
 * function's listing). Otherwise copies the player's facing into its animation
 * select and, unless the NPC is interaction-locked, flags the NPC's chat as
 * triggered and moves the player to action sub-state 4. */
static void trigger_npc_chat(OWPlayerObject *player) {
    if (call_IsCutsceneScriptNonNull_owPlayer_triggerNpcChat().r0 != 0) {
        continue_at_loc_809D7E2();
        return;
    }

    player->AnimationSelect = player->FacingDirection;

    OverworldNPCObject *npc = G(OverworldNPCObject, player->interactedNPCObject_58);
    if (npc->InteractionLocked != 0)
        return;

    npc->ChatTriggered = TRUE;
    player->ActionSubState = 4;
}

/* owPlayer_triggerNpcChat: r5 = player object; no outputs. */
Next owPlayer_triggerNpcChat(void) {
    trigger_npc_chat(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_player_setCounterTalkStateAfterNpcInteract_809D7C8 ── */
/* Values of the NPC movement flag and the player action sub-state, from the original code. */
#define NPC_MOVEMENT_FLAG_TALK_READY       4
#define PLAYER_SUBSTATE_COUNTER_TALK       8

/* If the NPC the player just interacted with is in the talk-ready movement state,
 * put the player into the counter-talk action sub-state. */
static void ow_player_set_counter_talk_after_npc_interact(OWPlayerObject *player_obj) {
    OverworldNPCObject *npc_obj = G(OverworldNPCObject, player_obj->interactedNPCObject_58);
    u8 npc_movement_flag = npc_obj->MovementFlag_0a;

    if (npc_movement_flag == NPC_MOVEMENT_FLAG_TALK_READY)
        player_obj->ActionSubState = PLAYER_SUBSTATE_COUNTER_TALK;
}

/* ow_player_setCounterTalkStateAfterNpcInteract_809D7C8(r5 = player object) */
Next ow_player_setCounterTalkStateAfterNpcInteract_809D7C8(void) {
    ow_player_set_counter_talk_after_npc_interact(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── owPlayerObject_clearStateUnk10_809D7D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Clear the overworld player's action state: the game state's busy/cutscene flag
 * and the player object's sub-state bytes. Shared by both entry points. */
static void owPlayer_clearActionState(OWPlayerObject *playerObj) {
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->OWPlayerBusyOrCutscene = 0;
    playerObj->Unk_07 = 0;
    playerObj->JumptableIndex_09 = 0;
    playerObj->ActionSubState = 0;
}

/* Head of the routine: skip the clear while flag 0x80 is set (Z clear), else clear. */
static void owPlayer_clearStateUnlessFlagged(OWPlayerObject *playerObj) {
    if (!call_chatbox_mask_eFlags2009F38(0x80).z)
        return;
    owPlayer_clearActionState(playerObj);
}

/* owPlayerObject_clearStateUnk10_809D7D8: r5 = player object */
Next owPlayerObject_clearStateUnk10_809D7D8(void) {
    owPlayer_clearStateUnlessFlagged(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* loc_809D7E2: entered from a caller that has already pushed {lr}; skip the flag test */
Next loc_809D7E2(void) {
    owPlayer_clearActionState(G(OWPlayerObject, R5));
    RETURN_POP_FRAME(0);
}

/* ── ow_despawnPlayerObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_FreeOWPlayerObject_result;
/* register form: generated wrapper: FreeOWPlayerObject has no typed C interface yet */
static inline call_FreeOWPlayerObject_result call_FreeOWPlayerObject(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(FreeOWPlayerObject);
    return (call_FreeOWPlayerObject_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Despawn the overworld player object. Frees it through FreeOWPlayerObject;
 * that call's results (r0-r3, r5, flags) are left in the registers as the original does. */
static void despawn_player_object(OWPlayerObject *player_object) {
    call_FreeOWPlayerObject(player_object);
}

/* ow_despawnPlayerObject(r5 = player object) -> tail-calls FreeOWPlayerObject, returns to the caller.
 * The original pushes lr and pops it into pc, so the caller's return address is restored. */
Next ow_despawnPlayerObject(void) {
    u32 return_address = LR;
    despawn_player_object(G(OWPlayerObject, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── ow_player_updateCollisionAndPos_809D800 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; u8 *r7; } call_owMapObject_checkPlayerFacingFreeze_809DF36_result;
/* register form: generated wrapper: owMapObject_checkPlayerFacingFreeze_809DF36 has no typed C interface yet */
static inline call_owMapObject_checkPlayerFacingFreeze_809DF36_result call_owMapObject_checkPlayerFacingFreeze_809DF36(void) {
    GUEST_CALL(owMapObject_checkPlayerFacingFreeze_809DF36);
    return (call_owMapObject_checkPlayerFacingFreeze_809DF36_result){ R0, G(u8, R7) };
}

typedef struct { OWPlayerObject *r5; } call_clampPlayerPosition_809E3D6_result;
/* register form: generated wrapper: clampPlayerPosition_809E3D6 has no typed C interface yet */
static inline call_clampPlayerPosition_809E3D6_result call_clampPlayerPosition_809E3D6(void) {
    GUEST_CALL(clampPlayerPosition_809E3D6);
    return (call_clampPlayerPosition_809E3D6_result){ G(OWPlayerObject, R5) };
}

typedef struct { OWPlayerObject *r5; u32 r8, r9, r10, r11, r12; } call_checkCollision_8030b6a_result;
/* register form: generated wrapper: checkCollision_8030b6a has no typed C interface yet */
static inline call_checkCollision_8030b6a_result call_checkCollision_8030b6a(Rec_ow_line_draw_obj *r0) {
    R0 = (u32)(uintptr_t)r0;
    GUEST_CALL(checkCollision_8030b6a);
    return (call_checkCollision_8030b6a_result){ G(OWPlayerObject, R5), R8, R9, R10, R11, R12 };
}

typedef struct { bool z, n; } call_owMapObject_isHoveringElevator_0809E3A2_result;
/* register form: generated wrapper: owMapObject_isHoveringElevator_0809E3A2 has no typed C interface yet */
static inline call_owMapObject_isHoveringElevator_0809E3A2_result call_owMapObject_isHoveringElevator_0809E3A2(void) {
    GUEST_CALL(owMapObject_isHoveringElevator_0809E3A2);
    return (call_owMapObject_isHoveringElevator_0809E3A2_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r4; OWPlayerObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_checkZCoordModifiers_8031612_result_ow_player_updateCollisionAndPos_809D800;
/* register form: generated wrapper: checkZCoordModifiers_8031612 has no typed C interface yet */
static inline call_checkZCoordModifiers_8031612_result_ow_player_updateCollisionAndPos_809D800 call_checkZCoordModifiers_8031612_ow_player_updateCollisionAndPos_809D800(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkZCoordModifiers_8031612);
    return (call_checkZCoordModifiers_8031612_result_ow_player_updateCollisionAndPos_809D800){ R0, R4, G(OWPlayerObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4; OWPlayerObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_applyLayerEffectToOWObject_8035694_result;
/* register form: generated wrapper: applyLayerEffectToOWObject_8035694 has no typed C interface yet */
static inline call_applyLayerEffectToOWObject_8035694_result call_applyLayerEffectToOWObject_8035694(u32 r0) {
    R0 = r0;
    GUEST_CALL(applyLayerEffectToOWObject_8035694);
    return (call_applyLayerEffectToOWObject_8035694_result){ R0, R4, G(OWPlayerObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3; } call_sprite_setPriority_8002E14_result;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result call_sprite_setPriority_8002E14(u32 r0, OWPlayerObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result){ R1, R2, R3 };
}

/* Offset of the coordinate block handed to the map collision, height and layer routines. */
#define OW_PLAYER_COORDS 0x1C

/* Run the per-state handler at a code address from the player's jump table. */
static void run_player_substate(u32 handler, u32 table_offset, u32 prev_y, u32 prev_z) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = table_offset;
    R1 = prev_y;
    R2 = prev_z;
    GUEST_CALL_ADDR(handler);
}

/* register form: no generated wrapper for TestEventFlagFromImmediate is available in the build.
 * Takes the event flag as its high and low bytes; returns true when the flag is clear. */
static bool is_event_flag_clear(u32 flag_high, u32 flag_low) {
    R0 = flag_high;
    R1 = flag_low;
    GUEST_CALL(TestEventFlagFromImmediate);
    return ZERO_FLAG();
}

/* Per-frame overworld player update: restore the working position, pick the animation,
 * resolve wall collision, then update height, map layer and sprite priority. */
/* register form: the callees must run at the original's stack depth (one pushed word),
 * because a stack address they work with is left behind in an output register (r8). */
static void update_player_collision_and_pos(u32 player) {
    S200ace0 *shared = &eStruct200ace0;

    SP -= 4;

    /* Stash the object's current position, then load the one kept in the shared struct. */
    u32 old_x = G(OWPlayerObject, player)->X;
    u32 old_y = G(OWPlayerObject, player)->Y;
    u32 old_z = G(OWPlayerObject, player)->Z;
    G(OWPlayerObject, player)->NextX = old_x;
    G(OWPlayerObject, player)->NextY = old_y;
    G(OWPlayerObject, player)->NextZ = old_z;
    G(OWPlayerObject, player)->X = shared->PlayerX;
    G(OWPlayerObject, player)->Y = shared->PlayerY;
    G(OWPlayerObject, player)->Z = shared->PlayerZ;

    /* Either apply the fixed animation, or let the current substate handler run. */
    if (shared->fixOWPlayerAnim_15 == 0) {
        G(OWPlayerObject, player)->AnimationSelect = shared->owPlayerFixedAnimationSelect_02;
    } else {
        u32 table_offset = G(OWPlayerObject, player)->Unk_0b;
        run_player_substate(off_809D8B0[table_offset / sizeof(*off_809D8B0)], table_offset, old_y, old_z);
    }

    /* Unless facing is frozen, refresh the word at Unk_08 from a table indexed by
     * byte 1 of the shared struct. */
    call_owMapObject_checkPlayerFacingFreeze_809DF36_result freeze =
        call_owMapObject_checkPlayerFacingFreeze_809DF36();
    if (freeze.r0 == 0) {
        u32 index = LD8((u32)(uintptr_t)freeze.r7 + 1);
        ST32(player + oOWPlayerObject_Unk_08, byte_809D89C[index]);
    }

    if (G(OWPlayerObject, player)->wallCollision_0c != 0) {
        player = (u32)(uintptr_t)call_clampPlayerPosition_809E3D6().r5;
        player = (u32)(uintptr_t)call_checkCollision_8030b6a(G(Rec_ow_line_draw_obj, player + OW_PLAYER_COORDS)).r5;
    }

    /* Save the resolved position back to the shared struct. */
    shared = &eStruct200ace0;
    shared->PlayerX = G(OWPlayerObject, player)->X;
    shared->PlayerY = G(OWPlayerObject, player)->Y;
    shared->PlayerZ = G(OWPlayerObject, player)->Z;

    /* Follow the map's height, except on an elevator or while event flag 0xBE4 is set. */
    if (call_owMapObject_isHoveringElevator_0809E3A2().z
        && G(OWPlayerObject, player)->InteractionLocked != 0
        && is_event_flag_clear(0xB, 0xE4)) {
        call_checkZCoordModifiers_8031612_result_ow_player_updateCollisionAndPos_809D800 height =
            call_checkZCoordModifiers_8031612_ow_player_updateCollisionAndPos_809D800(player + OW_PLAYER_COORDS);
        player = (u32)(uintptr_t)height.r5;
        G(OWPlayerObject, player)->Z = height.r0 << 16;
    }

    /* Apply the map layer effect unless the layer is overridden; either way the
     * value left over becomes the sprite priority argument. */
    u32 priority = G(OWPlayerObject, player)->LayerIndexOverride;
    if (priority == 0) {
        call_applyLayerEffectToOWObject_8035694_result layer =
            call_applyLayerEffectToOWObject_8035694(player + OW_PLAYER_COORDS);
        player = (u32)(uintptr_t)layer.r5;
        priority = layer.r0;
    }
    call_sprite_setPriority_8002E14(priority, G(OWPlayerObject, player));

    SP += 4;
}

/* ow_player_updateCollisionAndPos_809D800(r5 = overworld player object) */
Next ow_player_updateCollisionAndPos_809D800(void) {
    update_player_collision_and_pos(R5);
    RETURN_TO_CALLER();
}

/* ── sub_809D8CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_809D8CC(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* Per-object chatbox-mask state, at the object in r5. The state byte at +0xA starts
 * the mask sequence when idle (0). Once the chatbox mask flag 0x80 reports clear,
 * the object's state bytes are reset. The field names are provisional. */
#define OBJ_MASK_FLAG_9      0x9
#define OBJ_MASK_STATE       0xA
#define OBJ_MASK_FLAG_B      0xB
#define OBJ_MASK_TIMER_A     0x10
#define OBJ_MASK_TIMER_B     0x14
#define CHATBOX_MASK_FLAG    0x80

static void update_chatbox_mask_state(Rec_update_chatbox_mask_state_obj *obj) {
    if (obj->unk_0A == 0) {
        obj->unk_10 = 4;
        obj->unk_14 = 4;
        obj->unk_0A = 4;
    }

    /* Z clear means the mask flag is still set: nothing more to do yet. */
    if (!call_chatbox_mask_eFlags2009F38_sub_809D8CC(CHATBOX_MASK_FLAG))
        return;

    obj->unk_09 = 0;
    obj->unk_0A = 0;
    obj->unk_0B = 0;
}

/* sub_809D8CC(r5 = object) */
Next sub_809D8CC(void) {
    update_chatbox_mask_state(G(Rec_update_chatbox_mask_state_obj, R5));
    RETURN_TO_CALLER();
}

/* ── owPlayer_jumpTableDispatchWithAdvanceClear_809D8F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; u8 *r7; } call_owPlayer_isJumptableIndex09At0x10_0809DF28_result;
/* register form: generated wrapper: owPlayer_isJumptableIndex09At0x10_0809DF28 has no typed C interface yet */
static inline call_owPlayer_isJumptableIndex09At0x10_0809DF28_result call_owPlayer_isJumptableIndex09At0x10_0809DF28(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(owPlayer_isJumptableIndex09At0x10_0809DF28);
    return (call_owPlayer_isJumptableIndex09At0x10_0809DF28_result){ R0, G(u8, R7) };
}

typedef struct { u32 r3; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R3 };
}

/* register form: generated wrapper: owPlayer_setJumptableIndex09AndOthers_809e004 has no typed C interface yet */
static inline void call_owPlayer_setJumptableIndex09AndOthers_809e004(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(owPlayer_setJumptableIndex09AndOthers_809e004);
}

/* Calls the sub-state handler at handler_address. The original enters it with
 * r0 = the sub-state byte, r7 = the handler address and r5 = the object. The
 * handler may change r5, so the object it leaves there is returned. */
/* register form: the handler is a code address reached with mov lr, pc; bx rN. */
static OWPlayerObject *call_substate_handler(u32 handler_address, u32 sub_state, u32 object) {
    R0 = sub_state;
    R5 = object;
    R7 = handler_address;
    GUEST_CALL_ADDR(handler_address);
    return G(OWPlayerObject, R5);
}

/* Runs the handler for the object's action sub-state. If the advance step has
 * finished (the jump-table check returns nonzero), clears the sub-state, clears
 * the advance-forward event flag and moves the object to jump-table state 0x10.
 * Returns the object pointer as the handler left it. */
static u32 dispatch_advance_substate(OWPlayerObject *object) {
    /* The table is indexed by the raw byte value, not scaled by 4. */
    u32 sub_state = object->ActionSubState;
    u32 handler = off_809D91C[sub_state / sizeof(*off_809D91C)];
    object = call_substate_handler(handler, sub_state, (uintptr_t)object);

    call_owPlayer_isJumptableIndex09At0x10_0809DF28_result check =
        call_owPlayer_isJumptableIndex09At0x10_0809DF28(object);
    if (check.r0 == 0)
        return (uintptr_t)object;

    /* check.r7 is the state pointer returned by the check. */
    check.r7[1] = 0;
    /* The flag number is passed split: high byte in r0, low byte in r1. */
    call_ClearEventFlagFromImmediate(EVENT_1717_PLAYER_ADVANCE_FORWARD >> 8,
                                     EVENT_1717_PLAYER_ADVANCE_FORWARD & 0xFF);
    call_owPlayer_setJumptableIndex09AndOthers_809e004(0x10, (uintptr_t)object);
    return (uintptr_t)object;
}

/* owPlayer_jumpTableDispatchWithAdvanceClear_809D8F4(r5 = object) -> r5 */
Next owPlayer_jumpTableDispatchWithAdvanceClear_809D8F4(void) {
    R5 = dispatch_advance_substate(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_playerSetFacingAndState ── */
/* ow_playerSetFacingAndState: 0809D92C-0809D964 THUMB, bn6f ow_player.s:1080 */

#define OW_FACING_TABLE_ENTRY_SIZE 12   /* bytes per entry */

/* Clamps a low state index up into the upper half of the table (indices 0..3 become 4..7),
 * then loads that state's entry: a facing/animation byte at +0 and two words at +4 and +8. */
static void ow_player_set_facing_and_state(OWPlayerObject *player) {
    /* Offsets 0x64, 0x66 and 0x5C have no named field in bn6f, so each address is bound to a local. */
    u16 *direction_counter_addr = G(u16, (uintptr_t)player + 0x64);
    u16 state = *direction_counter_addr;
    if (state <= 3)
        state += 4;
    u16 *remapped_state_addr = G(u16, (uintptr_t)player + 0x66);
    *remapped_state_addr = state;

    /* The table pointer is stored at off_809D9DC. */
    u8 *table = G(u8, off_809D9DC);
    u8 *entry = &table[state * OW_FACING_TABLE_ENTRY_SIZE];

    /* Table entry: word at +4 and word at +8 are copied to the object's fields. */
    u32 *entry_word_at_4 = G(u32, (u32)(uintptr_t)entry + 4);
    player->Unk_38 = *entry_word_at_4;
    u32 *entry_word_at_8 = G(u32, (u32)(uintptr_t)entry + 8);
    player->Unk_3c = *entry_word_at_8;

    /* Table entry byte at +0 is the facing/animation value for the object. */
    u8 facing = *entry;
    player->AnimationSelect = facing;
    player->FacingDirection = facing;
    player->Unk_11 = facing;

    player->ActionSubState = 4;

    /* Flag set after the state change. */
    u8 *flag_addr = G(u8, (uintptr_t)player + 0x5C);
    *flag_addr = 1;
}

Next ow_playerSetFacingAndState(void) {
    ow_player_set_facing_and_state(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_playerForcedWalkStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; OWPlayerObject *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_ow_playerForcedWalkStep;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ow_playerForcedWalkStep call_PlaySoundEffect_ow_playerForcedWalkStep(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ow_playerForcedWalkStep){ R4, G(OWPlayerObject, R5), R6, R7, R10 };
}

/* ow_playerForcedWalkStep: advance the overworld player one frame of forced walking.
 * Counts down the walk timer at +0x5C; when it hits zero, resets it to 6 and plays
 * the step sound. If the 16-bit values at +0x64 and +0x66 match, sets the action
 * sub-state to 8. Then adds the per-frame velocity (+0x38, +0x3C) to the position.
 * Returns the player pointer. The sound call can leave a different r5 behind, so
 * the returned pointer is taken from that call, as the original does. */
static u32 forced_walk_step(u32 player, u32 caller_r2) {
    u8 timer = LD8(player + 0x5C) - 1;
    ST8(player + 0x5C, timer);

    if (timer == 0) {
        call_PlaySoundEffect_result_ow_playerForcedWalkStep sound;
        ST8(player + 0x5C, 6);
        sound = call_PlaySoundEffect_ow_playerForcedWalkStep(0x98, caller_r2);
        player = (u32)(uintptr_t)sound.r5;
    }

    if (LD16(player + 0x64) == LD16(player + 0x66))
        G(OWPlayerObject, player)->ActionSubState = 8;

    G(OWPlayerObject, player)->X = G(OWPlayerObject, player)->X + G(OWPlayerObject, player)->Unk_38;
    G(OWPlayerObject, player)->Y = G(OWPlayerObject, player)->Y + G(OWPlayerObject, player)->Unk_3c;

    return player;
}

/* ow_playerForcedWalkStep(r2 = caller value, r5 = player object) -> r5 */
Next ow_playerForcedWalkStep(void) {
    R5 = forced_walk_step(R5, R2);
    RETURN_TO_CALLER();
}

/* ── ow_playerAdvanceForwardStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkCoordinateTrigger_8031a7a_result_ow_playerAdvanceForwardStep;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result_ow_playerAdvanceForwardStep call_checkCoordinateTrigger_8031a7a_ow_playerAdvanceForwardStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result_ow_playerAdvanceForwardStep){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_playerAdvanceForwardStep(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Trigger range that keeps the player advancing forward. */
#define COORD_TRIGGER_MIN 0x4C
#define COORD_TRIGGER_MAX 0x4F
#define EVENT_PLAYER_ADVANCE_FORWARD 0x17

/* While the coordinate trigger is inside the range, move the player by its per-step
 * offsets. Otherwise clear the advance-forward event flag and reset the player's
 * jump table index, action sub-state and unk_0b. */
static void ow_player_advance_forward(OWPlayerObject *player) {
    s32 trigger = call_checkCoordinateTrigger_8031a7a_ow_playerAdvanceForwardStep((u32)(uintptr_t)player + 0x1C).r0;

    if (trigger >= COORD_TRIGGER_MIN && trigger <= COORD_TRIGGER_MAX) {
        u32 dx = player->Unk_38;
        player->X = player->X + dx;

        u32 dy = player->Unk_3c;
        player->Y = player->Y + dy;
    } else {
        call_ClearEventFlagFromImmediate_ow_playerAdvanceForwardStep(EVENT_PLAYER_ADVANCE_FORWARD,
                                         EVENT_PLAYER_ADVANCE_FORWARD);
        player->JumptableIndex_09 = 0;
        player->ActionSubState = 0;
        player->Unk_0b = 0;
    }
}

/* ow_playerAdvanceForwardStep: r5 = player object. No results to write back;
 * the wrappers already leave r8-r12 as the original does. */
Next ow_playerAdvanceForwardStep(void) {
    ow_player_advance_forward(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── owMapObject_handlePlayerInteract_809D9E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
typedef struct { u32 result; bool z; } call_IsScreenFadeActive_result;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result){ result, (u32)result == (u32)1 };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owMapObject_handlePlayerInteract_809D9E0(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r0, r4, r5, r6, r8, r9, r10, r11, r12; } call_checkCoordinateTrigger_8031a7a_result_owMapObject_handlePlayerInteract_809D9E0;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result_owMapObject_handlePlayerInteract_809D9E0 call_checkCoordinateTrigger_8031a7a_owMapObject_handlePlayerInteract_809D9E0(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result_owMapObject_handlePlayerInteract_809D9E0){ R0, R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 movement;
    u32 buttonMask;
} PlayerInteractionResult;

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_player_has_active_cutscene(void) {
    u32 result = cutscene_script_position();
    return !(result == 0);
}

/* Test the point directly in front of the player for an interaction. */
static void check_player_interaction(OWPlayerObject *player, Rec_check_player_interaction_coords *coords) {
    u32 facing = player->FacingDirection;
    Rec_check_player_interaction_offset *offset = G(Rec_check_player_interaction_offset, off_809DC0C[facing]);

    coords->unk_00 = player->X + offset->unk_00;
    coords->unk_04 = player->Y + offset->unk_04;
    coords->unk_08 = player->Z + offset->unk_08;

    u32 trigger = call_checkCoordinateTrigger_8031a7a_owMapObject_handlePlayerInteract_809D9E0((uintptr_t)coords).r0;
    player->Unk_0d = trigger;

    GameState *gameState = eToolkit.GameStatePtr;
    gameState->CoordInteractionTriggered = 1;
}

static PlayerInteractionResult read_player_interaction(OWPlayerObject *player, Rec_check_player_interaction_coords *coords,
                                                       u32 previousMask) {
    u16 held;

    if (LD8(A_eStruct200ace0 + oS200ace0_fixOWPlayerAnim_15)) {
        /* The animation override supplies its own movement input. */
        ST8((u32)(uintptr_t)player + oOWPlayerObject_Unk_11,
            LD8((u32)(uintptr_t)player + oOWPlayerObject_FacingDirection));
        (void)LD16(A_eStruct200ace0 + 0x18);
        held = LD16(A_eStruct200ace0 + 0x1A);
    } else {
        call_IsScreenFadeActive_result fade = call_IsScreenFadeActive();
        if (fade.z)
            return (PlayerInteractionResult){0, previousMask};

        /* Disabled movement leaves the screen fade result intact. */
        if (call_TestEventFlagFromImmediate_owMapObject_handlePlayerInteract_809D9E0(
                EVENT_PLAYER_CAN_MOVE >> 8,
                EVENT_PLAYER_CAN_MOVE & 0xFF))
            return (PlayerInteractionResult){fade.result, previousMask};

        if (!call_TestEventFlagFromImmediate_owMapObject_handlePlayerInteract_809D9E0(
                EVENT_1717_PLAYER_ADVANCE_FORWARD >> 8,
                EVENT_1717_PLAYER_ADVANCE_FORWARD & 0xFF))
            return (PlayerInteractionResult){0, previousMask};

        if (call_player_has_active_cutscene())
            return (PlayerInteractionResult){0, previousMask};

        ST8((u32)(uintptr_t)player + oOWPlayerObject_Unk_11,
            LD8((u32)(uintptr_t)player + oOWPlayerObject_FacingDirection));

        Joypad *joypad = G(Joypad, LD32(A_eToolkit + oToolkit_JoypadPtr));
        u16 pressed = LD16((u32)(uintptr_t)joypad + oJoypad_Pressed);

        /* Opening the menu takes priority over interaction and movement. */
        if (pressed & JOYPAD_START)
            return (PlayerInteractionResult){0, JOYPAD_START};

        if (pressed & JOYPAD_A) {
            /* register form: Preserve the guest stack depth below the
             * coordinate buffer while the trigger runs. */
            SP -= 12;
            ST32(SP, 0);
            ST32(SP + 4, pressed);
            ST32(SP + 8, (u32)(uintptr_t)joypad);
            check_player_interaction(player, coords);
            SP += 12;
        }

        held = LD16((u32)(uintptr_t)joypad);
    }

    /* Decode the D-pad and select walking or running with B. */
    u32 dpad = (held >> 4) & 0xF;
    if (!dpad)
        return (PlayerInteractionResult){0, 0};

    u32 direction = LD8(A_byte_809DAD8 + dpad);
    u32 mode = (held & 2) ? 0x20 : 0x10;
    return (PlayerInteractionResult){direction | mode, 2};
}

static PlayerInteractionResult handle_player_interaction(OWPlayerObject *player,
                                                         u32 previousMask) {
    /* register form: The trigger needs a guest-addressable coordinate
     * buffer below the saved link. Its address is also an output in R8
     * on paths that skip the trigger. */
    SP -= 16;
    R8 = SP;

    PlayerInteractionResult result =
        read_player_interaction(player, G(Rec_check_player_interaction_coords, SP), previousMask);

    ST16((u32)(uintptr_t)player + oOWPlayerObject_Unk_4c, result.movement);

    /* Movement encodes directions starting at one. */
    u32 direction = result.movement & 0xF;
    if (direction)
        ST8((u32)(uintptr_t)player + oOWPlayerObject_FacingDirection, direction - 1);

    SP += 16;
    return result;
}

Next owMapObject_handlePlayerInteract_809D9E0(void) {
    PlayerInteractionResult result = handle_player_interaction(G(OWPlayerObject, R5), R2);
    R0 = result.movement;
    R2 = result.buttonMask;
    RETURN_TO_CALLER();
}

/* ── overworldObj_testStateBit10_809DAF8 ── */
/* Bit 4 of the overworld object's state halfword. */
enum {
    OVERWORLD_OBJ_STATE_BIT10 = 0x10
};

/* overworldObj_testStateBit10: returns bit 4 (0x10) of the 16-bit state word of the object,
 * masked and not normalized to 0/1. Callers test the result for zero. */
static u32 overworldObj_testStateBit10(OWPlayerObject *obj) {
    u16 state = obj->Unk_4c;
    return state & OVERWORLD_OBJ_STATE_BIT10;
}

/* overworldObj_testStateBit10_809DAF8(r5 = object) -> r0 */
Next overworldObj_testStateBit10_809DAF8(void) {
    R0 = overworldObj_testStateBit10(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── owPlayer_checkSliprunRewardAndPlaySfx_809DB02 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owPlayer_checkSliprunRewardAndPlaySfx_809DB02(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SLIPRUN_STATUS_BIT = 0x20,
    SLIPRUN_FLAG_GROUP = 0x17,
    SLIPRUN_PREREQUISITE_FLAG = 0x16,
    SLIPRUN_REWARD_TAKEN_FLAG = 0x3D,
    SLIPRUN_UNLOCK_FLAG = 0x3E,
    SLIPRUN_REWARD_BLOCKED_FLAG = 0x3F,
    SLIPRUN_REWARD_SFX = 0x135
};

/* Unlock the Sliprun reward when eligible and return the player's masked status. */
static u32 check_sliprun_reward(OWPlayerObject *obj, u32 sound_param) {
    u32 status_bit = obj->Unk_4c & SLIPRUN_STATUS_BIT;

    if (status_bit == 0)
        return status_bit;

    /* The event test returns true when the flag is clear. */
    if (!call_TestEventFlagFromImmediate_owPlayer_checkSliprunRewardAndPlaySfx_809DB02(
            SLIPRUN_FLAG_GROUP, SLIPRUN_REWARD_TAKEN_FLAG))
        return status_bit;

    if (!call_TestEventFlagFromImmediate_owPlayer_checkSliprunRewardAndPlaySfx_809DB02(
            SLIPRUN_FLAG_GROUP, SLIPRUN_REWARD_BLOCKED_FLAG))
        return status_bit;

    if (call_TestEventFlagFromImmediate_owPlayer_checkSliprunRewardAndPlaySfx_809DB02(
            SLIPRUN_FLAG_GROUP, SLIPRUN_PREREQUISITE_FLAG))
        return status_bit;

    call_SetEventFlagFromImmediate(SLIPRUN_FLAG_GROUP, SLIPRUN_REWARD_TAKEN_FLAG);
    call_SetEventFlagFromImmediate(SLIPRUN_FLAG_GROUP, SLIPRUN_UNLOCK_FLAG);
    call_PlaySoundEffect(SLIPRUN_REWARD_SFX, sound_param);

    return status_bit;
}

/* owPlayer_checkSliprunRewardAndPlaySfx_809DB02: inputs r2 r5 r10 lr, outputs r0 r5 r10. */
Next owPlayer_checkSliprunRewardAndPlaySfx_809DB02(void) {
    R0 = check_sliprun_reward(G(OWPlayerObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── event_TestPlayerAdvanceForward_809DB50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct { bool z; bool n; } call_TestEventFlagFromImmediate_result_event_TestPlayerAdvanceForward_809DB50;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_event_TestPlayerAdvanceForward_809DB50 call_TestEventFlagFromImmediate_event_TestPlayerAdvanceForward_809DB50(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_event_TestPlayerAdvanceForward_809DB50){ (result.value & result.mask) == 0, (s32)(result.value & result.mask) < 0 };
}

/* EVENT_1717_PLAYER_ADVANCE_FORWARD, split into the two immediates that movflag loads */
#define PLAYER_ADVANCE_FORWARD_FLAG_HI 0x17
#define PLAYER_ADVANCE_FORWARD_FLAG_LO 0x17

/* Is the "player advance forward" event requested?
 * Returns a value whose N/Z flags are the answer: zero if the event flag is clear,
 * nonzero if it is set (negative when the flag test reported N). */
static u32 test_player_advance_forward(void) {
    call_TestEventFlagFromImmediate_result_event_TestPlayerAdvanceForward_809DB50 flag =
        call_TestEventFlagFromImmediate_event_TestPlayerAdvanceForward_809DB50(PLAYER_ADVANCE_FORWARD_FLAG_HI,
                                        PLAYER_ADVANCE_FORWARD_FLAG_LO);
    if (flag.z)
        return 0;
    return flag.n ? 0x80000000u : 1;
}

/* event_TestPlayerAdvanceForward_809DB50() -> nz */
Next event_TestPlayerAdvanceForward_809DB50(void) {
    u32 requested = test_player_advance_forward();
    SET_FLAGS_NZ(requested);
    RETURN_TO_CALLER();
}

/* ── owPlayerInputTick_809DB60 ── */
/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_set_u16(u16 bank, u16 flag) {
    R0 = bank;
    R1 = flag;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();          /* !Z if the flag is set */
}

/* register form: calls createOWPlayerInteractionArea_809DBC4 outside this file, which has no typed C interface yet */
static void call_809DBC4(u32 r0, u32 *r1) {
    R0 = r0;
    R1 = (u32)(uintptr_t)r1;
    GUEST_CALL(createOWPlayerInteractionArea_809DBC4);
}

/* Run the player's overworld input/animation tick:
 *  - prime Unk_34 from a small ROM blob;
 *  - if the slip-run event is set, or arrows are held, refresh Unk_50 from the table at off_809DCEC
 *    indexed by facing;
 *  - if game-state byte 0x11 is set, refresh Unk_48 from the table at off_809DC0C indexed by facing;
 *  - always clear Unk_34, Unk_48 and Unk_50 on the player object. */
static void ow_player_input_tick(OWPlayerObject *player_r5, Toolkit *toolkit_r10) {
    /* Prime Unk_34 with the base animation data. */
    call_809DBC4(A_byte_809DBF4, &player_r5->Unk_34);

    /* Skip arrows check when the slip-run event is active. */
    bool slip = event_flag_set_u16(0x17, 0x3D); /* EVENT_IN_SLIPRUN_STATE */
    Joypad *joypad_ptr = toolkit_r10->JoypadPtr;
    u32 held = joypad_ptr->Held;               /* oJoypad_Held */
    bool arrows_held = (held & JOYPAD_ARROWS) != 0;

    if (slip || arrows_held) {
        u32 facing = player_r5->FacingDirection;
        u32 ptr = off_809DCEC[facing];
        call_809DBC4(ptr, &player_r5->Unk_50);
    }

    GameState *gamestate_ptr = toolkit_r10->GameStatePtr;
    if (gamestate_ptr->CoordInteractionTriggered != 0) {
        u32 facing = player_r5->FacingDirection;
        u32 ptr = off_809DC0C[facing];
        call_809DBC4(ptr, &player_r5->Unk_48);
    }

    /* Always clear the three animation slots on the player object. */
    player_r5->Unk_34 = 0;
    player_r5->Unk_48 = 0;
    player_r5->Unk_50 = 0;
}

Next owPlayerInputTick_809DB60(void) {
    /* r5 must be preserved (per contract). */
    ow_player_input_tick(G(OWPlayerObject, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── createOWPlayerInteractionArea_809DBC4 ── */
/* register form: calls createOWObjectInteractionArea_80037ac outside this file,
 * which has no typed C interface yet */
static void call_create_ow_interaction_area(s32 world_x, s32 world_y, s32 world_z,
                                            u32 radius, u32 flags_10, u32 flags_14,
                                            u32 output_handle, u32 area_struct) {
    u32 saved_r5 = R5;  /* player-object pointer must survive; original pops it after the call */
    R0 = (u32)world_x;
    R1 = (u32)world_y;
    R2 = (u32)world_z;
    R3 = radius;
    R4 = flags_10;
    R5 = flags_14;
    R6 = output_handle;
    R7 = area_struct;
    GUEST_CALL(createOWObjectInteractionArea_80037ac);
    R5 = saved_r5;
}

/* Offset the player's world position by the interaction-area's local offsets,
 * clear the caller's output handle, then create the area. */
static void setup_ow_player_interaction_area(Rec_setup_ow_player_interaction_area_area_ptr *area_ptr, u32 *output_ptr_addr,
                                             OWPlayerObject *player_obj_ptr) {
    u32 *output_ptr = output_ptr_addr;
    *output_ptr = 0;

    s32 world_x = player_obj_ptr->X
                + area_ptr->XOffset;
    s32 world_y = player_obj_ptr->Y
                + area_ptr->YOffset;
    s32 world_z = player_obj_ptr->Z
                + area_ptr->ZOffset;

    u32 radius   = area_ptr->Radius_ZReachAmount;
    u32 flags_10 = area_ptr->Flags_10;
    u32 flags_14 = area_ptr->Flags_14;

    call_create_ow_interaction_area(world_x, world_y, world_z,
                                    radius, flags_10, flags_14,
                                    (u32)(uintptr_t)output_ptr_addr, (u32)(uintptr_t)area_ptr);
}

/* createOWPlayerInteractionArea_809DBC4(r0 = interaction-area struct, r1 = output handle ptr, r5 = player object) */
Next createOWPlayerInteractionArea_809DBC4(void) {
    setup_ow_player_interaction_area(G(Rec_setup_ow_player_interaction_area_area_ptr, R0), G(u32, R1), G(OWPlayerObject, R5));
    /* r1, r2, r4, r6, r7, c, v left in registers by the callee's GUEST_CALL; r5 preserved */
    RETURN_TO_CALLER();
}

/* ── owPlayer_TickCountdownOrWait_809DDCC ── */
/* Bits of oOWPlayerObject_Unk_50 that keep the player from acting. */
#define OW_PLAYER_WAIT_MASK 0x00C00000

/* Tick a player's countdown timer, or check whether the player may act.
 * While the 16-bit countdown is nonzero, decrement it and report "still waiting".
 * Otherwise report "free to act" unless the wait bits in the status word are set.
 * Returns 1 while the caller should keep waiting, 0 when the wait bits block it. */
u32 owPlayer_TickCountdownOrWait(OWPlayerObject *player) {
    u16 countdown = player->Unk_18;

    if (countdown != 0) {
        player->Unk_18 = countdown - 1;
        return 1;
    }

    u32 status_word = player->Unk_50;
    if ((status_word & OW_PLAYER_WAIT_MASK) != 0)
        return 0;
    return 1;
}

/* Adapter for the original entry point: the player object comes in the first
 * argument register and the result goes back in the first result register. */
Next owPlayer_TickCountdownOrWait_809DDCC(void) {
    R0 = owPlayer_TickCountdownOrWait(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── oowExitSlipRun_809DDF0 ── */
/* Event flags (page 0x17) used by this routine */
#define FLAG_PAGE_sub_809DDF0                  0x17
#define FLAG_EVENT_1716            0x16
#define FLAG_EVENT_IN_SLIPRUN      0x3D
#define FLAG_EVENT_173E            0x3E
#define FLAG_EVENT_173F            0x3F

/* Bit mask indicating the player's slip-run state is still active */
#define SLIPRUN_ACTIVE_MASK        0xC00000u

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_set_sub_809DDF0(u32 page, u32 index) {
    R0 = page;
    R1 = index;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();
}

/* register form: calls ClearEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void event_flag_clear(u32 page, u32 index) {
    R0 = page;
    R1 = index;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* register form: calls SetEventFlagFromImmediate outside this file, which has no typed C interface yet */
static void event_flag_set_now(u32 page, u32 index) {
    R0 = page;
    R1 = index;
    GUEST_CALL(SetEventFlagFromImmediate);
}

/* register form: calls ow_initSlipRunDirs outside this file (leaf handler, no typed C interface yet) */
static void run_sliprun_transition(void) {
    GUEST_CALL(ow_initSlipRunDirs);
}

/* register form: equivalent of "ldr r1,[r5,#o..]; ldr r2,=0xC00000; tst r2,r1" —
 * sets R1, R2, N, Z exactly as the TST does; C and V are preserved. */
static bool sliprun_bit_active(OWPlayerObject *player) {
    R1 = LD32((u32)(uintptr_t)player + oOWPlayerObject_Unk_50);
    R2 = SLIPRUN_ACTIVE_MASK;
    u32 masked = R1 & R2;
    SET_FLAGS_NZ(masked);
    return masked != 0;
}

/* If the player is in a slip-run state (and the relevant event flags are set),
 * exit it: clear the slip-run and 173E flags, set 173F, and run the transition handler. */
static void sliprun_state_exit(OWPlayerObject *player) {
    if (!event_flag_set_sub_809DDF0(FLAG_PAGE_sub_809DDF0, FLAG_EVENT_1716))
        return;
    if (!event_flag_set_sub_809DDF0(FLAG_PAGE_sub_809DDF0, FLAG_EVENT_IN_SLIPRUN))
        return;
    if (!sliprun_bit_active(player))
        return;

    event_flag_clear(FLAG_PAGE_sub_809DDF0, FLAG_EVENT_IN_SLIPRUN);
    event_flag_clear(FLAG_PAGE_sub_809DDF0, FLAG_EVENT_173E);
    event_flag_set_now(FLAG_PAGE_sub_809DDF0, FLAG_EVENT_173F);
    run_sliprun_transition();
}

/* oowExitSlipRun_809DDF0(r5 = player object) → r0-r3, r6, r7, nz, c, v, lr */
Next oowExitSlipRun_809DDF0(void) {
    sliprun_state_exit(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── endSlipRunState_809DE30 ── */
/* Event-flag page byte used by all four flags in this routine */
#define FLAG_PAGE_sub_809DE30           0x17u
#define EVENT_1716_BYTE     0x16u   /* gate: must be set to proceed */
#define EVENT_IN_SLIPRUN    0x3Du   /* player is currently slip-running */
#define EVENT_173F_BYTE     0x3Fu   /* set on slip-run exit */
#define EVENT_173E_BYTE     0x3Eu   /* cleared on slip-run exit */

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_flag_test(u16 page, u16 byte) {
    EventFlagByte result = story_flag_test_from_immediate(page, byte);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_flag_set(u16 page, u16 byte) {
    story_flag_set_from_immediate(page, byte);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_flag_clear(u16 page, u16 byte) {
    story_flag_clear_from_immediate(page, byte);
}

/* End slip-run state if the EVENT_1716 gate is active.
 * If the player is mid slip-run, mark the exit event, then clear both the
 * slip-run state and the transition flag.  Output registers/flags are left
 * by the callee on whichever path is taken. */
void end_sliprun_state(void) {
    if (!call_flag_test(FLAG_PAGE_sub_809DE30, EVENT_1716_BYTE))
        return;                   /* gate not set – early exit (locret) */

    if (call_flag_test(FLAG_PAGE_sub_809DE30, EVENT_IN_SLIPRUN))
        call_flag_set(FLAG_PAGE_sub_809DE30, EVENT_173F_BYTE);

    call_flag_clear(FLAG_PAGE_sub_809DE30, EVENT_IN_SLIPRUN);
    call_flag_clear(FLAG_PAGE_sub_809DE30, EVENT_173E_BYTE);
}

Next endSlipRunState_809DE30(void) {
    end_sliprun_state();
    RETURN_TO_CALLER();
}

/* ── ow_initSlipRunDirs ── */
/* Load the slip-run vectors for the player's facing direction into the player object.
 * Map groups from 0x80 upward take the table-list offset from a byte of eStruct2000aa0;
 * other groups use the first table. Each table entry is 12 bytes: facing*12 selects the entry,
 * and its second and third words are the two run vectors. */
static void init_slip_run_dirs(OWPlayerObject *player) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 table_offset = 0;
    if (game_state->MapGroup >= MAP_GROUP_REAL_WORLD_START) {
        u8 *table_selector = &eStruct2000aa0.OWPlayerNaviInternetFlag; /* byte 3: which slip-run table to use */
        table_offset = *table_selector;
    }

    u32 facing = player->FacingDirection;
    u32 table = LD32(A_off_809DE90 + table_offset);
    u32 entry = table + facing * 12;

    u32 *first_vector = G(u32, entry + 4);  /* second word of the entry */
    u32 *second_vector = G(u32, entry + 8); /* third word of the entry */
    player->Unk_38 = *first_vector;
    player->Unk_3c = *second_vector;
}

/* ow_initSlipRunDirs: inputs r5 (player object), r10 (toolkit); no outputs. */
Next ow_initSlipRunDirs(void) {
    init_slip_run_dirs(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── owPlayer_resetSneakRunAndCheckBButton_809DE98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owPlayer_resetSneakRunAndCheckBButton_809DE98(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_owPlayer_resetSneakRunAndCheckBButton_809DE98(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Story flags are passed to the event flag functions as two bytes: group and index. */
enum {
    SNEAK_RUN_FLAG_GROUP = 0x17,
    SNEAK_RUN_GUARD_FLAG_INDEX = 0x16,      /* EVENT_1716 */
    IN_SLIPRUN_STATE_FLAG_INDEX = 0x3D,     /* EVENT_IN_SLIPRUN_STATE */
    SLIPRUN_RELATED_FLAG_INDEX = 0x3E,      /* EVENT_173E */
    SLIPRUN_CANCEL_FLAG_INDEX = 0x3F        /* EVENT_173F */
};

/* Sneak-run reset. If the guard flag is not set, clear the three sneak-run flags.
 * If it is set, clear the SlipRun cancel flag unless the B button is held. */
static void reset_sneak_run_and_check_b_button(void) {
    /* TestEventFlagFromImmediate: Z clear when the flag is set */
    if (!call_TestEventFlagFromImmediate_owPlayer_resetSneakRunAndCheckBButton_809DE98(SNEAK_RUN_FLAG_GROUP, SNEAK_RUN_GUARD_FLAG_INDEX)) {
        u16 held = eToolkit.JoypadPtr->Held;

        if (held & JOYPAD_B)
            return;

        call_ClearEventFlagFromImmediate_owPlayer_resetSneakRunAndCheckBButton_809DE98(SNEAK_RUN_FLAG_GROUP, SLIPRUN_CANCEL_FLAG_INDEX);
        return;
    }

    call_ClearEventFlagFromImmediate_owPlayer_resetSneakRunAndCheckBButton_809DE98(SNEAK_RUN_FLAG_GROUP, IN_SLIPRUN_STATE_FLAG_INDEX);
    call_ClearEventFlagFromImmediate_owPlayer_resetSneakRunAndCheckBButton_809DE98(SNEAK_RUN_FLAG_GROUP, SLIPRUN_RELATED_FLAG_INDEX);
    call_ClearEventFlagFromImmediate_owPlayer_resetSneakRunAndCheckBButton_809DE98(SNEAK_RUN_FLAG_GROUP, SLIPRUN_CANCEL_FLAG_INDEX);
}

/* owPlayer_resetSneakRunAndCheckBButton_809DE98(r10 = toolkit) -> no results */
Next owPlayer_resetSneakRunAndCheckBButton_809DE98(void) {
    reset_sneak_run_and_check_b_button();
    RETURN_TO_CALLER();
}

/* ── ow_gatePendingTileInteraction_809DED4 ── */
/* register form: calls TestPETMenuDataFlag outside this file, which has no typed C interface yet */
static bool pet_menu_data_flag_set(u32 flag) {
    R0 = flag;
    GUEST_CALL(TestPETMenuDataFlag);
    return !ZERO_FLAG();   /* returns non-zero (Z clear) when the flag is active */
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_cutscene_script_is_null(void) {
    u32 result = cutscene_script_position();
    return (result == 0);
}

/* register form: calls ow_tryTileInteraction_809DF00 outside this file, which has no typed C interface yet */
static u32 ow_try_tile_interaction(u32 arg0, u32 player_obj) {
    R0 = arg0;
    R5 = player_obj;
    GUEST_CALL(ow_tryTileInteraction_809DF00);
    return R0;
}

/*
 * Gate a pending overworld tile-interaction request.
 *
 * If the PET-menu data flag is set or a cutscene is playing, the pending
 * action byte (oOWPlayerObject_Unk_07) is cleared and no dispatch occurs.
 * Otherwise the byte indexes a single-entry jump table (off_809DEF8) that
 * dispatches to ow_tryTileInteraction_809DF00.
 *
 * Returns the resulting r0: 0 on the suppressed path, or the callee's value.
 */
static u32 ow_gate_tile_interaction(OWPlayerObject *player_obj) {
    if (pet_menu_data_flag_set(1) || !call_cutscene_script_is_null()) {
        /* Interaction suppressed – clear the pending action byte */
        player_obj->Unk_07 = 0;
        return 0;
    }

    /* Dispatch via the jump table (only entry → ow_tryTileInteraction). */
    u32 table_offset = player_obj->Unk_07 << 2;
    return ow_try_tile_interaction(table_offset, (u32)(uintptr_t)player_obj);
}

/* ow_gatePendingTileInteraction_809DED4(r5 = player-object pointer) -> r0; flags left by callees */
Next ow_gatePendingTileInteraction_809DED4(void) {
    R0 = ow_gate_tile_interaction(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_tryTileInteraction_809DF00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_ow_findInteractableNPC_809E01C_result;
/* register form: generated wrapper: ow_findInteractableNPC_809E01C has no typed C interface yet */
static inline call_ow_findInteractableNPC_809E01C_result call_ow_findInteractableNPC_809E01C(u32 r5) {
    R5 = r5;
    GUEST_CALL(ow_findInteractableNPC_809E01C);
    return (call_ow_findInteractableNPC_809E01C_result){ R0, R2 };
}

/* Interact with the tile in front of the player. If an NPC is interactable there,
 * record the tile's interaction value (and mark the chip description dirty when
 * it is nonzero) and return 0. Otherwise set the player-busy flag and return 1. */
static u32 ow_tryTileInteraction(OWPlayerObject *playerObj, Toolkit *toolkit) {
    u32 npc = call_ow_findInteractableNPC_809E01C((uintptr_t)playerObj).r0;
    /* Read the game state after the call, as the original does. */
    GameState *gameState = toolkit->GameStatePtr;

    if (npc == 0) {
        gameState->OWPlayerBusyOrCutscene = 1;
        return 1;
    }

    u8 interactionValue = playerObj->Unk_0f;
    gameState->CoordInteractionValue = interactionValue;
    if (interactionValue != 0)
        gameState->ChipDescDirtyFlag = interactionValue;
    return 0;
}

/* ow_tryTileInteraction_809DF00: r5 = player object, r10 = toolkit -> r0 (r2 left by the callee) */
Next ow_tryTileInteraction_809DF00(void) {
    R0 = ow_tryTileInteraction(G(OWPlayerObject, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── owPlayer_isJumptableIndex09At0x10_0809DF28 ── */
FacingFreezeResult check_player_facing_freeze(void);
/* generated wrapper: owMapObject_checkPlayerFacingFreeze_809DF36 calls its typed function check_player_facing_freeze directly (C values, no guest registers) */
static inline u32 call_run_not_at_0x10_path(void) {
    return check_player_facing_freeze().r0;
}

/* Check the overworld player's jumptable index: returns 0 when it is 0x10,
 * otherwise the result of the code that follows. */
static u32 check_player_jumptable_index(u32 player) {
    if (LD8(player + oOWPlayerObject_JumptableIndex_09) == 0x10)
        return 0;
    return call_run_not_at_0x10_path();
}

/* owPlayer_isJumptableIndex09At0x10_0809DF28(r5 = OWPlayerObject*) -> r0, r7 = eStruct200ace0 */
Next owPlayer_isJumptableIndex09At0x10_0809DF28(void) {
    R7 = A_eStruct200ace0; /* set first: the original loads it before branching */
    R0 = check_player_jumptable_index(R5);
    RETURN_TO_CALLER();
}

/* ── owMapObject_checkPlayerFacingFreeze_809DF36 ── */
/* Shared body: read the facing-freeze byte of the struct at `entry` (loc_809DF3A entry point). */
FacingFreezeResult check_facing_freeze_at(u8 *entry) {
    FacingFreezeResult result;
    result.r7 = entry;
    result.r0 = *entry;
    return result;
}

/* Head: point at the player's eStruct200ace0, then run the shared body. */
FacingFreezeResult check_player_facing_freeze(void) {
    return check_facing_freeze_at(G(u8, A_eStruct200ace0));
}

/* Entry at 0x0809DF36: returns to the caller through lr. */
Next owMapObject_checkPlayerFacingFreeze_809DF36(void) {
    FacingFreezeResult result = check_player_facing_freeze();
    R0 = result.r0;
    R7 = (u32)(uintptr_t)result.r7;
    RETURN_TO_CALLER();
}

/* Entry at loc_809DF3A: r7 is already set by the caller; the 4 pushed bytes of lr are popped here. */
Next loc_809DF3A(void) {
    FacingFreezeResult result = check_facing_freeze_at(G(u8, R7));
    R0 = result.r0;
    R7 = (u32)(uintptr_t)result.r7;
    RETURN_POP_FRAME(0);
}

/* ── sub_809DF44 ── */
/* One 8-byte entry per direction in the table at off_809DF9C: a pair of
 * 32-bit step components (x, y). Returns that step multiplied by scale. */
typedef struct {
    u32 x;
    u32 y;
} StepVector;

static StepVector scaled_direction_step(u32 direction, u32 scale) {
    Rec_off_809DF9C *entry = G(Rec_off_809DF9C, A_off_809DF9C + (direction << 3));
    StepVector step;
    step.x = entry->unk_00 * scale;
    step.y = entry->unk_04 * scale;
    return step;
}

/* sub_809DF44(r0 = direction, r1 = scale) -> r0 = step x, r1 = step y */
Next sub_809DF44(void) {
    StepVector step = scaled_direction_step(R0, R1);
    R0 = step.x;
    R1 = step.y;
    RETURN_TO_CALLER();
}

/* ── owPlayer_isMoving_809DFA0 ── */
/* Outcome of the axis comparison: whether the player is still moving, plus the
 * last current/next pair that was compared (the one the condition flags reflect). */

/* Compare one axis: moving if the current and next values differ. */
static MovingCheck check_axis(u32 cur, u32 next) {
    MovingCheck check;
    check.moving = cur != next;
    check.lastCur = cur;
    check.lastNext = next;
    return check;
}

/* Reports whether the player object is still in motion. The player counts as
 * moving while any of its X/Y/Z coordinates differs from the "next" coordinate
 * it is heading toward. Checks stop at the first axis that differs, so later
 * axes are not read in that case. */
MovingCheck owPlayer_checkMoving(OWPlayerObject *player) {
    MovingCheck check = check_axis(player->X,
                                   player->NextX);
    if (check.moving)
        return check;

    check = check_axis(player->Y,
                       player->NextY);
    if (check.moving)
        return check;

    return check_axis(player->Z,
                      player->NextZ);
}

/* Thin adapter: returns 1 if the player is still moving, 0 if stationary.
 * The last compared pair is left in the output registers, and the condition
 * flags are set as the final CMP of that pair. */
Next owPlayer_isMoving_809DFA0(void) {
    MovingCheck check = owPlayer_checkMoving(G(OWPlayerObject, R5));
    R0 = check.moving;
    R1 = check.lastCur;
    R2 = check.lastNext;
    SET_FLAGS_CMP(check.lastCur, check.lastNext);
    RETURN_TO_CALLER();
}

/* ── owPlayer_checkJumpLandingAccumulateFacing_809DFC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MovingCheck owPlayer_checkMoving(OWPlayerObject *player);
/* generated wrapper: owPlayer_isMoving_809DFA0 calls its typed function owPlayer_checkMoving directly (C values, no guest registers) */
static inline u32 call_owPlayer_isMoving_809DFA0(u32 player) {
    return owPlayer_checkMoving(G(OWPlayerObject, player)).moving;
}

/* Offset of the byte that accumulates facing bits during a landing. */
#define OW_LANDING_FACING_BITS 0x56
/* All four facing bits set means the landing is complete. */
#define LANDING_FACING_COMPLETE 0x0F
/* Timer value written when a landing completes. */
#define LANDING_TIMER_VALUE 0x0A

/* Set this facing's bit (from byte_809DFFC) in the landing mask. On completion,
 * start the landing timer and clear the mask. */
static void accumulate_landing_facing(OWPlayerObject *player) {
    u8 facingBits = LD8((uintptr_t)player + OW_LANDING_FACING_BITS);
    u8 facing = player->FacingDirection;
    facingBits = facingBits | byte_809DFFC[facing];
    ST8((uintptr_t)player + OW_LANDING_FACING_BITS, facingBits);

    if (facingBits != LANDING_FACING_COMPLETE)
        return;

    player->Unk_18 = LANDING_TIMER_VALUE;
    ST8((uintptr_t)player + OW_LANDING_FACING_BITS, 0);
}

/* While jumping/landing (jumptable index 4 or 8) and the player is not moving,
 * accumulate facing bits. Otherwise clear the mask (halfword write, as the
 * original's strh does). The push/pop of LR is not reproduced here. */
static void owPlayer_checkJumpLandingAccumulateFacing(OWPlayerObject *player) {
    u8 jumptableIndex = player->JumptableIndex_09;
    bool isLandingState = (jumptableIndex == 4 || jumptableIndex == 8);

    if (isLandingState && call_owPlayer_isMoving_809DFA0((uintptr_t)player) == 0) {
        accumulate_landing_facing(player);
    } else {
        ST16((uintptr_t)player + OW_LANDING_FACING_BITS, 0);
    }
}

/* owPlayer_checkJumpLandingAccumulateFacing_809DFC0(r5 = player) */
Next owPlayer_checkJumpLandingAccumulateFacing_809DFC0(void) {
    owPlayer_checkJumpLandingAccumulateFacing(G(OWPlayerObject, R5));
    RETURN_TO_CALLER();
}

/* ── owPlayer_setJumptableIndex09AndOthers_809e004 ── */
/* Jumptable index value at which a new state is parked in the pending slot
 * instead of replacing the index. */
enum {
    OW_PLAYER_JUMPTABLE_INDEX_DEFERRING = 0x10
};

/* Clear the player's action sub-state. Then store `value` into the pending slot
 * if the jumptable index is at its deferring state, otherwise into the jumptable index. */
static void owPlayer_setJumptableIndex09AndOthers(OWPlayerObject *player, u8 value) {
    player->ActionSubState = 0;
    if (player->JumptableIndex_09 == OW_PLAYER_JUMPTABLE_INDEX_DEFERRING)
        player->Unk_0b = value;
    else
        player->JumptableIndex_09 = value;
}

/* owPlayer_setJumptableIndex09AndOthers_809e004(r0 = value, r5 = player object), no results */
Next owPlayer_setJumptableIndex09AndOthers_809e004(void) {
    owPlayer_setJumptableIndex09AndOthers(G(OWPlayerObject, R5), (u8)R0);
    RETURN_TO_CALLER();
}

/* ── ow_findInteractableNPC_809E01C ── */
/* Result of the NPC search: the status (0 = NPC claimed, 1 = none found,
 * otherwise the NPC's UnkFlags_60 word) and the end address of the NPC table. */
typedef struct {
    u32 status;
    u32 npcTableEnd;
} FindNpcResult;

/* Size in bytes of the overworld NPC object table. */
#define OW_NPC_TABLE_SIZE 0xD80

/* Scan the overworld NPC table for a busy NPC the player can talk to.
 * If one is found and not flagged as non-interactable, record it as the
 * player's interacted NPC and return 0. If it is flagged, return its flags.
 * If none is found, return 1. */
static FindNpcResult find_interactable_npc(OWPlayerObject *player) {
    FindNpcResult result;
    OverworldNPCObject *npcs = &eOverworldNPCObject0;
    u32 i;

    result.npcTableEnd = A_eOverworldNPCObjects + OW_NPC_TABLE_SIZE;
    result.status = 1;  /* default: no interactable NPC */

    for (i = 0; i * sizeof(OverworldNPCObject) < OW_NPC_TABLE_SIZE; i++) {
        OverworldNPCObject *npc = &npcs[i];

        /* Skip NPC slots that are not in use. */
        if ((npc->BusyFlag & 1) == 0)
            continue;

        u32 flags = npc->UnkFlags_60;
        if (flags & OW_NPC_UNK_FLAGS_60_DISABLE_INTERACTION) {
            result.status = flags;
            return result;
        }

        /* Remember this NPC as the one the player is interacting with. */
        player->interactedNPCObject_58 = A_eOverworldNPCObjects + i * sizeof(OverworldNPCObject);
        result.status = 0;
        return result;
    }
    return result;
}

/* ow_findInteractableNPC_809E01C: player object -> status, table end */
Next ow_findInteractableNPC_809E01C(void) {
    FindNpcResult res = find_interactable_npc(G(OWPlayerObject, R5));
    R0 = res.status;
    R2 = res.npcTableEnd;
    RETURN_TO_CALLER();
}

/* ── owPlayer_ClearStateBytes_D_E_F_809E04C ── */
/* Zero the three state bytes at +0xD, +0xE and +0xF of the overworld player object
 * (byte_2009F4D..byte_2009F4F). Only memory changes; r0, r1 and the flags are untouched. */
void clear_owplayer_state_bytes(void) {
    eOWPlayerObject.Unk_0d = 0;
    eOWPlayerObject.Unk_0e = 0;
    eOWPlayerObject.Unk_0f = 0;
}

/* owPlayer_ClearStateBytes_D_E_F_809E04C: 0809E04C-0809E064 THUMB, bn6f ow_player.s:2078 */
Next owPlayer_ClearStateBytes_D_E_F_809E04C(void) {
    clear_owplayer_state_bytes();
    RETURN_TO_CALLER();
}

/* ── spawnOWPlayerObjectForEnterMap_809e064 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 spawn_param; OWPlayerObject *player_address; } call_SpawnOWPlayerObject_result;
/* register form: generated wrapper: SpawnOWPlayerObject has no typed C interface yet */
static inline call_SpawnOWPlayerObject_result call_SpawnOWPlayerObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOWPlayerObject);
    return (call_SpawnOWPlayerObject_result){ R3, G(OWPlayerObject, R5) };
}

/* Spawn the overworld player and restore the saved map entry position and facing. */
static u32 spawn_ow_player_for_enter_map(u32 spawn_param1, u32 spawn_param2,
                                         u32 spawn_param3) {
    OWPlayerObject *player_address = call_SpawnOWPlayerObject(
        0, spawn_param1, spawn_param2, spawn_param3, 0).player_address;
    if (player_address == 0)
        return 0;

    OWPlayerObject *player = (OWPlayerObject *)(uintptr_t)player_address;
    GameState *state = eToolkit.GameStatePtr;
    state->OverworldPlayerObjectPtr = player;

    player->X = state->PlayerX;
    player->Y = state->PlayerY;
    player->Z = state->PlayerZ;
    player->FacingDirection = state->FacingDirectionAfterWarp;

    return (u32)(uintptr_t)player_address;
}

Next spawnOWPlayerObjectForEnterMap_809e064(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    R5 = spawn_ow_player_for_enter_map(R1, R2, R3);
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_809E08A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: FreeOWPlayerObject has no typed C interface yet */
static inline void call_FreeOWPlayerObject_sub_809E08A(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(FreeOWPlayerObject);
}

/* Free the overworld player object, found through the toolkit's game state.
 * The game state lives at A_eToolkit + oToolkit_GameStatePtr. */
static void free_overworld_player_object(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;
    call_FreeOWPlayerObject_sub_809E08A(player_object);
}

/* sub_809E08A(r10 = toolkit) -> no results.
 * The call passes the player object in r5, which the original restores from the stack
 * before returning, so r5 is saved on entry and written back here. */
Next sub_809E08A(void) {
    u32 saved_r5 = R5;
    free_overworld_player_object();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── SetPlayerCanMoveEventFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_SetPlayerCanMoveEventFlag(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* SetPlayerCanMoveEventFlag (0x0809E098): sets the EVENT_PLAYER_CAN_MOVE event flag
 * (flag id 0x17) by calling SetEventFlagFromImmediate with argument 0x14. No result. */
static const u32 PLAYER_CAN_MOVE_FLAG_ID = 0x17;
static const u32 PLAYER_CAN_MOVE_FLAG_ARG = 0x14;

void set_player_can_move_event_flag(void) {
    call_SetEventFlagFromImmediate_SetPlayerCanMoveEventFlag(PLAYER_CAN_MOVE_FLAG_ID, PLAYER_CAN_MOVE_FLAG_ARG);
}

/* SetPlayerCanMoveEventFlag: no inputs, no outputs. */
Next SetPlayerCanMoveEventFlag(void) {
    set_player_can_move_event_flag();
    RETURN_TO_CALLER();
}

/* ── ClearPlayerCanMoveEventFlag ── */
/* Flag identifiers of EVENT_PLAYER_CAN_MOVE, the event-work flag that gates player movement.
 * The flag is passed to ClearEventFlagFromImmediate as two bytes. */
enum {
    EVENT_PLAYER_CAN_MOVE_FLAG_ID = 0x17,
    EVENT_PLAYER_CAN_MOVE_ARG = 0x14,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, aux, temp; bool is_zero, is_negative, carry, overflow; } call_ClearEventFlagFromImmediate_result_ClearPlayerCanMoveEventFlag;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_ClearPlayerCanMoveEventFlag call_ClearEventFlagFromImmediate_ClearPlayerCanMoveEventFlag(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_ClearPlayerCanMoveEventFlag){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the EVENT_PLAYER_CAN_MOVE event flag, which disables player movement input.
 * The callee's extra results (aux, temp, carry, overflow) are left in registers by the wrapper call. */
void clear_player_can_move_event_flag(void) {
    call_ClearEventFlagFromImmediate_ClearPlayerCanMoveEventFlag(EVENT_PLAYER_CAN_MOVE_FLAG_ID,
                                                                 EVENT_PLAYER_CAN_MOVE_ARG);
}

/* ClearPlayerCanMoveEventFlag: 0809E0A4-0809E0B0 THUMB */
Next ClearPlayerCanMoveEventFlag(void) {
    clear_player_can_move_event_flag();
    RETURN_TO_CALLER();
}

/* ── owPlayer_lockPlayerForNonNPCDialogue_809E0B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_owPlayer_lockPlayerForNonNPCDialogue_809E0B0(u32 flag_lo, u32 flag_hi) {
    R0 = flag_lo;
    R1 = flag_hi;
    GUEST_CALL(SetEventFlagFromImmediate);
}

/* Event flag EVENT_1718, passed to SetEventFlagFromImmediate as its two bytes */
enum { EVENT_1718_BYTE_LO = 0x17, EVENT_1718_BYTE_HI = 0x18 };

/* Clears the event-work flag that gates player movement. The game function's
 * r1, r3, c and v are left as they are for the adapter's outputs. */
void clear_player_can_move_event_flag(void);
/* generated wrapper: ClearPlayerCanMoveEventFlag calls its typed function clear_player_can_move_event_flag directly (C values, no guest registers) */
static inline void call_clear_player_can_move_event_flag_owPlayer_lockPlayerForNonNPCDialogue_809E0B0(void) {
    clear_player_can_move_event_flag();
}

/* Lock player movement for non-NPC dialogue (break, jack-in, object talk).
 * Sets the lock byte, then sets event flag EVENT_1718, which must be
 * set before the map-location change, and clears the player-can-move flag. */
void lock_player_for_non_npc_dialogue(void) {
    /* lock byte at struct offset 0x00 (no name yet) */
    eStruct200ace0.pad_00[0] = 1;
    call_SetEventFlagFromImmediate_owPlayer_lockPlayerForNonNPCDialogue_809E0B0(EVENT_1718_BYTE_LO, EVENT_1718_BYTE_HI);
    call_clear_player_can_move_event_flag_owPlayer_lockPlayerForNonNPCDialogue_809E0B0();
}

/* owPlayer_lockPlayerForNonNPCDialogue_809E0B0(-> r1 r3 c v lr) */
Next owPlayer_lockPlayerForNonNPCDialogue_809E0B0(void) {
    lock_player_for_non_npc_dialogue();
    RETURN_TO_CALLER();
}

/* ── nullsub_26 ── */
/* nullsub_26 (0x0809E0C6): a no-op stub. The original is just `mov pc, lr`,
 * so it returns to its caller and changes nothing. */
static void do_nothing_nullsub_26(void) {
}

/* nullsub_26: no inputs, no outputs; only returns to the caller. */
Next nullsub_26(void) {
    do_nothing_nullsub_26();
    RETURN_TO_CALLER();
}

/* ── owPlayer_809E0C8 ── */
/* Story flag that gates facing sync: the facing direction is mirrored only while it is still clear. */
#define EVENT_FLAG_FACING_SYNC_GATE 0x1719
/* Low 3 bits of FacingDirection hold the direction. */
#define FACING_DIRECTION_MASK 7

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_set_owPlayer_809E0C8(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate((u8)(flag >> 8), (u8)(flag & 0xFF));
    return !((result.value & result.mask) == 0);
}

/* Synchronize overworld player position into the shared struct eStruct200ace0.
 * Also writes the player's facing direction (low 3 bits) into the animation-select
 * field, but only when event flag EVENT_FLAG_FACING_SYNC_GATE has NOT been set yet. */
static void owPlayer_sync_to_shared_struct(void) {
    /* Toolkit -> game state -> overworld player object */
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player_obj = game_state->OverworldPlayerObjectPtr;

    /* Copy position (X, Y, Z) */
    eStruct200ace0.PlayerX = player_obj->X;
    eStruct200ace0.PlayerY = player_obj->Y;
    eStruct200ace0.PlayerZ = player_obj->Z;

    /* Facing direction is only mirrored when the gate flag is still clear */
    if (!call_event_flag_set_owPlayer_809E0C8(EVENT_FLAG_FACING_SYNC_GATE)) {
        u8 facing = player_obj->FacingDirection & FACING_DIRECTION_MASK;
        eStruct200ace0.owPlayerFixedAnimationSelect_02 = facing;
    }
}

Next owPlayer_809E0C8(void) {
    owPlayer_sync_to_shared_struct();
    RETURN_TO_CALLER();
}

/* ── owPlayer_809E0FC ── */
/* Results of owPlayer_809E0FC that the adapter must place in registers. */
typedef struct {
    u32 r0;  /* final value of r0 (always 0) */
    u32 r1;  /* address of the overworld routine stored in the player state */
    u32 r3;  /* address of the overworld player state (eStruct200ace0) */
} OwPlayerResetRegs;

/* Reset the overworld player animation state: force the animation fix on,
 * clear the script timer and routine pointer, then point the routine pointer
 * at byte_809CF5C. The original writes OWRoutinePointer twice; both stores
 * are kept so the memory writes match. */
static OwPlayerResetRegs reset_overworld_player_state(void) {

    /* Force the overworld player animation fix on. */
    eStruct200ace0.fixOWPlayerAnim_15 = TRUE;

    /* Clear the script timer and the routine pointer. */
    eStruct200ace0.ScriptTimer = 0;
    eStruct200ace0.OWRoutinePointer = 0;

    /* Set the overworld routine to byte_809CF5C. */
    eStruct200ace0.OWRoutinePointer = A_byte_809CF5C;

    OwPlayerResetRegs regs;
    regs.r0 = 0;
    regs.r1 = A_byte_809CF5C;
    regs.r3 = A_eStruct200ace0;
    return regs;
}

/* owPlayer_809E0FC: 0809E0FC-0809E114 THUMB, bn6f ow_player.s:2252
 *   inputs:  lr
 *   outputs: nz r0 r1 r3
 *   clobbers: -
 *   preserved: - */
Next owPlayer_809E0FC(void) {
    OwPlayerResetRegs regs = reset_overworld_player_state();
    R0 = regs.r0;
    R1 = regs.r1;
    R3 = regs.r3;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_809E114 ── */
/* Clear the overworld player's animation-fix flag, script timer and overworld routine pointer.
 * Returns the state struct address (the original leaves it in r3). */
static u32 reset_ow_player_state(void) {
    eStruct200ace0.fixOWPlayerAnim_15 = FALSE;
    eStruct200ace0.ScriptTimer = 0;
    eStruct200ace0.OWRoutinePointer = 0;
    return A_eStruct200ace0;
}

/* owPlayer_809E114(lr) -> nz r0 r3 */
Next owPlayer_809E114(void) {
    R3 = reset_ow_player_state();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 ── */
/* Event flag 0x1719 is cleared by passing its two bytes: high byte 0x17, low byte 0x19. */
enum {
    EVENT_1719_HIGH_BYTE = 0x17,
    EVENT_1719_LOW_BYTE = 0x19,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_player_can_move_event_flag(void);
/* generated wrapper: SetPlayerCanMoveEventFlag calls its typed function set_player_can_move_event_flag directly (C values, no guest registers) */
static inline void call_SetPlayerCanMoveEventFlag(void) {
    set_player_can_move_event_flag();
}

typedef struct { u32 result, second, third; bool z, n, c, v; } call_ClearEventFlagFromImmediate_result_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 call_ClearEventFlagFromImmediate_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122(u32 flag_high, u32 flag_low) {
    R0 = flag_high;
    R1 = flag_low;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Ends non-NPC dialogue: clears the dialogue byte, re-enables player movement,
 * and clears the EVENT_1719 event flag. */
void unlock_player_after_nonnpc_dialogue(void) {
    eStruct200ace0.pad_00[0] = 0;   /* dialogue-busy byte at offset 0x00 (no named member yet) */
    call_SetPlayerCanMoveEventFlag();
    call_ClearEventFlagFromImmediate_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122(EVENT_1719_HIGH_BYTE, EVENT_1719_LOW_BYTE);
}

/* Leaves r1, r3 and lr as the callees left them. */
Next owPlayer_unlockPlayerAfterNonNPCDialogue_809E122(void) {
    unlock_player_after_nonnpc_dialogue();
    RETURN_TO_CALLER();
}

/* ── owPlayer_setS200ace0_fixedAnimationSelect_809e13c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 group_out, bit_out; bool c, v; } call_SetEventFlagFromImmediate_result_owPlayer_setS200ace0_fixedAnimationSelect_809e13c;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_owPlayer_setS200ace0_fixedAnimationSelect_809e13c call_SetEventFlagFromImmediate_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_owPlayer_setS200ace0_fixedAnimationSelect_809e13c){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event flag EVENT_1719 is set by flag group and bit. */
enum {
    EVENT_1719_GROUP = 0x17,
    EVENT_1719_BIT = 0x19,
};

/* Store the fixed animation selection for the overworld player, then set EVENT_1719.
 * The flags left by the event-flag call are the function's result (C and V are not touched here). */
void set_owPlayer_fixed_animation_select(u8 animation_select) {
    eStruct200ace0.owPlayerFixedAnimationSelect_02 = animation_select;
    call_SetEventFlagFromImmediate_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(EVENT_1719_GROUP, EVENT_1719_BIT);
}

/* owPlayer_setS200ace0_fixedAnimationSelect_809e13c(r0 = animation select) */
Next owPlayer_setS200ace0_fixedAnimationSelect_809e13c(void) {
    set_owPlayer_fixed_animation_select((u8)R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_RequestFixedAnimation_809E14C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OwBusyQuery owPlayer_queryBusy(void);
/* generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 calls its typed function owPlayer_queryBusy directly (C values, no guest registers) */
static inline bool call_owPlayer_isBusyOrCutsceneActive_809E462(void) {
    OwBusyQuery result = owPlayer_queryBusy();
    return result.busy == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline u32 call_SetEventFlagFromImmediate_owPlayer_RequestFixedAnimation_809E14C(u32 high, u32 low) {
    return story_flag_set_from_immediate(high, low).address;
}

/* Event flag EVENT_1719, passed to SetEventFlagFromImmediate as two bytes */
enum {
    EVENT_1719_FLAG_HIGH_BYTE = 0x17,
    EVENT_1719_FLAG_LOW_BYTE = 0x19,
};

/* Ask the player to play a fixed animation. If the player is idle, store the
 * animation as the selected fixed animation and raise EVENT_1719. Otherwise
 * keep it as pending. passthroughValue is returned unchanged on the pending path. */
u32 request_fixed_animation(u32 animationId, u32 passthroughValue) {
    u32 resultValue = passthroughValue;

    if (call_owPlayer_isBusyOrCutsceneActive_809E462()) {
        /* Not busy or in a cutscene: select the animation and set the event flag */
        eStruct200ace0.owPlayerFixedAnimationSelect_02 = animationId;
        resultValue = call_SetEventFlagFromImmediate_owPlayer_RequestFixedAnimation_809E14C(
            EVENT_1719_FLAG_HIGH_BYTE, EVENT_1719_FLAG_LOW_BYTE);
    } else {
        /* Busy: keep the request until the player is free. The original stores
         * only the low byte of the 32-bit pending slot, so the upper bytes are kept. */
        eStruct200ace0.PendingFixedAnimationId =
            (eStruct200ace0.PendingFixedAnimationId & ~0xFF) | (animationId & 0xFF);
    }

    return resultValue;
}

/* owPlayer_RequestFixedAnimation_809E14C: r0 = animation id, r10 = context.
 * Outputs r3; r4-r7 are preserved by the original and left untouched here. */
Next owPlayer_RequestFixedAnimation_809E14C(void) {
    R3 = request_fixed_animation(R0, R3);
    RETURN_TO_CALLER();
}

/* ── e_setState1719 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_e_setState1719(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* e_setState1719: 0809E168-0809E188 THUMB, bn6f ow_player.s:2336
 * Stores the state byte in eStruct200ace0, writes its bitwise complement into the
 * overworld player object, and sets event flag 1719. */

/* SetEventFlagFromImmediate arguments for EVENT_1719 (movflag). */
#define EVENT_1719_FLAG_R0 0x17
#define EVENT_1719_FLAG_R1 0x19

static void set_state1719(u8 state) {
    /* Save the state byte in the shared eStruct200ace0 block. */
    eStruct200ace0.owPlayerFixedAnimationSelect_02 = state;

    /* Player object: toolkit -> game state -> overworld player object. */
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    player->AnimationSelectUpdate = ~state;

    /* Mark EVENT_1719 as set. */
    call_SetEventFlagFromImmediate_e_setState1719(EVENT_1719_FLAG_R0, EVENT_1719_FLAG_R1);
}

/* e_setState1719(r0 = state) */
Next e_setState1719(void) {
    set_state1719((u8)R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 ── */
/* Move the overworld player to (new_x, new_y, new_z).
 * The player object's old position is first copied into its "next" coordinate fields.
 * The new position is also written to the player coordinates in eStruct200ace0. */
void move_overworld_player(u32 new_x, u32 new_y, u32 new_z) {
    OWPlayerObject *player = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;

    player->NextX = player->X;
    player->NextY = player->Y;
    player->NextZ = player->Z;

    player->X = new_x;
    player->Y = new_y;
    player->Z = new_z;

    /* same stores as owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4, which the original falls into */
    eStruct200ace0.PlayerX = new_x;
    eStruct200ace0.PlayerY = new_y;
    eStruct200ace0.PlayerZ = new_z;
}

/* (r0 = x, r1 = y, r2 = z) -> r3 = &eStruct200ace0; r7 is preserved */
Next owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(void) {
    move_overworld_player(R0, R1, R2);
    R3 = A_eStruct200ace0;
    RETURN_TO_CALLER();
}

/* ── owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 ── */
/* Store the player's X, Y and Z coordinates in the player state block.
 * Returns the block's address, which the original leaves in r3. */
static u32 set_player_coords(u32 x, u32 y, u32 z) {
    eStruct200ace0.PlayerX = x;
    eStruct200ace0.PlayerY = y;
    eStruct200ace0.PlayerZ = z;
    return A_eStruct200ace0;
}

/* owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(r0 = X, r1 = Y, r2 = Z) -> r3 */
Next owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(void) {
    R3 = set_player_coords(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── ReadOWPlayerObjectCoords ── */
/* Overworld player object coordinates and the object pointer itself. */

/* Read the overworld player object's position through the toolkit's game state. */
OWPlayerCoords read_ow_player_coords(void) {
    OWPlayerCoords coords;
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    coords.x = player->X;
    coords.y = player->Y;
    coords.z = player->Z;
    coords.object = player;
    return coords;
}

/* ReadOWPlayerObjectCoords: -> r0 = X, r1 = Y, r2 = Z, r3 = player object pointer (guest address) */
Next ReadOWPlayerObjectCoords(void) {
    OWPlayerCoords coords = read_ow_player_coords();
    R0 = coords.x;
    R1 = coords.y;
    R2 = coords.z;
    R3 = (u32)(uintptr_t)coords.object;  /* adapter only: pointer back to the guest address */
    RETURN_TO_CALLER();
}

/* ── ow_getPlayerPosition ── */
/* ow_getPlayerPosition reads the overworld player object's position.
 * Returns the player's X, Y and Z. */


PlayerPos read_player_position(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    PlayerPos pos;
    pos.x = player->X;
    pos.y = player->Y;
    pos.z = player->Z;
    return pos;
}

Next ow_getPlayerPosition(void) {
    PlayerPos pos = read_player_position();
    R1 = pos.x;
    R2 = pos.y;
    R3 = pos.z;
    RETURN_TO_CALLER();
}

/* ── get_overworldPlayerPosition ── */
/* Position fields of the overworld player object, read by get_overworldPlayerPosition.
 * The game's own names for these fields are unknown, so they are named by offset. */
typedef struct {
    u32 field_20;   /* object +0x20 (original r0) */
    u32 field_1C;   /* object +0x1C (original r1) */
    u32 field_24;   /* object +0x24 (original r2) */
} OverworldPlayerPosition;

/* Read the overworld player's position fields from the player object
 * that the game state points to. */
static OverworldPlayerPosition read_overworld_player_position(void) {
    OverworldPlayerPosition pos;
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *playerObject = gameState->OverworldPlayerObjectPtr;

    pos.field_20 = playerObject->Y;
    pos.field_1C = playerObject->X;
    pos.field_24 = playerObject->Z;
    return pos;
}

/* get_overworldPlayerPosition: returns the position in r0..r2 in the original.
 * The contract lists no outputs and r0..r3 as clobbered, so the adapter writes nothing. */
Next get_overworldPlayerPosition(void) {
    read_overworld_player_position();
    RETURN_TO_CALLER();
}

/* ── owPlayer_copyCoordsToNextCoordsAddOffsetToCoordsThenOffsetS200ace0Coords_809e1d8 ── */
/* register form: falls through into a function that has no generated wrapper.
 * The offsets stay in r0-r2 for it. r3 holds the new player Z on entry, so it keeps
 * that value if the callee leaves r3 alone. The callee's r3 and flags are the
 * results of this function. */
static void offset_s200ace0_coords(u32 dx, u32 dy, u32 dz, u32 playerZ) {
    R0 = dx;
    R1 = dy;
    R2 = dz;
    R3 = playerZ;
    GUEST_CALL(owPlayer_offsetS200ace0Coords_809e1fa);
}

/* Move the overworld player by (dx, dy, dz), saving the old position in NextX/Y/Z,
 * then apply the same offset to the S200ace0 coordinates. */
static void move_ow_player_and_s200ace0(u32 dx, u32 dy, u32 dz) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;

    u32 x = player->X;
    player->NextX = x;
    player->X = x + dx;

    u32 y = player->Y;
    player->NextY = y;
    player->Y = y + dy;

    u32 z = player->Z;
    player->NextZ = z;
    player->Z = z + dz;

    offset_s200ace0_coords(dx, dy, dz, z + dz);
}

Next owPlayer_copyCoordsToNextCoordsAddOffsetToCoordsThenOffsetS200ace0Coords_809e1d8(void) {
    move_ow_player_and_s200ace0(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── owPlayer_offsetS200ace0Coords_809e1fa ── */
/* Result of adding to the player's Z coordinate: the value before and after the add.
 * The original's last flag-setting add is on Z, so the flags follow from z_before + dz. */
typedef struct {
    u32 z_before;
    u32 z_after;
} PlayerZAdd;

/* Adds dx, dy, dz to the player's position in eStruct200ace0 and stores each result. */
static PlayerZAdd offset_player_position(u32 dx, u32 dy, u32 dz) {
    PlayerZAdd result;

    eStruct200ace0.PlayerX += dx;
    eStruct200ace0.PlayerY += dy;

    result.z_before = eStruct200ace0.PlayerZ;
    result.z_after = result.z_before + dz;
    eStruct200ace0.PlayerZ = result.z_after;
    return result;
}

/* Overworld player position offset: X, Y and Z deltas are added to the player's position.
 * Returns the new Z value; the flags come from the Z add, as in the original. */
Next owPlayer_offsetS200ace0Coords_809e1fa(void) {
    PlayerZAdd z = offset_player_position(R0, R1, R2);
    R3 = z.z_after;
    SET_FLAGS_ADD(z.z_before, R2);
    RETURN_TO_CALLER();
}

/* ── owPlayer_809e218 ── */
/* Store the script timer if the OW player fix-animation flag is set.
 * Returns the flag byte (the original leaves it in r1); the struct base is always A_eStruct200ace0. */
u32 update_ow_player_script_timer(u32 timer) {
    u32 fix_anim_flag = eStruct200ace0.fixOWPlayerAnim_15;
    if (fix_anim_flag != 0)
        eStruct200ace0.ScriptTimer16 = timer;
    return fix_anim_flag;
}

/* owPlayer_809e218(r0 = timer) -> r1 = fix-anim flag, r3 = eStruct200ace0 */
Next owPlayer_809e218(void) {
    R1 = update_ow_player_script_timer(R0);
    R3 = A_eStruct200ace0;
    RETURN_TO_CALLER();
}

/* ── returnZero_809E228 ── */
/* returnZero_809E228: 0809E228-0809E230 THUMB, bn6f ow_player.s:2460
 * Returns 0 in r0. Flags are clobbered and not part of the output contract. */
u32 return_zero_returnZero_809E228(void) {
    return 0;
}

/* returnZero_809E228(lr) -> r0 */
Next returnZero_809E228(void) {
    R0 = return_zero_returnZero_809E228();
    RETURN_TO_CALLER();
}

/* ── owPlayer_setInteractionLocked_809e230 ── */
/* Locks interaction with the overworld player object by setting its
 * InteractionLocked byte to TRUE. toolkit is the toolkit pointer (r10).
 * Returns the player object pointer (r3). */
u32 owPlayer_lockInteraction(Toolkit *toolkit) {
    GameState *gameState = toolkit->GameStatePtr;
    OWPlayerObject *playerObject = gameState->OverworldPlayerObjectPtr;
    playerObject->InteractionLocked = TRUE;
    return (uintptr_t)playerObject;
}

/* owPlayer_setInteractionLocked_809e230(r10 = toolkit) -> r3 = player object.
 * r0 and the flags are clobbered by the original, so nothing else is written. */
Next owPlayer_setInteractionLocked_809e230(void) {
    R3 = owPlayer_lockInteraction(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── owPlayer_clearInteractionLocked_809e23c ── */
/* Clear the interaction-lock flag on the overworld player object.
 * Takes the toolkit pointer (r10) and returns the player object pointer (r3). */
u32 clear_player_interaction_locked(Toolkit *toolkit) {
    GameState *gameState = toolkit->GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    player->InteractionLocked = FALSE;
    return (uintptr_t)player;
}

/* owPlayer_clearInteractionLocked_809e23c(r10 = toolkit) -> r3 = player object */
Next owPlayer_clearInteractionLocked_809e23c(void) {
    R3 = clear_player_interaction_locked(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── owPlayer_enableWallCollision_809e248 ── */
/* Re-enable wall collision on the overworld player and return the player object.
 * The toolkit is read from its fixed address. The parameter is unused: it remains only because
 * other files call this function with this signature. Removing it requires updating those callers
 * at the same time. */
u32 enable_player_wall_collision(u32 unused) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *playerObject = gameState->OverworldPlayerObjectPtr;
    playerObject->wallCollision_0c = TRUE;
    return (uintptr_t)playerObject;
}

/* owPlayer_enableWallCollision_809e248() -> r3 = player object */
Next owPlayer_enableWallCollision_809e248(void) {
    R3 = enable_player_wall_collision(A_eToolkit);
    RETURN_TO_CALLER();
}

/* ── owPlayer_disableWallCollision_809e254 ── */
/* Let the overworld player walk through walls. */
static u32 disablePlayerWallCollision(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;

    player->wallCollision_0c = FALSE;
    return (uintptr_t)player;
}

/* Preserve the calling convention used by other files. */
u32 owPlayer_clearWallCollision(u32 unused) {
    (void)unused;
    return disablePlayerWallCollision();
}

/* owPlayer_disableWallCollision_809e254() -> r3 = player object */
Next owPlayer_disableWallCollision_809e254(void) {
    R3 = disablePlayerWallCollision();
    RETURN_TO_CALLER();
}

/* ── WriteOWPlayerLayerIndexOverride ── */
/* Store the overworld player's layer index override byte.
 * Returns the overworld player object pointer, which the original leaves in r3. */
static u32 write_ow_player_layer_index_override(u8 layer_index) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;
    player_object->LayerIndexOverride = layer_index;
    return (uintptr_t)player_object;
}

/* WriteOWPlayerLayerIndexOverride(r0 = layer index) -> r3 = player object pointer */
Next WriteOWPlayerLayerIndexOverride(void) {
    R3 = write_ow_player_layer_index_override((u8)R0);
    RETURN_TO_CALLER();
}

/* ── ClearOWPlayerLayerIndexOverride ── */
/* Clear the overworld player's layer-index override so it renders with its
 * default layer again. Returns the overworld player object pointer. */
static u32 clear_ow_player_layer_index_override(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    player->LayerIndexOverride = 0;
    return (uintptr_t)player;
}

Next ClearOWPlayerLayerIndexOverride(void) {
    R3 = clear_ow_player_layer_index_override();
    RETURN_TO_CALLER();
}

/* ── GiveOWPlayerAttachedShadow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_sprite_noShadow_result_GiveOWPlayerAttachedShadow;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_GiveOWPlayerAttachedShadow call_sprite_noShadow_GiveOWPlayerAttachedShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_GiveOWPlayerAttachedShadow){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Turn off the shadow on the overworld player's object.
 * Reads the player object from the game state reached through the toolkit,
 * then calls sprite_noShadow on it. Returns the callee's result registers and flags. */
static call_sprite_noShadow_result_GiveOWPlayerAttachedShadow give_ow_player_attached_shadow(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;
    return call_sprite_noShadow_GiveOWPlayerAttachedShadow((u32)(uintptr_t)player_object);
}

/* GiveOWPlayerAttachedShadow: no arguments; r5 is saved and restored (the original's push/pop). */
Next GiveOWPlayerAttachedShadow(void) {
    u32 saved_r5 = R5;
    call_sprite_noShadow_result_GiveOWPlayerAttachedShadow result = give_ow_player_attached_shadow();
    R0 = result.r0;
    R1 = result.r1;
    R3 = result.r3;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── GiveOWPlayerDetatchedShadow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_sprite_hasShadow_result;
/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline call_sprite_hasShadow_result call_sprite_hasShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
    return (call_sprite_hasShadow_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Look up the overworld player's sprite and call sprite_hasShadow on it.
 * The callee's results (r0, r1, r3 and the flags) stay in the guest registers.
 * The callee also overwrites r5, so the caller's entry value is passed in and
 * returned unchanged, as the original's push {r5} / pop {r5} does. */
static u32 give_ow_player_detached_shadow(u32 entry_r5) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;
    (void)call_sprite_hasShadow((u32)(uintptr_t)player_object);
    return entry_r5;
}

/* GiveOWPlayerDetatchedShadow (0x0809E284): r5 is restored to its entry value;
 * the other outputs are whatever sprite_hasShadow leaves behind. */
Next GiveOWPlayerDetatchedShadow(void) {
    R5 = give_ow_player_detached_shadow(R5);
    RETURN_TO_CALLER();
}

/* ── RemoveOWPlayerShadow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_sprite_removeShadow_result_RemoveOWPlayerShadow;
/* register form: generated wrapper: sprite_removeShadow has no typed C interface yet */
static inline call_sprite_removeShadow_result_RemoveOWPlayerShadow call_sprite_removeShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_removeShadow);
    return (call_sprite_removeShadow_result_RemoveOWPlayerShadow){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* RemoveOWPlayerShadow: remove the shadow sprite of the overworld player object.
 * The player object is reached through the toolkit's game state. The callee
 * leaves r0, r1, r3 and the flags set, so the adapter must not touch them. */
static void remove_ow_player_shadow(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;
    call_sprite_removeShadow((u32)(uintptr_t)player_object);
}

/* Entry point. r5 is preserved, so it is saved before the call and restored after. */
Next RemoveOWPlayerShadow(void) {
    u32 saved_r5 = R5;
    remove_ow_player_shadow();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── owPlayer_setPalette_809e2a0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setPalette_result_owPlayer_setPalette_809e2a0;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_owPlayer_setPalette_809e2a0 call_sprite_setPalette_owPlayer_setPalette_809e2a0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_owPlayer_setPalette_809e2a0){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set the palette of the overworld player sprite.
 * The player object pointer is read from the game state. The callee leaves
 * r3 and the flags; r5 is overwritten by the call and restored by the adapter. */
static void owPlayer_setPalette(u32 palette) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *playerObject = gameState->OverworldPlayerObjectPtr;
    call_sprite_setPalette_owPlayer_setPalette_809e2a0(palette, (u32)(uintptr_t)playerObject);
}

/* owPlayer_setPalette_809e2a0(r0 = palette, r10 = toolkit) -> nothing.
 * r3 and the flags are left by sprite_setPalette. r5 is restored to its
 * entry value, as the original's push/pop does. */
Next owPlayer_setPalette_809e2a0(void) {
    u32 savedR5 = R5;
    owPlayer_setPalette(R0);
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── SetOWPlayerFacingDirection ── */
/* Store the facing direction (low byte of the value) into the overworld player object.
 * Returns the player object pointer. */
u32 set_ow_player_facing_direction(u8 facing) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player_object = game_state->OverworldPlayerObjectPtr;
    player_object->FacingDirection = facing;
    return (uintptr_t)player_object;
}

/* SetOWPlayerFacingDirection(facing, toolkit) -> player object pointer */
Next SetOWPlayerFacingDirection(void) {
    R3 = set_ow_player_facing_direction((u8)R0);
    RETURN_TO_CALLER();
}

/* ── GetOWPlayerFacingDirection ── */
/* Returns the facing direction byte of the overworld player object, found through the global toolkit.
 * The argument is ignored. It remains only because callers in other files still pass one, so removing
 * it (as the toolkit-parameter rule asks) requires updating those callers at the same time. */
u32 get_ow_player_facing_direction(u32 unused) {
    (void)unused;

    return eToolkit.GameStatePtr->OverworldPlayerObjectPtr->FacingDirection;
}

/* GetOWPlayerFacingDirection() -> r0 = facing direction */
Next GetOWPlayerFacingDirection(void) {
    R0 = get_ow_player_facing_direction(A_eToolkit);
    RETURN_TO_CALLER();
}

/* ── owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2 ── */
/* Sprite transform settings of the overworld player navi, kept in the persistent
 * player state struct at eStruct2000aa0. Stores the three bytes and returns the
 * struct address (the original leaves it in r3). */
static u32 store_ow_navi_sprite_transform(u8 horizontal_compress, u8 vertical_compress, u8 rotation) {

    eStruct2000aa0.OWPlayerNaviHorizontalCompress = horizontal_compress;
    eStruct2000aa0.OWPlayerNaviVerticalCompress = vertical_compress;
    eStruct2000aa0.OWPlayerNaviRotation = rotation;
    return A_eStruct2000aa0;
}

/* Resets the overworld player navi's sprite transform to its defaults.
 * Outputs: r1 = vertical compress, r2 = rotation, r3 = player state struct address. */
Next owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2(void) {
    R3 = store_ow_navi_sprite_transform(DEFAULT_OW_PLAYER_NAVI_HORIZONTAL_COMPRESS,
                                        DEFAULT_OW_PLAYER_NAVI_VERTICAL_COMPRESS,
                                        DEFAULT_OW_PLAYER_NAVI_ROTATION);
    R1 = DEFAULT_OW_PLAYER_NAVI_VERTICAL_COMPRESS;
    R2 = DEFAULT_OW_PLAYER_NAVI_ROTATION;
    RETURN_TO_CALLER();
}

/* ── owPlayer_setS2000aa0_param0x0to0x2_809e2c8 ── */
/* Store the three OW player Navi compression/rotation parameters in eStruct2000aa0.
 * Returns the struct base address, which the original leaves in r3. */
static u32 store_ow_player_navi_params(u8 horizontal_compress, u8 vertical_compress, u8 rotation) {
    eStruct2000aa0.OWPlayerNaviHorizontalCompress = horizontal_compress;
    eStruct2000aa0.OWPlayerNaviVerticalCompress = vertical_compress;
    eStruct2000aa0.OWPlayerNaviRotation = rotation;
    return A_eStruct2000aa0;
}

/* owPlayer_setS2000aa0_param0x0to0x2_809e2c8(r0 = horizontal, r1 = vertical, r2 = rotation) -> r3 */
Next owPlayer_setS2000aa0_param0x0to0x2_809e2c8(void) {
    R3 = store_ow_player_navi_params((u8)R0, (u8)R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── get_owPlayerNaviCompressRotation ── */
/* get_owPlayerNaviCompressRotation: 0809E2D2-0809E2DC THUMB, bn6f ow_player.s:2692
 * Reads the overworld player Navi's horizontal compress, vertical compress and
 * rotation bytes from eStruct2000aa0. No stores, no flags. */
typedef struct {
    u8 horizontal_compress;
    u8 vertical_compress;
    u8 rotation;
} NaviCompressRotation;

static NaviCompressRotation read_owPlayerNaviCompressRotation(void) {
    NaviCompressRotation c;
    c.horizontal_compress = eStruct2000aa0.OWPlayerNaviHorizontalCompress;
    c.vertical_compress = eStruct2000aa0.OWPlayerNaviVerticalCompress;
    c.rotation = eStruct2000aa0.OWPlayerNaviRotation;
    return c;
}

/* get_owPlayerNaviCompressRotation: r0 = horizontal compress, r1 = vertical compress,
 * r2 = rotation (the original loads these into r0-r2 and leaves r3 pointing at eStruct2000aa0). */
Next get_owPlayerNaviCompressRotation(void) {
    NaviCompressRotation c = read_owPlayerNaviCompressRotation();
    R0 = c.horizontal_compress;
    R1 = c.vertical_compress;
    R2 = c.rotation;
    RETURN_TO_CALLER();
}

/* ── owPlayer_offsetS2000aa0_param0x0to0x2_809e2dc ── */
/* Adds a delta to one byte of eStruct2000aa0, wrapping modulo 256 like the original strb. */
static void add_to_navi_byte(u8 *addr, u32 delta) {
    u8 current = *addr;
    *addr = current + delta;
}

/* Adds the horizontal, vertical and rotation deltas to the three OW player navi
 * compression/rotation bytes. Returns the struct base address, which the original
 * leaves in r3. r4 is saved and restored by the original, so it is not touched here. */
static u32 add_owplayer_navi_offsets(u32 horizontal_delta, u32 vertical_delta, u32 rotation_delta) {
    S2000aa0 *base = &eStruct2000aa0;
    add_to_navi_byte(&base->OWPlayerNaviHorizontalCompress, horizontal_delta);
    add_to_navi_byte(&base->OWPlayerNaviVerticalCompress, vertical_delta);
    add_to_navi_byte(&base->OWPlayerNaviRotation, rotation_delta);
    return (uintptr_t)base;
}

/* owPlayer_offsetS2000aa0_param0x0to0x2_809e2dc: 0809E2DC-0809E2F4 THUMB, bn6f ow_player.s:2703
 * inputs: r0 r1 r2 (deltas), outputs: r3 (struct base), preserved: r4 */
Next owPlayer_offsetS2000aa0_param0x0to0x2_809e2dc(void) {
    R3 = add_owplayer_navi_offsets(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── SetDefaultOWPlayerNaviColorShader ── */
/* Stores the default overworld player navi color shader (0) in eStruct2000aa0.
 * Returns the eStruct2000aa0 address, which the original leaves in r3. */
static u32 set_default_ow_player_navi_color_shader(void) {
    eStruct2000aa0.OWPlayerNaviColorShader = 0;
    return A_eStruct2000aa0;
}

/* SetDefaultOWPlayerNaviColorShader(lr) -> r3 */
Next SetDefaultOWPlayerNaviColorShader(void) {
    R3 = set_default_ow_player_navi_color_shader();
    RETURN_TO_CALLER();
}

/* ── SetOWPlayerNaviColorShader ── */
/* Store the low halfword of colorShader into the OW player navi color-shader slot.
 * Returns the struct base address, which the original leaves in r3. */
static u32 set_ow_player_navi_color_shader(u32 colorShader) {
    eStruct2000aa0.OWPlayerNaviColorShader = colorShader;
    return A_eStruct2000aa0;
}

/* SetOWPlayerNaviColorShader(r0 = color shader) -> r3 = struct base */
Next SetOWPlayerNaviColorShader(void) {
    R3 = set_ow_player_navi_color_shader(R0);
    RETURN_TO_CALLER();
}

/* ── ZeroOWPlayerNaviPaletteIndex ── */
/* Store 0 as the overworld player's navi palette index (byte_2000AA5 in the engine struct).
 * Returns the engine struct address, which the original leaves in r3. */
u32 zero_ow_player_navi_palette_index(void) {
    eStruct2000aa0.OWPlayerNaviPaletteIndex = 0;
    return A_eStruct2000aa0;
}

/* ZeroOWPlayerNaviPaletteIndex: sets the palette index to 0 and returns the struct pointer in r3.
 * Tail-calls SetOWPlayerNaviPaletteIndex(0) in the original; r0 is clobbered. */
Next ZeroOWPlayerNaviPaletteIndex(void) {
    R3 = zero_ow_player_navi_palette_index();
    RETURN_TO_CALLER();
}

/* ── SetOWPlayerNaviPaletteIndex ── */
/* Store the overworld player Navi's palette index byte in the shared
 * overworld state struct. Returns the struct's address, which the original
 * leaves in r3. */
u32 store_ow_player_navi_palette_index(u8 palette_index) {
    eStruct2000aa0.OWPlayerNaviPaletteIndex = palette_index;
    return A_eStruct2000aa0;
}

/* SetOWPlayerNaviPaletteIndex(r0 = palette index) -> r3 = overworld state struct */
Next SetOWPlayerNaviPaletteIndex(void) {
    R3 = store_ow_player_navi_palette_index((u8)R0);
    RETURN_TO_CALLER();
}

/* ── sub_809E304 ── */
/* Shared body of sub_809E304 and its entry loc_809E306: store the low byte of
 * `value` at byte 3 of eStruct2000aa0 (byte_2000AA3). */
void store_struct2000aa0_byte3(u8 value) {
    eStruct2000aa0.OWPlayerNaviInternetFlag = value;
}

/* sub_809E304: the head sets r0 = 0, then falls into the shared store. */
Next sub_809E304(void) {
    store_struct2000aa0_byte3(0);
    RETURN_TO_CALLER();
}

/* loc_809E306: entered with r0 already holding the value to store. */
Next loc_809E306(void) {
    store_struct2000aa0_byte3((u8)R0);
    RETURN_TO_CALLER();
}

/* ── sub_809E30C ── */
/* Reads the byte at 0x02000AA3 (eStruct2000aa0 + 3). */
static u8 read_struct2000aa0_byte3(void) {
    return eStruct2000aa0.OWPlayerNaviInternetFlag;
}

/* sub_809E30C: returns the byte in r0. r3 is scratch and is left clobbered, as in the original. */
Next sub_809E30C(void) {
    R0 = read_struct2000aa0_byte3();
    RETURN_TO_CALLER();
}

/* ── owPlayer_zeroS2000AA0Param0x4_809e312 ── */
/* Reset the overworld player's sprite id to 0.
 * Returns the address of the player struct, which the original leaves in r3. */
u32 ow_player_clear_sprite_id(void) {

    eStruct2000aa0.Sprite_04 = 0;
    return A_eStruct2000aa0;
}

/* owPlayer_zeroS2000AA0Param0x4_809e312() -> r0 = 0, r3 = player struct, nz from r0 */
Next owPlayer_zeroS2000AA0Param0x4_809e312(void) {
    R3 = ow_player_clear_sprite_id();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_setS2000AA0Param0x4_809e314 ── */
/* Store the low byte of value into the sprite parameter of eStruct2000aa0.
 * Returns the struct's base address, which the original leaves in r3. */
static u32 set_sprite_param_0x4(u8 value) {
    eStruct2000aa0.Sprite_04 = value;
    return A_eStruct2000aa0;
}

/* owPlayer_setS2000AA0Param0x4_809e314(r0 = value) -> r3 = &eStruct2000aa0 */
Next owPlayer_setS2000AA0Param0x4_809e314(void) {
    R3 = set_sprite_param_0x4((u8)R0);
    RETURN_TO_CALLER();
}

/* ── ow_restorePlayerSpriteAfterBeastOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_load_result_ow_restorePlayerSpriteAfterBeastOut;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ow_restorePlayerSpriteAfterBeastOut call_sprite_load_ow_restorePlayerSpriteAfterBeastOut(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_ow_restorePlayerSpriteAfterBeastOut){ R4, R5 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_ow_restorePlayerSpriteAfterBeastOut(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_ow_restorePlayerSpriteAfterBeastOut;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ow_restorePlayerSpriteAfterBeastOut call_sprite_loadAnimationData_ow_restorePlayerSpriteAfterBeastOut(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ow_restorePlayerSpriteAfterBeastOut){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_restorePlayerSpriteAfterBeastOut(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r1, r2, r4, r5; bool c, v; } call_sprite_update_result_ow_restorePlayerSpriteAfterBeastOut;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_ow_restorePlayerSpriteAfterBeastOut call_sprite_update_ow_restorePlayerSpriteAfterBeastOut(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_ow_restorePlayerSpriteAfterBeastOut){ R1, R2, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 set_jack_out_lock_state(u8 lock_state);
/* generated wrapper: gameState_setUnk09_8001172 calls its typed function set_jack_out_lock_state directly (C values, no guest registers) */
static inline void call_gameState_setUnk09_8001172_ow_restorePlayerSpriteAfterBeastOut(u32 lock_state) {
    set_jack_out_lock_state((u8)lock_state);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_ow_restorePlayerSpriteAfterBeastOut(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_restorePlayerSpriteAfterBeastOut(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* ow_restorePlayerSpriteAfterBeastOut (0809E31A): clear the two beast-out state
 * bytes, reload the overworld player's sprite, then set event flag 0x68E and clear
 * 0x68F. `toolkit` is the toolkit pointer the original passes in r10. */
static void ow_restore_player_sprite_after_beast_out(Toolkit *toolkit) {
    ST8(A_eStruct2000aa0 + 0x8, 0);   /* byte_2000AA8 */
    eStruct2000aa0.Sprite_04 = 0;   /* byte_2000AA4 */

    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    /* Load the player's sprite; the callee returns the object pointer in r5. */
    player = G(OWPlayerObject, call_sprite_load_ow_restorePlayerSpriteAfterBeastOut(0x80, 0x18, 0x48, (u32)(uintptr_t)player).r5);

    /* Animation index is byte 0x14 of the player object. */
    u32 animation = player->AnimationSelect;
    call_sprite_setAnimation_ow_restorePlayerSpriteAfterBeastOut(animation, ((ObjectHeader *)player));

    player = G(OWPlayerObject, call_sprite_loadAnimationData_ow_restorePlayerSpriteAfterBeastOut((u32)(uintptr_t)player).r5);
    call_sprite_noShadow_ow_restorePlayerSpriteAfterBeastOut(((ObjectHeader *)player));
    call_sprite_update_ow_restorePlayerSpriteAfterBeastOut((u32)(uintptr_t)player);

    call_gameState_setUnk09_8001172_ow_restorePlayerSpriteAfterBeastOut(0);

    call_SetEventFlagFromImmediate_ow_restorePlayerSpriteAfterBeastOut(6, 0x8E);    /* EVENT_68E */
    call_ClearEventFlagFromImmediate_ow_restorePlayerSpriteAfterBeastOut(6, 0x8F);  /* EVENT_68F */
}

/* Thin adapter. The original pops r4-r7 back on return, so r5 must end with its
 * entry value; the wrapper calls overwrite it, so it is saved and restored here.
 * r2 is left as sprite_update's call sets it, and r7 is preserved, so no other
 * output register is written. */
Next ow_restorePlayerSpriteAfterBeastOut(void) {
    /* register form: the wrappers clobber r5, and the original restores it from the stack */
    u32 entry_r5 = R5;
    ow_restore_player_sprite_after_beast_out(G(Toolkit, R10));
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── ow_applyBeastOutForm ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_ow_applyBeastOutForm(u32 flags2, u32 category, u32 index, u32 object) {
    load_object_sprite_sprite_load(flags2, category, index, G(ObjectHeader, object));
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_ow_applyBeastOutForm(u32 object) {
    set_sprite_no_shadow(G(ObjectHeader, object));
}

typedef struct { u32 r1, r2, r4, r5; bool c, v; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R1, R2, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 set_jack_out_lock_state(u8 lock_state);
/* generated wrapper: gameState_setUnk09_8001172 calls its typed function set_jack_out_lock_state directly (C values, no guest registers) */
static inline void call_gameState_setUnk09_8001172(u32 lock_state) {
    set_jack_out_lock_state((u8)lock_state);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_ow_applyBeastOutForm(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_ow_applyBeastOutForm(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* Switch the overworld player (MegaMan) to his Beast Out form: load the beast
 * sprite, keep the current animation, and update the matching event flags.
 * caller_r5 is handed back unchanged: the sprite calls use r5 for the player
 * object, and the original restores the caller's value before returning. */
static u32 apply_beast_out_form(Toolkit *toolkit, u32 caller_r5) {
    ST8(A_eStruct2000aa0 + 0x8, 1);
    eStruct2000aa0.Sprite_04 = 1;

    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    /* replace the player's sprite, resuming the animation it was playing */
    call_sprite_load_ow_applyBeastOutForm(0x80, 0x1C, 0x54, (uintptr_t)player);
    call_sprite_setAnimation(player->AnimationSelect, (uintptr_t)player);
    call_sprite_loadAnimationData((uintptr_t)player);
    call_sprite_noShadow_ow_applyBeastOutForm((uintptr_t)player);
    call_sprite_update(player);

    call_gameState_setUnk09_8001172(0x54);

    /* clear EVENT_68E, set EVENT_68F (flag passed as high byte, low byte) */
    call_ClearEventFlagFromImmediate_ow_applyBeastOutForm(0x6, 0x8E);
    call_SetEventFlagFromImmediate_ow_applyBeastOutForm(0x6, 0x8F);

    return caller_r5;
}

/* ow_applyBeastOutForm(r10 = toolkit); r5 is preserved */
Next ow_applyBeastOutForm(void) {
    R5 = apply_beast_out_form(G(Toolkit, R10), R5);
    RETURN_TO_CALLER();
}

/* ── owMapObject_isHoveringElevator_0809E3A2 ── */
/* Reads the hovering-elevator flag byte at offset 0x08 of eStruct2000aa0.
 * Non-zero means the player map object is hovering over an elevator.
 * The header still lists this byte as pad_08[0]; the name comes from the symbol summary. */
u8 read_elevator_hover_flag(void) {
    return eStruct2000aa0.pad_08[0];
}

/* Returns the hover flag as the result and sets the Z/N flags from it.
 * Callers branch on the flag being clear or set. */
Next owMapObject_isHoveringElevator_0809E3A2(void) {
    u8 hovering = read_elevator_hover_flag();
    R0 = hovering;
    SET_FLAGS_NZ((u32)hovering);
    RETURN_TO_CALLER();
}

/* ── ow_player_clearStateByte_809E3AA ── */
/* Clear the byte at eStruct2000aa0 + 8 (byte_2000AA8). */
static void clear_ow_player_state_byte(void) {
    ST8(A_eStruct2000aa0 + 8, 0);
}

/* ow_player_clearStateByte_809E3AA: no inputs or outputs; r0 and r3 are scratch. */
Next ow_player_clearStateByte_809E3AA(void) {
    clear_ow_player_state_byte();
    RETURN_TO_CALLER();
}

/* ── resetStruct2000aa0State_809E3B2 ── */
void reset_struct2000aa0_state(void) {
    enum {
        ACTIVE_FLAG_INDEX = 3,
        FIRST_COUNTER_INDEX = 4,
        SECOND_COUNTER_INDEX = 8,
        THIRD_COUNTER_INDEX = 12,
        FOURTH_COUNTER_INDEX = 16
    };

    /* The active flag and four counters share the untyped pad_08 array. */
    eStruct2000aa0.pad_08[ACTIVE_FLAG_INDEX] = 0;
    *(u16 *)&eStruct2000aa0.pad_08[FIRST_COUNTER_INDEX] = 0;
    *(u16 *)&eStruct2000aa0.pad_08[SECOND_COUNTER_INDEX] = 0;
    *(u16 *)&eStruct2000aa0.pad_08[THIRD_COUNTER_INDEX] = 0;
    *(u16 *)&eStruct2000aa0.pad_08[FOURTH_COUNTER_INDEX] = 0;
}

Next resetStruct2000aa0State_809E3B2(void) {
    reset_struct2000aa0_state();
    RETURN_TO_CALLER();
}

/* ── req_setFourParams ── */
enum {
    REQ_PENDING_BYTE = 3,
    REQ_FIRST_PARAM_BYTE = 4,
    REQ_SECOND_PARAM_BYTE = 8,
    REQ_THIRD_PARAM_BYTE = 12,
    REQ_FOURTH_PARAM_BYTE = 16
};

/* The request fields occupy the unnamed bytes of S2000aa0.pad_08. */
static void store_four_params(u32 param0, u32 param1, u32 param2, u32 param3) {
    u8 *request = eStruct2000aa0.pad_08;

    __builtin_memcpy(&request[REQ_FIRST_PARAM_BYTE], &param0, sizeof(param0));
    __builtin_memcpy(&request[REQ_SECOND_PARAM_BYTE], &param1, sizeof(param1));
    __builtin_memcpy(&request[REQ_THIRD_PARAM_BYTE], &param2, sizeof(param2));
    __builtin_memcpy(&request[REQ_FOURTH_PARAM_BYTE], &param3, sizeof(param3));

    /* Mark the request pending once all four parameters are ready. */
    request[REQ_PENDING_BYTE] = 1;
}

Next req_setFourParams(void) {
    store_four_params(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── clampPlayerPosition_809E3D6 ── */
/* Clamp the overworld player object's position against the bounding box held in
 * the eStruct2000aa0 structure. Reads through the toolbox to find the player
 * object, then pushes primary/secondary coordinates towards the limits stored
 * in the structure (max/min pairs at offsets 0xC/0x14 and 0x10/0x18).
 * If the structure's enable byte is clear, this is a no-op. */
static void clamp_player_position(Toolkit *toolbox_ptr) {
    if (LD8(A_eStruct2000aa0 + 0xB) == 0)
        return;

    GameState *state = toolbox_ptr->GameStatePtr;
    OWPlayerObject *player = state->OverworldPlayerObjectPtr;
    /* The assembly loads oGameState_MapGroup and compares it to 0x80, but the
     * result is never used — only the side effect of loading the player ptr
     * matters, so we don't need to repeat that here. */

    s32 primary   = player->X;
    s32 secondary = player->Y;

    s32 hi_primary = LD32(A_eStruct2000aa0 + 0xC);
    if (hi_primary > primary) {
        player->X = hi_primary;
        player->Y = player->NextY;
        return;
    }

    s32 lo_primary = LD32(A_eStruct2000aa0 + 0x14);
    if (lo_primary < primary) {
        player->X = lo_primary;
        player->Y = player->NextY;
        return;
    }

    s32 hi_secondary = LD32(A_eStruct2000aa0 + 0x10);
    if (hi_secondary > secondary) {
        player->Y = hi_secondary;
        player->X = player->NextX;
        return;
    }

    s32 lo_secondary = LD32(A_eStruct2000aa0 + 0x18);
    if (lo_secondary < secondary) {
        player->Y = lo_secondary;
        player->X = player->NextX;
    }
}

Next clampPlayerPosition_809E3D6(void) {
    clamp_player_position(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── getOWPlayerSpriteFrameParameters_809E434 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 frameParam0, frameParam1, frameParam2, frameParam3; } call_sprite_getFrameParameters_result;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result call_sprite_getFrameParameters(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result){ R0, R1, R2, R3 };
}

/* Current animation frame parameters of the overworld player's sprite. */
static call_sprite_getFrameParameters_result get_ow_player_frame_params(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    return call_sprite_getFrameParameters((uintptr_t)gameState->OverworldPlayerObjectPtr);
}

/* getOWPlayerSpriteFrameParameters_809E434(r10 = toolkit) -> r0..r3; r5 is preserved.
 * The sprite call may clobber r5, so restore the caller's value before returning. */
Next getOWPlayerSpriteFrameParameters_809E434(void) {
    u32 savedR5 = R5;
    call_sprite_getFrameParameters_result frame = get_ow_player_frame_params();
    R0 = frame.frameParam0;
    R1 = frame.frameParam1;
    R2 = frame.frameParam2;
    R3 = frame.frameParam3;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── MakeOWPlayerVisible ── */
/* Make the overworld player's sprite visible again. */
static OWPlayerObject *make_ow_player_visible(void) {
    OWPlayerObject *player = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;
    player->Flags |= OBJECT_FLAG_VISIBLE;
    return player;
}

/* MakeOWPlayerVisible() -> r1 = OBJECT_FLAG_VISIBLE, r3 = player object */
Next MakeOWPlayerVisible(void) {
    R3 = (uintptr_t)make_ow_player_visible();
    R1 = OBJECT_FLAG_VISIBLE;
    RETURN_TO_CALLER();
}

/* ── MakeOWPlayerInvisible ── */
/* Hide the overworld player and return the player's object address. */
static u32 hide_overworld_player(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    player->Flags &= ~OBJECT_FLAG_VISIBLE;
    return (uintptr_t)player;
}

Next MakeOWPlayerInvisible(void) {
    R3 = hide_overworld_player();
    R1 = OBJECT_FLAG_VISIBLE;
    RETURN_TO_CALLER();
}

/* ── owPlayer_isBusyOrCutsceneActive_809E462 ── */
/* Reads the overworld player's busy/cutscene byte from the game state.
 * The toolkit is always eToolkit. */

OwBusyQuery owPlayer_queryBusy(void) {
    OwBusyQuery query;
    query.game_state = eToolkit.GameStatePtr;
    query.busy = query.game_state->OWPlayerBusyOrCutscene;
    return query;
}

/* owPlayer_isBusyOrCutsceneActive_809E462() -> game state pointer, nz from the busy byte */
Next owPlayer_isBusyOrCutsceneActive_809E462(void) {
    OwBusyQuery query = owPlayer_queryBusy();
    R1 = (uintptr_t)query.game_state;
    SET_FLAGS_NZ(query.busy);
    RETURN_TO_CALLER();
}

/* ── overworld_CheckPlayerAdvanceForwardTrigger_809E46E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkCoordinateTrigger_8031a7a_result_overworld_CheckPlayerAdvanceForwardTrigger_809E46E;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result_overworld_CheckPlayerAdvanceForwardTrigger_809E46E call_checkCoordinateTrigger_8031a7a_overworld_CheckPlayerAdvanceForwardTrigger_809E46E(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result_overworld_CheckPlayerAdvanceForwardTrigger_809E46E){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_overworld_CheckPlayerAdvanceForwardTrigger_809E46E(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

#define EVENT_1717_PLAYER_ADVANCE_FORWARD 0x1717u

/* Coordinate trigger values that mark "player advances forward" tiles. */
#define ADVANCE_TRIGGER_FIRST 0x48
#define ADVANCE_TRIGGER_LAST  0x4F

/* Overworld hook: check the coordinate trigger under the player. On an
 * "advance forward" tile, store which one (0..7) in the player object and set
 * the matching event flag. */
static void check_player_advance_forward_trigger(void) {
    u32 game_state = LD32(A_eToolkit + oToolkit_GameStatePtr);
    u32 player = LD32(game_state + oGameState_OverworldPlayerObjectPtr);

    /* The trigger lookup takes the address of the player's coordinates. */
    s32 trigger = (s32)call_checkCoordinateTrigger_8031a7a_overworld_CheckPlayerAdvanceForwardTrigger_809E46E(player + 0x1C).r0;
    if (trigger < ADVANCE_TRIGGER_FIRST || trigger > ADVANCE_TRIGGER_LAST)
        return;

    /* The player pointer is read again after the lookup, as in the original. */
    player = LD32(game_state + oGameState_OverworldPlayerObjectPtr);
    ST16(player + 0x64, (u16)(trigger - ADVANCE_TRIGGER_FIRST));

    /* The event flag id is passed as two bytes: high in r0, low in r1. */
    call_SetEventFlagFromImmediate_overworld_CheckPlayerAdvanceForwardTrigger_809E46E(EVENT_1717_PLAYER_ADVANCE_FORWARD >> 8,
                                   EVENT_1717_PLAYER_ADVANCE_FORWARD & 0xFF);
}

Next overworld_CheckPlayerAdvanceForwardTrigger_809E46E(void) {
    check_player_advance_forward_trigger();
    RETURN_TO_CALLER();
}

/* ── owPlayer_writeS200aec0_Unk20_809e496 ── */
/* Store the overworld routine pointer (r0) into the eStruct200ace0 block.
 * Returns the block's address, which the original leaves in r1. */
static u32 write_ow_routine_pointer(u32 routine) {
    eStruct200ace0.OWRoutinePointer = routine;
    return A_eStruct200ace0;
}

/* owPlayer_writeS200aec0_Unk20_809e496(r0 = routine) -> r1 = &eStruct200ace0 */
Next owPlayer_writeS200aec0_Unk20_809e496(void) {
    R1 = write_ow_routine_pointer(R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_setAlpha_8002c7a_809e4a0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_alpha_blend(u32 alpha_level, u32 object);
/* generated wrapper: sprite_setAlpha_8002c7a calls its typed function set_sprite_alpha_blend directly (C values, no guest registers) */
static inline void call_sprite_setAlpha_8002c7a(u32 alpha_level, u32 object) {
    set_sprite_alpha_blend(alpha_level, object);
}

/* Set the alpha-blend level of the overworld player's sprite. */
static void ow_player_set_alpha(u32 alpha) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    call_sprite_setAlpha_8002c7a(alpha, (uintptr_t)player);
}

/* owPlayer_setAlpha_8002c7a_809e4a0(r0 = alpha) -> r1 r2 r3 r7 as left by the sprite helper, r5 kept */
Next owPlayer_setAlpha_8002c7a_809e4a0(void) {
    u32 caller_r5 = R5;
    ow_player_set_alpha(R0);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── DisableOWPlayerAlpha ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flags_after, alpha_after; bool c, v; } call_sprite_disableAlpha_result;
/* register form: generated wrapper: sprite_disableAlpha has no typed C interface yet */
static inline call_sprite_disableAlpha_result call_sprite_disableAlpha(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(sprite_disableAlpha);
    return (call_sprite_disableAlpha_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the alpha (transparency) effect on the overworld player sprite.
 * Reads the player object through the toolkit's game-state pointer, then disables its alpha.
 * The callee's result values are not used here. */
static void disable_ow_player_alpha(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    call_sprite_disableAlpha((uintptr_t)player);
}

/* DisableOWPlayerAlpha() -> nothing.
 * The callee overwrites the saved register with its argument, but the original restores it
 * from the stack, so the adapter saves the entry value and puts it back. */
Next DisableOWPlayerAlpha(void) {
    u32 entry_r5 = R5;
    disable_ow_player_alpha();
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── owPlayer_toggleUsingCopybot_809e4bc ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_toggle_from_immediate(u32 high, u32 low);
/* generated wrapper: ToggleEventFlagFromImmediate calls its typed function story_flag_toggle_from_immediate directly (C values, no guest registers) */
static inline void call_ToggleEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_toggle_from_immediate(high, low);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_owPlayer_toggleUsingCopybot_809e4bc(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_owPlayer_toggleUsingCopybot_809e4bc(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_owPlayer_toggleUsingCopybot_809e4bc(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_owPlayer_toggleUsingCopybot_809e4bc;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_owPlayer_toggleUsingCopybot_809e4bc call_sprite_loadAnimationData_owPlayer_toggleUsingCopybot_809e4bc(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_owPlayer_toggleUsingCopybot_809e4bc){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_owPlayer_toggleUsingCopybot_809e4bc(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_update_result_owPlayer_toggleUsingCopybot_809e4bc;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_owPlayer_toggleUsingCopybot_809e4bc call_sprite_update_owPlayer_toggleUsingCopybot_809e4bc(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_owPlayer_toggleUsingCopybot_809e4bc){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* owPlayer_toggleUsingCopybot_809E4BC (0809E4BC): toggle the COPYBOT event flag,
 * then reload the overworld player sprite with the variant that matches it.
 * The original restores r4, r5 and r7 from the stack, so the entry values are
 * passed in and returned unchanged. */

/* movflag EVENT_COPYBOT_ACTIVE expands to r0 = 0x17, r1 = 0x29 */
#define EVENT_COPYBOT_ACTIVE_ENTRY_IDX 0x17
#define EVENT_COPYBOT_ACTIVE_BYTE_FLAG_IDX 0x29

typedef struct {
    u32 r1, r2, r3, r4, r5, r7;
} CopybotToggleRegs;

static CopybotToggleRegs copybot_toggle_sprite(Toolkit *toolkit, u32 entry_r4, u32 entry_r5, u32 entry_r7) {
    CopybotToggleRegs out;
    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player_obj = game_state->OverworldPlayerObjectPtr;
    u32 variant = 0;

    /* Flip the flag, then check whether it is now set. */
    call_ToggleEventFlagFromImmediate(EVENT_COPYBOT_ACTIVE_ENTRY_IDX,
                                      EVENT_COPYBOT_ACTIVE_BYTE_FLAG_IDX);
    bool flag_set =
        call_TestEventFlagFromImmediate_owPlayer_toggleUsingCopybot_809e4bc(EVENT_COPYBOT_ACTIVE_ENTRY_IDX,
                                        EVENT_COPYBOT_ACTIVE_BYTE_FLAG_IDX);
    if (!flag_set)
        variant = 0x37;

    /* Reload the sprite; the callee's r5 is the object we keep using. */
    ObjectHeader *loaded = call_sprite_load_owPlayer_toggleUsingCopybot_809e4bc(0x80, 0x18, variant, ((ObjectHeader *)player_obj));
    player_obj = (OWPlayerObject *)loaded;

    /* Animation and shadow setup on the player object. */
    u8 anim_select = player_obj->AnimationSelect;
    call_sprite_setAnimation_owPlayer_toggleUsingCopybot_809e4bc(anim_select, ((ObjectHeader *)player_obj));
    call_sprite_loadAnimationData_result_owPlayer_toggleUsingCopybot_809e4bc anim = call_sprite_loadAnimationData_owPlayer_toggleUsingCopybot_809e4bc((u32)(uintptr_t)player_obj);
    player_obj = G(OWPlayerObject, anim.r5);
    call_sprite_noShadow_owPlayer_toggleUsingCopybot_809e4bc(((ObjectHeader *)player_obj));

    /* The final update's results are what the caller sees in r1-r3. */
    call_sprite_update_result_owPlayer_toggleUsingCopybot_809e4bc updated = call_sprite_update_owPlayer_toggleUsingCopybot_809e4bc((ObjectHeader *)player_obj);
    out.r1 = updated.r1;
    out.r2 = updated.r2;
    out.r3 = updated.r3;

    /* The original pops r4, r5 and r7 back to their entry values. */
    out.r4 = entry_r4;
    out.r5 = entry_r5;
    out.r7 = entry_r7;
    return out;
}

Next owPlayer_toggleUsingCopybot_809e4bc(void) {
    CopybotToggleRegs out = copybot_toggle_sprite(G(Toolkit, R10), R4, R5, R7);
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    R4 = out.r4;
    R5 = out.r5;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── ow_player_setupOverworldSprite_809E4F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline ObjectHeader *call_sprite_load_sub_809E4F8(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_809E4F8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_809E4F8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_809E4F8 call_sprite_loadAnimationData_sub_809E4F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_809E4F8){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_809E4F8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { bool v; } call_sprite_update_result_sub_809E4F8;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_809E4F8 call_sprite_update_sub_809E4F8(OWPlayerObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_809E4F8){ OVERFLOW_FLAG() };
}

/* Sets up the overworld player's sprite: loads sprite 0x80 with layout 0x18,
 * plays the animation index stored at +0x14 of the player object, loads the
 * animation data, turns off the shadow, and updates the sprite. */
void setup_overworld_player_sprite(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    player = (OWPlayerObject *)call_sprite_load_sub_809E4F8(0x80, 0x18, 0, ((ObjectHeader *)player));
    call_sprite_setAnimation_sub_809E4F8(player->AnimationSelect, ((ObjectHeader *)player));
    player = G(OWPlayerObject, call_sprite_loadAnimationData_sub_809E4F8((u32)(uintptr_t)player).r5);
    call_sprite_noShadow_sub_809E4F8(((ObjectHeader *)player));
    call_sprite_update_sub_809E4F8(player);
}

/* ow_player_setupOverworldSprite_809E4F8(r10 = toolkit) -> nothing. The original pops r4-r7 from the stack
 * on return, so those registers end with their entry values. */
Next ow_player_setupOverworldSprite_809E4F8(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    setup_overworld_player_sprite(G(Toolkit, R10));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_809E520 ── */
/* Current PET navi as an index: values 0..6 are used as-is, larger values are shifted down by 5. */
static u32 current_pet_navi_index(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 navi = game_state->CurPETNavi;
    if ((s32)navi <= 6)
        return navi;
    return navi - 5;
}

/* sub_809E520(-) -> r0 */
Next sub_809E520(void) {
    R0 = current_pet_navi_index();
    RETURN_TO_CALLER();
}
