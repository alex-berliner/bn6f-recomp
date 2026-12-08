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
static JoypadStateOutputs update_joypad_state(u32 toolkit) {
    JoypadStateOutputs out;
    u32 joypad = LD32(toolkit + oToolkit_JoypadPtr);

    /* Low-sensitivity timer counts 0..4 and wraps back to 0. */
    u32 timer = (u32)LD8(joypad + oJoypad_LowSensitivityTimer) + 1;
    if (timer > 4)
        timer = 0;
    ST8(joypad + 0x13, timer);

    /* KEYINPUT is active-low, so invert it: pressed buttons become 1 bits. */
    u32 pressed_now = ~(u32)LD16(A_KeyStatus);
    u32 pressed_before = LD16(joypad);
    ST16(joypad + 6, pressed_before);
    ST16(joypad, pressed_now);

    u32 held = pressed_now & pressed_before;
    u32 last_counter = 0;

    /* Per-button hold counters: a press passes on its first frame,
     * and a long hold passes again only on frames where timer is 0. */
    for (u32 button = 0; button < 10; button++) {
        u32 bit = 1u << button;
        u32 counter_addr = joypad + 8 + button;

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

    ST16(joypad + 4, held);
    out.not_pressed_before = ~pressed_before;
    out.just_pressed = pressed_now & out.not_pressed_before;
    ST16(joypad + 2, out.just_pressed);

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
