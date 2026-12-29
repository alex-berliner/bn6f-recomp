/*
 * main.c: readable functions of bn6f main.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── main_pollGeneralLCDStatus_STAT_LYC_ ── */
/* Spin until bit 0 of the GeneralLCDStatus_STAT_LYC_ halfword clears.
 * The register is re-read on every pass. */
#define LCD_STATUS_BUSY_BIT 0x0001

static void wait_until_lcd_status_not_busy(void) {
    while ((REG_DISPSTAT & LCD_STATUS_BUSY_BIT) != 0) {
        /* busy-wait */
    }
}

/* main_pollGeneralLCDStatus_STAT_LYC_: () -> () */
Next main_pollGeneralLCDStatus_STAT_LYC_(void) {
    wait_until_lcd_status_not_busy();
    RETURN_TO_CALLER();
}

/* ── main_updateJoypad_80003E4 ── */
enum {
    LOW_SENSITIVITY_TIMER_MAX = 4, /* the timer counts 0..this, then wraps */
    BUTTON_COUNT = 10,             /* buttons reported by KEYINPUT */
    REPEAT_DELAY_FRAMES = 16       /* hold count at which auto-repeat starts */
};

/* Per-button hold counters inside the joypad struct, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u8 HoldCounters[BUTTON_COUNT];
} JoypadHoldCounters;

/* Values the joypad update leaves behind for its callers. */
typedef struct {
    u32 last_counter;       /* value left by the last hold-counter pass */
    u32 just_pressed;       /* buttons pressed this frame and not last frame */
    u32 not_pressed_before; /* inverse of last frame's pressed mask */
    u32 held;               /* buttons held this frame after repeat filtering */
    u32 timer;              /* low-sensitivity timer, 0..4 */
} JoypadStateOutputs;

/* Updates the toolkit's joypad struct from the key input: current, newly pressed,
 * repeat-filtered and previous key masks, per-button hold counters and the
 * low-sensitivity timer. */
static JoypadStateOutputs update_joypad_state(void) {
    JoypadStateOutputs out;
    Joypad *joypad = eToolkit.JoypadPtr;

    /* Low-sensitivity timer counts up and wraps back to 0. */
    u32 timer = joypad->LowSensitivityTimer + 1;
    if (timer > LOW_SENSITIVITY_TIMER_MAX) {
        timer = 0;
    }
    joypad->LowSensitivityTimer = timer;

    /* KEYINPUT is active-low, so invert it: pressed buttons become 1 bits. */
    u32 pressed_now = ~REG_KEYINPUT;
    u32 pressed_before = joypad->Held;
    joypad->Held2 = pressed_before;
    joypad->Held = pressed_now;

    u32 held = pressed_now & pressed_before;
    u32 last_counter = 0;

    /* Per-button hold counters: a press passes on its first frame,
     * and a long hold passes again only on frames where the timer is 0. */
    JoypadHoldCounters *counters = (JoypadHoldCounters *)joypad;
    for (u32 button = 0; button < BUTTON_COUNT; button++) {
        u32 bit = 1u << button;

        if ((held & bit) == 0) {
            counters->HoldCounters[button] = 0;
            last_counter = 0;
        } else {
            u32 count = counters->HoldCounters[button];
            if (count >= REPEAT_DELAY_FRAMES) {
                last_counter = count;
                if (joypad->LowSensitivityTimer != 0) {
                    held &= ~bit;
                    last_counter = ~bit;
                }
            } else {
                count++;
                counters->HoldCounters[button] = count;
                last_counter = count;
                if (count != 1) {
                    held &= ~bit;
                    last_counter = ~bit;
                }
            }
        }
    }

    joypad->LowSensitivityHeld = held;
    out.not_pressed_before = ~pressed_before;
    out.just_pressed = pressed_now & out.not_pressed_before;
    joypad->Pressed = out.just_pressed;

    out.last_counter = last_counter;
    out.held = held;
    out.timer = timer;
    return out;
}

/* main_updateJoypad_80003E4: outputs r2 r4 r5 r6 r7 */
Next main_updateJoypad_80003E4(void) {
    JoypadStateOutputs out = update_joypad_state();
    R2 = out.last_counter;
    R4 = out.just_pressed;
    R5 = out.not_pressed_before;
    R6 = out.held;
    R7 = out.timer;
    RETURN_TO_CALLER();
}

