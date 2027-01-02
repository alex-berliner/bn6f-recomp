/*
 * net/link_status.c
 * The status flags of the link and the steps that connect, send and disconnect.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── object_endLinkStateAndPlaySfx_803C28A ── */
void set_rfu_state_ended(void);
u32 rfu_or_flags(u32 mask);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    RFU_FLAG_LINK_ENDED_object_endLinkStateAndPlaySfx_803C28A =
        0x8,              /* bit set in the RFU flags word once the link state has ended */
    SFX_DEFAULT_PARAM = 0 /* second argument of the sound effect call */
};

/* Ends the RFU link state, flags it as ended, then plays the sound effect. */
EndLinkSfxResult end_link_state_then_play(u32 sfxId) {
    EndLinkSfxResult result;

    set_rfu_state_ended();
    result.rfuFlags = rfu_or_flags(RFU_FLAG_LINK_ENDED_object_endLinkStateAndPlaySfx_803C28A);
    result.sound = play_sound_effect(sfxId, SFX_DEFAULT_PARAM);
    return result;
}

void end_link_state_and_play_sfx(u32 sfxId) {
    end_link_state_then_play(sfxId);
}

Next object_endLinkStateAndPlaySfx_803C28A(void) {
    EndLinkSfxResult result = end_link_state_then_play(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_setFlag8_803C2A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_sub_803C2A0(u32 mask) {
    rfu_or_flags(mask);
}

enum {
    /* bit of the RFU status flags raised when a wireless session or link battle is being set up */
    RFU_FLAG_SESSION_BEGIN = 0x08
};

/* Raises the session-begin bit in the RFU status flags. No arguments, no results. */
void rfu_set_flag_08(void) {
    call_rfu_orFlags_sub_803C2A0(RFU_FLAG_SESSION_BEGIN);
}

/* rfu_setFlag8_803C2A0: no arguments and nothing is returned. */
Next rfu_setFlag8_803C2A0(void) {
    rfu_set_flag_08();
    RETURN_TO_CALLER();
}

/* ── ow_saveJackInState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_ow_saveJackInState(u8 *src, u32 dst, u32 count) {
    copy_bytes_backward(src, G(u8, dst), count);
}

enum {
    SAVED_JACK_IN_LARGE_SIZE = 0x20, /* bytes in each of the first two blocks */
    SAVED_JACK_IN_SMALL_SIZE = 0x10  /* bytes in each of the last two blocks */
};

/* Back up the overworld state at jack-in: copy the four source blocks
 * into their fixed save buffers. */
void save_jack_in_state(u8 *src_a, u8 *src_b, u8 *src_c, u8 *src_d) {
    call_CopyBytes_ow_saveJackInState(src_a, A_unk_200A400, SAVED_JACK_IN_LARGE_SIZE);
    call_CopyBytes_ow_saveJackInState(src_b, A_unk_200A420, SAVED_JACK_IN_LARGE_SIZE);
    call_CopyBytes_ow_saveJackInState(src_c, A_eOverworldSavedJackInBufferC, SAVED_JACK_IN_SMALL_SIZE);
    call_CopyBytes_ow_saveJackInState(src_d, A_unk_200A3B0, SAVED_JACK_IN_SMALL_SIZE);
}

/* ow_saveJackInState(r0..r3 = source blocks); r4 and r5 are left as on entry */
Next ow_saveJackInState(void) {
    save_jack_in_state(G(u8, R0), G(u8, R1), G(u8, R2), G(u8, R3));
    RETURN_TO_CALLER();
}

/* ── nullsub_803C2EC ── */
/* nullsub_803C2EC: a stub that only saves and restores r4-r7 and lr, then returns.
 * Since the saved registers are restored unchanged, nothing needs to be done
 * beyond returning to the caller. The callers rely on r4-r7 being preserved,
 * which is guaranteed here. */
void stub_return_to_caller(void) {
    /* Intentionally empty: the original's push/pop pair leaves all state unchanged. */
}

/* nullsub_803C2EC(lr = return address) -> r4 r5 (both unchanged) */
Next nullsub_803C2EC(void) {
    stub_return_to_caller();
    RETURN_TO_CALLER();
}

/* ── renderInfo_advanceField14By10 ── */
/* Field 14 of the render info struct is a 16-bit counter that the game advances in steps of 10. */
enum { FIELD14_STEP = 10 };

/* Result of advancing the counter: the render info pointer, and the counter's value before the add. */

/* Advance the toolkit's render info field 14 by one step (stored as 16 bits). */
RenderInfoAdvance advance_field14_by_10(void) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    u32 oldField14 = renderInfo->BG1ScrollXAlt;
    renderInfo->BG1ScrollXAlt = oldField14 + FIELD14_STEP;
    return (RenderInfoAdvance){(uintptr_t)renderInfo, oldField14};
}

Next renderInfo_advanceField14By10(void) {
    RenderInfoAdvance advance = advance_field14_by_10();
    RETURN_TO_CALLER();
}

/* ── nullsub_803C2FE ── */
/* nullsub_803C2FE: a bare register save/restore with no body. The push {r4-r7,lr}
 * and pop {r4-r7,pc} cancel out: r4-r7 are unchanged and SP is back where it
 * started, so the function only returns to its caller via LR. The saved
 * copies on the stack are not reproduced. */
static void return_to_caller_after_saved_regs(void) {
    /* Nothing to do: the saved registers are restored unchanged. */
}

/* nullsub_803C2FE: push {r4-r7,lr} / pop {r4-r7,pc}. No inputs or outputs. */
Next nullsub_803C2FE(void) {
    return_to_caller_after_saved_regs();
    RETURN_TO_CALLER();
}

/* ── submenu_setBitsIn200A2B0_803C302 ── */
/* Set bits in the row style flags halfword (word_200A2B0).
 * Returns the eS200A290 base address, which the original leaves in r2. */
u32 set_status_bits(u32 bits) {
    word_200A2B0 |= bits;
    return A_eS200A290;
}

/* submenu_setBitsIn200A2B0_803C302(r0 = bits) -> r2 */
Next submenu_setBitsIn200A2B0_803C302(void) {
    R2 = set_status_bits(R0);
    RETURN_TO_CALLER();
}

/* ── e_clearStatusFlags ── */
/* Clear the status flag bits in `mask` in the 16-bit status word at word_200A2B0.
 * Other bits are left unchanged. */
void clear_status_flags(u32 mask) {
    u16 status = word_200A2B0;
    word_200A2B0 = status & ~mask;
}

/* e_clearStatusFlags(r0 = mask): clears the bits in r0 from the status word.
 * Outputs r2 = &eS200A290, the base address the original leaves behind. */
Next e_clearStatusFlags(void) {
    clear_status_flags(R0);
    R2 = A_eS200A290;
    RETURN_TO_CALLER();
}

/* ── t1_testFlagBit ── */

/* Test the bits in `mask` against the 16-bit flag word at word_200A2B0.
 * The original's TST sets N/Z from the AND of the two values. */
struct FlagTestResult_t1_testFlagBit t1_test_flag_bit(u32 mask) {
    struct FlagTestResult_t1_testFlagBit res;
    res.flagBase = A_eS200A290;
    res.flagWord = word_200A2B0;
    res.masked = res.flagWord & mask;
    return res;
}

Next t1_testFlagBit(void) {
    struct FlagTestResult_t1_testFlagBit res = t1_test_flag_bit(R0);
    R2 = res.flagBase;
    SET_FLAGS_NZ(res.masked);
    RETURN_TO_CALLER();
}

/* ── eS200A290_clearHalf20AndByte16_803C320 ── */
/* Clears two state fields in the battle-state block at eS200A290:
 * the halfword word_200A2B0 and the byte byte_200A2A6.
 * Returns the block's base address. */
u32 clear_state_fields_s200A290(void) {
    word_200A2B0 = 0;
    byte_200A2A6 = 0;
    return A_eS200A290;
}

/* eS200A290_clearHalf20AndByte16_803C320(lr = return address) -> r2 = eS200A290 (r0 is clobbered) */
Next eS200A290_clearHalf20AndByte16_803C320(void) {
    R2 = clear_state_fields_s200A290();
    RETURN_TO_CALLER();
}

/* ── rfu_checkLinkCancelPressed_803C330 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
/* generated wrapper: rfu_testStatusFlags calls its typed function test_rfu_status_flags directly (C values, no guest registers) */
static inline bool call_rfu_testStatusFlags_rfu_checkLinkCancelPressed_803C330(u32 mask) {
    u32 status;
    u32 state;
    u32 result = test_rfu_status_flags(mask, &status, &state);
    return result == 0;
}

/* Joypad bit for the B button, which cancels a link-up attempt. */
#define CANCEL_BUTTON_MASK 0x2
/* Link status flag that blocks cancelling while it is set. */
#define LINK_STATUS_NO_CANCEL_MASK 0x2

/* Returns 1 if the link is in the state where cancel is allowed and B was pressed, else 0. */
u32 rfu_cancel_pressed(void) {
    /* The blocking status flag must be clear (the test reports zero) for cancel to apply. */
    if (!call_rfu_testStatusFlags_rfu_checkLinkCancelPressed_803C330(LINK_STATUS_NO_CANCEL_MASK)) {
        return 0;
    }

    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->Pressed;
    return (pressed & CANCEL_BUTTON_MASK) ? 1 : 0;
}

/* rfu_checkLinkCancelPressed_803C330: returns 1 if cancel was pressed, else 0. Sets N/Z from the result. */
Next rfu_checkLinkCancelPressed_803C330(void) {
    R0 = rfu_cancel_pressed();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── nullsub_803C34E ── */
/* Empty routine: the original only saves some registers and restores them again,
 * with no other effect on the game. */
static void do_nothing(void) {
}

/* nullsub_803C34E: the preserved registers are never touched, so they return as they came in. */
Next nullsub_803C34E(void) {
    do_nothing();
    RETURN_TO_CALLER();
}

/* ── initStateBlock_803C352 ── */
/* Clear the state block at word_2006770, fill its two name-sized regions with
 * 0xE5E5 halfwords, write the terminator byte 0xE6 inside each region, then call
 * clearWord2006740_802D150. */

enum {
    REGION_SIZE = 0x20, /* bytes in each prefilled region */
    REGION_A_TERMINATOR_INDEX = 0x10,
    REGION_B_TERMINATOR_INDEX = 0x16,
    REGION_FILL_PATTERN = 0xE5E5,
    REGION_TERMINATOR = 0xE6
};

/* layout of the block at word_2006770 as this function uses it */
typedef struct {
    u8 unk_00[8];
    u8 region_a[REGION_SIZE];
    u8 region_b[REGION_SIZE];
} StateBlock;

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_initStateBlock_803C352(void *dst, u32 num_bytes) {
    zero_fill_by_word((u32)dst, num_bytes);
}

u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);
/* generated wrapper: HalfwordFill calls its typed function fill_halfwords_HalfwordFill directly (C values, no guest registers) */
static inline void call_halfword_fill(void *dst, u32 num_halfwords, u32 pattern) {
    fill_halfwords_HalfwordFill((u32)dst, num_halfwords, pattern & 0xFFFF);
}

void clear_dword_2006740(void);
/* generated wrapper: clearWord2006740_802D150 calls its typed function clear_dword_2006740 directly (C values, no guest registers) */
static inline void call_sub_802D150(void) {
    clear_dword_2006740();
}

/* Initialize the state block: zero it, fill both regions, write their terminator
 * bytes, then clear the word at dword_2006740. */
void init_state_block(void) {
    StateBlock *block = (StateBlock *)&word_2006770;

    call_zero_fill_by_word_initStateBlock_803C352(block, sizeof(StateBlock));
    call_halfword_fill(block->region_a, sizeof(block->region_a), REGION_FILL_PATTERN);
    block->region_a[REGION_A_TERMINATOR_INDEX] = REGION_TERMINATOR;
    call_halfword_fill(block->region_b, sizeof(block->region_b), REGION_FILL_PATTERN);
    block->region_b[REGION_B_TERMINATOR_INDEX] = REGION_TERMINATOR;

    call_sub_802D150();
}

/* initStateBlock_803C352: clear & prefill the state block at word_2006770, then call clearWord2006740_802D150.
 * The original's pop {pc} returns directly to the caller, so the C/V outputs are
 * whatever clearWord2006740_802D150 leaves behind. */
Next initStateBlock_803C352(void) {
    init_state_block();
    RETURN_TO_CALLER();
}

/* ── get_clampedCounterPair999 ── */
/* Cap the two u16 counters at 0x2006774 and 0x2006776 at 999, store the capped
 * values back, and return them. */
#define COUNTER_MAX 999

/* Clamp the counter at 'address' to COUNTER_MAX, always writing the result back. */
static u16 clamp_counter_to_max(u16 *address) {
    u16 value = *address;
    if (value > COUNTER_MAX) {
        value = COUNTER_MAX;
    }
    *address = value;
    return value;
}

