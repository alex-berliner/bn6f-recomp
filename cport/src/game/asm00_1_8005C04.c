/*
 * asm00_1_8005C04.c: readable functions of bn6f asm00_1.s, 0x08005C04-0x0800801C, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── map_triggerEnterMapOnWarp_8005C04 ── */
/* map_triggerEnterMapOnWarp_8005C04 — runs when the player finishes a warp:
 * tears down the old map, copies the selected warp table entry into the warp
 * work struct, saves the overworld player state on real-world <-> internet
 * crossings, picks the respawn position, and rewrites the GameState map id so
 * cbGameState_80050EC can enter the target map. */

#define WARP_TRANSITION_EVENT_FLAG 0x171B /* EVENT_171B: set while the warp animation plays */

/* register form: calls FreeAllObjectsOfSpecifiedTypes outside this file, which has no typed C interface yet */
static void free_all_objects_of_specified_types(u32 type_mask) {
    R0 = type_mask;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
}

/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void copy_words(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(CopyWords);
}

void map_lookupMapIdByGroupAndNumber(u32 map_group, u32 map_number);
/* generated wrapper: map_lookupMapIdByGroupAndNumber_8001708 calls its typed function map_lookupMapIdByGroupAndNumber directly (C values, no guest registers) */
static inline void call_map_lookup_map_id(u32 map_group, u32 map_number) {
    map_lookupMapIdByGroupAndNumber(map_group, map_number);
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_set_render_info_lcd_control(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_test_event_flag(u32 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_clear_event_flag(u32 flag) {
    story_flag_clear_from_immediate(flag >> 8, flag & 0xFF);
}

/* Values the original leaves behind in r0-r3 that no callee provides:
 * r0 = 0 (final movs), r1 = map group before the warp, r2 = previous
 * "last map group", r3 = destination Z chosen in .gotWarpInfo.
 * target_map_id is returned so the adapter can reproduce the C flag that
 * lsr r7, r6, #8 leaves behind. */
typedef struct {
    u32 target_map_id;
    u32 old_map_group;
    u32 old_last_map_group;
    u32 player_z;
} EnterMapOnWarpResult;

static EnterMapOnWarpResult trigger_enter_map_on_warp(Toolkit *toolkit) {
    EnterMapOnWarpResult result;

    GameState *game_state = toolkit->GameStatePtr;

    /* the warp sequence owns this pointer until it is done */
    game_state->Ptr_20 = 0;

    /* remove the objects belonging to the map we are leaving (type 0x25) */
    free_all_objects_of_specified_types(0x25);

    /* copy the selected warp table entry (index-1) over the warp work struct */
    Warp2011bb0 *warp = toolkit->Warp2011bb0_Ptr;
    u32 warp_entry = warp->WarpDataPtr
        + (warp->WarpIndex - 1) * oWarpData_Size;
    copy_words(warp_entry, (uintptr_t)warp, oWarpData_Size);

    /* resolve the incoming map and turn the LCD back on for the new area */
    game_state = toolkit->GameStatePtr;
    call_map_lookup_map_id(game_state->MapGroup,
                      game_state->MapNumber);
    call_set_render_info_lcd_control(0x40);

    warp = toolkit->Warp2011bb0_Ptr;
    game_state = toolkit->GameStatePtr;

    /* while the warp animation runs the player state was saved already,
     * so only remember where the overworld player stood on plain warps */
    if (!call_test_event_flag(WARP_TRANSITION_EVENT_FLAG)) {
        u32 warp_group = warp->MapGroup;
        u32 current_group = game_state->MapGroup;
        if ((warp_group ^ current_group) & 0x80) {
            /* real world <-> internet crossing: the state we are leaving
             * behind is stored in the save block of the world we are in
             * (warping to the internet saves the real-world position) */
            Rec_trigger_enter_map_on_warp_saved *saved = G(Rec_trigger_enter_map_on_warp_saved, (uintptr_t)game_state
                + ((warp_group & 0x80)
                       ? oGameState_SavedRealWorldCoords_FacingDirection_MapId
                       : oGameState_SavedInternetCoords_FacingDirection_MapId));
            OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
            saved->unk_00 = player->X;
            saved->unk_04 = player->Y;
            saved->unk_08 = player->Z;
            saved->unk_0C = player->FacingDirection;
            saved->unk_10 = (game_state->MapNumber << 8)
                     | game_state->MapGroup;
        }
    }

    call_clear_event_flag(WARP_TRANSITION_EVENT_FLAG);

    /* where the player reappears depends on the kind of crossing */
    u32 transition_type = warp->MapGroupTransitionType;
    u32 x, y, z, facing_direction, target_map_id;
    if (transition_type == MAP_GROUP_TRANSITION_TYPE_INTERNET_TO_REAL_WORLD) {
        x = game_state->SavedRealWorldX;
        y = game_state->SavedRealWorldY;
        z = game_state->SavedRealWorldZ;
        facing_direction = game_state->SavedRealWorldFacingDirection;
        target_map_id = game_state->SavedRealWorldMapId;
    } else if (transition_type == MAP_GROUP_TRANSITION_TYPE_REAL_WORLD_TO_INTERNET) {
        x = game_state->SavedInternetX;
        y = game_state->SavedInternetY;
        z = game_state->SavedInternetZ;
        facing_direction = game_state->SavedInternetFacingDirection;
        target_map_id = game_state->SavedInternetMapId;
    } else {
        /* same-world warp: the (just copied) warp entry carries the destination */
        warp->WarpState = 2;
        x = warp->X;
        y = warp->Y;
        z = warp->Z;
        facing_direction = warp->FacingDirection;
        target_map_id = warp->MapId;
    }

    game_state->PlayerX = x;
    game_state->PlayerY = y;
    game_state->PlayerZ = z;
    game_state->FacingDirectionAfterWarp = facing_direction;

    u32 target_group = target_map_id & 0xFF;
    u32 target_number = (target_map_id >> 8) & 0xFF;

    /* entering a map restarts its subsystem and records where we came from;
     * skipping the subsystem reset leaves a white screen after the warp */
    game_state->SubsystemIndex = 0;
    game_state->LastMapNumber = game_state->MapNumber;
    u32 previous_group = game_state->MapGroup;
    result.old_last_map_group = game_state->LastMapGroup;
    game_state->LastMapGroup = previous_group;
    game_state->MapGroup = target_group;
    game_state->MapNumber = target_number;

    /* reset the warp animation state */
    S2001c04 *warp_state = toolkit->S2001c04_Ptr;
    warp_state->EncounterStepAccumulator = 0;
    warp_state->EncounterRollValue = 0;

    result.old_map_group = previous_group;
    result.player_z = z;
    result.target_map_id = target_map_id;
    return result;
}

/* map_triggerEnterMapOnWarp_8005C04() -> flags nz c v, r0-r3, preserves r4-r12/lr */
Next map_triggerEnterMapOnWarp_8005C04(void) {
    EnterMapOnWarpResult result = trigger_enter_map_on_warp(G(Toolkit, R10));
    R0 = 0;                                   /* final mov r0, #0 */
    R1 = result.old_map_group;                /* final r1: map group before the warp */
    R2 = result.old_last_map_group;           /* final r2: previous last map group */
    R3 = result.player_z;                     /* final r3: destination Z from .gotWarpInfo */
    /* lsr r7, r6, #8 leaves C = bit 7 of the target map id (V=0 from the cmps) */
    SET_FLAGS_CMP(0, 1 - ((result.target_map_id >> 7) & 1));
    /* the final movs r0, #0 leaves N clear and Z set */
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── subsystem_launchBBS ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_reqBBS_813E07C_result;
/* register form: generated wrapper: reqBBS_813E07C has no typed C interface yet */
static inline call_reqBBS_813E07C_result call_reqBBS_813E07C(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_813E07C);
    return (call_reqBBS_813E07C_result){ R2 };
}

void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A_subsystem_launchBBS(void) {
    copy_overworld_player_to_game_state();
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_subsystem_launchBBS;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_subsystem_launchBBS call_SetScreenFade_subsystem_launchBBS(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_subsystem_launchBBS){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Subsystem index that cbGameState_80050EC dispatches to gameState_runFrameAndTeardownOnFadeEnd_800555A. */
#define SUBSYSTEM_BBS 0x1C

/* Open a bulletin board: request the BBS, remember the current map group,
 * start the screen fade and switch the game state to the BBS subsystem. */
void launch_bbs(u32 bbs, Toolkit *toolkit) {
    call_reqBBS_813E07C(bbs);

    GameState *gameState = toolkit->GameStatePtr;
    ST16((uintptr_t)gameState + oGameState_LastMapGroup, gameState->MapId);

    call_updatePlayerGameState_800107A_subsystem_launchBBS();
    call_SetScreenFade_subsystem_launchBBS(0xC, 0x10);

    gameState->SubsystemIndex = SUBSYSTEM_BBS;
}

/* subsystem_launchBBS(r0 = BBS request argument, r10 = toolkit) */
Next subsystem_launchBBS(void) {
    launch_bbs(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── subsystem_launchReqBBS ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reqBBS_reset_gui_for_entry(u32 index);
/* generated wrapper: reqBBS_init_s_2005780 calls its typed function reqBBS_reset_gui_for_entry directly (C values, no guest registers) */
static inline void call_reqBBS_init_s_2005780(u32 index) {
    reqBBS_reset_gui_for_entry(index);
}

void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A_subsystem_launchReqBBS(void) {
    copy_overworld_player_to_game_state();
}

typedef struct { u32 fadeArg, fadeSlot, fadeParams, fadeState; bool c, v; } call_SetScreenFade_result_subsystem_launchReqBBS;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_subsystem_launchReqBBS call_SetScreenFade_subsystem_launchReqBBS(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_subsystem_launchReqBBS){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BBS_FADE_ID = 0xC,
    BBS_FADE_SPEED = 0x10,
    SUBSYSTEM_OVERWORLD_SCENE_STEP = 0x30
};

/* subsystem_launchReqBBS: switch to the BBS subsystem.
 * Resets the Request BBS GUI entry, remembers the current map group as the
 * last one (copied as 16 bits, like the original), saves the player's position
 * into the game state, starts a screen fade, then sets the subsystem index so
 * the overworld scene step runs.
 * Returns the value the screen fade call leaves in its second result slot. */
static u32 launch_req_bbs(u32 initArg) {
    call_reqBBS_init_s_2005780(initArg);

    GameState *state = eToolkit.GameStatePtr;
    *(u16 *)&state->LastMapGroup = *(u16 *)&state->MapGroup;

    call_updatePlayerGameState_800107A_subsystem_launchReqBBS();

    call_SetScreenFade_result_subsystem_launchReqBBS fade =
        call_SetScreenFade_subsystem_launchReqBBS(BBS_FADE_ID, BBS_FADE_SPEED);

    /* Trigger gamestate_runOverworldSceneStep_80055CE via cbGameState_80050EC. */
    state->SubsystemIndex = SUBSYSTEM_OVERWORLD_SCENE_STEP;

    return fade.fadeSlot;
}

/* subsystem_launchReqBBS(r0) -> r2; r3 is left by the callees,
 * r4-r7 are restored from the stack by the original's pop. */
Next subsystem_launchReqBBS(void) {
    R2 = launch_req_bbs(R0);
    RETURN_TO_CALLER();
}

/* ── subsystem_launchShop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_reqBBS_initRequestWorkArea_8046CC8_result;
/* register form: generated wrapper: reqBBS_initRequestWorkArea_8046CC8 has no typed C interface yet */
static inline call_reqBBS_initRequestWorkArea_8046CC8_result call_reqBBS_initRequestWorkArea_8046CC8(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_initRequestWorkArea_8046CC8);
    return (call_reqBBS_initRequestWorkArea_8046CC8_result){ R2 };
}

void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A(void) {
    copy_overworld_player_to_game_state();
}

typedef struct { u32 r2, r3, r5; bool c, v; } call_SetScreenFade_result_subsystem_launchShop;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_subsystem_launchShop call_SetScreenFade_subsystem_launchShop(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_subsystem_launchShop){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Switch to the shop subsystem. Remember the map group being left, fade the
 * screen out, and set the subsystem index so the scenario loop picks up the shop. */
void launch_shop(u32 request_arg, Toolkit *toolkit) {
    call_reqBBS_initRequestWorkArea_8046CC8(request_arg);

    GameState *game_state = toolkit->GameStatePtr;
    u16 map_group = game_state->MapId;
    ST16((uintptr_t)game_state + oGameState_LastMapGroup, map_group);

    call_updatePlayerGameState_800107A();
    call_SetScreenFade_subsystem_launchShop(0xC, 0x10);

    /* 0x20: subsystem index that triggers scenario_finalizeFrameOrRestart_8005642 */
    game_state->SubsystemIndex = 0x20;
}

/* subsystem_launchShop: r0 = request argument, r10 = toolkit pointer. No results. */
Next subsystem_launchShop(void) {
    launch_shop(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── subsystem_launchChipTrader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 LibraryChipsA, LibraryChipsB, Out2, LibraryChipsC, RequiredChips, Out5, Out6, Out7; } call_sub_8120A38_result;
/* register form: generated wrapper: sub_8120A38 has no typed C interface yet */
static inline call_sub_8120A38_result call_sub_8120A38(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_8120A38);
    return (call_sub_8120A38_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

void init_scene_chip_trader(u32 trader_arg, Toolkit *toolkit);
/* generated wrapper: submenu_initSceneChipTrader calls its typed function init_scene_chip_trader directly (C values, no guest registers) */
static inline void call_submenu_initSceneChipTrader(u32 trader_arg) {
    init_scene_chip_trader(trader_arg, G(Toolkit, A_eToolkit));
}

typedef struct { u32 Out1, Out2, Out3; bool CarryOut, OverflowOut; } call_SetScreenFade_result_subsystem_launchChipTrader;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_subsystem_launchChipTrader call_SetScreenFade_subsystem_launchChipTrader(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_subsystem_launchChipTrader){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the overworld player object that are carried over the warp. */
#define PLAYER_OBJECT_FACING 0x10
#define PLAYER_OBJECT_X      0x1C
#define PLAYER_OBJECT_Y      0x20
#define PLAYER_OBJECT_Z      0x24

enum {
    CHIP_TRADER_LAUNCHED = 0,
    CHIP_TRADER_TOO_FEW_CHIPS = 1,
    /* GameState subsystem that ticks the frame until the fade finishes */
    SUBSYSTEM_FADE_TRANSITION = 0x24,
    /* SetScreenFade fade id of the chip trader fade-out */
    SCREEN_FADE_CHIP_TRADER = 0xC,
    /* second SetScreenFade argument used with the chip trader fade-out (meaning not yet known) */
    SCREEN_FADE_CHIP_TRADER_ARG = 0x10
};

/* Open the chip trader if the player has at least `requiredChips` chips to offer.
 * libraryArgA..C are passed through to the chip library count.
 * Returns CHIP_TRADER_LAUNCHED, or CHIP_TRADER_TOO_FEW_CHIPS if nothing was started. */
static u32 launch_chip_trader(u32 requiredChips, u32 libraryArgA, u32 libraryArgB, u32 libraryArgC) {
    /* The chip count is split into three parts; their sum is the chips the player owns. */
    call_sub_8120A38_result count = call_sub_8120A38(requiredChips, libraryArgA, libraryArgB, libraryArgC);
    s32 availableChips = count.LibraryChipsA + count.LibraryChipsB + count.LibraryChipsC;

    if (availableChips < (s32)count.RequiredChips)
        return CHIP_TRADER_TOO_FEW_CHIPS;

    call_submenu_initSceneChipTrader(count.RequiredChips);

    /* Remember where the player stands and faces, to restore it afterwards. */
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    gameState->PlayerX = player->X;
    gameState->PlayerY = player->Y;
    gameState->PlayerZ = player->Z;
    gameState->FacingDirectionAfterWarp = player->FacingDirection;

    /* Fade out, then switch to the trader scene. */
    gameState->SubsystemIndex = SUBSYSTEM_FADE_TRANSITION;
    call_SetScreenFade_subsystem_launchChipTrader(SCREEN_FADE_CHIP_TRADER, SCREEN_FADE_CHIP_TRADER_ARG);
    return CHIP_TRADER_LAUNCHED;
}

/* subsystem_launchChipTrader(required chip count) -> flags NZ (Z set if launched) */
Next subsystem_launchChipTrader(void) {
    u32 savedR4 = R4;
    Chatbox *savedR5 = G(Chatbox, R5);
    u32 status = launch_chip_trader(R0, R5, R6, R7);
    R4 = savedR4;
    R5 = (u32)(uintptr_t)savedR5;
    R0 = status;
    SET_FLAGS_NZ(status);
    RETURN_TO_CALLER();
}

/* ── scene_resetAllStateForNewScene_8005D88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result_scene_resetAllStateForNewScene_8005D88;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_scene_resetAllStateForNewScene_8005D88 call_FreeAllObjectsOfSpecifiedTypes_scene_resetAllStateForNewScene_8005D88(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_scene_resetAllStateForNewScene_8005D88){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_scene_resetAllStateForNewScene_8005D88(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_scene_resetAllStateForNewScene_8005D88(void) {
    init_struct_2001010();
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_80385F0_result;
/* register form: generated wrapper: sub_80385F0 has no typed C interface yet */
static inline call_sub_80385F0_result call_sub_80385F0(void) {
    GUEST_CALL(sub_80385F0);
    return (call_sub_80385F0_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_RandomizeExtraToolkitPointers_result;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result call_RandomizeExtraToolkitPointers(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline void call_reloadCurNaviStatBoosts_813c3ac_scene_resetAllStateForNewScene_8005D88(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* Clear the scene-specific state and rebuild every subsystem for a new scene:
 * zero the game state's Ptr_20 slot, free the object types 0x25, then run the
 * graphics, effect, and toolkit setup steps in their original order. The last
 * step reloads the Navi stat boosts from the registers the earlier calls left. */
static void reset_all_state_for_new_scene(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->Ptr_20 = 0;

    call_FreeAllObjectsOfSpecifiedTypes_result_scene_resetAllStateForNewScene_8005D88 freed = call_FreeAllObjectsOfSpecifiedTypes_scene_resetAllStateForNewScene_8005D88(0x25);
    call_resetAllGraphicsState_8005F40();
    call_runSetupStepAndClearWorkArea_8005F6C();
    call_sprite_initBattleFadeGfxState_80027C4();
    call_zeroFill_80024A2_scene_resetAllStateForNewScene_8005D88();
    call_scenario_initEffectState_8003962();
    call_zeroFill_8003AB2_scene_resetAllStateForNewScene_8005D88();
    call_sub_80385F0();
    call_RandomizeExtraToolkitPointers_result toolkit = call_RandomizeExtraToolkitPointers();

    /* r9, r11 and r12 are not touched by the calls after FreeAllObjectsOfSpecifiedTypes,
     * so their values come from its result. r4-r7 come from the last setup step. */
    call_reloadCurNaviStatBoosts_813c3ac_scene_resetAllStateForNewScene_8005D88(toolkit.r4, toolkit.r5, toolkit.r6, toolkit.r7,
                                         freed.r9, freed.r11, freed.r12);
}

/* scene_resetAllStateForNewScene_8005D88(): takes no arguments and returns nothing. */
Next scene_resetAllStateForNewScene_8005D88(void) {
    reset_all_state_for_new_scene();
    RETURN_TO_CALLER();
}

/* ── battle_initFullSetup_8005DBE ── */
/* register form: calls FreeAllObjectsOfSpecifiedTypes outside this file, which has no typed C interface yet */
static void free_objects_of_type(u32 type_mask, u32 game_state) {
    R0 = type_mask;
    R5 = game_state;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
}

/* register form: calls resetAllGraphicsState_8005F40 outside this file, which has no typed C interface yet */
static void reset_all_graphics_state(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
}

/* register form: calls runSetupStepAndClearWorkArea_8005F6C outside this file, which has no typed C interface yet */
static void run_setup_step_and_clear_work_area(void) {
    GUEST_CALL(runSetupStepAndClearWorkArea_8005F6C);
}

/* register form: calls sprite_initBattleFadeGfxState_80027C4 outside this file, which has no typed C interface yet */
static void call_sub_80027C4_sub_8005DBE(void) {
    GUEST_CALL(sprite_initBattleFadeGfxState_80027C4);
}

/* register form: calls zeroFill_80024A2 outside this file, which has no typed C interface yet */
static void zero_fill_80024A2(void) {
    GUEST_CALL(zeroFill_80024A2);
}

/* register form: calls scenario_initEffectState_8003962 outside this file, which has no typed C interface yet */
static void scenario_init_effect_state(void) {
    GUEST_CALL(scenario_initEffectState_8003962);
}

/* register form: calls zeroFill_8003AB2 outside this file, which has no typed C interface yet */
static void zero_fill_8003AB2(void) {
    GUEST_CALL(zeroFill_8003AB2);
}

/* register form: calls battle_resetS200F348StateAndDispatch_803FB28 outside this file, which has no typed C interface yet */
static void call_sub_803FB28(void) {
    GUEST_CALL(battle_resetS200F348StateAndDispatch_803FB28);
}

/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
static void reload_cur_navi_stat_boosts(void) {
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* Full battle-entry setup sequence: clear the secondary game-state pointer,
 * free all objects of type 0x25, then run each subsystem's init step in order. */
static void battle_setup_sequence(Toolkit *toolkit) {
    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)toolkit + oToolkit_GameStatePtr));

    /* Clear the auxiliary state pointer so later code knows it is not yet built. */
    ST32((u32)(uintptr_t)game_state + oGameState_Ptr_20, 0);

    /* register form: save/restore R5 across the helper call; the original's
     * push {r4-r7,lr}/pop preserves R5 even though FreeAllObjectsOfSpecifiedTypes
     * may leave it at a different value. */
    u32 saved_r5 = R5;
    free_objects_of_type(0x25, (u32)(uintptr_t)game_state);
    R5 = saved_r5;

    reset_all_graphics_state();
    run_setup_step_and_clear_work_area();
    call_sub_80027C4_sub_8005DBE();
    zero_fill_80024A2();
    scenario_init_effect_state();
    zero_fill_8003AB2();
    call_sub_803FB28();
    reload_cur_navi_stat_boosts();
}

/* battle_initFullSetup_8005DBE(r10 = toolkit) -> preserves r4-r12 */
Next battle_initFullSetup_8005DBE(void) {
    battle_setup_sequence(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── clear_gameStateForNewScene ── */
/* Typed functions of the game code, defined elsewhere, called directly. */
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
void init_battle_fade_gfx_state(void);
void zero_fill_struct200a6a0(void);
void init_effect_state(void);
void init_struct_2001010(void);
void clear_state_and_advance(Toolkit *toolkit);

/* generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet.
 * Its outputs are the work values the object walk leaves; only the last three are read. */
typedef struct { u32 walk_2, walk_3, walk_4, walk_5, walk_6, walk_7, walk_8, walk_9, walk_10, walk_11, walk_12; } call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 object_types, u32 arg_a, u32 game_state_addr, u32 arg_b, u32 arg_c) {
    R0 = object_types;
    R4 = arg_a;
    R5 = game_state_addr;
    R6 = arg_b;
    R7 = arg_c;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* generated wrapper: zeroFill_8003AB2 has no typed C interface yet; it keeps the work values
 * that the last fill leaves behind (only fill_4 to fill_7 are read). */
typedef struct { u32 fill_2, fill_3, fill_4, fill_5, fill_6, fill_7; } call_zeroFill_8003AB2_result;
/* register form: generated wrapper: zeroFill_8003AB2 runs its typed function init_struct_2001010 directly (the adapter's statements, no GUEST_CALL) */
static inline call_zeroFill_8003AB2_result call_zeroFill_8003AB2(void) {
    init_struct_2001010();
    return (call_zeroFill_8003AB2_result){ R2, R3, R4, R5, R6, R7 };
}

/* generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet; its
 * outputs are not used here. Its call leaves the final value of r2 behind, which the entry
 * hands back to its caller. */
typedef struct { u32 out_1, out_2, out_3, out_8, out_9, out_10, out_11, out_12; bool c, v; } call_reloadCurNaviStatBoosts_813c3ac_result;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result call_reloadCurNaviStatBoosts_813c3ac(u32 fill_4, u32 fill_5, u32 fill_6, u32 fill_7, u32 walk_9, u32 walk_11, u32 walk_12) {
    R4 = fill_4;
    R5 = fill_5;
    R6 = fill_6;
    R7 = fill_7;
    R9 = walk_9;
    R11 = walk_11;
    R12 = walk_12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object types to free on a scene change (bit mask passed to FreeAllObjectsOfSpecifiedTypes). */
#define NEW_SCENE_FREED_OBJECT_TYPES 0x25

/* Wipe the per-scene state before a new scene starts: free the scene's objects, reset the
 * graphics, effect and work areas, then reload the current navi's stat boosts.
 * The three caller values are passed through to the object-freeing routine. The value
 * left in r2 is the one the last callee (the navi reload) produces, so it is not set here. */
static void reset_state_for_new_scene(u32 caller_arg_a, u32 caller_arg_b, u32 caller_arg_c) {
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->Ptr_20 = 0;

    call_FreeAllObjectsOfSpecifiedTypes_result freed =
        call_FreeAllObjectsOfSpecifiedTypes(NEW_SCENE_FREED_OBJECT_TYPES, caller_arg_a,
                                            (uintptr_t)game_state, caller_arg_b, caller_arg_c);

    reset_all_graphics_state_resetAllGraphicsState_8005F40();
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
    init_battle_fade_gfx_state();
    zero_fill_struct200a6a0();
    init_effect_state();
    call_zeroFill_8003AB2_result work = call_zeroFill_8003AB2();
    clear_state_and_advance(&eToolkit);

    /* The last fill's values and the object walk's leftover values are the inputs of the navi reload. */
    call_reloadCurNaviStatBoosts_813c3ac(work.fill_4, work.fill_5, work.fill_6, work.fill_7,
                                         freed.walk_9, freed.walk_11, freed.walk_12);
}

Next clear_gameStateForNewScene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reset_state_for_new_scene(saved_r4, saved_r6, saved_r7);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── init_resetGameState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 tmp_a, tmp_b, keep_a, keep_b, keep_c, keep_d, tmp_c, ctx_a, toolkit_ptr, ctx_b, ctx_c; } call_FreeAllObjectsOfSpecifiedTypes_result_init_resetGameState;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_init_resetGameState call_FreeAllObjectsOfSpecifiedTypes_init_resetGameState(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_init_resetGameState){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline u32 call_resetAllGraphicsState_8005F40_init_resetGameState(void) {
    return reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_init_resetGameState(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_init_resetGameState(void) {
    init_battle_fade_gfx_state();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2_init_resetGameState(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_init_resetGameState(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_init_resetGameState(void) {
    init_struct_2001010();
}

typedef struct { u32 tmp_a, keep_a, keep_b, keep_c, keep_d; } call_sub_8038A9C_result;
/* register form: generated wrapper: title_checkIconsAndAdvanceState_8038A9C has no typed C interface yet */
static inline call_sub_8038A9C_result call_sub_8038A9C(void) {
    GUEST_CALL(title_checkIconsAndAdvanceState_8038A9C);
    return (call_sub_8038A9C_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 out_a, aux_value, out_c, out_d, ctx_a, toolkit_ptr, ctx_b, ctx_c; bool c, v; } call_reloadCurNaviStatBoosts_813c3ac_result_init_resetGameState;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_init_resetGameState call_reloadCurNaviStatBoosts_813c3ac_init_resetGameState(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_init_resetGameState){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object types freed on a game reset (bit mask for FreeAllObjectsOfSpecifiedTypes). */
#define RESET_FREED_OBJECT_TYPES 0x25

/* Reset the game state: free map/battle objects, reinitialise graphics, sprites,
 * effects and work areas, then reapply the current navi's stat boosts.
 * The pass-through values are only handed on to the object-freeing routine.
 * Returns the auxiliary value the stat-boost reload leaves behind. */
static u32 reset_game_state(u32 pass_through_a, u32 pass_through_b, u32 pass_through_c) {
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->Ptr_20 = 0;

    call_FreeAllObjectsOfSpecifiedTypes_result_init_resetGameState freed =
        call_FreeAllObjectsOfSpecifiedTypes_init_resetGameState(RESET_FREED_OBJECT_TYPES, pass_through_a, (uintptr_t)gameState, pass_through_b, pass_through_c);

    call_resetAllGraphicsState_8005F40_init_resetGameState();
    call_runSetupStepAndClearWorkArea_8005F6C_init_resetGameState();
    call_sprite_initBattleFadeGfxState_80027C4_init_resetGameState();
    call_zeroFill_80024A2_init_resetGameState();
    call_scenario_initEffectState_8003962_init_resetGameState();
    call_zeroFill_8003AB2_init_resetGameState();
    call_sub_8038A9C_result last = call_sub_8038A9C();

    /* The kept values are as the last reset step left them; the context values come from the object free. */
    call_reloadCurNaviStatBoosts_813c3ac_result_init_resetGameState reloaded =
        call_reloadCurNaviStatBoosts_813c3ac_init_resetGameState(last.keep_a, last.keep_b, last.keep_c, last.keep_d,
                                         freed.ctx_a, freed.ctx_b, freed.ctx_c);
    return reloaded.aux_value;
}

Next init_resetGameState(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    u32 auxValue = reset_game_state(savedR4, savedR6, savedR7);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    R2 = auxValue;
    RETURN_TO_CALLER();
}

/* ── dead_8005E54 ── */
/*
 * dead_8005E54: Resets the scene: clears a game state pointer, frees objects of type 0x25, resets graphics and
 * work memory, and tops up PET navi HP. It looks like a full reset routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08005E54-08005E86
 * THUMB, bn6f asm00_1.s:6309). Contract: inputs r4 r6 r7 r9 r10 r11 r12 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_8005E54_typed) */
static Next L_dead_8005E54(void) {
#define SAVE do { R0 = r0; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08005E54: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08005E56: mov r5, r10 */
    r5 = r10;
    /* 08005E58: ldr r5, [r5,#oToolkit_GameStatePtr] */
    r5 = LD32(r5 + oToolkit_GameStatePtr);
    /* 08005E5A: mov r0, #0 */
    r0 = 0;
    /* 08005E5C: str r0, [r5,#oGameState_Ptr_20] */
    ST32(r5 + oGameState_Ptr_20, r0);
    /* 08005E5E: mov r0, #0x25 */
    r0 = 0x25;
    /* 08005E60: bl FreeAllObjectsOfSpecifiedTypes */
    { R0 = r0; R5 = r5; SYNC_SNAP(R4, R6, R7) LR = (u32)0x8005E64 | 1u; CALL_LEAF(FreeAllObjectsOfSpecifiedTypes, 0x8005E64); SYNC_CHECK(0x8005E64, R4, R6, R7); r10 = R10; lr = LR; RET_ASSERT(0x8005E64); }
    /* 08005E64: bl resetAllGraphicsState_8005F40 */
    {  SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E68 | 1u; CALL_LEAF(resetAllGraphicsState_8005F40, 0x8005E68); SYNC_CHECK(0x8005E68, R4, R5, R6, R7, R10); lr = LR; RET_ASSERT(0x8005E68); }
    /* 08005E68: bl runSetupStepAndClearWorkArea_8005F6C */
    {  SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E6C | 1u; CALL_LEAF(runSetupStepAndClearWorkArea_8005F6C, 0x8005E6C); SYNC_CHECK(0x8005E6C, R4, R5, R6, R7, R10); lr = LR; RET_ASSERT(0x8005E6C); }
    /* 08005E6C: bl sprite_initBattleFadeGfxState_80027C4 */
    {  SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E70 | 1u; CALL_LEAF(sprite_initBattleFadeGfxState_80027C4, 0x8005E70); SYNC_CHECK(0x8005E70, R4, R5, R6, R7, R10); lr = LR; RET_ASSERT(0x8005E70); }
    /* 08005E70: bl zeroFill_80024A2 */
    {  SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E74 | 1u; CALL_LEAF(zeroFill_80024A2, 0x8005E74); SYNC_CHECK(0x8005E74, R4, R5, R6, R7, R10); lr = LR; RET_ASSERT(0x8005E74); }
    /* 08005E74: bl scenario_initEffectState_8003962 */
    {  SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E78 | 1u; CALL_LEAF(scenario_initEffectState_8003962, 0x8005E78); SYNC_CHECK(0x8005E78, R4, R5, R6, R7, R10); lr = LR; RET_ASSERT(0x8005E78); }
    /* 08005E78: bl zeroFill_8003AB2 */
    {  SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E7C | 1u; CALL_LEAF(zeroFill_8003AB2, 0x8005E7C); SYNC_CHECK(0x8005E7C, R4, R5, R6, R7, R10); lr = LR; RET_ASSERT(0x8005E7C); }
    /* 08005E7C: bl call_803D1AC // () -> void */
    {  SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E80 | 1u; CALL_LEAF(call_803D1AC, 0x8005E80); SYNC_CHECK(0x8005E80, R4, R5, R6, R7, R10); lr = LR; RET_ASSERT(0x8005E80); }
    /* 08005E80: bl reloadCurNaviStatBoosts_813c3ac */
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8005E84 | 1u; CALL_LEAF(reloadCurNaviStatBoosts_813c3ac, 0x8005E84); SYNC_CHECK(0x8005E84, R4, R5, R6, R7); r0 = R0; r10 = R10; lr = LR; if (__builtin_expect(cpu.ret != (u32)0x8005E84, 0)) {  RET_MISMATCH(0x8005E84); } }
    /* 08005E84: pop {r4-r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      r6 = LD32(a + 8);
      r7 = LD32(a + 12);
      u32 t = LD32(a + 16);
      SP = a + 20;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r4, r6,
 * r7, r9, r11, r12, and LR is kept as GUEST_CALL keeps it
 */
static void dead_8005E54_typed(u32 a4, u32 a6, u32 a7, u32 a9, u32 a11, u32 a12) {
    R4 = a4;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_dead_8005E54);
    LR = return_address;
}

/*
 * dead_8005E54(r4 = a4, r6 = a6, r7 = a7, r9 = a9, r11 = a11, r12 = a12) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next dead_8005E54(void) {
    dead_8005E54_typed(R4, R6, R7, R9, R11, R12);
    return DONE;
}

/* ── ow_startWarpTransition ── */
/*
 * ow_startWarpTransition: Begins a warp: remembers the previous map group and player position, fades the
 * screen, and switches the game to the warp subsystem.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08005E86-08005EA2
 * THUMB, bn6f asm00_1.s:6332). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_startWarpTransition_typed) */
static Next L_ow_startWarpTransition(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08005E86: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08005E88: mov r5, r10 */
    r5 = r10;
    /* 08005E8A: ldr r5, [r5,#oToolkit_GameStatePtr] */
    r5 = LD32(r5 + oToolkit_GameStatePtr);
    /* 08005E8C: ldrh r0, [r5,#oGameState_MapGroup] */
    r0 = LD16(r5 + oGameState_MapGroup);
    /* 08005E8E: strh r0, [r5,#oGameState_LastMapGroup] */
    ST16(r5 + oGameState_LastMapGroup, r0);
    /* 08005E90: bl updatePlayerGameState_800107A // () -> void */
    {  SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E94 | 1u; CALL_LEAF(updatePlayerGameState_800107A, 0x8005E94); SYNC_CHECK(0x8005E94, R4, R5, R6, R7, R10); lr = LR; RET_ASSERT(0x8005E94); }
    /* 08005E94: mov r0, #0xc */
    r0 = 0xC;
    /* 08005E96: mov r1, #0x10 */
    r1 = 0x10;
    /* 08005E98: bl SetScreenFade // (int a1, int a2) -> void */
    { R0 = r0; R1 = r1; R5 = r5; SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x8005E9C | 1u; CALL_LEAF(SetScreenFade, 0x8005E9C); SYNC_CHECK(0x8005E9C, R4, R6, R7, R10); lr = LR; RET_ASSERT(0x8005E9C); }
    /* 08005E9C: mov r0, #0x28 */
    r0 = 0x28;
    /* 08005E9E: strb r0, [r5,#oGameState_SubsystemIndex] */
    ST8(r5, r0);
    /* 08005EA0: pop {r4-r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      r6 = LD32(a + 8);
      r7 = LD32(a + 12);
      u32 t = LD32(a + 16);
      SP = a + 20;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void ow_startWarpTransition_typed(void) {
    u32 return_address = LR;
    run(L_ow_startWarpTransition);
    LR = return_address;
}

/*
 * ow_startWarpTransition() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ow_startWarpTransition(void) {
    ow_startWarpTransition_typed();
    return DONE;
}

/* ── startMapTransition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A_startMapTransition(void) {
    copy_overworld_player_to_game_state();
}

typedef struct { u32 r2, r3, r5; bool c, v; } call_SetScreenFade_result_startMapTransition;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_startMapTransition call_SetScreenFade_startMapTransition(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_startMapTransition){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Begin a map change: remember the map being left, start the screen fade,
 * and switch the game state to the pet scene. Returns the registers
 * SetScreenFade left behind (r2, r3), and the caller's r5, which the original
 * restores from the stack. */
typedef struct {
    u32 r2, r3, r5;
} MapTransitionRegs;

static MapTransitionRegs begin_map_transition(u32 callerR5) {
    GameState *gameState = eToolkit.GameStatePtr;

    /* Remember the map we are leaving. */
    ST16((u32)(uintptr_t)gameState + oGameState_LastMapGroup, gameState->MapId);

    call_updatePlayerGameState_800107A_startMapTransition();

    call_SetScreenFade_result_startMapTransition fade = call_SetScreenFade_startMapTransition(0xC, 0x10);

    /* Switch the game state to the pet scene once the fade completes.
     * The store goes through the game state pointer loaded at entry. */
    gameState->SubsystemIndex = 0x2C;

    /* The original pops r5 back from the stack, so the caller's r5 is returned. */
    MapTransitionRegs regs = { fade.r2, fade.r3, callerR5 };
    return regs;
}

/* startMapTransition: 08005EA2 THUMB
 * inputs: r10 lr; outputs: c v r1 r2 r3 r4 r5 r6 r7 lr; clobbers: nz r0 */
Next startMapTransition(void) {
    MapTransitionRegs regs = begin_map_transition(R5);
    R2 = regs.r2;
    R3 = regs.r3;
    R5 = regs.r5;
    R1 = 0x2C;
    SET_FLAGS_NZ(R1);   /* the final MOVS sets N and Z only; C and V stay from SetScreenFade */
    RETURN_TO_CALLER();
}

/* ── subsystem_launchMail ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void flag_submenu_after_pet_prepare(u32 mark_pending);
/* generated wrapper: pet_markSubmenuPendingOnReturn_8127990 calls its typed function flag_submenu_after_pet_prepare directly (C values, no guest registers) */
static inline void call_sub_8127990(u32 r0) {
    flag_submenu_after_pet_prepare(r0);
}

typedef struct { u32 leftover_first, leftover_second, leftover_third; bool c, v; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Local names for this hand-off, taken from what the function does with each value */
enum {
    MAIL_SUBSYSTEM_INDEX = 0x34,  /* GameState subsystem that runs the mail scene */
    MAIL_OPEN_FADE_ID = 0xC,      /* which screen fade to start when opening mail */
    MAIL_OPEN_FADE_SPEED = 0x10   /* second argument of SetScreenFade for that fade */
};

/* subsystem_launchMail (0x08005EC0): copies the overworld player's position and
 * facing into the game state, requests the mail subsystem, and starts a fade.
 * The redraw request is passed through to the PET menu preparation. */
static void launch_mail(u32 redraw_request) {
    GameState *game_state;
    OWPlayerObject *player;

    call_sub_8127990(redraw_request);

    game_state = eToolkit.GameStatePtr;
    player = game_state->OverworldPlayerObjectPtr;

    /* Copy the player's position and facing so the mail scene starts where the player stands */
    game_state->PlayerX = player->X;
    game_state->PlayerY = player->Y;
    game_state->PlayerZ = player->Z;
    game_state->FacingDirectionAfterWarp = player->FacingDirection;

    /* Select the mail subsystem (handled by mainState_runFrame_8005814 via cbGameState_80050EC) */
    game_state->SubsystemIndex = MAIL_SUBSYSTEM_INDEX;

    /* Start the screen fade; the return values are not needed here */
    call_SetScreenFade(MAIL_OPEN_FADE_ID, MAIL_OPEN_FADE_SPEED);
}

/* subsystem_launchMail: r0 = argument for pet_markSubmenuPendingOnReturn_8127990, r10 = toolkit pointer.
 * Outputs: none computed here; r2/r3 are left by the callees, r4/r5 are preserved, r0 = 0. */
Next subsystem_launchMail(void) {
    launch_mail(R0);
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── warp_ArmPendingTransition_8005EEC ── */
enum { WARP_STATE_PENDING = 1 };

/* Arm a map warp and convert the target index to one-based numbering. */
void arm_pending_transition(u32 warp_data_ptr, u32 map_index,
                            u32 transition_type) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;

    warp->WarpState = WARP_STATE_PENDING;
    warp->WarpIndex = map_index + 1;
    warp->WarpDataPtr = warp_data_ptr;
    warp->MapGroupTransitionType = transition_type;
}

Next warp_ArmPendingTransition_8005EEC(void) {
    arm_pending_transition(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── warp_setSubsystemIndexTo0x10AndOthers_8005f00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void arm_pending_transition(u32 warp_data_ptr, u32 map_index, u32 transition_type);
/* generated wrapper: warp_ArmPendingTransition_8005EEC calls its typed function arm_pending_transition directly (C values, no guest registers) */
static inline void call_warp_ArmPendingTransition_8005EEC(u32 warp_data_ptr, u32 map_index, u32 transition_type) {
    arm_pending_transition(warp_data_ptr, map_index, transition_type);
}

typedef struct { u32 countdown_value; } call_timer_tickCountdownTable_8035738_result;
/* register form: generated wrapper: timer_tickCountdownTable_8035738 has no typed C interface yet */
static inline call_timer_tickCountdownTable_8035738_result call_timer_tickCountdownTable_8035738(void) {
    GUEST_CALL(timer_tickCountdownTable_8035738);
    return (call_timer_tickCountdownTable_8035738_result){ R3 };
}

enum {
    SUBSYSTEM_INDEX_WARP = 0x10
};

/* warp_setSubsystemIndexTo0x10AndOthers_8005f00
 * Arms the pending warp transition, switches the game state to the warp subsystem,
 * then ticks the countdown table.
 * Returns the map index the arming call leaves behind (it is passed through unchanged). */
static u32 arm_pending_warp_and_enter_warp_subsystem(u32 warp_data_ptr, u32 map_index, u32 transition_type) {
    call_warp_ArmPendingTransition_8005EEC(warp_data_ptr, map_index, transition_type);
    eToolkit.GameStatePtr->SubsystemIndex = SUBSYSTEM_INDEX_WARP;
    call_timer_tickCountdownTable_8035738();
    return map_index;
}

/* warp_setSubsystemIndexTo0x10AndOthers_8005f00: r0 r1 r2 -> r1 (r3 from callee) */
Next warp_setSubsystemIndexTo0x10AndOthers_8005f00(void) {
    R1 = arm_pending_warp_and_enter_warp_subsystem(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── warp_setSubsystemIndexTo0x14AndOthers_8005f14 ── */
/* Subsystem index the main loop switches to for the warp (summary: subsystem 0x14). */
enum { SUBSYSTEM_INDEX_WARP_warp_setSubsystemIndexTo0x14AndOthers_8005f14 = 0x14 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void arm_pending_transition(u32 warp_data_ptr, u32 map_index, u32 transition_type);
/* generated wrapper: warp_ArmPendingTransition_8005EEC calls its typed function arm_pending_transition directly (C values, no guest registers) */
static inline u32 call_warp_ArmPendingTransition_8005EEC_warp_setSubsystemIndexTo0x14AndOthers_8005f14(u32 warp_data_ptr, u32 map_index, u32 transition_type) {
    arm_pending_transition(warp_data_ptr, map_index, transition_type);
    return map_index;
}

typedef struct { u32 tick_result; } call_timer_tickCountdownTable_8035738_result_warp_setSubsystemIndexTo0x14AndOthers_8005f14;
/* register form: generated wrapper: timer_tickCountdownTable_8035738 has no typed C interface yet */
static inline call_timer_tickCountdownTable_8035738_result_warp_setSubsystemIndexTo0x14AndOthers_8005f14 call_timer_tickCountdownTable_8035738_warp_setSubsystemIndexTo0x14AndOthers_8005f14(void) {
    GUEST_CALL(timer_tickCountdownTable_8035738);
    return (call_timer_tickCountdownTable_8035738_result_warp_setSubsystemIndexTo0x14AndOthers_8005f14){ R3 };
}

/* Arm the pending warp transition, then set the game's subsystem index to the warp
 * subsystem and tick the countdown table. Returns the map index the arm call left
 * behind (the original leaves r1 as the callee sets it). */
static u32 arm_warp_and_set_subsystem_0x14(u32 warp_data_ptr, u32 map_index, u32 transition_type) {
    u32 armed =
        call_warp_ArmPendingTransition_8005EEC_warp_setSubsystemIndexTo0x14AndOthers_8005f14(warp_data_ptr, map_index, transition_type);

    /* Read the game state after arming, as the original does. */
    eToolkit.GameStatePtr->SubsystemIndex = SUBSYSTEM_INDEX_WARP_warp_setSubsystemIndexTo0x14AndOthers_8005f14;

    /* The tick's r3 result stays in r3 for the caller, so it is not returned here. */
    call_timer_tickCountdownTable_8035738_warp_setSubsystemIndexTo0x14AndOthers_8005f14();

    return armed;
}

/* warp_setSubsystemIndexTo0x14AndOthers_8005f14: r0 r1 r2 -> r1 r3 */
Next warp_setSubsystemIndexTo0x14AndOthers_8005f14(void) {
    R1 = arm_warp_and_set_subsystem_0x14(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── warp_LoadCurrentAndReadUnk10_8005F28 ── */
/* Returns the WarpState byte of the current warp object.
 * Reads Toolkit->Warp2011bb0_Ptr, then its WarpState byte. */
u32 read_warp_state(void) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    return warp->WarpState;
}

/* warp_LoadCurrentAndReadUnk10_8005F28() -> flags from comparing the current WarpState with 0 */
Next warp_LoadCurrentAndReadUnk10_8005F28(void) {
    u32 warp_state = read_warp_state();
    SET_FLAGS_CMP(warp_state, 0);
    RETURN_TO_CALLER();
}

/* ── warp_getCurrentWarpEntry_8005f32 ── */
/* Current warp entry from the toolkit's warp state.
 * warpData:      pointer to the warp data table
 * warpIndex:     current warp index minus 1 (wraps like the 32-bit subtract)
 * transitionType: map group transition type, zero-extended */
typedef struct {
    u32 warpData;
    u32 warpIndex;
    u32 transitionType;
} WarpEntry;

static WarpEntry get_current_warp_entry(void) {
    WarpEntry entry;
    Warp2011bb0 *warpState = eToolkit.Warp2011bb0_Ptr;

    entry.warpData = warpState->WarpDataPtr;
    entry.warpIndex = warpState->WarpIndex - 1;
    entry.transitionType = warpState->MapGroupTransitionType;
    return entry;
}

/* warp_getCurrentWarpEntry_8005f32(toolkit = A_eToolkit) -> r0 r1 r2 */
Next warp_getCurrentWarpEntry_8005f32(void) {
    WarpEntry entry = get_current_warp_entry();

    R0 = entry.warpData;
    R1 = entry.warpIndex;
    R2 = entry.transitionType;
    RETURN_TO_CALLER();
}

/* ── resetAllGraphicsState_8005F40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
}

u32 install_dummy_bg_scroll_callbacks(void);
/* generated wrapper: SetDummyBGScrollCallbacks calls its typed function install_dummy_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetDummyBGScrollCallbacks(void) {
    install_dummy_bg_scroll_callbacks();
}

void clear_egfx_anim_states(void);
/* generated wrapper: zeroFill_e20094C0 calls its typed function clear_egfx_anim_states directly (C values, no guest registers) */
static inline void call_zeroFill_e20094C0(void) {
    clear_egfx_anim_states();
}

void clear_ePalette20097a0(void);
/* generated wrapper: palette_clearEPalette20097a0_80023A8 calls its typed function clear_ePalette20097a0 directly (C values, no guest registers) */
static inline void call_palette_clearEPalette20097a0_80023A8(void) {
    clear_ePalette20097a0();
}

u32 zero_fill_toolkit_buffer(Toolkit *toolkit);
/* generated wrapper: zeroFill_e2009740 calls its typed function zero_fill_toolkit_buffer directly and returns its value (C values, no guest registers) */
static inline u32 call_zeroFill_e2009740(void) {
    return zero_fill_toolkit_buffer(&eToolkit);
}

void zero_fill_unk200f3a0_block(Toolkit *toolkit);
/* generated wrapper: zeroFill_e200F3A0 calls its typed function zero_fill_unk200f3a0_block directly (C values, no guest registers) */
static inline void call_zeroFill_e200F3A0(void) {
    zero_fill_unk200f3a0_block(&eToolkit);
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2(void) {
    zero_fill_struct200a6a0();
}

void clear_render_info(u32 toolkit);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788(void) {
    clear_render_info(A_eToolkit);
}

void clear_render_mosaic_size(Toolkit *toolkit);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0(void) {
    clear_render_mosaic_size(&eToolkit);
}

/* Reset every graphics subsystem in the order the original does.
 * Returns the value the toolkit buffer reset produced; the callers
 * registers r4-r7 are left alone by every step. */
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void) {
    call_zeroFillVRAM();
    call_ZeroFill_byte_3001960();
    call_SetDummyBGScrollCallbacks();
    call_zeroFill_e20094C0();
    call_palette_clearEPalette20097a0_80023A8();
    u32 toolkit_buffer_result = call_zeroFill_e2009740();
    call_zeroFill_e200F3A0();
    call_zeroFill_80024A2();
    call_renderInfo_8001788();
    call_renderInfo_80017A0();
    return toolkit_buffer_result;
}

/* resetAllGraphicsState_8005F40: 08005F40-08005F6C THUMB */
Next resetAllGraphicsState_8005F40(void) {
    R2 = reset_all_graphics_state_resetAllGraphicsState_8005F40();
    RETURN_TO_CALLER();
}

/* ── runSetupStepAndClearWorkArea_8005F6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_screen_init_sprite_pool(u32 table_index);
/* generated wrapper: start_screen_resetSpritePoolFromTable0_802FDB0 calls its typed function start_screen_init_sprite_pool directly (C values, no guest registers) */
static inline void call_sub_802FDB0(void) {
    start_screen_init_sprite_pool(0);
}

void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C(void) {
    clear_work_buffers();
}

/* runSetupStepAndClearWorkArea_8005F6C: 08005F6C-08005F78 THUMB, bn6f asm00_1.s:6459
 * Runs the setup step, then clears the work area. Callers rely on the registers
 * the two callees leave behind; r4-r7 are restored to their entry values. */
void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void) {
    call_sub_802FDB0();
    call_cleareMemory_802FF2C();
}

/* runSetupStepAndClearWorkArea_8005F6C: no arguments; returns to the caller */
Next runSetupStepAndClearWorkArea_8005F6C(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
    RETURN_TO_CALLER();
}

/* ── sub_8005F78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C_sub_8005F78(void) {
    clear_work_buffers();
}

/* start_screen_resetSpritePoolFromTable1_802FDB4 has no generated wrapper and no A_ macro, so call it through its
 * code address (THUMB entry 0x0802FDB4). It takes no arguments and its results are unused. */
static void call_loc_802FDB4(void) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(0x0802FDB4);
}

/* Runs the setup routine at start_screen_resetSpritePoolFromTable1_802FDB4, then clears memory with cleareMemory_802FF2C.
 * The original's pop restores r4-r7 to their entry values, which the calls preserve,
 * so nothing is written back. */
static void run_sub_8005F78(void) {
    call_loc_802FDB4();
    call_cleareMemory_802FF2C_sub_8005F78();
}

/* sub_8005F78: no results. Outputs r5-r7 are left unchanged; lr and the flags are clobbered. */
Next sub_8005F78(void) {
    run_sub_8005F78();
    RETURN_TO_CALLER();
}

/* ── resetGameStateToOpening_8005F84 ── */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_set_lcd_render_info(u16 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

Sub809F68C_Result clear_npc_busy_flags(void);
/* generated wrapper: npc_clearAllBusyFlags_809F68C calls its typed function clear_npc_busy_flags directly (C values, no guest registers) */
static inline void call_sub_809F68C(void) {
    clear_npc_busy_flags();
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible(&eToolkit);
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_clear_chatbox_flag_block(u32 flag_bits) {
    clear_eflags_bits(flag_bits);
}

/* Tear the current scene down and send the game back to its opening state:
 * restore the LCD render defaults, release the effect/chatbox state, clear
 * the 0x40 chatbox event-flag block, then rewind the main jumptable to step 4
 * and reset the game state to kind 0, phase 8.
 *
 * Returns the phase byte (8) written last, which the original leaves in r1
 * on exit. r2/r3 and the c/v flags the caller sees are whatever
 * chatbox_clear_eFlags2009F38 (the last callee) left behind, exactly as in
 * the original; r4-r7 are untouched. */
u32 reset_to_opening_state(Toolkit *toolkit) {
    call_set_lcd_render_info(0x40);
    call_sub_809F68C();
    call_chatbox_8040818();
    call_clear_chatbox_flag_block(0x40);

    /* Main jumptable back to step 4. */
    u8 *jumptable_index_ptr = G(u8, toolkit->MainJumptableIndexPtr);
    *jumptable_index_ptr = 4;

    /* Game state back to kind 0, phase 8. */
    GameState *game_state_ptr = toolkit->GameStatePtr;
    game_state_ptr->SubsystemIndex = 0;
    game_state_ptr->EnterMapFadeParam1 = 8;
    return 8;
}

/* resetGameStateToOpening_8005F84(r10 = toolkit) -> r1 = 8; r2 r3 c v left behind by
 * chatbox_clear_eFlags2009F38; r4-r7 preserved. */
Next resetGameStateToOpening_8005F84(void) {
    R1 = reset_to_opening_state(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── SetScreenFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_screenFade_StopAndFreePalettes_8006330_result_SetScreenFade;
/* register form: generated wrapper: screenFade_StopAndFreePalettes_8006330 has no typed C interface yet */
static inline call_screenFade_StopAndFreePalettes_8006330_result_SetScreenFade call_screenFade_StopAndFreePalettes_8006330_SetScreenFade(u32 r0) {
    R0 = r0;
    GUEST_CALL(screenFade_StopAndFreePalettes_8006330);
    return (call_screenFade_StopAndFreePalettes_8006330_result_SetScreenFade){ R5 };
}

/* SetScreenFade (bn6f 0x08006270) and its shared body at loc_8006276.
 *
 * eScreenFade holds two 0x20-byte fade records; slotOffset (0 or 0x20) picks one.
 * fadeIndex selects a 4-byte entry of the table at A_off_8006040. */

typedef struct {
    u32 r0, r1, r2; SubMenu *r5;
    u32 flagLhs, flagRhs;   /* the flags left behind are those of CMP(flagLhs, flagRhs) */
} ScreenFadeResult;

static ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2,
                                        SubMenu *callerR5, u32 slotOffset) {
    ScreenFadeResult out;
    out.r5 = callerR5;          /* pop {r5,pc} restores r5 on every path */

    if (fadeIndex == 0xFF) {    /* 0xFF: no fade requested, change nothing */
        out.r0 = fadeIndex;
        out.r1 = timer;
        out.r2 = callerR2;
        out.flagLhs = 0xFF;     /* flags of cmp r0, #0xFF */
        out.flagRhs = 0xFF;
        return out;
    }

    ScreenFade *fadeRecord = G(ScreenFade, A_eScreenFade + slotOffset);
    u32 params = A_off_8006040 + (fadeIndex << 2);

    call_screenFade_StopAndFreePalettes_8006330_SetScreenFade(slotOffset);

    ST8((uintptr_t)fadeRecord + 1, fadeIndex);
    ST32((uintptr_t)fadeRecord + 0x10, LD32(params + oFadeParams_Ptr_00));
    ST32((uintptr_t)fadeRecord + 0x14, LD32(params + oFadeParams_Ptr_04));
    ST16((uintptr_t)fadeRecord + 0x18, LD8(params + oFadeParams_Unk_0c));
    ST16((uintptr_t)fadeRecord + 0x1C, LD8(params + oFadeParams_Unk_0d));
    ST16((uintptr_t)fadeRecord + 0x08, LD8(params + oFadeParams_Unk_0e));
    ST16((uintptr_t)fadeRecord + 0x0A, LD8(params + oFadeParams_Unk_0f) << 4);
    ST8(fadeRecord + 0, 1);
    fadeRecord->ActiveFlag = 1;
    ST8((uintptr_t)fadeRecord + 2, 0);

    /* A timer of 0xFF is bumped to 0x100 so it never reads as the 0xFF sentinel. */
    u32 storedTimer = timer;
    if (timer == 0xFF) {
        storedTimer = 0x100;
        /* ADDS 0xFF, 1 sets N=0 Z=0 C=0 V=0; CMP(0, 0xFFFFFF00) sets the same flags. */
        out.flagLhs = 0;
        out.flagRhs = 0xFFFFFF00;
    } else {
        out.flagLhs = timer;    /* flags of cmp r1, #0xFF */
        out.flagRhs = 0xFF;
    }
    ST16((uintptr_t)fadeRecord + 4, storedTimer);

    out.r0 = 0;
    out.r1 = storedTimer;
    out.r2 = params;
    return out;
}

/* SetScreenFade: the head sets the first fade slot (r3 = 0).
 * LR is not written: on the early return it is untouched, and after the bl
 * it is left as the callee left it, which is what the original does. */
Next SetScreenFade(void) {
    SubMenu *callerR5 = G(SubMenu, R5);
    R3 = 0;                 /* register form: the head's mov r3,#0; r3 stays as set on the early return */
    R5 = A_eScreenFade;     /* register form: the original sets r5 = eScreenFade + slot before its bl */
    ScreenFadeResult res = set_screen_fade(R0, R1, R2, callerR5, 0);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R5 = (u32)(uintptr_t)res.r5;
    SET_FLAGS_CMP(res.flagLhs, res.flagRhs);
    RETURN_TO_CALLER();
}

/* loc_8006274: entry into the shared body with the second fade slot (r3 = 0x20). */
Next loc_8006274(void) {
    u32 callerR5 = R5;
    R3 = 0x20;              /* register form: the entry's mov r3,#0x20; r3 stays as set on the early return */
    R5 = A_eScreenFade + 0x20;  /* register form: the original sets r5 = eScreenFade + slot before its bl */
    ScreenFadeResult res = set_screen_fade(R0, R1, R2, G(SubMenu, callerR5), 0x20);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R5 = (u32)(uintptr_t)res.r5;
    SET_FLAGS_CMP(res.flagLhs, res.flagRhs);
    RETURN_TO_CALLER();
}

/* ── screenFade_80062C8 ── */
/* eScreenFade holds the fade state bytes: byte +1 is the fade mode, byte +3 is the active flag. */

/* Reads the two fade state bytes (zero-extended). */
ScreenFadeBytes read_screen_fade_bytes(void) {
    ScreenFadeBytes bytes;
    bytes.fade_mode = eScreenFade.pad_00[1];  /* byte +1: fade mode, not yet a named member */
    bytes.active_flag = eScreenFade.ActiveFlag;
    return bytes;
}

/* screenFade_80062C8: returns the fade mode in r0 and the active flag in r1. */
Next screenFade_80062C8(void) {
    ScreenFadeBytes bytes = read_screen_fade_bytes();
    R0 = bytes.fade_mode;
    R1 = bytes.active_flag;
    RETURN_TO_CALLER();
}

/* ── sub_80062D0 ── */
/* register form: sub_80062D0 is only an entry stub. It pushes {r5, lr} and
 * branches into the body at loc_80062DA, which pops that frame itself, so the
 * guest stack frame has to be built here. No generated wrapper covers the body.
 * Untested assumption: GUEST_CALL returns correctly when the body pops the
 * caller's lr from this frame. */
static void run_shared_body_with_mode(u32 mode) {
    u32 return_address = LR;

    SP -= 8;
    ST32(SP, R5);
    ST32(SP + 4, return_address);

    R0 = mode;
    GUEST_CALL(loc_80062DA);   /* restores r5 and releases the frame */

    LR = return_address;
}

/* sub_80062D0(r5): run the shared routine at loc_80062DA with mode 0 */
Next sub_80062D0(void) {
    run_shared_body_with_mode(0);
    RETURN_TO_CALLER();
}

/* ── sub_80062D6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5; } call_screenFade_StopAndFreePalettes_8006330_result;
/* register form: generated wrapper: screenFade_StopAndFreePalettes_8006330 has no typed C interface yet */
static inline call_screenFade_StopAndFreePalettes_8006330_result call_screenFade_StopAndFreePalettes_8006330(u32 r0) {
    R0 = r0;
    GUEST_CALL(screenFade_StopAndFreePalettes_8006330);
    return (call_screenFade_StopAndFreePalettes_8006330_result){ R2, R5 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SCREEN_FADE_BLOCK_BYTES 0x20

/* Stops the screen fade at the given offset, then clears the 0x20-byte fade block
 * at eScreenFade + offset. Shared by sub_80062D6 and loc_80062DA. */
static void clear_screen_fade_block(u32 offset) {
    u32 block = A_eScreenFade + offset;
    call_screenFade_StopAndFreePalettes_8006330(offset);
    call_ZeroFillByWord(block, SCREEN_FADE_BLOCK_BYTES);
}

/* sub_80062D6: starts at offset 0x20 and returns to the caller with r5 restored. */
Next sub_80062D6(void) {
    clear_screen_fade_block(0x20);
    RETURN_TO_CALLER();
}

/* loc_80062DA: entered with the offset in r0 and {r5,lr} already pushed by the jumper,
 * so the frame pop restores r5 and returns. */
Next loc_80062DA(void) {
    clear_screen_fade_block(R0);
    RETURN_POP_FRAME(1u << 5);
}

/* ── screenFade_resetSecondSlot_80062EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 slot; } call_sub_80062D0_result;
/* register form: generated wrapper: sub_80062D0 has no typed C interface yet */
static inline call_sub_80062D0_result call_sub_80062D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80062D0);
    return (call_sub_80062D0_result){ R5 };
}

typedef struct { u32 reset_status, slot; } call_sub_80062D6_result;
/* register form: generated wrapper: sub_80062D6 has no typed C interface yet */
static inline call_sub_80062D6_result call_sub_80062D6(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80062D6);
    return (call_sub_80062D6_result){ R2, R5 };
}

/* screenFade_resetSecondSlot_80062EC: run the shared step on the slot (sub_80062D0), then reset
 * the second screen-fade slot (sub_80062D6). Returns the reset status and slot that sub_80062D6
 * leaves behind. */

sub_80062EC_result run_sub_80062EC(u32 slot) {
    sub_80062EC_result out;
    call_sub_80062D6_result second;

    slot = call_sub_80062D0(slot).slot;
    second = call_sub_80062D6(slot);
    out.reset_status = second.reset_status;
    out.slot = second.slot;
    return out;
}

/* screenFade_resetSecondSlot_80062EC(slot = input, lr = return address) -> reset status, slot */
Next screenFade_resetSecondSlot_80062EC(void) {
    sub_80062EC_result out = run_sub_80062EC(R5);
    R2 = out.reset_status;
    R5 = out.slot;
    RETURN_TO_CALLER();
}

/* ── IsScreenFadeActive ── */
/* Read the ActiveFlag byte of the first screen-fade slot. */
u32 screen_fade_active_flag(void) {
    return eScreenFade.ActiveFlag;
}

/* IsScreenFadeActive (080062F8): checks the first fade slot.
 * Outputs: r0 = active flag, r1 = 1, r3 = 0, flags set by comparing the flag with 1.
 * The second entry at 080062FC uses offset oScreenFade_Size and is not part of this adapter. */
Next IsScreenFadeActive(void) {
    R3 = 0;
    R0 = screen_fade_active_flag();
    R1 = 1;
    SET_FLAGS_CMP(R0, R1);
    RETURN_TO_CALLER();
}

/* ── isScreenFadeActive_80062FC ── */
/* Result of checking one screen fade slot: its ActiveFlag byte, and the slot offset that was used. */
typedef struct {
    u32 active_flag;
    u32 fade_offset;
} ScreenFadeCheck;

/* Reads the ActiveFlag byte of the screen fade at fade_offset from eScreenFade.
 * The caller compares the result with 1 to test whether the fade is active. */
static ScreenFadeCheck check_screen_fade_active(u32 fade_offset) {
    ScreenFadeCheck check;
    check.fade_offset = fade_offset;
    check.active_flag = LD8(A_eScreenFade + fade_offset + oScreenFade_ActiveFlag);
    return check;
}

/* Entry from isScreenFadeActive_80062FC: checks the default screen fade slot. */
static ScreenFadeCheck check_default_screen_fade_active(void) {
    return check_screen_fade_active(oScreenFade_Size);
}

/* isScreenFadeActive_80062FC(): r0 = active flag, r1 = 1, r3 = fade offset; flags from CMP r0, r1. */
Next isScreenFadeActive_80062FC(void) {
    ScreenFadeCheck check = check_default_screen_fade_active();
    R0 = check.active_flag;
    R1 = 1;
    R3 = check.fade_offset;
    SET_FLAGS_CMP(R0, R1);
    RETURN_TO_CALLER();
}

/* IsScreenFadeActive_common(): same check, but the fade offset comes in r3. */
Next IsScreenFadeActive_common(void) {
    ScreenFadeCheck check = check_screen_fade_active(R3);
    R0 = check.active_flag;
    R1 = 1;
    R3 = check.fade_offset;
    SET_FLAGS_CMP(R0, R1);
    RETURN_TO_CALLER();
}

/* ── subsystem_triggerTransition_800630A ── */
#define SCREEN_FADE_SLOTS      2
#define SCREEN_FADE_SLOT_SIZE  0x20
#define SCREEN_FADE_ACTIVE     1

/* register form: the fade handler is called through a code address and takes its
 * slot in r5 (slot number in r4).  The original saves r4-r7 and its return
 * address around the whole loop, so they are restored after the handler. */
static void run_fade_handler(u32 handler, u32 stateOffset, u32 slotIndex, u32 slot) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedLR = LR;

    R0 = handler;
    R1 = SCREEN_FADE_ACTIVE;
    R2 = stateOffset;
    R4 = slotIndex;
    R5 = slot;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLR;
}

/* Advance every active screen fade/transition by running the handler for its
 * current state. */
static void update_screen_fades(void) {
    for (u32 i = 0; i < SCREEN_FADE_SLOTS; i++) {
        u32 slot = A_eScreenFade + i * SCREEN_FADE_SLOT_SIZE;

        if (LD8(slot) != SCREEN_FADE_ACTIVE)
            continue;

        /* byte 1 of the slot is a byte offset into the handler table */
        u32 stateOffset = LD8(slot + 1);
        run_fade_handler(off_8005FB4[stateOffset / sizeof(*off_8005FB4)], stateOffset, i, slot);
    }
}

/* subsystem_triggerTransition_800630A() */
Next subsystem_triggerTransition_800630A(void) {
    update_screen_fades();
    RETURN_TO_CALLER();
}

/* ── screenFade_StopAndFreePalettes_8006330 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { ScreenFade *r5; } call_screenFade_InitFadeBlock_800634C_result;
/* register form: generated wrapper: screenFade_InitFadeBlock_800634C has no typed C interface yet */
static inline call_screenFade_InitFadeBlock_800634C_result call_screenFade_InitFadeBlock_800634C(u32 r0) {
    R0 = r0;
    GUEST_CALL(screenFade_InitFadeBlock_800634C);
    return (call_screenFade_InitFadeBlock_800634C_result){ G(ScreenFade, R5) };
}

PaletteSlot terminate_palette_slot(u32 slotIndex);
/* generated wrapper: Terminate_ePalette20097a0_Transform calls its typed function terminate_palette_slot directly (C values, no guest registers) */
static inline u32 call_Terminate_ePalette20097a0_Transform(u32 slotIndex) {
    return (u32)(uintptr_t)terminate_palette_slot(slotIndex).slotAddress;
}

/* screenFade_StopAndFreePalettes_8006330(r0 = fade index, r5 = caller's r5, lr = return address)
 *   -> r2, r5 (restored), lr (restored)
 * Terminates the two palette slots (+0x12, +0x13) that belong to one screen fade.
 * The fade block's byte at +0xC selects the palette base. */

typedef struct {
    u32 r2;   /* r2 left by the second Terminate call */
    u32 r5;   /* the caller's r5, which the original restores from the stack */
} FadePaletteStopResult;

static FadePaletteStopResult stop_and_free_fade_palettes(u32 fadeIndex, u32 savedR5) {
    FadePaletteStopResult result;
    u32 fadeBlock = (u32)(uintptr_t)call_screenFade_InitFadeBlock_800634C(fadeIndex).r5;

    /* Re-read the palette base byte before each call, as the original does. */
    call_Terminate_ePalette20097a0_Transform(LD8(fadeBlock + 0xC) + 0x12);
    result.r2 = call_Terminate_ePalette20097a0_Transform(LD8(fadeBlock + 0xC) + 0x13);

    result.r5 = savedR5;
    return result;
}

/* Entry point. The original sets r5 = &eScreenFade[r0] before calling InitFadeBlock,
 * which reads r5 on entry. It pops r5 and lr on return, so both are restored here. */
Next screenFade_StopAndFreePalettes_8006330(void) {
    u32 entryR5 = R5;
    u32 entryLR = LR;
    R5 = A_eScreenFade + R0;
    FadePaletteStopResult res = stop_and_free_fade_palettes(R0, entryR5);
    R2 = res.r2;
    R5 = res.r5;
    LR = entryLR;
    RETURN_TO_CALLER();
}

/* ── screenFade_InitFadeBlock_800634C ── */
/* screenFade_InitFadeBlock_800634C: clears the fade block at eScreenFade + fadeOffset.
 * Sets the fade level from fadeOffset >> 4 at +0xC, and zeroes +0, +2, +3 and +0xD.
 * r5 is restored by the original's pop, so it is returned as passed in. */
static ScreenFade *init_screen_fade_block(u32 fadeOffset, ScreenFade *r5Entry) {
    Rec_init_screen_fade_block_block *block = G(Rec_init_screen_fade_block_block, A_eScreenFade + fadeOffset);

    block->unk_0C = fadeOffset >> 4;  /* fade level from the block offset */
    block->unk_03 = 0;
    block->unk_00 = 0;
    block->unk_02 = 0;
    block->unk_0D = 0;

    return r5Entry;
}

/* screenFade_InitFadeBlock_800634C(r0 = fade block offset) -> r5 (unchanged) */
Next screenFade_InitFadeBlock_800634C(void) {
    R5 = (u32)(uintptr_t)init_screen_fade_block(R0, G(ScreenFade, R5));
    RETURN_TO_CALLER();
}

/* ── screenFade_advanceAndRepaint_8006366 ── */
/* Field layout of one entry in the eScreenFade array (the fade this routine steps). */
#define oScreenFade_Started     0x2   /* u8  - latched on the first update; the countdown starts the frame after */
#define oScreenFade_Step        0x4   /* u16 - amount taken off Counter on each update */
#define oScreenFade_Counter     0x6   /* u16 - fade time left; grey level = Counter >> 4 */
#define oScreenFade_Id          0x8   /* u16 - id handed to both palette repaint calls */
#define oScreenFade_EndCounter  0xA   /* u16 - Counter value at which the fade is finished */
#define oScreenFade_PalBase     0xC   /* u8  - base palette slot; repaints use PalBase+0x12 / +0x13 */
#define oScreenFade_Palette1    0x10  /* u32 - palette repainted through slot PalBase+0x12 */
#define oScreenFade_Palette2    0x14  /* u32 - palette repainted through slot PalBase+0x13 */
#define oScreenFade_RepaintArg1 0x18  /* u16 - extra argument of the first repaint call */
#define oScreenFade_RepaintArg2 0x1C  /* u16 - extra argument of the second repaint call */

/* register form: calls palette_fillSoftwareSlot_8002378 outside this file, which has no typed C interface yet.
 * The grey colour travels in r1 and again in r6 (the original parks a copy in r6 across
 * the call); r4 and r6 are saved and restored so the update as a whole leaves them as it
 * found them, the way the original's push/pop does.  Whatever the callee leaves in r2/r3
 * stays there: on this path those are screenFade_advanceAndRepaint_8006366's results. */
static void repaint_fade_palette(u16 id, u32 color, u16 arg, u32 slot, u32 palette) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R0 = id;
    R1 = color;
    R2 = arg;
    R3 = slot;
    R4 = palette;
    R6 = color;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
    R4 = saved_r4;
    R6 = saved_r6;
}

/* register form: calls screenFade_StopAndFreePalettes_8006330 outside this file, which has
 * no typed C interface yet.  The original reaches the call with r1..r4 = new counter, end
 * counter, old Started flag, 1; the callee passes r3 (and r4) straight through, so r3 must
 * hold the old flag here — it is one of screenFade_advanceAndRepaint_8006366's results.  r4 is restored afterwards
 * as the original's pop does; the callee's r2 leftover is left in place as the other result. */
static void stop_screen_fade(u32 fade_offset, u16 counter, u16 end_counter, u8 started) {
    u32 saved_r4 = R4;
    R0 = fade_offset;
    R1 = counter;
    R2 = end_counter;
    R3 = started;
    R4 = 1;
    GUEST_CALL(screenFade_StopAndFreePalettes_8006330);
    R4 = saved_r4;
}

/* Advance one screen fade by a frame.
 *
 * The first update only latches Started.  From then on Counter ticks down by Step,
 * clamped at zero; while it is still above EndCounter the fade's two palettes are
 * repainted with a plain grey whose brightness follows the countdown, and once Counter
 * has reached EndCounter the fade is stopped and its palettes freed. */
static void screen_fade_update(Rec_screen_fade_update_fade *fade) {
    u16 counter = fade->unk_06;
    u16 step = fade->unk_04;
    u8 started = fade->unk_02;

    fade->unk_02 = 1;

    /* The frame the fade appears on does not tick down yet. */
    if (started) {
        if (counter >= step)
            counter -= step;
        else
            counter = 0;
    }
    fade->unk_06 = counter;

    u16 end_counter = fade->unk_0A;
    if (counter <= end_counter) {
        stop_screen_fade((uintptr_t)fade - A_eScreenFade, counter, end_counter, started);
        return;
    }

    /* One grey for both palettes, with B = G = R = Counter >> 4. */
    u32 level = counter >> 4;
    u32 color = level | (level << 5) | (level << 10);

    repaint_fade_palette(fade->unk_08, color,
                         fade->unk_18,
                         fade->unk_0C + 0x12,
                         fade->unk_10);
    repaint_fade_palette(fade->unk_08, color,
                         fade->unk_1C,
                         fade->unk_0C + 0x13,
                         fade->unk_14);
}

/* screenFade_advanceAndRepaint_8006366(r5 = fade entry): per-frame update of one screen fade.
 * r2/r3 end up holding what the last callee leaves behind (on the stop path r3 carries the
 * old Started flag through the callee), and r4/r5 keep their incoming values, so there
 * are no register results for the adapter to write. */
Next screenFade_advanceAndRepaint_8006366(void) {
    screen_fade_update(G(Rec_screen_fade_update_fade, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80063C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; } call_palette_fillSoftwareSlot_8002378_result_sub_80063C0;
/* register form: generated wrapper: palette_fillSoftwareSlot_8002378 has no typed C interface yet */
static inline call_palette_fillSoftwareSlot_8002378_result_sub_80063C0 call_palette_fillSoftwareSlot_8002378_sub_80063C0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
    return (call_palette_fillSoftwareSlot_8002378_result_sub_80063C0){ R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_loadPalettes_result_sub_80063C0;
/* register form: generated wrapper: sprite_loadPalettes has no typed C interface yet */
static inline call_sprite_loadPalettes_result_sub_80063C0 call_sprite_loadPalettes_sub_80063C0(ScreenFade *r5, u32 r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(sprite_loadPalettes);
    return (call_sprite_loadPalettes_result_sub_80063C0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_screenFade_startOrLoadPalettes_8006444_result;
/* register form: generated wrapper: screenFade_startOrLoadPalettes_8006444 has no typed C interface yet */
static inline call_screenFade_startOrLoadPalettes_8006444_result call_screenFade_startOrLoadPalettes_8006444(u32 r1, ScreenFade *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(screenFade_startOrLoadPalettes_8006444);
    return (call_screenFade_startOrLoadPalettes_8006444_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fade state block (pointed to by r5) */
#define FADE_STARTED      0x02  /* u8: 0 until the first update */
#define FADE_STEP_sub_80063C0         0x04  /* u16: amount subtracted from the level each update */
#define FADE_LEVEL_sub_80063C0        0x06  /* u16: current fade level */
#define FADE_FILL_ARG     0x08  /* u16: first argument of both palette fills */
#define FADE_END_LEVEL    0x0A  /* u16: filling stops at or below this level */
#define FADE_PALETTE_SLOT 0x0C  /* u8 */
#define FADE_FILL_A_PTR   0x10  /* u32 */
#define FADE_FILL_B_PTR   0x14  /* u32 */
#define FADE_FILL_A_ARG   0x18  /* u16 */
#define FADE_FILL_B_ARG   0x1C  /* u16 */

/* Advance a downward fade by one update. While the level is above the end level,
 * fill the two software palette slots with a gray of that brightness and reload
 * the sprite palettes; otherwise hand off to the screen fade routine. */
static void update_fade_down(u32 fade) {
    s32 level = LD16(fade + FADE_LEVEL_sub_80063C0);
    s32 step = LD16(fade + FADE_STEP_sub_80063C0);
    u8 started = LD8(fade + FADE_STARTED);

    ST8(fade + FADE_STARTED, 1);

    /* the first update shows the starting level unchanged */
    if (started != 0) {
        level -= step;
        if (level < 0)
            level = 0;
    }
    ST16(fade + FADE_LEVEL_sub_80063C0, level);

    if (level <= (s32)LD16(fade + FADE_END_LEVEL)) {
        call_screenFade_startOrLoadPalettes_8006444(level, G(ScreenFade, fade));
        return;
    }

    /* same intensity in all three 5-bit color channels */
    u32 intensity = (u32)level >> 4;
    u32 gray = intensity | (intensity << 5) | (intensity << 10);

    call_palette_fillSoftwareSlot_8002378_sub_80063C0(
        LD16(fade + FADE_FILL_ARG), gray, LD16(fade + FADE_FILL_A_ARG),
        LD8(fade + FADE_PALETTE_SLOT) + 0x12, LD32(fade + FADE_FILL_A_PTR));
    call_palette_fillSoftwareSlot_8002378_sub_80063C0(
        LD16(fade + FADE_FILL_ARG), gray, LD16(fade + FADE_FILL_B_ARG),
        LD8(fade + FADE_PALETTE_SLOT) + 0x13, LD32(fade + FADE_FILL_B_PTR));
    call_sprite_loadPalettes_sub_80063C0(G(ScreenFade, fade), gray);
}

/* sub_80063C0(r5 = fade state); r0-r3 and flags are left as the last callee set them */
Next sub_80063C0(void) {
    u32 saved_r4 = R4, saved_r6 = R6;  /* the callee wrappers load these as arguments */
    update_fade_down(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── sprite_loadPalettes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r7; bool z, n, c, v; } call_palette_fillSoftwareSlot_8002378_result;
/* register form: generated wrapper: palette_fillSoftwareSlot_8002378 has no typed C interface yet */
static inline call_palette_fillSoftwareSlot_8002378_result call_palette_fillSoftwareSlot_8002378(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
    return (call_palette_fillSoftwareSlot_8002378_result){ R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* One palette fill for a sprite. The fill source is the palette block at
 * sprite+baseOffset, offset by the 16-bit index at sprite+indexOffset
 * (32 bytes per entry). The palette ID comes from sprite+8 and the slot from
 * sprite+0xC plus slotBase. */
static void load_sprite_palette_block(u32 sprite, u32 paletteArg, u32 baseOffset,
                                      u32 indexOffset, u32 paletteCount, u32 slotBase) {
    u32 dest = LD32(sprite + baseOffset);
    dest += (u32)LD16(sprite + indexOffset) << 5;
    u32 paletteId = LD16(sprite + 8);
    u32 slot = (u32)LD8(sprite + 0xC) + slotBase;
    call_palette_fillSoftwareSlot_8002378(paletteId, paletteArg, paletteCount, slot, dest);
}

/* Load the two palette blocks (slots 0x14 and 0x15) for a sprite. */
void load_sprite_palettes(ScreenFade *sprite, u32 paletteArg) {
    load_sprite_palette_block((u32)(uintptr_t)sprite, paletteArg, 0x10, 0x18, 2, 0x14);
    load_sprite_palette_block((u32)(uintptr_t)sprite, paletteArg, 0x14, 0x1C, 4, 0x15);
}

/* sprite_loadPalettes(r5 = sprite, r6 = palette argument). The callee's flags and
 * r0..r3 are left as the fill call set them. The original pops r4 back to its
 * entry value, which the fill call's argument setup overwrote, so restore it here. */
Next sprite_loadPalettes(void) {
    u32 savedR4 = R4;
    load_sprite_palettes(G(ScreenFade, R5), R6);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── screenFade_startOrLoadPalettes_8006444 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_loadPalettes_result;
/* register form: generated wrapper: sprite_loadPalettes has no typed C interface yet */
static inline call_sprite_loadPalettes_result call_sprite_loadPalettes(ScreenFade *r5, u32 r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(sprite_loadPalettes);
    return (call_sprite_loadPalettes_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5; } call_screenFade_InitFadeBlock_800634C_result_screenFade_startOrLoadPalettes_8006444;
/* register form: generated wrapper: screenFade_InitFadeBlock_800634C has no typed C interface yet */
static inline call_screenFade_InitFadeBlock_800634C_result_screenFade_startOrLoadPalettes_8006444 call_screenFade_InitFadeBlock_800634C_screenFade_startOrLoadPalettes_8006444(u32 r0) {
    R0 = r0;
    GUEST_CALL(screenFade_InitFadeBlock_800634C);
    return (call_screenFade_InitFadeBlock_800634C_result_screenFade_startOrLoadPalettes_8006444){ R5 };
}

typedef struct { u32 r5; } call_SetScreenFade_result_screenFade_startOrLoadPalettes_8006444;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_screenFade_startOrLoadPalettes_8006444 call_SetScreenFade_screenFade_startOrLoadPalettes_8006444(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_screenFade_startOrLoadPalettes_8006444){ R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_screenFade_stepGrayTwoSlots_800647C_result;
/* register form: generated wrapper: screenFade_stepGrayTwoSlots_800647C has no typed C interface yet */
static inline call_screenFade_stepGrayTwoSlots_800647C_result call_screenFade_stepGrayTwoSlots_800647C(u32 r5) {
    R5 = r5;
    GUEST_CALL(screenFade_stepGrayTwoSlots_800647C);
    return (call_screenFade_stepGrayTwoSlots_800647C_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Palette/fade dispatcher (screenFade_startOrLoadPalettes_8006444).
 * A palette index below 0x10 (signed compare) starts a screen fade: reset the
 * fade block for this fade address, set the fade to 0x64 / 0xFF, then step the
 * gray two-slot fade. Otherwise pack the index into a palette-slot bit mask
 * (index/16 at bit 0, bit 5 and bit 10) and load those palettes.
 * The final call of either path leaves its results in the guest registers. */
static void screenFade_startOrLoadPalettes(u32 paletteIndex, ScreenFade *fadeAddr) {
    if ((s32)paletteIndex < 0x10) {
        call_screenFade_InitFadeBlock_800634C_screenFade_startOrLoadPalettes_8006444((u32)(uintptr_t)fadeAddr - A_eScreenFade);
        u32 fadeR5 = call_SetScreenFade_screenFade_startOrLoadPalettes_8006444(0x64, 0xFF).r5;
        call_screenFade_stepGrayTwoSlots_800647C(fadeR5);
        return;
    }

    u32 slot = paletteIndex >> 4;
    u32 paletteMask = slot | (slot << 5) | (slot << 10);
    call_sprite_loadPalettes(fadeAddr, paletteMask);
}

/* screenFade_startOrLoadPalettes_8006444: r1 = palette index, r5 = fade address.
 * The original pushes and pops r6, so r6 is restored after the call. */
Next screenFade_startOrLoadPalettes_8006444(void) {
    u32 savedR6 = R6;
    screenFade_startOrLoadPalettes(R1, G(ScreenFade, R5));
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── screenFade_stepGrayTwoSlots_800647C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r7; bool z, n, c, v; } call_sub_8002378_result;
/* register form: generated wrapper: palette_fillSoftwareSlot_8002378 has no typed C interface yet */
static inline call_sub_8002378_result call_sub_8002378(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
    return (call_sub_8002378_result){ R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the fade state that r5 points to */
enum {
    FADE_ACTIVE    = 0x03,  /* u8: cleared once the level reaches its limit */
    FADE_STEP      = 0x04,  /* u16: added to the level on each update */
    FADE_LEVEL     = 0x06,  /* u16: current level, in 1/16ths of a color step */
    FADE_ARG0      = 0x08,  /* u16: first argument of both palette_fillSoftwareSlot_8002378 calls */
    FADE_LIMIT     = 0x0A,  /* u16: level at which the fade ends */
    FADE_SLOT      = 0x0C,  /* u8: base of the two slot numbers */
    FADE_FIRST_R4  = 0x10,  /* u32 */
    FADE_SECOND_R4 = 0x14,  /* u32 */
    FADE_FIRST_R2  = 0x18,  /* u16 */
    FADE_SECOND_R2 = 0x1C   /* u16 */
};

/* Advance the fade by one step (stopping at its limit), then pass the matching
 * gray color to palette_fillSoftwareSlot_8002378 for the two slots at FADE_SLOT + 0x12 and + 0x13.
 * Returns saved_r4 unchanged, since the calls overwrite r4 and the original restores it. */
static u32 step_gray_fade(Rec_step_gray_fade_fade *fade, u32 saved_r4) {
    u32 level = fade->unk_06 + (u32)fade->unk_04;
    u32 limit = fade->unk_0A;

    if ((s32)level >= (s32)limit) {
        fade->unk_03 = 0;
        level = limit;
    }
    fade->unk_06 = level;

    /* same intensity in the red, green and blue fields of a 15-bit color */
    u32 intensity = level >> 4;
    u32 gray = intensity | (intensity << 5) | (intensity << 10);

    call_sub_8002378(fade->unk_08,
                     gray,
                     fade->unk_18,
                     fade->unk_0C + 0x12,
                     fade->unk_10);
    call_sub_8002378(fade->unk_08,
                     gray,
                     fade->unk_1C,
                     fade->unk_0C + 0x13,
                     fade->unk_14);

    return saved_r4;
}

/* screenFade_stepGrayTwoSlots_800647C(r5 = fade state); r0-r3 and the flags are left as the last call leaves them */
Next screenFade_stepGrayTwoSlots_800647C(void) {
    R4 = step_gray_fade(G(Rec_step_gray_fade_fade, R5), R4);
    RETURN_TO_CALLER();
}

/* ── fade_tick_80064BE ── */
/*
 * Color-fade stepper (fade_tick_80064BE).
 *
 * The state block arrived in r5 describes a fade that repaints two palette
 * slots a little further every tick:
 *   +0x03 u8   running flag, cleared once the fade has finished
 *   +0x04 u16  step added to the position every tick
 *   +0x06 u16  current fade position
 *   +0x08 u16  first argument for the palette update call
 *   +0x0A u16  end position; reaching it ends the fade
 *   +0x0C u8   base palette slot number
 *   +0x10 u32 / +0x18 u16  description of the first palette slot to repaint
 *   +0x14 u32 / +0x1C u16  description of the second palette slot to repaint
 *
 * After the position is updated and the palettes repainted via palette_fillSoftwareSlot_8002378
 * (slots base+0x12 and base+0x13), one of the two handlers in the table at
 * off_8006510 is invoked: e_stepColorCycle while the fade is still running
 * (table index 0), effectTransformTeardown_8006580 once it finished (table index 4).
 */

/* register form: calls palette_fillSoftwareSlot_8002378 outside this file, which has no typed C interface yet.
 * Besides its five arguments, the original keeps the fade color in r6 and the
 * handler-table index in r7 live across this call, so set those too. */
static void set_palette_color(u32 arg0, u32 color, u32 arg2, u32 slot, u32 arg4, u32 index) {
    R0 = arg0;
    R1 = color;
    R2 = arg2;
    R3 = slot;
    R4 = arg4;
    R6 = color;
    R7 = index;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
}

/* register form: calls e_stepColorCycle outside this file, which has no typed C interface yet.
 * The original reaches it through the table at off_8006510 and enters it with the
 * fetched table entry in r0; r1-r7 still hold the values set up for palette_fillSoftwareSlot_8002378
 * (r3 deliberately keeps whatever palette_fillSoftwareSlot_8002378 left behind, as in the original). */
static void call_fade_step_handler(u32 handler) {
    R0 = handler;
    GUEST_CALL(e_stepColorCycle);
}

/* register form: calls effectTransformTeardown_8006580 outside this file, which has no typed C interface yet.
 * Same entry state as the step handler above. */
static void call_fade_end_handler(u32 handler) {
    R0 = handler;
    GUEST_CALL(effectTransformTeardown_8006580);
}

static void fade_tick(Rec_fade_tick_state *state) {
    u32 end = state->unk_0A;
    u32 pos = state->unk_06 + (u32)state->unk_04;
    u32 index = 0;                    /* table entry of the "still running" handler */

    if ((s32)pos >= (s32)end) {
        state->unk_03 = 0;            /* fade finished: clear the running flag ... */
        pos = end;                    /* ... and clamp the position at the end value */
        index = 4;                    /* table entry of the "finished" handler */
    }
    state->unk_06 = pos;

    /* Broadcast the position's top 4 bits as one gray level to the R, G and B
     * halves of an RGB555 color. */
    u32 level = pos >> 4;
    u32 color = level | (level << 5) | (level << 10);

    set_palette_color(state->unk_08, color, state->unk_18,
                      state->unk_0C + 0x12, state->unk_10, index);
    set_palette_color(state->unk_08, color, state->unk_1C,
                      state->unk_0C + 0x13, state->unk_14, index);

    u32 handler = off_8006510[index / sizeof(*off_8006510)];
    if (index == 0)
        call_fade_step_handler(handler);
    else
        call_fade_end_handler(handler);
}

/* fade_tick_80064BE(r5 = fade state block) */
Next fade_tick_80064BE(void) {
    /* The original body runs between push {r4-r7,lr} / pop {r4-r7,pc}: the calls
     * inside clobber r4/r6/r7, but the caller's copies must survive.  r0-r3 and
     * the condition flags are whatever the dispatched handler leaves behind, so
     * the adapter does not write them. */
    u32 r4 = R4, r6 = R6, r7 = R7;
    fade_tick(G(Rec_fade_tick_state, R5));
    R4 = r4;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── e_stepColorCycle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r7; } call_sub_8002378_result_e_stepColorCycle;
/* register form: generated wrapper: palette_fillSoftwareSlot_8002378 has no typed C interface yet */
static inline call_sub_8002378_result_e_stepColorCycle call_sub_8002378_e_stepColorCycle(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
    return (call_sub_8002378_result_e_stepColorCycle){ R3, R5, R6, R7 };
}

/* Number of steps in the color cycle; the step counter stops advancing at the last one. */
#define COLOR_CYCLE_STEPS 0x10
/* Render dirty bit that requests a palette refresh. */
#define RENDER_DIRTY_PALETTE 0x40
/* Bit set in each of the three render layer control words. */
#define RENDER_LAYER_FLAG 0x40

/* Advance one step of an object's palette color cycle.
 * Blends both palettes (object +0x10 and +0x14) toward the cycle's current
 * target color, marks the palettes dirty, and advances the step counter
 * (object +0xD) until the last step.
 * It also flags the three render layers and writes the blend coefficient
 * word built from object +6.
 * Returns the last shifted nibble value, which the original leaves in r2. */
static u32 step_color_cycle(Rec_step_color_cycle_object *object, Toolkit *toolkit) {
    /* Blend palette slot 0x14, then 0x15, at the current step's intensity */
    u32 step = object->unk_0D;
    u32 intensity = byte_80065BC[step];
    call_sub_8002378_e_stepColorCycle(0, intensity, 0x10, 0x14, object->unk_10);

    step = object->unk_0D;
    intensity = byte_80065BC[step];
    call_sub_8002378_e_stepColorCycle(0, intensity, 0x10, 0x15, object->unk_14);

    eRenderDirtyFlags = RENDER_DIRTY_PALETTE;

    /* Advance the cycle, holding at the last step */
    u32 next_step = (u32)object->unk_0D + 1;
    if (next_step < COLOR_CYCLE_STEPS)
        object->unk_0D = next_step;

    /* Flag the three render layer controls */
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    ST16((uintptr_t)render_info + 6, LD16((uintptr_t)render_info + 6) | RENDER_LAYER_FLAG);
    ST16((uintptr_t)render_info + 8, LD16((uintptr_t)render_info + 8) | RENDER_LAYER_FLAG);
    render_info->DisplayControlBits = render_info->DisplayControlBits | RENDER_LAYER_FLAG;

    /* Replicate the object's nibble into a blend coefficient word */
    u32 nibble = object->unk_06 >> 4;
    u32 high = nibble << 12;
    u32 coefficients = nibble | (nibble << 8) | high;
    render_info->MosaicSize = coefficients;

    return high;
}

/* e_stepColorCycle(r5 = object, r10 = toolkit) -> r2 (r3 left by the blend call) */
Next e_stepColorCycle(void) {
    /* register form: the blend call's wrapper passes its 5th argument in r4,
     * which the original saves and restores around its body (push/pop r4) */
    u32 saved_r4 = R4;
    R2 = step_color_cycle(G(Rec_step_color_cycle_object, R5), G(Toolkit, R10));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── effectTransformTeardown_8006580 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PaletteSlot terminate_palette_slot(u32 slotIndex);
/* generated wrapper: Terminate_ePalette20097a0_Transform calls its typed function terminate_palette_slot directly (C values, no guest registers) */
static inline void call_Terminate_ePalette20097a0_Transform_effectTransformTeardown_8006580(u32 slotIndex) {
    terminate_palette_slot(slotIndex);
}

/* Stop both palette transforms and clear the effect's render settings. */
static u32 teardown_transform_effect(Rec_teardown_transform_effect_effect *effect) {
    const u32 transform_mask = 0x40;

    call_Terminate_ePalette20097a0_Transform_effectTransformTeardown_8006580(0x14);
    call_Terminate_ePalette20097a0_Transform_effectTransformTeardown_8006580(0x15);

    eRenderDirtyFlags = 0;
    effect->unk_0D = 0;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    for (u32 offset = 6; offset <= 0xA; offset += 2) {
        u16 settings = LD16((u32)(uintptr_t)render_info + offset);
        ST16((u32)(uintptr_t)render_info + offset, settings & ~transform_mask);
    }
    render_info->MosaicSize = 0;

    return transform_mask;
}

Next effectTransformTeardown_8006580(void) {
    R2 = teardown_transform_effect(G(Rec_teardown_transform_effect_effect, R5));
    RETURN_TO_CALLER();
}

/* ── copyWordsWrapper ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords_copyWordsWrapper(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

/* Copy `size` 32-bit words from `src` to `dest` by calling CopyWords.
 * CopyWords leaves r0-r3 and the flags as they are, and the caller
 * relies on them, so nothing is recomputed here. */
void copy_words_wrapper(u32 src, u32 dest, u32 size) {
    call_CopyWords_copyWordsWrapper(src, dest, size);
}

/* copyWordsWrapper(r0 = src, r1 = dest, r2 = size) -> r0-r3, flags as left by CopyWords */
Next copyWordsWrapper(void) {
    copy_words_wrapper(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── sub_80068E8 ── */
/*
 * sub_80068E8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080068E8-080068EC
 * THUMB, bn6f asm00_1.s:7583). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80068E8_typed) */
static Next L_sub_80068E8(void) {
#define SAVE do {  } while (0)
#define LOAD do { r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 080068E8: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 080068EA: b loc_80068F2 */
    TAIL(loc_80068F2);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80068E8_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80068E8);
    LR = return_address;
}

/*
 * sub_80068E8(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80068E8(void) {
    sub_80068E8_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── req_enqueueTask ── */
/* Defaults that req_enqueueTask supplies for the request's work buffer. */
#define TASK_BUFFER      A_unk_2008E80
#define TASK_BUFFER_SIZE 0x500

typedef struct {
    u32 param;      /* the upper halfword of the fourth argument, as stored */
    u32 carry;      /* the last bit shifted out of that argument */
    u32 pending;    /* the value written to the request's pending flag */
} EnqueuedTask;

/* Fill in the single task request slot, then mark it pending. */
static EnqueuedTask write_task_request(u32 arg0, u32 arg1, u32 type, u32 packedParam,
                                       u32 buffer, u32 bufferSize) {
    EnqueuedTask task;

    task.param = packedParam >> 16;
    task.carry = (packedParam >> 15) & 1;
    task.pending = 1;

    byte_20081B1 = type;
    word_20081B2 = task.param;
    dword_20081B4 = arg0;
    dword_20081B8 = arg1;
    dword_20081BC = buffer;
    dword_20081C0 = bufferSize;
    byte_20081B0 = task.pending;   /* set last, once the request is complete */

    return task;
}

/* Queue a task that uses the default work buffer. */
static EnqueuedTask enqueue_task_req_enqueueTask(u32 arg0, u32 arg1, u32 type, u32 packedParam) {
    return write_task_request(arg0, arg1, type, packedParam, TASK_BUFFER, TASK_BUFFER_SIZE);
}

/* req_enqueueTask(r0, r1, r2 = type, r3 = param << 16) -> r0 = 1, r3 = param */
Next req_enqueueTask(void) {
    EnqueuedTask task = enqueue_task_req_enqueueTask(R0, R1, R2, R3);
    R0 = task.pending;
    R3 = task.param;
    SET_FLAGS_NZ(R0);
    /* register form: C is the shifter carry-out and V must stay untouched; the
     * SET_FLAGS_CMP/ADD macros would overwrite V, so only C is written here. */
    cpu.c = task.carry;
    RETURN_TO_CALLER();
}

/* Shared tail: the caller chooses the work buffer (r4) and its size (r5),
 * and has already pushed {r4-r7, lr}. */
Next loc_80068F2(void) {
    EnqueuedTask task = write_task_request(R0, R1, R2, R3, R4, R5);
    R0 = task.pending;
    R3 = task.param;
    SET_FLAGS_NZ(R0);
    /* register form: C is the shifter carry-out and V must stay untouched; the
     * SET_FLAGS_CMP/ADD macros would overwrite V, so only C is written here. */
    cpu.c = task.carry;
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── sub_8006910 ── */
/* Value written to the flag byte to mark the subsystem as busy. */
enum { BUSY_FLAG_SET = 0x80 };

/* Mark the subsystem as busy by setting the flag byte, and return the flag value.
 * Also reports the flag's address through *flag_address so the adapter can pass it on. */
static u32 set_busy_flag_byte(u32 *flag_address) {
    *flag_address = A_byte_20081B0;
    byte_20081B0 = BUSY_FLAG_SET; /* Busy flag byte */
    return BUSY_FLAG_SET;
}

/* sub_8006910() -> r0 = 0x80, r1 = &byte_20081B0 (flags N/Z from r0) */
Next sub_8006910(void) {
    u32 address = 0;
    R0 = set_busy_flag_byte(&address);
    R1 = address;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_initWindowReqAndEnqueue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; bool v; } call_win_buildDiagonalEdgeTable_result;
/* register form: generated wrapper: win_buildDiagonalEdgeTable has no typed C interface yet */
static inline call_win_buildDiagonalEdgeTable_result call_win_buildDiagonalEdgeTable(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(win_buildDiagonalEdgeTable);
    return (call_win_buildDiagonalEdgeTable_result){ R5, OVERFLOW_FLAG() };
}

#define CHATBOX_WINDOW_STATE      A_unk_20096A0
#define CHATBOX_WINDOW_STATE_SIZE 0x30

/* offsets within the chatbox window state block */
#define oWinState_Byte3      (A_byte_20096A3 - A_unk_20096A0)
#define oWinState_Halfword4  (A_dword_20096A4 - A_unk_20096A0)
#define oWinState_Word8      (A_dword_20096A8 - A_unk_20096A0)
#define oWinState_WordC      (A_dword_20096AC - A_unk_20096A0)
#define oWinState_Words10    (A_dword_20096B0 - A_unk_20096A0)

/* ZeroFillByWord, called through its address. */
static void zero_fill_words(u32 dest, u32 num_bytes) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = dest;
    R1 = num_bytes;
    GUEST_CALL_ADDR(A_ZeroFillByWord + 1);
}

/* req_enqueueTask, called through its address. */
static void enqueue_task(u32 src, u32 dest, u32 count, u32 control) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = src;
    R1 = dest;
    R2 = count;
    R3 = control;
    GUEST_CALL_ADDR(A_req_enqueueTask + 1);
}

/* Set up the chatbox window from a 10-word request, build its diagonal edge
 * table and queue the transfer of that table to the Window 0 horizontal bounds. */
static void init_chatbox_window(u32 *request) {
    u32 state = CHATBOX_WINDOW_STATE;

    zero_fill_words(state, CHATBOX_WINDOW_STATE_SIZE);
    ST16(state + oWinState_Halfword4, 0);
    ST32(state + oWinState_WordC, 2 << 16);

    /* request word 0 goes to +0x8, words 1..8 to +0x10..+0x2C */
    ST32(state + oWinState_Word8, *request);
    for (u32 i = 0; i < 8; i++)
        ST32(state + oWinState_Words10 + i * 4, request[i + 1]);
    /* the low byte of word 9 goes to +0x3 */
    ST8(state + oWinState_Byte3, request[9]);

    call_win_buildDiagonalEdgeTable(A_chatboxDiagonalEdgeTable, 0xA0 << 3, 0xA0);
    enqueue_task(A_chatboxDiagonalEdgeTable, A_Window0HorizontalDimensions, 4, 0xA2600000);
}

/* chatbox_initWindowReqAndEnqueue(r0 = window request) */
Next chatbox_initWindowReqAndEnqueue(void) {
    u32 saved_r5 = R5;      /* the edge table builder changes r5 */
    init_chatbox_window(G(u32, R0));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_updateMarkerProj ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_circle_edge_table(u32 centerX, u32 centerY, u32 radius);
/* generated wrapper: sub_8006A6C calls its typed function build_circle_edge_table directly (C values, no guest registers) */
static inline void call_sub_8006A6C(u32 centerX, u32 centerY, u32 radius) {
    build_circle_edge_table(centerX, centerY, radius);
}

u32 circle_window_span(u32 centerX, u32 rowOffset, u32 radius);
/* generated wrapper: ow_computeCircleWindowSpan_8006B3A calls its typed function circle_window_span directly (C values, no guest registers) */
static inline u32 call_sub_8006B3A(u32 centerX, u32 rowOffset, u32 radius) {
    return circle_window_span(centerX, rowOffset, radius);
}

/* State of the overworld marker projectile (unk_20096A0) */
#define MARKER_LIMIT        byte_20096A3          /* upper bound for travel and size */
#define MARKER_TRAVEL       dword_20096A4
#define MARKER_TRAVEL_VEL   dword_20096A8         /* 16.16 */
#define MARKER_SIZE         dword_20096AC         /* 16.16 */
#define MARKER_SIZE_VEL     dword_20096B0         /* 16.16 */
#define MARKER_TRAVEL_ACCEL dword_20096B4
#define MARKER_SIZE_ACCEL   dword_20096B8
#define MARKER_TRAVEL_VMAX  dword_20096BC
#define MARKER_SIZE_VMAX    dword_20096C0
#define MARKER_POSITION     (A_unk_20096A0 + 0x24)  /* world position */

#define MARKER_TRAVEL_END   0xFF
#define MARKER_MAX_SIZE     0x10

typedef struct {
    u32 finished;     /* 1 once the travel counter reaches the end */
    u32 travel;       /* travel counter that was compared against the end */
    u32 size_vel;     /* left in r1 */
    u32 size_accel;   /* left in r2 */
    u32 size_limit;   /* left in r3 (16.16) */
} MarkerProjResult;

/* The registers the original saves on the stack around its calls */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r12;
} SavedRegs_ow_updateMarkerProj;

ProjectionResult project_object_to_screen_sub_8003694(Rec_project_object_to_screen_sub_8003694_obj_ptr *obj_ptr, Toolkit *toolkit_ptr);
/* generated wrapper: cameraProjectObject_8003694 calls its typed function project_object_to_screen_sub_8003694 directly (C values, no guest registers) */
static inline u32 call_project_marker(Rec_project_object_to_screen_sub_8003694_obj_ptr *position, u32 *screen_y, u32 *on_screen) {
    ProjectionResult result = project_object_to_screen_sub_8003694(position, &eToolkit);
    *screen_y = result.screen_y;
    *on_screen = result.visible;
    return result.screen_x;
}

/* Advance the overworld marker projectile by one frame and set up its effect. */
static MarkerProjResult update_marker_proj(Toolkit *toolkit) {
    MarkerProjResult result;

    S200F3A0 *effect = toolkit->Unk200f3a0_Ptr;
    effect->Unk_08 = 0x3F;
    effect->Unk_0a = 0x17;

    /* while still travelling and on screen, update the effect from the projected position */
    u32 screen_y, on_screen;
    u32 screen_x = call_project_marker(G(Rec_project_object_to_screen_sub_8003694_obj_ptr, MARKER_POSITION), &screen_y, &on_screen);
    if (on_screen != 0) {
        u32 travel_now = MARKER_TRAVEL.unk_00_u16;
        if (travel_now < MARKER_TRAVEL_END) {
            call_sub_8006A6C(screen_x, screen_y, travel_now);
            u32 value = call_sub_8006B3A(screen_x, screen_y, travel_now);
            effect = toolkit->Unk200f3a0_Ptr;
            effect->Unk_00 = value;
            effect->Unk_04 = 1;
        }
    }

    S2009740 *shape = toolkit->Unk2009740_Ptr;
    shape->Unk_00 = 0x48;
    shape->Unk_01 = 0x37;
    shape->Unk_03 = 0x10;
    shape->Unk_02 = MARKER_SIZE >> 16;

    /* accelerate the travel; the velocity stops being saved once it passes its maximum */
    u32 travel = MARKER_TRAVEL.unk_00;
    u32 travel_vel = MARKER_TRAVEL_VEL + MARKER_TRAVEL_ACCEL;
    if ((s32)travel_vel <= (s32)MARKER_TRAVEL_VMAX)
        MARKER_TRAVEL_VEL = travel_vel;

    travel += travel_vel >> 16;
    u32 travel_limit = MARKER_LIMIT;
    if ((s32)travel > (s32)travel_limit)
        travel = travel_limit;
    MARKER_TRAVEL.unk_00 = travel;

    /* grow the size the same way */
    u32 size = MARKER_SIZE;
    u32 size_vel = MARKER_SIZE_VEL;
    u32 size_accel = MARKER_SIZE_ACCEL;
    size_vel += size_accel;
    if ((s32)size_vel <= (s32)MARKER_SIZE_VMAX)
        MARKER_SIZE_VEL = size_vel;

    size += size_vel;
    u32 size_limit = (u32)MARKER_LIMIT << 16;
    if ((s32)size > (s32)size_limit)
        size = size_limit;
    MARKER_SIZE = size;

    if ((MARKER_SIZE >> 16) >= MARKER_MAX_SIZE)
        MARKER_SIZE = MARKER_MAX_SIZE << 16;

    result.travel = MARKER_TRAVEL.unk_00;
    result.finished = (s32)result.travel >= MARKER_TRAVEL_END;
    result.size_vel = size_vel;
    result.size_accel = size_accel;
    result.size_limit = size_limit;
    return result;
}

/* ow_updateMarkerProj(r10 = toolkit) -> r0 = finished, flags */
Next ow_updateMarkerProj(void) {
    SavedRegs_ow_updateMarkerProj saved = { R4, R5, R6, R7, R8, R9, R12 };
    MarkerProjResult result = update_marker_proj(G(Toolkit, R10));
    R4 = saved.r4, R5 = saved.r5, R6 = saved.r6, R7 = saved.r7,
        R8 = saved.r8, R9 = saved.r9, R12 = saved.r12;
    R0 = result.finished, R1 = result.size_vel, R2 = result.size_accel, R3 = result.size_limit;
    SET_FLAGS_CMP(result.travel, MARKER_TRAVEL_END);  /* C and V come from the compare */
    SET_FLAGS_NZ(result.finished);                    /* N and Z from the final mov */
    RETURN_TO_CALLER();
}

/* ── sub_8006A5C ── */
/* register form: sub_8006910 may overwrite r4-r7, and the original saves and
 * restores them around the call, so they must be held here. r0, r1 and the N/Z
 * flags are left exactly as sub_8006910 returns them. */
static void call_8006910_preserving_r4_r7(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    GUEST_CALL_ADDR(A_sub_8006910 + 1);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run sub_8006910 on behalf of callers that need r4-r7 to survive it. */
static void run_8006910_saving_registers(void) {
    call_8006910_preserving_r4_r7();
}

/* sub_8006A5C() -> r0, r1, nz as left by sub_8006910 */
Next sub_8006A5C(void) {
    run_8006910_saving_registers();
    RETURN_TO_CALLER();
}

/* ── sub_8006A6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_win_buildDiagonalEdgeTable_result_sub_8006A6C;
/* register form: generated wrapper: win_buildDiagonalEdgeTable has no typed C interface yet */
static inline call_win_buildDiagonalEdgeTable_result_sub_8006A6C call_win_buildDiagonalEdgeTable_sub_8006A6C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(win_buildDiagonalEdgeTable);
    return (call_win_buildDiagonalEdgeTable_result_sub_8006A6C){ R5 };
}

#define SCREEN_WIDTH       0xF0
#define SCREEN_HEIGHT      0xA0
#define EDGE_ENTRY_SIZE    8       /* bytes of the edge table per scanline */
#define EDGE_TABLE_SIZE    (SCREEN_HEIGHT * EDGE_ENTRY_SIZE)
#define EMPTY_LINE_LEFT    0xFF
#define SWI_SQRT           8

/* BIOS square root. */
static u32 bios_sqrt(u32 value) { /* register form: a BIOS call (svc SWI_SQRT) (noted by the tool) */
    R0 = value;
    swi_call(SWI_SQRT);
    return R0;
}

/* Window edges (left << 8 | right) of the circle's scanline with the given half width,
 * clipped to the screen. A line entirely off screen gets left = 0xFF, right = 0. */
static u32 circle_line_edges(u32 centerX, u32 halfWidth) {
    s32 right = (s16)(centerX + halfWidth);
    s32 left = (s16)(centerX - halfWidth);

    if (right >= 0) {
        if (right > SCREEN_WIDTH)
            right = SCREEN_WIDTH;
        if (left < 0)
            left = 0;
        if (left < SCREEN_WIDTH)
            return (left << 8) | (u32)right;
    }
    return EMPTY_LINE_LEFT << 8;
}

/* Store a line's edges if its table offset is on screen. */
static void put_line_edges(u32 offset, u32 edges) {
    if ((u16)offset < EDGE_TABLE_SIZE)
        chatboxDiagonalEdgeTable[((u16)offset) / sizeof(*chatboxDiagonalEdgeTable)] = edges;
}

/* Build the chatbox window edge table for a circle: the circle's scanlines are written
 * in mirrored pairs, and the lines above and below it get the diagonal edge pattern. */
void build_circle_edge_table(u32 centerX, u32 centerY, u32 radius) {
    u32 line = centerY - radius;                    /* current line of the upper half */
    u32 upperOffset;
    u32 lowerOffset = (centerY + radius) * EDGE_ENTRY_SIZE - EDGE_ENTRY_SIZE;
    u32 dy = radius;                                /* distance from the center line */

    /* lines above the circle */
    if ((s16)line > 0) {
        if ((s32)(line - SCREEN_HEIGHT) >= 0) {
            /* circle starts below the screen: the whole table is outside it */
            call_win_buildDiagonalEdgeTable_sub_8006A6C(A_chatboxDiagonalEdgeTable, EDGE_TABLE_SIZE,
                                            SCREEN_HEIGHT);
            return;
        }
        call_win_buildDiagonalEdgeTable_sub_8006A6C(A_chatboxDiagonalEdgeTable, line * EDGE_ENTRY_SIZE, line);
    }

    /* the circle itself, top and bottom halves at once */
    do {
        u32 halfWidth = bios_sqrt(radius * radius - dy * dy);
        u32 edges = circle_line_edges(centerX, halfWidth);

        upperOffset = line * EDGE_ENTRY_SIZE;
        put_line_edges(upperOffset, edges);
        put_line_edges(lowerOffset, edges);

        lowerOffset -= EDGE_ENTRY_SIZE;
        dy--;
        line++;
    } while ((s32)line < (s32)centerY);

    /* lines below the circle */
    line = (u16)(line + radius);
    if (line < SCREEN_HEIGHT) {
        call_win_buildDiagonalEdgeTable_sub_8006A6C(A_chatboxDiagonalEdgeTable + line * EDGE_ENTRY_SIZE,
                                        (SCREEN_HEIGHT - line) * EDGE_ENTRY_SIZE,
                                        SCREEN_HEIGHT);
    }
}

/* sub_8006A6C(r0 = center x, r1 = center y, r2 = radius); r5 and r7 are preserved */
Next sub_8006A6C(void) {
    build_circle_edge_table(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── ow_computeCircleWindowSpan_8006B3A ── */
#define SCREEN_WIDTH_sub_8006B3A 0xF0
/* Left edge past the right edge of the screen, right edge 0: the line shows nothing of the circle. */
#define CIRCLE_SPAN_OFFSCREEN 0xFF00
/* Bits 15 (negative) and 16 (overflow) of the right-edge sum: either one hides the line. */
#define SPAN_RIGHT_EDGE_HIDDEN_MASK 0x18000
/* Bit 15 of the left-edge difference: set when the left edge lies left of the screen. */
#define SPAN_LEFT_EDGE_NEGATIVE_BIT 0x8000

/* BIOS Sqrt: integer square root. */
static u32 bios_sqrt_sub_8006B3A(u32 value) { /* register form: a BIOS call (svc 8) (noted by the tool) */
    R0 = value;
    swi_call(8);
    return R0;
}

/* Horizontal span of a circular window on one scanline, as a WINxH value (left << 8 | right).
 * rowOffset is the line's distance from the circle's center row.
 * Returns 0 if the line is outside the circle's radius. */
u32 circle_window_span(u32 centerX, u32 rowOffset, u32 radius) {
    u32 edgeY, halfWidth, rightSum, leftDiff, left, right;

    if ((s32)(rowOffset - radius) >= 0)
        return 0;

    /* Half chord length, measured at the far side of this line */
    edgeY = rowOffset + 1;
    halfWidth = bios_sqrt_sub_8006B3A(radius * radius - edgeY * edgeY);

    /* Right edge: only the low 17 bits matter; negative or overflowed hides the line */
    rightSum = halfWidth + centerX;
    if (rightSum & SPAN_RIGHT_EDGE_HIDDEN_MASK)
        return CIRCLE_SPAN_OFFSCREEN;
    right = (u16)rightSum;
    if (right >= SCREEN_WIDTH_sub_8006B3A)
        right = SCREEN_WIDTH_sub_8006B3A;

    /* Left edge: clamp to the screen's left side, hide the line if it starts past the right side */
    leftDiff = centerX - halfWidth;
    if (leftDiff & SPAN_LEFT_EDGE_NEGATIVE_BIT) {
        left = 0;
    } else {
        left = (u16)leftDiff;
        if (left >= SCREEN_WIDTH_sub_8006B3A)
            return CIRCLE_SPAN_OFFSCREEN;
    }

    return (left << 8) | right;
}

/* ow_computeCircleWindowSpan_8006B3A(r0 = center x, r1 = row offset from center, r2 = radius) -> r0 = WINxH span */
Next ow_computeCircleWindowSpan_8006B3A(void) {
    R0 = circle_window_span(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── win_buildDiagonalEdgeTable ── */
/* high half of the first window word: the vertical bounds */
#define EDGE_VERTICAL_BOUNDS 0xFFFF0000
/* second window word of every entry: the other window's bounds */
#define OTHER_WINDOW_BOUNDS 0xFFFFFF00
/* subtracting this moves the left and right bounds one pixel left */
#define BOTH_BOUNDS_ONE_PIXEL 0x101

/* Fill a window edge table backwards from its end, two words at a time, so that the
 * window edge forms a diagonal: each step the left/right bounds both drop by one pixel.
 * `size` is the table size in bytes and `edge` the left bound of the last entry.
 * Returns the final (negative) byte offset, from which the exit flags follow. */
static s32 build_diagonal_edge_table(u32 *table, u32 size, u32 edge) {
    u32 bounds = (edge << 8) | (edge + 1) | EDGE_VERTICAL_BOUNDS;  /* left << 8 | right */
    u32 offset = size - sizeof(u32);  /* in bytes; the sign ends the loop */

    do {
        table[(s32)offset >> 2] = bounds;
        offset -= sizeof(u32);
        table[(s32)offset >> 2] = OTHER_WINDOW_BOUNDS;
        bounds -= BOTH_BOUNDS_ONE_PIXEL;
        offset -= sizeof(u32);
    } while ((s32)offset >= 0);

    return offset;
}

/* win_buildDiagonalEdgeTable(r0 = table, r1 = size in bytes, r2 = edge) -> v */
Next win_buildDiagonalEdgeTable(void) {
    s32 end = build_diagonal_edge_table(G(u32, R0), R1, R2);
    SET_FLAGS_CMP((u32)end + 4, 4);   /* the loop's last `sub r1, #4` */
    RETURN_TO_CALLER();
}

/* ── SetPrimaryToolkitPointers ── */
/* CopyWords helper — the game's word-copy routine has no typed C interface yet. */
/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void copy_words_SetPrimaryToolkitPointers(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(CopyWords);
}

/* Bytes copied: ToolkitPointersEnd - ToolkitPointers (15 pointer entries). */
#define TOOLKIT_POINTERS_SIZE_SetPrimaryToolkitPointers 0x3C

/* Copy the primary toolkit pointer table (joypad, render info, camera, battle
 * state, chatbox, ...) from ROM into eToolkit.  This re-points every global
 * the toolkit uses at the start of the game's boot sequence.
 *
 * Returns the value the original leaves in r0: it pops its saved LR back off
 * the stack into r0 and returns through it, so r0 ends up holding this
 * function's own return address.  r1/r2 and the nz/c flags are simply left as
 * CopyWords left them. */
static u32 set_primary_toolkit_pointers(u32 saved_return_address) {
    copy_words_SetPrimaryToolkitPointers(A_ToolkitPointers, A_eToolkit, TOOLKIT_POINTERS_SIZE_SetPrimaryToolkitPointers);
    return saved_return_address;
}

/* SetPrimaryToolkitPointers() -> ()
 * Also leaves r10 pointing at eToolkit; callers rely on that as the frame
 * pointer base for all toolkit globals.  LR is passed in because the original
 * hands it back in r0. */
Next SetPrimaryToolkitPointers(void) {
    R0 = set_primary_toolkit_pointers(LR);
    R10 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── SetPrimaryToolkitPointersWrapper ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 unused_result_a;   /* second word the callee leaves in the result registers */
    u32 unused_result_b;   /* third word the callee leaves in the result registers */
    u32 toolkit_base;      /* eToolkit base the callee sets for the toolkit code */
} call_SetPrimaryToolkitPointers_result;
/* register form: generated wrapper: SetPrimaryToolkitPointers has no typed C interface yet */
static inline call_SetPrimaryToolkitPointers_result call_SetPrimaryToolkitPointers(void) {
    GUEST_CALL(SetPrimaryToolkitPointers);
    return (call_SetPrimaryToolkitPointers_result){ R2, R3, R10 };
}

/* Calls SetPrimaryToolkitPointers and passes back the toolkit base it sets.
 * The original wrapper only forwards the call and returns to the saved caller. */
static u32 set_primary_toolkit_pointers_SetPrimaryToolkitPointersWrapper(void) {
    return call_SetPrimaryToolkitPointers().toolkit_base;
}

/* SetPrimaryToolkitPointersWrapper: 08006C18, bn6f asm00_1.s:7981
 * inputs: lr; outputs: r10; preserved: r3 */
Next SetPrimaryToolkitPointersWrapper(void) {
    R10 = set_primary_toolkit_pointers_SetPrimaryToolkitPointersWrapper();
    RETURN_TO_CALLER();
}

/* ── RandomizeExtraToolkitPointers ── */
/* Layout constants from the disassembly. */
#define TOOLKIT_POINTERS_SIZE_RandomizeExtraToolkitPointers   0x3C   /* ToolkitPointersEnd - ToolkitPointers */
#define TOOLKIT_EXTRA_MEM_SIZE   0x35BC /* ToolkitExtraPtrsMemorySize */

/* The original compares the counter after adding 4, so the last pass runs at
 * index 0x54 and the counter is left at 0x58 when the loop exits. */
#define EXTRA_PTR_LOOP_BOUND     0x58   /* ToolkitExtraPtrsOffsetsEnd - ToolkitExtraPtrsOffsets + 4 */

/* Register values the original leaves behind in r0-r3, plus the loop counter
 * its final CMP uses (that counter is also what ends up in r1). */
typedef struct {
    u32 return_address; /* r0: the original pops its saved lr into r0 before bx r0 */
    u32 loop_index;     /* r1: loop counter left at the loop bound */
    u32 block_base;     /* r2: eGameState + stored offset */
    u32 offsets_table;  /* r3: &ToolkitExtraPtrsOffsets */
} ExtraToolkitPtrsExit;

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_get_rng_RandomizeExtraToolkitPointers(void) {
    return advance_rng_GetRNG().result;
}

u32 copy_words_copyWords_80014EC(const u32 *src, u32 *dst, u32 size, bool dst_above_src);
/* generated wrapper: copyWords_80014EC calls its typed function copy_words_copyWords_80014EC directly (C values, no guest registers) */
static inline void call_copy_words_RandomizeExtraToolkitPointers(u32 *src, u32 *dest, u32 size) {
    copy_words_copyWords_80014EC(src, dest, size, G(u32, (s32)(u32)(uintptr_t)src) < G(u32, (s32)(u32)(uintptr_t)dest));
}

/* Refill the extra toolkit pointer slots at the end of the ToolkitPointers
 * table in eGameState. The "randomization" is disabled: both the old stored
 * offset and the freshly drawn RNG offset are ANDed with 0, so the offset
 * saved to eUnusedExtraToolkitPtrsOffset is always 0 and the block copy is a
 * self-copy of eGameState. GetRNG still runs, so the RNG state advances
 * exactly as in the original. */
static void randomize_extra_toolkit_pointers(u32 return_address, u32 toolkit_pointers,
                                             ExtraToolkitPtrsExit *out) {
    u32 new_offset = call_get_rng_RandomizeExtraToolkitPointers() & 0u;                              /* drawn offset, masked to zero */
    u32 old_offset = eUnusedExtraToolkitPtrsOffset.unk_00 & 0u;  /* read, then masked to zero */

    eUnusedExtraToolkitPtrsOffset.unk_00 = new_offset;

    call_copy_words_RandomizeExtraToolkitPointers(&eToolkitExtraPtrsMemory[old_offset / sizeof(*eToolkitExtraPtrsMemory)], &eToolkitExtraPtrsMemory[new_offset / sizeof(*eToolkitExtraPtrsMemory)], TOOLKIT_EXTRA_MEM_SIZE);

    u32 ptr_table  = toolkit_pointers + TOOLKIT_POINTERS_SIZE_RandomizeExtraToolkitPointers;
    u32 block_base = A_eToolkitExtraPtrsMemory + new_offset;

    u32 index = 0;
    while (index < EXTRA_PTR_LOOP_BOUND) {
        u32 offset = ToolkitExtraPtrsOffsets[index / sizeof(*ToolkitExtraPtrsOffsets)];
        ST32(ptr_table + index, block_base + offset);
        index += 4;
    }

    out->return_address = return_address;
    out->loop_index     = index;
    out->block_base     = block_base;
    out->offsets_table  = A_ToolkitExtraPtrsOffsets;
}

/* RandomizeExtraToolkitPointers: rewrites the extra toolkit pointers after a
 * game-state reload. r10 holds the start of the ToolkitPointers table.
 * The original exits with "pop {r0}; bx r0", so r0 ends up holding the saved
 * return address (the entry lr) rather than anything the body computed. */
Next RandomizeExtraToolkitPointers(void) {
    ExtraToolkitPtrsExit out;
    randomize_extra_toolkit_pointers(LR, R10, &out);
    R0 = out.return_address;
    R1 = out.loop_index;
    R2 = out.block_base;
    R3 = out.offsets_table;
    SET_FLAGS_CMP(out.loop_index, EXTRA_PTR_LOOP_BOUND);
    RETURN_TO_CALLER();
}

/* ── SetExtraToolkitPointers ── */
/* ToolkitExtraPtrsOffsetsEnd - ToolkitExtraPtrsOffsets + 4: byte size of the offset table
 * (0x58 = 22 entries * 4 bytes). */
#define TOOLKIT_EXTRA_PTRS_TABLE_SIZE 0x58

/* Copies the toolkit's extra pointer table into the toolkit's GameStatePtr block.
 * For each word in ToolkitExtraPtrsOffsets, reads a word-sized offset, adds the
 * base of the extra memory, and stores the resulting absolute address into the
 * toolkit struct.
 *
 * Iterates over 22 entries (0x58 / 4 = 22) by stepping the byte index by 4 while
 * it is below 0x58.
 *
 * Inputs:  toolkit       = value of r10 on entry (the toolkit struct pointer).
 *          index         = value of r1 on entry (loop counter, starts at 0).
 *          base          = value of r2 on entry.
 *          offsets_addr  = value of r3 on entry.
 * Outputs: r1 = final index (after the last +4, i.e. 0x58).
 *          r2 = base unchanged.
 *          r3 = offsets_addr unchanged.
 *          r4..r7 unchanged.
 * Other regs are local to the typed function. */
static void set_extra_toolkit_pointers(u32 toolkit, u32 index, u32 base,
                                       u32 offsets_addr) {
    u32 dst = toolkit + oToolkit_GameStatePtr;
    u32 off = index;
    while ((s32)off < TOOLKIT_EXTRA_PTRS_TABLE_SIZE) {
        ST32(dst + off, LD32(offsets_addr + off) + base);
        off += 4;
    }
}

/* register form: calls no outside function; reads RAM constants via LD32 on
 * the addresses that the original's ADR/ldr pseudo-ops resolve to. */
static u32 derive_base(void) {
    u32 r3 = LD32(A_eUnusedExtraToolkitPtrsOffset);
    /* Original: r4 = 0; r3 &= r4 -> r3 = 0. */
    return A_eToolkitExtraPtrsMemory + (r3 & 0);
}

Next SetExtraToolkitPointers(void) {
    set_extra_toolkit_pointers(R10, 0, derive_base(), A_ToolkitExtraPtrsOffsets);
    R1 = TOOLKIT_EXTRA_PTRS_TABLE_SIZE;
    R2 = derive_base();
    R3 = A_ToolkitExtraPtrsOffsets;
    RETURN_TO_CALLER();
}

/* ── encryption_initAll_8006d00 ── */
/* ── helpers for external game functions ── */

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_get_rng(void) {
    return advance_rng_GetRNG().result;
}

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word(u32 addr, u32 num_bytes) {
    R0 = addr;
    R1 = num_bytes;
    GUEST_CALL(ZeroFillByWord);
}

void update_zenny_checksum_encryption_zenny_8006f54(void);
/* generated wrapper: encryption_zenny_8006f54 calls its typed function update_zenny_checksum_encryption_zenny_8006f54 directly (C values, no guest registers) */
static inline void call_init_zenny_encryption(void) {
    update_zenny_checksum_encryption_zenny_8006f54();
}

void encryption_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fac calls its typed function encryption_bugfrags directly (C values, no guest registers) */
static inline void call_init_bugfrags_encryption(void) {
    encryption_bugfrags();
}

/* register form: calls anticheat_modCardsInit_8007036 outside this file, which has no typed C interface yet */
static void init_modcards_anticheat(void) {
    GUEST_CALL(anticheat_modCardsInit_8007036);
}

/* ── internal helpers ── */

/* Fill a byte array with random XOR-keyed values, storing the bitwise complement
 * in the corresponding toolkit buffer.  Retries each byte until the masked/XORed
 * result is non-zero.  Iterates from count-1 down to 0 to match RNG call order. */
static void fill_encryption_bytes(Toolkit *toolkit, u32 field_off,
                                  u8 *target, u32 count, u32 xor_key) {
    u8 *buffer = G(u8, LD32((u32)(uintptr_t)toolkit + field_off));
    for (u32 i = count; i-- > 0; ) {
        u32 val;
        do {
            val = (call_get_rng() & 0xFF) ^ xor_key;
        } while (val == 0);
        target[i] = val;
        buffer[i] = ~val;
    }
}

/* Produce a non-zero 12-bit-random XOR encryption key. */
static u32 make_encryption_key(u32 xor_const) {
    u32 val;
    do {
        val = ((call_get_rng() << 12) >> 12) ^ xor_const;
    } while (val == 0);
    return val;
}

/* ── main logic ── */

/* Initialize all encryption subsystems:
 *   - zero and seed the toolkit extra-block pointers area
 *   - fill three byte-arrays (item names, pet names, short strings) with
 *     keyed random data mirrored into toolkit buffers
 *   - derive Zenny and BugFrag obfuscation keys, then run their inits
 *   - run the mod-cards anti-cheat initialization */
static void encryption_init_all(Toolkit *toolkit) {
    Rec_eUnusedExtraToolkitPtrsOffset *ptrs_addr = &eUnusedExtraToolkitPtrsOffset;

    /* Clear the extra-block pointer table and seed the RNG slot. */
    zero_fill_by_word((uintptr_t)ptrs_addr, 0x80);
    ptrs_addr->unk_00 = 0;
    ptrs_addr->unk_04 = call_get_rng();

    /* Fill 0x200-byte item-name table (XOR 0x6F) and 0x200-byte pet table (XOR 0x81). */
    fill_encryption_bytes(toolkit, oToolkit_Unk2004a8c_Ptr,
                          byte_20004E0, 0x200, 0x6F);
    fill_encryption_bytes(toolkit, oToolkit_Unk2004c20_Ptr,
                          byte_20008A0, 0x200, 0x81);

    /* Fill 4-byte short-string table (XOR 0xFE). */
    fill_encryption_bytes(toolkit, oToolkit_Unk2004e24_Ptr,
                          byte_2001600, 4, 0xFE);

    /* Zenny obfuscation key → initialize Zenny encryption state. */
    dword_2000060 = make_encryption_key(0x802412C);
    call_init_zenny_encryption();

    /* BugFrag obfuscation key → initialize BugFrag encryption state. */
    dword_20018B8 = make_encryption_key(0x803ED90);
    call_init_bugfrags_encryption();

    /* Mod-card anti-cheat tables. */
    init_modcards_anticheat();
}

/* ── thin adapter ── */

/* encryption_initAll_8006d00(r10 = toolkit ptr)
 * Outputs r2-r7 are pass-through (r4-r7 restored via callee-saved convention,
 * r2-r3 never written).  No flag outputs. */
Next encryption_initAll_8006d00(void) {
    encryption_init_all(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── gameState_GetUnk74_8006DEC ── */
/* gameState_GetUnk74_8006DEC: 08006DEC-08006DF6 THUMB, bn6f asm00_1.s:8268
 *
 * Returns the anti-tamper flags of the current game state.
 * The original saves and restores the callee-saved registers with push/pop,
 * so the adapter leaves them alone. */

/* Follows the toolkit's game state pointer and reads its anti-tamper flags. */
static u32 read_anti_tamper_flags(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    return game_state->AntiTamperFlags;
}

/* gameState_GetUnk74_8006DEC(toolkit = A_eToolkit) -> anti-tamper flags */
Next gameState_GetUnk74_8006DEC(void) {
    R0 = read_anti_tamper_flags();
    RETURN_TO_CALLER();
}

/* ── encryption_xorBufferWithKey_8006df6 ── */
/* XOR every byte of a buffer, from the last byte down to the first, with the
 * low byte of the cipher key word. The key word is written back afterwards,
 * unchanged. The loop always runs once, so a length of 0 touches the byte just
 * before the buffer, as the original does. */
static void encryption_xor_buffer(u8 *buffer, u32 length) {
    /* Cipher key word, kept in the unused extra toolkit pointers block. */
    u32 key = eUnusedExtraToolkitPtrsOffset.unk_04;
    /* Signed index: a length of 0 gives -1, the byte before the buffer. */
    s32 index = length - 1;

    for (;;) {
        buffer[index] ^= key;
        if (index < 1)
            break;
        index--;
    }

    eUnusedExtraToolkitPtrsOffset.unk_04 = key;
}

/* sub_8006DF6(r0 = buffer, r1 = length) -> no results, no flags */
Next encryption_xorBufferWithKey_8006df6(void) {
    encryption_xor_buffer(G(u8, R0), R1);
    RETURN_TO_CALLER();
}

/* ── encryption_save_memSetFlags_8006E0E ── */
/* Toggle every byte in [0, size) of the buffer at base with the key stored in
 * the toolkit pointer block (eUnusedExtraToolkitPtrsOffset + 4). Processes
 * indices size-1 down to 0; a size of 0 still processes one byte at index
 * 0xFFFFFFFF, as the original loop does. The key is written back unchanged. */
void xor_buffer_with_key(u8 *base, u32 size) {
    u32 key = eUnusedExtraToolkitPtrsOffset.unk_04;
    u32 index = size - 1;
    for (;;) {
        base[index] = base[index] ^ key;
        if ((s32)index < 1)
            break;
        index--;
    }
    eUnusedExtraToolkitPtrsOffset.unk_04 = key;
}

/* encryption_save_memSetFlags_8006E0E(r0 = buffer, r1 = size) -> nothing */
Next encryption_save_memSetFlags_8006E0E(void) {
    xor_buffer_with_key(G(u8, R0), R1);
    RETURN_TO_CALLER();
}

/* ── rollRngSeedIntoExtraToolkitPtrs_8006e26 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; Rec_GetRNG_result_r7 *r7; } call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){ R0, G(Rec_GetRNG_result_r7, R7) };
}

/* Keep calling GetRNG until it returns something other than 0xFFFFFFFF, then store
 * the bitwise NOT of that value at (r7 + 4), where r7 is the value GetRNG left behind.
 * GetRNG takes r7 as input, so the adapter sets it before the first call. */
static void roll_rng_into_extra_toolkit_ptrs(void) {
    call_GetRNG_result rng;
    do {
        rng = call_GetRNG();
    } while (rng.r0 == 0xFFFFFFFFu);
    rng.r7->unk_04 = ~rng.r0;
}

/* rollRngSeedIntoExtraToolkitPtrs_8006e26: 08006E26-08006E3C THUMB, bn6f asm00_1.s:8324 */
Next rollRngSeedIntoExtraToolkitPtrs_8006e26(void) {
    u32 saved_r7 = R7;                      /* r7 is callee-saved: restore it on exit */
    R7 = A_eUnusedExtraToolkitPtrsOffset;   /* the first GetRNG call sees r7 = slot base */
    roll_rng_into_extra_toolkit_ptrs();
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── encryption_copyByteXor6fToToolkitBuffer_8006e3c ── */
/* Copy one byte of the table at byte_20004E0 into the toolkit buffer at offset
 * `index`, XORed with 0x6F. The toolkit is always A_eToolkit. */
static void copy_byte_xor6f_to_toolkit_buffer(u32 index) {
    u8 *toolkit_buffer = G(u8, eToolkit.Unk2004a8c_Ptr);
    u8 table_byte = byte_20004E0[index];
    ST8((u32)(uintptr_t)toolkit_buffer + index, table_byte ^ 0x6F);
}

/* Entry point: the byte index arrives in the first argument register. The toolkit
 * is fixed at A_eToolkit, so only the index is passed on. The other registers the
 * original preserves are left alone. */
Next encryption_copyByteXor6fToToolkitBuffer_8006e3c(void) {
    copy_byte_xor6f_to_toolkit_buffer(R0);
    RETURN_TO_CALLER();
}

/* ── encryption_navicustMaybe_8006e50 ── */
/* encryption_navicustMaybe_8006e50: compares a navicust table byte (XORed with 0x6F)
 * with the toolkit table byte at the same index.
 * Match: the index is returned unchanged and the flags come from an equal compare (Z set, N clear).
 * Mismatch: 1 is returned, and the flags are those of a MOVS of 1
 * (N clear, Z clear), which overwrites the compare flags. */
typedef struct {
    u32 value;        /* returned value: the index on match, 1 on mismatch */
    u32 flag_result;  /* value whose N/Z the adapter sets: 0 on match, 1 on mismatch */
} NavicustByteCheck;

static NavicustByteCheck navicust_check_byte(u32 index) {
    NavicustByteCheck check;
    u32 navicust_byte = byte_20004E0[index] ^ 0x6F;
    u8 *toolkit_table = G(u8, eToolkit.Unk2004a8c_Ptr);
    u32 toolkit_byte = toolkit_table[index];

    if (navicust_byte == toolkit_byte) {
        check.value = index;
        check.flag_result = 0;   /* equal bytes: difference is 0, so N clear and Z set */
    } else {
        check.value = 1;
        check.flag_result = 1;   /* result 1: N clear and Z clear */
    }
    return check;
}

/* encryption_navicustMaybe_8006e50(index) -> index or 1, N/Z from flag_result */
Next encryption_navicustMaybe_8006e50(void) {
    NavicustByteCheck check = navicust_check_byte(R0);
    R0 = check.value;
    SET_FLAGS_NZ(check.flag_result);
    RETURN_TO_CALLER();
}

/* ── encryption_applyPack_8006e70 ── */
/* Key byte XORed into each pack byte before it is written to the toolkit buffer. */
#define PACK_XOR_KEY 0x81

/* For one pack byte: read it from the key table at byte_20008A0, XOR it with
 * PACK_XOR_KEY, and store it at buffer + index, where buffer is the pointer
 * stored in the toolkit at oToolkit_Unk2004c20_Ptr. */
void encryption_apply_pack_byte(u32 index) {
    u8 *buffer = G(u8, eToolkit.Unk2004c20_Ptr);
    u8 table_byte = byte_20008A0[index];
    buffer[index] = table_byte ^ PACK_XOR_KEY;
}

/* encryption_applyPack_8006e70(r0 = index).
 * Registers r1-r7 are preserved, so the adapter writes no outputs. */
Next encryption_applyPack_8006e70(void) {
    encryption_apply_pack_byte(R0);
    RETURN_TO_CALLER();
}

/* ── encryption_testPack_8006e84 ── */
/* encryption_testPack_8006e84: 08006E84-08006EA4 THUMB, bn6f asm00_1.s:8406.
 * Compares the byte at table[index] (xor 0x81) with the byte at the same index
 * in the pack buffer that the toolkit's Unk2004c20 pointer refers to.
 * Match: the index is returned unchanged and the flags come from the CMP (Z set).
 * Mismatch: 1 is returned and the flags come from MOVS #1 (Z clear).
 * The original's push/pop of the other saved registers is not reproduced. */


PackByteCheck check_pack_byte(u32 index) {
    PackByteCheck result;
    u8 *pack_ptr = G(u8, eToolkit.Unk2004c20_Ptr);
    u32 expected = byte_20008A0[index] ^ 0x81;
    u32 stored = pack_ptr[index];

    if (expected == stored) {
        result.return_value = index;   /* match: the index comes back unchanged */
        result.flag_result = 0;        /* CMP of equal values: Z set, N clear */
    } else {
        result.return_value = 1;       /* mismatch: return 1 */
        result.flag_result = 1;        /* MOVS of 1: Z clear, N clear */
    }
    return result;
}

/* encryption_testPack_8006e84(index) -> return value, flags NZ.
 * The other saved registers are restored by the original, so the adapter leaves them alone. */
Next encryption_testPack_8006e84(void) {
    PackByteCheck check = check_pack_byte(R0);
    R0 = check.return_value;
    SET_FLAGS_NZ(check.flag_result);
    RETURN_TO_CALLER();
}

/* ── pack_hasChipOfCode_8006EA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_encryption_testPack_8006e84_pack_hasChipOfCode_8006EA4(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return result.flag_result == 0;
}

typedef struct { u32 r0; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ R0 };
}

typedef struct { u32 r0; } call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_result;
/* register form: generated wrapper: getOffsetToQuantityOfChipCodeMaybe_8021c7c has no typed C interface yet */
static inline call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_result call_getOffsetToQuantityOfChipCodeMaybe_8021c7c(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getOffsetToQuantityOfChipCodeMaybe_8021c7c);
    return (call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_result){ R0 };
}

/* The game code a chip may carry: 0xFF stands for "any code". */
#define CHIP_CODE_ANY 0xFF
#define CHIP_CODE_SLOTS 4   /* ChipData starts with the chip's 4 possible codes */

/* Is the chip in the player's pack with the given code (or any code when
 * code == CHIP_CODE_ANY)? Returns 0 if it is, 1 if not, as the original does. */
static u32 pack_has_chip_of_code(u32 chip, u32 code) {
    /* The pack failed its integrity check: treat the chip as missing. */
    if (!call_encryption_testPack_8006e84_pack_hasChipOfCode_8006EA4(chip))
        return 1;

    if (code == CHIP_CODE_ANY)
        return 0;

    /* The chip must be able to come in this code at all. */
    u32 chip_data = call_getChip8021DA8(chip).r0;
    bool code_valid = false;
    for (u32 slot = 0; slot < CHIP_CODE_SLOTS; slot++) {
        if (LD8(chip_data + slot) == code) {
            code_valid = true;
            break;
        }
    }
    if (!code_valid)
        return 1;

    /* And the pack must hold at least one copy in that code. */
    u32 quantity_ptr = call_getOffsetToQuantityOfChipCodeMaybe_8021c7c(chip, code).r0;
    return LD8(quantity_ptr) != 0 ? 0 : 1;
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } SavedRegs_pack_hasChipOfCode_8006EA4;

/* register form: the original pushes r1-r7 on entry and pops them on return, so callers
 * see them unchanged although the callees (encryption_testPack overwrites r3-r7) do not
 * preserve them; these registers must be captured and restored around the typed call. */
static SavedRegs_pack_hasChipOfCode_8006EA4 save_r1_to_r7(void) {
    SavedRegs_pack_hasChipOfCode_8006EA4 saved = { R1, R2, R3, R4, R5, R6, R7 };
    return saved;
}

/* register form: restores r1-r7 as the original's `pop {r1-r7,pc}` does. */
static void restore_r1_to_r7(SavedRegs_pack_hasChipOfCode_8006EA4 saved) {
    R1 = saved.r1; R2 = saved.r2; R3 = saved.r3; R4 = saved.r4;
    R5 = saved.r5; R6 = saved.r6; R7 = saved.r7;
}

/* pack_hasChipOfCode_8006EA4(r0 = chip, r1 = code) -> r0 / Z set when the chip is held */
Next pack_hasChipOfCode_8006EA4(void) {
    SavedRegs_pack_hasChipOfCode_8006EA4 saved = save_r1_to_r7();
    u32 result = pack_has_chip_of_code(R0, R1);
    restore_r1_to_r7(saved);
    R0 = result;
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── validateChipCode_8006EE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_encryption_testPack_8006e84_validateChipCode_8006EE8(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return result.flag_result == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_validateChipCode_8006EE8(u32 which_chip) {
    return G(u8, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Returns 1 if the chip at this index can't use this code, 0 if it can.
 * The code is accepted when the chip passes the pack test and the code is
 * not 0xFF and not one of the chip's four code bytes. */
static u32 validate_chip_code(u32 chipIndex, u32 code) {
    /* Pack test failed: nothing to check against. */
    if (!call_encryption_testPack_8006e84_validateChipCode_8006EE8(chipIndex))
        return 1;

    /* 0xFF is the empty slot marker and is always valid. */
    if (code == 0xFF)
        return 0;

    /* A code matching any of the chip's four code bytes is valid. */
    u8 *chipData = call_getChip8021DA8_validateChipCode_8006EE8(chipIndex);
    for (u32 offset = 0; offset < 4; offset++) {
        if (chipData[offset] == code)
            return 0;
    }
    return 1;
}

/* validateChipCode_8006EE8(r0 = chip index, r1 = code) -> r0 (0 valid, 1 invalid).
 * The original pops r1-r7 back to their entry values, so r1 and r2 are restored here. */
Next validateChipCode_8006EE8(void) {
    u32 code = R1;
    u32 entryR2 = R2;
    R0 = validate_chip_code(R0, code);
    /* register form: the callees may change r1 and r2; the original's pop restores
     * them to their entry values, which C cannot express through the wrappers. */
    R1 = code;
    R2 = entryR2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chip_isChipCodeAcceptable_8006F1E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Encryption80070eResult encryption_80070e6_compare(u32 index, Toolkit *base_r10);
/* generated wrapper: encryption_80070e6 calls its typed function encryption_80070e6_compare directly (C values, no guest registers) */
static inline bool call_encryption_80070e6(u32 index) {
    Encryption80070eResult result = encryption_80070e6_compare(index, &eToolkit);
    return result.flags == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_sub_8006F1E(u32 which_chip) {
    return G(u8, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

#define CHIP_CODE_COUNT 4    /* codes listed at the start of each ChipData entry */
#define CHIP_CODE_ANY_sub_8006F1E   0xFF /* code that is accepted for every chip */

/* Check a chip/code pair. Returns 0 if it is acceptable, 1 if it is rejected:
 * either encryption_80070e6 reports non-zero for the chip, or the code is not
 * one of the chip's listed codes. */
u32 is_chip_code_invalid(u32 chip_id, u32 code) {
    if (!call_encryption_80070e6(chip_id))
        return 1;

    if (code == CHIP_CODE_ANY_sub_8006F1E)
        return 0;

    u8 *chip_data = call_getChip8021DA8_sub_8006F1E(chip_id);
    for (u32 i = 0; i < CHIP_CODE_COUNT; i++) {
        if (chip_data[i] == code)
            return 0;
    }
    return 1;
}

/* chip_isChipCodeAcceptable_8006F1E(r0 = chip id, r1 = chip code) -> Z set if the pair is acceptable */
Next chip_isChipCodeAcceptable_8006F1E(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r5 = R5; /* the callees overwrite these */
    R0 = is_chip_code_invalid(R0, R1);
    R1 = saved_r1;
    R2 = saved_r2;
    R5 = saved_r5;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── encryption_zenny_8006f54 ── */
/* encryption_zenny_8006f54: 08006F54-08006F78 THUMB, bn6f asm00_1.s:8540.
 * Refreshes the Zenny checksum mirror (when the anti-tamper bit 0 is clear),
 * then XORs the protected Zenny value with the key at dword_2000060 and stores
 * the result through the toolkit's output pointer. The original saves and
 * restores the caller's registers, so none change here. */
void update_zenny_checksum_encryption_zenny_8006f54(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_zenny = game_state->ProtectedZenny;
    u32 anti_tamper_flags = game_state->AntiTamperFlags;

    /* Store the inverted Zenny as a mirror unless the anti-tamper flag bit is set. */
    if ((anti_tamper_flags & 1) == 0)
        game_state->ZennyChecksumMirror = ~protected_zenny;

    /* Encrypt the Zenny value with the global key and publish it. */
    u32 key = dword_2000060;
    u32 *out_ptr = G(u32, eToolkit.Unk2005028_Ptr);
    *out_ptr = protected_zenny ^ key;
}

/* Thin adapter. No register outputs are written, so the caller's
 * registers and flags are left as they were. */
Next encryption_zenny_8006f54(void) {
    update_zenny_checksum_encryption_zenny_8006f54();
    RETURN_TO_CALLER();
}

/* ── encryption_zenny_8006f78 ── */
/* Anti-tamper check on the protected Zenny value. If the protected copy doesn't match
 * the inverted checksum mirror, set bit 0 of the anti-tamper flags. Then compare the
 * protected value, XORed with the key at dword_2000060, against the expected value
 * held by the toolkit. Returns 0 if they match, 1 if not. */
u32 check_zenny_encryption(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_zenny = game_state->ProtectedZenny;
    u32 checksum_mirror = game_state->ZennyChecksumMirror;

    if (protected_zenny != ~checksum_mirror) {
        u32 flags = game_state->AntiTamperFlags;
        game_state->AntiTamperFlags = flags | 1;
    }

    u32 key = dword_2000060;
    u32 decrypted_zenny = protected_zenny ^ key;
    u32 expected_zenny = LD32(eToolkit.Unk2005028_Ptr);

    if (decrypted_zenny == expected_zenny)
        return 0;
    return 1;
}

/* encryption_zenny_8006f78 -> flags only.
 * The toolkit is always A_eToolkit. Only the flags leave this function: Z is set when
 * the values match, N is always clear. Returning 0 or 1 from the typed function gives
 * exactly those flags through SET_FLAGS_NZ. */
Next encryption_zenny_8006f78(void) {
    u32 mismatch = check_zenny_encryption();
    SET_FLAGS_NZ(mismatch);
    RETURN_TO_CALLER();
}

/* ── encryption_bugfrags_8006fac ── */
/* Re-encrypt the protected bugfrags counter into the toolkit's output slot.
 * Refreshes the obfuscated copy (~value) unless bit 1 of the anti-tamper flags is set.
 * Then writes (protected bugfrags XOR the key at dword_20018B8) to the pointer
 * stored at the toolkit's output pointer field. */
void encryption_bugfrags(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_bugfrags = game_state->ProtectedBugfrags;
    u32 anti_tamper_flags = game_state->AntiTamperFlags;

    /* Bit 1 of the anti-tamper flags suppresses refreshing the obfuscated copy. */
    if ((anti_tamper_flags & 2) == 0)
        game_state->ProtectedBugfragsObfuscated = ~protected_bugfrags;

    u32 key = dword_20018B8;
    u32 *output_ptr = G(u32, eToolkit.Unk2005030_Ptr);
    *output_ptr = protected_bugfrags ^ key;
}

/* encryption_bugfrags_8006fac(lr = return address). The toolkit is always A_eToolkit.
 * The saved and restored general registers are left unchanged by the original's push/pop. */
Next encryption_bugfrags_8006fac(void) {
    encryption_bugfrags();
    RETURN_TO_CALLER();
}

/* ── encryption_bugfrags_8006fd0 ── */
/* Result of the bugfrag check. The adapter sets the flags from the final compare
 * (cmp_a vs cmp_b) and then the mismatch flag, so N/Z come from the mismatch and
 * C/V from the compare. */

/* Verifies the protected bugfrags against their obfuscated copy and the XOR key.
 * If the two stored copies disagree, the anti-tamper flag (bit 1) is set. */
BugfragCheck verify_protected_bugfrags(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_frags = game_state->ProtectedBugfrags;
    u32 obfuscated = game_state->ProtectedBugfragsObfuscated;

    /* The protected copy must be the bitwise inverse of the obfuscated copy. */
    if (protected_frags != ~obfuscated) {
        u32 anti_tamper = game_state->AntiTamperFlags;
        game_state->AntiTamperFlags = anti_tamper | 2;
    }

    /* Decode with the global key and compare against the toolkit's expected value. */
    u32 key = dword_20018B8;
    u32 decoded = protected_frags ^ key;
    u32 expected = LD32(eToolkit.Unk2005030_Ptr);

    BugfragCheck check;
    check.decoded_frags = decoded;
    check.expected_frags = expected;
    check.mismatch = (decoded != expected) ? 1 : 0;
    return check;
}

/* encryption_bugfrags_8006fd0: r10 = toolkit. Result is only in the flags;
 * r0-r7 are restored by the original's pop and so are left unchanged. */
Next encryption_bugfrags_8006fd0(void) {
    BugfragCheck check = verify_protected_bugfrags();
    SET_FLAGS_CMP(check.decoded_frags, check.expected_frags);
    SET_FLAGS_NZ(check.mismatch);
    RETURN_TO_CALLER();
}

/* ── anticheat_modCardsSet_8007004 ── */
/*
 * anticheat_modCardsSet_8007004: Writes one decoded byte into a card-related buffer. The byte is read from a
 * scrambled table (XOR 0x8D) at an index supplied by encryption_800708c.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08007004-0800701C
 * THUMB, bn6f asm00_1.s:8769). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is anticheat_modCardsSet_8007004_typed) */
static Next L_anticheat_modCardsSet_8007004(void) {
#define SAVE do { R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08007004: push {r1-r7,lr} */
    { u32 a = SP - 32; SP = a;
      ST32(a, r1);
      ST32(a + 4, r2);
      ST32(a + 8, r3);
      ST32(a + 12, r4);
      ST32(a + 16, r5);
      ST32(a + 20, r6);
      ST32(a + 24, r7);
      ST32(a + 28, lr);
    }
    /* 08007006: bl encryption_800708c */
    {  SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x800700A | 1u; CALL_LEAF(encryption_800708c, 0x800700A); SYNC_CHECK(0x800700A, R1, R2, R3, R4, R5, R6); r0 = R0; lr = LR; RET_ASSERT(0x800700A); }
    /* 0800700A: ldr r5, off_8007088 // =byte_2000670 */
    r5 = A_byte_2000670;
    /* 0800700C: mov r7, r10 */
    r7 = r10;
    /* 0800700E: mov r1, #0x8c */
    r1 = 0x8C;
    /* 08007010: ldr r7, [r7,r1] */
    r7 = LD32(r7 + r1);
    /* 08007012: ldrb r1, [r5,r0] */
    r1 = LD8(r5 + r0);
    /* 08007014: mov r2, #0x8d */
    r2 = 0x8D;
    /* 08007016: eor r1, r2 */
    r1 = r1 ^ r2;
    /* 08007018: strb r1, [r7,r0] */
    ST8(r7 + r0, r1);
    /* 0800701A: pop {r1-r7,pc} */
    { u32 a = SP;
      r1 = LD32(a);
      r2 = LD32(a + 4);
      r3 = LD32(a + 8);
      r4 = LD32(a + 12);
      r5 = LD32(a + 16);
      r6 = LD32(a + 20);
      r7 = LD32(a + 24);
      u32 t = LD32(a + 28);
      SP = a + 32;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void anticheat_modCardsSet_8007004_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_anticheat_modCardsSet_8007004);
    LR = return_address;
}

/*
 * anticheat_modCardsSet_8007004(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next anticheat_modCardsSet_8007004(void) {
    anticheat_modCardsSet_8007004_typed(R0, R1);
    return DONE;
}

/* ── anticheat_modCardsUnset_800701c ── */
/*
 * anticheat_modCardsUnset_800701c: Writes the inverted decoded byte into a second card-related buffer. It is
 * the counterpart of the Set version, using a different buffer pointer and the same scrambled table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800701C-08007036
 * THUMB, bn6f asm00_1.s:8786). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is anticheat_modCardsUnset_800701c_typed) */
static Next L_anticheat_modCardsUnset_800701c(void) {
#define SAVE do { R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 0800701C: push {r1-r7,lr} */
    { u32 a = SP - 32; SP = a;
      ST32(a, r1);
      ST32(a + 4, r2);
      ST32(a + 8, r3);
      ST32(a + 12, r4);
      ST32(a + 16, r5);
      ST32(a + 20, r6);
      ST32(a + 24, r7);
      ST32(a + 28, lr);
    }
    /* 0800701E: bl encryption_800708c */
    {  SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x8007022 | 1u; CALL_LEAF(encryption_800708c, 0x8007022); SYNC_CHECK(0x8007022, R1, R2, R3, R4, R5, R6); r0 = R0; lr = LR; RET_ASSERT(0x8007022); }
    /* 08007022: ldr r5, off_8007088 // =byte_2000670 */
    r5 = A_byte_2000670;
    /* 08007024: mov r7, r10 */
    r7 = r10;
    /* 08007026: mov r1, #oToolkit_Unk2005038_Ptr */
    r1 = oToolkit_Unk2005038_Ptr;
    /* 08007028: ldr r7, [r7,r1] */
    r7 = LD32(r7 + r1);
    /* 0800702A: ldrb r1, [r5,r0] */
    r1 = LD8(r5 + r0);
    /* 0800702C: mov r2, #0x8d */
    r2 = 0x8D;
    /* 0800702E: eor r1, r2 */
    r1 = r1 ^ r2;
    /* 08007030: mvn r1, r1 */
    r1 = ~r1;
    /* 08007032: strb r1, [r7,r0] */
    ST8(r7 + r0, r1);
    /* 08007034: pop {r1-r7,pc} */
    { u32 a = SP;
      r1 = LD32(a);
      r2 = LD32(a + 4);
      r3 = LD32(a + 8);
      r4 = LD32(a + 12);
      r5 = LD32(a + 16);
      r6 = LD32(a + 20);
      r7 = LD32(a + 24);
      u32 t = LD32(a + 28);
      SP = a + 32;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void anticheat_modCardsUnset_800701c_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_anticheat_modCardsUnset_800701c);
    LR = return_address;
}

/*
 * anticheat_modCardsUnset_800701c(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next anticheat_modCardsUnset_800701c(void) {
    anticheat_modCardsUnset_800701c_typed(R0, R1);
    return DONE;
}

/* ── anticheat_modCardsInit_8007036 ── */
/* anticheat_modCardsInit_8007036:
 * Builds the 256-byte table at byte_2000670 used by the card-modification
 * anticheat check. For every index (filled top-down from 0xFF to 0) a random
 * byte is rolled until it differs from 0x8D; the visible table stores
 * byte ^ 0x8D while the hidden shadow buffer (r10 ->
 * oToolkit_Unk2005038_Ptr) stores the bitwise complement, letting the game
 * cross-check the two copies later. */
Next anticheat_modCardsInit_8007036(void) {
    u8 *shadowTable = G(u8, LD32(R10 + oToolkit_Unk2005038_Ptr));
    u32 modCardsTable = A_byte_2000670;

    /* Caller registers that the RNG helper is free to clobber (r0-r3);
     * r4-r7 are kept in locals so the loop survives the call. */
    u32 saveR1 = R1, saveR2 = R2, saveR3 = R3;
    u32 saveR4 = R4, saveR5 = R5, saveR6 = R6, saveR7 = R7;

    s32 i;
    for (i = 0xFF; i >= 0; i--) {
        u8 entry;
        do {
            R7 = (u32)i;            /* the helper observes the current index */
            GUEST_CALL(GetRNG);
            entry = (u8)(R0 ^ 0x8D);
        } while (entry == 0);       /* reroll 0x8D: entry must be nonzero */

        ST8(modCardsTable + (u32)i, entry);
        ST8((u32)(uintptr_t)shadowTable + (u32)i, (u8)~entry);
    }

    R1 = saveR1; R2 = saveR2; R3 = saveR3;
    R4 = saveR4; R5 = saveR5; R6 = saveR6; R7 = saveR7;
    RETURN_TO_CALLER();
}

/* ── anticheat_modCardsTest_8007068 ── */
/*
 * anticheat_modCardsTest_8007068: Checks one stored mod-card byte against an expected value. It returns 0 when
 * they match and 1 when they differ, which points to a tamper check.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08007068-0800708C
 * THUMB, bn6f asm00_1.s:8840). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is anticheat_modCardsTest_8007068_typed) */
static Next L_anticheat_modCardsTest_8007068(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08007068: push {r1-r7,lr} */
    { u32 a = SP - 32; SP = a;
      ST32(a, r1);
      ST32(a + 4, r2);
      ST32(a + 8, r3);
      ST32(a + 12, r4);
      ST32(a + 16, r5);
      ST32(a + 20, r6);
      ST32(a + 24, r7);
      ST32(a + 28, lr);
    }
    /* 0800706A: bl encryption_800708c */
    {  SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x800706E | 1u; CALL_LEAF(encryption_800708c, 0x800706E); SYNC_CHECK(0x800706E, R1, R2, R3, R4, R5, R6); r0 = R0; lr = LR; RET_ASSERT(0x800706E); }
    /* 0800706E: ldr r5, off_8007088 // =byte_2000670 */
    r5 = A_byte_2000670;
    /* 08007070: mov r7, r10 */
    r7 = r10;
    /* 08007072: mov r1, #oToolkit_Unk2005038_Ptr */
    r1 = oToolkit_Unk2005038_Ptr;
    /* 08007074: ldr r7, [r7,r1] */
    r7 = LD32(r7 + r1);
    /* 08007076: ldrb r1, [r5,r0] */
    r1 = LD8(r5 + r0);
    /* 08007078: mov r2, #0x8d */
    r2 = 0x8D;
    /* 0800707A: eor r1, r2 */
    r1 = r1 ^ r2;
    /* 0800707C: ldrb r2, [r7,r0] */
    r2 = LD8(r7 + r0);
    /* 0800707E: cmp r1, r2 */
    if (r1 == r2) goto L_08007084;
    /* 08007080: beq locret_8007084 */
    /* 08007082: mov r0, #1 */
    r0 = 1;
L_08007084:;
    /* 08007084: pop {r1-r7,pc} */
    { u32 a = SP;
      r1 = LD32(a);
      r2 = LD32(a + 4);
      r3 = LD32(a + 8);
      r4 = LD32(a + 12);
      r5 = LD32(a + 16);
      r6 = LD32(a + 20);
      r7 = LD32(a + 24);
      u32 t = LD32(a + 28);
      SP = a + 32;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void anticheat_modCardsTest_8007068_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_anticheat_modCardsTest_8007068);
    LR = return_address;
}

/*
 * anticheat_modCardsTest_8007068(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next anticheat_modCardsTest_8007068(void) {
    anticheat_modCardsTest_8007068_typed(R0, R1);
    return DONE;
}

/* ── encryption_800708c ── */
/*
 * encryption_800708c: Looks up a 16-bit key in a fixed table of four key and value pairs. It returns the
 * matching value plus a given offset, and it loops forever if the key is missing.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800708C-080070BC
 * THUMB, bn6f asm00_1.s:8864). Contract: inputs r0 r1 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is encryption_800708c_typed) */
static Next L_encryption_800708c(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0800708C: push {r1-r7,lr} */
    { u32 a = SP - 32; SP = a;
      ST32(a, r1);
      ST32(a + 4, r2);
      ST32(a + 8, r3);
      ST32(a + 12, r4);
      ST32(a + 16, r5);
      ST32(a + 20, r6);
      ST32(a + 24, r7);
      ST32(a + 28, lr);
    }
    /* 0800708E: ldr r7, off_80070A8 // =word_80070AC */
    r7 = A_word_80070AC;
    /* 08007090: mov r4, #0 */
    r4 = 0;
L_08007092:;
    /* 08007092: ldrh r3, [r7] */
    r3 = LD16(r7);
    /* 08007094: cmp r3, r0 */
    if (r3 == r0) goto L_080070A2;
    /* 08007096: beq loc_80070A2 */
    /* 08007098: add r7, #4 */
    r7 = r7 + 4;
    /* 0800709A: add r4, #1 */
    r4 = r4 + 1;
    /* 0800709C: cmp r4, #4 */
    if ((s32)r4 < (s32)4) goto L_08007092;
    /* 0800709E: blt loc_8007092 */
L_080070A0:;
    /* 080070A0: b loc_80070A0 */
    goto L_080070A0;
L_080070A2:;
    /* 080070A2: ldrh r3, [r7,#2] */
    r3 = LD16(r7 + 2);
    /* 080070A4: add r0, r3, r1 */
    r0 = r3 + r1;
    /* 080070A6: pop {r1-r7,pc} */
    { u32 a = SP;
      r1 = LD32(a);
      r2 = LD32(a + 4);
      r3 = LD32(a + 8);
      r4 = LD32(a + 12);
      r5 = LD32(a + 16);
      r6 = LD32(a + 20);
      r7 = LD32(a + 24);
      u32 t = LD32(a + 28);
      SP = a + 32;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 encryption_800708c_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_encryption_800708c);
    LR = return_address;
    return R0;
}

/*
 * encryption_800708c(r0 = a0, r1 = a1) -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next encryption_800708c(void) {
    R0 = encryption_800708c_typed(R0, R1);
    return DONE;
}

/* ── encryption_80070bc ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* encryption_80070bc: 080070BC-080070E6 THUMB, bn6f asm00_1.s:8892 */

#define ENCRYPT_FLAG_BASE 0x2020   /* first event flag of the scrambled range */
#define ENCRYPT_COUNT     0x200    /* number of flags, and of bytes, to process */
#define ENCRYPT_KEY       0xFE     /* XOR key applied to each source byte */

/* For each flag in the range that is set, copy the matching byte from
 * byte_2001600 into the toolkit's output buffer, XORed with the key. */
void encrypt_flagged_bytes(void) {
    for (u32 i = 0; i < ENCRYPT_COUNT; i++) {
        u32 flag = ENCRYPT_FLAG_BASE + i;

        /* TestEventFlag: Z is set when the flag is clear, so skip those. */
        if (call_TestEventFlag(flag))
            continue;

        u8 *buffer = G(u8, eToolkit.Unk2004e24_Ptr);
        u8 plain = byte_2001600[i];
        buffer[i] = plain ^ ENCRYPT_KEY;
    }
}

/* The TestEventFlag wrapper overwrites r1 and r3, but the original's
 * push/pop leaves them as they were on entry, so restore them here. */
Next encryption_80070bc(void) {
    u32 saved_r1 = R1;
    u32 saved_r3 = R3;
    encrypt_flagged_bytes();
    R1 = saved_r1;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── encryption_80070e6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_encryption_testPack_8006e84(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return result.flag_result == 0;
}

/* Result of encryption_80070e6: r0 for the adapter, and the value whose N/Z
 * flags it must set (0 gives Z set, 1 gives Z clear, N clear in both cases). */

/* Check one table entry. Returns r0 unchanged when the callee's Z flag is set
 * or the two bytes match (Z set); returns 1 with Z clear on a mismatch.
 * Z set always implies N clear for a flag-setting result, so the flag value 0
 * covers the callee's flags on the early-exit path. */
Encryption80070eResult encryption_80070e6_compare(u32 index, Toolkit *base_r10) {
    Encryption80070eResult result;
    result.r0 = index;
    result.flags = 0;

    if (call_encryption_testPack_8006e84(index))
        return result;

    u8 *table = G(u8, base_r10->Unk2004e24_Ptr);
    u8 expected = byte_2001600[index] ^ 0xFE;
    u8 actual = table[index];

    if (expected == actual)
        return result;

    result.r0 = 1;
    result.flags = 1;
    return result;
}

/* encryption_80070e6(r0 = index, r10 = base) -> r0; sets nz */
Next encryption_80070e6(void) {
    Encryption80070eResult result = encryption_80070e6_compare(R0, G(Toolkit, R10));
    R0 = result.r0;
    SET_FLAGS_NZ(result.flags);
    RETURN_TO_CALLER();
}

/* ── encryption_800710a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_encryption_800710a(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

Encryption80070eResult encryption_80070e6_compare(u32 index, Toolkit *base_r10);
/* generated wrapper: encryption_80070e6 calls its typed function encryption_80070e6_compare directly (C values, no guest registers) */
static inline bool call_encryption_80070e6_encryption_800710a(u32 index) {
    Encryption80070eResult result = encryption_80070e6_compare(index, &eToolkit);
    return result.flags == 0;
}

PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_encryption_testPack_8006e84_encryption_800710a(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return result.flag_result == 0;
}

enum {
    ENCRYPTION_FLAG_COUNT   = 0x200,
    ENCRYPTION_FLAGS_FIRST  = 0x2020,
    ENCRYPTION_FLAGS_SECOND = 0x2220,
    ENCRYPTION_FLAGS_PACK   = 0x1E20
};

/* For every set event flag in the block, run encryption_80070e6 on its index.
 * True as soon as one of those checks reports a non-zero result. */
static bool any_flagged_entry_fails(u32 firstFlag) {
    s32 i;

    for (i = 0; i < ENCRYPTION_FLAG_COUNT; i++) {
        if (!call_TestEventFlag_encryption_800710a(firstFlag + i) && !call_encryption_80070e6_encryption_800710a(i))
            return true;
    }
    return false;
}

/* Same scan for the pack flags, checked with encryption_testPack_8006e84. */
static bool any_flagged_pack_entry_fails(u32 firstFlag) {
    s32 i;

    for (i = 0; i < ENCRYPTION_FLAG_COUNT; i++) {
        if (!call_TestEventFlag_encryption_800710a(firstFlag + i) && !call_encryption_testPack_8006e84_encryption_800710a(i))
            return true;
    }
    return false;
}

/* Run all three scans in order, stopping at the first failure.
 * Returns 1 if any check failed, else 0. */
u32 check_encryption_entries(void) {
    if (any_flagged_entry_fails(ENCRYPTION_FLAGS_FIRST))
        return 1;
    if (any_flagged_entry_fails(ENCRYPTION_FLAGS_SECOND))
        return 1;
    if (any_flagged_pack_entry_fails(ENCRYPTION_FLAGS_PACK))
        return 1;
    return 0;
}

/* encryption_800710a() -> nz (NE if a check failed); r1-r7 keep their entry values */
Next encryption_800710a(void) {
    u32 entryR1 = R1, entryR2 = R2, entryR3 = R3, entryR4 = R4,
        entryR5 = R5, entryR6 = R6, entryR7 = R7;
    u32 failed = check_encryption_entries();
    R1 = entryR1, R2 = entryR2, R3 = entryR3, R4 = entryR4,
    R5 = entryR5, R6 = entryR6, R7 = entryR7;
    SET_FLAGS_NZ(failed);
    RETURN_TO_CALLER();
}

/* ── sub_800718C ── */
/*
 * sub_800718C: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800718C-08007194
 * THUMB, bn6f asm00_1.s:9018). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800718C_typed) */
static Next L_sub_800718C(void) {
#define SAVE do { R1 = r1; } while (0)
#define LOAD do { r1 = R1; lr = LR; } while (0)
    u32 r1 = R1, lr = LR;
    /* 0800718C: ldr r1, off_80071BC // =flags32_20093A4 */
    r1 = A_flags32_20093A4;
    /* 0800718E: ldr r1, [r1] */
    r1 = LD32(r1);
    /* 08007190: tst r0, r1 */
    /* 08007192: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_800718C_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_800718C);
    LR = return_address;
}

/*
 * sub_800718C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800718C(void) {
    sub_800718C_typed(R0);
    return DONE;
}

/* ── get_flags32_20093A4 ── */
/*
 * get_flags32_20093A4: Returns the 32-bit word stored at the flags32_20093A4 location in RAM. It is a plain
 * getter with no arguments.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08007194-0800719A
 * THUMB, bn6f asm00_1.s:9028). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is get_flags32_20093A4_typed) */
static Next L_get_flags32_20093A4(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
    /* 08007194: ldr r0, off_80071C0 // =flags32_20093A4 */
    r0 = A_flags32_20093A4;
    /* 08007196: ldr r0, [r0] */
    r0 = LD32(r0);
    /* 08007198: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void get_flags32_20093A4_typed(void) {
    u32 return_address = LR;
    run(L_get_flags32_20093A4);
    LR = return_address;
}

/*
 * get_flags32_20093A4() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next get_flags32_20093A4(void) {
    get_flags32_20093A4_typed();
    return DONE;
}

/* ── set_flags32_20093A4 ── */
/* Set the given bits in the global flags32 word.
 * The original's ORR also updates N/Z, but callers don't use them. */
static void set_flags32_bits(u32 bits) {
    /* The header declares no global for this flags word */
    u32 flags = flags32_20093A4;
    flags32_20093A4 = flags | bits;
}

/* set_flags32_20093A4(r0 = flags) -> void */
Next set_flags32_20093A4(void) {
    set_flags32_bits(R0);
    RETURN_TO_CALLER();
}

/* ── clear_flags32_20093A4 ── */
/* Clear the bits set in mask from the global flags32 word. */
void clear_flags32(u32 mask) {
    u32 flags = flags32_20093A4;
    flags32_20093A4 = flags & ~mask;
}

/* clear_flags32_20093A4(r0 = mask) -> void */
Next clear_flags32_20093A4(void) {
    clear_flags32(R0);
    RETURN_TO_CALLER();
}

/* ── assign_flags32_20093A4 ── */
/*
 * assign_flags32_20093A4: Stores the value it is given into the global 32-bit flags word at flags32_20093A4.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080071AE-080071B4
 * THUMB, bn6f asm00_1.s:9062). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is assign_flags32_20093A4_typed) */
static Next L_assign_flags32_20093A4(void) {
#define SAVE do { R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080071AE: ldr r1, off_80071CC // =flags32_20093A4 */
    r1 = A_flags32_20093A4;
    /* 080071B0: str r0, [r1] */
    ST32(r1, r0);
    /* 080071B2: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void assign_flags32_20093A4_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_assign_flags32_20093A4);
    LR = return_address;
}

/*
 * assign_flags32_20093A4(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next assign_flags32_20093A4(void) {
    assign_flags32_20093A4_typed(R0);
    return DONE;
}

/* ── reset_flags32_20093A4 ── */
/* Clear the 32-bit flag word (all event/state bits off). */
void reset_flags32(void) {
    /* Standalone 32-bit flag word, not in the bn6f header */
    flags32_20093A4 = 0;
}

/* reset_flags32_20093A4: () -> void. Clears the flag word; no registers are returned. */
Next reset_flags32_20093A4(void) {
    reset_flags32();
    RETURN_TO_CALLER();
}

/* ── camera_resetToOrigin_8007338 ── */
void map_tiles_reset_dimensions_to_default(void);
/* generated wrapper: mapTiles_ResetDimensionsToDefault_80303E8 calls its typed function map_tiles_reset_dimensions_to_default directly (C values, no guest registers) */
static inline void call_mapTiles_ResetDimensionsToDefault_80303E8(void) {
    map_tiles_reset_dimensions_to_default();
}

typedef struct {
    u32 cameraField14;
    u32 mapNumber;
    u32 savedValueA;
    u32 savedValueB;
    u32 savedValueC;
    u32 savedValueD;
    u32 savedValueE;
    u32 toolkit;
    u32 updateResult;
    u32 savedValueF;
} call_camera_init_802FF4C_result;

/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result call_camera_init_802FF4C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result){ R1, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 camera;
} call_camera_writeUnk03_14_80301b2_result;

Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
/* generated wrapper: camera_writeUnk03_14_80301b2 calls its typed function set_camera_shake_and_source directly (C values, no guest registers) */
static inline void call_camera_writeUnk03_14_80301b2(u32 shakeEffectIndex, u32 positionSrcPtr) {
    set_camera_shake_and_source((u8)shakeEffectIndex, positionSrcPtr);
}

enum { CAMERA_RESET_MAP_GROUP = 0xF0 };

/* Restore the default tile grid and snap the camera to the origin. */
void camera_reset_to_origin(void) {
    call_mapTiles_ResetDimensionsToDefault_80303E8();

    call_camera_init_802FF4C_result init =
        call_camera_init_802FF4C(0, 0, 0, CAMERA_RESET_MAP_GROUP, 0);

    call_camera_writeUnk03_14_80301b2(0, init.cameraField14);
}

Next camera_resetToOrigin_8007338(void) {
    camera_reset_to_origin();
    RETURN_TO_CALLER();
}

/* ── battle_SpawnEnemyObjects_8007358 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_SpawnBattleObjectUsingBattleEntityConfig_8007368_result;
/* register form: generated wrapper: SpawnBattleObjectUsingBattleEntityConfig_8007368 has no typed C interface yet */
static inline call_SpawnBattleObjectUsingBattleEntityConfig_8007368_result call_SpawnBattleObjectUsingBattleEntityConfig_8007368(u32 r0, u32 r4, u32 r5, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(SpawnBattleObjectUsingBattleEntityConfig_8007368);
    return (call_SpawnBattleObjectUsingBattleEntityConfig_8007368_result){ R5, R8, R9, R10, R11, R12 };
}

u32 roll_random_drop(Toolkit *toolkit);
/* generated wrapper: battle_rollRandomItemDrops_80AA88C calls its typed function roll_random_drop directly (C values, no guest registers) */
static inline void call_battle_rollRandomItemDrops_80AA88C(void) {
    roll_random_drop(&eToolkit);
}

/* battle_SpawnEnemyObjects_8007358: spawns the enemy objects listed in the battle's
 * enemy setup array, then rolls the random item drops. The results of both callees
 * are left in the guest registers by their wrappers, so nothing is returned here. */
void spawn_enemy_objects(BattleState *battle_state, u32 r4_in, u32 r7_in) {
    Rec_spawn_enemy_objects_battle_settings *battle_settings = G(Rec_spawn_enemy_objects_battle_settings, battle_state->BattleSettings);
    u32 enemy_setup_arr = battle_settings->unk_0C;

    call_SpawnBattleObjectUsingBattleEntityConfig_8007368(enemy_setup_arr, r4_in, (uintptr_t)battle_state, r7_in);
    call_battle_rollRandomItemDrops_80AA88C();
}

/* battle_SpawnEnemyObjects_8007358: no flags or results of its own to set. */
Next battle_SpawnEnemyObjects_8007358(void) {
    spawn_enemy_objects(G(BattleState, R5), R4, R7);
    RETURN_TO_CALLER();
}

/* ── SpawnBattleObjectUsingBattleEntityConfig_8007368 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline void call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
}

/* Spawns battle objects from an EnemySetup list. The list is a sequence of
 * 4-byte entries whose first byte selects a spawn handler (high nibble, 0x00..0xA0),
 * terminated by an entry whose high nibble is 0xF0. After spawning, copies the
 * alive-actor list into the battle state's held-chip slot and the battle actor table
 * from the toolkit's battle state.
 * Assumes the spawn handlers preserve r5 and r10, as the callers rely on. */

/* Calls a spawn handler through its code address. The handler receives the
 * EnemySetup entry in r6 (its self pointer) and the table index in r0, and r6 is
 * restored afterwards so the caller's r6 is unchanged. */
/* register form: the handlers take their self pointer in r6, which no C parameter can carry */
static void call_spawn_handler(u32 handler, u32 setup_entry, u32 table_index) {
    u32 preserved_r6 = R6;
    R6 = setup_entry;
    R0 = table_index;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R6 = preserved_r6;
}

static void spawn_battle_objects_from_config(u32 setup_list, BattleState *battle_state, Toolkit *toolkit) {
    u32 entry = setup_list;

    for (;;) {
        /* 0xF0 in the high nibble terminates the list */
        u32 kind = LD8(entry) & 0xF0;
        if (kind == 0xF0)
            break;

        /* Table index is 4 bytes per handler entry */
        u32 table_index = kind >> 2;
        u32 handler = off_80073A0[table_index / sizeof(*off_80073A0)];
        call_spawn_handler(handler, entry, table_index);

        entry += 4;
    }

    /* Held chip index takes the alive actor/opponent mask */
    battle_state->HeldChipIndex = battle_state->AliveActorAndOpponent;

    /* Copy the alive battle-actor list and the battle actor table from the toolkit's battle state */
    BattleState *toolkit_battle_state = toolkit->BattleStatePtr;
    call_CopyWords((uintptr_t)toolkit_battle_state + oBattleState_AliveBattleActors,
                   (uintptr_t)toolkit_battle_state + oBattleState_BattleActors,
                   0x20);
}

/* Entry point: r0 = EnemySetup list, r5 = battle state, r10 = toolkit. */
Next SpawnBattleObjectUsingBattleEntityConfig_8007368(void) {
    spawn_battle_objects_from_config(R0, G(BattleState, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── spawnMegaMan_80073CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 savedContext, savedObject, savedEnemySetup, savedBattleContext;
} call_battle_spawnNaviOnPanel_800753C_result;

/* register form: generated wrapper: battle_spawnNaviOnPanel_800753C has no typed C interface yet */
static inline call_battle_spawnNaviOnPanel_800753C_result call_battle_spawnNaviOnPanel_800753C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(battle_spawnNaviOnPanel_800753C);
    return (call_battle_spawnNaviOnPanel_800753C_result){ R4, R5, R6, R7 };
}

/* spawnMegaMan_80073CC: 080073CC-080073E2 THUMB, bn6f asm00_1.s:9260 */

enum {
    ENEMY_SETUP_PANEL_X_MASK = 0x7,
    ENEMY_SETUP_ALLIANCE_MASK = 1,
};

/* Spawn Mega Man on the panel and side encoded in his EnemySetup entry. */
static void spawn_mega_man(const u8 enemy_setup[]) {
    u32 position = enemy_setup[1];
    u32 panel_y = position >> 4;
    u32 panel_x = position & ENEMY_SETUP_PANEL_X_MASK;
    u32 alliance = enemy_setup[0] & ENEMY_SETUP_ALLIANCE_MASK;

    call_battle_spawnNaviOnPanel_800753C(panel_x, panel_y, alliance,
                                         ENEMY_SETUP_ALLIANCE_MASK);
}

/* spawnMegaMan_80073CC(r6 = EnemySetup*) */
Next spawnMegaMan_80073CC(void) {
    spawn_mega_man(G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── spawnEnemy_80073E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_battle_computeEnemyEncounterRarity_800EC80_result;
/* register form: generated wrapper: battle_computeEnemyEncounterRarity_800EC80 has no typed C interface yet */
static inline call_battle_computeEnemyEncounterRarity_800EC80_result call_battle_computeEnemyEncounterRarity_800EC80(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_computeEnemyEncounterRarity_800EC80);
    return (call_battle_computeEnemyEncounterRarity_800EC80_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r6, r7; } call_battle_spawnEnemyObject_800768C_result;
/* register form: generated wrapper: battle_spawnEnemyObject_800768C has no typed C interface yet */
static inline call_battle_spawnEnemyObject_800768C_result call_battle_spawnEnemyObject_800768C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnEnemyObject_800768C);
    return (call_battle_spawnEnemyObject_800768C_result){ R4, R6, R7 };
}

/* GetBattleEffects bit that skips the encounter rarity step */
#define BATTLE_EFFECT_NO_RARITY_ROLL 0x8000

typedef struct {
    u32 r4, r6, r7;
} SpawnedEnemyRegs;

/* Spawn the enemy described by an EnemySetup entry:
 *   byte 0, bit 0:      alliance
 *   byte 1:             panel X (bits 0-2), panel Y (bits 4-7)
 *   byte 2 and byte 3:  12-bit enemy index (viruses, and navis above 0xFF)
 * r4 and r7 are not used here, only handed on to the object spawner. */
static SpawnedEnemyRegs spawn_enemy_from_setup(u32 r4, Rec_spawn_enemy_from_setup_setup *setup, u32 r7) {
    u32 position = setup->unk_01;
    u32 panel_x = position & 7;
    u32 panel_y = position >> 4;
    u32 enemy_idx = setup->unk_02 + ((setup->unk_03 & 0xF) << 8);
    u32 alliance = setup->unk_00 & 1;
    u32 spawn_r6 = (uintptr_t)setup;

    if (!(call_GetBattleEffects() & BATTLE_EFFECT_NO_RARITY_ROLL)) {
        /* the rarity step may replace the enemy index */
        call_battle_computeEnemyEncounterRarity_800EC80_result rarity =
            call_battle_computeEnemyEncounterRarity_800EC80(enemy_idx);
        enemy_idx = rarity.r0;
        r4 = rarity.r4;
        spawn_r6 = rarity.r6;
        r7 = rarity.r7;
    }

    /* the spawner's r5 argument is always 0 here */
    call_battle_spawnEnemyObject_800768C_result spawned =
        call_battle_spawnEnemyObject_800768C(enemy_idx, panel_x, panel_y, alliance,
                                             r4, 0, spawn_r6, r7);

    SpawnedEnemyRegs result = { spawned.r4, spawned.r6, spawned.r7 };
    return result;
}

/* spawnEnemy_80073E2(r6 = EnemySetup*, r4, r7) -> r4, r6, r7; r5 is preserved */
Next spawnEnemy_80073E2(void) {
    u32 caller_r5 = R5;
    SpawnedEnemyRegs result = spawn_enemy_from_setup(R4, G(Rec_spawn_enemy_from_setup_setup, R6), R7);
    R4 = result.r4;
    R5 = caller_r5;
    R6 = result.r6;
    R7 = result.r7;
    RETURN_TO_CALLER();
}

/* ── spawnMysteryData_8007424 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result call_GetPositiveSignedRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result){ R0, R2, R3, R7 };
}

u32 pick_random_halfword_from_table_entry(u32 table_index);
/* generated wrapper: rng_pickRandomHalfwordFromTableEntry_80DA9FE calls its typed function pick_random_halfword_from_table_entry directly (C values, no guest registers) */
static inline u32 call_rng_pickRandomHalfwordFromTableEntry_80DA9FE(u32 table_index) {
    return pick_random_halfword_from_table_entry(table_index);
}

typedef struct { u32 r5, r6, r7; } call_battle_spawnTypeA9ObjectAtPanel_80DA9DC_result;
/* register form: generated wrapper: battle_spawnTypeA9ObjectAtPanel_80DA9DC has no typed C interface yet */
static inline call_battle_spawnTypeA9ObjectAtPanel_80DA9DC_result call_battle_spawnTypeA9ObjectAtPanel_80DA9DC(u32 r0, u32 r1, u32 r2, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    GUEST_CALL(battle_spawnTypeA9ObjectAtPanel_80DA9DC);
    return (call_battle_spawnTypeA9ObjectAtPanel_80DA9DC_result){ R5, R6, R7 };
}

/* spawnMysteryData_8007424: roll once against the low nibble of byte 2 of the
 * EnemySetup record. If the roll beats it, spawn a mystery-data object on the
 * panel given by byte 1, using a random entry from the table selected by the
 * high nibble of byte 2.
 * r4 and r5 are passed in only so they can be returned unchanged on the paths
 * that do not touch them (the original restores r4 with its pop). */
typedef struct {
    u32 r4, r5, r6, r7;
} MysteryDataResult;

static MysteryDataResult spawn_mystery_data(Rec_spawn_mystery_data_setup *setup, u32 r4_entry, u32 r5_entry) {
    MysteryDataResult res;

    call_GetPositiveSignedRNG_result rng = call_GetPositiveSignedRNG();
    /* BIOS Div by 15: remainder takes the sign of the dividend, as C's % does. */
    s32 roll_remainder = (s32)rng.r0 % 15;

    u8 spawn_byte = setup->unk_02;

    /* Default result: nothing spawned. r4/r5 unchanged, r6 is the setup pointer,
     * r7 is left by GetPositiveSignedRNG. */
    res.r4 = r4_entry;
    res.r5 = r5_entry;
    res.r6 = (u32)(uintptr_t)setup;
    res.r7 = rng.r7;

    if (spawn_byte <= roll_remainder)
        return res;

    /* High nibble picks the random halfword from the table. */
    u32 table_index = spawn_byte >> 4;
    u32 pick =
        call_rng_pickRandomHalfwordFromTableEntry_80DA9FE(table_index);

    /* Byte 1: high nibble is the panel row, low 3 bits are the panel column. */
    u8 panel_byte = setup->unk_01;
    u32 panel_y = panel_byte >> 4;
    u32 panel_x = panel_byte & 7;

    call_battle_spawnTypeA9ObjectAtPanel_80DA9DC_result spawn =
        call_battle_spawnTypeA9ObjectAtPanel_80DA9DC(panel_x, panel_y, 0, pick);

    /* The original restores r4 from its stack save, so it returns to the entry value. */
    res.r4 = r4_entry;
    res.r5 = spawn.r5;
    res.r6 = spawn.r6;
    res.r7 = spawn.r7;
    return res;
}

/* spawnMysteryData_8007424: r6 = EnemySetup* -> r4 r5 r6 r7 */
Next spawnMysteryData_8007424(void) {
    MysteryDataResult res = spawn_mystery_data(G(Rec_spawn_mystery_data_setup, R6), R4, R5);
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── spawnRock_8007450 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_object_getPanelParameters_result_spawnRock_8007450;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_spawnRock_8007450 call_object_getPanelParameters_spawnRock_8007450(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_spawnRock_8007450){ R0, R3 };
}

typedef struct { u32 r0, r5; u32 *r7; } call_sub_80D2430_result;
/* register form: generated wrapper: sub_80D2430 has no typed C interface yet */
static inline call_sub_80D2430_result call_sub_80D2430(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80D2430);
    return (call_sub_80D2430_result){ R0, R5, G(u32, R7) };
}

/* Note on the failed check: both captured calls were "out of domain", so nothing
 * was compared and no difference in behaviour was reported. Rechecking against
 * the assembly turned up no mismatch in the code, so its logic is unchanged.
 * It is still unverified: it needs an in-domain snapshot, or a look at why the
 * harness rejected these two. */

#define ROCK_SLOTS_OFFSET   0xB8        /* two object pointers in the r5 struct */
#define ROCK_PANEL_BYTE     1           /* setup byte: panel x (bits 0-2), y (bits 4-7) */
#define ROCK_PANEL_FLAG     0x20        /* panel parameter bit handed to the rock */
#define ROCK_SPAWN_ARG_R6   0xC8

/* Spawn a rock on the panel given by the enemy setup entry and store the new
 * object in a rock slot. Nothing is spawned if both slots are in use. */
static void spawn_rock(u32 battle_data, Rec_spawn_rock_enemy_setup *enemy_setup) {
    u32 slot = battle_data + ROCK_SLOTS_OFFSET;
    if (LD32(slot) != 0) {
        slot += 4;
        if (LD32(slot) != 0)
            return;
    }

    u32 panel = enemy_setup->unk_01;
    call_object_getPanelParameters_result_spawnRock_8007450 params =
        call_object_getPanelParameters_spawnRock_8007450(panel & 7, panel >> 4);
    u32 panel_flag = (params.r0 & ROCK_PANEL_FLAG) >> 5;

    /* the setup byte is read again, as in the original */
    panel = enemy_setup->unk_01;
    call_sub_80D2430_result rock =
        call_sub_80D2430(panel & 7, panel >> 4, 0, params.r3,
                         panel_flag, ROCK_SPAWN_ARG_R6, slot);

    /* the slot address comes back from the spawn routine in r7 */
    *rock.r7 = rock.r0;
}

/* spawnRock_8007450(r5 = battle data, r6 = enemy setup entry)
 * r4, r6 and r7 are preserved across the call. */
Next spawnRock_8007450(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_rock(R5, G(Rec_spawn_rock_enemy_setup, R6));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── spawnMetalCube_800748A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_object_getPanelParameters_result;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result call_object_getPanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result){ R0, R3 };
}

typedef struct { u32 r0, r5; u32 *r7; } call_sub_80D85F0_result;
/* register form: generated wrapper: spawnBattleObject_Type98_80D85F0 has no typed C interface yet */
static inline call_sub_80D85F0_result call_sub_80D85F0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(spawnBattleObject_Type98_80D85F0);
    return (call_sub_80D85F0_result){ R0, R5, G(u32, R7) };
}

/* spawnMetalCube_800748A: 0800748A-080074C4 THUMB (bn6f asm00_1.s:9394)
 *
 * Spawns a metal cube into this enemy's two-slot pair at 0xB8 + r5
 * (slot 0 at +0, slot 1 at +4). Nothing happens if both slots are in use.
 * Otherwise the cube is created with the panel-derived flag and its handle
 * is stored in the first free slot. r4, r6 and r7 are restored on return.
 */

#define METAL_CUBE_SLOT_BASE_OFFSET 0xB8
#define METAL_CUBE_INIT_PARAM       0x64   /* r6 passed to spawnBattleObject_Type98_80D85F0 */
#define PANEL_FLAG_MASK             0x20

typedef struct {
    u32 r4, r5, r6, r7;
} MetalCubeRegs;

static MetalCubeRegs spawn_metal_cube(u32 entry_r4, u32 r5, Rec_spawn_metal_cube_r6 *r6, u32 entry_r7) {
    MetalCubeRegs out = { entry_r4, r5, (u32)(uintptr_t)r6, entry_r7 };
    Rec_spawn_metal_cube_slot_base *slot_base = G(Rec_spawn_metal_cube_slot_base, r5 + METAL_CUBE_SLOT_BASE_OFFSET);
    u32 free_slot;

    /* Use slot 0 if free, else slot 1 if free, else leave everything alone. */
    if (slot_base->unk_00 == 0) {
        free_slot = (u32)(uintptr_t)slot_base;
    } else if (slot_base->unk_04 == 0) {
        free_slot = (u32)(uintptr_t)slot_base + 4;
    } else {
        return out;
    }

    /* Panel index and row come from the byte at [r6 + 1]. */
    u32 panel_index = r6->unk_01 & 7;
    u32 panel_row = r6->unk_01 >> 4;
    call_object_getPanelParameters_result panel =
        call_object_getPanelParameters(panel_index, panel_row);

    /* The cube flag is bit 5 of the panel's returned r0. */
    u32 cube_flag = (panel.r0 & PANEL_FLAG_MASK) >> 5;

    u32 cube_index = r6->unk_01 & 7;
    u32 cube_row = r6->unk_01 >> 4;
    call_sub_80D85F0_result cube =
        call_sub_80D85F0(cube_index, cube_row, 0, panel.r3,
                         cube_flag, METAL_CUBE_INIT_PARAM, free_slot);

    /* Store the new handle at the slot the callee returned in r7. */
    *cube.r7 = cube.r0;
    out.r5 = cube.r5;
    return out;
}

/* Thin entry adapter. Inputs: r5, r6, lr. Outputs: r4-r7. */
Next spawnMetalCube_800748A(void) {
    MetalCubeRegs out = spawn_metal_cube(R4, R5, G(Rec_spawn_metal_cube_r6, R6), R7);
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_40 ── */
/*
 * nullsub_40: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080074C4-080074C6 THUMB, bn6f asm00_1.s:9557). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_40_typed) */
static Next L_nullsub_40(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_080074C4:;
    /* 080074C4: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_40_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_40);
    LR = return_address;
}

/*
 * nullsub_40() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_40(void) {
    nullsub_40_typed();
    return DONE;
}

/* ── nullsub_41 ── */
/*
 * nullsub_41: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080074C6-080074C8 THUMB, bn6f asm00_1.s:9564). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_41_typed) */
static Next L_nullsub_41(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_080074C6:;
    /* 080074C6: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_41_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_41);
    LR = return_address;
}

/*
 * nullsub_41() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_41(void) {
    nullsub_41_typed();
    return DONE;
}

/* ── sub_80074C8 ── */
/*
 * sub_80074C8: Proposed name: battle_spawnEntityByPackedId_80074C8. Builds a 17 bit object id from the two
 * setup bytes at offsets 2 and 3 of an entity config record, then passes it to the spawn helper sub_80E5368.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080074C8-080074DE THUMB, bn6f asm00_1.s:9571). Contract: inputs r1 r2 r3 r6 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80074C8_typed) */
static Next L_sub_80074C8(void) {
#define SAVE do { R0 = r0; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r4 = R4; r6 = R6; lr = LR; } while (0)
    u32 r0 = R0, r4 = R4, r6 = R6, lr = LR;
L_080074C8:;
    /* 080074C8: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 080074CA: mov r4, #1 */
    r4 = 1;
    /* 080074CC: lsl r4, r4, #8 */
    r4 = (r4 << 8);
    /* 080074CE: ldrb r0, [r6,#2] */
    r0 = LD8(r6 + 2);
    /* 080074D0: add r4, r4, r0 */
    r4 = r4 + r0;
    /* 080074D2: lsl r4, r4, #8 */
    r4 = (r4 << 8);
    /* 080074D4: ldrb r0, [r6,#3] */
    r0 = LD8(r6 + 3);
    /* 080074D6: add r4, r4, r0 */
    r4 = r4 + r0;
    /* 080074D8: bl sub_80E5368 */
    { R4 = r4; SYNC_SNAP(R6) LR = (u32)0x80074DC | 1u; CALL_LEAF(sub_80E5368, 0x80074DC); SYNC_CHECK(0x80074DC, R6); r0 = R0; lr = LR; RET_ASSERT(0x80074DC); }
    /* 080074DC: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r6, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80074C8_typed(u32 a1, u32 a2, u32 a3, u32 a6) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R6 = a6;
    u32 return_address = LR;
    run(L_sub_80074C8);
    LR = return_address;
    return R0;
}

/*
 * sub_80074C8(r1 = a1, r2 = a2, r3 = a3, r6 = a6) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80074C8(void) {
    R0 = sub_80074C8_typed(R1, R2, R3, R6);
    return DONE;
}

/* ── sub_80074DE ── */
/*
 * sub_80074DE: Proposed name: battle_unpackSetupBytesAndSpawn_80074DE. Unpacks several bit fields from the
 * entity config bytes at offsets 1 and 2 and passes them as arguments to the spawn routine sub_80D8D5A.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080074DE-080074FA THUMB, bn6f asm00_1.s:9587). Contract: inputs r6 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80074DE_typed) */
static Next L_sub_80074DE(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r6 = R6; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, lr = LR;
L_080074DE:;
    /* 080074DE: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080074E0: ldrb r0, [r6,#1] */
    r0 = LD8(r6 + 1);
    /* 080074E2: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 080074E4: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 080074E6: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
    /* 080074E8: mov r2, r1 */
    r2 = r1;
    /* 080074EA: mov r1, r0 */
    r1 = r0;
    /* 080074EC: ldrb r3, [r6,#2] */
    r3 = LD8(r6 + 2);
    /* 080074EE: lsr r4, r3, #7 */
    r4 = (r3 >> 7);
    /* 080074F0: lsl r3, r3, #0x19 */
    r3 = (r3 << 25);
    /* 080074F2: lsr r3, r3, #0x16 */
    r3 = (r3 >> 22);
    /* 080074F4: bl sub_80D8D5A */
    { R1 = r1; R2 = r2; R3 = r3; R4 = r4; SYNC_SNAP(R6) LR = (u32)0x80074F8 | 1u; CALL_LEAF(sub_80D8D5A, 0x80074F8); SYNC_CHECK(0x80074F8, R6); r0 = R0; r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x80074F8); }
    /* 080074F8: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r6,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80074DE_typed(u32 a6) {
    R6 = a6;
    u32 return_address = LR;
    run(L_sub_80074DE);
    LR = return_address;
    return R0;
}

/*
 * sub_80074DE(r6 = a6) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80074DE(void) {
    R0 = sub_80074DE_typed(R6);
    return DONE;
}

/* ── spawnRockCube_80074FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; } call_object_getPanelDataOffset_result;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result){ G(PanelData, R0) };
}

typedef struct { u32 r1, r2, r3, r5, r7; bool c, v; } call_battle_spawnFieldPanelObject_result;
/* register form: generated wrapper: battle_spawnFieldPanelObject has no typed C interface yet */
static inline call_battle_spawnFieldPanelObject_result call_battle_spawnFieldPanelObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(battle_spawnFieldPanelObject);
    return (call_battle_spawnFieldPanelObject_result){ R1, R2, R3, R5, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define ROCK_CUBE_OBJECT_ID   0xC8
#define ROCK_CUBE_BASE_PARAMS 0x30000 /* literal-pool word; the variant is added to it */

/* Place a rock cube on the panel named by an enemy setup entry.
 * Setup byte 1 packs the panel position (X in the low 3 bits, Y in the high nibble),
 * and byte 2 is the cube's variant. The cube takes the alliance of the panel it is on. */
static void spawn_rock_cube(Rec_spawn_rock_cube_setup *setup) {
    u32 packed_pos = setup->unk_01;
    u32 panel_x = packed_pos & 7;
    u32 panel_y = packed_pos >> 4;

    PanelData *panel = call_object_getPanelDataOffset(panel_x, panel_y).r0;
    u32 alliance = panel->Alliance;

    u32 variant = setup->unk_02;

    call_battle_spawnFieldPanelObject(panel_x, panel_y, alliance, variant,
                                      ROCK_CUBE_BASE_PARAMS + variant,
                                      ROCK_CUBE_OBJECT_ID);
}

/* spawnRockCube_80074FA(r6 = enemy setup entry); r4 and r6 are kept,
 * r5 and r7 are whatever battle_spawnFieldPanelObject leaves. */
Next spawnRockCube_80074FA(void) {
    u32 saved_r4 = R4;
    u32 setup = R6;
    spawn_rock_cube(G(Rec_spawn_rock_cube_setup, setup));
    R4 = saved_r4;
    R6 = setup;
    RETURN_TO_CALLER();
}

/* ── spawnGuardian_800751C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; } call_object_getPanelDataOffset_result_spawnGuardian_800751C;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_spawnGuardian_800751C call_object_getPanelDataOffset_spawnGuardian_800751C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_spawnGuardian_800751C){ G(PanelData, R0) };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; bool z, n, c, v; } call_spawnGuardianObject_result;
/* register form: generated wrapper: spawnGuardianObject has no typed C interface yet */
static inline call_spawnGuardianObject_result call_spawnGuardianObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(spawnGuardianObject);
    return (call_spawnGuardianObject_result){ R0, R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the guardian object described by an EnemySetup record.
 * setup[1] packs the panel index in bits 0-2 and a sub-index in the high nibble.
 * setup[2] is the spawn slot. The guardian's alliance comes from its panel data.
 * The callee leaves the result and flags in registers, so nothing is returned. */
static void spawn_guardian_from_setup(Rec_spawn_guardian_from_setup_setup *setup, u32 r5) {
    u8 packed = setup->unk_01;
    u32 sub_index = packed >> 4;
    u32 panel_index = packed & 7;

    PanelData *panel_data = call_object_getPanelDataOffset_spawnGuardian_800751C(panel_index, sub_index).r0;
    u32 alliance = panel_data->Alliance;
    u32 slot = setup->unk_02;

    /* Fixed parameters: flag 1, and 0xA800C8 read from the literal pool at byte_80077F8. */
    call_spawnGuardianObject(panel_index, sub_index, alliance, slot, 1, r5, 0xA800C8);
}

/* spawnGuardian_800751C: r5 = input, r6 = EnemySetup pointer. r4 and r6 are restored. */
Next spawnGuardian_800751C(void) {
    u32 entry_r4 = R4;
    u32 setup = R6;

    spawn_guardian_from_setup(G(Rec_spawn_guardian_from_setup_setup, setup), R5);

    R4 = entry_r4;
    R6 = setup;
    RETURN_TO_CALLER();
}

/* ── battle_spawnNaviOnPanel_800753C ── */
/* battle_spawnNaviOnPanel_800753C: spawn a battle object at a panel, initialize it, allocate AI data,
 * resolve its NameID, and register it in the alliance entry list.
 * (panel_x: u8, panel_y: u8, alliance: bool) */

/* register form: calls object_spawnType1 outside this file, which has no typed C interface yet */
static BattleObject *helper_spawn_type1(void) {
    R0 = 0; R4 = 0;
    GUEST_CALL(object_spawnType1);
    return G(BattleObject, R5);
}

/* register form: calls object_getCoordinatesForPanels outside this file, which has no typed C interface yet */
static void helper_panel_to_coords(u32 px, u32 py, u32 *x, u32 *y) {
    R0 = px; R1 = py;
    GUEST_CALL(object_getCoordinatesForPanels);
    *x = R0; *y = R1;
}

/* register form: calls object_createAIData outside this file, which has no typed C interface yet */
static Rec_eAIData *helper_create_aidata(void) {
    GUEST_CALL(object_createAIData);
    return G(Rec_eAIData, R0);
}

/* register form: calls object_freeMemory outside this file, which has no typed C interface yet */
static void helper_free_memory(void) {
    GUEST_CALL(object_freeMemory);
}

/* register form: calls GetBattleNaviStatsByte outside this file, which has no typed C interface yet */
static u32 helper_navi_stats_byte(u32 alliance, u32 stat) {
    R0 = alliance; R1 = stat;
    GUEST_CALL(GetBattleNaviStatsByte);
    return R0;
}

/* register form: calls modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778 outside this file, which has no typed C interface yet */
static u32 helper_check_alive_state(void) {
    GUEST_CALL(modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778);
    return R0;
}

/* register form: calls battle_freeAIDataBits_800ED80 outside this file, which has no typed C interface yet */
static void helper_teardown_aidata(u32 ptr) {
    R0 = ptr;
    GUEST_CALL(battle_freeAIDataBits_800ED80);
}

/* register form: calls GetVerActorTyAndAIIdx_80182B4 outside this file, which has no typed C interface yet */
static Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *helper_ver_actor_ty_ai(u32 enemy_idx) {
    R0 = enemy_idx;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return G(Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0, R0);
}

/* register form: calls enemy_getStruct1 outside this file, which has no typed C interface yet */
static u8 *helper_enemy_get_struct1(u32 name_id) {
    R0 = name_id;
    GUEST_CALL(enemy_getStruct1);
    return G(u8, R0);
}

/* register form: calls battle_addObjectToAllianceEntryList_80077D2 outside this file, which has no typed C interface yet */
static void helper_add_to_alliance_list(u32 ai, u32 obj) {
    R4 = ai; R5 = obj;
    GUEST_CALL(battle_addObjectToAllianceEntryList_80077D2);
}

static void spawn_battle_object(u32 panel_x, u32 panel_y, u32 alliance) {
    /* register form: save preserved R4/R5 that callees will modify (original uses push {r4,r5,lr}) */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;

    /* Request a free object slot for a new battle actor at the panel. */
    BattleObject *obj = helper_spawn_type1();

    if (obj == 0) {
        /* register form: replicate original's pop {r0-r2} and tst r5,r5; callee clobbered R0-R2 */
        R0 = panel_x; R1 = panel_y; R2 = alliance;
        SET_FLAGS_NZ(obj);
        /* register form: restore preserved regs (original's pop {r4,r5,pc}) */
        R4 = saved_r4; R5 = saved_r5;
        return;
    }

    /* Stamp panel position and alliance onto the new object. */
    ST8((u32)(uintptr_t)obj + oBattleObject_Alliance, alliance);
    ST8((u32)(uintptr_t)obj + oBattleObject_PanelX, panel_x);
    ST8((u32)(uintptr_t)obj + oBattleObject_PanelY, panel_y);
    ST8((u32)(uintptr_t)obj + oBattleObject_FuturePanelX, panel_x);
    ST8((u32)(uintptr_t)obj + oBattleObject_FuturePanelY, panel_y);

    /* Convert panel indices to pixel coordinates. */
    u32 coord_x, coord_y;
    helper_panel_to_coords(panel_x, panel_y, &coord_x, &coord_y);
    ST32((u32)(uintptr_t)obj + oBattleObject_X, coord_x);
    ST32((u32)(uintptr_t)obj + oBattleObject_Y, coord_y);
    ST32((u32)(uintptr_t)obj + oBattleObject_Z, 0);

    /* Pause the object's per-frame update while it initialises. */
    ST8((u32)(uintptr_t)obj + oObjectHeader_Flags,
        LD8((u32)(uintptr_t)obj + oObjectHeader_Flags) | OBJECT_FLAG_PAUSE_UPDATE);

    /* Allocate AI data for this object. */
    u32 ai = (u32)(uintptr_t)helper_create_aidata();
    ST32((u32)(uintptr_t)obj + oBattleObject_AIDataPtr, ai);

    if (ai == 0) {
        /* AI allocation failed: free the slot and return; callee sets R0/R1/R2/flags. */
        helper_free_memory();
        /* register form: restore preserved regs (original's pop {r4,r5,pc}) */
        R4 = saved_r4; R5 = saved_r5;
        return;
    }

    /* AI data type 2 = standard Navi behaviour. */
    ST8(ai, 2);

    /* Derive NameID from the alliance's Navi stats table. */
    u32 stats = helper_navi_stats_byte(LD8((u32)(uintptr_t)obj + oBattleObject_Alliance), 0x29);
    u32 name_id = (stats + 0xFF + 0xA1) & 0xFFFF;
    ST16((u32)(uintptr_t)obj + oBattleObject_NameID, name_id);

    /* If no living actors remain (special condition), tear down and free AI data. */
    if (helper_check_alive_state() == 0) {
        helper_teardown_aidata(LD32((u32)(uintptr_t)obj + oBattleObject_AIDataPtr));
        helper_free_memory();
    }

    /* Populate AI fields from the version/actor-type/AI-index lookup table. */
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *ver_entry = helper_ver_actor_ty_ai(name_id);
    ST8(ai + 0x16, LD8((u32)(uintptr_t)ver_entry));
    ST8(ai + 0x17, LD8((u32)(uintptr_t)ver_entry));
    ST8(ai, LD8((u32)(uintptr_t)ver_entry + 1));
    ST8(ai + 1, LD8((u32)(uintptr_t)ver_entry + 2));

    /* Store enemy struct category and mark slot as unassigned. */
    u8 *es = helper_enemy_get_struct1(name_id);
    ST8(ai + 3, LD8((u32)(uintptr_t)es + 2));
    ST8(ai + 0xE, 0xFF);

    /* Register the object in the alliance's entry list; callee sets final R0/R1/R2/flags. */
    helper_add_to_alliance_list(ai, (u32)(uintptr_t)obj);

    /* register form: restore preserved regs (original's pop {r4,r5,pc}) */
    R4 = saved_r4; R5 = saved_r5;
}

/* battle_spawnNaviOnPanel_800753C(r0=panel_x, r1=panel_y, r2=alliance) -> r0 r1 r2 r3, nz c v, r4 r5 r6 r7 preserved */
Next battle_spawnNaviOnPanel_800753C(void) {
    spawn_battle_object(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── loadSceneGfx_80075CA ── */
/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word_sub_80075CA(u32 dst, u32 num_bytes) {
    R0 = dst;
    R1 = num_bytes;
    GUEST_CALL(ZeroFillByWord);
}

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_queue_gfx_transfers_in_list(u32 dataRefs) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(G(u32, dataRefs));
}

/* register form: calls SWI_LZ77UnCompReadNormalWrite16bit outside this file, which has no typed C interface yet */
static void lz77_unpack_wide(u32 src, u32 dst) {
    R0 = src;
    R1 = dst;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite16bit);
}

/* Load this scene's graphics:
 * - clear the 64-byte tile buffer at 0x6008000 (the original clears it twice),
 * - queue the VRAM/palette transfers described by the list at off_80075F0,
 * - LZ77-decompress the tile set sceneTileSetLz77_86DDBA0 to 0x6001460. */
static void load_scene_gfx(void) {
    zero_fill_by_word_sub_80075CA(0x6008000, 0x40);
    zero_fill_by_word_sub_80075CA(0x6008000, 0x40);
    call_queue_gfx_transfers_in_list(A_off_80075F0);
    lz77_unpack_wide(A_sceneTileSetLz77_86DDBA0, 0x6001460);
}

/* loadSceneGfx_80075CA() -> r2 r3 r4 r5 r6 r7 (all left unchanged; r0/r1/lr and flags are clobbered) */
Next loadSceneGfx_80075CA(void) {
    load_scene_gfx();
    RETURN_TO_CALLER();
}

/* ── battle_initDisplayTables_8007628 ── */
/* Table-driven init of two display memory regions from toolkit pointers.
 * Each table is a sequence of (u16 byte-offset, u16 value) pairs terminated by offset 0xFF. */

typedef struct {
    S200F3A0 *base_ptr;    /* r0: second destination region */
    u32 table_end;   /* r1: address of the 0xFF terminator in table 2 */
    u16 offset;      /* r2: terminator marker (always 0xFF on return) */
    u16 value;       /* r3: last value written to the second region */
} InitTablesResult;

static InitTablesResult init_toolkit_display_tables(Toolkit *toolkit) {
    InitTablesResult result;
    u16 offset;
    u16 value;

    /* Initialize BG control / render-info registers */
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    u32 table = A_word_800765C;
    while ((offset = LD16(table)) != 0xFF) {
        value = LD16(table + 2);
        ST16((uintptr_t)render_info + offset, value);
        table += 4;
    }

    /* Initialize palette / BG character-data region */
    result.base_ptr = toolkit->Unk200f3a0_Ptr;
    table = A_word_8007672;
    while ((offset = LD16(table)) != 0xFF) {
        value = LD16(table + 2);
        ST16((u32)(uintptr_t)result.base_ptr + offset, value);
        table += 4;
    }

    result.table_end = table;
    result.offset = 0xFF;
    result.value = value;
    return result;
}

/* battle_initDisplayTables_8007628(r10 = toolkit base) -> r0-r3, nzcv */
Next battle_initDisplayTables_8007628(void) {
    InitTablesResult result = init_toolkit_display_tables(G(Toolkit, R10));
    R0 = (u32)(uintptr_t)result.base_ptr;
    R1 = result.table_end;
    R2 = result.offset;
    R3 = result.value;
    SET_FLAGS_CMP(result.offset, 0xFF);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEnemyObject_800768C ── */
/* Spawn an enemy battle object (r0 = enemy index, r1 = panel X, r2 = panel Y, r3 = alliance).
 * This entry point only builds the frame and selects the default for the local at sp+0x10;
 * the spawning itself is the shared body at loc_80076A8. */

/* register form: the shared body reads its arguments from the registers and its locals from
 * this guest stack frame, and it pops the frame (saved r4-r7, lr) itself. No C form exists:
 * the body is reached only as a guest routine with no typed wrapper, and it depends on the
 * frame being laid out on the guest stack, so this function stays as it is. */
static void spawn_enemy_object_default(void) {
    u32 return_address = LR;

    /* push {r4-r7, lr} */
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, return_address);

    /* locals: enemy index, panel X, panel Y, alliance, and the extra word cleared here */
    SP -= 0x14;
    R4 = 0;
    ST32(SP + 0x10, R4);

    GUEST_CALL(loc_80076A8);
    LR = return_address;
}

/* Spawn an enemy battle object on its panel for its alliance, with the extra spawn word
 * left at its default of zero. */
static void spawn_enemy_battle_object(void) {
    spawn_enemy_object_default();
}

/* battle_spawnEnemyObject_800768C(r0 = enemy index, r1 = panel X, r2 = panel Y,
 *                                 r3 = alliance, r5) -> r4, r6, r7 (left by the shared body) */
Next battle_spawnEnemyObject_800768C(void) {
    spawn_enemy_battle_object();
    RETURN_TO_CALLER();
}

/* ── dead_8007696 ── */
/*
 * dead_8007696: Probably an unused entry point that sets a local flag to 1 and then jumps into a shared body at
 * loc_80076A8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08007696-080076A0
 * THUMB, bn6f asm00_1.s:9859). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_8007696_typed) */
static Next L_dead_8007696(void) {
#define SAVE do { R4 = r4; } while (0)
#define LOAD do { r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08007696: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08007698: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 0800769A: mov r4, #1 */
    r4 = 1;
    /* 0800769C: str r4, [sp,#stack_800768C_unk_10] */
    ST32(SP + stack_800768C_unk_10, r4);
    /* 0800769E: b loc_80076A8 */
    TAIL(loc_80076A8);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void dead_8007696_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_dead_8007696);
    LR = return_address;
}

/*
 * dead_8007696(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_8007696(void) {
    dead_8007696_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── battle_spawnEnemyObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *r0; } call_GetVerActorTyAndAIIdx_80182B4_result;
/* register form: generated wrapper: GetVerActorTyAndAIIdx_80182B4 has no typed C interface yet */
static inline call_GetVerActorTyAndAIIdx_80182B4_result call_GetVerActorTyAndAIIdx_80182B4(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (call_GetVerActorTyAndAIIdx_80182B4_result){ G(Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0, R0) };
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4; BattleObject *r5; u32 r6, r7; bool c, v; } call_object_spawnType1_result;
/* register form: generated wrapper: object_spawnType1 has no typed C interface yet */
static inline call_object_spawnType1_result call_object_spawnType1(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType1);
    return (call_object_spawnType1_result){ R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { Rec_eAIData *r0; u32 r5; } call_object_createAIData_result;
/* register form: generated wrapper: object_createAIData has no typed C interface yet */
static inline call_object_createAIData_result call_object_createAIData(void) {
    GUEST_CALL(object_createAIData);
    return (call_object_createAIData_result){ G(Rec_eAIData, R0), R5 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result call_object_freeMemory(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778 has no typed C interface yet */
static inline u32 call_modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778(u32 r5) {
    R5 = r5;
    GUEST_CALL(modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778);
    return R0;
}

typedef struct { u32 r3; } call_battle_freeAIDataBits_800ED80_result;
/* register form: generated wrapper: battle_freeAIDataBits_800ED80 has no typed C interface yet */
static inline call_battle_freeAIDataBits_800ED80_result call_battle_freeAIDataBits_800ED80(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_freeAIDataBits_800ED80);
    return (call_battle_freeAIDataBits_800ED80_result){ R3 };
}

/* register form: generated wrapper: enemy_getStruct1 has no typed C interface yet */
static inline u8 *call_enemy_getStruct1_battle_spawnEnemyObject(u32 r0) {
    R0 = r0;
    GUEST_CALL(enemy_getStruct1);
    return G(u8, R0);
}

typedef struct { u32 r0, r3; } call_enemy_getStruct2_result_battle_spawnEnemyObject;
/* register form: generated wrapper: enemy_getStruct2 has no typed C interface yet */
static inline call_enemy_getStruct2_result_battle_spawnEnemyObject call_enemy_getStruct2_battle_spawnEnemyObject(u32 r0) {
    R0 = r0;
    GUEST_CALL(enemy_getStruct2);
    return (call_enemy_getStruct2_result_battle_spawnEnemyObject){ R0, R3 };
}

typedef struct { u32 r3; } call_battle_addObjectToAllianceEntryList_80077D2_result;
/* register form: generated wrapper: battle_addObjectToAllianceEntryList_80077D2 has no typed C interface yet */
static inline call_battle_addObjectToAllianceEntryList_80077D2_result call_battle_addObjectToAllianceEntryList_80077D2(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_addObjectToAllianceEntryList_80077D2);
    return (call_battle_addObjectToAllianceEntryList_80077D2_result){ R3 };
}

/* Spawn an enemy's battle object on a panel and set up its AI data and stats.
 * counterDisabled is nonzero for the alternate entry's spawns: it is stored in the
 * AI data and object, and such enemies are not added to the alliance entry list.
 * Returns the new object; on failure, whatever the failing step leaves in r0. */
static u32 spawn_enemy_object(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance,
                              u32 bubbleSource, u32 counterDisabled) {
    /* (version, actor type, AI index) for this enemy */
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *actorInfo = call_GetVerActorTyAndAIIdx_80182B4(enemyIndex).r0;

    call_object_getCoordinatesForPanels_result coords =
        call_object_getCoordinatesForPanels(panelX, panelY);
    call_object_spawnType1_result spawned =
        call_object_spawnType1(0, coords.r0, coords.r1, 0, actorInfo->unk_00);
    BattleObject *object = spawned.r5;
    if (object == 0)
        return spawned.r0;

    object->Alliance = alliance;

    Rec_eAIData *aiData = call_object_createAIData().r0;
    ST32((u32)(uintptr_t)object + oBattleObject_AIDataPtr, (u32)(uintptr_t)aiData);
    if (aiData == 0)
        return call_object_freeMemory((u32)(uintptr_t)object).r0;

    G(AIData, aiData)->DisableCounterDecrement = counterDisabled;
    object->Param2 = counterDisabled;

    if (call_modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778((u32)(uintptr_t)object) == 0) {
        /* the battle can't take this actor: release the object and its AI data */
        call_object_freeMemory((u32)(uintptr_t)object);
        AIData *allocatedAiData = G(AIData, G(BattleObject, object)->AIDataPtr);
        call_battle_freeAIDataBits_800ED80((uintptr_t)allocatedAiData);
        return (uintptr_t)allocatedAiData;
    }

    ((ObjectHeader *)object)->Flags = ((ObjectHeader *)object)->Flags | OBJECT_FLAG_PAUSE_UPDATE;
    object->NameID = enemyIndex;

    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *info = call_GetVerActorTyAndAIIdx_80182B4(enemyIndex).r0;
    u8 version = info->unk_00;
    G(AIData, aiData)->Version_16 = version;
    G(AIData, aiData)->Version_17 = version;
    G(AIData, aiData)->ActorType = info->unk_01;
    G(AIData, aiData)->AIIndex = info->unk_02;

    u8 *enemyData = call_enemy_getStruct1_battle_spawnEnemyObject(enemyIndex);
    G(AIData, aiData)->VersionVariant = enemyData[2];

    /* stats: low 12 bits of the first halfword are HP, the top 4 the element */
    u32 stats = call_enemy_getStruct2_battle_spawnEnemyObject(enemyIndex).r0;
    u32 hpAndElement = LD16(stats);
    u32 hp = hpAndElement & 0xFFF;
    object->HP = hp;
    object->MaxHP = hp;
    object->Element = hpAndElement >> 12;
    object->Damage = LD16(stats + 4);
    object->StaminaDamageCounterDisabler = 0xA;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->FuturePanelX = panelX;
    object->FuturePanelY = panelY;

    G(AIData, aiData)->BubbleSourceObjectPtr = bubbleSource;
    object->Chip = 0xFFFF;
    G(AIData, aiData)->AISubordinateSlot = 0xFF;

    if (counterDisabled == 0)
        call_battle_addObjectToAllianceEntryList_80077D2((u32)(uintptr_t)object);

    return (u32)(uintptr_t)object;
}

/* Entry with the frame already set up: the counter-disable flag is in its stack slot. */
static u32 spawn_enemy_object_from_frame(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance,
                                         u32 bubbleSource, u32 frame) {
    u32 counterDisabled = LD32(frame + stack_800768C_unk_10);
    /* this slot is the saved r4, so the caller gets the bubble source back in r4 */
    ST32(frame + stack_800768C_unk_14, bubbleSource);
    return spawn_enemy_object(enemyIndex, panelX, panelY, alliance, bubbleSource,
                              counterDisabled);
}

/* battle_spawnEnemyObject(r0 = enemy index, r1 = panel x, r2 = panel y, r3 = alliance,
 * r5 = bubble source object) -> r0 = object, r4 = bubble source object */
Next battle_spawnEnemyObject(void) {
    u32 bubbleSource = R5, savedR6 = R6, savedR7 = R7;
    R0 = spawn_enemy_object(R0, R1, R2, R3, bubbleSource, 0);
    R4 = bubbleSource;
    R5 = bubbleSource;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* Shared body entered with r4-r7, lr and the 0x14-byte local area already on the stack. */
Next loc_80076A8(void) {
    R0 = spawn_enemy_object_from_frame(R0, R1, R2, R3, R5, SP);
    SP += 0x14;
    RETURN_POP_FRAME(0xF0);
}

/* ── modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778 ── */
/* Register an alive actor in the first free AliveBattleActors slot of its alliance.
 * Returns 1 if the actor was registered, 0 if all four slots are taken.
 * On success, the alliance's counter is incremented unless the AI disables it. */
static u32 register_alive_actor(BattleObject *actor) {
    u32 alliance = actor->Alliance;
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 slot = (uintptr_t)battle_state + alliance * 0x10 + oBattleState_AliveBattleActors;

    for (u32 i = 0; i < 4; i++, slot += 4) {
        if (LD32(slot) != 0)
            continue;

        ST32(slot, (u32)(uintptr_t)actor);

        AIData *ai_data = actor->AIDataPtr;
        if (ai_data->DisableCounterDecrement != 1) {
            /* alliance's alive-actor count byte, offset 4 from the alliance's slots */
            u8 *counter = G(u8, (uintptr_t)battle_state + alliance + 4);
            *counter = (u32)*counter + 1;
        }
        return 1;
    }
    return 0;
}

/* modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778(r5 = battle object) -> r0 */
Next modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778(void) {
    R0 = register_alive_actor(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── RemoveGivenAliveBattleActorFromList ── */
/* Clears every slot of the battle state's alive-player-actor list that holds
 * actor_id. Returns the pointer just past the last slot and the value that
 * was last read from the final slot (0 if that slot was just cleared). */

RemoveActorScan remove_alive_actor(u32 actor_id) {
    u32 slot = (uintptr_t)eToolkit.BattleStatePtr + oBattleState_AlivePlayerActors;
    u32 last_value = 0;

    for (u32 i = 0; i < 8; i++, slot += 4) {   /* 8 entries, 4 bytes each */
        last_value = LD32(slot);
        if (last_value == actor_id) {
            ST32(slot, 0);
            last_value = 0;
        }
    }

    RemoveActorScan scan;
    scan.end_ptr = slot;
    scan.last_value = last_value;
    return scan;
}

/* RemoveGivenAliveBattleActorFromList(r0 = actor ID) -> r1, r2, r3, flags */
Next RemoveGivenAliveBattleActorFromList(void) {
    RemoveActorScan scan = remove_alive_actor(R0);
    R1 = scan.end_ptr;
    R2 = scan.last_value;
    R3 = 8;                      /* loop counter ends at 8 */
    SET_FLAGS_CMP(R3, 8);        /* final cmp r3, #8 */
    RETURN_TO_CALLER();
}

/* ── battle_addObjectToAllianceEntryList_80077D2 ── */
/* battle_addObjectToAllianceEntryList_80077D2: appends a battle object's name ID to the
 * alliance entry list of the battle state. Increments the per-alliance count byte, then
 * stores the name ID at the next 16-bit slot. Returns the battle state pointer.
 * The original restores the saved registers from the stack, so none are written back. */
static u32 add_alliance_entry(BattleObject *obj) {
    u32 name_id = obj->NameID;
    u32 alliance_flip = obj->AllianceAndDirectionFlip;
    BattleState *battle_state = eToolkit.BattleStatePtr;

    /* Per-alliance entry count byte; bump it and keep the old value as the slot index. */
    u8 *count_addr = G(u8, (uintptr_t)battle_state + oBattleState_AllianceEntryCount + alliance_flip);
    u32 slot = *count_addr;
    *count_addr = slot + 1;

    /* Entry table: 8 bytes per alliance, starting at offset 0x4C, 2 bytes per slot.
     * 0x4C is the offset of the entry table in the battle state; no named field has it. */
    u16 *entry_addr = G(u16, (uintptr_t)battle_state + ((alliance_flip << 3) + 0x4C) + slot * 2);
    *entry_addr = name_id;

    return (uintptr_t)battle_state;
}

/* Thin adapter: passes the object on, and returns the battle state pointer
 * as the result. Flags are clobbered by the original and not listed as outputs, so none are set. */
Next battle_addObjectToAllianceEntryList_80077D2(void) {
    R3 = add_alliance_entry(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_main_8007800 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateCustomGauge_801FE6C_result;
/* register form: generated wrapper: battle_updateCustomGauge_801FE6C has no typed C interface yet */
static inline call_battle_updateCustomGauge_801FE6C_result call_battle_updateCustomGauge_801FE6C(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_updateCustomGauge_801FE6C);
    return (call_battle_updateCustomGauge_801FE6C_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_checkTerminateFlagAndDispatch_8020140_result;
/* register form: generated wrapper: battleObject_checkTerminateFlagAndDispatch_8020140 has no typed C interface yet */
static inline call_battleObject_checkTerminateFlagAndDispatch_8020140_result call_battleObject_checkTerminateFlagAndDispatch_8020140(u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battleObject_checkTerminateFlagAndDispatch_8020140);
    return (call_battleObject_checkTerminateFlagAndDispatch_8020140_result){ R2, R3, R4, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_main_8007800(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r0, r1; } call_battle_getStateByteNibbles_800A832_result_battle_main_8007800;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result_battle_main_8007800 call_battle_getStateByteNibbles_800A832_battle_main_8007800(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result_battle_main_8007800){ R0, R1 };
}

/* battle_main_8007800: per-frame battle dispatcher.
 * Runs two pre-frame hooks, dispatches to the active battle-state handler
 * via a jump table (indexed by a byte stored at offset 0 of the BattleState),
 * then performs post-state bookkeeping: increment frame counter, query
 * battle effects, extract state-byte nibbles.
 *
 * Preserved: r4, r5 (saved/restored via push/pop in original).
 * Flags on return: N,Z from TST(R0,R0); C=0; V=0. */

typedef struct {
    u32 pauseFlag;
    u32 nibbleLo;
    u32 nibbleHi;
    u32 effectsCount;
} BattleMainResult;

/* Call a battle-state handler through its jump table address (self in r5).
 * Returns r5 as the handler leaves it, which the bookkeeping afterwards uses. */
static u32 run_state_handler(u32 stateByte, u32 handler, u32 battleState) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = stateByte;
    R1 = handler;
    R5 = battleState;
    GUEST_CALL_ADDR(handler);
    return R5;
}

static BattleMainResult battle_main(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    BattleMainResult result;

    /* Pre-frame global state updates */
    call_battle_updateCustomGauge_801FE6C_result gauge =
        call_battle_updateCustomGauge_801FE6C(r5, r8, r9, r11, r12);
    call_battleObject_checkTerminateFlagAndDispatch_8020140(
        gauge.r4, gauge.r5, gauge.r6, gauge.r8, gauge.r9, gauge.r11, gauge.r12);

    /* Fetch BattleState pointer from Toolkit */
    BattleState *battleState = eToolkit.BattleStatePtr;

    /* Dispatch to the handler selected by the state-byte jump table.
     * The byte at offset 0 is used directly as a table byte-offset
     * (entries at 0x00, 0x04, 0x08, 0x0C, 0x10, 0x14). */
    u32 stateByte = battleState->Index_00;
    battleState = G(BattleState, run_state_handler(stateByte, JumpTable8007838[stateByte / sizeof(*JumpTable8007838)], (uintptr_t)battleState));

    /* Increment the per-frame battle counter */
    battleState->FrameCounter = battleState->FrameCounter + 1;

    /* Query how many battle effects are currently active */
    result.effectsCount = call_GetBattleEffects_battle_main_8007800();

    /* Get low byte and upper nibble of the current state byte */
    call_battle_getStateByteNibbles_800A832_result_battle_main_8007800 nibbles = call_battle_getStateByteNibbles_800A832_battle_main_8007800();
    result.nibbleLo = nibbles.r0;
    result.nibbleHi = nibbles.r1;

    /* Raw state byte at offset 0x0A */
    result.pauseFlag = battleState->PauseFlag;
    return result;
}

Next battle_main_8007800(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    BattleMainResult result = battle_main(R5, R8, R9, R11, R12);
    /* Rearrange for caller: R2 = nibble_hi, R1 = nibble_lo,
     * R0 = raw state byte at offset 0x0A, R3 = effects count */
    R0 = result.pauseFlag, R1 = result.nibbleLo;
    R2 = result.nibbleHi, R3 = result.effectsCount;
    /* N, Z from R0 (TST R0, R0); C and V cleared by the preceding MOV R3, R4 */
    SET_FLAGS_ADD(R0, 0);
    /* Restore preserved registers */
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_finishBattle_8007850 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_eStruct203F7D8_unk01(void);
/* generated wrapper: eStruct203F7D8_getUnk01 calls its typed function get_eStruct203F7D8_unk01 directly (C values, no guest registers) */
static inline u32 call_eStruct203F7D8_getUnk01(void) {
    return get_eStruct203F7D8_unk01();
}

typedef struct { u32 r0, r1; } call_eStruct200BC30_getJumpOffset00_result_battle_finishBattle_8007850;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_battle_finishBattle_8007850 call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_battle_finishBattle_8007850){ R0, R1 };
}

typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_finishBattle_8007850;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_finishBattle_8007850 call_link_resetHardwareAndClearLinkBuffers_81440D8_battle_finishBattle_8007850(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_finishBattle_8007850){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_clearSubstateFlag_801FE64 has no typed C interface yet */
static inline void call_sub_801FE64_battle_finishBattle_8007850(void) {
    GUEST_CALL(battle_clearSubstateFlag_801FE64);
}

/* register form: generated wrapper: eStruct200BC30_getRef has no typed C interface yet */
static inline Rec_eStruct200BC30 *call_eStruct200BC30_getRef(void) {
    GUEST_CALL(eStruct200BC30_getRef);
    return G(Rec_eStruct200BC30, R0);
}

/* register form: generated wrapper: eStruct200FE00_setUnk04To15h has no typed C interface yet */
static inline void call_eStruct200FE00_setUnk04To15h(void) {
    GUEST_CALL(eStruct200FE00_setUnk04To15h);
}

void store_battle_result(Toolkit *toolkit, u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840(u32 battle_result) {
    store_battle_result(&eToolkit, battle_result);
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_finishBattle_8007850(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: eStruct2038160_getBattleTerminate01 has no typed C interface yet */
static inline u32 call_eStruct2038160_getBattleTerminate01(void) {
    GUEST_CALL(eStruct2038160_getBattleTerminate01);
    return R0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_eStruct200BC30_dispatchStateHandler_801FEEE_result;
/* register form: generated wrapper: eStruct200BC30_dispatchStateHandler_801FEEE has no typed C interface yet */
static inline call_eStruct200BC30_dispatchStateHandler_801FEEE_result call_eStruct200BC30_dispatchStateHandler_801FEEE(u32 r0) {
    R0 = r0;
    R4 = r0;    /* the original has the step in r4 too */
    GUEST_CALL(eStruct200BC30_dispatchStateHandler_801FEEE);
    return (call_eStruct200BC30_dispatchStateHandler_801FEEE_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* battle_finishBattle_8007850: 08007850-0800794C THUMB, bn6f asm00_1.s:10032 */

/* Calls the battle phase handler at off_8007940[Index_01]. The original enters it with
 * R0 = index, R1 = handler, R4 = 0, and restores the entry R4 on return (pop {r4,pc}). */
static void call_phase_handler_battle_finishBattle_8007850(u32 handler, u32 index) {
    u32 saved_r4 = R4;  /* register form: the handler runs with R4 = 0, then R4 is restored */
    R0 = index;
    R1 = handler;
    R4 = 0;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
}

/* Runs the handler selected by BattleState.Index_01. */
static void run_selected_phase(BattleState *battle_state) {
    u32 index = battle_state->Index_01;
    u32 handler = off_8007940[index / sizeof(*off_8007940)];
    call_phase_handler_battle_finishBattle_8007850(handler, index);
}

/* Sets the next battle state and clears the phase/init flag. */
static void begin_finish_transition(BattleState *battle_state, u32 set_two_structs_arg) {
    call_setTwoStructs_800A840(set_two_structs_arg);
    battle_state->Index_00 = 8;
    battle_state->Index_01 = 4;
    battle_state->StatePhaseAndInitFlag = 0;
}

/* Original loc_8007862: reset the link if needed, pick the transition target,
 * then set the event flags unless the battle effects bit 3 is set. */
static void finish_battle_sequence(BattleState *battle_state) {
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0;
    if (jump_offset != 4 && jump_offset != 8)
        call_link_resetHardwareAndClearLinkBuffers_81440D8_battle_finishBattle_8007850();

    call_sub_801FE64_battle_finishBattle_8007850();

    u32 next = 5;
    jump_offset = call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0;
    if (jump_offset == 4 || jump_offset == 8) {
        u32 ref = (u32)(uintptr_t)call_eStruct200BC30_getRef();
        u32 mode = LD8(ref + 0xE);
        if (mode == 8 || mode == 2) {
            call_eStruct200FE00_setUnk04To15h();
            next = 9;
        }
    }

    begin_finish_transition(battle_state, next);

    if (call_GetBattleEffects_battle_finishBattle_8007850() & 8)
        return;

    call_SetEventFlagFromImmediate(0x17, 0x33);  /* EVENT_1733 */
    call_SetEventFlagFromImmediate(0x17, 0x35);  /* EVENT_1735 */
}

/* Original loc_8007918: count the low-HP alert timer; after 0xB4 ticks, end the battle with result 0xEE. */
static void low_hp_alert_tick(BattleState *battle_state) {
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0;
    if (jump_offset == 4 || jump_offset == 8)
        return;

    u32 timer = (u32)battle_state->LowHPAlertTimers + 1;
    battle_state->LowHPAlertTimers = timer;
    if (timer < 0xB4)
        return;

    eBattleResult = 0xEE;
    finish_battle_sequence(battle_state);
}

/* Original loc_80078D6: check the terminate status. If the battle is not terminating,
 * dispatch the state handler and run the phase; otherwise start the matching transition. */
static void battle_terminate_path(BattleState *battle_state, u32 unk) {
    u32 terminate = call_eStruct2038160_getBattleTerminate01();
    if (terminate == 0) {
        call_eStruct200BC30_dispatchStateHandler_801FEEE(unk);
        if ((unk & 8) != 0)
            return;
        run_selected_phase(battle_state);
        return;
    }

    u32 next = (terminate == 1) ? 9 : 10;
    begin_finish_transition(battle_state, next);
}

/* Battle finish entry: result 0xFF when unk == 4, otherwise the terminate or alert paths. */
static void battle_finish(BattleState *battle_state) {
    u32 unk = call_eStruct203F7D8_getUnk01();
    if (unk == 4) {
        eBattleResult = 0xFF;
        finish_battle_sequence(battle_state);
        return;
    }

    if (unk == 2 || (call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0 & 0xC) != 0)
        battle_terminate_path(battle_state, unk);
    else
        low_hp_alert_tick(battle_state);
}

Next battle_finishBattle_8007850(void) {
    u32 saved_r4 = R4;
    battle_finish(G(BattleState, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initForMatchStart_0800794C ── */
/* Battle state index that makes the battle dispatch phase run next. */
enum { BATTLE_STATE_DISPATCH = 4 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_battle_object_linked_lists(void);
/* generated wrapper: clearBattleObjectLinkedLists_800318C calls its typed function clear_battle_object_linked_lists directly (C values, no guest registers) */
static inline void call_clearBattleObjectLinkedLists_800318C(void) {
    clear_battle_object_linked_lists();
}

void initialize_t1_battle_objects(void);
/* generated wrapper: InitializeT1BattleObjectStructs calls its typed function initialize_t1_battle_objects directly (C values, no guest registers) */
static inline void call_InitializeT1BattleObjectStructs(void) {
    initialize_t1_battle_objects();
}

void init_t3_battle_object_structs(void);
/* generated wrapper: InitializeT3BattleObjectStructs calls its typed function init_t3_battle_object_structs directly (C values, no guest registers) */
static inline void call_InitializeT3BattleObjectStructs(void) {
    init_t3_battle_object_structs();
}

void init_t4_battle_object_structs(void);
/* generated wrapper: InitializeT4BattleObjectStructs calls its typed function init_t4_battle_object_structs directly (C values, no guest registers) */
static inline void call_InitializeT4BattleObjectStructs(void) {
    init_t4_battle_object_structs();
}

void maybe_set_battle_flag_0x40(void);
/* generated wrapper: battle_setBeastLinkFlag_0802E112 calls its typed function maybe_set_battle_flag_0x40 directly (C values, no guest registers) */
static inline void call_battle_setBeastLinkFlag_0802E112(void) {
    maybe_set_battle_flag_0x40();
}

void camera_reset_to_origin(void);
/* generated wrapper: camera_resetToOrigin_8007338 calls its typed function camera_reset_to_origin directly (C values, no guest registers) */
static inline void call_camera_resetToOrigin_8007338(void) {
    camera_reset_to_origin();
}

void clear_battle_counters(void);
/* generated wrapper: clearBattleCounters_800A0C6 calls its typed function clear_battle_counters directly (C values, no guest registers) */
static inline void call_clearBattleCounters_800A0C6(void) {
    clear_battle_counters();
}

void reset_battle_buffers(void);
/* generated wrapper: resetBattleBuffers_801BE70 calls its typed function reset_battle_buffers directly (C values, no guest registers) */
static inline void call_resetBattleBuffers_801BE70(void) {
    reset_battle_buffers();
}

typedef struct { u32 last_copied_word; } call_copy_8002668_result;
/* register form: generated wrapper: copy_8002668 has no typed C interface yet */
static inline call_copy_8002668_result call_copy_8002668(void) {
    GUEST_CALL(copy_8002668);
    return (call_copy_8002668_result){ R2 };
}

/* Reset the battle subsystems for a match start, then set the battle state
 * index so the battle dispatch phase runs next. */
static void battle_initForMatchStart(BattleState *battleState) {
    call_clearBattleObjectLinkedLists_800318C();
    call_InitializeT1BattleObjectStructs();
    call_InitializeT3BattleObjectStructs();
    call_InitializeT4BattleObjectStructs();
    call_battle_setBeastLinkFlag_0802E112();
    call_camera_resetToOrigin_8007338();
    call_clearBattleCounters_800A0C6();
    call_resetBattleBuffers_801BE70();
    call_copy_8002668();
    battleState->Index_01 = BATTLE_STATE_DISPATCH;
}

/* Entry point: the argument is the battle state pointer. */
Next battle_initForMatchStart_0800794C(void) {
    battle_initForMatchStart(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPhase_8007978 ── */
/* Battle phase dispatch. The table at off_800798C holds one thumb handler
 * address per phase, indexed by the StatePhase byte (0x00, 0x04, 0x08, 0x0C). */

/* Calls a guest phase handler through its code address. The handler returns here. */
static void call_phase_handler(u32 handler_address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler_address);
}

/* Looks up the current phase's handler in the table and runs it.
 * battle_state is the battle state pointer (r5). */
static void dispatch_battle_phase(BattleState *battle_state) {
    u8 phase = battle_state->StatePhase;
    u32 handler_address = off_800798C[phase / sizeof(*off_800798C)];
    call_phase_handler(handler_address);
}

/* battle_dispatchPhase_8007978: r5 = battle state. Handler effects on r5-r12 are kept. */
Next battle_dispatchPhase_8007978(void) {
    dispatch_battle_phase(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_cueThenSetState4_800799C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 battleState, extra6, extra7; } call_sub_801FE24_result;
/* register form: generated wrapper: battle_startOrRestartEffectsOverlay_801FE24 has no typed C interface yet */
static inline call_sub_801FE24_result call_sub_801FE24(void) {
    GUEST_CALL(battle_startOrRestartEffectsOverlay_801FE24);
    return (call_sub_801FE24_result){ R5, R6, R7 };
}

/* Phase 4 of the battle state: end-phase-with-effect. */
enum { STATE_PHASE_END_WITH_EFFECT = 4 };

/* Set the battle state's phase to end-phase-with-effect. */
static void cue_then_set_state4(BattleState *state) {
    state->StatePhase = STATE_PHASE_END_WITH_EFFECT;
}

/* 0800799C: push {lr}; bl battle_startOrRestartEffectsOverlay_801FE24; mov r0,#4; strb r0,[r5,#StatePhase]; pop {pc} */
Next battle_cueThenSetState4_800799C(void) {
    call_sub_801FE24_result cued = call_sub_801FE24();
    cue_then_set_state4(G(BattleState, cued.battleState));
    RETURN_TO_CALLER();
}

/* ── battle_state_endPhaseWithEffect_80079A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_state_endPhaseWithEffect_80079A8(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 connection_state, link_context; } call_sub_803DD60_result;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result call_sub_803DD60(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result){ R0, R7 };
}

typedef struct {
    u32 battle_state;
    u32 battle_buffer;
    u32 battle_context;
} call_battle_initBattleStateBuffer_800B144_result;
/* register form: generated wrapper: battle_initBattleStateBuffer_800B144 has no typed C interface yet */
static inline call_battle_initBattleStateBuffer_800B144_result call_battle_initBattleStateBuffer_800B144(void) {
    GUEST_CALL(battle_initBattleStateBuffer_800B144);
    return (call_battle_initBattleStateBuffer_800B144_result){ R5, R6, R7 };
}

enum {
    BATTLE_EFFECT_USE_LINK_SIDE = 0x8,
    BATTLE_PHASE_FINISH = 8
};

/* Record the player side for the battle and camera, then queue the finish phase. */
static void end_phase_with_effect(BattleState *battle_state) {
    u32 player_side = 0;

    if (call_GetBattleEffects_battle_state_endPhaseWithEffect_80079A8() & BATTLE_EFFECT_USE_LINK_SIDE)
        player_side = call_sub_803DD60().connection_state;

    battle_state->PlayerSide = player_side;
    eCamera.pad_4C[0] = player_side;  /* Camera's player side. */

    call_battle_initBattleStateBuffer_800B144();
    battle_state->StatePhase = BATTLE_PHASE_FINISH;
}

Next battle_state_endPhaseWithEffect_80079A8(void) {
    end_phase_with_effect(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_state_finishBattlePhase_80079d0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 bothMatch, firstId, secondId, trackedId;
    bool overflow;
} call_battle_doBothTrackedIdsMatch_800B46C_result;

/* register form: generated wrapper: battle_doBothTrackedIdsMatch_800B46C has no typed C interface yet */
static inline call_battle_doBothTrackedIdsMatch_800B46C_result call_battle_doBothTrackedIdsMatch_800B46C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_doBothTrackedIdsMatch_800B46C);
    return (call_battle_doBothTrackedIdsMatch_800B46C_result){ R0, R1, R2, R3, OVERFLOW_FLAG() };
}

void battle_resetLinkSyncFlags(void);
/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460(void) {
    battle_resetLinkSyncFlags();
}

typedef struct {
    BattleState *battleState;
    u32 copySource, copyDestination;
} call_battle_copyStructsIncludingBattleStats_800b2d8_result;

/* register form: generated wrapper: battle_copyStructsIncludingBattleStats_800b2d8 has no typed C interface yet */
static inline call_battle_copyStructsIncludingBattleStats_800b2d8_result call_battle_copyStructsIncludingBattleStats_800b2d8(void) {
    GUEST_CALL(battle_copyStructsIncludingBattleStats_800b2d8);
    return (call_battle_copyStructsIncludingBattleStats_800b2d8_result){ G(BattleState, R5), R6, R7 };
}

#define TRACKED_ID_PAIR                   0x12345678u
#define BATTLE_PHASE_REVEAL_FIELD_COLUMNS 0x0Cu

/* Wait for both tracked IDs before saving battle stats and revealing the field. */
static void battle_finish_phase(void) {
    if (!call_battle_doBothTrackedIdsMatch_800B46C(TRACKED_ID_PAIR).bothMatch)
        return;

    call_battle_resetLinkSyncFlags_800B460();

    BattleState *state =
        call_battle_copyStructsIncludingBattleStats_800b2d8().battleState;
    state->StatePhase = BATTLE_PHASE_REVEAL_FIELD_COLUMNS;
}

Next battle_state_finishBattlePhase_80079d0(void) {
    battle_finish_phase();
    RETURN_TO_CALLER();
}

/* ── battle_RevealFieldColumnsStep_80079F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_panel_column_pattern(Toolkit *toolkit);
/* generated wrapper: GetBattlePanelColumnPattern calls its typed function get_battle_panel_column_pattern directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPattern(void) {
    return get_battle_panel_column_pattern(&eToolkit);
}

void init_player_panel_tables(u32 arg0, u32 arg1);
/* generated wrapper: sub_800BF88 calls its typed function init_player_panel_tables directly (C values, no guest registers) */
static inline void call_sub_800BF88(u32 arg0, u32 arg1) {
    init_player_panel_tables(arg0, arg1);
}

typedef struct { u32 battle_state_addr, leftover_a, leftover_b; } call_battle_populateBattleFolder_800A3E4_result;
/* register form: generated wrapper: battle_populateBattleFolder_800A3E4 has no typed C interface yet */
static inline call_battle_populateBattleFolder_800A3E4_result call_battle_populateBattleFolder_800A3E4(void) {
    GUEST_CALL(battle_populateBattleFolder_800A3E4);
    return (call_battle_populateBattleFolder_800A3E4_result){ R5, R6, R7 };
}

enum {
    BATTLE_STEP_AFTER_FIELD_REVEAL = 8  /* battle-state script step that follows the reveal */
};

/* battle_RevealFieldColumnsStep_80079F0 (080079F0-08007A0C THUMB)
 * Applies the panel column pattern to the battle field, builds the battle
 * folder, then advances the battle-state script and resets its phase. */
static void reveal_field_columns(BattleState *battle_state) {
    /* The field byte is read after the pattern call, as in the original. */
    u32 pattern = call_GetBattlePanelColumnPattern();
    u8 battle_field = battle_state->BattleField;
    call_sub_800BF88(battle_field, pattern);

    call_battle_populateBattleFolder_800A3E4();

    /* Move to the next step and clear its phase/init flag. */
    battle_state->Index_01 = BATTLE_STEP_AFTER_FIELD_REVEAL;
    battle_state->StatePhaseAndInitFlag = 0;
}

Next battle_RevealFieldColumnsStep_80079F0(void) {
    reveal_field_columns(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initEntry_8007A0C ── */
/* register form: calls collision_resetAllHitData_801986C outside this file, which has no typed C interface yet */
static void call_reset_all_hit_data(void) {
    GUEST_CALL(collision_resetAllHitData_801986C);
}

/* register form: calls battle_initRefreshPanelParams_800C8F0 outside this file, which has no typed C interface yet */
static void call_sub_800C8F0(void) {
    GUEST_CALL(battle_initRefreshPanelParams_800C8F0);
}

/* register form: calls clearBattleObjectLinkedLists_800318C outside this file, which has no typed C interface yet */
static void call_clear_object_lists(void) {
    GUEST_CALL(clearBattleObjectLinkedLists_800318C);
}

/* register form: calls panel_800BFC4 outside this file, which has no typed C interface yet */
static void call_panel_update(void) {
    GUEST_CALL(panel_800BFC4);
}

/* register form: calls initUncompSpriteState_80028d4 outside this file, which has no typed C interface yet */
static void call_init_sprite_state(u32 screen_state) {
    R0 = screen_state;
    GUEST_CALL(initUncompSpriteState_80028d4);
}

/* register form: calls GetBattleEffects outside this file, which has no typed C interface yet */
static u32 call_get_battle_effects(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* register form: calls decompSprites_80029A8 outside this file, which has no typed C interface yet */
static void call_decomp_sprites(u32 data) {
    R0 = data;
    GUEST_CALL(decompSprites_80029A8);
}

/* register form: calls battle_clearEnemyFadeinList outside this file, which has no typed C interface yet */
static void call_clear_enemy_fadein_list(void) {
    GUEST_CALL(battle_clearEnemyFadeinList);
}

/* Perform all one-time setup when entering a new battle.
 * Clears hit data, resets object/panel lists, initialises the logo-sprite
 * decompressor, optionally loads extra sprite data (unless bit 3 of the
 * battle-effects flags is set), empties the enemy fade-in queue, and
 * writes index 4 so the main loop advances to battle_update_8007A44. */
static void setup_battle_entry(BattleState *battle_state) {
    call_reset_all_hit_data();
    call_sub_800C8F0();
    call_clear_object_lists();
    call_panel_update();
    call_init_sprite_state(A_eLogoScreenState);

    /* Skip sprite decomp when bit 3 of the battle-effects word is set */
    u32 effects = call_get_battle_effects();
    if (!(effects & 8)) {
        Rec_setup_battle_entry_battle_settings *battle_settings = G(Rec_setup_battle_entry_battle_settings, battle_state->BattleSettings);
        call_decomp_sprites(battle_settings->unk_0C);
    }

    call_clear_enemy_fadein_list();

    /* Set the phase index to 4 → battle_main dispatches battle_update_8007A44 */
    ST32(battle_state + oBattleState_Index_00, 4);
}

/* battle_initEntry_8007A0C(r5 = *BattleState) -> r0 = 4, r1 from callee, nz/c/v */
Next battle_initEntry_8007A0C(void) {
    setup_battle_entry(G(BattleState, R5));
    R0 = 4;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_update_8007A44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_eStruct203F7D8_unk01(void);
/* generated wrapper: eStruct203F7D8_getUnk01 calls its typed function get_eStruct203F7D8_unk01 directly (C values, no guest registers) */
static inline u32 call_eStruct203F7D8_getUnk01_battle_update_8007A44(void) {
    return get_eStruct203F7D8_unk01();
}

/* register form: generated wrapper: eStruct200BC30_getRef has no typed C interface yet */
static inline Rec_eStruct200BC30 *call_eStruct200BC30_getRef_battle_update_8007A44(void) {
    GUEST_CALL(eStruct200BC30_getRef);
    return G(Rec_eStruct200BC30, R0);
}

/* register form: generated wrapper: eStruct200FE00_setUnk04To15h has no typed C interface yet */
static inline void call_eStruct200FE00_setUnk04To15h_battle_update_8007A44(void) {
    GUEST_CALL(eStruct200FE00_setUnk04To15h);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44;
/* register form: generated wrapper: eStruct200BC30_dispatchStateHandler_801FEEE has no typed C interface yet */
static inline call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44 call_eStruct200BC30_dispatchStateHandler_801FEEE_battle_update_8007A44(u32 r0) {
    R0 = r0;
    R4 = r0;    /* the original has the step in r4 too */
    GUEST_CALL(eStruct200BC30_dispatchStateHandler_801FEEE);
    return (call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: eStruct2038160_getBattleTerminate01 has no typed C interface yet */
static inline u32 call_eStruct2038160_getBattleTerminate01_battle_update_8007A44(void) {
    GUEST_CALL(eStruct2038160_getBattleTerminate01);
    return R0;
}

void store_battle_result(Toolkit *toolkit, u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_update_8007A44(u32 battle_result) {
    store_battle_result(&eToolkit, battle_result);
}

u32 fifo_clearWriteCounter(void);
/* generated wrapper: fifo_resetWriteCounter_800A01C calls its typed function fifo_clearWriteCounter directly (C values, no guest registers) */
static inline void call_fifo_resetWriteCounter_800A01C_battle_update_8007A44(void) {
    fifo_clearWriteCounter();
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_RunBattleObjectLogic_result_battle_update_8007A44;
void run_battle_object_logic(Toolkit *toolkit);
/* register form: generated wrapper: RunBattleObjectLogic runs its typed function run_battle_object_logic directly (the adapter's statements, no GUEST_CALL) */
static inline call_RunBattleObjectLogic_result_battle_update_8007A44 call_RunBattleObjectLogic_battle_update_8007A44(u32 r2, u32 r3, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    run_battle_object_logic(G(Toolkit, R10));
    return (call_RunBattleObjectLogic_result_battle_update_8007A44){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4; GameState *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_camera_802FFF4_result;
/* register form: generated wrapper: camera_802FFF4 has no typed C interface yet */
static inline call_camera_802FFF4_result call_camera_802FFF4(void) {
    GUEST_CALL(camera_802FFF4);
    return (call_camera_802FFF4_result){ R4, G(GameState, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4; BattleState *r5; u32 r6, r7, r10; } call_panel_800BFC4_result_battle_update_8007A44;
/* register form: generated wrapper: panel_800BFC4 has no typed C interface yet */
static inline call_panel_800BFC4_result_battle_update_8007A44 call_panel_800BFC4_battle_update_8007A44(u32 r6) {
    R6 = r6;
    GUEST_CALL(panel_800BFC4);
    return (call_panel_800BFC4_result_battle_update_8007A44){ R4, G(BattleState, R5), R6, R7, R10 };
}

typedef struct { u32 r4; BattleState *r5; u32 r6; } call_setChipsForPlayerObjects_800FDC0_result;
/* register form: generated wrapper: setChipsForPlayerObjects_800FDC0 has no typed C interface yet */
static inline call_setChipsForPlayerObjects_800FDC0_result call_setChipsForPlayerObjects_800FDC0(void) {
    GUEST_CALL(setChipsForPlayerObjects_800FDC0);
    return (call_setChipsForPlayerObjects_800FDC0_result){ R4, G(BattleState, R5), R6 };
}

typedef struct { u32 r5, r6, r8, r9, r10, r11, r12; } call_battle_dispatchFlaggedUpdates_801BEE0_result;
void dispatch_flagged_updates(void);
/* register form: generated wrapper: battle_dispatchFlaggedUpdates_801BEE0 runs its typed function dispatch_flagged_updates directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_dispatchFlaggedUpdates_801BEE0_result call_battle_dispatchFlaggedUpdates_801BEE0(u32 r4) {
    R4 = r4;
    dispatch_flagged_updates();
    return (call_battle_dispatchFlaggedUpdates_801BEE0_result){ R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4; } call_runPendingHandlerForEntryPair_802CEC8_result;
/* register form: generated wrapper: runPendingHandlerForEntryPair_802CEC8 has no typed C interface yet */
static inline call_runPendingHandlerForEntryPair_802CEC8_result call_runPendingHandlerForEntryPair_802CEC8(void) {
    GUEST_CALL(runPendingHandlerForEntryPair_802CEC8);
    return (call_runPendingHandlerForEntryPair_802CEC8_result){ R4 };
}

typedef struct { u32 r4; BattleState *r5; u32 r6, r8, r9, r10, r11, r12; } call_handleVariableDamageChip_800AEE8_result;
/* register form: generated wrapper: handleVariableDamageChip_800AEE8 has no typed C interface yet */
static inline call_handleVariableDamageChip_800AEE8_result call_handleVariableDamageChip_800AEE8(void) {
    GUEST_CALL(handleVariableDamageChip_800AEE8);
    return (call_handleVariableDamageChip_800AEE8_result){ R4, G(BattleState, R5), R6, R8, R9, R10, R11, R12 };
}

typedef struct { bool z, n; } call_battle_isTimeStop_result;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result call_battle_isTimeStop(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void wrap_counters_to_u16(void);
/* generated wrapper: wrapCountersAt203CFB0ToU16_802CDFE calls its typed function wrap_counters_to_u16 directly (C values, no guest registers) */
static inline void call_wrapCountersAt203CFB0ToU16_802CDFE(void) {
    wrap_counters_to_u16();
}

typedef struct { u32 r2, r3, r4; BattleState *r5; u32 r6; bool c, v; } call_handleCustHPBug_80102AC_result;
/* register form: generated wrapper: handleCustHPBug_80102AC has no typed C interface yet */
static inline call_handleCustHPBug_80102AC_result call_handleCustHPBug_80102AC(u32 r0) {
    R0 = r0;
    GUEST_CALL(handleCustHPBug_80102AC);
    return (call_handleCustHPBug_80102AC_result){ R2, R3, R4, G(BattleState, R5), R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_update_8007A44(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4_battle_update_8007A44(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C_battle_update_8007A44(void) {
    sprite_resetPaletteCount();
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_projectAndQueueSprites_8003E18_result;
void update_sprites(void);
/* register form: generated wrapper: battleObject_projectAndQueueSprites_8003E18 runs its typed function update_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_projectAndQueueSprites_8003E18_result call_battleObject_projectAndQueueSprites_8003E18(void) {
    update_sprites();
    return (call_battleObject_projectAndQueueSprites_8003E18_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_renderObjectSprites_8004218_result;
u32 render_object_sprites(u32 r3);
/* register form: generated wrapper: battle_renderObjectSprites_8004218 runs its typed function render_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_renderObjectSprites_8004218_result call_battle_renderObjectSprites_8004218(void) {
    R3 = render_object_sprites(R3);
    return (call_battle_renderObjectSprites_8004218_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateSprites_8004510_result;
void update_battle_sprites(void);
/* register form: generated wrapper: battle_updateSprites_8004510 runs its typed function update_battle_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_updateSprites_8004510_result call_battle_updateSprites_8004510(void) {
    update_battle_sprites();
    return (call_battle_updateSprites_8004510_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_updateBattlePanels_800C5E0_result;
/* register form: generated wrapper: updateBattlePanels_800C5E0 has no typed C interface yet */
static inline call_updateBattlePanels_800C5E0_result call_updateBattlePanels_800C5E0(void) {
    GUEST_CALL(updateBattlePanels_800C5E0);
    return (call_updateBattlePanels_800C5E0_result){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_runFlaggedCallbacks_801BF64_result;
/* register form: generated wrapper: runFlaggedCallbacks_801BF64 has no typed C interface yet */
static inline call_runFlaggedCallbacks_801BF64_result call_runFlaggedCallbacks_801BF64(u32 r4) {
    R4 = r4;
    GUEST_CALL(runFlaggedCallbacks_801BF64);
    return (call_runFlaggedCallbacks_801BF64_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4; bool c, v; } call_battle_updateCustGaugeFromAI_802E156_result;
void update_cust_gauge_from_ai(Toolkit *toolkit);
/* register form: generated wrapper: battle_updateCustGaugeFromAI_802E156 runs its typed function update_cust_gauge_from_ai directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_updateCustGaugeFromAI_802E156_result call_battle_updateCustGaugeFromAI_802E156(void) {
    update_cust_gauge_from_ai(G(Toolkit, R10));
    return (call_battle_updateCustGaugeFromAI_802E156_result){ R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void reset_sprite_palette_count(void);
/* generated wrapper: battle_resetSpritePaletteCount_8003C70 calls its typed function reset_sprite_palette_count directly (C values, no guest registers) */
static inline void call_battle_resetSpritePaletteCount_8003C70(void) {
    reset_sprite_palette_count();
}

void switch_to_mode2(void);
/* generated wrapper: gameMode_switchToMode2_80046F8 calls its typed function switch_to_mode2 directly (C values, no guest registers) */
static inline void call_gameMode_switchToMode2_80046F8(void) {
    switch_to_mode2();
}

void finish_queued_sprite_group(void);
/* generated wrapper: battleObject_finishQueuedSpriteGroup_80049B0 calls its typed function finish_queued_sprite_group directly (C values, no guest registers) */
static inline void call_battleObject_finishQueuedSpriteGroup_80049B0(void) {
    finish_queued_sprite_group();
}

typedef struct { u32 r2, r3, r4; BattleState *r5; u32 r6, r7; } call_battle_queueAllOamEntries_8009FCC_result;
/* register form: generated wrapper: battle_queueAllOamEntries_8009FCC has no typed C interface yet */
static inline call_battle_queueAllOamEntries_8009FCC_result call_battle_queueAllOamEntries_8009FCC(void) {
    GUEST_CALL(battle_queueAllOamEntries_8009FCC);
    return (call_battle_queueAllOamEntries_8009FCC_result){ R2, R3, R4, G(BattleState, R5), R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; bool z, n, c, v; } call_battleObject_setupCustomChipCursorState_803C59C_result;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result call_battleObject_setupCustomChipCursorState_803C59C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result){ R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_update_8007A44: battle state tick, typed port.
 * r5 = BattleState pointer, r10 = toolkit pointer (read by most callees).
 * Callees return the guest registers they leave behind; the typed code threads them
 * through BattleRegs. Entry r4 is restored on exit, as the original's pop does. */

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9; Toolkit *r10; u32 r11, r12;
} BattleRegs;

#define BATTLE_INDEX_RUN_FRAME     0x0C  /* battle_main_8007800: battle_runFrame */
#define BATTLE_INDEX_SUB_8007F4E   0x10  /* battle_main_8007800: sub_8007F4E */
#define BATTLE_MODE_PRIMARY        0x09
#define BATTLE_MODE_SECONDARY      0x0A
#define PANEL_TURN_COUNT_LIMIT     0x14
#define PANEL_TURN_STEP_LIMIT      0xB4
#define STATUS_SKIP_MASK           0x08  /* getUnk01 status bit that skips the frame */
#define BATTLE_EFFECT_HP_BUG       0x08  /* GetBattleEffects bit that re-runs handleCustHPBug */

/* register form: the battle-mode handler is entered through the jump table (mov lr, pc; bx rN)
 * with r0 = handler and r1 = table address. It reads r2..r12 and leaves them in states no
 * typed signature can name, so the whole register file goes in and comes back out. */
static BattleRegs call_battle_mode_handler(BattleRegs regs, u32 handler) {
    R2 = regs.r2;  R3 = regs.r3;  R4 = regs.r4;  R5 = regs.r5;  R6 = regs.r6;
    R7 = regs.r7;  R8 = regs.r8;  R9 = regs.r9;  R10 = (u32)(uintptr_t)regs.r10; R11 = regs.r11;
    R12 = regs.r12;
    R0 = handler;
    R1 = A_off_8007B50;
    GUEST_CALL_ADDR(handler);
    regs.r2 = R2;  regs.r3 = R3;  regs.r4 = R4;  regs.r5 = R5;  regs.r6 = R6;
    regs.r7 = R7;  regs.r8 = R8;  regs.r9 = R9;  regs.r10 = G(Toolkit, R10); regs.r11 = R11;
    regs.r12 = R12;
    return regs;
}

/* register form: battleObject_setupCustomChipCursorState and the other callees that pass r7
 * through take it from the guest register file (their wrappers do not take it as a
 * parameter), so the game-state pointer the original loads into r7 must be placed there
 * before they run. */
static void load_r7_for_callees(u32 game_state) {
    R7 = game_state;
}

/* Paused-free frames: advance the panel turn and step counters, wrapping at their limits. */
static void advance_panel_counters(BattleState *battle_state) {
    u32 turn = (u32)battle_state->PanelTurnCount + 1;
    battle_state->PanelTurnCount = turn < PANEL_TURN_COUNT_LIMIT ? turn : 0;

    u32 step = (u32)battle_state->PanelTurnStepCounter + 1;
    battle_state->PanelTurnStepCounter = step < PANEL_TURN_STEP_LIMIT ? step : 0;
}

/* Hand the mode to setTwoStructs, then arm the sub_8007F4E index. */
static BattleRegs battle_submit_mode(BattleRegs regs, u32 mode) {
    call_setTwoStructs_800A840_battle_update_8007A44(mode);
    ST32(regs.r5 + oBattleState_Index_00, BATTLE_INDEX_SUB_8007F4E);
    return regs;
}

/* Sprite, panel and callback pass that ends every tick. */
static BattleRegs battle_end_of_frame(BattleRegs regs) {
    call_sprite_setRenderFlushState_80027B4_battle_update_8007A44();
    call_sprite_resetPaletteCount_800286C_battle_update_8007A44();

    call_battleObject_projectAndQueueSprites_8003E18_result sprites =
        call_battleObject_projectAndQueueSprites_8003E18();
    regs.r4 = sprites.r4;   regs.r5 = sprites.r5;   regs.r6 = sprites.r6;
    regs.r7 = sprites.r7;   regs.r8 = sprites.r8;   regs.r9 = sprites.r9;
    regs.r10 = G(Toolkit, sprites.r10); regs.r11 = sprites.r11; regs.r12 = sprites.r12;

    call_battle_renderObjectSprites_8004218_result rendered =
        call_battle_renderObjectSprites_8004218();
    regs.r4 = rendered.r4;   regs.r5 = rendered.r5;   regs.r6 = rendered.r6;
    regs.r7 = rendered.r7;   regs.r8 = rendered.r8;   regs.r9 = rendered.r9;
    regs.r10 = G(Toolkit, rendered.r10); regs.r11 = rendered.r11; regs.r12 = rendered.r12;

    call_battle_updateSprites_8004510_result updated = call_battle_updateSprites_8004510();
    regs.r4 = updated.r4;   regs.r5 = updated.r5;   regs.r6 = updated.r6;
    regs.r7 = updated.r7;   regs.r8 = updated.r8;   regs.r9 = updated.r9;
    regs.r10 = G(Toolkit, updated.r10); regs.r11 = updated.r11; regs.r12 = updated.r12;

    call_updateBattlePanels_800C5E0_result panels = call_updateBattlePanels_800C5E0();
    regs.r4 = panels.r4; regs.r5 = panels.r5; regs.r6 = panels.r6; regs.r7 = panels.r7;

    call_runFlaggedCallbacks_801BF64_result callbacks = call_runFlaggedCallbacks_801BF64(regs.r4);
    regs.r4 = callbacks.r4;   regs.r5 = callbacks.r5;   regs.r6 = callbacks.r6;
    regs.r7 = callbacks.r7;   regs.r8 = callbacks.r8;   regs.r9 = callbacks.r9;
    regs.r10 = G(Toolkit, callbacks.r10); regs.r11 = callbacks.r11; regs.r12 = callbacks.r12;

    call_battle_updateCustGaugeFromAI_802E156_result gauge =
        call_battle_updateCustGaugeFromAI_802E156();
    regs.r4 = gauge.r4;

    call_battle_resetSpritePaletteCount_8003C70();
    call_gameMode_switchToMode2_80046F8();
    call_battleObject_finishQueuedSpriteGroup_80049B0();

    call_battle_queueAllOamEntries_8009FCC_result oam = call_battle_queueAllOamEntries_8009FCC();
    regs.r4 = oam.r4; regs.r5 = (u32)(uintptr_t)oam.r5; regs.r6 = oam.r6; regs.r7 = oam.r7;

    call_battleObject_setupCustomChipCursorState_803C59C_result cursor =
        call_battleObject_setupCustomChipCursorState_803C59C(0xE0, 0x90);
    regs.r5 = cursor.r5; regs.r6 = cursor.r6; regs.r7 = cursor.r7;

    return regs;
}

/* Run the battle-mode handler for this tick, the object/camera/panel passes,
 * the paused-only panel counters, then the HP-bug step and the frame counter. */
static BattleRegs battle_run_frame_battle_update_8007A44(BattleRegs regs) {
    call_fifo_resetWriteCounter_800A01C_battle_update_8007A44();

    u32 mode = call_GetBattleMode();
    regs = call_battle_mode_handler(regs, off_8007B50[mode]);

    call_RunBattleObjectLogic_result_battle_update_8007A44 objects =
        call_RunBattleObjectLogic_battle_update_8007A44(regs.r2, regs.r3, regs.r8, regs.r9, regs.r11, regs.r12);
    regs.r4 = objects.r4;   regs.r5 = objects.r5;   regs.r6 = objects.r6;
    regs.r7 = objects.r7;   regs.r8 = objects.r8;   regs.r9 = objects.r9;
    regs.r10 = G(Toolkit, objects.r10); regs.r11 = objects.r11; regs.r12 = objects.r12;

    call_camera_802FFF4_result camera = call_camera_802FFF4();
    regs.r4 = camera.r4;   regs.r5 = (u32)(uintptr_t)camera.r5;   regs.r6 = camera.r6;
    regs.r7 = camera.r7;   regs.r8 = camera.r8;   regs.r9 = camera.r9;
    regs.r10 = G(Toolkit, camera.r10); regs.r11 = camera.r11; regs.r12 = camera.r12;

    call_panel_800BFC4_result_battle_update_8007A44 panel = call_panel_800BFC4_battle_update_8007A44(regs.r6);
    regs.r4 = panel.r4;   regs.r5 = (u32)(uintptr_t)panel.r5;   regs.r6 = panel.r6;
    regs.r7 = panel.r7;   regs.r10 = G(Toolkit, panel.r10);

    call_setChipsForPlayerObjects_800FDC0_result chips = call_setChipsForPlayerObjects_800FDC0();
    regs.r4 = chips.r4; regs.r5 = (u32)(uintptr_t)chips.r5; regs.r6 = chips.r6;

    call_battle_dispatchFlaggedUpdates_801BEE0_result flagged =
        call_battle_dispatchFlaggedUpdates_801BEE0(regs.r4);
    regs.r5 = flagged.r5;   regs.r6 = flagged.r6;   regs.r8 = flagged.r8;
    regs.r9 = flagged.r9;   regs.r10 = G(Toolkit, flagged.r10); regs.r11 = flagged.r11;
    regs.r12 = flagged.r12;

    call_runPendingHandlerForEntryPair_802CEC8_result pending =
        call_runPendingHandlerForEntryPair_802CEC8();
    regs.r4 = pending.r4;

    call_handleVariableDamageChip_800AEE8_result damage = call_handleVariableDamageChip_800AEE8();
    regs.r4 = damage.r4;   regs.r5 = (u32)(uintptr_t)damage.r5;   regs.r6 = damage.r6;
    regs.r8 = damage.r8;   regs.r9 = damage.r9;   regs.r10 = G(Toolkit, damage.r10);
    regs.r11 = damage.r11; regs.r12 = damage.r12;

    /* The original loads the game state into r7 whether or not the game is paused. */
    GameState *game_state = regs.r10->GameStatePtr;
    regs.r7 = (u32)(uintptr_t)game_state;
    load_r7_for_callees((u32)(uintptr_t)game_state);

    /* A paused game skips the panel counters and the wrap. */
    if (game_state->BattlePaused == 0) {
        call_battle_isTimeStop_result time_stop = call_battle_isTimeStop();
        if (time_stop.z)
            advance_panel_counters(G(BattleState, regs.r5));
        call_wrapCountersAt203CFB0ToU16_802CDFE();
    }

    call_handleCustHPBug_80102AC_result hp = call_handleCustHPBug_80102AC(0);
    regs.r2 = hp.r2; regs.r3 = hp.r3; regs.r4 = hp.r4; regs.r5 = (u32)(uintptr_t)hp.r5; regs.r6 = hp.r6;

    if ((call_GetBattleEffects_battle_update_8007A44() & BATTLE_EFFECT_HP_BUG) != 0) {
        hp = call_handleCustHPBug_80102AC(1);
        regs.r2 = hp.r2; regs.r3 = hp.r3; regs.r4 = hp.r4; regs.r5 = (u32)(uintptr_t)hp.r5; regs.r6 = hp.r6;
    }

    ST32(regs.r5 + oBattleState_SpriteRenderFrameCounter,
         LD32(regs.r5 + oBattleState_SpriteRenderFrameCounter) + 1);
    return regs;
}

/* The whole tick. Returns the registers the original leaves in r5..r12. */
static BattleRegs battle_update_core(BattleRegs regs) {
    u32 status = call_eStruct203F7D8_getUnk01_battle_update_8007A44();

    if (status == 4) {
        u32 ref = (u32)(uintptr_t)call_eStruct200BC30_getRef_battle_update_8007A44();
        u8 kind = LD8(ref + 0xE);
        if (kind == 8) {
            call_eStruct200FE00_setUnk04To15h_battle_update_8007A44();
            return battle_end_of_frame(battle_submit_mode(regs, BATTLE_MODE_PRIMARY));
        }
        if (kind == 2)
            return battle_end_of_frame(battle_submit_mode(regs, BATTLE_MODE_PRIMARY));

        ST32(regs.r5 + oBattleState_Index_00, BATTLE_INDEX_RUN_FRAME);
        return battle_end_of_frame(regs);
    }

    call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44 d =
        call_eStruct200BC30_dispatchStateHandler_801FEEE_battle_update_8007A44(status);
    regs.r2 = d.r2;   regs.r3 = d.r3;   regs.r4 = d.r4;   regs.r5 = d.r5;
    regs.r6 = d.r6;   regs.r7 = d.r7;   regs.r8 = d.r8;   regs.r9 = d.r9;
    regs.r10 = G(Toolkit, d.r10); regs.r11 = d.r11; regs.r12 = d.r12;

    /* The original tests the status value saved before the dispatch call. */
    if ((status & STATUS_SKIP_MASK) != 0)
        return battle_end_of_frame(regs);

    u32 terminate = call_eStruct2038160_getBattleTerminate01_battle_update_8007A44();
    if (terminate == 0)
        return battle_end_of_frame(battle_run_frame_battle_update_8007A44(regs));

    u32 mode = (terminate == 1) ? BATTLE_MODE_PRIMARY : BATTLE_MODE_SECONDARY;
    return battle_end_of_frame(battle_submit_mode(regs, mode));
}

/* Entry point. r2 is not an input: the dispatch call sets it before anything reads it.
 * r4 is preserved, so its entry value is restored on exit. */
Next battle_update_8007A44(void) {
    u32 entry_r4 = R4;
    BattleRegs in = { 0, R3, entry_r4, R5, R6, R7, R8, R9, G(Toolkit, R10), R11, R12 };
    BattleRegs out = battle_update_core(in);
    (R4 = entry_r4, R5 = out.r5, R6 = out.r6, R7 = out.r7, R8 = out.r8,
     R9 = out.r9, R10 = (u32)(uintptr_t)out.r10, R11 = out.r11, R12 = out.r12);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStateHandler_8007B80 ── */
/* Dispatch the current battle-state phase handler via the two-entry jump
 * table at off_8007B94.  The byte at BattleState::index_01 (offset 1)
 * selects:  0 → battle_runFrame_8007B9C,  4 → battle_state_tick_8007CA0.
 * r0 must hold the raw phase index when the handler enters (the handler
 * reads it), matching the original ldrb r0 / bx r1 sequence. */

/* register form: the jump-table handler expects r0 = phase index byte;
 * no typed wrapper covers a bx-to-computed-address call, and r5 (self)
 * is already placed by the caller. */
static void battle_state_dispatch(BattleState *self) {
    R0 = LD8((u32)(uintptr_t)self + oBattleState_Index_01);
    u32 handler = LD32(A_off_8007B94 + R0);
    GUEST_CALL_ADDR(handler);
}

/* battle_dispatchStateHandler_8007B80(r5 = *BattleState) -> (r5 r6 r7 r8 r9 r10 r11 r12 after handler) */
Next battle_dispatchStateHandler_8007B80(void) {
    battle_state_dispatch(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runFrame_8007B9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fifo_clearWriteCounter(void);
/* generated wrapper: fifo_resetWriteCounter_800A01C calls its typed function fifo_clearWriteCounter directly (C values, no guest registers) */
static inline void call_fifo_resetWriteCounter_800A01C(void) {
    fifo_clearWriteCounter();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_RunBattleObjectLogic_result;
/* register form: generated wrapper: RunBattleObjectLogic has no typed C interface yet */
static inline call_RunBattleObjectLogic_result call_RunBattleObjectLogic(u32 r2, u32 r3, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(RunBattleObjectLogic);
    return (call_RunBattleObjectLogic_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_panel_800BFC4_result;
/* register form: generated wrapper: panel_800BFC4 has no typed C interface yet */
static inline call_panel_800BFC4_result call_panel_800BFC4(u32 r6) {
    R6 = r6;
    GUEST_CALL(panel_800BFC4);
    return (call_panel_800BFC4_result){ R4, R5, R6, R7, R10 };
}

void sprite_set_render_flush_state(void);
/* generated wrapper: sprite_setRenderFlushState_80027B4 calls its typed function sprite_set_render_flush_state directly (C values, no guest registers) */
static inline void call_sprite_setRenderFlushState_80027B4(void) {
    sprite_set_render_flush_state();
}

void sprite_resetPaletteCount(void);
/* generated wrapper: sprite_resetPaletteCount_800286C calls its typed function sprite_resetPaletteCount directly (C values, no guest registers) */
static inline void call_sprite_resetPaletteCount_800286C(void) {
    sprite_resetPaletteCount();
}

/* battle_runFrame_8007B9C: 08007B9C-08007BD0 THUMB, bn6f asm00_1.s:10531
 * One battle frame: reset the FIFO write counter, run the handler for the current
 * StatePhase, run battle object logic, panels and sprite setup, reset the FIFO again.
 * Assumes the state handler leaves r2 r3 r8 r9 r11 r12 as they were on entry; the
 * adapter passes those values in. If the test shows otherwise, the handler's
 * register effects need to be modeled. */

/* Calls the state handler at handler_address with the phase in r0.
 * register form: the handler is reached through a code address (mov lr, pc; bx r1). */
static void call_state_handler(u32 phase, u32 handler_address) {
    GUEST_CALL_ADDR(handler_address);
}

static void battle_run_frame(BattleState *battle_state, u32 logic_r2, u32 logic_r3,
                             u32 logic_r8, u32 logic_r9, u32 logic_r11, u32 logic_r12) {
    call_fifo_resetWriteCounter_800A01C();

    /* The handler table is indexed by the state phase byte. */
    u32 phase = battle_state->StatePhase;
    u32 handler_address = off_8007BC8[phase / sizeof(*off_8007BC8)];
    call_state_handler(phase, handler_address);

    /* Object logic returns the r6 value that the panel step needs. */
    call_RunBattleObjectLogic_result logic =
        call_RunBattleObjectLogic(logic_r2, logic_r3, logic_r8, logic_r9, logic_r11, logic_r12);
    call_panel_800BFC4(logic.r6);

    call_sprite_setRenderFlushState_80027B4();
    call_sprite_resetPaletteCount_800286C();
    call_fifo_resetWriteCounter_800A01C();
}

/* Thin adapter: r5 is the battle state pointer. Outputs are left by the callees. */
Next battle_runFrame_8007B9C(void) {
    battle_run_frame(G(BattleState, R5), R2, R3, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_stateCountdownTick_8007BD0 ── */
/* Countdown timer values used by the countdown tick. */
#define COUNTDOWN_FRAMES        10
#define PHASE_AFTER_COUNTDOWN   4

/* Runs one frame of the countdown on the battle state.
 * First frame (sub-phase init flag clear): arm the countdown and set the flag.
 * Later frames: decrement the timer; once it runs past zero, advance the state phase. */
static void battle_countdown_tick_frame(BattleState *state) {
    if (state->SubPhaseInitFlag == 0) {
        state->CountdownTimer = COUNTDOWN_FRAMES;
        state->SubPhaseInitFlag = PHASE_AFTER_COUNTDOWN;
        return;
    }

    /* The timer is a u16. Decrement in signed 32-bit so that going below zero is visible. */
    s32 timer = state->CountdownTimer - 1;
    state->CountdownTimer = timer;
    if (timer < 0)
        state->StatePhaseAndInitFlag = PHASE_AFTER_COUNTDOWN;
}

/* battle_stateCountdownTick_8007BD0: r5 = battle state. No register outputs; clobbers r0 only. */
Next battle_stateCountdownTick_8007BD0(void) {
    battle_countdown_tick_frame(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_dispatchJumpOffset00_8007BF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 jump_offset; } call_eStruct200BC30_getJumpOffset00_result;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result call_eStruct200BC30_getJumpOffset00(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result){ R0 };
}

/* Mirrors the original's push/pop of the return address: the adapter's RETURN_TO_CALLER returns to the caller, so no stack handling is needed. */

/* Calls the handler whose Thumb code address is `target` (bit 0 set, as in the table). */
void call_code_address(u32 target) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(target);
}

/* Looks up the handler for the jump offset from eStruct200BC30_getJumpOffset00 and calls it.
 * The table holds byte offsets, so the offset is added to the table base unscaled.
 * Entries 0 and 3 point to battle_stepSubstateToState4_8007C14; entries 1 and 2 point to sub_8007C50.
 * Handlers may change the other guest state; the wrapper call leaves those values in place. */
static void dispatch_jump_offset00(void) {
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00().jump_offset;
    /* Jump table of handler code addresses (read must stay, no header type covers it) */
    u32 handler_address = off_8007C04[jump_offset / sizeof(*off_8007C04)];
    call_code_address(handler_address);
}

/* eStruct200BC30_dispatchJumpOffset00_8007BF0: no register inputs read; returns to the caller. */
Next eStruct200BC30_dispatchJumpOffset00_8007BF0(void) {
    dispatch_jump_offset00();
    RETURN_TO_CALLER();
}

/* ── battle_stepSubstateToState4_8007C14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battle_getSubstateFinishedFlag_801FE5E_result;
/* register form: generated wrapper: battle_getSubstateFinishedFlag_801FE5E has no typed C interface yet */
static inline call_battle_getSubstateFinishedFlag_801FE5E_result call_battle_getSubstateFinishedFlag_801FE5E(void) {
    GUEST_CALL(battle_getSubstateFinishedFlag_801FE5E);
    return (call_battle_getSubstateFinishedFlag_801FE5E_result){ R0, R3 };
}

void init_link_state(void);
/* generated wrapper: initLinkState calls its typed function init_link_state directly (C values, no guest registers) */
static inline void call_initLinkState(void) {
    init_link_state();
}

typedef struct { u32 r0, r1; Rec_rfu_isLinkBusy_result_r4 *r4; u32 r5, r6, r7; } call_rfu_isLinkBusy_result;
/* register form: generated wrapper: rfu_isLinkBusy has no typed C interface yet */
static inline call_rfu_isLinkBusy_result call_rfu_isLinkBusy(void) {
    GUEST_CALL(rfu_isLinkBusy);
    return (call_rfu_isLinkBusy_result){ R0, R1, G(Rec_rfu_isLinkBusy_result_r4, R4), R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4; BattleState *r5; bool c, v; } call_link_resetHardwareAndClearLinkBuffers_81440D8_result;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result call_link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result){ R2, R3, R4, G(BattleState, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 clear_substate_flag(void);
/* generated wrapper: battle_clearSubstateFlag_801FE64 calls its typed function clear_substate_flag directly (C values, no guest registers) */
static inline void call_sub_801FE64(void) {
    clear_substate_flag();
}

/* Set the battle state index to 4 and clear the phase/init halfword. */
static void enter_state4(BattleState *battleState) {
    battleState->Index_01 = 4;
    battleState->StatePhaseAndInitFlag = 0;
}

/* Wait for the link sub-phase to finish, then move the battle state on to state 4.
 * battleState is the guest address of the battle state struct (r5 on entry). */
static void battle_stepSubstateToState4(BattleState *battleState) {
    /* Sub-phase not finished yet: just advance to state 4. */
    if (call_battle_getSubstateFinishedFlag_801FE5E().r0 == 0) {
        enter_state4(battleState);
        return;
    }

    /* First time through: start the link and mark the init as done. */
    if (battleState->SubPhaseInitFlag == 0) {
        call_initLinkState();
        battleState->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
        return;
    }

    /* Link is busy and its status byte (at r4+1) is 2: keep waiting. */
    call_rfu_isLinkBusy_result link = call_rfu_isLinkBusy();
    if (link.r0 != 0) {
        if (link.r4->unk_01 == 2)
            return;
    }

    /* Otherwise reset the link hardware and buffers, then advance to state 4.
     * The reset returns the battle state pointer in r5, which the rest of the path uses. */
    call_link_resetHardwareAndClearLinkBuffers_81440D8_result reset =
        call_link_resetHardwareAndClearLinkBuffers_81440D8();
    BattleState *resetBattleState = reset.r5;
    call_sub_801FE64();
    enter_state4(resetBattleState);
}

/* battle_stepSubstateToState4_8007C14: r5 = battle state pointer.
 * inputs: r4 r5 lr; outputs: r2 r3 r5 r6 r7 */
Next battle_stepSubstateToState4_8007C14(void) {
    battle_stepSubstateToState4(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8007C50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_sub_8007C50(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r0, r2; } call_battle_getStateByteNibbles_800A832_result_sub_8007C50;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result_sub_8007C50 call_battle_getStateByteNibbles_800A832_sub_8007C50(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result_sub_8007C50){ R0, R2 };
}

typedef struct { u32 r0, r1, r2, r4, r5; bool c, v; } call_battle_comparePhaseToCustCharge_result_sub_8007C50;
/* register form: generated wrapper: battle_comparePhaseToCustCharge has no typed C interface yet */
static inline call_battle_comparePhaseToCustCharge_result_sub_8007C50 call_battle_comparePhaseToCustCharge_sub_8007C50(void) {
    GUEST_CALL(battle_comparePhaseToCustCharge);
    return (call_battle_comparePhaseToCustCharge_result_sub_8007C50){ R0, R1, R2, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_initWaitTimer_result;
/* register form: generated wrapper: battle_initWaitTimer has no typed C interface yet */
static inline call_battle_initWaitTimer_result call_battle_initWaitTimer(u32 r7) {
    R7 = r7;
    GUEST_CALL(battle_initWaitTimer);
    return (call_battle_initWaitTimer_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; } call_test0x200bc50_0x5_813D60C_result_sub_8007C50;
/* register form: generated wrapper: test0x200bc50_0x5_813D60C has no typed C interface yet */
static inline call_test0x200bc50_0x5_813D60C_result_sub_8007C50 call_test0x200bc50_0x5_813D60C_sub_8007C50(void) {
    GUEST_CALL(test0x200bc50_0x5_813D60C);
    return (call_test0x200bc50_0x5_813D60C_result_sub_8007C50){ R0, R1 };
}

u32 clear_substate_flag(void);
/* generated wrapper: battle_clearSubstateFlag_801FE64 calls its typed function clear_substate_flag directly (C values, no guest registers) */
static inline u32 call_battle_clearSubstateFlag_801FE64_sub_8007C50(void) {
    return clear_substate_flag();
}

#define EFFECT_BIT_400 0x400u

/* Operands of a CMP that leave C = carry and V = overflow. */
typedef struct {
    u32 a, b;
} cmp_pair;

/* Everything the adapter must reproduce: r0, r1, the last compare (for C and V),
 * and the value whose N and Z the last MOVS/TST left. */
typedef struct {
    u32 r0;
    u32 r1;
    cmp_pair cmp;
    u32 zn_source;
} phase_check_result;

/* CMP operands giving the requested carry and overflow. */
static cmp_pair cmp_operands_for_cv_sub_8007C50(bool carry, bool overflow) {
    cmp_pair p;
    if (carry && !overflow) {
        p.a = 1u;  p.b = 0u;
    } else if (carry) {
        p.a = 0x80000000u;  p.b = 0x7FFFFFFFu;
    } else if (overflow) {
        p.a = 0x7FFFFFFFu;  p.b = 0x80000000u;
    } else {
        p.a = 0u;  p.b = 1u;
    }
    return p;
}

/* A value whose N and Z match the given flags, for a MOVS/TST. */
static u32 zn_source_for(bool zero, bool negative) {
    if (zero)
        return 0u;
    return negative ? 0x80000000u : 1u;
}

/* End the battle sub-phase. The original's last flag setter is MOVS #0,
 * so r0 = 0 with Z set and N clear. */
static phase_check_result reset_phase(Rec_reset_phase_state *state, phase_check_result res) {
    state->Index_01 = 4;
    state->StatePhaseAndInitFlag = 0;
    res.r0 = 0;
    res.zn_source = 0;
    return res;
}

/* Body of sub_8007C50. Caveat: when bit 0x400 is clear, no compare runs and the
 * original keeps the flags GetBattleEffects left. A typed wrapper cannot expose
 * those, so C = 0 and V = 0 are used here. */
static phase_check_result battle_phase_check(u32 battle_state, u32 wait_arg) {
    phase_check_result res = {0};
    u32 state = battle_state;
    u32 out_r1 = 0x400u;   /* the original loads 0x400 into r1 before its TST */
    bool compare_failed = false;

    u32 effects = call_GetBattleEffects_sub_8007C50();
    res.cmp = cmp_operands_for_cv_sub_8007C50(false, false);

    if ((effects & EFFECT_BIT_400) != 0) {
        u32 nibbles = call_battle_getStateByteNibbles_800A832_sub_8007C50().r0;
        if (nibbles == 5 || nibbles == 9 || nibbles == 10) {
            /* The last CMP was an equal compare, so C = 1 and V = 0. */
            res.cmp = cmp_operands_for_cv_sub_8007C50(true, false);
        } else {
            call_battle_comparePhaseToCustCharge_result_sub_8007C50 cp = call_battle_comparePhaseToCustCharge_sub_8007C50();
            res.cmp = cmp_operands_for_cv_sub_8007C50(cp.c, cp.v);
            out_r1 = cp.r1;
            state = cp.r5;
            compare_failed = (cp.r0 == 0);
        }
    }

    res.r1 = out_r1;
    if (compare_failed)
        return reset_phase(G(Rec_reset_phase_state, state), res);

    /* Start the sub-phase on first entry, otherwise wait on it. */
    if (G(BattleState, state)->SubPhaseInitFlag == 0) {
        call_battle_initWaitTimer_result timer;
        G(BattleState, state)->SubPhaseInitFlag = 4;
        timer = call_battle_initWaitTimer(wait_arg);
        res.r0 = timer.r0;
        res.r1 = timer.r1;
        res.zn_source = zn_source_for(timer.z, timer.n);
        return res;
    }

    {
        call_test0x200bc50_0x5_813D60C_result_sub_8007C50 test = call_test0x200bc50_0x5_813D60C_sub_8007C50();
        res.r0 = test.r0;
        res.r1 = test.r1;
        res.zn_source = test.r0;   /* TST r0, r0 */
        if (test.r0 != 0)
            return res;
    }

    {
        u32 cleared = call_battle_clearSubstateFlag_801FE64_sub_8007C50();
        res.r1 = cleared;
    }
    return reset_phase(G(Rec_reset_phase_state, state), res);
}

/* sub_8007C50(r5 = battle state, r7 = wait argument) -> r0, r1, flags */
Next sub_8007C50(void) {
    phase_check_result res = battle_phase_check(R5, R7);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.cmp.a, res.cmp.b);
    SET_FLAGS_NZ(res.zn_source);
    RETURN_TO_CALLER();
}

/* ── battle_state_tick_8007CA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5; Toolkit *r10; bool c, v; } call_musicGameState_8000784_result;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result call_musicGameState_8000784(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result){ R3, R5, G(Toolkit, R10), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_state_tick_8007CA0(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r0, r1, r2; } call_battle_getStateByteNibbles_800A832_result;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result call_battle_getStateByteNibbles_800A832(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result){ R0, R1, R2 };
}

typedef struct { u32 r0, r2, r4, r5; bool c, v; } call_battle_comparePhaseToCustCharge_result;
/* register form: generated wrapper: battle_comparePhaseToCustCharge has no typed C interface yet */
static inline call_battle_comparePhaseToCustCharge_result call_battle_comparePhaseToCustCharge(void) {
    GUEST_CALL(battle_comparePhaseToCustCharge);
    return (call_battle_comparePhaseToCustCharge_result){ R0, R2, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 install_dummy_bg_scroll_callbacks(void);
/* generated wrapper: SetDummyBGScrollCallbacks calls its typed function install_dummy_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetDummyBGScrollCallbacks_battle_state_tick_8007CA0(void) {
    install_dummy_bg_scroll_callbacks();
}

void clear_egfx_anim_states(void);
/* generated wrapper: zeroFill_e20094C0 calls its typed function clear_egfx_anim_states directly (C values, no guest registers) */
static inline void call_zeroFill_e20094C0_battle_state_tick_8007CA0(void) {
    clear_egfx_anim_states();
}

void clear_ePalette20097a0(void);
/* generated wrapper: palette_clearEPalette20097a0_80023A8 calls its typed function clear_ePalette20097a0 directly (C values, no guest registers) */
static inline void call_palette_clearEPalette20097a0_80023A8_battle_state_tick_8007CA0(void) {
    clear_ePalette20097a0();
}

/* register form: generated wrapper: battleSettings_802D2B2 has no typed C interface yet */
static inline u32 call_battleSettings_802D2B2(void) {
    GUEST_CALL(battleSettings_802D2B2);
    return R0;
}

void store_battle_result(Toolkit *toolkit, u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_state_tick_8007CA0(u32 battle_result) {
    store_battle_result(&eToolkit, battle_result);
}

/* register form: generated wrapper: setByte_200AD04_803F4EC has no typed C interface yet */
static inline void call_setByte_200AD04_803F4EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(setByte_200AD04_803F4EC);
}

typedef struct { u32 r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6; } call_battle_snapshotPlayerHP_800FAE0_result;
/* register form: generated wrapper: battle_snapshotPlayerHP_800FAE0 has no typed C interface yet */
static inline call_battle_snapshotPlayerHP_800FAE0_result call_battle_snapshotPlayerHP_800FAE0(void) {
    GUEST_CALL(battle_snapshotPlayerHP_800FAE0);
    return (call_battle_snapshotPlayerHP_800FAE0_result){ R4, R5, R6 };
}

void scan_alive_battle_actors(Toolkit *toolkit);
/* generated wrapper: sub_800A86E calls its typed function scan_alive_battle_actors directly (C values, no guest registers) */
static inline void call_sub_800A86E(void) {
    scan_alive_battle_actors(&eToolkit);
}

typedef struct { u32 r0, r3; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0, R3 };
}

typedef struct { u32 r2, r3; bool c, v; } call_SetCurPETNaviStatsHword_result;
/* register form: generated wrapper: SetCurPETNaviStatsHword has no typed C interface yet */
static inline call_SetCurPETNaviStatsHword_result call_SetCurPETNaviStatsHword(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsHword);
    return (call_SetCurPETNaviStatsHword_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r4, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result;
void forward_battle_emotion(u32 alliance);
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 runs its typed function forward_battle_emotion directly (the adapter's statements, no GUEST_CALL) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    R0 = r0;
    forward_battle_emotion(R0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){ R1, R2, R4, R5, R6 };
}

typedef struct { u32 r2, r3; bool c, v; } call_SetCurPETNaviStatsByte_result;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result call_SetCurPETNaviStatsByte(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_result;
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* register form: generated wrapper: GetBattleNaviStatsByte runs its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (the adapter's statements, no GUEST_CALL) */
static inline call_GetBattleNaviStatsByte_result call_GetBattleNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    R0 = get_navi_stats_byte_GetBattleNaviStatsByte(R0, R1);
    return (call_GetBattleNaviStatsByte_result){ R0, R6 };
}

typedef struct { u32 r0; } call_table_GetByte16Row_203EAE0_800AB3A_result;
/* register form: generated wrapper: table_GetByte16Row_203EAE0_800AB3A has no typed C interface yet */
static inline call_table_GetByte16Row_203EAE0_800AB3A_result call_table_GetByte16Row_203EAE0_800AB3A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(table_GetByte16Row_203EAE0_800AB3A);
    return (call_table_GetByte16Row_203EAE0_800AB3A_result){ R0 };
}

void update_slot_best_records(void);
/* generated wrapper: battle_updateSlotBestRecords_802C9B8 calls its typed function update_slot_best_records directly (C values, no guest registers) */
static inline void call_battle_updateSlotBestRecords_802C9B8(void) {
    update_slot_best_records();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_SetCurNaviHPToFull_result;
/* register form: generated wrapper: SetCurNaviHPToFull has no typed C interface yet */
static inline call_SetCurNaviHPToFull_result call_SetCurNaviHPToFull(void) {
    GUEST_CALL(SetCurNaviHPToFull);
    return (call_SetCurNaviHPToFull_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7; } call_eStruct200A008_redrawOnDirtyFlags_802CA82_result;
/* register form: generated wrapper: eStruct200A008_redrawOnDirtyFlags_802CA82 has no typed C interface yet */
static inline call_eStruct200A008_redrawOnDirtyFlags_802CA82_result call_eStruct200A008_redrawOnDirtyFlags_802CA82(u32 r2) {
    R2 = r2;
    GUEST_CALL(eStruct200A008_redrawOnDirtyFlags_802CA82);
    return (call_eStruct200A008_redrawOnDirtyFlags_802CA82_result){ R4, R5, R6, R7 };
}

void zero_fill_palette_buffer(void);
/* generated wrapper: zeroFill_e20097A0 calls its typed function zero_fill_palette_buffer directly (C values, no guest registers) */
static inline void call_zeroFill_e20097A0(void) {
    zero_fill_palette_buffer();
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_battle_tickCustomScreenEffect_800A892_result;
/* register form: generated wrapper: battle_tickCustomScreenEffect_800A892 has no typed C interface yet */
static inline call_battle_tickCustomScreenEffect_800A892_result call_battle_tickCustomScreenEffect_800A892(u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_tickCustomScreenEffect_800A892);
    return (call_battle_tickCustomScreenEffect_800A892_result){ R5, R8, R9, R10, R11, R12 };
}

void clear_flags32(u32 mask);
/* generated wrapper: clear_flags32_20093A4 calls its typed function clear_flags32 directly (C values, no guest registers) */
static inline void call_clear_flags32_20093A4(u32 mask) {
    clear_flags32(mask);
}

typedef struct { u32 r3; bool v; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r10; bool z, n, c; } call_SetPrimaryToolkitPointers_result_battle_state_tick_8007CA0;
/* register form: generated wrapper: SetPrimaryToolkitPointers has no typed C interface yet */
static inline call_SetPrimaryToolkitPointers_result_battle_state_tick_8007CA0 call_SetPrimaryToolkitPointers_battle_state_tick_8007CA0(void) {
    GUEST_CALL(SetPrimaryToolkitPointers);
    return (call_SetPrimaryToolkitPointers_result_battle_state_tick_8007CA0){ R0, R1, R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

#define BATTLE_EFFECT_PLAYER_HP_SNAPSHOT  0x40
#define BATTLE_EFFECT_SKIP_NAVI_UPDATE    0x08
#define BATTLE_EFFECT_FULL_HP             0x10
#define BATTLE_EFFECT_CUSTOM_RESTART      0x400
#define BATTLE_EFFECT_KEEP_EMOTION        0x10000
#define BATTLE_EFFECT_FULL_HP_ON_LOSE     0x800000
#define BATTLE_EFFECT_FULL_FORM_ON_LOSE   0x1000
#define BATTLE_EFFECT_EMOTION_ON_LOSE     0x40000
#define BATTLE_EFFECT_FIXED_FORM_LEVEL    0x400000

#define BATTLE_RESULT_WIN       1
#define BATTLE_RESULT_LOSE      2
#define BATTLE_RESULT_ESCAPE    5
#define BATTLE_RESULT_STATE_9   9
#define BATTLE_RESULT_STATE_10  10

#define NAVI_STAT_HP_HWORD      0x40
#define NAVI_STAT_EMOTION       0x0E
#define NAVI_STAT_FORM_LEVEL    0x21
#define EMOTION_DEFAULT         0x80
#define MAX_FORM_LEVEL          3
#define BATTLE_COUNTER_MAX      0x11

/* register form: loc_8007204 is a mid-function entry (no wrapper) that takes the
 * battle settings in r0 and the toolkit pointers in r6/r7. */
static void restart_battle_8007204(u32 settings, u32 main_jumptable_ptr, u32 game_state) {
    R0 = settings;
    R6 = main_jumptable_ptr;
    R7 = game_state;
    GUEST_CALL(loc_8007204);
}

/* register form: loc_80071FE is a mid-function entry (no wrapper) that takes the
 * battle settings in r0 and the toolkit pointers in r6/r7. */
static void restart_battle_80071FE(u32 settings, u32 main_jumptable_ptr, u32 game_state) {
    R0 = settings;
    R6 = main_jumptable_ptr;
    R7 = game_state;
    GUEST_CALL(loc_80071FE);
}

/* Clear the screen layers used by the battle before restarting it. */
static void clear_battle_screen(void) {
    call_SetDummyBGScrollCallbacks_battle_state_tick_8007CA0();
    call_zeroFill_e20094C0_battle_state_tick_8007CA0();
    call_palette_clearEPalette20097a0_80023A8_battle_state_tick_8007CA0();
}

/* Per-frame end-of-battle tick: handles custom-screen restarts, escape, and
 * writes the battle results (HP, emotion, form level) back to the PET navi. */
static void battle_state_tick(u32 music_r0, u32 music_r2, BattleState *battle_state,
                              u32 r9, u32 r11, u32 r12) {
    Toolkit *toolkit = call_musicGameState_8000784(music_r0, music_r2).r10;

    S2001c04 *s2001c04 = G(Toolkit, toolkit)->S2001c04_Ptr;
    u32 main_jumptable = toolkit->MainJumptableIndexPtr;
    GameState *game_state = G(Toolkit, toolkit)->GameStatePtr;

    /* Custom-screen restart handling */
    if (call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_CUSTOM_RESTART) {
        u32 state = call_battle_getStateByteNibbles_800A832().r0;
        if (state != BATTLE_RESULT_ESCAPE && state != BATTLE_RESULT_STATE_9 &&
            state != BATTLE_RESULT_STATE_10) {
            u32 phase = call_battle_comparePhaseToCustCharge().r0;
            if (phase == 0) {
                /* Restart the battle, keeping the current phase step */
                clear_battle_screen();
                u32 step = LD32((u32)(uintptr_t)battle_state + oBattleState_PhaseStepIndex);
                u32 settings = call_battleSettings_802D2B2();
                restart_battle_8007204(settings, main_jumptable, (u32)(uintptr_t)game_state);
                ST32((u32)(uintptr_t)battle_state + oBattleState_PhaseStepIndex, step);
                return;
            }
            u32 mode;
            if (phase == 2)
                mode = 3;
            else if (phase == 1)
                mode = 1;
            else
                mode = 2;
            call_setTwoStructs_800A840_battle_state_tick_8007CA0(mode);
        }
    }

    u32 result = call_battle_getStateByteNibbles_800A832().r0;
    if (result == BATTLE_RESULT_WIN) {
        u32 count = dword_2000B30.unk_00_u16;
        if (count < BATTLE_COUNTER_MAX)
            dword_2000B30.unk_00_u16 = count + 1;
    }

    if (result == BATTLE_RESULT_ESCAPE) {
        if (!(call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_SKIP_NAVI_UPDATE)) {
            call_setByte_200AD04_803F4EC(0);
            if (!call_TestEventFlagFromImmediate(0x17, 0x33).z) {   /* EVENT_1733 set */
                clear_battle_screen();
                restart_battle_80071FE(battle_state->BattleSettings,
                                       main_jumptable, (u32)(uintptr_t)game_state);
                return;
            }
        }
    } else {
        u32 redraw_arg;   /* the r2 the last callee left behind, passed to the redraw */

        call_battle_snapshotPlayerHP_800FAE0();
        call_sub_800A86E();

        if (call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_PLAYER_HP_SNAPSHOT) {
            u32 navi = call_GetCurPETNavi().r0;
            u32 hp = battle_state->PlayerHPSnapshot;
            if (hp == 0)
                hp = 1;
            call_SetCurPETNaviStatsHword(navi, NAVI_STAT_HP_HWORD, hp);
        }

        u32 effects = call_GetBattleEffects_battle_state_tick_8007CA0();
        if (!(effects & BATTLE_EFFECT_SKIP_NAVI_UPDATE)) {
            /* Carry the battle emotion over to the PET navi */
            u32 emotion = EMOTION_DEFAULT;
            if (!(effects & BATTLE_EFFECT_KEEP_EMOTION))
                emotion = call_callPossiblyGetBattleEmotion_8015B54(
                              battle_state->PlayerSide).r2;
            call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0, NAVI_STAT_EMOTION, emotion);

            /* Form level: fixed at max, or raised by one if the table allows it */
            u32 level = MAX_FORM_LEVEL;
            if (!(call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_FIXED_FORM_LEVEL)) {
                u32 side = battle_state->PlayerSide;
                level = call_GetBattleNaviStatsByte(side, NAVI_STAT_FORM_LEVEL).r0;
                u32 row = call_table_GetByte16Row_203EAE0_800AB3A(
                              battle_state->PlayerSide, 2).r0;
                if (row == 0 && (s32)level < MAX_FORM_LEVEL)
                    level += 1;
            }
            call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0, NAVI_STAT_FORM_LEVEL, level);

            if (call_battle_getStateByteNibbles_800A832().r0 == BATTLE_RESULT_WIN)
                call_battle_updateSlotBestRecords_802C9B8();

            s2001c04->EncounterStepAccumulator = 0;
            s2001c04->EncounterRollValue = 0;
        }

        call_battle_getStateByteNibbles_800A832_result nibbles = call_battle_getStateByteNibbles_800A832();
        redraw_arg = nibbles.r2;
        if (nibbles.r0 == BATTLE_RESULT_LOSE) {
            u32 lose_effects = call_GetBattleEffects_battle_state_tick_8007CA0();
            if (lose_effects & BATTLE_EFFECT_FULL_HP_ON_LOSE)
                redraw_arg = call_SetCurNaviHPToFull().r2;
            if (lose_effects & BATTLE_EFFECT_FULL_FORM_ON_LOSE)
                redraw_arg = call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0,
                                                         NAVI_STAT_FORM_LEVEL, MAX_FORM_LEVEL).r2;
            if (lose_effects & BATTLE_EFFECT_EMOTION_ON_LOSE)
                redraw_arg = call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0,
                                                         NAVI_STAT_EMOTION, EMOTION_DEFAULT).r2;
        }

        if (call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_FULL_HP)
            redraw_arg = call_SetCurNaviHPToFull().r2;

        call_eStruct200A008_redrawOnDirtyFlags_802CA82(redraw_arg);
    }

    /* Common end of tick: unpause and refresh the screen */
    game_state->BattlePaused = 0;
    call_zeroFill_e20097A0();
    call_SetRenderInfoLCDControl(0x40);
    call_battle_tickCustomScreenEffect_800A892((u32)(uintptr_t)s2001c04, main_jumptable, (u32)(uintptr_t)game_state, r9, r11, r12);
    call_clear_flags32_20093A4(1);
    call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, 0x22);   /* EVENT_1722_BEAST_LINK_GATE_RELATED */
    battle_state->PauseFlag = 0;
    call_SetPrimaryToolkitPointers_battle_state_tick_8007CA0();
}

/* battle_state_tick_8007CA0(r5 = BattleState*, r10 = toolkit); r4..r7 restored as by the
 * original's push/pop, r8..r12 left by the callees. */
Next battle_state_tick_8007CA0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_state_tick(R0, R2, G(BattleState, R5), R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setRenderFlushState_80027B4 has no typed C interface yet */
static inline void call_sprite_setRenderFlushState_80027B4_battle_runFrame(void) {
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
}

/* register form: generated wrapper: sprite_resetPaletteCount_800286C has no typed C interface yet */
static inline void call_sprite_resetPaletteCount_800286C_battle_runFrame(void) {
    GUEST_CALL(sprite_resetPaletteCount_800286C);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_projectAndQueueSprites_8003E18_result_battle_runFrame;
/* register form: generated wrapper: battleObject_projectAndQueueSprites_8003E18 has no typed C interface yet */
static inline call_battleObject_projectAndQueueSprites_8003E18_result_battle_runFrame call_battleObject_projectAndQueueSprites_8003E18_battle_runFrame(void) {
    GUEST_CALL(battleObject_projectAndQueueSprites_8003E18);
    return (call_battleObject_projectAndQueueSprites_8003E18_result_battle_runFrame){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_renderObjectSprites_8004218_result_battle_runFrame;
/* register form: generated wrapper: battle_renderObjectSprites_8004218 has no typed C interface yet */
static inline call_battle_renderObjectSprites_8004218_result_battle_runFrame call_battle_renderObjectSprites_8004218_battle_runFrame(void) {
    GUEST_CALL(battle_renderObjectSprites_8004218);
    return (call_battle_renderObjectSprites_8004218_result_battle_runFrame){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateSprites_8004510_result_battle_runFrame;
/* register form: generated wrapper: battle_updateSprites_8004510 has no typed C interface yet */
static inline call_battle_updateSprites_8004510_result_battle_runFrame call_battle_updateSprites_8004510_battle_runFrame(void) {
    GUEST_CALL(battle_updateSprites_8004510);
    return (call_battle_updateSprites_8004510_result_battle_runFrame){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_updateBattlePanels_800C5E0_result_battle_runFrame;
/* register form: generated wrapper: updateBattlePanels_800C5E0 has no typed C interface yet */
static inline call_updateBattlePanels_800C5E0_result_battle_runFrame call_updateBattlePanels_800C5E0_battle_runFrame(void) {
    GUEST_CALL(updateBattlePanels_800C5E0);
    return (call_updateBattlePanels_800C5E0_result_battle_runFrame){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_runFlaggedCallbacks_801BF64_result_battle_runFrame;
/* register form: generated wrapper: runFlaggedCallbacks_801BF64 has no typed C interface yet */
static inline call_runFlaggedCallbacks_801BF64_result_battle_runFrame call_runFlaggedCallbacks_801BF64_battle_runFrame(u32 r4) {
    R4 = r4;
    GUEST_CALL(runFlaggedCallbacks_801BF64);
    return (call_runFlaggedCallbacks_801BF64_result_battle_runFrame){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4; bool c, v; } call_battle_updateCustGaugeFromAI_802E156_result_battle_runFrame;
/* register form: generated wrapper: battle_updateCustGaugeFromAI_802E156 has no typed C interface yet */
static inline call_battle_updateCustGaugeFromAI_802E156_result_battle_runFrame call_battle_updateCustGaugeFromAI_802E156_battle_runFrame(void) {
    GUEST_CALL(battle_updateCustGaugeFromAI_802E156);
    return (call_battle_updateCustGaugeFromAI_802E156_result_battle_runFrame){ R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_resetSpritePaletteCount_8003C70 has no typed C interface yet */
static inline void call_battle_resetSpritePaletteCount_8003C70_battle_runFrame(void) {
    GUEST_CALL(battle_resetSpritePaletteCount_8003C70);
}

/* register form: generated wrapper: gameMode_switchToMode2_80046F8 has no typed C interface yet */
static inline void call_gameMode_switchToMode2_80046F8_battle_runFrame(void) {
    GUEST_CALL(gameMode_switchToMode2_80046F8);
}

typedef struct { u32 r2; } call_battleObject_finishQueuedSpriteGroup_80049B0_result;
/* register form: generated wrapper: battleObject_finishQueuedSpriteGroup_80049B0 has no typed C interface yet */
static inline call_battleObject_finishQueuedSpriteGroup_80049B0_result call_battleObject_finishQueuedSpriteGroup_80049B0_battle_runFrame(void) {
    GUEST_CALL(battleObject_finishQueuedSpriteGroup_80049B0);
    return (call_battleObject_finishQueuedSpriteGroup_80049B0_result){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_queueAllOamEntries_8009FCC_result_battle_runFrame;
/* register form: generated wrapper: battle_queueAllOamEntries_8009FCC has no typed C interface yet */
static inline call_battle_queueAllOamEntries_8009FCC_result_battle_runFrame call_battle_queueAllOamEntries_8009FCC_battle_runFrame(void) {
    GUEST_CALL(battle_queueAllOamEntries_8009FCC);
    return (call_battle_queueAllOamEntries_8009FCC_result_battle_runFrame){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frame-status byte value written at the end of every battle frame. */
#define BATTLE_FRAME_STATUS_DONE 2

/* Jumps to the state handler at handler_addr. The original passes the state index in r0
 * and the handler address in r1 (register form: guest call through a table address). */
static void call_state_handler_battle_runFrame(u32 state_index, u32 handler_addr) {
    GUEST_CALL_ADDR(handler_addr);
}

/* Runs the current state's handler, then the frame's sprite, panel, and OAM updates in
 * order. Returns the frame-status value that was stored. */
static u32 run_battle_frame(Rec_run_battle_frame_state *state) {
    /* The table index is a raw byte offset into the handler table (not scaled). */
    u32 state_index = state->Index_01;
    u32 handler_addr = off_8007EAC[state_index / sizeof(*off_8007EAC)];
    call_state_handler_battle_runFrame(state_index, handler_addr);

    call_sprite_setRenderFlushState_80027B4_battle_runFrame();
    call_sprite_resetPaletteCount_800286C_battle_runFrame();
    call_battleObject_projectAndQueueSprites_8003E18_battle_runFrame();
    call_battle_renderObjectSprites_8004218_battle_runFrame();
    call_battle_updateSprites_8004510_battle_runFrame();

    /* runFlaggedCallbacks takes r4 as input, and r4 is the value the panel update left behind. */
    call_updateBattlePanels_800C5E0_result_battle_runFrame panels = call_updateBattlePanels_800C5E0_battle_runFrame();
    call_runFlaggedCallbacks_801BF64_battle_runFrame(panels.r4);

    call_battle_updateCustGaugeFromAI_802E156_battle_runFrame();
    call_battle_resetSpritePaletteCount_8003C70_battle_runFrame();
    call_gameMode_switchToMode2_80046F8_battle_runFrame();
    call_battleObject_finishQueuedSpriteGroup_80049B0_battle_runFrame();
    call_battle_queueAllOamEntries_8009FCC_battle_runFrame();

    /* Mark the frame as done in the battle status byte. */
    eStruct203F7D8.Unk_01 = BATTLE_FRAME_STATUS_DONE;
    return BATTLE_FRAME_STATUS_DONE;
}

Next battle_runFrame(void) {
    R0 = run_battle_frame(G(Rec_run_battle_frame_state, R5));
    R1 = A_eStruct203F7D8;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_showCommError ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: PauseBattle has no typed C interface yet */
static inline void call_PauseBattle_battle_showCommError(void) {
    GUEST_CALL(PauseBattle);
}

typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_showCommError;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_showCommError call_link_resetHardwareAndClearLinkBuffers_81440D8_battle_showCommError(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_showCommError){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_clearSubstateFlag_801FE64 has no typed C interface yet */
static inline void call_battle_clearSubstateFlag_801FE64_battle_showCommError(void) {
    GUEST_CALL(battle_clearSubstateFlag_801FE64);
}

typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result call_flags_clearBits_eStruct2035280_801BED6(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result){ R1, R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void store_battle_result(Toolkit *toolkit, u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_showCommError(u32 battle_result) {
    store_battle_result(G(Toolkit, A_eToolkit), battle_result);
}

typedef struct { u32 r2, r5; } call_screenFade_resetSecondSlot_80062EC_result_battle_showCommError;
/* register form: generated wrapper: screenFade_resetSecondSlot_80062EC has no typed C interface yet */
static inline call_screenFade_resetSecondSlot_80062EC_result_battle_showCommError call_screenFade_resetSecondSlot_80062EC_battle_showCommError(u32 r5) {
    R5 = r5;
    GUEST_CALL(screenFade_resetSecondSlot_80062EC);
    return (call_screenFade_resetSecondSlot_80062EC_result_battle_showCommError){ R2, R5 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_battle_showCommError;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_battle_showCommError call_GetCurPETNavi_battle_showCommError(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_battle_showCommError){ R0, R3 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_showCommError(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r1, r2, r3; OverworldNPCObject *r5; u32 r6, r7; bool c, v; } call_chatbox_runScript_result;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R1, R2, R3, G(OverworldNPCObject, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_showCommError (0x08007EB8): shows the comm-error text box and moves the
 * battle state to index 4. The script depends on the pet navi and battle effect bits. */

#define COMM_ERROR_FLAG_BITS            0x280000u
#define BATTLE_EFFECT_SUPPRESS_PET      0x200000u  /* effect bit 21: pet navi ignored */
#define BATTLE_EFFECT_ALT_SCRIPT        0x8u       /* effect bit 3: use the 0x5C script range */
#define BATTLE_EFFECT_SLOT_BONUS        0x20u      /* effect bit 5: no +3 script offset */
#define COMM_ERROR_SCRIPT_BASE          0x5Cu
#define BATTLE_STATE_AFTER_COMM_ERROR   4u

/* Pick the text script number from the effect bits and the current pet navi. */
static u32 comm_error_script_index(u32 effects, u32 petNavi) {
    u32 pet = petNavi;
    if ((effects & BATTLE_EFFECT_SUPPRESS_PET) != 0)
        pet = 0;
    if ((effects & BATTLE_EFFECT_ALT_SCRIPT) != 0)
        return COMM_ERROR_SCRIPT_BASE + pet;
    pet *= 4;
    if ((effects & BATTLE_EFFECT_SLOT_BONUS) == 0)
        pet += 3;
    return pet;
}

static void show_comm_error(u32 battleState) {
    call_PauseBattle_battle_showCommError();
    call_link_resetHardwareAndClearLinkBuffers_81440D8_battle_showCommError();
    call_battle_clearSubstateFlag_801FE64_battle_showCommError();
    call_flags_clearBits_eStruct2035280_801BED6(COMM_ERROR_FLAG_BITS);
    call_dispatch_801DACC(COMM_ERROR_FLAG_BITS);
    call_setTwoStructs_800A840_battle_showCommError(5);
    call_screenFade_resetSecondSlot_80062EC_battle_showCommError(battleState);

    u32 petNavi = call_GetCurPETNavi_battle_showCommError().r0;
    u32 effects = call_GetBattleEffects_battle_showCommError();
    u32 scriptIndex = comm_error_script_index(effects, petNavi);

    /* The original stores through the r5 that chatbox_runScript leaves behind. */
    call_chatbox_runScript_result chat =
        call_chatbox_runScript(A_TextScriptCommError87370C0, scriptIndex);
    ST8((u32)(uintptr_t)chat.r5 + oBattleState_Index_01, BATTLE_STATE_AFTER_COMM_ERROR);
}

Next battle_showCommError(void) {
    show_comm_error(R5);
    R0 = BATTLE_STATE_AFTER_COMM_ERROR;
    /* Only N and Z are set here; C and V stay as chatbox_runScript left them. */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8007F14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_8007F14;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_8007F14 call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_8007F14){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_8007F14;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8007F14 call_SetScreenFade_sub_8007F14(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8007F14){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of sub_8007F14: the registers it leaves behind, and the value whose
 * sign and zero-ness set the N and Z flags the caller sees. */
typedef struct {
    u32 r0, r1, r2, r3, r5;
    u32 nzValue;
} FadeCheckResult;

/* If the chatbox mask flag is set, do nothing and pass the chatbox results through.
 * Otherwise start a screen fade (12, 16) and mark the battle state as index 8. */
static FadeCheckResult fade_when_chatbox_idle(u32 r2, u32 r3, BattleState *r5) {
    FadeCheckResult res;
    call_chatbox_mask_eFlags2009F38_result_sub_8007F14 mask = call_chatbox_mask_eFlags2009F38(0x80);

    if (!mask.z) {
        /* Flag is set: leave the battle state alone. N/Z come from the mask result. */
        res.r0 = mask.r0;
        res.r1 = mask.r1;
        res.r2 = r2;
        res.r3 = r3;
        res.r5 = (u32)(uintptr_t)r5;
        res.nzValue = mask.r0;
        return res;
    }

    /* Flag is clear: fade the screen and set the battle state index. */
    call_SetScreenFade_result_sub_8007F14 fade = call_SetScreenFade_sub_8007F14(0xC, 0x10);
    r5->Index_01 = 8;

    res.r0 = 8;
    res.r1 = fade.r1;
    res.r2 = fade.r2;
    res.r3 = fade.r3;
    res.r5 = (u32)(uintptr_t)r5;
    res.nzValue = 8;
    return res;
}

/* sub_8007F14(r5 = battle object base) -> r0..r3, r5, nz, c, v */
Next sub_8007F14(void) {
    FadeCheckResult res = fade_when_chatbox_idle(R2, R3, G(BattleState, R5));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    SET_FLAGS_NZ(res.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_initNextState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R0, R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; bool c, v; } call_musicGameState_8000784_result_battle_initNextState;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result_battle_initNextState call_musicGameState_8000784_battle_initNextState(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result_battle_initNextState){ R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_FreeAllObjectsOfSpecifiedTypes_result_battle_initNextState;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_battle_initNextState call_FreeAllObjectsOfSpecifiedTypes_battle_initNextState(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_battle_initNextState){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_initNextState: once the screen fade has finished, run the battle
 * transition. Tears down the stage objects, then moves the battle state
 * machine on to its next state and resets the state phase.
 * Returns the fade-active result if the fade is still running (nonzero, and
 * the original's flags come from it), else 0 (the original's last flag-setting
 * instruction is MOV #0). */
static u32 battle_init_next_state(Rec_battle_init_next_state_battleState *battleState, u32 musicArg) {
    u32 fadeActive = call_IsScreenFadeActive().r0;

    if (fadeActive != 0)
        return fadeActive;

    call_musicGameState_8000784_battle_initNextState(0, musicArg);
    call_FreeAllObjectsOfSpecifiedTypes_battle_initNextState(0x1A);

    /* Schedule the next battle state (battle_main -> dispatch -> state tick). */
    battleState->Index_00 = 8;
    battleState->Index_01 = 4;
    battleState->StatePhaseAndInitFlag = 0;
    return 0;
}

/* battle_initNextState(r2 = music argument, r5 = battle state pointer) -> r0, flags */
Next battle_initNextState(void) {
    R0 = battle_init_next_state(G(Rec_battle_init_next_state_battleState, R5), R2);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8007F4E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_fifo_resetWriteCounter_800A01C_result;
/* register form: generated wrapper: fifo_resetWriteCounter_800A01C has no typed C interface yet */
static inline call_fifo_resetWriteCounter_800A01C_result call_fifo_resetWriteCounter_800A01C_sub_8007F4E(void) {
    GUEST_CALL(fifo_resetWriteCounter_800A01C);
    return (call_fifo_resetWriteCounter_800A01C_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: sprite_setRenderFlushState_80027B4 has no typed C interface yet */
static inline void call_sprite_setRenderFlushState_80027B4_sub_8007F4E(void) {
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
}

/* register form: generated wrapper: sprite_resetPaletteCount_800286C has no typed C interface yet */
static inline void call_sprite_resetPaletteCount_800286C_sub_8007F4E(void) {
    GUEST_CALL(sprite_resetPaletteCount_800286C);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_projectAndQueueSprites_8003E18_result_sub_8007F4E;
/* register form: generated wrapper: battleObject_projectAndQueueSprites_8003E18 has no typed C interface yet */
static inline call_battleObject_projectAndQueueSprites_8003E18_result_sub_8007F4E call_battleObject_projectAndQueueSprites_8003E18_sub_8007F4E(void) {
    GUEST_CALL(battleObject_projectAndQueueSprites_8003E18);
    return (call_battleObject_projectAndQueueSprites_8003E18_result_sub_8007F4E){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_renderObjectSprites_8004218_result_sub_8007F4E;
/* register form: generated wrapper: battle_renderObjectSprites_8004218 has no typed C interface yet */
static inline call_battle_renderObjectSprites_8004218_result_sub_8007F4E call_battle_renderObjectSprites_8004218_sub_8007F4E(void) {
    GUEST_CALL(battle_renderObjectSprites_8004218);
    return (call_battle_renderObjectSprites_8004218_result_sub_8007F4E){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateSprites_8004510_result_sub_8007F4E;
/* register form: generated wrapper: battle_updateSprites_8004510 has no typed C interface yet */
static inline call_battle_updateSprites_8004510_result_sub_8007F4E call_battle_updateSprites_8004510_sub_8007F4E(void) {
    GUEST_CALL(battle_updateSprites_8004510);
    return (call_battle_updateSprites_8004510_result_sub_8007F4E){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_updateBattlePanels_800C5E0_result_sub_8007F4E;
/* register form: generated wrapper: updateBattlePanels_800C5E0 has no typed C interface yet */
static inline call_updateBattlePanels_800C5E0_result_sub_8007F4E call_updateBattlePanels_800C5E0_sub_8007F4E(void) {
    GUEST_CALL(updateBattlePanels_800C5E0);
    return (call_updateBattlePanels_800C5E0_result_sub_8007F4E){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_runFlaggedCallbacks_801BF64_result_sub_8007F4E;
/* register form: generated wrapper: runFlaggedCallbacks_801BF64 has no typed C interface yet */
static inline call_runFlaggedCallbacks_801BF64_result_sub_8007F4E call_runFlaggedCallbacks_801BF64_sub_8007F4E(u32 r4) {
    R4 = r4;
    GUEST_CALL(runFlaggedCallbacks_801BF64);
    return (call_runFlaggedCallbacks_801BF64_result_sub_8007F4E){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4; bool c, v; } call_battle_updateCustGaugeFromAI_802E156_result_sub_8007F4E;
/* register form: generated wrapper: battle_updateCustGaugeFromAI_802E156 has no typed C interface yet */
static inline call_battle_updateCustGaugeFromAI_802E156_result_sub_8007F4E call_battle_updateCustGaugeFromAI_802E156_sub_8007F4E(void) {
    GUEST_CALL(battle_updateCustGaugeFromAI_802E156);
    return (call_battle_updateCustGaugeFromAI_802E156_result_sub_8007F4E){ R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_resetSpritePaletteCount_8003C70 has no typed C interface yet */
static inline void call_battle_resetSpritePaletteCount_8003C70_sub_8007F4E(void) {
    GUEST_CALL(battle_resetSpritePaletteCount_8003C70);
}

/* register form: generated wrapper: gameMode_switchToMode2_80046F8 has no typed C interface yet */
static inline void call_gameMode_switchToMode2_80046F8_sub_8007F4E(void) {
    GUEST_CALL(gameMode_switchToMode2_80046F8);
}

typedef struct { u32 r2; } call_battleObject_finishQueuedSpriteGroup_80049B0_result_sub_8007F4E;
/* register form: generated wrapper: battleObject_finishQueuedSpriteGroup_80049B0 has no typed C interface yet */
static inline call_battleObject_finishQueuedSpriteGroup_80049B0_result_sub_8007F4E call_battleObject_finishQueuedSpriteGroup_80049B0_sub_8007F4E(void) {
    GUEST_CALL(battleObject_finishQueuedSpriteGroup_80049B0);
    return (call_battleObject_finishQueuedSpriteGroup_80049B0_result_sub_8007F4E){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_queueAllOamEntries_8009FCC_result_sub_8007F4E;
/* register form: generated wrapper: battle_queueAllOamEntries_8009FCC has no typed C interface yet */
static inline call_battle_queueAllOamEntries_8009FCC_result_sub_8007F4E call_battle_queueAllOamEntries_8009FCC_sub_8007F4E(void) {
    GUEST_CALL(battle_queueAllOamEntries_8009FCC);
    return (call_battle_queueAllOamEntries_8009FCC_result_sub_8007F4E){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Call a battle state handler through its code address, with r0 = the state phase
 * and r1 = the handler address (the original's `mov lr, pc; bx r1`). */
static void call_state_handler_sub_8007F4E(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Results the adapter hands back in r0 and r1. */
typedef struct {
    u32 r0;
    u32 r1;
} FrameEndResult;

/* Run one frame of the battle state machine: reset the FIFO, run the handler for the
 * current state phase, then draw and queue all sprites and OAM entries. */
static FrameEndResult run_battle_state_frame(Rec_run_battle_state_frame_battleState *battleState, u32 callbackArg) {
    FrameEndResult result;
    u32 phase;
    u32 handler;

    call_fifo_resetWriteCounter_800A01C_sub_8007F4E();

    /* The phase is a raw byte offset into the handler table, not a scaled index. */
    phase = battleState->StatePhase;
    handler = off_8007F9C[phase / sizeof(*off_8007F9C)];
    call_state_handler_sub_8007F4E(phase, handler);

    call_sprite_setRenderFlushState_80027B4_sub_8007F4E();
    call_sprite_resetPaletteCount_800286C_sub_8007F4E();
    call_battleObject_projectAndQueueSprites_8003E18_sub_8007F4E();
    call_battle_renderObjectSprites_8004218_sub_8007F4E();
    call_battle_updateSprites_8004510_sub_8007F4E();
    call_updateBattlePanels_800C5E0_sub_8007F4E();
    call_runFlaggedCallbacks_801BF64_sub_8007F4E(callbackArg);
    call_battle_updateCustGaugeFromAI_802E156_sub_8007F4E();
    call_battle_resetSpritePaletteCount_8003C70_sub_8007F4E();
    call_gameMode_switchToMode2_80046F8_sub_8007F4E();
    call_battleObject_finishQueuedSpriteGroup_80049B0_sub_8007F4E();
    call_battle_queueAllOamEntries_8009FCC_sub_8007F4E();

    /* Mark the frame as finished: flag byte 1 of eStruct203F7D8 is set to 2. */
    eStruct203F7D8.Unk_01 = 2;

    result.r0 = 2;
    result.r1 = A_eStruct203F7D8;
    return result;
}

/* sub_8007F4E(self = r5 BattleState, r4 = callback argument) -> r0, r1 */
Next sub_8007F4E(void) {
    FrameEndResult end = run_battle_state_frame(G(Rec_run_battle_state_frame_battleState, R5), R4);
    R0 = end.r0;
    R1 = end.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_pauseAndFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: PauseBattle has no typed C interface yet */
static inline void call_PauseBattle(void) {
    GUEST_CALL(PauseBattle);
}

/* register form: generated wrapper: battle_clearSubstateFlag_801FE64 has no typed C interface yet */
static inline void call_battle_clearSubstateFlag_801FE64(void) {
    GUEST_CALL(battle_clearSubstateFlag_801FE64);
}

typedef struct { u32 r2, r5; } call_screenFade_resetSecondSlot_80062EC_result;
/* register form: generated wrapper: screenFade_resetSecondSlot_80062EC has no typed C interface yet */
static inline call_screenFade_resetSecondSlot_80062EC_result call_screenFade_resetSecondSlot_80062EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(screenFade_resetSecondSlot_80062EC);
    return (call_screenFade_resetSecondSlot_80062EC_result){ R2, R5 };
}

typedef struct { u32 r2; SubMenu *r5; } call_SetScreenFade_result_battle_pauseAndFadeOut;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_pauseAndFadeOut call_SetScreenFade_battle_pauseAndFadeOut(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_pauseAndFadeOut){ R2, G(SubMenu, R5) };
}

typedef struct { u32 r0, r1, r3; bool c, v; } call_IsScreenFadeActive_result_battle_pauseAndFadeOut;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_pauseAndFadeOut call_IsScreenFadeActive_battle_pauseAndFadeOut(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_pauseAndFadeOut){ R0, R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Pause the battle and start the screen fade-out the first time through.
 * Each later call waits for the fade to finish, then moves the battle to its next phase.
 * Returns the value left in r0: the fade-active result, or 4 once the fade has finished. */
static u32 pause_and_fade_out(BattleState *battle_state) {
    u32 r5 = (u32)(uintptr_t)battle_state;

    if (G(BattleState, r5)->SubPhaseInitFlag == 0) {
        /* First call: pause the battle, clear the substate, and start the fade-out. */
        call_PauseBattle();
        call_battle_clearSubstateFlag_801FE64();
        r5 = call_screenFade_resetSecondSlot_80062EC(r5).r5;
        r5 = (u32)(uintptr_t)call_SetScreenFade_battle_pauseAndFadeOut(0x0C, 0x10).r5;
        G(BattleState, r5)->SubPhaseInitFlag = 4;
    }

    /* Wait until the fade is no longer active, then advance the battle phase. */
    u32 fade_active = call_IsScreenFadeActive_battle_pauseAndFadeOut().r0;
    if (fade_active == 0) {
        G(BattleState, r5)->StatePhaseAndInitFlag = 4;
        return 4;
    }
    return fade_active;
}

Next battle_pauseAndFadeOut(void) {
    R0 = pause_and_fade_out(G(BattleState, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_requestStateTransition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_test0x200bc50_0x5_813D60C_result;
/* register form: generated wrapper: test0x200bc50_0x5_813D60C has no typed C interface yet */
static inline call_test0x200bc50_0x5_813D60C_result call_test0x200bc50_0x5_813D60C(void) {
    GUEST_CALL(test0x200bc50_0x5_813D60C);
    return (call_test0x200bc50_0x5_813D60C_result){ R0, R1 };
}

/* battle_requestStateTransition: if the battle state's gate test passes (returns 0),
 * request a transition by setting the main and tick state indices and clearing the
 * state phase/init flag. Returns the gate test's result if it was nonzero, else 0. */
static u32 battle_request_state_transition(Rec_battle_request_state_transition_battleState *battleState) {
    u32 gateResult = call_test0x200bc50_0x5_813D60C().r0;
    if (gateResult != 0)
        return gateResult;

    battleState->Index_00 = 8;       /* main dispatcher: state handler */
    battleState->Index_01 = 4;       /* state tick handler */
    battleState->StatePhaseAndInitFlag = 0;
    return 0;
}

/* battle_requestStateTransition(r5 = BattleState) -> r0 */
Next battle_requestStateTransition(void) {
    R0 = battle_request_state_transition(G(Rec_battle_request_state_transition_battleState, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
