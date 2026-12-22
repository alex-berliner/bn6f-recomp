/*
 * event_flags.c — the game's event (story progress) flags: bn6f asm03_0.s,
 * 0x0802F110-0x0802F238.
 *
 * The flags are a bit array at [toolkit + oToolkit_EventFlagsPtr]: flag n
 * is bit 7 - n % 8 of byte n / 8 (each byte's first flag is its top bit).
 * Flag numbers are 16-bit; the FromImmediate variants take them as two
 * bytes, r0 = high and r1 = low, which costs the game's scripts 4 bytes of
 * code instead of a literal (they fall through into the plain version).
 *
 * Every function leaves the registers and flags the original leaves (r3 =
 * the flag's byte, r1 = its mask, r0 = the byte's value), because lifted
 * callers may read them: callers of TestEventFlag branch on Z.
 */
#include "game.h"
#include "runtime.h"

static inline u32 flag_array(void) { return LD32(R10 + oToolkit_EventFlagsPtr); }
static inline u32 flag_mask(u32 flag) { return 0x80u >> (flag & 7); }

static inline u32 from_immediate(u32 high, u32 low) { return (high << 8) | low; }

/* ---- single flags ---- */

static EventFlagByte event_flag_byte(u32 flag) {
    u32 array = eToolkit.EventFlagsPtr;
    u32 address = array + (flag >> 3);
    return (EventFlagByte){ LD8(address), flag_mask(flag), address, array };
}

EventFlagByte story_flag_test(u32 flag) {
    return event_flag_byte(flag);
}

EventFlagByte story_flag_set(u32 flag) {
    EventFlagByte at = event_flag_byte(flag);
    at.value |= at.mask;
    ST8(at.address, at.value);
    return at;
}

EventFlagByte story_flag_clear(u32 flag) {
    EventFlagByte at = event_flag_byte(flag);
    at.value &= ~at.mask;
    ST8(at.address, at.value);
    return at;
}

EventFlagByte story_flag_toggle(u32 flag) {
    EventFlagByte at = event_flag_byte(flag);
    at.value ^= at.mask;
    ST8(at.address, at.value);
    return at;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low)   { return story_flag_test(from_immediate(high, low)); }
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low)    { return story_flag_set(from_immediate(high, low)); }
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low)  { return story_flag_clear(from_immediate(high, low)); }
EventFlagByte story_flag_toggle_from_immediate(u32 high, u32 low) { return story_flag_toggle(from_immediate(high, low)); }

/* The adapters. V is from `add r3, r3, r1` (array + flag / 8), C is 0 (both shifts that follow shift out a zero
 * bit), N and Z are from the last orr, bic, eor or tst. */
Next SetEventFlag(void) {
    EventFlagByte at = story_flag_set(R0);
    R0 = at.value;
    R1 = at.mask;
    R3 = at.address;
    SET_FLAGS_ADD(at.array, at.address - at.array);
    cpu.c = 0;
    SET_FLAGS_NZ(at.value);
    RETURN_TO_CALLER();
}

Next SetEventFlagFromImmediate(void) {
    EventFlagByte at = story_flag_set_from_immediate(R0, R1);
    R0 = at.value;
    R1 = at.mask;
    R3 = at.address;
    SET_FLAGS_ADD(at.array, at.address - at.array);
    cpu.c = 0;
    SET_FLAGS_NZ(at.value);
    RETURN_TO_CALLER();
}

Next ClearEventFlag(void) {
    EventFlagByte at = story_flag_clear(R0);
    R0 = at.value;
    R1 = at.mask;
    R3 = at.address;
    SET_FLAGS_ADD(at.array, at.address - at.array);
    cpu.c = 0;
    SET_FLAGS_NZ(at.value);
    RETURN_TO_CALLER();
}

Next ClearEventFlagFromImmediate(void) {
    EventFlagByte at = story_flag_clear_from_immediate(R0, R1);
    R0 = at.value;
    R1 = at.mask;
    R3 = at.address;
    SET_FLAGS_ADD(at.array, at.address - at.array);
    cpu.c = 0;
    SET_FLAGS_NZ(at.value);
    RETURN_TO_CALLER();
}