CounterPair clamp_counter_pair_999(void) {
    CounterPair pair;
    pair.first = clamp_counter_to_max(word_2006774);
    pair.second = clamp_counter_to_max(word_2006776);
    return pair;
}

/* get_clampedCounterPair999: returns the two clamped counters in r0 and r1. */
Next get_clampedCounterPair999(void) {
    CounterPair pair = clamp_counter_pair_999();
    R0 = pair.first;
    R1 = pair.second;
    RETURN_TO_CALLER();
}

/* ── addToCappedCounterPair2006774_803C3B6 ── */
/* Clamp a counter value to the 0..999 display cap (signed compare, as the original's cmp/ble). */
#define COUNTER_CAP 0x3E7

static u32 clamp_to_cap(u32 value) {
    if ((s32)value > COUNTER_CAP) {
        return COUNTER_CAP;
    }
    return value;
}

/* Advance two 16-bit counters in the block at word_2006770, each capped at COUNTER_CAP:
 * the first counter gains 1 per call, the second gains delta.
 * Returns the new value of the second counter. */
u32 advance_counters(u32 delta) {
    Rec_word_2006770 *base = &word_2006770;
    u16 *first_addr = &base->unk_04;
    u16 *second_addr = &base->unk_06;

    u32 first = clamp_to_cap((u32)*first_addr + 1);
    *first_addr = first;

    u32 second = clamp_to_cap(*second_addr + delta);
    *second_addr = second;

    return second;
}

/* addToCappedCounterPair2006774_803C3B6(r0 = delta) -> r2 = new second counter, r3 = counter block base */
Next addToCappedCounterPair2006774_803C3B6(void) {
    R2 = advance_counters(R0);
    R3 = A_word_2006770;
    RETURN_TO_CALLER();
}

/* ── battle_setByte2006772_803C3D8 ── */
/* battle_setByte2006772_803C3D8: sets the byte at 0x02006772 to 1 (a one-byte flag in the word at 0x02006770). */
void set_flag_byte_2006772(void) {
    byte_2006772 = 1;
}

/* battle_setByte2006772_803C3D8(lr = return address) -> nothing (r0 and r1 are clobbered) */
Next battle_setByte2006772_803C3D8(void) {
    set_flag_byte_2006772();
    RETURN_TO_CALLER();
}

/* ── submenu_readResultFlagByte_803C3E0 ── */
/* Read the flag byte at the end of the word at 0x2006770 (offset +2).
 * Callers test the returned value for zero. */
u32 read_status_byte(void) {
    /* No header global or member covers byte_2006772 */
    return byte_2006772;
}

