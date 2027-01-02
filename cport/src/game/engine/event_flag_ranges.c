/*
 * engine/event_flag_ranges.c
 * Sets, clears and tests event flags, singly and in ranges.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── toolkit_ClearAllEventFlags_802F0C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_toolkit_ClearAllEventFlags_802F0C4(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Size of the event-flag block in bytes: 630 halfwords. */
#define EVENT_FLAG_BLOCK_BYTES (630 * 2)

/* Zero the whole event-flag block of the toolkit. */
void clear_all_event_flags(void) {
    u32 event_flags = (uintptr_t)eToolkit.EventFlagsPtr;
    call_ZeroFillByHalfword_toolkit_ClearAllEventFlags_802F0C4(event_flags, EVENT_FLAG_BLOCK_BYTES);
}

/* toolkit_ClearAllEventFlags_802F0C4 -> no outputs */
Next toolkit_ClearAllEventFlags_802F0C4(void) {
    clear_all_event_flags();
    RETURN_TO_CALLER();
}

/* ── eventflags_ClearTwoHalfwordsAt2DE_802F0D8 ── */
/* Event flags cleared by this routine: 2 halfwords (32 flag bits), starting at offset 0x2DE
 * in the event flags buffer. */
enum {
    EVENT_FLAGS_CLEAR_OFFSET_eventflags_ClearTwoHalfwordsAt2DE_802F0D8 = 0x2DE,
    EVENT_FLAGS_CLEAR_HALFWORDS_eventflags_ClearTwoHalfwordsAt2DE_802F0D8 = 2,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* fill_end and fill_left are the values ZeroFillByHalfword leaves in r2 and r3; this caller ignores them. */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_eventflags_ClearTwoHalfwordsAt2DE_802F0D8(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Zero-fill the event flag halfwords that this routine clears, in the event flags buffer
 * pointed to by the toolkit. */
void clear_two_halfwords_at_2de(void) {
    call_ZeroFillByHalfword_eventflags_ClearTwoHalfwordsAt2DE_802F0D8(
        (uintptr_t)eToolkit.EventFlagsPtr + EVENT_FLAGS_CLEAR_OFFSET_eventflags_ClearTwoHalfwordsAt2DE_802F0D8,
        EVENT_FLAGS_CLEAR_HALFWORDS_eventflags_ClearTwoHalfwordsAt2DE_802F0D8);
}

/* eventflags_ClearTwoHalfwordsAt2DE_802F0D8() -> nothing */
Next eventflags_ClearTwoHalfwordsAt2DE_802F0D8(void) {
    clear_two_halfwords_at_2de();
    RETURN_TO_CALLER();
}

/* ── eventFlags_ClearRangeAt2C8_802F0F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Clear the event-flag block at toolkit->EventFlagsPtr + 0x2C8:
 * 0x16 halfwords are zero-filled. */
#define EVENT_FLAGS_CLEAR_OFFSET    0x2C8
#define EVENT_FLAGS_CLEAR_HALFWORDS 0x16

void clear_event_flag_range_eventFlags_ClearRangeAt2C8_802F0F4(void) {
    u32 event_flags = (uintptr_t)eToolkit.EventFlagsPtr;
    call_ZeroFillByHalfword(event_flags + EVENT_FLAGS_CLEAR_OFFSET, EVENT_FLAGS_CLEAR_HALFWORDS);
}

/* eventFlags_ClearRangeAt2C8_802F0F4 (r10 = toolkit); no outputs */
Next eventFlags_ClearRangeAt2C8_802F0F4(void) {
    clear_event_flag_range_eventFlags_ClearRangeAt2C8_802F0F4();
    RETURN_TO_CALLER();
}

/* ── SetEventFlagRangeFromImmediate ── */
SetFlagRangeResult set_event_flag_range_SetEventFlagRange(u32 first_flag, u32 count);

/* Set a run of consecutive event flags, with the first flag's number given as two bytes:
 * the high part (flag_group) and the low byte (flag_index). */
SetFlagRangeResult set_event_flag_range_from_immediate(u32 flag_group, u32 flag_index, u32 count) {
    u32 first_flag = (flag_group << 8) | flag_index;

    return set_event_flag_range_SetEventFlagRange(first_flag, count);
}

/* SetEventFlagRangeFromImmediate(r0 = flag group, r1 = flag index, r2 = count)
 * -> r1 = last flag's bit mask, r2 = remaining count, r3 = last flag's byte address */
Next SetEventFlagRangeFromImmediate(void) {
    SetFlagRangeResult r = set_event_flag_range_from_immediate(R0, R1, R2);
    R1 = r.last_mask;
    R2 = r.remaining;
    R3 = (u32)(uintptr_t)r.last_byte;
    RETURN_TO_CALLER();
}

/* ── SetEventFlagRange ── */
/* Register values the original leaves behind after setting a run of flags. */

enum {
    FIRST_FLAG_MASK_SetEventFlagRange = 0x80, /* bit of the lowest-numbered flag in a byte */
    FLAG_BIT_INDEX_MASK_SetEventFlagRange = 7 /* position of a flag within its byte */
};

/* Set `count` consecutive event flags starting at `first_flag`.
 * Flags are stored most significant bit first. At least one flag is always set,
 * even if count is zero or negative. */
SetFlagRangeResult set_event_flag_range_SetEventFlagRange(u32 first_flag, u32 count) {
    u8 *event_flags = eToolkit.EventFlagsPtr;
    u32 flag = first_flag;
    SetFlagRangeResult result;
    bool more;

    result.remaining = count;
    do {
        result.last_byte = &event_flags[flag >> 3];
        result.last_mask = (u32)FIRST_FLAG_MASK_SetEventFlagRange >> (flag & FLAG_BIT_INDEX_MASK_SetEventFlagRange);
        *result.last_byte |= result.last_mask;

        flag++;
        more = (s32)result.remaining > 1;
        result.remaining--;
    } while (more);

    return result;
}

/* SetEventFlagRange(r0 = first flag, r2 = count) -> r1, r2, r3 */
Next SetEventFlagRange(void) {
    SetFlagRangeResult r = set_event_flag_range_SetEventFlagRange(R0, R2);
    R1 = r.last_mask;
    R2 = r.remaining;
    R3 = (u32)(uintptr_t)r.last_byte;
    RETURN_TO_CALLER();
}

/* ── ClearEventFlagRangeFromImmediate ── */
ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count);

/* Clear a run of consecutive event flags whose first flag ID is given as two
 * immediate parts: the high byte and the low byte. Returns where the clearing ended. */
ClearedFlags clear_event_flag_range_from_immediate(u32 flag_high, u32 flag_low, u32 flag_count) {
    u32 first_flag = (flag_high << 8) | flag_low;

    return clear_event_flag_range_ClearEventFlagRange(first_flag, flag_count);
}

/* ClearEventFlagRangeFromImmediate(r0 = flag high byte, r1 = flag low byte, r2 = flag count) */
Next ClearEventFlagRangeFromImmediate(void) {
    ClearedFlags last = clear_event_flag_range_from_immediate(R0, R1, R2);
    R0 = last.byte;
    R2 = last.remaining;
    RETURN_TO_CALLER();
}

/* ── ClearEventFlagRange ── */

enum {
    FLAGS_PER_BYTE = 8,
    FIRST_FLAG_IN_BYTE_MASK = 0x80 /* flags are stored highest bit first */
};

/* Clear `count` consecutive event flags starting at `flag`.
 * At least one flag is always cleared, even if count <= 0. */
ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count) {
    u8 *flags_address = eToolkit.EventFlagsPtr;
    u8 *event_flags = flags_address;
    ClearedFlags last;
    bool more;

    do {
        /* flags are packed eight per byte, highest bit first */
        u32 byte_index = flag / FLAGS_PER_BYTE;

        last.address = (uintptr_t)flags_address + byte_index;
        last.mask = FIRST_FLAG_IN_BYTE_MASK >> (flag % FLAGS_PER_BYTE);
        last.byte = event_flags[byte_index] & ~last.mask;
        event_flags[byte_index] = last.byte;

        flag++;
        more = (s32)count > 1;
        count--;
    } while (more);

    last.remaining = count;
    return last;
}