Next ToggleEventFlag(void) {
    EventFlagByte at = story_flag_toggle(R0);
    R0 = at.value;
    R1 = at.mask;
    R3 = at.address;
    SET_FLAGS_ADD(at.array, at.address - at.array);
    cpu.c = 0;
    SET_FLAGS_NZ(at.value);
    RETURN_TO_CALLER();
}

Next ToggleEventFlagFromImmediate(void) {
    EventFlagByte at = story_flag_toggle_from_immediate(R0, R1);
    R0 = at.value;
    R1 = at.mask;
    R3 = at.address;
    SET_FLAGS_ADD(at.array, at.address - at.array);
    cpu.c = 0;
    SET_FLAGS_NZ(at.value);
    RETURN_TO_CALLER();
}

Next TestEventFlag(void) {
    EventFlagByte at = story_flag_test(R0);
    R0 = at.value;
    R1 = at.mask;
    R3 = at.address;
    SET_FLAGS_ADD(at.array, at.address - at.array);
    cpu.c = 0;
    SET_FLAGS_NZ(at.value & at.mask);
    RETURN_TO_CALLER();
}

Next TestEventFlagFromImmediate(void) {
    EventFlagByte at = story_flag_test_from_immediate(R0, R1);
    R0 = at.value;
    R1 = at.mask;
    R3 = at.address;
    SET_FLAGS_ADD(at.array, at.address - at.array);
    cpu.c = 0;
    SET_FLAGS_NZ(at.value & at.mask);
    RETURN_TO_CALLER();
}

/* What the original's address arithmetic leaves in the flags (see above); N and Z are the caller's to set. */
static inline void address_flags(u32 array, u32 flag) {
    SET_FLAGS_ADD(array, flag >> 3);
    cpu.c = 0;
}

enum FlagOp { SET, CLEAR, TOGGLE };

static inline u32 range_from_immediate(void) { return from_immediate(R0, R1); }

/* ---- ranges: r0 = first flag, r2 = count; r4, r5 (and r6, r7 for the
 * test) are preserved. The original's loop is `sub r2, #1; bgt`: it runs
 * at least once, and r2 and the flags come from that last subtraction. ---- */

static Next change_range(u32 flag, enum FlagOp op) {
    u32 array = flag_array(), left = R2, before;
    do {
        u32 byte = array + (flag >> 3), mask = flag_mask(flag);
        u32 value = LD8(byte);
        value = op == SET ? value | mask : op == CLEAR ? value & ~mask : value ^ mask;
        ST8(byte, value);
        R0 = value;
        R1 = mask;
        R3 = byte;
        flag++;
        before = left--;
    } while ((s32)before > 1);
    R2 = left;
    SET_FLAGS_CMP(before, 1);
    RETURN_TO_CALLER();
}

Next SetEventFlagRange(void)                 { return change_range(R0, SET); }
Next SetEventFlagRangeFromImmediate(void)    { return change_range(range_from_immediate(), SET); }
Next ClearEventFlagRange(void)               { return change_range(R0, CLEAR); }
Next ClearEventFlagRangeFromImmediate(void)  { return change_range(range_from_immediate(), CLEAR); }
Next ToggleEventFlagRange(void)              { return change_range(R0, TOGGLE); }
Next ToggleEventFlagRangeFromImmediate(void) { return change_range(range_from_immediate(), TOGGLE); }

/* r0 = 1 (Z clear) if every flag in the range is set. */
static Next test_range(u32 flag) {
    u32 array = flag_array(), count = R2, left = count, before, set = 0;
    do {
        u32 byte = array + (flag >> 3), mask = flag_mask(flag);
        if (LD8(byte) & mask)
            set++;
        R1 = mask;
        R3 = byte;
        flag++;
        before = left--;
    } while ((s32)before > 1);
    R2 = left;
    R0 = set == count;
    SET_FLAGS_CMP(set, count);            /* cmp r6, r7: C and V */
    SET_FLAGS_NZ(R0);                     /* tst r0, r0 */
    RETURN_TO_CALLER();
}

Next TestEventFlagRange(void)              { return test_range(R0); }
Next TestEventFlagRangeFromImmediate(void) { return test_range(range_from_immediate()); }
