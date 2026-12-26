/*
 * asm21.c: readable functions of bn6f asm21.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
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
static void clear_scroll_cb_counters(void) {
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

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a, u32 extra_in_b);
/* generated wrapper: SetBGScrollCallbacks calls its typed function set_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetBGScrollCallbacks(u32 callback0, u32 callback1, u32 hblank_callback) {
    set_bg_scroll_callbacks(callback0, callback1, hblank_callback, 0, 0);
}

u16 get_render_info_lcd_control(u32 toolkit);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl(void) {
    return get_render_info_lcd_control(A_eToolkit);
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
static void init_puzzle_field_bg_and_anims(void) {
    enum {
        BATTLE_MODE_WITHOUT_DEATH_ANIMS = 1
    };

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

    if (call_GetBattleMode() == BATTLE_MODE_WITHOUT_DEATH_ANIMS)
        return;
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

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a, u32 extra_in_b);
/* generated wrapper: SetBGScrollCallbacks calls its typed function set_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetBGScrollCallbacks_battle_setupBackgroundAssets(u32 callback0, u32 callback1, u32 hblank_callback) {
    set_bg_scroll_callbacks(callback0, callback1, hblank_callback, 0, 0);
}

u16 get_render_info_lcd_control(u32 unused_toolkit);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_battle_setupBackgroundAssets(void) {
    return get_render_info_lcd_control(A_eToolkit);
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
    call_SetBGScrollCallbacks_battle_setupBackgroundAssets(setup->unk_00,
                                                           setup->unk_04,
                                                           setup->unk_08);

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
    NO_SETTINGS_OVERRIDE = 0xFF,       /* battle-settings byte: fall through to the map check */
    WEATHER_STATUS_NO_PUZZLE = 7,      /* the current map has no weather puzzle */
    WEATHER_STATUS_DEFAULT = 0x10,     /* puzzle solved, or no rule for the map */
    WEATHER_STATUS_FLAG_UNSET = 0x15   /* the map's puzzle event flag is still unset */
};

/* Determine the weather-computron puzzle status for the current map.
 * Returns the battle-settings byte if it is set, WEATHER_STATUS_NO_PUZZLE for a
 * map without the puzzle, else the map's table byte. A table byte of
 * WEATHER_STATUS_DEFAULT is refined by the map's event flag rule. */
u32 weather_comp_status(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;

    BattleSettingsRecord *battle_settings =
        battle_state->BattleSettings;
    u32 settings_byte = battle_settings->unk_04;
    if (settings_byte != NO_SETTINGS_OVERRIDE)
        return settings_byte;

    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;
    if (map_group < MAP_GROUP_REAL_WORLD_START)
        return WEATHER_STATUS_NO_PUZZLE;

    /* Per-group table of status bytes, indexed by map number.
     * The table's entries are still untyped addresses. */
    u8 *group_statuses = pt_808139C[map_group - MAP_GROUP_REAL_WORLD_START];
    if (group_statuses == NULL)
        return WEATHER_STATUS_NO_PUZZLE;

    u32 map_status = group_statuses[map_number];
    if (map_status != WEATHER_STATUS_DEFAULT)
        return map_status;

    /* Scan the (map id, event flag) rules, terminated by a zero map id. */
    u16 map_id = game_state->MapId;  /* map group and number as one halfword */
    const Rec_word_8081368 *rule = word_8081368;

    while (rule->unk_00 != 0) {
        if (rule->unk_00 == map_id) {
            u16 event_flag = rule->unk_02;
            bool flag_is_clear = call_TestEventFlag(event_flag);
            if (!flag_is_clear)
                return WEATHER_STATUS_DEFAULT;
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
 * data blocks; entries for table_index >= 0x80 are selected by (table_index - 0x80) / 4.
 * Returns the byte at byte_index within the selected block, or 7 when table_index is
 * below 0x80 or the selected entry is null. */
#define BG_DATA_TABLE_BASE  0x80
#define BG_DATA_FALLBACK    7

u32 get_background_data_byte(u32 byte_index, u32 table_index) {
    if ((s32)table_index < (s32)BG_DATA_TABLE_BASE)
        return BG_DATA_FALLBACK;

    u32 entry_offset = (table_index - BG_DATA_TABLE_BASE) << 2;
    u32 data_ptr = (u32)(uintptr_t)pt_808139C[entry_offset / sizeof(*pt_808139C)];
    if (data_ptr == 0)
        return BG_DATA_FALLBACK;

    return LD8(data_ptr + byte_index);
}

/* battle_getBackgroundDataByte(r0 = byte index, r1 = table index) -> r0 */
Next battle_getBackgroundDataByte(void) {
    R0 = get_background_data_byte(R0, R1);
    RETURN_TO_CALLER();
}
