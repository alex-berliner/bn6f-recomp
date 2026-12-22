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
void zero_fill_bytes_ZeroFillByByte(u32 dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte(u32 dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Size in bytes of the background scroll callback counter block. */
enum { BG_SCROLL_CB_COUNTERS_BYTES = sizeof(BGScrollCBCounters) };

/* Zero the eight bytes of background scroll callback counters. */
static void clear_scroll_cb_counters(void) {
    call_ZeroFillByByte(A_eBGScrollCBCounters, BG_SCROLL_CB_COUNTERS_BYTES);
}

/* bgScroll_ResetScrollCBCounters_8080D90: no inputs or outputs. */
Next bgScroll_ResetScrollCBCounters_8080D90(void) {
    clear_scroll_cb_counters();
    RETURN_TO_CALLER();
}

/* ── battle_initBGScrollAndAnimForPuzzleField_8080DA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 weather_comp_status(Toolkit *toolkit);
/* generated wrapper: getWeatherCompStatus_8081308 calls its typed function weather_comp_status directly (C values, no guest registers) */
static inline u32 call_sub_8081308(void) {
    return weather_comp_status(&eToolkit);
}

typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result call_SetBGScrollCallbacks(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result){ R2, R3, R4 };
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

typedef struct { u32 r2, r3, r4; } call_LoadBGAnimData_result;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result call_LoadBGAnimData(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result){ R2, R3, R4 };
}

u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims(u32 gfxAnimList) {
    load_gfx_anim_list(G(u32, gfxAnimList));
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode(void) {
    return get_battle_mode();
}

void apply_autoinc_event_28(Toolkit *tool);
/* generated wrapper: map_rearmEvent28ByMapGroup_803537C calls its typed function apply_autoinc_event_28 directly (C values, no guest registers) */
static inline void call_sub_803537C(void) {
    apply_autoinc_event_28(&eToolkit);
}

void gate_load_death_gfx_anims(void);
/* generated wrapper: battle_loadDeathAnims_8035424 calls its typed function gate_load_death_gfx_anims directly (C values, no guest registers) */
static inline void call_battle_loadDeathAnims_8035424(void) {
    gate_load_death_gfx_anims();
}

/* Set up the BG scroll, LCD control and animation data for the current puzzle field.
 * The death animations are loaded only when the battle is not in mode 1. */
static void init_puzzle_field_bg_and_anims(void) {
    u32 field = call_sub_8081308();

    /* Each field has a 16-byte scroll record: three SetBGScrollCallbacks arguments,
     * then LCD control bits to OR in. */
    const Rec_off_8080E34 *scroll_record = &off_8080E34[field];
    u32 scroll_arg0 = scroll_record->unk_00;
    u32 scroll_arg1 = scroll_record->unk_04;
    u32 scroll_arg2 = scroll_record->unk_08;
    call_SetBGScrollCallbacks(scroll_arg0, scroll_arg1, scroll_arg2);

    u32 lcd_control = call_GetRenderInfoLCDControl();
    u32 lcd_extra_bits = scroll_record->unk_0C;
    call_SetRenderInfoLCDControl(lcd_control | lcd_extra_bits);

    u32 bg_anim_data = off_8080F98[field];
    call_LoadBGAnimData(bg_anim_data);

    u32 gfx_anim_data = off_8081220[field];
    call_LoadGFXAnims(gfx_anim_data);

    if (call_GetBattleMode() == 1)
        return;
    call_sub_803537C();
    call_battle_loadDeathAnims_8035424();
}

/* battle_initBGScrollAndAnimForPuzzleField_8080DA0: thin adapter, no register outputs. */
Next battle_initBGScrollAndAnimForPuzzleField_8080DA0(void) {
    init_puzzle_field_bg_and_anims();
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

/* Determine the weather-computron puzzle status for the current map.
 * Returns: 7 (not a qualifying map), the battle-settings byte (non-battle path),
 * 0x10 (puzzle solved / not found), or 0x15 (puzzle event flag still unset). */
u32 weather_comp_status(Toolkit *toolkit) {
    /* If the battle-settings byte at +4 isn't 0xFF we're in a non-standard
     * battle; return that byte unchanged. */
    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 battle_settings = battle_state->BattleSettings;
    u32 settings_byte = LD8(battle_settings + 4);
    if (settings_byte != 0xFF)
        return settings_byte;

    /* Outside qualifying battle – check current map group/number. */
    GameState *game_state = toolkit->GameStatePtr;
    u32 map_group = game_state->MapGroup;   /* oGameState_MapGroup */
    u32 map_number = game_state->MapNumber;  /* oGameState_MapNumber */
    if (map_group < MAP_GROUP_REAL_WORLD_START)
        return 7;

    /* Index the per-group byte table (pt_808139C). */
    u32 table = pt_808139C[(map_group - 0x80)];
    if (table == 0)
        return 7;

    u32 weather_byte = LD8(table + map_number);
    if (weather_byte != 0x10)
        return weather_byte;

    /* weather_byte == 0x10 → scan the (map_id, event_flag) rule list.
     * The list is halfword pairs terminated by 0x0000. */
    u16 map_group_hw = game_state->MapId;  /* halfword view of map group */
    const Rec_word_8081368 *cursor = word_8081368;

    while (cursor->unk_00 != 0) {
        if (cursor->unk_00 == map_group_hw) {
            u16 event_flag = cursor->unk_02;
            bool res = call_TestEventFlag(event_flag);
            /* Z clear → flag is set → puzzle solved, return 0x10.
             * Z set   → flag not set → puzzle available, return 0x15. */
            if (!res)
                return 0x10;
            return 0x15;
        }
        cursor += 1;
    }

    /* No matching rule found; weather_byte (0x10) passes through. */
    return 0x10;
}

/* getWeatherCompStatus_8081308(r10 = toolkit) → r0 */
Next getWeatherCompStatus_8081308(void) {
    R0 = weather_comp_status(G(Toolkit, R10));
    RETURN_TO_CALLER();
}
