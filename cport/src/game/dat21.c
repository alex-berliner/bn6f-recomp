/*
 * dat21.c: readable functions of bn6f dat21.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── chatbox_pollButtonsRunObjectScript_8081898 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 maskedFlags, chatboxFlags;
    bool z, n;
} call_chatbox_mask_eFlags2009F38_result;

/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    u32 scriptResult, scriptState, scriptData, scriptWork, scriptContext;
    bool c, v;
} call_chatbox_runScript_result;

/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R0, R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHATBOX_BUSY_FLAGS    0x80
#define PRESSED_R_BUTTON      0x100
#define PRESSED_ANY_BUT_R     0x2FF
#define CHAT_SCRIPT_ON_BUTTON 7

typedef struct {
    u32 mask;
    u32 pressed;
    u32 stayOpen;
} ChatInputResult;

/* Wait until the chatbox is free. R closes it, and any other button
 * starts the object's follow-up script. */
static ChatInputResult poll_chat_buttons(CutsceneState *object, u32 previousButtons) {
    call_chatbox_mask_eFlags2009F38_result flags =
        call_chatbox_mask_eFlags2009F38(CHATBOX_BUSY_FLAGS);

    if (!flags.z)
        return (ChatInputResult){ flags.chatboxFlags, previousButtons, 1 };

    u32 pressed = eToolkit.JoypadPtr->Pressed;
    if (pressed & PRESSED_R_BUTTON)
        return (ChatInputResult){ PRESSED_R_BUTTON, pressed, 0 };

    if (pressed & PRESSED_ANY_BUT_R) {
        call_chatbox_runScript_result script =
            call_chatbox_runScript(object->TextArchivePtr, CHAT_SCRIPT_ON_BUTTON);
        return (ChatInputResult){ script.scriptState, script.scriptData, 1 };
    }

    return (ChatInputResult){ PRESSED_ANY_BUT_R, pressed, 1 };
}

/* Z is set when R was pressed to close the chatbox. */
Next chatbox_pollButtonsRunObjectScript_8081898(void) {
    ChatInputResult result = poll_chat_buttons(G(CutsceneState, R5), R2);
    R1 = result.mask;
    R2 = result.pressed;
    SET_FLAGS_NZ(result.stayOpen);
    RETURN_TO_CALLER();
}

/* ── cutscene_storeTableEntry0Ptr_80818C8 ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

/* Fetch entry 0 of the 20-byte table and keep a pointer to it as the
 * cutscene's default script table. Returns the table lookup's details. */
static Indexed20ByteEntry store_table_entry0(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(0);
    cutscene->DefaultScriptTable = entry.entry_address;
    return entry;
}

/* cutscene_storeTableEntry0Ptr_80818C8(r5 = cutscene state) -> nz from 0; r1/r2 = table lookup's base and offset */
Next cutscene_storeTableEntry0Ptr_80818C8(void) {
    Indexed20ByteEntry entry = store_table_entry0(G(CutsceneState, R5));
    R1 = entry.table_base;
    R2 = entry.byte_offset;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutscene_storeTableEntry2Ptr_80822B8 ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

enum {
    DEFAULT_SCRIPT_TABLE_ENTRY = 2 /* entry of the 20-byte table used as the default script table */
};

/* Look up the cutscene's default script table and keep its address in the cutscene state.
 * The whole lookup result is returned, as callers also use the table base and byte offset. */
static Indexed20ByteEntry load_default_script_table(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(DEFAULT_SCRIPT_TABLE_ENTRY);

    cutscene->DefaultScriptTable = entry.entry_address;
    return entry;
}

/* cutscene_storeTableEntry2Ptr_80822B8(r5 = cutscene state) -> r1, r2 from the table lookup; Z set */
Next cutscene_storeTableEntry2Ptr_80822B8(void) {
    Indexed20ByteEntry entry = load_default_script_table(G(CutsceneState, R5));
    R1 = entry.table_base;
    R2 = entry.byte_offset;
    SET_FLAGS_NZ(0); /* the original ends with mov r0, #0 */
    RETURN_TO_CALLER();
}

/* ── cutscene_saveRealWorldPosFixed_80824C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void save_real_world_position(u32 x, u32 y, u32 z, u32 facing, u32 map_id);

/* Fixed values the original passes to the save. */
enum {
    FIXED_FACING = 4,
    FIXED_MAP_ID = 0x502 /* map id the game saves here; no name yet */
};

/* What the fixed save leaves for the adapter to write back. The typed callee does not change
 * y, z or facing, so they still hold the values they were given. restored_value is the caller's
 * value, which the original pops back after the call. flag_source is the value the final mov
 * sets the flags from. */
typedef struct {
    u32 y_after_call;
    u32 z_after_call;
    u32 facing_after_call;
    u32 restored_value;
    u32 flag_source;
} FixedCallResult;

/* Make one fixed call to save_real_world_position: x 0, y 0, z 0, facing FIXED_FACING,
 * map id FIXED_MAP_ID, toolkit = eToolkit. The caller's value is passed through
 * and returned for the adapter to put back. */
static FixedCallResult run_fixed_save_real_world_pos(u32 value_to_restore) {
    FixedCallResult result;
    u32 y = 0;
    u32 z = 0;
    u32 facing = FIXED_FACING;

    save_real_world_position(0, y, z, facing, FIXED_MAP_ID);

    result.y_after_call = y;
    result.z_after_call = z;
    result.facing_after_call = facing;
    result.restored_value = value_to_restore;
    result.flag_source = 0;
    return result;
}

/* cutscene_saveRealWorldPosFixed_80824C8() -> N/Z flags from 0 (Z set).
 * The adapter writes back the values the fixed save left in the output registers;
 * the restored value is written back, and the other preserved registers are untouched. */
Next cutscene_saveRealWorldPosFixed_80824C8(void) {
    FixedCallResult result = run_fixed_save_real_world_pos(R4);
    R1 = result.y_after_call;
    R2 = result.z_after_call;
    R3 = result.facing_after_call;
    R4 = result.restored_value;
    R0 = result.flag_source;
    SET_FLAGS_NZ(result.flag_source);
    RETURN_TO_CALLER();
}

/* ── cutsceneObject_setTableEntry3_8082D38 ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

enum { TABLE_ENTRY_INDEX = 3 };

typedef struct { u32 status; u32 table_base; u32 byte_offset; } SetTableEntryResult;

/* Point the object's default script table at entry 3 of the 20-byte table.
 * The status is always 0, which callers see as the Z flag set; the table base and
 * byte offset of the lookup are passed on as well. */
static SetTableEntryResult set_object_table_entry_3(CutsceneState *object) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(TABLE_ENTRY_INDEX);
    object->DefaultScriptTable = entry.entry_address;
    return (SetTableEntryResult){ 0, entry.table_base, entry.byte_offset };
}

/* cutsceneObject_setTableEntry3_8082D38(r5 = object) -> Z set; r1, r2 as left by the table lookup */
Next cutsceneObject_setTableEntry3_8082D38(void) {
    SetTableEntryResult result = set_object_table_entry_3(G(CutsceneState, R5));
    R0 = result.status;
    R1 = result.table_base;
    R2 = result.byte_offset;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── scene_resetForNewSceneAndReturn0_80834DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88(u32 entry_r4, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11, u32 entry_r12);
/* generated wrapper: scene_resetAllStateForNewScene_8005D88 calls its typed function reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88 directly (C values, no guest registers) */
static inline void call_scene_resetAllStateForNewScene_8005D88_sub_80834DC(u32 entry_r4, u32 entry_r6, u32 entry_r7, u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88(entry_r4, entry_r6, entry_r7, entry_r9, entry_r11, entry_r12);
}

/* Reset all scene state before entering a new scene. The caller's scene values
 * are handed on to the full reset unchanged. */
static void reset_for_new_scene(u32 forwarded_first, u32 forwarded_second, u32 forwarded_third,
                                u32 forwarded_fourth, u32 forwarded_fifth, u32 forwarded_sixth) {
    call_scene_resetAllStateForNewScene_8005D88_sub_80834DC(forwarded_first, forwarded_second, forwarded_third,
                                                            forwarded_fourth, forwarded_fifth, forwarded_sixth);
}

/* scene_resetForNewSceneAndReturn0_80834DC: 080834DC-080834E6 THUMB, bn6f dat21.s:3434.
 * Calls scene_resetAllStateForNewScene_8005D88 and returns to the caller. */
Next scene_resetForNewSceneAndReturn0_80834DC(void) {
    reset_for_new_scene(R4, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_8083C3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6; } call_SpawnOverworldMapObject_result;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result call_SpawnOverworldMapObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result){ R1, R2, R3, R4, R5, R6 };
}

/* Spawn a batch of overworld map objects: 8 of them when the controlling
 * object's type byte is 0x85, otherwise 11.  Each spawn gets its index in r4,
 * and the batch size is written to byte 5 of every object just spawned.
 * r1-r3 are left as the last spawn call leaves them. */
static void spawn_map_object_batch(void) {
    GameState *controller = eToolkit.GameStatePtr;
    s32 count = (controller->MapGroup == MAP_GROUP_OVERWORLD) ? 8 : 11;

    for (s32 index = 0; index < count; index++) {
        call_SpawnOverworldMapObject_result spawned =
            call_SpawnOverworldMapObject(4, 0, 0, 0, index);
        /* the callee returns the new object in r5 */
        ST8(spawned.r5 + 5, count);
    }
}

/* sub_8083C3C(r10 = toolkit) -> r1-r3 from the last spawn; r4-r6 preserved
 * (the original restores them from its stack frame) */
