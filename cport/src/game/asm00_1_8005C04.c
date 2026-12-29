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
#define WARP_TRANSITION_EVENT_FLAG 0x171B /* Set while the warp animation plays. */

enum {
    WARP_OBJECT_TYPE_MASK = 0x25,
    WARP_LCD_CONTROL = 0x40,
    MAP_GROUP_INTERNET_BIT = 0x80,
    WARP_ENTRY_BYTES = oWarpData_Size,
    WARP_STATE_SAME_WORLD = 2
};

u32 free_object_types(u32 type_mask);
/* generated wrapper: FreeAllObjectsOfSpecifiedTypes calls its typed function free_object_types directly (C values, no guest registers) */
static inline void call_free_all_objects_of_specified_types(u32 type_mask) {
    free_object_types(type_mask);
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_copy_words(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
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

/* Finish the warp and prepare the game state to enter the destination map. */
EnterMapOnWarpResult trigger_enter_map_on_warp(void) {
    EnterMapOnWarpResult result;
    GameState *game_state = eToolkit.GameStatePtr;

    /* Release the warp sequence and remove the old map's objects. */
    game_state->Ptr_20 = 0;
    call_free_all_objects_of_specified_types(WARP_OBJECT_TYPE_MASK);

    /* Warp table indices start at one. */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 warp_entry = (uintptr_t)warp->WarpDataPtr + (warp->WarpIndex - 1) * WARP_ENTRY_BYTES;
    call_copy_words(warp_entry, (uintptr_t)warp, WARP_ENTRY_BYTES);

    game_state = eToolkit.GameStatePtr;
    call_map_lookup_map_id(game_state->MapGroup, game_state->MapNumber);
    call_set_render_info_lcd_control(WARP_LCD_CONTROL);

    warp = eToolkit.Warp2011bb0_Ptr;
    game_state = eToolkit.GameStatePtr;

    /* Animated warps have already saved the player's return position. */
    if (!call_test_event_flag(WARP_TRANSITION_EVENT_FLAG)) {
        u32 warp_group = warp->MapGroup;
        u32 current_group = game_state->MapGroup;

        if ((warp_group ^ current_group) & MAP_GROUP_INTERNET_BIT) {
            /* Save the return position in the world the player is leaving. */
            if (warp_group & MAP_GROUP_INTERNET_BIT) {
                OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
                game_state->SavedRealWorldX = player->X;
                game_state->SavedRealWorldY = player->Y;
                game_state->SavedRealWorldZ = player->Z;
                game_state->SavedRealWorldFacingDirection = player->FacingDirection;
                game_state->SavedRealWorldMapId = (game_state->MapNumber << 8) | game_state->MapGroup;
            } else {
                OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
                game_state->SavedInternetX = player->X;
                game_state->SavedInternetY = player->Y;
                game_state->SavedInternetZ = player->Z;
                game_state->SavedInternetFacingDirection = player->FacingDirection;
                game_state->SavedInternetMapId = (game_state->MapNumber << 8) | game_state->MapGroup;
            }
        }
    }

    call_clear_event_flag(WARP_TRANSITION_EVENT_FLAG);

    /* Crossings restore the destination world's saved position. */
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
        /* Same-world warps use the destination from the selected entry. */
        warp->WarpState = WARP_STATE_SAME_WORLD;
        x = warp->X;
        y = warp->Y;
        z = warp->Z;
        facing_direction = warp->FacingDirection;
        target_map_id = warp->MapId;
    }

    game_state->PlayerX = x;
    game_state->PlayerY = y;
    game_state->PlayerZ = z;
    game_state->PlayerFacingDirection = facing_direction;

    u32 target_group = target_map_id & 0xFF;
    u32 target_number = (target_map_id >> 8) & 0xFF;

    /* Restart the map subsystem and record the map we came from. */
    game_state->SubsystemIndex = 0;
    game_state->LastMapNumber = game_state->MapNumber;
    u32 previous_group = game_state->MapGroup;
    result.old_last_map_group = game_state->LastMapGroup;
    game_state->LastMapGroup = previous_group;
    game_state->MapGroup = target_group;
    game_state->MapNumber = target_number;

    /* Restart encounter tracking on the new map. */
    S2001c04 *warp_state = eToolkit.S2001c04_Ptr;
    warp_state->EncounterStepAccumulator = 0;
    warp_state->LastEncounterCheckSteps = 0;

    result.old_map_group = previous_group;
    result.player_z = z;
    result.target_map_id = target_map_id;
    return result;
}

Next map_triggerEnterMapOnWarp_8005C04(void) {
    EnterMapOnWarpResult result = trigger_enter_map_on_warp();
    RETURN_TO_CALLER();
}

/* ── subsystem_launchBBS ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2;
} call_reqBBS_813E07C_result;
/* register form: generated wrapper: reqBBS_813E07C has no typed C interface yet */
static inline call_reqBBS_813E07C_result call_reqBBS_813E07C(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_813E07C);
    return (call_reqBBS_813E07C_result){R2};
}

void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A_subsystem_launchBBS(void) {
    copy_overworld_player_to_game_state();
}