/* submenu_readResultFlagByte_803C3E0(-> r0 = status byte, N/Z set from it) */
Next submenu_readResultFlagByte_803C3E0(void) {
    R0 = read_status_byte();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_copyInitTablesToWorkBuffer_803C3E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_battle_copyInitTablesToWorkBuffer_803C3E8(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

enum { INIT_TABLE_SIZE = 0x20 };

/* The eS200A290 data block, layout as this function uses it: two init tables. */
typedef struct {
    u8 pad_00[0x70];
    u8 FirstInitTable[INIT_TABLE_SIZE];
    u8 pad_90[0x40];
    u8 SecondInitTable[INIT_TABLE_SIZE];
} InitTablesBlock;

/* Copy the two init tables from the eS200A290 data block into the
 * battle work buffer at word_2006770. */
void copy_init_tables_to_work_buffer(void) {
    InitTablesBlock *block = (InitTablesBlock *)&eS200A290;

    call_CopyBytes_battle_copyInitTablesToWorkBuffer_803C3E8(block->FirstInitTable, &word_2006770.unk_08,
                                                             INIT_TABLE_SIZE);
    call_CopyBytes_battle_copyInitTablesToWorkBuffer_803C3E8(block->SecondInitTable, &word_2006770.unk_28,
                                                             INIT_TABLE_SIZE);
}

/* battle_copyInitTablesToWorkBuffer_803C3E8: no inputs beyond the return
 * address, no outputs. */
Next battle_copyInitTablesToWorkBuffer_803C3E8(void) {
    copy_init_tables_to_work_buffer();
    RETURN_TO_CALLER();
}

/* ── battle_cacheRandomSessionToken_803C40C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_sub_803C40C(void) {
    return advance_rng_GetRNG().result;
}

/* Draw a fresh random number and cache its low 16 bits at word_2006770. */
void cache_random_halfword(void) {
    u32 random = call_GetRNG_sub_803C40C();
    word_2006770.unk_00 = random;
}

/* battle_cacheRandomSessionToken_803C40C(): no register outputs (r5 is preserved), so the adapter only runs the typed function. */
Next battle_cacheRandomSessionToken_803C40C(void) {
    cache_random_halfword();
    RETURN_TO_CALLER();
}

/* ── rfu_call8049D7CUnlessMainIndex18_803C418 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 read_word_2001800_halfword(void);
/* generated wrapper: getHalfword2001800_8049D7C calls its typed function read_word_2001800_halfword directly (C values, no guest registers) */
static inline u32 call_sub_8049D7C(void) {
    return read_word_2001800_halfword();
}

enum {
    /* main jumptable index during which the halfword at word_2006770 is used instead */
    MAIN_INDEX_USING_2006770 = 0x18
};

/* Returns the halfword at word_2006770 when the main jumptable index is 0x18.
 * Otherwise calls getHalfword2001800_8049D7C and returns its result. */
u32 run_leaf_unless_jumptable_18(void) {
    u32 halfword = word_2006770.unk_00;

    if (*eToolkit.MainJumptableIndexPtr == MAIN_INDEX_USING_2006770) {
        return halfword;
    }
    return call_sub_8049D7C();
}

/* rfu_call8049D7CUnlessMainIndex18_803C418(r10 = toolkit) -> r0 */
Next rfu_call8049D7CUnlessMainIndex18_803C418(void) {
    R0 = run_leaf_unless_jumptable_18();
    RETURN_TO_CALLER();
}

/* ── storeIndexedPair ── */
/* Store a pair of words into two parallel tables, both indexed by slot.
 * The slot index is scaled by 4 (one u32 per entry).
 * Table A is at A_unk_200A3C0 and table B is at A_unk_200A3E0. */
void store_indexed_pair(u32 slot, u8 *value_a, u8 *value_b) {
    u32 byte_offset = slot << 2;
    unk_200A3C0[byte_offset / sizeof(*unk_200A3C0)] = value_a;
    unk_200A3E0[byte_offset / sizeof(*unk_200A3E0)] = value_b;
}

/* storeIndexedPair: 0803C434-0803C440 THUMB
 *   inputs:  r0 = slot, r1 = value for table A, r2 = value for table B, lr
 *   outputs: -
 *   clobbers: nz c r0 r3
 *   preserved: - */
Next storeIndexedPair(void) {
    store_indexed_pair(R0, G(u8, R1), G(u8, R2));
    RETURN_TO_CALLER();
}

/* ── rfu_lookupSlotDataPointers_803C440 ── */
/* Slot data pointers for one RFU link slot. Each slot has two table entries:
 * a data pointer (table at 0x0200A3C0) and a second pointer (table at 0x0200A3E0).
 * A null entry is replaced by a fallback buffer: the first by byte_803C46C,
 * the second by byte_803C47C. */

SlotDataPointers lookup_slot_data_pointers(u32 slot) {
    u32 offset = slot << 2; /* each table entry is one word */
    SlotDataPointers pointers;

    pointers.second = unk_200A3E0[offset / sizeof(*unk_200A3E0)];
    pointers.first = unk_200A3C0[offset / sizeof(*unk_200A3C0)];

    /* Fall back to the placeholder buffer when the slot has no first pointer. */
    if (pointers.first == 0) {
        pointers.first = byte_803C46C;
    }

    /* Fall back to the second placeholder buffer when the slot has no second pointer. */
    if (pointers.second == 0) {
        pointers.second = byte_803C47C;
    }

    return pointers;
}

/* rfu_lookupSlotDataPointers_803C440(r0 = slot) -> r0, r1 */
Next rfu_lookupSlotDataPointers_803C440(void) {
    SlotDataPointers pointers = lookup_slot_data_pointers(R0);
    R0 = (u32)(uintptr_t)pointers.first;
    R1 = (u32)(uintptr_t)pointers.second;
    RETURN_TO_CALLER();
}

/* ── rfu_getByteTables_803C458 ── */
/* Addresses of the two constant byte tables used by the caller (both 0x05-filled,
 * ending in zeros). The original loads each table address from a literal pool. */

TablePair get_table_addresses(void) {
    TablePair tables;
    tables.first_table = A_byte_803C46C;  /* 12-byte table: eight 0x05, then four 0x00 */
    tables.second_table = A_byte_803C47C; /* 16-byte table: eleven 0x05, then five 0x00 */
    return tables;
}

/* rfu_getByteTables_803C458(void) -> r0 = first table address, r1 = second table address */
Next rfu_getByteTables_803C458(void) {
    TablePair tables = get_table_addresses();
    R0 = tables.first_table;
    R1 = tables.second_table;
    RETURN_TO_CALLER();
}

/* ── rfu_getLinkStateByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
/* generated wrapper: rfu_testStatusFlags calls its typed function test_rfu_status_flags directly (C values, no guest registers) */
static inline bool call_rfu_testStatusFlags_rfu_getLinkStateByte(u32 mask) {
    u32 status;
    u32 state;
    u32 result = test_rfu_status_flags(mask, &status, &state);
    return result == 0;
}

enum {
    RFU_STATUS_STATE_BLOCKED = 0x8, /* while set, the link state is not reported */
    RFU_STATUS_STATE_VALID = 0x4,   /* must be set for the state byte to be reported */
    LINK_STATE_BLOCKED = 0xFE,
    LINK_STATE_INVALID = 0xFF
};

/* Returns the wireless link-state byte, or a code saying why it is not
 * reported: blocked by the status flags, or not yet valid. */
static u32 get_link_state_byte(void) {
    if (!call_rfu_testStatusFlags_rfu_getLinkStateByte(RFU_STATUS_STATE_BLOCKED)) {
        return LINK_STATE_BLOCKED;
    }
    if (call_rfu_testStatusFlags_rfu_getLinkStateByte(RFU_STATUS_STATE_VALID)) {
        return LINK_STATE_INVALID;
    }
    return byte_200A2A6;
}

/* rfu_getLinkStateByte: no inputs; r0 and the flags are clobbered, so the
 * adapter writes no outputs. */
Next rfu_getLinkStateByte(void) {
    get_link_state_byte();
    RETURN_TO_CALLER();
}

/* ── rfu_setStateFlag10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_setStateFlag10(u32 mask) {
    rfu_or_flags(mask);
}

/* rfu_setStateFlag10 (0x0803C4B0): sets state flag 0x10 in the RFU state word
 * by calling rfu_orFlags. The original's r5 load is undone by its pop, so it
 * has no effect here. */
#define RFU_STATE_FLAG_10 0x10u

static void set_rfu_state_flag_10(void) {
    call_rfu_orFlags_rfu_setStateFlag10(RFU_STATE_FLAG_10);
}

/* rfu_setStateFlag10: no inputs used, no outputs. */
Next rfu_setStateFlag10(void) {
    set_rfu_state_flag_10();
    RETURN_TO_CALLER();
}

/* ── getFourRamAddresses_803C4C0 ── */
/* The four work-buffer addresses that getFourRamAddresses_803C4C0 leaves in r0-r3. */
typedef struct {
    u32 buf0;
    u32 buf1;
    u32 buf2;
    u32 buf3;
} WorkBufferPtrs;

/* Returns the addresses of the four work buffers. The original only loads
 * constants, so this makes no memory accesses. */
static WorkBufferPtrs work_buffer_pointers(void) {
    WorkBufferPtrs ptrs;
    ptrs.buf0 = A_unk_2006778;
    ptrs.buf1 = A_unk_2006798;
    ptrs.buf2 = A_unk_200A400;
    ptrs.buf3 = A_unk_200A420;
    return ptrs;
}

/* getFourRamAddresses_803C4C0(-> r0, r1, r2, r3 = work buffer pointers); returns to LR. */
Next getFourRamAddresses_803C4C0(void) {
    WorkBufferPtrs ptrs = work_buffer_pointers();
    R0 = ptrs.buf0;
    R1 = ptrs.buf1;
    R2 = ptrs.buf2;
    R3 = ptrs.buf3;
    RETURN_TO_CALLER();
}

/* ── rfu_endSession ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_endSession(void) {
    set_rfu_state_ended();
}

u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_endSession(u32 mask) {
    rfu_or_flags(mask);
}

/* Flag bit set by rfu_orFlags to mark the RFU session as ended. */
#define RFU_FLAG_SESSION_ENDED 0x8u

/* End the current RFU (wireless link) session: mark the link state as ended,
 * then set the session-ended flag. Returns nothing. */
static void end_rfu_session(void) {
    call_rfu_setStateEnded_rfu_endSession();
    call_rfu_orFlags_rfu_endSession(RFU_FLAG_SESSION_ENDED);
}

/* rfu_endSession: 0803C4DC-0803C4EC THUMB, bn6f asm03_1_1.s:7785 */
Next rfu_endSession(void) {
    end_rfu_session();
    RETURN_TO_CALLER();
}

/* ── rfu_shutdown ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_shutdown(void) {
    set_rfu_state_ended();
}

u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_shutdown(u32 mask) {
    rfu_or_flags(mask);
}

/* bits of the RFU shared state flags word that the shutdown sequence sets */
enum {
    RFU_FLAG_SHUTDOWN_FIRST = 0x08,
    RFU_FLAG_SHUTDOWN_SECOND = 0x80,
};

/* Shutdown sequence for the RFU (wireless adapter) link: end the current RFU
 * state, then set the two shutdown flags one at a time. */
static void shutdown_rfu(void) {
    call_rfu_setStateEnded_rfu_shutdown(); /* end the current RFU state */
    call_rfu_orFlags_rfu_shutdown(RFU_FLAG_SHUTDOWN_FIRST);
    call_rfu_orFlags_rfu_shutdown(RFU_FLAG_SHUTDOWN_SECOND);
}

/* rfu_shutdown(lr) -> no outputs. Preserves r4-r7 as the original does.
 * rfu_setStateEnded needs r5 to hold the S200A290 state block, which the
 * original loads before the call. The caller's r5 is restored on return. */
Next rfu_shutdown(void) {
    u32 saved_r5 = R5;
    R5 = A_eS200A290;
    shutdown_rfu();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── rfu_testStatusFlagMask8_803C502 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
/* generated wrapper: rfu_testStatusFlags calls its typed function test_rfu_status_flags directly (C values, no guest registers) */
static inline void call_rfu_testStatusFlags_sub_803C502(u32 mask) {
    u32 status;
    u32 state;
    test_rfu_status_flags(mask, &status, &state);
}

enum {
    RFU_STATUS_CHECK_MASK = 1 << 3 /* the RFU status flag this function tests */
};

/* Test the RFU status flags for bit 3. Returns nothing.
 * The original also loads the address of eS200A290 into a saved register that
 * it restores on return, so the port has no use for it. */
static void rfu_test_status_flags_bit8(void) {
    call_rfu_testStatusFlags_sub_803C502(RFU_STATUS_CHECK_MASK);
}

/* rfu_testStatusFlagMask8_803C502(void) -> void */
Next rfu_testStatusFlagMask8_803C502(void) {
    rfu_test_status_flags_bit8();
    RETURN_TO_CALLER();
}

/* ── rfu_isStatus100Set ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);

enum {
    QUERIED_STATUS_FLAG = 0x100 /* the RFU status word bit this query is about */
};

/* Return 1 if the queried RFU status flag is set, else 0.
 * Also passes on the two values that the flag test hands back. */
static u32 is_status_100_set(u32 *status, u32 *state) {
    if (test_rfu_status_flags(QUERIED_STATUS_FLAG, status, state) == 0) {
        return 0;
    }
    return 1;
}

/* rfu_isStatus100Set: r0 = 1 if status flag 0x100 is set, else 0. */
Next rfu_isStatus100Set(void) {
    u32 status, state;
    R0 = is_status_100_set(&status, &state);
    RETURN_TO_CALLER();
}

/* ── sprite_tryLoadGFXAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
/* generated wrapper: rfu_testStatusFlags calls its typed function test_rfu_status_flags directly (C values, no guest registers) */
static inline bool call_rfu_testStatusFlags_sprite_tryLoadGFXAnim(u32 mask) {
    u32 status;
    u32 state;
    u32 result = test_rfu_status_flags(mask, &status, &state);
    return result == 0;
}

void load_gfx_anim(const Rec_load_gfx_anim_script *script);
/* generated wrapper: LoadGFXAnim calls its typed function load_gfx_anim directly (C values, no guest registers) */
static inline void call_LoadGFXAnim_sprite_tryLoadGFXAnim(u32 script) {
    load_gfx_anim(G(Rec_load_gfx_anim_script, script));
}

enum {
    RFU_STATUS_LOAD_GFX_ANIM = 0x200 /* RFU status flag that gates loading this animation */
};

/* Load the GFX animation script at off_8039370 when the gating RFU status flag is set. */
static void try_load_gfx_anim(void) {
    if (call_rfu_testStatusFlags_sprite_tryLoadGFXAnim(RFU_STATUS_LOAD_GFX_ANIM)) {
        return;
    }
    call_LoadGFXAnim_sprite_tryLoadGFXAnim(A_off_8039370);
}

Next sprite_tryLoadGFXAnim(void) {
    try_load_gfx_anim();
    RETURN_TO_CALLER();
}

/* ── chatbox_clearTextBuffers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_struct_buffer_pair(SubMenu *base);
PeerRefreshEnd refresh_peer_buffers(void);
/* generated wrapper: clearStructBufferPair calls its typed function clear_struct_buffer_pair directly (C values, no guest registers) */
static inline void call_clearStructBufferPair_chatbox_clearTextBuffers(SubMenu *base) {
    clear_struct_buffer_pair(base);
}

/* Clear the chatbox text buffers: zero the dialog struct's buffer pair, then refresh the
 * RFU peer buffers. Returns where the peer refresh ended. */
PeerRefreshEnd clear_text_buffers(SubMenu *chatbox) {
    call_clearStructBufferPair_chatbox_clearTextBuffers(chatbox);
    return refresh_peer_buffers();
}

/* chatbox_clearTextBuffers: r5 = struct buffer pair; flags as the peer refresh's final compare. */
Next chatbox_clearTextBuffers(void) {
    PeerRefreshEnd end = clear_text_buffers(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── rfu_orFlags2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_orFlags2(u32 mask) {
    rfu_or_flags(mask);
}

enum {
    RFU_SHARED_FLAG_SIGNAL = 1 << 1, /* bit of the RFU/wireless shared flags word that this function raises */
};

/* Raise the signal bit in the flags word of the RFU/wireless shared state. */
static void rfu_set_flag_2(void) {
    call_rfu_orFlags_rfu_orFlags2(RFU_SHARED_FLAG_SIGNAL);
}

/* rfu_orFlags2(void) */
Next rfu_orFlags2(void) {
    u32 saved_r5 = R5; /* r5 is callee-saved: restore it on return */
    R5 = A_eS200A290;  /* value the original sets before the call */
    rfu_set_flag_2();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── clearStatusBit1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_status_bits(u32 mask, u32 *statusBase);
/* generated wrapper: clearStatusBits calls its typed function clear_status_bits directly (C values, no guest registers) */
static inline void call_clearStatusBits_clearStatusBit1(u32 mask) {
    u32 statusBase;
    clear_status_bits(mask, &statusBase);
}

/* Clears status bit 1 by calling clearStatusBits with argument 2.
 * The original's r5 load is dead: the pop restores r5 before return. */
#define STATUS_BIT_1_ARG 2

static void clear_status_bit_1(void) {
    call_clearStatusBits_clearStatusBit1(STATUS_BIT_1_ARG);
}

/* clearStatusBit1: no inputs beyond lr, no outputs. */
Next clearStatusBit1(void) {
    clear_status_bit_1();
    RETURN_TO_CALLER();
}

/* ── rfu_setFlag40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_setFlag40(u32 mask) {
    rfu_or_flags(mask);
}

enum {
    /* bit 6 of the RFU shared-state flags word; likely signals a wireless condition */
    RFU_FLAG_CONDITION_SIGNAL = 1 << 6
};

/* Raise the condition signal in the RFU flags. */
static void set_rfu_flag_40(void) {
    call_rfu_orFlags_rfu_setFlag40(RFU_FLAG_CONDITION_SIGNAL);
}

Next rfu_setFlag40(void) {
    set_rfu_flag_40();
    RETURN_TO_CALLER();
}

/* ── battle_clearPlayerStatusFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_status_bits(u32 mask, u32 *statusBase);
/* generated wrapper: clearStatusBits calls its typed function clear_status_bits directly (C values, no guest registers) */
static inline void call_clearStatusBits(u32 mask) {
    u32 statusBase;
    clear_status_bits(mask, &statusBase);
}

enum {
    /* bit of the player's status word that this function clears */
    PLAYER_STATUS_CLEARED_FLAG = 0x40
};

/* Clear one flag in the player's status word. */
static void clear_player_status_flags(void) {
    call_clearStatusBits(PLAYER_STATUS_CLEARED_FLAG);
}

Next battle_clearPlayerStatusFlags(void) {
    clear_player_status_flags();
    RETURN_TO_CALLER();
}

/* ── battleObject_setupCustomChipCursorState_803C59C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 is_comms_busy(void);
/* generated wrapper: library_isCommsBusy_8146BF4 calls its typed function is_comms_busy directly (C values, no guest registers) */
static inline bool call_library_isCommsBusy_8146BF4(void) {
    u32 result = is_comms_busy();
    return result == 0;
}

u32 classify_slot_entry(void);
/* generated wrapper: getIndexedByteRangeClass_8146BB8 calls its typed function classify_slot_entry directly (C values, no guest registers) */
static inline u32 call_sub_8146BB8(void) {
    return classify_slot_entry();
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

#define CUSTOM_CURSOR_OAM_ATTR01 0x40000000u /* OAM size bits OR'd onto the cursor position */
#define CUSTOM_CURSOR_OAM_ATTR2  0xE3F4u     /* tile, priority and palette of the cursor */
#define CUSTOM_CURSOR_VRAM_DEST  0x6017E80u  /* object VRAM slot for the cursor tiles */
#define CUSTOM_CURSOR_FRAME_SIZE 0x80u       /* bytes of tile graphics per animation frame */

enum {
    CURSOR_TICKS_PER_FRAME_SHIFT = 4, /* 16 ticks per animation frame */
    CURSOR_FRAME_INDEX_MASK = 3
};

/* Draw and animate the custom screen's chip cursor at (x, y) for one frame.
 * Does nothing if the comms check returns Z set; the transfer size and queue word
 * then stay as passed in. */
CustomCursorDraw draw_custom_chip_cursor(u32 x, u32 y, u32 transfer_size, u32 queue_word) {
    if (call_library_isCommsBusy_8146BF4()) {
        return (CustomCursorDraw){{x, y}, transfer_size, queue_word};
    }

    /* Index of the last animation frame to use. */
    byte_200BC61 = call_sub_8146BB8() - 1;

    u32 attr01 = CUSTOM_CURSOR_OAM_ATTR01 | (x << 16) | y;
    queue_sprite_oam_entry(attr01, CUSTOM_CURSOR_OAM_ATTR2, 0, 0);

    /* The animation advances one frame every 16 ticks, wrapping past the last frame. */
    u32 timer = byte_200BC60 + 1;
    byte_200BC60 = timer;

    u32 frame = (timer >> CURSOR_TICKS_PER_FRAME_SHIFT) & CURSOR_FRAME_INDEX_MASK;
    if (frame > byte_200BC61) {
        frame = 0;
        byte_200BC60 = 0;
    }

    u32 frame_tiles = A_CustomChipCursorTileGraphicsTable + frame * CUSTOM_CURSOR_FRAME_SIZE;
    GfxQueueResult_QueueEightWordAlignedGFXTransfer upload =
        queue_eight_word_transfer(frame_tiles, CUSTOM_CURSOR_VRAM_DEST, CUSTOM_CURSOR_FRAME_SIZE);

    return (CustomCursorDraw){
        {frame_tiles, CUSTOM_CURSOR_VRAM_DEST}, CUSTOM_CURSOR_FRAME_SIZE, upload.count_address_or_queue_word};
}

/* Draw and animate the chip cursor for callers that only need the cursor result. */
CustomCursorRegs update_custom_chip_cursor(u32 x, u32 y) {
    return draw_custom_chip_cursor(x, y, 0, 0).cursor;
}

Next battleObject_setupCustomChipCursorState_803C59C(void) {
    CustomCursorDraw draw = draw_custom_chip_cursor(R0, R1, R2, R3);
    R2 = draw.transfer_size;
    R3 = draw.queue_word;
    RETURN_TO_CALLER();
}

/* ── battle_drawBattleBottomBar ── */
void draw_connected_player_entries(SubMenu *menu);
void queue_all_slot_icons(void);

/* Draw the connected-player entries of the shared menu record, then queue the slot icons. */
void draw_battle_bottom_bar(void) {
    SubMenu *menu = (SubMenu *)&eS200A290;
    draw_connected_player_entries(menu);
    queue_all_slot_icons();
}

Next battle_drawBattleBottomBar(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    draw_battle_bottom_bar();
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepFrameWithS200A290_803C612 ── */
void battle_stepFrame_body(u32 menu_address);

/* Run one battle frame with eS200A290 as the battle state block.
 * The other arguments are not used here; they are handed on to battle_stepFrame,
 * whose leftover values are returned to this function's caller. */
void step_battle_frame_sub_803C612(void) {
    battle_stepFrame_body(A_eS200A290);
}

/* battle_stepFrameWithS200A290_803C612: thin adapter. r5 and r6 are restored to the caller's values, as the original's pop does. */
Next battle_stepFrameWithS200A290_803C612(void) {
    u32 caller_r5 = R5;
    u32 caller_r6 = R6;
    step_battle_frame_sub_803C612();
    R5 = caller_r5;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── dispatch_803C620 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3;
} call_clearStatusBits_result_dispatch_803C620;
/* register form: generated wrapper: clearStatusBits has no typed C interface yet */
static inline call_clearStatusBits_result_dispatch_803C620 call_clearStatusBits_dispatch_803C620(u32 r0) {
    R0 = r0;
    GUEST_CALL(clearStatusBits);
    return (call_clearStatusBits_result_dispatch_803C620){R3};
}

/* register form: the link state handlers take the link struct in r7 and the table address is
 * left in r1. The dispatcher keeps r4-r7 intact across whatever the handler does with them,
 * and r1 is handed back as the handler leaves it. */
static LinkStateResult run_link_state_handler(u32 handler, u32 table, u32 link) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    LinkStateResult result;

    R0 = handler;
    R1 = table;
    R7 = link;
    /* The original enters the handler with carry clear (from scaling the state index)
     * and V as it already was. Each addition below carries nothing out and
     * reproduces the current V. */
    if (OVERFLOW_FLAG()) {
        SET_FLAGS_ADD(0x7FFFFFFF, 1);
    } else {
        SET_FLAGS_ADD(0, 0);
    }
    GUEST_CALL_ADDR(handler);
    result.request = R0;
    result.busy = R1;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return result;
}

/* Per-frame step of the wireless link state machine: clear status bits 0x2 and 0x40, then run
 * the handler for the current state. State 0 is idle and returns zero in r0 and r1. */
LinkStateResult step_link_state(void) {
    LinkStateResult idle = {0, FALSE};
    u32 state;

    call_clearStatusBits_dispatch_803C620(0x2);
    call_clearStatusBits_dispatch_803C620(0x40);

    state = eS200BC50.LinkStep;
    if (state == 0) {
        return idle;
    }

    return run_link_state_handler(LD32(A_dword_803C650 + state * 4), A_dword_803C650, A_eS200BC50);
}

/* dispatch_803C620() -> r0, r1 */
Next dispatch_803C620(void) {
    LinkStateResult result = step_link_state();
    R0 = result.request;
    R1 = result.busy;
    RETURN_TO_CALLER();
}

/* ── rfu_disconnectLink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_link_phase(u16 phase);
/* generated wrapper: rfu_setLinkPhase calls its typed function set_link_phase directly (C values, no guest registers) */
static inline void call_rfu_setLinkPhase_rfu_disconnectLink(u32 phase) {
    set_link_phase((u16)phase);
}

LinkCommandChange set_link_command(u32 command);

enum { LINK_PHASE_DISCONNECT = 0x34, LINK_COMMAND_NONE = 0 };

typedef struct {
    u32 status;
    bool pending;
    u32 previous_command;
} RfuDisconnectResult;

/* Enter the disconnect phase and clear the current link command. */
static RfuDisconnectResult disconnect_link(void) {
    call_rfu_setLinkPhase_rfu_disconnectLink(LINK_PHASE_DISCONNECT);
    LinkCommandChange change = set_link_command(LINK_COMMAND_NONE);
    return (RfuDisconnectResult){1, false, change.previous_command};
}

Next rfu_disconnectLink(void) {
    RfuDisconnectResult result = disconnect_link();
    R0 = result.status;
    R1 = result.pending;
    R2 = result.previous_command;
    RETURN_TO_CALLER();
}

/* ── rfu_setWirelessFlags ── */
LinkCommandChange end_rfu_link_state(void);
u32 rfu_or_flags(u32 mask);

/* Bits of the RFU shared state's flags word that mark wireless as active. */
enum { RFU_FLAG_WIRELESS_ACTIVE_LOW = 0x08, RFU_FLAG_WIRELESS_ACTIVE_HIGH = 0x80 };

/* End the current RFU state and set both wireless flags; reports success.
 * previous_command is set from the last set_rfu_state_ended call. */
static u32 set_wireless_flags(u32 *previous_command) {
    *previous_command = end_rfu_link_state().previous_command;
    rfu_or_flags(RFU_FLAG_WIRELESS_ACTIVE_LOW);
    rfu_or_flags(RFU_FLAG_WIRELESS_ACTIVE_HIGH);
    return 1;
}

Next rfu_setWirelessFlags(void) {
    R0 = set_wireless_flags(&R2);
    R1 = R0;
    R3 = A_eS200BC50;
    RETURN_TO_CALLER();
}

/* ── rfu_resetSlotsAndReportOffline ── */
u32 rfu_clear_all_slots_rfu_clearAllSlot(void);

LinkCommandChange end_rfu_link_state(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_resetSlotsAndReportOffline(u32 *previous_command) {
    *previous_command = end_rfu_link_state().previous_command;
}

u32 rfu_or_flags(u32 mask);

/* Bits this reset ORs into the flags word of the wireless shared state. */
enum { RFU_FLAG_SLOTS_RESET = 0x08, RFU_FLAG_REPORTED_OFFLINE = 0x80 };

/* Clear all wireless slots, end the session and flag the link as offline.
 * previous_command is set from the last set_rfu_state_ended call. */
static void reset_slots_and_report_offline(u32 *previous_command) {
    rfu_clear_all_slots_rfu_clearAllSlot();
    call_rfu_setStateEnded_rfu_resetSlotsAndReportOffline(previous_command);
    rfu_or_flags(RFU_FLAG_SLOTS_RESET);
    rfu_or_flags(RFU_FLAG_REPORTED_OFFLINE);
}

Next rfu_resetSlotsAndReportOffline(void) {
    reset_slots_and_report_offline(&R2);
    R3 = A_eS200BC50;
    R0 = 0;
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── rfu_setIdleLinkPhase ── */
enum {
    LINK_PHASE_IDLE = 0x33, /* RFU link phase set for the idle state */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_link_phase(u16 phase);
/* generated wrapper: rfu_setLinkPhase calls its typed function set_link_phase directly (C values, no guest registers) */
static inline void call_rfu_setLinkPhase_rfu_setIdleLinkPhase(u32 phase) {
    set_link_phase((u16)phase);
}

typedef struct {
    u32 status;
    bool busy;
} IdleLinkResult;

/* Put the wireless link into its idle phase. */
static IdleLinkResult set_idle_link_phase(void) {
    call_rfu_setLinkPhase_rfu_setIdleLinkPhase(LINK_PHASE_IDLE);
    return (IdleLinkResult){1, false};
}

Next rfu_setIdleLinkPhase(void) {
    IdleLinkResult result = set_idle_link_phase();
    R0 = result.status;
    R1 = result.busy;
    RETURN_TO_CALLER();
}

/* ── dispatch_803C702 ── */
u32 initialize_state(S200BC50 *state);
bool countdown_to_link_phase9(S200BC50 *link, u32 *previousCount);

/* Steps of the link start, entries of the handler table off_803C718. */
enum { LINK_START_INIT = 0, LINK_START_COUNTDOWN = 1 };

/* Run the handler of the link start's current step. Returns the handler's result; the
 * countdown's is nonzero when it has run out. detail is the handlers' second result. */
static u32 run_link_state(S200BC50 *self, u32 *detail) {
    u32 previous_count;
    u32 result = 0;

    switch (((Rec_run_link_state_self *)self)->unk_02) {
    case LINK_START_INIT:
        result = initialize_state(self);
        *detail = result;
        break;
    case LINK_START_COUNTDOWN:
        result = countdown_to_link_phase9(self, &previous_count);
        *detail = 0;
        break;
    default: /* past the table: never stored */
        break;
    }
    return result;
}

/* dispatch_803C702(r7 = self) -> r0 = handler result, Z set if it is zero */
Next dispatch_803C702(void) {
    R0 = run_link_state(G(S200BC50, R7), &R1);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_setHalfwordA200AndStep1_803C720 ── */
/* layout as this function uses it (over the padding of S200BC50) */
typedef struct {
    u8 pad_00[2];
    u8 Step;
    u8 pad_03[7];
    u16 Timer;
} RfuTimerRecord;

enum { RFU_TIMER_START = 200, RFU_STEP_FIRST = 1 };

/* Start the timer and move to the first step. Always returns 0. */
u32 initialize_state(S200BC50 *state) {
    RfuTimerRecord *record = (RfuTimerRecord *)state;

    record->Timer = RFU_TIMER_START;
    record->Step = RFU_STEP_FIRST;
    return 0;
}

Next rfu_setHalfwordA200AndStep1_803C720(void) {
    R0 = initialize_state(G(S200BC50, R7));
    R1 = R0;
    RETURN_TO_CALLER();
}

/* ── rfu_countdownToLinkPhase9 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_link_phase(u16 phase);
/* generated wrapper: rfu_setLinkPhase calls its typed function set_link_phase directly (C values, no guest registers) */
static inline void call_rfu_setLinkPhase_rfu_countdownToLinkPhase9(u32 phase) {
    set_link_phase((u16)phase);
}

enum { LINK_PHASE_AFTER_COUNTDOWN = 9 };

/* RFU link work, layout as this function uses it: the countdown lies in a gap of S200BC50. */
typedef struct {
    u8 pad_00[0xA];
    u16 Countdown;
} RfuLinkCountdownRecord;

/* Tick the link countdown; when it expires, switch to link phase 9, clear the work's first byte
 * and report completion. The count before the tick is returned through previousCount. */
bool countdown_to_link_phase9(S200BC50 *link, u32 *previousCount) {
    RfuLinkCountdownRecord *work = (RfuLinkCountdownRecord *)link;
    u32 count = work->Countdown;
    *previousCount = count;
    work->Countdown = count - 1;

    if (count != 1) {
        return false;
    }

    call_rfu_setLinkPhase_rfu_countdownToLinkPhase9(LINK_PHASE_AFTER_COUNTDOWN);
    link->LinkStep = 0;
    return true;
}

Next rfu_countdownToLinkPhase9(void) {
    u32 previousCount;
    R0 = countdown_to_link_phase9(G(S200BC50, R7), &previousCount);
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── battle_initWaitTimer ── */
enum {
    LINK_PHASE_INIT_WAIT_TIMER = 0x32 /* wireless-link phase set when a wait on the timer starts */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_link_phase(u16 phase);
/* generated wrapper: rfu_setLinkPhase calls its typed function set_link_phase directly (C values, no guest registers) */
static inline void call_rfu_setLinkPhase(u32 phase) {
    set_link_phase((u16)phase);
}

/* Always returns 1. */
u32 init_wait_timer(S200BC50 *self, u32 *status) {
    call_rfu_setLinkPhase(LINK_PHASE_INIT_WAIT_TIMER);

    /* Request a stop on the next dispatch. */
    self->LinkStep = 0;

    *status = 0;
    return 1;
}

Next battle_initWaitTimer(void) {
    u32 status;
    R0 = init_wait_timer(G(S200BC50, R7), &status);
    R1 = status;
    RETURN_TO_CALLER();
}

/* ── rfu_collectPeersAndSetTimer300_803C76C ── */
u32 rfu_or_flags(u32 mask);
u32 collect_active_peer_slots(void);
LookupCopyResult copy_lookup_entries_from_staging(u8 *name_dst, u8 *field_dst, u32 *lastCopyCount,
                                                  u32 *lastCopyCountMirror);

enum {
    RFU_FLAG_COLLECT_PEERS = 2,    /* bit set in the RFU flags word when the peers are collected */
    PEER_LOOKUP_TIMER_FRAMES = 300 /* timeout started after the lookup entries are filled */
};

typedef struct {
    u32 status;
    u32 result;
    u32 lastCopyCount;
    u32 lastCopyCountMirror;
} PeerLookupResult;

static PeerLookupResult refresh_peer_lookup(Rec_refresh_peer_lookup_self *self, u8 *name_staging, u8 *field_staging) {
    rfu_or_flags(RFU_FLAG_COLLECT_PEERS);

    /* The entry copy starts from what the peer collection leaves behind and may update both values. */
    u32 lastCopyCount = collect_active_peer_slots();
    u32 lastCopyCountMirror = A_dword_2010CC0;
    copy_lookup_entries_from_staging(name_staging, field_staging, &lastCopyCount, &lastCopyCountMirror);

    /* Reset the peer lookup state and start the timeout. */
    self->unk_03 = 0;
    self->unk_0A = PEER_LOOKUP_TIMER_FRAMES;

    return (PeerLookupResult){0, 0, lastCopyCount, lastCopyCountMirror};
}

Next rfu_collectPeersAndSetTimer300_803C76C(void) {
    PeerLookupResult result =
        refresh_peer_lookup(G(Rec_refresh_peer_lookup_self, R7), G(u8, A_unk_20098B0), G(u8, A_unk_2009750));
    R0 = result.status;
    R1 = result.result;
    R2 = result.lastCopyCount;
    R3 = result.lastCopyCountMirror;
    RETURN_TO_CALLER();
}

/* ── rfu_runLinkSubstepReturnZero_803C790 ── */
LinkStateComparison advance_link_state(Rec_advance_link_state_link *link);
LinkComparison maintain_link(Rec_advance_link_state_link *link);

/* Link steps, as byte offsets into the handler table. */
enum { LINK_STEP_ADVANCE = 0, LINK_STEP_MAINTAIN = 4 };

/* Run one wireless-link substep, chosen by the link state byte.
 * Returns the last comparison of the handler, whose carry and overflow the caller sees. */
static LinkStateComparison update_link_state_sub_803C790(Rec_update_link_state_sub_803C790_self *self) {
    Rec_advance_link_state_link *link = (Rec_advance_link_state_link *)self;
    LinkStateComparison comparison = {0, 0};

    switch (self->unk_03) {
    case LINK_STEP_ADVANCE:
        comparison = advance_link_state(link);
        break;
    case LINK_STEP_MAINTAIN: {
        LinkComparison maintained = maintain_link(link);
        comparison.lhs = maintained.lhs;
        comparison.rhs = maintained.rhs;
        break;
    }
    default:
        /* past the two-entry table: does not occur */
        break;
    }

    return comparison;
}

Next rfu_runLinkSubstepReturnZero_803C790(void) {
    u32 saved_r7 = R7;
    LinkStateComparison comparison = update_link_state_sub_803C790(G(Rec_update_link_state_sub_803C790_self, R7));
    R0 = 0;
    R1 = 0;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_advanceLinkState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool poll_dismiss_with_state(u32 *stateAddress);
typedef struct {
    bool z;
    bool c;
    bool v;
} call_chatbox_pollDismiss_result;
/* generated wrapper: chatbox_pollDismiss calls its typed function poll_dismiss_with_state directly (C values, no guest registers) */
static inline call_chatbox_pollDismiss_result call_chatbox_pollDismiss(u32 *rfu_state) {
    bool result = poll_dismiss_with_state(rfu_state);
    return (call_chatbox_pollDismiss_result){result == 0, false, false};
}

PeerRefreshEnd refresh_peer_buffers(void);
typedef struct {
    bool c;
    bool v;
} call_rfu_refreshPeerBuffers_result_rfu_advanceLinkState;
/* generated wrapper: rfu_refreshPeerBuffers calls its typed function refresh_peer_buffers directly (C values, no guest registers) */
static inline call_rfu_refreshPeerBuffers_result_rfu_advanceLinkState call_rfu_refreshPeerBuffers_rfu_advanceLinkState(
    void) {
    PeerRefreshEnd result = refresh_peer_buffers();
    return (call_rfu_refreshPeerBuffers_result_rfu_advanceLinkState){
        (u32)result.slot >= (u32)result.count,
        ((((u32)result.slot ^ (u32)result.count) & ((u32)result.slot ^ ((u32)result.slot - (u32)result.count))) >>
         31) != 0};
}

u32 get_rfu_link_state(Rec_advance_link_state_link *link, u32 *rfu_state);
u32 rfu_or_flags(u32 mask);

/* Only the sign bit set: an operand that makes the returned comparison signal signed overflow. */
#define S32_SIGN_BIT 0x80000000u

enum {
    RFU_LINK_CODE_NONE = 0xFF, /* no valid link state to advance from */
    LINK_STATE_STARTED = 4,
    LINK_START_TIMER_FRAMES = 180,
    RFU_SHARED_FLAG_LINK_STARTED = 0x40
};

/* Advance the wireless link once a valid link code is reported. Returns the operands of the
 * comparison that gives the final carry and overflow; rfu_state gets the address of the
 * link state that the last status routine worked on. */
static LinkStateComparison run_link_state_step(Rec_advance_link_state_link *link, u32 *rfu_state) {
    call_chatbox_pollDismiss_result dismiss = call_chatbox_pollDismiss(rfu_state);
    bool carry = dismiss.c;
    bool overflow = dismiss.v;

    if (!dismiss.z) {
        call_rfu_refreshPeerBuffers_result_rfu_advanceLinkState refresh =
            call_rfu_refreshPeerBuffers_rfu_advanceLinkState();
        carry = refresh.c;
        overflow = refresh.v;
    }

    if (!byte_2010288) {
        /* The link gate test preserves carry and overflow from the last call. */
        if (overflow) {
            if (carry) {
                return (LinkStateComparison){S32_SIGN_BIT, 1};
            }
            return (LinkStateComparison){0, S32_SIGN_BIT};
        }
        return (LinkStateComparison){0, carry ? 0u : 1u};
    }

    u32 queried_state = 0;
    u32 link_code = get_rfu_link_state(link, &queried_state);
    *rfu_state = queried_state;
    if (link_code != RFU_LINK_CODE_NONE) {
        /* Enter the started link state and run its timer. */
        link->unk_03 = LINK_STATE_STARTED;
        link->unk_0A = LINK_START_TIMER_FRAMES;
        rfu_or_flags(RFU_SHARED_FLAG_LINK_STARTED);
        *rfu_state = A_eS200BC50;
    }

    return (LinkStateComparison){link_code, RFU_LINK_CODE_NONE};
}

LinkStateComparison advance_link_state(Rec_advance_link_state_link *link) {
    u32 unused_rfu_state = 0;
    return run_link_state_step(link, &unused_rfu_state);
}

Next rfu_advanceLinkState(void) {
    LinkStateComparison comparison = run_link_state_step(G(Rec_advance_link_state_link, R7), &R3);
    RETURN_TO_CALLER();
}

/* ── rfu_maintainLink ── */
u32 get_rfu_link_state(Rec_advance_link_state_link *link, u32 *rfu_state);
PeerSearchResult find_matching_peer_slot(u32 key_index);
u32 rfu_or_flags(u32 mask);
LinkCommandChange end_rfu_link_state(void);
RfuModeRequestResult latch_mode_request(u8 request);
LinkCommandChange set_link_command(u32 command);
void zero_fill_shared_state_block(void);
void clear_link_packet_queue(void);

enum {
    LINK_STATE_PEER_LOST = 0xFE,
    LINK_STATE_INACTIVE = 0xFF,
    NO_MATCHING_PEER_SLOT = 4,
    RFU_FLAG_LINK_TIMED_OUT = 0x08,
    RFU_FLAG_PEER_MISSING = 0x40,
    RFU_FLAG_DISCONNECT = 0x80,
    SHARED_STATE_HALFWORDS = 12,
    SHARED_STATE_FILL_CONTROL = BIOS_FIXED_SOURCE | SHARED_STATE_HALFWORDS
};

#define COMPARISON_SIGN_BIT 0x80000000u

/* Everything one link tick leaves for its caller. */
typedef struct {
    LinkComparison comparison;
    u32 length_or_command; /* peer compare length, ended link command or state block fill control */
    u32 index_or_address;  /* link state code, peer compare index, link work address or BIOS result */
} LinkMaintenance;

/* Reproduce the carry and overflow left by a link operation. */
static LinkComparison link_operation_flags(bool carry, bool overflow) {
    if (overflow) {
        if (carry) {
            return (LinkComparison){COMPARISON_SIGN_BIT, 1};
        }
        return (LinkComparison){0, COMPARISON_SIGN_BIT};
    }
    return (LinkComparison){carry ? 1u : 0u, 1};
}

/* One tick of the wireless link: keep it going, restart it, or time it out. */
static LinkMaintenance maintain_link_tick(Rec_advance_link_state_link *link, u32 length_or_command) {
    u32 index_or_address;
    u32 state = get_rfu_link_state(link, &index_or_address);

    if (state == LINK_STATE_INACTIVE) {
        return (LinkMaintenance){{state, LINK_STATE_INACTIVE}, length_or_command, index_or_address};
    }

    if (state != LINK_STATE_PEER_LOST) {
        PeerSearchResult search = find_matching_peer_slot(state);
        length_or_command = search.compare_length;
        index_or_address = search.compare_index;

        if (search.slot != NO_MATCHING_PEER_SLOT) {
            RfuModeRequestResult latch = latch_mode_request(search.slot);
            if (latch.status != 0) {
                /* The request was refused: its mode range check leaves carry set. */
                return (LinkMaintenance){link_operation_flags(true, false), latch.request, index_or_address};
            }

            /* Reset the link command and discard pending packets. */
            set_link_command(0);
            link->unk_03 = 0;
            zero_fill_shared_state_block();
            clear_link_packet_queue();
            return (LinkMaintenance){link_operation_flags(false, false), SHARED_STATE_FILL_CONTROL,
                                     BIOS_CPU_SET_RETURN};
        }
    }

    /* Count down the timeout while no matching peer is available. */
    rfu_or_flags(RFU_FLAG_PEER_MISSING);
    index_or_address = A_eS200BC50;
    u32 timeout = link->unk_0A;
    link->unk_0A = timeout - 1;
    if (timeout != 1) {
        return (LinkMaintenance){{timeout, 1}, length_or_command, index_or_address};
    }

    /* The peer timed out. End the link and signal the disconnect. */
    LinkCommandChange ended = end_rfu_link_state();
    rfu_or_flags(RFU_FLAG_LINK_TIMED_OUT);
    rfu_or_flags(RFU_FLAG_DISCONNECT);
    /* Carry is set only if there was no link command to end. */
    return (LinkMaintenance){link_operation_flags(ended.previous_command == 0, false), ended.previous_command,
                             index_or_address};
}

LinkComparison maintain_link(Rec_advance_link_state_link *link) {
    return maintain_link_tick(link, 0).comparison;
}

Next rfu_maintainLink(void) {
    LinkMaintenance result = maintain_link_tick(G(Rec_advance_link_state_link, R7), R2);
    R2 = result.length_or_command;
    R3 = result.index_or_address;
    RETURN_TO_CALLER();
}

/* ── rfu_linkHandlerReturnOne_803C83A ── */
typedef struct {
    u32 value;
    bool flag;
} Sub803C83AResult;

static Sub803C83AResult get_default_result(void) {
    return (Sub803C83AResult){1, false};
}

Next rfu_linkHandlerReturnOne_803C83A(void) {
    Sub803C83AResult result = get_default_result();
    R0 = result.value;
    R1 = result.flag;
    RETURN_TO_CALLER();
}

/* ── rfu_linkStepReturnZero_803C842 ── */
typedef struct {
    u32 value;
    bool success;
} Sub803C842Result;

static Sub803C842Result get_empty_result(void) {
    return (Sub803C842Result){0, false};
}

Next rfu_linkStepReturnZero_803C842(void) {
    Sub803C842Result result = get_empty_result();
    R0 = result.value;
    R1 = result.success;
    RETURN_TO_CALLER();
}

/* ── rfu_stepSampleSlotLinkState_803C84A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_slot_link_state(void);
/* generated wrapper: rfu_getSlotLinkState calls its typed function get_slot_link_state directly (C values, no guest registers) */
static inline u32 call_rfu_getSlotLinkState(void) {
    return get_slot_link_state();
}

u16 rfu_connected_player_count(void);
/* generated wrapper: rfu_getConnectedPlayerCount calls its typed function rfu_connected_player_count directly (C values, no guest registers) */
static inline void call_rfu_getConnectedPlayerCount_rfu_stepSampleSlotLinkState_803C84A(void) {
    rfu_connected_player_count();
}

/* Sample the RFU slot state and connected player count. */
static void sample_slot_link_state(void) {
    call_rfu_getSlotLinkState();
    call_rfu_getConnectedPlayerCount_rfu_stepSampleSlotLinkState_803C84A();
}

Next rfu_stepSampleSlotLinkState_803C84A(void) {
    sample_slot_link_state();
    R0 = 0;
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── rfu_setFlag2 ── */
u32 rfu_or_flags(u32 mask);

enum {
    RFU_FLAG_SET_BY_SET_FLAG2 = 2 /* bit 1 of the RFU shared state's flags word */
};

/* Set RFU flag 2 and clear both return values. */
static u32 set_rfu_flag2(void) {
    rfu_or_flags(RFU_FLAG_SET_BY_SET_FLAG2);
    return 0;
}

Next rfu_setFlag2(void) {
    R0 = set_rfu_flag2();
    R1 = R0;
    R3 = A_eS200BC50; /* address of the RFU shared state */
    RETURN_TO_CALLER();
}

/* ── rfu_stepLinkState ── */
/* rfu_stepLinkState: 0803C86A-0803C888 THUMB, bn6f asm03_1_1.s:8413 */

LinkSetupStepResult run_link_setup_step(Rec_poll_link_state_link *linkState, u32 recvBufferWord, u32 recvSizeWord);
void update_link_manager(void);
void rfu_link_dispatch_with_command_left(u32 *command_left, u32 *e_s200_bc50_address, u32 *previous_command);

/* Link state steps: byte offsets into the handler table off_803C87C. */
enum { LINK_STEP_SETUP = 0, LINK_STEP_MANAGER = 4, LINK_STEP_DISPATCH = 8 };

/* Run the handler for the current link state.
 * command_left is set from the last rfu_link_dispatch call; it stays as it is when there is none.
 * e_s200_bc50_address_value is set from the last rfu_link_dispatch_with_command_left call; it stays as it is when there is none.
 * previous_command_value is set from the last rfu_link_dispatch_with_command_left call; it stays as it is when there is none. */
static void step_link_state_rfu_stepLinkState(const Rec_step_link_state_rfu_stepLinkState_link_state *link_state,
                                              Rec_poll_link_state_link *setup_link, u32 *command_left,
                                              u32 *e_s200_bc50_address_value, u32 *previous_command_value) {
    switch (link_state->unk_03) {
    case LINK_STEP_SETUP:
        LinkSetupStepResult step_result = run_link_setup_step(setup_link, *previous_command_value, 0);
        *previous_command_value = step_result.link_flag_address;
        *e_s200_bc50_address_value = step_result.zeroWord;
        *command_left = step_result.status;
        break;
    case LINK_STEP_MANAGER:
        update_link_manager();
        break;
    case LINK_STEP_DISPATCH:
        u32 e_s200_bc50_address = 0;
        u32 previous_command = 0;
        rfu_link_dispatch_with_command_left(command_left, e_s200_bc50_address_value, previous_command_value);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* Inputs: r7 = link state pointer. Outputs: what the handler leaves,
 * lr restored to the caller's return address. */
Next rfu_stepLinkState(void) {
    u32 return_address = LR;
    step_link_state_rfu_stepLinkState(G(Rec_step_link_state_rfu_stepLinkState_link_state, R7),
                                      G(Rec_poll_link_state_link, R7), &R0, &R1, &R2);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_stepLinkSetupState_803C888 ── */
ArmRecvBuffersResult arm_recv_buffers(Rec_arm_recv_buffers_ctx *ctx, u32 recvBufferWord, u32 recvSizeWord);
u32 rfu_or_flags(u32 mask);
u32 clear_status_bits(u32 mask, u32 *statusBase);
LinkPollResult poll_link_state(Rec_poll_link_state_link *link, const RfuSavedRecord *saved, u32 link_flag_address,
                               u32 status_state, bool carry, bool overflow);

enum {
    LINK_SETUP_RECV_SIZE = 4,      /* size stored in the link setup request */
    LINK_FLAG_SETUP_DONE = 0x40,   /* shared RFU flag raised once the buffers are set up */
    LINK_STATUS_SETUP_PENDING = 2, /* status bit dropped once the buffers are set up */
    LINK_STEP_AFTER_SETUP = 4      /* link step that follows a successful setup */
};

/* The start of the link setup request block, as this function fills it. */
typedef struct {
    u8 pad_00[0xC];
    u32 recvDataAddress; /* address of the received-data area */
} LinkSetupRequest;

/* One link setup step: request the receive buffers, advance the link step if
 * that worked, then poll the link. */
LinkSetupStepResult run_link_setup_step(Rec_poll_link_state_link *linkState, u32 recvBufferWord, u32 recvSizeWord) {
    LinkSetupRequest *request = (LinkSetupRequest *)&byte_200AF80;

    dword_200AF94 = LINK_SETUP_RECV_SIZE;
    request->recvDataAddress = A_unk_200FE70;

    ArmRecvBuffersResult armed =
        arm_recv_buffers((Rec_arm_recv_buffers_ctx *)&byte_200AF80, recvBufferWord, recvSizeWord);
    u32 statusState = armed.recvSizeWord;

    if (armed.failed == 0) {
        rfu_or_flags(LINK_FLAG_SETUP_DONE);
        clear_status_bits(LINK_STATUS_SETUP_PENDING, &statusState);
        linkState->unk_03 = LINK_STEP_AFTER_SETUP;
    }

    /* The link is polled whether or not the setup worked. */
    LinkPollResult poll = poll_link_state(linkState, (const RfuSavedRecord *)&dword_2010CC0, armed.recvBufferWord,
                                          statusState, false, false);

    return (LinkSetupStepResult){poll.status, 0, poll.link_flag_address, poll.status_state};
}

void step_link_setup_state(Rec_poll_link_state_link *linkState) {
    run_link_setup_step(linkState, 0, 0);
}

Next rfu_stepLinkSetupState_803C888(void) {
    LinkSetupStepResult result = run_link_setup_step(G(Rec_poll_link_state_link, R7), R2, R3);
    R0 = result.status;
    R1 = result.zeroWord;
    R2 = result.link_flag_address;
    R3 = result.status_state;
    RETURN_TO_CALLER();
}

/* ── rfu_updateLinkManager ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10;
} call_rfu_clearDisconnectedSlots_result_rfu_updateLinkManager;
/* register form: generated wrapper: rfu_clearDisconnectedSlots has no typed C interface yet */
static inline call_rfu_clearDisconnectedSlots_result_rfu_updateLinkManager
call_rfu_clearDisconnectedSlots_rfu_updateLinkManager(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_clearDisconnectedSlots);
    return (call_rfu_clearDisconnectedSlots_result_rfu_updateLinkManager){R2, R3, R4, R5, R6, R7, R8, R9, R10};
}

/* register form: generated wrapper: rfu_setLinkState has no typed C interface yet */
static inline void call_rfu_setLinkState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_setLinkState);
}

/* register form: generated wrapper: rfu_setLinkPhase has no typed C interface yet */
static inline void call_rfu_setLinkPhase_rfu_updateLinkManager(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkPhase);
}

typedef struct {
    u32 r2;
    bool c, v;
} call_rfu_setLinkCommand_result_rfu_updateLinkManager;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_updateLinkManager call_rfu_setLinkCommand_rfu_updateLinkManager(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_updateLinkManager){R2, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_rfu_pollLinkState_result_rfu_updateLinkManager;
/* register form: generated wrapper: rfu_pollLinkState has no typed C interface yet */
static inline call_rfu_pollLinkState_result_rfu_updateLinkManager call_rfu_pollLinkState_rfu_updateLinkManager(u32 r7) {
    R7 = r7;
    GUEST_CALL(rfu_pollLinkState);
    return (call_rfu_pollLinkState_result_rfu_updateLinkManager){
        R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: rfu_pollLinkState can hand the incoming C/V flags back to the
 * caller, so they must be what the mode check left (no wrapper takes flags).
 * Also matches the flags of the original's `tst` when mode is 1 and the
 * watched byte is 0. */
static void leave_mode_check_flags(u32 mode) {
    SET_FLAGS_CMP(mode, 1);
}

/* Per-frame update of the RFU (wireless adapter) link manager at byte_200AF80:
 * drop disconnected slots, start the new link phase if one is pending, then poll.
 * r7 is handed through to the poll. The results and flags of the poll are what
 * the caller sees. */
void update_link_manager(void) {
    u32 manager = A_byte_200AF80;
    call_rfu_clearDisconnectedSlots_result_rfu_updateLinkManager cleared =
        call_rfu_clearDisconnectedSlots_rfu_updateLinkManager(manager);
    u32 mode = byte_200AF81;

    /* mode is 1 and the byte it watches (through the pointer) is set */
    if (mode == 1 && LD8((u32)(uintptr_t)dword_200AF8C) != 0) {
        call_rfu_setLinkState(manager, 1);
        call_rfu_setLinkPhase_rfu_updateLinkManager(0x22);
        call_rfu_setLinkCommand_rfu_updateLinkManager(0); /* its C/V go on into the poll */
    } else {
        leave_mode_check_flags(mode);
    }

    call_rfu_pollLinkState_rfu_updateLinkManager(cleared.r7);
}

/* rfu_updateLinkManager(r7) -> r0-r3 and flags as left by rfu_pollLinkState */
Next rfu_updateLinkManager(void) {
    update_link_manager();
    RETURN_TO_CALLER();
}

/* ── rfu_linkDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10;
} call_rfu_clearDisconnectedSlots_result;
/* register form: generated wrapper: rfu_clearDisconnectedSlots has no typed C interface yet */
static inline call_rfu_clearDisconnectedSlots_result call_rfu_clearDisconnectedSlots(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_clearDisconnectedSlots);
    return (call_rfu_clearDisconnectedSlots_result){R2, R3, R4, R5, R6, R7, R8, R9, R10};
}

LinkCommandChange end_rfu_link_state(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_linkDispatch(u32 *command_left, u32 *e_s200_bc50_address,
                                                           u32 *previous_command) {
    LinkCommandChange command_change = end_rfu_link_state();
    *previous_command = command_change.previous_command;
    *command_left = command_change.command_left;
    *e_s200_bc50_address = A_eS200BC50;
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_rfu_pollLinkState_result;
/* register form: generated wrapper: rfu_pollLinkState has no typed C interface yet */
static inline call_rfu_pollLinkState_result call_rfu_pollLinkState(u32 r7) {
    R7 = r7;
    GUEST_CALL(rfu_pollLinkState);
    return (call_rfu_pollLinkState_result){R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* byte_200AF80: wireless-adapter link state block */
#define RFU_LINK_STATE   A_byte_200AF80
#define RFU_LINK_MODE    byte_200AF81  /* +0x1 */
#define RFU_LINK_END_PTR dword_200AF8C /* +0xC: pointer to an "end requested" byte */

/* register form: the flags of the mode/end-byte tests are live into the next callee, which can
 * return without writing C/V, so they reach our caller; a typed wrapper cannot pass flags in. */
static void rfu_set_mode_test_flags(u32 mode) {
    SET_FLAGS_CMP(mode, 1);
}

/* register form: the end-byte test changes only N/Z (C/V stay from the mode compare) and is
 * likewise live into rfu_setStateEnded. */
static void rfu_set_end_test_flags(u32 end_requested) {
    SET_FLAGS_NZ(end_requested);
}

/* Per-update wireless link step: drop disconnected slots, then either mark the
 * state as ended (mode 1 with the end byte set) or poll the link.
 * r0-r3 and the flags are left as the last callee leaves them.
 * command_left is set from the last set_rfu_state_ended call; it stays as it is when there is none.
 * e_s200_bc50_address is set from the last end_rfu_link_state call; it stays as it is when there is none.
 * previous_command is set from the last end_rfu_link_state call; it stays as it is when there is none. */
void rfu_link_dispatch_with_command_left(u32 *command_left, u32 *e_s200_bc50_address, u32 *previous_command) {
    call_rfu_clearDisconnectedSlots_result slots = call_rfu_clearDisconnectedSlots(RFU_LINK_STATE);

    u32 mode = RFU_LINK_MODE;
    rfu_set_mode_test_flags(mode);

    if (mode == 1) {
        u32 end_requested = LD8(RFU_LINK_END_PTR);
        rfu_set_end_test_flags(end_requested);
        if (end_requested != 0) {
            call_rfu_setStateEnded_rfu_linkDispatch(command_left, e_s200_bc50_address, previous_command);
            return;
        }
    }

    call_rfu_pollLinkState(slots.r7);
}

/* The same for callers that do not need command_left. */
void rfu_link_dispatch(void) {
    u32 previous_command = 0;
    u32 e_s200_bc50_address = 0;
    u32 command_left = 0;
    rfu_link_dispatch_with_command_left(&command_left, &e_s200_bc50_address, &previous_command);
}

/* rfu_linkDispatch(r7) */
Next rfu_linkDispatch(void) {
    rfu_link_dispatch_with_command_left(&R0, &R1, &R2);
    RETURN_TO_CALLER();
}

/* ── rfu_pollLinkState ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
RfuStateBytes read_rfu_state_bytes(const RfuSavedRecord *saved);
void set_link_phase(u16 phase);

enum {
    POLL_LINK_OK = 0,
    POLL_LINK_ABORT = 2,   /* no link, or the link state changed */
    STATUS_LINK_UP = 0x04, /* RFU status flag: the link is established */
    LINK_PHASE_CONNECTED = 0x22,
    LINK_STEP_CONNECTED = 8 /* caller's state byte once the link is up */
};

/* A missing link or a change in link state aborts the poll.
 * Otherwise, advance the link phase once the link is up.
 * The values passed in are returned unchanged on paths that do not replace them. */
LinkPollResult poll_link_state(Rec_poll_link_state_link *link, const RfuSavedRecord *saved, u32 link_flag_address,
                               u32 status_state, bool carry, bool overflow) {
    LinkPollResult result = {POLL_LINK_ABORT, link_flag_address, status_state, carry, overflow};

    if (!byte_2010280) {
        return result;
    }

    RfuStateBytes state = read_rfu_state_bytes(saved);
    result.link_flag_address = A_byte_2010280;
    result.carry = state.current_state >= state.saved_state;
    result.overflow = false; /* comparing two bytes cannot overflow */
    if (state.current_state != state.saved_state) {
        return result;
    }

    u32 status_flags;
    if (test_rfu_status_flags(STATUS_LINK_UP, &status_flags, &result.status_state)) {
        set_link_phase(LINK_PHASE_CONNECTED);
        link->unk_03 = LINK_STEP_CONNECTED;
    }

    result.status = POLL_LINK_OK;
    return result;
}

Next rfu_pollLinkState(void) {
    LinkPollResult result = poll_link_state(G(Rec_poll_link_state_link, R7), G(RfuSavedRecord, A_dword_2010CC0), R2, R3,
                                            CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.status;
    R1 = 0;
    R2 = result.link_flag_address;
    R3 = result.status_state;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_finishLink ── */
void set_link_phase(u16 phase);
/* generated wrapper: rfu_setLinkPhase calls its typed function set_link_phase directly (C values, no guest registers) */
static inline void call_rfu_setLinkPhase_rfu_finishLink(u32 phase) {
    set_link_phase((u16)phase);
}

void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_finishLink(void) {
    set_rfu_state_ended();
}

CurSubsystemResult check_cur_subsystem_in_use(void);
LinkCommandChange set_link_command(u32 command);

enum {
    LINK_PHASE_AFTER_FINISH = 1,         /* link phase entered when no subsystem is in use */
    LINK_COMMAND_NONE_rfu_finishLink = 0 /* no link command pending */
};

typedef struct {
    u32 success;
    u32 status;
    u32 previous_command;
} FinishLinkResult;

/* Tear down the wireless link and drop any pending link command. */
static FinishLinkResult finish_link(void) {
    if (!check_cur_subsystem_in_use().is_in_use) {
        call_rfu_setLinkPhase_rfu_finishLink(LINK_PHASE_AFTER_FINISH);
    } else {
        call_rfu_setStateEnded_rfu_finishLink();
    }

    /* Clear the pending link command. */
    LinkCommandChange change = set_link_command(LINK_COMMAND_NONE_rfu_finishLink);
    return (FinishLinkResult){1, 0, change.previous_command};
}

Next rfu_finishLink(void) {
    FinishLinkResult result = finish_link();
    R0 = result.success;
    R1 = result.status;
    R2 = result.previous_command;
    /* c and v come from the link command change: new command compared with the previous one */
    RETURN_TO_CALLER();
}

/* ── rfu_checkAllPlayersConnected_803C97C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_slot_player_count(u32 slot_index);
/* generated wrapper: rfu_getSlotPlayerCount calls its typed function get_slot_player_count directly (C values, no guest registers) */
static inline u32 call_rfu_getSlotPlayerCount(u32 slot_index) {
    return get_slot_player_count(slot_index);
}

u16 rfu_connected_player_count(void);
/* generated wrapper: rfu_getConnectedPlayerCount calls its typed function rfu_connected_player_count directly (C values, no guest registers) */
static inline u32 call_rfu_getConnectedPlayerCount(void) {
    return rfu_connected_player_count();
}

LinkCommandChange end_rfu_link_state(void);

enum { CONNECTION_WAITING = 0, CONNECTION_COMPLETE = 2, SIGN_BIT_SHIFT = 31 };

typedef struct {
    u32 status;
    bool stateEnded;
    bool carry;    /* from the player count compare; false once the state is ended */
    bool overflow; /* from the player count compare; false once the state is ended */
} RfuConnectionResult;

/* End the RFU state once the connected player count reaches the slot's player count.
 * previous_command is set from the last set_rfu_state_ended call; it stays as it is when there is none. */
static RfuConnectionResult check_all_players_connected(u32 *previous_command) {
    u8 slot = byte_200AF84;
    u32 slotPlayers = call_rfu_getSlotPlayerCount(slot);
    u32 connectedPlayers = call_rfu_getConnectedPlayerCount();

    if ((s32)slotPlayers < (s32)connectedPlayers) {
        u32 difference = slotPlayers - connectedPlayers;
        bool carry = slotPlayers >= connectedPlayers;
        bool overflow = (((slotPlayers ^ connectedPlayers) & (slotPlayers ^ difference)) >> SIGN_BIT_SHIFT) != 0;

        return (RfuConnectionResult){CONNECTION_WAITING, false, carry, overflow};
    }

    *previous_command = end_rfu_link_state().previous_command;
    return (RfuConnectionResult){CONNECTION_COMPLETE, true, false, false};
}

Next rfu_checkAllPlayersConnected_803C97C(void) {
    u32 caller_lr = LR;
    RfuConnectionResult result = check_all_players_connected(&R2);
    R0 = result.status;
    R1 = 0;
    /* When the state was ended, carry and overflow stay as that call left them. */
    cpu.c = result.carry | (result.stateEnded & CARRY_FLAG());
    cpu.v = result.overflow | (result.stateEnded & OVERFLOW_FLAG());
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── rfu_endLinkSessionStep_803C9A4 ── */
void set_rfu_state_ended(void);
LinkCommandChange set_link_command(u32 command);

enum { LINK_COMMAND_NONE_rfu_endLinkSessionStep_803C9A4 = 0 };

typedef struct {
    u32 complete;
    u32 status;
    u32 previous_command;
} EndLinkSessionResult;

/* Mark the link session as ended and clear the pending command. */
static EndLinkSessionResult end_link_session_step(void) {
    set_rfu_state_ended();
    LinkCommandChange change = set_link_command(LINK_COMMAND_NONE_rfu_endLinkSessionStep_803C9A4);
    return (EndLinkSessionResult){1, 0, change.previous_command};
}

Next rfu_endLinkSessionStep_803C9A4(void) {
    EndLinkSessionResult result = end_link_session_step();
    R0 = result.complete;
    R1 = result.status;
    R2 = result.previous_command;
    RETURN_TO_CALLER();
}

/* ── rfu_returnZeroPair_803C9B6 ── */
typedef struct {
    u32 value;
    bool active;
} StatusResult;

/* This stub always reports an inactive state. */
static StatusResult get_inactive_status(void) {
    return (StatusResult){0, false};
}

Next rfu_returnZeroPair_803C9B6(void) {
    StatusResult result = get_inactive_status();
    R0 = result.value;
    R1 = result.active;
    RETURN_TO_CALLER();
}

/* ── rfu_dispatchLinkSubstep_803C9BE ── */
SetupRfuTransferResult setup_rfu_transfer(Rec_setup_rfu_transfer_state *state, bool carry, bool overflow);
CmpOperands_sub_8146C20 update_state_flag(u32 step_context, u32 step_extra, u32 step_buffer);

/* Link substeps, as byte offsets into the handler table. */
enum { SUBSTEP_INIT_BLOCK = 0, SUBSTEP_RUN_LINK_STEP = 4 };

/* Run the current link substep. Only the block init step produces a transfer status; the other
 * step leaves *transfer_status to whatever it did itself. */
static void update_state(Rec_update_state_self *self, u32 step_extra, u32 step_buffer, bool carry, bool overflow,
                         u32 *transfer_status) {
    switch (self->unk_03) {
    case SUBSTEP_INIT_BLOCK: {
        SetupRfuTransferResult result = setup_rfu_transfer((Rec_setup_rfu_transfer_state *)self, carry, overflow);
        *transfer_status = result.status_state;
        break;
    }
    case SUBSTEP_RUN_LINK_STEP:
        update_state_flag((uintptr_t)self, step_extra, step_buffer);
        break;
    default:
        break; /* past the two-entry table: out of domain */
    }
}

Next rfu_dispatchLinkSubstep_803C9BE(void) {
    update_state(G(Rec_update_state_self, R7), R8, R9, CARRY_FLAG(), OVERFLOW_FLAG(), &R3);
    R0 = 0;
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── rfu_linkStepInitBlock_803C9DC ── */

u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void zero_fill_by_word(u32 dest, u32 size);
u8 claim_flag(void);

enum {
    INIT_BLOCK_STATUS_FLAG = 8, /* status flag that lets the init block be set up */
    INIT_BLOCK_SIZE = 0x10,
    INIT_BLOCK_HEADER = 1,        /* first byte of the init block */
    INIT_BLOCK_TRANSFER_MODE = 4, /* stored next to the block's address */
    STATE_AFTER_INIT_BLOCK = 4
};

/* Set up the RFU transfer buffer once the init block status flag is set.
 * The carry and overflow passed in are returned unchanged while the flag is clear. */
SetupRfuTransferResult setup_rfu_transfer(Rec_setup_rfu_transfer_state *state, bool carry, bool overflow) {
    SetupRfuTransferResult result;
    u32 status;

    result.carry = carry;
    result.overflow = overflow;
    if (test_rfu_status_flags(INIT_BLOCK_STATUS_FLAG, &status, &result.status_state) == 0) {
        return result;
    }

    zero_fill_by_word(A_byte_2010144, INIT_BLOCK_SIZE);
    byte_2010144 = INIT_BLOCK_HEADER;

    byte_200AF90 = INIT_BLOCK_TRANSFER_MODE;
    dword_200AF88 = A_byte_2010144;
    claim_flag();
    /* the claim ends in a compare of the old flag byte with 0: no borrow, no overflow */
    result.carry = true;
    result.overflow = false;

    state->unk_03 = STATE_AFTER_INIT_BLOCK;
    return result;
}

Next rfu_linkStepInitBlock_803C9DC(void) {
    SetupRfuTransferResult result =
        setup_rfu_transfer(G(Rec_setup_rfu_transfer_state, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    R3 = result.status_state;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_runLinkStepAndSetByte5IfByte2Clear_803CA10 ── */
CmpOperands_sub_8146C20 link_state_step_sub_8146C20(Rec_copy_words_from_request_request *state_addr, u32 r7, u32 r8,
                                                    u32 r9);

/* RFU link work block, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 unk_02;
    u8 pad_03[2];
    u8 unk_05;
} RfuLinkStatusRecord;

/* Run one send-state step on the RFU link work block, then set the block's byte +5 if its byte +2 is
 * zero. */
CmpOperands_sub_8146C20 update_state_flag(u32 step_context, u32 step_extra, u32 step_buffer) {
    CmpOperands_sub_8146C20 step_flags = link_state_step_sub_8146C20(
        (Rec_copy_words_from_request_request *)&byte_200AF80, step_context, step_extra, step_buffer);
    RfuLinkStatusRecord *work = (RfuLinkStatusRecord *)&byte_200AF80;

    if (work->unk_02 == 0) {
        work->unk_05 = 1;
    }

    return step_flags;
}

Next rfu_runLinkStepAndSetByte5IfByte2Clear_803CA10(void) {
    CmpOperands_sub_8146C20 flags = update_state_flag(R7, R8, R9);
    RETURN_TO_CALLER();
}

/* ── rfu_stateStep ── */
LinkCommandChange end_rfu_link_state(void);
u32 rfu_or_flags(u32 mask);
void reset_link_state_sub_803CA64(Rec_reset_link_state_sub_803CA64_state *state, u32 linkArg8, u32 linkArg9);
CmpOperands_sub_8146C20 step_and_end_link(u32 arg7, u32 arg8, u32 arg9, u32 *shared_state_addr, u32 *previous_command);

enum {
    RFU_FLAG_STATE_ENDED = 8,
    /* handler selectors: byte offsets into the handler table */
    RFU_STATE_RESET_LINK = 0,
    RFU_STATE_END_CONNECTION = 4
};

/* Per-frame step of the wireless link: if the status byte is set, end the RFU state and raise its flag
 * (also reporting the address of the RFU flags block); otherwise run the handler the link state selects.
 * previous_command is set from the last set_rfu_state_ended call; it stays as it is when there is none. */
static void step_rfu_state(const Rec_step_rfu_state_self *self, Rec_reset_link_state_sub_803CA64_state *resetState,
                           u32 linkStateAddress, u32 linkArg8, u32 linkArg9, u32 *flagsBlockAddress,
                           u32 *previous_command) {
    if (byte_200AF85) {
        LinkCommandChange command_change = end_rfu_link_state();
        *previous_command = command_change.previous_command;
        rfu_or_flags(RFU_FLAG_STATE_ENDED);
        *flagsBlockAddress = A_eS200BC50;
    } else {
        /* The state stores a byte offset into the handler table. */
        switch (self->unk_03) {
        case RFU_STATE_RESET_LINK:
            reset_link_state_sub_803CA64(resetState, linkArg8, linkArg9);
            break;
        case RFU_STATE_END_CONNECTION:
            step_and_end_link(linkStateAddress, linkArg8, linkArg9, flagsBlockAddress, previous_command);
            break;
        default: /* past the table: out of domain */
            break;
        }
    }
}

Next rfu_stateStep(void) {
    step_rfu_state(G(Rec_step_rfu_state_self, R7), G(Rec_reset_link_state_sub_803CA64_state, R7), R7, R8, R9, &R3, &R2);
    R0 = 0;
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── rfu_initLinkBufferAndSetState4_803CA64 ── */
void zero_fill_by_word(u32 dest, u32 size);
u8 claim_flag(void);
void end_link_connection(u32 arg7, u32 arg8, u32 arg9);

enum {
    LINK_DATA_SIZE = 0x10,
    LINK_BLOCK_STATE_STARTED = 4, /* state stored in the link block once the buffer is registered */
    CALLER_STATE_STARTED = 4      /* next state of the caller's object */
};

void reset_link_state_sub_803CA64(Rec_reset_link_state_sub_803CA64_state *state, u32 linkArg8, u32 linkArg9) {
    const u32 linkData = A_byte_2010144;

    /* Initialize the link data and register it with the link manager. */
    zero_fill_by_word(linkData, LINK_DATA_SIZE);
    byte_2010144 = 1;
    byte_200AF90 = LINK_BLOCK_STATE_STARTED;
    dword_200AF88 = linkData;

    if (claim_flag() != 0) {
        end_link_connection((uintptr_t)state, linkArg8, linkArg9);
    }

    state->unk_03 = CALLER_STATE_STARTED;
}

Next rfu_initLinkBufferAndSetState4_803CA64(void) {
    reset_link_state_sub_803CA64(G(Rec_reset_link_state_sub_803CA64_state, R7), R8, R9);
    RETURN_TO_CALLER();
}

/* ── rfu_endLinkConnection ── */
CmpOperands_sub_8146C20 link_state_step_sub_8146C20(Rec_copy_words_from_request_request *state_addr, u32 r7, u32 r8,
                                                    u32 r9);
LinkCommandChange end_rfu_link_state(void);
u32 rfu_or_flags(u32 mask);

enum { RFU_FLAG_LINK_ENDED = 0x08 };

/* Step the link state machine, then mark the link as ended once the RFU status byte is clear.
 * Returns the operands of the state step's last compare. When the link is ended, the address of
 * the RFU shared state (whose flags were updated) is stored in *shared_state_addr.
 * previous_command is set from the last set_rfu_state_ended call; it stays as it is when there is none. */
CmpOperands_sub_8146C20 step_and_end_link(u32 arg7, u32 arg8, u32 arg9, u32 *shared_state_addr, u32 *previous_command) {
    CmpOperands_sub_8146C20 compare =
        link_state_step_sub_8146C20((Rec_copy_words_from_request_request *)&byte_200AF80, arg7, arg8, arg9);

    if (byte_200AF82 == 0) {
        *previous_command = end_rfu_link_state().previous_command;
        rfu_or_flags(RFU_FLAG_LINK_ENDED);
        *shared_state_addr = A_eS200BC50;
    }
    return compare;
}

/* Mark the link as ended once the RFU status byte clears. */
void end_link_connection(u32 arg7, u32 arg8, u32 arg9) {
    u32 previous_command = 0;
    u32 unused_shared_state_addr;

    step_and_end_link(arg7, arg8, arg9, &unused_shared_state_addr, &previous_command);
}

Next rfu_endLinkConnection(void) {
    CmpOperands_sub_8146C20 compare = step_and_end_link(R7, R8, R9, &R3, &R2);
    RETURN_TO_CALLER();
}

/* ── ow_syncJackInPairTableFromOverworld ── */
u8 *table_entry_address_sub_81466E4(u32 index);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_jack_in_flag(void);
/* generated wrapper: ow_checkJackInFlag calls its typed function read_jack_in_flag directly (C values, no guest registers) */
static inline u32 call_ow_checkJackInFlag_ow_syncJackInPairTableFromOverworld(void) {
    return read_jack_in_flag();
}

u8 *ow_entry_address(u32 index);
/* generated wrapper: ow_getOverworldEntry calls its typed function ow_entry_address directly (C values, no guest registers) */
static inline u8 *call_ow_getOverworldEntry(u32 index) {
    return ow_entry_address(index);
}

void store_indexed_pair(u32 slot, u8 *value_a, u8 *value_b);
/* generated wrapper: storeIndexedPair calls its typed function store_indexed_pair directly (C values, no guest registers) */
static inline void call_storeIndexedPair(u32 slot, u8 *value_a, u8 *value_b) {
    store_indexed_pair(slot, value_a, value_b);
}

/* While the jack-in flag is set, fill each pair-table slot with the addresses of its
 * jack-in table entry and its overworld entry. Returns whether the flag was set. */
bool sync_jack_in_pair_table(void) {
    u32 count = call_ow_checkJackInFlag_ow_syncJackInPairTableFromOverworld();

    for (u32 index = 0; index < count; ++index) {
        u8 *jack_in_entry = table_entry_address_sub_81466E4(index);
        u8 *overworld_entry = call_ow_getOverworldEntry(index);
        call_storeIndexedPair(index, jack_in_entry, overworld_entry);
    }

    return count != 0;
}

Next ow_syncJackInPairTableFromOverworld(void) {
    u32 saved_r2 = R2, saved_r3 = R3;
    bool synced = sync_jack_in_pair_table();
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── get_globalState ── */
/* The eS200BC50 structure, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u32 GlobalState;
} GlobalStateRecord;

/* Read the global state and return the address of its containing structure. */
u32 get_global_state(u32 *state_base) {
    *state_base = A_eS200BC50;
    return ((GlobalStateRecord *)&eS200BC50)->GlobalState;
}

Next get_globalState(void) {
    u32 state_base;
    R0 = get_global_state(&state_base);
    RETURN_TO_CALLER();
}

/* ── rfu_orFlags ── */
/* RFU/wireless shared state, layout as this function uses it (the header struct has padding here). */
typedef struct {
    u8 pad_00[0xC];
    u32 Flags;
} RfuStateFlags;

/* Set the requested RFU flags without clearing existing ones; returns the new flags. */
u32 rfu_or_flags(u32 mask) {
    RfuStateFlags *state = (RfuStateFlags *)&eS200BC50;

    return state->Flags |= mask;
}

Next rfu_orFlags(void) {
    rfu_or_flags(R0);
    R3 = A_eS200BC50;
    RETURN_TO_CALLER();
}

/* ── clearStatusBits ── */
/* The status flag block, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u32 StatusFlags;
} StatusFlagsRecord;

/* Clear the selected status bits and return the remaining flags.
 * Also hands back the address of the status block. */
u32 clear_status_bits(u32 mask, u32 *statusBase) {
    StatusFlagsRecord *status = (StatusFlagsRecord *)&eS200BC50;
    *statusBase = A_eS200BC50;
    u32 flags = status->StatusFlags & ~mask;
    status->StatusFlags = flags;
    return flags;
}

Next clearStatusBits(void) {
    u32 statusBase;
    clear_status_bits(R0, &statusBase);
    R3 = statusBase;
    RETURN_TO_CALLER();
}

/* ── rfu_testStatusFlags ── */
/* Layout of eS200BC50 as this function uses it: the header struct has only padding over the status word. */
typedef struct {
    u8 unk_00;
    u8 pad_01[0xB];
    u32 StatusFlags;
} RfuStatusRecord;

/* Test the requested RFU status flags: returns the matching bits, and hands back the full
 * status word and the address of the RFU state it was read from. */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state) {
    const RfuStatusRecord *record = (const RfuStatusRecord *)&eS200BC50;

    *state = A_eS200BC50;
    *status = record->StatusFlags;
    return *status & mask;
}

Next rfu_testStatusFlags(void) {
    u32 status, state;
    u32 matched = test_rfu_status_flags(R0, &status, &state);
    R3 = state;
    SET_FLAGS_NZ(matched);
    RETURN_TO_CALLER();
}

/* ── rfu_getLinkState ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);

enum {
    RFU_STATUS_OVERRIDE_FLAG = 8,    /* when set, it takes priority over the stored state */
    RFU_STATUS_STATE_VALID_FLAG = 4, /* when set, the stored state byte is reported */
    LINK_STATE_OVERRIDDEN = 0xFE,
    LINK_STATE_UNAVAILABLE = 0xFF
};

/* Report the wireless link state: a fixed code chosen by the RFU status flags,
 * or else the state byte stored in the link record. Also hands back the state
 * word of the last status flag test. */
u32 get_rfu_link_state(Rec_advance_link_state_link *link, u32 *rfu_state) {
    u32 status;

    if (test_rfu_status_flags(RFU_STATUS_OVERRIDE_FLAG, &status, rfu_state) != 0) {
        return LINK_STATE_OVERRIDDEN;
    }

    if (test_rfu_status_flags(RFU_STATUS_STATE_VALID_FLAG, &status, rfu_state) == 0) {
        return LINK_STATE_UNAVAILABLE;
    }

    return link->unk_06;
}

Next rfu_getLinkState(void) {
    u32 rfu_state;
    R0 = get_rfu_link_state(G(Rec_advance_link_state_link, R7), &rfu_state);
    R3 = rfu_state;
    RETURN_TO_CALLER();
}

/* ── chatbox_pollDismiss ── */
u32 clear_status_bits(u32 mask, u32 *statusBase);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
u32 rfu_or_flags(u32 mask);

/* Poll for the chatbox being dismissed with L or R. Returns true and sets the
 * dismiss status bit again when it is. stateAddress receives the address of the
 * link state that the last status routine worked on. */
bool poll_dismiss_with_state(u32 *stateAddress) {
    enum { DISMISS_FLAG = 0x200, SHOULDER_BUTTONS = 0x300 };

    u32 statusBase;
    clear_status_bits(DISMISS_FLAG, &statusBase);

    u32 status;
    if (test_rfu_status_flags(1, &status, stateAddress) == 0) {
        return false;
    }

    /* Request dismissal when either shoulder button is newly pressed. */
    Joypad *joypad = eToolkit.JoypadPtr;
    if (!(joypad->Pressed & SHOULDER_BUTTONS)) {
        return false;
    }

    rfu_or_flags(DISMISS_FLAG);
    *stateAddress = A_eS200BC50;
    return true;
}

bool poll_chatbox_dismiss(void) {
    u32 stateAddress;
    return poll_dismiss_with_state(&stateAddress);
}

Next chatbox_pollDismiss(void) {
    u32 stateAddress;
    R0 = poll_dismiss_with_state(&stateAddress);
    R3 = stateAddress;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_syncJackInPairTableIfByteIs7_803CB78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool sync_jack_in_pair_table(void);
typedef struct {
    bool c;
    bool v;
} call_ow_syncJackInPairTableFromOverworld_result;
/* generated wrapper: ow_syncJackInPairTableFromOverworld calls its typed function sync_jack_in_pair_table directly (C values, no guest registers) */
static inline call_ow_syncJackInPairTableFromOverworld_result call_ow_syncJackInPairTableFromOverworld(void) {
    bool result = sync_jack_in_pair_table();
    return (call_ow_syncJackInPairTableFromOverworld_result){
        (u32)((u32)result) >= (u32)1u,
        ((((u32)((u32)result) ^ (u32)1u) & ((u32)((u32)result) ^ ((u32)((u32)result) - (u32)1u))) >> 31) != 0};
}

enum {
    STAGE_SYNC_JACK_IN_PAIRS = 7, /* stage value at which the Jack-In pair table is synced */
};

/* The carry and overflow flags left for the caller. */

/* If the stage byte at eS200BC50 asks for it, sync the Jack-In pair table from
 * the overworld. The flags come from the sync when it runs, else from the
 * comparison of the stage. */
JackInSyncFlags sync_jack_in_pairs_if_stage_matches(void) {
    u8 stage = eS200BC50.LinkStep;
    JackInSyncFlags flags;

    if (stage == STAGE_SYNC_JACK_IN_PAIRS) {
        call_ow_syncJackInPairTableFromOverworld_result sync = call_ow_syncJackInPairTableFromOverworld();
        flags.carry = sync.c;
        flags.overflow = sync.v;
    } else {
        flags.carry = stage >= STAGE_SYNC_JACK_IN_PAIRS;
        flags.overflow = false; /* a byte minus a small stage number cannot overflow */
    }
    return flags;
}

/* ow_syncJackInPairTableIfByteIs7_803CB78(void) -> c, v */
Next ow_syncJackInPairTableIfByteIs7_803CB78(void) {
    JackInSyncFlags flags = sync_jack_in_pairs_if_stage_matches();

    cpu.c = flags.carry;
    cpu.v = flags.overflow;
    RETURN_TO_CALLER();
}

/* ── t1_setMainState1cWithArg ── */
enum {
    STATE_BLOCK_SIZE = 8,           /* bytes of state data cleared before the request */
    MAIN_STATE_DEFERRED_CALL = 0x1C /* main jumptable state that uses the saved argument */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_t1_setMainState1cWithArg(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Reset the state data, save the argument, and switch to the deferred-call main state.
 * Returns the new state and hands back the address of the main state index. */
u32 set_main_state_1c_with_arg(u32 argument, u32 *state_index_ptr) {
    u8 *main_state_index;

    call_ZeroFillByWord_t1_setMainState1cWithArg(A_byte_2008978, STATE_BLOCK_SIZE);
    dword_200897C = argument;

    main_state_index = eToolkit.MainJumptableIndexPtr;
    *state_index_ptr = (uintptr_t)main_state_index;
    *main_state_index = MAIN_STATE_DEFERRED_CALL;
    return MAIN_STATE_DEFERRED_CALL;
}

Next t1_setMainState1cWithArg(void) {
    u32 state_index_ptr;
    set_main_state_1c_with_arg(R0, &state_index_ptr);
    RETURN_TO_CALLER();
}