Next sub_8083C3C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    spawn_map_object_batch();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── scenario_setFlagFromReqBbsResult_8083C6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_sub_8083C6C;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_8083C6C call_TestEventFlagFromImmediate_sub_8083C6C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_8083C6C){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_reqBBS_81409E4_result;
/* register form: generated wrapper: reqBBS_81409E4 has no typed C interface yet */
static inline call_reqBBS_81409E4_result call_reqBBS_81409E4(void) {
    GUEST_CALL(reqBBS_81409E4);
    return (call_reqBBS_81409E4_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline void call_SetEventFlag_sub_8083C6C(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result_sub_8083C6C;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_8083C6C call_SetEventFlagFromImmediate_sub_8083C6C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_8083C6C){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* EVENT_4E9, split into the two immediates the flag routines take */
#define EVENT_4E9_HI_sub_8083C6C 0x04
#define EVENT_4E9_LO_sub_8083C6C 0xE9

/* Request ids handled here */
#define FIRST_REQUEST_ID 0x60
#define LAST_REQUEST_ID  0x68

/* Ask reqBBS_81409E4 for a request id. If it is in range and its event flag is
 * still clear, record its index in the scenario state block and set both that
 * flag and EVENT_4E9. Does nothing while EVENT_4E9 is already set. */
static void register_new_request(void) {
    Rec_register_new_request_scenarioState *scenarioState = G(Rec_register_new_request_scenarioState, scenarioStateBlockPtr_8083C38);

    /* Z is clear when the flag is set */
    if (!call_TestEventFlagFromImmediate_sub_8083C6C(EVENT_4E9_HI_sub_8083C6C, EVENT_4E9_LO_sub_8083C6C).z)
        return;

    /* Pick the table of event flags from byte 5 of the game state */
    GameState *gameState = eToolkit.GameStatePtr;
    u32 selector = gameState->MapNumber;
    u16 *flagTable;
    if (selector == 0)
        flagTable = byte_8083CD4;
    else if (selector == 1)
        flagTable = byte_8083CE0;
    else
        flagTable = byte_8083CF2;

    s32 requestId = call_reqBBS_81409E4().r0;
    if (requestId == 0 || requestId < FIRST_REQUEST_ID || requestId > LAST_REQUEST_ID)
        return;

    u32 requestIndex = requestId - FIRST_REQUEST_ID;
    scenarioState->unk_04 = requestIndex;

    u32 requestFlag = flagTable[requestIndex];
    if (!call_TestEventFlag(requestFlag).z)
        return;

    call_SetEventFlag_sub_8083C6C(requestFlag);
    call_SetEventFlagFromImmediate_sub_8083C6C(EVENT_4E9_HI_sub_8083C6C, EVENT_4E9_LO_sub_8083C6C);
}

/* scenario_setFlagFromReqBbsResult_8083C6C(r10 = toolkit); the output registers are left as the callees set them */
Next scenario_setFlagFromReqBbsResult_8083C6C(void) {
    register_new_request();
    RETURN_TO_CALLER();
}

/* ── cutsceneNavi_setScenarioState5A_8083D34 ── */
enum {
    NAVI_CUTSCENE_GAME_PROGRESS = 0x5A
};

static u32 set_cutscene_scenario_progress(GameState *state) {
    state->GameProgress = NAVI_CUTSCENE_GAME_PROGRESS;
    return 0;
}

Next cutsceneNavi_setScenarioState5A_8083D34(void) {
    u32 result = set_cutscene_scenario_progress(G(GameState, scenarioStateBlockPtr_8083C38));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── scenario_tickCountdown_8083D44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_8083D44;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8083D44 call_PlaySoundEffect_sub_8083D44(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8083D44){ R1, R2, R3, R4, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* scenario_tickCountdown_8083D44: tick the scenario countdowns and play the tick sound on every
 * 16th count. Returns r1 and the value the N/Z flags are set from. */
typedef struct {
    u32 r1;
    u32 flagResult;   /* 0 when the tick countdown expired, else 1 */
} SoundCountdownResult;

#define oScenarioState_TickCountdown  0x6   /* byte: main countdown; expires when it reaches 0 */
#define oScenarioState_ExtraCountdown 0xF   /* byte: secondary countdown, drained by 1 per tick */
#define SFX_TICK_BEAT                 0x12C

/* entry_r1 is r1 as the caller left it; the original only changes r1 on the
 * paths that do not expire. */
static SoundCountdownResult tick_scenario_countdown(u32 entry_r1, u32 r2) {
    Rec_tick_scenario_countdown_state *state = G(Rec_tick_scenario_countdown_state, scenarioStateBlockPtr_8083C38);
    SoundCountdownResult result = { entry_r1, 0 };

    /* Decrement the main countdown. The expiry test is on the full 32-bit
     * result, so a stored 0 (which becomes 0xFF) does not count as expired. */
    u32 before = state->unk_06;
    u32 after = before - 1;
    state->unk_06 = after;
    if (after == 0)
        return result;   /* expired: r1 unchanged, flags from 0 */

    /* Drain the secondary countdown if it is running. */
    u8 extra = state->unk_0F;
    if (extra != 0)
        state->unk_0F = extra - 1;

    /* Play the tick sound when the low nibble of the main countdown is 0xF.
     * The original sets r1 = 0xF before the call; the adapter provides that
     * value, so the callee sees it on entry. */
    result.flagResult = 1;
    if ((after & 0xF) != 0xF) {
        result.r1 = 0xF;
        return result;
    }
    call_PlaySoundEffect_result_sub_8083D44 sfx = call_PlaySoundEffect_sub_8083D44(SFX_TICK_BEAT, r2);
    result.r1 = sfx.r1;
    return result;
}

Next scenario_tickCountdown_8083D44(void) {
    u32 entry_r1 = R1;
    R1 = 0xF;   /* the original's `mov r1, #0xf` before the sound call */
    SoundCountdownResult r = tick_scenario_countdown(entry_r1, R2);
    R1 = r.r1;
    SET_FLAGS_NZ(r.flagResult);
    RETURN_TO_CALLER();
}

/* ── clear_8083D7C ── */
void zero_fill_by_word(u32 dest, u32 size);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

enum {
    FIRST_CLEARED_FLAG = 0x445,   /* EVENT_445 */
    LAST_CLEARED_FLAG  = 0x451,   /* EVENT_451 */
    CLEARED_FLAG_STEP  = 2,       /* only every other flag in the range is cleared */
    STATE_BLOCK_SIZE   = 0x20
};

/* Reset this scenario's state block and clear its seven progress flags
 * (EVENT_445, 447, 449, 44B, 44D, 44F, 451). Returns the flag byte of the last clear. */
static EventFlagByte clear_scenario_state(void) {
    u32 state_block = scenarioStateBlockPtr_8083C38;
    zero_fill_by_word(state_block, STATE_BLOCK_SIZE);

    EventFlagByte last_flag;
    u32 flag = FIRST_CLEARED_FLAG;
    do {
        /* event flags are numbered (group << 8) | index; the two are passed separately */
        last_flag = story_flag_clear_from_immediate(flag >> 8, flag & 0xFF);
        flag += CLEARED_FLAG_STEP;
    } while (flag <= LAST_CLEARED_FLAG);

    return last_flag;
}

/* clear_8083D7C() -> r0 = 0 and NZ from it; r1/r3 left by the last flag clear */
Next clear_8083D7C(void) {
    EventFlagByte last_flag = clear_scenario_state();
    R0 = 0;
    R1 = last_flag.mask;
    R3 = last_flag.address;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8083DC4 ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

void copy_packed_record(u32 dest);
/* generated wrapper: struct_copy_8084120 calls its typed function copy_packed_record directly (C values, no guest registers) */
static inline void call_struct_copy_8084120(u32 dest) {
    copy_packed_record(dest);
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00_sub_8083DC4(void) {
    set_event_flag_e17_b0_f7();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

void start_chatbox_dispatch_entry(void);
/* generated wrapper: chatbox_startDispatchEntry calls its typed function start_chatbox_dispatch_entry directly (C values, no guest registers) */
static inline void call_chatbox_startDispatchEntry(void) {
    start_chatbox_dispatch_entry();
}

/* Set event 4FB, load the first scenario state block and set the request BBS flag.
 * If event 4FE is set, also start the chatbox dispatch entry.
 * The bit mask and byte address looked up for event 4FE are handed out before
 * the chatbox starts, so whatever the chatbox start leaves there wins. */
static void apply_scenario_state_8083dc4(u32 *flag_mask_out, u32 *flag_address_out) {
    story_flag_set_from_immediate(EVENT_4FB >> 8, EVENT_4FB & 0xFF);

    u32 scenario_state_block = scenarioStateBlockPtr_8083C38;
    call_struct_copy_8084120(scenario_state_block);
    call_reqBBS_setFlag_e17b0f7_8140A00_sub_8083DC4();

    EventFlagByte chatbox_flag = story_flag_test_from_immediate(EVENT_4FE >> 8, EVENT_4FE & 0xFF);
    *flag_mask_out = chatbox_flag.mask;
    *flag_address_out = chatbox_flag.address;

    if ((chatbox_flag.value & chatbox_flag.mask) != 0)
        call_chatbox_startDispatchEntry();
}

/* Adapter: the flag test's mask and address go to the output registers; the
 * pointer passed in the caller's last register is restored afterwards. */
Next sub_8083DC4(void) {
    u32 saved_caller_arg = R5;
    apply_scenario_state_8083dc4(&R1, &R3);
    R5 = saved_caller_arg;
    RETURN_TO_CALLER();
}

/* ── cutscene_runIntroStateMachine_8083DF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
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

typedef struct { bool z, n; } call_owPlayer_isBusyOrCutsceneActive_809E462_result;
/* register form: generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 has no typed C interface yet */
static inline call_owPlayer_isBusyOrCutsceneActive_809E462_result call_owPlayer_isBusyOrCutsceneActive_809E462(void) {
    GUEST_CALL(owPlayer_isBusyOrCutsceneActive_809E462);
    return (call_owPlayer_isBusyOrCutsceneActive_809E462_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1; } call_struct_copy_80840C4_result;
u32 copy_record_to_staging(BattleObject *src);
/* register form: generated wrapper: struct_copy_80840C4 runs its typed function copy_record_to_staging directly (the adapter's statements, no GUEST_CALL) */
static inline call_struct_copy_80840C4_result call_struct_copy_80840C4(u32 r5) {
    R5 = r5;
    R1 = copy_record_to_staging(G(BattleObject, R5));
    return (call_struct_copy_80840C4_result){ R1 };
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlagFromImmediate_result_cutscene_runIntroStateMachine_8083DF0;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_cutscene_runIntroStateMachine_8083DF0 call_TestEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_cutscene_runIntroStateMachine_8083DF0){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void load_object_table_values(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object);
/* generated wrapper: battleObject_loadKindTableValues_80842D8 calls its typed function load_object_table_values directly (C values, no guest registers) */
static inline void call_sub_80842D8(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object) {
    load_object_table_values(object);
}

typedef struct { u32 r2, r4, r7; } call_sub_8084180_result;
void pick_bbs_choice(Rec_lookup_object_table_byte_object *state);
/* register form: generated wrapper: ow_pickNonRepeatingRandomChoice_8084180 runs its typed function pick_bbs_choice directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8084180_result call_sub_8084180(u32 r5) {
    R5 = r5;
    pick_bbs_choice(G(Rec_lookup_object_table_byte_object, R5));
    return (call_sub_8084180_result){ R2, R4, R7 };
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
}

typedef struct { u32 r2, r3, r4, r5, r8, r9, r10, r11, r12; } call_sub_8083F80_result;
/* register form: generated wrapper: chatbox_tickRunnerSetupAndCallback_8083F80 has no typed C interface yet */
static inline call_sub_8083F80_result call_sub_8083F80(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(chatbox_tickRunnerSetupAndCallback_8083F80);
    return (call_sub_8083F80_result){ R2, R3, R4, R5, R8, R9, R10, R11, R12 };
}

void step_staged_gfx_anim(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *obj);
/* generated wrapper: load_gfx_anim_8083FC0 calls its typed function step_staged_gfx_anim directly (C values, no guest registers) */
static inline void call_load_gfx_anim_8083FC0(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *obj) {
    step_staged_gfx_anim(obj);
}

typedef struct { u32 r2, r3, r4, r5; } call_sub_8084214_result;
u32 place_object_next_to_player(Rec_place_object_next_to_player_object *object);
/* register form: generated wrapper: ow_placeObjectNextToPlayer_8084214 runs its typed function place_object_next_to_player directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8084214_result call_sub_8084214(u32 r5) {
    R5 = r5;
    R3 = place_object_next_to_player(G(Rec_place_object_next_to_player_object, R5));
    return (call_sub_8084214_result){ R2, R3, R4, R5 };
}

typedef struct { u32 r2, r3, r5; } call_sub_8084080_result;
/* register form: generated wrapper: sub_8084080 has no typed C interface yet */
static inline call_sub_8084080_result call_sub_8084080(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sub_8084080);
    return (call_sub_8084080_result){ R2, R3, R5 };
}

void step_gfx_anim_load_gfx_anim_8083FFC(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *state);
/* generated wrapper: load_gfx_anim_8083FFC calls its typed function step_gfx_anim_load_gfx_anim_8083FFC directly (C values, no guest registers) */
static inline void call_load_gfx_anim_8083FFC(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *state) {
    step_gfx_anim_load_gfx_anim_8083FFC(state);
}

void load_two_gfx_anims(void);
/* generated wrapper: load_gfx_anim_8084068 calls its typed function load_two_gfx_anims directly (C values, no guest registers) */
static inline void call_load_gfx_anim_8084068(void) {
    load_two_gfx_anims();
}

typedef struct { u32 r1, r3; } call_reqBBS_clearFlag_8140A0C_result;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result call_reqBBS_clearFlag_8140A0C(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result){ R1, R3 };
}

/* Event flags are passed to the flag functions as (r0 = group, r1 = index). */
#define FLAG_GROUP_04 0x04
#define FLAG_GROUP_17 0x17

enum {
    /* group 0x04 */
    INTRO_FLAG_4E9 = 0xE9,
    INTRO_FLAG_4EB = 0xEB,      /* set: end the intro right away */
    INTRO_FLAG_4FB = 0xFB,
    INTRO_FLAG_4FD = 0xFD,      /* intro is held up by another cutscene or a busy player */
    INTRO_FLAG_4FF = 0xFF,
    /* group 0x17 */
    INTRO_FLAG_1700 = 0x00,
    INTRO_FLAG_PET_DISABLED = 0x07,
    INTRO_FLAG_1739 = 0x39
};

/* Fields of the intro scene's state block. */
enum {
    INTRO_STATE = 0x00,         /* u8: current step */
    INTRO_BYTE_01 = 0x01,
    INTRO_BYTE_02 = 0x02,
    INTRO_BYTE_03 = 0x03,
    INTRO_BYTE_07 = 0x07,
    INTRO_BYTE_08 = 0x08,
    INTRO_TIMER_12 = 0x12,      /* u16 */
    INTRO_TIMER_14 = 0x14,      /* u16 */
    INTRO_TIMER_16 = 0x16       /* u16 */
};

/* Count a halfword timer down by one; returns nonzero while it has not reached zero. */
static u32 tick_intro_timer(u16 *timer_addr) {
    u32 time_left = *timer_addr - 1;

    *timer_addr = time_left;
    return time_left;
}

/* True while another cutscene script is running or the overworld player is busy. */
static bool is_intro_blocked(void) {
    bool idle;

    idle = call_cutscene_checkOriginalCutsceneScriptPos_8036F40().z;
    if (!idle)
        return true;

    idle = call_cutscene_checkOriginalCutsceneScriptPos_8036F58().z;
    if (!idle)
        return true;

    idle = call_owPlayer_isBusyOrCutsceneActive_809E462().z;
    return !idle;
}

/* Run one frame of the intro's steps. Steps fall through into the next one as soon
 * as they finish. Returns false once the intro should be torn down. */
static bool step_intro(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *scene, u32 r7) {
    u32 state;

    if (!call_TestEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4EB).z)
        return false;

    state = scene->unk_00;

    /* step 0: set up */
    if (state == 0) {
        call_sub_80842D8(scene);
        r7 = call_sub_8084180((uintptr_t)scene).r7;
        state++;
        scene->unk_00 = state;
        call_reqBBS_setFlag_e17b0f7_8140A00();
    }

    /* step 1: first animation, until timer 16 runs out */
    if (state <= 1) {
        u32 time_left = scene->unk_14;

        if (time_left != 0) {
            time_left--;
            scene->unk_14 = time_left;
            if (time_left != 0)
                call_sub_8083F80(time_left, (uintptr_t)scene, r7);
        }

        if (tick_intro_timer(&scene->unk_16) != 0) {
            call_load_gfx_anim_8083FC0(scene);
            return true;
        }
        state++;
        scene->unk_00 = state;
        scene->unk_02 = 0;
    }

    /* step 2: disable the PET and start a 90-frame wait */
    if (state <= 2) {
        call_SetEventFlagFromImmediate(FLAG_GROUP_17, INTRO_FLAG_PET_DISABLED);
        call_SetEventFlagFromImmediate(FLAG_GROUP_17, INTRO_FLAG_1739);
        call_SetEventFlagFromImmediate(FLAG_GROUP_04, INTRO_FLAG_4FF);
        scene->unk_14 = 90;
        scene->unk_08 = 0;
        call_sub_8084214((uintptr_t)scene);
        state++;
        scene->unk_00 = state;
    }

    /* step 3: wait on timer 14 */
    if (state <= 3) {
        if (tick_intro_timer(&scene->unk_14) != 0) {
            call_sub_8084080(scene);
            return true;
        }
        /* the state is not advanced here; step 4 does it */
    }

    /* step 4: start the 40-frame closing animation */
    if (state <= 4) {
        scene->unk_12 = 40;
        scene->unk_07 = 4;
        state++;
        scene->unk_00 = state;
        scene->unk_01 = 0;
        scene->unk_08 = 2;
    }

    /* step 5: closing animation */
    if (tick_intro_timer(&scene->unk_12) != 0) {
        call_load_gfx_anim_8083FFC(scene);
        return true;
    }
    return false;
}

/* Reset the scene's state and release everything the intro held. */
static void end_intro(Rec_end_intro_scene *scene) {
    call_load_gfx_anim_8084068();
    scene->unk_08 = 2;
    scene->unk_00 = 0;
    scene->unk_01 = 0;
    scene->unk_02 = 0;
    scene->unk_03 = 0;
    scene->unk_07 = 0;
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_17, INTRO_FLAG_PET_DISABLED);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_17, INTRO_FLAG_1739);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4E9);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4EB);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_17, INTRO_FLAG_1700);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4FB);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4FF);
    call_reqBBS_clearFlag_8140A0C();
}

/* Per-frame update of the intro cutscene. Returns 1 while it is still going, 0 when done. */
static u32 run_intro_state_machine(u32 r7) {
    u32 scene = scenarioStateBlockPtr_8083C38;

    /* hold the intro until the game is free to run it */
    if (is_intro_blocked()) {
        call_struct_copy_80840C4(scene);
        call_SetEventFlagFromImmediate(FLAG_GROUP_04, INTRO_FLAG_4FD);
        return 1;
    }
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4FD);

    if (step_intro(G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, scene), r7)) {
        call_struct_copy_80840C4(scene);
        return 1;
    }

    end_intro(G(Rec_end_intro_scene, scene));
    return 0;
}

