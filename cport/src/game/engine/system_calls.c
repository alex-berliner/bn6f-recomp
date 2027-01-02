/*
 * engine/system_calls.c
 * BIOS calls, flash and SRAM copies, and the compiler division helpers.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── SWI_CpuFastSet ── */
/* The game's own entry to the BIOS CpuFastSet: copies or fills whole blocks of eight words (control as in bios.h). */
static void copy_or_fill_eight_words(const void *source, u32 destination, u32 control) {
    bios_cpu_fast_set(source, destination, control);
}

/* SWI_CpuFastSet(r0 = source, r1 = destination, r2 = control) */
Next SWI_CpuFastSet(void) {
    copy_or_fill_eight_words(G(void, R0), R1, R2);
    RETURN_TO_CALLER();
}

/* ── SWI_CpuSet ── */
/* The game's own entry to the BIOS CpuSet: copies or fills halfwords or words (control as in bios.h).
 * Returns the destination the BIOS is left with: past the last word, or where it was after halfwords. */
static u32 copy_or_fill_units(const void *source, u32 destination, u32 control) {
    bios_cpu_set(source, destination, control);
    if (control & BIOS_WORDS) {
        return destination + (control & BIOS_COUNT_MASK) * sizeof(u32);
    }
    return destination;
}

/* SWI_CpuSet(r0 = source, r1 = destination, r2 = control) -> r1 = destination after it, r3 as the BIOS leaves it */
Next SWI_CpuSet(void) {
    R1 = copy_or_fill_units(G(void, R0), R1, R2);
    R3 = BIOS_CPU_SET_RETURN;
    RETURN_TO_CALLER();
}

/* ── SWI_Div ── */
/* The game's own entry to the BIOS Div: signed, with the remainder and the size of the quotient. */
static BiosDivision divide_signed(s32 numerator, s32 denominator) {
    return bios_divide(numerator, denominator);
}

/* SWI_Div(r0 = numerator, r1 = denominator) -> r0 = quotient, r1 = remainder, r3 = |quotient| */
Next SWI_Div(void) {
    BiosDivision division = divide_signed((s32)R0, (s32)R1);
    R0 = (u32)division.quotient;
    R1 = (u32)division.remainder;
    R3 = division.magnitude;
    RETURN_TO_CALLER();
}

/* ── SWI_LZ77UnCompReadNormalWrite16bit ── */
/* The game's own entry to the BIOS LZ77UnCompVram: unpacks LZ77 data (with its header) into video memory. */
static void unpack_lz77_to_vram(const void *source, u32 destination) {
    bios_lz77_unpack_vram(source, destination);
}

/* SWI_LZ77UnCompReadNormalWrite16bit(r0 = source, r1 = destination) */
Next SWI_LZ77UnCompReadNormalWrite16bit(void) {
    unpack_lz77_to_vram(G(void, R0), R1);
    RETURN_TO_CALLER();
}

/* ── SWI_LZ77UnCompReadNormalWrite8bit ── */
/* The game's own entry to the BIOS LZ77UnCompWram: unpacks LZ77 data (with its header) into work RAM.
 * Returns where the unpacked data ends. */
static u32 unpack_lz77_to_ram(const void *source, u32 destination) {
    return bios_lz77_unpack(source, destination);
}

/* SWI_LZ77UnCompReadNormalWrite8bit(r0 = source, r1 = destination) -> r1 = end of the unpacked data; r3 = 0, which the
 * BIOS's count of bytes to repeat has come down to */
Next SWI_LZ77UnCompReadNormalWrite8bit(void) {
    R1 = unpack_lz77_to_ram(G(void, R0), R1);
    R3 = 0;
    RETURN_TO_CALLER();
}

/* ── SWI_Sqrt ── */
/* The game's own entry to the BIOS Sqrt: the square root of an unsigned number, rounded down. */
static u32 square_root(u32 value) {
    return bios_square_root(value);
}

