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
    while ((LD16(A_GeneralLCDStatus_STAT_LYC_) & LCD_STATUS_BUSY_BIT) != 0) {
        /* busy-wait */
    }
}

/* main_pollGeneralLCDStatus_STAT_LYC_: () -> () */
Next main_pollGeneralLCDStatus_STAT_LYC_(void) {
    wait_until_lcd_status_not_busy();
    RETURN_TO_CALLER();
}

/* ── main_updateJoypad_80003E4 ── */
/* Values the joypad update leaves behind for its callers. */
typedef struct {
    u32 last_counter;       /* r2: value left by the last hold-counter pass */
    u32 just_pressed;       /* r4: buttons pressed this frame and not last frame */
    u32 not_pressed_before; /* r5: inverse of last frame's pressed mask */
    u32 held;               /* r6: buttons held this frame after repeat filtering */
    u32 timer;              /* r7: low-sensitivity timer, 0..4 */
} JoypadStateOutputs;

/* Updates the joypad struct at toolkit->JoypadPtr:
 *   +0      current pressed mask (inverted KEYINPUT)
 *   +2      just-pressed mask
 *   +4      held mask after repeat filtering
 *   +6      previous frame's pressed mask
 *   +8..+17 per-button hold counters (10 buttons)
 *   +0x13   low-sensitivity timer */
static JoypadStateOutputs update_joypad_state(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    JoypadStateOutputs out;
    Joypad *joypad = G(Joypad, toolkit->JoypadPtr);

    /* Low-sensitivity timer counts 0..4 and wraps back to 0. */
    u32 timer = (u32)joypad->LowSensitivityTimer + 1;
    if (timer > 4)
        timer = 0;
    joypad->LowSensitivityTimer = timer;

    /* KEYINPUT is active-low, so invert it: pressed buttons become 1 bits. */
    u32 pressed_now = ~REG_KEYINPUT;
    u32 pressed_before = joypad->Held;
    joypad->Held2 = pressed_before;
    joypad->Held = pressed_now;

    u32 held = pressed_now & pressed_before;
    u32 last_counter = 0;

    /* Per-button hold counters: a press passes on its first frame,
     * and a long hold passes again only on frames where timer is 0. */
    for (u32 button = 0; button < 10; button++) {
        u32 bit = 1u << button;
        u32 counter_addr = (uintptr_t)joypad + 8 + button;

        if ((held & bit) == 0) {
            ST8(counter_addr, 0);
            last_counter = 0;
        } else {
            u32 count = LD8(counter_addr);
            if (count >= 0x10) {
                last_counter = count;
                if (timer != 0) {
                    held &= ~bit;
                    last_counter = ~bit;
                }
            } else {
                count += 1;
                ST8(counter_addr, count);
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

/* main_updateJoypad_80003E4: r10 = toolkit; outputs r2 r4 r5 r6 r7 */
Next main_updateJoypad_80003E4(void) {
    JoypadStateOutputs out = update_joypad_state(R10);
    R2 = out.last_counter;
    R4 = out.just_pressed;
    R5 = out.not_pressed_before;
    R6 = out.held;
    R7 = out.timer;
    RETURN_TO_CALLER();
}

/* ── main_static_screen_fade_8000454 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool z, n; } call_test0x200bc50_0x5_813D60C_result;
/* register form: generated wrapper: test0x200bc50_0x5_813D60C has no typed C interface yet */
static inline call_test0x200bc50_0x5_813D60C_result call_test0x200bc50_0x5_813D60C(void) {
    GUEST_CALL(test0x200bc50_0x5_813D60C);
    return (call_test0x200bc50_0x5_813D60C_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7; bool v; } call_entryRomInit_800023C_result;
/* register form: generated wrapper: entryRomInit_800023C has no typed C interface yet */
static inline call_entryRomInit_800023C_result call_entryRomInit_800023C(void) {
    GUEST_CALL(entryRomInit_800023C);
    return (call_entryRomInit_800023C_result){ R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_main_initToolkitAndOtherSubsystems_result;
/* register form: generated wrapper: main_initToolkitAndOtherSubsystems has no typed C interface yet */
static inline call_main_initToolkitAndOtherSubsystems_result call_main_initToolkitAndOtherSubsystems(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(main_initToolkitAndOtherSubsystems);
    return (call_main_initToolkitAndOtherSubsystems_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void clear_word_200AD04(void);
/* generated wrapper: clear_e200AD04 calls its typed function clear_word_200AD04 directly (C values, no guest registers) */
static inline void call_clear_e200AD04(void) {
    clear_word_200AD04();
}

#define SOFT_RESET_BUTTONS   0xF   /* A | B | Select | Start */
#define SOFT_RESET_COOLDOWN  0xA
#define MAIN_STATE_NO_RESET  0x10  /* main jump table state in which soft reset is disabled */

/* Soft-reset check: with no fade running and outside main state 0x10, count down the
 * soft-reset cooldown (byte 4 after the main jump table index). Once it has run out,
 * holding A+B+Select+Start with at least one of them newly pressed reinitialises the
 * game and restarts the cooldown. */
static void check_soft_reset(u32 toolkit_addr, u32 r8, u32 r9, u32 r11) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    if (call_IsScreenFadeActive().z)
        return;
    if (!call_test0x200bc50_0x5_813D60C().z)
        return;

    u32 main_index_ptr = toolkit->MainJumptableIndexPtr;
    if (LD8(main_index_ptr) == MAIN_STATE_NO_RESET)
        return;

    Joypad *joypad = toolkit->JoypadPtr;
    u32 pressed = joypad->Pressed;
    u32 held = joypad->Held;

    u32 cooldown_ptr = main_index_ptr + 4;
    s32 cooldown = LD8(cooldown_ptr) - 1;

    if (cooldown <= 0) {
        cooldown = 0;
        if ((held & SOFT_RESET_BUTTONS) == SOFT_RESET_BUTTONS
            && (pressed & SOFT_RESET_BUTTONS) != 0) {
            /* Soft reset: reinitialise the ROM state and every subsystem. */
            call_entryRomInit_800023C_result init = call_entryRomInit_800023C();
            call_main_initToolkitAndOtherSubsystems(init.r4, init.r5, init.r6, init.r7,
                                                    r8, r9, r11);
            call_clear_e200AD04();
            cooldown = SOFT_RESET_COOLDOWN;
        }
    }
    ST8(cooldown_ptr, cooldown);
}

/* main_static_screen_fade_8000454(r10 = toolkit; r8, r9, r11 passed to the reinit) */
Next main_static_screen_fade_8000454(void) {
    check_soft_reset(R10, R8, R9, R11);
    RETURN_TO_CALLER();
}