/* cutscene_runIntroStateMachine_8083DF0(r7) -> nz: Z set once the intro has ended */
Next cutscene_runIntroStateMachine_8083DF0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    u32 running = run_intro_state_machine(saved_r7);
    SET_FLAGS_NZ(running);
    R0 = running;
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── cutscene_resetScenarioStateAndFlags_8083F34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r7, r8, r9, r10, r11, r12; } call_run_eStruct200a6a0_Callback_8002484_result;
/* register form: generated wrapper: run_eStruct200a6a0_Callback_8002484 has no typed C interface yet */
static inline call_run_eStruct200a6a0_Callback_8002484_result call_run_eStruct200a6a0_Callback_8002484(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(run_eStruct200a6a0_Callback_8002484);
    return (call_run_eStruct200a6a0_Callback_8002484_result){ R4, R5, R7, R8, R9, R10, R11, R12 };
}

void load_two_gfx_anims(void);
/* generated wrapper: load_gfx_anim_8084068 calls its typed function load_two_gfx_anims directly (C values, no guest registers) */
static inline void call_load_gfx_anim_8084068_sub_8083F34(void) {
    load_two_gfx_anims();
}

/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_sub_8083F34(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r1, r3; } call_reqBBS_clearFlag_8140A0C_result_sub_8083F34;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result_sub_8083F34 call_reqBBS_clearFlag_8140A0C_sub_8083F34(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result_sub_8083F34){ R1, R3 };
}

/* Event flags cleared when this state is reset (movflag splits them into r0 = high byte, r1 = low byte). */
#define EVENT_PET_DISABLED_HI 0x17
#define EVENT_PET_DISABLED_LO 0x07
#define EVENT_4E9_HI          0x04
#define EVENT_4E9_LO          0xE9
#define EVENT_4EB_HI          0x04
#define EVENT_4EB_LO          0xEB
#define EVENT_4FB_HI          0x04
#define EVENT_4FB_LO          0xFB

/* Byte fields of the state struct pointed to by scenarioStateBlockPtr_8083C38 */
#define STATE_MODE      0   /* main state */
#define STATE_SUBMODE   1
#define STATE_FIELD_2   2
#define STATE_FIELD_3   3
#define STATE_FIELD_7   7
#define STATE_FIELD_8   8

/* Reset the state struct after running its callback and reloading graphics,
 * then clear the PET-disabled and related event flags and the BBS request flag. */
static void reset_state_8083F34(u32 r4, u32 r6, u32 r7) {
    Rec_reset_state_8083F34_state *state = G(Rec_reset_state_8083F34_state, scenarioStateBlockPtr_8083C38);

    call_run_eStruct200a6a0_Callback_8002484(r4, r6, r7);
    call_load_gfx_anim_8084068_sub_8083F34();

    state->unk_08 = 2;
    state->unk_00 = 0;
    state->unk_01 = 0;
    state->unk_02 = 0;
    state->unk_03 = 0;
    state->unk_07 = 0;

    call_ClearEventFlagFromImmediate_sub_8083F34(EVENT_PET_DISABLED_HI, EVENT_PET_DISABLED_LO);
    call_ClearEventFlagFromImmediate_sub_8083F34(EVENT_4E9_HI, EVENT_4E9_LO);
    call_ClearEventFlagFromImmediate_sub_8083F34(EVENT_4EB_HI, EVENT_4EB_LO);
    call_ClearEventFlagFromImmediate_sub_8083F34(EVENT_4FB_HI, EVENT_4FB_LO);
    call_reqBBS_clearFlag_8140A0C_sub_8083F34();
}

/* cutscene_resetScenarioStateAndFlags_8083F34(r4, r6, r7 passed through to the callback); ends with mov r0, #0 setting N/Z */
Next cutscene_resetScenarioStateAndFlags_8083F34(void) {
    reset_state_8083F34(R4, R6, R7);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── chatbox_tickRunnerSetupAndCallback_8083F80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratchA, scratchB, scratchC, scratchD; } call_Initialize_eStruct200a6a0_result;
/* register form: generated wrapper: Initialize_eStruct200a6a0 has no typed C interface yet */
static inline call_Initialize_eStruct200a6a0_result call_Initialize_eStruct200a6a0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(Initialize_eStruct200a6a0);
    return (call_Initialize_eStruct200a6a0_result){ R2, R3, R4, R5 };
}

typedef struct { u32 scratchA, scratchB, scratchC, scratchD, scratchE, scratchF, scratchG, scratchH; } call_run_eStruct200a6a0_Callback_8002484_result_sub_8083F80;
/* register form: generated wrapper: run_eStruct200a6a0_Callback_8002484 has no typed C interface yet */
static inline call_run_eStruct200a6a0_Callback_8002484_result_sub_8083F80 call_run_eStruct200a6a0_Callback_8002484_sub_8083F80(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(run_eStruct200a6a0_Callback_8002484);
    return (call_run_eStruct200a6a0_Callback_8002484_result_sub_8083F80){ R2, R3, R5, R8, R9, R10, R11, R12 };
}

/* Two-step sequence: first set up the eStruct200a6a0 runner with the chatbox
 * handlers, then on a later call run its callback once `counter` has dropped
 * to 1 or below, and start over.
 * `state` is the step state object: byte 1 holds the step
 * (0 = set up the chatbox runner, 1 = waiting to run it); the object has no
 * known struct type, so it is viewed as a byte array.
 * `callbackArg` is only passed through to the callback; the callback leaves it
 * untouched, so it is returned unchanged for the caller to keep. */
u32 update_chatbox_runner(s32 counter, u8 *state, u32 callbackArg) {
    u32 step = state[1];

    if (step == 0) {
        call_Initialize_eStruct200a6a0(A_chatbox_dispatchTable_804C058 + 1,
                                       A_chatbox_clearEventAndRenderFlag_804C074 + 1, 0);
        state[1] = step + 1;
    } else if (counter <= 1) {
        call_run_eStruct200a6a0_Callback_8002484_sub_8083F80(step, counter, callbackArg);
        state[1] = 0;
    }
    return callbackArg;
}

/* chatbox_tickRunnerSetupAndCallback_8083F80(r0 = counter, r5 = state object, r7 = passed to the callback) -> r7 */
Next chatbox_tickRunnerSetupAndCallback_8083F80(void) {
    u32 savedR4 = R4, savedR6 = R6;  /* the calls load these; the caller keeps them */
    R7 = update_chatbox_runner((s32)R0, G(u8, R5), R7);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── chatbox_startDispatchEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_Initialize_eStruct200a6a0_result_chatbox_startDispatchEntry;
/* register form: generated wrapper: Initialize_eStruct200a6a0 has no typed C interface yet */
static inline call_Initialize_eStruct200a6a0_result_chatbox_startDispatchEntry call_Initialize_eStruct200a6a0_chatbox_startDispatchEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(Initialize_eStruct200a6a0);
    return (call_Initialize_eStruct200a6a0_result_chatbox_startDispatchEntry){ R1, R2, R3 };
}