/* SWI_Sqrt(r0 = value) -> r0 = its square root */
Next SWI_Sqrt(void) {
    R0 = square_root(R0);
    RETURN_TO_CALLER();
}

/* ── copyBytesForward_814D8CC ── */
/* Copies count bytes forward from src to dst, one byte at a time.
 * Returns the address just past the copied bytes, and a loop sentinel that is -1 if any
 * bytes were copied, else 0. */
typedef struct {
    u32 dst_end;
    u32 loop_sentinel;
} CopyBytesResult;

static CopyBytesResult copy_bytes_copyBytes(u8 *src, u8 *dst, u32 count) {
    CopyBytesResult res;
    for (u32 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
    res.dst_end = (uintptr_t)dst + count;
    if (count != 0) {
        res.loop_sentinel = -1;
    } else {
        res.loop_sentinel = 0;
    }
    return res;
}

/* copyBytesForward_814D8CC: 0814D8CC-0814D8F0 THUMB, bn6f libs.s:21025
 * inputs: r0 r1 r2 lr; outputs: nz c v r0 r1 r2 r3 r4; preserved: r4 */
Next copyBytesForward_814D8CC(void) {
    CopyBytesResult res = copy_bytes_copyBytes(G(u8, R0), G(u8, R1), R2);
    R1 = res.dst_end;
    R2 = res.loop_sentinel;
    R3 = 0xFFFFFFFFu;
    R0 = LR;             /* original pops the saved lr into r0 before bx r0 */
    SET_FLAGS_CMP(0, 0); /* last compare is always equal: Z=1, C=1, N=0, V=0 */
    RETURN_TO_CALLER();
}

/* ── save_readSramViaStackCopy_814D8F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_dispatchCallFromCallback_814DA6C has no typed C interface yet */
static inline void call_rfu_dispatchCallFromCallback_814DA6C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(rfu_dispatchCallFromCallback_814DA6C);
}

/* Result of dispatch_with_copied_code: r0 is the saved return address, and
 * r4-r6 are the caller's values, restored after the callee clobbers them. */

/* Copies the code block between copyBytesForward_814D8CC and save_readSramViaStackCopy_814D8F0 into a stack buffer,
 * then calls rfu_dispatchCallFromCallback with the buffer address in r3. */
DispatchResult_sub_814D8F0 dispatch_with_copied_code(u32 r0, u32 r1, u32 r2, u32 saved_r4, u32 saved_r5, u32 saved_r6,
                                                     u32 saved_lr) {
    DispatchResult_sub_814D8F0 out;
    u32 span, halfword_count;
    u16 *src;
    u16 *buffer;

    /* Set the low two bits of GamePakWaitstateControl to 3. */
    ST16(A_GamePakWaitstateControl, (LD16(A_GamePakWaitstateControl) & 0xFFFC) | 3);

    /* register form: the copied code runs from a stack buffer whose guest address
     * is passed to the callee in r3, so the buffer must sit at the guest SP.
     * 0x90 = 0x10 bytes for the registers the original pushes + 0x80 for the buffer,
     * which keeps the buffer at the same guest address as the original. */
    SP -= 0x90;
    buffer = G(u16, SP);

    /* Copy (span << 15) >> 16 halfwords, as the original's shift loop does. */
    span = (A_save_readSramViaStackCopy_814D8F0 + 1) - (A_copyBytesForward_814D8CC + 1);
    halfword_count = (span << 15) >> 16;
    src = G(u16, (A_copyBytesForward_814D8CC + 1) & ~1u);
    for (u32 i = 0; i < halfword_count; i++) {
        ST16((u32)(uintptr_t)buffer + 2 * i, LD16((u32)(uintptr_t)src + 2 * i));
    }

    /* The callee takes r4-r6 from the original's moves: r4 = r0, r5 = r1, r6 = r2. */
    call_rfu_dispatchCallFromCallback_814DA6C(r0, r1, r2, (u32)(uintptr_t)buffer + 1, r0, r1, r2);

    /* Undo the frame adjustment, then restore what the original pops. */
    SP += 0x90;
    out.return_addr = saved_lr;
    out.r4 = saved_r4;
    out.r5 = saved_r5;
    out.r6 = saved_r6;
    return out;
}

