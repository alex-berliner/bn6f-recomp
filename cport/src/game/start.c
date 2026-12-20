/*
 * start.c: readable functions of bn6f start.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── start_clearMemory ── */
/* Zero-fill memory in words, walking backwards from the end of the range:
 * each step takes one word off the byte count and clears the word at that
 * position. The byte count must be a multiple of the word size. */

enum { WORD_BYTES = sizeof(u32) };

static void clear_memory(u32 *dst, u32 byte_count) {
    while (byte_count != 0) {
        byte_count -= WORD_BYTES;
        dst[byte_count / WORD_BYTES] = 0;
    }
}

/* start_clearMemory(r0 = dst, r1 = byte count) */
Next start_clearMemory(void) {
    clear_memory(G(u32, R0), R1);
    RETURN_TO_CALLER();
}

/* ── start_copyMemory ── */
/* Copies a buffer one word at a time, walking backwards from its end to its
 * start. The size is in bytes, and the loop stops only when it reaches exactly
 * zero, so it must be a non-zero multiple of the word size. */

enum { BYTES_PER_WORD = 4 };

/* Result of the copy: the byte count left before the final subtraction (the
 * flags callers see come from that subtraction), the byte count left after it,
 * and the last word copied. */
struct start_copyMemory_result {
    u32 size_before_last_sub;
    u32 remaining_size;
    u32 last_word;
};

static struct start_copyMemory_result copy_memory_backwards(const u32 *src, u32 *dst, u32 size) {
    u32 size_before_last_sub;
    u32 last_word;

    do {
        size_before_last_sub = size;
        size -= BYTES_PER_WORD;
        last_word = src[size / BYTES_PER_WORD];
        dst[size / BYTES_PER_WORD] = last_word;
    } while (size != 0);

    struct start_copyMemory_result result;
    result.size_before_last_sub = size_before_last_sub;
    result.remaining_size = size;
    result.last_word = last_word;
    return result;
}

/* inputs: r0 = src, r1 = dst, r2 = size (bytes), lr = return address
 * outputs: nz c v from the final SUBS, r2 = 0, r3 = last word copied */
Next start_copyMemory(void) {
    struct start_copyMemory_result result = copy_memory_backwards(G(u32, R0), G(u32, R1), R2);
    R2 = result.remaining_size;
    R3 = result.last_word;
    SET_FLAGS_CMP(result.size_before_last_sub, BYTES_PER_WORD);
    RETURN_TO_CALLER();
}

/* ── entryRomInit_800023C ── */
/* register form: calls sub_3005DA0 outside this file, which has no typed C interface yet.
 * The original pops the saved caller-LR into r0 and bx's to it, so the return value
 * that matters is the caller's LR, not whatever sub_3005DA0 left in r0. */
static u32 call_rom_init(u32 caller_lr) {
    GUEST_CALL(sub_3005DA0);
    return caller_lr;  /* original: pop {r0} gets the saved LR, then bx r0 returns to caller */
}

/* GBA ROM entry stub: invoke the main initialization routine sub_3005DA0,
 * then return to the BIOS/caller. r0 on exit carries the caller's LR. */
Next entryRomInit_800023C(void) {
    R0 = call_rom_init(LR);
    RETURN_TO_CALLER();
}

/* ── SetInterruptCallback ── */
/* SetInterruptCallback (0x0800024C): forwards (interrupt_idx, callback) to the
 * routine at _SetInterruptCallback. The original saves lr, makes the call, then
 * returns to the caller. Results in r2/r3 are whatever the routine leaves there. */

#define SET_INTERRUPT_CALLBACK_ROUTINE (A__SetInterruptCallback + 1)

/* register form: the routine has no wrapper, so it is reached through its code
 * address (mov lr, pc; bx rN). Arguments go in r0 and r1; returns the routine's r0. */
static u32 call_set_interrupt_callback_routine(u32 interrupt_idx, u32 callback) {
    R0 = interrupt_idx;
    R1 = callback;
    GUEST_CALL_ADDR(SET_INTERRUPT_CALLBACK_ROUTINE);
    return R0;
}

/* Register the callback for one interrupt index. */
static void set_interrupt_callback(u32 interrupt_idx, u32 callback) {
    call_set_interrupt_callback_routine(interrupt_idx, callback);
}

/* SetInterruptCallback(r0 = interrupt_idx, r1 = callback) */
Next SetInterruptCallback(void) {
    set_interrupt_callback(R0, R1);
    RETURN_TO_CALLER();
}

/* ── crt0_start_800027C ── */
/* Boot trampoline: calls the routine at sub_3005E18 through its Thumb address
 * (low bit set, as the original's bx needs), then returns to the caller.
 * The original saves LR on the stack and pops it back for the return,
 * so no stack handling is needed here. */
static void call_boot_routine(void) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(A_sub_3005E18 + 1);
}

/* crt0_start_800027C: no inputs used, no outputs. Returns to the caller. */
Next crt0_start_800027C(void) {
    call_boot_routine();
    RETURN_TO_CALLER();
}

/* ── crt0_entry_trampoline_8000288 ── */
/* crt0_entry_trampoline_8000288: 08000288-0800029C THUMB, bn6f start.s:245.
 * Calls init_installCommIntrHandlers through its code address, then returns to
 * the caller's return address. The original pushes lr, calls, pops it into r0
 * and branches there, so the saved return address is the entry lr. */

/* Call a guest function by code address (thumb bit included). */
static void call_guest_init(u32 address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(address);
}

/* Run the interrupt-handler init, then hand back the return address that was
 * in lr on entry. Returns that address for the adapter to jump to. */
static u32 crt0_trampoline_run_init(u32 return_address) {
    call_guest_init(A_init_installCommIntrHandlers + 1);
    return return_address;
}

/* crt0_entry_trampoline_8000288(lr) -> returns to lr; r4 is preserved. */
Next crt0_entry_trampoline_8000288(void) {
    LR = crt0_trampoline_run_init(LR);
    RETURN_TO_CALLER();
}