/* Set up the eStruct200a6a0 state that starts the chatbox, using the chatbox
 * dispatch table and its companion routine. The third argument is 0.
 * The r1-r3 results that callers read are the ones the initializer leaves behind. */
void start_chatbox_dispatch_entry(void) {
    /* both literals carry the +1 (Thumb bit), as in the original's literal pool */
    call_Initialize_eStruct200a6a0_chatbox_startDispatchEntry(A_chatbox_dispatchTable_804C058 + 1,
                                   A_chatbox_clearEventAndRenderFlag_804C074 + 1,
                                   0);
}

/* chatbox_startDispatchEntry() -> r1, r2, r3 (as left by Initialize_eStruct200a6a0) */
Next chatbox_startDispatchEntry(void) {
    start_chatbox_dispatch_entry();
    RETURN_TO_CALLER();
}

/* ── load_gfx_anim_8083FC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_value_div5(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object);
/* generated wrapper: uses_svc_8084308 calls its typed function store_value_div5 directly (C values, no guest registers) */
static inline void call_uses_svc_8084308(u32 object) {
    store_value_div5(G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, object));
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnim_result;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result call_LoadGFXAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Object fields used by this animation routine (byte offsets into the object at r5). */
#define ANIM_INIT_DONE   0x02   /* 0 until the one-time setup has run */
#define ANIM_STAGE       0x07   /* index into the two animation tables (0..5) */
#define ANIM_TIMER       0x10   /* frames left until the next stage loads */
#define ANIM_LAST_STAGE  5

/* Per-frame step of a staged graphics animation.
 * On the first call (init flag clear) it runs the one-time setup in uses_svc_8084308.
 * Each frame it counts the timer down. When the timer reaches zero it loads the current
 * stage's two GFX animations, clears the init flag, and advances the stage up to 5. */
void step_staged_gfx_anim(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *obj) {
    u8 initDone = obj->unk_02;
    if (initDone == 0) {
        call_uses_svc_8084308((u32)(uintptr_t)obj);
        obj->unk_02 = initDone + 1;
    }

    u8 timer = (u32)obj->unk_10 - 1;
    obj->unk_10 = timer;
    if (timer != 0)
        return;

    u32 stage = obj->unk_07;
    call_LoadGFXAnim(gfxAnimStagePtrsA_8084040[stage]);
    call_LoadGFXAnim(gfxAnimStagePtrsB_8084054[stage]);
    obj->unk_02 = 0;

    if (stage < ANIM_LAST_STAGE)
        obj->unk_07 = stage + 1;
}

/* load_gfx_anim_8083FC0(r5 = object); r2/r3/r8-r12 are whatever the callees left */
Next load_gfx_anim_8083FC0(void) {
    step_staged_gfx_anim(G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, R5));
    RETURN_TO_CALLER();
}

/* ── load_gfx_anim_8083FFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnim_result_load_gfx_anim_8083FFC;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result_load_gfx_anim_8083FFC call_LoadGFXAnim_load_gfx_anim_8083FFC(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result_load_gfx_anim_8083FFC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Fields of the state block in r5 */
#define STATE_TIMER_STARTED 0x01 /* 0 until the step delay has been armed */
#define STATE_STEP          0x07 /* animation step, counts down to 0 */
#define STATE_STEP_DELAY    0x10 /* calls left before the step is shown */

#define STEP_DELAY_FRAMES 5

/* After a delay of STEP_DELAY_FRAMES calls, load the current step's pair of
 * graphics animations and move on to the next lower step (stays at step 0). */
void step_gfx_anim_load_gfx_anim_8083FFC(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *state) {
    u32 started = state->unk_01;
    if (started == 0) {
        state->unk_10 = STEP_DELAY_FRAMES;
        state->unk_01 = started + 1;
    }

    u32 delay = state->unk_10 - 1;
    state->unk_10 = delay;
    if (delay != 0)
        return;

    u32 step = state->unk_07;
    u32 table_offset = step * 4;
    call_LoadGFXAnim_load_gfx_anim_8083FFC(gfxAnimStagePtrsA_8084040[table_offset / sizeof(*gfxAnimStagePtrsA_8084040)]);
    call_LoadGFXAnim_load_gfx_anim_8083FFC(gfxAnimStagePtrsB_8084054[table_offset / sizeof(*gfxAnimStagePtrsB_8084054)]);

    /* re-arm the delay on the next call */
    state->unk_01 = 0;
    if (step != 0)
        state->unk_07 = step - 1;
}

/* load_gfx_anim_8083FFC(r5 = animation state) */
Next load_gfx_anim_8083FFC(void) {
    step_gfx_anim_load_gfx_anim_8083FFC(G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, R5));
    RETURN_TO_CALLER();
}

/* ── load_gfx_anim_8084068 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnim_result_load_gfx_anim_8084068;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result_load_gfx_anim_8084068 call_LoadGFXAnim_load_gfx_anim_8084068(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result_load_gfx_anim_8084068){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Load the two animated graphics sets used here: byte_8140BAC, then byte_8140BF0.
 * r2 and r8..r12 come back as the second LoadGFXAnim call leaves them;
 * r4..r7 come back as they were on entry (the original's push/pop). */
void load_two_gfx_anims(void) {
    call_LoadGFXAnim_load_gfx_anim_8084068(A_byte_8140BAC);
    call_LoadGFXAnim_load_gfx_anim_8084068(A_byte_8140BF0);
}

/* load_gfx_anim_8084068() -> r2 r8..r12 as left by LoadGFXAnim, r5 unchanged */
Next load_gfx_anim_8084068(void) {
    load_two_gfx_anims();
    RETURN_TO_CALLER();
}

/* ── sub_8084080 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_object_offset_point_object *spawn_map_object_set(Rec_object_offset_point_object *context);
/* generated wrapper: ow_spawnFiveMapObjectSet_80841F0 calls its typed function spawn_map_object_set directly (C values, no guest registers) */
static inline Rec_object_offset_point_object *call_sub_80841F0(Rec_object_offset_point_object *context) {
    return spawn_map_object_set(context);
}

enum {
    OBJ_PHASE       = 0x02,  /* 0 = needs setup, 1 = counting down, 2 = finished */
    OBJ_CYCLE_COUNT = 0x09,  /* countdowns completed */
    OBJ_SIDE_TIMER  = 0x0F,  /* independent timer, ticks down to 0 */
    OBJ_PHASE_TIMER = 0x10,  /* frames left in the current countdown */

    PHASE_FINISHED  = 2,
    PHASE_FRAMES    = 0x3C,
    CYCLES_NEEDED   = 1
};

/* Run one frame of the object's countdown: set it up if idle, tick it, and
 * mark it finished once enough countdowns have elapsed. */
void update_countdown(u32 obj) {
    s32 phase = LD8(obj + OBJ_PHASE);

    if (phase == 0) {
        /* Setup keeps the caller's phase value; only the object pointer is taken back. */
        Rec_object_offset_point_object *setup = call_sub_80841F0(G(Rec_object_offset_point_object, obj));
        obj = (u32)(uintptr_t)setup;
        ST8(obj + OBJ_PHASE_TIMER, PHASE_FRAMES);
        phase += 1;
        ST8(obj + OBJ_PHASE, phase);
    }

    if (phase <= 1) {
        u32 framesLeft = LD8(obj + OBJ_PHASE_TIMER) - 1;
        ST8(obj + OBJ_PHASE_TIMER, framesLeft);

        if (framesLeft == 0) {
            u32 cycles = LD8(obj + OBJ_CYCLE_COUNT) + 1;
            ST8(obj + OBJ_CYCLE_COUNT, cycles);

            if (cycles >= CYCLES_NEEDED) {
                ST8(obj + OBJ_PHASE, PHASE_FINISHED);
                ST8(obj + OBJ_CYCLE_COUNT, 0);
            } else {
                ST8(obj + OBJ_PHASE, 0);
            }
        }
    }

    u32 sideTimer = LD8(obj + OBJ_SIDE_TIMER);
    if (sideTimer != 0)
        ST8(obj + OBJ_SIDE_TIMER, sideTimer - 1);
}

/* sub_8084080(r5 = object); r2/r3 are left as the setup call leaves them, if it runs */
Next sub_8084080(void) {
    u32 savedR4 = R4;
    Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *obj = G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, R5);
    update_countdown((u32)(uintptr_t)obj);
    R4 = savedR4;   /* the setup call may change r4/r5; the original restores both */
    R5 = (u32)(uintptr_t)obj;
    RETURN_TO_CALLER();
}

/* ── struct_copy_80840C4 ── */
/* Copy the 0x1D-byte game record at `src` into the staging buffer at unk_2000AC0.
 * The record is treated as a battle object: the staging buffer keeps the record's
 * layout for bytes 0x00-0x0E, and the named battle object fields give the moved bytes.
 * Bytes 0x00-0x05 and 0x07-0x0E keep their offsets (byte 0x06 is skipped);
 * bytes 0x0F/0x10 go to 0x1E/0x1F; halfwords 0x12/0x14/0x16 go to 0x20/0x22/0x24;
 * words 0x18/0x1C go to 0x28/0x2C.
 * Returns the last word copied. */
u32 copy_record_to_staging(BattleObject *src) {
    const u32 dst = A_unk_2000AC0;
    u32 offset;

    for (offset = 0x00; offset <= 0x05; offset++)
        ST8(dst + offset, LD8((uintptr_t)src + offset));
    for (offset = 0x07; offset <= 0x0E; offset++)
        ST8(dst + offset, LD8((uintptr_t)src + offset));

    /* Bytes 0x0F/0x10 of the record go to staging 0x1E/0x1F. */
    G(BattleObject, dst)->MoveToFuturePanelStepTimer = src->ContactState;
    G(BattleObject, dst)->AIType = src->CurAnim;

    /* Halfwords 0x12/0x14/0x16 of the record go to staging 0x20/0x22/0x24. */
    G(BattleObject, dst)->Timer = src->PanelXY;
    G(BattleObject, dst)->Timer2 = src->FuturePanelXY;
    G(BattleObject, dst)->HP = src->AllianceAndDirectionFlip;

    /* Word 0x18 of the record goes to staging 0x28. */
    G(BattleObject, dst)->NameIDAndChip = LD32((uintptr_t)src + oBattleObject_PreventAnim);

    /* Word 0x1C of the record is the last word copied; it goes to staging 0x2C. */
    u32 last_word = LD32((uintptr_t)src + oBattleObject_ContactPanelOffsetX);
    G(BattleObject, dst)->DamageAndStaminaDamageCounterDisabler = last_word;
    return last_word;
}