/* ClearEventFlagRange(r0 = first flag, r2 = number of flags) -> r0-r3 */
Next ClearEventFlagRange(void) {
    ClearedFlags last = clear_event_flag_range_ClearEventFlagRange(R0, R2);
    R0 = last.byte;
    R1 = last.mask;
    R2 = last.remaining;
    R3 = last.address;
    RETURN_TO_CALLER();
}

/* ── TestEventFlagRangeFromImmediate ── */
EventFlagRange test_event_flag_range(u32 flag, u32 count);

/* Test a run of consecutive event flags whose first flag ID is given as two immediate bytes
 * (high byte, low byte). */
EventFlagRange test_event_flag_range_from_immediate(u32 flagHigh, u32 flagLow, u32 count) {
    u32 firstFlag = (flagHigh << 8) | flagLow;

    return test_event_flag_range(firstFlag, count);
}

/* TestEventFlagRangeFromImmediate(r0 = flag high byte, r1 = flag low byte, r2 = count)
 * -> N/Z and registers as TestEventFlagRange leaves them */
Next TestEventFlagRangeFromImmediate(void) {
    EventFlagRange r = test_event_flag_range_from_immediate(R0, R1, R2);
    R1 = r.lastMask;
    R2 = r.remaining;
    R3 = r.lastByte;
    SET_FLAGS_NZ(r.allSet);
    RETURN_TO_CALLER();
}