/* save_readSramViaStackCopy_814D8F0: the original pops the saved lr into r0 and exits with bx r0. */
Next save_readSramViaStackCopy_814D8F0(void) {
    DispatchResult_sub_814D8F0 out = dispatch_with_copied_code(R0, R1, R2, R4, R5, R6, LR);
    R0 = out.return_addr;
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── libSave_CopyToGamePak ── */
enum {
    SRAM_WAIT_FIELD = 3,   /* WAITCNT bits holding the SRAM wait-state setting */
    SRAM_WAIT_SLOWEST = 3, /* 8 cycles */
};

/* Sets the SRAM wait-state field of WAITCNT to the slowest setting, then copies
 * `count` bytes from src to dst one at a time. Always returns -1, where the
 * original's count-down of the remaining bytes ends. */
u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count) {
    u16 waitcnt = REG_WAITCNT;
    REG_WAITCNT = (waitcnt & ~SRAM_WAIT_FIELD) | SRAM_WAIT_SLOWEST;

    u32 i;
    for (i = 0; i < count; i++) {
        dst[i] = src[i];
    }
    return -1;
}

/* libSave_CopyToGamePak(r0 = src, r1 = dst, r2 = byte count) -> r3 = -1.
 * r4 and r5 are restored from the stack by the original, so they are left alone. */
Next libSave_CopyToGamePak(void) {
    R3 = copy_to_gamepak(G(u8, R0), G(u8, R1), R2);
    RETURN_TO_CALLER();
}

/* ── copy_compareToFirstMismatch ── */
/* Result of copy_compareToFirstMismatch. The flags the original leaves behind are
 * those of a SUBS of flag_lhs - flag_rhs. */
typedef struct {
    u32 mismatch_addr; /* address of the first mismatching byte in B, or 0 if none */
    u32 count_left;    /* count when nothing is compared, else the -1 loop sentinel */
    u32 end_addr;      /* address in B just past the last byte examined */
    u32 flag_lhs;      /* flags: SUBS flag_lhs, flag_rhs */
    u32 flag_rhs;
} CompareResult;

/* Compare up to `count` bytes of B against A and stop at the first mismatch.
 * Returns the address of that mismatching byte in B, or 0 if all bytes match.
 * `addrB` is the game address of `bytesB`, used to report positions in B. */
static CompareResult compare_to_first_mismatch(const u8 *bytesA, const u8 *bytesB, u32 addrB, u32 count) {
    CompareResult out;
    u32 i;

    /* Defaults for count == 0: nothing is read, so the count and B position are unchanged. */
    out.count_left = count;
    out.mismatch_addr = 0;
    out.end_addr = addrB;
    out.flag_lhs = 0;
    out.flag_rhs = 0;
    if (count == 0) {
        return out;
    }

    out.count_left = -1; /* the original sets up its loop sentinel before looping */
    for (i = 0; i < count; i++) {
        u8 byteB = bytesB[i];
        u8 byteA = bytesA[i];
        if (byteB != byteA) {
            /* The original's flags come from subtracting 1 from the address past this byte. */
            out.mismatch_addr = addrB + i;
            out.end_addr = addrB + i + 1;
            out.flag_lhs = out.end_addr;
            out.flag_rhs = 1;
            return out;
        }
    }
    /* All bytes matched: the flags are those of an equal compare followed by a zero result. */
    out.end_addr = addrB + count;
    return out;
}