/* struct_copy_80840C4(source record) -> last word copied */
Next struct_copy_80840C4(void) {
    R1 = copy_record_to_staging(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── struct_copy_8084120 ── */
/* Copy the saved fields of the record at unk_2000AC0 into a packed 0x20-byte copy at dest.
 * Byte 6 and destination byte 0x11 are left untouched. */
void copy_packed_record(u32 dest) {
    const u32 src = A_unk_2000AC0;
    u32 offset;

    /* Leading bytes keep their offsets */
    for (offset = 0x0; offset <= 0x5; offset++)
        ST8(dest + offset, LD8(src + offset));
    for (offset = 0x7; offset <= 0xE; offset++)
        ST8(dest + offset, LD8(src + offset));

    /* The remaining fields move down to close the gap in the source record */
    ST8(dest + 0x0F, LD8(src + 0x1E));
    ST8(dest + 0x10, LD8(src + 0x1F));

    ST16(dest + 0x12, LD16(src + 0x20));
    ST16(dest + 0x14, LD16(src + 0x22));
    ST16(dest + 0x16, LD16(src + 0x24));

    ST32(dest + 0x18, LD32(src + 0x28));
    ST32(dest + 0x1C, LD32(src + 0x2C));
}

/* struct_copy_8084120(r5 = destination buffer) */
Next struct_copy_8084120(void) {
    copy_packed_record(R5);
    RETURN_TO_CALLER();
}

/* ── ow_pickNonRepeatingRandomChoice_8084180 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 lookup_object_table_byte(Rec_lookup_object_table_byte_object *object);
/* generated wrapper: ow_getTableByteByMapNumber_80841B0 calls its typed function lookup_object_table_byte directly (C values, no guest registers) */
static inline u32 call_sub_80841B0(Rec_lookup_object_table_byte_object *object) {
    return lookup_object_table_byte(object);
}

DivideResult_reqBBS_81409D0 random_byte_divide(u32 divisor_raw);
/* generated wrapper: reqBBS_81409D0 calls its typed function random_byte_divide directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409D0(u32 divisor_raw) {
    return random_byte_divide(divisor_raw).remainder;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_8084180(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Value passed to reqBBS_81409D0 to get its choice for this screen. */
#define BBS_REQUEST_CHOICE 4
/* Highest choice; stepping past it wraps to 0. */
#define BBS_LAST_CHOICE 3

/* Pick the choice byte at +5 of the caller's state.
 * It takes the value from reqBBS, but if that matches what ow_getTableByteByMapNumber_80841B0 returns,
 * it steps to the next one (wrapping) so the same choice is not repeated.
 * Event flag 0x4DF forces choice 1. */
void pick_bbs_choice(Rec_lookup_object_table_byte_object *state) {
    u32 previous = call_sub_80841B0(state);
    u32 choice = call_reqBBS_81409D0(BBS_REQUEST_CHOICE);

    if (choice == previous) {
        if (choice == BBS_LAST_CHOICE)
            choice = 0;
        else
            choice++;
    }
    state->unk_05 = choice;

    if (!call_TestEventFlagFromImmediate_sub_8084180(EVENT_4DF >> 8, EVENT_4DF & 0xFF))   /* flag is set */
        state->unk_05 = 1;
}

/* ow_pickNonRepeatingRandomChoice_8084180(r5 = state); r2 and r7 are left as the callees set them */
Next ow_pickNonRepeatingRandomChoice_8084180(void) {
    pick_bbs_choice(G(Rec_lookup_object_table_byte_object, R5));
    RETURN_TO_CALLER();
}

/* ── ow_getTableByteByMapNumber_80841B0 ── */
/* Byte of the overworld object used to index the chosen table (no known struct field name). */
#define OBJECT_TABLE_INDEX  4

/* Return the table entry for this object. The table is ow_avoidedChoiceTableMap0_80841D8 when the
 * current map number is 0, byte_80841DE when it is 1, and ow_objectByteTableOtherMaps_80841E7 otherwise. */
u8 lookup_object_table_byte(Rec_lookup_object_table_byte_object *object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_number = game_state->MapNumber;
    const u8 *table;

    if (map_number == 0)
        table = ow_avoidedChoiceTableMap0_80841D8;
    else if (map_number == 1)
        table = byte_80841DE;
    else
        table = ow_objectByteTableOtherMaps_80841E7;

    return table[object->unk_04];
}

/* ow_getTableByteByMapNumber_80841B0(r5 = object) -> r0 = table byte */
Next ow_getTableByteByMapNumber_80841B0(void) {
    R0 = lookup_object_table_byte(G(Rec_lookup_object_table_byte_object, R5));
    RETURN_TO_CALLER();
}

/* ── ow_spawnFiveMapObjectSet_80841F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OffsetPoint_ow_computeAdjacentPointForObject_8084258 object_offset_point(u32 index, Rec_object_offset_point_object *object);
typedef struct { u32 x; u32 y; Rec_object_offset_point_object *context; } call_sub_8084258_result;
/* generated wrapper: ow_computeAdjacentPointForObject_8084258 calls its typed function object_offset_point directly (C values, no guest registers) */
static inline call_sub_8084258_result call_sub_8084258(u32 index, Rec_object_offset_point_object *object) {
    OffsetPoint_ow_computeAdjacentPointForObject_8084258 result = object_offset_point(index, object);
    return (call_sub_8084258_result){ result.x, result.y, object };
}

typedef struct { u32 out0, out1, out2, out_slot; } call_SpawnOverworldMapObject_result_sub_80841F0;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_sub_80841F0 call_SpawnOverworldMapObject_sub_80841F0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_sub_80841F0){ R2, R3, R4, R6 };
}

#define MAP_OBJECT_COUNT  5
#define MAP_OBJECT_TYPE   5
#define MAP_OBJECT_Z      (0x10 << 16)   /* 16.0 in 16.16 fixed point */

/* Spawn the five map objects of type 5, each at the point ow_computeAdjacentPointForObject_8084258 gives for its index.
 * The context pointer is carried across the spawns; returns it. */
Rec_object_offset_point_object *spawn_map_object_set(Rec_object_offset_point_object *context) {
    for (s32 index = 0; index < MAP_OBJECT_COUNT; index++) {
        call_sub_8084258_result point = call_sub_8084258(index, context);
        context = point.context;
        call_SpawnOverworldMapObject_sub_80841F0(MAP_OBJECT_TYPE, point.x, point.y,
                                     MAP_OBJECT_Z, index);
    }
    return context;
}

/* ow_spawnFiveMapObjectSet_80841F0(r5) -> r2, r3 (as left by the last spawn), r4 (unchanged), r5 */
Next ow_spawnFiveMapObjectSet_80841F0(void) {
    u32 caller_r4 = R4;
    R5 = (u32)(uintptr_t)spawn_map_object_set(G(Rec_object_offset_point_object, R5));
    R4 = caller_r4;
    RETURN_TO_CALLER();
}

/* ── ow_placeObjectNextToPlayer_8084214 ── */
OWPlayerCoords read_ow_player_coords(void);

#define OW_PLACE_OFFSET 0xC80000u   /* 0xC8 units in 16.16 fixed point */

/* Side of the player on which the object is placed; any other value means +Y. */
enum {
    PLACE_SIDE_NEG_X = 0,
    PLACE_SIDE_NEG_Y = 1,
    PLACE_SIDE_POS_X = 2
};

typedef struct {
    u32 offset;    /* distance from the player that was applied */
    u32 player_z;  /* the player's Z position, as read */
} OWPlacement;

/* Position an overworld object one step (0xC8 units) from the player, on the
 * side given by its direction byte, and store the result in its X and Y. */
static OWPlacement place_beside_player(Rec_place_object_next_to_player_object *object) {
    OWPlayerCoords player = read_ow_player_coords();
    u32 x = player.x;
    u32 y = player.y;

    switch (object->unk_05) {
    case PLACE_SIDE_NEG_X: x -= OW_PLACE_OFFSET; break;
    case PLACE_SIDE_NEG_Y: y -= OW_PLACE_OFFSET; break;
    case PLACE_SIDE_POS_X: x += OW_PLACE_OFFSET; break;
    default:               y += OW_PLACE_OFFSET; break;
    }

    object->unk_18 = x;
    object->unk_1C = y;
    return (OWPlacement){ OW_PLACE_OFFSET, player.z };
}

/* Place the object beside the player and return the offset that was applied. */
u32 place_object_next_to_player(Rec_place_object_next_to_player_object *object) {
    return place_beside_player(object).offset;
}

/* ow_placeObjectNextToPlayer_8084214(r5 = object) -> r2 = player Z, r3 = offset */
Next ow_placeObjectNextToPlayer_8084214(void) {
    OWPlacement placement = place_beside_player(G(Rec_place_object_next_to_player_object, R5));
    R2 = placement.player_z;
    R3 = placement.offset;
    RETURN_TO_CALLER();
}

/* ── ow_computeAdjacentPointForObject_8084258 ── */
/* Orientation values 0 and 2 mean the object faces along the Y axis, so the offset goes into Y. */
enum {
    ORIENTATION_ALONG_Y_A = 0,
    ORIENTATION_ALONG_Y_B = 2,
};

/* Both coordinates are finally shifted by 16 pixels: x down, y up. */
#define POINT_SHIFT (16u << 16)


/* Compute a point next to the object. A per-index pixel offset from objAdjacentPixelOffsets
 * is added to Y when the orientation is 0 or 2, and to X otherwise. */
OffsetPoint_ow_computeAdjacentPointForObject_8084258 object_offset_point(u32 index, Rec_object_offset_point_object *object) {
    u32 orientation = object->unk_05;
    u32 offset = objAdjacentPixelOffsets[index] << 16;
    OffsetPoint_ow_computeAdjacentPointForObject_8084258 point;

    point.x = object->unk_18;
    point.y = object->unk_1C;

    if (orientation == ORIENTATION_ALONG_Y_A || orientation == ORIENTATION_ALONG_Y_B)
        point.y += offset;
    else
        point.x += offset;

    point.x -= POINT_SHIFT;
    point.y += POINT_SHIFT;
    return point;
}

/* ow_computeAdjacentPointForObject_8084258(r0 = offset table index, r5 = object) -> r0 = x, r1 = y */
Next ow_computeAdjacentPointForObject_8084258(void) {
    OffsetPoint_ow_computeAdjacentPointForObject_8084258 point = object_offset_point(R0, G(Rec_object_offset_point_object, R5));
    R0 = point.x;
    R1 = point.y;
    RETURN_TO_CALLER();
}

/* ── battle_drainPetNaviHp_808429C ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
NaviHp get_max_and_cur_hp(u32 which_navi);
void cap_navi_stat_and_store(u32 navi, u32 value);

#define SFX_HP_DRAIN            0x6B

enum {
    OVERWORLD_DRAIN_HP = 100,
    NORMAL_DRAIN_HP = 10
};

/* Play the drain sound and take HP away from the current PET navi:
 * 100 HP in the overworld map group, 10 HP anywhere else.
 * If the navi has no more HP than the drain amount, its HP is set to 1 instead.
 * sound_param is passed through to the sound effect call. */
static void drain_navi_hp(u32 sound_param) {
    play_sound_effect(SFX_HP_DRAIN, sound_param);

    s32 cur_hp = get_max_and_cur_hp(0).cur_hp;

    GameState *game_state = eToolkit.GameStatePtr;
    s32 drain = (game_state->MapGroup == MAP_GROUP_OVERWORLD) ? OVERWORLD_DRAIN_HP : NORMAL_DRAIN_HP;

    u32 new_hp = (cur_hp > drain) ? (cur_hp - drain) : 1;
    cap_navi_stat_and_store(0, new_hp);   /* set current HP */
}

/* battle_drainPetNaviHp_808429C(r2 = sound arg, r10 = toolkit) -> r0 = 0, flags from r0 */
Next battle_drainPetNaviHp_808429C(void) {
    drain_navi_hp(R2);
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── battleObject_loadKindTableValues_80842D8 ── */
/* The tables are grouped by map number: map 0's rows come first, then map 1's,
 * then the rows shared by every later map. */
enum {
    MAP_ONE_ROW_OFFSET = 6,           /* from map 0's rows to map 1's */
    LATER_MAPS_EXTRA_ROW_OFFSET = 9   /* from map 1's rows to the later maps' */
};

/* Load the object's two per-kind values from byte_8140A74 / byte_8140A8C.
 * The row is the object's kind, shifted by the current map number's group. */
void load_object_table_values(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object) {
    u32 row = object->unk_04;
    u32 map_number = eToolkit.GameStatePtr->MapNumber;

    if (map_number != 0) {
        row += MAP_ONE_ROW_OFFSET;
        if (map_number != 1)
            row += LATER_MAPS_EXTRA_ROW_OFFSET;
    }

    object->unk_14 = byte_8140A74[row];

    u32 value2 = byte_8140A8C[row];
    object->unk_16 = value2;
    object->unk_0B = value2;  /* byte copy of the second value */
}

/* battleObject_loadKindTableValues_80842D8(r5 = object, r10 = toolkit) */
Next battleObject_loadKindTableValues_80842D8(void) {
    load_object_table_values(G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, R5));
    RETURN_TO_CALLER();
}

