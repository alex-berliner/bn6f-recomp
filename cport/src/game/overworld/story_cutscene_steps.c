/*
 * overworld/story_cutscene_steps.c
 * UNSURE: Small steps that cutscenes call: saved positions, table pointers, chat box starts and area state.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── bgScroll_ResetScrollCBCounters_8080D90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Size in bytes of the background scroll callback counter block. */
enum { BG_SCROLL_CB_COUNTERS_BYTES = sizeof(BGScrollCBCounters) };

/* Zero the eight bytes of background scroll callback counters. */
void clear_scroll_cb_counters(void) {
    call_ZeroFillByByte((u8 *)&eBGScrollCBCounters, BG_SCROLL_CB_COUNTERS_BYTES);
}

/* bgScroll_ResetScrollCBCounters_8080D90: no inputs or outputs. */
Next bgScroll_ResetScrollCBCounters_8080D90(void) {
    clear_scroll_cb_counters();
    RETURN_TO_CALLER();
}

/* ── battle_initBGScrollAndAnimForPuzzleField_8080DA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 weather_comp_status(void);
/* generated wrapper: getWeatherCompStatus_8081308 calls its typed function weather_comp_status directly (C values, no guest registers) */
static inline u32 call_sub_8081308(void) {
    return weather_comp_status();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
/* generated wrapper: SetBGScrollCallbacks calls its typed function set_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetBGScrollCallbacks(u32 callback0, u32 callback1, u32 hblank_callback) {
    set_bg_scroll_callbacks(callback0, callback1, hblank_callback, 0, 0);
}

u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl(void) {
    return get_render_info_lcd_control();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);
/* generated wrapper: LoadBGAnimData calls its typed function load_bg_anim_data_LoadBGAnimData directly (C values, no guest registers) */
static inline void call_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim) {
    load_bg_anim_data_LoadBGAnimData(anim, 0, 0, 0);
}

u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode(void) {
    return get_battle_mode();
}

void apply_autoinc_event_28(void);
/* generated wrapper: map_rearmEvent28ByMapGroup_803537C calls its typed function apply_autoinc_event_28 directly (C values, no guest registers) */
static inline void call_sub_803537C(void) {
    apply_autoinc_event_28();
}

void gate_load_death_gfx_anims(void);
/* generated wrapper: battle_loadDeathAnims_8035424 calls its typed function gate_load_death_gfx_anims directly (C values, no guest registers) */
static inline void call_battle_loadDeathAnims_8035424(void) {
    gate_load_death_gfx_anims();
}

/* Set up the BG scroll, LCD control and animation data for the current puzzle field.
 * The death animations are loaded only when the battle is not in mode 1. */
void init_puzzle_field_bg_and_anims(void) {
    enum { BATTLE_MODE_WITHOUT_DEATH_ANIMS = 1 };

    u32 field = call_sub_8081308();

    /* Each field has a 16-byte scroll record: three SetBGScrollCallbacks arguments,
     * then LCD control bits to OR in. */
    const Rec_off_8080E34 *scroll_record = &off_8080E34[field];
    u32 scroll_callback0 = scroll_record->unk_00;
    u32 scroll_callback1 = scroll_record->unk_04;
    u32 hblank_callback = scroll_record->unk_08;
    call_SetBGScrollCallbacks(scroll_callback0, scroll_callback1, hblank_callback);

    u32 lcd_control = call_GetRenderInfoLCDControl();
    u32 lcd_extra_bits = scroll_record->unk_0C;
    call_SetRenderInfoLCDControl(lcd_control | lcd_extra_bits);

    Rec_load_bg_anim_data_anim *bg_anim_data = off_8080F98[field];
    call_LoadBGAnimData(bg_anim_data);

    /* The table holds the address of each field's GFX anim script list as a number. */
    u32 *gfx_anim_list = off_8081220[field];
    call_LoadGFXAnims(gfx_anim_list);

    if (call_GetBattleMode() == BATTLE_MODE_WITHOUT_DEATH_ANIMS) {
        return;
    }
    call_sub_803537C();
    call_battle_loadDeathAnims_8035424();
}

/* battle_initBGScrollAndAnimForPuzzleField_8080DA0: thin adapter. */
Next battle_initBGScrollAndAnimForPuzzleField_8080DA0(void) {
    init_puzzle_field_bg_and_anims();
    RETURN_TO_CALLER();
}

