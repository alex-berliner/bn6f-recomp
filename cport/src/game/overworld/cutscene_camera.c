/*
 * overworld/cutscene_camera.c
 * Starts and stops cutscenes, sets the map music, and runs the camera script commands.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── playCertainMapMusicBasedOnEventByte_8036e44 ── */
/* Map music lookup. The table at off_80360E4 is indexed by MapSubArea and points to a list of
 * entries, one per map group, each with its own per-map-number music table. A group of 0xFF
 * terminates the list. If no entry matches the group, the music defaults to 0x63. */
#define MAP_MUSIC_TABLE_END 0xFF
#define MAP_MUSIC_DEFAULT   0x63

/* One entry of a sub-area's music list; layout as this function uses it. */
typedef struct {
    u8 MapGroup;
    u8 pad_01[3];
    const u8 *MusicByMapNumber;
} MapMusicEntry;

/* The map group and number are returned because the caller reads them back. */

MapIds play_map_music_for_event(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    S2001c04 *musicState = eToolkit.S2001c04_Ptr;
    u32 mapGroup = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;
    u32 subArea = gameState->MapSubArea;
    const MapMusicEntry *const *listsBySubArea = (const MapMusicEntry *const *)off_80360E4;
    const MapMusicEntry *entry = listsBySubArea[subArea];

    MapIds ids = {mapGroup, mapNumber};

    while (entry->MapGroup != MAP_MUSIC_TABLE_END) {
        if (entry->MapGroup == mapGroup) {
            musicState->MapMusic = entry->MusicByMapNumber[mapNumber];
            return ids;
        }
        entry++;
    }

    musicState->MapMusic = MAP_MUSIC_DEFAULT;
    return ids;
}

/* playCertainMapMusicBasedOnEventByte_8036e44: r10 = toolkit -> r1 = map group, r2 = map number */
Next playCertainMapMusicBasedOnEventByte_8036e44(void) {
    MapIds ids = play_map_music_for_event();
    R1 = ids.mapGroup;
    R2 = ids.mapNumber;
    RETURN_TO_CALLER();
}

/* ── PlayMapMusic ── */
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);

/* Play the map's background music. The song id is stored in the S2001c04
 * block, which the toolkit leads to. The extra value is handed on to
 * PlayMusic unchanged. */
void play_map_music(u32 pass_through_r2) {
    S2001c04 *script_block = eToolkit.S2001c04_Ptr;
    u8 map_song = script_block->MapMusic;
    /* The result is unused, so the other passthrough values are irrelevant. */
    play_music_PlayMusic(map_song, pass_through_r2, 0, pass_through_r2, 0);
}

/* PlayMapMusic: () -> (); r2 passed through to PlayMusic, r1-r3 kept */
Next PlayMapMusic(void) {
    u32 kept_first = R1;
    u32 passed_on = R2;
    u32 kept_third = R3;
    play_map_music(passed_on);
    R1 = kept_first;
    R2 = passed_on;
    R3 = kept_third;
    RETURN_TO_CALLER();
}

/* ── ow_setMapMusic ── */
/* Store the map music id (low byte of the argument) into the overworld
 * toolkit's S2001c04 block. The toolkit is the global A_eToolkit. */
void set_map_music(u8 music_id) {
    S2001c04 *state = eToolkit.S2001c04_Ptr;
    state->MapMusic = music_id;
}

/* ow_setMapMusic(r0 = music id) -> no outputs */
Next ow_setMapMusic(void) {
    set_map_music((u8)R0);
    RETURN_TO_CALLER();
}

/* ── StartCutscene ── */
void zero_fill_by_word(u32 dest, u32 size);

/* Start a cutscene from the top of `script`, passing it `param`.
 * The cutscene state being set up is the one the Toolkit points to.
 * Returns the default Unk_34 table. */
u32 start_cutscene_StartCutscene(u32 script, u32 param) {
    CutsceneState *state = eToolkit.CutsceneStatePtr;

    /* Wipe the whole cutscene state, then lay in the new script. */
    zero_fill_by_word((uintptr_t)state, sizeof(CutsceneState));

    state->CutsceneScriptPos = script;
    state->originalCutsceneScriptPos_40 = script;
    /* The param is stored as a full word, covering the param byte and the three bytes after it. */
    *(u32 *)&state->CutsceneParam32 = param;

    /* The three secondary script slots start out parked on the dummy script. */
    state->CutsceneScriptPos2 = A_DummyCutsceneScript;
    state->CutsceneScriptPos3 = A_DummyCutsceneScript;
    state->CutsceneScriptPos4 = A_DummyCutsceneScript;

    /* Dialogue comes from the cutscene text archive; Unk_34 gets its default table. */
    state->TextArchivePtr = A_eTextScript202DA04;
    state->DefaultScriptTable = A_off_8036EC4;

    return A_off_8036EC4;
}