/* ── uses_svc_8084308 ── */
/* Field offsets used by this routine (no names in the disassembly). */
#define OFS_SOURCE_VALUE   0x0B
#define OFS_RESULT_A       0x0D
#define OFS_RESULT_B       0x10

/* BIOS Div (svc 6): returns numerator / denominator.
 * The BIOS also leaves the remainder in r1 and |quotient| in r3; callers
 * read r3, which this call leaves in place. */
static u32 bios_div_uses_svc_8084308(s32 numerator, s32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = (u32)numerator;
    R1 = (u32)denominator;
    swi_call(6);
    return R0;
}

/* Divide the byte at +0x0B by 5 and store the quotient in both
 * the +0x10 and +0x0D bytes of the object. */
void store_value_div5(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object) {
    u32 quotient = bios_div_uses_svc_8084308(object->unk_0B, 5);
    object->unk_10 = quotient;
    object->unk_0D = quotient;
}

/* uses_svc_8084308(r5 = object) -> r2, r3 as left by the BIOS division */
Next uses_svc_8084308(void) {
    store_value_div5(G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, R5));
    RETURN_TO_CALLER();
}

/* ── initBattleFieldTable ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

enum {
    BATTLE_FIELD_TABLE_INDEX = 9        /* entry of the 20-byte table used for the field */
};

/* Look up the battle field's table entry and store its address as the
 * cutscene state's default script table. Returns the lookup's result. */
static Indexed20ByteEntry init_battle_field_table(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(BATTLE_FIELD_TABLE_INDEX);

    cutscene->DefaultScriptTable = entry.entry_address;
    return entry;
}

