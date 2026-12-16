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
/* register form: generated wrapper: ZeroFillByByte has no typed C interface yet */
static inline void call_ZeroFillByByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByByte);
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
u32 weather_comp_status(u32 toolkit);
/* generated wrapper: getWeatherCompStatus_8081308 calls its typed function weather_comp_status directly (C values, no guest registers) */
static inline u32 call_sub_8081308(void) {
    return weather_comp_status(A_eToolkit);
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

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r2, r3, r4; } call_LoadBGAnimData_result;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result call_LoadBGAnimData(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result){ R2, R3, R4 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_LoadGFXAnims_result;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result call_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

void apply_autoinc_event_28(u32 tool);
/* generated wrapper: map_rearmEvent28ByMapGroup_803537C calls its typed function apply_autoinc_event_28 directly (C values, no guest registers) */
static inline void call_sub_803537C(void) {
    apply_autoinc_event_28(A_eToolkit);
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
    u32 scroll_record = A_off_8080E34 + (field << 4);
    u32 scroll_arg0 = LD32(scroll_record);
    u32 scroll_arg1 = LD32(scroll_record + 4);
    u32 scroll_arg2 = LD32(scroll_record + 8);
    call_SetBGScrollCallbacks(scroll_arg0, scroll_arg1, scroll_arg2);

    u32 lcd_control = call_GetRenderInfoLCDControl();
    u32 lcd_extra_bits = LD32(scroll_record + 0xC);
    call_SetRenderInfoLCDControl(lcd_control | lcd_extra_bits);

    u32 bg_anim_data = LD32(A_off_8080F98 + (field << 2));
    call_LoadBGAnimData(bg_anim_data);

    u32 gfx_anim_data = LD32(A_off_8081220 + (field << 2));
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
typedef struct { u32 r3; bool z, n; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Determine the weather-computron puzzle status for the current map.
 * Returns: 7 (not a qualifying map), the battle-settings byte (non-battle path),
 * 0x10 (puzzle solved / not found), or 0x15 (puzzle event flag still unset). */
u32 weather_comp_status(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    /* If the battle-settings byte at +4 isn't 0xFF we're in a non-standard
     * battle; return that byte unchanged. */
    BattleState *battle_state = G(BattleState, toolkit->BattleStatePtr);
    u32 battle_settings = battle_state->BattleSettings;
    u32 settings_byte = LD8(battle_settings + 4);
    if (settings_byte != 0xFF)
        return settings_byte;

    /* Outside qualifying battle – check current map group/number. */
    GameState *game_state = G(GameState, toolkit->GameStatePtr);
    u32 map_group = game_state->MapGroup;   /* oGameState_MapGroup */
    u32 map_number = game_state->MapNumber;  /* oGameState_MapNumber */
    if (map_group < MAP_GROUP_REAL_WORLD_START)
        return 7;

    /* Index the per-group byte table (pt_808139C). */
    u32 table = LD32(A_pt_808139C + ((map_group - 0x80) << 2));
    if (table == 0)
        return 7;

    u32 weather_byte = LD8(table + map_number);
    if (weather_byte != 0x10)
        return weather_byte;

    /* weather_byte == 0x10 → scan the (map_id, event_flag) rule list.
     * The list is halfword pairs terminated by 0x0000. */
    u16 map_group_hw = game_state->MapId;  /* halfword view of map group */
    u32 cursor = A_word_8081368;

    while (LD16(cursor) != 0) {
        if (LD16(cursor) == map_group_hw) {
            u16 event_flag = LD16(cursor + 2);
            call_TestEventFlag_result res = call_TestEventFlag(event_flag);
            /* Z clear → flag is set → puzzle solved, return 0x10.
             * Z set   → flag not set → puzzle available, return 0x15. */
            if (!res.z)
                return 0x10;
            return 0x15;
        }
        cursor += 4;
    }

    /* No matching rule found; weather_byte (0x10) passes through. */
    return 0x10;
}

/* getWeatherCompStatus_8081308(r10 = toolkit) → r0 */
Next getWeatherCompStatus_8081308(void) {
    R0 = weather_comp_status(R10);
    RETURN_TO_CALLER();
}