/* ── TestEventFlagRange ── */
enum {
    FIRST_FLAG_MASK = 0x80, /* flags are stored MSB-first: flag 0 of a byte is its top bit */
    FLAG_BIT_INDEX_MASK = 7 /* position of a flag within its byte */
};

/* Test `count` consecutive event flags starting at `flag`.
 * At least one flag is always tested, even if count is zero or negative.
 * Flags are stored MSB-first within each byte of eEventFlags. */
EventFlagRange test_event_flag_range(u32 flag, u32 count) {
    u8 *eventFlags = eToolkit.EventFlagsPtr;
    const u8 *flagBytes = eventFlags;
    u32 numSet = 0;
    u32 remaining = count;
    bool more;
    EventFlagRange result;

    do {
        result.lastByte = (uintptr_t)eventFlags + (flag >> 3);
        result.lastMask = FIRST_FLAG_MASK >> (flag & FLAG_BIT_INDEX_MASK);
        if (flagBytes[flag >> 3] & result.lastMask) {
            numSet++;
        }
        flag++;
        more = (s32)remaining > 1;
        remaining--;
    } while (more);

    result.remaining = remaining;
    result.allSet = numSet == count;
    return result;
}

/* TestEventFlagRange(r0 = first flag, r2 = count) -> Z clear if all are set; r1, r2, r3 */
Next TestEventFlagRange(void) {
    EventFlagRange r = test_event_flag_range(R0, R2);
    R1 = r.lastMask;
    R2 = r.remaining;
    R3 = r.lastByte;
    SET_FLAGS_NZ(r.allSet);
    RETURN_TO_CALLER();
}

/* ── addMail_802f238 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline u32 call_SetEventFlag(u32 flag) {
    return story_flag_set(flag).address;
}

/* Mail list: MAIL_LIST holds one byte per entry, MAIL_COUNT holds the entry count.
 * Each new entry goes to the front; the older entries shift back by one. */
#define MAIL_LIST  A_byte_2006530
#define MAIL_COUNT dword_2001140

enum {
    MAIL_ID_BASE = 0x1CA0,              /* mail id of the first list value */
    MAIL_COMPANION_FLAG_DISTANCE = 0x80 /* from a mail's event flag to its companion flag */
};

/* Sets the two mail flags, shifts the list back one slot, and stores the new id at the front. */
AddMailResult add_mail_entry(u32 raw_id) {
    AddMailResult out;
    u32 count, index, src, mail_id;
    u8 moved_byte;
    bool more;

    call_SetEventFlag(raw_id);
    out.last_value = call_SetEventFlag(raw_id + MAIL_COMPANION_FLAG_DISTANCE);

    mail_id = raw_id - MAIL_ID_BASE;
    count = MAIL_COUNT.unk_00;
    out.shift_index = MAIL_ID_BASE;

    /* Shift each existing entry back one slot, from the end of the list to the front. */
    if (count != 0) {
        index = count;
        src = count - 1;
        do {
            more = (s32)src >= 1;
            moved_byte = byte_2006530[src];
            byte_2006530[index] = moved_byte;
            index--;
            src--;
        } while (more);
        out.shift_index = src;
        out.last_value = moved_byte;
    }

    byte_2006530[0] = mail_id;
    MAIL_COUNT.unk_00 = count + 1;
    return out;
}

Next addMail_802f238(void) {
    AddMailResult res = add_mail_entry(R0);
    R1 = res.shift_index;
    R2 = MAIL_LIST;
    R3 = res.last_value;
    RETURN_TO_CALLER();
}