/* initBattleFieldTable(r5 = cutscene state) -> r1, r2 as left by the table lookup; Z set */
Next initBattleFieldTable(void) {
    Indexed20ByteEntry entry = init_battle_field_table(G(CutsceneState, R5));
    R1 = entry.table_base;
    R2 = entry.byte_offset;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── battleObject_setupFromSetupTableEntry_8086600 ── */
enum {
    NO_ENTER_MAP_FADE     = 0xFF, /* entry value meaning "leave the map-enter fade as it is" */
    ENTER_MAP_FADE_PARAM2 = 0x10  /* second fade parameter stored along with the entry's first one */
};

typedef struct {
    u32 fadeParam;        /* ENTER_MAP_FADE_PARAM2 if the fade was set, else NO_ENTER_MAP_FADE */
    GameState *gameState; /* the current game state */
} EntrySetupResult;

/* Look up the setup table entry by the object's index, remember the entry
 * and copy three of its bytes into the object. If the entry has a map-enter
 * fade, store both fade parameters in the game state. */
static EntrySetupResult setup_from_table_entry(CutsceneState *cutscene) {
    EntrySetupResult result;
    u32 index = cutscene->CutsceneParam32;
    const Rec_battleObjSetupTable_8086584 *entry = &battleObjSetupTable_8086584[index];

    cutscene->DefaultScriptTable = (uintptr_t)entry;
    cutscene->Unk_05 = entry->unk_13;
    cutscene->Unk_06 = entry->unk_10;
    cutscene->Unk_07 = entry->unk_11;

    GameState *state = eToolkit.GameStatePtr;
    u32 fadeParam = entry->unk_12;
    if (fadeParam != NO_ENTER_MAP_FADE) {
        state->EnterMapFadeType = fadeParam;
        fadeParam = ENTER_MAP_FADE_PARAM2;
        state->EnterMapFadeParam2 = fadeParam;
    }

    result.fadeParam = fadeParam;
    result.gameState = state;
    return result;
}

/* battleObject_setupFromSetupTableEntry_8086600(r5 = object, r10 = toolkit) -> r1, r2, flags from r0 = 0 */
Next battleObject_setupFromSetupTableEntry_8086600(void) {
    EntrySetupResult result = setup_from_table_entry(G(CutsceneState, R5));
    R1 = result.fadeParam;
    R2 = (uintptr_t)result.gameState;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutscene_tickRepeatingSfxWhileFlag80_8086854 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CHATBOX_FLAG_BEEP = 0x80,     /* chatbox flag that keeps the periodic sound running */
    BEEP_SOUND = 0xCD,
    BEEP_PERIOD = 0x40            /* frames between sounds */
};

/* layout of unk_2011A90 as this function uses it: only the countdown byte is known here */
typedef struct {
    u8 pad_00[3];
    u8 BeepTimer;                 /* calls left until the next sound */
} ChatboxBeepRecord;

typedef struct {
    u32 active;                   /* 1 while the chatbox flag is set */
    bool carry, overflow;
} ChatboxBeepResult;

/* While the chatbox flag is set, play a sound every BEEP_PERIOD calls.
 * *state_addr is only written when the flag is set. carry and overflow stay as passed in when the flag is
 * clear; otherwise they come from the countdown, or from queueing the sound when one is played. */
static ChatboxBeepResult tick_chatbox_beep(u32 sound_param, u32 *state_addr, bool carry, bool overflow) {
    ChatboxBeepResult result = { 0, carry, overflow };
    ChatboxBeepRecord *record;
    u32 timer;

    if (chatbox_mask_eFlags(CHATBOX_FLAG_BEEP) == 0)
        return result;

    *state_addr = A_unk_2011A90;
    record = (ChatboxBeepRecord *)&unk_2011A90;
    timer = record->BeepTimer;
    result.carry = timer >= 1;    /* no borrow from the decrement */
    result.overflow = false;      /* a byte minus one never overflows */
    timer--;
    record->BeepTimer = timer;

    if (timer == 0) {
        SoundQueueFlags flags = play_sound_effect(BEEP_SOUND, sound_param);
        u32 sum = flags.lhs + flags.rhs;

        result.carry = sum < flags.lhs;
        result.overflow = ((~(flags.lhs ^ flags.rhs) & (flags.lhs ^ sum)) >> 31) != 0;
        record->BeepTimer = BEEP_PERIOD;
    }
    result.active = 1;
    return result;
}

/* cutscene_tickRepeatingSfxWhileFlag80_8086854(r2) -> r0, r3, nz, c, v */
Next cutscene_tickRepeatingSfxWhileFlag80_8086854(void) {
    u32 state_addr = R3;
    ChatboxBeepResult result = tick_chatbox_beep(R2, &state_addr, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.active;
    R3 = state_addr;
    SET_FLAGS_NZ(R0);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── dead_8086B7C ── */
void move_overworld_player(u32 new_x, u32 new_y, u32 new_z);

/* The part of the warp target that is still visible to the caller afterwards. */
typedef struct {
    u32 y;
    u32 z;
} WarpTarget;

/* Move the overworld player to the position picked by the index stored in unk_2011A90.
 * Table coordinates are whole units; they are shifted up into 16.16 fixed point. */
static WarpTarget warp_player_to_indexed_position(void) {
    u32 index = unk_2011A90.unk_0C;
    const Rec_byte_8086BA0 *entry = &byte_8086BA0[index];

    u32 x = entry->unk_00 << 16;
    u32 y = entry->unk_02 << 16;
    u32 z = entry->unk_04 << 16;

    move_overworld_player(x, y, z);
    return (WarpTarget){ y, z };
}

/* dead_8086B7C(r10 = toolkit) -> r1, r2 = y, z as passed on; r3 = the overworld player state block */
Next dead_8086B7C(void) {
    WarpTarget target = warp_player_to_indexed_position();
    R1 = target.y;
    R2 = target.z;
    R3 = A_eStruct200ace0;
    SET_FLAGS_NZ(0);   /* the original ends with `mov r0, #0` */
    RETURN_TO_CALLER();
}

/* ── cutscene_setStateBlockValueThree_8086C08 ── */
#define UNK_2011A90_STATE_BYTE 0x7
#define UNK_2011A90_STATE_3    3

typedef struct {
    u32 state;
    u32 base;
} SetStateResult;

/* Set the cutscene state block to state 3. */
static SetStateResult set_unk_2011A90_state_3(void) {
    SetStateResult result;
    result.base = A_unk_2011A90;
    result.state = UNK_2011A90_STATE_3;
    ((u8 *)&unk_2011A90)[UNK_2011A90_STATE_BYTE] = result.state;
    return result;
}

Next cutscene_setStateBlockValueThree_8086C08(void) {
    SetStateResult result = set_unk_2011A90_state_3();
    R1 = result.state;
    R3 = result.base;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── dead_8086C18 ── */
EventFlagByte story_flag_set(u32 flag);
EventFlagRange test_event_flag_range_from_immediate(u32 flagHigh, u32 flagLow, u32 count);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* The flag ranges, in the order they are checked. */
enum {
    RANGE_A = 0,
    RANGE_B = 1,
    RANGE_C = 2,
    RANGE_D = 3
};

/* For each range: its first flag, its length, the flag cleared and the flag set
 * when the whole range is set. */
enum {
    RANGE_A_FIRST_FLAG = 0x5F5,
    RANGE_A_LENGTH = 3,
    RANGE_A_CLEARED_FLAG = 0x5EE,
    RANGE_A_SET_FLAG = 0x5EA,

    RANGE_B_FIRST_FLAG = 0x5F8,
    RANGE_B_LENGTH = 3,
    RANGE_B_CLEARED_FLAG = 0x5EF,
    RANGE_B_SET_FLAG = 0x5EB,

    RANGE_C_FIRST_FLAG = 0x5FB,
    RANGE_C_LENGTH = 4,
    RANGE_C_CLEARED_FLAG = 0x5F0,
    RANGE_C_SET_FLAG = 0x5EC,

    RANGE_D_FIRST_FLAG = 0xFC2,
    RANGE_D_LENGTH = 3,
    RANGE_D_CLEARED_FLAG = 0xFF9,
    RANGE_D_SET_FLAG = 0xFC1
};

/* What the last flag routine leaves behind. */
typedef struct {
    u32 flagMask;   /* bit mask of the last flag tested or set */
    u32 remaining;  /* loop counter of the last range test */
    u32 flagByte;   /* address of the byte holding that flag */
} MapEventFlagResult;

/* Clear one flag and set its counterpart. */
static void swap_event_flags(u32 clearedFlag, u32 setFlag, MapEventFlagResult *result) {
    EventFlagByte written;

    story_flag_clear_from_immediate(clearedFlag >> 8, clearedFlag & 0xFF);
    written = story_flag_set_from_immediate(setFlag >> 8, setFlag & 0xFF);
    result->flagMask = written.mask;
    result->flagByte = written.address;
}

/* Test a run of flags and note what the test leaves behind. True if all are set. */
static bool is_flag_range_set(u32 firstFlag, u32 length, MapEventFlagResult *result) {
    EventFlagRange range = test_event_flag_range_from_immediate(firstFlag >> 8, firstFlag & 0xFF, length);

    result->flagMask = range.lastMask;
    result->remaining = range.remaining;
    result->flagByte = range.lastByte;
    return range.allSet != 0;
}

/* Set the event flag picked by the byte at unk_2011A90+0xC, then walk four ranges of
 * flags (starting at one chosen by the map). The first range with all its flags set has
 * one flag cleared and its counterpart set; the later ranges are then left alone. */
static MapEventFlagResult update_map_event_flags(void) {
    u32 flagIndex = unk_2011A90.unk_0C;
    GameState *gameState;
    u32 firstRange;
    MapEventFlagResult result;

    story_flag_set(mapEventFlagTable_8086CC8[flagIndex]);

    /* The overworld map group always starts at the last range; otherwise the map number decides. */
    gameState = eToolkit.GameStatePtr;
    if (gameState->MapGroup == MAP_GROUP_OVERWORLD)
        firstRange = RANGE_D;
    else
        firstRange = gameState->MapNumber;

    /* Each range that is not fully set falls through to the next one. */
    switch (firstRange) {
    case RANGE_A:
    default:
        if (is_flag_range_set(RANGE_A_FIRST_FLAG, RANGE_A_LENGTH, &result)) {
            swap_event_flags(RANGE_A_CLEARED_FLAG, RANGE_A_SET_FLAG, &result);
            break;
        }
        /* fallthrough */
    case RANGE_B:
        if (is_flag_range_set(RANGE_B_FIRST_FLAG, RANGE_B_LENGTH, &result)) {
            swap_event_flags(RANGE_B_CLEARED_FLAG, RANGE_B_SET_FLAG, &result);
            break;
        }
        /* fallthrough */
    case RANGE_C:
        if (is_flag_range_set(RANGE_C_FIRST_FLAG, RANGE_C_LENGTH, &result)) {
            swap_event_flags(RANGE_C_CLEARED_FLAG, RANGE_C_SET_FLAG, &result);
            break;
        }
        /* fallthrough */
    case RANGE_D:
        if (is_flag_range_set(RANGE_D_FIRST_FLAG, RANGE_D_LENGTH, &result))
            swap_event_flags(RANGE_D_CLEARED_FLAG, RANGE_D_SET_FLAG, &result);
        break;
    }
    return result;
}

/* dead_8086C18(r10 = toolkit) -> Z set; r1-r3 as left by the last flag routine */
Next dead_8086C18(void) {
    MapEventFlagResult result = update_map_event_flags();
    R1 = result.flagMask;
    R2 = result.remaining;
    R3 = result.flagByte;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── battleEffect_clearBbsRequestFlag_8086CE4 ── */
BbsClearResult bbs_clear_request_flag(void);

/* Clear the BBS request flag and report 0. What the BBS routine leaves behind
 * is handed back through `cleared` for the caller of this effect. */
static u32 clear_bbs_request_flag(BbsClearResult *cleared) {
    *cleared = bbs_clear_request_flag();
    return 0;
}

/* battleEffect_clearBbsRequestFlag_8086CE4(r10 = toolkit) -> r0 = 0, flags from r0; r1/r3 from callee */
Next battleEffect_clearBbsRequestFlag_8086CE4(void) {
    BbsClearResult cleared;
    R0 = clear_bbs_request_flag(&cleared);
    R1 = cleared.r1;
    R3 = cleared.r3;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── dead_8086CF4 ── */
SoundQueueFlags sound_8000672_impl(u32 sound_index, u32 param1, u32 param2);
SoundQueueFlags push_sfx_request(u32 sfx_id, u32 request_arg);

enum {
    QUEUED_MAP_SFX = 0x11,            /* sound effect queued on that map group */
    OTHER_MAPS_SOUND_INDEX = 0x1F,    /* sound-table entry used on every other map group */
    OTHER_MAPS_SOUND_PARAM = 0x100
};

/* The two values, besides the flags, that callers find after the sound call. */
typedef struct {
    u32 sound_value;    /* the map group, or the parameter given to the smash handler */
    u32 context_value;  /* the incoming value, or the toolkit address after the smash handler */
} MapSfxResult;

/* Play a map-dependent sound effect: one map group queues its own sound through
 * the volume-aware SFX queue; every other map group dispatches a sound-table
 * entry through the smash handler. */
static MapSfxResult play_map_dependent_sfx(u32 request_arg, u32 context_value) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;

    if (map_group == MAP_GROUP_BEAST_OUT) {
        push_sfx_request(QUEUED_MAP_SFX, request_arg);
        return (MapSfxResult){ map_group, context_value };
    }

    sound_8000672_impl(OTHER_MAPS_SOUND_INDEX, OTHER_MAPS_SOUND_PARAM, request_arg);
    return (MapSfxResult){ OTHER_MAPS_SOUND_PARAM, A_eToolkit };
}

/* dead_8086CF4(r2, r3) -> r1, r3, Z set */
Next dead_8086CF4(void) {
    MapSfxResult result = play_map_dependent_sfx(R2, R3);
    R1 = result.sound_value;
    R3 = result.context_value;
    SET_FLAGS_NZ(0);    /* the original ends with mov r0, #0 */
    RETURN_TO_CALLER();
}

/* ── cutscene_checkStateBytes5And7_8086D9C ── */
/* Cutscene state block, layout as this function uses it: two bytes that hold off the copy while non-zero. */
typedef struct {
    u8 pad_00[5];
    u8 unk_05;
    u8 pad_06[1];
    u8 unk_07;
} AreaStateBusyRecord;

typedef struct {
    u32 busy;
    CutsceneCopyResult copy;
} AreaStateUpdate;

CutsceneCopyResult copy_cutscene_state(u32 record);

/* If neither busy byte of the area state is set, run the cutscene state copy on it and report not busy;
 * otherwise do nothing, hand back the previous copy values and report busy. */
static AreaStateUpdate update_area_state_if_idle(const AreaStateBusyRecord *state, u32 record,
                                                 CutsceneCopyResult previousCopy) {
    if (state->unk_05 != 0 || state->unk_07 != 0)
        return (AreaStateUpdate){ 1, previousCopy };

    return (AreaStateUpdate){ 0, copy_cutscene_state(record) };
}

/* cutscene_checkStateBytes5And7_8086D9C() -> nz (Z set if the update ran), copy values; r5 is preserved */
Next cutscene_checkStateBytes5And7_8086D9C(void) {
    AreaStateUpdate update = update_area_state_if_idle(G(AreaStateBusyRecord, areaStatePointer_8086D18),
                                                       areaStatePointer_8086D18,
                                                       (CutsceneCopyResult){ R1, R2, R3, R4 });
    R0 = update.busy;
    R1 = update.copy.srcOffset;
    R2 = update.copy.dstOffset;
    R3 = update.copy.base;
    R4 = update.copy.wordCount;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8086DBC_consumeAreaState2_8086DBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags push_sfx_request(u32 sfx_id, u32 request_arg);
typedef struct { bool c; bool v; } call_sound_queueSfxWithVolume_result_sub_8086DBC;
/* generated wrapper: sound_queueSfxWithVolume calls its typed function push_sfx_request directly (C values, no guest registers) */
static inline call_sound_queueSfxWithVolume_result_sub_8086DBC call_sound_queueSfxWithVolume_sub_8086DBC(u32 sfx_id, u32 request_arg) {
    SoundQueueFlags result = push_sfx_request(sfx_id, request_arg);
    return (call_sound_queueSfxWithVolume_result_sub_8086DBC){ (u32)result.lhs + (u32)result.rhs < (u32)result.lhs, ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0 };
}

enum {
    AREA_PHASE_PENDING = 2,
    AREA_ID_WITH_SFX = 0x81,
    AREA_DONE_SFX = 0x11
};

typedef struct {
    u32 stillWaiting;      /* 0 if the pending phase was consumed, else 1 */
    u32 areaId;            /* area ID if it was read, else the value passed in */
    bool carry, overflow;  /* C and V of the last compare or of the sound call */
} AreaPhaseResult;

/* If the area is in the pending phase, clear it (playing a sound in one
 * particular area) and return 0; otherwise return 1. */
static AreaPhaseResult consume_pending_area_phase(Rec_consume_pending_area_phase_areaState *areaState,
                                                  u32 previousAreaId, u32 sfxRequestArg) {
    AreaPhaseResult result;
    u32 phase = areaState->unk_09;
    u32 areaId;

    if (phase != AREA_PHASE_PENDING) {
        result.stillWaiting = 1;
        result.areaId = previousAreaId;
        result.carry = phase >= AREA_PHASE_PENDING;
        result.overflow = false;   /* a byte minus a small constant never overflows */
        return result;
    }

    areaState->unk_09 = 0;
    result.stillWaiting = 0;

    areaId = eToolkit.GameStatePtr->MapGroup;
    result.areaId = areaId;

    if (areaId != AREA_ID_WITH_SFX) {
        result.carry = areaId >= AREA_ID_WITH_SFX;
        result.overflow = false;
    } else {
        call_sound_queueSfxWithVolume_result_sub_8086DBC sfx =
            call_sound_queueSfxWithVolume_sub_8086DBC(AREA_DONE_SFX, sfxRequestArg);
        /* C and V are whatever the sound call left */
        result.carry = sfx.c;
        result.overflow = sfx.v;
    }
    return result;
}

/* sub_8086DBC_consumeAreaState2_8086DBC(r1 passthrough, r2 = sound argument) -> r0, r1, flags */
Next sub_8086DBC_consumeAreaState2_8086DBC(void) {
    AreaPhaseResult result = consume_pending_area_phase(
        G(Rec_consume_pending_area_phase_areaState, areaStatePointer_8086D18), R1, R2);
    R0 = result.stillWaiting;
    R1 = result.areaId;
    SET_FLAGS_NZ(R0);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── setRandomByte04From2fTo31_8086DE8 ── */
DivideResult_reqBBS_81409D0 random_byte_divide(u32 divisor_raw);

enum {
    RANDOM_BYTE_CHOICES = 3,    /* number of different values that can be stored */
    RANDOM_BYTE_BASE = 0x2F     /* lowest value that can be stored */
};

/* Pick one of three consecutive byte values at random and store it in the target object.
 * Returns the random draw (remainder and quotient of the division behind it). */
static DivideResult_reqBBS_81409D0 store_random_byte(Rec_store_bbs_request_result_target *target) {
    DivideResult_reqBBS_81409D0 roll = random_byte_divide(RANDOM_BYTE_CHOICES);
    target->unk_04 = roll.remainder + RANDOM_BYTE_BASE;
    return roll;
}

/* setRandomByte04From2fTo31_8086DE8(r5 = target object) -> r0 = 0 */
Next setRandomByte04From2fTo31_8086DE8(void) {
    DivideResult_reqBBS_81409D0 roll = store_random_byte(G(Rec_store_bbs_request_result_target, R5));
    R1 = roll.remainder;
    R3 = roll.abs_quotient;
    SET_FLAGS_ADD(roll.remainder, RANDOM_BYTE_BASE);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_initAreaState_8086DF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c, v; } call_ZeroFillByWord_result_sub_8086DF8;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_sub_8086DF8 call_ZeroFillByWord_sub_8086DF8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_sub_8086DF8){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r7; } call_init_playerTrailCoords_result;
/* register form: generated wrapper: init_playerTrailCoords has no typed C interface yet */
static inline call_init_playerTrailCoords_result call_init_playerTrailCoords(Rec_setup_area_objects_area *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(init_playerTrailCoords);
    return (call_init_playerTrailCoords_result){ R4, R5, R7 };
}

typedef struct { u32 r4, r5, r7; } call_battle_spawnType6MapObject_8086ED8_result;
/* register form: generated wrapper: battle_spawnType6MapObject_8086ED8 has no typed C interface yet */
static inline call_battle_spawnType6MapObject_8086ED8_result call_battle_spawnType6MapObject_8086ED8(u32 r4) {
    R4 = r4;
    GUEST_CALL(battle_spawnType6MapObject_8086ED8);
    return (call_battle_spawnType6MapObject_8086ED8_result){ R4, R5, R7 };
}

typedef struct { u32 r2, r4, r5, r7; } call_sub_8086EEC_result;
/* register form: generated wrapper: overworld_spawnIndexedMapObjects7_8086EEC has no typed C interface yet */
static inline call_sub_8086EEC_result call_sub_8086EEC(void) {
    GUEST_CALL(overworld_spawnIndexedMapObjects7_8086EEC);
    return (call_sub_8086EEC_result){ R2, R4, R5, R7 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_sub_8086DF8;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_8086DF8 call_TestEventFlagFromImmediate_sub_8086DF8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_8086DF8){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r7; } call_init_copyPlayerTrailFromSave_result;
/* register form: generated wrapper: init_copyPlayerTrailFromSave has no typed C interface yet */
static inline call_init_copyPlayerTrailFromSave_result call_init_copyPlayerTrailFromSave(u32 r5) {
    R5 = r5;
    GUEST_CALL(init_copyPlayerTrailFromSave);
    return (call_init_copyPlayerTrailFromSave_result){ R2, R4, R7 };
}

typedef struct { u32 r0, r1, r3, r4; } call_sub_8086FA4_result;
/* register form: generated wrapper: ow_testTableEventFlag_8086FA4 has no typed C interface yet */
static inline call_sub_8086FA4_result call_sub_8086FA4(void) {
    GUEST_CALL(ow_testTableEventFlag_8086FA4);
    return (call_sub_8086FA4_result){ R0, R1, R3, R4 };
}

typedef struct { u32 r3; } call_SetEventFlagFromImmediate_result_sub_8086DF8;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_8086DF8 call_SetEventFlagFromImmediate_sub_8086DF8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_8086DF8){ R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sound_queueSfxWithVolume_result_sub_8086DF8;
/* register form: generated wrapper: sound_queueSfxWithVolume has no typed C interface yet */
static inline call_sound_queueSfxWithVolume_result_sub_8086DF8 call_sound_queueSfxWithVolume_sub_8086DF8(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(sound_queueSfxWithVolume);
    return (call_sound_queueSfxWithVolume_result_sub_8086DF8){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r7; } call_ow_spawnMapGroupObjects_8086F18_result;
/* register form: generated wrapper: ow_spawnMapGroupObjects_8086F18 has no typed C interface yet */
static inline call_ow_spawnMapGroupObjects_8086F18_result call_ow_spawnMapGroupObjects_8086F18(void) {
    GUEST_CALL(ow_spawnMapGroupObjects_8086F18);
    return (call_ow_spawnMapGroupObjects_8086F18_result){ R4, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r7; } call_spawn_spawnObjectSwarm_result;
/* register form: generated wrapper: spawn_spawnObjectSwarm has no typed C interface yet */
static inline call_spawn_spawnObjectSwarm_result call_spawn_spawnObjectSwarm(void) {
    GUEST_CALL(spawn_spawnObjectSwarm);
    return (call_spawn_spawnObjectSwarm_result){ R1, R2, R3, R4, R7 };
}

#define AREA_STATE_SIZE_sub_8086DF8      0x94
#define TOOLKIT_GAME_STATE   0x3C   /* toolkit: pointer to the game state */
#define GAME_STATE_MAP_GROUP_sub_8086DF8 0x04
#define MAP_GROUP_WITH_SFX   0x81
#define SFX_MAP_ENTRY        0x23

/* Reset the overworld area state, then (if event 5F2 is set) restore the player's
 * trail from the save and spawn the current map's objects.
 * Every exit leaves Z set and N clear. */
static void setup_area_objects(void) {
    Rec_setup_area_objects_area *area = G(Rec_setup_area_objects_area, areaStatePointer_8086D18);

    call_ZeroFillByWord_sub_8086DF8((uintptr_t)area, AREA_STATE_SIZE_sub_8086DF8);
    area->unk_04 = 0xA;
    area->unk_0D = 0xF;
    area->unk_03 = 1;

    /* each of these can move r4/r5, which the next one picks up */
    call_init_playerTrailCoords_result coords = call_init_playerTrailCoords(area);
    call_battle_spawnType6MapObject_8086ED8(coords.r4);
    call_sub_8086EEC_result spawned = call_sub_8086EEC();

    if (call_TestEventFlagFromImmediate_sub_8086DF8(0x5, 0xF2).z)   /* EVENT_5F2 clear */
        return;

    call_init_copyPlayerTrailFromSave_result trail =
        call_init_copyPlayerTrailFromSave(spawned.r5);

    if (call_TestEventFlagFromImmediate_sub_8086DF8(0x5, 0xE4).z) { /* EVENT_5E4 clear */
        if (call_sub_8086FA4().r0 == 0)
            return;
        if (!call_TestEventFlagFromImmediate_sub_8086DF8(0x5, 0xFF).z)  /* EVENT_5FF set */
            call_SetEventFlagFromImmediate_sub_8086DF8(0x5, 0xE5);      /* EVENT_5E5 */
    }

    GameState *game_state = eToolkit.GameStatePtr;
    if (game_state->MapGroup == MAP_GROUP_WITH_SFX)
        call_sound_queueSfxWithVolume_sub_8086DF8(SFX_MAP_ENTRY, trail.r2);

    call_ow_spawnMapGroupObjects_8086F18();
    call_spawn_spawnObjectSwarm();
}

/* ow_initAreaState_8086DF8() -> nz; r1-r4 and r7 are left as the callees leave them, r5 is restored */
Next ow_initAreaState_8086DF8(void) {
    u32 caller_r5 = R5;
    setup_area_objects();
    R5 = caller_r5;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── areaState_resetAndSetStoryFlags_8086E70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_ZeroFillByWord_result_sub_8086E70;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_sub_8086E70 call_ZeroFillByWord_sub_8086E70(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_sub_8086E70){ R2 };
}

/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_sub_8086E70(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result_sub_8086E70;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_8086E70 call_SetEventFlagFromImmediate_sub_8086E70(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_8086E70){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event flags touched when this area's state is reset (movflag splits them into high/low bytes). */
#define EVENT_5F2   0x5F2
#define EVENT_1641  0x1641
#define EVENT_1642  0x1642
#define EVENT_1643  0x1643
#define EVENT_1644  0x1644

#define AREA_STATE_SIZE 0x94

/* movflag: r0 = high byte of the flag id, r1 = low byte */
static void clear_event_flag(u32 flag) {
    call_ClearEventFlagFromImmediate_sub_8086E70(flag >> 8, flag & 0xFF);
}

static void set_event_flag(u32 flag) {
    call_SetEventFlagFromImmediate_sub_8086E70(flag >> 8, flag & 0xFF);
}

/* Zero the area state block, clear event 0x5F2 and set events 0x1641..0x1644.
 * Returns the state block pointer (the original leaves it in r5). */
static u32 reset_area_state(void) {
    u32 state = areaStatePointer_8086D18;

    call_ZeroFillByWord_sub_8086E70(state, AREA_STATE_SIZE);

    clear_event_flag(EVENT_5F2);
    set_event_flag(EVENT_1641);
    set_event_flag(EVENT_1642);
    set_event_flag(EVENT_1643);
    set_event_flag(EVENT_1644);
    return state;
}

/* areaState_resetAndSetStoryFlags_8086E70() -> r5 = state block; r1/r2/r3 are left behind by the callees */
Next areaState_resetAndSetStoryFlags_8086E70(void) {
    R5 = reset_area_state();
    RETURN_TO_CALLER();
}

/* ── battle_beastSpUpdateStep_8086EA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 ai_get_cur_action_panel_y(u32 toolkit);
/* generated wrapper: battle_aiGetCurActionPanelY_8087140 calls its typed function ai_get_cur_action_panel_y directly (C values, no guest registers) */
static inline u32 call_battle_aiGetCurActionPanelY_8087140(void) {
    return ai_get_cur_action_panel_y(A_eToolkit);
}

void refresh_coord_history(u32 object);
void beast_cutscene_transition(Rec_beast_cutscene_transition_state *state, u32 r2_in);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 battle_beast_sp_start_cutscene(Rec_battle_beast_sp_start_cutscene_obj *obj);
CutsceneCopyResult copy_cutscene_state(u32 record);

/* One update step of the Beast SP sequence: refresh the AI data while there is a current action,
 * run the Beast cutscene on the start screen, and start the in-battle Beast SP cutscene once
 * EVENT_5ED is set. The cutscene state copy runs last, and the caller sees its result.
 * `work`, `transition` and `cutscene` are the same shared work record. */
static CutsceneCopyResult battle_beast_sp_update_step(u32 work,
                                                      Rec_beast_cutscene_transition_state *transition,
                                                      Rec_battle_beast_sp_start_cutscene_obj *cutscene,
                                                      u32 cutscene_request) {
    u32 record = work;

    if (call_battle_aiGetCurActionPanelY_8087140() != 0)
        refresh_coord_history(work);

    beast_cutscene_transition(transition, cutscene_request);

    EventFlagByte flag = story_flag_test_from_immediate(EVENT_5ED >> 8, EVENT_5ED & 0xFF);
    if ((flag.value & flag.mask) != 0)
        record = battle_beast_sp_start_cutscene(cutscene);

    return copy_cutscene_state(record);
}

/* battle_beastSpUpdateStep_8086EA8(r2) -> r1, r2, r3 as left by the cutscene state copy; r4-r7 preserved */
Next battle_beastSpUpdateStep_8086EA8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;   /* the callees overwrite these */
    CutsceneCopyResult copy = battle_beast_sp_update_step(
        areaStatePointer_8086D18,
        G(Rec_beast_cutscene_transition_state, areaStatePointer_8086D18),
        G(Rec_battle_beast_sp_start_cutscene_obj, areaStatePointer_8086D18),
        R2);
    R1 = copy.srcOffset;
    R2 = copy.dstOffset;
    R3 = copy.base;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType6MapObject_8086ED8 ── */
/* Map object type that battle_spawnType6MapObject_8086ED8 spawns. */
enum { BATTLE_SPAWN_MAP_OBJECT_TYPE = 6 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
/* generated wrapper: SpawnOverworldMapObject calls its typed function spawn_overworld_map_object directly (C values, no guest registers) */
static inline void call_SpawnOverworldMapObject_sub_8086ED8(u32 index, u32 x, u32 y, u32 z, u32 objectId) {
    spawn_overworld_map_object(index, x, y, z, objectId, false);
}

/* Spawn an overworld map object of the battle spawn type with all-zero
 * parameters. The caller's object ID is passed to the spawner unchanged.
 * The spawner also returns the new object's slot in the register that holds
 * the caller's value, so the caller's value is passed in and returned here
 * for the adapter to write back. */
u32 spawn_map_object_type6(u32 object_id, u32 caller_value) {
    call_SpawnOverworldMapObject_sub_8086ED8(BATTLE_SPAWN_MAP_OBJECT_TYPE, 0, 0, 0, object_id);
    return caller_value;
}

/* battle_spawnType6MapObject_8086ED8(object ID in, caller value preserved) */
Next battle_spawnType6MapObject_8086ED8(void) {
    R5 = spawn_map_object_type6(R4, R5);
    RETURN_TO_CALLER();
}

/* ── overworld_spawnIndexedMapObjects7_8086EEC ── */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);

enum {
    INDEXED_MAP_OBJECT_TYPE = 7,     /* first spawn argument, shared by the whole set */
    INDEXED_MAP_OBJECT_COUNT = 3,
    EXTENDED_MAP_OBJECT_COUNT = 4,
    EXTENDED_SET_MAP_NUMBER = 2,     /* the map that gets the larger set */
    SPAWN_ORIGIN = 0                 /* x, y and z of every object in the set */
};

/* Spawn the set of overworld map objects of type 7, each given its number in the set
 * as its object ID. There are three of them, or four on map number 2. */
void spawn_indexed_map_objects(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    s32 count = INDEXED_MAP_OBJECT_COUNT;
    if (game_state->MapNumber == EXTENDED_SET_MAP_NUMBER)
        count = EXTENDED_MAP_OBJECT_COUNT;

    for (s32 object_id = 0; object_id < count; object_id++) {
        /* the overflow flag is always clear going into each spawn */
        spawn_overworld_map_object(INDEXED_MAP_OBJECT_TYPE, SPAWN_ORIGIN, SPAWN_ORIGIN, SPAWN_ORIGIN,
                                   object_id, false);
    }
}

/* overworld_spawnIndexedMapObjects7_8086EEC() */
Next overworld_spawnIndexedMapObjects7_8086EEC(void) {
    /* The original hands these back unchanged.
     * r2 is left as the y argument of the last spawn. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    spawn_indexed_map_objects();
    R2 = SPAWN_ORIGIN;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
