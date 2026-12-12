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
/* Zero-fill memory in 4-byte words, walking backwards from the end of the
 * range: for each step, decrement the byte count by 4 and clear the word at
 * dst + count. The count must be a multiple of 4. r1 and r2 end clobbered
 * (the count is consumed; r2 is the zero constant), flags end Z-set. */

static void clear_memory(u32 dst, u32 byte_count) {
    while (byte_count != 0) {
        byte_count -= 4;
        ST32(dst + byte_count, 0);
    }
}

/* start_clearMemory(r0 = dst, r1 = byte count) */
Next start_clearMemory(void) {
    clear_memory(R0, R1);
    RETURN_TO_CALLER();
}

/* ── start_copyMemory ── */
/* start_copyMemory copies 'size' bytes (r2) from src (r0) to dst (r1),
 * one word at a time, walking backwards from the end of the buffers.
 * Each iteration pre-decrements r2 by 4, copies the word at that offset,
 * and loops until the subtraction yields zero. The Z/C/V flags the
 * callers see are those of that final SUBS (r2 was 4, so Z set, C set,
 * V clear); r2 ends at 0 and r3 holds the last word copied. */

/* Result of the copy: the value r2 held before the final subtraction
 * (so the adapter can set the flags exactly as that SUBS did), the
 * final r2, and the last word read into r3. */
struct start_copyMemory_result {
    u32 size_before_last_sub;
    u32 final_r2;
    u32 last_word;
};

static struct start_copyMemory_result copy_memory_backwards(u32 src, u32 dst, u32 size) {
    u32 size_before_last_sub = size;
    u32 last_word = 0;

    do {
        size_before_last_sub = size;
        size -= 4;
        last_word = LD32(src + size);
        ST32(dst + size, last_word);
    } while (size != 0);

    struct start_copyMemory_result result;
    result.size_before_last_sub = size_before_last_sub;
    result.final_r2 = size;
    result.last_word = last_word;
    return result;
}

/* inputs: r0 = src, r1 = dst, r2 = size (bytes), lr = return address
 * outputs: nz c v from the final SUBS, r2 = 0, r3 = last word copied */
Next start_copyMemory(void) {
    struct start_copyMemory_result result = copy_memory_backwards(R0, R1, R2);
    R2 = result.final_r2;
    R3 = result.last_word;
    SET_FLAGS_CMP(result.size_before_last_sub, 4);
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