/* ── ow_removeQueuedEvent ── */
/*
 * ow_removeQueuedEvent: Removes an event id from the active-event list and clears its event flag pair (id and
 * id+0x80).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802F270-0802F2C8
 * THUMB, bn6f asm03_0.s:20761). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_removeQueuedEvent_typed) */
static Next L_ow_removeQueuedEvent(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, r7 = R7, lr = LR;
    /* 0802F270: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0802F272: sub sp, sp, #4 */
    SP = SP - 4;
    /* 0802F274: str r0, [sp] */
    ST32(SP, r0);
    /* 0802F276: ldr r1, off_802F2C4 // =0x1ca0 */
    r1 = 0x1CA0;
    /* 0802F278: sub r7, r0, r1 */
    r7 = r0 - r1;
    /* 0802F27A: ldr r6, off_802F2E0 // =dword_2001140 */
    r6 = A_dword_2001140;
    /* 0802F27C: ldr r1, [r6] */
    r1 = LD32(r6);
    /* 0802F27E: ldr r2, off_802F2DC // =byte_2006530 */
    r2 = A_byte_2006530;
L_0802F280:;
    /* 0802F280: ldrb r0, [r2] */
    r0 = LD8(r2);
    /* 0802F282: cmp r0, r7 */
    if (r0 == r7) {
        goto L_0802F28E;
    }
    /* 0802F284: beq loc_802F28E */
    /* 0802F286: add r2, #1 */
    r2 = r2 + 1;
    /* 0802F288: sub r1, #1 */
    {
        u32 a = r1, b = 1;
        r1 = a - b;
        if ((s32)a > (s32)b) {
            goto L_0802F280;
        }
    }
    /* 0802F28A: bgt loc_802F280 */
    /* 0802F28C: b loc_802F2BC */
    goto L_0802F2BC;
L_0802F28E:;
    /* 0802F28E: cmp r1, #1 */
    if ((s32)r1 <= (s32)1) {
        goto L_0802F29E;
    }
    /* 0802F290: ble loc_802F29E */
    /* 0802F292: add r3, r2, #1 */
    r3 = r2 + 1;
    /* 0802F294: ldrb r0, [r3] */
    r0 = LD8(r3);
    /* 0802F296: strb r0, [r2] */
    ST8(r2, r0);
    /* 0802F298: add r2, #1 */
    r2 = r2 + 1;
    /* 0802F29A: sub r1, #1 */
    r1 = r1 - 1;
    /* 0802F29C: b loc_802F28E */
    goto L_0802F28E;
L_0802F29E:;
    /* 0802F29E: mov r0, #0x80 */
    r0 = 0x80;
    /* 0802F2A0: strb r0, [r2] */
    ST8(r2, r0);
    /* 0802F2A2: ldrb r0, [r6] */
    r0 = LD8(r6);
    /* 0802F2A4: sub r0, #1 */
    r0 = r0 - 1;
    /* 0802F2A6: str r0, [r6] */
    ST32(r6, r0);
    /* 0802F2A8: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0802F2AA: mov r7, r0 */
    r7 = r0;
    /* 0802F2AC: mov r0, r0 */
    r0 = r0;
    /* 0802F2AE: bl ClearEventFlag // (u16 entryFlagBitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R6, R7) LR = (u32)0x802F2B2 | 1u;
        CALL_LEAF(ClearEventFlag, 0x802F2B2);
        SYNC_CHECK(0x802F2B2, R2, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x802F2B2);
    }
    /* 0802F2B2: mov r0, r7 */
    r0 = r7;
    /* 0802F2B4: add r0, #0x80 */
    r0 = r0 + 0x80;
    /* 0802F2B6: mov r0, r0 */
    r0 = r0;
    /* 0802F2B8: bl ClearEventFlag // (u16 entryFlagBitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R6, R7) LR = (u32)0x802F2BC | 1u;
        CALL_LEAF(ClearEventFlag, 0x802F2BC);
        SYNC_CHECK(0x802F2BC, R2, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x802F2BC);
    }
L_0802F2BC:;
    /* 0802F2BC: add sp, sp, #4 */
    SP = SP + 4;
    /* 0802F2BE: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void ow_removeQueuedEvent_typed(u32 event_flag_id) {
    R0 = event_flag_id;
    u32 return_address = LR;
    run(L_ow_removeQueuedEvent);
    LR = return_address;
}

/*
 * ow_removeQueuedEvent(r0 = event_flag_id) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next ow_removeQueuedEvent(void) {
    ow_removeQueuedEvent_typed(R0);
    return DONE;
}