/* sub(r0 = ptrA, r1 = ptrB, r2 = count) -> r0; the original restores r1 from the saved LR. */
Next copy_compareToFirstMismatch(void) {
    CompareResult r = compare_to_first_mismatch(G(u8, R0), G(u8, R1), R1, R2);
    R0 = r.mismatch_addr;
    R2 = r.count_left;
    R3 = r.end_addr;
    R1 = LR; /* pop {r1} loads the return address into r1 */
    SET_FLAGS_CMP(r.flag_lhs, r.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── save_runCompareRoutineFromStack_814D9C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_dispatchCallFromCallback_814DA6C has no typed C interface yet */
static inline void call_rfu_dispatchCallFromCallback_814DA6C_sub_814D9C4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5,
                                                                         u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(rfu_dispatchCallFromCallback_814DA6C);
}

/* Entry-point results: r1 gets the return address popped from the stack, r4-r6 are restored. */
typedef struct {
    u32 r1, r4, r5, r6;
} callback_epilogue_regs;

/* Point GamePak WAITCNT at the low two wait-state bits set to 3 (bits 0-1 of the value). */
static void set_gamepak_waitstate_low_bits(void) {
    u16 waitcnt = LD16(GamePakWaitstateControl);
    ST16(GamePakWaitstateControl, (waitcnt & 0xFFFC) | 3);
}

/* Copy a Thumb routine into the stack buffer. The copied length in halfwords is the
 * distance from copy_compareToFirstMismatch to this function, taken as a 16-bit count. */
static void copy_code_to_stack(u16 *buffer) {
    u16 *src = G(u16, (A_copy_compareToFirstMismatch + 1) & ~1u);
    u32 distance = (A_save_runCompareRoutineFromStack_814D9C4 + 1) - (A_copy_compareToFirstMismatch + 1);
    u32 halfword_count = (distance << 15) >> 16;

    for (u32 i = 0; i < halfword_count; i++) {
        buffer[i] = src[i];
    }
}

/* Set up the copied code, then call the RFU callback dispatcher through the stack buffer.
 * The dispatcher receives the entry r0-r2 both as its arguments and as r4-r6.
 * The caller's r4-r6 and return address are passed back so the adapter can restore them. */
static callback_epilogue_regs run_callback_from_stack_copy(u16 *buffer, u32 arg0, u32 arg1, u32 arg2, u32 saved_r4,
                                                           u32 saved_r5, u32 saved_r6, u32 return_addr) {
    callback_epilogue_regs regs;

    set_gamepak_waitstate_low_bits();
    copy_code_to_stack(buffer);

    /* r3 is the Thumb address of the copied code (buffer + 1). */
    call_rfu_dispatchCallFromCallback_814DA6C_sub_814D9C4(arg0, arg1, arg2, (uintptr_t)buffer + 1, arg0, arg1, arg2);

    regs.r1 = return_addr;
    regs.r4 = saved_r4;
    regs.r5 = saved_r5;
    regs.r6 = saved_r6;
    return regs;
}

/* save_runCompareRoutineFromStack_814D9C4(r0, r1, r2, r7-r12, lr) -> r0-r12, flags */
Next save_runCompareRoutineFromStack_814D9C4(void) {
    SP -= 0xD0; /* 0x10 saved-register area (not written) + 0xC0 stack buffer */
    callback_epilogue_regs regs = run_callback_from_stack_copy(G(u16, SP), R0, R1, R2, R4, R5, R6, LR);
    R1 = regs.r1;
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    SP += 0xD0;
    RETURN_TO_CALLER();
}

/* ── copy_saveWriteVerify3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak(u8 *src, u8 *dst, u32 count) {
    copy_to_gamepak(src, dst, count);
}

typedef struct {
    u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_save_runCompareRoutineFromStack_814D9C4_result;
/* register form: generated wrapper: save_runCompareRoutineFromStack_814D9C4 has no typed C interface yet */
static inline call_save_runCompareRoutineFromStack_814D9C4_result call_save_runCompareRoutineFromStack_814D9C4(
    u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
    return (call_save_runCompareRoutineFromStack_814D9C4_result){R0, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

#define SAVE_WRITE_ATTEMPTS 3

/* Write a block to the save chip and read it back to verify it, retrying up to
 * three times. Returns the last compare result (0 = the save matches).
 * r8, r9, r11 and r12 are only threaded through to the compare routine. */
static u32 write_save_and_verify(u8 *src, u8 *dest, u32 size, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 mismatch = 0;
    u32 attempt = 0;

    while (attempt < SAVE_WRITE_ATTEMPTS) {
        call_libSave_CopyToGamePak(src, dest, size);

        call_save_runCompareRoutineFromStack_814D9C4_result verify = call_save_runCompareRoutineFromStack_814D9C4(
            (u32)(uintptr_t)src, (u32)(uintptr_t)dest, size, attempt, r8, r9, r11, r12);
        mismatch = verify.r0;
        if (mismatch == 0) {
            break;
        }

        /* carry on with the registers as the compare routine left them */
        r8 = verify.r8;
        r9 = verify.r9;
        r11 = verify.r11;
        r12 = verify.r12;
        attempt = (u8)(verify.r7 + 1);
    }

    return mismatch;
}

/* copy_saveWriteVerify3(r0 = source, r1 = destination, r2 = size) */
Next copy_saveWriteVerify3(void) {
    u32 saved_r7 = R7; /* the compare call uses r7; callers expect it back */
    write_save_and_verify(G(u8, R0), G(u8, R1), R2, R8, R9, R11, R12);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfufunc_tailCallStub_814DA64 ── */
/* register form: a bare `bx r1`, the target of the compiler's calls through a pointer: the callee gets every register
 * and the return address of the caller as they are, and returns to it, so there is no C call to write. */
Next rfufunc_tailCallStub_814DA64(void) {
    return jump_to(R1);
}

/* ── rfu_callFuncByPtr_814DA68 ── */
/* register form: a bare `bx r2`, the target of the compiler's calls through a pointer: the callee gets every register
 * and the return address of the caller as they are, and returns to it, so there is no C call to write. */
Next rfu_callFuncByPtr_814DA68(void) {
    return jump_to(R2);
}

/* ── rfu_dispatchCallFromCallback_814DA6C ── */
/* register form: a bare `bx r3`, the target of the compiler's calls through a pointer: the callee gets every register
 * and the return address of the caller as they are, and returns to it, so there is no C call to write. */
Next rfu_dispatchCallFromCallback_814DA6C(void) {
    return jump_to(R3);
}

/* ── divsi3_814DA9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void null_callback(void);
/* generated wrapper: nullsub_1 calls its typed function null_callback directly (C values, no guest registers) */
static inline void call_nullsub_1_divsi3_814DA9C(void) {
    null_callback();
}

/* Lining up the divisor: it can take another 4-bit step while below the first
 * limit, and another 1-bit step while its top bit is clear. */
#define NIBBLE_STEP_LIMIT 0x10000000u
#define BIT_STEP_LIMIT    0x80000000u
/* Each long-division pass tries the current quotient bit and this many below it. */
#define LOWER_BITS_PER_PASS 3

/* Register results of the signed divide. flag_lhs - flag_rhs is the last
 * flag-setting operation, which callers can branch on. */

/* Signed division, rounding toward zero. Dividing by zero returns 0 and leaves
 * the magnitude, bit and signs outputs as they were (passed in as
 * old_magnitude, old_bit, old_signs). */
DivideResult_divsi3_814DA9C signed_divide(u32 numerator, u32 denominator, u32 old_magnitude, u32 old_bit,
                                          u32 old_signs) {
    DivideResult_divsi3_814DA9C result;

    if (denominator == 0) {
        call_nullsub_1_divsi3_814DA9C(); /* divide-by-zero hook, does nothing */
        result.quotient = 0;
        result.divisor = denominator;
        result.magnitude = old_magnitude;
        result.bit = old_bit;
        result.signs = old_signs;
        result.flag_lhs = 0;
        result.flag_rhs = 0;
        return result;
    }

    u32 signs = numerator ^ denominator;
    u32 remainder = (s32)numerator < 0 ? 0u - numerator : numerator;
    u32 divisor = (s32)denominator < 0 ? 0u - denominator : denominator;
    u32 quotient = 0;
    u32 bit = 1;

    if (remainder >= divisor) {
        /* line the divisor up with the numerator: by nibbles, then by bits */
        while (divisor < NIBBLE_STEP_LIMIT && divisor < remainder) {
            divisor <<= 4;
            bit <<= 4;
        }
        while (divisor < BIT_STEP_LIMIT && divisor < remainder) {
            divisor <<= 1;
            bit <<= 1;
        }

        /* long division, four quotient bits per pass */
        for (;;) {
            if (remainder >= divisor) {
                remainder -= divisor;
                quotient |= bit;
            }
            for (u32 shift = 1; shift <= LOWER_BITS_PER_PASS; shift++) {
                if (remainder >= (divisor >> shift)) {
                    remainder -= divisor >> shift;
                    quotient |= bit >> shift;
                }
            }
            if (remainder == 0) {
                break;
            }
            bit >>= 4;
            if (bit == 0) {
                break;
            }
            divisor >>= 4;
        }
    }

    result.divisor = divisor;
    result.magnitude = quotient;
    result.bit = bit;
    result.signs = signs;

    /* apply the sign */
    if ((s32)signs < 0) {
        result.quotient = 0u - quotient;
        result.flag_lhs = 0;
        result.flag_rhs = quotient;
    } else {
        result.quotient = quotient;
        result.flag_lhs = signs;
        result.flag_rhs = 0;
    }
    return result;
}

/* divsi3_814DA9C(r0 = numerator, r1 = denominator) -> r0 = quotient */
Next divsi3_814DA9C(void) {
    DivideResult_divsi3_814DA9C result = signed_divide(R0, R1, R2, R3, R12);
    R0 = result.quotient;
    R1 = result.divisor;
    R2 = result.magnitude;
    R3 = result.bit;
    R12 = result.signs;
    SET_FLAGS_CMP(result.flag_lhs, result.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── nullsub_1 ── */
/* nullsub_1 at 0x0814DB30: an empty stub. Callers use it as a do-nothing
 * callback, so it has no work to do and just returns to the caller. */
void null_callback(void) {
}

/* nullsub_1 (0814DB30): mov pc, lr. Returns to the caller and changes nothing. */
Next nullsub_1(void) {
    null_callback();
    RETURN_TO_CALLER();
}

/* ── __umodsi3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void null_callback(void);
/* generated wrapper: nullsub_1 calls its typed function null_callback directly (C values, no guest registers) */
static inline void call_nullsub_1(void) {
    null_callback();
}

enum {
    WORD_BITS = 32,
    /* Each pass tries the step and these fractions of it, as right shifts. */
    HALF_SHIFT = 1,
    QUARTER_SHIFT = 2,
    EIGHTH_SHIFT = 3
};

/* The top three bits of the quotient word: they flag the fractions subtracted by rotated-down weights. */
#define FRACTION_FLAG_BITS 0xE0000000u

/* Rotate right by 1..3 bits as the ARM ROR does: a bit shifted out at the bottom wraps to the top. */
static u32 rotate_right(u32 value, u32 bits) {
    return (value >> bits) | (value << (WORD_BITS - bits));
}

/* Subtract step from *remainder if that does not go negative. Returns true when it was subtracted. */
static bool subtract_if_fits(u32 *remainder, u32 step) {
    if (*remainder < step) {
        return false;
    }
    *remainder -= step;
    return true;
}

/* Unsigned dividend % divisor, using the game's shift-and-subtract method.
 * A zero divisor calls nullsub_1 and gives remainder 0. quotient_in and mark_in
 * are returned unchanged on the paths that do no division. */
UnsignedModResult unsigned_mod32(u32 dividend, u32 divisor, u32 quotient_in, u32 mark_in) {
    UnsignedModResult result = {dividend, quotient_in, mark_in};
    u32 remainder, step, bit, quotient, mark, top;

    if (divisor == 0) {
        call_nullsub_1();
        result.remainder = 0;
        return result;
    }
    if (dividend < divisor) {
        return result;
    }

    remainder = dividend;
    step = divisor;
    bit = 1;

    /* Scale the divisor and its bit weight up by 16 while below 2^28 and below the
     * dividend, then by 2 while below 2^31. */
    top = 1u << 28;
    while (step < top && step < remainder) {
        step <<= 4;
        bit <<= 4;
    }
    top <<= 3;
    while (step < top && step < remainder) {
        step <<= 1;
        bit <<= 1;
    }

    /* Each pass subtracts the step, its half, quarter and eighth, recording the weight of the fractions. */
    for (;;) {
        quotient = 0;
        subtract_if_fits(&remainder, step);
        if (subtract_if_fits(&remainder, step >> HALF_SHIFT)) {
            quotient |= rotate_right(bit, HALF_SHIFT);
        }
        if (subtract_if_fits(&remainder, step >> QUARTER_SHIFT)) {
            quotient |= rotate_right(bit, QUARTER_SHIFT);
        }
        if (subtract_if_fits(&remainder, step >> EIGHTH_SHIFT)) {
            quotient |= rotate_right(bit, EIGHTH_SHIFT);
        }

        mark = bit;
        if (remainder == 0 || (bit >> 4) == 0) {
            break;
        }
        bit >>= 4;
        step >>= 4;
    }

    /* Keep only the top quotient bits and add back the divisor fractions they flag. */
    quotient &= FRACTION_FLAG_BITS;
    if (quotient != 0) {
        if (quotient & rotate_right(mark, EIGHTH_SHIFT)) {
            remainder += step >> EIGHTH_SHIFT;
        }
        if (quotient & rotate_right(mark, QUARTER_SHIFT)) {
            remainder += step >> QUARTER_SHIFT;
        }
        if (quotient & rotate_right(mark, HALF_SHIFT)) {
            remainder += step >> HALF_SHIFT;
        }
    }

    result.remainder = remainder;
    result.quotient = quotient;
    result.mark = mark;
    return result;
}

/* __umodsi3(r0 = dividend, r1 = divisor) -> r0 = remainder; r2, r12 as the original leaves them */
Next __umodsi3(void) {
    UnsignedModResult res = unsigned_mod32(R0, R1, R2, R12);
    R0 = res.remainder;
    R2 = res.quotient;
    R12 = res.mark;
    RETURN_TO_CALLER();
}

/* ── umul3232H32 ── */
/* High 32 bits of the unsigned 64-bit product a * b.
 * Built from 16-bit halves so it needs only 32-bit arithmetic. */
u32 umul3232_high(u32 a, u32 b) {
    u32 a_lo = a & 0xFFFF;
    u32 a_hi = a >> 16;
    u32 b_lo = b & 0xFFFF;
    u32 b_hi = b >> 16;

    u32 lo_lo = a_lo * b_lo;
    u32 lo_hi = a_lo * b_hi;
    u32 hi_lo = a_hi * b_lo;
    u32 hi_hi = a_hi * b_hi;

    /* Sum of the middle terms, plus the carry out of the lowest partial product. */
    u32 middle = (lo_lo >> 16) + (lo_hi & 0xFFFF) + (hi_lo & 0xFFFF);

    return hi_hi + (lo_hi >> 16) + (hi_lo >> 16) + (middle >> 16);
}

/* umul3232H32(r0 = a, r1 = b) -> r0 = high 32 bits of a * b.
 * r2 and r3 are scratch; no flags are set. */
Next umul3232H32(void) {
    R0 = umul3232_high(R0, R1);
    RETURN_TO_CALLER();
}