typedef struct {
    u32 r1, r2, r3, r5;
    bool c, v;
} call_SetScreenFade_result_subsystem_launchBBS;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_subsystem_launchBBS call_SetScreenFade_subsystem_launchBBS(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_subsystem_launchBBS){R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Subsystem index that cbGameState_80050EC dispatches to gameState_runFrameAndTeardownOnFadeEnd_800555A. */
#define SUBSYSTEM_BBS 0x1C

/* Open a bulletin board: request the BBS, remember the current map group,
 * start the screen fade and switch the game state to the BBS subsystem. */
void launch_bbs(u32 bbs) {
    call_reqBBS_813E07C(bbs);

    GameState *gameState = eToolkit.GameStatePtr;
    ST16((uintptr_t)gameState + oGameState_LastMapGroup, gameState->MapId);

    call_updatePlayerGameState_800107A_subsystem_launchBBS();
    call_SetScreenFade_subsystem_launchBBS(0xC, 0x10);

    gameState->SubsystemIndex = SUBSYSTEM_BBS;
}

/* subsystem_launchBBS(r0 = BBS request argument, r10 = toolkit) */
Next subsystem_launchBBS(void) {
    launch_bbs(R0);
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

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline ScreenFadeResult call_SetScreenFade_subsystem_launchReqBBS(u32 fade_index, u32 timer) {
    return set_screen_fade(fade_index, timer, 0, 0, 0);
}

enum { BBS_FADE_ID = 0xC, BBS_FADE_SPEED = 0x10, SUBSYSTEM_OVERWORLD_SCENE_STEP = 0x30 };

/* subsystem_launchReqBBS: switch to the BBS subsystem.
 * Resets the Request BBS GUI entry, remembers the current map group as the
 * last one (copied as 16 bits, like the original), saves the player's position
 * into the game state, starts a screen fade, then sets the subsystem index so
 * the overworld scene step runs.
 * Returns what the screen fade call leaves. */
ScreenFadeResult launch_req_bbs(u32 initArg) {
    call_reqBBS_init_s_2005780(initArg);

    GameState *state = eToolkit.GameStatePtr;
    *(u16 *)&state->LastMapGroup = *(u16 *)&state->MapGroup;

    call_updatePlayerGameState_800107A_subsystem_launchReqBBS();

    ScreenFadeResult fade = call_SetScreenFade_subsystem_launchReqBBS(BBS_FADE_ID, BBS_FADE_SPEED);

    /* Trigger gamestate_runOverworldSceneStep_80055CE via cbGameState_80050EC. */
    state->SubsystemIndex = SUBSYSTEM_OVERWORLD_SCENE_STEP;

    return fade;
}

/* subsystem_launchReqBBS(r0) -> r2, r3;
 * r4-r7 are restored from the stack by the original's pop. */
Next subsystem_launchReqBBS(void) {
    ScreenFadeResult fade = launch_req_bbs(R0);
    R2 = fade.fade_params;
    R3 = fade.slot_offset;
    RETURN_TO_CALLER();
}

/* ── subsystem_launchShop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2;
} call_reqBBS_initRequestWorkArea_8046CC8_result;
/* register form: generated wrapper: reqBBS_initRequestWorkArea_8046CC8 has no typed C interface yet */
static inline call_reqBBS_initRequestWorkArea_8046CC8_result call_reqBBS_initRequestWorkArea_8046CC8(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_initRequestWorkArea_8046CC8);
    return (call_reqBBS_initRequestWorkArea_8046CC8_result){R2};
}

void copy_overworld_player_to_game_state(void);
/* generated wrapper: updatePlayerGameState_800107A calls its typed function copy_overworld_player_to_game_state directly (C values, no guest registers) */
static inline void call_updatePlayerGameState_800107A(void) {
    copy_overworld_player_to_game_state();
}

typedef struct {
    u32 r2, r3, r5;
    bool c, v;
} call_SetScreenFade_result_subsystem_launchShop;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_subsystem_launchShop call_SetScreenFade_subsystem_launchShop(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_subsystem_launchShop){R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Switch to the shop subsystem. Remember the map group being left, fade the
 * screen out, and set the subsystem index so the scenario loop picks up the shop. */
void launch_shop(u32 request_arg) {
    call_reqBBS_initRequestWorkArea_8046CC8(request_arg);

    GameState *game_state = eToolkit.GameStatePtr;
    u16 map_group = game_state->MapId;
    ST16((uintptr_t)game_state + oGameState_LastMapGroup, map_group);

    call_updatePlayerGameState_800107A();
    call_SetScreenFade_subsystem_launchShop(0xC, 0x10);

    /* 0x20: subsystem index that triggers scenario_finalizeFrameOrRestart_8005642 */
    game_state->SubsystemIndex = 0x20;
}

/* subsystem_launchShop: r0 = request argument, r10 = toolkit pointer. No results. */
Next subsystem_launchShop(void) {
    launch_shop(R0);
    RETURN_TO_CALLER();
}

/* ── subsystem_launchChipTrader ── */
PackRebuildResult rebuild_pack_and_count_categories(void);

void init_scene_chip_trader(u32 trader_arg);
/* generated wrapper: submenu_initSceneChipTrader calls its typed function init_scene_chip_trader directly (C values, no guest registers) */
static inline void call_submenu_initSceneChipTrader(u32 trader_arg) {
    init_scene_chip_trader(trader_arg);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);

enum {
    CHIP_TRADER_LAUNCHED = 0,
    CHIP_TRADER_TOO_FEW_CHIPS = 1,
    /* GameState subsystem that ticks the frame until the fade finishes */
    SUBSYSTEM_FADE_TRANSITION = 0x24,
    /* SetScreenFade fade id of the chip trader fade-out */
    SCREEN_FADE_CHIP_TRADER = 0xC,
    /* timer of the chip trader fade-out */
    SCREEN_FADE_CHIP_TRADER_TIMER = 0x10
};

/* Outcome of trying to open the chip trader, plus what the last step leaves for the caller. */

/* Open the chip trader if the player has at least `requiredChips` chips to offer.
 * The status is CHIP_TRADER_LAUNCHED, or CHIP_TRADER_TOO_FEW_CHIPS if nothing was started. */
ChipTraderLaunchResult launch_chip_trader(u32 requiredChips) {
    /* The chips the player can offer are the sum of library categories 0, 1 and 5. */
    PackRebuildResult counts = rebuild_pack_and_count_categories();
    s32 availableChips = counts.cat0_count + counts.cat1_count + counts.cat5_count;

    if (availableChips < (s32)requiredChips) {
        /* No fade is started: the caller gets the category 2 and 5 counts in the third and fourth values. */
        ScreenFadeResult noFade = {0, 0, counts.cat2_count, counts.cat5_count, 0, 0, 0};
        return (ChipTraderLaunchResult){CHIP_TRADER_TOO_FEW_CHIPS, noFade};
    }

    call_submenu_initSceneChipTrader(requiredChips);

    /* Remember where the player stands and faces, to restore it afterwards. */
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    gameState->PlayerX = player->X;
    gameState->PlayerY = player->Y;
    gameState->PlayerZ = player->Z;
    gameState->PlayerFacingDirection = player->FacingDirection;

    /* Fade out, then switch to the trader scene. */
    gameState->SubsystemIndex = SUBSYSTEM_FADE_TRANSITION;
    ScreenFadeResult fade = set_screen_fade(SCREEN_FADE_CHIP_TRADER, SCREEN_FADE_CHIP_TRADER_TIMER, counts.cat2_count,
                                            (uintptr_t)gameState, counts.cat5_count);
    return (ChipTraderLaunchResult){CHIP_TRADER_LAUNCHED, fade};
}

/* subsystem_launchChipTrader(required chip count) -> flags NZ (Z set if launched) */
Next subsystem_launchChipTrader(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    ChipTraderLaunchResult result = launch_chip_trader(R0);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    R0 = result.status, R2 = result.fade.fade_params, R3 = result.fade.slot_offset;
    SET_FLAGS_NZ(result.status);
    RETURN_TO_CALLER();
}

/* ── scene_resetAllStateForNewScene_8005D88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_FreeAllObjectsOfSpecifiedTypes_result_scene_resetAllStateForNewScene_8005D88;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_scene_resetAllStateForNewScene_8005D88
call_FreeAllObjectsOfSpecifiedTypes_scene_resetAllStateForNewScene_8005D88(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_scene_resetAllStateForNewScene_8005D88){R2, R3, R4,  R5,  R6, R7,
                                                                                               R8, R9, R10, R11, R12};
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

void reset_scratch_and_set_main_state(void);
/* generated wrapper: sub_80385F0_clearByte2011E40AndSetMainIndexC_80385F0 calls its typed function reset_scratch_and_set_main_state directly (C values, no guest registers) */
static inline void call_sub_80385F0(void) {
    reset_scratch_and_set_main_state();
}

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
    bool c, v;
} call_RandomizeExtraToolkitPointers_result;
/* register form: generated wrapper: RandomizeExtraToolkitPointers has no typed C interface yet */
static inline call_RandomizeExtraToolkitPointers_result call_RandomizeExtraToolkitPointers(void) {
    GUEST_CALL(RandomizeExtraToolkitPointers);
    return (call_RandomizeExtraToolkitPointers_result){R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline void call_reloadCurNaviStatBoosts_813c3ac_scene_resetAllStateForNewScene_8005D88(u32 r4, u32 r5, u32 r6,
                                                                                               u32 r7, u32 r9, u32 r11,
                                                                                               u32 r12) {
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88(u32 entry_r4, u32 entry_r6, u32 entry_r7,
                                                                          u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->Ptr_20 = 0;

    call_FreeAllObjectsOfSpecifiedTypes_result_scene_resetAllStateForNewScene_8005D88 freed =
        call_FreeAllObjectsOfSpecifiedTypes_scene_resetAllStateForNewScene_8005D88(0x25);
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
    call_reloadCurNaviStatBoosts_813c3ac_scene_resetAllStateForNewScene_8005D88(
        toolkit.r4, toolkit.r5, toolkit.r6, toolkit.r7, freed.r9, freed.r11, freed.r12);
    R4 = kept_r4;
    R6 = kept_r6;
    R7 = kept_r7;
}

/* scene_resetAllStateForNewScene_8005D88(): takes no arguments and returns nothing. */
Next scene_resetAllStateForNewScene_8005D88(void) {
    reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88(R4, R6, R7, R9, R11, R12);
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
static void battle_setup_sequence(void) {
    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)&eToolkit + oToolkit_GameStatePtr));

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
    battle_setup_sequence();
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
void clear_state_and_advance(void);

/* generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet.
 * Its outputs are the work values the object walk leaves; only the last three are read. */
typedef struct {
    u32 walk_2, walk_3, walk_4, walk_5, walk_6, walk_7, walk_8, walk_9, walk_10, walk_11, walk_12;
} call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 object_types,
                                                                                             u32 arg_a,
                                                                                             u32 game_state_addr,
                                                                                             u32 arg_b, u32 arg_c) {
    R0 = object_types;
    R4 = arg_a;
    R5 = game_state_addr;
    R6 = arg_b;
    R7 = arg_c;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* generated wrapper: zeroFill_8003AB2 has no typed C interface yet; it keeps the work values
 * that the last fill leaves behind (only fill_4 to fill_7 are read). */
typedef struct {
    u32 fill_2, fill_3, fill_4, fill_5, fill_6, fill_7;
} call_zeroFill_8003AB2_result;
/* register form: generated wrapper: zeroFill_8003AB2 runs its typed function init_struct_2001010 directly (the adapter's statements, no GUEST_CALL) */
static inline call_zeroFill_8003AB2_result call_zeroFill_8003AB2(void) {
    init_struct_2001010();
    return (call_zeroFill_8003AB2_result){R2, R3, R4, R5, R6, R7};
}

/* generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet; its
 * outputs are not used here. Its call leaves the final value of r2 behind, which the entry
 * hands back to its caller. */
typedef struct {
    u32 out_1, out_2, out_3, out_8, out_9, out_10, out_11, out_12;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result call_reloadCurNaviStatBoosts_813c3ac(u32 fill_4, u32 fill_5,
                                                                                               u32 fill_6, u32 fill_7,
                                                                                               u32 walk_9, u32 walk_11,
                                                                                               u32 walk_12) {
    R4 = fill_4;
    R5 = fill_5;
    R6 = fill_6;
    R7 = fill_7;
    R9 = walk_9;
    R11 = walk_11;
    R12 = walk_12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result){R1,  R2,  R3,  R8,           R9,
                                                         R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Object types to free on a scene change (bit mask passed to FreeAllObjectsOfSpecifiedTypes). */
#define NEW_SCENE_FREED_OBJECT_TYPES 0x25

/* Wipe the per-scene state before a new scene starts: free the scene's objects, reset the
 * graphics, effect and work areas, then reload the current navi's stat boosts.
 * The three caller values are passed through to the object-freeing routine. The value
 * left in r2 is the one the last callee (the navi reload) produces, so it is not set here. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void reset_state_for_new_scene(u32 caller_arg_a, u32 caller_arg_b, u32 caller_arg_c, u32 entry_r4, u32 entry_r6,
                               u32 entry_r7, u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->Ptr_20 = 0;

    call_FreeAllObjectsOfSpecifiedTypes_result freed = call_FreeAllObjectsOfSpecifiedTypes(
        NEW_SCENE_FREED_OBJECT_TYPES, caller_arg_a, (uintptr_t)game_state, caller_arg_b, caller_arg_c);

    reset_all_graphics_state_resetAllGraphicsState_8005F40();
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
    init_battle_fade_gfx_state();
    zero_fill_struct200a6a0();
    init_effect_state();
    call_zeroFill_8003AB2_result work = call_zeroFill_8003AB2();
    clear_state_and_advance();

    /* The last fill's values and the object walk's leftover values are the inputs of the navi reload. */
    call_reloadCurNaviStatBoosts_813c3ac(work.fill_4, work.fill_5, work.fill_6, work.fill_7, freed.walk_9,
                                         freed.walk_11, freed.walk_12);
    R4 = kept_r4;
    R6 = kept_r6;
    R7 = kept_r7;
}

Next clear_gameStateForNewScene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reset_state_for_new_scene(saved_r4, saved_r6, saved_r7, R4, R6, R7, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── init_resetGameState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 tmp_a, tmp_b, keep_a, keep_b, keep_c, keep_d, tmp_c, ctx_a, toolkit_ptr, ctx_b, ctx_c;
} call_FreeAllObjectsOfSpecifiedTypes_result_init_resetGameState;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_init_resetGameState
call_FreeAllObjectsOfSpecifiedTypes_init_resetGameState(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_init_resetGameState){R2, R3, R4,  R5,  R6, R7,
                                                                            R8, R9, R10, R11, R12};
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

typedef struct {
    u32 tmp_a, keep_a, keep_b, keep_c, keep_d;
} call_sub_8038A9C_result;
/* register form: generated wrapper: title_checkIconsAndAdvanceState_8038A9C has no typed C interface yet */
static inline call_sub_8038A9C_result call_sub_8038A9C(void) {
    GUEST_CALL(title_checkIconsAndAdvanceState_8038A9C);
    return (call_sub_8038A9C_result){R2, R4, R5, R6, R7};
}

typedef struct {
    u32 out_a, aux_value, out_c, out_d, ctx_a, toolkit_ptr, ctx_b, ctx_c;
    bool c, v;
} call_reloadCurNaviStatBoosts_813c3ac_result_init_resetGameState;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_init_resetGameState
call_reloadCurNaviStatBoosts_813c3ac_init_resetGameState(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_init_resetGameState){
        R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Object types freed on a game reset (bit mask for FreeAllObjectsOfSpecifiedTypes). */
#define RESET_FREED_OBJECT_TYPES 0x25

/* Reset the game state: free map/battle objects, reinitialise graphics, sprites,
 * effects and work areas, then reapply the current navi's stat boosts.
 * The pass-through values are only handed on to the object-freeing routine.
 * Returns the auxiliary value the stat-boost reload leaves behind. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 reset_game_state_init_resetGameState(u32 pass_through_a, u32 pass_through_b, u32 pass_through_c, u32 entry_r4,
                                         u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r6 = R6, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->Ptr_20 = 0;

    call_FreeAllObjectsOfSpecifiedTypes_result_init_resetGameState freed =
        call_FreeAllObjectsOfSpecifiedTypes_init_resetGameState(RESET_FREED_OBJECT_TYPES, pass_through_a,
                                                                (uintptr_t)gameState, pass_through_b, pass_through_c);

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
    u32 closed_result = reloaded.aux_value;
    R4 = kept_r4;
    R6 = kept_r6;
    R7 = kept_r7;
    return closed_result;
}

Next init_resetGameState(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    u32 auxValue = reset_game_state_init_resetGameState(savedR4, savedR6, savedR7, R4, R6, R7, R9, R11, R12);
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08005E54: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
    {
        R0 = r0;
        R5 = r5;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x8005E64 | 1u;
        CALL_LEAF(FreeAllObjectsOfSpecifiedTypes, 0x8005E64);
        SYNC_CHECK(0x8005E64, R4, R6, R7);
        r10 = R10;
        lr = LR;
        RET_ASSERT(0x8005E64);
    }
    /* 08005E64: bl resetAllGraphicsState_8005F40 */
    {
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E68 | 1u;
        CALL_LEAF(resetAllGraphicsState_8005F40, 0x8005E68);
        SYNC_CHECK(0x8005E68, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8005E68);
    }
    /* 08005E68: bl runSetupStepAndClearWorkArea_8005F6C */
    {
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E6C | 1u;
        CALL_LEAF(runSetupStepAndClearWorkArea_8005F6C, 0x8005E6C);
        SYNC_CHECK(0x8005E6C, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8005E6C);
    }
    /* 08005E6C: bl sprite_initBattleFadeGfxState_80027C4 */
    {
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E70 | 1u;
        CALL_LEAF(sprite_initBattleFadeGfxState_80027C4, 0x8005E70);
        SYNC_CHECK(0x8005E70, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8005E70);
    }
    /* 08005E70: bl zeroFill_80024A2 */
    {
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E74 | 1u;
        CALL_LEAF(zeroFill_80024A2, 0x8005E74);
        SYNC_CHECK(0x8005E74, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8005E74);
    }
    /* 08005E74: bl scenario_initEffectState_8003962 */
    {
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E78 | 1u;
        CALL_LEAF(scenario_initEffectState_8003962, 0x8005E78);
        SYNC_CHECK(0x8005E78, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8005E78);
    }
    /* 08005E78: bl zeroFill_8003AB2 */
    {
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E7C | 1u;
        CALL_LEAF(zeroFill_8003AB2, 0x8005E7C);
        SYNC_CHECK(0x8005E7C, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8005E7C);
    }
    /* 08005E7C: bl call_803D1AC // () -> void */
    {
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E80 | 1u;
        CALL_LEAF(call_803D1AC, 0x8005E80);
        SYNC_CHECK(0x8005E80, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8005E80);
    }
    /* 08005E80: bl reloadCurNaviStatBoosts_813c3ac */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8005E84 | 1u;
        CALL_LEAF(reloadCurNaviStatBoosts_813c3ac, 0x8005E84);
        SYNC_CHECK(0x8005E84, R4, R5, R6, R7);
        r0 = R0;
        r10 = R10;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x8005E84, 0)) {
            RET_MISMATCH(0x8005E84);
        }
    }
    /* 08005E84: pop {r4-r7,pc} */
    {
        u32 a = SP;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08005E86: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
    {
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x8005E94 | 1u;
        CALL_LEAF(updatePlayerGameState_800107A, 0x8005E94);
        SYNC_CHECK(0x8005E94, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8005E94);
    }
    /* 08005E94: mov r0, #0xc */
    r0 = 0xC;
    /* 08005E96: mov r1, #0x10 */
    r1 = 0x10;
    /* 08005E98: bl SetScreenFade // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        R5 = r5;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x8005E9C | 1u;
        CALL_LEAF(SetScreenFade, 0x8005E9C);
        SYNC_CHECK(0x8005E9C, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8005E9C);
    }
    /* 08005E9C: mov r0, #0x28 */
    r0 = 0x28;
    /* 08005E9E: strb r0, [r5,#oGameState_SubsystemIndex] */
    ST8(r5, r0);
    /* 08005EA0: pop {r4-r7,pc} */
    {
        u32 a = SP;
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

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);

enum {
    MAP_TRANSITION_FADE_TYPE = 0xC,
    MAP_TRANSITION_FADE_STEP = 0x10,
    SUBSYSTEM_PET_SCENE_RELOAD = 0x2C /* pet scene tick that reloads the map once the fade ends */
};

/* Begin a map change: remember the map being left and where the player stood,
 * start the screen fade, and switch the game state to the pet scene. Returns the
 * fade's parameter address and slot offset, and hands the caller's value back. */
MapTransitionRegs begin_map_transition(u32 keptValue) {
    GameState *gameState = eToolkit.GameStatePtr;

    /* Remember the map we are leaving (group and number, stored as one halfword). */
    *(u16 *)&gameState->LastMapGroup = gameState->MapId;

    call_updatePlayerGameState_800107A_startMapTransition();

    /* The fade is started here, so there is no earlier parameter address or slot offset to keep. */
    ScreenFadeResult fade =
        set_screen_fade(MAP_TRANSITION_FADE_TYPE, MAP_TRANSITION_FADE_STEP, 0, (uintptr_t)gameState, 0);

    /* Switch the game state to the pet scene once the fade completes.
     * The store goes through the game state pointer loaded at entry. */
    gameState->SubsystemIndex = SUBSYSTEM_PET_SCENE_RELOAD;

    MapTransitionRegs result = {fade.fade_params, fade.slot_offset, keptValue};
    return result;
}

/* startMapTransition: 08005EA2 THUMB inputs: r10 lr; clobbers: nz r0 */
Next startMapTransition(void) {
    MapTransitionRegs regs = begin_map_transition(R5);
    R2 = regs.r2;
    R3 = regs.r3;
    R5 = regs.r5;
    RETURN_TO_CALLER();
}

/* ── subsystem_launchMail ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void flag_submenu_after_pet_prepare(u32 mark_pending);
/* generated wrapper: pet_markSubmenuPendingOnReturn_8127990 calls its typed function flag_submenu_after_pet_prepare directly (C values, no guest registers) */
static inline void call_sub_8127990(u32 r0) {
    flag_submenu_after_pet_prepare(r0);
}

typedef struct {
    u32 leftover_first, leftover_second, leftover_third;
    bool c, v;
} call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Local names for this hand-off, taken from what the function does with each value */
enum {
    MAIL_SUBSYSTEM_INDEX = 0x34, /* GameState subsystem that runs the mail scene */
    MAIL_OPEN_FADE_ID = 0xC,     /* which screen fade to start when opening mail */
    MAIL_OPEN_FADE_SPEED = 0x10  /* second argument of SetScreenFade for that fade */
};

/* subsystem_launchMail (0x08005EC0): copies the overworld player's position and
 * facing into the game state, requests the mail subsystem, and starts a fade.
 * The redraw request is passed through to the PET menu preparation. */
void launch_mail(u32 redraw_request) {
    GameState *game_state;
    OWPlayerObject *player;

    call_sub_8127990(redraw_request);

    game_state = eToolkit.GameStatePtr;
    player = game_state->OverworldPlayerObjectPtr;

    /* Copy the player's position and facing so the mail scene starts where the player stands */
    game_state->PlayerX = player->X;
    game_state->PlayerY = player->Y;
    game_state->PlayerZ = player->Z;
    game_state->PlayerFacingDirection = player->FacingDirection;

    /* Select the mail subsystem (handled by mainState_runFrame_8005814 via cbGameState_80050EC) */
    game_state->SubsystemIndex = MAIL_SUBSYSTEM_INDEX;

    /* Start the screen fade; the return values are not needed here */
    call_SetScreenFade(MAIL_OPEN_FADE_ID, MAIL_OPEN_FADE_SPEED);
}

/* Outputs: none computed here. */
Next subsystem_launchMail(void) {
    launch_mail(R0);
    RETURN_TO_CALLER();
}

/* ── warp_ArmPendingTransition_8005EEC ── */
enum { WARP_STATE_PENDING = 1 };

/* Arm a map warp and convert the target index to one-based numbering. */
void arm_pending_transition(WarpDataEntry *warp_data_ptr, u32 map_index, u32 transition_type) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;

    warp->WarpState = WARP_STATE_PENDING;
    warp->WarpIndex = map_index + 1;
    warp->WarpDataPtr = warp_data_ptr;
    warp->MapGroupTransitionType = transition_type;
}

Next warp_ArmPendingTransition_8005EEC(void) {
    arm_pending_transition(G(WarpDataEntry, R0), R1, R2);
    RETURN_TO_CALLER();
}

/* ── warp_setSubsystemIndexTo0x10AndOthers_8005f00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void arm_pending_transition(WarpDataEntry *warp_data_ptr, u32 map_index, u32 transition_type);
/* generated wrapper: warp_ArmPendingTransition_8005EEC calls its typed function arm_pending_transition directly (C values, no guest registers) */
static inline void call_warp_ArmPendingTransition_8005EEC(u32 warp_data_ptr, u32 map_index, u32 transition_type) {
    arm_pending_transition(G(WarpDataEntry, warp_data_ptr), map_index, transition_type);
}

TickResult tick_countdown_table(void);

enum { SUBSYSTEM_INDEX_WARP = 0x10 };

/* warp_setSubsystemIndexTo0x10AndOthers_8005f00
 * Arms the pending warp transition, switches the game state to the warp subsystem,
 * then ticks the countdown table.
 * Returns the value the countdown tick leaves behind. */
u32 arm_pending_warp_and_enter_warp_subsystem(u32 warp_data_ptr, u32 map_index, u32 transition_type) {
    call_warp_ArmPendingTransition_8005EEC(warp_data_ptr, map_index, transition_type);
    eToolkit.GameStatePtr->SubsystemIndex = SUBSYSTEM_INDEX_WARP;
    TickResult tick = tick_countdown_table();
    return tick.value;
}

Next warp_setSubsystemIndexTo0x10AndOthers_8005f00(void) {
    arm_pending_warp_and_enter_warp_subsystem(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── warp_setSubsystemIndexTo0x14AndOthers_8005f14 ── */
/* Subsystem index the main loop switches to for the warp. */
enum { SUBSYSTEM_INDEX_WARP_warp_setSubsystemIndexTo0x14AndOthers_8005f14 = 0x14 };

void arm_pending_transition(WarpDataEntry *warp_data_ptr, u32 map_index, u32 transition_type);
TickResult tick_countdown_table(void);

/* Arm the pending warp transition, switch the game to the warp subsystem and tick
 * the countdown table. Returns the value the countdown tick produces. */
u32 arm_warp_and_set_subsystem_0x14(WarpDataEntry *warp_data_ptr, u32 map_index, u32 transition_type) {
    arm_pending_transition(warp_data_ptr, map_index, transition_type);

    /* Read the game state after arming, as the original does. */
    eToolkit.GameStatePtr->SubsystemIndex = SUBSYSTEM_INDEX_WARP_warp_setSubsystemIndexTo0x14AndOthers_8005f14;

    return tick_countdown_table().value;
}

Next warp_setSubsystemIndexTo0x14AndOthers_8005f14(void) {
    arm_warp_and_set_subsystem_0x14(G(WarpDataEntry, R0), R1, R2);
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

WarpEntry get_current_warp_entry(void) {
    WarpEntry entry;
    Warp2011bb0 *warpState = eToolkit.Warp2011bb0_Ptr;

    entry.warpData = (uintptr_t)warpState->WarpDataPtr;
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

u32 zero_fill_toolkit_buffer(void);
/* generated wrapper: zeroFill_e2009740 calls its typed function zero_fill_toolkit_buffer directly and returns its value (C values, no guest registers) */
static inline u32 call_zeroFill_e2009740(void) {
    return zero_fill_toolkit_buffer();
}

void zero_fill_unk200f3a0_block(void);
/* generated wrapper: zeroFill_e200F3A0 calls its typed function zero_fill_unk200f3a0_block directly (C values, no guest registers) */
static inline void call_zeroFill_e200F3A0(void) {
    zero_fill_unk200f3a0_block();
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

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0(void) {
    clear_render_mosaic_size();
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

/* ── battle_resetSpritePoolAndClearWorkBuffer_8005F78 ── */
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

/* battle_resetSpritePoolAndClearWorkBuffer_8005F78: no results. Outputs r5-r7 are left unchanged; lr and the flags are clobbered. */
Next battle_resetSpritePoolAndClearWorkBuffer_8005F78(void) {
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

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible();
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_clear_chatbox_flag_block(u32 flag_bits) {
    clear_eflags_bits(flag_bits);
}

enum {
    OPENING_LCD_CONTROL = 0x40,           /* display control: one-dimensional sprite tile mapping */
    OPENING_CHATBOX_FLAGS_CLEARED = 0x40, /* chatbox event flag bits dropped with the scene */
    OPENING_MAIN_JUMPTABLE_INDEX = 4,     /* main jumptable step the game restarts from */
    OPENING_FADE_TYPE = 8                 /* map-entry fade type of the opening state */
};

/* Tear the current scene down and send the game back to its opening state: restore the LCD render
 * defaults, release the NPCs and the chatbox, clear the chatbox event flag bits, then rewind the
 * main jumptable and reset the game state to subsystem 0 with the opening fade type.
 * Returns that fade type. */
u32 reset_to_opening_state(void) {
    call_set_lcd_render_info(OPENING_LCD_CONTROL);
    call_sub_809F68C();
    call_chatbox_8040818();
    call_clear_chatbox_flag_block(OPENING_CHATBOX_FLAGS_CLEARED);

    /* Rewind the main jumptable. */
    *eToolkit.MainJumptableIndexPtr = OPENING_MAIN_JUMPTABLE_INDEX;

    /* Reset the game state. */
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->SubsystemIndex = 0;
    game_state->EnterMapFadeType = OPENING_FADE_TYPE;
    return OPENING_FADE_TYPE;
}

Next resetGameStateToOpening_8005F84(void) {
    reset_to_opening_state();
    RETURN_TO_CALLER();
}

/* ── SetScreenFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r5;
} call_screenFade_StopAndFreePalettes_8006330_result_SetScreenFade;
/* register form: generated wrapper: screenFade_StopAndFreePalettes_8006330 has no typed C interface yet */
static inline call_screenFade_StopAndFreePalettes_8006330_result_SetScreenFade
call_screenFade_StopAndFreePalettes_8006330_SetScreenFade(u32 r0) {
    R0 = r0;
    GUEST_CALL(screenFade_StopAndFreePalettes_8006330);
    return (call_screenFade_StopAndFreePalettes_8006330_result_SetScreenFade){R5};
}

/* Start screen fade `fadeIndex` in the fade slot at `slotOffset` within eScreenFade.
 * Fade index 0xFF means "no fade" and changes nothing. A timer of 0xFF is stored as 0x100.
 * `callerR2` is only replaced when a fade is started; `callerR5` is handed back unchanged. */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset) {
    ScreenFadeResult result = {fadeIndex, timer, callerR2, slotOffset, callerR5, fadeIndex, 0xFF, 0xFFFFFFFF};

    if (fadeIndex == 0xFF) {
        return result;
    }

    u32 fade = A_eScreenFade + slotOffset;

    /* release whatever the previous fade in this slot was using */
    call_screenFade_StopAndFreePalettes_8006330_SetScreenFade(slotOffset);

    ST8(fade + 1, fadeIndex);

    u32 params = A_off_8006040 + (fadeIndex << 2);
    ST32(fade + 0x10, LD32(params + oFadeParams_Ptr_00));
    ST32(fade + 0x14, LD32(params + oFadeParams_Ptr_04));
    ST16(fade + 0x18, LD8(params + oFadeParams_Unk_0c));
    ST16(fade + 0x1C, LD8(params + oFadeParams_Unk_0d));
    ST16(fade + 8, LD8(params + oFadeParams_Unk_0e));
    ST16(fade + 0xA, LD8(params + oFadeParams_Unk_0f) << 4);

    ST8(fade, 1);
    ST8(fade + oScreenFade_ActiveFlag, 1);
    ST8(fade + 2, 0);

    result.cmpLhs = timer;
    if (timer == 0xFF) {
        timer += 1;
        /* 0xFF - (-1) sets the same flags as the original's 0xFF + 1 */
        result.cmpRhs = 0xFFFFFFFF;
    }
    ST16(fade + 4, timer);

    result.fade_index = 0;
    result.timer = timer;
    result.fade_params = params;
    return result;
}

/* SetScreenFade(r0 = fade index, r1 = timer): first fade slot */
Next SetScreenFade(void) {
    ScreenFadeResult r = set_screen_fade(R0, R1, R2, R5, 0);
    R0 = r.fade_index;
    R1 = r.timer;
    R2 = r.fade_params;
    R3 = r.slot_offset;
    R5 = r.r5;
    SET_FLAGS_CMP(r.cmpLhs, r.cmpRhs);
    RETURN_TO_CALLER();
}

/* loc_8006274(r0 = fade index, r1 = timer): second fade slot */
Next loc_8006274(void) {
    ScreenFadeResult r = set_screen_fade(R0, R1, R2, R5, 0x20);
    R0 = r.fade_index;
    R1 = r.timer;
    R2 = r.fade_params;
    R3 = r.slot_offset;
    R5 = r.r5;
    SET_FLAGS_CMP(r.cmpLhs, r.cmpRhs);
    RETURN_TO_CALLER();
}

/* ── screenFade_80062C8 ── */
/* eScreenFade holds the fade state bytes: byte +1 is the fade mode, byte +3 is the active flag. */

/* Reads the two fade state bytes (zero-extended). */
ScreenFadeBytes read_screen_fade_bytes(void) {
    ScreenFadeBytes bytes;
    bytes.fade_mode = eScreenFade.pad_00[1]; /* byte +1: fade mode, not yet a named member */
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

/* ── screenFade_enterSub80062DAWithZero_80062D0 ── */
/* register form: screenFade_enterSub80062DAWithZero_80062D0 is only an entry stub. It pushes {r5, lr} and
 * branches into the body at loc_80062DA, which pops that frame itself, so the
 * guest stack frame has to be built here. No generated wrapper covers the body.
 * Untested assumption: GUEST_CALL returns correctly when the body pops the
 * caller's lr from this frame. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 run_shared_body_with_mode(u32 mode, u32 entry_r5) {
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    u32 return_address = LR;

    SP -= 8;
    ST32(SP, R5);
    ST32(SP + 4, return_address);

    R0 = mode;
    GUEST_CALL(loc_80062DA); /* restores r5 and releases the frame */

    LR = return_address;
    return R5;
}

/* screenFade_enterSub80062DAWithZero_80062D0(r5): run the shared routine at loc_80062DA with mode 0 */
Next screenFade_enterSub80062DAWithZero_80062D0(void) {
    R5 = run_shared_body_with_mode(0, R5);
    RETURN_TO_CALLER();
}

/* ── screenFade_clearSecondSlot_80062D6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r5;
} call_screenFade_StopAndFreePalettes_8006330_result;
/* register form: generated wrapper: screenFade_StopAndFreePalettes_8006330 has no typed C interface yet */
static inline call_screenFade_StopAndFreePalettes_8006330_result call_screenFade_StopAndFreePalettes_8006330(u32 r0) {
    R0 = r0;
    GUEST_CALL(screenFade_StopAndFreePalettes_8006330);
    return (call_screenFade_StopAndFreePalettes_8006330_result){R2, R5};
}

typedef struct {
    u32 r1, r2, r3;
    bool c, v;
} call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

#define SCREEN_FADE_BLOCK_BYTES 0x20

/* Stops the screen fade at the given offset, then clears the 0x20-byte fade block
 * at eScreenFade + offset. Shared by screenFade_clearSecondSlot_80062D6 and loc_80062DA. */
void clear_screen_fade_block(u32 offset) {
    u32 block = A_eScreenFade + offset;
    call_screenFade_StopAndFreePalettes_8006330(offset);
    call_ZeroFillByWord(block, SCREEN_FADE_BLOCK_BYTES);
}

/* screenFade_clearSecondSlot_80062D6: starts at offset 0x20 and returns to the caller with r5 restored. */
Next screenFade_clearSecondSlot_80062D6(void) {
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
u32 run_shared_body_with_mode(u32 mode, u32 entry_r5);
/* generated wrapper: screenFade_enterSub80062DAWithZero_80062D0 calls its typed function run_shared_body_with_mode directly (C values, no guest registers) */
static inline u32 call_sub_80062D0(u32 r5) {
    return run_shared_body_with_mode(0, r5);
}

void clear_screen_fade_block(u32 offset);

enum {
    SECOND_FADE_SLOT_OFFSET = 0x20 /* where the second screen-fade slot starts in eScreenFade */
};

/* screenFade_resetSecondSlot_80062EC: run the shared fade reset for the first slot, then stop and
 * zero-fill the second screen-fade slot. Returns the caller's slot value as the first step
 * leaves it. The reset status is scratch and is returned as 0. */

sub_80062EC_result run_sub_80062EC(u32 slot) {
    sub_80062EC_result out;

    slot = call_sub_80062D0(slot);
    clear_screen_fade_block(SECOND_FADE_SLOT_OFFSET);
    out.reset_status = 0;
    out.slot = slot;
    return out;
}

/* screenFade_resetSecondSlot_80062EC(slot = input, lr = return address) -> reset status, slot */
Next screenFade_resetSecondSlot_80062EC(void) {
    sub_80062EC_result out = run_sub_80062EC(R5);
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

/* Reads the ActiveFlag byte of the screen fade at fade_offset from eScreenFade.
 * The caller compares the result with 1 to test whether the fade is active. */
static ScreenFadeCheck check_screen_fade_active(u32 fade_offset) {
    ScreenFadeCheck check;
    check.fade_offset = fade_offset;
    check.active_flag = LD8(A_eScreenFade + fade_offset + oScreenFade_ActiveFlag);
    return check;
}

/* Entry from isScreenFadeActive_80062FC: checks the default screen fade slot. */
ScreenFadeCheck check_default_screen_fade_active(void) {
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
#define SCREEN_FADE_SLOTS     2
#define SCREEN_FADE_SLOT_SIZE 0x20
#define SCREEN_FADE_ACTIVE    1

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

        if (LD8(slot) != SCREEN_FADE_ACTIVE) {
            continue;
        }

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
PaletteSlot terminate_palette_slot(u32 slotIndex);
/* generated wrapper: Terminate_ePalette20097a0_Transform calls its typed function terminate_palette_slot directly (C values, no guest registers) */
static inline u32 call_Terminate_ePalette20097a0_Transform(u32 slotIndex) {
    return (u32)(uintptr_t)terminate_palette_slot(slotIndex).slotAddress;
}

ScreenFade *init_screen_fade_block(u32 fadeOffset, ScreenFade *callerFade);

/* One eScreenFade entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u8 PaletteBase;
    u8 pad_0D[0x13];
} ScreenFadePaletteRecord;

/* The fade's two palette pool slots, counted from its palette base. */
enum { FADE_FIRST_PALETTE_SLOT = 0x12, FADE_SECOND_PALETTE_SLOT = 0x13 };

/* Stop one screen fade and free the two palette slots it was using.
 * fadeOffset is the byte offset of the fade's entry in eScreenFade.
 * Returns the address of the second freed slot. */
u32 stop_and_free_fade_palettes(u32 fadeOffset) {
    ScreenFade *entry = (ScreenFade *)((u8 *)&eScreenFade + fadeOffset);
    ScreenFadePaletteRecord *fade = (ScreenFadePaletteRecord *)init_screen_fade_block(fadeOffset, entry);

    /* The palette base is read again before each call. */
    call_Terminate_ePalette20097a0_Transform(fade->PaletteBase + FADE_FIRST_PALETTE_SLOT);
    return call_Terminate_ePalette20097a0_Transform(fade->PaletteBase + FADE_SECOND_PALETTE_SLOT);
}

Next screenFade_StopAndFreePalettes_8006330(void) {
    stop_and_free_fade_palettes(R0);
    RETURN_TO_CALLER();
}

/* ── screenFade_InitFadeBlock_800634C ── */
/* screenFade_InitFadeBlock_800634C: resets one fade block, found at a byte offset into eScreenFade.
 * The block offset >> 4 is stored as the fade's step count; the other fields written are cleared.
 * callerFade is handed back unchanged. */
ScreenFade *init_screen_fade_block(u32 fadeOffset, ScreenFade *callerFade) {
    ScreenFade *fade = (ScreenFade *)((u8 *)&eScreenFade + fadeOffset);
    /* layout of the bytes that ScreenFade leaves as padding */
    Rec_init_screen_fade_block_block *block = (Rec_init_screen_fade_block_block *)fade;

    block->unk_0C = fadeOffset >> 4; /* step count from the block offset */
    fade->ActiveFlag = 0;
    block->unk_00 = 0;
    block->unk_02 = 0;
    block->unk_0D = 0;

    return callerFade;
}

/* screenFade_InitFadeBlock_800634C(r0 = fade block offset) -> r5 (unchanged) */
Next screenFade_InitFadeBlock_800634C(void) {
    R5 = (u32)(uintptr_t)init_screen_fade_block(R0, G(ScreenFade, R5));
    RETURN_TO_CALLER();
}

/* ── screenFade_advanceAndRepaint_8006366 ── */
/* Field layout of one entry in the eScreenFade array (the fade this routine steps). */
#define oScreenFade_Started     0x2  /* u8  - latched on the first update; the countdown starts the frame after */
#define oScreenFade_Step        0x4  /* u16 - amount taken off Counter on each update */
#define oScreenFade_Counter     0x6  /* u16 - fade time left; grey level = Counter >> 4 */
#define oScreenFade_Id          0x8  /* u16 - id handed to both palette repaint calls */
#define oScreenFade_EndCounter  0xA  /* u16 - Counter value at which the fade is finished */
#define oScreenFade_PalBase     0xC  /* u8  - base palette slot; repaints use PalBase+0x12 / +0x13 */
#define oScreenFade_Palette1    0x10 /* u32 - palette repainted through slot PalBase+0x12 */
#define oScreenFade_Palette2    0x14 /* u32 - palette repainted through slot PalBase+0x13 */
#define oScreenFade_RepaintArg1 0x18 /* u16 - extra argument of the first repaint call */
#define oScreenFade_RepaintArg2 0x1C /* u16 - extra argument of the second repaint call */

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
void screen_fade_update(Rec_screen_fade_update_fade *fade) {
    u16 counter = fade->unk_06;
    u16 step = fade->unk_04;
    u8 started = fade->unk_02;

    fade->unk_02 = 1;

    /* The frame the fade appears on does not tick down yet. */
    if (started) {
        if (counter >= step) {
            counter -= step;
        } else {
            counter = 0;
        }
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

    repaint_fade_palette(fade->unk_08, color, fade->unk_18, fade->unk_0C + 0x12, fade->unk_10);
    repaint_fade_palette(fade->unk_08, color, fade->unk_1C, fade->unk_0C + 0x13, fade->unk_14);
}

/* screenFade_advanceAndRepaint_8006366(r5 = fade entry): per-frame update of one screen fade.
 * r2/r3 end up holding what the last callee leaves behind (on the stop path r3 carries the
 * old Started flag through the callee), and r4/r5 keep their incoming values, so there
 * are no register results for the adapter to write. */
Next screenFade_advanceAndRepaint_8006366(void) {
    screen_fade_update(G(Rec_screen_fade_update_fade, R5));
    RETURN_TO_CALLER();
}

/* ── screenFade_tickGreyCountdown_80063C0 ── */
u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);
void load_sprite_palettes(ScreenFade *sprite, u32 paletteArg);
void screenFade_startOrLoadPalettes(u32 paletteIndex, ScreenFade *fadeAddr, u32 callerValue);

/* start of the fade state block, layout as this function uses it */
typedef struct {
    u8 pad_00[2];
    u8 Started; /* 0 until the first update */
} GreyCountdownHeader;

/* rest of the fade state block after the active flag, layout as this function uses it */
typedef struct {
    u16 Step;         /* amount subtracted from the level each update */
    u16 Level;        /* current fade level */
    u16 FillPriority; /* priority of both palette fills */
    u16 EndLevel;     /* filling stops at or below this level */
    u8 PaletteSlot;
    u8 pad_09[3];
    u32 PaletteA;
    u32 PaletteB;
    u16 ColorCountA;
    u8 pad_16[2];
    u16 ColorCountB;
    u8 pad_1A[2];
} GreyCountdownState;

enum {
    FILL_A_SLOT_OFFSET = 0x12, /* software palette slots, counted from the fade's slot */
    FILL_B_SLOT_OFFSET = 0x13
};

/* Advance a downward fade by one update. While the level is above the end level,
 * fill the two software palette slots with a gray of that brightness and reload
 * the sprite palettes; otherwise hand off to the screen fade routine. */
static void update_fade_down(ScreenFade *fade) {
    GreyCountdownHeader *header = (GreyCountdownHeader *)fade->pad_00;
    GreyCountdownState *state = (GreyCountdownState *)fade->pad_04;
    s32 level = state->Level;
    s32 step = state->Step;
    u8 started = header->Started;

    header->Started = 1;

    /* the first update shows the starting level unchanged */
    if (started != 0) {
        level -= step;
        if (level < 0) {
            level = 0;
        }
    }
    state->Level = level;

    if (level <= state->EndLevel) {
        screenFade_startOrLoadPalettes(level, fade, 1);
        return;
    }

    /* same intensity in all three 5-bit color channels */
    u32 intensity = level >> 4;
    u32 gray = intensity | (intensity << 5) | (intensity << 10);

    Palette20097a0 *slots = (Palette20097a0 *)ePalette20097a0;

    set_palette_slot(&slots[state->PaletteSlot + FILL_A_SLOT_OFFSET], state->FillPriority, gray, state->ColorCountA,
                     state->PaletteA);
    set_palette_slot(&slots[state->PaletteSlot + FILL_B_SLOT_OFFSET], state->FillPriority, gray, state->ColorCountB,
                     state->PaletteB);
    load_sprite_palettes(fade, gray);
}

/* screenFade_tickGreyCountdown_80063C0(r5 = fade state); r0-r3 and flags are left as the last callee set them */
Next screenFade_tickGreyCountdown_80063C0(void) {
    u32 saved_r4 = R4, saved_r6 = R6; /* the callees can leave these changed */
    update_fade_down(G(ScreenFade, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── sprite_loadPalettes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r5, r6, r7;
    bool z, n, c, v;
} call_palette_fillSoftwareSlot_8002378_result;
/* register form: generated wrapper: palette_fillSoftwareSlot_8002378 has no typed C interface yet */
static inline call_palette_fillSoftwareSlot_8002378_result call_palette_fillSoftwareSlot_8002378(u32 r0, u32 r1, u32 r2,
                                                                                                 u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
    return (call_palette_fillSoftwareSlot_8002378_result){
        R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* One palette fill for a sprite. The fill source is the palette block at
 * sprite+baseOffset, offset by the 16-bit index at sprite+indexOffset
 * (32 bytes per entry). The palette ID comes from sprite+8 and the slot from
 * sprite+0xC plus slotBase. */
static void load_sprite_palette_block(u32 sprite, u32 paletteArg, u32 baseOffset, u32 indexOffset, u32 paletteCount,
                                      u32 slotBase) {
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
enum {
    FIRST_PALETTE_LOAD_INDEX = 0x10, /* indices below this start a screen fade instead */
    GRAY_FADE_ID = 0x64,             /* screen fade started by those low indices */
    GRAY_FADE_TIMER = 0xFF
};

void load_sprite_palettes(ScreenFade *sprite, u32 paletteArg);
ScreenFade *init_screen_fade_block(u32 fadeOffset, ScreenFade *callerFade);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
u32 step_gray_fade(Rec_step_gray_fade_fade *fade, u32 saved_r4);

/* Palette/fade dispatcher.
 * A palette index below the limit (signed compare) starts a screen fade: reset the
 * caller's fade block, start the gray fade, then step its two-slot gray shade.
 * Otherwise pack index/16 into all three 5-bit channels of a grey colour and load
 * the palettes with it. */
void screenFade_startOrLoadPalettes(u32 paletteIndex, ScreenFade *fadeAddr, u32 callerValue) {
    if ((s32)paletteIndex < FIRST_PALETTE_LOAD_INDEX) {
        ScreenFade *fade = init_screen_fade_block((uintptr_t)fadeAddr - A_eScreenFade, fadeAddr);
        /* The last two arguments are only handed back when no fade is started. */
        set_screen_fade(GRAY_FADE_ID, GRAY_FADE_TIMER, 0, (uintptr_t)fade, 0);
        step_gray_fade((Rec_step_gray_fade_fade *)fade, callerValue);
        return;
    }

    u32 shade = paletteIndex >> 4;
    u32 greyColor = shade | (shade << 5) | (shade << 10);
    load_sprite_palettes(fadeAddr, greyColor);
}

/* screenFade_startOrLoadPalettes_8006444: r1 = palette index, r5 = fade address.
 * r4 and r6 are preserved across the callees. */
Next screenFade_startOrLoadPalettes_8006444(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    screenFade_startOrLoadPalettes(R1, G(ScreenFade, R5), R4);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── screenFade_stepGrayTwoSlots_800647C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r5, r6, r7;
    bool z, n, c, v;
} call_sub_8002378_result;
/* register form: generated wrapper: palette_fillSoftwareSlot_8002378 has no typed C interface yet */
static inline call_sub_8002378_result call_sub_8002378(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
    return (call_sub_8002378_result){R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Fields of the fade state that r5 points to */
enum {
    FADE_ACTIVE = 0x03,    /* u8: cleared once the level reaches its limit */
    FADE_STEP = 0x04,      /* u16: added to the level on each update */
    FADE_LEVEL = 0x06,     /* u16: current level, in 1/16ths of a color step */
    FADE_ARG0 = 0x08,      /* u16: first argument of both palette_fillSoftwareSlot_8002378 calls */
    FADE_LIMIT = 0x0A,     /* u16: level at which the fade ends */
    FADE_SLOT = 0x0C,      /* u8: base of the two slot numbers */
    FADE_FIRST_R4 = 0x10,  /* u32 */
    FADE_SECOND_R4 = 0x14, /* u32 */
    FADE_FIRST_R2 = 0x18,  /* u16 */
    FADE_SECOND_R2 = 0x1C  /* u16 */
};

/* Advance the fade by one step (stopping at its limit), then pass the matching
 * gray color to palette_fillSoftwareSlot_8002378 for the two slots at FADE_SLOT + 0x12 and + 0x13.
 * Returns saved_r4 unchanged, since the calls overwrite r4 and the original restores it. */
u32 step_gray_fade(Rec_step_gray_fade_fade *fade, u32 saved_r4) {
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

    call_sub_8002378(fade->unk_08, gray, fade->unk_18, fade->unk_0C + 0x12, fade->unk_10);
    call_sub_8002378(fade->unk_08, gray, fade->unk_1C, fade->unk_0C + 0x13, fade->unk_14);

    return saved_r4;
}

/* screenFade_stepGrayTwoSlots_800647C(r5 = fade state); r0-r3 and the flags are left as the last call leaves them */
Next screenFade_stepGrayTwoSlots_800647C(void) {
    R4 = step_gray_fade(G(Rec_step_gray_fade_fade, R5), R4);
    RETURN_TO_CALLER();
}

/* ── fade_tick_80064BE ── */
#define KEEP_ALL_BITS 0xFFFFFFFF

/*
 * Color-fade stepper (fade_tick_80064BE).
 *
 * The fade state block describes a fade that repaints two palette slots a
 * little further every tick:
 *   +0x03 u8   running flag, cleared once the fade has finished
 *   +0x04 u16  step added to the position every tick
 *   +0x06 u16  current fade position
 *   +0x08 u16  first argument for the palette update call
 *   +0x0A u16  end position; reaching it ends the fade
 *   +0x0C u8   base palette slot number
 *   +0x10 u32 / +0x18 u16  description of the first palette slot to repaint
 *   +0x14 u32 / +0x1C u16  description of the second palette slot to repaint
 *
 * After the position is updated and the two palette slots are repainted, the
 * color cycle is stepped while the fade is still running, or the transform
 * effect is torn down once it has finished.
 */

u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);
u32 step_color_cycle(Rec_step_color_cycle_object *object);
u32 teardown_transform_effect(Rec_teardown_transform_effect_effect *effect);

enum {
    /* byte offsets of the handlers in the original's jump table */
    FADE_HANDLER_STEP = 0,
    FADE_HANDLER_END = 4,

    /* palette slots repainted by the fade, counted from the base slot */
    FIRST_FADE_SLOT_fade_tick_80064BE = 0x12,
    SECOND_FADE_SLOT = 0x13
};

FadeTickResult fade_tick(Rec_fade_tick_state *state) {
    FadeTickResult result = {0, 0, 0};
    u32 end = state->unk_0A;
    u32 pos = state->unk_06 + (u32)state->unk_04;
    u32 handler = FADE_HANDLER_STEP;

    if ((s32)pos >= (s32)end) {
        state->unk_03 = 0; /* fade finished: clear the running flag ... */
        pos = end;         /* ... and clamp the position at the end value */
        handler = FADE_HANDLER_END;
    }
    state->unk_06 = pos;

    /* Broadcast the position's top bits as one gray level to the R, G and B
     * parts of an RGB555 color. */
    u32 level = pos >> 4;
    u32 color = level | (level << 5) | (level << 10);

    set_palette_slot((Palette20097a0 *)ePalette20097a0 + state->unk_0C + FIRST_FADE_SLOT_fade_tick_80064BE,
                     state->unk_08, color, state->unk_18, state->unk_10);
    u32 second_fill = set_palette_slot((Palette20097a0 *)ePalette20097a0 + state->unk_0C + SECOND_FADE_SLOT,
                                       state->unk_08, color, state->unk_1C, state->unk_14);

    switch (handler) {
    case FADE_HANDLER_STEP:
        result.handler_value = step_color_cycle((Rec_step_color_cycle_object *)state);
        result.slot_kept_mask = KEEP_ALL_BITS; /* the step repaints its own slots */
        break;
    case FADE_HANDLER_END:
        result.handler_value = teardown_transform_effect((Rec_teardown_transform_effect_effect *)state);
        result.slot_value = second_fill; /* the teardown fills no slot */
        break;
    default: /* no other table entry is selected */
        break;
    }
    return result;
}

/* fade_tick_80064BE(r5 = fade state block) */
Next fade_tick_80064BE(void) {
    /* The original body runs between push {r4-r7,lr} / pop {r4-r7,pc}, so the
     * caller's r4, r6 and r7 must survive the calls inside. */
    u32 r4 = R4, r6 = R6, r7 = R7;
    FadeTickResult result = fade_tick(G(Rec_fade_tick_state, R5));
    R3 = (R3 & result.slot_kept_mask) | result.slot_value;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── e_stepColorCycle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r5, r6, r7;
} call_sub_8002378_result_e_stepColorCycle;
/* register form: generated wrapper: palette_fillSoftwareSlot_8002378 has no typed C interface yet */
static inline call_sub_8002378_result_e_stepColorCycle call_sub_8002378_e_stepColorCycle(u32 r0, u32 r1, u32 r2, u32 r3,
                                                                                         u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(palette_fillSoftwareSlot_8002378);
    return (call_sub_8002378_result_e_stepColorCycle){R3, R5, R6, R7};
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
u32 step_color_cycle(Rec_step_color_cycle_object *object) {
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
    if (next_step < COLOR_CYCLE_STEPS) {
        object->unk_0D = next_step;
    }

    /* Flag the three render layer controls */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    ST16((uintptr_t)render_info + 6, LD16((uintptr_t)render_info + 6) | RENDER_LAYER_FLAG);
    ST16((uintptr_t)render_info + 8, LD16((uintptr_t)render_info + 8) | RENDER_LAYER_FLAG);
    render_info->BG3Control = render_info->BG3Control | RENDER_LAYER_FLAG;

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
    R2 = step_color_cycle(G(Rec_step_color_cycle_object, R5));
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

enum {
    TRANSFORM_PALETTE_SLOT_FIRST = 0x14,
    TRANSFORM_PALETTE_SLOT_SECOND = 0x15,
    TRANSFORM_BG_COUNT = 3,
    BG_CONTROL_MOSAIC_ENABLE = 0x40
};

/* RenderInfo's background control settings, layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u16 BGControl[TRANSFORM_BG_COUNT];
} TransformRenderSettings;

/* Stop both palette transforms and clear the effect's render settings. */
u32 teardown_transform_effect(Rec_teardown_transform_effect_effect *effect) {
    call_Terminate_ePalette20097a0_Transform_effectTransformTeardown_8006580(TRANSFORM_PALETTE_SLOT_FIRST);
    call_Terminate_ePalette20097a0_Transform_effectTransformTeardown_8006580(TRANSFORM_PALETTE_SLOT_SECOND);

    eRenderDirtyFlags = 0;
    effect->unk_0D = 0;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    TransformRenderSettings *settings = (TransformRenderSettings *)render_info;
    for (u32 bg = 0; bg < TRANSFORM_BG_COUNT; bg++) {
        settings->BGControl[bg] &= ~BG_CONTROL_MOSAIC_ENABLE;
    }
    render_info->MosaicSize = 0;

    return BG_CONTROL_MOSAIC_ENABLE;
}

Next effectTransformTeardown_8006580(void) {
    teardown_transform_effect(G(Rec_teardown_transform_effect_effect, R5));
    RETURN_TO_CALLER();
}

/* ── copyWordsWrapper ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

static CopyWordsFlags copy_words_keeping_flags(u32 src, u32 dest, u32 size) {
    return copy_words_CopyWords(src, dest, size);
}

/* Forwarding wrapper around CopyWords. */
void copy_words_wrapper(u32 src, u32 dest, u32 size) {
    copy_words_keeping_flags(src, dest, size);
}

Next copyWordsWrapper(void) {
    u32 src = R0, dest = R1, size = R2, saved_r3 = R3;
    CopyWordsFlags flags = copy_words_keeping_flags(src, dest, size);
    R0 = src, R1 = dest, R2 = size, R3 = saved_r3;
    cpu.c = flags.carry;
    RETURN_TO_CALLER();
}

/* ── sys_pushRegsBranchToLoc80068F2_80068E8 ── */
/*
 * sys_pushRegsBranchToLoc80068F2_80068E8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080068E8-080068EC
 * THUMB, bn6f asm00_1.s:7583). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80068E8_typed) */
static Next L_sys_pushRegsBranchToLoc80068F2_80068E8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 080068E8: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
    run(L_sys_pushRegsBranchToLoc80068F2_80068E8);
    LR = return_address;
}

/*
 * sys_pushRegsBranchToLoc80068F2_80068E8(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next sys_pushRegsBranchToLoc80068F2_80068E8(void) {
    sub_80068E8_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── req_enqueueTask ── */
/* Defaults that req_enqueueTask supplies for the request's work buffer. */
#define TASK_BUFFER      A_unk_2008E80
#define TASK_BUFFER_SIZE 0x500

/* Fill in the single task request slot, then mark it pending. */
static EnqueuedTask write_task_request(u32 arg0, u32 arg1, u32 type, u32 packedParam, u32 buffer, u32 bufferSize) {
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
    byte_20081B0 = task.pending; /* set last, once the request is complete */

    return task;
}

/* Queue a task that uses the default work buffer. */
EnqueuedTask enqueue_task_req_enqueueTask(u32 arg0, u32 arg1, u32 type, u32 packedParam) {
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

/* ── sys_setByte20081B0To80_8006910 ── */
/* Value written to the flag byte to mark the subsystem as busy. */
enum { BUSY_FLAG_SET = 0x80 };

/* Mark the subsystem as busy by setting the flag byte, and return the flag value.
 * Also reports the flag's address through *flag_address so the adapter can pass it on. */
u32 set_busy_flag_byte(u32 *flag_address) {
    *flag_address = A_byte_20081B0;
    byte_20081B0 = BUSY_FLAG_SET; /* Busy flag byte */
    return BUSY_FLAG_SET;
}

Next sys_setByte20081B0To80_8006910(void) {
    u32 address = 0;
    set_busy_flag_byte(&address);
    RETURN_TO_CALLER();
}

/* ── chatbox_initWindowReqAndEnqueue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
s32 build_diagonal_edge_table(u32 *table, u32 size, u32 edge);
/* generated wrapper: win_buildDiagonalEdgeTable calls its typed function build_diagonal_edge_table directly (C values, no guest registers) */
static inline void call_win_buildDiagonalEdgeTable(u32 table, u32 size, u32 edge) {
    build_diagonal_edge_table(G(u32, table), size, edge);
}

enum {
    CHATBOX_WINDOW_STATE_SIZE = 0x30,
    WINDOW_STATE_WORD_C_INIT = 2 << 16,
    WINDOW_PARAM_WORDS = 8, /* request words 1..8 */
    REQUEST_FLAG_WORD = 9,
    EDGE_TABLE_SIZE_chatbox_initWindowReqAndEnqueue = 0xA0 << 3,
    EDGE_TABLE_EDGE = 0xA0,
    WINDOW_TRANSFER_COUNT = 4
};

#define WINDOW_TRANSFER_CONTROL 0xA2600000

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_words(u32 dest, u32 num_bytes) {
    zero_fill_by_word(dest, num_bytes);
}

EnqueuedTask enqueue_task_req_enqueueTask(u32 arg0, u32 arg1, u32 type, u32 packedParam);
/* generated wrapper: req_enqueueTask calls its typed function enqueue_task_req_enqueueTask directly (C values, no guest registers) */
static inline void call_enqueue_task(u32 src, u32 dest, u32 count, u32 control) {
    enqueue_task_req_enqueueTask(src, dest, count, control);
}

/* Set up the chatbox window from a 10-word request, build its diagonal edge
 * table and queue the transfer of that table to the Window 0 horizontal bounds. */
static void init_chatbox_window(const u32 *request) {
    u32 *window_params = &dword_20096B0; /* consecutive words of the window state */

    call_zero_fill_words(A_unk_20096A0, CHATBOX_WINDOW_STATE_SIZE);
    dword_20096A4.unk_00 = 0;
    dword_20096AC = WINDOW_STATE_WORD_C_INIT;

    dword_20096A8 = *request;
    for (u32 i = 0; i < WINDOW_PARAM_WORDS; i++) {
        window_params[i] = request[i + 1];
    }
    /* only the low byte of the flag word is kept */
    byte_20096A3 = request[REQUEST_FLAG_WORD];

    call_win_buildDiagonalEdgeTable(A_chatboxDiagonalEdgeTable, EDGE_TABLE_SIZE_chatbox_initWindowReqAndEnqueue,
                                    EDGE_TABLE_EDGE);
    /* the queued task takes the address of WIN0H as its destination */
    call_enqueue_task(A_chatboxDiagonalEdgeTable, (uintptr_t)&REG_WIN0H, WINDOW_TRANSFER_COUNT,
                      WINDOW_TRANSFER_CONTROL);
}

/* chatbox_initWindowReqAndEnqueue(r0 = window request) */
Next chatbox_initWindowReqAndEnqueue(void) {
    u32 saved_r5 = R5; /* the edge table builder changes r5 */
    init_chatbox_window(G(u32, R0));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_updateMarkerProj ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_circle_edge_table(u32 centerX, u32 centerY, u32 radius);
/* generated wrapper: win_buildCircleEdgeTable_8006A6C calls its typed function build_circle_edge_table directly (C values, no guest registers) */
static inline void call_sub_8006A6C(u32 centerX, u32 centerY, u32 radius) {
    build_circle_edge_table(centerX, centerY, radius);
}

u32 circle_window_span(u32 centerX, u32 rowOffset, u32 radius);
/* generated wrapper: ow_computeCircleWindowSpan_8006B3A calls its typed function circle_window_span directly (C values, no guest registers) */
static inline u32 call_sub_8006B3A(u32 centerX, u32 rowOffset, u32 radius) {
    return circle_window_span(centerX, rowOffset, radius);
}

/* State of the overworld marker projectile (unk_20096A0) */
#define MARKER_LIMIT        byte_20096A3 /* upper bound for travel and size */
#define MARKER_TRAVEL       dword_20096A4
#define MARKER_TRAVEL_VEL   dword_20096A8 /* 16.16 */
#define MARKER_SIZE         dword_20096AC /* 16.16 */
#define MARKER_SIZE_VEL     dword_20096B0 /* 16.16 */
#define MARKER_TRAVEL_ACCEL dword_20096B4
#define MARKER_SIZE_ACCEL   dword_20096B8
#define MARKER_TRAVEL_VMAX  dword_20096BC
#define MARKER_SIZE_VMAX    dword_20096C0
#define MARKER_POSITION     (A_unk_20096A0 + 0x24) /* world position */

#define MARKER_TRAVEL_END 0xFF
#define MARKER_MAX_SIZE   0x10

enum {
    MARKER_WINDOW_INSIDE_LAYERS = 0x3F,  /* effect setting: everything shows inside the window */
    MARKER_WINDOW_OUTSIDE_LAYERS = 0x17, /* effect setting: layers that show outside the window */
    MARKER_SHAPE_X = 0x48,               /* first fixed byte of the shape buffer */
    MARKER_SHAPE_Y = 0x37                /* second fixed byte of the shape buffer */
};

typedef struct {
    u32 finished;   /* 1 once the travel counter reaches the end */
    u32 travel;     /* travel counter that was compared against the end */
    u32 size_vel;   /* size velocity after acceleration (16.16) */
    u32 size_accel; /* size acceleration */
    u32 size_limit; /* upper bound of the size (16.16) */
} MarkerProjResult;

/* The registers the original saves on the stack around its calls */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r12;
} SavedRegs_ow_updateMarkerProj;

ProjectionResult project_object_to_screen_sub_8003694(Rec_project_object_to_screen_sub_8003694_obj_ptr *obj_ptr);
/* generated wrapper: cameraProjectObject_8003694 calls its typed function project_object_to_screen_sub_8003694 directly (C values, no guest registers) */
static inline u32 call_project_marker(Rec_project_object_to_screen_sub_8003694_obj_ptr *position, u32 *screen_y,
                                      u32 *on_screen) {
    ProjectionResult result = project_object_to_screen_sub_8003694(position);
    *screen_y = result.screen_y;
    *on_screen = result.visible;
    return result.screen_x;
}

/* Advance the overworld marker projectile by one frame and set up its effect. */
static MarkerProjResult update_marker_proj(Rec_project_object_to_screen_sub_8003694_obj_ptr *position) {
    MarkerProjResult result;

    S200F3A0 *effect = eToolkit.Unk200f3a0_Ptr;
    effect->Window0InsideLayers = MARKER_WINDOW_INSIDE_LAYERS;
    effect->OutsideWindowLayers = MARKER_WINDOW_OUTSIDE_LAYERS;

    /* while still travelling and on screen, update the effect from the projected position */
    u32 screen_y, on_screen;
    u32 screen_x = call_project_marker(position, &screen_y, &on_screen);
    if (on_screen != 0) {
        u32 travel_now = MARKER_TRAVEL.unk_00_u16;
        if (travel_now < MARKER_TRAVEL_END) {
            call_sub_8006A6C(screen_x, screen_y, travel_now);
            u32 value = call_sub_8006B3A(screen_x, screen_y, travel_now);
            effect = eToolkit.Unk200f3a0_Ptr;
            effect->Unk_00 = value;
            effect->Unk_04 = 1;
        }
    }

    S2009740 *shape = eToolkit.Unk2009740_Ptr;
    shape->BlendControlLow = MARKER_SHAPE_X;
    shape->BlendSecondTargets = MARKER_SHAPE_Y;
    shape->BlendAlphaSecond = MARKER_MAX_SIZE;
    shape->BlendAlphaFirst = MARKER_SIZE >> 16;

    /* accelerate the travel; the velocity stops being saved once it passes its maximum */
    u32 travel = MARKER_TRAVEL.unk_00;
    u32 travel_vel = MARKER_TRAVEL_VEL + MARKER_TRAVEL_ACCEL;
    if ((s32)travel_vel <= (s32)MARKER_TRAVEL_VMAX) {
        MARKER_TRAVEL_VEL = travel_vel;
    }

    travel += travel_vel >> 16;
    u32 travel_limit = MARKER_LIMIT;
    if ((s32)travel > (s32)travel_limit) {
        travel = travel_limit;
    }
    MARKER_TRAVEL.unk_00 = travel;

    /* grow the size the same way */
    u32 size = MARKER_SIZE;
    u32 size_vel = MARKER_SIZE_VEL;
    u32 size_accel = MARKER_SIZE_ACCEL;
    size_vel += size_accel;
    if ((s32)size_vel <= (s32)MARKER_SIZE_VMAX) {
        MARKER_SIZE_VEL = size_vel;
    }

    size += size_vel;
    u32 size_limit = MARKER_LIMIT << 16;
    if ((s32)size > (s32)size_limit) {
        size = size_limit;
    }
    MARKER_SIZE = size;

    if ((MARKER_SIZE >> 16) >= MARKER_MAX_SIZE) {
        MARKER_SIZE = MARKER_MAX_SIZE << 16;
    }

    result.travel = MARKER_TRAVEL.unk_00;
    result.finished = (s32)result.travel >= MARKER_TRAVEL_END;
    result.size_vel = size_vel;
    result.size_accel = size_accel;
    result.size_limit = size_limit;
    return result;
}

/* ow_updateMarkerProj(r10 = toolkit) -> r0 = finished, flags */
Next ow_updateMarkerProj(void) {
    SavedRegs_ow_updateMarkerProj saved = {R4, R5, R6, R7, R8, R9, R12};
    MarkerProjResult result = update_marker_proj(G(Rec_project_object_to_screen_sub_8003694_obj_ptr, MARKER_POSITION));
    R4 = saved.r4, R5 = saved.r5, R6 = saved.r6, R7 = saved.r7, R8 = saved.r8, R9 = saved.r9, R12 = saved.r12;
    R0 = result.finished, R1 = result.size_vel, R2 = result.size_accel, R3 = result.size_limit;
    SET_FLAGS_CMP(result.travel, MARKER_TRAVEL_END); /* C and V come from the compare */
    SET_FLAGS_NZ(result.finished);                   /* N and Z from the final mov */
    RETURN_TO_CALLER();
}

/* ── sys_setByte20081B0To80SavingRegs_8006A5C ── */
u32 set_busy_flag_byte(u32 *flag_address);
/* generated wrapper: sys_setByte20081B0To80_8006910 calls its typed function set_busy_flag_byte directly (C values, no guest registers) */
static inline void call_8006910_preserving_r4_r7(void) {
    u32 address = 0;
    set_busy_flag_byte(&address);
}

/* Run sys_setByte20081B0To80_8006910 on behalf of callers that need r4-r7 to survive it. */
static void run_8006910_saving_registers(void) {
    call_8006910_preserving_r4_r7();
}

/* sys_setByte20081B0To80SavingRegs_8006A5C() -> r0, r1, nz as left by sys_setByte20081B0To80_8006910 */
Next sys_setByte20081B0To80SavingRegs_8006A5C(void) {
    run_8006910_saving_registers();
    RETURN_TO_CALLER();
}

/* ── win_buildCircleEdgeTable_8006A6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r5;
} call_win_buildDiagonalEdgeTable_result_sub_8006A6C;
/* register form: generated wrapper: win_buildDiagonalEdgeTable has no typed C interface yet */
static inline call_win_buildDiagonalEdgeTable_result_sub_8006A6C call_win_buildDiagonalEdgeTable_sub_8006A6C(u32 r0,
                                                                                                             u32 r1,
                                                                                                             u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(win_buildDiagonalEdgeTable);
    return (call_win_buildDiagonalEdgeTable_result_sub_8006A6C){R5};
}

#define SCREEN_WIDTH    0xF0
#define SCREEN_HEIGHT   0xA0
#define EDGE_ENTRY_SIZE 8 /* bytes of the edge table per scanline */
#define EDGE_TABLE_SIZE (SCREEN_HEIGHT * EDGE_ENTRY_SIZE)
#define EMPTY_LINE_LEFT 0xFF
#define SWI_SQRT        8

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
        if (right > SCREEN_WIDTH) {
            right = SCREEN_WIDTH;
        }
        if (left < 0) {
            left = 0;
        }
        if (left < SCREEN_WIDTH) {
            return (left << 8) | (u32)right;
        }
    }
    return EMPTY_LINE_LEFT << 8;
}

/* Store a line's edges if its table offset is on screen. */
static void put_line_edges(u32 offset, u32 edges) {
    if ((u16)offset < EDGE_TABLE_SIZE) {
        chatboxDiagonalEdgeTable[((u16)offset) / sizeof(*chatboxDiagonalEdgeTable)] = edges;
    }
}

/* Build the chatbox window edge table for a circle: the circle's scanlines are written
 * in mirrored pairs, and the lines above and below it get the diagonal edge pattern. */
void build_circle_edge_table(u32 centerX, u32 centerY, u32 radius) {
    u32 line = centerY - radius; /* current line of the upper half */
    u32 upperOffset;
    u32 lowerOffset = (centerY + radius) * EDGE_ENTRY_SIZE - EDGE_ENTRY_SIZE;
    u32 dy = radius; /* distance from the center line */

    /* lines above the circle */
    if ((s16)line > 0) {
        if ((s32)(line - SCREEN_HEIGHT) >= 0) {
            /* circle starts below the screen: the whole table is outside it */
            call_win_buildDiagonalEdgeTable_sub_8006A6C(A_chatboxDiagonalEdgeTable, EDGE_TABLE_SIZE, SCREEN_HEIGHT);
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
                                                    (SCREEN_HEIGHT - line) * EDGE_ENTRY_SIZE, SCREEN_HEIGHT);
    }
}

/* win_buildCircleEdgeTable_8006A6C(r0 = center x, r1 = center y, r2 = radius); r5 and r7 are preserved */
Next win_buildCircleEdgeTable_8006A6C(void) {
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

    if ((s32)(rowOffset - radius) >= 0) {
        return 0;
    }

    /* Half chord length, measured at the far side of this line */
    edgeY = rowOffset + 1;
    halfWidth = bios_sqrt_sub_8006B3A(radius * radius - edgeY * edgeY);

    /* Right edge: only the low 17 bits matter; negative or overflowed hides the line */
    rightSum = halfWidth + centerX;
    if (rightSum & SPAN_RIGHT_EDGE_HIDDEN_MASK) {
        return CIRCLE_SPAN_OFFSCREEN;
    }
    right = (u16)rightSum;
    if (right >= SCREEN_WIDTH_sub_8006B3A) {
        right = SCREEN_WIDTH_sub_8006B3A;
    }

    /* Left edge: clamp to the screen's left side, hide the line if it starts past the right side */
    leftDiff = centerX - halfWidth;
    if (leftDiff & SPAN_LEFT_EDGE_NEGATIVE_BIT) {
        left = 0;
    } else {
        left = (u16)leftDiff;
        if (left >= SCREEN_WIDTH_sub_8006B3A) {
            return CIRCLE_SPAN_OFFSCREEN;
        }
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
s32 build_diagonal_edge_table(u32 *table, u32 size, u32 edge) {
    u32 bounds = (edge << 8) | (edge + 1) | EDGE_VERTICAL_BOUNDS; /* left << 8 | right */
    u32 offset = size - sizeof(u32);                              /* in bytes; the sign ends the loop */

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
u32 set_primary_toolkit_pointers(u32 saved_return_address) {
    copy_words_SetPrimaryToolkitPointers(A_ToolkitPointers, A_eToolkit,
                                         TOOLKIT_POINTERS_SIZE_SetPrimaryToolkitPointers);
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
    u32 unused_result_a; /* second word the callee leaves in the result registers */
    u32 unused_result_b; /* third word the callee leaves in the result registers */
    u32 toolkit_base;    /* eToolkit base the callee sets for the toolkit code */
} call_SetPrimaryToolkitPointers_result;
/* register form: generated wrapper: SetPrimaryToolkitPointers has no typed C interface yet */
static inline call_SetPrimaryToolkitPointers_result call_SetPrimaryToolkitPointers(void) {
    GUEST_CALL(SetPrimaryToolkitPointers);
    return (call_SetPrimaryToolkitPointers_result){R2, R3, R10};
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
#define TOOLKIT_POINTERS_SIZE_RandomizeExtraToolkitPointers 0x3C   /* ToolkitPointersEnd - ToolkitPointers */
#define TOOLKIT_EXTRA_MEM_SIZE                              0x35BC /* ToolkitExtraPtrsMemorySize */

/* The original compares the byte counter after adding one word, so the last pass
 * runs at byte 0x54 and the counter is left at 0x58 when the loop exits. */
#define EXTRA_PTR_LOOP_BOUND 0x58 /* ToolkitExtraPtrsOffsetsEnd - ToolkitExtraPtrsOffsets + 4 */

enum {
    /* One more slot than the offsets table has entries: the last offset is the
     * ROM word that follows the table. */
    EXTRA_PTR_SLOTS = EXTRA_PTR_LOOP_BOUND / sizeof(u32)
};

/* The toolkit's pointer table, layout as this function uses it: the extra
 * pointer slots follow the main toolkit pointers. */
typedef struct {
    u8 pad_00[TOOLKIT_POINTERS_SIZE_RandomizeExtraToolkitPointers];
    u32 ExtraPtrs[EXTRA_PTR_SLOTS];
} ToolkitExtraPtrSlots;

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_get_rng_RandomizeExtraToolkitPointers(void) {
    return advance_rng_GetRNG().result;
}

u32 copy_words_copyWords_80014EC(const u32 *src, u32 *dst, u32 size, bool dst_above_src);
/* generated wrapper: copyWords_80014EC calls its typed function copy_words_copyWords_80014EC directly (C values, no guest registers) */
static inline void call_copy_words_RandomizeExtraToolkitPointers(u32 *src, u32 *dest, u32 size) {
    copy_words_copyWords_80014EC(src, dest, size, src < dest);
}

/* Refill the extra toolkit pointer slots at the end of the ToolkitPointers
 * table and return the address of the memory block they point into.
 * The "randomization" is disabled: both the old stored offset and the freshly
 * drawn RNG offset are ANDed with 0, so the offset saved to
 * eUnusedExtraToolkitPtrsOffset is always 0 and the block copy is a self-copy
 * of eGameState. GetRNG still runs, so the RNG state advances exactly as in
 * the original. */
u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void) {
    u32 new_offset = call_get_rng_RandomizeExtraToolkitPointers() & 0u; /* drawn offset, masked to zero */
    u32 old_offset = eUnusedExtraToolkitPtrsOffset.unk_00 & 0u;         /* read, then masked to zero */

    eUnusedExtraToolkitPtrsOffset.unk_00 = new_offset;

    call_copy_words_RandomizeExtraToolkitPointers(
        &eToolkitExtraPtrsMemory[old_offset / sizeof(*eToolkitExtraPtrsMemory)],
        &eToolkitExtraPtrsMemory[new_offset / sizeof(*eToolkitExtraPtrsMemory)], TOOLKIT_EXTRA_MEM_SIZE);

    ToolkitExtraPtrSlots *toolkit_slots = (ToolkitExtraPtrSlots *)&eToolkit;
    u32 block_base = A_eToolkitExtraPtrsMemory + eUnusedExtraToolkitPtrsOffset.unk_00;

    for (u32 slot = 0; slot < EXTRA_PTR_SLOTS; slot++) {
        toolkit_slots->ExtraPtrs[slot] = block_base + ToolkitExtraPtrsOffsets[slot];
    }

    return block_base;
}

/* RandomizeExtraToolkitPointers: rewrites the extra toolkit pointers after a game-state reload. The
 * loop counter and the offsets table address are also left behind. */
Next RandomizeExtraToolkitPointers(void) {
    R2 = randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
    RETURN_TO_CALLER();
}

/* ── SetExtraToolkitPointers ── */
enum {
    /* Toolkit words filled, from GameStatePtr through UnusedGarbage. This is one more
     * than the offset table holds: the game also reads the word that follows it. */
    TOOLKIT_EXTRA_PTR_COUNT = 22
};

/* Start of the extra toolkit memory. The game reads the stored extra offset and then
 * masks it to nothing, so the base is always the start of the memory block. */
static u32 extra_toolkit_memory_base(void) {
    u32 unused_offset = eUnusedExtraToolkitPtrsOffset.unk_00;
    return A_eToolkitExtraPtrsMemory + (unused_offset & 0);
}

/* Point each of the toolkit's extra pointers, starting at GameStatePtr, at its own
 * place in the extra toolkit memory. */
void set_extra_toolkit_pointers(void) {
    u32 base = extra_toolkit_memory_base();
    u32 *pointer_slots = (u32 *)&eToolkit.GameStatePtr;
    s32 i;

    for (i = 0; i < TOOLKIT_EXTRA_PTR_COUNT; i++) {
        pointer_slots[i] = ToolkitExtraPtrsOffsets[i] + base;
    }
}

Next SetExtraToolkitPointers(void) {
    set_extra_toolkit_pointers();
    RETURN_TO_CALLER();
}

/* ── encryption_initAll_8006d00 ── */
/* ── helpers for external game functions ── */

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_get_rng(void) {
    return advance_rng_GetRNG().result;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_encryption_initAll_8006d00(u32 addr, u32 num_bytes) {
    zero_fill_by_word(addr, num_bytes);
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

void init_mod_cards_anticheat(void);
/* generated wrapper: anticheat_modCardsInit_8007036 calls its typed function init_mod_cards_anticheat directly (C values, no guest registers) */
static inline void call_init_modcards_anticheat(void) {
    init_mod_cards_anticheat();
}

/* ── internal helpers ── */

/* Fill a byte array with random XOR-keyed values, storing the bitwise complement
 * in the corresponding toolkit buffer.  Retries each byte until the masked/XORed
 * result is non-zero.  Iterates from count-1 down to 0 to match RNG call order. */
static void fill_encryption_bytes(u32 field_off, u8 *target, u32 count, u32 xor_key) {
    u8 *buffer = G(u8, LD32((u32)(uintptr_t)&eToolkit + field_off));
    for (u32 i = count; i-- > 0;) {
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
void encryption_init_all(void) {
    Rec_eUnusedExtraToolkitPtrsOffset *ptrs_addr = &eUnusedExtraToolkitPtrsOffset;

    /* Clear the extra-block pointer table and seed the RNG slot. */
    call_zero_fill_by_word_encryption_initAll_8006d00((uintptr_t)ptrs_addr, 0x80);
    ptrs_addr->unk_00 = 0;
    ptrs_addr->unk_04 = call_get_rng();

    /* Fill 0x200-byte item-name table (XOR 0x6F) and 0x200-byte pet table (XOR 0x81). */
    fill_encryption_bytes(oToolkit_Unk2004a8c_Ptr, byte_20004E0, 0x200, 0x6F);
    fill_encryption_bytes(oToolkit_Unk2004c20_Ptr, byte_20008A0, 0x200, 0x81);

    /* Fill 4-byte short-string table (XOR 0xFE). */
    fill_encryption_bytes(oToolkit_Unk2004e24_Ptr, byte_2001600, 4, 0xFE);

    /* Zenny obfuscation key → initialize Zenny encryption state. */
    dword_2000060 = make_encryption_key(0x802412C);
    call_init_zenny_encryption();

    /* BugFrag obfuscation key → initialize BugFrag encryption state. */
    dword_20018B8 = make_encryption_key(0x803ED90);
    call_init_bugfrags_encryption();

    /* Mod-card anti-cheat tables. */
    call_init_modcards_anticheat();
}

/* ── thin adapter ── */

/* encryption_initAll_8006d00(r10 = toolkit ptr)
 * Outputs r2-r7 are pass-through (r4-r7 restored via callee-saved convention,
 * r2-r3 never written).  No flag outputs. */
Next encryption_initAll_8006d00(void) {
    encryption_init_all();
    RETURN_TO_CALLER();
}

/* ── gameState_GetUnk74_8006DEC ── */
/* gameState_GetUnk74_8006DEC: 08006DEC-08006DF6 THUMB, bn6f asm00_1.s:8268
 *
 * Returns the anti-tamper flags of the current game state.
 * The original saves and restores the callee-saved registers with push/pop,
 * so the adapter leaves them alone. */

/* Follows the toolkit's game state pointer and reads its anti-tamper flags. */
u32 read_anti_tamper_flags(void) {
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
        if (index < 1) {
            break;
        }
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
        if ((s32)index < 1) {
            break;
        }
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
typedef struct {
    u32 r0;
    Rec_GetRNG_result_r7 *r7;
} call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){R0, G(Rec_GetRNG_result_r7, R7)};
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
    u32 saved_r7 = R7;                    /* r7 is callee-saved: restore it on exit */
    R7 = A_eUnusedExtraToolkitPtrsOffset; /* the first GetRNG call sees r7 = slot base */
    roll_rng_into_extra_toolkit_ptrs();
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── encryption_copyByteXor6fToToolkitBuffer_8006e3c ── */
/* XOR key applied to each table byte before it is stored in the toolkit buffer. */
enum { TABLE_XOR_KEY = 0x6F };

/* Copy one byte of the table byte_20004E0 into the toolkit's scratch buffer at
 * offset `index`, XORed with TABLE_XOR_KEY. */
static void copy_byte_xor6f_to_toolkit_buffer(u32 index) {
    u8 *toolkit_buffer = eToolkit.Unk2004a8c_Ptr;
    u8 table_byte = byte_20004E0[index];
    toolkit_buffer[index] = table_byte ^ TABLE_XOR_KEY;
}

/* Entry point: the byte index arrives in the first argument register. The toolkit
 * is fixed at A_eToolkit, so only the index is passed on. The other registers the
 * original preserves are left alone. */
Next encryption_copyByteXor6fToToolkitBuffer_8006e3c(void) {
    copy_byte_xor6f_to_toolkit_buffer(R0);
    RETURN_TO_CALLER();
}

/* ── encryption_navicustMaybe_8006e50 ── */
/* encryption_navicustMaybe_8006e50: compares a navicust table byte, decoded with
 * an XOR key, with the byte at the same index of a second table found through the
 * toolkit. The result is 0 for a match and 1 for a mismatch; callers only branch
 * on its N/Z flags (Z set on a match). */

enum { NAVICUST_BYTE_XOR_KEY = 0x6F };

u32 navicust_check_byte(u32 index) {
    u32 navicust_byte = byte_20004E0[index] ^ NAVICUST_BYTE_XOR_KEY;
    u8 *toolkit_table = eToolkit.Unk2004a8c_Ptr;
    u32 toolkit_byte = toolkit_table[index];

    return navicust_byte != toolkit_byte;
}

/* encryption_navicustMaybe_8006e50(index) -> N/Z from the comparison result */
Next encryption_navicustMaybe_8006e50(void) {
    u32 mismatch = navicust_check_byte(R0);
    SET_FLAGS_NZ(mismatch);
    RETURN_TO_CALLER();
}

/* ── encryption_applyPack_8006e70 ── */
/* Key byte XORed into each pack byte before it is written to the toolkit buffer. */
#define PACK_XOR_KEY 0x81

/* Re-encrypt one byte of the pack data: take the byte at the given index of the
 * table byte_20008A0, XOR it with PACK_XOR_KEY, and store it at the same index
 * of the pack buffer that the toolkit points to. */
void encryption_apply_pack_byte(u32 index) {

    u8 *buffer = eToolkit.Unk2004c20_Ptr;
    u8 table_byte = byte_20008A0[index];
    buffer[index] = table_byte ^ PACK_XOR_KEY;
}

/* encryption_applyPack_8006e70: takes the pack byte index; the adapter writes no outputs. */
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

enum {
    PACK_BYTE_XOR_KEY = 0x81 /* obfuscation key of the checked copy of the pack bytes */
};

PackByteCheck check_pack_byte(u32 index) {
    PackByteCheck result;
    u8 *pack_ptr = eToolkit.Unk2004c20_Ptr;
    u32 expected = byte_20008A0[index] ^ PACK_BYTE_XOR_KEY;
    u32 stored = pack_ptr[index];

    if (expected == stored) {
        result.return_value = index; /* match: the index comes back unchanged */
        result.flag_result = 0;      /* CMP of equal values: Z set, N clear */
    } else {
        result.return_value = 1; /* mismatch: return 1 */
        result.flag_result = 1;  /* MOVS of 1: Z clear, N clear */
    }
    return result;
}

/* encryption_testPack_8006e84(index) -> flags NZ.
 * The other saved registers are restored by the original, so the adapter leaves them alone. */
Next encryption_testPack_8006e84(void) {
    PackByteCheck check = check_pack_byte(R0);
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

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
ChipCodeLookup lookup_chip_code_entry(u32 chip_id, u32 search_code);

/* The game code a chip may carry: 0xFF stands for "any code". */
#define CHIP_CODE_ANY   0xFF
#define CHIP_CODE_SLOTS 4 /* ChipData starts with the chip's 4 possible codes */

/* Is the chip in the player's pack with the given code (or any code when
 * code == CHIP_CODE_ANY)? Returns 0 if it is, 1 if not, as the original does. */
u32 pack_has_chip_of_code(u32 chip, u32 code) {
    /* The pack failed its integrity check: treat the chip as missing. */
    if (!call_encryption_testPack_8006e84_pack_hasChipOfCode_8006EA4(chip)) {
        return 1;
    }

    if (code == CHIP_CODE_ANY) {
        return 0;
    }

    /* The chip must be able to come in this code at all. */
    ChipDataPtr chip_data = chip_data_ptr_getChip8021DA8(chip);
    const u8 *possible_codes = (const u8 *)chip_data.addr;
    bool code_valid = false;
    for (u32 slot = 0; slot < CHIP_CODE_SLOTS; slot++) {
        if (possible_codes[slot] == code) {
            code_valid = true;
            break;
        }
    }
    if (!code_valid) {
        return 1;
    }

    /* And the pack must hold at least one copy in that code. */
    ChipCodeLookup stock = lookup_chip_code_entry(chip, code);
    return *stock.entry_address != 0 ? 0 : 1;
}

/* pack_hasChipOfCode_8006EA4(r0 = chip, r1 = code) -> r0 / Z set when the chip is held
 * r1-r7 end as they were on entry. */
Next pack_hasChipOfCode_8006EA4(void) {
    u32 code = R1, held_r2 = R2, held_r3 = R3, held_r4 = R4, held_r5 = R5, held_r6 = R6, held_r7 = R7;
    R0 = pack_has_chip_of_code(R0, code);
    R1 = code, R2 = held_r2, R3 = held_r3;
    R4 = held_r4, R5 = held_r5, R6 = held_r6, R7 = held_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── validateChipCode_8006EE8 ── */
enum {
    CHIP_CODE_NONE = 0xFF, /* empty code marker, accepted for any chip that passes the pack test */
    CHIP_CODE_COUNT_validateChipCode_8006EE8 = 4 /* code bytes at the start of a chip data record */
};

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
 * The chip must pass the pack test; the code is then accepted when it is
 * the empty code marker or one of the chip's code bytes. */
u32 validate_chip_code(u32 chipIndex, u32 code) {
    /* Pack test failed: nothing to check against. */
    if (!call_encryption_testPack_8006e84_validateChipCode_8006EE8(chipIndex)) {
        return 1;
    }

    /* The empty code marker is always valid. */
    if (code == CHIP_CODE_NONE) {
        return 0;
    }

    /* A code matching any of the chip's code bytes is valid. */
    u8 *chipData = call_getChip8021DA8_validateChipCode_8006EE8(chipIndex);
    for (u32 offset = 0; offset < CHIP_CODE_COUNT_validateChipCode_8006EE8; offset++) {
        if (chipData[offset] == code) {
            return 0;
        }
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
Encryption80070eResult encryption_80070e6_compare(u32 index);
/* generated wrapper: encryption_80070e6 calls its typed function encryption_80070e6_compare directly (C values, no guest registers) */
static inline bool call_encryption_80070e6(u32 index) {
    Encryption80070eResult result = encryption_80070e6_compare(index);
    return result.flags == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_sub_8006F1E(u32 which_chip) {
    return G(u8, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

#define CHIP_CODE_COUNT           4    /* codes listed at the start of each ChipData entry */
#define CHIP_CODE_ANY_sub_8006F1E 0xFF /* code that is accepted for every chip */

/* Check a chip/code pair. Returns 0 if it is acceptable, 1 if it is rejected:
 * either encryption_80070e6 reports non-zero for the chip, or the code is not
 * one of the chip's listed codes. */
u32 is_chip_code_invalid(u32 chip_id, u32 code) {
    if (!call_encryption_80070e6(chip_id)) {
        return 1;
    }

    if (code == CHIP_CODE_ANY_sub_8006F1E) {
        return 0;
    }

    u8 *chip_data = call_getChip8021DA8_sub_8006F1E(chip_id);
    for (u32 i = 0; i < CHIP_CODE_COUNT; i++) {
        if (chip_data[i] == code) {
            return 0;
        }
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
 * the result through the toolkit's output pointer. None of the caller's
 * values change here. */
void update_zenny_checksum_encryption_zenny_8006f54(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_zenny = game_state->ProtectedZenny;
    u32 anti_tamper_flags = game_state->AntiTamperFlags;

    /* Store the inverted Zenny as a mirror unless the anti-tamper flag bit is set. */
    if ((anti_tamper_flags & 1) == 0) {
        game_state->ZennyChecksumMirror = ~protected_zenny;
    }

    /* Encrypt the Zenny value with the global key and publish it. */
    u32 key = dword_2000060;
    u32 *encrypted_zenny = eToolkit.Unk2005028_Ptr;
    *encrypted_zenny = protected_zenny ^ key;
}

/* Thin adapter. No outputs are written, so the caller's values and flags are
 * left as they were. */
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
        game_state->AntiTamperFlags |= 1;
    }

    u32 key = dword_2000060;
    u32 decrypted_zenny = protected_zenny ^ key;
    u32 expected_zenny = *eToolkit.Unk2005028_Ptr;

    if (decrypted_zenny == expected_zenny) {
        return 0;
    }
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
enum {
    /* Anti-tamper flag bit that suppresses refreshing the obfuscated bugfrags copy. */
    ANTI_TAMPER_KEEP_BUGFRAGS_COPY = 1 << 1
};

/* Re-encrypt the protected bugfrags counter into the toolkit's output slot.
 * Refreshes the obfuscated copy (~value) unless the anti-tamper flag that keeps it is set.
 * Then writes (protected bugfrags XOR the key at dword_20018B8) to the pointer
 * stored at the toolkit's output pointer field. */
void encryption_bugfrags(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_bugfrags = game_state->ProtectedBugfrags;
    u32 anti_tamper_flags = game_state->AntiTamperFlags;

    if ((anti_tamper_flags & ANTI_TAMPER_KEEP_BUGFRAGS_COPY) == 0) {
        game_state->ProtectedBugfragsObfuscated = ~protected_bugfrags;
    }

    u32 key = dword_20018B8;
    u32 *output_ptr = eToolkit.Unk2005030_Ptr;
    *output_ptr = protected_bugfrags ^ key;
}

/* Entry point: the toolkit is always eToolkit, and there are no arguments or results. */
Next encryption_bugfrags_8006fac(void) {
    encryption_bugfrags();
    RETURN_TO_CALLER();
}

/* ── encryption_bugfrags_8006fd0 ── */
/* Result of the bugfrag check. The adapter sets the flags from the final compare
 * (cmp_a vs cmp_b) and then the mismatch flag, so N/Z come from the mismatch and
 * C/V from the compare. */

enum {
    /* bit of the anti-tamper flags: the two stored bugfrag copies disagree */
    ANTI_TAMPER_BUGFRAG_COPY_MISMATCH = 2
};

/* Verifies the protected bugfrags against their obfuscated copy and the XOR key.
 * If the two stored copies disagree, the anti-tamper flag (bit 1) is set. */
BugfragCheck verify_protected_bugfrags(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_frags = game_state->ProtectedBugfrags;
    u32 obfuscated = game_state->ProtectedBugfragsObfuscated;

    /* The protected copy must be the bitwise inverse of the obfuscated copy. */
    if (protected_frags != ~obfuscated) {
        game_state->AntiTamperFlags |= ANTI_TAMPER_BUGFRAG_COPY_MISMATCH;
    }

    /* Decode with the global key and compare against the toolkit's expected value. */
    u32 key = dword_20018B8;
    u32 decoded = protected_frags ^ key;
    u32 expected = *eToolkit.Unk2005030_Ptr;

    BugfragCheck check;
    check.decoded_frags = decoded;
    check.expected_frags = expected;
    check.mismatch = (decoded != expected) ? 1 : 0;
    return check;
}

/* encryption_bugfrags_8006fd0: the result is only in the flags; the low registers
 * are restored by the original's pop and so are left unchanged. */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08007004: push {r1-r7,lr} */
    {
        u32 a = SP - 32;
        SP = a;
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
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x800700A | 1u;
        CALL_LEAF(encryption_800708c, 0x800700A);
        SYNC_CHECK(0x800700A, R1, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800700A);
    }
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
    {
        u32 a = SP;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 0800701C: push {r1-r7,lr} */
    {
        u32 a = SP - 32;
        SP = a;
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
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x8007022 | 1u;
        CALL_LEAF(encryption_800708c, 0x8007022);
        SYNC_CHECK(0x8007022, R1, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8007022);
    }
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
    {
        u32 a = SP;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_anticheat_modCardsInit_8007036(void) {
    return advance_rng_GetRNG().result;
}

#define MOD_CARDS_TABLE_SIZE     0x100
#define MOD_CARDS_FORBIDDEN_BYTE 0x8D

/* Fill the mod card anticheat table with random nonzero bytes, from the last
 * entry down to the first, and keep a bitwise-complemented shadow copy so the
 * two can be cross-checked later. */
void init_mod_cards_anticheat(void) {
    u8 *table = byte_2000670;
    u8 *shadow_table = eToolkit.Unk2005038_Ptr;

    for (s32 i = MOD_CARDS_TABLE_SIZE - 1; i >= 0; i--) {
        u8 entry;

        /* Reroll the one random byte that would make the entry zero. */
        do {
            entry = call_GetRNG_anticheat_modCardsInit_8007036() ^ MOD_CARDS_FORBIDDEN_BYTE;
        } while (entry == 0);

        table[i] = entry;
        shadow_table[i] = ~entry;
    }
}

/* anticheat_modCardsInit_8007036() */
Next anticheat_modCardsInit_8007036(void) {
    /* the original preserves r1-r3 across its GetRNG calls */
    u32 r1 = R1, r2 = R2, r3 = R3;
    init_mod_cards_anticheat();
    R1 = r1;
    R2 = r2;
    R3 = r3;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08007068: push {r1-r7,lr} */
    {
        u32 a = SP - 32;
        SP = a;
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
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x800706E | 1u;
        CALL_LEAF(encryption_800708c, 0x800706E);
        SYNC_CHECK(0x800706E, R1, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800706E);
    }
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
    if (r1 == r2) {
        goto L_08007084;
    }
    /* 08007080: beq locret_8007084 */
    /* 08007082: mov r0, #1 */
    r0 = 1;
L_08007084:;
    /* 08007084: pop {r1-r7,pc} */
    {
        u32 a = SP;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0800708C: push {r1-r7,lr} */
    {
        u32 a = SP - 32;
        SP = a;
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
    if (r3 == r0) {
        goto L_080070A2;
    }
    /* 08007096: beq loc_80070A2 */
    /* 08007098: add r7, #4 */
    r7 = r7 + 4;
    /* 0800709A: add r4, #1 */
    r4 = r4 + 1;
    /* 0800709C: cmp r4, #4 */
    if ((s32)r4 < (s32)4) {
        goto L_08007092;
    }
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
    {
        u32 a = SP;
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

#define ENCRYPT_FLAG_BASE 0x2020 /* first event flag of the scrambled range */
#define ENCRYPT_COUNT     0x200  /* number of flags, and of bytes, to process */
#define ENCRYPT_KEY       0xFE   /* XOR key applied to each source byte */

/* For each flag in the range that is set, copy the matching byte from
 * byte_2001600 into the toolkit's output buffer, XORed with the key. */
void encrypt_flagged_bytes(void) {
    for (u32 i = 0; i < ENCRYPT_COUNT; i++) {
        u32 flag = ENCRYPT_FLAG_BASE + i;

        /* TestEventFlag: Z is set when the flag is clear, so skip those. */
        if (call_TestEventFlag(flag)) {
            continue;
        }

        u8 *buffer = eToolkit.Unk2004e24_Ptr;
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

enum {
    PACK_COPY_XOR_KEY = 0xFE /* the stored copy of each pack byte is obfuscated with this */
};

/* Check one pack data entry: the flag value is 0 when it passes and 1 when the live byte differs
 * from the de-obfuscated stored copy. An entry for which the pack byte test reports Z passes
 * without the comparison. A passing result carries the index, a failing one carries 1. */
Encryption80070eResult encryption_80070e6_compare(u32 index) {
    Encryption80070eResult passed = {index, 0};

    if (call_encryption_testPack_8006e84(index)) {
        return passed;
    }

    u8 *live_pack = eToolkit.Unk2004e24_Ptr;
    u8 expected = byte_2001600[index] ^ PACK_COPY_XOR_KEY;
    u8 actual = live_pack[index];

    if (expected == actual) {
        return passed;
    }

    Encryption80070eResult failed = {1, 1};
    return failed;
}

Next encryption_80070e6(void) {
    Encryption80070eResult result = encryption_80070e6_compare(R0);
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

Encryption80070eResult encryption_80070e6_compare(u32 index);
/* generated wrapper: encryption_80070e6 calls its typed function encryption_80070e6_compare directly (C values, no guest registers) */
static inline bool call_encryption_80070e6_encryption_800710a(u32 index) {
    Encryption80070eResult result = encryption_80070e6_compare(index);
    return result.flags == 0;
}

PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_encryption_testPack_8006e84_encryption_800710a(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return result.flag_result == 0;
}

enum {
    ENCRYPTION_FLAG_COUNT = 0x200,
    ENCRYPTION_FLAGS_FIRST = 0x2020,
    ENCRYPTION_FLAGS_SECOND = 0x2220,
    ENCRYPTION_FLAGS_PACK = 0x1E20
};

/* For every set event flag in the block, run encryption_80070e6 on its index.
 * True as soon as one of those checks reports a non-zero result. */
static bool any_flagged_entry_fails(u32 firstFlag) {
    s32 i;

    for (i = 0; i < ENCRYPTION_FLAG_COUNT; i++) {
        if (!call_TestEventFlag_encryption_800710a(firstFlag + i) && !call_encryption_80070e6_encryption_800710a(i)) {
            return true;
        }
    }
    return false;
}

/* Same scan for the pack flags, checked with encryption_testPack_8006e84. */
static bool any_flagged_pack_entry_fails(u32 firstFlag) {
    s32 i;

    for (i = 0; i < ENCRYPTION_FLAG_COUNT; i++) {
        if (!call_TestEventFlag_encryption_800710a(firstFlag + i) &&
            !call_encryption_testPack_8006e84_encryption_800710a(i)) {
            return true;
        }
    }
    return false;
}

/* Run all three scans in order, stopping at the first failure.
 * Returns 1 if any check failed, else 0. */
u32 check_encryption_entries(void) {
    if (any_flagged_entry_fails(ENCRYPTION_FLAGS_FIRST)) {
        return 1;
    }
    if (any_flagged_entry_fails(ENCRYPTION_FLAGS_SECOND)) {
        return 1;
    }
    if (any_flagged_pack_entry_fails(ENCRYPTION_FLAGS_PACK)) {
        return 1;
    }
    return 0;
}

/* encryption_800710a() -> nz (NE if a check failed); r1-r7 keep their entry values */
Next encryption_800710a(void) {
    u32 entryR1 = R1, entryR2 = R2, entryR3 = R3, entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    u32 failed = check_encryption_entries();
    R1 = entryR1, R2 = entryR2, R3 = entryR3, R4 = entryR4, R5 = entryR5, R6 = entryR6, R7 = entryR7;
    SET_FLAGS_NZ(failed);
    RETURN_TO_CALLER();
}

/* ── testFlags20093A4_800718C ── */
/*
 * testFlags20093A4_800718C: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800718C-08007194
 * THUMB, bn6f asm00_1.s:9018). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800718C_typed) */
static Next L_testFlags20093A4_800718C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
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
    run(L_testFlags20093A4_800718C);
    LR = return_address;
}

/*
 * testFlags20093A4_800718C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next testFlags20093A4_800718C(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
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
    return (call_camera_init_802FF4C_result){R1, R4, R5, R6, R7, R8, R9, R10, R11, R12};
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

    call_camera_init_802FF4C_result init = call_camera_init_802FF4C(0, 0, 0, CAMERA_RESET_MAP_GROUP, 0);

    call_camera_writeUnk03_14_80301b2(0, init.cameraField14);
}

Next camera_resetToOrigin_8007338(void) {
    camera_reset_to_origin();
    RETURN_TO_CALLER();
}

/* ── battle_SpawnEnemyObjects_8007358 ── */
void spawn_battle_objects_from_config(u32 setup_list, BattleState *battle_state, u32 entry_r4, u32 entry_r7);
u32 roll_random_drop(void);

/* battle_SpawnEnemyObjects_8007358: spawns the enemy objects listed in the battle's
 * enemy setup array, then rolls the random item drops. The two spawn values are
 * only passed through to the object spawner. */
void spawn_enemy_objects(BattleState *battle_state, u32 spawn_value, u32 spawn_index) {
    /* the word at this offset of the battle settings is the enemy setup array */
    const Rec_spawn_enemy_objects_battle_settings *battle_settings =
        (const Rec_spawn_enemy_objects_battle_settings *)battle_state->BattleSettings;
    u32 enemy_setup_list = battle_settings->unk_0C;

    spawn_battle_objects_from_config(enemy_setup_list, battle_state, spawn_value, spawn_index);
    roll_random_drop();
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

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void spawn_battle_objects_from_config(u32 setup_list, BattleState *battle_state, u32 entry_r4, u32 entry_r7) {
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = (u32)(uintptr_t)battle_state;
    R7 = entry_r7;
    u32 entry = setup_list;

    for (;;) {
        /* 0xF0 in the high nibble terminates the list */
        u32 kind = LD8(entry) & 0xF0;
        if (kind == 0xF0) {
            break;
        }

        /* Table index is 4 bytes per handler entry */
        u32 table_index = kind >> 2;
        u32 handler = off_80073A0[table_index / sizeof(*off_80073A0)];
        call_spawn_handler(handler, entry, table_index);

        entry += 4;
    }

    /* Held chip index takes the alive actor/opponent mask */
    battle_state->HeldChipIndex = battle_state->AliveActorCounts;

    /* Copy the alive battle-actor list and the battle actor table from the toolkit's battle state */
    BattleState *toolkit_battle_state = eToolkit.BattleStatePtr;
    call_CopyWords((uintptr_t)toolkit_battle_state + oBattleState_AliveBattleActors,
                   (uintptr_t)toolkit_battle_state + oBattleState_BattleActors, 0x20);
}

/* Entry point: r0 = EnemySetup list, r5 = battle state, r10 = toolkit. */
Next SpawnBattleObjectUsingBattleEntityConfig_8007368(void) {
    spawn_battle_objects_from_config(R0, G(BattleState, R5), R4, R7);
    RETURN_TO_CALLER();
}

/* ── spawnMegaMan_80073CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 savedContext, savedObject, savedEnemySetup, savedBattleContext;
} call_battle_spawnNaviOnPanel_800753C_result;

void spawn_battle_object(u32 panel_x, u32 panel_y, u32 alliance, u32 entry_r3);
/* generated wrapper: battle_spawnNaviOnPanel_800753C calls its typed function spawn_battle_object directly (C values, no guest registers) */
static inline void call_battle_spawnNaviOnPanel_800753C(u32 panel_x, u32 panel_y, u32 alliance, u32 entry_r3) {
    spawn_battle_object(panel_x, panel_y, alliance, entry_r3);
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

    call_battle_spawnNaviOnPanel_800753C(panel_x, panel_y, alliance, ENEMY_SETUP_ALLIANCE_MASK);
}

/* spawnMegaMan_80073CC(r6 = EnemySetup*) */
Next spawnMegaMan_80073CC(void) {
    spawn_mega_man(G(u8, R6));
    RETURN_TO_CALLER();
}

/* ── spawnEnemy_80073E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
u32 adjust_enemy_index(u32 enemy_idx);
void spawn_enemy_battle_object(u32 entry_r0, u32 entry_r1, u32 entry_r2, u32 entry_r3, u32 entry_r4, u32 entry_r5,
                               u32 entry_r6, u32 entry_r7);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

enum {
    BATTLE_EFFECT_NO_RARITY_ROLL = 0x8000, /* GetBattleEffects bit that skips the encounter rarity step */
    SETUP_PANEL_X_MASK = 0x7,              /* panel column bits of the position byte */
    SETUP_ENEMY_IDX_HIGH_MASK = 0xF        /* bits of the last byte that extend the enemy index */
};

/* Spawn the enemy described by an EnemySetup entry:
 *   byte 0, bit 0:      alliance
 *   byte 1:             panel X (bits 0-2), panel Y (bits 4-7)
 *   byte 2 and byte 3:  12-bit enemy index (viruses, and navis above 0xFF)
 * The two passthrough values are not used here, only handed on to the object spawner. */
static void spawn_enemy_from_setup(u32 passthrough_first, Rec_spawn_enemy_from_setup_setup *setup,
                                   u32 passthrough_second) {
    u32 position = setup->unk_01;
    u32 panel_x = position & SETUP_PANEL_X_MASK;
    u32 panel_y = position >> 4;
    u32 enemy_idx = setup->unk_02 + ((setup->unk_03 & SETUP_ENEMY_IDX_HIGH_MASK) << 8);
    u32 alliance = setup->unk_00 & 1;

    if (!(call_GetBattleEffects() & BATTLE_EFFECT_NO_RARITY_ROLL)) {
        /* the rarity step may replace the enemy index */
        enemy_idx = adjust_enemy_index(enemy_idx);
    }

    /* the spawner's fifth-register argument is always 0 here; it also receives the setup entry's address */
    spawn_enemy_battle_object(enemy_idx, panel_x, panel_y, alliance, passthrough_first, 0, (uintptr_t)setup,
                              passthrough_second);
}

/* spawnEnemy_80073E2(r6 = EnemySetup*, r4, r7) -> r4, r6, r7 as the spawner leaves them; r5 is preserved */
Next spawnEnemy_80073E2(void) {
    u32 caller_r5 = R5;
    spawn_enemy_from_setup(R4, G(Rec_spawn_enemy_from_setup_setup, R6), R7);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── spawnMysteryData_8007424 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
void spawn_type_a9_object_at_panel(u32 panel_x, u32 panel_y, u32 element, u32 extra);

u32 pick_random_halfword_from_table_entry(u32 table_index);
/* generated wrapper: rng_pickRandomHalfwordFromTableEntry_80DA9FE calls its typed function pick_random_halfword_from_table_entry directly (C values, no guest registers) */
static inline u32 call_rng_pickRandomHalfwordFromTableEntry_80DA9FE(u32 table_index) {
    return pick_random_halfword_from_table_entry(table_index);
}

enum {
    SPAWN_ROLL_RANGE = 15, /* the spawn roll is 0..14 */
    PANEL_X_MASK = 7       /* panel column bits of the packed panel byte */
};

/* Battle-start mystery data: roll once against byte 2 of the EnemySetup record.
 * If that byte beats the roll, spawn a mystery-data object on the panel packed
 * in byte 1, with random contents from the table row selected by the high
 * nibble of byte 2. */
static void spawn_mystery_data(Rec_spawn_mystery_data_setup *setup) {
    u32 roll = step_positive_rng().value % SPAWN_ROLL_RANGE;
    u8 spawn_byte = setup->unk_02;

    if (spawn_byte <= roll) {
        return;
    }

    u32 table_index = spawn_byte >> 4;
    u32 contents = call_rng_pickRandomHalfwordFromTableEntry_80DA9FE(table_index);

    /* Byte 1: high nibble is the panel row, low 3 bits are the panel column. */
    u8 panel_byte = setup->unk_01;
    u32 panel_y = panel_byte >> 4;
    u32 panel_x = panel_byte & PANEL_X_MASK;

    spawn_type_a9_object_at_panel(panel_x, panel_y, 0, contents);
}

/* spawnMysteryData_8007424: r6 = EnemySetup* -> r4 r5 r6 r7 (all unchanged) */
Next spawnMysteryData_8007424(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    spawn_mystery_data(G(Rec_spawn_mystery_data_setup, R6));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── spawnRock_8007450 ── */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
u32 spawn_panel_object_sub_80D2430(const u8 *flags_source, u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                   u32 alliance, u32 damage, u32 extra_vars);

enum {
    ROCK_SLOTS_OFFSET = 0xB8, /* the two rock slots within the battle data */
    ROCK_SLOT_COUNT = 2,
    PANEL_COLUMN_MASK = 7,      /* setup position byte: column in bits 0-2, row in bits 4-7 */
    PANEL_ALLIANCE_FLAG = 0x20, /* panel parameter bit that gives the rock its alliance */
    ROCK_DAMAGE = 0xC8
};

/* layout as this function uses it: the battle state with its two rock object slots */
typedef struct {
    u8 pad_00[ROCK_SLOTS_OFFSET];
    u32 RockSlots[ROCK_SLOT_COUNT];
} SpawnRockBattleData;

/* Spawn a rock on the panel given by the enemy setup entry and store the new
 * object in a rock slot. Nothing is spawned if both slots are in use.
 * battle_address is the game address of the battle state, which the rock needs
 * to find its slot. spawn_z is read only after the panel lookup: the rock's
 * height is the value the lookup leaves there. low_memory is the start of the
 * address space; the spawn routine's flags source is the address equal to the
 * column number. */
static void spawn_rock(BattleState *battle, u32 battle_address, Rec_spawn_rock_enemy_setup *enemy_setup,
                       const u32 *spawn_z, const u8 *low_memory) {
    SpawnRockBattleData *data = (SpawnRockBattleData *)battle;
    u32 slot = 0;
    if (data->RockSlots[slot] != 0) {
        slot++;
        if (data->RockSlots[slot] != 0) {
            return;
        }
    }

    u32 position = enemy_setup->unk_01;
    PanelLookup_object_getPanelParameters panel = find_panel_parameters(position & PANEL_COLUMN_MASK, position >> 4);
    u32 alliance = (panel.flags & PANEL_ALLIANCE_FLAG) >> 5;

    /* the position byte is read again, as in the original */
    position = enemy_setup->unk_01;
    u32 column = position & PANEL_COLUMN_MASK;
    u32 slot_address = battle_address + ROCK_SLOTS_OFFSET + slot * sizeof(data->RockSlots[0]);
    data->RockSlots[slot] = spawn_panel_object_sub_80D2430(low_memory + column, column, position >> 4, 0, *spawn_z,
                                                           alliance, ROCK_DAMAGE, slot_address);
}

/* spawnRock_8007450(r5 = battle data, r6 = enemy setup entry)
 * r4, r5, r6 and r7 are preserved across the call. */
Next spawnRock_8007450(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_rock(G(BattleState, R5), R5, G(Rec_spawn_rock_enemy_setup, R6), &R3, G(u8, 0));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── spawnMetalCube_800748A ── */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
battle_spawn_result spawn_battle_object_sub_80D85F0(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 alliance,
                                                    u32 caller_object, u32 damage, u32 extra_word);

/* spawnMetalCube_800748A: 0800748A-080074C4 THUMB (bn6f asm00_1.s:9394)
 *
 * Spawns a metal cube into the battle state's two-slot cube pair.
 * Nothing happens if both slots are in use. Otherwise the cube is created on
 * the setup entry's panel, with the alliance taken from that panel's flags,
 * and its handle is stored in the first free slot.
 */

enum {
    METAL_CUBE_SLOTS_OFFSET = 0xB8,
    PANEL_COLUMN_MASK_spawnMetalCube_800748A =
        0x7,                    /* low bits of the packed panel position; the row is the high nibble */
    PANEL_ALLIANCE_MASK = 0x20, /* panel flags bit giving the side the panel belongs to */
    PANEL_ALLIANCE_SHIFT = 5,
    METAL_CUBE_DURABILITY = 0x64 /* damage/stamina counter of a new cube */
};

/* layout as this function uses it: the metal cube handles kept in the battle state */
typedef struct {
    u8 pad_00[METAL_CUBE_SLOTS_OFFSET];
    u32 cube_slots[2];
} MetalCubeBattleState;

/* The spawn height is a value the panel lookup leaves behind without returning it in its
 * result, so it is read through leftover_height only after the lookup has run. */
static void spawn_metal_cube(BattleState *battle, Rec_spawn_metal_cube_r6 *setup, const u32 *leftover_height) {
    MetalCubeBattleState *cubes = (MetalCubeBattleState *)battle;
    u32 *free_slot;

    /* Use the first slot if free, else the second if free, else leave everything alone. */
    if (cubes->cube_slots[0] == 0) {
        free_slot = &cubes->cube_slots[0];
    } else if (cubes->cube_slots[1] == 0) {
        free_slot = &cubes->cube_slots[1];
    } else {
        return;
    }

    /* The setup entry packs the panel position into one byte. */
    u32 lookup_column = setup->unk_01 & PANEL_COLUMN_MASK_spawnMetalCube_800748A;
    u32 lookup_row = setup->unk_01 >> 4;
    PanelLookup_object_getPanelParameters panel = find_panel_parameters(lookup_column, lookup_row);

    u32 alliance = (panel.flags & PANEL_ALLIANCE_MASK) >> PANEL_ALLIANCE_SHIFT;

    u32 cube_column = setup->unk_01 & PANEL_COLUMN_MASK_spawnMetalCube_800748A;
    u32 cube_row = setup->unk_01 >> 4;
    battle_spawn_result cube =
        spawn_battle_object_sub_80D85F0(cube_column, cube_row, 0, *leftover_height, alliance, (uintptr_t)battle,
                                        METAL_CUBE_DURABILITY, (uintptr_t)free_slot);

    /* Remember the new cube (0 if the spawn failed). */
    *free_slot = cube.object;
}

/* Thin entry adapter. Inputs: r5, r6, lr. Outputs: r4-r7, all as on entry. */
Next spawnMetalCube_800748A(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_metal_cube(G(BattleState, R5), G(Rec_spawn_metal_cube_r6, R6), &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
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

/* ── battle_spawnType41FromSetup_80074C8 ── */
/*
 * battle_spawnType41FromSetup_80074C8: Proposed name: battle_spawnEntityByPackedId_80074C8. Builds a 17 bit object id from the two
 * setup bytes at offsets 2 and 3 of an entity config record, then passes it to the spawn helper battle_spawnType4Obj41SetAllianceFromParam2_80E5368.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080074C8-080074DE THUMB, bn6f asm00_1.s:9571). Contract: inputs r1 r2 r3 r6 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80074C8_typed) */
static Next L_battle_spawnType41FromSetup_80074C8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r4 = R4, r6 = R6, lr = LR;
L_080074C8:;
    /* 080074C8: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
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
    /* 080074D8: bl battle_spawnType4Obj41SetAllianceFromParam2_80E5368 */
    {
        R4 = r4;
        SYNC_SNAP(R6) LR = (u32)0x80074DC | 1u;
        CALL_LEAF(battle_spawnType4Obj41SetAllianceFromParam2_80E5368, 0x80074DC);
        SYNC_CHECK(0x80074DC, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80074DC);
    }
    /* 080074DC: pop {r4,pc} */
    {
        u32 a = SP;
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
    run(L_battle_spawnType41FromSetup_80074C8);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnType41FromSetup_80074C8(r1 = a1, r2 = a2, r3 = a3, r6 = a6) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_spawnType41FromSetup_80074C8(void) {
    R0 = sub_80074C8_typed(R1, R2, R3, R6);
    return DONE;
}

/* ── battle_unpackSetupEntryForSub80D8D5A_80074DE ── */
/*
 * battle_unpackSetupEntryForSub80D8D5A_80074DE: Proposed name: battle_unpackSetupBytesAndSpawn_80074DE. Unpacks several bit fields from the
 * entity config bytes at offsets 1 and 2 and passes them as arguments to the spawn routine battle_spawnType3Object9CWithHp_80D8D5A.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080074DE-080074FA THUMB, bn6f asm00_1.s:9587). Contract: inputs r6 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80074DE_typed) */
static Next L_battle_unpackSetupEntryForSub80D8D5A_80074DE(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, lr = LR;
L_080074DE:;
    /* 080074DE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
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
    /* 080074F4: bl battle_spawnType3Object9CWithHp_80D8D5A */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R6) LR = (u32)0x80074F8 | 1u;
        CALL_LEAF(battle_spawnType3Object9CWithHp_80D8D5A, 0x80074F8);
        SYNC_CHECK(0x80074F8, R6);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80074F8);
    }
    /* 080074F8: pop {pc} */
    {
        u32 a = SP;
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
    run(L_battle_unpackSetupEntryForSub80D8D5A_80074DE);
    LR = return_address;
    return R0;
}

/*
 * battle_unpackSetupEntryForSub80D8D5A_80074DE(r6 = a6) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_unpackSetupEntryForSub80D8D5A_80074DE(void) {
    R0 = sub_80074DE_typed(R6);
    return DONE;
}

/* ── spawnRockCube_80074FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    PanelData *panel;
} call_object_getPanelDataOffset_result;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    PanelDataLookup result = panel_data_lookup(r0, r1);
    return (call_object_getPanelDataOffset_result){result.panelData};
}

FieldPanelSpawnResult spawn_field_panel_object(u32 panelX, u32 panelY, u32 alliance, u32 spawnZ, u32 spawnParams,
                                               u32 damage);
/* generated wrapper: battle_spawnFieldPanelObject calls its typed function spawn_field_panel_object directly (C values, no guest registers) */
static inline void call_battle_spawnFieldPanelObject(u32 panelX, u32 panelY, u32 alliance, u32 spawnZ, u32 spawnParams,
                                                     u32 damage) {
    spawn_field_panel_object(panelX, panelY, alliance, spawnZ, spawnParams, damage);
}

enum {
    PANEL_X_MASK_spawnRockCube_80074FA = 7, /* panel column bits of the packed position */
    PANEL_Y_SHIFT = 4,                      /* panel row is in the high nibble */
    ROCK_CUBE_BASE_PARAMS = 0x30000,        /* spawn parameter word; the variant is added to it */
    ROCK_CUBE_DAMAGE = 0xC8
};

/* Place a rock cube on the panel named by an enemy setup entry.
 * Setup byte 1 packs the panel position (X in the low 3 bits, Y in the high nibble),
 * and byte 2 is the cube's variant. The cube takes the alliance of the panel it is on. */
static void spawn_rock_cube(Rec_spawn_rock_cube_setup *setup) {
    u32 packed_pos = setup->unk_01;
    u32 panel_x = packed_pos & PANEL_X_MASK_spawnRockCube_80074FA;
    u32 panel_y = packed_pos >> PANEL_Y_SHIFT;

    PanelData *panel = call_object_getPanelDataOffset(panel_x, panel_y).panel;
    u32 alliance = panel->Alliance;

    u32 variant = setup->unk_02;

    call_battle_spawnFieldPanelObject(panel_x, panel_y, alliance, variant, ROCK_CUBE_BASE_PARAMS + variant,
                                      ROCK_CUBE_DAMAGE);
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
typedef struct {
    PanelData *r0;
} call_object_getPanelDataOffset_result_spawnGuardian_800751C;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_spawnGuardian_800751C
call_object_getPanelDataOffset_spawnGuardian_800751C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_spawnGuardian_800751C){G(PanelData, R0)};
}

typedef struct {
    u32 r0, r1, r2, r3, r5, r7;
    bool z, n, c, v;
} call_spawnGuardianObject_result;
/* register form: generated wrapper: spawnGuardianObject has no typed C interface yet */
static inline call_spawnGuardianObject_result call_spawnGuardianObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5,
                                                                       u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(spawnGuardianObject);
    return (call_spawnGuardianObject_result){
        R0, R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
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
    R0 = 0;
    R4 = 0;
    GUEST_CALL(object_spawnType1);
    return G(BattleObject, R5);
}

/* register form: calls object_getCoordinatesForPanels outside this file, which has no typed C interface yet */
static void helper_panel_to_coords(u32 px, u32 py, u32 *x, u32 *y) {
    R0 = px;
    R1 = py;
    GUEST_CALL(object_getCoordinatesForPanels);
    *x = R0;
    *y = R1;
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
    R0 = alliance;
    R1 = stat;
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
static Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *helper_ver_actor_ty_ai(
    u32 enemy_idx) {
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
    R4 = ai;
    R5 = obj;
    GUEST_CALL(battle_addObjectToAllianceEntryList_80077D2);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void spawn_battle_object(u32 panel_x, u32 panel_y, u32 alliance, u32 entry_r3) {
    /* the guest calls below take these registers from here */
    R1 = panel_y;
    R2 = alliance;
    R3 = entry_r3;
    /* register form: save preserved R4/R5 that callees will modify (original uses push {r4,r5,lr}) */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;

    /* Request a free object slot for a new battle actor at the panel. */
    BattleObject *obj = helper_spawn_type1();

    if (obj == 0) {
        /* register form: replicate original's pop {r0-r2} and tst r5,r5; callee clobbered R0-R2 */
        R0 = panel_x;
        R1 = panel_y;
        R2 = alliance;
        SET_FLAGS_NZ(obj);
        /* register form: restore preserved regs (original's pop {r4,r5,pc}) */
        R4 = saved_r4;
        R5 = saved_r5;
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
    ST32((u32)(uintptr_t)obj + oBattleObject_YFraction, coord_y);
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
        R4 = saved_r4;
        R5 = saved_r5;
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
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *ver_entry =
        helper_ver_actor_ty_ai(name_id);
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
    R4 = saved_r4;
    R5 = saved_r5;
}

/* battle_spawnNaviOnPanel_800753C(r0=panel_x, r1=panel_y, r2=alliance) -> r0 r1 r2 r3, nz c v, r4 r5 r6 r7 preserved */
Next battle_spawnNaviOnPanel_800753C(void) {
    spawn_battle_object(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── loadSceneGfx_80075CA ── */
void zero_fill_by_word(u32 dest, u32 size);

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_queue_gfx_transfers_in_list(u32 dataRefs) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(G(u32, dataRefs));
}

void lz77_uncomp_read_normal_write16(u32 src, u32 dst);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite16bit calls its typed function lz77_uncomp_read_normal_write16 directly (C values, no guest registers) */
static inline void call_lz77_unpack_wide(u32 src, u32 dst) {
    lz77_uncomp_read_normal_write16(src, dst);
}

enum {
    SCENE_TILE_BUFFER_VRAM = 0x6008000, /* VRAM area cleared before the scene loads */
    SCENE_TILE_BUFFER_BYTES = 0x40,
    SCENE_TILE_SET_VRAM = 0x6001460 /* VRAM destination of the unpacked tile set */
};

/* Load this scene's graphics:
 * - clear the tile buffer in VRAM (the original clears it twice),
 * - queue the VRAM/palette transfers described by the list at off_80075F0,
 * - LZ77-decompress the tile set sceneTileSetLz77_86DDBA0 into VRAM. */
static void load_scene_gfx(void) {
    zero_fill_by_word(SCENE_TILE_BUFFER_VRAM, SCENE_TILE_BUFFER_BYTES);
    zero_fill_by_word(SCENE_TILE_BUFFER_VRAM, SCENE_TILE_BUFFER_BYTES);
    call_queue_gfx_transfers_in_list(A_off_80075F0);
    call_lz77_unpack_wide(A_sceneTileSetLz77_86DDBA0, SCENE_TILE_SET_VRAM);
}

/* loadSceneGfx_80075CA(): no arguments and no computed results */
Next loadSceneGfx_80075CA(void) {
    load_scene_gfx();
    RETURN_TO_CALLER();
}

/* ── battle_initDisplayTables_8007628 ── */
/* Table-driven init of two display memory regions from toolkit pointers.
 * Each table is a sequence of (u16 byte-offset, u16 value) pairs terminated by offset 0xFF. */

typedef struct {
    S200F3A0 *base_ptr; /* second destination region */
    u32 table_end;      /* address of the terminator in table 2 */
    u16 value;          /* last value written to the second region */
} InitTablesResult;

enum {
    TABLE_END = 0xFF /* offset that terminates an (offset, value) table */
};

static InitTablesResult init_toolkit_display_tables(void) {
    InitTablesResult result;
    u16 offset;
    u16 value;
    u32 i;

    /* Initialize BG control / render-info registers */
    u16 *render_info = (u16 *)eToolkit.RenderInfoPtr;
    for (i = 0; (offset = word_800765C[i].unk_00) != TABLE_END; i++) {
        value = word_800765C[i].unk_02;
        render_info[offset / sizeof(u16)] = value;
    }

    /* Initialize palette / BG character-data region */
    result.base_ptr = eToolkit.Unk200f3a0_Ptr;
    u16 *char_data = (u16 *)result.base_ptr;
    for (i = 0; (offset = word_8007672[i].unk_00) != TABLE_END; i++) {
        value = word_8007672[i].unk_02;
        char_data[offset / sizeof(u16)] = value;
    }

    result.table_end = A_word_8007672 + i * sizeof(word_8007672[0]);
    result.value = value;
    return result;
}

/* battle_initDisplayTables_8007628(r10 = toolkit base) -> r0-r3, nzcv */
Next battle_initDisplayTables_8007628(void) {
    InitTablesResult result = init_toolkit_display_tables();
    R0 = (u32)(uintptr_t)result.base_ptr;
    R1 = result.table_end;
    R3 = result.value;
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void spawn_enemy_battle_object(u32 entry_r0, u32 entry_r1, u32 entry_r2, u32 entry_r3, u32 entry_r4, u32 entry_r5,
                               u32 entry_r6, u32 entry_r7) {
    /* the guest calls below take these registers from here */
    R0 = entry_r0;
    R1 = entry_r1;
    R2 = entry_r2;
    R3 = entry_r3;
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    spawn_enemy_object_default();
}

/* battle_spawnEnemyObject_800768C(r0 = enemy index, r1 = panel X, r2 = panel Y,
 *                                 r3 = alliance, r5) -> r4, r6, r7 (left by the shared body) */
Next battle_spawnEnemyObject_800768C(void) {
    spawn_enemy_battle_object(R0, R1, R2, R3, R4, R5, R6, R7);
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08007696: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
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
typedef struct {
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *r0;
} call_GetVerActorTyAndAIIdx_80182B4_result;
/* register form: generated wrapper: GetVerActorTyAndAIIdx_80182B4 has no typed C interface yet */
static inline call_GetVerActorTyAndAIIdx_80182B4_result call_GetVerActorTyAndAIIdx_80182B4(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (call_GetVerActorTyAndAIIdx_80182B4_result){
        G(Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0, R0)};
}

typedef struct {
    u32 r0, r1;
} call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){R0, R1};
}

typedef struct {
    u32 r0, r1, r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7;
    bool c, v;
} call_object_spawnType1_result;
/* register form: generated wrapper: object_spawnType1 has no typed C interface yet */
static inline call_object_spawnType1_result call_object_spawnType1(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(object_spawnType1);
    return (call_object_spawnType1_result){
        R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    Rec_eAIData *r0;
    u32 r5;
} call_object_createAIData_result;
/* register form: generated wrapper: object_createAIData has no typed C interface yet */
static inline call_object_createAIData_result call_object_createAIData(void) {
    GUEST_CALL(object_createAIData);
    return (call_object_createAIData_result){G(Rec_eAIData, R0), R5};
}

typedef struct {
    u32 r0, r1, r2, r3, r5;
    bool z, n, c, v;
} call_object_freeMemory_result;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result call_object_freeMemory(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result){
        R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778 has no typed C interface yet */
static inline u32 call_modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778(u32 r5) {
    R5 = r5;
    GUEST_CALL(modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778);
    return R0;
}

typedef struct {
    u32 r3;
} call_battle_freeAIDataBits_800ED80_result;
/* register form: generated wrapper: battle_freeAIDataBits_800ED80 has no typed C interface yet */
static inline call_battle_freeAIDataBits_800ED80_result call_battle_freeAIDataBits_800ED80(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_freeAIDataBits_800ED80);
    return (call_battle_freeAIDataBits_800ED80_result){R3};
}

/* register form: generated wrapper: enemy_getStruct1 has no typed C interface yet */
static inline u8 *call_enemy_getStruct1_battle_spawnEnemyObject(u32 r0) {
    R0 = r0;
    GUEST_CALL(enemy_getStruct1);
    return G(u8, R0);
}

typedef struct {
    u32 r0, r3;
} call_enemy_getStruct2_result_battle_spawnEnemyObject;
/* register form: generated wrapper: enemy_getStruct2 has no typed C interface yet */
static inline call_enemy_getStruct2_result_battle_spawnEnemyObject call_enemy_getStruct2_battle_spawnEnemyObject(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(enemy_getStruct2);
    return (call_enemy_getStruct2_result_battle_spawnEnemyObject){R0, R3};
}

typedef struct {
    u32 r3;
} call_battle_addObjectToAllianceEntryList_80077D2_result;
/* register form: generated wrapper: battle_addObjectToAllianceEntryList_80077D2 has no typed C interface yet */
static inline call_battle_addObjectToAllianceEntryList_80077D2_result call_battle_addObjectToAllianceEntryList_80077D2(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_addObjectToAllianceEntryList_80077D2);
    return (call_battle_addObjectToAllianceEntryList_80077D2_result){R3};
}

/* Spawn an enemy's battle object on a panel and set up its AI data and stats.
 * counterDisabled is nonzero for the alternate entry's spawns: it is stored in the
 * AI data and object, and such enemies are not added to the alliance entry list.
 * Returns the new object; on failure, whatever the failing step leaves in r0. */
u32 spawn_enemy_object(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance, BattleObject *bubbleSource,
                       u32 counterDisabled) {
    /* (version, actor type, AI index) for this enemy */
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *actorInfo =
        call_GetVerActorTyAndAIIdx_80182B4(enemyIndex).r0;

    call_object_getCoordinatesForPanels_result coords = call_object_getCoordinatesForPanels(panelX, panelY);
    call_object_spawnType1_result spawned = call_object_spawnType1(0, coords.r0, coords.r1, 0, actorInfo->unk_00);
    BattleObject *object = spawned.r5;
    if (object == 0) {
        return spawned.r0;
    }

    object->Alliance = alliance;

    Rec_eAIData *aiData = call_object_createAIData().r0;
    ST32((u32)(uintptr_t)object + oBattleObject_AIDataPtr, (u32)(uintptr_t)aiData);
    if (aiData == 0) {
        return call_object_freeMemory((u32)(uintptr_t)object).r0;
    }

    G(AIData, aiData)->IsUncountedActor = counterDisabled;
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

    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *info =
        call_GetVerActorTyAndAIIdx_80182B4(enemyIndex).r0;
    u8 version = info->unk_00;
    G(AIData, aiData)->Version_16 = version;
    G(AIData, aiData)->AppliedVersion = version;
    G(AIData, aiData)->ActorType = info->unk_01;
    G(AIData, aiData)->AIIndex = info->unk_02;

    u8 *enemyData = call_enemy_getStruct1_battle_spawnEnemyObject(enemyIndex);
    G(AIData, aiData)->PaletteVersionStride = enemyData[2];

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

    if (counterDisabled == 0) {
        call_battle_addObjectToAllianceEntryList_80077D2((u32)(uintptr_t)object);
    }

    return (u32)(uintptr_t)object;
}

/* Entry with the frame already set up: the counter-disable flag is in its stack slot. */
static u32 spawn_enemy_object_from_frame(u32 enemyIndex, u32 panelX, u32 panelY, u32 alliance,
                                         BattleObject *bubbleSource, u32 frame) {
    u32 counterDisabled = LD32(frame + stack_800768C_unk_10);
    /* this slot is the saved r4, so the caller gets the bubble source back in r4 */
    ST32(frame + stack_800768C_unk_14, (u32)(uintptr_t)bubbleSource);
    return spawn_enemy_object(enemyIndex, panelX, panelY, alliance, bubbleSource, counterDisabled);
}

/* battle_spawnEnemyObject(r0 = enemy index, r1 = panel x, r2 = panel y, r3 = alliance,
 * r5 = bubble source object) -> r0 = object, r4 = bubble source object */
Next battle_spawnEnemyObject(void) {
    u32 bubbleSource = R5, savedR6 = R6, savedR7 = R7;
    R0 = spawn_enemy_object(R0, R1, R2, R3, G(BattleObject, bubbleSource), 0);
    R4 = bubbleSource;
    R5 = bubbleSource;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* Shared body entered with r4-r7, lr and the 0x14-byte local area already on the stack. */
Next loc_80076A8(void) {
    R0 = spawn_enemy_object_from_frame(R0, R1, R2, R3, G(BattleObject, R5), SP);
    SP += 0x14;
    RETURN_POP_FRAME(0xF0);
}

/* ── modifyBattleStateBasedOnAliveBattleActorsAndUnkCond_8007778 ── */
enum { ALLIANCE_COUNT = 2, ACTOR_SLOTS_PER_ALLIANCE = 4, ALIVE_COUNTS_OFFSET = 4 };

/* The alive-actor counts and slot lists within the battle state, layout as this function uses it. */
typedef struct {
    u8 pad_00[ALIVE_COUNTS_OFFSET];
    u8 AliveActorCount[ALLIANCE_COUNT];
    u8 pad_06[oBattleState_AliveBattleActors - ALIVE_COUNTS_OFFSET - ALLIANCE_COUNT];
    BattleObject *AliveBattleActors[ALLIANCE_COUNT][ACTOR_SLOTS_PER_ALLIANCE];
} BattleStateActorLists;

/* Register an alive actor in the first free AliveBattleActors slot of its alliance.
 * Returns 1 if the actor was registered, 0 if all four slots are taken.
 * On success, the alliance's counter is incremented unless the AI disables it. */
u32 register_alive_actor(BattleObject *actor) {
    u32 alliance = actor->Alliance;
    BattleStateActorLists *lists = (BattleStateActorLists *)eToolkit.BattleStatePtr;

    for (u32 i = 0; i < ACTOR_SLOTS_PER_ALLIANCE; i++) {
        if (lists->AliveBattleActors[alliance][i] != NULL) {
            continue;
        }

        lists->AliveBattleActors[alliance][i] = actor;

        AIData *ai_data = actor->AIDataPtr;
        if (ai_data->IsUncountedActor != 1) {
            lists->AliveActorCount[alliance]++;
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
enum {
    ALIVE_ACTOR_SLOTS = 8 /* actor slots walked in the alive-actor list */
};

/* Clears every slot of the battle state's alive-player-actor list that holds
 * actor_id. Returns the pointer just past the last slot and the value that
 * was last read from the final slot (0 if that slot was just cleared). */

RemoveActorScan remove_alive_actor(u32 actor_id) {
    /* one word per actor; the list is walked as words from the start of the member */
    u32 *slots = (u32 *)eToolkit.BattleStatePtr->AlivePlayerActors;
    u32 last_value = 0;

    for (u32 i = 0; i < ALIVE_ACTOR_SLOTS; i++) {
        last_value = slots[i];
        if (last_value == actor_id) {
            slots[i] = 0;
            last_value = 0;
        }
    }

    RemoveActorScan scan;
    scan.end_ptr = (uintptr_t)(slots + ALIVE_ACTOR_SLOTS);
    scan.last_value = last_value;
    return scan;
}

/* RemoveGivenAliveBattleActorFromList(r0 = actor ID) -> r1, r2, r3, flags */
Next RemoveGivenAliveBattleActorFromList(void) {
    RemoveActorScan scan = remove_alive_actor(R0);
    R1 = scan.end_ptr;
    R2 = scan.last_value;
    R3 = ALIVE_ACTOR_SLOTS; /* loop counter ends at the slot count */
    RETURN_TO_CALLER();
}

/* ── battle_addObjectToAllianceEntryList_80077D2 ── */
/* Layout of the battle state as this function uses it: the per-alliance lists of
 * combatant name IDs, a region the header struct does not name. */
enum { ENTRIES_PER_ALLIANCE = 4 };

typedef struct {
    u8 pad_00[0x4C];
    u16 NameIDs[][ENTRIES_PER_ALLIANCE];
} AllianceEntryLists;

/* battle_addObjectToAllianceEntryList_80077D2: appends a battle object's name ID to the
 * alliance entry list of the battle state. Increments the per-alliance count byte, then
 * stores the name ID at the next 16-bit slot. Returns the battle state pointer. */
u32 add_alliance_entry(BattleObject *obj) {
    u32 name_id = obj->NameID;
    u32 alliance = obj->AllianceAndDirectionFlip;
    BattleState *battle_state = eToolkit.BattleStatePtr;

    /* Per-alliance entry count byte; bump it and keep the old value as the slot index. */
    u8 *entry_counts = &battle_state->AllianceEntryCount;
    u32 slot = entry_counts[alliance];
    entry_counts[alliance] = slot + 1;

    AllianceEntryLists *lists = (AllianceEntryLists *)battle_state;
    lists->NameIDs[alliance][slot] = name_id;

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
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_updateCustomGauge_801FE6C_result;
/* register form: generated wrapper: battle_updateCustomGauge_801FE6C has no typed C interface yet */
static inline call_battle_updateCustomGauge_801FE6C_result call_battle_updateCustomGauge_801FE6C(u32 r5, u32 r8, u32 r9,
                                                                                                 u32 r11, u32 r12) {
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_updateCustomGauge_801FE6C);
    return (call_battle_updateCustomGauge_801FE6C_result){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r6, r7, r8, r9, r10, r11, r12;
} call_battleObject_checkTerminateFlagAndDispatch_8020140_result;
/* register form: generated wrapper: battleObject_checkTerminateFlagAndDispatch_8020140 has no typed C interface yet */
static inline call_battleObject_checkTerminateFlagAndDispatch_8020140_result
call_battleObject_checkTerminateFlagAndDispatch_8020140(u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battleObject_checkTerminateFlagAndDispatch_8020140);
    return (call_battleObject_checkTerminateFlagAndDispatch_8020140_result){R2, R3, R4, R6, R7, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_main_8007800(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct {
    u32 r0, r1;
} call_battle_getStateByteNibbles_800A832_result_battle_main_8007800;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result_battle_main_8007800
call_battle_getStateByteNibbles_800A832_battle_main_8007800(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result_battle_main_8007800){R0, R1};
}

/* battle_main_8007800: per-frame battle dispatcher.
 * Runs two pre-frame hooks, dispatches to the active battle-state handler
 * via a jump table (indexed by a byte stored at offset 0 of the BattleState),
 * then performs post-state bookkeeping: increment frame counter, query
 * battle effects, extract state-byte nibbles.
 *
 * Preserved: r4, r5 (saved/restored via push/pop in original).
 * Flags on return: N,Z from TST(R0,R0); C=0; V=0. */

/* Call a battle-state handler through its jump table address (self in r5).
 * Returns r5 as the handler leaves it, which the bookkeeping afterwards uses. */
static u32 run_state_handler(
    u32 stateByte, u32 handler,
    u32 battleState) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = stateByte;
    R1 = handler;
    R5 = battleState;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
BattleMainResult battle_main(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12, u32 entry_r2, u32 entry_r4, u32 entry_r6,
                             u32 entry_r7) {
    u32 kept_r4 = R4;
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    BattleMainResult result;

    /* Pre-frame global state updates */
    call_battle_updateCustomGauge_801FE6C_result gauge = call_battle_updateCustomGauge_801FE6C(r5, r8, r9, r11, r12);
    call_battleObject_checkTerminateFlagAndDispatch_8020140(gauge.r4, gauge.r5, gauge.r6, gauge.r8, gauge.r9, gauge.r11,
                                                            gauge.r12);

    /* Fetch BattleState pointer from Toolkit */
    BattleState *battleState = eToolkit.BattleStatePtr;

    /* Dispatch to the handler selected by the state-byte jump table.
     * The byte at offset 0 is used directly as a table byte-offset
     * (entries at 0x00, 0x04, 0x08, 0x0C, 0x10, 0x14). */
    u32 stateByte = battleState->StateIndex;
    battleState = G(BattleState, run_state_handler(stateByte, JumpTable8007838[stateByte / sizeof(*JumpTable8007838)],
                                                   (uintptr_t)battleState));

    /* Increment the per-frame battle counter */
    battleState->FrameCounter = battleState->FrameCounter + 1;

    /* Query how many battle effects are currently active */
    result.effectsCount = call_GetBattleEffects_battle_main_8007800();

    /* Get low byte and upper nibble of the current state byte */
    call_battle_getStateByteNibbles_800A832_result_battle_main_8007800 nibbles =
        call_battle_getStateByteNibbles_800A832_battle_main_8007800();
    result.nibbleLo = nibbles.r0;
    result.nibbleHi = nibbles.r1;

    /* Raw state byte at offset 0x0A */
    result.pauseFlag = battleState->PauseFlag;
    BattleMainResult closed_result = result;
    R4 = kept_r4;
    return closed_result;
}

Next battle_main_8007800(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    BattleMainResult result = battle_main(R5, R8, R9, R11, R12, R2, R4, R6, R7);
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

typedef struct {
    u32 r0, r1;
} call_eStruct200BC30_getJumpOffset00_result_battle_finishBattle_8007850;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_battle_finishBattle_8007850
call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_battle_finishBattle_8007850){R0, R1};
}

typedef struct {
    u32 r2, r3, r4, r5;
    bool c, v;
} call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_finishBattle_8007850;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_finishBattle_8007850
call_link_resetHardwareAndClearLinkBuffers_81440D8_battle_finishBattle_8007850(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result_battle_finishBattle_8007850){
        R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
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

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840(u32 battle_result) {
    store_battle_result(battle_result);
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_finishBattle_8007850(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct {
    u32 r1, r3;
    bool c, v;
} call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){R1, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: eStruct2038160_getBattleTerminate01 has no typed C interface yet */
static inline u32 call_eStruct2038160_getBattleTerminate01(void) {
    GUEST_CALL(eStruct2038160_getBattleTerminate01);
    return R0;
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_eStruct200BC30_dispatchStateHandler_801FEEE_result;
/* register form: generated wrapper: eStruct200BC30_dispatchStateHandler_801FEEE has no typed C interface yet */
static inline call_eStruct200BC30_dispatchStateHandler_801FEEE_result call_eStruct200BC30_dispatchStateHandler_801FEEE(
    u32 r0) {
    R0 = r0;
    R4 = r0; /* the original has the step in r4 too */
    GUEST_CALL(eStruct200BC30_dispatchStateHandler_801FEEE);
    return (call_eStruct200BC30_dispatchStateHandler_801FEEE_result){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* battle_finishBattle_8007850: 08007850-0800794C THUMB, bn6f asm00_1.s:10032 */

/* Calls the battle phase handler at off_8007940[Index_01]. The original enters it with
 * R0 = index, R1 = handler, R4 = 0, and restores the entry R4 on return (pop {r4,pc}). */
static void call_phase_handler_battle_finishBattle_8007850(u32 handler, u32 index) {
    u32 saved_r4 = R4; /* register form: the handler runs with R4 = 0, then R4 is restored */
    R0 = index;
    R1 = handler;
    R4 = 0;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
}

/* Runs the handler selected by BattleState.Index_01. */
static void run_selected_phase(BattleState *battle_state) {
    u32 index = battle_state->PhaseIndex;
    u32 handler = off_8007940[index / sizeof(*off_8007940)];
    call_phase_handler_battle_finishBattle_8007850(handler, index);
}

/* Sets the next battle state and clears the phase/init flag. */
static void begin_finish_transition(BattleState *battle_state, u32 set_two_structs_arg) {
    call_setTwoStructs_800A840(set_two_structs_arg);
    battle_state->StateIndex = 8;
    battle_state->PhaseIndex = 4;
    battle_state->StatePhaseAndInitFlag = 0;
}

/* Original loc_8007862: reset the link if needed, pick the transition target,
 * then set the event flags unless the battle effects bit 3 is set. */
static void finish_battle_sequence(BattleState *battle_state) {
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0;
    if (jump_offset != 4 && jump_offset != 8) {
        call_link_resetHardwareAndClearLinkBuffers_81440D8_battle_finishBattle_8007850();
    }

    call_sub_801FE64_battle_finishBattle_8007850();

    u32 next = 5;
    jump_offset = call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0;
    if (jump_offset == 4 || jump_offset == 8) {
        u32 ref = (uintptr_t)call_eStruct200BC30_getRef();
        u32 mode = LD8(ref + 0xE);
        if (mode == 8 || mode == 2) {
            call_eStruct200FE00_setUnk04To15h();
            next = 9;
        }
    }

    begin_finish_transition(battle_state, next);

    if (call_GetBattleEffects_battle_finishBattle_8007850() & 8) {
        return;
    }

    call_SetEventFlagFromImmediate(0x17, 0x33); /* EVENT_1733 */
    call_SetEventFlagFromImmediate(0x17, 0x35); /* EVENT_1735 */
}

/* Original loc_8007918: count the low-HP alert timer; after 0xB4 ticks, end the battle with result 0xEE. */
static void low_hp_alert_tick(BattleState *battle_state) {
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0;
    if (jump_offset == 4 || jump_offset == 8) {
        return;
    }

    u32 timer = (u32)battle_state->LowHPAlertTimers + 1;
    battle_state->LowHPAlertTimers = timer;
    if (timer < 0xB4) {
        return;
    }

    eBattleResult = 0xEE;
    finish_battle_sequence(battle_state);
}

/* Original loc_80078D6: check the terminate status. If the battle is not terminating,
 * dispatch the state handler and run the phase; otherwise start the matching transition. */
static void battle_terminate_path(BattleState *battle_state, u32 unk) {
    u32 terminate = call_eStruct2038160_getBattleTerminate01();
    if (terminate == 0) {
        call_eStruct200BC30_dispatchStateHandler_801FEEE(unk);
        if ((unk & 8) != 0) {
            return;
        }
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

    if (unk == 2 || (call_eStruct200BC30_getJumpOffset00_battle_finishBattle_8007850().r0 & 0xC) != 0) {
        battle_terminate_path(battle_state, unk);
    } else {
        low_hp_alert_tick(battle_state);
    }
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

typedef struct {
    u32 last_copied_word;
} call_copy_8002668_result;
/* register form: generated wrapper: copy_8002668 has no typed C interface yet */
static inline call_copy_8002668_result call_copy_8002668(void) {
    GUEST_CALL(copy_8002668);
    return (call_copy_8002668_result){R2};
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
    battleState->PhaseIndex = BATTLE_STATE_DISPATCH;
}

/* Entry point: the argument is the battle state pointer. */
Next battle_initForMatchStart_0800794C(void) {
    battle_initForMatchStart(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPhase_8007978 ── */
/* Battle phase dispatch: the StatePhase byte of the battle state is a byte offset
 * (0x00, 0x04, 0x08, 0x0C) that selects the handler of the current phase. */

enum { PHASE_CUE = 0x00, PHASE_END_WITH_EFFECT = 0x04, PHASE_FINISH_BATTLE = 0x08, PHASE_REVEAL_FIELD_COLUMNS = 0x0C };

void cue_then_set_state4(BattleState *state, u32 battle_state_address, u32 buffer_a, u32 buffer_b);
void end_phase_with_effect(BattleState *battle_state);
void battle_finish_phase(void);
void reveal_field_columns(BattleState *battle_state);

/* Runs the handler of the current battle phase. The address of the battle state and
 * the two buffer values are only handed on to the cue phase. */
static void dispatch_battle_phase(BattleState *battle_state, u32 battle_state_address, u32 buffer_a, u32 buffer_b) {
    switch (battle_state->StatePhase) {
    case PHASE_CUE:
        cue_then_set_state4(battle_state, battle_state_address, buffer_a, buffer_b);
        break;
    case PHASE_END_WITH_EFFECT:
        end_phase_with_effect(battle_state);
        break;
    case PHASE_FINISH_BATTLE:
        battle_finish_phase();
        break;
    case PHASE_REVEAL_FIELD_COLUMNS:
        reveal_field_columns(battle_state);
        break;
    default:
        break; /* past the handler table: not a battle phase */
    }
}

/* battle_dispatchPhase_8007978: r5 = battle state; r6 and r7 are passed through to the cue phase. */
Next battle_dispatchPhase_8007978(void) {
    dispatch_battle_phase(G(BattleState, R5), R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_cueThenSetState4_800799C ── */
SessionState start_link_session(u32 camera_state, u32 buffer_a, u32 buffer_b);

/* Phase 4 of the battle state: end-phase-with-effect. */
enum { STATE_PHASE_END_WITH_EFFECT = 4 };

/* Start or restart the battle-effects overlay, then set the battle state's phase to
 * end-phase-with-effect. */
void cue_then_set_state4(BattleState *state, u32 battle_state_address, u32 buffer_a, u32 buffer_b) {
    start_link_session(battle_state_address, buffer_a, buffer_b);
    state->StatePhase = STATE_PHASE_END_WITH_EFFECT;
}

/* 0800799C: push {lr}; bl battle_startOrRestartEffectsOverlay_801FE24; mov r0,#4; strb r0,[r5,#StatePhase]; pop {pc} */
Next battle_cueThenSetState4_800799C(void) {
    cue_then_set_state4(G(BattleState, R5), R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_state_endPhaseWithEffect_80079A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_state_endPhaseWithEffect_80079A8(void) {
    return get_battle_effects_GetBattleEffects();
}

ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: sub_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60(void) {
    return check_mode_or_link_state().is_set;
}

void init_battle_state_battle_initBattleStateBuffer_800B144(u32 r6_input);

enum { BATTLE_EFFECT_USE_LINK_SIDE = 0x8, BATTLE_PHASE_FINISH = 8 };

/* Record the player side for the battle and camera, initialize the battle state buffer
 * with the given context value, then queue the finish phase. */
static void end_phase_with_context(BattleState *battle_state, u32 init_context) {
    u32 player_side = 0;

    if (call_GetBattleEffects_battle_state_endPhaseWithEffect_80079A8() & BATTLE_EFFECT_USE_LINK_SIDE) {
        player_side = call_sub_803DD60();
    }

    battle_state->PlayerSide = player_side;
    eCamera.pad_4C[0] = player_side; /* Camera's player side. */

    init_battle_state_battle_initBattleStateBuffer_800B144(init_context);
    battle_state->StatePhase = BATTLE_PHASE_FINISH;
}

/* End the battle phase from the phase dispatcher, with no context value for the initializer. */
void end_phase_with_effect(BattleState *battle_state) {
    end_phase_with_context(battle_state, 0);
}

Next battle_state_endPhaseWithEffect_80079A8(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    end_phase_with_context(G(BattleState, R5), saved_r6);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_state_finishBattlePhase_80079d0 ── */
TrackedIdMatch match_tracked_ids(u32 id);
void battle_resetLinkSyncFlags(void);
void copy_battle_structs(void);

/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460(void) {
    battle_resetLinkSyncFlags();
}

enum {
    TRACKED_ID_PAIR = 0x12345678, /* value both link tracking slots must hold */
    BATTLE_PHASE_REVEAL_FIELD_COLUMNS = 0x0C,
};

/* Wait for both tracked IDs before saving battle stats and revealing the field. */
void battle_finish_phase(void) {
    if (!match_tracked_ids(TRACKED_ID_PAIR).matched) {
        return;
    }

    call_battle_resetLinkSyncFlags_800B460();
    copy_battle_structs();

    eBattleState.StatePhase = BATTLE_PHASE_REVEAL_FIELD_COLUMNS;
}

Next battle_state_finishBattlePhase_80079d0(void) {
    battle_finish_phase();
    RETURN_TO_CALLER();
}

/* ── battle_RevealFieldColumnsStep_80079F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_panel_column_pattern(void);
/* generated wrapper: GetBattlePanelColumnPattern calls its typed function get_battle_panel_column_pattern directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPattern(void) {
    return get_battle_panel_column_pattern();
}

void init_player_panel_tables(u32 arg0, u32 arg1);
/* generated wrapper: battle_buildPanelGridAndInitPairTable_800BF88 calls its typed function init_player_panel_tables directly (C values, no guest registers) */
static inline void call_sub_800BF88(u32 arg0, u32 arg1) {
    init_player_panel_tables(arg0, arg1);
}

void populate_battle_folder(void);
/* generated wrapper: battle_populateBattleFolder_800A3E4 calls its typed function populate_battle_folder directly (C values, no guest registers) */
static inline void call_battle_populateBattleFolder_800A3E4(void) {
    populate_battle_folder();
}

enum {
    BATTLE_STEP_AFTER_FIELD_REVEAL = 8 /* battle-state script step that follows the reveal */
};

/* battle_RevealFieldColumnsStep_80079F0 (080079F0-08007A0C THUMB)
 * Applies the panel column pattern to the battle field, builds the battle
 * folder, then advances the battle-state script and resets its phase. */
void reveal_field_columns(BattleState *battle_state) {
    /* The field byte is read after the pattern call, as in the original. */
    u32 pattern = call_GetBattlePanelColumnPattern();
    u8 battle_field = battle_state->BattleField;
    call_sub_800BF88(battle_field, pattern);

    call_battle_populateBattleFolder_800A3E4();

    /* Move to the next step and clear its phase/init flag. */
    battle_state->PhaseIndex = BATTLE_STEP_AFTER_FIELD_REVEAL;
    battle_state->StatePhaseAndInitFlag = 0;
}

Next battle_RevealFieldColumnsStep_80079F0(void) {
    reveal_field_columns(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initEntry_8007A0C ── */
void collision_reset_all_hit_data(void);
void init_refresh_panel_params(u32 entry_r6, u32 entry_r7);
void clear_battle_object_linked_lists(void);
void update_battle_panels(u32 panel_update_value);
void init_uncomp_sprite_state(u32 slot_value);
u32 get_battle_effects_GetBattleEffects(void);
bool decompress_listed_sprites(u32 entry);
void clear_enemy_fadein_list(void);

enum {
    BATTLE_EFFECT_SKIP_SPRITE_LOAD = 0x8, /* battle-effects bit: no extra sprites to decompress */
    BATTLE_STATE_UPDATE = 4               /* battle state index of the per-frame battle update */
};

/* Perform all one-time setup when entering a new battle.
 * Clears hit data, resets object/panel lists, initialises the logo-sprite
 * decompressor, optionally loads extra sprite data, empties the enemy fade-in
 * queue, and advances the battle state so the main loop runs the battle update. */
static void setup_battle_entry(BattleState *battle_state, u32 panel_update_value, u32 panel_refresh_arg) {
    collision_reset_all_hit_data();
    init_refresh_panel_params(panel_update_value, panel_refresh_arg);
    clear_battle_object_linked_lists();
    update_battle_panels(panel_update_value);
    init_uncomp_sprite_state(A_eLogoScreenState);

    u32 effects = get_battle_effects_GetBattleEffects();
    if (!(effects & BATTLE_EFFECT_SKIP_SPRITE_LOAD)) {
        Rec_setup_battle_entry_battle_settings *battle_settings =
            (Rec_setup_battle_entry_battle_settings *)battle_state->BattleSettings;
        decompress_listed_sprites(battle_settings->unk_0C);
    }

    clear_enemy_fadein_list();

    /* word-wide store: sets the state index and clears the three bytes after it */
    *(u32 *)&battle_state->StateIndex = BATTLE_STATE_UPDATE;
}

Next battle_initEntry_8007A0C(void) {
    u32 held_r4 = R4, held_r5 = R5, held_r6 = R6, held_r7 = R7;
    setup_battle_entry(G(BattleState, R5), R6, R7);
    R4 = held_r4;
    R5 = held_r5;
    R6 = held_r6;
    R7 = held_r7;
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

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44;
/* register form: generated wrapper: eStruct200BC30_dispatchStateHandler_801FEEE has no typed C interface yet */
static inline call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44
call_eStruct200BC30_dispatchStateHandler_801FEEE_battle_update_8007A44(u32 r0) {
    R0 = r0;
    R4 = r0; /* the original has the step in r4 too */
    GUEST_CALL(eStruct200BC30_dispatchStateHandler_801FEEE);
    return (call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44){R2, R3, R4,  R5,  R6, R7,
                                                                                           R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: eStruct2038160_getBattleTerminate01 has no typed C interface yet */
static inline u32 call_eStruct2038160_getBattleTerminate01_battle_update_8007A44(void) {
    GUEST_CALL(eStruct2038160_getBattleTerminate01);
    return R0;
}

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_update_8007A44(u32 battle_result) {
    store_battle_result(battle_result);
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_RunBattleObjectLogic_result_battle_update_8007A44;
void run_battle_object_logic(void);
/* register form: generated wrapper: RunBattleObjectLogic runs its typed function run_battle_object_logic directly (the adapter's statements, no GUEST_CALL) */
static inline call_RunBattleObjectLogic_result_battle_update_8007A44 call_RunBattleObjectLogic_battle_update_8007A44(
    u32 r2, u32 r3, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    run_battle_object_logic();
    return (call_RunBattleObjectLogic_result_battle_update_8007A44){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4;
    GameState *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
} call_camera_802FFF4_result;
/* register form: generated wrapper: camera_802FFF4 has no typed C interface yet */
static inline call_camera_802FFF4_result call_camera_802FFF4(void) {
    GUEST_CALL(camera_802FFF4);
    return (call_camera_802FFF4_result){R4, G(GameState, R5), R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4;
    BattleState *r5;
    u32 r6, r7, r10;
} call_panel_800BFC4_result_battle_update_8007A44;
/* register form: generated wrapper: panel_800BFC4 has no typed C interface yet */
static inline call_panel_800BFC4_result_battle_update_8007A44 call_panel_800BFC4_battle_update_8007A44(u32 r6) {
    R6 = r6;
    GUEST_CALL(panel_800BFC4);
    return (call_panel_800BFC4_result_battle_update_8007A44){R4, G(BattleState, R5), R6, R7, R10};
}

typedef struct {
    u32 r4;
    BattleState *r5;
    u32 r6;
} call_setChipsForPlayerObjects_800FDC0_result;
/* register form: generated wrapper: setChipsForPlayerObjects_800FDC0 has no typed C interface yet */
static inline call_setChipsForPlayerObjects_800FDC0_result call_setChipsForPlayerObjects_800FDC0(void) {
    GUEST_CALL(setChipsForPlayerObjects_800FDC0);
    return (call_setChipsForPlayerObjects_800FDC0_result){R4, G(BattleState, R5), R6};
}

typedef struct {
    u32 r5, r6, r8, r9, r10, r11, r12;
} call_battle_dispatchFlaggedUpdates_801BEE0_result;
void dispatch_flagged_updates(void);
/* register form: generated wrapper: battle_dispatchFlaggedUpdates_801BEE0 runs its typed function dispatch_flagged_updates directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_dispatchFlaggedUpdates_801BEE0_result call_battle_dispatchFlaggedUpdates_801BEE0(u32 r4) {
    R4 = r4;
    dispatch_flagged_updates();
    return (call_battle_dispatchFlaggedUpdates_801BEE0_result){R5, R6, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4;
} call_runPendingHandlerForEntryPair_802CEC8_result;
/* register form: generated wrapper: runPendingHandlerForEntryPair_802CEC8 has no typed C interface yet */
static inline call_runPendingHandlerForEntryPair_802CEC8_result call_runPendingHandlerForEntryPair_802CEC8(void) {
    GUEST_CALL(runPendingHandlerForEntryPair_802CEC8);
    return (call_runPendingHandlerForEntryPair_802CEC8_result){R4};
}

typedef struct {
    u32 r4;
    BattleState *r5;
    u32 r6, r8, r9, r10, r11, r12;
} call_handleVariableDamageChip_800AEE8_result;
/* register form: generated wrapper: handleVariableDamageChip_800AEE8 has no typed C interface yet */
static inline call_handleVariableDamageChip_800AEE8_result call_handleVariableDamageChip_800AEE8(void) {
    GUEST_CALL(handleVariableDamageChip_800AEE8);
    return (call_handleVariableDamageChip_800AEE8_result){R4, G(BattleState, R5), R6, R8, R9, R10, R11, R12};
}

typedef struct {
    bool z, n;
} call_battle_isTimeStop_result;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result call_battle_isTimeStop(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result){ZERO_FLAG(), NEGATIVE_FLAG()};
}

void wrap_counters_to_u16(void);
/* generated wrapper: wrapCountersAt203CFB0ToU16_802CDFE calls its typed function wrap_counters_to_u16 directly (C values, no guest registers) */
static inline void call_wrapCountersAt203CFB0ToU16_802CDFE(void) {
    wrap_counters_to_u16();
}

typedef struct {
    u32 r2, r3, r4;
    BattleState *r5;
    u32 r6;
    bool c, v;
} call_handleCustHPBug_80102AC_result;
/* register form: generated wrapper: handleCustHPBug_80102AC has no typed C interface yet */
static inline call_handleCustHPBug_80102AC_result call_handleCustHPBug_80102AC(u32 r0) {
    R0 = r0;
    GUEST_CALL(handleCustHPBug_80102AC);
    return (call_handleCustHPBug_80102AC_result){R2, R3, R4, G(BattleState, R5), R6, CARRY_FLAG(), OVERFLOW_FLAG()};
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

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battleObject_projectAndQueueSprites_8003E18_result;
void update_sprites(void);
/* register form: generated wrapper: battleObject_projectAndQueueSprites_8003E18 runs its typed function update_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_projectAndQueueSprites_8003E18_result call_battleObject_projectAndQueueSprites_8003E18(
    void) {
    update_sprites();
    return (call_battleObject_projectAndQueueSprites_8003E18_result){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_renderObjectSprites_8004218_result;
u32 render_object_sprites(u32 r3);
/* register form: generated wrapper: battle_renderObjectSprites_8004218 runs its typed function render_object_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_renderObjectSprites_8004218_result call_battle_renderObjectSprites_8004218(void) {
    R3 = render_object_sprites(R3);
    return (call_battle_renderObjectSprites_8004218_result){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_updateSprites_8004510_result;
void update_battle_sprites(void);
/* register form: generated wrapper: battle_updateSprites_8004510 runs its typed function update_battle_sprites directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_updateSprites_8004510_result call_battle_updateSprites_8004510(void) {
    update_battle_sprites();
    return (call_battle_updateSprites_8004510_result){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7;
    bool v;
} call_updateBattlePanels_800C5E0_result;
/* register form: generated wrapper: updateBattlePanels_800C5E0 has no typed C interface yet */
static inline call_updateBattlePanels_800C5E0_result call_updateBattlePanels_800C5E0(void) {
    GUEST_CALL(updateBattlePanels_800C5E0);
    return (call_updateBattlePanels_800C5E0_result){R3, R4, R5, R6, R7, OVERFLOW_FLAG()};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_runFlaggedCallbacks_801BF64_result;
/* register form: generated wrapper: runFlaggedCallbacks_801BF64 has no typed C interface yet */
static inline call_runFlaggedCallbacks_801BF64_result call_runFlaggedCallbacks_801BF64(u32 r4) {
    R4 = r4;
    GUEST_CALL(runFlaggedCallbacks_801BF64);
    return (call_runFlaggedCallbacks_801BF64_result){R3, R4,  R5,  R6,  R7,           R8,
                                                     R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r4;
    bool c, v;
} call_battle_updateCustGaugeFromAI_802E156_result;
void update_cust_gauge_from_ai(void);
/* register form: generated wrapper: battle_updateCustGaugeFromAI_802E156 runs its typed function update_cust_gauge_from_ai directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_updateCustGaugeFromAI_802E156_result call_battle_updateCustGaugeFromAI_802E156(void) {
    update_cust_gauge_from_ai();
    return (call_battle_updateCustGaugeFromAI_802E156_result){R4, CARRY_FLAG(), OVERFLOW_FLAG()};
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

typedef struct {
    u32 r2, r3, r4;
    BattleState *r5;
    u32 r6, r7;
} call_battle_queueAllOamEntries_8009FCC_result;
/* register form: generated wrapper: battle_queueAllOamEntries_8009FCC has no typed C interface yet */
static inline call_battle_queueAllOamEntries_8009FCC_result call_battle_queueAllOamEntries_8009FCC(void) {
    GUEST_CALL(battle_queueAllOamEntries_8009FCC);
    return (call_battle_queueAllOamEntries_8009FCC_result){R2, R3, R4, G(BattleState, R5), R6, R7};
}

typedef struct {
    u32 r0, r1, r2, r3, r5, r6, r7;
    bool z, n, c, v;
} call_battleObject_setupCustomChipCursorState_803C59C_result;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result
call_battleObject_setupCustomChipCursorState_803C59C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result){
        R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battle_update_8007A44: battle state tick, typed port.
 * r5 = BattleState pointer, r10 = toolkit pointer (read by most callees).
 * Callees return the guest registers they leave behind; the typed code threads them
 * through BattleRegs. Entry r4 is restored on exit, as the original's pop does. */

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9;
    Toolkit *r10;
    u32 r11, r12;
} BattleRegs;

#define BATTLE_INDEX_RUN_FRAME   0x0C /* battle_main_8007800: battle_runFrame */
#define BATTLE_INDEX_SUB_8007F4E 0x10 /* battle_main_8007800: battle_runPhaseHandlerAndDraw_8007F4E */
#define BATTLE_MODE_PRIMARY      0x09
#define BATTLE_MODE_SECONDARY    0x0A
#define PANEL_TURN_COUNT_LIMIT   0x14
#define PANEL_TURN_STEP_LIMIT    0xB4
#define STATUS_SKIP_MASK         0x08 /* getUnk01 status bit that skips the frame */
#define BATTLE_EFFECT_HP_BUG     0x08 /* GetBattleEffects bit that re-runs handleCustHPBug */

/* register form: the battle-mode handler is entered through the jump table (mov lr, pc; bx rN)
 * with r0 = handler and r1 = table address. It reads r2..r12 and leaves them in states no
 * typed signature can name, so the whole register file goes in and comes back out. */
static BattleRegs call_battle_mode_handler(BattleRegs regs, u32 handler) {
    R2 = regs.r2;
    R3 = regs.r3;
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    R8 = regs.r8;
    R9 = regs.r9;
    R10 = (u32)(uintptr_t)regs.r10;
    R11 = regs.r11;
    R12 = regs.r12;
    R0 = handler;
    R1 = A_off_8007B50;
    GUEST_CALL_ADDR(handler);
    regs.r2 = R2;
    regs.r3 = R3;
    regs.r4 = R4;
    regs.r5 = R5;
    regs.r6 = R6;
    regs.r7 = R7;
    regs.r8 = R8;
    regs.r9 = R9;
    regs.r10 = G(Toolkit, R10);
    regs.r11 = R11;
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
    u32 turn = (u32)battle_state->PanelEffectTimer + 1;
    battle_state->PanelEffectTimer = turn < PANEL_TURN_COUNT_LIMIT ? turn : 0;

    u32 step = (u32)battle_state->PanelTurnStepCounter + 1;
    battle_state->PanelTurnStepCounter = step < PANEL_TURN_STEP_LIMIT ? step : 0;
}

/* Hand the mode to setTwoStructs, then arm the battle_runPhaseHandlerAndDraw_8007F4E index. */
static BattleRegs battle_submit_mode(BattleRegs regs, u32 mode) {
    call_setTwoStructs_800A840_battle_update_8007A44(mode);
    ST32(regs.r5 + oBattleState_StateIndex, BATTLE_INDEX_SUB_8007F4E);
    return regs;
}

/* Sprite, panel and callback pass that ends every tick. */
static BattleRegs battle_end_of_frame(BattleRegs regs) {
    call_sprite_setRenderFlushState_80027B4_battle_update_8007A44();
    call_sprite_resetPaletteCount_800286C_battle_update_8007A44();

    call_battleObject_projectAndQueueSprites_8003E18_result sprites =
        call_battleObject_projectAndQueueSprites_8003E18();
    regs.r4 = sprites.r4;
    regs.r5 = sprites.r5;
    regs.r6 = sprites.r6;
    regs.r7 = sprites.r7;
    regs.r8 = sprites.r8;
    regs.r9 = sprites.r9;
    regs.r10 = G(Toolkit, sprites.r10);
    regs.r11 = sprites.r11;
    regs.r12 = sprites.r12;

    call_battle_renderObjectSprites_8004218_result rendered = call_battle_renderObjectSprites_8004218();
    regs.r4 = rendered.r4;
    regs.r5 = rendered.r5;
    regs.r6 = rendered.r6;
    regs.r7 = rendered.r7;
    regs.r8 = rendered.r8;
    regs.r9 = rendered.r9;
    regs.r10 = G(Toolkit, rendered.r10);
    regs.r11 = rendered.r11;
    regs.r12 = rendered.r12;

    call_battle_updateSprites_8004510_result updated = call_battle_updateSprites_8004510();
    regs.r4 = updated.r4;
    regs.r5 = updated.r5;
    regs.r6 = updated.r6;
    regs.r7 = updated.r7;
    regs.r8 = updated.r8;
    regs.r9 = updated.r9;
    regs.r10 = G(Toolkit, updated.r10);
    regs.r11 = updated.r11;
    regs.r12 = updated.r12;

    call_updateBattlePanels_800C5E0_result panels = call_updateBattlePanels_800C5E0();
    regs.r4 = panels.r4;
    regs.r5 = panels.r5;
    regs.r6 = panels.r6;
    regs.r7 = panels.r7;

    call_runFlaggedCallbacks_801BF64_result callbacks = call_runFlaggedCallbacks_801BF64(regs.r4);
    regs.r4 = callbacks.r4;
    regs.r5 = callbacks.r5;
    regs.r6 = callbacks.r6;
    regs.r7 = callbacks.r7;
    regs.r8 = callbacks.r8;
    regs.r9 = callbacks.r9;
    regs.r10 = G(Toolkit, callbacks.r10);
    regs.r11 = callbacks.r11;
    regs.r12 = callbacks.r12;

    call_battle_updateCustGaugeFromAI_802E156_result gauge = call_battle_updateCustGaugeFromAI_802E156();
    regs.r4 = gauge.r4;

    call_battle_resetSpritePaletteCount_8003C70();
    call_gameMode_switchToMode2_80046F8();
    call_battleObject_finishQueuedSpriteGroup_80049B0();

    call_battle_queueAllOamEntries_8009FCC_result oam = call_battle_queueAllOamEntries_8009FCC();
    regs.r4 = oam.r4;
    regs.r5 = (u32)(uintptr_t)oam.r5;
    regs.r6 = oam.r6;
    regs.r7 = oam.r7;

    call_battleObject_setupCustomChipCursorState_803C59C_result cursor =
        call_battleObject_setupCustomChipCursorState_803C59C(0xE0, 0x90);
    regs.r5 = cursor.r5;
    regs.r6 = cursor.r6;
    regs.r7 = cursor.r7;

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
    regs.r4 = objects.r4;
    regs.r5 = objects.r5;
    regs.r6 = objects.r6;
    regs.r7 = objects.r7;
    regs.r8 = objects.r8;
    regs.r9 = objects.r9;
    regs.r10 = G(Toolkit, objects.r10);
    regs.r11 = objects.r11;
    regs.r12 = objects.r12;

    call_camera_802FFF4_result camera = call_camera_802FFF4();
    regs.r4 = camera.r4;
    regs.r5 = (u32)(uintptr_t)camera.r5;
    regs.r6 = camera.r6;
    regs.r7 = camera.r7;
    regs.r8 = camera.r8;
    regs.r9 = camera.r9;
    regs.r10 = G(Toolkit, camera.r10);
    regs.r11 = camera.r11;
    regs.r12 = camera.r12;

    call_panel_800BFC4_result_battle_update_8007A44 panel = call_panel_800BFC4_battle_update_8007A44(regs.r6);
    regs.r4 = panel.r4;
    regs.r5 = (u32)(uintptr_t)panel.r5;
    regs.r6 = panel.r6;
    regs.r7 = panel.r7;
    regs.r10 = G(Toolkit, panel.r10);

    call_setChipsForPlayerObjects_800FDC0_result chips = call_setChipsForPlayerObjects_800FDC0();
    regs.r4 = chips.r4;
    regs.r5 = (u32)(uintptr_t)chips.r5;
    regs.r6 = chips.r6;

    call_battle_dispatchFlaggedUpdates_801BEE0_result flagged = call_battle_dispatchFlaggedUpdates_801BEE0(regs.r4);
    regs.r5 = flagged.r5;
    regs.r6 = flagged.r6;
    regs.r8 = flagged.r8;
    regs.r9 = flagged.r9;
    regs.r10 = G(Toolkit, flagged.r10);
    regs.r11 = flagged.r11;
    regs.r12 = flagged.r12;

    call_runPendingHandlerForEntryPair_802CEC8_result pending = call_runPendingHandlerForEntryPair_802CEC8();
    regs.r4 = pending.r4;

    call_handleVariableDamageChip_800AEE8_result damage = call_handleVariableDamageChip_800AEE8();
    regs.r4 = damage.r4;
    regs.r5 = (u32)(uintptr_t)damage.r5;
    regs.r6 = damage.r6;
    regs.r8 = damage.r8;
    regs.r9 = damage.r9;
    regs.r10 = G(Toolkit, damage.r10);
    regs.r11 = damage.r11;
    regs.r12 = damage.r12;

    /* The original loads the game state into r7 whether or not the game is paused. */
    GameState *game_state = regs.r10->GameStatePtr;
    regs.r7 = (u32)(uintptr_t)game_state;
    load_r7_for_callees((u32)(uintptr_t)game_state);

    /* A paused game skips the panel counters and the wrap. */
    if (game_state->BattlePaused == 0) {
        call_battle_isTimeStop_result time_stop = call_battle_isTimeStop();
        if (time_stop.z) {
            advance_panel_counters(G(BattleState, regs.r5));
        }
        call_wrapCountersAt203CFB0ToU16_802CDFE();
    }

    call_handleCustHPBug_80102AC_result hp = call_handleCustHPBug_80102AC(0);
    regs.r2 = hp.r2;
    regs.r3 = hp.r3;
    regs.r4 = hp.r4;
    regs.r5 = (u32)(uintptr_t)hp.r5;
    regs.r6 = hp.r6;

    if ((call_GetBattleEffects_battle_update_8007A44() & BATTLE_EFFECT_HP_BUG) != 0) {
        hp = call_handleCustHPBug_80102AC(1);
        regs.r2 = hp.r2;
        regs.r3 = hp.r3;
        regs.r4 = hp.r4;
        regs.r5 = (u32)(uintptr_t)hp.r5;
        regs.r6 = hp.r6;
    }

    ST32(regs.r5 + oBattleState_SpriteRenderFrameCounter, LD32(regs.r5 + oBattleState_SpriteRenderFrameCounter) + 1);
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
        if (kind == 2) {
            return battle_end_of_frame(battle_submit_mode(regs, BATTLE_MODE_PRIMARY));
        }

        ST32(regs.r5 + oBattleState_StateIndex, BATTLE_INDEX_RUN_FRAME);
        return battle_end_of_frame(regs);
    }

    call_eStruct200BC30_dispatchStateHandler_801FEEE_result_battle_update_8007A44 d =
        call_eStruct200BC30_dispatchStateHandler_801FEEE_battle_update_8007A44(status);
    regs.r2 = d.r2;
    regs.r3 = d.r3;
    regs.r4 = d.r4;
    regs.r5 = d.r5;
    regs.r6 = d.r6;
    regs.r7 = d.r7;
    regs.r8 = d.r8;
    regs.r9 = d.r9;
    regs.r10 = G(Toolkit, d.r10);
    regs.r11 = d.r11;
    regs.r12 = d.r12;

    /* The original tests the status value saved before the dispatch call. */
    if ((status & STATUS_SKIP_MASK) != 0) {
        return battle_end_of_frame(regs);
    }

    u32 terminate = call_eStruct2038160_getBattleTerminate01_battle_update_8007A44();
    if (terminate == 0) {
        return battle_end_of_frame(battle_run_frame_battle_update_8007A44(regs));
    }

    u32 mode = (terminate == 1) ? BATTLE_MODE_PRIMARY : BATTLE_MODE_SECONDARY;
    return battle_end_of_frame(battle_submit_mode(regs, mode));
}

/* Entry point. r2 is not an input: the dispatch call sets it before anything reads it.
 * r4 is preserved, so its entry value is restored on exit. */
Next battle_update_8007A44(void) {
    u32 entry_r4 = R4;
    BattleRegs in = {0, R3, entry_r4, R5, R6, R7, R8, R9, G(Toolkit, R10), R11, R12};
    BattleRegs out = battle_update_core(in);
    (R4 = entry_r4, R5 = out.r5, R6 = out.r6, R7 = out.r7, R8 = out.r8, R9 = out.r9, R10 = (u32)(uintptr_t)out.r10,
     R11 = out.r11, R12 = out.r12);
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
    R0 = LD8((u32)(uintptr_t)self + oBattleState_PhaseIndex);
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_RunBattleObjectLogic_result;
/* register form: generated wrapper: RunBattleObjectLogic has no typed C interface yet */
static inline call_RunBattleObjectLogic_result call_RunBattleObjectLogic(u32 r2, u32 r3, u32 r8, u32 r9, u32 r11,
                                                                         u32 r12) {
    R2 = r2;
    R3 = r3;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(RunBattleObjectLogic);
    return (call_RunBattleObjectLogic_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r10;
} call_panel_800BFC4_result;
/* register form: generated wrapper: panel_800BFC4 has no typed C interface yet */
static inline call_panel_800BFC4_result call_panel_800BFC4(u32 r6) {
    R6 = r6;
    GUEST_CALL(panel_800BFC4);
    return (call_panel_800BFC4_result){R4, R5, R6, R7, R10};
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

static void battle_run_frame(BattleState *battle_state, u32 logic_r2, u32 logic_r3, u32 logic_r8, u32 logic_r9,
                             u32 logic_r11, u32 logic_r12) {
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
#define COUNTDOWN_FRAMES      10
#define PHASE_AFTER_COUNTDOWN 4

/* Runs one frame of the countdown on the battle state.
 * First frame (sub-phase init flag clear): arm the countdown and set the flag.
 * Later frames: decrement the timer; once it runs past zero, advance the state phase. */
void battle_countdown_tick_frame(BattleState *state) {
    if (state->SubPhaseInitFlag == 0) {
        state->CountdownTimer = COUNTDOWN_FRAMES;
        state->SubPhaseInitFlag = PHASE_AFTER_COUNTDOWN;
        return;
    }

    /* The timer is a u16. Decrement in signed 32-bit so that going below zero is visible. */
    s32 timer = state->CountdownTimer - 1;
    state->CountdownTimer = timer;
    if (timer < 0) {
        state->StatePhaseAndInitFlag = PHASE_AFTER_COUNTDOWN;
    }
}

/* battle_stateCountdownTick_8007BD0: r5 = battle state. No register outputs; clobbers r0 only. */
Next battle_stateCountdownTick_8007BD0(void) {
    battle_countdown_tick_frame(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_dispatchJumpOffset00_8007BF0 ── */
/* the handlers of off_8007C04 (typed functions, called directly) */
void battle_stepSubstateToState4(BattleState *battleState);
phase_check_result battle_phase_check(BattleState *battle_state, S200BC50 *wait_arg);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00(void) {
    return read_jump_offset00().offset_byte;
}

/* Mirrors the original's push/pop of the return address: the adapter's RETURN_TO_CALLER returns to the caller, so no stack handling is needed. */

/* Selectors of off_8007C04 (a byte offset; the ROM words, in order: 0x08007c15, 0x08007c51, 0x08007c51, 0x08007c15). */
enum {
    RUN_BATTLE_STEP_SUBSTATE_TO_STATE4_8007C14 = 0,
    RUN_SUB_8007C50 = 4,
    RUN_SUB_8007C50_AT_8 = 8,
    RUN_BATTLE_STEP_SUBSTATE_TO_STATE4_8007C14_AT_12 = 12,
};

/* Looks up the handler for the jump offset from eStruct200BC30_getJumpOffset00 and calls it.
 * The table holds byte offsets, so the offset is added to the table base unscaled.
 * Entries 0 and 3 point to battle_stepSubstateToState4_8007C14; entries 1 and 2 point to battle_optionalWaitThenSetStateIndex4_8007C50.
 * Handlers may change the other guest state; the wrapper call leaves those values in place. */
void dispatch_jump_offset00(BattleState *battleState, BattleState *battle_state, S200BC50 *wait_arg) {
    u32 jump_offset = call_eStruct200BC30_getJumpOffset00();
    /* Jump table of handler code addresses (read must stay, no header type covers it) */
    switch (jump_offset) {
    case RUN_BATTLE_STEP_SUBSTATE_TO_STATE4_8007C14:
    case RUN_BATTLE_STEP_SUBSTATE_TO_STATE4_8007C14_AT_12:
        battle_stepSubstateToState4(battleState);
        break;
    case RUN_SUB_8007C50:
    case RUN_SUB_8007C50_AT_8:
        battle_phase_check(battle_state, wait_arg);
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf018b500) */
        break;
    }
}

/* eStruct200BC30_dispatchJumpOffset00_8007BF0: no register inputs read; returns to the caller. */
Next eStruct200BC30_dispatchJumpOffset00_8007BF0(void) {
    dispatch_jump_offset00(G(BattleState, R5), G(BattleState, R5), G(S200BC50, R7));
    RETURN_TO_CALLER();
}

/* ── battle_stepSubstateToState4_8007C14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r3;
} call_battle_getSubstateFinishedFlag_801FE5E_result;
/* register form: generated wrapper: battle_getSubstateFinishedFlag_801FE5E has no typed C interface yet */
static inline call_battle_getSubstateFinishedFlag_801FE5E_result call_battle_getSubstateFinishedFlag_801FE5E(void) {
    GUEST_CALL(battle_getSubstateFinishedFlag_801FE5E);
    return (call_battle_getSubstateFinishedFlag_801FE5E_result){R0, R3};
}

void init_link_state(void);
/* generated wrapper: initLinkState calls its typed function init_link_state directly (C values, no guest registers) */
static inline void call_initLinkState(void) {
    init_link_state();
}

typedef struct {
    u32 r0, r1;
    Rec_rfu_isLinkBusy_result_r4 *r4;
    u32 r5, r6, r7;
} call_rfu_isLinkBusy_result;
/* register form: generated wrapper: rfu_isLinkBusy has no typed C interface yet */
static inline call_rfu_isLinkBusy_result call_rfu_isLinkBusy(void) {
    GUEST_CALL(rfu_isLinkBusy);
    return (call_rfu_isLinkBusy_result){R0, R1, G(Rec_rfu_isLinkBusy_result_r4, R4), R5, R6, R7};
}

typedef struct {
    u32 r2, r3, r4;
    BattleState *r5;
    bool c, v;
} call_link_resetHardwareAndClearLinkBuffers_81440D8_result;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result
call_link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result){
        R2, R3, R4, G(BattleState, R5), CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 clear_substate_flag(void);
/* generated wrapper: battle_clearSubstateFlag_801FE64 calls its typed function clear_substate_flag directly (C values, no guest registers) */
static inline void call_sub_801FE64(void) {
    clear_substate_flag();
}

/* Set the battle state index to 4 and clear the phase/init halfword. */
static void enter_state4(BattleState *battleState) {
    battleState->PhaseIndex = 4;
    battleState->StatePhaseAndInitFlag = 0;
}

/* Wait for the link sub-phase to finish, then move the battle state on to state 4.
 * battleState is the guest address of the battle state struct (r5 on entry). */
void battle_stepSubstateToState4(BattleState *battleState) {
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
        if (link.r4->unk_01 == 2) {
            return;
        }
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

/* ── battle_optionalWaitThenSetStateIndex4_8007C50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_8007C50(void) {
    return get_battle_effects_GetBattleEffects();
}

BattleResultNibbles get_battle_result_nibbles(void);
CustChargeCompare compare_phase_to_cust_charge(void);

u32 init_wait_timer(S200BC50 *self, u32 *status);
typedef struct {
    u32 result;
    u32 value;
    bool z;
    bool n;
} call_battle_initWaitTimer_result;
/* generated wrapper: battle_initWaitTimer calls its typed function init_wait_timer directly (C values, no guest registers) */
static inline call_battle_initWaitTimer_result call_battle_initWaitTimer(S200BC50 *self) {
    u32 status;
    u32 result = init_wait_timer(self, &status);
    return (call_battle_initWaitTimer_result){result, status, status == 0, (s32)status < 0};
}

FlagByteRead read_eS200BC50_flag_byte(void);
typedef struct {
    u32 value;
    u32 block;
} call_test0x200bc50_0x5_813D60C_result_sub_8007C50;
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline call_test0x200bc50_0x5_813D60C_result_sub_8007C50 call_test0x200bc50_0x5_813D60C_sub_8007C50(void) {
    FlagByteRead result = read_eS200BC50_flag_byte();
    return (call_test0x200bc50_0x5_813D60C_result_sub_8007C50){result.value, result.block};
}

u32 clear_substate_flag(void);
/* generated wrapper: battle_clearSubstateFlag_801FE64 calls its typed function clear_substate_flag directly (C values, no guest registers) */
static inline u32 call_battle_clearSubstateFlag_801FE64_sub_8007C50(void) {
    return clear_substate_flag();
}

enum {
    EFFECT_WAIT_DEPENDS_ON_CHARGE = 0x400, /* battle effect that allows skipping the wait */
    RESULT_ALWAYS_WAITS_FIRST = 5,         /* low result nibbles that never skip the wait */
    RESULT_ALWAYS_WAITS_SECOND = 9,
    RESULT_ALWAYS_WAITS_THIRD = 10,
    PHASE_INDEX_AFTER_WAIT = 4 /* phase index set once this step is over */
};

/* End the battle sub-phase. */
static void reset_phase(Rec_reset_phase_state *state) {
    state->Index_01 = PHASE_INDEX_AFTER_WAIT;
    state->StatePhaseAndInitFlag = 0;
}

/* Battle step: move to the next phase, either at once or after a timed wait.
 * scratch is a value the callers find afterwards: the last one left by the result
 * and charge checks, else the one passed in. */
static u32 run_phase_check(BattleState *state, S200BC50 *wait_arg, u32 scratch) {
    if ((call_GetBattleEffects_sub_8007C50() & EFFECT_WAIT_DEPENDS_ON_CHARGE) != 0) {
        BattleResultNibbles nibbles = get_battle_result_nibbles();
        scratch = nibbles.mask;
        if (nibbles.low != RESULT_ALWAYS_WAITS_FIRST && nibbles.low != RESULT_ALWAYS_WAITS_SECOND &&
            nibbles.low != RESULT_ALWAYS_WAITS_THIRD) {
            CustChargeCompare charge = compare_phase_to_cust_charge();
            scratch = charge.event_count;
            if (charge.result == 0) {
                reset_phase((Rec_reset_phase_state *)state);
                return scratch;
            }
        }
    }

    /* Start the wait on first entry, otherwise check whether it is over. */
    if (state->SubPhaseInitFlag == 0) {
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
        call_battle_initWaitTimer(wait_arg);
        return scratch;
    }

    if (call_test0x200bc50_0x5_813D60C_sub_8007C50().value != 0) {
        return scratch;
    }

    call_battle_clearSubstateFlag_801FE64_sub_8007C50();
    reset_phase((Rec_reset_phase_state *)state);
    return scratch;
}

/* The phase step for C callers, which use nothing from the returned struct.
 * The shared interface passes the battle state as a u32 address, so it has to be
 * converted to a pointer here. */
phase_check_result battle_phase_check(BattleState *battle_state, S200BC50 *wait_arg) {
    phase_check_result unused = {0};

    run_phase_check(battle_state, wait_arg, 0);
    return unused;
}

Next battle_optionalWaitThenSetStateIndex4_8007C50(void) {
    R2 = run_phase_check(G(BattleState, R5), G(S200BC50, R7), R2);
    RETURN_TO_CALLER();
}

/* ── battle_state_tick_8007CA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r5;
    Toolkit *r10;
    bool c, v;
} call_musicGameState_8000784_result;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result call_musicGameState_8000784(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result){R3, R5, G(Toolkit, R10), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_state_tick_8007CA0(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct {
    u32 r0, r1, r2;
} call_battle_getStateByteNibbles_800A832_result;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result call_battle_getStateByteNibbles_800A832(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result){R0, R1, R2};
}

typedef struct {
    u32 r0, r2, r4, r5;
    bool c, v;
} call_battle_comparePhaseToCustCharge_result;
/* register form: generated wrapper: battle_comparePhaseToCustCharge has no typed C interface yet */
static inline call_battle_comparePhaseToCustCharge_result call_battle_comparePhaseToCustCharge(void) {
    GUEST_CALL(battle_comparePhaseToCustCharge);
    return (call_battle_comparePhaseToCustCharge_result){R0, R2, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG()};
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

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_state_tick_8007CA0(u32 battle_result) {
    store_battle_result(battle_result);
}

/* register form: generated wrapper: setByte_200AD04_803F4EC has no typed C interface yet */
static inline void call_setByte_200AD04_803F4EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(setByte_200AD04_803F4EC);
}

typedef struct {
    u32 r3;
    bool z, n, c, v;
} call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r4, r5, r6;
} call_battle_snapshotPlayerHP_800FAE0_result;
/* register form: generated wrapper: battle_snapshotPlayerHP_800FAE0 has no typed C interface yet */
static inline call_battle_snapshotPlayerHP_800FAE0_result call_battle_snapshotPlayerHP_800FAE0(void) {
    GUEST_CALL(battle_snapshotPlayerHP_800FAE0);
    return (call_battle_snapshotPlayerHP_800FAE0_result){R4, R5, R6};
}

void scan_alive_battle_actors(void);
/* generated wrapper: battle_scanAliveActorsNoWrite_800A86E calls its typed function scan_alive_battle_actors directly (C values, no guest registers) */
static inline void call_sub_800A86E(void) {
    scan_alive_battle_actors();
}

typedef struct {
    u32 r0, r3;
} call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){R0, R3};
}

typedef struct {
    u32 r2, r3;
    bool c, v;
} call_SetCurPETNaviStatsHword_result;
/* register form: generated wrapper: SetCurPETNaviStatsHword has no typed C interface yet */
static inline call_SetCurPETNaviStatsHword_result call_SetCurPETNaviStatsHword(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsHword);
    return (call_SetCurPETNaviStatsHword_result){R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2, r4, r5, r6;
} call_callPossiblyGetBattleEmotion_8015B54_result;
BattleEmotion forward_battle_emotion(u32 alliance);
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 runs its typed function forward_battle_emotion directly; r4 to r6 are the values the callee leaves alone */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    BattleEmotion emotion = forward_battle_emotion(r0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){emotion.transformation, emotion.mood, R4, R5, R6};
}

typedef struct {
    u32 r2, r3;
    bool c, v;
} call_SetCurPETNaviStatsByte_result;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result call_SetCurPETNaviStatsByte(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result){R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_result;
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* register form: generated wrapper: GetBattleNaviStatsByte runs its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (the adapter's statements, no GUEST_CALL) */
static inline call_GetBattleNaviStatsByte_result call_GetBattleNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    R0 = get_navi_stats_byte_GetBattleNaviStatsByte(R0, R1);
    return (call_GetBattleNaviStatsByte_result){R0, R6};
}

typedef struct {
    u32 r0;
} call_table_GetByte16Row_203EAE0_800AB3A_result;
/* register form: generated wrapper: table_GetByte16Row_203EAE0_800AB3A has no typed C interface yet */
static inline call_table_GetByte16Row_203EAE0_800AB3A_result call_table_GetByte16Row_203EAE0_800AB3A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(table_GetByte16Row_203EAE0_800AB3A);
    return (call_table_GetByte16Row_203EAE0_800AB3A_result){R0};
}

void update_slot_best_records(void);
/* generated wrapper: battle_updateSlotBestRecords_802C9B8 calls its typed function update_slot_best_records directly (C values, no guest registers) */
static inline void call_battle_updateSlotBestRecords_802C9B8(void) {
    update_slot_best_records();
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
    bool c, v;
} call_SetCurNaviHPToFull_result;
/* register form: generated wrapper: SetCurNaviHPToFull has no typed C interface yet */
static inline call_SetCurNaviHPToFull_result call_SetCurNaviHPToFull(void) {
    GUEST_CALL(SetCurNaviHPToFull);
    return (call_SetCurNaviHPToFull_result){R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_eStruct200A008_redrawOnDirtyFlags_802CA82_result;
/* register form: generated wrapper: eStruct200A008_redrawOnDirtyFlags_802CA82 has no typed C interface yet */
static inline call_eStruct200A008_redrawOnDirtyFlags_802CA82_result call_eStruct200A008_redrawOnDirtyFlags_802CA82(
    u32 r2) {
    R2 = r2;
    GUEST_CALL(eStruct200A008_redrawOnDirtyFlags_802CA82);
    return (call_eStruct200A008_redrawOnDirtyFlags_802CA82_result){R4, R5, R6, R7};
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

typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} call_battle_tickCustomScreenEffect_800A892_result;
/* register form: generated wrapper: battle_tickCustomScreenEffect_800A892 has no typed C interface yet */
static inline call_battle_tickCustomScreenEffect_800A892_result call_battle_tickCustomScreenEffect_800A892(
    u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_tickCustomScreenEffect_800A892);
    return (call_battle_tickCustomScreenEffect_800A892_result){R5, R8, R9, R10, R11, R12};
}

void clear_flags32(u32 mask);
/* generated wrapper: clear_flags32_20093A4 calls its typed function clear_flags32 directly (C values, no guest registers) */
static inline void call_clear_flags32_20093A4(u32 mask) {
    clear_flags32(mask);
}

typedef struct {
    u32 r3;
    bool v;
} call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){R3, OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r10;
    bool z, n, c;
} call_SetPrimaryToolkitPointers_result_battle_state_tick_8007CA0;
/* register form: generated wrapper: SetPrimaryToolkitPointers has no typed C interface yet */
static inline call_SetPrimaryToolkitPointers_result_battle_state_tick_8007CA0
call_SetPrimaryToolkitPointers_battle_state_tick_8007CA0(void) {
    GUEST_CALL(SetPrimaryToolkitPointers);
    return (call_SetPrimaryToolkitPointers_result_battle_state_tick_8007CA0){
        R0, R1, R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG()};
}

#define BATTLE_EFFECT_PLAYER_HP_SNAPSHOT 0x40
#define BATTLE_EFFECT_SKIP_NAVI_UPDATE   0x08
#define BATTLE_EFFECT_FULL_HP            0x10
#define BATTLE_EFFECT_CUSTOM_RESTART     0x400
#define BATTLE_EFFECT_KEEP_EMOTION       0x10000
#define BATTLE_EFFECT_FULL_HP_ON_LOSE    0x800000
#define BATTLE_EFFECT_FULL_FORM_ON_LOSE  0x1000
#define BATTLE_EFFECT_EMOTION_ON_LOSE    0x40000
#define BATTLE_EFFECT_FIXED_FORM_LEVEL   0x400000

#define BATTLE_RESULT_WIN      1
#define BATTLE_RESULT_LOSE     2
#define BATTLE_RESULT_ESCAPE   5
#define BATTLE_RESULT_STATE_9  9
#define BATTLE_RESULT_STATE_10 10

#define NAVI_STAT_HP_HWORD   0x40
#define NAVI_STAT_EMOTION    0x0E
#define NAVI_STAT_FORM_LEVEL 0x21
#define EMOTION_DEFAULT      0x80
#define MAX_FORM_LEVEL       3
#define BATTLE_COUNTER_MAX   0x11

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
static void battle_state_tick(u32 music_r0, u32 music_r2, BattleState *battle_state, u32 r9, u32 r11, u32 r12) {
    Toolkit *toolkit = call_musicGameState_8000784(music_r0, music_r2).r10;

    S2001c04 *s2001c04 = G(Toolkit, toolkit)->S2001c04_Ptr;
    u32 main_jumptable = (u32)(uintptr_t)toolkit->MainJumptableIndexPtr;
    GameState *game_state = G(Toolkit, toolkit)->GameStatePtr;

    /* Custom-screen restart handling */
    if (call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_CUSTOM_RESTART) {
        u32 state = call_battle_getStateByteNibbles_800A832().r0;
        if (state != BATTLE_RESULT_ESCAPE && state != BATTLE_RESULT_STATE_9 && state != BATTLE_RESULT_STATE_10) {
            u32 phase = call_battle_comparePhaseToCustCharge().r0;
            if (phase == 0) {
                /* Restart the battle, keeping the current phase step */
                clear_battle_screen();
                u32 step = LD32((u32)(uintptr_t)battle_state + oBattleState_RoundsWon);
                u32 settings = call_battleSettings_802D2B2();
                restart_battle_8007204(settings, main_jumptable, (u32)(uintptr_t)game_state);
                ST32((u32)(uintptr_t)battle_state + oBattleState_RoundsWon, step);
                return;
            }
            u32 mode;
            if (phase == 2) {
                mode = 3;
            } else if (phase == 1) {
                mode = 1;
            } else {
                mode = 2;
            }
            call_setTwoStructs_800A840_battle_state_tick_8007CA0(mode);
        }
    }

    u32 result = call_battle_getStateByteNibbles_800A832().r0;
    if (result == BATTLE_RESULT_WIN) {
        u32 count = dword_2000B30.unk_00_u16;
        if (count < BATTLE_COUNTER_MAX) {
            dword_2000B30.unk_00_u16 = count + 1;
        }
    }

    if (result == BATTLE_RESULT_ESCAPE) {
        if (!(call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_SKIP_NAVI_UPDATE)) {
            call_setByte_200AD04_803F4EC(0);
            if (!call_TestEventFlagFromImmediate(0x17, 0x33).z) { /* EVENT_1733 set */
                clear_battle_screen();
                restart_battle_80071FE((u32)(uintptr_t)battle_state->BattleSettings, main_jumptable,
                                       (u32)(uintptr_t)game_state);
                return;
            }
        }
    } else {
        u32 redraw_arg; /* the r2 the last callee left behind, passed to the redraw */

        call_battle_snapshotPlayerHP_800FAE0();
        call_sub_800A86E();

        if (call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_PLAYER_HP_SNAPSHOT) {
            u32 navi = call_GetCurPETNavi().r0;
            u32 hp = battle_state->PlayerHPSnapshot;
            if (hp == 0) {
                hp = 1;
            }
            call_SetCurPETNaviStatsHword(navi, NAVI_STAT_HP_HWORD, hp);
        }

        u32 effects = call_GetBattleEffects_battle_state_tick_8007CA0();
        if (!(effects & BATTLE_EFFECT_SKIP_NAVI_UPDATE)) {
            /* Carry the battle emotion over to the PET navi */
            u32 emotion = EMOTION_DEFAULT;
            if (!(effects & BATTLE_EFFECT_KEEP_EMOTION)) {
                emotion = call_callPossiblyGetBattleEmotion_8015B54(battle_state->PlayerSide).r2;
            }
            call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0, NAVI_STAT_EMOTION, emotion);

            /* Form level: fixed at max, or raised by one if the table allows it */
            u32 level = MAX_FORM_LEVEL;
            if (!(call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_FIXED_FORM_LEVEL)) {
                u32 side = battle_state->PlayerSide;
                level = call_GetBattleNaviStatsByte(side, NAVI_STAT_FORM_LEVEL).r0;
                u32 row = call_table_GetByte16Row_203EAE0_800AB3A(battle_state->PlayerSide, 2).r0;
                if (row == 0 && (s32)level < MAX_FORM_LEVEL) {
                    level += 1;
                }
            }
            call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0, NAVI_STAT_FORM_LEVEL, level);

            if (call_battle_getStateByteNibbles_800A832().r0 == BATTLE_RESULT_WIN) {
                call_battle_updateSlotBestRecords_802C9B8();
            }

            s2001c04->EncounterStepAccumulator = 0;
            s2001c04->LastEncounterCheckSteps = 0;
        }

        call_battle_getStateByteNibbles_800A832_result nibbles = call_battle_getStateByteNibbles_800A832();
        redraw_arg = nibbles.r2;
        if (nibbles.r0 == BATTLE_RESULT_LOSE) {
            u32 lose_effects = call_GetBattleEffects_battle_state_tick_8007CA0();
            if (lose_effects & BATTLE_EFFECT_FULL_HP_ON_LOSE) {
                redraw_arg = call_SetCurNaviHPToFull().r2;
            }
            if (lose_effects & BATTLE_EFFECT_FULL_FORM_ON_LOSE) {
                redraw_arg =
                    call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0, NAVI_STAT_FORM_LEVEL, MAX_FORM_LEVEL).r2;
            }
            if (lose_effects & BATTLE_EFFECT_EMOTION_ON_LOSE) {
                redraw_arg =
                    call_SetCurPETNaviStatsByte(call_GetCurPETNavi().r0, NAVI_STAT_EMOTION, EMOTION_DEFAULT).r2;
            }
        }

        if (call_GetBattleEffects_battle_state_tick_8007CA0() & BATTLE_EFFECT_FULL_HP) {
            redraw_arg = call_SetCurNaviHPToFull().r2;
        }

        call_eStruct200A008_redrawOnDirtyFlags_802CA82(redraw_arg);
    }

    /* Common end of tick: unpause and refresh the screen */
    game_state->BattlePaused = 0;
    call_zeroFill_e20097A0();
    call_SetRenderInfoLCDControl(0x40);
    call_battle_tickCustomScreenEffect_800A892((u32)(uintptr_t)s2001c04, main_jumptable, (u32)(uintptr_t)game_state, r9,
                                               r11, r12);
    call_clear_flags32_20093A4(1);
    call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, 0x22); /* EVENT_1722_BEAST_LINK_GATE_RELATED */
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

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battleObject_projectAndQueueSprites_8003E18_result_battle_runFrame;
/* register form: generated wrapper: battleObject_projectAndQueueSprites_8003E18 has no typed C interface yet */
static inline call_battleObject_projectAndQueueSprites_8003E18_result_battle_runFrame
call_battleObject_projectAndQueueSprites_8003E18_battle_runFrame(void) {
    GUEST_CALL(battleObject_projectAndQueueSprites_8003E18);
    return (call_battleObject_projectAndQueueSprites_8003E18_result_battle_runFrame){R3, R4, R5,  R6,  R7,
                                                                                     R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_renderObjectSprites_8004218_result_battle_runFrame;
/* register form: generated wrapper: battle_renderObjectSprites_8004218 has no typed C interface yet */
static inline call_battle_renderObjectSprites_8004218_result_battle_runFrame
call_battle_renderObjectSprites_8004218_battle_runFrame(void) {
    GUEST_CALL(battle_renderObjectSprites_8004218);
    return (call_battle_renderObjectSprites_8004218_result_battle_runFrame){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_updateSprites_8004510_result_battle_runFrame;
/* register form: generated wrapper: battle_updateSprites_8004510 has no typed C interface yet */
static inline call_battle_updateSprites_8004510_result_battle_runFrame
call_battle_updateSprites_8004510_battle_runFrame(void) {
    GUEST_CALL(battle_updateSprites_8004510);
    return (call_battle_updateSprites_8004510_result_battle_runFrame){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7;
    bool v;
} call_updateBattlePanels_800C5E0_result_battle_runFrame;
/* register form: generated wrapper: updateBattlePanels_800C5E0 has no typed C interface yet */
static inline call_updateBattlePanels_800C5E0_result_battle_runFrame call_updateBattlePanels_800C5E0_battle_runFrame(
    void) {
    GUEST_CALL(updateBattlePanels_800C5E0);
    return (call_updateBattlePanels_800C5E0_result_battle_runFrame){R3, R4, R5, R6, R7, OVERFLOW_FLAG()};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_runFlaggedCallbacks_801BF64_result_battle_runFrame;
/* register form: generated wrapper: runFlaggedCallbacks_801BF64 has no typed C interface yet */
static inline call_runFlaggedCallbacks_801BF64_result_battle_runFrame call_runFlaggedCallbacks_801BF64_battle_runFrame(
    u32 r4) {
    R4 = r4;
    GUEST_CALL(runFlaggedCallbacks_801BF64);
    return (call_runFlaggedCallbacks_801BF64_result_battle_runFrame){R3, R4,  R5,  R6,  R7,           R8,
                                                                     R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r4;
    bool c, v;
} call_battle_updateCustGaugeFromAI_802E156_result_battle_runFrame;
/* register form: generated wrapper: battle_updateCustGaugeFromAI_802E156 has no typed C interface yet */
static inline call_battle_updateCustGaugeFromAI_802E156_result_battle_runFrame
call_battle_updateCustGaugeFromAI_802E156_battle_runFrame(void) {
    GUEST_CALL(battle_updateCustGaugeFromAI_802E156);
    return (call_battle_updateCustGaugeFromAI_802E156_result_battle_runFrame){R4, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: battle_resetSpritePaletteCount_8003C70 has no typed C interface yet */
static inline void call_battle_resetSpritePaletteCount_8003C70_battle_runFrame(void) {
    GUEST_CALL(battle_resetSpritePaletteCount_8003C70);
}

/* register form: generated wrapper: gameMode_switchToMode2_80046F8 has no typed C interface yet */
static inline void call_gameMode_switchToMode2_80046F8_battle_runFrame(void) {
    GUEST_CALL(gameMode_switchToMode2_80046F8);
}

typedef struct {
    u32 r2;
} call_battleObject_finishQueuedSpriteGroup_80049B0_result;
/* register form: generated wrapper: battleObject_finishQueuedSpriteGroup_80049B0 has no typed C interface yet */
static inline call_battleObject_finishQueuedSpriteGroup_80049B0_result
call_battleObject_finishQueuedSpriteGroup_80049B0_battle_runFrame(void) {
    GUEST_CALL(battleObject_finishQueuedSpriteGroup_80049B0);
    return (call_battleObject_finishQueuedSpriteGroup_80049B0_result){R2};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
    bool c, v;
} call_battle_queueAllOamEntries_8009FCC_result_battle_runFrame;
/* register form: generated wrapper: battle_queueAllOamEntries_8009FCC has no typed C interface yet */
static inline call_battle_queueAllOamEntries_8009FCC_result_battle_runFrame
call_battle_queueAllOamEntries_8009FCC_battle_runFrame(void) {
    GUEST_CALL(battle_queueAllOamEntries_8009FCC);
    return (call_battle_queueAllOamEntries_8009FCC_result_battle_runFrame){R2, R3, R4,           R5,
                                                                           R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Frame-status byte value written at the end of every battle frame. */
#define BATTLE_FRAME_STATUS_DONE 2

/* Jumps to the state handler at handler_addr. The original passes the state index in r0
 * and the handler address in r1 (register form: guest call through a table address). */
static void call_state_handler_battle_runFrame(u32 state_index, u32 handler_addr) {
    GUEST_CALL_ADDR(handler_addr);
}

/* Runs the current state's handler, then the frame's sprite, panel, and OAM updates in order. */
static void run_battle_frame(Rec_run_battle_frame_state *state) {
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
}

Next battle_runFrame(void) {
    run_battle_frame(G(Rec_run_battle_frame_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_showCommError ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_substate_flag(void);
/* generated wrapper: battle_clearSubstateFlag_801FE64 calls its typed function clear_substate_flag directly (C values, no guest registers) */
static inline void call_battle_clearSubstateFlag_801FE64_battle_showCommError(void) {
    clear_substate_flag();
}

void store_battle_result(u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_showCommError(u32 battle_result) {
    store_battle_result(battle_result);
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_showCommError(void) {
    return get_battle_effects_GetBattleEffects();
}

PauseBattleResult pause_battle(void);
call_SWI_CpuSet_result reset_comm_hardware(void);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
sub_80062EC_result run_sub_80062EC(u32 slot);
CurPETNaviInfo read_cur_pet_navi(void);
void chatbox_runScript_impl(u16 *archive, u32 script_idx);

/* battle_showCommError (0x08007EB8): shows the comm-error text box and moves the
 * battle state to index 4. The script depends on the pet navi and battle effect bits. */

#define COMM_ERROR_FLAG_BITS       0x280000u
#define BATTLE_EFFECT_SUPPRESS_PET 0x200000u /* effect bit 21: pet navi ignored */
#define BATTLE_EFFECT_ALT_SCRIPT   0x8u      /* effect bit 3: use the 0x5C script range */
#define BATTLE_EFFECT_SLOT_BONUS   0x20u     /* effect bit 5: no +3 script offset */

enum {
    COMM_ERROR_SCRIPT_BASE = 0x5C,
    SCRIPTS_PER_PET_NAVI = 4,
    DEFAULT_SCRIPT_OFFSET = 3, /* added within a navi's scripts without the effect bit 5 */
    BATTLE_RESULT_COMM_ERROR = 5,
    BATTLE_STATE_AFTER_COMM_ERROR = 4
};

/* Pick the text script number from the effect bits and the current pet navi. */
static u32 comm_error_script_index(u32 effects, u32 petNavi) {
    u32 pet = petNavi;
    if ((effects & BATTLE_EFFECT_SUPPRESS_PET) != 0) {
        pet = 0;
    }
    if ((effects & BATTLE_EFFECT_ALT_SCRIPT) != 0) {
        return COMM_ERROR_SCRIPT_BASE + pet;
    }
    pet *= SCRIPTS_PER_PET_NAVI;
    if ((effects & BATTLE_EFFECT_SLOT_BONUS) == 0) {
        pet += DEFAULT_SCRIPT_OFFSET;
    }
    return pet;
}

/* Abort the battle with the comm-error message.
 * Returns the value the screen fade reset hands back for the battle state address. */
static u32 show_comm_error(BattleState *state, u16 *script_archive) {
    pause_battle();
    reset_comm_hardware();
    call_battle_clearSubstateFlag_801FE64_battle_showCommError();
    flags_clear_bits_eStruct2035280(COMM_ERROR_FLAG_BITS);
    /* The hardware reset leaves the overflow flag clear. */
    run_update_handlers_dispatch_801DACC(COMM_ERROR_FLAG_BITS, false);
    call_setTwoStructs_800A840_battle_showCommError(BATTLE_RESULT_COMM_ERROR);
    sub_80062EC_result fade = run_sub_80062EC((uintptr_t)state);

    u32 petNavi = read_cur_pet_navi().navi;
    u32 effects = call_GetBattleEffects_battle_showCommError();
    u32 scriptIndex = comm_error_script_index(effects, petNavi);

    chatbox_runScript_impl(script_archive, scriptIndex);
    state->PhaseIndex = BATTLE_STATE_AFTER_COMM_ERROR;
    return fade.slot;
}

Next battle_showCommError(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = show_comm_error(G(BattleState, R5), G(u16, A_TextScriptCommError87370C0));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_startFadeWhenChatFlag80Clear_8007F14 ── */
/* The chatbox/cutscene flag that holds back the fade, the fade to start, and the battle phase that follows. */
enum {
    CHATBOX_FLAG_HOLDS_FADE = 0x80,
    BATTLE_END_FADE_TYPE = 0xC,
    BATTLE_END_FADE_STEP = 0x10,
    FIRST_FADE_SLOT = 0,
    PHASE_AFTER_FADE_START = 8
};

u32 chatbox_mask_eFlags(u32 flag_mask);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);

/* The carry and overflow conditions the battle step leaves behind for its caller. */
typedef struct {
    bool carry;
    bool overflow;
} ChatFadeConditions;

/* While the chatbox flag is set, do nothing. Otherwise start a screen fade and advance the battle phase.
 * Returns the held chatbox flag, or the new phase. The fade values and the carry/overflow conditions are
 * left unchanged when no fade is started. */
u32 fade_when_chatbox_idle(BattleState *state, u32 stateAddress, u32 *fadeTimer, u32 *fadeParams, u32 *fadeSlot,
                           ChatFadeConditions *conditions) {
    u32 heldFlags = chatbox_mask_eFlags(CHATBOX_FLAG_HOLDS_FADE);

    if (heldFlags != 0) {
        return heldFlags;
    }

    ScreenFadeResult fade =
        set_screen_fade(BATTLE_END_FADE_TYPE, BATTLE_END_FADE_STEP, *fadeParams, stateAddress, FIRST_FADE_SLOT);
    state->PhaseIndex = PHASE_AFTER_FADE_START;

    *fadeTimer = fade.timer;
    *fadeParams = fade.fade_params;
    *fadeSlot = fade.slot_offset;

    /* Carry and overflow are those of the fade routine's last compare. */
    conditions->carry = fade.cmpLhs >= fade.cmpRhs;
    conditions->overflow = (((fade.cmpLhs ^ fade.cmpRhs) & (fade.cmpLhs ^ (fade.cmpLhs - fade.cmpRhs))) >> 31) != 0;

    return PHASE_AFTER_FADE_START;
}

/* battle_startFadeWhenChatFlag80Clear_8007F14(r5 = battle state) -> r0..r3, r5, nz, c, v */
Next battle_startFadeWhenChatFlag80Clear_8007F14(void) {
    ChatFadeConditions conditions = {CARRY_FLAG(), OVERFLOW_FLAG()};
    R0 = fade_when_chatbox_idle(G(BattleState, R5), R5, &R1, &R2, &R3, &conditions);
    cpu.c = conditions.carry;
    cpu.v = conditions.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_initNextState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_IsScreenFadeActive(void) {
    return screen_fade_active_flag();
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784_battle_initNextState(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in);
}

u32 free_object_types(u32 type_mask);
/* generated wrapper: FreeAllObjectsOfSpecifiedTypes calls its typed function free_object_types directly (C values, no guest registers) */
static inline void call_FreeAllObjectsOfSpecifiedTypes_battle_initNextState(u32 type_mask) {
    free_object_types(type_mask);
}

enum {
    STAGE_OBJECT_TYPES_MASK = 0x1A, /* object type bits freed when leaving this state */
    NEXT_BATTLE_STATE_INDEX = 8,    /* battle state machine: state to run next */
    NEXT_BATTLE_PHASE_INDEX = 4     /* phase within that state */
};

/* battle_initNextState: once the screen fade has finished, run the battle transition. Tears down the
 * stage objects, then moves the battle state machine on to its next state and resets the state phase. */
void battle_init_next_state(Rec_battle_init_next_state_battleState *battleState, u32 musicArg) {
    u32 fadeActive = call_IsScreenFadeActive();

    if (fadeActive != 0) {
        return;
    }

    call_musicGameState_8000784_battle_initNextState(0, musicArg);
    call_FreeAllObjectsOfSpecifiedTypes_battle_initNextState(STAGE_OBJECT_TYPES_MASK);

    /* Schedule the next battle state (battle_main -> dispatch -> state tick). */
    battleState->Index_00 = NEXT_BATTLE_STATE_INDEX;
    battleState->Index_01 = NEXT_BATTLE_PHASE_INDEX;
    battleState->StatePhaseAndInitFlag = 0;
}

Next battle_initNextState(void) {
    battle_init_next_state(G(Rec_battle_init_next_state_battleState, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_runPhaseHandlerAndDraw_8007F4E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    bool z, n;
} call_fifo_resetWriteCounter_800A01C_result;
/* register form: generated wrapper: fifo_resetWriteCounter_800A01C has no typed C interface yet */
static inline call_fifo_resetWriteCounter_800A01C_result call_fifo_resetWriteCounter_800A01C_sub_8007F4E(void) {
    GUEST_CALL(fifo_resetWriteCounter_800A01C);
    return (call_fifo_resetWriteCounter_800A01C_result){ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: sprite_setRenderFlushState_80027B4 has no typed C interface yet */
static inline void call_sprite_setRenderFlushState_80027B4_sub_8007F4E(void) {
    GUEST_CALL(sprite_setRenderFlushState_80027B4);
}

/* register form: generated wrapper: sprite_resetPaletteCount_800286C has no typed C interface yet */
static inline void call_sprite_resetPaletteCount_800286C_sub_8007F4E(void) {
    GUEST_CALL(sprite_resetPaletteCount_800286C);
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battleObject_projectAndQueueSprites_8003E18_result_sub_8007F4E;
/* register form: generated wrapper: battleObject_projectAndQueueSprites_8003E18 has no typed C interface yet */
static inline call_battleObject_projectAndQueueSprites_8003E18_result_sub_8007F4E
call_battleObject_projectAndQueueSprites_8003E18_sub_8007F4E(void) {
    GUEST_CALL(battleObject_projectAndQueueSprites_8003E18);
    return (call_battleObject_projectAndQueueSprites_8003E18_result_sub_8007F4E){R3, R4, R5,  R6,  R7,
                                                                                 R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_renderObjectSprites_8004218_result_sub_8007F4E;
/* register form: generated wrapper: battle_renderObjectSprites_8004218 has no typed C interface yet */
static inline call_battle_renderObjectSprites_8004218_result_sub_8007F4E
call_battle_renderObjectSprites_8004218_sub_8007F4E(void) {
    GUEST_CALL(battle_renderObjectSprites_8004218);
    return (call_battle_renderObjectSprites_8004218_result_sub_8007F4E){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_updateSprites_8004510_result_sub_8007F4E;
/* register form: generated wrapper: battle_updateSprites_8004510 has no typed C interface yet */
static inline call_battle_updateSprites_8004510_result_sub_8007F4E call_battle_updateSprites_8004510_sub_8007F4E(void) {
    GUEST_CALL(battle_updateSprites_8004510);
    return (call_battle_updateSprites_8004510_result_sub_8007F4E){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7;
    bool v;
} call_updateBattlePanels_800C5E0_result_sub_8007F4E;
/* register form: generated wrapper: updateBattlePanels_800C5E0 has no typed C interface yet */
static inline call_updateBattlePanels_800C5E0_result_sub_8007F4E call_updateBattlePanels_800C5E0_sub_8007F4E(void) {
    GUEST_CALL(updateBattlePanels_800C5E0);
    return (call_updateBattlePanels_800C5E0_result_sub_8007F4E){R3, R4, R5, R6, R7, OVERFLOW_FLAG()};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_runFlaggedCallbacks_801BF64_result_sub_8007F4E;
/* register form: generated wrapper: runFlaggedCallbacks_801BF64 has no typed C interface yet */
static inline call_runFlaggedCallbacks_801BF64_result_sub_8007F4E call_runFlaggedCallbacks_801BF64_sub_8007F4E(u32 r4) {
    R4 = r4;
    GUEST_CALL(runFlaggedCallbacks_801BF64);
    return (call_runFlaggedCallbacks_801BF64_result_sub_8007F4E){R3, R4,  R5,  R6,  R7,           R8,
                                                                 R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r4;
    bool c, v;
} call_battle_updateCustGaugeFromAI_802E156_result_sub_8007F4E;
/* register form: generated wrapper: battle_updateCustGaugeFromAI_802E156 has no typed C interface yet */
static inline call_battle_updateCustGaugeFromAI_802E156_result_sub_8007F4E
call_battle_updateCustGaugeFromAI_802E156_sub_8007F4E(void) {
    GUEST_CALL(battle_updateCustGaugeFromAI_802E156);
    return (call_battle_updateCustGaugeFromAI_802E156_result_sub_8007F4E){R4, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: battle_resetSpritePaletteCount_8003C70 has no typed C interface yet */
static inline void call_battle_resetSpritePaletteCount_8003C70_sub_8007F4E(void) {
    GUEST_CALL(battle_resetSpritePaletteCount_8003C70);
}

/* register form: generated wrapper: gameMode_switchToMode2_80046F8 has no typed C interface yet */
static inline void call_gameMode_switchToMode2_80046F8_sub_8007F4E(void) {
    GUEST_CALL(gameMode_switchToMode2_80046F8);
}

typedef struct {
    u32 r2;
} call_battleObject_finishQueuedSpriteGroup_80049B0_result_sub_8007F4E;
/* register form: generated wrapper: battleObject_finishQueuedSpriteGroup_80049B0 has no typed C interface yet */
static inline call_battleObject_finishQueuedSpriteGroup_80049B0_result_sub_8007F4E
call_battleObject_finishQueuedSpriteGroup_80049B0_sub_8007F4E(void) {
    GUEST_CALL(battleObject_finishQueuedSpriteGroup_80049B0);
    return (call_battleObject_finishQueuedSpriteGroup_80049B0_result_sub_8007F4E){R2};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
    bool c, v;
} call_battle_queueAllOamEntries_8009FCC_result_sub_8007F4E;
/* register form: generated wrapper: battle_queueAllOamEntries_8009FCC has no typed C interface yet */
static inline call_battle_queueAllOamEntries_8009FCC_result_sub_8007F4E
call_battle_queueAllOamEntries_8009FCC_sub_8007F4E(void) {
    GUEST_CALL(battle_queueAllOamEntries_8009FCC);
    return (call_battle_queueAllOamEntries_8009FCC_result_sub_8007F4E){R2, R3, R4,           R5,
                                                                       R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

static void call_state_handler_sub_8007F4E(
    u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Run one frame of the battle state machine: reset the FIFO, run the handler for the
 * current state phase, then draw and queue all sprites and OAM entries. */
static void run_battle_state_frame(Rec_run_battle_state_frame_battleState *battleState, u32 callbackArg) {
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
}

Next battle_runPhaseHandlerAndDraw_8007F4E(void) {
    run_battle_state_frame(G(Rec_run_battle_state_frame_battleState, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battle_pauseAndFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PauseBattleResult pause_battle(void);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle(void) {
    pause_battle();
}

u32 clear_substate_flag(void);
/* generated wrapper: battle_clearSubstateFlag_801FE64 calls its typed function clear_substate_flag directly (C values, no guest registers) */
static inline void call_battle_clearSubstateFlag_801FE64(void) {
    clear_substate_flag();
}

sub_80062EC_result run_sub_80062EC(u32 slot);

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 reset_status, u32 state_address, u32 slotOffset);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_IsScreenFadeActive_battle_pauseAndFadeOut(void) {
    return screen_fade_active_flag();
}

enum {
    PAUSE_FADE_OUT_ID = 0x0C,    /* screen fade used when the battle pauses */
    PAUSE_FADE_OUT_TIMER = 0x10, /* timer value given to that fade */
    FIRST_FADE_SLOT_OFFSET = 0,  /* the slot that IsScreenFadeActive checks */
    BATTLE_PHASE_AFTER_FADE = 4  /* battle phase entered once the fade is done */
};

/* Pause the battle and start the screen fade-out the first time through. Each later call waits for the
 * fade to finish, then moves the battle to its next phase. */
void pause_and_fade_out(BattleState *battle_state) {
    if (battle_state->SubPhaseInitFlag == 0) {
        /* First call: pause the battle, clear the substate, and start the fade-out. */
        call_PauseBattle();
        call_battle_clearSubstateFlag_801FE64();
        u32 state_address = (uintptr_t)battle_state;
        sub_80062EC_result reset = run_sub_80062EC(state_address);
        set_screen_fade(PAUSE_FADE_OUT_ID, PAUSE_FADE_OUT_TIMER, reset.reset_status, state_address,
                        FIRST_FADE_SLOT_OFFSET);
        battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
    }

    /* Wait until the fade is no longer active, then advance the battle phase. */
    if (call_IsScreenFadeActive_battle_pauseAndFadeOut() == 0) {
        battle_state->StatePhaseAndInitFlag = BATTLE_PHASE_AFTER_FADE;
    }
}

Next battle_pauseAndFadeOut(void) {
    u32 state_address = R5;
    pause_and_fade_out(G(BattleState, R5));
    R5 = state_address;
    RETURN_TO_CALLER();
}

/* ── battle_requestStateTransition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagByteRead read_eS200BC50_flag_byte(void);
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline u32 call_test0x200bc50_0x5_813D60C(void) {
    return read_eS200BC50_flag_byte().value;
}

enum {
    REQUESTED_BATTLE_STATE = 8,     /* main dispatcher index of the state being switched to */
    REQUESTED_BATTLE_STATE_TICK = 4 /* state tick handler index to start that state with */
};

/* Switch the battle engine to the requested state, unless the eS200BC50 flag byte is set. */
void battle_request_state_transition(BattleState *battleState) {
    u32 gateResult = call_test0x200bc50_0x5_813D60C();
    if (gateResult != 0) {
        return;
    }

    battleState->StateIndex = REQUESTED_BATTLE_STATE;      /* main dispatcher: state handler */
    battleState->PhaseIndex = REQUESTED_BATTLE_STATE_TICK; /* state tick handler */
    battleState->StatePhaseAndInitFlag = 0;
}

Next battle_requestStateTransition(void) {
    battle_request_state_transition(G(BattleState, R5));
    RETURN_TO_CALLER();
}