/* ── main_static_screen_fade_8000454 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

FlagByteRead read_eS200BC50_flag_byte(void);
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline bool call_test0x200bc50_0x5_813D60C(void) {
    FlagByteRead result = read_eS200BC50_flag_byte();
    return result.value == 0;
}

typedef struct {
    u32 r3, r4, r5, r6, r7;
    bool v;
} call_entryRomInit_800023C_result;
/* register form: generated wrapper: entryRomInit_800023C has no typed C interface yet */
static inline call_entryRomInit_800023C_result call_entryRomInit_800023C(void) {
    GUEST_CALL(entryRomInit_800023C);
    return (call_entryRomInit_800023C_result){R3, R4, R5, R6, R7, OVERFLOW_FLAG()};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_main_initToolkitAndOtherSubsystems_result;
/* register form: generated wrapper: main_initToolkitAndOtherSubsystems has no typed C interface yet */
static inline call_main_initToolkitAndOtherSubsystems_result call_main_initToolkitAndOtherSubsystems(u32 r4, u32 r5,
                                                                                                     u32 r6, u32 r7,
                                                                                                     u32 r8, u32 r9,
                                                                                                     u32 r11) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(main_initToolkitAndOtherSubsystems);
    return (call_main_initToolkitAndOtherSubsystems_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void clear_word_200AD04(void);
/* generated wrapper: clear_e200AD04 calls its typed function clear_word_200AD04 directly (C values, no guest registers) */
static inline void call_clear_e200AD04(void) {
    clear_word_200AD04();
}

#define SOFT_RESET_BUTTONS  0xF /* A | B | Select | Start */
#define SOFT_RESET_COOLDOWN 0xA
#define MAIN_STATE_NO_RESET 0x10 /* main jump table state in which soft reset is disabled */

/* Soft-reset check: with no fade running and outside main state 0x10, count down the
 * soft-reset cooldown (byte 4 after the main jump table index). Once it has run out,
 * holding A+B+Select+Start with at least one of them newly pressed reinitialises the
 * game and restarts the cooldown. */
static void check_soft_reset(u32 r8, u32 r9, u32 r11) {
    if (call_IsScreenFadeActive()) {
        return;
    }
    if (!call_test0x200bc50_0x5_813D60C()) {
        return;
    }

    u8 *main_index_ptr = eToolkit.MainJumptableIndexPtr;
    if (*main_index_ptr == MAIN_STATE_NO_RESET) {
        return;
    }

    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->Pressed;
    u32 held = joypad->Held;

    u8 *cooldown_ptr = &main_index_ptr[4];
    s32 cooldown = (u32)*cooldown_ptr - 1;

    if (cooldown <= 0) {
        cooldown = 0;
        if ((held & SOFT_RESET_BUTTONS) == SOFT_RESET_BUTTONS && (pressed & SOFT_RESET_BUTTONS) != 0) {
            /* Soft reset: reinitialise the ROM state and every subsystem. */
            call_entryRomInit_800023C_result init = call_entryRomInit_800023C();
            call_main_initToolkitAndOtherSubsystems(init.r4, init.r5, init.r6, init.r7, r8, r9, r11);
            call_clear_e200AD04();
            cooldown = SOFT_RESET_COOLDOWN;
        }
    }
    *cooldown_ptr = cooldown;
}

/* main_static_screen_fade_8000454(r10 = toolkit; r8, r9, r11 passed to the reinit) */
Next main_static_screen_fade_8000454(void) {
    check_soft_reset(R8, R9, R11);
    RETURN_TO_CALLER();
}

/* ── main_initToolkitAndOtherSubsystems ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r10;
} call_SetPrimaryToolkitPointers_result;
/* register form: generated wrapper: SetPrimaryToolkitPointers has no typed C interface yet */
static inline call_SetPrimaryToolkitPointers_result call_SetPrimaryToolkitPointers(void) {
    GUEST_CALL(SetPrimaryToolkitPointers);
    return (call_SetPrimaryToolkitPointers_result){R10};
}

u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void);
/* generated wrapper: RandomizeExtraToolkitPointers calls its typed function randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers directly (C values, no guest registers) */
static inline void call_RandomizeExtraToolkitPointers(void) {
    randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void zero_fill_palette_buffers(void);
/* generated wrapper: main_zeroFill_80017EC calls its typed function zero_fill_palette_buffers directly (C values, no guest registers) */
static inline void call_main_zeroFill_80017EC(void) {
    zero_fill_palette_buffers();
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_render_flushDisplayRegisters_800172C_result;
/* register form: generated wrapper: render_flushDisplayRegisters_800172C has no typed C interface yet */
static inline call_render_flushDisplayRegisters_800172C_result call_render_flushDisplayRegisters_800172C(void) {
    GUEST_CALL(render_flushDisplayRegisters_800172C);
    return (call_render_flushDisplayRegisters_800172C_result){R4, R5, R6, R7};
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850(void) {
    copy_init_data_blocks();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_main_static_8000570_result;
/* register form: generated wrapper: main_static_8000570 has no typed C interface yet */
static inline call_main_static_8000570_result call_main_static_8000570(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(main_static_8000570);
    return (call_main_static_8000570_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void clear_shared_block(void);
/* generated wrapper: zeroFill_80007B2 calls its typed function clear_shared_block directly (C values, no guest registers) */
static inline void call_zeroFill_80007B2(void) {
    clear_shared_block();
}

u32 install_dummy_bg_scroll_callbacks(void);
/* generated wrapper: SetDummyBGScrollCallbacks calls its typed function install_dummy_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetDummyBGScrollCallbacks(void) {
    install_dummy_bg_scroll_callbacks();
}

void zero_fill_struct200a6a0(void);
/* generated wrapper: zeroFill_80024A2 calls its typed function zero_fill_struct200a6a0 directly (C values, no guest registers) */
static inline void call_zeroFill_80024A2(void) {
    zero_fill_struct200a6a0();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2(void) {
    init_struct_2001010();
}

void clear_bg_tiles_and_reload_graphics(void);
/* generated wrapper: bg_ClearTilesAndReloadGraphics_80015B4 calls its typed function clear_bg_tiles_and_reload_graphics directly (C values, no guest registers) */
static inline void call_bg_ClearTilesAndReloadGraphics_80015B4(void) {
    clear_bg_tiles_and_reload_graphics();
}

typedef struct {
    u32 r4, r7;
} call_resetOverworldScene_800260C_result;
/* register form: generated wrapper: resetOverworldScene_800260C has no typed C interface yet */
static inline call_resetOverworldScene_800260C_result call_resetOverworldScene_800260C(void) {
    GUEST_CALL(resetOverworldScene_800260C);
    return (call_resetOverworldScene_800260C_result){R4, R7};
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4(void) {
    init_battle_fade_gfx_state();
}

typedef struct {
    u32 r2, r4;
} call_start_screen_resetSpritePoolFromTable0_802FDB0_result;
/* register form: generated wrapper: start_screen_resetSpritePoolFromTable0_802FDB0 has no typed C interface yet */
static inline call_start_screen_resetSpritePoolFromTable0_802FDB0_result
call_start_screen_resetSpritePoolFromTable0_802FDB0(void) {
    GUEST_CALL(start_screen_resetSpritePoolFromTable0_802FDB0);
    return (call_start_screen_resetSpritePoolFromTable0_802FDB0_result){R2, R4};
}

void clear_gfx_transfer_queue_count(void);
/* generated wrapper: clearWord_e200AC1C calls its typed function clear_gfx_transfer_queue_count directly (C values, no guest registers) */
static inline void call_clearWord_e200AC1C(void) {
    clear_gfx_transfer_queue_count();
}

void clear_chatbox_and_event(void);
/* generated wrapper: clearChatboxAndEvent calls its typed function clear_chatbox_and_event directly (C values, no guest registers) */
static inline void call_clearChatboxAndEvent(void) {
    clear_chatbox_and_event();
}

void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C(void) {
    clear_work_buffers();
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_initNewGameData_8004DF0_result;
/* register form: generated wrapper: initNewGameData_8004DF0 has no typed C interface yet */
static inline call_initNewGameData_8004DF0_result call_initNewGameData_8004DF0(u32 r4, u32 r7, u32 r9, u32 r11,
                                                                               u32 r12) {
    R4 = r4;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(initNewGameData_8004DF0);
    return (call_initNewGameData_8004DF0_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void reset_state_for_new_location(void);
/* generated wrapper: scenario_prepareEnterMap_8004D48 calls its typed function reset_state_for_new_location directly (C values, no guest registers) */
static inline void call_scenario_prepareEnterMap_8004D48(void) {
    reset_state_for_new_location();
}

typedef struct {
    u32 r3, r4, r5, r6, r7;
} call_cutscene_end_8036ED4_result;
/* register form: generated wrapper: cutscene_end_8036ED4 has no typed C interface yet */
static inline call_cutscene_end_8036ED4_result call_cutscene_end_8036ED4(void) {
    GUEST_CALL(cutscene_end_8036ED4);
    return (call_cutscene_end_8036ED4_result){R3, R4, R5, R6, R7};
}

CutsceneState *clear_cutscene_script_pos_if_magic(void);
/* generated wrapper: clearCutsceneScriptPosIfMagicValue0x1_8036F24 calls its typed function clear_cutscene_script_pos_if_magic directly (C values, no guest registers) */
static inline void call_clearCutsceneScriptPosIfMagicValue0x1_8036F24(void) {
    clear_cutscene_script_pos_if_magic();
}

void clear_egfx_anim_states(void);
/* generated wrapper: zeroFill_e20094C0 calls its typed function clear_egfx_anim_states directly (C values, no guest registers) */
static inline void call_zeroFill_e20094C0(void) {
    clear_egfx_anim_states();
}

void zero_fill_palette_buffer(void);
/* generated wrapper: zeroFill_e20097A0 calls its typed function zero_fill_palette_buffer directly (C values, no guest registers) */
static inline void call_zeroFill_e20097A0(void) {
    zero_fill_palette_buffer();
}

u32 zero_fill_toolkit_buffer(void);
/* generated wrapper: zeroFill_e2009740 calls its typed function zero_fill_toolkit_buffer directly (C values, no guest registers) */
static inline void call_zeroFill_e2009740(void) {
    zero_fill_toolkit_buffer();
}

void zero_fill_unk200f3a0_block(void);
/* generated wrapper: zeroFill_e200F3A0 calls its typed function zero_fill_unk200f3a0_block directly (C values, no guest registers) */
static inline void call_zeroFill_e200F3A0(void) {
    zero_fill_unk200f3a0_block();
}

sub_80062EC_result run_sub_80062EC(u32 slot);
/* generated wrapper: screenFade_resetSecondSlot_80062EC calls its typed function run_sub_80062EC directly (C values, no guest registers) */
static inline void call_screenFade_resetSecondSlot_80062EC(u32 slot) {
    run_sub_80062EC(slot);
}

u32 set_busy_flag_byte(u32 *flag_address);
/* generated wrapper: sys_setByte20081B0To80_8006910 calls its typed function set_busy_flag_byte directly (C values, no guest registers) */
static inline void call_sub_8006910(void) {
    u32 address = 0;
    set_busy_flag_byte(&address);
}

void set_unk_200A284_to_one(void);
/* generated wrapper: setFlag_200A284_803DE5C calls its typed function set_unk_200A284_to_one directly (C values, no guest registers) */
static inline void call_setFlag_200A284_803DE5C(void) {
    set_unk_200A284_to_one();
}

void link_init_and_reset(void);
/* generated wrapper: link_initAndReset_8144240 calls its typed function link_init_and_reset directly (C values, no guest registers) */
static inline void call_link_initAndReset_8144240(void) {
    link_init_and_reset();
}

void reset_and_init_struct200BC30(void);
/* generated wrapper: resetAndInitStruct200BC30_803EBC8 calls its typed function reset_and_init_struct200BC30 directly (C values, no guest registers) */
static inline void call_resetAndInitStruct200BC30_803EBC8(void) {
    reset_and_init_struct200BC30();
}

void zero_fill_keep_byte(void);
/* generated wrapper: zeroFill_813D960 calls its typed function zero_fill_keep_byte directly (C values, no guest registers) */
static inline void call_zeroFill_813D960(void) {
    zero_fill_keep_byte();
}

void reset_flags32(void);
/* generated wrapper: reset_flags32_20093A4 calls its typed function reset_flags32 directly (C values, no guest registers) */
static inline void call_reset_flags32_20093A4(void) {
    reset_flags32();
}

void init_eStructArr(void);
/* generated wrapper: battle_initEStructArr_804657C calls its typed function init_eStructArr directly (C values, no guest registers) */
static inline void call_battle_initEStructArr_804657C(void) {
    init_eStructArr();
}

u32 init_work_area5_entries(void);
/* generated wrapper: initWorkArea5Entries_80467D8 calls its typed function init_work_area5_entries directly (C values, no guest registers) */
static inline void call_initWorkArea5Entries_80467D8(void) {
    init_work_area5_entries();
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_main_initToolkitAndOtherSubsystems(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

LogoInitResult logo_screen_begin(u8 state);
/* generated wrapper: logoScreen_init_803D1A8 calls its typed function logo_screen_begin directly (C values, no guest registers) */
static inline void call_logoScreen_init_803D1A8(void) {
    logo_screen_begin(1);
}

u32 init_start_screen_animation_control(void);
/* generated wrapper: init_eStartScreenAnimationControl200B1A0_1 calls its typed function init_start_screen_animation_control directly (C values, no guest registers) */
static inline void call_init_eStartScreenAnimationControl200B1A0_1(void) {
    init_start_screen_animation_control();
}

/* Note on the last check: it reported no compile error and no mismatch, but its only captured call was
 * out of domain, so nothing was compared. I re-checked the call order and register hand-offs
 * against the assembly and found nothing to change. This function's behaviour is still untested
 * and needs a capture the harness can run. */

/* LCD control value shown during boot (the original also has an unreachable 0x40 variant). */
#define BOOT_LCD_CONTROL 0xC0

/* Size in bytes of the main jumptable state cleared before the logo screen. */
#define MAIN_JUMPTABLE_STATE_SIZE 8

/* Boot-time setup: toolkit pointers, display, every subsystem's work memory, new game data,
 * then the logo screen.
 * callerR8/R9/R11 are only handed on to callees that expect them.
 * Returns callerR5, which the original saves and restores around the whole sequence. */
u32 init_toolkit_and_subsystems(u32 callerR5, u32 callerR8, u32 callerR9, u32 callerR11) {
    /* toolkit and display */
    call_SetPrimaryToolkitPointers();
    call_RandomizeExtraToolkitPointers();
    call_SetRenderInfoLCDControl(BOOT_LCD_CONTROL);
    call_main_zeroFill_80017EC();
    call_render_flushDisplayRegisters_800172C_result flushed = call_render_flushDisplayRegisters_800172C();
    call_copyMemory_8001850();
    call_main_static_8000570_result mainState =
        call_main_static_8000570(flushed.r6, flushed.r7, callerR8, callerR9, callerR11);

    /* graphics, scene and sprite state */
    call_zeroFill_80007B2();
    call_SetDummyBGScrollCallbacks();
    call_zeroFill_80024A2();
    call_scenario_initEffectState_8003962();
    call_zeroFill_8003AB2();
    call_bg_ClearTilesAndReloadGraphics_80015B4();
    call_resetOverworldScene_800260C_result overworld = call_resetOverworldScene_800260C();
    call_sprite_initBattleFadeGfxState_80027C4();
    call_start_screen_resetSpritePoolFromTable0_802FDB0_result spritePool =
        call_start_screen_resetSpritePoolFromTable0_802FDB0();
    call_clearWord_e200AC1C();
    call_clearChatboxAndEvent();
    call_cleareMemory_802FF2C();

    /* new game data, map entry and cutscene state */
    call_initNewGameData_8004DF0(spritePool.r4, overworld.r7, mainState.r9, mainState.r11, mainState.r12);
    call_scenario_prepareEnterMap_8004D48();
    call_cutscene_end_8036ED4_result cutscene = call_cutscene_end_8036ED4();
    call_clearCutsceneScriptPosIfMagicValue0x1_8036F24();

    /* remaining work areas: screen fade, link, battle */
    call_zeroFill_e20094C0();
    call_zeroFill_e20097A0();
    call_zeroFill_e2009740();
    call_zeroFill_e200F3A0();
    call_screenFade_resetSecondSlot_80062EC(cutscene.r5);
    call_sub_8006910();
    call_setFlag_200A284_803DE5C();
    call_link_initAndReset_8144240();
    call_resetAndInitStruct200BC30_803EBC8();
    call_zeroFill_813D960();
    call_reset_flags32_20093A4();
    call_battle_initEStructArr_804657C();
    call_initWorkArea5Entries_80467D8();

    /* start at the logo screen */
    dword_2009930 = 1;
    call_ZeroFillByWord_main_initToolkitAndOtherSubsystems((u32)(uintptr_t)eToolkit.MainJumptableIndexPtr,
                                                           MAIN_JUMPTABLE_STATE_SIZE);
    call_logoScreen_init_803D1A8();
    call_init_eStartScreenAnimationControl200B1A0_1();

    return callerR5;
}

/* main_initToolkitAndOtherSubsystems() */
Next main_initToolkitAndOtherSubsystems(void) {
    R5 = init_toolkit_and_subsystems(R5, R8, R9, R11);
    RETURN_TO_CALLER();
}

/* ── main_static_8000570 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_m4aSoundInit_result;
/* register form: generated wrapper: m4aSoundInit has no typed C interface yet */
static inline call_m4aSoundInit_result call_m4aSoundInit(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(m4aSoundInit);
    return (call_m4aSoundInit_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

M4AControlResult sound_setM4AControl_core(u32 control, u32 r2_in);
/* generated wrapper: sound_setM4AControl_814EE2C calls its typed function sound_setM4AControl_core directly (C values, no guest registers) */
static inline void call_sound_setM4AControl_814EE2C(u32 control) {
    sound_setM4AControl_core(control, 0);
}

void set_interrupt_callback(u32 interrupt_idx, u32 callback);
/* generated wrapper: SetInterruptCallback calls its typed function set_interrupt_callback directly (C values, no guest registers) */
static inline void call_SetInterruptCallback(u32 interrupt_idx, u32 callback) {
    set_interrupt_callback(interrupt_idx, callback);
}

/* Verification note: the last run's only captured call was out of domain, so
 * nothing was compared. It reported no difference, but this function is still
 * unverified. The logic below matches the assembly on review and is unchanged;
 * it needs an in-domain snapshot or a harness fix to be tested. */

enum {
    M4A_SOUND_MODE = 0x93040D,  /* mode word handed to the m4a sound driver */
    VCOUNT_IRQ_ID = 8,          /* callback id of the V-count interrupt */
    LCD_STAT_LOW_MASK = 0xFF,   /* status flags and interrupt enables */
    LCD_STAT_VCOUNT_IRQ = 0x20, /* raise an interrupt on V-count match */
    VCOUNT_IRQ_LINE = 0x50      /* scanline that triggers it (80, mid-screen) */
};

/* Start up sound: initialise the m4a driver, set its mode, and hook the
 * sound routine to the V-count interrupt on scanline 80.
 * The arguments are the caller's registers that m4aSoundInit takes. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void init_sound(u32 caller_r6, u32 caller_r7, u32 caller_r8, u32 caller_r9, u32 caller_r11) {
    u32 kept_r6 = R6;
    /* the guest calls below take these registers from here */
    R6 = caller_r6;
    R8 = caller_r8;
    R9 = caller_r9;
    R11 = caller_r11;
    u32 lcd_status;

    call_m4aSoundInit(caller_r6, caller_r7, caller_r8, caller_r9, caller_r11);
    call_sound_setM4AControl_814EE2C(M4A_SOUND_MODE);
    call_SetInterruptCallback(VCOUNT_IRQ_ID, A_sound_vcountCallback + 1);

    /* Keep the low byte, enable the V-count IRQ and set the match line. */
    lcd_status = REG_DISPSTAT & LCD_STAT_LOW_MASK;
    lcd_status |= LCD_STAT_VCOUNT_IRQ;
    lcd_status |= VCOUNT_IRQ_LINE << 8;
    REG_DISPSTAT = lcd_status;
    R6 = kept_r6;
}

/* main_static_8000570(r6, r7, r8, r9, r11); r4-r12 are left as the callees set them */
Next main_static_8000570(void) {
    init_sound(R6, R7, R8, R9, R11);
    RETURN_TO_CALLER();
}