/* r1 keeps the param; the flags end as the zero fill leaves them. */
Next StartCutscene(void) {
    u32 script = R0;
    u32 param = R1;
    start_cutscene_StartCutscene(script, param);
    R1 = param;
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── cutscene_end_8036ED4 ── */
/* cutscene_end_8036ED4: 08036ED4-08036EFE THUMB, bn6f map_script_cutscene.s:2622 */

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

/* Event flag EVENT_1731 is passed to the flag clear as its two id bytes. */
enum {
    EVENT_1731_HIGH_BYTE = 0x17,
    EVENT_1731_LOW_BYTE = 0x31,
};

/* Resets the cutscene script pointers and the encounter counters, then clears EVENT_1731.
 * Returns where that flag lives and its bit. */
EventFlagByte reset_cutscene_state(void) {
    CutsceneState *cutscene = eToolkit.CutsceneStatePtr;
    cutscene->CutsceneScriptPos = CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1;
    cutscene->CutsceneScriptPos2 = A_DummyCutsceneScript;
    cutscene->CutsceneScriptPos3 = A_DummyCutsceneScript;
    cutscene->CutsceneScriptPos4 = A_DummyCutsceneScript;
    cutscene->CutsceneScriptAfterCutsceneSkip = 0;

    S2001c04 *encounter = eToolkit.S2001c04_Ptr;
    encounter->EncounterStepAccumulator = 0;
    encounter->LastEncounterCheckSteps = 0;

    /* movflag EVENT_1731: flag id bytes high and low */
    return story_flag_clear_from_immediate(EVENT_1731_HIGH_BYTE, EVENT_1731_LOW_BYTE);
}

/* Ends the running cutscene. */
void end_cutscene(void) {
    reset_cutscene_state();
}

Next cutscene_end_8036ED4(void) {
    EventFlagByte flag = reset_cutscene_state();
    cpu.c = false; /* the flag clear leaves carry and overflow clear for EVENT_1731 */
    cpu.v = false;
    RETURN_TO_CALLER();
}

/* ── cutscene_forceEndCurrent_8036EFE ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

/* The cutscene-active event flag (EVENT_1731, 0x1731), given as its two bytes */
enum {
    CUTSCENE_ACTIVE_FLAG_HIGH_BYTE = 0x17,
    CUTSCENE_ACTIVE_FLAG_LOW_BYTE = 0x31,
};

/* Force the current cutscene to end: point its script position and skip-continuation
 * at the dummy script, clear the continuation, then clear the cutscene-active event flag.
 * Returns where that flag lives. */
EventFlagByte cutscene_force_end_current_cutscene_forceEndCurrent_8036EFE(void) {
    CutsceneState *cutscene = eToolkit.CutsceneStatePtr;
    u32 dummy_script = A_DummyCutsceneScript;

    cutscene->CutsceneScriptPos = CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1;
    cutscene->CutsceneScriptPos2 = dummy_script;
    cutscene->CutsceneScriptPos3 = dummy_script;
    cutscene->CutsceneScriptPos4 = dummy_script;
    cutscene->CutsceneScriptAfterCutsceneSkip = 0;

    return story_flag_clear_from_immediate(CUTSCENE_ACTIVE_FLAG_HIGH_BYTE, CUTSCENE_ACTIVE_FLAG_LOW_BYTE);
}

Next cutscene_forceEndCurrent_8036EFE(void) {
    EventFlagByte flag = cutscene_force_end_current_cutscene_forceEndCurrent_8036EFE();
    RETURN_TO_CALLER();
}

/* ── clearCutsceneScriptPosIfMagicValue0x1_8036F24 ── */
/* Clear the cutscene script position (and its saved copy) when it holds the
 * magic value CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1. Returns the cutscene
 * state, which the original leaves in r1 on every path. */
CutsceneState *clear_cutscene_script_pos_if_magic(void) {
    CutsceneState *cutsceneState = eToolkit.CutsceneStatePtr;

    if (cutsceneState->CutsceneScriptPos == CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1) {
        cutsceneState->CutsceneScriptPos = 0;
        cutsceneState->originalCutsceneScriptPos_40 = 0;
    }
    return cutsceneState;
}

/* clearCutsceneScriptPosIfMagicValue0x1_8036F24() -> r1 = cutscene state ptr */
Next clearCutsceneScriptPosIfMagicValue0x1_8036F24(void) {
    R1 = (u32)clear_cutscene_script_pos_if_magic();
    RETURN_TO_CALLER();
}

/* ── IsCutsceneScriptNonNull ── */
/* Returns the cutscene script position of the toolkit's cutscene state
 * (0 when no cutscene script is running). */
u32 cutscene_script_position(void) {
    CutsceneState *cutscene_state = eToolkit.CutsceneStatePtr;
    return cutscene_state->CutsceneScriptPos;
}

/* IsCutsceneScriptNonNull() -> the script position, with NZ set from it.
 * Callers branch on Z: Z clear means a cutscene script position is set. */
Next IsCutsceneScriptNonNull(void) {
    R0 = cutscene_script_position();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_checkOriginalCutsceneScriptPos_8036F40 ── */
/* Returns TRUE when the cutscene's saved original script position is the
 * L-message cutscene script, else FALSE.
 * The argument is unused: it only keeps the signature that other files call. */
u32 cutscene_isAtOriginalScriptPos(void) {
    CutsceneState *cutsceneState = eToolkit.CutsceneStatePtr;
    u32 originalScriptPos = cutsceneState->originalCutsceneScriptPos_40;

    if (originalScriptPos == A_CutsceneScriptLMessage_80991F4) {
        return TRUE;
    }
    return FALSE;
}

/* cutscene_checkOriginalCutsceneScriptPos_8036F40: -> r2 = TRUE/FALSE, flags from r2 */
Next cutscene_checkOriginalCutsceneScriptPos_8036F40(void) {
    R2 = cutscene_isAtOriginalScriptPos();
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── cutscene_checkOriginalCutsceneScriptPos_8036F58 ── */
/* Returns TRUE if the toolkit's cutscene is still at the AskJackOut script
 * position (the original script position matches CutsceneScriptAskJackOut),
 * else FALSE. */
u32 cutscene_checkOriginalCutsceneScriptPos(void) {
    CutsceneState *cutsceneState = eToolkit.CutsceneStatePtr;
    u32 originalScriptPos = cutsceneState->originalCutsceneScriptPos_40;

    if (originalScriptPos == A_CutsceneScriptAskJackOut_80988E4) {
        return TRUE;
    }
    return FALSE;
}

/* cutscene_checkOriginalCutsceneScriptPos_8036F58(r10 = toolkit) -> r2, sets N/Z from r2 */
Next cutscene_checkOriginalCutsceneScriptPos_8036F58(void) {
    R2 = cutscene_checkOriginalCutsceneScriptPos();
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── cutscene_checkOriginalCutsceneScriptPos_8036F70 ── */
/* Compares the given script position with the cutscene state's saved
 * "original cutscene script position". When the two match, the cutscene is
 * playing the original script, and the result is the magic script value
 * CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1; otherwise the result is 0.
 *
 * Returns the result. Writes the loaded original script position to *posOut
 * and the result again to *flagOut. */
u32 check_original_cutscene_script_pos(u32 scriptPos, u32 *posOut, u32 *flagOut) {
    CutsceneState *cutsceneState = eToolkit.CutsceneStatePtr;
    u32 originalPos = cutsceneState->originalCutsceneScriptPos_40;

    u32 result;
    if (originalPos == scriptPos) {
        result = CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1;
    } else {
        result = 0;
    }

    *posOut = originalPos;
    *flagOut = result;
    return result;
}

/* cutscene_checkOriginalCutsceneScriptPos_8036F70:
 *   inputs:  script position to compare
 *   outputs: result, loaded original script position, result again,
 *            and the N/Z flags set from the result
 */
Next cutscene_checkOriginalCutsceneScriptPos_8036F70(void) {
    u32 posOut, flagOut;
    R0 = check_original_cutscene_script_pos(R0, &posOut, &flagOut);
    R2 = flagOut;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── TryCutsceneSkip ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_check_screen_fade(u32 *r1_out) {
    u32 result = screen_fade_active_flag();
    *r1_out = 1;
    return ((u32)result == (u32)1);
}

/* A cutscene can be skipped by pressing SELECT during a screen fade. */
static u32 cutscene_skip_test(void) {
    u32 fade_status;
    if (call_check_screen_fade(&fade_status)) {
        return 0;
    }

    u16 pressed = eToolkit.JoypadPtr->Pressed;
    return pressed & JOYPAD_SELECT;
}

Next TryCutsceneSkip(void) {
    u32 result = cutscene_skip_test();
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── SetCutsceneCameraScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
/* generated wrapper: camera_writeUnk03_14_80301b2 calls its typed function set_camera_shake_and_source directly (C values, no guest registers) */
static inline u32 call_camera_writeUnk03_14_80301b2_SetCutsceneCameraScript(u32 shakeEffectIndex, u32 positionSrcPtr) {
    Camera *result = set_camera_shake_and_source((u8)shakeEffectIndex, positionSrcPtr);
    return (u32)result;
}

/* SetCutsceneCameraScript: 08036F98-08036FAA THUMB, bn6f map_script_cutscene.s:2788
 * Stores the cutscene camera script pointer, clears the command-initialized timer,
 * then calls camera_writeUnk03_14_80301b2 with (0, cutscene camera info).
 * Returns the camera pointer the callee reports; the info block address is left as the second argument. */
u32 set_cutscene_camera_script(u32 script_ptr) {
    eCutsceneCameraInfo.CutsceneCameraScriptPtr = script_ptr;
    eCutsceneCameraInfo.Timer_CommandInitialized = 0;

    return call_camera_writeUnk03_14_80301b2_SetCutsceneCameraScript(0, A_eCutsceneCameraInfo);
}

/* SetCutsceneCameraScript(script ptr, toolkit kept) -> info block address, callee's camera pointer */
Next SetCutsceneCameraScript(void) {
    R2 = set_cutscene_camera_script(R0);
    RETURN_TO_CALLER();
}

/* ── cutsceneCamera_focusCameraOnPlayerMaybe_8036faa ── */
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);

/* Points the camera at the overworld player's coordinates. */
CameraFocus focus_camera_on_player(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    CameraFocus focus;

    focus.coords = (uintptr_t)&player->Coords;
    focus.camera = set_camera_shake_and_source(1, focus.coords); /* shake effect 1 */
    return focus;
}

/* Points the camera at the overworld player and returns the address of the coordinates it follows. */
u32 focus_camera_on_player_coords(void) {
    return focus_camera_on_player().coords;
}

Next cutsceneCamera_focusCameraOnPlayerMaybe_8036faa(void) {
    CameraFocus focus = focus_camera_on_player();
    R2 = (uintptr_t)focus.camera;
    RETURN_TO_CALLER();
}

/* ── RunCutsceneCameraCommand ── */
/* Calls a cutscene camera command handler through its jump-table address. The handler
 * takes the script pointer in r1, the command byte in r2 and the camera info in r5, and
 * leaves the advanced script pointer in r1, which is stored back into the camera info.
 * Returns the handler's r0. The handler may change r4-r7; the original restores them from
 * its stack, so they are saved before the call and written back after it.
 * register form: the handler is reached through a jump-table code address, and its r1
 * result and the r4-r7 it may clobber must be handled as guest registers, which typed C
 * cannot express. */
static u32 call_camera_command_handler(u32 handler, u32 script_ptr, u32 command, CutsceneCameraInfo *info) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = handler;
    R1 = script_ptr;
    R2 = command;
    R5 = (u32)(uintptr_t)info;
    GUEST_CALL_ADDR(handler);

    ST32((u32)(uintptr_t)info + oCutsceneCameraInfo_CutsceneCameraScriptPtr, R1);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return R0;
}

/* Reads the next command byte of the cutscene camera script, runs its handler and
 * returns the handler's result. */
static u32 run_cutscene_camera_command(void) {
    u8 *script_ptr = G(u8, eCutsceneCameraInfo.CutsceneCameraScriptPtr);
    u32 command = *script_ptr;
    /* Command bytes are already byte offsets (0x00, 0x04, ...) into the 4-byte jump table. */
    u32 handler = CutsceneCameraCommandJumptable[command / sizeof(*CutsceneCameraCommandJumptable)];
    return call_camera_command_handler(handler, (uintptr_t)script_ptr, command, &eCutsceneCameraInfo);
}

/* RunCutsceneCameraCommand: runs one command of the cutscene camera script. */
Next RunCutsceneCameraCommand(void) {
    R0 = run_cutscene_camera_command();
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_set_camera_pos ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_s16(u32 script_base, u32 offset);
typedef struct {
    u32 value;
    u32 script_ptr;
} call_ReadCutsceneCameraScriptSignedHalfword_result;
/* generated wrapper: ReadCutsceneCameraScriptSignedHalfword calls its typed function read_cutscene_camera_script_s16 directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptSignedHalfword_result call_ReadCutsceneCameraScriptSignedHalfword(
    u32 offset, u32 script_base) {
    u32 result = read_cutscene_camera_script_s16(script_base, offset);
    return (call_ReadCutsceneCameraScriptSignedHalfword_result){result, script_base};
}

/* Layout of the "set camera position" script command: byte offsets of its
 * three signed half-word operands, and the size of the whole command. */
enum {
    SET_CAMERA_POS_X_OFFSET = 1,
    SET_CAMERA_POS_Y_OFFSET = 3,
    SET_CAMERA_POS_Z_OFFSET = 5,
    SET_CAMERA_POS_COMMAND_SIZE = 7
};

/* Reads three signed half-word camera coordinates from the cutscene script
 * (each shifted into 20.12 fixed point) and stores them in the camera struct.
 * Returns the script pointer advanced past the command. */
static u32 set_camera_pos_from_script(u32 script_ptr) {
    /* Each read takes the operand's offset and the script position, and gives
     * back the coordinate along with the script position. */
    call_ReadCutsceneCameraScriptSignedHalfword_result x_read =
        call_ReadCutsceneCameraScriptSignedHalfword(SET_CAMERA_POS_X_OFFSET, script_ptr);
    u32 x_pos = x_read.value << 12;

    call_ReadCutsceneCameraScriptSignedHalfword_result y_read =
        call_ReadCutsceneCameraScriptSignedHalfword(SET_CAMERA_POS_Y_OFFSET, x_read.script_ptr);
    u32 y_pos = y_read.value << 12;

    call_ReadCutsceneCameraScriptSignedHalfword_result z_read =
        call_ReadCutsceneCameraScriptSignedHalfword(SET_CAMERA_POS_Z_OFFSET, y_read.script_ptr);
    u32 z_pos = z_read.value << 12;

    /* Look up the camera only after the reads, as the original does. */
    Camera *camera = eToolkit.CameraPtr;
    camera->X = x_pos;
    camera->Y = y_pos;
    camera->Z = z_pos;

    return z_read.script_ptr + SET_CAMERA_POS_COMMAND_SIZE;
}

/* CutsceneCameraCmd_set_camera_pos (0x08037030): r1 = script pointer, r10 = toolkit.
 * Returns r0 = 1 and r1 = advanced script pointer. */
Next CutsceneCameraCmd_set_camera_pos(void) {
    R1 = set_camera_pos_from_script(R1);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_simple_scroll ── */
/* Prototypes of the script readers. */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes);
u32 read_cutscene_camera_script_s16(u32 script_base, u32 offset);

/* Layout of the "simple scroll" script command, and the scale of its deltas. */
enum {
    SCRIPT_TICKS_OFFSET = 1,
    SCRIPT_DELTA_X_OFFSET = 3,
    SCRIPT_DELTA_Y_OFFSET = 5,
    SCRIPT_DELTA_Z_OFFSET = 7,
    SCRIPT_COMMAND_SIZE = 9,
    DELTA_TO_POSITION_SHIFT = 8 /* signed 8.8 delta to 16.16 camera position */
};

/* Add the signed 8.8 fixed-point delta at `delta_offset` in the script to one camera coordinate. */
static void scroll_axis(u32 *position, const u8 *script, u32 delta_offset) {
    u32 delta = read_cutscene_camera_script_s16((uintptr_t)script, delta_offset);
    *position += delta << DELTA_TO_POSITION_SHIFT;
}

/* Cutscene camera "simple scroll" command.
 *   - First tick: mark the command live and load its tick count from the script.
 *   - Every tick: add the script's X/Y/Z deltas to the camera position.
 *   - Count the timer down. When it reaches zero or below, clear the live flag
 *     and return the cursor past this command; otherwise return it unchanged. */
static const u8 *cutscene_camera_simple_scroll(const u8 *script, CutsceneCameraInfo *info) {
    /* Only the low byte of CommandInitialized is read and written. */
    u8 *initialized = (u8 *)&info->CommandInitialized;

    if (*initialized == 0) {
        *initialized = TRUE;
        info->Timer =
            read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(script + SCRIPT_TICKS_OFFSET);
    }

    Camera *camera = eToolkit.CameraPtr;
    scroll_axis(&camera->X, script, SCRIPT_DELTA_X_OFFSET);
    scroll_axis(&camera->Y, script, SCRIPT_DELTA_Y_OFFSET);
    scroll_axis(&camera->Z, script, SCRIPT_DELTA_Z_OFFSET);

    /* The sign test uses the full result, not the halfword that is stored. */
    s32 ticks_left = info->Timer - 1;
    info->Timer = ticks_left;

    if (ticks_left <= 0) {
        *initialized = FALSE;
        return script + SCRIPT_COMMAND_SIZE;
    }
    return script;
}

Next CutsceneCameraCmd_simple_scroll(void) {
    /* inputs: r1 r5 r10 lr
     * outputs: r0 r1
     * clobbers: nz c v r3 r6 lr
     * preserved: r2 */
    const u8 *next_script = cutscene_camera_simple_scroll(G(u8, R1), G(CutsceneCameraInfo, R5));
    R0 = 1;
    R1 = (u32)(uintptr_t)next_script;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_end ── */
/* CutsceneCameraCmd_end: 080370B4-080370B8 THUMB, bn6f map_script_cutscene.s:2973
 * Command handler with no work to do: always returns 0 in r0.
 * The original's MOVS also sets N/Z, but nz is a clobber, so callers do not rely on them. */
static u32 cutscene_camera_cmd_end(void) {
    return 0;
}

/* CutsceneCameraCmd_end(lr) -> r0 */
Next CutsceneCameraCmd_end(void) {
    R0 = cutscene_camera_cmd_end();
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_wait ── */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes);

enum {
    WAIT_DURATION_OFFSET = 1, /* the halfword duration follows the opcode */
    WAIT_CMD_BYTES = 3        /* opcode + halfword duration */
};

/* Cutscene camera "wait" command. On the first run of the command the wait
 * duration is read from the camera script into the timer; every run then
 * ticks the timer down. Once it underflows the command slot is reset and the
 * script cursor advances past the wait instruction.
 * Returns how many bytes the script cursor advances: 0 while still waiting. */
static u32 cutscene_camera_wait(const u8 *script, CutsceneCameraInfo *camera) {
    /* Only the low byte of CommandInitialized is read and written here. */
    u8 *initialized = (u8 *)&camera->CommandInitialized;

    if (*initialized == 0) {
        *initialized = TRUE;
        camera->Timer =
            read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(script + WAIT_DURATION_OFFSET);
    }

    /* The timer underflows on the run that finds it already at zero. */
    if (camera->Timer-- != 0) {
        return 0;
    }

    *initialized = 0;
    return WAIT_CMD_BYTES;
}

/* CutsceneCameraCmd_wait: script cursor and camera info in; returns 1 and the
 * new script cursor. */
Next CutsceneCameraCmd_wait(void) {
    u32 advance = cutscene_camera_wait(G(u8, R1), G(CutsceneCameraInfo, R5));
    R0 = 1;
    R1 += advance;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_init_shake_effect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset);
typedef struct {
    u32 result;
    u8 *script_base;
} call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_init_shake_effect;
/* generated wrapper: ReadCutsceneCameraScriptByte calls its typed function read_cutscene_camera_script_byte directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_init_shake_effect
call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_init_shake_effect(u32 offset, u8 *script_base) {
    u32 result = read_cutscene_camera_script_byte(script_base, offset);
    return (call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_init_shake_effect){result, script_base};
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

/* Layout of the "start camera shake" script command: the command byte, then two parameter bytes. */
enum {
    SHAKE_MAGNITUDE_OFFSET_CutsceneCameraCmd_init_shake_effect = 1,
    SHAKE_DURATION_OFFSET_CutsceneCameraCmd_init_shake_effect = 2,
    SHAKE_COMMAND_SIZE = 3
};

/* CutsceneCameraCmd_init_shake_effect: cutscene script command that starts a camera shake.
 * Reads the shake's magnitude and duration from the cutscene script, passes them to the shake setup,
 * and returns the script pointer advanced past this command. */
static u32 cutscene_cmd_init_shake_effect(u8 *script_ptr) {
    /* The duration is read first. */
    call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_init_shake_effect duration =
        call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_init_shake_effect(
            SHAKE_DURATION_OFFSET_CutsceneCameraCmd_init_shake_effect, script_ptr);

    /* The magnitude read continues from the script pointer the first read returned. */
    call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_init_shake_effect magnitude =
        call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_init_shake_effect(
            SHAKE_MAGNITUDE_OFFSET_CutsceneCameraCmd_init_shake_effect, duration.script_base);

    call_camera_initShakeEffect_80302a8(magnitude.result, duration.result);

    return (uintptr_t)script_ptr + SHAKE_COMMAND_SIZE;
}

/* CutsceneCameraCmd_init_shake_effect: takes the script pointer, returns 1 and the advanced pointer. */
Next CutsceneCameraCmd_init_shake_effect(void) {
    R1 = cutscene_cmd_init_shake_effect(G(u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_auto_scroll_to_player ── */
s32 cutscene_auto_scroll_delta(s32 coord_delta);
/* generated wrapper: CutsceneCamera_GetAutoScrollDeltaForCoord calls its typed function cutscene_auto_scroll_delta directly (C values, no guest registers) */
static inline u32 call_auto_scroll_delta_for_coord(u32 distance) {
    s32 result = cutscene_auto_scroll_delta((s32)distance);
    return ((u32)result);
}

/* Move one camera coordinate a single auto-scroll step toward the player's. */
static void scroll_camera_axis(u32 *camera_coord, const u32 *player_coord) {
    u32 coord = *camera_coord;
    u32 target = *player_coord;

    *camera_coord = coord + call_auto_scroll_delta_for_coord(target - coord);
}

/* Advance the camera one auto-scroll step toward the overworld player on all
 * three axes. Once the camera sits exactly on the player, clear the command's
 * wait fields and return the script cursor advanced by one; until then, return
 * it unchanged so the command stays active. */
static u32 run_auto_scroll_to_player(u32 script_cursor, Rec_run_auto_scroll_to_player_cmd_state *cmd_state) {
    Camera *camera = eToolkit.CameraPtr;
    OWPlayerObject *player = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;

    scroll_camera_axis(&camera->X, &player->X);
    scroll_camera_axis(&camera->Y, &player->Y);
    scroll_camera_axis(&camera->Z, &player->Z);

    if (camera->X != player->X || camera->Y != player->Y || camera->Z != player->Z) {
        return script_cursor;
    }

    cmd_state->unk_06 = 0;
    cmd_state->unk_04 = 0;
    return script_cursor + 1;
}

/* CutsceneCameraCmd_auto_scroll_to_player(r1 = script cursor, r5 = command state) -> r0 = 1, r1 = script cursor */
Next CutsceneCameraCmd_auto_scroll_to_player(void) {
    R1 = run_auto_scroll_to_player(R1, G(Rec_run_auto_scroll_to_player_cmd_state, R5));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCamera_GetAutoScrollDeltaForCoord ── */
/* CutsceneCamera_GetAutoScrollDeltaForCoord: 08037162-08037196 THUMB, bn6f map_script_cutscene.s:3112
 * Scales a signed camera coordinate delta into an auto-scroll step.
 * The step is |delta| >> 4, capped at 0x100000. If that capped step is below
 * 0x800, the raw magnitude is used instead. The sign of the input is restored
 * on the result. */
s32 cutscene_auto_scroll_delta(s32 coord_delta) {
    const u32 max_step = 0x10u << 16;     /* 0x100000 */
    const u32 small_step = max_step >> 9; /* 0x800 */
    bool moving_negative = coord_delta < 0;
    u32 distance = moving_negative ? 0u - coord_delta : coord_delta;
    u32 step = distance >> 4;

    if (step > max_step) {
        step = max_step;
    }
    if (step < small_step) {
        step = distance;
    }

    return moving_negative ? (0u - step) : step;
}

/* Returns the auto-scroll delta in r3 (r3 in, r3 out). */
Next CutsceneCamera_GetAutoScrollDeltaForCoord(void) {
    R3 = (u32)cutscene_auto_scroll_delta((s32)R3);
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_smooth_auto_scroll_to_pos ── */
u32 read_cutscene_camera_script_s16(u32 script_base, u32 offset);
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes);
void get_camera_xyz(u32 *out_x, u32 *out_y, u32 *out_z);
u32 set_camera_xyz(u32 camera_x, u32 camera_y, u32 camera_z);

/* Camera script command: glide the camera to a target position over a number of frames,
 * easing along a quarter sine wave. */

enum {
    TARGET_X_OFFSET = 1, /* command arguments, as byte offsets in the script */
    TARGET_Y_OFFSET = 3,
    TARGET_Z_OFFSET = 5,
    DURATION_OFFSET = 7,
    COMMAND_SIZE_CutsceneCameraCmd_smooth_auto_scroll_to_pos = 9,
    MAX_SCROLL_TIME = 0x4000,  /* the timer's full range */
    SINE_QUARTER_STEPS = 0x40, /* sine table index of a quarter wave */
    COMMAND_HANDLED = 1
};

typedef struct {
    u32 status;
    u32 script_address; /* moved past this command once the glide is finished */
    u32 command_initialized;
    u32 step_value;     /* sine factor, or the (non-positive) time left when finished */
    u32 addLhs, addRhs; /* operands of the last addition (C and V flags) */
    u32 nzValue;        /* value the N and Z flags describe */
} ScrollResult;

/* Snap the camera to the target and end the command. */
static ScrollResult finish_scroll(Rec_finish_scroll_camera *camera, u32 script_address) {
    ScrollResult result;

    set_camera_xyz(camera->NewX, camera->NewY, camera->NewZ);
    camera->CommandInitialized = FALSE;
    camera->Timer = 0;

    result.status = COMMAND_HANDLED;
    result.script_address =
        script_address +
        COMMAND_SIZE_CutsceneCameraCmd_smooth_auto_scroll_to_pos; /* skip past this command in the script */
    result.command_initialized = FALSE;
    result.step_value = 0;
    result.addLhs = script_address;
    result.addRhs = COMMAND_SIZE_CutsceneCameraCmd_smooth_auto_scroll_to_pos;
    result.nzValue = script_address + COMMAND_SIZE_CutsceneCameraCmd_smooth_auto_scroll_to_pos;
    return result;
}

/* One frame of the glide. */
static ScrollResult update_scroll(Rec_finish_scroll_camera *camera, u32 script_address, u32 command_initialized) {
    ScrollResult result;
    u32 timer = camera->Timer;
    u32 delta = camera->SmoothAutoScrollDelta;
    u32 timeLeft = timer - delta;
    u32 sine, oldX, offsetX, offsetY, offsetZ;

    if ((s32)timer <= (s32)delta) {
        result = finish_scroll(camera, script_address);
        result.step_value = timeLeft;
        return result;
    }
    camera->Timer = timeLeft;

    /* the timer counts down, so read the sine table backwards from its end using the timer's high part */
    sine = (s16)math_sinTable[SINE_QUARTER_STEPS - (timeLeft >> 8)];

    oldX = camera->OldX;
    offsetX = ((s32)(camera->NewX - oldX) >> 8) * sine;
    offsetY = ((s32)(camera->NewY - camera->OldY) >> 8) * sine;
    offsetZ = ((s32)(camera->NewZ - camera->OldZ) >> 8) * sine;

    set_camera_xyz(offsetX + oldX, offsetY + camera->OldY, offsetZ + camera->OldZ);

    result.status = COMMAND_HANDLED;
    result.script_address = script_address;
    result.command_initialized = command_initialized;
    result.step_value = sine;
    result.addLhs = offsetX;
    result.addRhs = oldX;
    result.nzValue = COMMAND_HANDLED;
    return result;
}

/* Read the duration and remember where the camera starts from. */
static void initialize_scroll(Rec_finish_scroll_camera *camera, const u8 *script) {
    u32 duration = read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(script + DURATION_OFFSET);
    BiosDivision division;
    u32 startX, startY, startZ;

    camera->Timer = duration;
    division = bios_divide(MAX_SCROLL_TIME, duration);
    camera->SmoothAutoScrollDelta = division.quotient;
    /* round the timer down so that the delta divides it */
    camera->Timer = MAX_SCROLL_TIME - division.remainder;

    get_camera_xyz(&startX, &startY, &startZ);
    camera->OldX = startX;
    camera->OldY = startY;
    camera->OldZ = startZ;
}

static ScrollResult smooth_auto_scroll(Rec_finish_scroll_camera *camera, const u8 *script) {
    u32 initialized = camera->CommandInitialized;
    u32 script_address = (uintptr_t)script;

    if (initialized != FALSE) {
        return update_scroll(camera, script_address, initialized);
    }

    camera->CommandInitialized = TRUE;

    /* target position, as 16.16 fixed point */
    camera->NewX = read_cutscene_camera_script_s16(script_address, TARGET_X_OFFSET) << 16;
    camera->NewY = read_cutscene_camera_script_s16(script_address, TARGET_Y_OFFSET) << 16;
    camera->NewZ = read_cutscene_camera_script_s16(script_address, TARGET_Z_OFFSET) << 16;

    initialize_scroll(camera, script);
    return update_scroll(camera, script_address, initialized);
}

/* Entry after the target has been read: the saved values of the interrupted command are in `frame`,
 * and the results are written back there for the frame pop to load. */
static ScrollResult initialize_from_pushed_frame(Rec_finish_scroll_camera *camera, const u8 *script,
                                                 Rec_initialize_from_pushed_frame_frame *frame) {
    ScrollResult result;

    initialize_scroll(camera, script);
    result = update_scroll(camera, frame->unk_04, frame->unk_08);

    frame->unk_00 = result.status;
    frame->unk_04 = result.script_address;
    frame->unk_08 = result.command_initialized;
    return result;
}

/* Entry for the last frame, with the same saved frame as above. */
static ScrollResult finish_from_pushed_frame(Rec_finish_scroll_camera *camera,
                                             Rec_finish_from_pushed_frame_frame *frame) {
    ScrollResult result = finish_scroll(camera, frame->unk_04);

    frame->unk_00 = result.status;
    frame->unk_04 = result.script_address;
    frame->unk_08 = result.command_initialized;
    return result;
}

Next CutsceneCameraCmd_smooth_auto_scroll_to_pos(void) {
    ScrollResult result = smooth_auto_scroll(G(Rec_finish_scroll_camera, R5), G(u8, R1));
    R0 = result.status, R1 = result.script_address, R2 = result.command_initialized;
    R4 = result.step_value, R7 = A_math_sinTable;
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

Next CutsceneCamera_InitializeSmoothAutoScroll(void) {
    ScrollResult result = initialize_from_pushed_frame(G(Rec_finish_scroll_camera, R5), G(u8, R1),
                                                       G(Rec_initialize_from_pushed_frame_frame, SP));
    R4 = result.step_value, R7 = A_math_sinTable;
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_POP_FRAME(1u << 0 | 1u << 1 | 1u << 2 | 1u << 3);
}

Next CutsceneCamera_UpdateSmoothAutoScroll(void) {
    ScrollResult result = update_scroll(G(Rec_finish_scroll_camera, R5), R1, R2);
    R0 = result.status, R1 = result.script_address, R2 = result.command_initialized;
    R4 = result.step_value, R7 = A_math_sinTable;
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_POP_FRAME(0);
}

Next CutsceneCamera_DoneSmoothAutoScroll(void) {
    ScrollResult result =
        finish_from_pushed_frame(G(Rec_finish_scroll_camera, R5), G(Rec_finish_from_pushed_frame_frame, SP));
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_POP_FRAME(1u << 0 | 1u << 1 | 1u << 2 | 1u << 3);
}

/* ── CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_s16(u32 script_base, u32 offset);
typedef struct {
    u32 result;
    u32 script_base;
} call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player;
/* generated wrapper: ReadCutsceneCameraScriptSignedHalfword calls its typed function read_cutscene_camera_script_s16 directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player
call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player(
    u32 offset, u32 script_base) {
    u32 result = read_cutscene_camera_script_s16(script_base, offset);
    return (
        call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player){
        result, script_base};
}

typedef struct {
    u32 r0;
    u32 r1;
} CameraCmdResult;

/* register form: the return address is pushed on the guest stack, where the
 * scroll routine this command branches into pops it. */
static void push_command_return_address(void) {
    SP -= 4;
    ST32(SP, LR);
}

/* register form: the command's r0-r3 are saved on the guest stack, where
 * CutsceneCamera_InitializeSmoothAutoScroll pops them. */
static void push_command_registers(u32 r0, u32 script, u32 r2, u32 r3) {
    SP -= 16;
    ST32(SP, r0);
    ST32(SP + 4, script);
    ST32(SP + 8, r2);
    ST32(SP + 12, r3);
}

/* register form: tail branch into a routine that pops the frame pushed above
 * and leaves the command's results in r0 and r1. */
static CameraCmdResult initialize_smooth_auto_scroll(void) {
    GUEST_CALL(CutsceneCamera_InitializeSmoothAutoScroll);
    return (CameraCmdResult){R0, R1};
}

/* register form: tail branch into a routine that takes the command's r0-r3,
 * pops the pushed return address and leaves its results in r0 and r1. */
static CameraCmdResult update_smooth_auto_scroll(u32 r0, u32 script, u32 r2, u32 r3) {
    R0 = r0;
    R1 = script;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(CutsceneCamera_UpdateSmoothAutoScroll);
    return (CameraCmdResult){R0, R1};
}

/* Cutscene camera command: smoothly scroll to a position given as an offset
 * from the overworld player. The target is set up on the first frame only. */
static CameraCmdResult scroll_to_pos_relative_to_player(u32 r0, u32 script, u32 r3, CutsceneCameraInfo *camera) {
    push_command_return_address();

    u32 initialized = LD8((uintptr_t)camera + oCutsceneCameraInfo_CommandInitialized);
    if (initialized != FALSE) {
        return update_smooth_auto_scroll(r0, script, initialized, r3);
    }

    push_command_registers(r0, script, initialized, r3);
    ST8((uintptr_t)camera + oCutsceneCameraInfo_CommandInitialized, TRUE);

    GameState *game_state = eToolkit.GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    /* The script holds signed X, Y, Z offsets at bytes 1, 3 and 5;
     * positions are 16.16 fixed point. */
    call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player
        offset;

    offset =
        call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player(
            1, script);
    camera->ScrollTargetX = (offset.result << 16) + player->X;

    offset =
        call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player(
            3, offset.script_base);
    camera->NewY = (offset.result << 16) + player->Y;

    offset =
        call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player(
            5, offset.script_base);
    camera->NewZ = (offset.result << 16) + player->Z;

    return initialize_smooth_auto_scroll();
}

/* (r0, r1 = script pointer, r3, r5 = camera info, r10 = toolkit) -> r0, r1 */
Next CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player(void) {
    CameraCmdResult result = scroll_to_pos_relative_to_player(R0, R1, R3, G(CutsceneCameraInfo, R5));
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_smooth_auto_scroll_to_soul_weapons_cursor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_scenario_effect_state_field_18(void);
/* generated wrapper: getField0x18OfScenarioEffectState2000780_81421e0 calls its typed function read_scenario_effect_state_field_18 directly (C values, no guest registers) */
static inline u32 call_getField0x18OfScenarioEffectState2000780_81421e0(void) {
    return read_scenario_effect_state_field_18();
}

typedef struct {
    u32 x, y, scratchA, scratchB, scratchC, scratchD;
} call_GetSoulWeaponCursorCameraCoords_result;
/* register form: generated wrapper: GetSoulWeaponCursorCameraCoords has no typed C interface yet */
static inline call_GetSoulWeaponCursorCameraCoords_result call_GetSoulWeaponCursorCameraCoords(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetSoulWeaponCursorCameraCoords);
    return (call_GetSoulWeaponCursorCameraCoords_result){R0, R1, R4, R5, R6, R7};
}

/* register form: builds the guest stack frame (push {lr}) that the shared
 * auto-scroll routines pop, and that the callees run below. */
static void push_return_address(u32 returnAddr) {
    SP -= 4;
    ST32(SP, returnAddr);
}

/* register form: push {r0-r3} onto the guest stack. */
static void push_script_regs(u32 r0, u32 r1, u32 r2, u32 r3) {
    SP -= 16;
    ST32(SP, r0);
    ST32(SP + 4, r1);
    ST32(SP + 8, r2);
    ST32(SP + 12, r3);
}

/* register form: drops the inner push {r0-r3} and branches to the shared setup
 * code with the script registers restored; it pops the remaining frame. */
static u32 start_auto_scroll(u32 r0, u32 r1, u32 r3, u32 player, u32 returnAddr) {
    SP += 16;
    R0 = r0;
    R1 = r1;
    R2 = 1;
    R3 = r3;
    R7 = player;
    GUEST_CALL(CutsceneCamera_InitializeSmoothAutoScroll);
    LR = returnAddr;
    return R0;
}

/* register form: branches to the shared finish code, which pops the saved
 * script registers and returns; r0-r2 hold the last values compared. */
static u32 finish_auto_scroll(u32 newZ, u32 oldZ, u32 initialized, u32 r3, u32 returnAddr) {
    R0 = newZ;
    R1 = oldZ;
    R2 = initialized;
    R3 = r3;
    GUEST_CALL(CutsceneCamera_DoneSmoothAutoScroll);
    LR = returnAddr;
    return R0;
}

/* register form: pop {r0-r3}, then branch to the shared per-frame scroll step. */
static u32 step_auto_scroll(u32 r0, u32 r1, u32 r2, u32 r3, u32 returnAddr) {
    SP += 16;
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(CutsceneCamera_UpdateSmoothAutoScroll);
    LR = returnAddr;
    return R0;
}

/* Cutscene camera command: glide the camera to the soul weapon cursor.
 * The first frame records the destination; later frames scroll until the
 * camera has reached it. Returns what the shared scroll routine leaves as
 * the command's result. */
static u32 smooth_scroll_to_soul_weapon_cursor(u32 scriptArgA, u32 scriptArgB, u32 scriptArgC,
                                               CutsceneCameraInfo *camera, u32 returnAddr) {
    u32 initialized;

    push_return_address(returnAddr);
    /* only the low byte of the flag is used */
    initialized = *(u8 *)&camera->CommandInitialized;

    if (initialized == FALSE) {
        GameState *gameState;
        OWPlayerObject *player;
        u32 cursorTiles;
        call_GetSoulWeaponCursorCameraCoords_result target;

        push_script_regs(scriptArgA, scriptArgB, initialized, scriptArgC);
        *(u8 *)&camera->CommandInitialized = 1;

        gameState = eToolkit.GameStatePtr;
        player = gameState->OverworldPlayerObjectPtr;

        push_script_regs(scriptArgA, scriptArgB, 1, scriptArgC);
        cursorTiles = call_getField0x18OfScenarioEffectState2000780_81421e0();
        target = call_GetSoulWeaponCursorCameraCoords(cursorTiles);

        /* destination: the cursor's X/Y, keeping the player's backed-up Z */
        camera->ScrollTargetX = target.x;
        camera->NewY = target.y;
        camera->NewZ = G(CutsceneCameraInfo, player)->CutsceneCameraBackupZ;

        return start_auto_scroll(scriptArgA, scriptArgB, scriptArgC, (uintptr_t)player, returnAddr);
    }

    push_script_regs(scriptArgA, scriptArgB, initialized, scriptArgC);

    if (camera->ScrollTargetX == camera->ScrollStartX && camera->NewY == camera->ScrollStartY) {
        u32 newZ = camera->NewZ;
        u32 oldZ = camera->ScrollStartZ;

        if (newZ == oldZ) {
            return finish_auto_scroll(newZ, oldZ, initialized, scriptArgC, returnAddr);
        }
    }

    return step_auto_scroll(scriptArgA, scriptArgB, initialized, scriptArgC, returnAddr);
}

Next CutsceneCameraCmd_smooth_auto_scroll_to_soul_weapons_cursor(void) {
    R0 = smooth_scroll_to_soul_weapon_cursor(R0, R1, R3, G(CutsceneCameraInfo, R5), LR);
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_smooth_auto_scroll_cmd_80372ec ── */
/* register form: the three continuations are tail branches that unwind the frame built
 * here (the saved lr, and for Initialize/Done also the saved r0-r3), and they take their
 * arguments and the live registers straight from this function. */
static void smooth_auto_scroll_cmd(void) {
    u32 camera = R5;

    SP -= 4;
    ST32(SP, LR);

    u32 initialized = LD8(camera + oCutsceneCameraInfo_CommandInitialized);

    /* save r0-r3; r2 holds the "initialized" flag at this point */
    SP -= 16;
    ST32(SP, R0);
    ST32(SP + 4, R1);
    ST32(SP + 8, initialized);
    ST32(SP + 12, R3);

    if (initialized == FALSE) {
        /* first frame: latch the scroll target from the cutscene parameter, then set up the scroll */
        ST8(camera + oCutsceneCameraInfo_CommandInitialized, TRUE);

        /* the original's second, temporary save of r0-r3 (leaves these words below sp) */
        ST32(SP - 16, R0);
        ST32(SP - 12, R1);
        ST32(SP - 8, TRUE);
        ST32(SP - 4, R3);

        u32 cutscene = LD32(A_eToolkit + oToolkit_CutsceneStatePtr);
        Rec_smooth_auto_scroll_cmd_param *param =
            G(Rec_smooth_auto_scroll_cmd_param, LD32(cutscene + oCutsceneState_CutsceneParam32));
        u32 targetX = LD32((u32)(uintptr_t)param + 0xC);
        u32 targetY = LD32((u32)(uintptr_t)param + 0x10);
        u32 targetZ = LD32((u32)(uintptr_t)param + 0x14);
        ST32(camera + oCutsceneCameraInfo_ScrollTargetX, targetX);
        ST32(camera + oCutsceneCameraInfo_NewY, targetY);
        ST32(camera + oCutsceneCameraInfo_NewZ, targetZ);

        R2 = TRUE;
        R7 = (u32)(uintptr_t)param;
        SET_FLAGS_CMP(TRUE, FALSE);
        GUEST_CALL(CutsceneCamera_InitializeSmoothAutoScroll);
        return;
    }

    /* later frames: has the camera reached the target on all three axes? */
    u32 target = LD32(camera + oCutsceneCameraInfo_ScrollTargetX);
    u32 current = LD32(camera + oCutsceneCameraInfo_ScrollStartX);
    if (target == current) {
        target = LD32(camera + oCutsceneCameraInfo_NewY);
        current = LD32(camera + oCutsceneCameraInfo_ScrollStartY);
        if (target == current) {
            target = LD32(camera + oCutsceneCameraInfo_NewZ);
            current = LD32(camera + oCutsceneCameraInfo_ScrollStartZ);
        }
    }

    R2 = initialized;
    SET_FLAGS_CMP(target, current);

    if (target == current) {
        /* arrived: Done takes over with the saved r0-r3 still on the stack */
        R0 = target;
        R1 = current;
        GUEST_CALL(CutsceneCamera_DoneSmoothAutoScroll);
    } else {
        /* still moving: drop the saved r0-r3 (registers already hold them) */
        SP += 16;
        GUEST_CALL(CutsceneCamera_UpdateSmoothAutoScroll);
    }
}

Next CutsceneCameraCmd_smooth_auto_scroll_cmd_80372ec(void) {
    smooth_auto_scroll_cmd();
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_run_text_script ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset);
typedef struct {
    u32 result;
    u8 *script_base;
} call_ReadCutsceneCameraScriptByte_result;
/* generated wrapper: ReadCutsceneCameraScriptByte calls its typed function read_cutscene_camera_script_byte directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptByte_result
call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_run_text_script(u32 offset, u8 *script_base) {
    u32 result = read_cutscene_camera_script_byte(script_base, offset);
    return (call_ReadCutsceneCameraScriptByte_result){result, script_base};
}

u32 read_script_word_ReadCutsceneCameraScriptWord(u32 offset, const u8 *base);
/* generated wrapper: ReadCutsceneCameraScriptWord calls its typed function read_script_word_ReadCutsceneCameraScriptWord directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptWord_CutsceneCameraCmd_run_text_script(u32 offset, const u8 *base) {
    return read_script_word_ReadCutsceneCameraScriptWord(offset, base);
}

/* generated wrapper: chatbox_runScript calls its typed function chatbox_runScript_impl directly (C values, no guest registers) */
static inline void call_chatbox_runScript_CutsceneCameraCmd_run_text_script(u32 archive, u32 script_idx) {
    chatbox_runScript_impl(G(u16, archive), script_idx);
}

/* Layout of the run-text-script camera command: where its operands are and how long it is. */
enum { SCRIPT_INDEX_OFFSET = 1, ARCHIVE_POINTER_OFFSET = 2, RUN_TEXT_SCRIPT_COMMAND_LENGTH = 6 };

/* Camera-script command: run a text script in the chatbox.
 * Reads a script index byte and an archive pointer word from the camera script,
 * runs that script, and returns the script position past this command. */
static u8 *cutscene_run_text_script_CutsceneCameraCmd_run_text_script(u8 *script_pos) {
    call_ReadCutsceneCameraScriptByte_result script_idx_read =
        call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_run_text_script(SCRIPT_INDEX_OFFSET, script_pos);
    u32 script_idx = script_idx_read.result;
    u32 archive = call_ReadCutsceneCameraScriptWord_CutsceneCameraCmd_run_text_script(ARCHIVE_POINTER_OFFSET,
                                                                                      script_idx_read.script_base);

    call_chatbox_runScript_CutsceneCameraCmd_run_text_script(archive, script_idx);
    return script_pos + RUN_TEXT_SCRIPT_COMMAND_LENGTH;
}

/* CutsceneCameraCmd_run_text_script: r1 = script position in, r1 = position past the command out,
 * r0 = 1. The return address is saved on entry and restored before returning. */
Next CutsceneCameraCmd_run_text_script(void) {
    u32 return_addr = LR;

    R1 = (u32)(uintptr_t)cutscene_run_text_script_CutsceneCameraCmd_run_text_script(G(u8, R1));
    R0 = 1;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_wait_chatbox ── */
u32 chatbox_mask_eFlags(u32 flag_mask);

enum { CAMERA_WAIT_CHATBOX_FLAG = 0x80 /* set while the chatbox is up */ };

/* Cutscene camera script command: hold the script here while the chatbox is up.
 * Once the chatbox is gone, step past this one-byte command.
 * Returns the new script position. */
static u32 cutscene_camera_wait_chatbox(u32 script) {
    if (chatbox_mask_eFlags(CAMERA_WAIT_CHATBOX_FLAG) != 0) {
        return script;
    }
    return script + 1;
}

/* CutsceneCameraCmd_wait_chatbox(r1 = script position) -> r0 = 1, r1 = new position. The flags
 * are those of the step past the command, or while waiting only N and Z of the result 1. */
Next CutsceneCameraCmd_wait_chatbox(void) {
    u32 script = R1;
    R1 = cutscene_camera_wait_chatbox(script);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    SET_FLAGS_ADD_IF(R1 != script, script, 1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_call_sub_8001B1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_script_word_ReadCutsceneCameraScriptWord(u32 offset, const u8 *base);
/* generated wrapper: ReadCutsceneCameraScriptWord calls its typed function read_script_word_ReadCutsceneCameraScriptWord directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptWord_CutsceneCameraCmd_call_sub_8001B1C(u32 offset, const u8 *base) {
    return read_script_word_ReadCutsceneCameraScriptWord(offset, base);
}

void load_gfx_anim(const Rec_load_gfx_anim_script *script);
/* generated wrapper: LoadGFXAnim calls its typed function load_gfx_anim directly (C values, no guest registers) */
static inline void call_LoadGFXAnim_CutsceneCameraCmd_call_sub_8001B1C(u32 script) {
    load_gfx_anim(G(Rec_load_gfx_anim_script, script));
}

enum {
    GFX_ANIM_CMD_SIZE = 5 /* command byte followed by a 32-bit GFX animation script pointer */
};

/* Reads the GFX animation script pointer that follows the command byte at the
 * camera script cursor, loads that animation, and returns the cursor stepped
 * past this command. */
static u32 run_cutscene_camera_cmd(const u8 *cursor) {
    u32 anim_script = call_ReadCutsceneCameraScriptWord_CutsceneCameraCmd_call_sub_8001B1C(1, cursor);
    call_LoadGFXAnim_CutsceneCameraCmd_call_sub_8001B1C(anim_script);
    return (uintptr_t)cursor + GFX_ANIM_CMD_SIZE;
}

/* CutsceneCameraCmd_call_sub_8001B1C (0803736A): r1 = script cursor -> r0 = 1, r1 = next command */
Next CutsceneCameraCmd_call_sub_8001B1C(void) {
    u32 return_lr = LR; /* the callees overwrite LR; the original pops it back from the stack */
    R1 = run_cutscene_camera_cmd(G(const u8, R1));
    R0 = 1;
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_call_sub_8001B6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset);
/* generated wrapper: ReadCutsceneCameraScriptByte calls its typed function read_cutscene_camera_script_byte directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptByte(u32 offset, u8 *script_base) {
    return read_cutscene_camera_script_byte(script_base, offset);
}

call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index);
/* generated wrapper: TerminateGFXAnim calls its typed function terminate_gfx_anim directly (C values, no guest registers) */
static inline void call_TerminateGFXAnim_CutsceneCameraCmd_call_sub_8001B6C(u32 anim_index) {
    terminate_gfx_anim(anim_index);
}

enum {
    STOP_GFX_ANIM_COMMAND_SIZE = 2 /* command byte followed by the animation index byte */
};

/* Camera script command that stops a graphics animation: reads the animation
 * index following the command byte, terminates that animation, and returns the
 * script position of the next command. */
static u32 skip_camera_script_command(u8 *script_ptr) {
    u32 anim_index = call_ReadCutsceneCameraScriptByte(1, script_ptr);
    call_TerminateGFXAnim_CutsceneCameraCmd_call_sub_8001B6C(anim_index);
    return (uintptr_t)script_ptr + STOP_GFX_ANIM_COMMAND_SIZE;
}

/* r1 = script pointer in, advanced pointer out; r0 = 1 on return (the original leaves it 1). */
Next CutsceneCameraCmd_call_sub_8001B6C(void) {
    R1 = skip_camera_script_command(G(u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_set_screen_fade ── */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

/* Layout of the set-screen-fade script command, in bytes from its start, and
 * the fade slot that the command uses. */
enum {
    FADE_ID_OFFSET = 1,
    FADE_TIMER_OFFSET = 2,
    SET_SCREEN_FADE_COMMAND_SIZE = 3,
    CUTSCENE_FADE_SLOT_OFFSET = 0,
};

/* Reads the fade timer and fade id of a set-screen-fade command and starts the
 * fade. The two middle parameters are only handed through to SetScreenFade.
 * Returns the script pointer advanced past the command. */
static u8 *cutscene_set_screen_fade_command(u8 *script) {
    u32 timer = read_cutscene_camera_script_byte(script, FADE_TIMER_OFFSET);
    u32 fade_id = read_cutscene_camera_script_byte(script, FADE_ID_OFFSET);

    set_screen_fade(fade_id, timer, CUTSCENE_FADE_SLOT_OFFSET);

    return script + SET_SCREEN_FADE_COMMAND_SIZE;
}

/* CutsceneCameraCmd_set_screen_fade: r1 = script pointer -> r0 = 1, r1 = r1 + 3 */
Next CutsceneCameraCmd_set_screen_fade(void) {
    R1 = (u32)(uintptr_t)cutscene_set_screen_fade_command(G(u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_wait_screen_fade ── */
u32 screen_fade_active_flag(void);

/* The largest s32 value: adding 1 to it overflows. */
#define LARGEST_SIGNED_WORD 0x7FFFFFFFu

enum {
    SCREEN_FADE_RUNNING = 1, /* the slot's active flag while the fade runs */
};

typedef struct {
    u32 result;     /* command result, 1 on both paths */
    u32 script_pos; /* camera script position after the command */
    bool carry;
    bool overflow;
} ScreenFadeWaitResult;

/* CutsceneCameraCmd_wait_screen_fade: 080373B6-080373CC THUMB, bn6f map_script_cutscene.s:3609 While a
 * screen fade is running, the camera script holds its position. Once the fade has finished, it moves
 * past this one-byte command. When advancing, all four come from the addition of 1 to the script
 * position. */
static ScreenFadeWaitResult cutscene_wait_screen_fade(u32 script_pos) {
    ScreenFadeWaitResult out;

    out.result = 1;

    if (screen_fade_active_flag() == SCREEN_FADE_RUNNING) {
        out.script_pos = script_pos;
        out.carry = true;
        out.overflow = false;
    } else {
        out.script_pos = script_pos + 1;
        out.carry = out.script_pos == 0; /* the addition wrapped around */
        out.overflow = script_pos == LARGEST_SIGNED_WORD;
    }
    return out;
}

Next CutsceneCameraCmd_wait_screen_fade(void) {
    ScreenFadeWaitResult res = cutscene_wait_screen_fade(R1);
    R0 = res.result;
    R1 = res.script_pos;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_set_event_flag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes);
/* generated wrapper: ReadCutsceneCameraScriptHalfword calls its typed function read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptHalfword_CutsceneCameraCmd_set_event_flag(u32 r0, u8 *r1) {
    return read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(G(u8, (u32)(uintptr_t)r1 + r0));
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_CutsceneCameraCmd_set_event_flag(u32 flag) {
    story_flag_set(flag);
}

enum {
    SET_EVENT_FLAG_CMD_SIZE = 3 /* opcode byte + 16-bit flag ID */
};

/* Cutscene camera command 0x40: read a halfword from the cutscene script and set
 * the event flag it names. Advances the script pointer past the command.
 * Returns the advanced script pointer. */
static u32 cutscene_camera_cmd_set_event_flag(u8 *script_ptr) {
    u32 flag_id = call_ReadCutsceneCameraScriptHalfword_CutsceneCameraCmd_set_event_flag(1, script_ptr);
    call_SetEventFlag_CutsceneCameraCmd_set_event_flag(flag_id);
    return (uintptr_t)script_ptr + SET_EVENT_FLAG_CMD_SIZE;
}

/* CutsceneCameraCmd_set_event_flag(r1 = script pointer) -> r0 = 1, r1 = advanced pointer.
 * The original restores lr from the stack on return, so lr is saved and put back
 * after the calls, which may overwrite it. */
Next CutsceneCameraCmd_set_event_flag(void) {
    u32 return_lr = LR;
    R1 = cutscene_camera_cmd_set_event_flag(G(u8, R1));
    R0 = 1;
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_clear_event_flag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes);
/* generated wrapper: ReadCutsceneCameraScriptHalfword calls its typed function read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptHalfword_CutsceneCameraCmd_clear_event_flag(u32 r0, u8 *r1) {
    return read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(G(u8, (u32)(uintptr_t)r1 + r0));
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag_CutsceneCameraCmd_clear_event_flag(u32 flag) {
    story_flag_clear(flag);
}

enum {
    FLAG_ID_OFFSET = 1,           /* the flag ID follows the opcode byte */
    CLEAR_EVENT_FLAG_CMD_SIZE = 3 /* opcode byte + 16-bit flag ID */
};

/* CutsceneCameraCmd_clear_event_flag: read the event flag ID from the cutscene camera
 * script, clear that flag, and return the script pointer advanced past the command. */
static u32 cutscene_camera_clear_event_flag(u8 *script_ptr) {
    u32 flag_id = call_ReadCutsceneCameraScriptHalfword_CutsceneCameraCmd_clear_event_flag(FLAG_ID_OFFSET, script_ptr);
    call_ClearEventFlag_CutsceneCameraCmd_clear_event_flag(flag_id);
    return (uintptr_t)script_ptr + CLEAR_EVENT_FLAG_CMD_SIZE;
}

/* CutsceneCameraCmd_clear_event_flag(r1 = script pointer) -> r0 = 1, r1 = advanced pointer */
Next CutsceneCameraCmd_clear_event_flag(void) {
    R1 = cutscene_camera_clear_event_flag(G(u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_sound_cmd_80373fc ── */
/* Layout of the camera script's sound command: opcode, cue index, cue argument. */
enum { SOUND_CMD_CUE_INDEX_OFFSET = 1, SOUND_CMD_CUE_ARG_OFFSET = 2, SOUND_CMD_SIZE = 3 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset);
typedef struct {
    u32 result;
    u8 *script_base;
} call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_sound_cmd_80373fc;
/* generated wrapper: ReadCutsceneCameraScriptByte calls its typed function read_cutscene_camera_script_byte directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_sound_cmd_80373fc
call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_sound_cmd_80373fc(u32 offset, u8 *script_base) {
    u32 result = read_cutscene_camera_script_byte(script_base, offset);
    return (call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_sound_cmd_80373fc){result, script_base};
}

u32 dispatch_cue(u32 cueIndex, u32 r1Arg, u32 r10Value);
/* generated wrapper: sound_dispatchCueHandler_800068A calls its typed function dispatch_cue directly (C values, no guest registers) */
static inline void call_sound_dispatchCueHandler_800068A_CutsceneCameraCmd_sound_cmd_80373fc(u32 cueIndex, u32 r1Arg) {
    dispatch_cue(cueIndex, r1Arg, A_eToolkit);
}

/* Cutscene camera sound command: reads the cue argument and cue index from
 * the script, plays that cue, and steps past the command.
 * Returns the advanced script pointer. */
static u32 cutscene_camera_sound_cmd(u8 *script) {
    call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_sound_cmd_80373fc arg_read =
        call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_sound_cmd_80373fc(SOUND_CMD_CUE_ARG_OFFSET, script);
    u32 cue_arg = arg_read.result;

    /* The second read uses the script pointer handed back by the first. */
    call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_sound_cmd_80373fc index_read =
        call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_sound_cmd_80373fc(SOUND_CMD_CUE_INDEX_OFFSET,
                                                                              arg_read.script_base);
    u32 cue_index = index_read.result;

    call_sound_dispatchCueHandler_800068A_CutsceneCameraCmd_sound_cmd_80373fc(cue_index, cue_arg);

    /* The script advances from its value on entry, not from anything a callee returns. */
    return (uintptr_t)script + SOUND_CMD_SIZE;
}

/* CutsceneCameraCmd_sound_cmd_80373fc (0x080373FC): r1 = script pointer -> r1 = next command, r0 = 1 */
Next CutsceneCameraCmd_sound_cmd_80373fc(void) {
    R1 = cutscene_camera_sound_cmd(G(u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_play_music ── */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes);
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);

enum {
    PLAY_MUSIC_COMMAND_SIZE_CutsceneCameraCmd_play_music = 3 /* opcode byte and 16-bit song id */
};

/* CutsceneCameraCmd_play_music: read the song id from the script's next halfword
 * and start that music. The extra music argument is handed on to PlayMusic.
 * Returns the script pointer advanced past this command. */
static u32 cutscene_camera_play_music(u8 *script_ptr, u32 music_arg) {
    u32 song = read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(script_ptr + 1);
    /* the values PlayMusic only hands back are not used here */
    play_music_PlayMusic(song, music_arg, (uintptr_t)script_ptr, music_arg, 0);
    return (uintptr_t)(script_ptr + PLAY_MUSIC_COMMAND_SIZE_CutsceneCameraCmd_play_music);
}

/* CutsceneCameraCmd_play_music: r1 = script pointer, r2 = argument passed to PlayMusic.
 * Returns r0 = 1, r1 = advanced script pointer. */
Next CutsceneCameraCmd_play_music(void) {
    R1 = cutscene_camera_play_music(G(u8, R1), R2);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_write_camera_field_03_14 ── */
/* Cutscene camera command: one opcode byte followed by a 4-byte script word. */
enum { CUTSCENE_CAMERA_FIELD_CMD_SIZE = 5 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_script_word_ReadCutsceneCameraScriptWord(u32 offset, const u8 *base);
/* generated wrapper: ReadCutsceneCameraScriptWord calls its typed function read_script_word_ReadCutsceneCameraScriptWord directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptWord(u32 offset, const u8 *base) {
    return read_script_word_ReadCutsceneCameraScriptWord(offset, base);
}

Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
/* generated wrapper: camera_writeUnk03_14_80301b2 calls its typed function set_camera_shake_and_source directly (C values, no guest registers) */
static inline void call_camera_writeUnk03_14_80301b2(u32 shakeEffectIndex, u32 positionSrcPtr) {
    set_camera_shake_and_source((u8)shakeEffectIndex, positionSrcPtr);
}

/* Writes the camera field from the script word that follows the command.
 * Reads one script word using script_arg as the argument, passes that word to
 * camera_writeUnk03_14_80301b2 (with 1 as its first argument), and returns
 * script_arg advanced past the whole command as the script's new position. */
static u32 write_camera_field_03_14(const u8 *script_arg) {
    u32 script_word = call_ReadCutsceneCameraScriptWord(1, script_arg);
    call_camera_writeUnk03_14_80301b2(1, script_word);
    return (uintptr_t)script_arg + CUTSCENE_CAMERA_FIELD_CMD_SIZE;
}

/* CutsceneCameraCmd_write_camera_field_03_14 (08037432):
 * inputs: r1 r10 lr; outputs: r0 r1. Returns r0 = 1 and r1 = r1 + 5. */
Next CutsceneCameraCmd_write_camera_field_03_14(void) {
    R1 = write_camera_field_03_14(G(const u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── ReadCutsceneCameraScriptByte ── */
/* ReadCutsceneCameraScriptByte: returns the byte at script_base + offset (zero-extended).
 * The original preserves r1-r3, so only r0 is written. */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset) {
    return script_base[offset];
}

/* ReadCutsceneCameraScriptByte(r0 = offset, r1 = script base) -> r0 */
Next ReadCutsceneCameraScriptByte(void) {
    R0 = read_cutscene_camera_script_byte(G(u8, R1), R0);
    RETURN_TO_CALLER();
}

/* ── ReadCutsceneCameraScriptSignedByte ── */
/* Read one signed byte from a cutscene camera script: script base + byte offset.
 * The byte is sign-extended to 32 bits, as the original's lsl/asr pair does. */
static s32 read_cutscene_camera_script_signed_byte(u8 *script_base, u32 offset) {
    u8 raw = script_base[offset];
    return (s8)raw;
}

/* ReadCutsceneCameraScriptSignedByte(r0 = offset, r1 = script base) -> r0 */
Next ReadCutsceneCameraScriptSignedByte(void) {
    R0 = (u32)read_cutscene_camera_script_signed_byte(G(u8, R1), R0);
    RETURN_TO_CALLER();
}

/* ── ReadCutsceneCameraScriptHalfword ── */
/* Read a little-endian halfword from a cutscene camera script.
 * `bytes` points at the current position in the script; it need not be
 * halfword-aligned, so the two bytes are read separately (low byte first). */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes) {
    u32 low_byte = bytes[0];
    u32 high_byte = bytes[1];
    return (high_byte << 8) | low_byte;
}

/* ReadCutsceneCameraScriptHalfword(r0 = offset, r1 = script base) -> r0
 * r1, r2 and r3 are preserved; the flags are clobbered and not returned. */
Next ReadCutsceneCameraScriptHalfword(void) {
    R0 = read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(G(u8, R1 + R0));
    RETURN_TO_CALLER();
}

/* ── ReadCutsceneCameraScriptSignedHalfword ── */
/* Read a signed little-endian immediate from the camera script. */
u32 read_cutscene_camera_script_s16(u32 script_base, u32 offset) {
    const volatile u8 *script = (const volatile u8 *)(uintptr_t)script_base;
    u8 high_byte = script[offset + 1];
    u8 low_byte = script[offset];
    return (s16)((high_byte << 8) | low_byte);
}

Next ReadCutsceneCameraScriptSignedHalfword(void) {
    R0 = read_cutscene_camera_script_s16(R1, R0);
    RETURN_TO_CALLER();
}

/* ── ReadCutsceneCameraScriptWord ── */
/* Read one 32-bit word from a cutscene camera script byte stream, at the given
 * offset from the script base. The word is stored little-endian and is put
 * together byte by byte, so it may start at any address. */
u32 read_script_word_ReadCutsceneCameraScriptWord(u32 offset, const u8 *base) {
    const Rec_read_script_word_ReadCutsceneCameraScriptWord_addr *word_bytes =
        (const Rec_read_script_word_ReadCutsceneCameraScriptWord_addr *)(base + offset);

    return word_bytes->unk_00 | (word_bytes->unk_01 << 8) | (word_bytes->unk_02 << 16) | (word_bytes->unk_03 << 24);
}

/* ReadCutsceneCameraScriptWord(r0 = offset, r1 = base) -> r0 = word */
Next ReadCutsceneCameraScriptWord(void) {
    R0 = read_script_word_ReadCutsceneCameraScriptWord(R0, G(const u8, R1));
    RETURN_TO_CALLER();
}