/* ── battle_setupBackgroundAssets ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_background_data_byte(u32 byte_index, u32 table_index);
/* generated wrapper: battle_getBackgroundDataByte calls its typed function get_background_data_byte directly (C values, no guest registers) */
static inline u32 call_battle_getBackgroundDataByte(u32 byte_index, u32 table_index) {
    return get_background_data_byte(byte_index, table_index);
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
/* generated wrapper: SetBGScrollCallbacks calls its typed function set_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetBGScrollCallbacks_battle_setupBackgroundAssets(u32 callback0, u32 callback1,
                                                                          u32 hblank_callback) {
    set_bg_scroll_callbacks(callback0, callback1, hblank_callback, 0, 0);
}

u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_battle_setupBackgroundAssets(void) {
    return get_render_info_lcd_control();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_battle_setupBackgroundAssets(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);
/* generated wrapper: LoadBGAnimData calls its typed function load_bg_anim_data_LoadBGAnimData directly (C values, no guest registers) */
static inline void call_LoadBGAnimData_battle_setupBackgroundAssets(Rec_load_bg_anim_data_anim *anim) {
    load_bg_anim_data_LoadBGAnimData(anim, 0, 0, 0);
}

u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_battle_setupBackgroundAssets(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

void apply_autoinc_event_28(void);
/* generated wrapper: map_rearmEvent28ByMapGroup_803537C calls its typed function apply_autoinc_event_28 directly (C values, no guest registers) */
static inline void call_map_rearmEvent28ByMapGroup_803537C(void) {
    apply_autoinc_event_28();
}

void gate_load_death_gfx_anims(void);
/* generated wrapper: battle_loadDeathAnims_8035424 calls its typed function gate_load_death_gfx_anims directly (C values, no guest registers) */
static inline void call_battle_loadDeathAnims_8035424_battle_setupBackgroundAssets(void) {
    gate_load_death_gfx_anims();
}

/* Loads the assets and scroll/LCD setup for the battle background chosen by
 * battle_getBackgroundDataByte. The background id indexes three tables: the
 * scroll callbacks and LCD bits (off_8080E34), the BG anim data (off_8080F98)
 * and the GFX animation script lists (off_8081220). */
static void setup_background_assets(u32 byte_index, u32 table_index) {
    u32 bg_id = call_battle_getBackgroundDataByte(byte_index, table_index);
    const Rec_off_8080E34 *setup = &off_8080E34[bg_id];

    /* Install this background's scroll callbacks. */
    call_SetBGScrollCallbacks_battle_setupBackgroundAssets(setup->unk_00, setup->unk_04, setup->unk_08);

    /* Add this background's LCD bits to the current LCD control value. */
    u32 lcd_control = call_GetRenderInfoLCDControl_battle_setupBackgroundAssets();
    call_SetRenderInfoLCDControl_battle_setupBackgroundAssets(lcd_control | setup->unk_0C);

    /* Load the background animation data and its GFX animation scripts. */
    call_LoadBGAnimData_battle_setupBackgroundAssets(off_8080F98[bg_id]);

    call_LoadGFXAnims_battle_setupBackgroundAssets(off_8081220[bg_id]);

    /* Finish setup for the current map group and battle death animations. */
    call_map_rearmEvent28ByMapGroup_803537C();
    call_battle_loadDeathAnims_8035424_battle_setupBackgroundAssets();
}

Next battle_setupBackgroundAssets(void) {
    setup_background_assets(R0, R1);
    RETURN_TO_CALLER();
}

/* ── getWeatherCompStatus_8081308 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    NO_SETTINGS_OVERRIDE = 0xFF,     /* battle-settings byte: fall through to the map check */
    WEATHER_STATUS_NO_PUZZLE = 7,    /* the current map has no weather puzzle */
    WEATHER_STATUS_DEFAULT = 0x10,   /* puzzle solved, or no rule for the map */
    WEATHER_STATUS_FLAG_UNSET = 0x15 /* the map's puzzle event flag is still unset */
};

/* Determine the weather-computron puzzle status for the current map.
 * Returns the battle-settings byte if it is set, WEATHER_STATUS_NO_PUZZLE for a
 * map without the puzzle, else the map's table byte. A table byte of
 * WEATHER_STATUS_DEFAULT is refined by the map's event flag rule. */
u32 weather_comp_status(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;

    BattleSettingsRecord *battle_settings = battle_state->BattleSettings;
    u32 settings_byte = battle_settings->unk_04;
    if (settings_byte != NO_SETTINGS_OVERRIDE) {
        return settings_byte;
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;
    if (map_group < MAP_GROUP_REAL_WORLD_START) {
        return WEATHER_STATUS_NO_PUZZLE;
    }

    /* Per-group table of status bytes, indexed by map number.
     * The table's entries are still untyped addresses. */
    u8 *group_statuses = pt_808139C[map_group - MAP_GROUP_REAL_WORLD_START];
    if (group_statuses == NULL) {
        return WEATHER_STATUS_NO_PUZZLE;
    }

    u32 map_status = group_statuses[map_number];
    if (map_status != WEATHER_STATUS_DEFAULT) {
        return map_status;
    }

    /* Scan the (map id, event flag) rules, terminated by a zero map id. */
    u16 map_id = game_state->MapId; /* map group and number as one halfword */
    const Rec_word_8081368 *rule = word_8081368;

    while (rule->unk_00 != 0) {
        if (rule->unk_00 == map_id) {
            u16 event_flag = rule->unk_02;
            bool flag_is_clear = call_TestEventFlag(event_flag);
            if (!flag_is_clear) {
                return WEATHER_STATUS_DEFAULT;
            }
            return WEATHER_STATUS_FLAG_UNSET;
        }
        rule++;
    }

    /* No rule for this map. */
    return WEATHER_STATUS_DEFAULT;
}

/* getWeatherCompStatus_8081308(r10 = toolkit) → r0 */
Next getWeatherCompStatus_8081308(void) {
    R0 = weather_comp_status();
    RETURN_TO_CALLER();
}

/* ── battle_getBackgroundDataByte ── */
/* Background data lookup. The table at pt_808139C holds pointers to per-background
 * data blocks, one for each background id from 0x80 up.
 * Returns the byte at byte_index within the selected block, or 7 when table_index is
 * below 0x80 or the selected entry is null. */
#define BG_DATA_TABLE_BASE 0x80
#define BG_DATA_FALLBACK   7

u32 get_background_data_byte(u32 byte_index, u32 table_index) {
    if ((s32)table_index < BG_DATA_TABLE_BASE) {
        return BG_DATA_FALLBACK;
    }

    u8 *data_ptr = pt_808139C[table_index - BG_DATA_TABLE_BASE];
    if (data_ptr == 0) {
        return BG_DATA_FALLBACK;
    }

    return data_ptr[byte_index];
}

/* battle_getBackgroundDataByte(r0 = byte index, r1 = table index) -> r0 */
Next battle_getBackgroundDataByte(void) {
    R0 = get_background_data_byte(R0, R1);
    RETURN_TO_CALLER();
}

/* ── chatbox_pollButtonsRunObjectScript_8081898 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);

#define CHATBOX_BUSY_FLAGS    0x80
#define PRESSED_R_BUTTON      0x100
#define PRESSED_ANY_BUT_R     0x2FF
#define CHAT_SCRIPT_ON_BUTTON 7

/* Wait until the chatbox is free. R closes it, and any other button
 * starts the object's follow-up script. Returns false only when R closes it.
 * The button mask and the pressed buttons are stored only if the buttons are
 * checked and no script is started; otherwise they are left to the callees. */
static bool poll_chat_buttons(CutsceneState *cutscene, u32 *button_mask, u32 *pressed_buttons) {
    if (chatbox_mask_eFlags(CHATBOX_BUSY_FLAGS) != 0) {
        return true;
    }

    u32 pressed = eToolkit.JoypadPtr->Pressed;
    if (pressed & PRESSED_R_BUTTON) {
        *button_mask = PRESSED_R_BUTTON;
        *pressed_buttons = pressed;
        return false;
    }

    if (pressed & PRESSED_ANY_BUT_R) {

        chatbox_runScript_impl(cutscene->TextArchive, CHAT_SCRIPT_ON_BUTTON);
        return true;
    }

    *button_mask = PRESSED_ANY_BUT_R;
    *pressed_buttons = pressed;
    return true;
}

/* Z is set when R was pressed to close the chatbox. */
Next chatbox_pollButtonsRunObjectScript_8081898(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    bool stay_open = poll_chat_buttons(G(CutsceneState, R5), &R1, &R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(stay_open);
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

/* cutscene_storeTableEntry0Ptr_80818C8(r5 = cutscene state) -> nz from 0 */
Next cutscene_storeTableEntry0Ptr_80818C8(void) {
    Indexed20ByteEntry entry = store_table_entry0(G(CutsceneState, R5));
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

Next cutscene_storeTableEntry2Ptr_80822B8(void) {
    Indexed20ByteEntry entry = load_default_script_table(G(CutsceneState, R5));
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
    u32 z_after_call;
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

    result.z_after_call = z;
    result.restored_value = value_to_restore;
    result.flag_source = 0;
    return result;
}

/* cutscene_saveRealWorldPosFixed_80824C8() -> N/Z flags from 0 (Z set).
 * The adapter writes back the values the fixed save left in the output registers;
 * the restored value is written back, and the other preserved registers are untouched. */
Next cutscene_saveRealWorldPosFixed_80824C8(void) {
    FixedCallResult result = run_fixed_save_real_world_pos(R4);
    R2 = result.z_after_call;
    R4 = result.restored_value;
    SET_FLAGS_NZ(result.flag_source);
    RETURN_TO_CALLER();
}

/* ── cutsceneObject_setTableEntry3_8082D38 ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

enum { TABLE_ENTRY_INDEX = 3 };

typedef struct {
    u32 status;
    u32 byte_offset;
} SetTableEntryResult;

/* Point the object's default script table at entry 3 of the 20-byte table.
 * The status is always 0, which callers see as the Z flag set; the table base and
 * byte offset of the lookup are passed on as well. */
static SetTableEntryResult set_object_table_entry_3(CutsceneState *object) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(TABLE_ENTRY_INDEX);
    object->DefaultScriptTable = entry.entry_address;
    return (SetTableEntryResult){0, entry.byte_offset};
}

/* cutsceneObject_setTableEntry3_8082D38(r5 = object) -> Z set */
Next cutsceneObject_setTableEntry3_8082D38(void) {
    SetTableEntryResult result = set_object_table_entry_3(G(CutsceneState, R5));
    R0 = result.status;
    R2 = result.byte_offset;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── scene_resetForNewSceneAndReturn0_80834DC ── */
void reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88(void);

/* Cutscene callback: reset all scene state for a new scene; returns 0. */
Next scene_resetForNewSceneAndReturn0_80834DC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reset_all_state_for_new_scene_scene_resetAllStateForNewScene_8005D88();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── sub_8083C3C ── */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);

enum {
    BATCH_SPAWN_INDEX = 4, /* index argument of every spawn in the batch */
    OVERWORLD_GROUP_BATCH_SIZE = 8,
    OTHER_GROUP_BATCH_SIZE = 11
};

/* Spawned overworld map object, layout as this function uses it. */
typedef struct {
    u8 pad_00[5];
    u8 BatchSize;
} BatchMapObject;

/* Position and height passed to the spawns of the batch. */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} BatchSpawnPosition;

/* Spawn a batch of overworld map objects: 8 of them when the map group is
 * MAP_GROUP_OVERWORLD, otherwise 11.  Each object gets its number within the
 * batch as its object ID, and the batch size is stored in every spawned object.
 * Returns the position used for the spawns. */
static BatchSpawnPosition spawn_map_object_batch(void) {
    GameState *state = eToolkit.GameStatePtr;
    s32 count = (state->MapGroup == MAP_GROUP_OVERWORLD) ? OVERWORLD_GROUP_BATCH_SIZE : OTHER_GROUP_BATCH_SIZE;
    BatchSpawnPosition position = {0, 0, 0};

    for (s32 objectId = 0; objectId < count; objectId++) {
        /* the compares leading up to each spawn never overflow */
        MapObjectSpawn spawn =
            spawn_overworld_map_object(BATCH_SPAWN_INDEX, position.x, position.y, position.z, objectId, false);
        ((BatchMapObject *)spawn.object)->BatchSize = count;
    }
    return position;
}

/* sub_8083C3C(r10 = toolkit) -> r1-r3 = position of the spawns; r4-r6 preserved */
Next sub_8083C3C(void) {
    BatchSpawnPosition position = spawn_map_object_batch();
    R1 = position.x;
    R2 = position.y;
    R3 = position.z;
    RETURN_TO_CALLER();
}

/* ── scenario_setFlagFromReqBbsResult_8083C6C ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 check_player_script_trigger_reqBBS_81409E4(void);
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_set(u32 flag);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* EVENT_4E9, split into the two immediates the flag routines take */
#define EVENT_4E9_HI_sub_8083C6C 0x04
#define EVENT_4E9_LO_sub_8083C6C 0xE9

/* Request ids handled here */
#define FIRST_REQUEST_ID 0x60
#define LAST_REQUEST_ID  0x68

/* Ask reqBBS_81409E4 for a request id. If it is in range and its event flag is
 * still clear, record its index in the scenario state block and set both that
 * flag and EVENT_4E9. Does nothing while EVENT_4E9 is already set.
 * flagMask and flagAddress receive the bit mask and byte address of each flag as it is tested or set. */
static void register_new_request(u32 *flagMask, u32 *flagAddress) {

    Rec_register_new_request_scenarioState *scenarioState =
        (Rec_register_new_request_scenarioState *)scenarioStateBlockPtr_8083C38;

    EventFlagByte eventFlag = story_flag_test_from_immediate(EVENT_4E9_HI_sub_8083C6C, EVENT_4E9_LO_sub_8083C6C);
    *flagMask = eventFlag.mask;
    *flagAddress = eventFlag.address;
    if (eventFlag.value & eventFlag.mask) {
        return;
    }

    /* Pick the table of event flags by map number */
    GameState *gameState = eToolkit.GameStatePtr;
    u32 selector = gameState->MapNumber;
    u16 *flagTable;
    if (selector == 0) {
        flagTable = byte_8083CD4;
    } else if (selector == 1) {
        flagTable = byte_8083CE0;
    } else {
        flagTable = byte_8083CF2;
    }

    s32 requestId = check_player_script_trigger_reqBBS_81409E4();
    if (requestId == 0 || requestId < FIRST_REQUEST_ID || requestId > LAST_REQUEST_ID) {
        return;
    }

    u32 requestIndex = requestId - FIRST_REQUEST_ID;
    scenarioState->unk_04 = requestIndex;

    u32 requestFlag = flagTable[requestIndex];
    EventFlagByte requestState = story_flag_test(requestFlag);
    *flagMask = requestState.mask;
    *flagAddress = requestState.address;
    if (requestState.value & requestState.mask) {
        return;
    }

    story_flag_set(requestFlag);
    EventFlagByte doneFlag = story_flag_set_from_immediate(EVENT_4E9_HI_sub_8083C6C, EVENT_4E9_LO_sub_8083C6C);
    *flagMask = doneFlag.mask;
    *flagAddress = doneFlag.address;
}

/* scenario_setFlagFromReqBbsResult_8083C6C(r10 = toolkit); the output registers are left as the callees set them */
Next scenario_setFlagFromReqBbsResult_8083C6C(void) {
    register_new_request(&R1, &R3);
    RETURN_TO_CALLER();
}

/* ── cutsceneNavi_setScenarioState5A_8083D34 ── */
enum { NAVI_CUTSCENE_GAME_PROGRESS = 0x5A };

static u32 set_cutscene_scenario_progress(GameState *state) {
    state->GameProgress = NAVI_CUTSCENE_GAME_PROGRESS;
    return 0;
}

Next cutsceneNavi_setScenarioState5A_8083D34(void) {
    u32 result = set_cutscene_scenario_progress((GameState *)scenarioStateBlockPtr_8083C38);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── scenario_tickCountdown_8083D44 ── */
/* scenario_tickCountdown_8083D44: tick the scenario countdowns and play the tick sound on every
 * 16th count. */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    TICK_BEAT_MASK = 0xF, /* the tick sounds when these bits of the countdown are all set */
    SFX_TICK_BEAT = 0x12C
};

/* previous_mask is handed back unchanged when the main countdown expires. */
static u32 tick_scenario_countdown(u32 sound_param) {
    Rec_tick_scenario_countdown_state *state = (Rec_tick_scenario_countdown_state *)scenarioStateBlockPtr_8083C38;
    u32 result = 0;

    /* Decrement the main countdown. The expiry test is on the full 32-bit
     * result, so a stored 0 (which becomes 0xFF) does not count as expired. */
    u32 remaining = state->unk_06 - 1;
    state->unk_06 = remaining;
    if (remaining == 0) {
        return result;
    }

    /* Drain the secondary countdown if it is running. */
    u8 extra = state->unk_0F;
    if (extra != 0) {
        state->unk_0F = extra - 1;
    }

    /* Play the tick sound when the low bits of the main countdown are all set. */
    result = 1;
    if ((remaining & TICK_BEAT_MASK) == TICK_BEAT_MASK) {
        play_sound_effect(SFX_TICK_BEAT, sound_param);
    }
    return result;
}

Next scenario_tickCountdown_8083D44(void) {
    u32 r = tick_scenario_countdown(R2);
    SET_FLAGS_NZ(r);
    RETURN_TO_CALLER();
}

/* ── clear_8083D7C ── */
void zero_fill_by_word(u32 dest, u32 size);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

enum {
    FIRST_CLEARED_FLAG = 0x445, /* EVENT_445 */
    LAST_CLEARED_FLAG = 0x451,  /* EVENT_451 */
    CLEARED_FLAG_STEP = 2,      /* only every other flag in the range is cleared */
    STATE_BLOCK_SIZE = 0x20
};

/* Reset this scenario's state block and clear its seven progress flags
 * (EVENT_445, 447, 449, 44B, 44D, 44F, 451). Returns the flag byte of the last clear. */
static EventFlagByte clear_scenario_state(void) {
    u32 state_block = (uintptr_t)scenarioStateBlockPtr_8083C38;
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

void copy_packed_record(PackedRecord *dest);
/* generated wrapper: struct_copy_8084120 calls its typed function copy_packed_record directly (C values, no guest registers) */
static inline void call_struct_copy_8084120(u32 dest) {
    copy_packed_record(G(PackedRecord, dest));
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00_sub_8083DC4(void) {
    set_event_flag_e17_b0_f7();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

InitEStructResult start_chatbox_dispatch_entry(void);
/* Set event 4FB, load the first scenario state block and set the request BBS flag.
 * If event 4FE is set, also start the chatbox dispatch entry.
 * The bit mask and byte address looked up for event 4FE are handed out before
 * the chatbox starts; the chatbox start replaces the mask and hands back a word of its state. */
static void apply_scenario_state_8083dc4(u32 *flag_mask_out, u32 *struct_word_out, u32 *flag_address_out) {
    story_flag_set_from_immediate(EVENT_4FB >> 8, EVENT_4FB & 0xFF);

    u32 scenario_state_block = (uintptr_t)scenarioStateBlockPtr_8083C38;
    call_struct_copy_8084120(scenario_state_block);
    call_reqBBS_setFlag_e17b0f7_8140A00_sub_8083DC4();

    EventFlagByte chatbox_flag = story_flag_test_from_immediate(EVENT_4FE >> 8, EVENT_4FE & 0xFF);
    *flag_mask_out = chatbox_flag.mask;
    *flag_address_out = chatbox_flag.address;

    if ((chatbox_flag.value & chatbox_flag.mask) != 0) {
        InitEStructResult started = start_chatbox_dispatch_entry();
        *flag_mask_out = started.second_word;
        *struct_word_out = started.struct_word_0C;
    }
}

/* Adapter: the flag test's mask and address go to the output registers; the
 * pointer passed in the caller's last register is restored afterwards. */
Next sub_8083DC4(void) {
    u32 saved_caller_arg = R5;
    apply_scenario_state_8083dc4(&R1, &R2, &R3);
    R5 = saved_caller_arg;
    RETURN_TO_CALLER();
}

/* ── cutscene_runIntroStateMachine_8083DF0 ── */
void load_object_table_values(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object);
/* generated wrapper: battleObject_loadKindTableValues_80842D8 calls its typed function load_object_table_values directly (C values, no guest registers) */
static inline void call_sub_80842D8(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object) {
    load_object_table_values(object);
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
}

bool step_staged_gfx_anim_with_divided_value(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *obj, u32 *divided_value);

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

u32 cutscene_isAtOriginalScriptPos(void);
u32 cutscene_checkOriginalCutsceneScriptPos(void);
OwBusyQuery owPlayer_queryBusy(void);
u32 copy_record_to_staging(BattleObject *src);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void pick_bbs_choice(Rec_lookup_object_table_byte_object *state);
void update_chatbox_runner(s32 counter, OverworldMapObject *obj, u32 *setupWord);
u32 place_object_next_to_player(Rec_place_object_next_to_player_object *object);
void update_countdown(OverworldMapObject *obj, u32 *y, u32 *z);
BbsClearResult bbs_clear_request_flag(void);

/* Event flags are passed to the flag functions as (group, index). */
#define FLAG_GROUP_04 0x04
#define FLAG_GROUP_17 0x17

enum {
    /* group 0x04 */
    INTRO_FLAG_4E9 = 0xE9,
    INTRO_FLAG_4EB = 0xEB, /* set: end the intro right away */
    INTRO_FLAG_4FB = 0xFB,
    INTRO_FLAG_4FD = 0xFD, /* intro is held up by another cutscene or a busy player */
    INTRO_FLAG_4FF = 0xFF,
    /* group 0x17 */
    INTRO_FLAG_1700 = 0x00,
    INTRO_FLAG_PET_DISABLED = 0x07,
    INTRO_FLAG_1739 = 0x39
};

/* Steps of the intro, kept in the scene's first byte. */
enum { STEP_SETUP = 0, STEP_FIRST_ANIM = 1, STEP_DISABLE_PET = 2, STEP_WAIT = 3, STEP_CLOSING_START = 4 };

enum {
    WAIT_FRAMES = 90,
    CLOSING_FRAMES = 40,
    CLOSING_UNK_07_START = 4,
    CLOSING_UNK_08_START = 2 /* also the value the scene is left with when the intro ends */
};

/* The out-parameters of the functions below receive the values that the intro's calls
 * hand on to its caller. Each is stored right where its call happens, so that a later
 * call which sets the same value still wins. */

/* True while another cutscene script is running or the overworld player is busy. */
static bool is_intro_blocked(u32 *work_value, u32 *script_check) {
    u32 at_script;
    OwBusyQuery query;

    at_script = cutscene_isAtOriginalScriptPos();
    *script_check = at_script;
    if (at_script != 0) {
        return true;
    }

    at_script = cutscene_checkOriginalCutsceneScriptPos();
    *script_check = at_script;
    if (at_script != 0) {
        return true;
    }

    query = owPlayer_queryBusy();
    *work_value = (uintptr_t)query.game_state;
    return query.busy != 0;
}

/* Run one frame of the intro's steps. Steps fall through into the next one as soon
 * as they finish. Returns false once the intro should be torn down. */
static bool step_intro(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *scene, u32 *work_value, u32 *script_check,
                       u32 *flag_location, bool *animation_loaded) {
    EventFlagByte end_flag;
    u32 state;

    end_flag = story_flag_test_from_immediate(FLAG_GROUP_04, INTRO_FLAG_4EB);
    *work_value = end_flag.mask;
    *flag_location = end_flag.address;
    if (end_flag.value & end_flag.mask) {
        return false;
    }

    state = scene->unk_00;

    if (state == STEP_SETUP) {
        call_sub_80842D8(scene);
        pick_bbs_choice((Rec_lookup_object_table_byte_object *)scene);
        scene->unk_00 = ++state;
        call_reqBBS_setFlag_e17b0f7_8140A00();
    }

    /* first animation, until timer 16 runs out */
    if (state <= STEP_FIRST_ANIM) {
        if (scene->unk_14 != 0) {
            if (--scene->unk_14 != 0) {
                update_chatbox_runner(scene->unk_14, (OverworldMapObject *)scene, script_check);
            }
        }

        if (--scene->unk_16 != 0) {
            *animation_loaded = step_staged_gfx_anim_with_divided_value(scene, flag_location);
            return true;
        }
        scene->unk_00 = ++state;
        scene->unk_02 = 0;
    }

    /* disable the PET and start the wait */
    if (state <= STEP_DISABLE_PET) {
        story_flag_set_from_immediate(FLAG_GROUP_17, INTRO_FLAG_PET_DISABLED);
        story_flag_set_from_immediate(FLAG_GROUP_17, INTRO_FLAG_1739);
        story_flag_set_from_immediate(FLAG_GROUP_04, INTRO_FLAG_4FF);
        scene->unk_14 = WAIT_FRAMES;
        scene->unk_08 = 0;
        *flag_location = place_object_next_to_player((Rec_place_object_next_to_player_object *)scene);
        scene->unk_00 = ++state;
    }

    /* wait on timer 14; the step is advanced by the closing start */
    if (state <= STEP_WAIT) {
        if (--scene->unk_14 != 0) {
            update_countdown((OverworldMapObject *)scene, script_check, flag_location);
            return true;
        }
    }

    /* start the closing animation */
    if (state <= STEP_CLOSING_START) {
        scene->unk_12 = CLOSING_FRAMES;
        scene->unk_07 = CLOSING_UNK_07_START;
        scene->unk_00 = ++state;
        scene->unk_01 = 0;
        scene->unk_08 = CLOSING_UNK_08_START;
    }

    /* closing animation */
    if (--scene->unk_12 != 0) {
        call_load_gfx_anim_8083FFC(scene);
        return true;
    }
    return false;
}

/* Reset the scene's state and release everything the intro held. */
static void end_intro(Rec_end_intro_scene *scene, u32 *work_value, u32 *flag_location) {
    BbsClearResult cleared;

    call_load_gfx_anim_8084068();
    scene->unk_08 = CLOSING_UNK_08_START;
    scene->unk_00 = 0;
    scene->unk_01 = 0;
    scene->unk_02 = 0;
    scene->unk_03 = 0;
    scene->unk_07 = 0;
    story_flag_clear_from_immediate(FLAG_GROUP_17, INTRO_FLAG_PET_DISABLED);
    story_flag_clear_from_immediate(FLAG_GROUP_17, INTRO_FLAG_1739);
    story_flag_clear_from_immediate(FLAG_GROUP_04, INTRO_FLAG_4E9);
    story_flag_clear_from_immediate(FLAG_GROUP_04, INTRO_FLAG_4EB);
    story_flag_clear_from_immediate(FLAG_GROUP_17, INTRO_FLAG_1700);
    story_flag_clear_from_immediate(FLAG_GROUP_04, INTRO_FLAG_4FB);
    story_flag_clear_from_immediate(FLAG_GROUP_04, INTRO_FLAG_4FF);
    cleared = bbs_clear_request_flag();
    *work_value = cleared.cleared_mask;
    *flag_location = cleared.slot_position;
}

/* Per-frame update of the intro cutscene. Returns 1 while it is still going, 0 when done. */
static u32 run_intro_state_machine(u32 *work_value, u32 *script_check, u32 *flag_location, bool *animation_loaded) {
    Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *scene =
        (Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *)scenarioStateBlockPtr_8083C38;
    EventFlagByte busy_flag;

    /* hold the intro until the game is free to run it */
    if (is_intro_blocked(work_value, script_check)) {
        *work_value = copy_record_to_staging((BattleObject *)scene);
        busy_flag = story_flag_set_from_immediate(FLAG_GROUP_04, INTRO_FLAG_4FD);
        *work_value = busy_flag.mask;
        *flag_location = busy_flag.address;
        return 1;
    }
    story_flag_clear_from_immediate(FLAG_GROUP_04, INTRO_FLAG_4FD);

    if (step_intro(scene, work_value, script_check, flag_location, animation_loaded)) {
        *work_value = copy_record_to_staging((BattleObject *)scene);
        return 1;
    }

    end_intro((Rec_end_intro_scene *)scene, work_value, flag_location);
    return 0;
}

/* cutscene_runIntroStateMachine_8083DF0(r7) -> nz: Z set once the intro has ended */
Next cutscene_runIntroStateMachine_8083DF0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    bool animation_loaded = false;
    R0 = run_intro_state_machine(&R1, &R2, &R3, &animation_loaded);
    /* an animation load leaves r9 and r12 there */
    R2 = set_or_kept(animation_loaded, R9, R2), R3 = set_or_kept(animation_loaded, R12, R3);
    R2 ^= (R2 ^ R9) & -(u32)(R0 == 0); /* unloading the animations puts r9 back through r2 */
    SET_FLAGS_NZ(R0);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── cutscene_resetScenarioStateAndFlags_8083F34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_eStruct_callback_and_clear(void);

void load_two_gfx_anims(void);
/* generated wrapper: load_gfx_anim_8084068 calls its typed function load_two_gfx_anims directly (C values, no guest registers) */
static inline void call_load_gfx_anim_8084068_sub_8083F34(void) {
    load_two_gfx_anims();
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
BbsClearResult bbs_clear_request_flag(void);

/* Event flags cleared when this state is reset, each given as high byte and low byte. */
#define EVENT_PET_DISABLED_HI 0x17
#define EVENT_PET_DISABLED_LO 0x07
#define EVENT_4E9_HI          0x04
#define EVENT_4E9_LO          0xE9
#define EVENT_4EB_HI          0x04
#define EVENT_4EB_LO          0xEB
#define EVENT_4FB_HI          0x04
#define EVENT_4FB_LO          0xFB

enum {
    SCENARIO_FIELD_08_RESET = 2 /* value byte 8 of the scenario state block is reset to */
};

/* Reset the scenario state block after running the pending event callback and reloading
 * graphics, then clear the PET-disabled and related event flags and the BBS request flag. */
static BbsClearResult reset_scenario_state(void) {
    Rec_reset_state_8083F34_state *state = scenarioStateBlockPtr_8083C38;

    run_eStruct_callback_and_clear();
    call_load_gfx_anim_8084068_sub_8083F34();

    state->unk_08 = SCENARIO_FIELD_08_RESET;
    state->unk_00 = 0;
    state->unk_01 = 0;
    state->unk_02 = 0;
    state->unk_03 = 0;
    state->unk_07 = 0;

    story_flag_clear_from_immediate(EVENT_PET_DISABLED_HI, EVENT_PET_DISABLED_LO);
    story_flag_clear_from_immediate(EVENT_4E9_HI, EVENT_4E9_LO);
    story_flag_clear_from_immediate(EVENT_4EB_HI, EVENT_4EB_LO);
    story_flag_clear_from_immediate(EVENT_4FB_HI, EVENT_4FB_LO);
    return bbs_clear_request_flag();
}

/* cutscene_resetScenarioStateAndFlags_8083F34() -> r1, r3 as the
 * BBS flag clear leaves them; N/Z are set for a result of 0 */
Next cutscene_resetScenarioStateAndFlags_8083F34(void) {
    u32 saved_r5 = R5;
    BbsClearResult out = reset_scenario_state();
    R1 = out.cleared_mask, R5 = saved_r5;
    R2 = R9; /* loading the animations puts r9 back through r2 */
    R3 = out.slot_position;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── chatbox_tickRunnerSetupAndCallback_8083F80 ── */
InitEStructResult init_eStruct200a6a0(u32 first_word, u32 second_word, u32 third_word);
void run_eStruct_callback_and_clear(void);

enum {
    STEP_SETUP_RUNNER = 0,
    STEP_RUN_CALLBACK = 1,
    RUN_CALLBACK_COUNTER = 1 /* the callback runs once the counter is this low */
};

/* Two-step sequence: first set up the eStruct200a6a0 runner with the chatbox
 * handlers, then on a later call run its callback once `counter` has dropped
 * to RUN_CALLBACK_COUNTER or below, and start over.
 * The object's Index byte holds the step.
 * `setupWord` receives the third word stored in the runner, on the setup step only. */
void update_chatbox_runner(s32 counter, OverworldMapObject *obj, u32 *setupWord) {
    u32 step = obj->Index;

    if (step == STEP_SETUP_RUNNER) {
        InitEStructResult setup =
            init_eStruct200a6a0(A_chatbox_dispatchTable_804C058 + 1, A_chatbox_clearEventAndRenderFlag_804C074 + 1, 0);
        *setupWord = setup.struct_word_0C;
        obj->Index = STEP_RUN_CALLBACK;
    } else if (counter <= RUN_CALLBACK_COUNTER) {
        run_eStruct_callback_and_clear();
        obj->Index = STEP_SETUP_RUNNER;
    }
}

/* chatbox_tickRunnerSetupAndCallback_8083F80(r0 = counter, r5 = state object) */
Next chatbox_tickRunnerSetupAndCallback_8083F80(void) {
    u32 kept_r5 = R5;
    u32 savedR4 = R4, savedR6 = R6; /* the caller keeps them across the callback */
    update_chatbox_runner((s32)R0, G(OverworldMapObject, R5), &R2);
    R4 = savedR4;
    R6 = savedR6;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_startDispatchEntry ── */
InitEStructResult init_eStruct200a6a0(u32 first_word, u32 second_word, u32 third_word);

/* Set up the eStruct200a6a0 state that starts the chatbox, using the chatbox
 * dispatch table and its companion routine. The third word is 0.
 * Returns what the initializer hands back. */
InitEStructResult start_chatbox_dispatch_entry(void) {
    /* both literals carry the +1 (Thumb bit), as in the original's literal pool */
    return init_eStruct200a6a0(A_chatbox_dispatchTable_804C058 + 1, A_chatbox_clearEventAndRenderFlag_804C074 + 1, 0);
}

/* chatbox_startDispatchEntry() -> r1, r2 (as left by Initialize_eStruct200a6a0) */
Next chatbox_startDispatchEntry(void) {
    InitEStructResult result = start_chatbox_dispatch_entry();
    R1 = result.second_word;
    R2 = result.struct_word_0C;
    RETURN_TO_CALLER();
}

/* ── load_gfx_anim_8083FC0 ── */
u32 divide_source_value(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object);
void load_gfx_anim(const Rec_load_gfx_anim_script *script);

/* Object fields used by this animation routine (byte offsets into the object at r5). */
#define ANIM_LAST_STAGE 5

/* Per-frame step of a staged graphics animation.
 * On the first call (init flag clear) it runs the one-time setup in uses_svc_8084308.
 * Each frame it counts the timer down. When the timer reaches zero it loads the current
 * stage's two GFX animations, clears the init flag, and advances the stage up to 5.
 * divided_value is set from the last store_value_div5 call; it stays as it is when there is none.
 * Returns whether it loaded the animations. */
bool step_staged_gfx_anim_with_divided_value(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *obj, u32 *divided_value) {
    u8 initDone = obj->unk_02;
    if (initDone == 0) {
        *divided_value = divide_source_value(obj);
        obj->unk_02 = initDone + 1;
    }

    if (--obj->unk_10 != 0) {
        return false;
    }

    u32 stage = obj->unk_07;
    load_gfx_anim(gfxAnimStagePtrsA_8084040[stage]);
    load_gfx_anim(gfxAnimStagePtrsB_8084054[stage]);
    obj->unk_02 = 0;

    if (stage < ANIM_LAST_STAGE) {
        obj->unk_07 = stage + 1;
    }
    return true;
}

/* The same for callers that do not need divided_value. */
void step_staged_gfx_anim(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *obj) {
    u32 divided_value = 0;
    step_staged_gfx_anim_with_divided_value(obj, &divided_value);
}

/* load_gfx_anim_8083FC0(r5 = object); r2 and r3 are what the callees leave */
Next load_gfx_anim_8083FC0(void) {
    bool loaded = step_staged_gfx_anim_with_divided_value(G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, R5), &R3);
    R2 = set_or_kept(loaded, R9, R2); /* an animation load leaves these two there */
    R3 = set_or_kept(loaded, R12, R3);
    RETURN_TO_CALLER();
}

/* ── load_gfx_anim_8083FFC ── */
void load_gfx_anim(const Rec_load_gfx_anim_script *script);

#define STEP_DELAY_FRAMES 5

/* The two values that loading a step's graphics animations leaves for the caller. */
typedef struct {
    u32 first;
    u32 second;
} StepGfxAnimLeftovers;

/* After a delay of STEP_DELAY_FRAMES calls, load the current step's pair of
 * graphics animations and move on to the next lower step (stays at step 0).
 * Returns true on the call that loads them.
 * unk_01: 0 until the delay has been armed; unk_07: animation step;
 * unk_10: calls left before the step is shown. */
static bool advance_gfx_anim_step(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *state) {
    u32 started = state->unk_01;
    if (started == 0) {
        state->unk_10 = STEP_DELAY_FRAMES;
        state->unk_01 = started + 1;
    }

    if (--state->unk_10 != 0) {
        return false;
    }

    u32 step = state->unk_07;
    /* the table entries are script addresses stored as plain numbers */
    load_gfx_anim(gfxAnimStagePtrsA_8084040[step]);
    load_gfx_anim(gfxAnimStagePtrsB_8084054[step]);

    /* re-arm the delay on the next call */
    state->unk_01 = 0;
    if (step != 0) {
        state->unk_07 = step - 1;
    }
    return true;
}

void step_gfx_anim_load_gfx_anim_8083FFC(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *state) {
    advance_gfx_anim_step(state);
}

/* Run one call of the step timer. The leftover values stay as they were unless
 * the animations were loaded, which replaces them with the loader's values. */
static StepGfxAnimLeftovers step_gfx_anim_with_leftovers(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *state,
                                                         StepGfxAnimLeftovers current,
                                                         StepGfxAnimLeftovers after_load) {
    if (advance_gfx_anim_step(state)) {
        return after_load;
    }
    return current;
}

/* load_gfx_anim_8083FFC(r5 = animation state) */
Next load_gfx_anim_8083FFC(void) {
    StepGfxAnimLeftovers result =
        step_gfx_anim_with_leftovers(G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, R5),
                                     (StepGfxAnimLeftovers){R2, R3}, (StepGfxAnimLeftovers){R9, R12});
    R2 = result.first;
    R3 = result.second;
    RETURN_TO_CALLER();
}

/* ── load_gfx_anim_8084068 ── */
void load_gfx_anim(const Rec_load_gfx_anim_script *script);

/* Load the two animated graphics sets used here: byte_8140BAC, then byte_8140BF0. */
void load_two_gfx_anims(void) {
    load_gfx_anim(byte_8140BAC);
    load_gfx_anim(byte_8140BF0);
}

/* load_gfx_anim_8084068() -> r2 r8..r12 as left by loading the second set, r5 unchanged */
Next load_gfx_anim_8084068(void) {
    u32 entry_r9 = R9;
    load_two_gfx_anims();
    R2 = entry_r9;
    RETURN_TO_CALLER();
}

/* ── sub_8084080 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapObjectSetPosition spawn_explosion_map_objects(Rec_object_offset_point_object *context);
/* generated wrapper: ow_spawnFiveMapObjectSet_80841F0 calls its typed function spawn_map_object_set directly (C values, no guest registers) */
static inline Rec_object_offset_point_object *call_sub_80841F0(Rec_object_offset_point_object *context, u32 *y,
                                                               u32 *z) {
    MapObjectSetPosition set_position = spawn_explosion_map_objects(context);
    *z = set_position.z;
    *y = set_position.y;
    return context;
}

enum {
    PHASE_IDLE = 0,     /* needs setup */
    PHASE_COUNTING = 1, /* counting down */
    PHASE_FINISHED = 2,
    PHASE_FRAMES = 0x3C, /* length of one countdown */
    CYCLES_NEEDED = 1    /* countdowns before the object is finished */
};

/* The object's byte-wide timers, layout as this function uses it. */
typedef struct {
    u8 pad_00[15];
    u8 SideTimer;  /* independent timer, ticks down to 0 */
    u8 PhaseTimer; /* frames left in the current countdown */
} CountdownTimers;

/* Run one frame of the object's countdown: set it up if idle, tick it, and
 * mark it finished once enough countdowns have elapsed.
 * SpriteOffset holds the countdown phase, CurAction the countdowns completed.
 * y is set from the last spawn_map_object_set call; it stays as it is when there is none.
 * z is set from the last spawn_explosion_map_objects call; it stays as it is when there is none. */
void update_countdown(OverworldMapObject *obj, u32 *y, u32 *z) {
    s32 phase = obj->SpriteOffset;

    if (phase == PHASE_IDLE) {
        /* Setup keeps the caller's phase value; only the object pointer is taken back. */
        obj = (OverworldMapObject *)call_sub_80841F0((Rec_object_offset_point_object *)obj, y, z);
        ((CountdownTimers *)obj)->PhaseTimer = PHASE_FRAMES;
        phase += 1;
        obj->SpriteOffset = phase;
    }

    CountdownTimers *timers = (CountdownTimers *)obj;

    if (phase <= PHASE_COUNTING) {
        if (--timers->PhaseTimer == 0) {
            u32 cycles = obj->CurAction + 1;
            obj->CurAction = cycles;

            if (cycles >= CYCLES_NEEDED) {
                obj->SpriteOffset = PHASE_FINISHED;
                obj->CurAction = 0;
            } else {
                obj->SpriteOffset = PHASE_IDLE;
            }
        }
    }

    if (timers->SideTimer != 0) {
        timers->SideTimer--;
    }
}

/* sub_8084080(r5 = object); r2/r3 are left as the setup call leaves them, if it runs */
Next sub_8084080(void) {
    u32 savedR4 = R4;
    OverworldMapObject *obj = G(OverworldMapObject, R5);
    update_countdown(obj, &R2, &R3);
    R4 = savedR4; /* the setup call may change r4/r5; the original restores both */
    R5 = (u32)(uintptr_t)obj;
    RETURN_TO_CALLER();
}

/* ── struct_copy_80840C4 ── */
enum {
    LEADING_BYTES_struct_copy_80840C4 = 0x0F, /* byte run at the start of the record */
    SKIPPED_BYTE = 0x06,                      /* the one byte of that run that is not copied */
};

/* Copy the game record at `src` into the staging buffer at unk_2000AC0.
 * The record is treated as a battle object. The leading bytes keep their offsets
 * (one byte is skipped); the later bytes, halfwords and words move further into
 * the buffer.
 * Returns the last word copied. */
u32 copy_record_to_staging(BattleObject *src) {
    BattleObject *staging = (BattleObject *)&unk_2000AC0;
    const u8 *src_bytes = (const u8 *)src;
    u8 *staging_bytes = (u8 *)staging;
    u32 i;

    for (i = 0; i < SKIPPED_BYTE; i++) {
        staging_bytes[i] = src_bytes[i];
    }
    for (i = SKIPPED_BYTE + 1; i < LEADING_BYTES_struct_copy_80840C4; i++) {
        staging_bytes[i] = src_bytes[i];
    }

    staging->MoveToFuturePanelStepTimer = src->ContactState;
    staging->AIType = src->CurAnim;

    staging->Timer = src->PanelXY;
    staging->Timer2 = src->FuturePanelXY;
    staging->HP = src->AllianceAndDirectionFlip;

    /* These two are copied as whole words, starting at byte-sized members. */
    staging->NameIDAndChip = *(const u32 *)&src->PreventAnim;

    u32 last_word = *(const u32 *)&src->ContactPanelOffsetX;
    staging->DamageAndStaminaDamageCounterDisabler = last_word;
    return last_word;
}

/* struct_copy_80840C4(source record) -> last word copied */
Next struct_copy_80840C4(void) {
    R1 = copy_record_to_staging(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── struct_copy_8084120 ── */

enum {
    LEADING_BYTES = 6, /* bytes before the skipped byte */
    MIDDLE_BYTES = 8   /* bytes after the skipped byte */
};

void copy_packed_record(PackedRecord *dest) {
    const SavedRecord *record = (SavedRecord *)&unk_2000AC0;
    PackedRecord *packed = dest;
    u32 i;

    /* Leading bytes keep their offsets */
    for (i = 0; i < LEADING_BYTES; i++) {
        packed->unk_00[i] = record->unk_00[i];
    }
    for (i = 0; i < MIDDLE_BYTES; i++) {
        packed->unk_07[i] = record->unk_07[i];
    }

    /* The remaining fields move down to close the gap in the source record */
    packed->unk_0F = record->unk_1E;
    packed->unk_10 = record->unk_1F;

    packed->unk_12 = record->unk_20;
    packed->unk_14 = record->unk_22;
    packed->unk_16 = record->unk_24;

    packed->unk_18 = record->unk_28;
    packed->unk_1C = record->unk_2C;
}

/* struct_copy_8084120(r5 = destination buffer) */
Next struct_copy_8084120(void) {
    copy_packed_record(G(PackedRecord, R5));
    RETURN_TO_CALLER();
}

/* ── ow_pickNonRepeatingRandomChoice_8084180 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 lookup_object_table_byte(Rec_lookup_object_table_byte_object *object);
/* generated wrapper: ow_getTableByteByMapNumber_80841B0 calls its typed function lookup_object_table_byte directly (C values, no guest registers) */
static inline u32 call_sub_80841B0(Rec_lookup_object_table_byte_object *object) {
    return lookup_object_table_byte(object);
}

RandomChoiceRecord roll_random_choice(u32 choice_count);
/* generated wrapper: reqBBS_81409D0 calls its typed function random_byte_divide directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409D0(u32 divisor_raw, u32 *shifted_seed) {
    RandomChoiceRecord choice_record = roll_random_choice(divisor_raw);
    *shifted_seed = choice_record.shifted_seed;
    return choice_record.division.remainder;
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
 * Event flag 0x4DF forces choice 1.
 * shifted_seed is set from the last random_byte_divide call. */
void pick_bbs_choice_with_shifted_seed(Rec_lookup_object_table_byte_object *state, u32 *shifted_seed) {
    u32 previous = call_sub_80841B0(state);
    u32 choice = call_reqBBS_81409D0(BBS_REQUEST_CHOICE, shifted_seed);

    if (choice == previous) {
        if (choice == BBS_LAST_CHOICE) {
            choice = 0;
        } else {
            choice++;
        }
    }
    state->unk_05 = choice;

    if (!call_TestEventFlagFromImmediate_sub_8084180(EVENT_4DF >> 8, EVENT_4DF & 0xFF)) { /* flag is set */
        state->unk_05 = 1;
    }
}

/* The same for callers that do not need shifted_seed. */
void pick_bbs_choice(Rec_lookup_object_table_byte_object *state) {
    u32 shifted_seed = 0;
    pick_bbs_choice_with_shifted_seed(state, &shifted_seed);
}

/* ow_pickNonRepeatingRandomChoice_8084180(r5 = state); r2 and r7 are left as the callees set them */
Next ow_pickNonRepeatingRandomChoice_8084180(void) {
    pick_bbs_choice_with_shifted_seed(G(Rec_lookup_object_table_byte_object, R5), &R2);
    RETURN_TO_CALLER();
}

/* ── ow_getTableByteByMapNumber_80841B0 ── */

/* Return the table entry for this object. The table is ow_avoidedChoiceTableMap0_80841D8 when the
 * current map number is 0, byte_80841DE when it is 1, and ow_objectByteTableOtherMaps_80841E7 otherwise. */
u8 lookup_object_table_byte(Rec_lookup_object_table_byte_object *object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_number = game_state->MapNumber;
    const u8 *table;

    if (map_number == 0) {
        table = ow_avoidedChoiceTableMap0_80841D8;
    } else if (map_number == 1) {
        table = byte_80841DE;
    } else {
        table = ow_objectByteTableOtherMaps_80841E7;
    }

    return table[object->unk_04];
}

/* ow_getTableByteByMapNumber_80841B0(r5 = object) -> r0 = table byte */
Next ow_getTableByteByMapNumber_80841B0(void) {
    R0 = lookup_object_table_byte(G(Rec_lookup_object_table_byte_object, R5));
    RETURN_TO_CALLER();
}

/* ── ow_spawnFiveMapObjectSet_80841F0 ── */
OffsetPoint_ow_computeAdjacentPointForObject_8084258 object_offset_point(u32 index,
                                                                         Rec_object_offset_point_object *object);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);

#define MAP_OBJECT_COUNT 5
#define MAP_OBJECT_TYPE  5
#define MAP_OBJECT_Z     (0x10 << 16) /* 16.0 in 16.16 fixed point */

/* The Y and Z that the last spawn of the set was given. */

/* Spawn the five map objects of type 5, each at the point beside the context object that
 * object_offset_point gives for its index. */
MapObjectSetPosition spawn_explosion_map_objects(Rec_object_offset_point_object *context) {
    MapObjectSetPosition last = {0, MAP_OBJECT_Z};

    for (s32 index = 0; index < MAP_OBJECT_COUNT; index++) {
        OffsetPoint_ow_computeAdjacentPointForObject_8084258 point = object_offset_point(index, context);
        last.y = point.y;
        spawn_overworld_map_object(MAP_OBJECT_TYPE, point.x, last.y, last.z, index, 0);
    }
    return last;
}

/* Spawn the set of map objects around the context object; returns the context pointer. */
Rec_object_offset_point_object *spawn_map_object_set(Rec_object_offset_point_object *context) {
    spawn_explosion_map_objects(context);
    return context;
}

/* ow_spawnFiveMapObjectSet_80841F0(r5) -> r2, r3 (as given to the last spawn), r4 and r5 (unchanged) */
Next ow_spawnFiveMapObjectSet_80841F0(void) {
    MapObjectSetPosition last = spawn_explosion_map_objects(G(Rec_object_offset_point_object, R5));
    R2 = last.y;
    R3 = last.z;
    RETURN_TO_CALLER();
}

/* ── ow_placeObjectNextToPlayer_8084214 ── */
OWPlayerCoords read_ow_player_coords(void);

#define OW_PLACE_OFFSET 0xC80000u /* 0xC8 units in 16.16 fixed point */

/* Side of the player on which the object is placed; any other value means +Y. */
enum { PLACE_SIDE_NEG_X = 0, PLACE_SIDE_NEG_Y = 1, PLACE_SIDE_POS_X = 2 };

/* Position an overworld object one step (0xC8 units) from the player, on the
 * side given by its direction byte, and store the result in its X and Y. */
OWPlacement place_beside_player(Rec_place_object_next_to_player_object *object) {
    OWPlayerCoords player = read_ow_player_coords();
    u32 x = player.x;
    u32 y = player.y;

    switch (object->unk_05) {
    case PLACE_SIDE_NEG_X:
        x -= OW_PLACE_OFFSET;
        break;
    case PLACE_SIDE_NEG_Y:
        y -= OW_PLACE_OFFSET;
        break;
    case PLACE_SIDE_POS_X:
        x += OW_PLACE_OFFSET;
        break;
    default:
        y += OW_PLACE_OFFSET;
        break;
    }

    object->unk_18 = x;
    object->unk_1C = y;
    return (OWPlacement){OW_PLACE_OFFSET, player.z};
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
OffsetPoint_ow_computeAdjacentPointForObject_8084258 object_offset_point(u32 index,
                                                                         Rec_object_offset_point_object *object) {
    u32 orientation = object->unk_05;
    u32 offset = objAdjacentPixelOffsets[index] << 16;
    OffsetPoint_ow_computeAdjacentPointForObject_8084258 point;

    point.x = object->unk_18;
    point.y = object->unk_1C;

    if (orientation == ORIENTATION_ALONG_Y_A || orientation == ORIENTATION_ALONG_Y_B) {
        point.y += offset;
    } else {
        point.x += offset;
    }

    point.x -= POINT_SHIFT;
    point.y += POINT_SHIFT;
    return point;
}

/* ow_computeAdjacentPointForObject_8084258(r0 = offset table index, r5 = object) -> r0 = x, r1 = y */
Next ow_computeAdjacentPointForObject_8084258(void) {
    OffsetPoint_ow_computeAdjacentPointForObject_8084258 point =
        object_offset_point(R0, G(Rec_object_offset_point_object, R5));
    R0 = point.x;
    R1 = point.y;
    RETURN_TO_CALLER();
}

/* ── battle_drainPetNaviHp_808429C ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
NaviHp get_max_and_cur_hp(u32 which_navi);
void cap_navi_stat_and_store(u32 navi, u32 value);

#define SFX_HP_DRAIN 0x6B

enum { OVERWORLD_DRAIN_HP = 100, NORMAL_DRAIN_HP = 10 };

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
    cap_navi_stat_and_store(0, new_hp); /* set current HP */
}

Next battle_drainPetNaviHp_808429C(void) {
    drain_navi_hp(R2);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── battleObject_loadKindTableValues_80842D8 ── */
/* The tables are grouped by map number: map 0's rows come first, then map 1's,
 * then the rows shared by every later map. */
enum {
    MAP_ONE_ROW_OFFSET = 6,         /* from map 0's rows to map 1's */
    LATER_MAPS_EXTRA_ROW_OFFSET = 9 /* from map 1's rows to the later maps' */
};

/* Load the object's two per-kind values from byte_8140A74 / byte_8140A8C.
 * The row is the object's kind, shifted by the current map number's group. */
void load_object_table_values(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object) {
    u32 row = object->unk_04;
    u32 map_number = eToolkit.GameStatePtr->MapNumber;

    if (map_number != 0) {
        row += MAP_ONE_ROW_OFFSET;
        if (map_number != 1) {
            row += LATER_MAPS_EXTRA_ROW_OFFSET;
        }
    }

    object->unk_14 = byte_8140A74[row];

    u32 value2 = byte_8140A8C[row];
    object->unk_16 = value2;
    object->unk_0B = value2; /* byte copy of the second value */
}

/* battleObject_loadKindTableValues_80842D8(r5 = object, r10 = toolkit) */
Next battleObject_loadKindTableValues_80842D8(void) {
    load_object_table_values(G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, R5));
    RETURN_TO_CALLER();
}

/* ── uses_svc_8084308 ── */
enum {
    SOURCE_VALUE_DIVISOR = 5 /* the stored value is the source byte divided by this */
};

/* Divide the object's source byte by 5 and store the quotient in both result bytes.
 * Returns the magnitude of the quotient, as the BIOS Div service reports it. */
u32 divide_source_value(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object) {
    BiosDivision division = bios_divide(object->unk_0B, SOURCE_VALUE_DIVISOR);
    object->unk_10 = division.quotient;
    object->unk_0D = division.quotient;
    return division.magnitude;
}

/* Store a fifth of the object's source byte in both result bytes. */
void store_value_div5(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state *object) {
    divide_source_value(object);
}

/* uses_svc_8084308(r5 = object) -> r2 untouched, r3 = quotient magnitude */
Next uses_svc_8084308(void) {
    R3 = divide_source_value(G(Rec_step_gfx_anim_load_gfx_anim_8083FFC_state, R5));
    RETURN_TO_CALLER();
}

/* ── initBattleFieldTable ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

enum {
    BATTLE_FIELD_TABLE_INDEX = 9 /* entry of the 20-byte table used for the field */
};

/* Look up the battle field's table entry and store its address as the
 * cutscene state's default script table. Returns the lookup's result. */
static Indexed20ByteEntry init_battle_field_table(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(BATTLE_FIELD_TABLE_INDEX);

    cutscene->DefaultScriptTable = entry.entry_address;
    return entry;
}

Next initBattleFieldTable(void) {
    Indexed20ByteEntry entry = init_battle_field_table(G(CutsceneState, R5));
    R2 = entry.byte_offset;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── battleObject_setupFromSetupTableEntry_8086600 ── */
enum {
    NO_ENTER_MAP_FADE = 0xFF,    /* entry value meaning "leave the map-enter fade as it is" */
    ENTER_MAP_FADE_PARAM2 = 0x10 /* second fade parameter stored along with the entry's first one */
};

/* Look up the setup table entry by the object's index, remember the entry
 * and copy three of its bytes into the object. If the entry has a map-enter
 * fade, store both fade parameters in the game state. */
static GameState *setup_from_table_entry(CutsceneState *cutscene) {
    GameState *result;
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

    result = state;
    return result;
}

Next battleObject_setupFromSetupTableEntry_8086600(void) {
    GameState *result = setup_from_table_entry(G(CutsceneState, R5));
    R2 = (uintptr_t)result;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutscene_tickRepeatingSfxWhileFlag80_8086854 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CHATBOX_FLAG_BEEP = 0x80, /* chatbox flag that keeps the periodic sound running */
    BEEP_SOUND = 0xCD,
    BEEP_PERIOD = 0x40 /* frames between sounds */
};

/* layout of unk_2011A90 as this function uses it: only the countdown byte is known here */
typedef struct {
    u8 pad_00[3];
    u8 BeepTimer; /* calls left until the next sound */
} ChatboxBeepRecord;

typedef struct {
    u32 active; /* 1 while the chatbox flag is set */
    bool carry, overflow;
} ChatboxBeepResult;

/* While the chatbox flag is set, play a sound every BEEP_PERIOD calls.
 * *state_addr is only written when the flag is set. carry and overflow stay as passed in when the flag is
 * clear; otherwise they come from the countdown, or from queueing the sound when one is played. */
static ChatboxBeepResult tick_chatbox_beep(u32 sound_param, u32 *state_addr, bool carry, bool overflow) {
    ChatboxBeepResult result = {0, carry, overflow};
    ChatboxBeepRecord *record;
    u32 timer;

    if (chatbox_mask_eFlags(CHATBOX_FLAG_BEEP) == 0) {
        return result;
    }

    *state_addr = A_unk_2011A90;
    record = (ChatboxBeepRecord *)&unk_2011A90;
    timer = record->BeepTimer;
    result.carry = timer >= 1; /* no borrow from the decrement */
    result.overflow = false;   /* a byte minus one never overflows */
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

Next cutscene_tickRepeatingSfxWhileFlag80_8086854(void) {
    u32 state_addr = R3;
    ChatboxBeepResult result = tick_chatbox_beep(R2, &state_addr, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.active;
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
    return (WarpTarget){y, z};
}

/* dead_8086B7C(r10 = toolkit) -> r1, r2 = y, z as passed on; r3 = the overworld player state block */
Next dead_8086B7C(void) {
    WarpTarget target = warp_player_to_indexed_position();
    R1 = target.y;
    R2 = target.z;
    R3 = A_eStruct200ace0;
    SET_FLAGS_NZ(0); /* the original ends with `mov r0, #0` */
    RETURN_TO_CALLER();
}

/* ── cutscene_setStateBlockValueThree_8086C08 ── */
#define UNK_2011A90_STATE_BYTE 0x7
#define UNK_2011A90_STATE_3    3

/* Set the cutscene state block to state 3. */
static u32 set_unk_2011A90_state_3(void) {
    u32 result;
    result = UNK_2011A90_STATE_3;
    ((u8 *)&unk_2011A90)[UNK_2011A90_STATE_BYTE] = result;
    return result;
}

Next cutscene_setStateBlockValueThree_8086C08(void) {
    u32 result = set_unk_2011A90_state_3();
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
enum { RANGE_A = 0, RANGE_B = 1, RANGE_C = 2, RANGE_D = 3 };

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
    u32 flagMask;  /* bit mask of the last flag tested or set */
    u32 remaining; /* loop counter of the last range test */
    u32 flagByte;  /* address of the byte holding that flag */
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
    if (gameState->MapGroup == MAP_GROUP_OVERWORLD) {
        firstRange = RANGE_D;
    } else {
        firstRange = gameState->MapNumber;
    }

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
        if (is_flag_range_set(RANGE_D_FIRST_FLAG, RANGE_D_LENGTH, &result)) {
            swap_event_flags(RANGE_D_CLEARED_FLAG, RANGE_D_SET_FLAG, &result);
        }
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

/* battleEffect_clearBbsRequestFlag_8086CE4(r10 = toolkit) -> r0 = 0, flags from r0 */
Next battleEffect_clearBbsRequestFlag_8086CE4(void) {
    BbsClearResult cleared;
    R0 = clear_bbs_request_flag(&cleared);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── dead_8086CF4 ── */
SoundQueueFlags sound_8000672_impl(u32 sound_index, u32 param1, u32 param2);
SoundQueueFlags push_sfx_request(u32 sfx_id, u32 request_arg);

enum {
    QUEUED_MAP_SFX = 0x11,         /* sound effect queued on that map group */
    OTHER_MAPS_SOUND_INDEX = 0x1F, /* sound-table entry used on every other map group */
    OTHER_MAPS_SOUND_PARAM = 0x100
};

/* The two values, besides the flags, that callers find after the sound call. */
typedef struct {
    u32 sound_value;   /* the map group, or the parameter given to the smash handler */
    u32 context_value; /* the incoming value, or the toolkit address after the smash handler */
} MapSfxResult;

/* Play a map-dependent sound effect: one map group queues its own sound through
 * the volume-aware SFX queue; every other map group dispatches a sound-table
 * entry through the smash handler. */
static MapSfxResult play_map_dependent_sfx(u32 request_arg, u32 context_value) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;

    if (map_group == MAP_GROUP_BEAST_OUT) {
        push_sfx_request(QUEUED_MAP_SFX, request_arg);
        return (MapSfxResult){map_group, context_value};
    }

    sound_8000672_impl(OTHER_MAPS_SOUND_INDEX, OTHER_MAPS_SOUND_PARAM, request_arg);
    return (MapSfxResult){OTHER_MAPS_SOUND_PARAM, A_eToolkit};
}

/* dead_8086CF4(r2, r3) -> r1, r3, Z set */
Next dead_8086CF4(void) {
    MapSfxResult result = play_map_dependent_sfx(R2, R3);
    R1 = result.sound_value;
    R3 = result.context_value;
    SET_FLAGS_NZ(0); /* the original ends with mov r0, #0 */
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

CutsceneCopyResult copy_cutscene_state(CutsceneSourceRecord *record);

/* If neither busy byte of the area state is set, run the cutscene state copy on it and report not busy;
 * otherwise do nothing, hand back the previous copy values and report busy. */
static AreaStateUpdate update_area_state_if_idle(const AreaStateBusyRecord *state, CutsceneSourceRecord *record,
                                                 CutsceneCopyResult previousCopy) {
    if (state->unk_05 != 0 || state->unk_07 != 0) {
        return (AreaStateUpdate){1, previousCopy};
    }

    return (AreaStateUpdate){0, copy_cutscene_state(record)};
}

/* cutscene_checkStateBytes5And7_8086D9C() -> nz (Z set if the update ran), copy values; r5 is preserved */
Next cutscene_checkStateBytes5And7_8086D9C(void) {
    AreaStateUpdate update = update_area_state_if_idle((AreaStateBusyRecord *)areaStatePointer_8086D18,
                                                       (CutsceneSourceRecord *)areaStatePointer_8086D18,
                                                       (CutsceneCopyResult){R1, R2, R3, R4});
    R0 = update.busy;
    R2 = update.copy.dstOffset;
    R4 = update.copy.wordCount;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8086DBC_consumeAreaState2_8086DBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags push_sfx_request(u32 sfx_id, u32 request_arg);
typedef struct {
    bool c;
    bool v;
} call_sound_queueSfxWithVolume_result_sub_8086DBC;
/* generated wrapper: sound_queueSfxWithVolume calls its typed function push_sfx_request directly (C values, no guest registers) */
static inline call_sound_queueSfxWithVolume_result_sub_8086DBC call_sound_queueSfxWithVolume_sub_8086DBC(
    u32 sfx_id, u32 request_arg) {
    SoundQueueFlags result = push_sfx_request(sfx_id, request_arg);
    return (call_sound_queueSfxWithVolume_result_sub_8086DBC){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum { AREA_PHASE_PENDING = 2, AREA_ID_WITH_SFX = 0x81, AREA_DONE_SFX = 0x11 };

typedef struct {
    u32 stillWaiting;     /* 0 if the pending phase was consumed, else 1 */
    u32 areaId;           /* area ID if it was read, else the value passed in */
    bool carry, overflow; /* C and V of the last compare or of the sound call */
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
        result.overflow = false; /* a byte minus a small constant never overflows */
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
    AreaPhaseResult result =
        consume_pending_area_phase((Rec_consume_pending_area_phase_areaState *)areaStatePointer_8086D18, R1, R2);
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
    RANDOM_BYTE_CHOICES = 3, /* number of different values that can be stored */
    RANDOM_BYTE_BASE = 0x2F  /* lowest value that can be stored */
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
enum {
    AREA_STATE_SIZE_sub_8086DF8 = 0x94,
    AREA_STATE_INITIAL_UNK_03 = 1,
    AREA_STATE_INITIAL_UNK_04 = 0xA,
    AREA_STATE_INITIAL_UNK_0D = 0xF,

    AREA_FLAG_HIGH_BYTE = 0x5,          /* high byte of every story flag used here */
    AREA_FLAG_LOW_RESTORE_TRAIL = 0xF2, /* flag 5F2: restore the saved trail */
    AREA_FLAG_LOW_SPAWN_GROUP = 0xE4,   /* flag 5E4: spawn without testing the slot flag */
    AREA_FLAG_LOW_MARK_REQUEST = 0xFF,  /* flag 5FF: asks for flag 5E5 to be set */
    AREA_FLAG_LOW_TRAIL_MARK = 0xE5,    /* flag 5E5 */

    MAP_GROUP_WITH_SFX = 0x81,
    SFX_MAP_ENTRY = 0x23
};

/* the player trail, only passed on by address here */
typedef struct PlayerTrail PlayerTrail;

/* values the area setup leaves behind for its caller */
typedef struct {
    u32 mask_or_map_group; /* the last flag's bit mask, or the map group */
    u32 trail_value;       /* left by the trail restore */
    u32 flag_address;      /* the byte of the last flag looked at */
} AreaSetupLeftovers;

void zero_fill_by_word(u32 dest, u32 size);
void init_player_trail_coords(PlayerTrail *trail);
u32 spawn_map_object_type6(u32 object_id, u32 caller_value);
void spawn_indexed_map_objects(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 copy_player_trail_from_save(PlayerTrail *trail);
SlotFlagTest battle_slot_flag_is_set(void);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
SoundQueueFlags push_sfx_request(u32 sfx_id, u32 request_arg);
void spawn_map_objects(Rec_spawn_map_objects_objectState *objectState);
SwarmSpawnResult spawn_object_swarm(void);

/* Reset the overworld area state, then (if event 5F2 is set) restore the player's
 * trail from the save and spawn the current map's objects.
 * Every exit leaves Z set and N clear. */
static AreaSetupLeftovers setup_area_objects(u32 object_id) {
    Rec_setup_area_objects_area *area = (Rec_setup_area_objects_area *)areaStatePointer_8086D18;
    AreaSetupLeftovers leftovers;

    zero_fill_by_word((uintptr_t)area, AREA_STATE_SIZE_sub_8086DF8);
    area->unk_04 = AREA_STATE_INITIAL_UNK_04;
    area->unk_0D = AREA_STATE_INITIAL_UNK_0D;
    area->unk_03 = AREA_STATE_INITIAL_UNK_03;

    init_player_trail_coords((PlayerTrail *)area);
    spawn_map_object_type6(object_id, (uintptr_t)area);
    spawn_indexed_map_objects();

    EventFlagByte flag = story_flag_test_from_immediate(AREA_FLAG_HIGH_BYTE, AREA_FLAG_LOW_RESTORE_TRAIL);
    leftovers.mask_or_map_group = flag.mask;
    leftovers.trail_value = 0; /* the indexed spawns leave the spawn origin */
    leftovers.flag_address = flag.address;
    if ((flag.value & flag.mask) == 0) {
        return leftovers;
    }

    leftovers.trail_value = copy_player_trail_from_save((PlayerTrail *)area);

    flag = story_flag_test_from_immediate(AREA_FLAG_HIGH_BYTE, AREA_FLAG_LOW_SPAWN_GROUP);
    leftovers.mask_or_map_group = flag.mask;
    leftovers.flag_address = flag.address;
    if ((flag.value & flag.mask) == 0) {
        SlotFlagTest slot = battle_slot_flag_is_set();
        leftovers.mask_or_map_group = slot.flag_mask;
        leftovers.flag_address = slot.flag_address;
        if (slot.is_set == 0) {
            return leftovers;
        }

        flag = story_flag_test_from_immediate(AREA_FLAG_HIGH_BYTE, AREA_FLAG_LOW_MARK_REQUEST);
        if ((flag.value & flag.mask) != 0) {
            flag = story_flag_set_from_immediate(AREA_FLAG_HIGH_BYTE, AREA_FLAG_LOW_TRAIL_MARK);
        }
        leftovers.mask_or_map_group = flag.mask;
        leftovers.flag_address = flag.address;
    }

    GameState *game_state = eToolkit.GameStatePtr;
    leftovers.mask_or_map_group = game_state->MapGroup;
    if (leftovers.mask_or_map_group == MAP_GROUP_WITH_SFX) {
        push_sfx_request(SFX_MAP_ENTRY, leftovers.trail_value);
    }

    spawn_map_objects((Rec_spawn_map_objects_objectState *)area);
    spawn_object_swarm();

    /* the object swarm leaves all three cleared */
    leftovers.mask_or_map_group = 0;
    leftovers.trail_value = 0;
    leftovers.flag_address = 0;
    return leftovers;
}

/* ow_initAreaState_8086DF8(r4 = object id) -> nz, r1-r3; r4-r7 are restored */
Next ow_initAreaState_8086DF8(void) {
    u32 caller_r4 = R4, caller_r5 = R5, caller_r6 = R6, caller_r7 = R7;
    AreaSetupLeftovers leftovers = setup_area_objects(R4);
    R1 = leftovers.mask_or_map_group;
    R2 = leftovers.trail_value;
    R3 = leftovers.flag_address;
    R4 = caller_r4, R5 = caller_r5, R6 = caller_r6, R7 = caller_r7;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── areaState_resetAndSetStoryFlags_8086E70 ── */
void zero_fill_by_word(u32 dest, u32 size);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* Event flags touched when this area's state is reset (movflag splits them into high/low bytes). */
#define EVENT_5F2  0x5F2
#define EVENT_1641 0x1641
#define EVENT_1642 0x1642
#define EVENT_1643 0x1643
#define EVENT_1644 0x1644

#define AREA_STATE_SIZE 0x94

/* The area state block, and what setting the last story flag reports about it. */
typedef struct {
    u32 state;
    EventFlagByte last_flag;
} AreaStateReset;

/* movflag: the flag id is passed as its high byte and its low byte */
static void clear_event_flag(u32 flag) {
    story_flag_clear_from_immediate(flag >> 8, flag & 0xFF);
}

static EventFlagByte set_event_flag(u32 flag) {
    return story_flag_set_from_immediate(flag >> 8, flag & 0xFF);
}

/* Zero the area state block, clear event 0x5F2 and set events 0x1641..0x1644. */
static AreaStateReset reset_area_state(void) {
    AreaStateReset result;

    result.state = (uintptr_t)areaStatePointer_8086D18;

    zero_fill_by_word(result.state, AREA_STATE_SIZE);

    clear_event_flag(EVENT_5F2);
    set_event_flag(EVENT_1641);
    set_event_flag(EVENT_1642);
    set_event_flag(EVENT_1643);
    result.last_flag = set_event_flag(EVENT_1644);
    return result;
}

/* areaState_resetAndSetStoryFlags_8086E70() -> r5 = state block; r1/r3 are the last set flag's bit mask and byte address */
Next areaState_resetAndSetStoryFlags_8086E70(void) {
    AreaStateReset result = reset_area_state();
    R1 = result.last_flag.mask;
    R3 = result.last_flag.address;
    R5 = result.state;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpUpdateStep_8086EA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 ai_get_cur_action_panel_y(void);
/* generated wrapper: battle_aiGetCurActionPanelY_8087140 calls its typed function ai_get_cur_action_panel_y directly (C values, no guest registers) */
static inline u32 call_battle_aiGetCurActionPanelY_8087140(void) {
    return ai_get_cur_action_panel_y();
}

void refresh_coord_history(PlayerTrailWork *object);
void beast_cutscene_transition(Rec_beast_cutscene_transition_state *state, u32 r2_in);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
CutsceneSourceRecord *battle_beast_sp_start_cutscene(Rec_battle_beast_sp_start_cutscene_obj *obj);
CutsceneCopyResult copy_cutscene_state(CutsceneSourceRecord *record);

/* One update step of the Beast SP sequence: refresh the AI data while there is a current action,
 * run the Beast cutscene on the start screen, and start the in-battle Beast SP cutscene once
 * EVENT_5ED is set. The cutscene state copy runs last, and the caller sees its result.
 * `work`, `transition` and `cutscene` are the same shared work record. */
static CutsceneCopyResult battle_beast_sp_update_step(CutsceneSourceRecord *work,
                                                      Rec_beast_cutscene_transition_state *transition,
                                                      Rec_battle_beast_sp_start_cutscene_obj *cutscene,
                                                      u32 cutscene_request) {
    CutsceneSourceRecord *record = work;

    if (call_battle_aiGetCurActionPanelY_8087140() != 0) {
        refresh_coord_history((PlayerTrailWork *)work);
    }

    beast_cutscene_transition(transition, cutscene_request);

    EventFlagByte flag = story_flag_test_from_immediate(EVENT_5ED >> 8, EVENT_5ED & 0xFF);
    if ((flag.value & flag.mask) != 0) {
        record = battle_beast_sp_start_cutscene(cutscene);
    }

    return copy_cutscene_state(record);
}

/* battle_beastSpUpdateStep_8086EA8(r2) -> r1, r2, r3 as left by the cutscene state copy; r4-r7 preserved */
Next battle_beastSpUpdateStep_8086EA8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6; /* the callees overwrite these */
    CutsceneCopyResult copy =
        battle_beast_sp_update_step((CutsceneSourceRecord *)areaStatePointer_8086D18,
                                    (Rec_beast_cutscene_transition_state *)areaStatePointer_8086D18,
                                    (Rec_battle_beast_sp_start_cutscene_obj *)areaStatePointer_8086D18, R2);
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
    INDEXED_MAP_OBJECT_TYPE = 7, /* first spawn argument, shared by the whole set */
    INDEXED_MAP_OBJECT_COUNT = 3,
    EXTENDED_MAP_OBJECT_COUNT = 4,
    EXTENDED_SET_MAP_NUMBER = 2, /* the map that gets the larger set */
    SPAWN_ORIGIN = 0             /* x, y and z of every object in the set */
};

/* Spawn the set of overworld map objects of type 7, each given its number in the set
 * as its object ID. There are three of them, or four on map number 2. */
void spawn_indexed_map_objects(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    s32 count = INDEXED_MAP_OBJECT_COUNT;
    if (game_state->MapNumber == EXTENDED_SET_MAP_NUMBER) {
        count = EXTENDED_MAP_OBJECT_COUNT;
    }

    for (s32 object_id = 0; object_id < count; object_id++) {
        /* the overflow flag is always clear going into each spawn */
        spawn_overworld_map_object(INDEXED_MAP_OBJECT_TYPE, SPAWN_ORIGIN, SPAWN_ORIGIN, SPAWN_ORIGIN, object_id, false);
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
