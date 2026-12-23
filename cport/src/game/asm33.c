/*
 * asm33.c: readable functions of bn6f asm33.s, up to 0x081263D0, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_8123198 ── */
/* Halfword counter at word_200DCF0 (no game-side name yet). Adds delta to it,
 * storing the low 16 bits. Returns the old value and the full 32-bit sum,
 * plus the counter's address, which the adapter needs for r2. */
typedef struct {
    u32 old_value;
    u32 sum;
    u32 counter_addr;
} CounterAdd;

static CounterAdd add_to_counter_200DCF0(u32 delta) {
    CounterAdd result;
    result.counter_addr = A_word_200DCF0;
    result.old_value = LD16(result.counter_addr);
    result.sum = result.old_value + delta;   /* 32-bit sum, as ADDS leaves it in r1 */
    ST16(result.counter_addr, result.sum);   /* strh keeps only the low halfword */
    return result;
}

/* sub_8123198(r0 = delta) -> r1 = sum, r2 = counter address; sets NZCV from old + delta */
Next sub_8123198(void) {
    CounterAdd result = add_to_counter_200DCF0(R0);
    R1 = result.sum;
    R2 = result.counter_addr;
    SET_FLAGS_ADD(result.old_value, R0);
    RETURN_TO_CALLER();
}

/* ── sub_81231A4 ── */
/* Halfword counter at word_200DCF0 + 2 (a running total). Adds delta to it and returns both
 * the old value and the new sum; the 16-bit store keeps the low half, as strh does. */
typedef struct {
    u32 old_value;
    u32 sum;
} CounterAdd_sub_81231A4;

static CounterAdd_sub_81231A4 add_to_word_200DCF0_counter(u32 delta) {
    CounterAdd_sub_81231A4 result;
    result.old_value = word_200DCF0[1];
    result.sum = result.old_value + delta;
    word_200DCF0[1] = result.sum;
    return result;
}

/* sub_81231A4(r0 = delta) -> r1 = new sum, r2 = word_200DCF0 address; flags from the add */
Next sub_81231A4(void) {
    CounterAdd_sub_81231A4 result = add_to_word_200DCF0_counter(R0);
    R1 = result.sum;
    R2 = A_word_200DCF0;
    SET_FLAGS_ADD(result.old_value, R0);
    RETURN_TO_CALLER();
}

/* ── sub_81231B0 ── */
/* Adds delta to the 16-bit counter at A_word_200DCF0 + 4 (the stored value keeps only the low 16 bits).
 * Returns the full 32-bit sum, the old counter value (for the ADDS flags), and the counter's address. */
typedef struct {
    u32 counter_addr;
    u32 old_value;
    u32 sum;
} CounterAddResult;

static CounterAddResult add_to_word_200DCF0_counter_sub_81231B0(u32 delta) {
    CounterAddResult result;
    result.counter_addr = A_word_200DCF0;
    result.old_value = LD16(result.counter_addr + 4);
    result.sum = result.old_value + delta;
    ST16(result.counter_addr + 4, result.sum);
    return result;
}

/* sub_81231B0(r0 = delta) -> r1 = new 32-bit sum, r2 = counter address; flags from the ADDS */
Next sub_81231B0(void) {
    CounterAddResult result = add_to_word_200DCF0_counter_sub_81231B0(R0);
    R1 = result.sum;
    R2 = result.counter_addr;
    SET_FLAGS_ADD(result.old_value, R0);
    RETURN_TO_CALLER();
}

/* ── sub_81231BC ── */
/* Add a signed delta to the 16-bit value at offset 6 of the block at word_200DCF0.
 * Returns the block base, the old halfword, and the full 32-bit sum (the flags come from that sum). */
typedef struct {
    u32 base;
    u32 old_value;
    u32 sum;
} CounterAdd_sub_81231BC;

static CounterAdd_sub_81231BC add_to_counter_6(u32 delta) {
    CounterAdd_sub_81231BC result;
    result.base = A_word_200DCF0;
    result.old_value = LD16(result.base + 6);
    result.sum = result.old_value + delta;
    ST16(result.base + 6, result.sum);
    return result;
}

/* sub_81231BC(r0 = delta) -> r1 = sum, r2 = block base; flags from the add */
Next sub_81231BC(void) {
    u32 delta = R0;
    CounterAdd_sub_81231BC result = add_to_counter_6(delta);
    R1 = result.sum;
    R2 = result.base;
    SET_FLAGS_ADD(result.old_value, delta);
    RETURN_TO_CALLER();
}

/* ── timerAccumulate ── */
/* Result of timerAccumulate: the timer value before and after the add. */
typedef struct {
    u32 old;
    u32 sum;
} TimerSum;

/* Add delta to the 16-bit timer counter at word_200DCF0 + 8 (stored as a halfword).
 * Returns the previous value and the full 32-bit sum; the flags come from that sum. */
static TimerSum timer_accumulate(u32 delta) {
    u16 *timer_addr = &word_200DCF0[4];
    TimerSum result;

    result.old = *timer_addr;
    result.sum = result.old + delta;
    *timer_addr = result.sum;
    return result;
}

/* timerAccumulate: r0 = delta -> r1 = 32-bit sum, r2 = timer block address, flags from ADDS. */
Next timerAccumulate(void) {
    TimerSum t = timer_accumulate(R0);
    R1 = t.sum;
    R2 = A_word_200DCF0;
    SET_FLAGS_ADD(t.old, R0);
    RETURN_TO_CALLER();
}

/* ── sub_81231D4 ── */
/* Counter at word_200DCF0 + 0xA. The original keeps only the low halfword when storing. */
#define WORD_200DCF0_COUNTER_OFFSET 0xA

/* Result of adding a delta to the halfword counter.
 * sum: the full 32-bit sum (the stored value is its low halfword);
 * old_value: the halfword before the add. */
typedef struct {
    u32 sum;
    u32 old_value;
} CounterAddResult_sub_81231D4;

/* Adds delta to the halfword counter at word_200DCF0 + 0xA and stores it back. */
static CounterAddResult_sub_81231D4 add_to_word_200DCF0_counter_sub_81231D4(u32 delta) {
    u16 *counter_addr = &word_200DCF0[5];
    u32 old_value = *counter_addr;
    u32 sum = old_value + delta;

    *counter_addr = sum;

    CounterAddResult_sub_81231D4 result;
    result.sum = sum;
    result.old_value = old_value;
    return result;
}

/* sub_81231D4(r0 = delta) -> r1 = new counter value, r2 = &word_200DCF0; flags from ADDS */
Next sub_81231D4(void) {
    CounterAddResult_sub_81231D4 result = add_to_word_200DCF0_counter_sub_81231D4(R0);
    R1 = result.sum;
    R2 = A_word_200DCF0;
    SET_FLAGS_ADD(result.old_value, R0);
    RETURN_TO_CALLER();
}

/* ── sub_81231E0 ── */
/* Store 1 as a halfword at word_200DCF0 + 0xC (the flag is set).
 * Returns the base address of word_200DCF0 (the original leaves it in r2). */
static u32 set_flag_word_200DCF0(void) {
    u16 *base = word_200DCF0;
    base[6] = 1;
    return (u32)(uintptr_t)base;
}

/* sub_81231E0(lr) -> nz, r1 = 1, r2 = &word_200DCF0 */
Next sub_81231E0(void) {
    R2 = set_flag_word_200DCF0();
    R1 = 1;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── sub_81231E8 ── */
/* Sets the halfword at word_200DCF0+0xE to 1 (a flag in the shared state block).
 * Returns 1, the value the original leaves in r1. */
static u32 set_state_flag_e(void) {
    word_200DCF0[7] = 1;
    return 1;
}

/* sub_81231E8: sets the flag, then returns r1 = 1 and r2 = &word_200DCF0 with flags from r1. */
Next sub_81231E8(void) {
    R1 = set_state_flag_e();
    R2 = A_word_200DCF0;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── sub_81231F0 ── */
/* Set the halfword at +0x10 of word_200DCF0 to 1. The original leaves r1 = 1 and
 * r2 = &word_200DCF0 behind, and its MOV sets N/Z from the value 1. */
static u32 set_word_200DCF0_halfword_flag(void) {
    word_200DCF0[8] = 1;
    return 1;
}

/* sub_81231F0(lr) -> r1, r2, nz */
Next sub_81231F0(void) {
    R1 = set_word_200DCF0_halfword_flag();
    R2 = A_word_200DCF0;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── sub_81231F8 ── */
/* Sets the halfword at word_200DCF0 + 0x12 to 1.
 * Returns the value written (r1) and the block address (r2). */
typedef struct {
    u32 r1;
    u32 r2;
} SetBlockFlagResult;

static SetBlockFlagResult set_block_flag_halfword(void) {
    u16 *block = word_200DCF0;
    block[9] = 1;
    SetBlockFlagResult result = { 1, (u32)(uintptr_t)block };
    return result;
}

/* sub_81231F8: sets the flag halfword and leaves r1 = 1, r2 = block address; flags from r1. */
Next sub_81231F8(void) {
    SetBlockFlagResult result = set_block_flag_halfword();
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── sub_8123200 ── */
/* Sets the halfword at word_200DCF0 + 0x14 to 1 and returns the base address,
 * which the original leaves in r2. */
#define WORD_200DCF0_FLAG_OFFSET 0x14

static u32 set_word_200DCF0_flag(void) {
    u16 *base = word_200DCF0;
    base[10] = 1;
    return (u32)(uintptr_t)base;
}

/* sub_8123200(lr) -> r1 = 1, r2 = &word_200DCF0, flags from r1 */
Next sub_8123200(void) {
    R2 = set_word_200DCF0_flag();
    R1 = 1;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── pet_applyNaviStatUpdates ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_applyNaviStatUpdates(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_pet_applyNaviStatUpdates(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsHword_pet_applyNaviStatUpdates(u32 navi, u32 field_offset, u32 value) {
    set_cur_pet_navi_stats_hword(navi, field_offset, value);
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_applyNaviStatUpdates(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

typedef struct { u32 r2, r3; } call_SetCurPETNaviStatsByte_result;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result call_SetCurPETNaviStatsByte(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result){ R2, R3 };
}

/* Adds the pending bonus at A_word_200DCF0 + bonus_offset to a navi stat byte,
 * clamps the sum to cap (signed compare, as the original's ble does), and writes it back.
 * Order matches the original: read stat, read bonus, clamp, write. */
static void add_capped_navi_stat(u32 navi, u32 stat_id, u32 bonus_offset, s32 cap) {
    u32 current = call_GetCurPETNaviStatsByte_pet_applyNaviStatUpdates(navi, stat_id);
    u32 total = (u32)word_200DCF0[bonus_offset / sizeof(*word_200DCF0)] + current;
    if ((s32)total > cap)
        total = (u32)cap;
    call_SetCurPETNaviStatsByte(navi, stat_id, total);
}

/* Applies the pending stat bonuses to the current PET navi.
 * Returns the r2 value the original leaves behind: 0 when the last bonus flag is clear,
 * otherwise the r2 returned by the final SetCurPETNaviStatsByte call. */
static u32 apply_navi_stat_updates(void) {
    u32 navi = call_GetCurPETNavi_pet_applyNaviStatUpdates();

    /* Hword stat 0x42 takes its bonus uncapped. */
    u32 hword_current = call_GetCurPETNaviStatsHword_pet_applyNaviStatUpdates(navi, 0x42);
    u32 hword_total = (u32)word_200DCF0[0] + hword_current;
    call_SetCurPETNaviStatsHword_pet_applyNaviStatUpdates(navi, 0x42, hword_total);

    /* Byte stats: (stat id, bonus offset, cap). */
    add_capped_navi_stat(navi, 1,   0x2, 4);
    add_capped_navi_stat(navi, 2,   0x8, 4);
    add_capped_navi_stat(navi, 3,   0xA, 4);
    add_capped_navi_stat(navi, 0xB, 0x4, 10);
    add_capped_navi_stat(navi, 0xA, 0x6, 8);

    /* Flag-gated grants: a nonzero bonus halfword grants the listed stat value. */
    if (word_200DCFC != 0)
        call_SetCurPETNaviStatsByte(navi, 7, 0x30);
    if (word_200DCFE != 0)
        call_SetCurPETNaviStatsByte(navi, 0x1C, 1);
    if (word_200DD00 != 0)
        call_SetCurPETNaviStatsByte(navi, 0x1B, 1);
    if (word_200DD02 != 0)
        call_SetCurPETNaviStatsByte(navi, 0x23, 1);

    /* The original's last instruction leaves r2 as the halfword just tested (0) when clear,
     * or as the callee's r2 when the final grant runs. */
    if (word_200DD04 != 0)
        return call_SetCurPETNaviStatsByte(navi, 7, 0x34).r2;
    return 0;
}

/* pet_applyNaviStatUpdates: 08123208-08123300 THUMB */
Next pet_applyNaviStatUpdates(void) {
    R2 = apply_navi_stat_updates();
    RETURN_TO_CALLER();
}

/* ── battle_loadTileGridByNavi_8123300 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool pet_navi_active(Toolkit *toolkit);
/* generated wrapper: isPetNaviPresent_8123360 calls its typed function pet_navi_active directly (C values, no guest registers) */
static inline u32 call_sub_8123360(void) {
    return pet_navi_active(G(Toolkit, A_eToolkit));
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyHalfwords calls its typed function copy_halfwords_CopyHalfwords directly (C values, no guest registers) */
static inline void call_CopyHalfwords(u32 src, u32 dest, u32 size) {
    copy_halfwords_CopyHalfwords(src, dest, size);
}

typedef struct { u32 r1, r2, r3; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R1, R2, R3 };
}

/* Decompress the LZ77 stream referenced by the selected entry of bank_table into out_buf,
 * then copy (header_word >> 8) - 4 halfwords of payload data from out_buf+4 into dest_buf
 * using the widest legal copy unit. The bank index is 0x30 by default, or (pet_navi*4)
 * when isPetNaviPresent_8123360 returns non-zero. */
void decompress_navi_graphic(u32 bank_table, u8 *dest_buf, u32 *out_buf) {
    u32 bank_index;
    u32 lz_src;
    u32 header_word;
    u32 halfword_count;

    if (call_sub_8123360() != 0)
        bank_index = call_GetCurPETNavi() << 2;
    else
        bank_index = 0x30;

    /* Decompress bank_table[bank_index] -> out_buf. */
    lz_src = LD32(bank_table + bank_index);
    call_SWI_LZ77UnCompReadNormalWrite8bit(lz_src, (u32)(uintptr_t)out_buf);

    /* LZ77 header: top 24 bits are the payload length in bytes. Subtract the 4-byte
     * header itself to get the post-header payload size in bytes. */
    header_word = *out_buf;
    halfword_count = (header_word >> 8) - 4;

    /* Dispatch on the low bits so the widest legal copy can be used. The original
     * tests 1, then 3, then 0x1F: bit 0 set => CopyBytes, bit 1 set => CopyHalfwords,
     * bits 0-4 set => CopyWords, else CopyByEightWords. */
    if (halfword_count & 1u) {
        call_CopyBytes(G(u8, (u32)(uintptr_t)out_buf + 4), dest_buf, halfword_count);
    } else if (halfword_count & 2u) {
        call_CopyHalfwords((u32)(uintptr_t)out_buf + 4, (u32)(uintptr_t)dest_buf, halfword_count);
    } else if (halfword_count & 0x1Fu) {
        call_CopyWords((u32)(uintptr_t)out_buf + 4, (u32)(uintptr_t)dest_buf, halfword_count);
    } else {
        call_CopyByEightWords((u32)(uintptr_t)out_buf + 4, (u32)(uintptr_t)dest_buf, halfword_count);
    }
}

/* battle_loadTileGridByNavi_8123300(r0 = bank_table, r1 = dest_buf, r2 = out_buf)
 * Loads/decompresses the current Navi's tile graphic into dest_buf. r1 and r2 are
 * preserved across every callee, so they pass through unchanged. r4 and r7 are also
 * preserved (r4 never appears in the body; r7 is a scratch the inner code restores
 * from the stack). */
Next battle_loadTileGridByNavi_8123300(void) {
    u32 dest_buf = R1;
    u32 out_buf  = R2;

    decompress_navi_graphic(R0, G(u8, dest_buf), G(u32, out_buf));

    /* Forward the preserved values back to the caller. */
    R1 = dest_buf;
    R2 = out_buf;
    RETURN_TO_CALLER();
}

/* ── isPetNaviPresent_8123360 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_8123360(void) {
    return read_cur_pet_navi().navi;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Event flags tested by the PET navi check (movflag operands: group, index). */
#define EVENT_172A_GROUP            0x17
#define EVENT_172A_INDEX            0x2A
#define EVENT_PET_NAVI_ACTIVE_GROUP 0x17
#define EVENT_PET_NAVI_ACTIVE_INDEX 0x1D

/* True when the PET navi should be treated as active.
 * EVENT_172A set (with no current PET navi) suppresses it.
 * Map groups 0x80 and up always count as active.
 * Otherwise it depends on EVENT_PET_NAVI_ACTIVE. */
bool pet_navi_active(Toolkit *toolkit) {
    if (call_GetCurPETNavi_sub_8123360() == 0) {
        if (!call_TestEventFlagFromImmediate(EVENT_172A_GROUP, EVENT_172A_INDEX))
            return false;
    }

    GameState *gameState = toolkit->GameStatePtr;
    if (gameState->MapGroup >= MAP_GROUP_REAL_WORLD_START)
        return true;

    return !call_TestEventFlagFromImmediate(EVENT_PET_NAVI_ACTIVE_GROUP,
                                            EVENT_PET_NAVI_ACTIVE_INDEX);
}

/* isPetNaviPresent_8123360(r10 = toolkit) -> r0 (bool).
 * r4 is saved and restored by the original's push/pop, so it is not written here. */
Next isPetNaviPresent_8123360(void) {
    R0 = pet_navi_active(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── submenu_restoreSnapshot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c; } call_CopyWords_result_submenu_restoreSnapshot;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_submenu_restoreSnapshot call_CopyWords_submenu_restoreSnapshot(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_submenu_restoreSnapshot){ R1, R2, R3, CARRY_FLAG() };
}

#define SUBMENU_SNAPSHOT_SIZE        0x80
#define SUBMENU_RESTORED_JO_01       0x10
#define MAIN_JUMPTABLE_AFTER_RESTORE 0x28

/* Restore the submenu state from its saved snapshot, restart its state bytes and
 * switch the main jumptable. Returns the carry left by the copy. */
bool restore_submenu_snapshot(void) {
    call_CopyWords_result_submenu_restoreSnapshot copy =
        call_CopyWords_submenu_restoreSnapshot(A_unk_2037780, A_sSubmenu, SUBMENU_SNAPSHOT_SIZE);

    sSubmenu.idx_00 = 0;
    sSubmenu.JumpOffset01 = SUBMENU_RESTORED_JO_01;    /* sSubmenu.jo_01 */
    sSubmenu.JumpOffset02 = 0;                         /* sSubmenu.unk_02 */

    u8 *main_index_ptr = G(u8, eToolkit.MainJumptableIndexPtr);
    ST8((u32)(uintptr_t)main_index_ptr, MAIN_JUMPTABLE_AFTER_RESTORE);

    return copy.c;
}

/* submenu_restoreSnapshot() -> r0 = new jumptable index; r1-r3 are as CopyWords leaves them.
 * Flags: N and Z clear, C from the copy, V clear. */
Next submenu_restoreSnapshot(void) {
    u32 carry_addend = 0u - (u32)restore_submenu_snapshot();   /* 0xFFFFFFFF carries, 0 does not */
    R0 = MAIN_JUMPTABLE_AFTER_RESTORE;
    SET_FLAGS_ADD(R0 - carry_addend, carry_addend);
    RETURN_TO_CALLER();
}

/* ── HandleChipFolderMenu8123434 ── */
/* HandleChipFolderMenu8123434: 08123434-0812345C THUMB, bn6f asm33.s:390
 *   inputs:  r2 r4 r5 r6 r7 r10 lr
 *   outputs: r5 r8 r9 r10 r11 r12
 *   clobbers (unused by callers): nz c v r0 r1 r2 r3 r4 r6 r7 lr
 *   preserved: -
 */

/* Offset of the state byte in the chip-folder menu work area (r5).
 * NOTE: the stored value is a *byte offset* into the five-entry handler
 * table at off_8123448 -- the original indexes it with an unshifted
 * "ldr r0,[r0,r1]", so the stored states are 0, 4, 8, 12, 16 and the
 * handler index is state / 4, not state itself. */
#define oFolderMenu_State 1

/* Each handler table entry is one word wide. */
#define FOLDER_MENU_TABLE_STRIDE 4

/* register form: calls chipFolder_screenInit_812345C outside this file, which has no typed C interface yet */
static void folder_menu_state0(u32 state) {
    R0 = 0x0812345D; /* chipFolder_screenInit_812345C+1: the raw bx r0 target the original passes */
    R1 = state;
    GUEST_CALL(chipFolder_screenInit_812345C);
}

/* register form: calls battleObject_runUpdateHandlerByType_8123514 outside this file, which has no typed C interface yet */
static void folder_menu_state1(u32 state) {
    R0 = 0x08123515; /* battleObject_runUpdateHandlerByType_8123514+1 */
    R1 = state;
    GUEST_CALL(battleObject_runUpdateHandlerByType_8123514);
}

/* register form: calls pet_menu_runFrame_81237BC outside this file, which has no typed C interface yet */
static void folder_menu_state2(u32 state) {
    R0 = 0x081237BD; /* pet_menu_runFrame_81237BC+1 */
    R1 = state;
    GUEST_CALL(pet_menu_runFrame_81237BC);
}

/* register form: calls chipFolder_init_812349C outside this file, which has no typed C interface yet */
static void folder_menu_state3(u32 state) {
    R0 = 0x0812349D; /* chipFolder_init_812349C+1 */
    R1 = state;
    GUEST_CALL(chipFolder_init_812349C);
}

/* register form: calls chipFolder_onEnter outside this file, which has no typed C interface yet */
static void folder_menu_state4(u32 state) {
    R0 = 0x081234DD; /* chipFolder_onEnter+1 */
    R1 = state;
    GUEST_CALL(chipFolder_onEnter);
}

/* The chip-folder menu is a five-state machine: the state byte of the work
 * area in r5 selects one of five handlers via the jump table at off_8123448.
 * The chosen handler is entered exactly as the original's "mov lr,pc; bx r0"
 * leaves things: r0 = the handler's own table entry, r1 = the raw state byte.
 * The other live context (r2, r4, r6, r7, r10) rides through the guest
 * registers, and the handler's results (r5, r8-r12) are likewise left in the
 * guest registers by GUEST_CALL, so nothing needs to be passed back up here. */
static void handle_chip_folder_menu(SubMenu *menu) {
    u32 state = menu->JumpOffset01;

    /* The state byte holds handler_index * 4 (see oFolderMenu_State). */
    switch (state / FOLDER_MENU_TABLE_STRIDE) {
    case 0: folder_menu_state0(state); break;
    case 1: folder_menu_state1(state); break;
    case 2: folder_menu_state2(state); break;
    case 3: folder_menu_state3(state); break;
    case 4: folder_menu_state4(state); break;
    }
}

/* HandleChipFolderMenu8123434(r5 = chip-folder menu work area)
 * -> r5, r8-r12, as written by the selected state handler. */
Next HandleChipFolderMenu8123434(void) {
    handle_chip_folder_menu(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chipFolder_screenInit_812345C ── */
/*
 * chipFolder_screenInit_812345C — one-time setup of the chip folder screen.
 *
 * Everything here is calls into other modules (screen state, graphics,
 * text engine, sprite/window registration), so the whole body is a
 * register-form call chain. The final state of r0-r7, lr and the flags
 * is whatever the last callee (chipFolder_initEntryList) leaves behind; r5/r6 and
 * everything else not set up here is preserved by the callees.
 */

/* register form: calls chipFolder_initVramAndState_81237E0 outside this file, which has no typed C interface yet */
static void call_sub_81237E0(u32 arg) {
    R0 = arg;
    GUEST_CALL(chipFolder_initVramAndState_81237E0);
}

/* register form: calls chipFolder_initGfx_812386C outside this file, which has no typed C interface yet */
static void call_chipFolder_initGfx_812386C(void) {
    GUEST_CALL(chipFolder_initGfx_812386C);
}

/* register form: calls battle_resetEStructRecords_8046664 outside this file, which has no typed C interface yet */
static void call_sub_8046664(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
}

/* register form: calls battle_spawnEStructRecordsFromTable_80465A0 outside this file, which has no typed C interface yet */
static void call_sub_80465A0_sub_812345C(u32 table) {   /* table: guest address of byte_8123400 */
    R0 = table;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
}

/* register form: calls refreshChipUseStats_8123A80 outside this file, which has no typed C interface yet */
static void call_sub_8123A80(void) {
    GUEST_CALL(refreshChipUseStats_8123A80);
}

/* register form: calls drawBattleBackground_8123AB8 outside this file, which has no typed C interface yet */
static void call_sub_8123AB8(void) {
    GUEST_CALL(drawBattleBackground_8123AB8);
}

/* register form: calls battleObject_handleMoveAlignment_81352A0 outside this file, which has no typed C interface yet */
static void call_sub_81352A0(u32 dst, u32 src, u32 x, u32 y, u32 param) {
    R0 = dst;
    R1 = src;
    R2 = x;
    R3 = y;
    R4 = param;
    GUEST_CALL(battleObject_handleMoveAlignment_81352A0);
}

/* register form: calls battle_setupPETNavis_8135314 outside this file, which has no typed C interface yet */
static void call_sub_8135314(u32 dst, u32 src, u32 x, u32 y, u32 table) {
    R0 = dst;
    R1 = src;
    R2 = x;
    R3 = y;
    R4 = table;
    GUEST_CALL(battle_setupPETNavis_8135314);
}

/* register form: calls chipFolder_initEntryList outside this file, which has no typed C interface yet */
static void call_sub_8123D24(void) {
    GUEST_CALL(chipFolder_initEntryList);
}

/* Bring up the chip folder screen: reset the screen state, load the folder
 * graphics and text engine, register the two on-screen windows at (0x9D, 0x48),
 * then run the screen's own setup routine. */
static void chip_folder_screen_init(void) {
    call_sub_81237E0(1);                                    /* enter screen state */
    call_chipFolder_initGfx_812386C();                      /* load folder graphics */
    call_sub_8046664();                                     /* reset text engine */
    call_sub_80465A0_sub_812345C(A_byte_8123400);                       /* install text/font table */
    call_sub_8123A80();
    call_sub_8123AB8();
    call_sub_81352A0(A_unk_201D220, A_byte_81233D8, 0x9D, 0x48, 4);
    call_sub_8135314(A_unk_201D220, A_off_81234FC, 0x9D, 0x48, A_byte_8123508);
    call_sub_8123D24();                                     /* screen-specific setup */
}

/* chipFolder_screenInit_812345C() -> r0-r7, lr, nz/c/v all as left by chipFolder_initEntryList */
Next chipFolder_screenInit_812345C(void) {
    chip_folder_screen_init();
    RETURN_TO_CALLER();
}

/* ── chipFolder_init_812349C ── */
/* register form: calls chipFolder_initVramAndState_81237E0 outside this file, which has no typed C interface yet */
static void call_sub_81237E0_sub_812349C(void) {
    R0 = 0;
    GUEST_CALL(chipFolder_initVramAndState_81237E0);
}

/* register form: calls chipFolder_initGfx_812386C outside this file, which has no typed C interface yet */
static void call_chipFolder_initGfx_812386C_sub_812349C(void) {
    GUEST_CALL(chipFolder_initGfx_812386C);
}

/* register form: calls battle_resetEStructRecords_8046664 outside this file, which has no typed C interface yet */
static void call_sub_8046664_sub_812349C(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
}

/* register form: calls battle_spawnEStructRecordsFromTable_80465A0 outside this file, which has no typed C interface yet */
static void call_sub_80465A0_sub_812349C(u32 a1) {
    R0 = a1;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
}

/* register form: calls refreshChipUseStats_8123A80 outside this file, which has no typed C interface yet */
static void call_sub_8123A80_sub_812349C(void) {
    GUEST_CALL(refreshChipUseStats_8123A80);
}

/* register form: calls drawBattleBackground_8123AB8 outside this file, which has no typed C interface yet */
static void call_sub_8123AB8_sub_812349C(void) {
    GUEST_CALL(drawBattleBackground_8123AB8);
}

/* register form: calls battleObject_handleMoveAlignment_81352A0 outside this file, which has no typed C interface yet */
static void call_sub_81352A0_sub_812349C(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R0 = a1; R1 = a2; R2 = a3; R3 = a4; R4 = a5;
    GUEST_CALL(battleObject_handleMoveAlignment_81352A0);
}

/* register form: calls battle_setupPETNavis_8135314 outside this file, which has no typed C interface yet */
static void call_sub_8135314_sub_812349C(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R0 = a1; R1 = a2; R2 = a3; R3 = a4; R4 = a5;
    GUEST_CALL(battle_setupPETNavis_8135314);
}

/* register form: calls chipFolder_initEntryList outside this file, which has no typed C interface yet */
static void call_sub_8123D24_sub_812349C(void) {
    GUEST_CALL(chipFolder_initEntryList);
}

/* Initialize the chip folder graphics: zero a flag, build the GFX, the chip
 * handler, the panel layout (two sub_8135xxx calls using the window-pane data
 * at unk_201D220), and finalize the screen setup. */
static void chip_folder_init_gfx(void) {
    call_sub_81237E0_sub_812349C();
    call_chipFolder_initGfx_812386C_sub_812349C();
    call_sub_8046664_sub_812349C();
    call_sub_80465A0_sub_812349C(A_byte_8123400);
    call_sub_8123A80_sub_812349C();
    call_sub_8123AB8_sub_812349C();
    call_sub_81352A0_sub_812349C(A_unk_201D220, A_byte_81233D8, 0x9D, 0x48, 4);
    call_sub_8135314_sub_812349C(A_unk_201D220, A_off_81234FC, 0x9D, 0x48, A_byte_8123508);
    call_sub_8123D24_sub_812349C();
}

Next chipFolder_init_812349C(void) {
    chip_folder_init_gfx();
    RETURN_TO_CALLER();
}

/* ── chipFolder_onEnter ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_chipFolder_init_812349C_result;
/* register form: generated wrapper: chipFolder_init_812349C has no typed C interface yet */
static inline call_chipFolder_init_812349C_result call_chipFolder_init_812349C(u32 r1, u32 r4, u32 r5, u32 r6) {
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(chipFolder_init_812349C);
    return (call_chipFolder_init_812349C_result){ R5 };
}

typedef struct { u32 r2; Rec_chip_folder_on_enter_folder *r5; u32 r6; } call_battle_spawnEStructVariantRecords_8123D54_result;
/* register form: generated wrapper: battle_spawnEStructVariantRecords_8123D54 has no typed C interface yet */
static inline call_battle_spawnEStructVariantRecords_8123D54_result call_battle_spawnEStructVariantRecords_8123D54(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructVariantRecords_8123D54);
    return (call_battle_spawnEStructVariantRecords_8123D54_result){ R2, G(Rec_chip_folder_on_enter_folder, R5), R6 };
}

/* chipFolder_onEnter: run the folder setup, spawn the default record variant,
 * then set the state byte at +2 of the folder object to 0x18.
 * Returns the folder object pointer that the spawn call left in r5. */
static u32 chip_folder_on_enter(u32 r1, u32 r4, u32 r5, u32 r6) {
    /* The init result in r5 is overwritten by the spawn call, so it is not used. */
    call_chipFolder_init_812349C(r1, r4, r5, r6);

    Rec_chip_folder_on_enter_folder *folder = call_battle_spawnEStructVariantRecords_8123D54(0).r5;
    folder->unk_02 = 0x18;
    return (u32)(uintptr_t)folder;
}

/* 081234DC: chipFolder_onEnter(r1, r4, r5, r6) -> r5 */
Next chipFolder_onEnter(void) {
    R5 = chip_folder_on_enter(R1, R4, R5, R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateHandlerByType_8123514 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_sfx_playChipUseSound_8123A50_result;
/* register form: generated wrapper: sfx_playChipUseSound_8123A50 has no typed C interface yet */
static inline call_sfx_playChipUseSound_8123A50_result call_sfx_playChipUseSound_8123A50(u32 r5) {
    R5 = r5;
    GUEST_CALL(sfx_playChipUseSound_8123A50);
    return (call_sfx_playChipUseSound_8123A50_result){ R5 };
}

typedef struct { Rec_draw_character_stat_block_menu *r5; } call_pet_menu_drawCharacterStatBlock_8123C98_result;
/* register form: generated wrapper: pet_menu_drawCharacterStatBlock_8123C98 has no typed C interface yet */
static inline call_pet_menu_drawCharacterStatBlock_8123C98_result call_pet_menu_drawCharacterStatBlock_8123C98(u32 r5) {
    R5 = r5;
    GUEST_CALL(pet_menu_drawCharacterStatBlock_8123C98);
    return (call_pet_menu_drawCharacterStatBlock_8123C98_result){ G(Rec_draw_character_stat_block_menu, R5) };
}

typedef struct { u32 r5; } call_pet_menu_drawStatusIcons_8123E58_result;
/* register form: generated wrapper: pet_menu_drawStatusIcons_8123E58 has no typed C interface yet */
static inline call_pet_menu_drawStatusIcons_8123E58_result call_pet_menu_drawStatusIcons_8123E58(u32 r5) {
    R5 = r5;
    GUEST_CALL(pet_menu_drawStatusIcons_8123E58);
    return (call_pet_menu_drawStatusIcons_8123E58_result){ R5 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_battleObject_runUpdateHandlerByType_8123514;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battleObject_runUpdateHandlerByType_8123514 call_entity_runAllUpdateHandlers_80465BC_battleObject_runUpdateHandlerByType_8123514(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battleObject_runUpdateHandlerByType_8123514){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_updateEStructSprites_80465F8_result_battleObject_runUpdateHandlerByType_8123514;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battleObject_runUpdateHandlerByType_8123514 call_battle_updateEStructSprites_80465F8_battleObject_runUpdateHandlerByType_8123514(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battleObject_runUpdateHandlerByType_8123514){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_runUpdateHandlerByType_8123514: runs the update handler picked by the
 * object's type byte, then the shared sprite and entity updates.
 * Input: r5 = battle object. The outputs are left by the last callee. */

/* Calls one update handler through its code address with r5 = object.
 * Returns the object pointer the handler left in r5; the rest of the update uses it.
 * register form: the handler takes and returns its object in r5, and the handler's
 * code address is only known at run time, so the call goes through GUEST_CALL_ADDR. */
static u32 call_object_handler(u32 object, u32 handler_addr) {
    R5 = object;
    GUEST_CALL_ADDR(handler_addr);
    return R5;
}

/* Runs the handler selected from the table by the object's byte 2. */
static u32 run_type_handler(SubMenu *object) {
    u32 handler_index = object->JumpOffset02;
    u32 handler_addr = off_812353C[handler_index / sizeof(*off_812353C)];
    return call_object_handler((uintptr_t)object, handler_addr);
}

/* Runs the type handler, then the chip-use sound, the pet menu draws,
 * and the two global sprite and entity updates. */
static void battle_object_update_by_type(u32 object) {
    object = run_type_handler(G(SubMenu, object));
    object = call_sfx_playChipUseSound_8123A50(object).r5;
    object = (u32)(uintptr_t)call_pet_menu_drawCharacterStatBlock_8123C98(object).r5;
    object = call_pet_menu_drawStatusIcons_8123E58(object).r5;
    call_entity_runAllUpdateHandlers_80465BC_battleObject_runUpdateHandlerByType_8123514();
    call_battle_updateEStructSprites_80465F8_battleObject_runUpdateHandlerByType_8123514();
}

Next battleObject_runUpdateHandlerByType_8123514(void) {
    battle_object_update_by_type(R5);
    RETURN_TO_CALLER();
}

/* ── battle_updateFrame_8123558 ── */
/* register form: calls battleObject_applyAIDataToAttackTable_8123BC0 outside this file, which has no typed C interface yet */
static void call_8123bc0(void) {
    GUEST_CALL(battleObject_applyAIDataToAttackTable_8123BC0);
}

/* register form: calls battleObject_runAttackTableApply_8123BE0 outside this file, which has no typed C interface yet */
static void call_8123be0(void) {
    GUEST_CALL(battleObject_runAttackTableApply_8123BE0);
}

/* register form: calls battleObject_runAITurnPhase_8123C00 outside this file, which has no typed C interface yet */
static void call_8123c00(void) {
    GUEST_CALL(battleObject_runAITurnPhase_8123C00);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet.
 * Returns r0 and reports whether Z was set (i.e. the beq would be taken). */
static u32 call_is_screen_fade_active_sub_8123558(bool *beq_taken) {
    GUEST_CALL(IsScreenFadeActive);
    *beq_taken = ZERO_FLAG();
    return R0;
}

/* Battle-object state phase that follows the screen fade. */
enum {
    BATTLE_PHASE_AFTER_FADE = 4,
};

typedef struct {
    u32 final_value;   /* value handed back to the caller */
    u32 nz_source;     /* value for SET_FLAGS_NZ: 0 → Z=1, non-zero → Z=0 */
} BattleUpdateResult;

/* Run three battle-update sub-routines; once the screen fade is no longer
 * active, set the battle object's state phase to BATTLE_PHASE_AFTER_FADE.
 * Returns the final value and the appropriate source for SET_FLAGS_NZ. */
static BattleUpdateResult battle_state_update(BattleState *battle) {
    call_8123bc0();
    call_8123be0();
    call_8123c00();

    bool fade_active;
    u32 fade_value = call_is_screen_fade_active_sub_8123558(&fade_active);

    if (fade_active) {
        /* Fade still running: leave the phase alone and pass on
         * IsScreenFadeActive's value and flags. */
        BattleUpdateResult res = { fade_value, 0 };
        return res;
    }

    /* Fade finished: advance the battle object to the post-fade phase. */
    battle->StatePhase = BATTLE_PHASE_AFTER_FADE;
    BattleUpdateResult res = { BATTLE_PHASE_AFTER_FADE, BATTLE_PHASE_AFTER_FADE };
    return res;
}

/* battle_updateFrame_8123558(battle object ptr in R5) -> R0, nz c v */
Next battle_updateFrame_8123558(void) {
    BattleUpdateResult res = battle_state_update(G(BattleState, R5));
    R0 = res.final_value;
    SET_FLAGS_NZ(res.nz_source);
    RETURN_TO_CALLER();
}

/* ── sub_8123574 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_battleObject_applyAIDataToAttackTable_8123BC0_result_sub_8123574;
/* register form: generated wrapper: battleObject_applyAIDataToAttackTable_8123BC0 has no typed C interface yet */
static inline call_battleObject_applyAIDataToAttackTable_8123BC0_result_sub_8123574 call_battleObject_applyAIDataToAttackTable_8123BC0_sub_8123574(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_applyAIDataToAttackTable_8123BC0);
    return (call_battleObject_applyAIDataToAttackTable_8123BC0_result_sub_8123574){ R5 };
}

typedef struct { u32 r5; } call_battleObject_runAttackTableApply_8123BE0_result_sub_8123574;
/* register form: generated wrapper: battleObject_runAttackTableApply_8123BE0 has no typed C interface yet */
static inline call_battleObject_runAttackTableApply_8123BE0_result_sub_8123574 call_battleObject_runAttackTableApply_8123BE0_sub_8123574(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_runAttackTableApply_8123BE0);
    return (call_battleObject_runAttackTableApply_8123BE0_result_sub_8123574){ R5 };
}

typedef struct { u32 r5; } call_battleObject_runAITurnPhase_8123C00_result_sub_8123574;
/* register form: generated wrapper: battleObject_runAITurnPhase_8123C00 has no typed C interface yet */
static inline call_battleObject_runAITurnPhase_8123C00_result_sub_8123574 call_battleObject_runAITurnPhase_8123C00_sub_8123574(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_runAITurnPhase_8123C00);
    return (call_battleObject_runAITurnPhase_8123C00_result_sub_8123574){ R5 };
}

typedef struct { u32 r5; } call_battleObject_refreshSlotForStatusIndex_8123D70_result;
/* register form: generated wrapper: battleObject_refreshSlotForStatusIndex_8123D70 has no typed C interface yet */
static inline call_battleObject_refreshSlotForStatusIndex_8123D70_result call_battleObject_refreshSlotForStatusIndex_8123D70(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_refreshSlotForStatusIndex_8123D70);
    return (call_battleObject_refreshSlotForStatusIndex_8123D70_result){ R5 };
}

typedef struct { u32 r2, r5; } call_sprite_startAnimNoShadow_811B314_result;
/* register form: generated wrapper: sprite_startAnimNoShadow_811B314 has no typed C interface yet */
static inline call_sprite_startAnimNoShadow_811B314_result call_sprite_startAnimNoShadow_811B314(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_startAnimNoShadow_811B314);
    return (call_sprite_startAnimNoShadow_811B314_result){ R2, R5 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_8123574(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

/* Set up the battle object's AI and attack data, start its animation, and
 * advance it to state 0xC depending on the screen fade check.
 * Returns r5 (the object) as the last callee leaves it. */
static u32 setup_ai_attack_state(u32 object, u32 aiData) {
    ST16(object + 0x20, 2);

    object = call_battleObject_applyAIDataToAttackTable_8123BC0_sub_8123574(object, aiData).r5;
    object = call_battleObject_runAttackTableApply_8123BE0_sub_8123574(object).r5;
    object = call_battleObject_runAITurnPhase_8123C00_sub_8123574(object).r5;
    object = call_battleObject_refreshSlotForStatusIndex_8123D70(object).r5;
    object = call_sprite_startAnimNoShadow_811B314(1, 3).r5;

    /* Change state only if IsScreenFadeActive returns with Z clear. */
    if (!call_IsScreenFadeActive_sub_8123574()) {
        ST8(object + 2, 0xC); /* next state */
        ST8(object + 3, 0);   /* restart its sub-state */
    }
    return object;
}

/* sub_8123574(r5 = battle object, r6 = AI data) -> r5 */
Next sub_8123574(void) {
    R5 = setup_ai_attack_state(R5, R6);
    RETURN_TO_CALLER();
}

/* ── battle_handleChipUseSubmenuInput_81235A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_submenu_ConfirmExitAndFade_811FB64_result;
/* register form: generated wrapper: submenu_ConfirmExitAndFade_811FB64 has no typed C interface yet */
static inline call_submenu_ConfirmExitAndFade_811FB64_result call_submenu_ConfirmExitAndFade_811FB64(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_ConfirmExitAndFade_811FB64);
    return (call_submenu_ConfirmExitAndFade_811FB64_result){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_handleChipUseSubmenuInput_81235A4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_handleChipUseSubmenuInput_81235A4 call_PlaySoundEffect_battle_handleChipUseSubmenuInput_81235A4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_handleChipUseSubmenuInput_81235A4){ R3, R4, R5, R6, R7, R10 };
}

u32 object_slot_flag_set(BattleObject *object);
/* generated wrapper: battle_isObjectSlotFlag20Set_8123E08 calls its typed function object_slot_flag_set directly (C values, no guest registers) */
static inline u32 call_sub_8123E08(BattleObject *object) {
    return object_slot_flag_set(object);
}

typedef struct { u32 r2, r5, r6; } call_sub_8123D54_result;
void spawn_records_from_selected_table(u32 selector);
/* register form: generated wrapper: battle_spawnEStructVariantRecords_8123D54 runs its typed function spawn_records_from_selected_table directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8123D54_result call_sub_8123D54(u32 r0) {
    R0 = r0;
    spawn_records_from_selected_table(R0);
    return (call_sub_8123D54_result){ R2, R5, R6 };
}

typedef struct { u32 r5; } call_sub_811B314_result;
/* register form: generated wrapper: sprite_startAnimNoShadow_811B314 has no typed C interface yet */
static inline call_sub_811B314_result call_sub_811B314(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_startAnimNoShadow_811B314);
    return (call_sub_811B314_result){ R5 };
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r12; } call_submenu_moveGridCursor_result;
/* register form: generated wrapper: submenu_moveGridCursor has no typed C interface yet */
static inline call_submenu_moveGridCursor_result call_submenu_moveGridCursor(u32 r0, u32 r1, u32 r2, u32 r3, SubMenu *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_moveGridCursor);
    return (call_submenu_moveGridCursor_result){ R0, R4, R5, R6, R7, R8, R9, R10, R12 };
}

typedef struct { u32 r0, r4; SubMenu *r5; u32 r6, r7, r10; } call_menu_moveCursorLeftRight_811FA0C_result;
void move_cursor_left_right(u32 flags, u32 stack_arg);
/* register form: generated wrapper: menu_moveCursorLeftRight_811FA0C runs its typed function move_cursor_left_right directly (the adapter's statements, no GUEST_CALL) */
static inline call_menu_moveCursorLeftRight_811FA0C_result call_menu_moveCursorLeftRight_811FA0C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, SubMenu *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    move_cursor_left_right(R2, R3);
    return (call_menu_moveCursorLeftRight_811FA0C_result){ R0, R4, G(SubMenu, R5), R6, R7, R10 };
}

typedef struct { SubMenu *r5; u32 r6, r7; } call_refreshChipUseStats_8123A80_result;
void refresh_chip_stats(SubMenu *me_addr);
/* register form: generated wrapper: refreshChipUseStats_8123A80 runs its typed function refresh_chip_stats directly (the adapter's statements, no GUEST_CALL) */
static inline call_refreshChipUseStats_8123A80_result call_refreshChipUseStats_8123A80(u32 r4, SubMenu *r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    refresh_chip_stats(G(SubMenu, R5));
    return (call_refreshChipUseStats_8123A80_result){ G(SubMenu, R5), R6, R7 };
}

typedef struct { BattleObject *r5; u32 r6, r7; } call_drawBattleBackground_8123AB8_result;
void draw_battle_background(SubMenu *battle_obj);
/* register form: generated wrapper: drawBattleBackground_8123AB8 runs its typed function draw_battle_background directly (the adapter's statements, no GUEST_CALL) */
static inline call_drawBattleBackground_8123AB8_result call_drawBattleBackground_8123AB8(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    draw_battle_background(G(SubMenu, R5));
    return (call_drawBattleBackground_8123AB8_result){ G(BattleObject, R5), R6, R7 };
}

typedef struct { u32 r5; } call_battleObject_applyAIDataToAttackTable_8123BC0_result;
/* register form: generated wrapper: battleObject_applyAIDataToAttackTable_8123BC0 has no typed C interface yet */
static inline call_battleObject_applyAIDataToAttackTable_8123BC0_result call_battleObject_applyAIDataToAttackTable_8123BC0(BattleObject *r5, u32 r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(battleObject_applyAIDataToAttackTable_8123BC0);
    return (call_battleObject_applyAIDataToAttackTable_8123BC0_result){ R5 };
}

typedef struct { u32 r5; } call_battleObject_runAttackTableApply_8123BE0_result;
/* register form: generated wrapper: battleObject_runAttackTableApply_8123BE0 has no typed C interface yet */
static inline call_battleObject_runAttackTableApply_8123BE0_result call_battleObject_runAttackTableApply_8123BE0(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_runAttackTableApply_8123BE0);
    return (call_battleObject_runAttackTableApply_8123BE0_result){ R5 };
}

typedef struct { u32 r5; } call_battleObject_runAITurnPhase_8123C00_result;
/* register form: generated wrapper: battleObject_runAITurnPhase_8123C00 has no typed C interface yet */
static inline call_battleObject_runAITurnPhase_8123C00_result call_battleObject_runAITurnPhase_8123C00(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_runAITurnPhase_8123C00);
    return (call_battleObject_runAITurnPhase_8123C00_result){ R5 };
}

/* Table at dword_8123640: per-cursor-row parameter for the grid move. */

/* Runs when A is not pressed: moves the grid cursor, then the left/right list cursor.
 * Returns the menu pointer (r5) as the original leaves it. */
static u32 handle_chip_use_cursor(u32 menu, Toolkit *toolkit) {
    /* Three timer fields are set to 0x1A. */
    ST16(menu + 0x1E, 0x1A);
    ST16(menu + 0x28, 0x1A);
    ST16(menu + 0x32, 0x1A);

    /* Grid cursor, moved with the held D-pad state. */
    u32 held = toolkit->JoypadPtr->LowSensitivityHeld;
    u32 cursorRow = LD8(menu + 0xC);
    u32 gridStep = dword_8123640[cursorRow];
    call_submenu_moveGridCursor_result grid =
        call_submenu_moveGridCursor(held, 1, 0, gridStep, G(SubMenu, menu));
    if (grid.r0 != 0)
        return grid.r5;               /* grid handled the input: skip the list cursor */

    /* List cursor (left/right), reading its inputs fresh from memory. */
    menu = grid.r5;
    u32 aux4 = grid.r4;               /* values the list-cursor callees pass along */
    u32 aux6 = grid.r6;
    u32 aux7 = grid.r7;

    u32 heldNow = toolkit->JoypadPtr->LowSensitivityHeld;
    S2001c04 *s2001c04 = toolkit->S2001c04_Ptr;
    u32 listParam = LD8((uintptr_t)s2001c04 + 5);
    call_menu_moveCursorLeftRight_811FA0C_result move =
        call_menu_moveCursorLeftRight_811FA0C(heldNow, listParam, 0, LD8(menu + 0xC),
                                              aux4, G(SubMenu, menu), aux6, aux7);
    menu = (u32)(uintptr_t)move.r5;
    aux4 = move.r4;
    aux6 = move.r6;
    aux7 = move.r7;

    u32 newCursor = move.r0;
    if (newCursor != LD8(menu + 0xC)) {
        ST8(menu + 0xC, newCursor);   /* cursor moved: refresh the chip-use stats */
        menu = (u32)(uintptr_t)call_refreshChipUseStats_8123A80(aux4, G(SubMenu, menu), aux6, aux7).r5;
    }
    return menu;
}

/* Draws the battle background and runs the battle-object AI and attack-table updates
 * that end every frame of this submenu. Returns the menu pointer (r5). */
static u32 finish_submenu_frame(u32 menu) {
    call_drawBattleBackground_8123AB8_result bg = call_drawBattleBackground_8123AB8(G(BattleObject, menu));
    BattleObject *current = G(BattleObject, call_battleObject_applyAIDataToAttackTable_8123BC0(bg.r5, bg.r6).r5);
    current = G(BattleObject, call_battleObject_runAttackTableApply_8123BE0(current).r5);
    return call_battleObject_runAITurnPhase_8123C00(current).r5;
}

/* Chip-use submenu input: START+B leaves with the exit fade, A confirms the chip,
 * otherwise the cursors move. Returns the menu pointer (r5). */
static u32 handle_chip_use_submenu_input(SubMenu *menu, u32 entryR2, Toolkit *toolkit) {
    /* START+B: fade out and play the exit sound. */
    if (!call_IsButtonPressed(JOYPAD_START | JOYPAD_B)) {
        call_submenu_ConfirmExitAndFade_811FB64_result fade =
            call_submenu_ConfirmExitAndFade_811FB64(8, entryR2, (u32)(uintptr_t)menu);
        menu = G(SubMenu, call_PlaySoundEffect_battle_handleChipUseSubmenuInput_81235A4(SOUND_EXIT_SUBMENU, fade.r2).r5);
        return finish_submenu_frame((u32)(uintptr_t)menu);
    }

    /* No A press: move the cursors. */
    if (call_IsButtonPressed(JOYPAD_A))
        return finish_submenu_frame(handle_chip_use_cursor((u32)(uintptr_t)menu, toolkit));

    /* A: confirm the selection and reset the menu state. */
    u32 e08 = call_sub_8123E08(G(BattleObject, menu));
    call_sub_8123D54_result d54 = call_sub_8123D54(e08);
    menu = G(SubMenu, d54.r5);
    menu = G(SubMenu, call_PlaySoundEffect_battle_handleChipUseSubmenuInput_81235A4(SOUND_MENU_SELECT, d54.r2).r5);
    menu = G(SubMenu, call_sub_811B314(1, 3).r5);
    menu->JumpOffset02 = 0x0C;
    menu->JumpOffset03 = 0;
    menu->CursorA = 0;
    return finish_submenu_frame((u32)(uintptr_t)menu);
}

/* sub_81235A4(r2 = entry r2, r5 = menu, r10 = toolkit) -> r5 */
Next battle_handleChipUseSubmenuInput_81235A4(void) {
    R5 = handle_chip_use_submenu_input(G(SubMenu, R5), R2, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── chatbox_resetIfFading_8123644 ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_query_screen_fade(u32 *out_fade_flag) {
    u32 result = screen_fade_active_flag();
    *out_fade_flag = result;
    return result == 1;
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_reset(void) {
    hide_chatbox_visible(&eToolkit);
}

enum {
    CHATBOX_FADE_RESET_STATE = 0x20
};

/* Hide the chatbox and reset the submenu state during a screen fade. */
static u32 clear_chatbox_during_fade(SubMenu *submenu) {
    u32 fade_flag;

    if (call_query_screen_fade(&fade_flag))
        return fade_flag;

    call_chatbox_reset();
    submenu->idx_00 = CHATBOX_FADE_RESET_STATE;
    submenu->JumpOffset01 = 0;
    submenu->JumpOffset02 = 0;
    return 0;
}

Next chatbox_resetIfFading_8123644(void) {
    R0 = clear_chatbox_during_fade(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812365C ── */
/* Menu-frame handler table: two Thumb code addresses (bit 0 set), indexed by a byte offset. */
#define PET_MENU_HANDLER_TABLE A_off_8123670

/* Call the handler at a code address. The table index arrives in r1 for the callee. */
static void call_menu_handler(u32 handler, u32 index) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Pick the menu-frame handler from the state byte at object+3 and run it. */
static void dispatch_menu_frame(SubMenu *object) {
    u32 index = object->JumpOffset03;
    u32 handler = LD32(PET_MENU_HANDLER_TABLE + index);
    call_menu_handler(handler, index);
}

/* sub_812365C(r5 = object) -> (r5, r8-r12 left by the menu handler) */
Next sub_812365C(void) {
    dispatch_menu_frame(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceStateIfSpriteFlagged_8123678 ── */
/* Object state written by the sprite-flag check: the object is advanced. */
enum { OBJECT_STATE_ADVANCED = 4 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { BattleObject *object; bool z, n; } call_sprite_testFrameParamsMaskC0_81190F8_result;
/* register form: generated wrapper: sprite_testFrameParamsMaskC0_81190F8 has no typed C interface yet */
static inline call_sprite_testFrameParamsMaskC0_81190F8_result call_sprite_testFrameParamsMaskC0_81190F8(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_testFrameParamsMaskC0_81190F8);
    return (call_sprite_testFrameParamsMaskC0_81190F8_result){ G(BattleObject, R5), ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { BattleObject *object; } call_sub_8123D70_result;
/* register form: generated wrapper: battleObject_refreshSlotForStatusIndex_8123D70 has no typed C interface yet */
static inline call_sub_8123D70_result call_sub_8123D70(BattleObject *object) {
    R5 = (u32)(uintptr_t)object;   /* guest address of the object */
    GUEST_CALL(battleObject_refreshSlotForStatusIndex_8123D70);
    return (call_sub_8123D70_result){ G(BattleObject, R5) };
}

/* battleObject_advanceStateIfSpriteFlagged_8123678: if the sprite test reports the object as not flagged,
 * return the object unchanged. Otherwise set the object's ListIndex byte to the advanced state
 * and return the object returned by battleObject_refreshSlotForStatusIndex_8123D70.
 * Returns the object. */
static BattleObject *run_sprite_if_flagged(void) {
    call_sprite_testFrameParamsMaskC0_81190F8_result test =
        call_sprite_testFrameParamsMaskC0_81190F8(0);

    if (test.z)
        return test.object;

    test.object->ListIndex = OBJECT_STATE_ADVANCED;
    return call_sub_8123D70(test.object).object;
}

/* battleObject_advanceStateIfSpriteFlagged_8123678(r5 r10 lr) -> r5 */
Next battleObject_advanceStateIfSpriteFlagged_8123678(void) {
    R5 = (u32)(uintptr_t)run_sprite_if_flagged();
    RETURN_TO_CALLER();
}

/* ── petNaviMenuFrame_812368C ── */
/* Sub-menu struct offsets (r5 points to this structure) */
#define oMenu_State         2
#define oMenu_NaviIndex     0xC
#define oMenu_PetSlot       0x14
#define oMenu_Cursor        0x20

/* PET navi stat byte index for the "send-to-PET" transition flag */
#define STAT_IDX_TRANSITION 0x2D

/* Menu state codes written to oMenu_State */
#define MSTATE_BACK        4
#define MSTATE_TRANSITION  0xC
#define MSTATE_CONFIRMED   0x10

/* Fade parameters for SetScreenFade */
#define FADE_TYPE          0xC
#define FADE_AMOUNT        0x10

/* Sound ID for navi send rejection */
#define SOUND_NAVI_REJECT  0x182u

/* Dialog IDs shown after successful send (upper nibble of navi status vs 2) */
#define DIALOG_NOT_READY   8
#define DIALOG_READY       9

/* Lookup table: mode 0 -> byte-table at 0x140C08, mode 1 -> byte-table at 0xC */
#define A_navi_state_tables  0x08123768u

/* register form: calls IsButtonPressed outside this file, which has no typed C interface yet */
static bool is_button_pressed(u32 button) {
    R0 = button;
    GUEST_CALL(IsButtonPressed);
    return !ZERO_FLAG();
}

/* register form: calls sprite_startAnimNoShadow_811B314 outside this file, which has no typed C interface yet */
static void call_811B314(u32 a0, u32 a1, u32 r4, SubMenu *r5, u32 r6, u32 r7, u32 r10) {
    R0 = a0; R1 = a1; R4 = r4; R5 = (u32)(uintptr_t)r5; R6 = r6; R7 = r7; R10 = r10;
    GUEST_CALL(sprite_startAnimNoShadow_811B314);
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_sub_812368C(u32 sound) {
    R0 = sound;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls sub_8119118 outside this file, which has no typed C interface yet;
 * leaves r0-r2 and nz/c/v for the caller */
static void call_8119118(u32 a0, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r10) {
    R0 = a0; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; R10 = r10;
    GUEST_CALL(sub_8119118);
}

/* register form: calls battle_isObjectSlotFlag20Set_8123E08 outside this file, which has no typed C interface yet;
 * returns mode in R0 and r2 in *out_r2 */
static u32 get_navi_mode(u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r10, u32 *out_r2) {
    R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; R10 = r10;
    GUEST_CALL(battle_isObjectSlotFlag20Set_8123E08);
    if (out_r2) *out_r2 = R2;
    return R0;
}

/* register form: calls GetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static u8 get_pet_stat(u32 pet_slot, u32 stat_idx, u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r10) {
    R0 = pet_slot; R1 = stat_idx; R2 = r2; R4 = r4; R5 = r5; R6 = r6; R7 = r7; R10 = r10;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (u8)R0;
}

/* register form: calls SetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static void set_pet_stat(u32 pet_slot, u32 stat_idx, u32 value,
                         u32 r4, u32 r5, u32 r6, u32 r7, u32 r10) {
    R0 = pet_slot; R1 = stat_idx; R2 = value; R4 = r4; R5 = r5; R6 = r6; R7 = r7; R10 = r10;
    GUEST_CALL(SetCurPETNaviStatsByte);
}

/* register form: calls petNaviTryGiveElementFolder_8120D10 outside this file, which has no typed C interface yet;
 * R4 carries the saved stat as context */
static bool call_8120D10_is_zero(u32 flag, u32 r4, u32 r5, u32 r6, u32 r7, u32 r10) {
    R0 = flag; R4 = r4; R5 = r5; R6 = r6; R7 = r7; R10 = r10;
    GUEST_CALL(petNaviTryGiveElementFolder_8120D10);
    return ZERO_FLAG();
}

/* register form: calls battle_getPlayerCurState_8137884 outside this file, which has no typed C interface yet */
static u32 get_navi_status(u32 navi_idx, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = navi_idx; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7;
    GUEST_CALL(battle_getPlayerCurState_8137884);
    return R0;
}

/* register form: calls sub_8123A40 outside this file, which has no typed C interface yet;
 * returns updated r5 in *out_r5 (used for subsequent state write) */
static void call_8123A40(u32 dialog_id, u32 r1_val, u32 r6_val, u32 r7, u32 r10, u32 *out_r5) {
    R0 = dialog_id; R1 = r1_val; R6 = r6_val; R7 = r7; R10 = r10;
    GUEST_CALL(sub_8123A40);
    *out_r5 = R5;
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void set_screen_fade(u32 a0, u32 a1, u32 r4, SubMenu *r5, u32 r6, u32 r7, u32 r10) {
    R0 = a0; R1 = a1; R4 = r4; R5 = (u32)(uintptr_t)r5; R6 = r6; R7 = r7; R10 = r10;
    GUEST_CALL(SetScreenFade);
}

/* register form: calls battleObject_refreshSlotForStatusIndex_8123D70 outside this file, which has no typed C interface yet;
 * returns r0-r3 and nz/c/v */
static void call_8123D70(u32 r4, u32 r5, u32 r6, u32 r7, u32 r10) {
    R4 = r4; R5 = r5; R6 = r6; R7 = r7; R10 = r10;
    GUEST_CALL(battleObject_refreshSlotForStatusIndex_8123D70);
}

/* register form: calls menu_moveCursorUpDown_811FA22 outside this file, which has no typed C interface yet */
static u16 move_menu_cursor(u32 held, u32 step, u32 wrap, u16 cursor, u32 r4_val,
                            u32 r5, u32 r6, u32 r7, u32 r10) {
    R0 = held; R1 = step; R2 = wrap; R3 = cursor; R4 = r4_val;
    R5 = r5; R6 = r6; R7 = r7; R10 = r10;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (u16)R0;
}

/* Handle one frame of the PET navi sub-menu.
 * menu_ptr (r5) -> sub-menu state; toolkit_ptr (r10) -> toolkit;
 * r3-r7 carried through to callees as preserved arguments. */
static void pet_navi_menu_frame(u32 r2, u32 r3, u32 r4, SubMenu *menu_ptr,
                                u32 r6, u32 r7, Toolkit *toolkit_ptr) {

    /* --- B pressed: go back --- */
    if (is_button_pressed(JOYPAD_B)) {
        menu_ptr->JumpOffset02 = MSTATE_BACK;
        call_811B314(1, 0, r4, menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);
        play_sound_sub_812368C(SOUND_EXIT_SUBMENU);
        call_8119118(0, r3, r4, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);
        return;
    }

    /* --- A pressed: confirm selection --- */
    if (is_button_pressed(JOYPAD_A)) {
        play_sound_sub_812368C(SOUND_MENU_SELECT);

        u32 mode = get_navi_mode(r3, r4, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr, NULL);
        u8 *table_addr = G(u8, LD32(A_navi_state_tables + mode * 4));
        u16 cursor = menu_ptr->CursorA;
        u8 state = table_addr[cursor];
        menu_ptr->JumpOffset02 = state;

        if (state != MSTATE_TRANSITION) {
            set_screen_fade(FADE_TYPE, FADE_AMOUNT, r4, menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);
            call_8123D70(r4, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);
            return;
        }

        /* State 0xC: attempt to send navi to PET */
        u32 pet_slot = menu_ptr->PetSlot;
        u32 navi_idx = menu_ptr->SubStateOffset;

        u8 saved_stat = get_pet_stat(pet_slot, STAT_IDX_TRANSITION,
                                     r2, r4, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);
        set_pet_stat(pet_slot, STAT_IDX_TRANSITION, navi_idx,
                     r4, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);

        if (call_8120D10_is_zero(1, saved_stat, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr)) {
            /* Rejected: back to previous menu */
            menu_ptr->JumpOffset02 = MSTATE_BACK;
            call_811B314(1, 0, r4, menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);
            play_sound_sub_812368C(SOUND_NAVI_REJECT);
            call_8119118(0, r3, r4, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);
            return;
        }

        /* Accepted: restore original stat, show status dialog */
        set_pet_stat(pet_slot, STAT_IDX_TRANSITION, saved_stat,
                     r4, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);

        u32 status = get_navi_status(navi_idx, r2, r3, r4, (u32)(uintptr_t)menu_ptr, r6, r7) >> 4;
        u32 dialog = (status >= 2) ? DIALOG_READY : DIALOG_NOT_READY;

        u32 updated_r5;
        call_8123A40(dialog, STAT_IDX_TRANSITION, dialog, r7, (u32)(uintptr_t)toolkit_ptr, &updated_r5);
        ST8(updated_r5 + oMenu_State, MSTATE_CONFIRMED);
        call_8119118(0, r3, r4, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);
        return;
    }

    /* --- Neither A nor B: move cursor --- */
    u32 cursor_mode = get_navi_mode(r3, 3, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr, NULL);
    u32 step = (cursor_mode != 0) ? 1u : 3u;

    Joypad *joypad_ptr = toolkit_ptr->JoypadPtr;
    u32 held = joypad_ptr->LowSensitivityHeld;
    u16 cur = menu_ptr->CursorA;

    u16 new_cursor = move_menu_cursor(held, step, 1, cur, step,
                                      (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);
    menu_ptr->CursorA = new_cursor;

    call_8123D70(r4, (u32)(uintptr_t)menu_ptr, r6, r7, (u32)(uintptr_t)toolkit_ptr);
}

/* petNaviMenuFrame_812368C: PET navi sub-menu frame handler
 * inputs: r2 r3 r4 r5 r6 r7 r10 lr; preserved: r4 r5 r6 r7 r10 */
Next petNaviMenuFrame_812368C(void) {
    u32 sr4 = R4, sr5 = R5, sr6 = R6, sr7 = R7, sr10 = R10;
    pet_navi_menu_frame(R2, R3, R4, G(SubMenu, R5), R6, R7, G(Toolkit, R10));
    R4 = sr4; R5 = sr5; R6 = sr6; R7 = sr7; R10 = sr10;
    RETURN_TO_CALLER();
}

/* ── chatbox_hideWhenEventFlag8Set_812377C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { bool z; bool n; } call_chatbox_mask_eFlags2009F38_result_chatbox_hideWhenEventFlag8Set_812377C;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_hideWhenEventFlag8Set_812377C call_chatbox_mask_eFlags2009F38_chatbox_hideWhenEventFlag8Set_812377C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_hideWhenEventFlag8Set_812377C){ result == 0, (s32)result < 0 };
}

u32 hide_chatbox_visible(Toolkit *toolkit);
typedef struct { bool z; bool n; } call_chatbox_8040818_result_chatbox_hideWhenEventFlag8Set_812377C;
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline call_chatbox_8040818_result_chatbox_hideWhenEventFlag8Set_812377C call_chatbox_8040818_chatbox_hideWhenEventFlag8Set_812377C(void) {
    u32 result = hide_chatbox_visible(&eToolkit);
    return (call_chatbox_8040818_result_chatbox_hideWhenEventFlag8Set_812377C){ result == 0, (s32)result < 0 };
}

/* Sets the N and Z flags to match a result with the given zero and negative state.
 * Returned as a value for SET_FLAGS_NZ: 0 gives Z, a value with bit 31 set gives N, anything else gives neither. */
static u32 nz_witness(bool zero, bool negative) {
    if (negative)
        return 0x80000000u;
    return zero ? 0u : 1u;
}

/* Hides the chatbox when event flag 8 is set (mask result Z set).
 * Otherwise marks the chatbox state as 4 and runs chatbox_8040818.
 * Returns a flag witness for the flags the original leaves behind:
 * the mask call's flags on the early exit, the last call's flags otherwise. */
static u32 hide_when_event_flag8_set(Rec_hide_when_event_flag8_set_chatbox *chatbox) {
    call_chatbox_mask_eFlags2009F38_result_chatbox_hideWhenEventFlag8Set_812377C mask = call_chatbox_mask_eFlags2009F38_chatbox_hideWhenEventFlag8Set_812377C(8);

    if (mask.z)
        return nz_witness(mask.z, mask.n);

    chatbox->unk_02 = 4;
    call_chatbox_8040818_result_chatbox_hideWhenEventFlag8Set_812377C hidden = call_chatbox_8040818_chatbox_hideWhenEventFlag8Set_812377C();
    return nz_witness(hidden.z, hidden.n);
}

/* chatbox_hideWhenEventFlag8Set_812377C: r5 -> r0 r1 r2 r5 nz lr */
Next chatbox_hideWhenEventFlag8Set_812377C(void) {
    SET_FLAGS_NZ(hide_when_event_flag8_set(G(Rec_hide_when_event_flag8_set_chatbox, R5)));
    RETURN_TO_CALLER();
}

/* ── chatbox_restore_8123790 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_chatbox_restore_8123790(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r5; } call_chatbox_8040818_result;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result call_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result){ R5 };
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords_chatbox_restore_8123790(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

typedef struct { u32 r5; } call_sub_8049DDC_result;
/* register form: generated wrapper: sub_8049DDC has no typed C interface yet */
static inline call_sub_8049DDC_result call_sub_8049DDC(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8049DDC);
    return (call_sub_8049DDC_result){ R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    CHATBOX_STATE_SIZE = 0x80,
    CHATBOX_STATE_SLOT = 0xC, /* byte passed to sub_8049DDC */
};

/* Unless IsScreenFadeActive reports Z, copy the chatbox state to unk_2037780,
 * run sub_8049DDC with its slot byte, then clear the block r5 points to.
 * Returns r5 as the callees leave it, or unchanged on the early exit. */
static u32 restore_chatbox(u32 r5) {
    if (call_IsScreenFadeActive_chatbox_restore_8123790())
        return r5;

    u32 chatbox = call_chatbox_8040818().r5;
    call_CopyWords_chatbox_restore_8123790(chatbox, A_unk_2037780, CHATBOX_STATE_SIZE);

    /* sub_8049DDC also sets r5, and that is the block cleared afterwards */
    u32 block = call_sub_8049DDC(LD8(chatbox + CHATBOX_STATE_SLOT)).r5;
    call_ZeroFillByWord(block, CHATBOX_STATE_SIZE);
    return block;
}

/* chatbox_restore_8123790(r5) -> r5 */
Next chatbox_restore_8123790(void) {
    R5 = restore_chatbox(R5);
    RETURN_TO_CALLER();
}

/* ── pet_menu_runFrame_81237BC ── */
/* register form: stack-saved lr is needed across the frame's helper calls (original `push {lr}` / `pop {pc}`); no typed C equivalent. */
static u32 pet_menu_frame(void) {
    SP -= 4;
    ST32(SP, LR);

    /* register form: calls sfx_playChipUseSound_8123A50 outside this file, which has no typed C interface yet */
    GUEST_CALL(sfx_playChipUseSound_8123A50);
    /* register form: calls pet_menu_drawCharacterStatBlock_8123C98 outside this file, which has no typed C interface yet */
    GUEST_CALL(pet_menu_drawCharacterStatBlock_8123C98);
    /* register form: calls pet_menu_drawStatusIcons_8123E58 outside this file, which has no typed C interface yet */
    GUEST_CALL(pet_menu_drawStatusIcons_8123E58);
    /* register form: calls entity_runAllUpdateHandlers_80465BC outside this file, which has no typed C interface yet */
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    /* register form: calls battle_updateEStructSprites_80465F8 outside this file, which has no typed C interface yet */
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    /* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
    GUEST_CALL(IsScreenFadeActive);
    if (!ZERO_FLAG()) {
        /* register form: calls pet_menuExitToMap_811F708 outside this file, which has no typed C interface yet */
        GUEST_CALL(pet_menuExitToMap_811F708);
    }

    u32 ret = LD32(SP);
    SP += 4;
    return ret;
}

/* Pet menu's per-frame main loop: tick the menu's own update helpers, run the
 * entity update pass, then either keep going or exit back to the field map once
 * any screen fade has finished. */
Next pet_menu_runFrame_81237BC(void) {
    LR = pet_menu_frame();
    RETURN_TO_CALLER();
}

/* ── chipFolder_initVramAndState_81237E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_sub_8120CC8_result_sub_81237E0;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_sub_8120CC8_result_sub_81237E0 call_sub_8120CC8_sub_81237E0(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_sub_8120CC8_result_sub_81237E0){ result.index, result.byte };
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_81237E0(void) {
    return read_cur_pet_navi().navi;
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_sub_81237E0(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

typedef struct { u32 r5; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade_sub_81237E0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R5 };
}

/* Initialise the battle-object state at `obj`.  When `flag` is non-zero
 * (first entry into the battle), the video memory, the 0x3001960 byte
 * buffer and the navi HP snapshot are also wiped. */
static void init_battle_object(u32 flag, u32 battle_state_ptr,
                               SubMenu *obj, Toolkit *toolkit) {
    bool clear_mem = flag != 0;

    /* Zero every timer / sub-state halfword in the object. */
    obj->CursorA = 0;
    obj->CursorAPrev = 0;
    obj->CursorB = 0;
    obj->CursorBPrev = 0;
    obj->ListRow = 0;
    obj->PieceY = 0;
    obj->ListTop = 0;
    obj->PageScroll = 0;
    obj->CursorRow = 0;
    obj->Unk_36 = 0;
    obj->TileIndexLow = 0;
    obj->TileIndexHigh = 0;

    /* Save the battle-state pointer and zero the remaining small fields. */
    obj->StateFlags = battle_state_ptr;
    obj->TextParam = 0;
    obj->ExitFlags = 0;
    obj->ScrollX = 0;

    /* Encode the navi sprite-index byte from the battle-graphics lookup. */
    call_sub_8120CC8_result_sub_81237E0 lookup = call_sub_8120CC8_sub_81237E0(0, dword_81233D4);
    obj->RowIndex = lookup.index | (lookup.byte << 4);

    /* Record the currently-selected PET navi id. */
    u32 navi = call_GetCurPETNavi_sub_81237E0();
    obj->PetSlot = navi;

    if (clear_mem) {
        /* First entry: wipe VRAM, the byte scratch buffer, and the HP byte. */
        call_zeroFillVRAM_sub_81237E0();
        call_ZeroFill_byte_3001960();
        u32 stats =
            call_GetCurPETNaviStatsByte(obj->PetSlot, 0x2D);   /* r1 = 0x2D: the stat index */
        obj->SubStateOffset = stats;
    }

    /* Clear the graphics buffer and re-apply the overlay palette. */
    call_ZeroFillGFX30025c0();
    call_toolkit_applyOverlayPalette_80015FC(0x10);

    /* Configure the render-info block: BG mode and zero the scanline fields. */
    RenderInfo *render = toolkit->RenderInfoPtr;
    render->LCDControl = 0x1F40;
    render->BGScrollXOffset = 0;
    render->BGScrollY = 0;
    render->BG1ScrollXAlt = 0;
    render->BGScrollY2 = 0;
    render->BG2ScrollX = 0;
    render->BG3ScrollY = 0;

    /* Enter the active battle state and begin the 8-frame fade. */
    obj->JumpOffset01 = 4;
    call_SetScreenFade_sub_81237E0(8, 0x10);
    obj->JumpOffset02 = 0;
}

/* chipFolder_initVramAndState_81237E0 – set up a battle-object.
 * r0 = first-init flag, r1 = battle-state ptr, r5 = object, r10 = toolkit.
 * Preserves r4, r5; sets r7 = toolkit. */
Next chipFolder_initVramAndState_81237E0(void) {
    init_battle_object(R0, R1, G(SubMenu, R5), G(Toolkit, R10));
    R7 = R10;
    RETURN_TO_CALLER();
}

/* ── chipFolder_initGfx_812386C ── */
/* Register form: calls getKeyedTableEntry_811FB84 outside this file, which has no typed C interface yet */
static u32 resolve_decomp_pointer(u32 source, u32 size) {
    R0 = source;
    R1 = size;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return R0;
}

/* Register form: calls decompAndCopyData outside this file, which has no typed C interface yet */
static void decompress_copy_data(u32 *table) {
    R0 = (u32)(uintptr_t)table;
    GUEST_CALL(decompAndCopyData);
}

void decompress_navi_graphic(u32 bank_table, u8 *dest_buf, u32 *out_buf);
/* generated wrapper: battle_loadTileGridByNavi_8123300 calls its typed function decompress_navi_graphic directly (C values, no guest registers) */
static inline void call_load_text_script_block(u32 table, u8 *dest, u32 *buffer) {
    decompress_navi_graphic(table, dest, buffer);
}

/* Register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet */
static void copy_background_tiles(u32 j, u32 i, u32 block, u32 tile_ids, u32 j_size, u32 i_size) {
    R0 = j;
    R1 = i;
    R2 = block;
    R3 = tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
}

/* Initialize the chip-folder PET screen: build a decompression descriptor table from a
 * ROM source table, decompress tile/sprite/palette graphics, load folder-page text
 * scripts, and copy background grid tiles into tile block 1. */
static void chipFolder_initGfx(void) {
    /* register form: save/restore caller registers preserved across GUEST_CALLs (original's push/pop of r4-r7) */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    u32 out_base = A_eDecompInitRefsBuffer;  /* scratch RAM for the descriptor table */
    u32 tbl      = A_off_812391C;  /* ROM source table: {src, size, arg1, arg2} rows */
    u32 out_off  = 0;
    u32 in_off   = 0;

    /* Resolve each compressed pointer and copy the two trailing args into a flat
     * {resolved_ptr, arg1, arg2} triple per row (4 rows × 16 bytes = 0x40). */
    for (int row = 0; row < 4; row++) {
        u32 src = LD32(tbl + in_off);  in_off += 4;
        u32 sz  = LD32(tbl + in_off);  in_off += 4;

        ST32(out_base + out_off, resolve_decomp_pointer(src, sz));  out_off += 4;

        ST32(out_base + out_off, LD32(tbl + in_off));  out_off += 4;  in_off += 4;
        ST32(out_base + out_off, LD32(tbl + in_off));  out_off += 4;  in_off += 4;
    }
    ST32(out_base + out_off, 0);  /* null terminator for the descriptor list */

    /* Decompress chip-folder GFX using the built table and a second static table */
    decompress_copy_data(G(u32, out_base));
    decompress_copy_data(G(u32, A_dword_8123964));

    /* Load compressed text scripts for the folder page labels */
    call_load_text_script_block(A_off_81238E4, G(u8, A_eTextScript201C220), G(u32, A_eDecompBuffer2013A00));

    /* Copy background tile data for the folder grid (two regions in tile block 1) */
    copy_background_tiles(0, 0, 1, A_eTextScript201BA20, 0x1E, 0x14);
    copy_background_tiles(9, 6, 1, A_eTextScript201BF20, 0x14, 0xD);

    /* register form: restore preserved caller registers (original's pop {r4-r7,pc}) */
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
}

/* chipFolder_initGfx_812386C -> r2/r3 from last CopyBackgroundTiles, r4-r7 preserved */
Next chipFolder_initGfx_812386C(void) {
    chipFolder_initGfx();
    RETURN_TO_CALLER();
}

/* ── sub_8123A40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_result_sub_8123A40;
/* register form: generated wrapper: chatbox_runScript_803FD9C has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_result_sub_8123A40 call_chatbox_runScript_803FD9C_sub_8123A40(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C);
    return (call_chatbox_runScript_803FD9C_result_sub_8123A40){ R3, R4, R5, R6, R7 };
}

/* Start chatbox text script scriptIdx from the main text archive (eTextScript201C220).
 * The script runner leaves its r5 result behind, and the caller reads it back. */
static u32 start_chatbox_script(u32 scriptIdx, u32 r4, u32 r5) {
    return call_chatbox_runScript_803FD9C_sub_8123A40(A_eTextScript201C220, scriptIdx, r4, r5).r5;
}

/* sub_8123A40(r0 = script index, r4, r5) -> r5 */
Next sub_8123A40(void) {
    R5 = start_chatbox_script(R0, R4, R5);
    RETURN_TO_CALLER();
}

/* ── sfx_playChipUseSound_8123A50 ── */
/* Values that the original loaded from the literal pool at 0x08123A6C..0x08123A7C. */
#define SUB_811FA98_ARG0 0x00DA003Du
#define SUB_811FA98_ARG1 0x00020002u
#define SUB_811FA98_ARG2 0x1Eu
#define SUB_811FA98_ARG4 5u
#define SUB_811FA98_ARG6 0x0C24Cu
#define SUB_811FA98_ARG7 0x46u
/* Lookup table at 0x08123A7C: word 0x382E24, used as a base for one byte. */
#define SUB_8123A50_TABLE 0x08123A7Cu

/* Play the "battle chip use" entry sound for the chip identified by the
 * object at oBattleObject_Alliance. Reads one byte of state, indexes a small
 * ROM table with it to get a halfword offset, pulls a 16-bit sample id from
 * the chip record at that offset, and hands it (with the rest of the args
 * loaded from the literal pool) to the sound driver object_computeAndQueueOamEntry_811FA98. */
static void play_chip_use_sound(u32 r5)
{
    u8 state_byte = LD8(r5 + 0xC);
    u8 offset_byte = LD8(SUB_8123A50_TABLE + state_byte);
    u16 sample_id = LD16(r5 + offset_byte);

    /* register form: calls object_computeAndQueueOamEntry_811FA98 outside this file, which has no typed C interface yet */
    R0 = SUB_811FA98_ARG0;
    R1 = SUB_811FA98_ARG1;
    R2 = SUB_811FA98_ARG2;
    R3 = sample_id;
    R4 = SUB_811FA98_ARG4;
    R5 = r5;
    R6 = SUB_811FA98_ARG6;
    R7 = SUB_811FA98_ARG7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
}

Next sfx_playChipUseSound_8123A50(void) {
    /* The contract requires r4..r7 to be preserved across the call.
     * Restore them from the input values after object_computeAndQueueOamEntry_811FA98 has run. */
    u32 r4_in = R4, r5_in = R5, r6_in = R6, r7_in = R7;

    play_chip_use_sound(R5);

    R4 = r4_in;
    R5 = r5_in;
    R6 = r6_in;
    R7 = r7_in;
    RETURN_TO_CALLER();
}

/* ── refreshChipUseStats_8123A80 ── */
/* Game state pointers used by refreshChipUseStats_8123A80. */
#define gBattleFieldState A_unk_201D220
#define gBattleOrderList   A_unk_20343E0

/* register form: calls battle_buildChipPackFromFolderEntries_811FCB8 outside this file, which has no typed C interface yet */
static void call_sub_811FCB8(u32 slot, Rec_register_counter_hit_source *field_state, u32 one, u32 order_list) {
    R0 = slot;
    R1 = (u32)(uintptr_t)field_state;
    R2 = one;
    R3 = order_list;
    GUEST_CALL(battle_buildChipPackFromFolderEntries_811FCB8);
}

/* register form: calls GetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static u8 navi_stats_byte(u32 navi_id, u32 stat_index) {
    R0 = navi_id;
    R1 = stat_index;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (u8)R0;
}

/* Refresh a chip-use record: stamp the battle field/order list with the current
 * PET navi's slot id, then store the sum of the Atk-byte and Next-byte stats
 * for that navi into the +0x64 field of the chip-use struct passed in r5. */
void refresh_chip_stats(SubMenu *me_addr) {
    u8 slot = me_addr->SubStateOffset;
    call_sub_811FCB8(slot, G(Rec_register_counter_hit_source, gBattleFieldState), 1, gBattleOrderList);

    u32 stat_index = slot * 2u + 0x56u;
    u8 navi_id = me_addr->PetSlot;
    u8 atk  = navi_stats_byte(navi_id, stat_index);
    u8 next = navi_stats_byte(navi_id, stat_index + 1u);
    me_addr->AltFlag = atk + next;
}

Next refreshChipUseStats_8123A80(void) {
    refresh_chip_stats(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── drawBattleBackground_8123AB8 ── */
/* The tileset ID for the current field: byte at obj+0xC indexes a ROM table
 * of u16 offsets; the u16 at (obj + offset) is the tileset number. */
static u32 get_tileset_id(u32 battle_obj) {
    u32 index  = LD8(battle_obj + 0xC);
    u32 offset = dword_8123BBC[index];
    return LD16(battle_obj + offset);
}

/* register form: callee needs r5,r7 as inputs and may clobber r4,r6;
 * the original saves r4-r7 via push/pop which C cannot express here */
static void call_prep_wide(u32 tileset_id, u32 battle_obj) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = tileset_id;
    R1 = A_unk_201D220;
    R2 = A_unk_201D6E0;
    R3 = 0xB;
    R5 = 5;
    R7 = battle_obj;
    GUEST_CALL(battle_drawChipSelectFighterNames_81200EC);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
}

void load_folder_chip_gfx(u32 first_entry, u32 entry_array, u32 dest, u32 template_src, u32 gfx_slots, s32 count);
/* generated wrapper: battle_loadFolderChipGfx_8120390 calls its typed function load_folder_chip_gfx directly (C values, no guest registers) */
static inline void call_prep_narrow(u32 tileset_id, u32 battle_obj) {
    load_folder_chip_gfx(tileset_id, A_unk_201D220, A_unk_201D7C0, A_byte_8123394, 0x6007200, (s32)5);
}

void build_chip_slot_list(u32 entry_index, u32 entry_base, u32 out_list, u32 slot_base, u32 count);
/* generated wrapper: battle_buildChipFolderOamPack_81203E4 calls its typed function build_chip_slot_list directly (C values, no guest registers) */
static inline void call_prep_left_panel(u32 tileset_id, u32 battle_obj) {
    build_chip_slot_list(tileset_id, A_unk_201D220, A_unk_201D7F8, (0xAu << 12) | 0x35Cu, 5);
}

/* register form: callee needs r5,r7 as inputs; saves r4-r7 around GUEST_CALL */
static void call_prep_mid_strip(u32 tileset_id, u32 battle_obj) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = tileset_id;
    R1 = A_unk_201D220;
    R2 = A_unk_201D830;
    R3 = (0xBu << 12) | 0x216u;
    R5 = 5;
    R7 = battle_obj;
    GUEST_CALL(battle_loadChipIconSlots_8120458);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
}

void fill_chip_pack_entries(u32 first_index, u32 records, u32 *entries, u32 pack_arg, s32 count);
/* generated wrapper: battle_fillChipPackEntries_81204C4 calls its typed function fill_chip_pack_entries directly (C values, no guest registers) */
static inline void call_prep_right_edge(u32 tileset_id, u32 battle_obj) {
    fill_chip_pack_entries(tileset_id, A_unk_201D220, G(u32, A_unk_201D84C), (9u << 12) | 0x34Fu, (s32)5);
}

/* register form: callee needs r4,r5 as inputs; saves r4-r7 around GUEST_CALL */
static void call_copy_tiles(u32 j, u32 i, u32 tile_ids, u32 j_size, u32 i_size) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = j;
    R1 = i;
    R2 = 2;
    R3 = tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
}

/* Build the five battle-background tile regions for the current field.
 * Each region: read tileset ID → call a prep routine (decompresses tile data
 * into a staging buffer) → call CopyBackgroundTiles to blit into tile block 2. */
void draw_battle_background(SubMenu *battle_obj) {
    call_prep_wide(get_tileset_id((u32)(uintptr_t)battle_obj), (u32)(uintptr_t)battle_obj);
    call_copy_tiles(0xE, 8, A_unk_201D6E0, 8, 0xA);

    call_prep_narrow(get_tileset_id((u32)(uintptr_t)battle_obj), (u32)(uintptr_t)battle_obj);
    call_copy_tiles(0xC, 8, A_unk_201D7C0, 2, 0xA);

    call_prep_left_panel(get_tileset_id((u32)(uintptr_t)battle_obj), (u32)(uintptr_t)battle_obj);
    call_copy_tiles(0x16, 8, A_unk_201D7F8, 2, 0xA);

    call_prep_mid_strip(get_tileset_id((u32)(uintptr_t)battle_obj), (u32)(uintptr_t)battle_obj);
    call_copy_tiles(0x18, 8, A_unk_201D830, 1, 0xA);

    call_prep_right_edge(get_tileset_id((u32)(uintptr_t)battle_obj), (u32)(uintptr_t)battle_obj);
    call_copy_tiles(0x19, 8, A_unk_201D84C, 2, 0xA);
}

/* drawBattleBackground_8123AB8(r5 = battle_object_ptr) — preserves r4–r7, c/v from last callee */
Next drawBattleBackground_8123AB8(void) {
    draw_battle_background(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_applyAIDataToAttackTable_8123BC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_ai_attack_entry(u32 obj, u8 *statIdTable, u32 flagMask, u32 spawnTable, u32 attackParam, u32 statFieldOffset, u32 rangeParam);
/* generated wrapper: battleObject_applyAIDataToAttackTable_8123C20 calls its typed function apply_ai_attack_entry directly (C values, no guest registers) */
static inline void call_battleObject_applyAIDataToAttackTable_8123C20(u32 statIdTable, u32 flagMask, u32 spawnTable, u32 attackParam, u32 statFieldOffset, u32 obj, u32 rangeParam) {
    apply_ai_attack_entry(obj, (u8 *)(uintptr_t)statIdTable, flagMask, spawnTable, attackParam, statFieldOffset, rangeParam);
}

/* Run the shared "apply AI data to attack table" routine with this variant's
 * fixed tables. The battle object in r5 is handed back unchanged. */
u32 apply_ai_data_to_attack_table(u32 battle_object, u32 r6_value) {
    call_battleObject_applyAIDataToAttackTable_8123C20(
        A_dword_8123BDC,  /* word table: bytes 0x2E, 0x2F, 0x30 */
        1,
        A_byte_81233D8,   /* byte data table */
        4,
        0x1C,
        battle_object,
        r6_value);
    return battle_object;
}

/* battleObject_applyAIDataToAttackTable_8123BC0(r5 = battle object, r6) -> r5 */
Next battleObject_applyAIDataToAttackTable_8123BC0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;   /* the original pushes and pops r4, r6, r7 */
    R5 = apply_ai_data_to_attack_table(R5, R6);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runAttackTableApply_8123BE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_ai_attack_entry(u32 obj, u8 *statIdTable, u32 flagMask, u32 spawnTable, u32 attackParam, u32 statFieldOffset, u32 rangeParam);
/* generated wrapper: battleObject_applyAIDataToAttackTable_8123C20 calls its typed function apply_ai_attack_entry directly (C values, no guest registers) */
static inline void call_battleObject_applyAIDataToAttackTable_8123C20_battleObject_runAttackTableApply_8123BE0(u32 statIdTable, u32 flagMask, u32 spawnTable, u32 attackParam, u32 statFieldOffset, u32 obj, u32 rangeParam) {
    apply_ai_attack_entry(obj, (u8 *)(uintptr_t)statIdTable, flagMask, spawnTable, attackParam, statFieldOffset, rangeParam);
}

/* Run the attack-table apply routine for one object (r5) with this entry point's
 * fixed tables and settings. The object pointer comes back unchanged. */
u32 run_attack_table_apply(u32 object) {
    call_battleObject_applyAIDataToAttackTable_8123C20_battleObject_runAttackTableApply_8123BE0(
        A_dword_8123BFC,  /* constant bytes 0x56, 0x58, 0x5A */
        0x20,
        A_byte_81233E0,
        5,
        0x5C,
        object,
        0);
    return object;
}

/* battleObject_runAttackTableApply_8123BE0(r5 = object) -> r5 */
Next battleObject_runAttackTableApply_8123BE0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;   /* the original pushes and pops r4, r6, r7 */
    R5 = run_attack_table_apply(R5);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runAITurnPhase_8123C00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_ai_attack_entry(u32 obj, u8 *statIdTable, u32 flagMask, u32 spawnTable, u32 attackParam, u32 statFieldOffset, u32 rangeParam);
/* generated wrapper: battleObject_applyAIDataToAttackTable_8123C20 calls its typed function apply_ai_attack_entry directly (C values, no guest registers) */
static inline void call_battleObject_applyAIDataToAttackTable_8123C20_battleObject_runAITurnPhase_8123C00(u32 statIdTable, u32 flagMask, u32 spawnTable, u32 attackParam, u32 statFieldOffset, u32 obj, u32 rangeParam) {
    apply_ai_attack_entry(obj, (u8 *)(uintptr_t)statIdTable, flagMask, spawnTable, attackParam, statFieldOffset, rangeParam);
}

/* Run one AI turn phase: apply this phase's fixed AI data to the attack table of
 * the battle object. Returns the object pointer unchanged (the original keeps r5
 * across the call). */
u32 run_ai_turn_phase_8123C00(u32 battleObject) {
    call_battleObject_applyAIDataToAttackTable_8123C20_battleObject_runAITurnPhase_8123C00(
        A_dword_8123C1C,   /* three data bytes: 0x57, 0x59, 0x5B */
        0x40,
        A_byte_81233E8,    /* AI data table */
        6,
        0x60,
        battleObject,
        1);
    return battleObject;
}

/* battleObject_runAITurnPhase_8123C00(r5 = battle object) -> r5 */
Next battleObject_runAITurnPhase_8123C00(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;   /* the original pushes and pops r4, r6, r7 */
    R5 = run_ai_turn_phase_8123C00(R5);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyAIDataToAttackTable_8123C20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_battleObject_applyAIDataToAttackTable_8123C20(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

u32 setBattleObjectFlags6Bit(u32 setBit, u32 objectKey);
/* generated wrapper: battleObject_setFlags6Bit_81171F4 calls its typed function setBattleObjectFlags6Bit directly (C values, no guest registers) */
static inline void call_battleObject_setFlags6Bit_81171F4(u32 setBit, u32 objectKey) {
    setBattleObjectFlags6Bit(setBit, objectKey);
}

u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_battleObject_applyAIDataToAttackTable_8123C20(u32 record) {
    spawn_emotion_records(record);
}

AiPanelResult ai_checkPanelRangeAndAttack(u32 cellPosOffset, u32 targetX, u32 targetY, u32 index, u32 maxRange, SubMenu *obj, u32 attackParam);
/* generated wrapper: battle_aiCheckPanelRangeAndDoAttack_8134930 calls its typed function ai_checkPanelRangeAndAttack directly (C values, no guest registers) */
static inline void call_battle_aiCheckPanelRangeAndDoAttack_8134930(u32 cellPosOffset, u32 targetX, u32 targetY, u32 index, u32 maxRange, u32 obj, u32 attackParam) {
    ai_checkPanelRangeAndAttack(cellPosOffset, targetX, targetY, index, maxRange, G(SubMenu, obj), attackParam);
}

typedef struct { u32 r2; } call_battle_alignRowCheck_81348DC_result;
/* register form: generated wrapper: battle_alignRowCheck_81348DC has no typed C interface yet */
static inline call_battle_alignRowCheck_81348DC_result call_battle_alignRowCheck_81348DC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_alignRowCheck_81348DC);
    return (call_battle_alignRowCheck_81348DC_result){ R2 };
}

/* Fields of the object in r5 */
#define OBJ_SLOT_INDEX   0x0C  /* byte: picks the stat from the table and the attack's first argument */
#define OBJ_NAVI_INDEX   0x14  /* byte: whose PET navi stats to read */
#define OBJ_SETUP_FLAGS  0x4C  /* word: one bit per attack entry already set up */

#define STAT_NONE        0xFF  /* this navi does not have the attack */
#define MASK_ROW_ALIGNED 1     /* the entry with this bit uses the row alignment check */

/* Apply one AI attack entry to the object. The navi stat picked by the object's slot says whether
 * the attack is available: if so, store the stat, spawn the entry's records the first time, and run
 * its range check; if not, but it was set up before, call setFlags6Bit for it. */
void apply_ai_attack_entry(u32 obj, u8 *statIdTable, u32 flagMask, u32 spawnTable,
                                  u32 attackParam, u32 statFieldOffset, u32 rangeParam) {
    u32 slot = LD8(obj + OBJ_SLOT_INDEX);
    u32 statId = statIdTable[slot];
    u32 stat = call_GetCurPETNaviStatsByte_battleObject_applyAIDataToAttackTable_8123C20(LD8(obj + OBJ_NAVI_INDEX), statId);

    if (stat == STAT_NONE) {
        if (flagMask & LD32(obj + OBJ_SETUP_FLAGS))
            call_battleObject_setFlags6Bit_81171F4(1, attackParam);
        return;
    }

    ST16(obj + statFieldOffset, stat);

    if (!(flagMask & LD32(obj + OBJ_SETUP_FLAGS))) {
        call_battle_spawnEStructRecordsFromTable_80465A0_battleObject_applyAIDataToAttackTable_8123C20(spawnTable);
        ST32(obj + OBJ_SETUP_FLAGS, LD32(obj + OBJ_SETUP_FLAGS) | flagMask);
    }

    u32 slotArg = 0x24 + LD8(obj + OBJ_SLOT_INDEX) * 10;

    if (flagMask == MASK_ROW_ALIGNED)
        call_battle_alignRowCheck_81348DC(slotArg, 0x9D, 0x48, attackParam, 4, obj);
    else
        call_battle_aiCheckPanelRangeAndDoAttack_8134930(slotArg, 0x9D, 0x48, rangeParam, 4, obj,
                                                         attackParam);
}

/* battleObject_applyAIDataToAttackTable_8123C20(r0 = stat id table, r1 = flag mask, r2 = spawn table,
 * r3 = attack param, r4 = stat field offset, r5 = object, r6 = range param) */
Next battleObject_applyAIDataToAttackTable_8123C20(void) {
    apply_ai_attack_entry(R5, G(u8, R0), R1, R2, R3, R4, R6);
    RETURN_TO_CALLER();
}

/* ── pet_menu_drawCharacterStatBlock_8123C98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; } call_call_sub_3005EBA_result_pet_menu_drawCharacterStatBlock_8123C98;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_pet_menu_drawCharacterStatBlock_8123C98 call_call_sub_3005EBA_pet_menu_drawCharacterStatBlock_8123C98(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_pet_menu_drawCharacterStatBlock_8123C98){ R2, R4, R5, R6, R7 };
}

u32 battle_getPlayerCurState(u32 playerIndex);
/* generated wrapper: battle_getPlayerCurState_8137884 calls its typed function battle_getPlayerCurState directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerCurState_8137884(u32 playerIndex) {
    return battle_getPlayerCurState(playerIndex);
}

typedef struct { u32 r7; } call_sub_8120348_result;
/* register form: generated wrapper: chatbox_fillBlankRowsAndExpandText_8120348 has no typed C interface yet */
static inline call_sub_8120348_result call_sub_8120348(u32 r0, u16 *r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = (u32)(uintptr_t)r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(chatbox_fillBlankRowsAndExpandText_8120348);
    return (call_sub_8120348_result){ R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_CopyBackgroundTiles_result_pet_menu_drawCharacterStatBlock_8123C98;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_pet_menu_drawCharacterStatBlock_8123C98 call_CopyBackgroundTiles_pet_menu_drawCharacterStatBlock_8123C98(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_pet_menu_drawCharacterStatBlock_8123C98){ R2, R3, R4, R5, R6, R7 };
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_menu_drawCharacterStatBlock_8123C98(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

u32 battleObject_drawIndicatorOrStatusIcon(u32 attr01, u32 objectPos, u32 attr2);
/* generated wrapper: battleObject_drawIndicatorOrStatusIcon_812053C calls its typed function battleObject_drawIndicatorOrStatusIcon directly (C values, no guest registers) */
static inline void call_battleObject_drawIndicatorOrStatusIcon_812053C(u32 attr01, u32 objectPos, u32 attr2) {
    battleObject_drawIndicatorOrStatusIcon(attr01, objectPos, attr2);
}

/* Tilemap area of the stat block, in tiles, on tile block 2 */
#define STAT_BLOCK_BG        2
#define STAT_ROW_Y           6
#define STAT_ROW_HEIGHT      2
#define STAT_CLEAR_X         3
#define STAT_CLEAR_WIDTH     0x17
#define STAT_VALUE_X         11
#define STAT_VALUE_WIDTH     15

/* Offsets into the PET menu state passed in r5 */
#define MENU_PLAYER_INDEX    0x0C
#define MENU_NAVI_INDEX      0x14

#define NAVI_STAT_ICON_FIELD 9           /* navi stats byte shown as the icon */
#define STAT_ICON_ATTR2      0x8160
#define STAT_ICON_POSITION   0x00BA0037  /* packed screen position */

/* Redraw the character stat block of the PET menu: clear its row, lay out the
 * player's current state value as tiles, then draw the navi's stat icon.
 * Returns the menu state pointer, which the caller keeps using. */
static Rec_draw_character_stat_block_menu *draw_character_stat_block(Rec_draw_character_stat_block_menu *menu) {
    /* blank the whole row with tile 0 */
    call_call_sub_3005EBA_pet_menu_drawCharacterStatBlock_8123C98(STAT_CLEAR_X, STAT_ROW_Y, STAT_BLOCK_BG, 0,
                          STAT_CLEAR_WIDTH, STAT_ROW_HEIGHT);

    /* build the tiles for the state value (upper bits) in a work buffer */
    u32 state = call_battle_getPlayerCurState_8137884(menu->unk_0C);
    call_sub_8120348(state >> 4, unk_20347D8, 11, 1, STAT_VALUE_WIDTH);

    /* copy the buffer onto the background */
    call_CopyBackgroundTiles_pet_menu_drawCharacterStatBlock_8123C98(STAT_VALUE_X, STAT_ROW_Y, STAT_BLOCK_BG, A_unk_20347D8,
                             STAT_VALUE_WIDTH, STAT_ROW_HEIGHT);

    u32 icon = call_GetCurPETNaviStatsByte_pet_menu_drawCharacterStatBlock_8123C98(menu->unk_14,
                                           NAVI_STAT_ICON_FIELD);
    call_battleObject_drawIndicatorOrStatusIcon_812053C(icon, STAT_ICON_ATTR2,
                                                        STAT_ICON_POSITION);

    return menu;
}

/* pet_menu_drawCharacterStatBlock_8123C98(r5 = PET menu state) -> r5 unchanged */
/* register form: the callee wrappers leave r4, r6 and r7 changed, but callers
 * expect them preserved, so they are saved and restored around the call. */
Next pet_menu_drawCharacterStatBlock_8123C98(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = (u32)(uintptr_t)draw_character_stat_block(G(Rec_draw_character_stat_block_menu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8123CFC ── */
/*
 * sub_8123CFC: Proposed name: battle_verifyFixedAlignment_8123CFC. Wrapper that runs the battle column
 * alignment check with a fixed set of column, row and offset values.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08123CFC-08123D10
 * THUMB, bn6f asm33.s:1582). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8123CFC_typed) */
static Next L_sub_8123CFC(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 08123CFC: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 08123CFE: mov r0, #0x24 */
    r0 = 0x24;
    /* 08123D00: mov r1, #0x9d */
    r1 = 0x9D;
    /* 08123D02: mov r2, #0x48 */
    r2 = 0x48;
    /* 08123D04: mov r3, #4 */
    r3 = 4;
    /* 08123D06: mov r4, #4 */
    r4 = 4;
    /* 08123D08: bl battle_alignRowCheck_81348DC */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4;  LR = (u32)0x8123D0C | 1u; CALL_LEAF(battle_alignRowCheck_81348DC, 0x8123D0C);  lr = LR; RET_ASSERT(0x8123D0C); }
    /* 08123D0C: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8123CFC_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8123CFC);
    LR = return_address;
}

/*
 * sub_8123CFC(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8123CFC(void) {
    sub_8123CFC_typed(R5);
    return DONE;
}

/* ── sub_8123D10 ── */
/*
 * sub_8123D10: Proposed name: battle_aiRunPanelAlignedAttack_8123D10. Wrapper that checks a panel position
 * against fixed range values and triggers a panel-based attack when aligned.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08123D10-08123D24
 * THUMB, bn6f asm33.s:1597). Contract: inputs r0 r1 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8123D10_typed) */
static Next L_sub_8123D10(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08123D10: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08123D12: mov r7, r0 */
    r7 = r0;
    /* 08123D14: mov r3, r1 */
    r3 = r1;
    /* 08123D16: mov r0, #0x24 */
    r0 = 0x24;
    /* 08123D18: mov r1, #0x9d */
    r1 = 0x9D;
    /* 08123D1A: mov r2, #0x48 */
    r2 = 0x48;
    /* 08123D1C: mov r4, #4 */
    r4 = 4;
    /* 08123D1E: bl battle_aiCheckPanelRangeAndDoAttack_8134930 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R7 = r7; SYNC_SNAP(R5, R6) LR = (u32)0x8123D22 | 1u; CALL_LEAF(battle_aiCheckPanelRangeAndDoAttack_8134930, 0x8123D22); SYNC_CHECK(0x8123D22, R5, R6); lr = LR; RET_ASSERT(0x8123D22); }
    /* 08123D22: pop {r4-r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      r6 = LD32(a + 8);
      r7 = LD32(a + 12);
      u32 t = LD32(a + 16);
      SP = a + 20;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8123D10_typed(u32 a0, u32 a1, u32 a5) {
    R0 = a0;
    R1 = a1;
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8123D10);
    LR = return_address;
}

/*
 * sub_8123D10(r0 = a0, r1 = a1, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next sub_8123D10(void) {
    sub_8123D10_typed(R0, R1, R5);
    return DONE;
}

/* ── chipFolder_initEntryList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 entry_type, slot, saved_value, menu, entry_index, entry_count;
} call_battle_initEmotionTableEntry_8046670_result;

EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
/* generated wrapper: battle_initEmotionTableEntry_8046670 calls its typed function init_emotion_table_entry directly (C values, no guest registers) */
static inline void call_battle_initEmotionTableEntry_8046670(u32 kind, u32 index, u32 value) {
    init_emotion_table_entry((u8)kind, index, value);
}

/* Arguments for each chip folder list entry. */
#define FOLDER_ENTRY_TYPE        0x15
#define FOLDER_ENTRY_FIRST_SLOT  7
#define FOLDER_ENTRY_SELECTED    0x00001
#define FOLDER_ENTRY_ENABLED     0x10000
#define FOLDER_ENTRY_INDEX_SHIFT 8

/* Create at least one entry and mark the entry under the cursor. */
static void init_folder_entry_list(const u8 *entry_count_ptr, const u8 *selected_entry) {
    s32 entry_count = *entry_count_ptr;
    s32 index = 0;

    do {
        u32 params = index << FOLDER_ENTRY_INDEX_SHIFT;

        if (*selected_entry == index)
            params |= FOLDER_ENTRY_SELECTED;
        params |= FOLDER_ENTRY_ENABLED;

        call_battle_initEmotionTableEntry_8046670(FOLDER_ENTRY_TYPE,
                                                  FOLDER_ENTRY_FIRST_SLOT + index,
                                                  params);
        index++;
    } while (index < entry_count);
}

/* chipFolder_initEntryList(r5 = menu state) */
Next chipFolder_initEntryList(void) {
    init_folder_entry_list((u8 *)(const u8 *)eToolkit.S2001c04_Ptr + 5,
                           G(u8, R5 + 0xC));
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStructVariantRecords_8123D54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(record);
}

/* Spawn E-struct records from one of two tables. A nonzero selector picks
 * byte_81233F8; zero picks byte_81233F0. The callee's results (r1, r2, r4-r7,
 * flags) stay in the registers, so nothing is returned. */
void spawn_records_from_selected_table(u32 selector) {
    u32 table = (selector != 0) ? A_byte_81233F8 : A_byte_81233F0;
    call_battle_spawnEStructRecordsFromTable_80465A0(table);
}

/* battle_spawnEStructVariantRecords_8123D54(r0 = selector) -> no results; r2 r5 r6 are left as the callee set them */
Next battle_spawnEStructVariantRecords_8123D54(void) {
    spawn_records_from_selected_table(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_refreshSlotForStatusIndex_8123D70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_slot_flag_set(BattleObject *object);
/* generated wrapper: battle_isObjectSlotFlag20Set_8123E08 calls its typed function object_slot_flag_set directly (C values, no guest registers) */
static inline u32 call_sub_8123E08_sub_8123D70(BattleObject *object) {
    return object_slot_flag_set(object);
}

u32 refresh_spawn_slot(u32 page, u32 offset, u32 table_idx, u32 slot_off, u32 fwd_r3, u32 base, u32 fwd_r4);
/* generated wrapper: battle_refreshSpawnSlot_8123D98 calls its typed function refresh_spawn_slot directly (C values, no guest registers) */
static inline void call_sub_8123D98(u32 page, u32 offset, u32 table_idx, u32 slot_off, u32 fwd_r3, BattleObject *base, u32 fwd_r4) {
    refresh_spawn_slot(page, offset, table_idx, slot_off, fwd_r3, (u32)(uintptr_t)base, fwd_r4);
}

enum {
    SPAWN_TABLE_INDEX = 0x20,
    SPAWN_SLOT_OFFSET = 0x12,
    SPAWN_REFRESH_FLAG = 0x40000000
};

/* Select one of the two spawn offsets according to the object's slot status. */
static u32 lookup_spawn_offset(const u32 *spawnOffsets, u32 statusIndex) {
    return spawnOffsets[statusIndex];
}

static BattleObject *refresh_slot_for_status_index(BattleObject *objectAddr, const u32 *spawnOffsets) {
    u32 statusIndex = call_sub_8123E08_sub_8123D70(objectAddr);
    u32 spawnOffset = lookup_spawn_offset(spawnOffsets, statusIndex);

    call_sub_8123D98(0, spawnOffset, SPAWN_TABLE_INDEX, SPAWN_SLOT_OFFSET,
                     A_byte_81233CC, objectAddr, SPAWN_REFRESH_FLAG);
    return objectAddr;
}

/* battleObject_refreshSlotForStatusIndex_8123D70: r5 in, r5 out. Returns through lr.
 * register form: the original's pop {r4-r7,pc} restores the r4 and r6 values it had on entry,
 * which the battle_refreshSpawnSlot_8123D98 call overwrote. r4 and r6 are preserved registers, not outputs, so the
 * adapter saves them on entry and writes them back before returning. */
Next battleObject_refreshSlotForStatusIndex_8123D70(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R5 = (u32)(uintptr_t)refresh_slot_for_status_index(G(BattleObject, R5), G(u32, A_byte_8123D90));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_refreshSpawnSlot_8123D98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_sub_811FAF4_result;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_sub_811FAF4_result call_sub_811FAF4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_sub_811FAF4_result){ R0, R4, R5, R6, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_sub_8120CC8_result;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_sub_8120CC8_result call_sub_8120CC8_sub_8123D98(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_sub_8120CC8_result){ result.index, result.byte };
}

/* battle_refreshSpawnSlot_8123D98 - refresh one battle-object spawn slot.
 *
 * Register roles on entry:
 *   r0 = page      : high 16 bits of the descriptor word for battleObject_queueOamFromTableRow_811FAF4
 *   r1 = offset    : low 16 bits base of that descriptor
 *   r2 = table_idx : index into a u16 weight table kept inside the object
 *                    array; 0 means "no table shift"
 *   r3 = slot_off  : offset of the slot byte within the object array (r5)
 *   r4 = fwd_r3    : forwarded as r3 to battleObject_queueOamFromTableRow_811FAF4
 *   r5 = base      : object array pointer
 *   r6 = fwd_r4    : forwarded as r4 to battleObject_queueOamFromTableRow_811FAF4
 *
 * The slot byte is laid out as (tier << 4) | kind. The kind nibble is
 * produced by battleObject_queueOamFromTableRow_811FAF4 (with an immediate battleObject_advanceAnimTableBy0xFF_8120CC8 refill stored into
 * the slot when the old tier was 1), the tier nibble is the old tier minus
 * one. The original preserves r4 with push/pop, so this helper returns it
 * for the adapter to restore - the battleObject_queueOamFromTableRow_811FAF4 wrapper leaves its own
 * argument in the machine R4. */
u32 refresh_spawn_slot(u32 page, u32 offset, u32 table_idx, u32 slot_off,
                              u32 fwd_r3, u32 base, u32 fwd_r4) {
    /* Descriptor = (page << 16) | (offset + 16 * weight_table[table_idx]),
       where the weight entry lives in the object array itself and counts
       as 0 when table_idx is 0. */
    u32 stride = (table_idx != 0u) ? LD16(base + table_idx) : 0u;
    u32 desc = (page << 16) | (offset + stride * 0x10u);

    /* Current slot byte: low nibble picks the object, high nibble is the tier. */
    u32 slot_byte = LD8(base + slot_off);
    u32 tier = slot_byte >> 4;

    call_sub_811FAF4_result lookup =
        call_sub_811FAF4(desc, 0x20005u, slot_byte & 0xFu, fwd_r3, fwd_r4);

    u32 new_tier;
    if (tier == 1u) {
        /* Tier 1 is exhausted: ask battleObject_advanceAnimTableBy0xFF_8120CC8 for the follow-up entry and
           store it into the slot right away. r1 afterwards is whatever
           battleObject_advanceAnimTableBy0xFF_8120CC8 leaves there, and feeds the tier field below. */
        call_sub_8120CC8_result refill =
            call_sub_8120CC8_sub_8123D98(lookup.r0, dword_81233D4);
        ST8(base + slot_off, refill.index);
        new_tier = refill.byte << 4;
    } else {
        new_tier = (tier - 1u) << 4;
    }

    /* Re-read the (possibly refilled) slot byte and put the new tier nibble
       on top of its low nibble. */
    u32 merged = (LD8(base + slot_off) & 0xFu) | new_tier;
    ST8(base + slot_off, merged);

    return fwd_r3; /* the caller's r4, passed through unchanged */
}

/* battle_refreshSpawnSlot_8123D98(r0 page, r1 offset, r2 table_idx, r3 slot_off,
 *             r4 fwd_r3, r5 base, r6 fwd_r4) -> no outputs
 *
 * The battleObject_queueOamFromTableRow_811FAF4 wrapper overwrites the machine R4 with its fifth argument,
 * but this function must preserve the caller's r4 (the original's pop {r4}).
 * So R4 is read as an argument before the call and written back afterwards
 * with the value the typed function returns. */
Next battle_refreshSpawnSlot_8123D98(void) {
    R4 = refresh_spawn_slot(R0, R1, R2, R3, R4, R5, R6);
    RETURN_TO_CALLER();
}

/* ── battle_isObjectSlotFlag20Set_8123E08 ── */
/* Status flag in the per-slot status byte (unk_20018EC) that marks the slot as flagged. */
#define SLOT_STATUS_FLAG_20 0x20

/* Returns 1 if the status flag is set for the object's slot, else 0.
 * The slot index is stored in the object's DirectionAngle field. */
u32 object_slot_flag_set(BattleObject *object) {
    u32 slot = object->DirectionAngle;
    u8 slot_flags = unk_20018EC[slot];

    if (slot_flags & SLOT_STATUS_FLAG_20)
        return 1;
    return 0;
}

/* battle_isObjectSlotFlag20Set_8123E08(object) -> result in both the return and the second output */
Next battle_isObjectSlotFlag20Set_8123E08(void) {
    u32 flag = object_slot_flag_set(G(BattleObject, R5));
    R0 = flag;
    R2 = flag;
    RETURN_TO_CALLER();
}

/* ── sub_8123E24 ── */
/*
 * sub_8123E24: Proposed name: battle_updateSlotSelectionFlags_8123E24. Loops over three fixed slot ids and sets
 * each in-use slot's flag to 1 only when it matches the index stored in the current object, otherwise 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08123E24-08123E58
 * THUMB, bn6f asm33.s:1779). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8123E24_typed) */
static Next L_sub_8123E24(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; r5 = R5; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08123E24: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 08123E26: mov r4, #0 */
    r4 = 0;
L_08123E28:;
    /* 08123E28: ldr r0, off_8123E48 // =byte_8123E4C */
    r0 = A_byte_8123E4C;
    /* 08123E2A: lsl r1, r4, #2 */
    r1 = (r4 << 2);
    /* 08123E2C: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 08123E2E: bl getStructFrom2008450 */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x8123E32 | 1u; CALL_LEAF(getStructFrom2008450, 0x8123E32); SYNC_CHECK(0x8123E32, R4, R5); r1 = R1; lr = LR; nz = cpu.nz; RET_ASSERT(0x8123E32); }
    /* 08123E32: beq loc_8123E40 */
    if (COND_EQ) goto L_08123E40;
    /* 08123E34: mov r0, #0 */
    r0 = 0;
    /* 08123E36: ldrb r2, [r5,#0xc] */
    r2 = LD8(r5 + 0xC);
    /* 08123E38: cmp r2, r4 */
    if (r2 != r4) goto L_08123E3E;
    /* 08123E3A: bne loc_8123E3E */
    /* 08123E3C: mov r0, #1 */
    r0 = 1;
L_08123E3E:;
    /* 08123E3E: strb r0, [r1,#4] */
    ST8(r1 + 4, r0);
L_08123E40:;
    /* 08123E40: add r4, #1 */
    r4 = r4 + 1;
    /* 08123E42: cmp r4, #3 */
    if ((s32)r4 < (s32)3) goto L_08123E28;
    /* 08123E44: blt loc_8123E28 */
    /* 08123E46: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8123E24_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8123E24);
    LR = return_address;
}

/*
 * sub_8123E24(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8123E24(void) {
    sub_8123E24_typed(R5);
    return DONE;
}

/* ── pet_menu_drawStatusIcons_8123E58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_menu_drawStatusIcons_8123E58(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

typedef struct { u32 r2, r3, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result call_battleObject_queueOamFromTableRow_811FAF4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result){ R2, R3, R5, R6, R7 };
}

/* PET menu: draw the two status icons for the current Navi and tick their
 * shared animation counter.
 *
 * ctx is the PET menu state block:
 *   +0x14  value fed to GetCurPETNaviStatsByte, which selects the frame pair
 *   +0x11  toggle choosing between the two frame-table sets
 *   +0x10  animation step counter, 0..5, wrapping every 6 steps
 *
 * Each step queues two OAM entries: the emblem icon (first table) and the
 * status icon (second table). The frame index (stats byte * 4) selects a
 * word from each table, which holds the packed row data for the OAM helper;
 * the remaining arguments (0x20005, 0, the table pointer, and the attribute
 * mask 0x80004000/0x8000) are fixed per call. */
static void pet_menu_draw_status_icons(SubMenu *ctx) {
    u32 frame; /* byte offset of the current frame's entry within a table */
    u32 step;

    frame = call_GetCurPETNaviStatsByte_pet_menu_drawStatusIcons_8123E58(ctx->PetSlot, 0x2D) << 2;

    if (ctx->ExitFlags == 0) {
        /* Normal table set: emblem icon, then status icon */
        call_battleObject_queueOamFromTableRow_811FAF4(
            byte_8123EC8[frame / sizeof(*byte_8123EC8)], 0x20005, 0,
            A_dword_81233BC, 0x80004000);
        call_battleObject_queueOamFromTableRow_811FAF4(
            byte_8123EE4[frame / sizeof(*byte_8123EE4)], 0x20005, 0,
            A_dword_81233C0, 0x8000);
    } else {
        /* Alternate table set (same frames, other OAM table pointers) */
        call_battleObject_queueOamFromTableRow_811FAF4(
            byte_8123F00[frame / sizeof(*byte_8123F00)], 0x20005, 0,
            A_dword_81233C4, 0x80004000);
        call_battleObject_queueOamFromTableRow_811FAF4(
            byte_8123F1C[frame / sizeof(*byte_8123F1C)], 0x20005, 0,
            A_dword_81233C8, 0x8000);
    }

    /* Advance the step counter; every 6 steps, swap the table set. */
    step = (u32)ctx->TextParam + 1;
    if (step >= 6) {
        ctx->ExitFlags = ctx->ExitFlags ^ 1;
        step = 0;
    }
    ctx->TextParam = step;
}

/* inputs: r5 r10 lr -> outputs: r5 (unchanged); preserves r4 r5 r6 r7.
 * The OAM helper wrapper leaves the callee's outputs (r2 r3 r5 r6 r7) in the
 * guest registers, so the adapter restores the preserved ones after the call. */
Next pet_menu_drawStatusIcons_8123E58(void) {
    u32 ctx = R5, keep4 = R4, keep6 = R6, keep7 = R7;
    pet_menu_draw_status_icons(G(SubMenu, ctx));
    R4 = keep4;
    R5 = ctx;
    R6 = keep6;
    R7 = keep7;
    RETURN_TO_CALLER();
}

/* ── DispatchSubChipMenu8123F5C ── */
/* Call a sub-chip menu handler at a code address. The handler takes its state
 * pointer in r5, which a C parameter cannot express, so r5 is set directly. */
/* register form: the handler reads its state pointer from r5, not from a C argument */
static void call_subchip_handler_DispatchSubChipMenu8123F5C(u32 handler_addr, u32 state) {
    R5 = state;
    GUEST_CALL_ADDR(handler_addr);
}

/* Run the handler for the menu's current sub-state. The sub-state is a raw byte
 * at offset 1 of the state struct, used directly as a byte offset into the
 * jump table (not scaled). */
static void dispatch_subchip_menu(SubMenu *state) {
    u32 table_offset = state->JumpOffset01;
    u32 handler_addr = jt_8123F70[table_offset / sizeof(*jt_8123F70)];
    call_subchip_handler_DispatchSubChipMenu8123F5C(handler_addr, (uintptr_t)state);
}

/* DispatchSubChipMenu8123F5C(r5 = state) -> void */
Next DispatchSubChipMenu8123F5C(void) {
    dispatch_subchip_menu(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_init_8123F7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_submenu_subchip_init_8123F7C(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_submenu_subchip_init_8123F7C(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_submenu_subchip_init_8123F7C(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_submenu_subchip_init_8123F7C(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

typedef struct { u32 r2, r3; SubMenu *r5; } call_SetScreenFade_result_submenu_subchip_init_8123F7C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_submenu_subchip_init_8123F7C call_SetScreenFade_submenu_subchip_init_8123F7C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_submenu_subchip_init_8123F7C){ R2, R3, G(SubMenu, R5) };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_resetEStructRecords_8046664_result_submenu_subchip_init_8123F7C;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result_submenu_subchip_init_8123F7C call_battle_resetEStructRecords_8046664_submenu_subchip_init_8123F7C(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result_submenu_subchip_init_8123F7C){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_buildKeyItemFlagsTable_8124384_result_submenu_subchip_init_8123F7C;
/* register form: generated wrapper: buildKeyItemFlagsTable_8124384 has no typed C interface yet */
static inline call_buildKeyItemFlagsTable_8124384_result_submenu_subchip_init_8123F7C call_buildKeyItemFlagsTable_8124384_submenu_subchip_init_8123F7C(void) {
    GUEST_CALL(buildKeyItemFlagsTable_8124384);
    return (call_buildKeyItemFlagsTable_8124384_result_submenu_subchip_init_8123F7C){ R4, R5, R6, R7 };
}

typedef struct { SubMenu *r5; } call_subchip_initGfx_81243B0_result;
/* register form: generated wrapper: subchip_initGfx_81243B0 has no typed C interface yet */
static inline call_subchip_initGfx_81243B0_result call_subchip_initGfx_81243B0(void) {
    GUEST_CALL(subchip_initGfx_81243B0);
    return (call_subchip_initGfx_81243B0_result){ G(SubMenu, R5) };
}

typedef struct { u32 r5, r6, r7; } call_gfx_fillTilemapConsecutiveBanded_8120C94_result;
/* register form: generated wrapper: gfx_fillTilemapConsecutiveBanded_8120C94 has no typed C interface yet */
static inline call_gfx_fillTilemapConsecutiveBanded_8120C94_result call_gfx_fillTilemapConsecutiveBanded_8120C94(u16 *r0, u32 r1, u32 r2, u32 r3) {
    R0 = (u32)(uintptr_t)r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(gfx_fillTilemapConsecutiveBanded_8120C94);
    return (call_gfx_fillTilemapConsecutiveBanded_8120C94_result){ R5, R6, R7 };
}

typedef struct { SubMenu *r5; u32 r8, r9, r10, r11, r12; } call_submenu_subchip_drawDescriptionLines_81247EC_result;
/* register form: generated wrapper: submenu_subchip_drawDescriptionLines_81247EC has no typed C interface yet */
static inline call_submenu_subchip_drawDescriptionLines_81247EC_result call_submenu_subchip_drawDescriptionLines_81247EC(void) {
    GUEST_CALL(submenu_subchip_drawDescriptionLines_81247EC);
    return (call_submenu_subchip_drawDescriptionLines_81247EC_result){ G(SubMenu, R5), R8, R9, R10, R11, R12 };
}

typedef struct { SubMenu *r5; } call_bg_CopyTileBlock2At2_6_8x12_81245BC_result;
/* register form: generated wrapper: bg_CopyTileBlock2At2_6_8x12_81245BC has no typed C interface yet */
static inline call_bg_CopyTileBlock2At2_6_8x12_81245BC_result call_bg_CopyTileBlock2At2_6_8x12_81245BC(void) {
    GUEST_CALL(bg_CopyTileBlock2At2_6_8x12_81245BC);
    return (call_bg_CopyTileBlock2At2_6_8x12_81245BC_result){ G(SubMenu, R5) };
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_submenu_subchip_init_8123F7C(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_chatbox_renderNextChar_812453C_result;
/* register form: generated wrapper: chatbox_renderNextChar_812453C has no typed C interface yet */
static inline call_chatbox_renderNextChar_812453C_result call_chatbox_renderNextChar_812453C(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_renderNextChar_812453C);
    return (call_chatbox_renderNextChar_812453C_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_sub_8124870_result_submenu_subchip_init_8123F7C;
/* register form: generated wrapper: sub_8124870 has no typed C interface yet */
static inline call_sub_8124870_result_submenu_subchip_init_8123F7C call_sub_8124870_submenu_subchip_init_8123F7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8124870);
    return (call_sub_8124870_result_submenu_subchip_init_8123F7C){ R5 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_submenu_subchip_init_8123F7C;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_submenu_subchip_init_8123F7C call_battle_spawnEStructRecordsFromTable_80465A0_submenu_subchip_init_8123F7C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_submenu_subchip_init_8123F7C){ R4, R5, R6, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_submenu_subchip_init_8123F7C;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_submenu_subchip_init_8123F7C call_battleObject_advanceAnimTableBy0xFF_8120CC8_submenu_subchip_init_8123F7C(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_submenu_subchip_init_8123F7C){ result.index, result.byte };
}

/* Submenu subchip screen setup: clears render info, starts the fade, resets battle
 * objects, fills the tilemaps, and shows the navi HP. Returns the submenu state
 * pointer, which callees can change (their r5 results are threaded through). */
static void set_render_info_defaults(Toolkit *toolkit) {
    RenderInfo *render_info = toolkit->RenderInfoPtr;

    render_info->LCDControl = 0x1F40;
    render_info->BGScrollXOffset = 0;
    render_info->BGScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;
}

/* Shows the current navi's current and max HP in the submenu state. */
static void store_navi_hp(Rec_store_navi_hp_state *state) {
    u32 navi = call_GetCurPETNavi_submenu_subchip_init_8123F7C();
    u32 cur_hp = call_GetCurPETNaviStatsHword(navi, oNaviStats_CurHP);
    u32 max_hp = call_GetCurPETNaviStatsHword(navi, oNaviStats_MaxHP);

    state->unk_18 = cur_hp;
    state->unk_1A = max_hp;
}

static u32 submenu_subchip_init(SubMenu *state, Toolkit *toolkit) {
    call_zeroFillVRAM_submenu_subchip_init_8123F7C();
    call_ZeroFill_byte_3001960_submenu_subchip_init_8123F7C();
    call_ZeroFillGFX30025c0_submenu_subchip_init_8123F7C();

    call_toolkit_applyOverlayPalette_80015FC_submenu_subchip_init_8123F7C(0x10);
    set_render_info_defaults(toolkit);

    state->JumpOffset01 = 4;
    state->JumpOffset02 = 0;
    state = call_SetScreenFade_submenu_subchip_init_8123F7C(8, 0x10).r5;

    state = G(SubMenu, call_battle_resetEStructRecords_8046664_submenu_subchip_init_8123F7C().r5);
    state = G(SubMenu, call_buildKeyItemFlagsTable_8124384_submenu_subchip_init_8123F7C().r5);

    state->SubStateOffset = 6;
    state = call_subchip_initGfx_81243B0().r5;

    state = G(SubMenu, call_gfx_fillTilemapConsecutiveBanded_8120C94(unk_201EC2C, 8, 6, 0x306200).r5);
    state = call_submenu_subchip_drawDescriptionLines_81247EC().r5;
    state = call_bg_CopyTileBlock2At2_6_8x12_81245BC().r5;

    state->PetSlot = 0;
    state->YesNoCursor = 0;
    state->FrameCounter = 0;
    state->ExitFlags = 0;

    store_navi_hp(G(Rec_store_navi_hp_state, state));

    state = G(SubMenu, call_gfx_fillTilemapConsecutiveBanded_8120C94(submenuSubchipTileIds, 0xB, 3, 0x30B380).r5);
    state = G(SubMenu, call_chatbox_renderNextChar_812453C((u32)(uintptr_t)state).r5);

    state = G(SubMenu, call_gfx_fillTilemapConsecutiveBanded_8120C94(unk_201EC8C, 8, 1, 0x306220).r5);
    state = G(SubMenu, call_gfx_fillTilemapConsecutiveBanded_8120C94(middleStripTilemap, 8, 1, 0x306230).r5);
    state = G(SubMenu, call_gfx_fillTilemapConsecutiveBanded_8120C94(unk_201ECCC, 8, 1, 0x306240).r5);
    state = G(SubMenu, call_sub_8124870_submenu_subchip_init_8123F7C((u32)(uintptr_t)state).r5);

    state = G(SubMenu, call_battle_spawnEStructRecordsFromTable_80465A0_submenu_subchip_init_8123F7C(A_byte_8123F40).r5);

    {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_submenu_subchip_init_8123F7C anim =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_submenu_subchip_init_8123F7C(0, dword_8123F3C);
        state->YesNoCursor = anim.index;
        state->RowIndex = anim.byte;
    }

    return (u32)(uintptr_t)state;
}

Next submenu_subchip_init_8123F7C(void) {
    R5 = submenu_subchip_init(G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_dispatch_812407C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_812453C_result;
/* register form: generated wrapper: chatbox_renderNextChar_812453C has no typed C interface yet */
static inline call_sub_812453C_result call_sub_812453C(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_renderNextChar_812453C);
    return (call_sub_812453C_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_background_updateSceneStrips_812475C_result;
/* register form: generated wrapper: background_updateSceneStrips_812475C has no typed C interface yet */
static inline call_background_updateSceneStrips_812475C_result call_background_updateSceneStrips_812475C(void) {
    GUEST_CALL(background_updateSceneStrips_812475C);
    return (call_background_updateSceneStrips_812475C_result){ R5 };
}

/* Calls the state-specific subchip handler from the jump table, then runs the
 * four per-frame update passes in the original order.
 * The table index is a raw byte offset into the table (ldr r0, [r0, r1]),
 * so it is used unscaled, as the original does. */

/* register form: the jump-table handler reads its state pointer from r5,
 * which no typed parameter can express, so r5 is set here before the call. */
static void call_subchip_handler(u32 handler_entry, u32 state_a5) {
    R5 = state_a5;
    GUEST_CALL_ADDR(handler_entry);
}

static void submenu_subchip_dispatch_submenu_subchip_dispatch_812407C(SubMenu *state_a5) {
    /* state->phase byte at +2 selects the handler (byte offset into the table) */
    u32 handler_entry = jt_81240A0[(state_a5->JumpOffset02) / sizeof(*jt_81240A0)];
    call_subchip_handler(handler_entry, (u32)(uintptr_t)state_a5);

    call_entity_runAllUpdateHandlers_80465BC();
    call_sub_812453C(call_battle_updateEStructSprites_80465F8().r5);
    call_background_updateSceneStrips_812475C();
}

/* submenu_subchip_dispatch_812407C: (r5 = state) -> void */
Next submenu_subchip_dispatch_812407C(void) {
    submenu_subchip_dispatch_submenu_subchip_dispatch_812407C(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_81240BC ── */
/* register form: calls submenu_subchip_tickOamAndAdvanceAnimTable_81244EC outside this file, which has no typed C interface yet */
static void call_submenu_update(void) {
    GUEST_CALL(submenu_subchip_tickOamAndAdvanceAnimTable_81244EC);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool call_screen_fade_active(u32 *r0_out) {
    GUEST_CALL(IsScreenFadeActive);
    *r0_out = R0;
    return ZERO_FLAG();
}

struct SubResult {
    u32 r0;       /* final R0 for the caller */
    u32 nz_seed;  /* value for SET_FLAGS_NZ to reproduce N,Z */
};

/* Advance the subchip submenu one frame.
 * If the screen fade is active, return IsScreenFadeActive's r0 (Z=1 ⇒ N=0).
 * Otherwise, mark the sub-menu ready (byte 4 at UnkSubMenu+2) and return 4. */
static struct SubResult subchip_submenu_tick(SubMenu *state) {
    call_submenu_update();

    u32 fade_r0;
    if (call_screen_fade_active(&fade_r0)) {
        struct SubResult r = { fade_r0, 0 };
        return r;
    }

    state->JumpOffset02 = 4;
    struct SubResult r = { 4, 4 };
    return r;
}

/* submenu_subchip_81240BC(r5 = UnkSubMenu* state) -> r0, nz c v */
Next submenu_subchip_81240BC(void) {
    struct SubResult res = subchip_submenu_tick(G(SubMenu, R5));
    R0 = res.r0;
    SET_FLAGS_NZ(res.nz_seed);
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_81240D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_subchip_81240D0(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_submenu_ConfirmExitAndFade_811FB64_result_submenu_subchip_81240D0;
/* register form: generated wrapper: submenu_ConfirmExitAndFade_811FB64 has no typed C interface yet */
static inline call_submenu_ConfirmExitAndFade_811FB64_result_submenu_subchip_81240D0 call_submenu_ConfirmExitAndFade_811FB64_submenu_subchip_81240D0(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_ConfirmExitAndFade_811FB64);
    return (call_submenu_ConfirmExitAndFade_811FB64_result_submenu_subchip_81240D0){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_submenu_subchip_81240D0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_subchip_81240D0 call_PlaySoundEffect_submenu_subchip_81240D0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_subchip_81240D0){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r5, r8, r9, r10, r11, r12; } call_sub_81245D4_result;
/* register form: generated wrapper: mapObj_interactDispatch_81245D4 has no typed C interface yet */
static inline call_sub_81245D4_result call_sub_81245D4(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(mapObj_interactDispatch_81245D4);
    return (call_sub_81245D4_result){ R2, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result_submenu_subchip_81240D0;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result_submenu_subchip_81240D0 call_menu_moveCursorUpDown_811FA22_submenu_subchip_81240D0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result_submenu_subchip_81240D0){ R0, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r5; } call_sub_81244EC_result;
/* register form: generated wrapper: submenu_subchip_tickOamAndAdvanceAnimTable_81244EC has no typed C interface yet */
static inline call_sub_81244EC_result call_sub_81244EC(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_subchip_tickOamAndAdvanceAnimTable_81244EC);
    return (call_sub_81244EC_result){ R5 };
}

/* Sub-chip submenu handler.
 * state (r5): sub-chip submenu state struct.
 *   +0x0C: u8  option_count  (number of sub-chip options; 0 = none)
 *   +0x14: u16 cursor_index  (currently highlighted option)
 * toolkit (r10): game toolkit pointer.
 *
 * Handles Start/B (exit), A (jack-in), and Up/Down (cursor movement). */
static void submenu_subchip_handle(SubMenu *state, u32 r2_in, u32 r4_in,
                                   u32 r6_in, u32 r7_in, Toolkit *toolkit) {
    /* Start or B → confirm exit and fade out */
    if (!call_IsButtonPressed_submenu_subchip_81240D0(JOYPAD_START | JOYPAD_B)) {
        call_submenu_ConfirmExitAndFade_811FB64_result_submenu_subchip_81240D0 fade =
            call_submenu_ConfirmExitAndFade_811FB64_submenu_subchip_81240D0(8, r2_in, (u32)(uintptr_t)state);
        call_sub_81244EC(G(SubMenu, fade.r5));
        return;
    }

    /* A pressed and this option slot exists → attempt jack-in */
    if (state->SubStateOffset != 0 && !call_IsButtonPressed_submenu_subchip_81240D0(JOYPAD_A)) {
        u16 cursor = state->SelectedIndex;
        /* unk_201C400[cursor*2 + 1]: non-zero means the slot has a sub-chip */
        if (unk_201C400[cursor * 2 + 1] == 0) {
            /* Empty slot – play "can't jack in" sound */
            call_PlaySoundEffect_result_submenu_subchip_81240D0 snd =
                call_PlaySoundEffect_submenu_subchip_81240D0(SOUND_CANT_JACK_IN, r2_in);
            call_sub_81244EC(G(SubMenu, snd.r5));
            return;
        }
        /* Filled slot – execute jack-in routine and play select sound */
        call_sub_81245D4_result s5d4 = call_sub_81245D4(r4_in, (u32)(uintptr_t)state);
        call_PlaySoundEffect_result_submenu_subchip_81240D0 snd =
            call_PlaySoundEffect_submenu_subchip_81240D0(SOUND_MENU_SELECT, s5d4.r2);
        call_sub_81244EC(G(SubMenu, snd.r5));
        return;
    }

    /* Up/Down cursor movement: needs joypad state and more than 1 option */
    Joypad *joypad = toolkit->JoypadPtr;
    u16 held   = joypad->LowSensitivityHeld;
    u32 count  = state->SubStateOffset;

    if (count > 1) {
        u16 current = state->SelectedIndex;
        call_menu_moveCursorUpDown_811FA22_result_submenu_subchip_81240D0 mv =
            call_menu_moveCursorUpDown_811FA22_submenu_subchip_81240D0(
                held, count, 1, current,
                r4_in, (u32)(uintptr_t)state, r6_in, r7_in);
        ST16(mv.r5 + 0x14, mv.r0);
        call_sub_81244EC(G(SubMenu, mv.r5));
    } else {
        call_sub_81244EC(state);
    }
}

/* submenu_subchip_81240D0(r2, r4, r5, r6, r7, r10) → r5 r8 r9 r10 r11 r12 */
Next submenu_subchip_81240D0(void) {
    submenu_subchip_handle(G(SubMenu, R5), R2, R4, R6, R7, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_8124134 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_submenu_subchip_8124134(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

enum {
    CHATBOX_OPEN_MASK = 0x80,
    SUBCHIP_RESUME_OFFSET = 4,
};

/* Restore the subchip menu state once the chatbox closes. */
static void resume_subchip_menu_if_chatbox_closed(SubMenu *state) {
    if (call_chatbox_mask_eFlags2009F38_submenu_subchip_8124134(CHATBOX_OPEN_MASK))
        state->JumpOffset02 = SUBCHIP_RESUME_OFFSET;
}

/* submenu_subchip_8124134: r5 = state; no outputs. */
Next submenu_subchip_8124134(void) {
    resume_subchip_menu_if_chatbox_closed(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_dispatch_8124144 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_submenu_subchip_dispatch_8124144;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_submenu_subchip_dispatch_8124144 call_chatbox_mask_eFlags2009F38_submenu_subchip_dispatch_8124144(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_submenu_subchip_dispatch_8124144){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; } call_chatbox_GetState_8045F4C_result;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result call_chatbox_GetState_8045F4C(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result){ R0, R1 };
}

/* UnkSubMenu field offsets used by this function. */
#define SUBMENU_HANDLER_INDEX   0x03  /* byte: offset into the handler table */
#define SUBMENU_NEXT_STATE      0x02  /* byte: next state, set to 4 */
#define SUBMENU_FLAGS           0x11  /* byte: bit 0 selects the handler path */

/* Register form: jumps to a handler through its code address. The parameters
 * set the argument registers: r0 = handler address, r1 = table index,
 * r2 = caller's r2, r3/r4 = 0 (not read by the handler), r5 = state pointer. */
static void call_substate_handler(u32 handler, u32 table_index, u32 r2, u32 r3, u32 r4, u32 state) {
    GUEST_CALL_ADDR(handler);
}

/* Looks up the handler for the state's handler index and calls it with
 * r5 = state. The table index is the raw byte, not scaled, as in the original. */
static void run_substate_handler(Rec_submenu_subchip_dispatch_state *state, u32 r2) {
    u32 table_index = state->unk_03;
    u32 handler = jt_8124188[table_index / sizeof(*jt_8124188)];
    call_substate_handler(handler, table_index, r2, 0, 0, (uintptr_t)state);
}

/* Chooses between running the state's handler and moving to state 4 based on
 * the chatbox flags. Returns the state pointer; the handler path returns with
 * r5 = state, as the original does. */
static u32 submenu_subchip_dispatch(Rec_submenu_subchip_dispatch_state *state, u32 r2) {
    /* Bit 0 of the flags set: always run the handler. */
    if (state->unk_11 & 1) {
        run_substate_handler(state, r2);
        return (uintptr_t)state;
    }

    /* Chatbox flag 0x80 must be set, otherwise nothing happens. */
    if (call_chatbox_mask_eFlags2009F38_submenu_subchip_dispatch_8124144(0x80).r0 == 0)
        return (uintptr_t)state;

    /* Chatbox flag 0x10 set: move to state 4. */
    if (!call_chatbox_mask_eFlags2009F38_submenu_subchip_dispatch_8124144(0x10).z) {
        state->unk_02 = 4;
        return (uintptr_t)state;
    }

    /* Chatbox flag 0x20 must be set, otherwise nothing happens. */
    if (call_chatbox_mask_eFlags2009F38_submenu_subchip_dispatch_8124144(0x20).z)
        return (uintptr_t)state;

    /* Chatbox state clear: run the handler. Otherwise move to state 4. */
    if (call_chatbox_GetState_8045F4C().r0 == 0) {
        run_substate_handler(state, r2);
        return (uintptr_t)state;
    }

    state->unk_02 = 4;
    return (uintptr_t)state;
}

/* Thin adapter: r5 = state pointer in and out; r2 is read as an input. */
Next submenu_subchip_dispatch_8124144(void) {
    R5 = submenu_subchip_dispatch(G(Rec_submenu_subchip_dispatch_state, R5), R2);
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_81241A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_submenu_subchip_81241A0(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void chatbox_run_text_script(u32 script_idx, u32 runner_arg_a, u32 runner_arg_b);
/* generated wrapper: chatbox_runScript201C100_812474C calls its typed function chatbox_run_text_script directly (C values, no guest registers) */
static inline SubMenu *call_chatbox_runScript201C100_812474C_submenu_subchip_81241A0(u32 script_idx, u32 runner_arg_a, SubMenu *runner_arg_b) {
    chatbox_run_text_script(script_idx, runner_arg_a, (u32)(uintptr_t)runner_arg_b);
    return runner_arg_b;
}

typedef struct { u32 r5, r7; } call_scoreboard_buildScoreBcdTilemap_8120900_result;
/* register form: generated wrapper: scoreboard_buildScoreBcdTilemap_8120900 has no typed C interface yet */
static inline call_scoreboard_buildScoreBcdTilemap_8120900_result call_scoreboard_buildScoreBcdTilemap_8120900(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(scoreboard_buildScoreBcdTilemap_8120900);
    return (call_scoreboard_buildScoreBcdTilemap_8120900_result){ R5, R7 };
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_submenu_subchip_81241A0(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsHword(u32 navi, u32 field_offset, u32 value) {
    set_cur_pet_navi_stats_hword(navi, field_offset, value);
}

#define MENU_STATE      0x02  /* u8: submenu state */
#define MENU_FLAGS      0x11  /* u8: bit 0 set while healing is in progress */
#define MENU_HEAL_LEFT  0x16  /* u16: HP still to be restored */
#define MENU_CUR_HP     0x18  /* u16 */
#define MENU_MAX_HP     0x1A  /* u16 */

#define HEAL_FLAG_STARTED      1
#define HEAL_STATE_DONE        0x10
#define HEAL_SCRIPT_RECOVERED  8
#define HEAL_SCRIPT_FULL_HP    9
#define NAVI_STAT_CUR_HP       0x40

/* One frame of a SubChip's HP recovery: move HP from the remaining heal amount
 * to the navi (1 per frame, or all of it when B is pressed), redraw the HP
 * counter and save the new HP to the current navi's stats. */
static void update_subchip_heal(SubMenu *menu, Toolkit *toolkit, u32 sound_r2) {
    u32 step = 1;
    Joypad *joypad = toolkit->JoypadPtr;

    if (joypad->Pressed & JOYPAD_B)
        step = menu->HealAmountLeft;

    /* play the recovery sound once when healing starts */
    u32 flags = menu->ExitFlags;
    if (!(flags & HEAL_FLAG_STARTED)) {
        menu->ExitFlags = flags | HEAL_FLAG_STARTED;
        call_PlaySoundEffect_submenu_subchip_81241A0(SOUND_UNK_8A, sound_r2);
    }

    u32 script = HEAL_SCRIPT_RECOVERED;

    /* this step uses up the rest of the heal amount */
    if (menu->HealAmountLeft <= step)
        menu->JumpOffset02 = HEAL_STATE_DONE;

    u32 new_hp = (u16)menu->ScrollX + step;
    u32 max_hp = (u16)menu->ScrollXPrev;
    if (new_hp <= max_hp) {
        menu->ScrollX = new_hp;
        menu->HealAmountLeft = menu->HealAmountLeft - step;
    } else {
        /* HP is capped at the maximum, which also ends the healing */
        menu->ScrollX = max_hp;
        menu->JumpOffset02 = HEAL_STATE_DONE;
        script = HEAL_SCRIPT_FULL_HP;
    }

    if (menu->JumpOffset02 == HEAL_STATE_DONE) {
        menu = call_chatbox_runScript201C100_812474C_submenu_subchip_81241A0(script, step, menu);
        menu->ExitFlags = menu->ExitFlags & ~HEAL_FLAG_STARTED;
    }

    /* draw "current / max" HP */
    call_scoreboard_buildScoreBcdTilemap_8120900(
        A_unk_201C4B0, (u16)menu->ScrollX, (u16)menu->ScrollXPrev,
        0x3091E0, 2, 3);

    u32 navi = call_GetCurPETNavi_submenu_subchip_81241A0();
    call_SetCurPETNaviStatsHword(navi, NAVI_STAT_CUR_HP, (u16)menu->ScrollX);
}

/* submenu_subchip_81241A0(r5 = submenu state, r10 = toolkit, r2 = passed to PlaySoundEffect) */
/* register form: r4, r6 and r7 are preserved for the caller, but the call wrappers
 * and callees overwrite them, so they are saved and restored around the call. */
Next submenu_subchip_81241A0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_subchip_heal(G(SubMenu, R5), G(Toolkit, R10), R2);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_8124230 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void chatbox_run_text_script(u32 script_idx, u32 runner_arg_a, u32 runner_arg_b);
/* generated wrapper: chatbox_runScript201C100_812474C calls its typed function chatbox_run_text_script directly (C values, no guest registers) */
static inline u32 call_chatbox_runScript201C100_812474C_submenu_subchip_8124230(u32 script_idx, u32 runner_arg_a, u32 runner_arg_b) {
    chatbox_run_text_script(script_idx, runner_arg_a, runner_arg_b);
    return runner_arg_b;
}

/* Sets EVENT_170A, points the toolkit's S2001c04 slot at 0x1770, marks the subchip
 * state (+2 = 0x10), then runs chatbox script 10 with the state's halfword at +0x10
 * stored into the chatbox. Returns the script call's r5 unchanged. */
static u32 submenu_subchip_core(u32 state, Toolkit *toolkit) {
    call_SetEventFlagFromImmediate(0x17, 0xA);            /* EVENT_170A: r0 = 0x17, r1 = 10 */

    S2001c04 *s2001c04 = toolkit->S2001c04_Ptr;
    s2001c04->EncounterGate = 0x1770;

    ST8(state + 2, 0x10);

    Chatbox *chatbox = toolkit->ChatboxPtr;
    chatbox->TextParam1 = LD16(state + 0x10);

    return call_chatbox_runScript201C100_812474C_submenu_subchip_8124230(0xA, (uintptr_t)chatbox, state);
}

/* submenu_subchip_8124230(r5 = state, r10 = toolkit) -> r5 */
Next submenu_subchip_8124230(void) {
    u32 entry_r4 = R4;
    R5 = submenu_subchip_core(R5, G(Toolkit, R10));
    /* register form: the chatbox wrapper leaves R4 = chatbox pointer, but the original
     * pops its saved r4 on return, so restore the entry value. */
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_812425C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_submenu_subchip_812425C(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void chatbox_run_text_script(u32 script_idx, u32 runner_arg_a, u32 runner_arg_b);
/* generated wrapper: chatbox_runScript201C100_812474C calls its typed function chatbox_run_text_script directly (C values, no guest registers) */
static inline u32 call_chatbox_runScript201C100_812474C_submenu_subchip_812425C(u32 script_idx, u32 runner_arg_a, u32 runner_arg_b) {
    chatbox_run_text_script(script_idx, runner_arg_a, runner_arg_b);
    return runner_arg_b;
}

/* Run the subchip chatbox script for a state. Sets EVENT_1709, marks the
 * state active (+2 = 0x10), copies the state's +0x10 halfword into the
 * chatbox, then runs chatbox script 0xA. Returns the state pointer as the
 * chatbox script left it in r5. */
static u32 run_subchip_chatbox_script(u32 state) {
    call_SetEventFlagFromImmediate_submenu_subchip_812425C(0x17, 9);            /* EVENT_1709 */
    ST8(state + 2, 0x10);

    Chatbox *chatbox = eToolkit.ChatboxPtr;
    u32 value = LD16(state + 0x10);
    chatbox->TextParam1 = value;

    u32 result =
        call_chatbox_runScript201C100_812474C_submenu_subchip_812425C(0xA, (uintptr_t)chatbox, state);
    return result;
}

/* submenu_subchip_812425C(r5 = state) -> r5
 * The original pushes and pops r4, so r4 is restored on return. */
Next submenu_subchip_812425C(void) {
    u32 saved_r4 = R4;
    R5 = run_subchip_chatbox_script(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_812427C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_submenu_subchip_812427C(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void chatbox_run_text_script(u32 script_idx, u32 runner_arg_a, u32 runner_arg_b);
/* generated wrapper: chatbox_runScript201C100_812474C calls its typed function chatbox_run_text_script directly (C values, no guest registers) */
static inline u32 call_chatbox_runScript201C100_812474C_submenu_subchip_812427C(u32 script_idx, u32 runner_arg_a, u32 runner_arg_b) {
    chatbox_run_text_script(script_idx, runner_arg_a, runner_arg_b);
    return runner_arg_b;
}

/* Subchip submenu setup: sets EVENT_170B, points the subchip at 0x1770,
 * marks the menu state, and runs chatbox script 0x0A with the state's 16-bit value.
 * Returns the r5 the chatbox script leaves behind. */
static u32 submenu_subchip_setup(u32 state) {
    call_SetEventFlagFromImmediate_submenu_subchip_812427C(0x17, 0xB);      /* movflag EVENT_170B */

    S2001c04 *subchip = eToolkit.S2001c04_Ptr;
    subchip->EncounterGateFlag = 0x1770;
    subchip->OptCurBattleDataPtr = subchip->Unk_1c;
    ST8(state + 2, 0x10);

    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = LD16(state + 0x10);
    return call_chatbox_runScript201C100_812474C_submenu_subchip_812427C(0xA, (uintptr_t)chatbox, state);
}

/* submenu_subchip_812427C: r5 = state -> r5 */
Next submenu_subchip_812427C(void) {
    u32 saved_r4 = R4;                              /* original pushes/pops r4 */
    R5 = submenu_subchip_setup(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_81242AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_submenu_subchip_81242AC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

typedef struct { u32 r1, r2, r3, r5, r6; bool c, v; } call_chatbox_runScript201C100_812474C_result_submenu_subchip_81242AC;
/* register form: generated wrapper: chatbox_runScript201C100_812474C has no typed C interface yet */
static inline call_chatbox_runScript201C100_812474C_result_submenu_subchip_81242AC call_chatbox_runScript201C100_812474C_submenu_subchip_81242AC(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript201C100_812474C);
    return (call_chatbox_runScript201C100_812474C_result_submenu_subchip_81242AC){ R1, R2, R3, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* submenu_subchip_81242AC: closes the subchip submenu. Sets the submenu state byte, queues
 * the chatbox script (window value from state+0x10), then starts the map fade.
 * Returns fade parameter 2 (0xFF), which the original leaves in r0. */
static u32 submenu_subchip_close(u32 state) {
    const u32 fade_param2 = 0xFF;

    call_SetEventFlagFromImmediate_submenu_subchip_81242AC(0x17, 8);      /* movflag EVENT_1708 */
    ST8(state + 2, 0x14);                         /* submenu state byte */

    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = LD16(state + 0x10);
    call_chatbox_runScript201C100_812474C_submenu_subchip_81242AC(0xA, (uintptr_t)chatbox, state);

    GameState *game_state = eToolkit.GameStatePtr;
    game_state->EnterMapFadeParam1 = 0xC;
    game_state->EnterMapFadeParam2 = fade_param2;
    return fade_param2;
}

/* sub_81242AC(r5 = submenu state) -> r0. The original pushes and pops r4, so the
 * adapter saves r4 on entry and restores it before returning. C and V are left by
 * the chatbox call; SET_FLAGS_NZ only sets N and Z, as MOVS does. */
Next submenu_subchip_81242AC(void) {
    u32 saved_r4 = R4;
    R0 = submenu_subchip_close(R5);
    R4 = saved_r4;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_81242D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

typedef struct { u32 r2, r3, r4; Rec_update_score_tilemap_scoreboard *r5; u32 r6, r7; } call_TakeItem_result;
/* register form: generated wrapper: TakeItem has no typed C interface yet */
static inline call_TakeItem_result call_TakeItem(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TakeItem);
    return (call_TakeItem_result){ R2, R3, R4, G(Rec_update_score_tilemap_scoreboard, R5), R6, R7 };
}

typedef struct { u32 r4; Rec_update_score_tilemap_scoreboard *r5; u32 r6, r7; } call_buildKeyItemFlagsTable_8124384_result;
/* register form: generated wrapper: buildKeyItemFlagsTable_8124384 has no typed C interface yet */
static inline call_buildKeyItemFlagsTable_8124384_result call_buildKeyItemFlagsTable_8124384(void) {
    GUEST_CALL(buildKeyItemFlagsTable_8124384);
    return (call_buildKeyItemFlagsTable_8124384_result){ R4, G(Rec_update_score_tilemap_scoreboard, R5), R6, R7 };
}

typedef struct { u32 r5; } call_sub_8124870_result;
/* register form: generated wrapper: sub_8124870 has no typed C interface yet */
static inline call_sub_8124870_result call_sub_8124870(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8124870);
    return (call_sub_8124870_result){ R5 };
}

/* Submenu subchip update. If the chatbox mask flag 0x80 is clear, set the
 * submenu state to 4, take the selected item, and step the cursor index down
 * by one unless it would drop below the stored limit. Then run the closing
 * update. Returns the state pointer as the final update leaves it in r5. */
static u32 submenu_subchip_update(u32 state) {
    if (call_chatbox_mask_eFlags2009F38(0x80) == 0) {
        ST8(state + 2, 4);

        u32 selectedItem = LD16(state + 0x10);
        state = (u32)(uintptr_t)call_TakeItem(selectedItem, 1).r5;
        state = (u32)(uintptr_t)call_buildKeyItemFlagsTable_8124384().r5;

        s32 cursor = LD8(state + 0xC) - 1;
        s32 limit = LD8(state + 0x14);
        if (cursor < limit) {
            ST8(state + 0x14, cursor);
        }
    }
    return call_sub_8124870(state).r5;
}

/* submenu_subchip_81242D8: r5 = state pointer -> r5 */
Next submenu_subchip_81242D8(void) {
    R5 = submenu_subchip_update(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_8124308 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_submenu_subchip_8124308;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_submenu_subchip_8124308 call_chatbox_mask_eFlags2009F38_submenu_subchip_8124308(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_submenu_subchip_8124308){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_TakeItem_result_submenu_subchip_8124308;
/* register form: generated wrapper: TakeItem has no typed C interface yet */
static inline call_TakeItem_result_submenu_subchip_8124308 call_TakeItem_submenu_subchip_8124308(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TakeItem);
    return (call_TakeItem_result_submenu_subchip_8124308){ R2, R3, R4, R5, R6, R7 };
}

void fill_key_item_table(void);
/* generated wrapper: buildKeyItemFlagsTable_8124384 calls its typed function fill_key_item_table directly (C values, no guest registers) */
static inline void call_buildKeyItemFlagsTable_8124384_submenu_subchip_8124308(void) {
    fill_key_item_table();
}

typedef struct { u32 r2, r3, r5; bool c, v; } call_SetScreenFade_result_submenu_subchip_8124308;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_submenu_subchip_8124308 call_SetScreenFade_submenu_subchip_8124308(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_submenu_subchip_8124308){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of submenu_subchip: the two result registers, plus a value whose N/Z
 * matches the flags the original leaves behind (set by the adapter). */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nz_value;
} SubchipMenuResult;

enum {
    SUBMENU_CHATBOX_MASK   = 0x80,  /* flag checked by chatbox_mask_eFlags2009F38 */
    SUBMENU_ITEM_ID        = 0x10,  /* u16: item to take from the inventory */
    SUBMENU_COUNT          = 0x0C,  /* u8: count, decremented on success */
    SUBMENU_LIMIT          = 0x14,  /* u8: upper bound for the decremented count */
    SUBMENU_FLAGS_submenu_subchip_8124308          = 0x11,  /* u8: bit 1 set on success */
    SUBMENU_STATE_submenu_subchip_8124308          = 0x02   /* u8: next menu state, set to 0x18 on success */
};

/* submenu_subchip_8124308 body. state = the submenu struct pointer (r5).
 * If the chatbox mask is set, returns early with the mask call's result. */
static SubchipMenuResult submenu_subchip(Rec_submenu_subchip_state *state) {
    SubchipMenuResult out;
    call_chatbox_mask_eFlags2009F38_result_submenu_subchip_8124308 mask;
    s32 count;
    s32 limit;
    u8 flags;

    mask = call_chatbox_mask_eFlags2009F38_submenu_subchip_8124308(SUBMENU_CHATBOX_MASK);
    if (!mask.z) {
        /* Mask is set: exit with the mask call's r0, r1 and N/Z. Z is clear
         * here, so N alone decides the value. */
        out.r0 = mask.r0;
        out.r1 = mask.r1;
        out.nz_value = mask.n ? 0x80000000u : 1u;
        return out;
    }

    /* Take one of the item and refresh the key item flag table. */
    call_TakeItem_submenu_subchip_8124308(state->unk_10, 1);
    call_buildKeyItemFlagsTable_8124384_submenu_subchip_8124308();

    /* Decrement the count, and clamp it down to the limit if it is below it. */
    count = (u32)state->unk_0C - 1;
    limit = state->unk_14;
    if (count < limit)
        state->unk_14 = count;

    /* Fade the screen, then mark the flag bit and set the next state. */
    call_SetScreenFade_submenu_subchip_8124308(0x0C, 0x0C);
    flags = state->unk_11;
    flags |= 2;
    state->unk_11 = flags;
    state->unk_02 = 0x18;

    out.r0 = 0x18;
    out.r1 = 2;
    out.nz_value = 0x18;
    return out;
}

/* submenu_subchip_8124308(r5 = state) -> r0, r1, flags */
Next submenu_subchip_8124308(void) {
    SubchipMenuResult res = submenu_subchip(G(Rec_submenu_subchip_state, R5));
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_NZ(res.nz_value);
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_8124340 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_submenu_subchip_8124340;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_submenu_subchip_8124340 call_IsScreenFadeActive_submenu_subchip_8124340(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_submenu_subchip_8124340){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte 1 of the submenu state is its current step. */
#define SUBMENU_STEP_OFFSET 1
#define SUBMENU_SUBCHIP_NEXT_STEP 8

typedef struct {
    u32 r0;       /* r0 as left on return */
    u32 nzValue;  /* value that the final N/Z flags reflect */
} SubchipFadeResult;

/* Subchip submenu step: advance to step 8 when IsScreenFadeActive returns Z clear.
 * Otherwise the state is left untouched and the callee's r0 and flags pass through. */
static SubchipFadeResult advance_subchip_submenu_after_fade_check(SubMenu *state) {
    call_IsScreenFadeActive_result_submenu_subchip_8124340 fade = call_IsScreenFadeActive_submenu_subchip_8124340();
    SubchipFadeResult result;

    if (fade.z) {
        result.r0 = fade.r0;
        result.nzValue = 0;  /* Z set, N clear */
        return result;
    }

    state->JumpOffset01 = SUBMENU_SUBCHIP_NEXT_STEP;
    result.r0 = SUBMENU_SUBCHIP_NEXT_STEP;
    result.nzValue = SUBMENU_SUBCHIP_NEXT_STEP;
    return result;
}

/* submenu_subchip_8124340(r5 = submenu state) -> r0, N/Z; r1, r3, C, V come from the callee */
Next submenu_subchip_8124340(void) {
    SubchipFadeResult result = advance_subchip_submenu_after_fade_check(G(SubMenu, R5));
    R0 = result.r0;
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_8124350 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC_result;
/* register form: generated wrapper: submenu_subchip_tickOamAndAdvanceAnimTable_81244EC has no typed C interface yet */
static inline call_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC_result call_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_subchip_tickOamAndAdvanceAnimTable_81244EC);
    return (call_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC_result){ R5 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_submenu_subchip_8124350;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_submenu_subchip_8124350 call_entity_runAllUpdateHandlers_80465BC_submenu_subchip_8124350(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_submenu_subchip_8124350){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_submenu_subchip_8124350;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_submenu_subchip_8124350 call_battle_updateEStructSprites_80465F8_submenu_subchip_8124350(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_submenu_subchip_8124350){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_submenu_subchip_8124350(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_battle_resetEStructRecords_8046664_result;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result call_battle_resetEStructRecords_8046664(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result){ R3, R4, R5, R6, R7 };
}

u32 clear_pet_menu_data_flag(u32 clear_mask);
/* generated wrapper: ClearPETMenuDataFlag calls its typed function clear_pet_menu_data_flag directly (C values, no guest registers) */
static inline void call_ClearPETMenuDataFlag(u32 clear_mask) {
    clear_pet_menu_data_flag(clear_mask);
}

void exit_to_map(Toolkit *toolkit_addr);
/* generated wrapper: next_exitToMap_811F728 calls its typed function exit_to_map directly (C values, no guest registers) */
static inline void call_next_exitToMap_811F728(void) {
    exit_to_map(&eToolkit);
}

u32 pet_menuExitToMap(Toolkit *toolkit_addr);
/* generated wrapper: pet_menuExitToMap_811F708 calls its typed function pet_menuExitToMap directly (C values, no guest registers) */
static inline void call_pet_menuExitToMap_811F708(void) {
    pet_menuExitToMap(&eToolkit);
}

/* Exit bits in the submenu state: the byte at +0x11 picks which exit path runs. */
#define SUBCHIP_EXIT_FLAGS_OFFSET 0x11
#define SUBCHIP_EXIT_TO_NEXT_FLAG 0x02

/* Per-frame update of the submenu subchip. Ticks the OAM/animation table and
 * the entity update handlers. Unless the screen-fade check returns early, it
 * resets the e-structs and leaves to the map, choosing the exit from the flag
 * byte in the state. */
static void submenu_subchip_frame(SubMenu *state) {
    call_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC(state);
    call_entity_runAllUpdateHandlers_80465BC_submenu_subchip_8124350();
    call_battle_updateEStructSprites_80465F8_submenu_subchip_8124350();

    /* Return early while the fade check leaves Z set (the original's beq). */
    if (call_IsScreenFadeActive_submenu_subchip_8124350())
        return;

    /* The reset call returns r5 after its own changes; the flag byte is read from that. */
    state = G(SubMenu, call_battle_resetEStructRecords_8046664().r5);

    u32 exitFlags = state->ExitFlags;
    if (exitFlags & SUBCHIP_EXIT_TO_NEXT_FLAG) {
        call_ClearPETMenuDataFlag(1);
        call_next_exitToMap_811F728();
    } else {
        call_pet_menuExitToMap_811F708();
    }
}

/* submenu_subchip_8124350(r5 = state) -> r5, r8-r12 as left by the callees */
Next submenu_subchip_8124350(void) {
    submenu_subchip_frame(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── buildKeyItemFlagsTable_8124384 ── */
/* Register-form call helpers for game functions outside this file */

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill_by_byte(u8 *addr, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(addr, num_bytes);
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_check_key_item(u32 item_id) {
    return check_key_item_CheckKeyItem(item_id, &eToolkit).r0;
}

enum {
    KEY_ITEM_TABLE_BYTES = 16,
    FIRST_TRACKED_KEY_ITEM = 0x80,
    LAST_TRACKED_KEY_ITEM = 0x85
};

/* Record each tracked key item's ID and ownership flag as consecutive bytes. */
void fill_key_item_table(void) {
    u8 *table = unk_201C400;
    call_zero_fill_by_byte(table, KEY_ITEM_TABLE_BYTES);

    u32 offset = 0;
    for (u32 item = FIRST_TRACKED_KEY_ITEM; item <= LAST_TRACKED_KEY_ITEM; item++) {
        u32 owned = call_check_key_item(item);
        table[offset++] = item;
        table[offset++] = owned;
    }
}

Next buildKeyItemFlagsTable_8124384(void) {
    fill_key_item_table();
    RETURN_TO_CALLER();
}

/* ── subchip_initGfx_81243B0 ── */
/* ------------------------------------------------------------------
 * Subchip graphics initialisation.
 *
 * Builds a table of "init refs" at eDecompInitRefsBuffer from a static template
 * table: each template entry is { source ptr, size, word, word } and
 * becomes { getKeyedTableEntry_811FB84(ptr, size), word, word } in the output table,
 * terminated by a 0 word. The ref tables are then decompressed and
 * the subchip background tiles are copied into the text layer.
 * ------------------------------------------------------------------ */

/* register form: calls getKeyedTableEntry_811FB84 outside this file, which has no typed C interface yet */
static u32 make_gfx_ref(u32 source, u32 size) {
    R0 = source;
    R1 = size;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return R0;
}

/* register form: calls decompAndCopyData outside this file, which has no typed C interface yet */
static void decomp_and_copy(u32 *table) {
    R0 = (u32)(uintptr_t)table;
    GUEST_CALL(decompAndCopyData);
}

void decompress_navi_graphic(u32 bank_table, u8 *dest_buf, u32 *out_buf);
/* generated wrapper: battle_loadTileGridByNavi_8123300 calls its typed function decompress_navi_graphic directly (C values, no guest registers) */
static inline void call_setup_text_script(u32 comp_texts, u8 *text_script, u32 *decomp_buffer) {
    decompress_navi_graphic(comp_texts, text_script, decomp_buffer);
}

/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet.
 * The game's ABI passes the 5th/6th arguments in r4/r5. */
static void copy_background_tiles_subchip_initGfx_81243B0(u32 j, u32 i, u32 which_tile_block_32x32,
                                  u32 tile_ids, u32 j_size, u32 i_size) {
    R0 = j;
    R1 = i;
    R2 = which_tile_block_32x32;
    R3 = tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
}

static void subchip_initGfx_init(void) {
    u32 refs = A_eDecompInitRefsBuffer;   /* output table, fed to decompAndCopyData below */
    u32 template = A_off_8124450; /* 3 entries of { ptr, size, word, word } */

    u32 out = 0;
    for (u32 in = 0; in < 0x30; in += 16) {
        u32 source = LD32(template + in);
        u32 size = LD32(template + in + 4);
        ST32(refs + out, make_gfx_ref(source, size));
        out += 4;
        /* the two trailing words of each entry are copied unchanged */
        for (u32 k = 0; k < 2; k++) {
            ST32(refs + out, LD32(template + in + 8 + k * 4));
            out += 4;
        }
    }
    ST32(refs + out, 0); /* terminate the ref table */

    decomp_and_copy(G(u32, refs));
    decomp_and_copy(byte_8124488);

    call_setup_text_script(A_off_8124410, eTextScript201C100, G(u32, A_eDecompBuffer2013A00));

    copy_background_tiles_subchip_initGfx_81243B0(0, 0, 1, A_eTextScript201BA00, 0x1E, 0x14);
}

/* subchip_initGfx_81243B0() -> r4 r5 r6 r7 (all preserved; the original
 * pushes r4-r7, works in them, and pops the saved values back) */
Next subchip_initGfx_81243B0(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    subchip_initGfx_init();
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_tickOamAndAdvanceAnimTable_81244EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC call_battleObject_queueOamFromTableRow_811FAF4_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC){ R0, R2, R3, R5, R6, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result call_battleObject_advanceAnimTableBy0xFF_8120CC8(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result){ result.index, result.byte };
}

/* submenu_subchip_tickOamAndAdvanceAnimTable_81244EC: 081244EC-0812453C THUMB
 *
 * Per-frame tick for a subchip menu object (r5). If its draw flag (+0xC) is set,
 * queue one OAM entry for the current animation row. Then count down the frame
 * timer (+0x12). When it reaches zero, advance the animation table and store its
 * new state back into the object.
 *
 * Returns the object pointer to keep in r5. The queue routine returns its own r5,
 * and the original keeps using that value for the rest of the function. */
static u32 tick_subchip_oam_and_anim(SubMenu *obj) {
    if (obj->SubStateOffset == 0)
        return (u32)(uintptr_t)obj;

    /* Queue this object's OAM entry: attr0 = 0x40000 | (anim row * 0x10 + 0x30). */
    call_battleObject_queueOamFromTableRow_811FAF4_result_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC queued =
        call_battleObject_queueOamFromTableRow_811FAF4_submenu_subchip_tickOamAndAdvanceAnimTable_81244EC(
            0x40000 | ((u32)obj->SelectedIndex * 0x10 + 0x30),
            0x10002,
            obj->YesNoCursor,
            A_byte_8123F34,
            0x40000000);
    obj = G(SubMenu, queued.r5);

    /* Count down the frame timer. Keep the decremented value even when it is zero. */
    u32 frames_left = (u32)obj->RowIndex - 1;
    obj->RowIndex = frames_left;
    if (frames_left != 0)
        return (u32)(uintptr_t)obj;

    /* Timer expired: advance the animation table, starting from the queue result. */
    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result advanced =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8(queued.r0, dword_8123F3C);
    obj->YesNoCursor = advanced.index;
    obj->RowIndex = advanced.byte;
    return (u32)(uintptr_t)obj;
}

/* submenu_subchip_tickOamAndAdvanceAnimTable_81244EC: r5 = object -> r5 */
Next submenu_subchip_tickOamAndAdvanceAnimTable_81244EC(void) {
    /* register form: the queue wrapper leaves r4 holding its argument (0x40000000);
     * the original pops the entry value of r4 back from the stack before returning. */
    u32 entry_r4 = R4;
    R5 = tick_subchip_oam_and_anim(G(SubMenu, R5));
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── chatbox_renderNextChar_812453C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_sub_812453C;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_sub_812453C call_renderTextGfx_8045F8C_sub_812453C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_sub_812453C){ R0, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_sub_8124588_result;
/* register form: generated wrapper: submenu_subchip_drawTiles_8124588 has no typed C interface yet */
static inline call_sub_8124588_result call_sub_8124588(Rec_refresh_text_box_box *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_subchip_drawTiles_8124588);
    return (call_sub_8124588_result){ R5 };
}

/* Text box refresh (chatbox_renderNextChar_812453C). Clears the "drawn" byte at +0xE. If the box is
 * active (+0xC != 0), it looks up a per-box value in a table indexed by +0x14, stores
 * it at +0xF, and re-renders the box's text. Either way it finishes by calling
 * submenu_subchip_drawTiles_8124588 on the box, which returns the box pointer in r5. */
static u32 refresh_text_box(Rec_refresh_text_box_box *box) {
    box->unk_0E = 0;
    if (box->unk_0C != 0) {
        u32 table_index = (u32)box->unk_14 << 1;
        u32 tile_value = (u32)unk_201C400[table_index] - 0x80u;
        box->unk_0F = tile_value;

        /* Render the text: script, buffer, VRAM 0x6007000, width 0xB, mode 3. */
        call_renderTextGfx_8045F8C_result_sub_812453C render = call_renderTextGfx_8045F8C_sub_812453C(
            A_eTextScript201C100, tile_value, A_unk_201AA00, 0x6007000,
            0xB, 3, A_textFontGlyphTiles_86A5D60, 0);
        box->unk_0E = render.r0;
    }

    return call_sub_8124588(box).r5;
}

Next chatbox_renderNextChar_812453C(void) {
    /* The text renderer clobbers r4, r6 and r7 (they are its arguments), so save
     * the caller's values and restore them afterwards, as the original's push/pop does. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = refresh_text_box(G(Rec_refresh_text_box_box, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_drawTiles_8124588 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline void call_call_sub_3005EBA_sub_8124588(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
}

/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

/* Draw the submenu subchip tiles. The byte at +0xE of the object selects the
 * tile source: zero draws the plain 15x12 block at tile index 0, nonzero draws
 * from the submenu subchip tile table. */
static void draw_submenu_subchip(SubMenu *object) {
    u8 mode = object->PaletteStep;
    if (mode == 0)
        call_call_sub_3005EBA_sub_8124588(0xF, 0xC, 2, 0, 0xB, 6);
    else
        call_CopyBackgroundTiles(0xF, 0xC, 2, A_submenuSubchipTileIds, 0xB, 6);
}

/* submenu_subchip_drawTiles_8124588(r5 = object) -> r5 is returned unchanged.
 * Preserved r4 is saved before the call and restored after it. */
Next submenu_subchip_drawTiles_8124588(void) {
    /* register form: the callee wrappers overwrite r4 and r5 with their own
     * arguments, and the original's pop {r4-r7} restores the entry values. */
    u32 saved_r4 = R4;
    SubMenu *object = G(SubMenu, R5);
    draw_submenu_subchip(object);
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)object;
    RETURN_TO_CALLER();
}

/* ── bg_CopyTileBlock2At2_6_8x12_81245BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool c, v; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles_bg_CopyTileBlock2At2_6_8x12_81245BC(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Background rectangle to draw: 8x12 tiles at (j=2, i=6) in 32x32 tile block 2. */
enum {
    TILE_RECT_J = 2,
    TILE_RECT_I = 6,
    TILE_RECT_BLOCK = 2,
    TILE_RECT_J_SIZE = 8,
    TILE_RECT_I_SIZE = 12
};

/* The caller's values that the tile copy overwrites and that must survive it. */
typedef struct {
    u32 r4;
    SubMenu *r5;
} CallerValues;

/* Copy the tile IDs buffered at unk_201EC2C into that background rectangle.
 * CopyBackgroundTiles takes the size in r4/r5 and does not restore the caller's
 * values, so they are handed back for the adapter to restore. */
static CallerValues copy_tile_block_8x12(CallerValues caller) {
    call_CopyBackgroundTiles_bg_CopyTileBlock2At2_6_8x12_81245BC(TILE_RECT_J, TILE_RECT_I, TILE_RECT_BLOCK, unk_201EC2C,
                             TILE_RECT_J_SIZE, TILE_RECT_I_SIZE);
    return caller;
}

/* bg_CopyTileBlock2At2_6_8x12_81245BC() -> r5 (unchanged; r4 is preserved too) */
Next bg_CopyTileBlock2At2_6_8x12_81245BC(void) {
    CallerValues restored = copy_tile_block_8x12((CallerValues){ R4, G(SubMenu, R5) });
    R4 = restored.r4;
    R5 = (u32)(uintptr_t)restored.r5;
    RETURN_TO_CALLER();
}

/* ── mapObj_interactDispatch_81245D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6; } call_chatbox_runScript201C100_812474C_result;
/* register form: generated wrapper: chatbox_runScript201C100_812474C has no typed C interface yet */
static inline call_chatbox_runScript201C100_812474C_result call_chatbox_runScript201C100_812474C(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript201C100_812474C);
    return (call_chatbox_runScript201C100_812474C_result){ R1, R2, R3, R5, R6 };
}

/* Chatbox request for NPC/object dialog, based on the current map group.
 * Map groups below 0x80 show the default text: the actor's state byte becomes 8
 * and script 6 runs. From 0x80 up, the actor's script id selects a dialog handler
 * from a jump table, and that handler is called. */

#define FIRST_DIALOG_MAP_GROUP  0x80
#define DIALOG_STATE_DEFAULT    8
#define DIALOG_SCRIPT_DEFAULT   6

/* register form: the handler is a code address taken from a jump table */
static void call_dialog_handler(u32 handler_address, u32 table_entry, u32 table_offset) {
    R0 = table_entry;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler_address);
}

static void run_map_group_dialog(Toolkit *toolkit, u32 context, SubMenu *actor) {
    u8 map_group = toolkit->GameStatePtr->MapGroup;

    if (map_group < FIRST_DIALOG_MAP_GROUP) {
        actor->JumpOffset02 = DIALOG_STATE_DEFAULT;
        call_chatbox_runScript201C100_812474C(DIALOG_SCRIPT_DEFAULT, context, (u32)(uintptr_t)actor);
        return;
    }

    /* The actor's script id indexes a byte table; the byte selects a jump-table entry. */
    u16 script_id = actor->SelectedIndex;
    u8 table_entry = unk_201C400[script_id * 2];
    u32 table_offset = (table_entry - FIRST_DIALOG_MAP_GROUP) << 2;
    u32 handler_address = off_812460C[table_offset / sizeof(*off_812460C)];

    call_dialog_handler(handler_address, table_entry, table_offset);
}

/* mapObj_interactDispatch_81245D4: r4 = context, r5 = actor, r10 = toolkit. No results; returns to caller. */
Next mapObj_interactDispatch_81245D4(void) {
    run_map_group_dialog(G(Toolkit, R10), R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_textShowNextPage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6; bool z, n, c, v; } call_chatbox_runScript201C100_812474C_result_chatbox_textShowNextPage;
/* register form: generated wrapper: chatbox_runScript201C100_812474C has no typed C interface yet */
static inline call_chatbox_runScript201C100_812474C_result_chatbox_textShowNextPage call_chatbox_runScript201C100_812474C_chatbox_textShowNextPage(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript201C100_812474C);
    return (call_chatbox_runScript201C100_812474C_result_chatbox_textShowNextPage){ R0, R1, R2, R3, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox state machine states written to byte 2 of the chatbox state. */
#define CHATBOX_STATE_WAIT_NEXT_PAGE  0x0C
#define CHATBOX_STATE_LAST_PAGE       0x08

/* Script commands handed to chatbox_runScript201C100_812474C. */
#define CHATBOX_SCRIPT_NEXT_PAGE      7
#define CHATBOX_SCRIPT_END_OF_TEXT    6

/* Special "page mode" byte meaning "use the fixed 0x32 value" instead of the page target. */
#define CHATBOX_PAGE_MODE_FIXED       0x80
#define CHATBOX_FIXED_PAGE_VALUE      0x32

/* Advance the chatbox text to its next page.
 * chatbox    : chatbox state (r5)
 * page_mode  : byte stored at +0x10 (r0)
 * caller_r4  : r4 on entry, forwarded to the script runner on the last-page path
 * toolkit    : r10, the toolkit block
 * If the current page (+0x18) differs from the page target (+0x1A), the chatbox
 * enters the "next page" state and runs script 7; otherwise it enters the
 * "last page" state and runs script 6. */
static void chatbox_show_next_page(SubMenu *chatbox, u32 page_mode, u32 caller_r4, Toolkit *toolkit) {
    chatbox->TextParam = page_mode;

    u16 current_page = (u16)chatbox->ScrollX;
    u16 page_target = (u16)chatbox->ScrollXPrev;

    if (current_page == page_target) {
        /* No more pages: finish the text. */
        chatbox->JumpOffset02 = CHATBOX_STATE_LAST_PAGE;
        call_chatbox_runScript201C100_812474C_chatbox_textShowNextPage(CHATBOX_SCRIPT_END_OF_TEXT, caller_r4, (u32)(uintptr_t)chatbox);
        return;
    }

    chatbox->JumpOffset02 = CHATBOX_STATE_WAIT_NEXT_PAGE;
    chatbox->JumpOffset03 = 0;

    Chatbox *chatbox_data = toolkit->ChatboxPtr;
    u8 mode = chatbox->TextParam;

    /* Fixed mode stores a constant; otherwise remember the page target. */
    u16 page_value = (mode == CHATBOX_PAGE_MODE_FIXED) ? CHATBOX_FIXED_PAGE_VALUE : page_target;
    chatbox->HealAmountLeft = page_value;
    chatbox_data->TextParam1 = mode;

    call_chatbox_runScript201C100_812474C_chatbox_textShowNextPage(CHATBOX_SCRIPT_NEXT_PAGE, (uintptr_t)chatbox_data, (u32)(uintptr_t)chatbox);
}

/* chatbox_textShowNextPage(r0 = page mode, r4, r5 = chatbox, r10 = toolkit)
 * r2/r5 outputs are left behind by the script runner call; r4 is restored
 * as the original's push/pop does. */
Next chatbox_textShowNextPage(void) {
    u32 saved_r4 = R4;
    chatbox_show_next_page(G(SubMenu, R5), R0, R4, G(Toolkit, R10));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── npc_runBeastOutDialog ── */
/* Runs one chatbox text script (script index in the first argument) in the chatbox. */
void chatbox_run_text_script(u32 script_idx, u32 chatbox, u32 object);

/* Object fields written by the beast-out dialog (object passed in as obj). */
#define BEAST_OUT_OBJ_DIALOG_ARG   0x10  /* byte: dialog argument, copied to the chatbox */
#define BEAST_OUT_OBJ_STATE        0x02  /* byte: dialog state */
#define BEAST_OUT_OBJ_SUBSTATE     0x03  /* byte: dialog sub-state (set on the first path only) */

/* Chatbox field that receives the dialog argument. */
#define BEAST_OUT_CHATBOX_ARG      0x4C

/* Field in the S2001c04 block: nonzero selects the already-running branch. */
#define BEAST_OUT_S2001C04_FLAG    0x24

/* Script IDs and object state values used by the dialog. */
#define BEAST_OUT_SCRIPT_FIRST     0x07
#define BEAST_OUT_SCRIPT_CONTINUE  0x0B
#define BEAST_OUT_STATE_FIRST      0x0C
#define BEAST_OUT_SUBSTATE_FIRST   0x08
#define BEAST_OUT_STATE_CONTINUE   0x08

/* Starts the beast-out dialog for `obj`, storing `arg` as its dialog argument.
 * Returns the object, as the chatbox script call leaves it. */
static u32 run_beast_out_dialog(u32 arg, SubMenu *obj) {
    S2001c04 *s2001c04 = eToolkit.S2001c04_Ptr;
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    u32 script;

    obj->TextParam = arg;

    if (s2001c04->EncounterGate == 0) {
        /* First time: set up the full dialog state and play the first script. */
        obj->JumpOffset02 = BEAST_OUT_STATE_FIRST;
        obj->JumpOffset03 = BEAST_OUT_SUBSTATE_FIRST;
        script = BEAST_OUT_SCRIPT_FIRST;
    } else {
        /* Already in progress: only update the state and play the continuation script. */
        obj->JumpOffset02 = BEAST_OUT_STATE_CONTINUE;
        script = BEAST_OUT_SCRIPT_CONTINUE;
    }

    chatbox->TextParam1 = (u8)arg;
    chatbox_run_text_script(script, (uintptr_t)chatbox, (uintptr_t)obj);
    return (uintptr_t)obj;
}

/* npc_runBeastOutDialog(R0 = arg, R5 = object) -> R5 as the chatbox script call leaves it. */
Next npc_runBeastOutDialog(void) {
    /* The original preserves the caller's R4 and pops LR on return, so restore both. */
    u32 saved_r4 = R4;
    u32 saved_lr = LR;

    R5 = run_beast_out_dialog(R0, G(SubMenu, R5));

    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── npc_showTextByStoryFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_npc_showTextByStoryFlag(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r0, r1, r2, r3, r5, r6; bool z, n, c, v; } call_chatbox_runScript201C100_812474C_result_npc_showTextByStoryFlag;
/* register form: generated wrapper: chatbox_runScript201C100_812474C has no typed C interface yet */
static inline call_chatbox_runScript201C100_812474C_result_npc_showTextByStoryFlag call_chatbox_runScript201C100_812474C_npc_showTextByStoryFlag(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript201C100_812474C);
    return (call_chatbox_runScript201C100_812474C_result_npc_showTextByStoryFlag){ R0, R1, R2, R3, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* npc_showTextByStoryFlag (0812469C): show one of two NPC text scripts,
 * chosen by whether the story flag EVENT_1709 is set. The text index is
 * stored in the NPC object, and the chosen script is started through the
 * toolkit's chatbox. */
static void show_npc_story_text(u8 text_index, SubMenu *npc) {
    npc->TextParam = text_index;

    /* TestEventFlagFromImmediate: Z clear when the flag is set */
    bool story_flag_set = !call_TestEventFlagFromImmediate_npc_showTextByStoryFlag(0x17, 9);

    u32 script_id;
    if (!story_flag_set) {
        npc->JumpOffset02 = 0x0C;
        npc->JumpOffset03 = 0x0C;
        script_id = 7;
    } else {
        npc->JumpOffset02 = 8;
        script_id = 0xB;
    }

    /* Pass the text index to the chatbox, then start the script */
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = npc->TextParam;
    call_chatbox_runScript201C100_812474C_npc_showTextByStoryFlag(script_id, (uintptr_t)chatbox, (u32)(uintptr_t)npc);
}

/* npc_showTextByStoryFlag: r0 = text index, r5 = NPC object.
 * The original pushes and pops r4, so keep its value across the call. */
Next npc_showTextByStoryFlag(void) {
    u32 saved_r4 = R4;
    show_npc_story_text((u8)R0, G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── t4_runConditionalChatboxScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; Rec_chatbox_runScript201C100_812474C_result_t4_runConditionalChatboxScript_r5 *r5; u32 r6; bool z, n, c, v; } call_chatbox_runScript201C100_812474C_result_t4_runConditionalChatboxScript;
/* register form: generated wrapper: chatbox_runScript201C100_812474C has no typed C interface yet */
static inline call_chatbox_runScript201C100_812474C_result_t4_runConditionalChatboxScript call_chatbox_runScript201C100_812474C_t4_runConditionalChatboxScript(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript201C100_812474C);
    return (call_chatbox_runScript201C100_812474C_result_t4_runConditionalChatboxScript){ R0, R1, R2, R3, G(Rec_chatbox_runScript201C100_812474C_result_t4_runConditionalChatboxScript_r5, R5), R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox script ids passed to the runner. The numbers are known; the names
 * say which branch uses each one. */
#define CHATBOX_SCRIPT_PRIMARY   0x7
#define CHATBOX_SCRIPT_QUEUED    0xB
#define CHATBOX_SCRIPT_FALLBACK  0xD

/* Dialogue box record fields (offsets from the box pointer). */
#define BOX_TEXT_ID        0x10
#define BOX_STATE_A        0x02
#define BOX_STATE_B        0x03
#define BOX_STATE_DONE     0x08
#define BOX_PRIMARY_A      0x0C
#define BOX_PRIMARY_B      0x10

/* Chatbox field that receives the text id. */
#define CHATBOX_TEXT_FIELD 0x4C

/* Control block fields (offsets from oToolkit_S2001c04_Ptr). */
#define CTRL_BUSY_FLAG     0x28
#define CTRL_PENDING_FLAG  0x1C

/* Show a text id in a dialogue box, choosing the chatbox script from the
 * control block state. The box's state bytes are updated as the original does. */
static void run_conditional_chatbox_script(u32 text_id, SubMenu *box) {
    S2001c04 *ctrl = eToolkit.S2001c04_Ptr;
    u8 stored = text_id;
    Chatbox *chatbox;
    call_chatbox_runScript201C100_812474C_result_t4_runConditionalChatboxScript ret;

    box->TextParam = stored;

    if (ctrl->EncounterGateFlag != 0) {
        /* Busy: queue the text on the chatbox and mark the box done. */
        chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = stored;
        ret = call_chatbox_runScript201C100_812474C_t4_runConditionalChatboxScript(CHATBOX_SCRIPT_QUEUED, (uintptr_t)chatbox, (u32)(uintptr_t)box);
        ret.r5->unk_02 = BOX_STATE_DONE;
    } else if (ctrl->Unk_1c != 0) {
        /* Pending: set up the box for the primary script and run it.
         * The box is not marked done here. */
        box->JumpOffset02 = BOX_PRIMARY_A;
        box->JumpOffset03 = BOX_PRIMARY_B;
        chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = stored;
        call_chatbox_runScript201C100_812474C_t4_runConditionalChatboxScript(CHATBOX_SCRIPT_PRIMARY, (uintptr_t)chatbox, (u32)(uintptr_t)box);
    } else {
        /* Nothing pending: run the fallback script, with the control block
         * as the chatbox argument, then mark the box done. */
        ret = call_chatbox_runScript201C100_812474C_t4_runConditionalChatboxScript(CHATBOX_SCRIPT_FALLBACK, (uintptr_t)ctrl, (u32)(uintptr_t)box);
        ret.r5->unk_02 = BOX_STATE_DONE;
    }
}

Next t4_runConditionalChatboxScript(void) {
    /* The script runner clobbers r4; the original pushes and pops it. */
    u32 saved_r4 = R4;
    run_conditional_chatbox_script(R0, G(SubMenu, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── npc_conditionalChat ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_mystery_data_id(void);
/* generated wrapper: getMysteryDataId calls its typed function get_mystery_data_id directly (C values, no guest registers) */
static inline u32 call_getMysteryDataId(void) {
    return get_mystery_data_id();
}

typedef struct {
    u32 scriptResult, scriptArg1, scriptArg2, scriptArg3, npc, scriptContext;
    bool z, n, c, v;
} call_chatbox_runScript201C100_812474C_result_npc_conditionalChat;
/* register form: generated wrapper: chatbox_runScript201C100_812474C has no typed C interface yet */
static inline call_chatbox_runScript201C100_812474C_result_npc_conditionalChat call_chatbox_runScript201C100_812474C_npc_conditionalChat(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript201C100_812474C);
    return (call_chatbox_runScript201C100_812474C_result_npc_conditionalChat){ R0, R1, R2, R3, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHAT_SCRIPT_ID_MYSTERY  7
#define CHAT_SCRIPT_ID_DEFAULT  0x0C

enum {
    NPC_CHAT_STATE_DEFAULT = 8,
    NPC_CHAT_STATE_MYSTERY = 0x0C,
    NPC_CHAT_SUBSTATE_MYSTERY = 0x14
};

/* Save the chat value and select a script based on the current mystery data. */
static void npc_conditional_chat(u32 value, u32 chatContext, Chatbox *task) {
    task->OpenState_10 = value;

    if (call_getMysteryDataId() != 0) {
        task->CurrLine = NPC_CHAT_STATE_MYSTERY;
        task->SubState = NPC_CHAT_SUBSTATE_MYSTERY;

        /* Supply the low byte as the mystery-data script's text parameter. */
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = (u8)value;
        call_chatbox_runScript201C100_812474C_npc_conditionalChat(
            CHAT_SCRIPT_ID_MYSTERY, (uintptr_t)chatbox, (uintptr_t)task);
    } else {
        task->CurrLine = NPC_CHAT_STATE_DEFAULT;
        call_chatbox_runScript201C100_812474C_npc_conditionalChat(
            CHAT_SCRIPT_ID_DEFAULT, chatContext, (uintptr_t)task);
    }
}

/* Preserve the caller's saved registers and leave the chatbox call's flags intact. */
Next npc_conditionalChat(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    npc_conditional_chat(R0, R4, G(Chatbox, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript201C100_812474C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 out0; /* runner output, meaning not yet named */
    u32 out1; /* runner output, meaning not yet named */
    u32 out2; /* runner output, meaning not yet named */
    u32 out3; /* runner output, meaning not yet named */
    u32 out4; /* runner output, meaning not yet named */
    u32 out5; /* runner output, meaning not yet named */
    u32 out6; /* runner output, meaning not yet named */
    u32 out7; /* runner output, meaning not yet named */
    bool z, n, c, v;
} call_chatbox_runScript_803FD9C_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_result call_chatbox_runScript_803FD9C(u32 r0, u32 r1, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C);
    return (call_chatbox_runScript_803FD9C_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start text script eTextScript201C100 at index script_idx on the chatbox.
 * runner_arg_a and runner_arg_b are passed to the runner unchanged, as the original does.
 * The runner's results stay in the registers, so nothing is returned here. */
void chatbox_run_text_script(u32 script_idx, u32 runner_arg_a, u32 runner_arg_b) {
    call_chatbox_runScript_803FD9C(A_eTextScript201C100, script_idx, runner_arg_a, runner_arg_b);
}

/* chatbox_runScript201C100_812474C: 0812474C-0812475C THUMB, bn6f asm33.s:3046
 * inputs:  r0 r4 r5 r10 lr
 * outputs: nz c v r0 r1 r2 r3 r5 r6 lr
 * clobbers: r4
 * preserved: r6 r7 */
Next chatbox_runScript201C100_812474C(void) {
    chatbox_run_text_script(R0, R4, R5);
    RETURN_TO_CALLER();
}

/* ── background_updateSceneStrips_812475C ── */
/* ---------------------------------------------------------------------------
 * Background strip refresh for the current scene (background_updateSceneStrips_812475C).
 *
 * Three 8x2-tile strips at column j=0x15 (rows i=8, i=5 and i=2) are either
 * filled from a tile-id table or cleared, depending on the scene state:
 *   - strip i=8 follows the word at state+0x24,
 *   - strip i=5 follows event flag 0x1709,
 *   - strip i=2 follows the word at state+0x28.
 * --------------------------------------------------------------------------- */

/* Event flag tested for the middle strip ("movflag EVENT_1709" = r0:0x17, r1:0x09). */
#define EVENT_1709 0x1709

/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet */
static void copy_background_tiles_sub_812475C(u32 j, u32 i, u32 tile_block_32x32, const u16 *tile_ids, u32 j_size, u32 i_size) {
    R0 = j;
    R1 = i;
    R2 = tile_block_32x32;
    R3 = (u32)tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
}

/* register form: calls call_sub_3005EBA outside this file, which has no typed C interface yet */
static void clear_background_tiles(u32 j, u32 i, u32 tile_block_32x32, u32 tile_ids, u32 j_size, u32 i_size) {
    R0 = j;
    R1 = i;
    R2 = tile_block_32x32;
    R3 = tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(call_sub_3005EBA);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline u32 call_test_event_flag_from_immediate(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return !((result.value & result.mask) == 0);
}

/* Redraw the three background strips for the scene described by *state. */
static void update_background_strips(Toolkit *toolkit_r10) {
    S2001c04 *state = toolkit_r10->S2001c04_Ptr;

    /* Strip at i=8: real tiles when state+0x24 is set, cleared otherwise. */
    if (state->EncounterGate != 0)
        copy_background_tiles_sub_812475C(0x15, 8, 2, (const u16 *)A_unk_201EC8C, 8, 2);
    else
        clear_background_tiles(0x15, 8, 2, 0, 8, 2);

    /* Strip at i=5: real tiles while event flag 0x1709 is set. */
    if (call_test_event_flag_from_immediate(EVENT_1709))
        copy_background_tiles_sub_812475C(0x15, 5, 2, (const u16 *)A_middleStripTilemap, 8, 2);
    else
        clear_background_tiles(0x15, 5, 2, 0, 8, 2);

    /* Strip at i=2: real tiles when state+0x28 is set, cleared otherwise. */
    if (state->EncounterGateFlag != 0)
        copy_background_tiles_sub_812475C(0x15, 2, 2, (const u16 *)A_unk_201ECCC, 8, 2);
    else
        clear_background_tiles(0x15, 2, 2, 0, 8, 2);
}

/* background_updateSceneStrips_812475C(r4, r5, r6, r7, r10) -> nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr
 * r4-r7 are saved and restored around the calls, exactly like the original's
 * push/pop; r0-r3 and the flags are left as the last callee left them. */
Next background_updateSceneStrips_812475C(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    update_background_strips(G(Toolkit, R10));
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── submenu_subchip_drawDescriptionLines_81247EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_sub_81247EC;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_sub_81247EC call_renderTextGfx_8045F8C_sub_81247EC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_sub_81247EC){ R8, R9, R10, R11, R12 };
}

/* Draw the six text rows. Row i calls renderTextGfx_8045F8C with the text
 * script, the row's text id (halfword table), its destination pointer and
 * its position entry (word tables). The original's r4 is the table index,
 * and the callee's arguments are fixed: r4 = 8, r5 = 1, r6 = dword_86B7AE0,
 * r7 = 0. */
static void draw_text_rows(void) {
    for (u32 row = 0; row < 6; row++) {
        u32 text_id = byte_8124864[row];
        u32 dest = off_812482C[row];
        u32 position = byte_8124848[row];
        call_renderTextGfx_8045F8C_sub_81247EC(A_TextScript873D9FC, text_id, dest, position,
                                   8, 1, A_dword_86B7AE0, 0);
    }
}

/* submenu_subchip_drawDescriptionLines_81247EC: draws the six text rows. The original pushes r4-r7 on entry and
 * pops them on exit, so they end with their entry values. Every call to the
 * renderTextGfx wrapper overwrites r4-r7 as its arguments, so they are saved
 * here and restored after the draw. r8-r12 keep the callee's results. */
Next submenu_subchip_drawDescriptionLines_81247EC(void) {
    /* register form: r4-r7 are argument registers of renderTextGfx_8045F8C, so the
     * wrapper overwrites them; the original saves and restores them, which is
     * reproduced by saving the entry values here and writing them back. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_text_rows();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8124870 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7; } call_scoreboard_buildScoreBcdTilemap_8120900_result_sub_8124870;
/* register form: generated wrapper: scoreboard_buildScoreBcdTilemap_8120900 has no typed C interface yet */
static inline call_scoreboard_buildScoreBcdTilemap_8120900_result_sub_8124870 call_scoreboard_buildScoreBcdTilemap_8120900_sub_8124870(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(scoreboard_buildScoreBcdTilemap_8120900);
    return (call_scoreboard_buildScoreBcdTilemap_8120900_result_sub_8124870){ R5, R7 };
}

static void update_score_tilemap(Rec_update_score_tilemap_scoreboard *scoreboard) {
    u16 score = scoreboard->unk_18;
    u16 maxScore = scoreboard->unk_1A;

    /* Switch palettes when the score falls to a quarter or less. */
    u32 tileAttrs = score <= (maxScore >> 2) ? 0x3081E0 : 0x3071E0;

    call_scoreboard_buildScoreBcdTilemap_8120900_sub_8124870(
        A_unk_201C4B0, score, maxScore, tileAttrs, 2, 3);
}

Next sub_8124870(void) {
    /* register form: the generated wrapper overwrites the caller's saved R4 and R6. */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    update_score_tilemap(G(Rec_update_score_tilemap_scoreboard, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── HandleLibraryMenu8124B3C ── */
/* register form: indirect dispatch through a 3-entry jump table indexed by a byte
 * state variable at [R5+1]; GUEST_CALL requires a static target per case, and the
 * callee receives R0 = its own thumb entry address and R1 = the state byte,
 * matching the original ldr / bx sequence. Valid state values are 0, 4, 8. */
static void dispatch_library_menu(void) {
    u32 state = LD8(R5 + 1);
    R1 = state;
    switch (state) {
        case 0: R0 = 0x08124B5D; GUEST_CALL(battle_init_8124B5C); break;
        case 4: R0 = 0x08124C31; GUEST_CALL(sub_8124C30); break;
        case 8: R0 = 0x08125255; GUEST_CALL(chatbox_flagResolve_8125254); break;
    }
}

/* HandleLibraryMenu8124B3C: trampoline dispatching to one of three library-menu
 * handlers based on the byte at [object + 1]. */
Next HandleLibraryMenu8124B3C(void) {
    dispatch_library_menu();
    RETURN_TO_CALLER();
}

/* ── battle_init_8124B5C ── */
/* register form: calls zeroFillVRAM outside this file, which has no typed C interface yet */
static void call_zeroFillVRAM(void) {
    GUEST_CALL(zeroFillVRAM);
}

/* register form: calls ZeroFill_byte_3001960 outside this file, which has no typed C interface yet */
static void call_zeroFillByteTable(void) {
    GUEST_CALL(ZeroFill_byte_3001960);
}

/* register form: calls ZeroFillGFX30025c0 outside this file, which has no typed C interface yet */
static void call_zeroFillGFXData(void) {
    GUEST_CALL(ZeroFillGFX30025c0);
}

/* register form: calls toolkit_applyOverlayPalette_80015FC outside this file, which has no typed C interface yet */
static void call_sub_80015FC(u32 arg) {
    R0 = arg;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
}

/* register form: calls battleObject_initChipSpriteSlotBuffer_8126818 outside this file, which has no typed C interface yet */
static void call_sub_8126818(u32 arg) {
    R0 = arg;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
}

/* register form: calls initRefs_buildAndDecompressTable_8125280 outside this file, which has no typed C interface yet */
static void call_initRefsTable(void) {
    GUEST_CALL(initRefs_buildAndDecompressTable_8125280);
}

/* register form: calls battle_drawLabelTextStrips_81254FC outside this file, which has no typed C interface yet; clobbers r10 */
static void call_sub_81254FC(void) {
    GUEST_CALL(battle_drawLabelTextStrips_81254FC);
}

/* register form: calls countEventFlagChips_81207F8 outside this file, which has no typed C interface yet */
static u32 call_sub_81207F8(u32 index) {
    R0 = index;
    GUEST_CALL(countEventFlagChips_81207F8);
    return R0;
}

/* register form: calls buildChipAvailabilityTable_81258F8 outside this file, which has no typed C interface yet */
static u32 call_sub_81258F8(void) {
    GUEST_CALL(buildChipAvailabilityTable_81258F8);
    return R0;
}

/* register form: calls buildChipCatalogByType_8125994 outside this file, which has no typed C interface yet */
static u32 call_sub_8125994(void) {
    GUEST_CALL(buildChipCatalogByType_8125994);
    return R0;
}

/* register form: calls packBuildChipLibraryTable_8125A6C outside this file, which has no typed C interface yet */
static u32 call_sub_8125A6C(void) {
    GUEST_CALL(packBuildChipLibraryTable_8125A6C);
    return R0;
}

/* register form: calls library_rebuildCollectedChipList_8125B3C outside this file, which has no typed C interface yet */
static u32 call_sub_8125B3C(void) {
    GUEST_CALL(library_rebuildCollectedChipList_8125B3C);
    return R0;
}

/* register form: calls buildComChipFilter_8125C08 outside this file, which has no typed C interface yet */
static u32 call_sub_8125C08(void) {
    GUEST_CALL(buildComChipFilter_8125C08);
    return R0;
}

/* register form: calls battle_resetEStructRecords_8046664 outside this file, which has no typed C interface yet; clobbers r1 */
static void call_sub_8046664_sub_8124B5C(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
}

/* register form: calls battle_spawnEStructRecordsFromTable_80465A0 outside this file, which has no typed C interface yet */
static void call_sub_80465A0(u32 ptr) {
    R0 = ptr;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
}

/* register form: calls scene_loadBackgrounds_81252C0 outside this file, which has no typed C interface yet */
static void call_sub_81252C0(void) {
    GUEST_CALL(scene_loadBackgrounds_81252C0);
}

/* register form: calls battle_drawCustFolderSlots_8125D10 outside this file, which has no typed C interface yet */
static void call_sub_8125D10_sub_8124B5C(void) {
    GUEST_CALL(battle_drawCustFolderSlots_8125D10);
}

/* register form: calls battle_drawBgTileRows_812546C outside this file, which has no typed C interface yet; clobbers r7 */
static void call_sub_812546C(void) {
    GUEST_CALL(battle_drawBgTileRows_812546C);
}

/* register form: calls battleObject_advanceAnimTableBy0xFF_8120CC8 outside this file, which has no typed C interface yet */
static u32 call_sub_8120CC8(u32 slot, u32 data) {
    R0 = slot; R1 = data;
    GUEST_CALL(battleObject_advanceAnimTableBy0xFF_8120CC8);
    return R0 | (R1 << 4);  /* combine both callee outputs as the caller does */
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet; clobbers r1 */
static void call_SetScreenFade(int level, int speed) {
    R0 = level; R1 = speed;
    GUEST_CALL(SetScreenFade);
}

/* Initialize VRAM, GFX, render-info header, battle-state table, and trigger a screen fade.
 * battle_data (r5) is the main battle-state struct; toolkit (r10) provides RenderInfoPtr. */
static u32 init_battle_data(SubMenu *battle_data, Toolkit *toolkit) {
    /* Clear VRAM, byte table at 0x3001960, and GFX data at 0x30025C0 */
    call_zeroFillVRAM();
    call_zeroFillByteTable();
    call_zeroFillGFXData();

    call_sub_80015FC(0x10);

    /* Reset render-info header: first u16 to 0x7F40, six following u16s to 0 */
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    render_info->LCDControl = 0x7F40;
    render_info->BGScrollXOffset = 0;
    render_info->BGScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    call_sub_8126818(0);

    /* Fixed initial state bytes */
    battle_data->JumpOffset01 = 4;
    battle_data->JumpOffset02 = 0;

    call_initRefsTable();
    call_sub_81254FC();

    /* Timer counters */
    battle_data->FrameTimer = 0xA0;
    battle_data->Unk_78 = 0xA0;

    /* Per-index lookup table slots */
    battle_data->SpriteSource = call_sub_81207F8(0);
    battle_data->PendingOperation = call_sub_81207F8(1);
    battle_data->HistoryCursor = call_sub_81207F8(2);

    u32 lookup_5 = call_sub_81207F8(5);
    battle_data->AltFlag = lookup_5;

    /* Battle mode byte: 4 if lookup[5] non-zero, else 3 */
    battle_data->PaletteStep = lookup_5 ? 4 : 3;

    battle_data->SpawnState = call_sub_81207F8(4);

    /* Sub-field initialization (each callee returns a u16) */
    battle_data->TileAttr12 = call_sub_81258F8();
    battle_data->SavedIndex = call_sub_8125994();
    battle_data->CursorBPrev = call_sub_8125A6C();
    battle_data->PageScroll = call_sub_8125B3C();
    battle_data->TileIndexHigh = call_sub_8125C08();

    /* Additional subsystems */
    call_sub_8046664_sub_8124B5C();
    call_sub_80465A0(A_byte_8124AE0);
    call_sub_81252C0();
    call_sub_8125D10_sub_8124B5C();
    call_sub_812546C();

    /* Store combined lookup byte from battleObject_advanceAnimTableBy0xFF_8120CC8 */
    battle_data->SubStateOffset = call_sub_8120CC8(0, A_dword_8124A94);

    /* Trigger screen fade in */
    call_SetScreenFade(8, 0x10);

    return 0;
}

/* battle_init_8124B5C(r5 = battle_data, r10 = toolkit) -> r0=0 */
Next battle_init_8124B5C(void) {
    R0 = init_battle_data(G(SubMenu, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8124C30 ── */
/* sub_8124C30: Battle-phase dispatcher.
 *
 * The work object at r5 stores the current battle-phase byte at +0x02.  That byte
 * is used as a *byte* offset into the handler table at off_8124C44 (the original
 * does ldr r0,[r0,r1] with no scaling, so the byte already encodes the table
 * index in 4-byte units: 0, 4, 8 … 0x4C for the 20 entries).  The selected
 * handler runs with r0 = its own address and r1 = the phase byte; r2, r5, r10
 * are passed through untouched.  After the handler returns the dispatcher forces
 * r0 = 0 (which also clears N and sets Z).
 *
 * Everything else (r1, r2, r3, r5, r7–r12, lr, c, v) is whatever the handler left.
 */

#define BATTLE_PHASE_BYTE(r5) ((u32)LD8((r5) + 2))

/* register form: the target is one of twenty thumb handler addresses read from
 * the jump table; those routines have no typed wrappers and the dispatcher must
 * hand every register and the c/v flags straight through to its caller. */
static void dispatch_battle_phase(u32 r2, u32 r5, u32 r10) {
    u32 phase = BATTLE_PHASE_BYTE(r5);
    u32 handler = LD32(A_off_8124C44 + phase);

    R0 = handler;        /* original: bx r0 with the target still in r0       */
    R1 = phase;          /* original: ldrb r1,[r5,#2] before the table load   */
    R2 = r2;
    R5 = r5;
    R10 = r10;
    GUEST_CALL_ADDR(handler);
}

/* sub_8124C30(r2, r5 = work object, r10) -> r0 = 0.
 * r1, r2, r3, r5, r7–r12, lr and c/v pass through from the phase handler. */
Next sub_8124C30(void) {
    dispatch_battle_phase(R2, R5, R10);
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── sub_8124C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result call_battleObject_initChipSpriteSlotBuffer_8126818(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result){ R5, R6 };
}

typedef struct { u32 r2, r5, r6; } call_e_setField13_result;
/* register form: generated wrapper: e_setField13 has no typed C interface yet */
static inline call_e_setField13_result call_e_setField13(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(e_setField13);
    return (call_e_setField13_result){ R2, R5, R6 };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r5, r8, r9, r10, r12; } call_menu_handleStartAndDpad_8125594_result;
/* register form: generated wrapper: menu_handleStartAndDpad_8125594 has no typed C interface yet */
static inline call_menu_handleStartAndDpad_8125594_result call_menu_handleStartAndDpad_8125594(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(menu_handleStartAndDpad_8125594);
    return (call_menu_handleStartAndDpad_8125594_result){ R5, R8, R9, R10, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runTransition_8125444_result;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result call_battle_runTransition_8125444(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r7, r8, r9; } call_battle_drawCustFolderSlots_8125D10_result;
/* register form: generated wrapper: battle_drawCustFolderSlots_8125D10 has no typed C interface yet */
static inline call_battle_drawCustFolderSlots_8125D10_result call_battle_drawCustFolderSlots_8125D10(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawCustFolderSlots_8125D10);
    return (call_battle_drawCustFolderSlots_8125D10_result){ R5, R7, R8, R9 };
}

typedef struct { u32 r5, r7; } call_sub_81264F4_result;
/* register form: generated wrapper: sub_81264F4 has no typed C interface yet */
static inline call_sub_81264F4_result call_sub_81264F4_sub_8124C94(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_81264F4);
    return (call_sub_81264F4_result){ R5, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124C94;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124C94 call_sprite_setStructHalfwordPairOnThree_8117084_sub_8124C94(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124C94){ R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_sub_812674C_result_sub_8124C94;
/* register form: generated wrapper: battle_queueIntroRevealOamEntries_812674C has no typed C interface yet */
static inline call_sub_812674C_result_sub_8124C94 call_sub_812674C_sub_8124C94(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_queueIntroRevealOamEntries_812674C);
    return (call_sub_812674C_result_sub_8124C94){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueBattleOamEntry_result;
/* register form: generated wrapper: sprite_queueBattleOamEntry has no typed C interface yet */
static inline call_sprite_queueBattleOamEntry_result call_sprite_queueBattleOamEntry(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_queueBattleOamEntry);
    return (call_sprite_queueBattleOamEntry_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_8124C94: battle-object frame update.
 * Clears the object's input latch, copies two halfword pairs, runs the
 * fade check and transition/UI steps, then queues the object's sprites
 * and battle OAM entry.
 *
 * Outputs: r1 r2 r3 r5 r7 r8 r9 r10 r11 r12 c v.
 * The C and V flags are not set here. The last guest operation in this
 * function is call_sprite_queueBattleOamEntry, which leaves its flags live,
 * as the original's final flag-setting instruction does. The adapter only
 * writes guest registers, which does not change the flags. */

typedef struct {
    u32 r1, r2, r3, r5, r7, r8, r9, r10, r11, r12;
} BattleFrameResult;

static BattleFrameResult battle_frame_update(SubMenu *obj) {
    BattleFrameResult out;

    /* Reset the battle-object sprite slot buffer. */
    call_battleObject_initChipSpriteSlotBuffer_8126818_result init =
        call_battleObject_initChipSpriteSlotBuffer_8126818(0, (u32)(uintptr_t)obj);
    obj = G(SubMenu, init.r5);

    /* Set field 13 to 1. r2 from this call is passed on to the menu handler. */
    call_e_setField13_result field = call_e_setField13(0, 1);
    obj = G(SubMenu, field.r5);

    /* Clear the flag byte at +0xD and copy two halfword pairs. */
    obj->YesNoCursor = 0;
    obj->HealAmountLeft = obj->SelectedIndex;
    obj->ScrollXPrev = (u16)obj->ScrollX;

    /* If the screen fade is active (Z clear), run the start/D-pad menu handler. */
    bool fade = call_IsScreenFadeActive();
    if (!fade) {
        call_menu_handleStartAndDpad_8125594_result menu =
            call_menu_handleStartAndDpad_8125594(0, field.r2, (u32)(uintptr_t)obj);
        obj = G(SubMenu, menu.r5);
    }

    /* Transition and folder slot drawing. */
    call_battle_runTransition_8125444_result trans =
        call_battle_runTransition_8125444((u32)(uintptr_t)obj);
    obj = G(SubMenu, trans.r5);

    call_battle_drawCustFolderSlots_8125D10_result slots =
        call_battle_drawCustFolderSlots_8125D10((u32)(uintptr_t)obj);
    obj = G(SubMenu, slots.r5);

    call_sub_81264F4_result folder = call_sub_81264F4_sub_8124C94((u32)(uintptr_t)obj);
    obj = G(SubMenu, folder.r5);

    /* Set up the two sprite structs from the object's pointers and halfwords. */
    call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124C94 first =
        call_sprite_setStructHalfwordPairOnThree_8117084_sub_8124C94(
            obj->SpriteSource, obj->TileAttr12, 4);
    obj = G(SubMenu, first.r5);

    call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124C94 second =
        call_sprite_setStructHalfwordPairOnThree_8117084_sub_8124C94(
            obj->PendingOperation, obj->SavedIndex, 7);
    obj = G(SubMenu, second.r5);

    /* Layout step, then queue the battle OAM entry (last call, leaves C/V). */
    call_sub_812674C_result_sub_8124C94 layout = call_sub_812674C_sub_8124C94((u32)(uintptr_t)obj);
    obj = G(SubMenu, layout.r5);

    call_sprite_queueBattleOamEntry_result queued =
        call_sprite_queueBattleOamEntry((u32)(uintptr_t)obj);

    /* r8/r9 last written by the folder slot draw, r10-r12 by the transition.
     * Later calls do not write these registers. r1-r3, r5 and r7 come from
     * the final OAM queue call. */
    out.r1 = queued.r1;
    out.r2 = queued.r2;
    out.r3 = queued.r3;
    out.r5 = queued.r5;
    out.r7 = queued.r7;
    out.r8 = slots.r8;
    out.r9 = slots.r9;
    out.r10 = trans.r10;
    out.r11 = trans.r11;
    out.r12 = trans.r12;
    return out;
}

/* Thin adapter: sub_8124C94(r5 = battle object) -> r1 r2 r3 r5 r7..r12, c v */
Next sub_8124C94(void) {
    BattleFrameResult s = battle_frame_update(G(SubMenu, R5));
    R1 = s.r1, R2 = s.r2, R3 = s.r3, R5 = s.r5, R7 = s.r7,
    R8 = s.r8, R9 = s.r9, R10 = s.r10, R11 = s.r11, R12 = s.r12;
    RETURN_TO_CALLER();
}

/* ── sub_8124CE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result_sub_8124CE8;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result_sub_8124CE8 call_battleObject_initChipSpriteSlotBuffer_8126818_sub_8124CE8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result_sub_8124CE8){ R5, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runTransition_8125444_result_sub_8124CE8;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_sub_8124CE8 call_battle_runTransition_8125444_sub_8124CE8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_sub_8124CE8){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r5, r7, r8, r9; } call_battle_drawCustFolderSlots_8125D10_result_sub_8124CE8;
/* register form: generated wrapper: battle_drawCustFolderSlots_8125D10 has no typed C interface yet */
static inline call_battle_drawCustFolderSlots_8125D10_result_sub_8124CE8 call_battle_drawCustFolderSlots_8125D10_sub_8124CE8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawCustFolderSlots_8125D10);
    return (call_battle_drawCustFolderSlots_8125D10_result_sub_8124CE8){ R3, R5, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_submenu_redrawFolderScreen_result;
/* register form: generated wrapper: submenu_redrawFolderScreen has no typed C interface yet */
static inline call_submenu_redrawFolderScreen_result call_submenu_redrawFolderScreen(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_redrawFolderScreen);
    return (call_submenu_redrawFolderScreen_result){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124CE8;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124CE8 call_sprite_setStructHalfwordPairOnThree_8117084_sub_8124CE8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124CE8){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle object fields used by sub_8124CE8 (byte or word offsets from the object base). */
#define OBJ_TIMER        0x74   /* word countdown */
#define OBJ_TIMER_STATE  0x02   /* byte, set to 0x0C when the countdown expires */
#define OBJ_PENDING      0x70   /* word, set to 0xFF on every pass */
#define OBJ_SPRITE_PTR   0x58   /* word, first argument of the first sprite entry */
#define OBJ_SPRITE_HALF  0x12   /* halfword, second argument of the first sprite entry */
#define OBJ_FOLDER_ID    0x5C   /* word, compared against 0x27 */
#define OBJ_FOLDER_HALF  0x1C   /* halfword, used only when the folder id is 0x27 */

/* Counts the object's timer down, refreshes the transition and folder screens,
 * and queues the two sprite entries. Calls can move the object pointer (r5),
 * so it is threaded through every call. Flags are left by the final call. */
static void update_folder_transition(SubMenu *obj) {
    obj = G(SubMenu, call_battleObject_initChipSpriteSlotBuffer_8126818_sub_8124CE8(0, (u32)(uintptr_t)obj).r5);

    /* Count down by 2. Once the timer is at or below 0x8E, clamp it there
     * and switch the object's state to 0x0C. */
    u32 timer = obj->FrameTimer - 2;
    obj->FrameTimer = timer;
    if ((s32)timer <= 0x8E) {
        obj->FrameTimer = 0x8E;
        obj->JumpOffset02 = 0x0C;
    }

    obj->CursorMoved = 0xFF;

    obj = G(SubMenu, call_battle_runTransition_8125444_sub_8124CE8((u32)(uintptr_t)obj).r5);
    obj = G(SubMenu, call_battle_drawCustFolderSlots_8125D10_sub_8124CE8((u32)(uintptr_t)obj).r5);
    obj = G(SubMenu, call_submenu_redrawFolderScreen((u32)(uintptr_t)obj).r5);

    /* First sprite entry, list position 4. */
    u32 spriteSource = obj->SpriteSource;
    u16 spriteHalf = obj->TileAttr12;
    obj = G(SubMenu, call_sprite_setStructHalfwordPairOnThree_8117084_sub_8124CE8(spriteSource, spriteHalf, 4).r5);

    /* Second sprite entry, list position 7. The halfword is used only
     * when the folder id is 0x27; otherwise it is 0. */
    u32 folderId = obj->PendingOperation;
    u32 folderHalf = 0;
    if (folderId == 0x27)
        folderHalf = obj->SavedIndex;
    call_sprite_setStructHalfwordPairOnThree_8117084_sub_8124CE8(folderId, folderHalf, 7);
}

/* sub_8124CE8(r5 = battle object) -> nothing; flags and r1-r3 come from the last callee. */
Next sub_8124CE8(void) {
    update_folder_transition(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objTickTimerAndRefreshSpritePairs_8124D30 ── */
/* battle_objTickTimerAndRefreshSpritePairs_8124D30 — per-object update step.
 *
 * The object/work pointer arrives in r5; the function body itself only ever
 * reads r5, so every other register is pure pass-through: its exit value is
 * whatever the final guest callee leaves behind, which the guest calls below
 * reproduce exactly. The same holds for the condition flags, whose exit state
 * comes from inside the callees, not from this function's own code.
 */

/* register form: calls battleObject_initChipSpriteSlotBuffer_8126818 outside this file, which has no typed C interface yet */
static void call_sub_8126818_with_zero(void) {
    R0 = 0;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
}

/* register form: calls battle_runTransition_8125444 outside this file, which has no typed C interface yet */
static void call_sub_8125444_sub_8124D30(void) {
    GUEST_CALL(battle_runTransition_8125444);
}

/* register form: calls battle_drawCustFolderSlots_8125D10 outside this file, which has no typed C interface yet */
static void call_sub_8125D10(void) {
    GUEST_CALL(battle_drawCustFolderSlots_8125D10);
}

/* register form: calls submenu_redrawFolderScreen outside this file, which has no typed C interface yet */
static void call_sub_8125D94(void) {
    GUEST_CALL(submenu_redrawFolderScreen);
}

/* register form: calls sprite_setStructHalfwordPairOnThree_8117084 outside this file, which has no typed C interface yet */
static void set_sprite_halfword_pair(u32 ptr, u32 value, u32 slot) {
    R0 = ptr;
    R1 = value;
    R2 = slot;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
}

/* Tick the object's timer at +0x74 by two; once it reaches 160, clamp it there
 * and clear the state byte at +2. Then store 0xFF into the counter at +0x70,
 * run the three per-object update routines, and rewrite sprite halfword pairs
 * 4 and 7. Pair 7 carries the halfword at +0x1C when the value at +0x5C is
 * 0x27, and 0 otherwise. */
static void update_object_timer_and_sprite_pairs(SubMenu *obj) {
    call_sub_8126818_with_zero();

    u32 timer = obj->FrameTimer + 2;
    obj->FrameTimer = timer;
    if ((s32)timer >= 0xA0) {
        obj->FrameTimer = 0xA0;
        obj->JumpOffset02 = 0;
    }

    obj->CursorMoved = 0xFF;

    call_sub_8125444_sub_8124D30();
    call_sub_8125D10();
    call_sub_8125D94();

    set_sprite_halfword_pair(obj->SpriteSource, obj->TileAttr12, 4);

    u32 second = obj->PendingOperation;
    u32 pair7_value = 0;
    if (second == 0x27)
        pair7_value = obj->SavedIndex;
    set_sprite_halfword_pair(second, pair7_value, 7);
}

/* battle_objTickTimerAndRefreshSpritePairs_8124D30: object pointer in r5; r0-r3, the flags and every other
 * register are left exactly as the last guest callee leaves them. */
Next battle_objTickTimerAndRefreshSpritePairs_8124D30(void) {
    update_object_timer_and_sprite_pairs(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_initForBattleEntry_8124D78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result_sprite_initForBattleEntry_8124D78;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result_sprite_initForBattleEntry_8124D78 call_battleObject_initChipSpriteSlotBuffer_8126818_sprite_initForBattleEntry_8124D78(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result_sprite_initForBattleEntry_8124D78){ R5, R6 };
}

typedef struct { u32 r2, r5, r6; } call_e_setField13_result_sprite_initForBattleEntry_8124D78;
/* register form: generated wrapper: e_setField13 has no typed C interface yet */
static inline call_e_setField13_result_sprite_initForBattleEntry_8124D78 call_e_setField13_sprite_initForBattleEntry_8124D78(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(e_setField13);
    return (call_e_setField13_result_sprite_initForBattleEntry_8124D78){ R2, R5, R6 };
}

typedef struct { u32 r5, r8, r9, r10, r12; } call_menu_tickInput_81255F8_result;
/* register form: generated wrapper: menu_tickInput_81255F8 has no typed C interface yet */
static inline call_menu_tickInput_81255F8_result call_menu_tickInput_81255F8(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(menu_tickInput_81255F8);
    return (call_menu_tickInput_81255F8_result){ R5, R8, R9, R10, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runTransition_8125444_result_sprite_initForBattleEntry_8124D78;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_sprite_initForBattleEntry_8124D78 call_battle_runTransition_8125444_sprite_initForBattleEntry_8124D78(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_sprite_initForBattleEntry_8124D78){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_submenu_redrawFolderScreen_result_sprite_initForBattleEntry_8124D78;
/* register form: generated wrapper: submenu_redrawFolderScreen has no typed C interface yet */
static inline call_submenu_redrawFolderScreen_result_sprite_initForBattleEntry_8124D78 call_submenu_redrawFolderScreen_sprite_initForBattleEntry_8124D78(SubMenu *menu) {
    R5 = (u32)(uintptr_t)menu;
    GUEST_CALL(submenu_redrawFolderScreen);
    return (call_submenu_redrawFolderScreen_result_sprite_initForBattleEntry_8124D78){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r4, r5, r6, r7; } call_wrapper_sub8126570_fixedArgs_812650C_result;
/* register form: generated wrapper: wrapper_sub8126570_fixedArgs_812650C has no typed C interface yet */
static inline call_wrapper_sub8126570_fixedArgs_812650C_result call_wrapper_sub8126570_fixedArgs_812650C(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(wrapper_sub8126570_fixedArgs_812650C);
    return (call_wrapper_sub8126570_fixedArgs_812650C_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_setStructHalfwordPairOnThree_8117084_result;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result call_sprite_setStructHalfwordPairOnThree_8117084(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_battle_queueIntroRevealOamEntries_812674C_result_sprite_initForBattleEntry_8124D78;
/* register form: generated wrapper: battle_queueIntroRevealOamEntries_812674C has no typed C interface yet */
static inline call_battle_queueIntroRevealOamEntries_812674C_result_sprite_initForBattleEntry_8124D78 call_battle_queueIntroRevealOamEntries_812674C_sprite_initForBattleEntry_8124D78(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_queueIntroRevealOamEntries_812674C);
    return (call_battle_queueIntroRevealOamEntries_812674C_result_sprite_initForBattleEntry_8124D78){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueBattleOamEntry_result_sprite_initForBattleEntry_8124D78;
/* register form: generated wrapper: sprite_queueBattleOamEntry has no typed C interface yet */
static inline call_sprite_queueBattleOamEntry_result_sprite_initForBattleEntry_8124D78 call_sprite_queueBattleOamEntry_sprite_initForBattleEntry_8124D78(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_queueBattleOamEntry);
    return (call_sprite_queueBattleOamEntry_result_sprite_initForBattleEntry_8124D78){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Prepare a battle sprite: reset animation controller, enable entity tick,
 * copy current pose halfwords into their previous-frame slots for
 * interpolation, start the entry animation (type 0xA), configure two pose
 * slots via the halfword-pair setter, then run the remaining post-setup
 * and finalise.  `base` is the R5 struct pointer from the caller. */
static void sub_8124D78_impl(SubMenu *base) {
    call_battleObject_initChipSpriteSlotBuffer_8126818_sprite_initForBattleEntry_8124D78(0, (u32)(uintptr_t)base);        /* reset controller */
    call_e_setField13_result_sprite_initForBattleEntry_8124D78 tick = call_e_setField13_sprite_initForBattleEntry_8124D78(1, 1);  /* enable tick */

    base->YesNoCursor = 1;                                    /* mark in-play */
    base->CursorA = base->EntryCount;                   /* prev pose X */
    base->CursorB = base->CursorAPrev;                   /* prev pose Y */

    call_menu_tickInput_81255F8(0xA, tick.r2, (u32)(uintptr_t)base);       /* entry anim type 0xA */
    call_battle_runTransition_8125444_sprite_initForBattleEntry_8124D78(base);
    call_submenu_redrawFolderScreen_sprite_initForBattleEntry_8124D78(base);    /* also leaves r4-r9 behind */
    call_wrapper_sub8126570_fixedArgs_812650C(base);

    /* Pose slot 4: sprite pointer at +0x58, halfword at +0x12. */
    call_sprite_setStructHalfwordPairOnThree_8117084(
        base->SpriteSource, base->TileAttr12, 4);

    /* Pose slot 7: sprite pointer at +0x5C.  If the pointer itself is 0x27,
     * take the saved halfword at +0x1C; otherwise pass 0. */
    u32 sprite_idx = base->PendingOperation;
    u32 pose = (sprite_idx == 0x27) ? base->SavedIndex : 0;
    call_sprite_setStructHalfwordPairOnThree_8117084(sprite_idx, pose, 7);

    call_battle_queueIntroRevealOamEntries_812674C_sprite_initForBattleEntry_8124D78(base);
    call_sprite_queueBattleOamEntry_sprite_initForBattleEntry_8124D78(base);              /* finalise, sets r1-r3/c/v */
}

/* sprite_initForBattleEntry_8124D78(r5 = battle-object base) — all register outputs are left
 * behind by the callee calls; the adapter writes nothing explicitly. */
Next sprite_initForBattleEntry_8124D78(void) {
    sub_8124D78_impl(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_shieldUpdate_8124DCC ── */
/* sprite_shieldUpdate_8124DCC: shield/sprite update for a boss or boss component.
 * Reads/writes fields on the struct whose address is passed in R5, refreshes
 * a few sprite halfword slots, and calls the related update routines. */

#define kShotSprite_HP          0x74
#define kShotSprite_State       0x02
#define kShotSprite_DrawFlag    0x70
#define kShotSprite_PtrA        0x58
#define kShotSprite_Halfword_12 0x12
#define kShotSprite_Ptr60       0x60
#define kShotSprite_Halfword_26 0x26
#define kShotSprite_Ptr5C       0x5C
#define kShotSprite_Halfword_1C 0x1C

#define SHIELD_MIN_HP     0x7C
#define SHIELD_LOCK_HP    0x86
#define SHIELD_LOCK_STATE 0x18
#define SHIELD_DRAW_ON    0xFF

#define SPECIAL_HP        5
#define SPECIAL_PTR       0x27

#define SLOT_HP_FRAME     4
#define SLOT_STATE_FRAME  7

/* register form: calls battleObject_initChipSpriteSlotBuffer_8126818 outside this file, which has no typed C interface yet */
static void call_sub_8126818_sub_8124DCC(u32 arg) {
    R0 = arg;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
}

/* register form: calls battle_runTransition_8125444 outside this file, which has no typed C interface yet */
static void call_sub_8125444_sub_8124DCC(void) {
    GUEST_CALL(battle_runTransition_8125444);
}

/* register form: calls submenu_redrawFolderScreen outside this file, which has no typed C interface yet */
static void call_sub_8125D94_sub_8124DCC(void) {
    GUEST_CALL(submenu_redrawFolderScreen);
}

/* register form: calls bg_drawArenaTiles_8125E78 outside this file, which has no typed C interface yet */
static void call_sub_8125E78(void) {
    GUEST_CALL(bg_drawArenaTiles_8125E78);
}

/* register form: calls sprite_setStructHalfwordPairOnThree_8117084 outside this file,
 * which has no typed C interface yet */
static void set_sprite_halfword_pair_sub_8124DCC(u32 ptr, u16 hw, u32 slot) {
    R0 = ptr;
    R1 = hw;
    R2 = slot;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
}

/* Shield sprite update. Operates on the struct whose guest address is in R5.
 * Logic mirrors the original: take 2 from the HP field, clamp it to the minimum
 * (with the lock-state side effect), force the draw flag on, run the three
 * update routines, then refresh the halfword slots on the sprite.
 *
 * Note: the original treats R5 as a register form across the whole function,
 * but the field offsets and the call setup make it cleaner to pass the struct
 * pointer as a typed parameter and read it back into R5 around the outside
 * calls -- the only place that *needs* R5 is the GUEST_CALL helpers below. */
static void run_shield_sprite_update(SubMenu *struct_ptr) {
    /* register form: stack buffer whose guest address is held in R5 across
     * the outside calls below; we keep R5 in sync with our typed pointer. */
    R5 = (u32)(uintptr_t)struct_ptr;

    call_sub_8126818_sub_8124DCC(0);

    R5 = (u32)(uintptr_t)struct_ptr;
    u32 hp = LD32(R5 + kShotSprite_HP) - 2;
    ST32(R5 + kShotSprite_HP, hp);
    if ((s32)hp <= (s32)SHIELD_MIN_HP) {
        ST32(R5 + kShotSprite_HP, SHIELD_MIN_HP);
        ST8(R5 + kShotSprite_State, SHIELD_LOCK_STATE);
    }

    R5 = (u32)(uintptr_t)struct_ptr;
    ST32(R5 + kShotSprite_DrawFlag, SHIELD_DRAW_ON);

    R5 = (u32)(uintptr_t)struct_ptr;
    call_sub_8125444_sub_8124DCC();
    R5 = (u32)(uintptr_t)struct_ptr;
    call_sub_8125D94_sub_8124DCC();
    R5 = (u32)(uintptr_t)struct_ptr;
    call_sub_8125E78();

    /* Slot 4: pointer + halfword. If HP is at or below the lock threshold the
     * defaults kick in (pointer from +0x60, halfword cleared to 0); only when
     * the pointer is the expected sentinel does the alternate halfword get
     * substituted in. */
    R5 = (u32)(uintptr_t)struct_ptr;
    u32 ptr_a  = LD32(R5 + kShotSprite_PtrA);
    u16 hw_a   = LD16(R5 + kShotSprite_Halfword_12);
    u32 hp_now = LD32(R5 + kShotSprite_HP);
    if ((s32)hp_now <= (s32)SHIELD_LOCK_HP) {
        hw_a  = 0;
        ptr_a = LD32(R5 + kShotSprite_Ptr60);
        if (ptr_a == SPECIAL_HP) {
            hw_a = LD16(R5 + kShotSprite_Halfword_26);
        }
    }
    set_sprite_halfword_pair_sub_8124DCC(ptr_a, hw_a, SLOT_HP_FRAME);

    /* Slot 7: same pattern with the state pointer. */
    R5 = (u32)(uintptr_t)struct_ptr;
    u32 ptr_b = LD32(R5 + kShotSprite_Ptr5C);
    u16 hw_b  = 0;
    if (ptr_b == SPECIAL_PTR) {
        hw_b = LD16(R5 + kShotSprite_Halfword_1C);
    }
    set_sprite_halfword_pair_sub_8124DCC(ptr_b, hw_b, SLOT_STATE_FRAME);
}

Next sprite_shieldUpdate_8124DCC(void) {
    run_shield_sprite_update(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tickChipFolderScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_tickChipFolderScreen;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_tickChipFolderScreen call_battleObject_initChipSpriteSlotBuffer_8126818_battle_tickChipFolderScreen(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_tickChipFolderScreen){ R5, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runTransition_8125444_result_battle_tickChipFolderScreen;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_battle_tickChipFolderScreen call_battle_runTransition_8125444_battle_tickChipFolderScreen(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_battle_tickChipFolderScreen){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_submenu_redrawFolderScreen_result_battle_tickChipFolderScreen;
/* register form: generated wrapper: submenu_redrawFolderScreen has no typed C interface yet */
static inline call_submenu_redrawFolderScreen_result_battle_tickChipFolderScreen call_submenu_redrawFolderScreen_battle_tickChipFolderScreen(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_redrawFolderScreen);
    return (call_submenu_redrawFolderScreen_result_battle_tickChipFolderScreen){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_bg_drawArenaTiles_8125E78_result_battle_tickChipFolderScreen;
/* register form: generated wrapper: bg_drawArenaTiles_8125E78 has no typed C interface yet */
static inline call_bg_drawArenaTiles_8125E78_result_battle_tickChipFolderScreen call_bg_drawArenaTiles_8125E78_battle_tickChipFolderScreen(u32 r5) {
    R5 = r5;
    GUEST_CALL(bg_drawArenaTiles_8125E78);
    return (call_bg_drawArenaTiles_8125E78_result_battle_tickChipFolderScreen){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_tickChipFolderScreen;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_tickChipFolderScreen call_sprite_setStructHalfwordPairOnThree_8117084_battle_tickChipFolderScreen(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_tickChipFolderScreen){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chip-folder screen tick. Field offsets are local names for the battle-object
 * fields this function touches. */
#define CF_PHASE_BYTE       0x02   /* phase byte, set to CF_PHASE_DONE when the tick counter hits its limit */
#define CF_PHASE_DONE       0x0C
#define CF_TICK             0x74   /* tick counter: +2 per tick, clamped at CF_TICK_LIMIT */
#define CF_TICK_LIMIT       0x8E
#define CF_TICK_LATE        0x84   /* past this tick the first sprite uses the 0x58 argument */
#define CF_OVERLAY          0x70   /* overlay index, reset to 0xFF each tick */
#define CF_SPRITE_ARG       0x58
#define CF_HALF_EARLY       0x12
#define CF_KIND_EARLY       0x60   /* when this equals 5, the halfword at CF_HALF_KIND5 is used */
#define CF_HALF_KIND5       0x26
#define CF_KIND_LAST       0x5C   /* when this equals CF_KIND_LAST_VALUE, the halfword at CF_HALF_LAST is used */
#define CF_KIND_LAST_VALUE  0x27
#define CF_HALF_LAST        0x1C

/* Advance the chip-folder screen by one tick and redraw it. obj is the battle object (r5).
 * Callees may change r5, so every call that returns r5 hands back the value to keep using. */
static void chipfolder_tick(SubMenu *obj) {
    /* Reset the chip sprite slot buffer. */
    obj = G(SubMenu, call_battleObject_initChipSpriteSlotBuffer_8126818_battle_tickChipFolderScreen(0, (u32)(uintptr_t)obj).r5);

    /* Advance the tick counter. At the limit, hold it and move to the done phase. */
    u32 tick = obj->FrameTimer + 2;
    obj->FrameTimer = tick;
    if ((s32)tick >= CF_TICK_LIMIT) {
        obj->FrameTimer = CF_TICK_LIMIT;
        obj->JumpOffset02 = CF_PHASE_DONE;
    }
    obj->CursorMoved = 0xFF;

    /* Run the transition and redraw the screen and arena tiles. */
    obj = G(SubMenu, call_battle_runTransition_8125444_battle_tickChipFolderScreen((u32)(uintptr_t)obj).r5);
    obj = G(SubMenu, call_submenu_redrawFolderScreen_battle_tickChipFolderScreen((u32)(uintptr_t)obj).r5);
    obj = G(SubMenu, call_bg_drawArenaTiles_8125E78_battle_tickChipFolderScreen((u32)(uintptr_t)obj).r5);

    /* First sprite update. Its arguments depend on the tick counter re-read after the redraw. */
    u32 tick_now = obj->FrameTimer;
    u32 arg0;
    u32 arg1;
    if ((s32)tick_now > CF_TICK_LATE) {
        arg0 = obj->SpriteSource;
        arg1 = obj->TileAttr12;
    } else {
        arg0 = obj->HistoryCursor;
        arg1 = 0;
        if (arg0 == 5)
            arg1 = obj->CursorBPrev;
    }
    obj = G(SubMenu, call_sprite_setStructHalfwordPairOnThree_8117084_battle_tickChipFolderScreen(arg0, arg1, 4).r5);

    /* Second sprite update, keyed on the kind field at CF_KIND_LAST. */
    u32 kind_last = obj->PendingOperation;
    u32 arg1_last = 0;
    if (kind_last == CF_KIND_LAST_VALUE)
        arg1_last = obj->SavedIndex;
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_tickChipFolderScreen(kind_last, arg1_last, 7);
}

/* battle_tickChipFolderScreen (0x08124E24): thin adapter. Its outputs are the callees' own
 * register and flag results, which the last wrapper call leaves in place. */
Next battle_tickChipFolderScreen(void) {
    chipfolder_tick(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_stage2InitBattleState_8124E7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result_sprite_stage2InitBattleState_8124E7C;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result_sprite_stage2InitBattleState_8124E7C call_battleObject_initChipSpriteSlotBuffer_8126818_sprite_stage2InitBattleState_8124E7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result_sprite_stage2InitBattleState_8124E7C){ R5, R6 };
}

typedef struct { u32 r2, r5, r6; } call_e_setField13_result_sprite_stage2InitBattleState_8124E7C;
/* register form: generated wrapper: e_setField13 has no typed C interface yet */
static inline call_e_setField13_result_sprite_stage2InitBattleState_8124E7C call_e_setField13_sprite_stage2InitBattleState_8124E7C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(e_setField13);
    return (call_e_setField13_result_sprite_stage2InitBattleState_8124E7C){ R2, R5, R6 };
}

typedef struct { u32 r5, r8, r9, r10, r12; } call_sprite_stage2SubmenuHandleInput_result;
/* register form: generated wrapper: sprite_stage2SubmenuHandleInput has no typed C interface yet */
static inline call_sprite_stage2SubmenuHandleInput_result call_sprite_stage2SubmenuHandleInput(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_stage2SubmenuHandleInput);
    return (call_sprite_stage2SubmenuHandleInput_result){ R5, R8, R9, R10, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runTransition_8125444_result_sprite_stage2InitBattleState_8124E7C;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_sprite_stage2InitBattleState_8124E7C call_battle_runTransition_8125444_sprite_stage2InitBattleState_8124E7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_sprite_stage2InitBattleState_8124E7C){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_bg_drawArenaTiles_8125E78_result;
/* register form: generated wrapper: bg_drawArenaTiles_8125E78 has no typed C interface yet */
static inline call_bg_drawArenaTiles_8125E78_result call_bg_drawArenaTiles_8125E78(u32 r5) {
    R5 = r5;
    GUEST_CALL(bg_drawArenaTiles_8125E78);
    return (call_bg_drawArenaTiles_8125E78_result){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_8126524_result;
/* register form: generated wrapper: sub_8126524 has no typed C interface yet */
static inline call_sub_8126524_result call_sub_8126524(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8126524);
    return (call_sub_8126524_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_setStructHalfwordPairOnThree_8117084_result_sprite_stage2InitBattleState_8124E7C;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result_sprite_stage2InitBattleState_8124E7C call_sprite_setStructHalfwordPairOnThree_8117084_sprite_stage2InitBattleState_8124E7C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result_sprite_stage2InitBattleState_8124E7C){ R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_sub_812674C_result_sprite_stage2InitBattleState_8124E7C;
/* register form: generated wrapper: battle_queueIntroRevealOamEntries_812674C has no typed C interface yet */
static inline call_sub_812674C_result_sprite_stage2InitBattleState_8124E7C call_sub_812674C_sprite_stage2InitBattleState_8124E7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_queueIntroRevealOamEntries_812674C);
    return (call_sub_812674C_result_sprite_stage2InitBattleState_8124E7C){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueBattleOamEntry_result_sprite_stage2InitBattleState_8124E7C;
/* register form: generated wrapper: sprite_queueBattleOamEntry has no typed C interface yet */
static inline call_sprite_queueBattleOamEntry_result_sprite_stage2InitBattleState_8124E7C call_sprite_queueBattleOamEntry_sprite_stage2InitBattleState_8124E7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_queueBattleOamEntry);
    return (call_sprite_queueBattleOamEntry_result_sprite_stage2InitBattleState_8124E7C){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_stage2InitBattleState_8124E7C: 08124E7C-08124ED4 THUMB, bn6f asm33.s:3733
 * Stage-2 battle state init for the battle object passed in r5. Runs the setup
 * routines, copies two halfword fields, then queues the OAM entry. */

static void init_stage2_battle_state(SubMenu *obj) {
    /* Reset the chip sprite slot buffer, then set up field 13 with (2, 1). */
    obj = G(SubMenu, call_battleObject_initChipSpriteSlotBuffer_8126818_sprite_stage2InitBattleState_8124E7C(0, (u32)(uintptr_t)obj).r5);
    call_e_setField13_result_sprite_stage2InitBattleState_8124E7C field13 = call_e_setField13_sprite_stage2InitBattleState_8124E7C(2, 1);
    obj = G(SubMenu, field13.r5);

    /* Mark the object as stage 2 and copy the two halfword fields. */
    obj->YesNoCursor = 2;
    obj->ListRow = obj->PieceXOrCount;
    obj->ListTop = obj->PieceY;

    /* Run the submenu input handler, transition, arena tiles, and the next setup step. */
    obj = G(SubMenu, call_sprite_stage2SubmenuHandleInput(0x14, field13.r2, (u32)(uintptr_t)obj).r5);
    obj = G(SubMenu, call_battle_runTransition_8125444_sprite_stage2InitBattleState_8124E7C((u32)(uintptr_t)obj).r5);
    obj = G(SubMenu, call_bg_drawArenaTiles_8125E78((u32)(uintptr_t)obj).r5);
    obj = G(SubMenu, call_sub_8126524((u32)(uintptr_t)obj).r5);

    /* The halfword at +0x26 is used only when the word at +0x60 equals 5. */
    u32 kind60 = obj->HistoryCursor;
    u32 hw26 = 0;
    if (kind60 == 5)
        hw26 = obj->CursorBPrev;
    obj = G(SubMenu, call_sprite_setStructHalfwordPairOnThree_8117084_sprite_stage2InitBattleState_8124E7C(kind60, hw26, 4).r5);

    /* The halfword at +0x1C is used only when the word at +0x5C equals 0x27. */
    u32 kind5C = obj->PendingOperation;
    u32 hw1C = 0;
    if (kind5C == 0x27)
        hw1C = obj->SavedIndex;
    obj = G(SubMenu, call_sprite_setStructHalfwordPairOnThree_8117084_sprite_stage2InitBattleState_8124E7C(kind5C, hw1C, 7).r5);

    /* Final setup step, then queue the battle OAM entry. */
    obj = G(SubMenu, call_sub_812674C_sprite_stage2InitBattleState_8124E7C((u32)(uintptr_t)obj).r5);
    call_sprite_queueBattleOamEntry_sprite_stage2InitBattleState_8124E7C((u32)(uintptr_t)obj);
}

Next sprite_stage2InitBattleState_8124E7C(void) {
    init_stage2_battle_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateSceneFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_updateSceneFrame;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_updateSceneFrame call_battleObject_initChipSpriteSlotBuffer_8126818_battle_updateSceneFrame(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_updateSceneFrame){ R5, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runTransition_8125444_result_battle_updateSceneFrame;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_battle_updateSceneFrame call_battle_runTransition_8125444_battle_updateSceneFrame(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_battle_updateSceneFrame){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_bg_drawArenaTiles_8125E78_result_battle_updateSceneFrame;
/* register form: generated wrapper: bg_drawArenaTiles_8125E78 has no typed C interface yet */
static inline call_bg_drawArenaTiles_8125E78_result_battle_updateSceneFrame call_bg_drawArenaTiles_8125E78_battle_updateSceneFrame(u32 r5) {
    R5 = r5;
    GUEST_CALL(bg_drawArenaTiles_8125E78);
    return (call_bg_drawArenaTiles_8125E78_result_battle_updateSceneFrame){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_battle_redrawChipSelectScrollColumn_result_battle_updateSceneFrame;
/* register form: generated wrapper: battle_redrawChipSelectScrollColumn has no typed C interface yet */
static inline call_battle_redrawChipSelectScrollColumn_result_battle_updateSceneFrame call_battle_redrawChipSelectScrollColumn_battle_updateSceneFrame(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_redrawChipSelectScrollColumn);
    return (call_battle_redrawChipSelectScrollColumn_result_battle_updateSceneFrame){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_updateSceneFrame;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_updateSceneFrame call_sprite_setStructHalfwordPairOnThree_8117084_battle_updateSceneFrame(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_updateSceneFrame){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_updateSceneFrame: 08124ED4-08124F30 THUMB.
 * Per-frame update of the battle scene: count the scene timer down, redraw the
 * transition, arena and chip-select scroll, and refresh the two scroll sprites.
 * The battle object is passed and returned in r5. The condition flags and the
 * other result registers are left by the last callee, so the adapter does not
 * set them. */
static u32 battle_updateSceneFrameCore(u32 battleObj) {
    u32 obj = battleObj;
    s32 timer;
    u32 spriteR0;
    u32 spriteR1;

    /* Re-initialise the chip sprite slot buffer (argument r0 = 0). */
    obj = call_battleObject_initChipSpriteSlotBuffer_8126818_battle_updateSceneFrame(0, obj).r5;

    /* Count the scene timer (+0x74) down by 2. At or below 0x6A, clamp it and
     * set the scene state byte (+2) to 0x24. */
    timer = (s32)LD32(obj + 0x74) - 2;
    ST32(obj + 0x74, (u32)timer);
    if (timer <= 0x6A) {
        ST32(obj + 0x74, 0x6A);
        ST8(obj + 2, 0x24);
    }

    ST32(obj + 0x70, 0xFF);

    /* Redraw the transition, the arena tiles and the chip-select scroll column. */
    obj = call_battle_runTransition_8125444_battle_updateSceneFrame(obj).r5;
    obj = call_bg_drawArenaTiles_8125E78_battle_updateSceneFrame(obj).r5;
    obj = call_battle_redrawChipSelectScrollColumn_battle_updateSceneFrame(obj).r5;

    /* First scroll sprite. Its r0 is the word at +0x5C; its r1 is the halfword
     * at +0x1C when +0x5C == 0x27. While the timer is still above 0x72 that is
     * all, otherwise r1 is 0 unless the word at +0x64 == 0xF, which selects the
     * halfword at +0x30 instead. */
    spriteR1 = 0;
    spriteR0 = LD32(obj + 0x5C);
    if (spriteR0 == 0x27)
        spriteR1 = LD16(obj + 0x1C);
    if ((s32)LD32(obj + 0x74) <= 0x72) {
        spriteR1 = 0;
        spriteR0 = LD32(obj + 0x64);
        if (spriteR0 == 0xF)
            spriteR1 = LD16(obj + 0x30);
    }
    obj = call_sprite_setStructHalfwordPairOnThree_8117084_battle_updateSceneFrame(spriteR0, spriteR1, 7).r5;

    /* Second scroll sprite: r0 is the word at +0x60; r1 is the halfword at +0x26
     * when that word == 5. */
    spriteR1 = 0;
    spriteR0 = LD32(obj + 0x60);
    if (spriteR0 == 5)
        spriteR1 = LD16(obj + 0x26);
    obj = call_sprite_setStructHalfwordPairOnThree_8117084_battle_updateSceneFrame(spriteR0, spriteR1, 4).r5;

    return obj;
}

/* Thin adapter: r5 = battle object in, updated battle object out. */
Next battle_updateSceneFrame(void) {
    R5 = battle_updateSceneFrameCore(R5);
    RETURN_TO_CALLER();
}

/* ── battle_updateIntroState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_updateIntroState;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_updateIntroState call_battleObject_initChipSpriteSlotBuffer_8126818_battle_updateIntroState(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_updateIntroState){ R5, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runTransition_8125444_result_battle_updateIntroState;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_battle_updateIntroState call_battle_runTransition_8125444_battle_updateIntroState(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_battle_updateIntroState){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_bg_drawArenaTiles_8125E78_result_battle_updateIntroState;
/* register form: generated wrapper: bg_drawArenaTiles_8125E78 has no typed C interface yet */
static inline call_bg_drawArenaTiles_8125E78_result_battle_updateIntroState call_bg_drawArenaTiles_8125E78_battle_updateIntroState(u32 r5) {
    R5 = r5;
    GUEST_CALL(bg_drawArenaTiles_8125E78);
    return (call_bg_drawArenaTiles_8125E78_result_battle_updateIntroState){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_battle_redrawChipSelectScrollColumn_result_battle_updateIntroState;
/* register form: generated wrapper: battle_redrawChipSelectScrollColumn has no typed C interface yet */
static inline call_battle_redrawChipSelectScrollColumn_result_battle_updateIntroState call_battle_redrawChipSelectScrollColumn_battle_updateIntroState(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_redrawChipSelectScrollColumn);
    return (call_battle_redrawChipSelectScrollColumn_result_battle_updateIntroState){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_updateIntroState;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_updateIntroState call_sprite_setStructHalfwordPairOnThree_8117084_battle_updateIntroState(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_updateIntroState){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle object fields used by the intro. The names are descriptive guesses from how the code uses them.
 * Replace them with the game.h names if those exist. */
#define OBJ_STATE_BYTE       0x02   /* state byte, set to 0x18 when the intro timer ends */
#define OBJ_MODE             0x64   /* compared with 0xF */
#define OBJ_SUBMODE          0x5C   /* compared with 0x27 in the late intro */
#define OBJ_LINK             0x60   /* compared with 5 */
#define OBJ_SPRITE_SLOT      0x70   /* set to 0xFF every intro frame */
#define OBJ_INTRO_TIMER      0x74   /* intro frame counter, advances by 2 */
#define OBJ_HALF_30          0x30   /* halfword used as sprite argument */
#define OBJ_HALF_1C          0x1C   /* halfword used as sprite argument */
#define OBJ_HALF_26          0x26   /* halfword used as sprite argument */

#define INTRO_TIMER_END_battle_updateIntroState      0x7C   /* timer stops here and the state byte advances */
#define INTRO_LATE_STAGE     0x72   /* timer threshold for the late-intro sprite */

/* Advance the intro frame counter. When it reaches the end value, clamp it and
 * move the object to its next state. */
static void intro_advance_timer(u32 obj) {
    u32 timer = LD32(obj + OBJ_INTRO_TIMER) + 2;
    ST32(obj + OBJ_INTRO_TIMER, timer);
    if ((s32)timer >= INTRO_TIMER_END_battle_updateIntroState) {
        ST32(obj + OBJ_INTRO_TIMER, INTRO_TIMER_END_battle_updateIntroState);
        ST8(obj + OBJ_STATE_BYTE, 0x18);
    }
}

/* Per-frame intro update: init the sprite buffer, advance the timer, draw the
 * transition and arena and scroll column, then refresh the two intro sprites. */
static void update_intro_state(u32 obj) {
    obj = call_battleObject_initChipSpriteSlotBuffer_8126818_battle_updateIntroState(0, obj).r5;
    intro_advance_timer(obj);
    ST32(obj + OBJ_SPRITE_SLOT, 0xFF);

    /* Each callee returns r5 as it left it, so keep the value it returns. */
    obj = call_battle_runTransition_8125444_battle_updateIntroState(obj).r5;
    obj = call_bg_drawArenaTiles_8125E78_battle_updateIntroState(obj).r5;
    obj = call_battle_redrawChipSelectScrollColumn_battle_updateIntroState(obj).r5;

    /* First sprite: the halfword comes from +0x30 in mode 0xF. Once the timer
     * passes the late-stage threshold, the argument switches to the submode
     * check and the +0x1C halfword when the submode is 0x27. */
    u32 mode = LD32(obj + OBJ_MODE);
    u32 halfword = 0;
    if (mode == 0xF)
        halfword = LD16(obj + OBJ_HALF_30);
    if ((s32)LD32(obj + OBJ_INTRO_TIMER) >= INTRO_LATE_STAGE) {
        halfword = 0;
        mode = LD32(obj + OBJ_SUBMODE);
        if (mode == 0x27)
            halfword = LD16(obj + OBJ_HALF_1C);
    }
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_updateIntroState(mode, halfword, 7);

    /* Second sprite: the halfword comes from +0x26 when the link value is 5. */
    u32 link = LD32(obj + OBJ_LINK);
    u32 linkHalf = 0;
    if (link == 5)
        linkHalf = LD16(obj + OBJ_HALF_26);
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_updateIntroState(link, linkHalf, 4);
}

/* battle_updateIntroState: 08124F30-08124F8C THUMB */
Next battle_updateIntroState(void) {
    update_intro_state(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8124F8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result_sub_8124F8C;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result_sub_8124F8C call_battleObject_initChipSpriteSlotBuffer_8126818_sub_8124F8C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result_sub_8124F8C){ R2, R5, R6 };
}

typedef struct { u32 r5, r6, r8, r9, r10, r12; } call_submenu_handleEntryScreenInput_result;
/* register form: generated wrapper: submenu_handleEntryScreenInput has no typed C interface yet */
static inline call_submenu_handleEntryScreenInput_result call_submenu_handleEntryScreenInput(u32 r0, u32 r2, SubMenu *r5) {
    R0 = r0;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_handleEntryScreenInput);
    return (call_submenu_handleEntryScreenInput_result){ R5, R6, R8, R9, R10, R12 };
}

call_e_setField13_result_e_setField13FromChipAtIndex set_field13_from_chip_at_index(SubMenu *object);
/* generated wrapper: e_setField13FromChipAtIndex calls its typed function set_field13_from_chip_at_index directly (C values, no guest registers) */
static inline void call_e_setField13FromChipAtIndex(SubMenu *object) {
    set_field13_from_chip_at_index(object);
}

u32 battle_runTransition(u32 entity);
/* generated wrapper: battle_runTransition_8125444 calls its typed function battle_runTransition directly (C values, no guest registers) */
static inline void call_battle_runTransition_8125444_sub_8124F8C(SubMenu *entity) {
    battle_runTransition((u32)(uintptr_t)entity);
}

/* register form: called through its entry so the guest registers end up as the original leaves them */
static inline void call_battle_redrawChipSelectScrollColumn(SubMenu *scroll) {
    R5 = (u32)(uintptr_t)scroll;
    GUEST_CALL(battle_redrawChipSelectScrollColumn);
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_transitionAnimQueueOam_result_sub_8124F8C;
/* register form: generated wrapper: battle_transitionAnimQueueOam has no typed C interface yet */
static inline call_battle_transitionAnimQueueOam_result_sub_8124F8C call_battle_transitionAnimQueueOam_sub_8124F8C(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_transitionAnimQueueOam);
    return (call_battle_transitionAnimQueueOam_result_sub_8124F8C){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124F8C;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124F8C call_sprite_setStructHalfwordPairOnThree_8117084_sub_8124F8C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result_sub_8124F8C){ R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_battle_queueIntroRevealOamEntries_812674C_result_sub_8124F8C;
/* register form: generated wrapper: battle_queueIntroRevealOamEntries_812674C has no typed C interface yet */
static inline call_battle_queueIntroRevealOamEntries_812674C_result_sub_8124F8C call_battle_queueIntroRevealOamEntries_812674C_sub_8124F8C(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_queueIntroRevealOamEntries_812674C);
    return (call_battle_queueIntroRevealOamEntries_812674C_result_sub_8124F8C){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_queueBattleOamEntry_result_sub_8124F8C;
/* register form: generated wrapper: sprite_queueBattleOamEntry has no typed C interface yet */
static inline call_sprite_queueBattleOamEntry_result_sub_8124F8C call_sprite_queueBattleOamEntry_sub_8124F8C(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_queueBattleOamEntry);
    return (call_sprite_queueBattleOamEntry_result_sub_8124F8C){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Queue the chip-select sprites for one battle object: reset its slot buffer, copy two
 * saved halfword positions, run the entry, transition and scroll updates, then queue the
 * OAM entries for the two sprite slots. Called once per frame by the chip-select code. */
static void queue_chip_select_sprites(SubMenu *obj) {
    /* Reset the chip sprite slot buffer (argument 0) and keep the r2 it returns. */
    call_battleObject_initChipSpriteSlotBuffer_8126818_result_sub_8124F8C slot_init =
        call_battleObject_initChipSpriteSlotBuffer_8126818_sub_8124F8C(0, (u32)(uintptr_t)obj);

    /* Mark the object as state 3 and copy the saved positions to their live fields. */
    obj->YesNoCursor = 3;
    obj->CursorRow = obj->PageScrollPrev;
    obj->TileIndexLow = obj->Unk_36;

    /* Entry screen input uses the r2 left by the slot reset. */
    call_submenu_handleEntryScreenInput(0x1E, slot_init.r2, obj);
    call_e_setField13FromChipAtIndex(obj);
    call_battle_runTransition_8125444_sub_8124F8C(obj);
    call_battle_redrawChipSelectScrollColumn(obj);
    call_battle_transitionAnimQueueOam_sub_8124F8C(obj);

    /* First sprite slot: the position argument is only set when field 0x60 equals 5. */
    u32 first_state = obj->HistoryCursor;
    u32 first_pos = 0;
    if (first_state == 5)
        first_pos = obj->CursorBPrev;
    call_sprite_setStructHalfwordPairOnThree_8117084_sub_8124F8C(first_state, first_pos, 4);

    /* Second sprite slot: the position argument is only set when field 0x64 equals 0xF. */
    u32 second_state = obj->AltFlag;
    u32 second_pos = 0;
    if (second_state == 0xF)
        second_pos = obj->PageScroll;
    call_sprite_setStructHalfwordPairOnThree_8117084_sub_8124F8C(second_state, second_pos, 7);

    call_battle_queueIntroRevealOamEntries_812674C_sub_8124F8C(obj);

    /* The last call's flags are what the caller sees, so nothing may run after it. */
    call_sprite_queueBattleOamEntry_sub_8124F8C(obj);
}

/* sub_8124F8C: queue the chip-select sprites for the battle object in r5. */
Next sub_8124F8C(void) {
    queue_chip_select_sprites(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectScrollOutTick_8124FE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_chipSelectScrollOutTick_8124FE0;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_chipSelectScrollOutTick_8124FE0 call_battleObject_initChipSpriteSlotBuffer_8126818_battle_chipSelectScrollOutTick_8124FE0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_chipSelectScrollOutTick_8124FE0){ R5, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runTransition_8125444_result_battle_chipSelectScrollOutTick_8124FE0;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_battle_chipSelectScrollOutTick_8124FE0 call_battle_runTransition_8125444_battle_chipSelectScrollOutTick_8124FE0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_battle_chipSelectScrollOutTick_8124FE0){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_battle_redrawChipSelectScrollColumn_result;
/* register form: generated wrapper: battle_redrawChipSelectScrollColumn has no typed C interface yet */
static inline call_battle_redrawChipSelectScrollColumn_result call_battle_redrawChipSelectScrollColumn_battle_chipSelectScrollOutTick_8124FE0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_redrawChipSelectScrollColumn);
    return (call_battle_redrawChipSelectScrollColumn_result){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_battle_drawChipSlotStripsTick_8126114_result;
/* register form: generated wrapper: battle_drawChipSlotStripsTick_8126114 has no typed C interface yet */
static inline call_battle_drawChipSlotStripsTick_8126114_result call_battle_drawChipSlotStripsTick_8126114(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawChipSlotStripsTick_8126114);
    return (call_battle_drawChipSlotStripsTick_8126114_result){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_chipSelectScrollOutTick_8124FE0;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_chipSelectScrollOutTick_8124FE0 call_sprite_setStructHalfwordPairOnThree_8117084_battle_chipSelectScrollOutTick_8124FE0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_chipSelectScrollOutTick_8124FE0){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Field offsets used by the chip-select scroll-out tick (battle object struct). */
#define oChipScroll_Pos        0x74  /* scroll position, counts down by 2 per tick */
#define oChipScroll_Latch70    0x70  /* set to 0xFF every tick */
#define oChipScroll_Byte2      0x02  /* byte set to 0x30 when the scroll finishes */
#define oChipScroll_State      0x60  /* state/mode, 5 selects the value at 0x26 */
#define oChipScroll_Value26    0x26  /* halfword used when state == 5 */
#define oChipScroll_Cursor68   0x68  /* cursor id, 0x1D selects the halfword at 0x3A */
#define oChipScroll_Value3A    0x3A  /* halfword used when cursor == 0x1D */
#define oChipScroll_Slot64     0x64  /* slot id, 0xF selects the halfword at 0x30 */
#define oChipScroll_Value30    0x30  /* halfword used when slot == 0xF */

#define CHIP_SCROLL_OUT_END_POS   0x58  /* scroll position where the slide-out stops */
#define CHIP_SCROLL_OUT_HOLD_BYTE 0x30
#define CHIP_SCROLL_OUT_LIMIT     0x60  /* scroll position at which the sprites switch */

/* One frame of the chip-select scroll-out animation for battle object `obj`. */
static void chip_select_scroll_out_tick(u32 obj) {
    /* Reset the chip slot sprite buffer for this frame. */
    call_battleObject_initChipSpriteSlotBuffer_8126818_battle_chipSelectScrollOutTick_8124FE0(0, obj);

    /* Slide the scroll position toward its end; stop and mark the object at the end. */
    s32 scrollPos = (s32)LD32(obj + oChipScroll_Pos) - 2;
    ST32(obj + oChipScroll_Pos, (u32)scrollPos);
    if (scrollPos <= CHIP_SCROLL_OUT_END_POS) {
        ST32(obj + oChipScroll_Pos, CHIP_SCROLL_OUT_END_POS);
        ST8(obj + oChipScroll_Byte2, CHIP_SCROLL_OUT_HOLD_BYTE);
    }

    ST32(obj + oChipScroll_Latch70, 0xFF);

    /* Advance the transition and redraw the chip select visuals. */
    call_battle_runTransition_8125444_battle_chipSelectScrollOutTick_8124FE0(obj);
    call_battle_redrawChipSelectScrollColumn_battle_chipSelectScrollOutTick_8124FE0(obj);
    call_battle_drawChipSlotStripsTick_8126114(obj);

    /* First sprite update: its arguments depend on the state and scroll position
     * read after the calls above. */
    u32 state = LD32(obj + oChipScroll_State);
    scrollPos = (s32)LD32(obj + oChipScroll_Pos);
    u32 spriteArg0 = state;
    u32 spriteValue = (state == 5) ? LD16(obj + oChipScroll_Value26) : 0;
    if (scrollPos <= CHIP_SCROLL_OUT_LIMIT) {
        u32 cursor = LD32(obj + oChipScroll_Cursor68);
        spriteArg0 = cursor;
        spriteValue = (cursor == 0x1D) ? LD16(obj + oChipScroll_Value3A) : 0;
    }
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_chipSelectScrollOutTick_8124FE0(spriteArg0, spriteValue, 4);

    /* Second sprite update, keyed by the slot id. */
    u32 slot = LD32(obj + oChipScroll_Slot64);
    u32 slotValue = (slot == 0xF) ? LD16(obj + oChipScroll_Value30) : 0;
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_chipSelectScrollOutTick_8124FE0(slot, slotValue, 7);
}

/* battle_chipSelectScrollOutTick_8124FE0(r5 = battle object) */
Next battle_chipSelectScrollOutTick_8124FE0(void) {
    chip_select_scroll_out_tick(R5);
    RETURN_TO_CALLER();
}

/* ── battle_tickChipSendTransition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_tickChipSendTransition;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_tickChipSendTransition call_battleObject_initChipSpriteSlotBuffer_8126818_battle_tickChipSendTransition(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_tickChipSendTransition){ R5, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runTransition_8125444_result_battle_tickChipSendTransition;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_battle_tickChipSendTransition call_battle_runTransition_8125444_battle_tickChipSendTransition(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_battle_tickChipSendTransition){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: the r3-r9 left by battle_redrawChipSelectScrollColumn are outputs of this function, so it must run as a guest call */
static inline void call_battle_redrawChipSelectScrollColumn_battle_tickChipSendTransition(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_redrawChipSelectScrollColumn);
}

/* register form: the r3-r9 left by battle_drawChipSlotStripsTick_8126114 are outputs of this function, so it must run as a guest call */
static inline void call_battle_drawChipSlotStripsTick_8126114_battle_tickChipSendTransition(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawChipSlotStripsTick_8126114);
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_tickChipSendTransition;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_tickChipSendTransition call_sprite_setStructHalfwordPairOnThree_8117084_battle_tickChipSendTransition(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_tickChipSendTransition){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_queueFixedOverlayOam_result_battle_tickChipSendTransition;
/* register form: generated wrapper: battle_queueFixedOverlayOam has no typed C interface yet */
static inline call_battle_queueFixedOverlayOam_result_battle_tickChipSendTransition call_battle_queueFixedOverlayOam_battle_tickChipSendTransition(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_queueFixedOverlayOam);
    return (call_battle_queueFixedOverlayOam_result_battle_tickChipSendTransition){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-object fields used by the chip send transition (battle object at obj). */
#define SEND_PHASE_OFF      0x74  /* u32 phase counter, +2 per tick, clamped at SEND_PHASE_END */
#define SEND_STATE_OFF      0x02  /* u8 object state, set to SEND_DONE_STATE when the send ends */
#define SEND_OVERLAY_OFF    0x70  /* u32 overlay id, forced to 0xFF every tick */
#define SEND_PHASE_END      0x6A  /* phase value at which the send is finished */
#define SEND_PHASE_LATE     0x60  /* from this phase on, sprite 1 uses the late-phase source */
#define SEND_DONE_STATE     0x24  /* object state written when the send finishes */

/* Advance the chip send transition of one battle object by one tick. */
static void tick_chip_send_transition(SubMenu *obj) {
    u32 phase;
    u32 arg0;
    u32 arg1;

    /* Set up the chip sprite slot buffer (argument 1). */
    call_battleObject_initChipSpriteSlotBuffer_8126818_battle_tickChipSendTransition(1, (u32)(uintptr_t)obj);

    /* Advance the phase by 2. When it reaches the end, clamp it and mark the send as done. */
    phase = obj->FrameTimer + 2;
    obj->FrameTimer = phase;
    if ((s32)phase >= SEND_PHASE_END) {
        phase = SEND_PHASE_END;
        obj->FrameTimer = phase;
        obj->JumpOffset02 = SEND_DONE_STATE;
    }
    obj->CursorMoved = 0xFF;

    /* Run the transition, the chip select scroll column and the chip slot strips. */
    call_battle_runTransition_8125444_battle_tickChipSendTransition(obj);
    call_battle_redrawChipSelectScrollColumn_battle_tickChipSendTransition((u32)(uintptr_t)obj);
    call_battle_drawChipSlotStripsTick_8126114_battle_tickChipSendTransition((u32)(uintptr_t)obj);

    /* First sprite argument pair. Early phases key on field 0x68 (== 0x1D, halfword 0x3A);
     * late phases key on field 0x60 (== 5, halfword 0x26). */
    phase = obj->FrameTimer;
    if ((s32)phase < (s32)SEND_PHASE_LATE) {
        arg0 = obj->SpawnState;
        arg1 = (arg0 == 0x1D) ? obj->TileIndexHigh : 0;
    } else {
        arg0 = obj->HistoryCursor;
        arg1 = (arg0 == 5) ? obj->CursorBPrev : 0;
    }
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_tickChipSendTransition(arg0, arg1, 4);

    /* Second sprite argument pair: field 0x64 (== 0xF) selects halfword 0x30. */
    arg0 = obj->AltFlag;
    arg1 = (arg0 == 0xF) ? obj->PageScroll : 0;
    call_sprite_setStructHalfwordPairOnThree_8117084_battle_tickChipSendTransition(arg0, arg1, 7);

    /* Queue the fixed overlay OAM entries. */
    call_battle_queueFixedOverlayOam_battle_tickChipSendTransition(obj);
}

/* battle_tickChipSendTransition: r5 = battle object. Returns nothing. */
Next battle_tickChipSendTransition(void) {
    tick_chip_send_transition(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runIntro_812508C_812509C ── */
/* register form: calls battleObject_initChipSpriteSlotBuffer_8126818 outside this file, which has no typed C interface yet */
static void sub_8126818_reg(u32 arg) {
    R0 = arg;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
}

/* register form: calls battle_input_tick_8125784 outside this file, which has no typed C interface yet */
static void sub_8125784_reg(u32 arg) {
    R0 = arg;
    GUEST_CALL(battle_input_tick_8125784);
}

/* register form: calls battle_runTransition_8125444 outside this file, which has no typed C interface yet */
static void sub_8125444_reg(void) {
    GUEST_CALL(battle_runTransition_8125444);
}

/* register form: calls battle_drawChipSlotStripsAltTick_8126184 outside this file, which has no typed C interface yet */
static void sub_8126184_reg(void) {
    GUEST_CALL(battle_drawChipSlotStripsAltTick_8126184);
}

/* register form: calls battle_drawChipSlotStripsTick_8126114 outside this file, which has no typed C interface yet */
static void sub_8126114_reg(void) {
    GUEST_CALL(battle_drawChipSlotStripsTick_8126114);
}

/* register form: calls sub_8126554 outside this file, which has no typed C interface yet */
static void sub_8126554_reg(void) {
    GUEST_CALL(sub_8126554);
}

/* register form: calls battle_queueIntroRevealOamEntries_812674C outside this file, which has no typed C interface yet */
static void sub_812674C_reg(void) {
    GUEST_CALL(battle_queueIntroRevealOamEntries_812674C);
}

/* register form: calls sprite_queueBattleOamEntry outside this file, which has no typed C interface yet */
static void sub_81267A8_reg(void) {
    GUEST_CALL(sprite_queueBattleOamEntry);
}

/* register form: calls battle_queueFixedOverlayOam outside this file, which has no typed C interface yet */
static void sub_81267F0_reg(void) {
    GUEST_CALL(battle_queueFixedOverlayOam);
}

/* Initialize battle-state fields on the object pointed to by R5, then run the
 * appropriate intro branch (battle_drawChipSlotStripsAltTick_8126184 vs battle_drawChipSlotStripsTick_8126114) based on a flag word,
 * finishing with the standard post-intro calls. */
static void do_battle_intro(SubMenu *obj) {
    sub_8126818_reg(1);

    obj->YesNoCursor = 4;
    obj->StagedY = obj->StagedX;
    obj->Unk_42 = obj->Unk_40;

    sub_8125784_reg(0x28);
    sub_8125444_reg();

    if (obj->AltFlag != 0) {
        sub_8126114_reg();
    } else {
        sub_8126184_reg();
    }

    sub_8126554_reg();
    sub_812674C_reg();
    sub_81267A8_reg();
    sub_81267F0_reg();
}

Next battle_runIntro_812508C_812509C(void) {
    do_battle_intro(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runUpdatesAndCheckFade_81250E0 ── */
/* Scene state value and fade-check result used when a screen fade is running. */
enum {
    SCENE_STATE_FADE_RUNNING = 8,
    FADE_CHECK_RESULT_ACTIVE = 8,
};

/* Run five battle sub-updates, then check whether a screen fade is active.
 * If a fade is active, set the scene state to the fade-running value and report it.
 * Otherwise report the fade-check result and flag the result as zero. */

/* register form: calls battle_queueIntroRevealOamEntries_812674C outside this file, which has no typed C interface yet */
static void call_battle_queueIntroRevealOamEntries_812674C_battle_runUpdatesAndCheckFade_81250E0(void) {
    GUEST_CALL(battle_queueIntroRevealOamEntries_812674C);
}

/* register form: calls sprite_queueBattleOamEntry outside this file, which has no typed C interface yet */
static void call_sprite_queueBattleOamEntry_battle_runUpdatesAndCheckFade_81250E0(void) {
    GUEST_CALL(sprite_queueBattleOamEntry);
}

/* register form: calls battle_runTransition_8125444 outside this file, which has no typed C interface yet */
static void call_battle_runTransition_8125444_battle_runUpdatesAndCheckFade_81250E0(void) {
    GUEST_CALL(battle_runTransition_8125444);
}

/* register form: calls battle_drawCustFolderSlots_8125D10 outside this file, which has no typed C interface yet */
static void call_battle_drawCustFolderSlots_8125D10_battle_runUpdatesAndCheckFade_81250E0(void) {
    GUEST_CALL(battle_drawCustFolderSlots_8125D10);
}

/* register form: calls sub_81264F4 outside this file, which has no typed C interface yet */
static void call_sub_81264F4(void) {
    GUEST_CALL(sub_81264F4);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static u32 call_is_screen_fade_active(bool *fade_is_active) {
    GUEST_CALL(IsScreenFadeActive);
    *fade_is_active = !ZERO_FLAG();   /* Z clear: fade is active */
    return R0;
}

/* Returns 1 when a fade was active (flags N=0, Z=0) and 0 otherwise (flags N=0, Z=1).
 * The fade-check result is written through result_out in both cases. */
static u32 battle_update_and_fade_check(BattleState *scene, u32 *result_out) {
    call_battle_queueIntroRevealOamEntries_812674C_battle_runUpdatesAndCheckFade_81250E0();
    call_sprite_queueBattleOamEntry_battle_runUpdatesAndCheckFade_81250E0();
    call_battle_runTransition_8125444_battle_runUpdatesAndCheckFade_81250E0();
    call_battle_drawCustFolderSlots_8125D10_battle_runUpdatesAndCheckFade_81250E0();
    call_sub_81264F4();

    bool fade_active;
    u32 fade_status = call_is_screen_fade_active(&fade_active);

    if (fade_active) {
        scene->Index_01 = SCENE_STATE_FADE_RUNNING;
        *result_out = FADE_CHECK_RESULT_ACTIVE;
        return 1;     /* nonzero: flags N=0, Z=0 */
    }
    *result_out = fade_status;
    return 0;         /* zero: flags N=0, Z=1 */
}

/* battle_runUpdatesAndCheckFade_81250E0() -> nz, result, c, v */
Next battle_runUpdatesAndCheckFade_81250E0(void) {
    u32 result;
    u32 flag_source = battle_update_and_fade_check(G(BattleState, R5), &result);
    R0 = result;
    SET_FLAGS_NZ(flag_source);
    RETURN_TO_CALLER();
}

/* ── battle_transitionStepWaitForFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch3, scratch4, transition, scratch6, scratch7; } call_battle_queueIntroRevealOamEntries_812674C_result_battle_transitionStepWaitForFade;
/* register form: generated wrapper: battle_queueIntroRevealOamEntries_812674C has no typed C interface yet */
static inline call_battle_queueIntroRevealOamEntries_812674C_result_battle_transitionStepWaitForFade call_battle_queueIntroRevealOamEntries_812674C_battle_transitionStepWaitForFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_queueIntroRevealOamEntries_812674C);
    return (call_battle_queueIntroRevealOamEntries_812674C_result_battle_transitionStepWaitForFade){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 scratch3, scratch4, transition, scratch6, scratch7; } call_sprite_queueBattleOamEntry_result_battle_transitionStepWaitForFade;
/* register form: generated wrapper: sprite_queueBattleOamEntry has no typed C interface yet */
static inline call_sprite_queueBattleOamEntry_result_battle_transitionStepWaitForFade call_sprite_queueBattleOamEntry_battle_transitionStepWaitForFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_queueBattleOamEntry);
    return (call_sprite_queueBattleOamEntry_result_battle_transitionStepWaitForFade){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 scratch3, scratch4, transition, scratch6, scratch7, scratch8, scratch9, scratch10, scratch11, scratch12; } call_battle_runTransition_8125444_result_battle_transitionStepWaitForFade;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_battle_transitionStepWaitForFade call_battle_runTransition_8125444_battle_transitionStepWaitForFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_battle_transitionStepWaitForFade){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 scratch4, transition, scratch6, scratch7, scratch8, scratch9; } call_submenu_redrawFolderScreen_result_battle_transitionStepWaitForFade;
/* register form: generated wrapper: submenu_redrawFolderScreen has no typed C interface yet */
static inline call_submenu_redrawFolderScreen_result_battle_transitionStepWaitForFade call_submenu_redrawFolderScreen_battle_transitionStepWaitForFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_redrawFolderScreen);
    return (call_submenu_redrawFolderScreen_result_battle_transitionStepWaitForFade){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 scratch2, scratch4, transition, scratch6, scratch7; } call_wrapper_sub8126570_fixedArgs_812650C_result_battle_transitionStepWaitForFade;
/* register form: generated wrapper: wrapper_sub8126570_fixedArgs_812650C has no typed C interface yet */
static inline call_wrapper_sub8126570_fixedArgs_812650C_result_battle_transitionStepWaitForFade call_wrapper_sub8126570_fixedArgs_812650C_battle_transitionStepWaitForFade(u32 r5) {
    R5 = r5;
    GUEST_CALL(wrapper_sub8126570_fixedArgs_812650C);
    return (call_wrapper_sub8126570_fixedArgs_812650C_result_battle_transitionStepWaitForFade){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 fadeActive, scratch1, scratch3; bool z, n, c, v; } call_IsScreenFadeActive_result_battle_transitionStepWaitForFade;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_transitionStepWaitForFade call_IsScreenFadeActive_battle_transitionStepWaitForFade(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_transitionStepWaitForFade){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle state step reached once the intro fade has finished. */
enum { TRANSITION_STEP_AFTER_FADE = 8 };

typedef struct {
    u32 fadeResult;         /* value left in the first result register */
    u32 nzValue;            /* value the final N/Z flags reflect */
    u32 transitionAfterRun; /* transition address as returned by battle_runTransition */
} TransitionFadeWait;

/* Keep drawing the battle intro while the screen fades, then move to the next
 * transition step once IsScreenFadeActive returns with Z clear.
 * C and V are left as IsScreenFadeActive set them.
 * The state is passed both as a typed pointer and as the guest address the
 * drawing routines expect (the same object, which they leave unchanged). */
static TransitionFadeWait transition_wait_for_fade(BattleState *battleState, u32 battleStateAddr) {
    u32 transition = battleStateAddr;
    TransitionFadeWait result;

    /* Per-frame intro drawing; each routine hands the transition on to the next. */
    transition = call_battle_queueIntroRevealOamEntries_812674C_battle_transitionStepWaitForFade(transition).transition;
    transition = call_sprite_queueBattleOamEntry_battle_transitionStepWaitForFade(transition).transition;
    transition = call_battle_runTransition_8125444_battle_transitionStepWaitForFade(transition).transition;
    result.transitionAfterRun = transition;
    transition = call_submenu_redrawFolderScreen_battle_transitionStepWaitForFade(transition).transition;
    transition = call_wrapper_sub8126570_fixedArgs_812650C_battle_transitionStepWaitForFade(transition).transition;

    call_IsScreenFadeActive_result_battle_transitionStepWaitForFade fade = call_IsScreenFadeActive_battle_transitionStepWaitForFade();

    if (fade.z) {
        /* Fade still running: stay on this step. */
        result.fadeResult = fade.fadeActive;
        result.nzValue = 0;
    } else {
        battleState->Index_01 = TRANSITION_STEP_AFTER_FADE;
        result.fadeResult = TRANSITION_STEP_AFTER_FADE;
        result.nzValue = TRANSITION_STEP_AFTER_FADE;
    }
    return result;
}

/* battle_transitionStepWaitForFade(r5 = transition state) */
Next battle_transitionStepWaitForFade(void) {
    TransitionFadeWait result = transition_wait_for_fade(G(BattleState, R5), R5);
    R0 = result.fadeResult;
    R5 = result.transitionAfterRun;
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_drawIntroScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch3, scratch4, scratch5, scratch6, scratch7; } call_battle_queueIntroRevealOamEntries_812674C_result;
/* register form: generated wrapper: battle_queueIntroRevealOamEntries_812674C has no typed C interface yet */
static inline call_battle_queueIntroRevealOamEntries_812674C_result call_battle_queueIntroRevealOamEntries_812674C(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_queueIntroRevealOamEntries_812674C);
    return (call_battle_queueIntroRevealOamEntries_812674C_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 scratch3, scratch4, scratch5, scratch6, scratch7; } call_sprite_queueBattleOamEntry_result_battle_drawIntroScene;
/* register form: generated wrapper: sprite_queueBattleOamEntry has no typed C interface yet */
static inline call_sprite_queueBattleOamEntry_result_battle_drawIntroScene call_sprite_queueBattleOamEntry_battle_drawIntroScene(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_queueBattleOamEntry);
    return (call_sprite_queueBattleOamEntry_result_battle_drawIntroScene){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 scratch3, scratch4, entity, scratch6, scratch7, scratch8, scratch9, toolkit, scratch11, scratch12; } call_battle_runTransition_8125444_result_battle_drawIntroScene;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_battle_drawIntroScene call_battle_runTransition_8125444_battle_drawIntroScene(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_battle_drawIntroScene){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 scratch4, scratch5, scratch6, scratch7, scratch8, scratch9; } call_bg_drawArenaTiles_8125E78_result_battle_drawIntroScene;
/* register form: generated wrapper: bg_drawArenaTiles_8125E78 has no typed C interface yet */
static inline call_bg_drawArenaTiles_8125E78_result_battle_drawIntroScene call_bg_drawArenaTiles_8125E78_battle_drawIntroScene(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(bg_drawArenaTiles_8125E78);
    return (call_bg_drawArenaTiles_8125E78_result_battle_drawIntroScene){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 scratch2, scratch4, scratch5, scratch6, scratch7; } call_sub_8126524_result_battle_drawIntroScene;
/* register form: generated wrapper: sub_8126524 has no typed C interface yet */
static inline call_sub_8126524_result_battle_drawIntroScene call_sub_8126524_battle_drawIntroScene(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sub_8126524);
    return (call_sub_8126524_result_battle_drawIntroScene){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 fadeActiveFlag, scratch1, scratch3; bool z, n, c, v; } call_IsScreenFadeActive_result_battle_drawIntroScene;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_drawIntroScene call_IsScreenFadeActive_battle_drawIntroScene(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_drawIntroScene){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Step the intro moves to while a screen fade is running. */
#define INTRO_STEP_FADING 8

typedef struct {
    u32 returnValue;  /* value left in the first result register */
    u32 nzValue;      /* value that the final N/Z flags describe */
    u32 controller;   /* intro controller as the transition pump leaves it */
} IntroDrawResult;

/* Draw one frame of the battle intro: queue the reveal and battle sprites, run
 * the transition effect and draw the arena. If a screen fade is active, advance
 * the intro to its fading step. */
static IntroDrawResult draw_battle_intro_scene(ObjectHeader *controller) {
    call_battle_queueIntroRevealOamEntries_812674C(controller);
    call_sprite_queueBattleOamEntry_battle_drawIntroScene(controller);
    call_battle_runTransition_8125444_result_battle_drawIntroScene transition =
        call_battle_runTransition_8125444_battle_drawIntroScene(controller);
    call_bg_drawArenaTiles_8125E78_battle_drawIntroScene(controller);
    call_sub_8126524_battle_drawIntroScene(controller);

    call_IsScreenFadeActive_result_battle_drawIntroScene fade = call_IsScreenFadeActive_battle_drawIntroScene();

    IntroDrawResult result;
    result.controller = transition.entity;
    if (fade.z) {
        /* No fade running: the return value and N/Z stay as the fade check left them. */
        result.returnValue = fade.fadeActiveFlag;
        result.nzValue = 0;
    } else {
        controller->Index = INTRO_STEP_FADING;
        result.returnValue = INTRO_STEP_FADING;
        result.nzValue = INTRO_STEP_FADING;
    }
    return result;
}

/* battle_drawIntroScene(r5 = intro controller); C and V are left by IsScreenFadeActive */
Next battle_drawIntroScene(void) {
    IntroDrawResult result = draw_battle_intro_scene(G(ObjectHeader, R5));
    R0 = result.returnValue;
    R5 = result.controller;
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_transitionAnimUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_battle_queueIntroRevealOamEntries_812674C_result_battle_transitionAnimUpdate;
/* register form: generated wrapper: battle_queueIntroRevealOamEntries_812674C has no typed C interface yet */
static inline call_battle_queueIntroRevealOamEntries_812674C_result_battle_transitionAnimUpdate call_battle_queueIntroRevealOamEntries_812674C_battle_transitionAnimUpdate(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_queueIntroRevealOamEntries_812674C);
    return (call_battle_queueIntroRevealOamEntries_812674C_result_battle_transitionAnimUpdate){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_sprite_queueBattleOamEntry_result_battle_transitionAnimUpdate;
/* register form: generated wrapper: sprite_queueBattleOamEntry has no typed C interface yet */
static inline call_sprite_queueBattleOamEntry_result_battle_transitionAnimUpdate call_sprite_queueBattleOamEntry_battle_transitionAnimUpdate(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_queueBattleOamEntry);
    return (call_sprite_queueBattleOamEntry_result_battle_transitionAnimUpdate){ R3, R4, R5, R6, R7 };
}

u32 battle_runTransition(u32 entity);
/* generated wrapper: battle_runTransition_8125444 calls its typed function battle_runTransition directly (C values, no guest registers) */
static inline void call_battle_runTransition_8125444_battle_transitionAnimUpdate(SubMenu *entity) {
    battle_runTransition((u32)(uintptr_t)entity);
}

void redraw_chip_select_scroll_column(SubMenu *scroll);
/* generated wrapper: battle_redrawChipSelectScrollColumn calls its typed function redraw_chip_select_scroll_column directly (C values, no guest registers) */
static inline void call_battle_redrawChipSelectScrollColumn_battle_transitionAnimUpdate(SubMenu *scroll) {
    redraw_chip_select_scroll_column(scroll);
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_battle_transitionAnimQueueOam_result;
/* register form: generated wrapper: battle_transitionAnimQueueOam has no typed C interface yet */
static inline call_battle_transitionAnimQueueOam_result call_battle_transitionAnimQueueOam(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_transitionAnimQueueOam);
    return (call_battle_transitionAnimQueueOam_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_battle_transitionAnimUpdate;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_transitionAnimUpdate call_IsScreenFadeActive_battle_transitionAnimUpdate(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_transitionAnimUpdate){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_transitionAnimUpdate (0812514C): run one frame of the battle transition
 * animation on the transition object in r5. Once the screen fade has finished
 * (IsScreenFadeActive returns false), mark the object as done with state 8.
 *
 * The adapter sets N and Z from nzValue: 0 when the fade is still active (Z set,
 * the original's taken branch), 8 when the state was written (the original's
 * "mov r0, #8" leaves Z clear). C and V are not set here, so they keep the
 * values from the last callee. */

#define TRANSITION_ANIM_DONE_STATE 8   /* value written to transition object + 1 */

typedef struct {
    u32 r0;        /* r0 on return */
    u32 nzValue;   /* value whose N/Z flags the original leaves behind */
} TransitionAnimResult;

static TransitionAnimResult battle_transitionAnimUpdate_impl(SubMenu *transitionObj) {
    TransitionAnimResult res;

    /* Queue the sprites and draw each layer of the transition. */
    call_battle_queueIntroRevealOamEntries_812674C_battle_transitionAnimUpdate(transitionObj);
    call_sprite_queueBattleOamEntry_battle_transitionAnimUpdate(transitionObj);
    call_battle_runTransition_8125444_battle_transitionAnimUpdate(transitionObj);
    call_battle_redrawChipSelectScrollColumn_battle_transitionAnimUpdate(transitionObj);
    call_battle_transitionAnimQueueOam(transitionObj);

    /* Once the screen fade has finished, mark the transition as done. */
    call_IsScreenFadeActive_result_battle_transitionAnimUpdate fade = call_IsScreenFadeActive_battle_transitionAnimUpdate();
    if (fade.z) {
        res.r0 = fade.r0;
        res.nzValue = 0;               /* Z set: the fade is still running */
    } else {
        transitionObj->JumpOffset01 = TRANSITION_ANIM_DONE_STATE;
        res.r0 = TRANSITION_ANIM_DONE_STATE;
        res.nzValue = TRANSITION_ANIM_DONE_STATE;
    }
    return res;
}

/* battle_transitionAnimUpdate: r5 = transition object, r0 = result, flags from the last MOV/branch */
Next battle_transitionAnimUpdate(void) {
    TransitionAnimResult res = battle_transitionAnimUpdate_impl(G(SubMenu, R5));
    R0 = res.r0;
    SET_FLAGS_NZ(res.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_transitionTick_8125170 ── */
/* register form: calls battle_queueIntroRevealOamEntries_812674C outside this file, which has no typed C interface yet */
static void call_812674C(void) {
    GUEST_CALL(battle_queueIntroRevealOamEntries_812674C);
}

/* register form: calls sprite_queueBattleOamEntry outside this file, which has no typed C interface yet */
static void call_81267A8(void) {
    GUEST_CALL(sprite_queueBattleOamEntry);
}

/* register form: calls battle_runTransition_8125444 outside this file, which has no typed C interface yet */
static void call_8125444(void) {
    GUEST_CALL(battle_runTransition_8125444);
}

/* register form: calls battle_drawChipSlotStripsTick_8126114 outside this file, which has no typed C interface yet */
static void call_8126114(void) {
    GUEST_CALL(battle_drawChipSlotStripsTick_8126114);
}

/* register form: calls sub_8126554 outside this file, which has no typed C interface yet */
static void call_8126554(void) {
    GUEST_CALL(sub_8126554);
}

/* register form: calls battle_queueFixedOverlayOam outside this file, which has no typed C interface yet */
static void call_81267F0(void) {
    GUEST_CALL(battle_queueFixedOverlayOam);
}

/* register form: IsScreenFadeActive's condition flags must reach the caller
 * verbatim when Z is set (fade inactive → beq taken), but must be partially
 * overwritten by MOV R0,#8's N/Z when Z is clear (fade active → store path).
 * A single SET_FLAGS call in the adapter cannot express both paths, and the
 * C/V flags always originate from IsScreenFadeActive regardless of branch. */
static u32 fade_check_and_store(SubMenu *battle_obj) {
    GUEST_CALL(IsScreenFadeActive);
    if (ZERO_FLAG())
        return R0;                /* fade inactive: beq, flags already correct */
    R0 = 8;
    ST8((u32)(uintptr_t)battle_obj + 1, 8);       /* advance phase byte */
    SET_FLAGS_NZ(R0);             /* mov r0, #8 → N=0, Z=0; C,V unchanged */
    return 8;
}

/* Run one tick of the battle visual-transition sequence.
 * Calls six stage-update routines, then checks whether the screen-fade
 * animation is still playing. If it is, writes phase byte 8 into the
 * battle object at [r5+1]. Returns the resulting R0. */
static u32 battle_transition_tick(SubMenu *battle_obj) {
    call_812674C();
    call_81267A8();
    call_8125444();
    call_8126114();
    call_8126554();
    call_81267F0();
    return fade_check_and_store(battle_obj);
}

/* battle_transitionTick_8125170(r5 = battle-object pointer) -> r0; flags from IsScreenFadeActive path */
Next battle_transitionTick_8125170(void) {
    R0 = battle_transition_tick(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tickObjectFrameRefreshSprites_8125198 ── */
/* register form: calls battleObject_initChipSpriteSlotBuffer_8126818 outside this file, which has no typed C interface yet */
static void call_sub_8126818_zero(void) {
    R0 = 0;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
}

/* register form: calls battle_runTransition_8125444 outside this file, which has no typed C interface yet */
static void call_sub_8125444_sub_8125198(void) {
    GUEST_CALL(battle_runTransition_8125444);
}

/* register form: calls bg_drawArenaTiles_8125E78 outside this file, which has no typed C interface yet */
static void call_sub_8125E78_sub_8125198(void) {
    GUEST_CALL(bg_drawArenaTiles_8125E78);
}

/* register form: calls battle_drawChipSlotStripsAltTick_8126184 outside this file, which has no typed C interface yet */
static void call_sub_8126184(void) {
    GUEST_CALL(battle_drawChipSlotStripsAltTick_8126184);
}

/* register form: calls sprite_setStructHalfwordPairOnThree_8117084 outside this file,
 * which has no typed C interface yet */
static void call_sprite_set(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
}

/* Subtract 2 from the object's frame counter at +0x74, clamp it to a minimum of 0x6A,
 * finalize it and update two sprite frame slots from the object's animation state.
 *
 * Operates directly on the object memory at `addr` (R5 passed in). */
static void tick_object_frame(SubMenu *addr) {
    call_sub_8126818_zero();

    u32 frame = addr->FrameTimer - 2;
    addr->FrameTimer = frame;

    if ((s32)frame <= 0x6A) {
        addr->FrameTimer = 0x6A;
        addr->JumpOffset02 = 0x30;
    }

    addr->CursorMoved = 0xFF;

    call_sub_8125444_sub_8125198();
    call_sub_8125E78_sub_8125198();
    call_sub_8126184();

    /* First sprite slot (index 4): normally 0, but if the object kind is 5, use +0x26. */
    u32 kind1 = addr->HistoryCursor;
    u32 r1 = 0;
    if (kind1 == 5)
        r1 = addr->CursorBPrev;
    call_sprite_set(kind1, r1, 4);

    /* Second sprite slot (index 7): normally 0, but if the object kind is 0x27 use +0x1C;
     * and if the clamped frame is <= 0x60 and kind is 0x1D, use +0x3A instead. */
    u32 kind2 = addr->SpawnState;
    r1 = 0;
    if (kind2 == 0x27)
        r1 = addr->SavedIndex;
    u32 frame_after = addr->FrameTimer;
    if ((s32)frame_after <= 0x60) {
        r1 = 0;
        u32 kind2b = addr->PendingOperation;
        if (kind2b == 0x1D)
            r1 = addr->TileIndexHigh;
        kind2 = kind2b;
    }
    call_sprite_set(kind2, r1, 7);
}

Next battle_tickObjectFrameRefreshSprites_8125198(void) {
    tick_object_frame(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runIntroFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6; } call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_runIntroFrame;
/* register form: generated wrapper: battleObject_initChipSpriteSlotBuffer_8126818 has no typed C interface yet */
static inline call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_runIntroFrame call_battleObject_initChipSpriteSlotBuffer_8126818_battle_runIntroFrame(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_initChipSpriteSlotBuffer_8126818);
    return (call_battleObject_initChipSpriteSlotBuffer_8126818_result_battle_runIntroFrame){ R5, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runTransition_8125444_result_battle_runIntroFrame;
/* register form: generated wrapper: battle_runTransition_8125444 has no typed C interface yet */
static inline call_battle_runTransition_8125444_result_battle_runIntroFrame call_battle_runTransition_8125444_battle_runIntroFrame(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runTransition_8125444);
    return (call_battle_runTransition_8125444_result_battle_runIntroFrame){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_bg_drawArenaTiles_8125E78_result_battle_runIntroFrame;
/* register form: generated wrapper: bg_drawArenaTiles_8125E78 has no typed C interface yet */
static inline call_bg_drawArenaTiles_8125E78_result_battle_runIntroFrame call_bg_drawArenaTiles_8125E78_battle_runIntroFrame(u32 r5) {
    R5 = r5;
    GUEST_CALL(bg_drawArenaTiles_8125E78);
    return (call_bg_drawArenaTiles_8125E78_result_battle_runIntroFrame){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9; } call_battle_drawChipSlotStripsAltTick_8126184_result;
/* register form: generated wrapper: battle_drawChipSlotStripsAltTick_8126184 has no typed C interface yet */
static inline call_battle_drawChipSlotStripsAltTick_8126184_result call_battle_drawChipSlotStripsAltTick_8126184(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawChipSlotStripsAltTick_8126184);
    return (call_battle_drawChipSlotStripsAltTick_8126184_result){ R3, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_runIntroFrame;
/* register form: generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 has no typed C interface yet */
static inline call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_runIntroFrame call_sprite_setStructHalfwordPairOnThree_8117084_battle_runIntroFrame(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setStructHalfwordPairOnThree_8117084);
    return (call_sprite_setStructHalfwordPairOnThree_8117084_result_battle_runIntroFrame){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_queueFixedOverlayOam_result;
/* register form: generated wrapper: battle_queueFixedOverlayOam has no typed C interface yet */
static inline call_battle_queueFixedOverlayOam_result call_battle_queueFixedOverlayOam(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_queueFixedOverlayOam);
    return (call_battle_queueFixedOverlayOam_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_runIntroFrame: one frame of the battle intro. Advances the intro timer,
 * draws the arena and chip-slot strips, queues the sprite pieces, then the fixed
 * overlay. Field offsets are from the battle object (r5). */

#define INTRO_TIMER          0x74   /* frame counter: +2 per frame, clamped at INTRO_TIMER_END */
#define INTRO_TIMER_STEP     2
#define INTRO_TIMER_END      0x7C
#define INTRO_STATE_BYTE     0x02   /* byte set to INTRO_STATE_DONE when the timer ends */
#define INTRO_STATE_DONE     0x18
#define OBJ_FRAME_MARK       0x70   /* word set to 0xFF every frame */

/* Runs one intro frame. The last wrapper call leaves the final registers and
 * flags, so nothing is returned. */
static void advance_intro_frame(u32 r5) {
    u32 timer;

    r5 = call_battleObject_initChipSpriteSlotBuffer_8126818_battle_runIntroFrame(1, r5).r5;

    /* Advance the intro timer; at the end, clamp it and set the state byte. */
    timer = LD32(r5 + INTRO_TIMER) + INTRO_TIMER_STEP;
    ST32(r5 + INTRO_TIMER, timer);
    if ((s32)timer >= INTRO_TIMER_END) {
        ST32(r5 + INTRO_TIMER, INTRO_TIMER_END);
        ST8(r5 + INTRO_STATE_BYTE, INTRO_STATE_DONE);
    }

    ST32(r5 + OBJ_FRAME_MARK, 0xFF);

    r5 = call_battle_runTransition_8125444_battle_runIntroFrame(r5).r5;
    r5 = call_bg_drawArenaTiles_8125E78_battle_runIntroFrame(r5).r5;
    r5 = call_battle_drawChipSlotStripsAltTick_8126184(r5).r5;

    /* First sprite set: the halfword at +0x26 is used only when +0x60 == 5. */
    {
        u32 source = LD32(r5 + 0x60);
        u32 param = 0;
        if (source == 5)
            param = LD16(r5 + 0x26);
        r5 = call_sprite_setStructHalfwordPairOnThree_8117084_battle_runIntroFrame(source, param, 4).r5;
    }

    /* Second sprite set: source depends on +0x5C, then on the timer (+0x68 when the timer is 0x72 or less). */
    {
        u32 source = LD32(r5 + 0x5C);
        u32 param = 0;
        if (source == 0x27)
            param = LD16(r5 + 0x1C);
        if ((s32)LD32(r5 + INTRO_TIMER) <= 0x72) {
            param = 0;
            source = LD32(r5 + 0x68);
            if (source == 0x1D)
                param = LD16(r5 + 0x3A);
        }
        r5 = call_sprite_setStructHalfwordPairOnThree_8117084_battle_runIntroFrame(source, param, 7).r5;
    }

    call_battle_queueFixedOverlayOam(G(BattleObject, r5));
}

Next battle_runIntroFrame(void) {
    advance_intro_frame(R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_flagResolve_8125254 ── */
#define EVENT_CHATBOX_FLAG 0x1711
/* eFlags word bit: per-dialogue state, cleared when the chatbox closes */
#define CHATBOX_DIALOGUE_STATE_BIT 0x40

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_set_sub_8125254(u16 flag) {
    R0 = flag >> 8;
    R1 = flag & 0xFF;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();  /* Z set → flag clear; Z clear → flag set */
}

/* register form: calls ClearEventFlagFromImmediate outside this file, which has no typed C interface yet */
void event_flag_clear(u16 flag) {
    R0 = flag >> 8;
    R1 = flag & 0xFF;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* register form: calls chatbox_8040818 outside this file, which has no typed C interface yet */
static void chatbox_close(void) {
    GUEST_CALL(chatbox_8040818);
}

/* register form: calls chatbox_clear_eFlags2009F38 outside this file, which has no typed C interface yet */
static void chatbox_clear_eflags(u32 bits) {
    R0 = bits;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
}

/* register form: calls pet_menuExitToMap_811F708 outside this file, which has no typed C interface yet */
void pet_menu_exit_to_map(void) {
    GUEST_CALL(pet_menuExitToMap_811F708);
}

/* Handle the chatbox/pet-menu decision gated on EVENT_CHATBOX_FLAG.
 * If the flag is set: close the chatbox, clear the dialogue state bit, clear the flag, return 1.
 * Otherwise: exit the pet menu back to the map, return 0. */
static u32 handle_chatbox_flag_action(void) {
    if (event_flag_set_sub_8125254(EVENT_CHATBOX_FLAG)) {
        chatbox_close();
        chatbox_clear_eflags(CHATBOX_DIALOGUE_STATE_BIT);
        event_flag_clear(EVENT_CHATBOX_FLAG);
        return 1;
    }
    pet_menu_exit_to_map();
    return 0;
}

/* chatbox_flagResolve_8125254() -> r0, nz (c,v left by last callee) */
Next chatbox_flagResolve_8125254(void) {
    R0 = handle_chatbox_flag_action();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── initRefs_buildAndDecompressTable_8125280 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_getKeyedTableEntry_811FB84_result;
/* register form: generated wrapper: getKeyedTableEntry_811FB84 has no typed C interface yet */
static inline call_getKeyedTableEntry_811FB84_result call_getKeyedTableEntry_811FB84(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return (call_getKeyedTableEntry_811FB84_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result call_decompAndCopyData(u32 *r0) {
    R0 = (u32)(uintptr_t)r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Each table row is a key pair resolved through getKeyedTableEntry, followed by two literal words.
 * Five rows are copied into the tilemap copy buffer, then a zero terminator is written and
 * two blocks are decompressed. Returns entry_r5 unchanged (the original pops r5 back). */
static u32 build_background_table_and_decompress(u32 entry_r5) {
    u32 table = A_off_8125310;
    u32 buffer = A_iBackgroundTilemapCopyBuffer;
    u32 tableOff = 0;   /* byte offset into the key table */
    u32 bufOff = 0;     /* byte offset into the copy buffer */

    while (tableOff < 0x50) {
        u32 key = LD32(table + tableOff);
        tableOff += 4;
        u32 keyArg = LD32(table + tableOff);
        tableOff += 4;

        u32 resolved = call_getKeyedTableEntry_811FB84(key, keyArg).r0;
        ST32(buffer + bufOff, resolved);
        bufOff += 4;

        /* Copy the two literal words that follow the key pair. */
        for (u32 i = 0; i < 2; i++) {
            ST32(buffer + bufOff, LD32(table + tableOff));
            bufOff += 4;
            tableOff += 4;
        }
    }

    /* Terminate the buffer, then decompress both blocks into place. */
    ST32(buffer + bufOff, 0);
    call_decompAndCopyData(iBackgroundTilemapCopyBuffer);
    call_decompAndCopyData(byte_8125368);

    return entry_r5;
}

/* initRefs_buildAndDecompressTable_8125280: no register inputs; r5 comes back as it went in. */
Next initRefs_buildAndDecompressTable_8125280(void) {
    R5 = build_background_table_and_decompress(R5);
    RETURN_TO_CALLER();
}

/* ── scene_loadBackgrounds_81252C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; } call_call_sub_3005EBA_result;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result call_call_sub_3005EBA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result){ R6, R7 };
}

typedef struct { u32 r3, r6, r7; } call_CopyBackgroundTiles_result_sub_81252C0;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_81252C0 call_CopyBackgroundTiles_sub_81252C0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_81252C0){ R3, R6, R7 };
}

/* Loads background tile graphics and the static + scene-specific tilemaps into VRAM.
 * scene_ptr is the per-scene state pointer (r5 on entry); the tileset index for the
 * scene-specific map lives at [scene_ptr + 0x74]. */
static void load_scene_backgrounds(Rec_load_scene_backgrounds_scene_ptr *scene_ptr) {
    /* register form: the original's "push {r4-r7, lr}" / "pop {r4-r7, pc}" means R4-R7
       must be preserved across the wrapper calls, which run the real callees and let them
       write those registers on the live guest state. Snapshot them and put them back. */
    u32 save_r4 = R4, save_r5 = R5, save_r6 = R6, save_r7 = R7;

    /* Blank two 32x32 tile-block slots (2 and 3) so the upcoming tilemap copies
       overwrite only the parts we want to keep. */
    call_call_sub_3005EBA(0, 2, 2, 0, 0x1E, 0x11);
    call_call_sub_3005EBA(0, 2, 3, 0, 0x1E, 2);

    /* Copy the fixed (scripted) background tilemap into VRAM. */
    call_CopyBackgroundTiles_sub_81252C0(0, 0, 1, A_eTextScript201BA20, 0x1E, 0x14);

    /* Copy the scene-specific tilemap; the tileset id source is (scene->0x74) - 0x95. */
    u32 tilemap = LD32((u32)(uintptr_t)scene_ptr + 0x74) - 0x95;
    call_CopyBackgroundTiles_sub_81252C0(tilemap, 2, 2, A_eTextScript201BF20, 0x5B, 0x11);

    R4 = save_r4; R5 = save_r5; R6 = save_r6; R7 = save_r7;
}

/* scene_loadBackgrounds_81252C0(r5 = scene ptr, r10, lr) -> r5, r6 preserved across the whole call */
Next scene_loadBackgrounds_81252C0(void) {
    load_scene_backgrounds(G(Rec_load_scene_backgrounds_scene_ptr, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runTransition_8125444 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_drawBattleRowSprites_81265DC_result;
/* register form: generated wrapper: drawBattleRowSprites_81265DC has no typed C interface yet */
static inline call_drawBattleRowSprites_81265DC_result call_drawBattleRowSprites_81265DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(drawBattleRowSprites_81265DC);
    return (call_drawBattleRowSprites_81265DC_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_battle_updateChipSprite_8126630_result;
/* register form: generated wrapper: battle_updateChipSprite_8126630 has no typed C interface yet */
static inline call_battle_updateChipSprite_8126630_result call_battle_updateChipSprite_8126630(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_updateChipSprite_8126630);
    return (call_battle_updateChipSprite_8126630_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_battle_runTransition_8125444;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_runTransition_8125444 call_entity_runAllUpdateHandlers_80465BC_battle_runTransition_8125444(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_runTransition_8125444){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_battle_runTransition_8125444;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_runTransition_8125444 call_battle_updateEStructSprites_80465F8_battle_runTransition_8125444(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_runTransition_8125444){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6; } call_sub_81252C0_result;
/* register form: generated wrapper: scene_loadBackgrounds_81252C0 has no typed C interface yet */
static inline call_sub_81252C0_result call_sub_81252C0_battle_runTransition_8125444(Rec_load_scene_backgrounds_scene_ptr *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(scene_loadBackgrounds_81252C0);
    return (call_sub_81252C0_result){ R5, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_sub_812546C_result;
/* register form: generated wrapper: battle_drawBgTileRows_812546C has no typed C interface yet */
static inline call_sub_812546C_result call_sub_812546C_battle_runTransition_8125444(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawBgTileRows_812546C);
    return (call_sub_812546C_result){ R3, R4, R5, R6, R7 };
}

/* battle_runTransition_8125444: run the per-frame battle sprite and entity updates.
 * If the entity's pending-transition flag (+0x70) is set, clear it and run the
 * two transition steps. Returns the entity pointer as left by the last call. */
u32 battle_runTransition(u32 entity) {
    entity = call_drawBattleRowSprites_81265DC(entity).r5;
    entity = call_battle_updateChipSprite_8126630(entity).r5;
    entity = call_entity_runAllUpdateHandlers_80465BC_battle_runTransition_8125444().r5;
    entity = call_battle_updateEStructSprites_80465F8_battle_runTransition_8125444().r5;

    if (LD32(entity + 0x70) != 0) {
        ST32(entity + 0x70, 0);
        entity = call_sub_81252C0_battle_runTransition_8125444(G(Rec_load_scene_backgrounds_scene_ptr, entity)).r5;
        entity = call_sub_812546C_battle_runTransition_8125444(entity).r5;
    }
    return entity;
}

/* battle_runTransition_8125444: r5 = entity -> r5 (other output registers are left by the callees) */
Next battle_runTransition_8125444(void) {
    R5 = battle_runTransition(R5);
    RETURN_TO_CALLER();
}

/* ── battle_drawBgTileRows_812546C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r6, r7; } call_CopyBackgroundTiles_result_sub_812546C;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_812546C call_CopyBackgroundTiles_sub_812546C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_812546C){ R3, R4, R6, R7 };
}

/* Offsets into the BG-object struct passed in r5. */
#define OBJ_TILE_BASE_OFF  0x74   /* base tile index from which row "j" is derived */
#define OBJ_ALT_FLAG_OFF   0x64   /* nonzero selects the alternate pair of tile-ID tables */

/* Copy 2x3 blocks of 32x32 tiles for the background graphic owned by obj.
 * Rows 0-2 are unconditional; rows 3-4 depend on the alt-flag word.
 * The original reloads the tile-base pointer before every call. */
static void redraw_object_tiles(SubMenu *obj) {
    u32 base;

    /* Row 0 */
    base = obj->FrameTimer;
    call_CopyBackgroundTiles_sub_812546C(base - 0x94, 2, 3, A_byte_812489C, 9, 2);

    /* Row 1 */
    base = obj->FrameTimer;
    call_CopyBackgroundTiles_sub_812546C(base - 0x82, 2, 3, A_byte_81248C0, 9, 2);

    /* Row 2 */
    base = obj->FrameTimer;
    call_CopyBackgroundTiles_sub_812546C(base - 0x70, 2, 3, A_byte_81248E4, 9, 2);

    if (obj->AltFlag == 0) {
        /* Row 3 – default tile set only */
        base = obj->FrameTimer;
        call_CopyBackgroundTiles_sub_812546C(base - 0x5E, 2, 3, A_byte_812492C, 9, 2);
    } else {
        /* Row 3 – alternate tile set */
        base = obj->FrameTimer;
        call_CopyBackgroundTiles_sub_812546C(base - 0x5E, 2, 3, A_byte_8124908, 9, 2);
        /* Row 4 – default tile set */
        base = obj->FrameTimer;
        call_CopyBackgroundTiles_sub_812546C(base - 0x4C, 2, 3, A_byte_812492C, 9, 2);
    }
}

/* battle_drawBgTileRows_812546C(r5 = bg-object ptr, r10, lr) -> r3 r4 r5 r6 r7
 * r3/r4/r6/r7 come from the last CopyBackgroundTiles wrapper call.
 * r5 is saved/restored (original push/pop); r7 = original r5 (mov r7,r5 at entry). */
Next battle_drawBgTileRows_812546C(void) {
    SubMenu *obj = G(SubMenu, R5);
    redraw_object_tiles(obj);
    R5 = (u32)(uintptr_t)obj;
    R7 = (u32)(uintptr_t)obj;
    RETURN_TO_CALLER();
}

/* ── battle_drawLabelTextStrips_81254FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R2, R8, R9, R10, R11, R12 };
}

/* Draw the five pre-rendered text-graphic strips of the name/label box.
 *
 * Every strip is drawn with the same font buffer (unk_201CC20), glyph
 * width 9, one row, palette data dword_86B7AE0 and layer 0; only the
 * character index, the source glyph buffer and the VRAM destination
 * change.  The original draws them in the order 0, 1, 2, 5, 3 into
 * consecutive 0x400-byte VRAM slots. */
static call_renderTextGfx_8045F8C_result render_text_strips(void) {
    call_renderTextGfx_8045F8C_result last;

    /* strip 0 -> VRAM 0x06009000 */
    last = call_renderTextGfx_8045F8C(A_unk_201CC20, 0, A_unk_2018A00,  0x6009000, 9, 1, A_dword_86B7AE0, 0);
    /* strip 1 -> VRAM 0x06009400 */
    last = call_renderTextGfx_8045F8C(A_unk_201CC20, 1, A_unk_2018E00,  0x6009400, 9, 1, A_dword_86B7AE0, 0);
    /* strip 2 -> VRAM 0x06009800 */
    last = call_renderTextGfx_8045F8C(A_unk_201CC20, 2, A_unk_2019200,  0x6009800, 9, 1, A_dword_86B7AE0, 0);
    /* strip 5 -> VRAM 0x06009C00 */
    last = call_renderTextGfx_8045F8C(A_unk_201CC20, 5, A_unk_2019600,  0x6009C00, 9, 1, A_dword_86B7AE0, 0);
    /* strip 3 -> VRAM 0x0600A000 */
    last = call_renderTextGfx_8045F8C(A_unk_201CC20, 3, A_byte_2019A00, 0x600A000, 9, 1, A_dword_86B7AE0, 0);

    return last;
}

/* battle_drawLabelTextStrips_81254FC: renders all five text strips.
 * The original pushes r4-r7 and pops them after the calls, so the caller's
 * r4-r7 come out unchanged; the renderTextGfx wrapper, however, leaves its
 * arguments (r6/r7) and its own scratch (r4/r5) behind in those registers,
 * so they are saved here and restored after the calls.
 * Outputs: r8-r12 are the register results of the final renderTextGfx call,
 * r5 is the caller's value (restored). r10 is read by the wrapper as on
 * entry and returned by it unchanged. */
Next battle_drawLabelTextStrips_81254FC(void) {
    u32 r4_in = R4, r5_in = R5, r6_in = R6, r7_in = R7;
    call_renderTextGfx_8045F8C_result res = render_text_strips();
    R4 = r4_in, R5 = r5_in, R6 = r6_in, R7 = r7_in;
    R8 = res.r8, R9 = res.r9, R10 = res.r10, R11 = res.r11, R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── menu_handleStartAndDpad_8125594 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base);
/* generated wrapper: menu_confirmExitAndFade_812580C calls its typed function menu_confirmExitAndFade directly (C values, no guest registers) */
static inline void call_menu_confirmExitAndFade_812580C_menu_handleStartAndDpad_8125594(u32 exitState, u32 soundArg, u32 base) {
    menu_confirmExitAndFade(exitState, soundArg, G(SubMenu, base));
}

u32 play_sound_effect_7a(u32 caller_arg);
/* generated wrapper: playSoundEffect_7A_81258E8 calls its typed function play_sound_effect_7a directly (C values, no guest registers) */
static inline void call_playSoundEffect_7A_81258E8_menu_handleStartAndDpad_8125594(u32 caller_arg) {
    play_sound_effect_7a(caller_arg);
}

typedef struct { u32 r5, r7, r9, r10, r12; } call_submenu_moveListCursor_result;
/* register form: generated wrapper: submenu_moveListCursor has no typed C interface yet */
static inline call_submenu_moveListCursor_result call_submenu_moveListCursor(u32 r0, u32 r1, u32 r2, SubMenu *r5, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    R8 = r8;
    GUEST_CALL(submenu_moveListCursor);
    return (call_submenu_moveListCursor_result){ R5, R7, R9, R10, R12 };
}

/* Menu input: START/B confirms exit, bit 4 of the repeat/held word plays a
 * sound and sets state 4, otherwise the D-pad moves the list cursor.
 * Returns the incoming r0 unchanged; the caller needs it in r8. */
static u32 menu_handle_start_and_dpad(u32 r0, u32 r2, SubMenu *r5, Toolkit *r10) {
    Joypad *joypad = r10->JoypadPtr;
    u32 pressed = joypad->Pressed;

    /* START or B: confirm exit and fade */
    if (pressed & (JOYPAD_START | JOYPAD_B)) {
        call_menu_confirmExitAndFade_812580C_menu_handleStartAndDpad_8125594(0x34, r2, (uintptr_t)r5);
        return r0;
    }

    /* Bit 4 of the word at +4: set state 4 and play the sound */
    if (joypad->LowSensitivityHeld & 0x10) {
        r5->JumpOffset02 = 4;
        call_playSoundEffect_7A_81258E8_menu_handleStartAndDpad_8125594(r2);
        return r0;
    }

    /* Nothing to scroll if the list is empty */
    if (r5->TileAttr12 == 0)
        return r0;

    u32 keys = joypad->LowSensitivityHeld;
    u32 held = joypad->Held;

    if (keys & 0x300) {
        /* Shoulder-button page move: ignore the up/down bits */
        call_submenu_moveListCursor_result res =
            call_submenu_moveListCursor(keys & ~0xC0u, 7, 0, r5, r0);
        r5->CursorMoved = res.r7;
    } else if (!(held & 0x300) && (keys & 0xC0)) {
        /* Up/down move */
        call_submenu_moveListCursor_result res =
            call_submenu_moveListCursor(keys, 7, 0, r5, r0);
        r5->CursorMoved = res.r7;
    }
    return r0;
}

/* menu_handleStartAndDpad_8125594(r0, r2, r5, r10) -> r5 r8 r9 r10 r12
 * The original pushes and pops r4-r7, so they are saved and restored here
 * (the callee wrappers leave them changed). */
Next menu_handleStartAndDpad_8125594(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R8 = menu_handle_start_and_dpad(R0, R2, G(SubMenu, R5), G(Toolkit, R10));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── menu_tickInput_81255F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base);
/* generated wrapper: menu_confirmExitAndFade_812580C calls its typed function menu_confirmExitAndFade directly (C values, no guest registers) */
static inline void call_menu_confirmExitAndFade_812580C_sub_81255F8(u32 exitState, u32 soundArg, SubMenu *base) {
    menu_confirmExitAndFade(exitState, soundArg, base);
}

u32 play_sound_effect_7a(u32 caller_arg);
/* generated wrapper: playSoundEffect_7A_81258E8 calls its typed function play_sound_effect_7a directly (C values, no guest registers) */
static inline void call_playSoundEffect_7A_81258E8_sub_81255F8(u32 caller_arg) {
    play_sound_effect_7a(caller_arg);
}

typedef struct { u32 r5, r7, r9, r10, r12; } call_sub_8125820_result_sub_81255F8;
/* register form: generated wrapper: submenu_moveListCursor has no typed C interface yet */
static inline call_sub_8125820_result_sub_81255F8 call_sub_8125820_sub_81255F8(u32 r0, u32 r1, u32 r2, SubMenu *r5, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    R8 = r8;
    GUEST_CALL(submenu_moveListCursor);
    return (call_sub_8125820_result_sub_81255F8){ R5, R7, R9, R10, R12 };
}

/* menu_tickInput_81255F8 — menu input tick.
 * Checks pressed L/R and held L/R, plus a pending navigation operation stored at
 * state+0x5C.  When the operation is set the cursor word at +0x1C is temporarily
 * overwritten with it so that submenu_moveListCursor can switch the menu layout; afterwards the
 * original cursor is restored.
 *
 * Arguments follow the guest calling convention (r0, r2, r5, r10 are the input regs).
 * Returns the r8 output (= input r0, which the original copies in the prologue).
 */

/* Joypad button bitmasks used as raw immediates in the original. */
#define BTN_L_HELD   0x10
#define BTN_R_HELD   0x20
#define BTN_LR_MASK  0x300
#define BTN_SELECT_START_MASK 0xC0

/* State-block field offsets. */
#define oMenuState_Kind        0x02
#define oMenuState_Cursor      0x1C
#define oMenuState_PendingOp   0x5C
#define oMenuState_CursorMoved 0x70   /* submenu_moveListCursor's r7: 0xFF if it moved, else 0 */

/* Menu exit confirmation kind value. */
#define CONFIRM_KIND_START_B  0x38

static u32 tick_menu_input(u32 r0_in, u32 r2_in, SubMenu *state, Toolkit *toolkit) {
    /* r8 = r0_in — set once in the prologue and preserved throughout. */

    Joypad *joypad = toolkit->JoypadPtr;

    /* Start or B freshly pressed → open the "confirm exit and fade" menu. */
    u32 pressed = joypad->Pressed;
    if (pressed & (JOYPAD_START | JOYPAD_B)) {
        call_menu_confirmExitAndFade_812580C_sub_81255F8(CONFIRM_KIND_START_B, r2_in, state);
        return r0_in;
    }

    /* L held → set kind to 0x10 and play the page-turn sound. */
    u32 held = joypad->LowSensitivityHeld;
    if (held & BTN_L_HELD) {
        state->JumpOffset02 = BTN_L_HELD;
        call_playSoundEffect_7A_81258E8_sub_81255F8(r2_in);
        return r0_in;
    }

    /* R held → set kind to 0x08 and play the page-turn sound. */
    if (held & BTN_R_HELD) {
        state->JumpOffset02 = 0x08;
        call_playSoundEffect_7A_81258E8_sub_81255F8(r2_in);
        return r0_in;
    }

    /* Pending navigation operation in the state block? */
    u32 pending_op = state->PendingOperation;
    if (pending_op == 0)
        return r0_in;

    /* Temporarily overwrite the cursor index with the target operation,
       let submenu_moveListCursor react to the shoulder buttons, then restore. */
    u16 saved_cursor = state->SavedIndex;
    state->SavedIndex = pending_op;

    /* Re-read joypad because the cursor change may have altered the layout. */
    u32 held_now    = joypad->LowSensitivityHeld;
    u32 pressed_now = joypad->Held;

    /* The original stores r7 after the call (`str r7, [r5,#0x70]`): by then r7
       is submenu_moveListCursor's result (0xFF if the cursor moved, 0 if not),
       no longer the joypad pointer it loaded in the prologue. */
    if (held_now & BTN_LR_MASK) {
        /* L or R is held: strip the SELECT/START bits and switch layout. */
        call_sub_8125820_result_sub_81255F8 m =
            call_sub_8125820_sub_81255F8(held_now & ~BTN_SELECT_START_MASK, 7, 0, state, r0_in);
        state->CursorMoved = m.r7;
    } else {
        /* No fresh L/R press and at least one SELECT/START bit held
           → same layout switch but with the full held value. */
        if ((pressed_now & BTN_LR_MASK) == 0 && (held_now & BTN_SELECT_START_MASK)) {
            call_sub_8125820_result_sub_81255F8 m =
                call_sub_8125820_sub_81255F8(held_now, 7, 0, state, r0_in);
            state->CursorMoved = m.r7;
        }
    }

    state->SavedIndex = saved_cursor;

    return r0_in;
}

/* menu_tickInput_81255F8(r0=?, r2=?, r5=menu-state, r10=toolkit, lr=return)
 *   outputs: r8, r9, r12   (r4-r7 and r10 preserved: the original pushes and
 *   pops r4-r7, and submenu_moveListCursor writes r4, r6 and r7)
 *   clobbers: r0-r3, flags, lr
 */
Next menu_tickInput_81255F8(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;   /* register form: original's push {r4-r7,lr} */
    R8 = tick_menu_input(R0, R2, G(SubMenu, R5), G(Toolkit, R10));
    R4 = saved_r4; R6 = saved_r6; R7 = saved_r7;       /* register form: original's pop {r4-r7,pc} */
    RETURN_TO_CALLER();
}

/* ── sprite_stage2SubmenuHandleInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base);
/* generated wrapper: menu_confirmExitAndFade_812580C calls its typed function menu_confirmExitAndFade directly (C values, no guest registers) */
static inline void call_menu_confirmExitAndFade_812580C_sprite_stage2SubmenuHandleInput(u32 exitState, u32 soundArg, SubMenu *base) {
    menu_confirmExitAndFade(exitState, soundArg, base);
}

u32 play_sound_effect_7a(u32 caller_arg);
/* generated wrapper: playSoundEffect_7A_81258E8 calls its typed function play_sound_effect_7a directly (C values, no guest registers) */
static inline void call_playSoundEffect_7A_81258E8_sprite_stage2SubmenuHandleInput(u32 caller_arg) {
    play_sound_effect_7a(caller_arg);
}

typedef struct { SubMenu *r5; u32 r7, r9, r10, r12; } call_submenu_moveListCursor_result_sprite_stage2SubmenuHandleInput;
/* register form: generated wrapper: submenu_moveListCursor has no typed C interface yet */
static inline call_submenu_moveListCursor_result_sprite_stage2SubmenuHandleInput call_submenu_moveListCursor_sprite_stage2SubmenuHandleInput(u32 r0, u32 r1, u32 r2, SubMenu *r5, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    R8 = r8;
    GUEST_CALL(submenu_moveListCursor);
    return (call_submenu_moveListCursor_result_sprite_stage2SubmenuHandleInput){ G(SubMenu, R5), R7, R9, R10, R12 };
}

/* Joypad bits tested here */
enum {
    KEY_DPAD_RIGHT   = 0x10,
    KEY_DPAD_LEFT    = 0x20,
    KEY_DPAD_UP_DOWN = 0xC0,
    KEY_SHOULDERS    = 0x300,   /* L and R */
};

/* Joypad struct halfwords: held keys at +0, and a third key set at +4 that drives menu navigation */
#define JOYPAD_HELD_OFFSET 0
#define JOYPAD_NAV_OFFSET  4

/* Fields of this submenu's state */
#define SUBMENU_STATE        0x02
#define SUBMENU_SCROLL       0x26   /* scroll position used by the list cursor code */
#define SUBMENU_LIST_SCROLL  0x60   /* scroll position of this list; 0 = nothing to move through */
#define SUBMENU_RIGHT_CHOICE 0x64
#define SUBMENU_CURSOR_MOVED 0x70

/* Move the list cursor for the given keys and record the result.
 * Returns the submenu state pointer as the cursor code leaves it. */
static SubMenu *move_list_cursor(u32 keys, u32 param, SubMenu *menu) {
    call_submenu_moveListCursor_result_sprite_stage2SubmenuHandleInput moved = call_submenu_moveListCursor_sprite_stage2SubmenuHandleInput(keys, 7, 0, menu, param);
    moved.r5->CursorMoved = moved.r7;
    return moved.r5;
}

/* Handle one frame of joypad input for the submenu:
 * Start/B leaves, Right/Left switch state, L/R or Up/Down move through the list. */
static void handle_submenu_input(u32 param, u32 r2, SubMenu *menu, Toolkit *toolkit) {
    Joypad *joypad = toolkit->JoypadPtr;

    if (joypad->Pressed & (JOYPAD_START | JOYPAD_B)) {
        call_menu_confirmExitAndFade_812580C_sprite_stage2SubmenuHandleInput(0x3C, r2, menu);
        return;
    }

    u32 keys = joypad->LowSensitivityHeld;

    if (keys & KEY_DPAD_RIGHT) {
        if (menu->AltFlag == 0)
            menu->JumpOffset02 = 0x48;
        else
            menu->JumpOffset02 = 0x1C;
        call_playSoundEffect_7A_81258E8_sprite_stage2SubmenuHandleInput(r2);
        return;
    }

    if (keys & KEY_DPAD_LEFT) {
        menu->JumpOffset02 = 0x14;
        call_playSoundEffect_7A_81258E8_sprite_stage2SubmenuHandleInput(r2);
        return;
    }

    u32 list_scroll = menu->HistoryCursor;
    if (list_scroll == 0)
        return;

    /* Swap this list's scroll position into the field the cursor code works on */
    u16 saved_scroll = menu->CursorBPrev;
    menu->CursorBPrev = list_scroll;

    keys = joypad->LowSensitivityHeld;
    u32 held = joypad->Held;
    if (keys & KEY_SHOULDERS) {
        /* L/R take priority: drop Up/Down */
        menu = move_list_cursor(keys & ~KEY_DPAD_UP_DOWN, param, menu);
    } else if (!(held & KEY_SHOULDERS) && (keys & KEY_DPAD_UP_DOWN)) {
        menu = move_list_cursor(keys, param, menu);
    }

    menu->CursorBPrev = saved_scroll;
}

/* sprite_stage2SubmenuHandleInput(r0 = param, r2, r5 = submenu state, r10 = toolkit) -> r8 = param
 * r4-r7 are preserved: the cursor code may change them, so they are restored here. */
Next sprite_stage2SubmenuHandleInput(void) {
    u32 param = R0, menu = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    handle_submenu_input(param, R2, G(SubMenu, menu), G(Toolkit, R10));
    R8 = param;
    R4 = saved_r4;
    R5 = menu;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_handleEntryScreenInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base);
/* generated wrapper: menu_confirmExitAndFade_812580C calls its typed function menu_confirmExitAndFade directly (C values, no guest registers) */
static inline void call_menu_confirmExitAndFade_812580C_submenu_handleEntryScreenInput(u32 exitState, u32 soundArg, SubMenu *base) {
    menu_confirmExitAndFade(exitState, soundArg, base);
}

u32 play_sound_effect_7a(u32 caller_arg);
/* generated wrapper: playSoundEffect_7A_81258E8 calls its typed function play_sound_effect_7a directly (C values, no guest registers) */
static inline void call_playSoundEffect_7A_81258E8_submenu_handleEntryScreenInput(u32 caller_arg) {
    play_sound_effect_7a(caller_arg);
}

typedef struct { SubMenu *r5; u32 r7, r9, r10, r12; } call_submenu_moveListCursor_result_submenu_handleEntryScreenInput;
/* register form: generated wrapper: submenu_moveListCursor has no typed C interface yet */
static inline call_submenu_moveListCursor_result_submenu_handleEntryScreenInput call_submenu_moveListCursor_submenu_handleEntryScreenInput(u32 r0, u32 r1, u32 r2, SubMenu *r5, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    R8 = r8;
    GUEST_CALL(submenu_moveListCursor);
    return (call_submenu_moveListCursor_result_submenu_handleEntryScreenInput){ G(SubMenu, R5), R7, R9, R10, R12 };
}

/* Argument for menu_confirmExitAndFade when START or B leaves the entry screen. */
#define ENTRY_CONFIRM_FADE_ARG 0x40

/* Values stored to the menu state byte (menu+2) for Right (0x10) and Left (0x20). */
#define MENU_STATE_RIGHT 0x28
#define MENU_STATE_LEFT  0x20

/* Move the list cursor by key_bits and store the joypad word the cursor routine
 * leaves in r7 at menu+0x70. The original passes its r8 (the entry r0) as well.
 * Returns the menu pointer the cursor routine leaves in r5. */
static SubMenu *move_cursor_and_latch(u32 key_bits, u32 entry_r0, SubMenu *menu) {
    call_submenu_moveListCursor_result_submenu_handleEntryScreenInput cursor =
        call_submenu_moveListCursor_submenu_handleEntryScreenInput(key_bits, 7, 0, menu, entry_r0);
    cursor.r5->CursorMoved = cursor.r7;
    return cursor.r5;
}

/* One frame of input on the entry screen. The menu pointer is the caller's r5,
 * which the original restores on exit. */
static void handle_entry_screen_input(u32 entry_r0, u32 entry_r2, SubMenu *menu) {
    Joypad *joypad = eToolkit.JoypadPtr;

    /* START or B: leave the entry screen with the fade-out. */
    if (joypad->Pressed & (JOYPAD_START | JOYPAD_B)) {
        call_menu_confirmExitAndFade_812580C_submenu_handleEntryScreenInput(ENTRY_CONFIRM_FADE_ARG, entry_r2, menu);
        return;
    }

    /* Newly pressed keys, from the same halfword as the check above. */
    u32 pressed = joypad->LowSensitivityHeld;

    /* Right: set the state byte and play the cursor sound. */
    if (pressed & 0x10) {
        menu->JumpOffset02 = MENU_STATE_RIGHT;
        call_playSoundEffect_7A_81258E8_submenu_handleEntryScreenInput(entry_r2);
        return;
    }

    /* Left: set the state byte and play the cursor sound. */
    if (pressed & 0x20) {
        menu->JumpOffset02 = MENU_STATE_LEFT;
        call_playSoundEffect_7A_81258E8_submenu_handleEntryScreenInput(entry_r2);
        return;
    }

    /* Nothing to do unless the menu has a cursor latch set. */
    u32 cursor_latch = menu->AltFlag;
    if (cursor_latch == 0)
        return;

    /* The cursor routine reads the latch from menu+0x30, so place it there
     * temporarily and restore the old halfword afterwards. */
    u16 saved_field = menu->PageScroll;
    menu->PageScroll = cursor_latch;

    u32 held = joypad->Held;
    if (pressed & 0x300) {
        /* L or R pressed: move the cursor by the keys other than Up/Down. */
        menu = move_cursor_and_latch(pressed & ~0xC0, entry_r0, menu);
    } else if (!(held & 0x300) && (pressed & 0xC0)) {
        /* Up or Down pressed while L and R are not held: move by the full key set. */
        menu = move_cursor_and_latch(pressed, entry_r0, menu);
    }

    menu->PageScroll = saved_field;
}

/* submenu_handleEntryScreenInput: r0 = entry value, r2 = sound argument, r5 = menu.
 * Outputs r5 (unchanged), r8 (entry r0). r4, r6 and r7 are restored as the original's pops do. */
Next submenu_handleEntryScreenInput(void) {
    u32 entry_r0 = R0, entry_r5 = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    handle_entry_screen_input(entry_r0, R2, G(SubMenu, entry_r5));
    R5 = entry_r5;
    R8 = entry_r0;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_input_tick_8125784 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base);
/* generated wrapper: menu_confirmExitAndFade_812580C calls its typed function menu_confirmExitAndFade directly (C values, no guest registers) */
static inline void call_menu_confirmExitAndFade_812580C(u32 exitState, u32 soundArg, SubMenu *base) {
    menu_confirmExitAndFade(exitState, soundArg, base);
}

void cycle_entry_group_index(SubMenu *obj);
/* generated wrapper: battle_cycleEntryGroupIndex calls its typed function cycle_entry_group_index directly (C values, no guest registers) */
static inline void call_sub_81266E0(SubMenu *obj) {
    cycle_entry_group_index(obj);
}

u32 play_sound_effect_7a(u32 r2_arg);
/* generated wrapper: playSoundEffect_7A_81258E8 calls its typed function play_sound_effect_7a directly (C values, no guest registers) */
static inline void call_playSoundEffect_7A_81258E8(u32 r2_arg) {
    play_sound_effect_7a(r2_arg);
}

typedef struct { u32 r5, r7, r9, r10, r12; } call_sub_8125820_result;
/* register form: generated wrapper: submenu_moveListCursor has no typed C interface yet */
static inline call_sub_8125820_result call_sub_8125820(u32 r0, u32 r1, u32 r2, SubMenu *r5, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    R8 = r8;
    GUEST_CALL(submenu_moveListCursor);
    return (call_sub_8125820_result){ R5, R7, R9, R10, R12 };
}

/* battle_input_tick_8125784 — per-frame dispatch for the battle-style menu.
 *
 * Start+B           → confirm exit & fade
 * pressed bit 0     → dedicated handler (battle_cycleEntryGroupIndex)
 * Select held       → write state byte on battle object, play cue 7A
 * cursor field set  → try submenu_moveListCursor navigation when D-pad or A/B held,
 *                     then restore the temporarily-written 16-bit field.
 */

typedef struct {
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r12;
} battle_input_tick_result;

static battle_input_tick_result battle_input_tick(
    u32 held, u32 code_param, SubMenu *obj, Toolkit *toolkit, u32 r9_in, u32 r12_in)
{
    battle_input_tick_result res = { (u32)(uintptr_t)obj, held, r9_in, (u32)(uintptr_t)toolkit, r12_in };

    /* register form: original push {r4-r7,lr} / pop {r4-r7,pc} — GUEST_CALL
       wrappers may clobber R4-R7; save them once and restore before every
       return so the caller sees the entry values. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    Joypad *joy = G(Joypad, LD32((u32)(uintptr_t)toolkit + oToolkit_JoypadPtr));
    u16 pressed = LD16((u32)(uintptr_t)joy + oJoypad_Pressed);

    /* Start+B pressed: fade out and exit the menu. */
    if (pressed & (JOYPAD_START | JOYPAD_B)) {
        call_menu_confirmExitAndFade_812580C(0x44, code_param, obj);
        R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
        return res;
    }

    /* Bit 0 of pressed set: hand off to dedicated handler. */
    if (pressed & 1) {
        call_sub_81266E0(obj);
        R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
        return res;
    }

    /* Select held (bit 5 of held-buttons field at joy+4): choose state byte
       based on obj+0x64 and play sound cue. */
    if (LD16((u32)(uintptr_t)joy + 4) & 0x20) {
        ST8((u32)(uintptr_t)obj + 2, (LD32((u32)(uintptr_t)obj + 0x64) == 0) ? 0x4C : 0x2C);
        call_playSoundEffect_7A_81258E8(code_param);
        R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
        return res;
    }

    /* Cursor navigation: only when obj+0x68 (cursor ptr) is non-zero. */
    u32 cursor = LD32((u32)(uintptr_t)obj + 0x68);
    if (cursor == 0) {
        R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
        return res;
    }

    /* Temporarily install cursor into 16-bit field at obj+0x3A,
       dispatch navigation via submenu_moveListCursor, then restore. */
    u16 saved_3a = LD16((u32)(uintptr_t)obj + 0x3A);
    ST16((u32)(uintptr_t)obj + 0x3A, (u16)cursor);

    u16 held2 = LD16((u32)(uintptr_t)joy + 4);
    u16 pres2 = LD16((u32)(uintptr_t)joy);

    if (held2 & 0x300) {
        /* D-pad held: clear A/B bits (mask off 0xC0) then dispatch. */
        call_sub_8125820_result sr =
            call_sub_8125820(held2 & ~0xC0, 7, 0, obj, held);
        res.r9  = sr.r9;
        res.r12 = sr.r12;
        ST32(sr.r5 + 0x70, sr.r7);
        ST16(sr.r5 + 0x3A, saved_3a);
    } else if (!(pres2 & 0x300) && (held2 & 0xC0)) {
        /* No D-pad press but A/B held: dispatch with unmodified held. */
        call_sub_8125820_result sr =
            call_sub_8125820(held2, 7, 0, obj, held);
        res.r9  = sr.r9;
        res.r12 = sr.r12;
        ST32(sr.r5 + 0x70, sr.r7);
        ST16(sr.r5 + 0x3A, saved_3a);
    } else {
        ST16((u32)(uintptr_t)obj + 0x3A, saved_3a);
    }

    /* register form: restore R4-R7 (pop {r4-r7} equivalent) */
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
    return res;
}

Next battle_input_tick_8125784(void) {
    battle_input_tick_result res =
        battle_input_tick(R0, R2, G(SubMenu, R5), G(Toolkit, R10), R9, R12);
    R5  = res.r5;
    R8  = res.r8;
    R9  = res.r9;
    R10 = res.r10;
    R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── menu_confirmExitAndFade_812580C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

typedef struct { u32 r3; } call_SetScreenFade_result_menu_confirmExitAndFade_812580C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_menu_confirmExitAndFade_812580C call_SetScreenFade_menu_confirmExitAndFade_812580C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_menu_confirmExitAndFade_812580C){ R3 };
}

/* menu_confirmExitAndFade_812580C: store the exit state byte at [base+2], play the
 * exit sound (r2 passes through unchanged), then fade the screen with (0xC, 0x10). */
void menu_confirmExitAndFade(u32 exitState, u32 soundArg, SubMenu *base) {
    base->JumpOffset02 = exitState;
    call_PlaySoundEffect(SOUND_EXIT_SUBMENU, soundArg);
    call_SetScreenFade_menu_confirmExitAndFade_812580C(0xC, 0x10);
}

/* 0812580C: r0 = exit state, r2 = sound argument, r5 = base pointer */
Next menu_confirmExitAndFade_812580C(void) {
    menu_confirmExitAndFade(R0, R2, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_moveListCursor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; SubMenu *r5; u32 r10; } call_PlaySoundEffect_result_submenu_moveListCursor;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_moveListCursor call_PlaySoundEffect_submenu_moveListCursor(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_moveListCursor){ R2, R3, G(SubMenu, R5), R10 };
}

/* submenu_moveListCursor (0x08125820): moves the list cursor for the held keys.
 * The menu object holds the list length (halfword at +0x12) and the cursor
 * position (x at +0x14, y at +0x18). The cursor sound plays only when it moved. */

#define SUBMENU_LIST_COUNT_OFS  0x12
#define SUBMENU_CURSOR_X_OFS    0x14
#define SUBMENU_CURSOR_Y_OFS    0x18

/* Held-key bits as this menu reads them. */
#define CURSOR_KEY_LEFT   0x040
#define CURSOR_KEY_RIGHT  0x080
#define CURSOR_KEY_DOWN   0x100
#define CURSOR_KEY_UP     0x200

typedef struct {
    SubMenu *base;          /* menu object base (the sound call may change it) */
    u32 cursor_sound;  /* 0xFF if the cursor sound played, else 0 */
    u32 index;         /* selected list index */
    u32 wrap_flag;     /* nonzero allows wrapping */
} SubmenuCursorMove;

/* Subtract step from v, stopping at zero. */
static s32 step_back_to_zero(s32 v, s32 step) {
    return v > step ? v - step : 0;
}

static SubmenuCursorMove submenu_move_list_cursor(u32 keys, u32 index_arg, u32 wrap_on,
                                                  SubMenu *base, u32 obj_off) {
    s32 index = (s32)index_arg - 1;
    s32 last_index = (s32)LD16((u32)(uintptr_t)base + SUBMENU_LIST_COUNT_OFS + obj_off) - 1;
    s32 stored_x = LD16((u32)(uintptr_t)base + SUBMENU_CURSOR_X_OFS + obj_off);
    s32 stored_y = LD16((u32)(uintptr_t)base + SUBMENU_CURSOR_Y_OFS + obj_off);
    s32 cursor_x = stored_x;
    s32 cursor_y = stored_y;
    u32 cursor_sound;

    if (keys & CURSOR_KEY_UP) {
        /* Up: jump back by index + 1 rows, stopping at the top. */
        cursor_y = step_back_to_zero(cursor_y, index + 1);
    } else if ((keys & CURSOR_KEY_LEFT) && cursor_x < 1) {
        /* Left from the first column: wrap to the last row when allowed,
         * then move up one row. */
        cursor_x = 0;
        if (wrap_on && cursor_y == 0) {
            cursor_x = index;
            cursor_y = last_index - index + 1;
        }
        cursor_y = step_back_to_zero(cursor_y, 1);
    } else {
        s32 row_step = 1;
        bool move_down_rows = false;

        if (keys & CURSOR_KEY_LEFT)
            cursor_x -= 1;

        if (keys & CURSOR_KEY_DOWN) {
            /* Down: jump forward by index + 1 rows. */
            row_step = index + 1;
            move_down_rows = true;
        } else if (keys & CURSOR_KEY_RIGHT) {
            /* Right: step to the next column, clamped to the selected index. */
            if (last_index >= index)
                last_index = index;
            cursor_x += 1;
            if (cursor_x > last_index) {
                cursor_x = last_index;
                move_down_rows = true;
            }
        }

        if (move_down_rows && last_index >= index) {
            /* Move down, bounded by the rows below the selected index. */
            s32 rows_below = LD16((u32)(uintptr_t)base + SUBMENU_LIST_COUNT_OFS + obj_off) - index - 1;
            cursor_y += row_step;
            if (cursor_y > rows_below) {
                cursor_y = rows_below;
                if (wrap_on) {
                    cursor_x = 0;
                    cursor_y = 0;
                }
            }
        }
    }

    /* Play the cursor sound only if the cursor actually moved. PlaySoundEffect
     * leaves r3 as it found it, so cursor_y is the value the original stores. */
    if (cursor_x == stored_x && cursor_y == stored_y) {
        cursor_sound = 0;
    } else {
        call_PlaySoundEffect_result_submenu_moveListCursor snd = call_PlaySoundEffect_submenu_moveListCursor(SOUND_MENU_CUR_MOVE, cursor_x);
        cursor_x = snd.r2;
        base = snd.r5;
        cursor_sound = 0xFF;
    }

    ST16((u32)(uintptr_t)base + SUBMENU_CURSOR_X_OFS + obj_off, cursor_x);
    ST16((u32)(uintptr_t)base + SUBMENU_CURSOR_Y_OFS + obj_off, cursor_y);

    return (SubmenuCursorMove){ base, cursor_sound, index, wrap_on };
}

/* submenu_moveListCursor(r0 = keys, r1 = index + 1, r2 = wrap, r5 = base, r8 = obj_off) */
Next submenu_moveListCursor(void) {
    SubmenuCursorMove res = submenu_move_list_cursor(R0, R1, R2, G(SubMenu, R5), R8);
    R5 = (u32)(uintptr_t)res.base;
    R7 = res.cursor_sound;
    R9 = res.index;
    R12 = res.wrap_flag;
    RETURN_TO_CALLER();
}

/* ── playSoundEffect_7A_81258E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 engine_result, toolkit; } call_PlaySoundEffect_result_playSoundEffect_7A_81258E8;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_playSoundEffect_7A_81258E8 call_PlaySoundEffect_playSoundEffect_7A_81258E8(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_playSoundEffect_7A_81258E8){ R3, R10 };
}

/* Plays sound effect 0x7A. Forwards the caller's argument unchanged to PlaySoundEffect
 * and returns the toolkit that PlaySoundEffect leaves behind. */
#define SOUND_EFFECT_ID 0x7A

u32 play_sound_effect_7a(u32 caller_arg) {
    return call_PlaySoundEffect_playSoundEffect_7A_81258E8(SOUND_EFFECT_ID, caller_arg).toolkit;
}

/* playSoundEffect_7A_81258E8(caller argument in R2, return address in lr) -> toolkit */
Next playSoundEffect_7A_81258E8(void) {
    R10 = play_sound_effect_7a(R2);
    RETURN_TO_CALLER();
}

/* ── buildChipAvailabilityTable_81258F8 ── */
/* Chip availability table: 8 bytes per slot (u16 chip_id, u8 status, u8 pad) */
#define CHIP_TABLE_ADDR        A_unk_201DC20
#define CHIP_TABLE_SIZE        0x320
#define CHIP_COUNT_MAX_sub_81258F8         0x13F

/* Event-flag ranges used to classify chip ownership state */
#define CHIP_FLAG_OWNED        0x1E20   /* already in the player's library */
#define CHIP_FLAG_ACQUIRED     0x2220   /* newly acquired this run */
#define CHIP_FLAG_CAN_ACQUIRE  0x2020   /* available to acquire */
#define CHIP_FLAG_ALREADY_GOT  0x1711   /* "has ever been obtained" check */

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word(u32 addr, u32 size) {
    R0 = addr;
    R1 = size;
    GUEST_CALL(ZeroFillByWord);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_build_chip_availability_table_data *call_get_chip_data_sub_81258F8(s32 chip_id) {
    return G(Rec_build_chip_availability_table_data, chip_data_ptr_getChip8021DA8((u32)chip_id).addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set_sub_81258F8(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_set_from_immediate(u32 page, u32 bit) {
    EventFlagByte result = story_flag_test_from_immediate(page, bit);
    return !((result.value & result.mask) == 0);
}

typedef struct {
    s32 count;
    u32 r2_out;   /* leftover r2 from the loop's last iteration (output register) */
} ChipTableResult;

/* Build the chip availability table in RAM.
 *
 * Iterates chips 1..319. A chip qualifies when:
 *   - byte 0x09 has bit 0x40 (special-type chip)
 *   - byte 0x16 bit 0 is clear (not disabled)
 *   - byte 0x07 == 0         (category zero only)
 *
 * For each qualifying chip the group index (byte 0x15 − 1) selects a 4-byte slot.
 * The slot stores the chip id (u16) and a status byte at offset +2:
 *   0 = already owned, 1 = newly acquired, 2 = acquirable but previously obtained.
 *
 * Returns the count written and the final value of r2 left by the loop
 * (0x40 when the last chip failed the special-bit test, 1 otherwise). */
static ChipTableResult build_chip_availability_table(void) {
    zero_fill_by_word(CHIP_TABLE_ADDR, CHIP_TABLE_SIZE);

    s32 count = 0;
    u32 r2 = 0;

    for (s32 chip = 1; chip <= CHIP_COUNT_MAX_sub_81258F8; chip++) {
        Rec_build_chip_availability_table_data *data = call_get_chip_data_sub_81258F8(chip);

        /* Original sets r2 = 0x40 unconditionally after the call. */
        r2 = 0x40;
        if (!(data->unk_09 & 0x40))
            continue;

        /* Original sets r2 = 1 for the disabled-bit test. */
        r2 = 1;
        if (data->unk_16 & 1)
            continue;

        if (data->unk_07 != 0)
            continue;

        u32 group = (u32)data->unk_15 - 1;
        Rec_unk_201DC20 *entry = G(Rec_unk_201DC20, CHIP_TABLE_ADDR + (group << 2));
        count++;

        if (call_event_flag_set_sub_81258F8(CHIP_FLAG_OWNED + chip)) {
            entry->unk_00 = chip;
            entry->unk_02 = 0;
        } else if (call_event_flag_set_sub_81258F8(CHIP_FLAG_ACQUIRED + chip)) {
            entry->unk_00 = chip;
            entry->unk_02 = 1;
        } else if (call_event_flag_set_sub_81258F8(CHIP_FLAG_CAN_ACQUIRE + chip)) {
            entry->unk_00 = chip;
            entry->unk_02 = call_event_flag_set_from_immediate(
                    CHIP_FLAG_ALREADY_GOT >> 8,
                    CHIP_FLAG_ALREADY_GOT & 0xFF) ? 2 : 1;
        }
    }

    return (ChipTableResult){count, r2};
}

/* buildChipAvailabilityTable_81258F8() -> r0 = chip count, r2 = loop leftover */
Next buildChipAvailabilityTable_81258F8(void) {
    ChipTableResult res = build_chip_availability_table();
    R0 = (u32)res.count;
    R2 = res.r2_out;
    RETURN_TO_CALLER();
}

/* ── buildChipCatalogByType_8125994 ── */
/* Collect available chips into a category-indexed buffer, then compact it.
 *
 * Scans chip IDs 1..0x13F. A chip qualifies if its kind (field 7) is 1,
 * it carries attribute bit 0x40 (field 9), is not hidden (field 0x16 bit 0),
 * and one of three event-flag ranges is unlocked for it. The chip ID and a
 * category byte (0, 1, or 2) are written into a per-type slot in the buffer
 * at dword_201E420. After the scan, empty (zero) slots are compacted away
 * by pulling subsequent entries forward.
 *
 * Returns the number of chips that passed the qualification tests. */

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_sub_8125994(u32 mem, u32 byte_size) {
    R0 = mem;
    R1 = byte_size;
    GUEST_CALL(ZeroFillByWord);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_scan_chips_into_buffer_data *call_chip_data_ptr(s32 chip_id) {
    return G(Rec_scan_chips_into_buffer_data, chip_data_ptr_getChip8021DA8((u32)chip_id).addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set_sub_8125994(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_flag_1711_set(void) {
    EventFlagByte result = story_flag_test_from_immediate(0x17, 0x11);
    return !((result.value & result.mask) == 0);
}

static s32 scan_chips_into_buffer(void) {
    const u32 buf_base = A_dword_201E420;
    const u32 buf_end  = A_unk_201E998;
    const s32 MAX_CHIPS = 0x13F;

    /* 0x578 bytes = 350 four-byte slots, one per possible chip type */
    zero_fill_sub_8125994(buf_base, 0x578);

    s32 count = 0;

    for (s32 id = 1; id <= MAX_CHIPS; id++) {
        Rec_scan_chips_into_buffer_data *data = call_chip_data_ptr(id);

        /* Slot offset in the buffer is determined by chip usage-type (field 0x15). */
        u32 slot_off   = ((u32)data->unk_15 - 1) << 2;
        Rec_scan_chips_into_buffer_write_addr *write_addr = G(Rec_scan_chips_into_buffer_write_addr, buf_base + slot_off);

        /* Chip must have "available" attribute (bit 0x40 in field 9). */
        if ((data->unk_09 & 0x40) == 0)
            continue;

        /* Chip must not be hidden (bit 0 in field 0x16). */
        if ((data->unk_16 & 1) != 0)
            continue;

        /* Chip kind (field 7) must equal 1 (normal chip). */
        if (data->unk_07 != 1)
            continue;

        /* Three-tier event-flag gate, checked in priority order. */
        if (call_event_flag_set_sub_8125994(0x1E20 + id)) {
            /* Category 0: early availability flag unlocked. */
            count++;
            write_addr->unk_00 = id;
            write_addr->unk_02 = 0;
        } else if (call_event_flag_set_sub_8125994(0x2220 + id)) {
            /* Category 1: mid-game flag unlocked. */
            count++;
            write_addr->unk_00 = id;
            write_addr->unk_02 = 1;
        } else if (call_event_flag_set_sub_8125994(0x2020 + id)) {
            /* Category 1 or 2 depending on special flag 0x1711. */
            count++;
            write_addr->unk_00 = id;
            write_addr->unk_02 = call_flag_1711_set() ? 2 : 1;
        }
    }

    /* Compact: for each zero slot, pull subsequent non-zero entries forward. */
    for (s32 i = 0; i < MAX_CHIPS; i++) {
        u32 pos = buf_base + (i * 4);
        if (LD32(pos) != 0)
            continue;

        u32 dst = pos;
        for (u32 src = pos + 4; src < buf_end; src += 4) {
            u32 val = LD32(src);
            if (val == 0)
                continue;
            ST32(dst, val);
            ST32(src, 0);
            dst += 4;
        }
    }

    return count;
}

/* buildChipCatalogByType_8125994() -> r0 = chip count, r2 = 0 (left by compaction loop) */
Next buildChipCatalogByType_8125994(void) {
    R0 = (u32)scan_chips_into_buffer();
    R2 = 0;   /* the compaction inner loop always leaves r2 cleared */
    RETURN_TO_CALLER();
}

/* ── packBuildChipLibraryTable_8125A6C ── */
/* Field offsets within the ChipData struct (base returned by getChip8021DA8). */
#define oChipData_PackType   0x15
#define oChipData_Flags      9
#define oChipData_Type       7

#define CHIP_COUNT_MAX_sub_8125A6C       0x13F
#define PACK_DATA_BASE       A_dword_201EC20
#define PACK_DATA_SIZE       0x578
#define PACK_DATA_END        A_unk_201F198

/* Event-flag page bases (per-chip offset = 0x1E20 + idx, etc.). */
#define FLAG_READY_BASE      0x1E20
#define FLAG_USED_BASE       0x2220
#define FLAG_UNUSED_BASE     0x2020
#define SPECIAL_FLAG_PAGE    0x17
#define SPECIAL_FLAG_OFFSET  0x11

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_sub_8125A6C(u32 addr, u32 size) {
    R0 = addr;
    R1 = size;
    GUEST_CALL(ZeroFillByWord);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_build_pack_data_chip *call_get_chip_ptr(u32 chip_id) {
    return G(Rec_build_pack_data_chip, chip_data_ptr_getChip8021DA8(chip_id).addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_set_sub_8125A6C(u16 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_set_from_pair(u8 page, u8 offset) {
    EventFlagByte result = story_flag_test_from_immediate(page, offset);
    return !((result.value & result.mask) == 0);
}

/*
 * Build the chip-pack availability table for the chip library screen.
 *
 * Zero the destination buffer, then scan every chip (1..0x13F).  A chip
 * qualifies if its flags byte has bit 6 set and its type field equals 2.
 * Each qualifying chip is placed into a slot determined by (PackType - 1),
 * storing the chip index (u16) and a readiness code (u8 at +2):
 *   0 – "ready"     (flag base 0x1E20)
 *   1 – "used"      (flag base 0x2220) or upgrade when special flag is set
 *   2 – "unused" + special flag EVENT_17:11 is set
 *
 * After filling, compact the slot array so non-zero entries move to the
 * front with gaps removed.
 *
 * Returns the number of accepted entries.  r2 after compaction is always 0
 * (the inner loop's last write to r2 is either a loaded zero or an explicit
 * `mov r2, #0`).
 */
static u32 build_pack_data(void) {
    zero_fill_sub_8125A6C(PACK_DATA_BASE, PACK_DATA_SIZE);

    u32 count = 0;

    for (u32 idx = 1; idx <= CHIP_COUNT_MAX_sub_8125A6C; idx++) {
        Rec_build_pack_data_chip *chip = call_get_chip_ptr(idx);
        u32 slot_off = ((u32)chip->unk_15 - 1) << 2;
        u32 flags = chip->unk_09;

        if (!(flags & 0x40))
            continue;

        Rec_build_pack_data_slot_addr *slot_addr = G(Rec_build_pack_data_slot_addr, PACK_DATA_BASE + slot_off);

        if (chip->unk_07 != 2)
            continue;

        if (call_event_flag_set_sub_8125A6C(FLAG_READY_BASE + idx)) {
            count++;
            slot_addr->unk_00 = idx;
            slot_addr->unk_02 = 0;
        } else if (call_event_flag_set_sub_8125A6C(FLAG_USED_BASE + idx)) {
            count++;
            slot_addr->unk_00 = idx;
            slot_addr->unk_02 = 1;
        } else if (call_event_flag_set_sub_8125A6C(FLAG_UNUSED_BASE + idx)) {
            count++;
            slot_addr->unk_00 = idx;
            slot_addr->unk_02 = call_event_flag_set_from_pair(SPECIAL_FLAG_PAGE, SPECIAL_FLAG_OFFSET) ? 2 : 1;
            /* The original re-reads the stored halfword and skips advancing
             * the write cursor only when it is zero; since idx >= 1 it is
             * never zero, so the "add r6, #4" path is unreachable here. */
        }
    }

    /* Compact: for each empty slot, shift the next non-zero entry into it. */
    for (u32 i = 0; i < CHIP_COUNT_MAX_sub_8125A6C; i++) {
        u32 *cur = &dword_201EC20[i];
        if (*cur != 0)
            continue;

        u32 *dst = cur;
        for (u32 src = (u32)(uintptr_t)cur + 4; (s32)src < (s32)PACK_DATA_END; src += 4) {
            u32 val = LD32(src);
            if (val == 0)
                continue;
            *dst = val;
            ST32(src, 0);
            dst += 1;
        }
    }

    return count;
}

/* packBuildChipLibraryTable_8125A6C() -> r0 = accepted chip count, r2 = 0 (compaction scratch).
 * r3 is a callee side-effect from the last TestEventFlag/…FromImmediate call.
 * r4-r7 are preserved by the original's push/pop (never modified here). */
Next packBuildChipLibraryTable_8125A6C(void) {
    R0 = build_pack_data();
    R2 = 0;
    RETURN_TO_CALLER();
}

/* ── library_rebuildCollectedChipList_8125B3C ── */
/* Chip collection list at dword_201F420: one u32 entry per library slot,
 * halfword chip id at +0, "how obtained" byte at +2, 0x578 bytes total
 * (list end = eCollectedChipListBuffer). Standard chip ids run 1..0x13F. */
#define CHIP_LIST         A_dword_201F420
#define CHIP_LIST_END     A_eCollectedChipListBuffer
#define CHIP_LIST_BYTES   0x578
#define STANDARD_CHIP_MAX 0x13F

/* "Which libara page registered this chip" flag, passed to the immediate
 * form of the event-flag test as page 0x17 / bit 0x11. */
#define EVENT_1711 0x1711

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word_sub_8125B3C(u32 dest, u32 num_bytes) {
    R0 = dest;
    R1 = num_bytes;
    GUEST_CALL(ZeroFillByWord);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_rebuild_chip_collection_list_data *call_chip_data_sub_8125B3C(u32 which_chip) {
    return G(Rec_rebuild_chip_collection_list_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline u8 call_event_flag_set_sub_8125B3C(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline u8 call_immediate_event_flag_set(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag >> 8, flag & 0xFF);
    return !((result.value & result.mask) == 0);
}

typedef struct {
    u32 count;        /* -> r0: number of entries collected */
    u32 scratch_r2;   /* -> r2: value the original leaves behind in r2 */
} ChipListResult;

/* Rebuild the player's collected-chip list: clear it, then for every standard
 * chip that is owned (chip data +9 bit 0x40) and registered (+0x16 bit 1),
 * record chip id and source byte at the slot named by the chip's library
 * index (+0x15, 1-based); the source byte says which "obtained" event flag
 * answered (0x1E20+id, 0x2220+id, or 0x2020+id, the last split by EVENT_1711).
 * Afterwards slide entries down so the list is left without gaps.
 * r3 is left exactly as the last event-flag probe left it: the typed code
 * never touches R3, so the GUEST_CALL leftover stands in for the original's. */
static ChipListResult rebuild_chip_collection_list(void) {
    u32 list = CHIP_LIST;
    zero_fill_by_word_sub_8125B3C(list, CHIP_LIST_BYTES);

    u32 count = 0;
    u32 scratch = 0x40;  /* r2 in the original; its final value is visible to callers */
    for (u32 chip = 1; chip <= STANDARD_CHIP_MAX; chip++) {
        Rec_rebuild_chip_collection_list_data *data = call_chip_data_sub_8125B3C(chip);
        u32 lib_slot = data->unk_15;          /* library index, 1-based */
        u32 entry = list + (lib_slot - 1) * 4;
        scratch = 0x40;                           /* value the original's bit-test immediate leaves in r2 */
        if ((data->unk_09 & 0x40) == 0)
            continue;                             /* chip not owned */
        scratch = 1;
        if ((data->unk_16 & 1) == 0)
            continue;                             /* chip not registered */
        scratch = entry;
        if (call_event_flag_set_sub_8125B3C(0x1E20 + chip)) {
            count++;
            ST16(entry, chip);
            ST8(entry + 2, 0);
        } else if (call_event_flag_set_sub_8125B3C(0x2220 + chip)) {
            count++;
            ST16(entry, chip);
            ST8(entry + 2, 1);
        } else if (call_event_flag_set_sub_8125B3C(0x2020 + chip)) {
            count++;
            ST16(entry, chip);
            u8 source;
            if (call_immediate_event_flag_set(EVENT_1711))
                source = 2;
            else
                source = 1;
            ST8(entry + 2, source);
        }
    }

    /* Compact: over every empty slot, pull the following entries down. */
    u32 slot = list;
    for (u32 i = 0; i < STANDARD_CHIP_MAX; i++) {
        if (LD32(slot) == 0) {
            u32 dst = slot;
            for (u32 src = slot + 4; src < CHIP_LIST_END; src += 4) {
                u32 word = LD32(src);
                scratch = word;
                if (word != 0) {
                    ST32(dst, word);
                    ST32(src, 0);
                    dst += 4;
                    scratch = 0;
                }
            }
        }
        slot += 4;
    }

    ChipListResult result;
    result.count = count;
    result.scratch_r2 = scratch;
    return result;
}

/* library_rebuildCollectedChipList_8125B3C() -> r0 = number of collected chips, r2 = leftover scratch.
 * r3 keeps whatever the last event-flag probe left in it; r4-r7 (including
 * the entry count in r5) are popped unchanged, no flags are returned. */
Next library_rebuildCollectedChipList_8125B3C(void) {
    ChipListResult result = rebuild_chip_collection_list();
    R0 = result.count;
    R2 = result.scratch_r2;
    RETURN_TO_CALLER();
}

/* ── buildComChipFilter_8125C08 ── */
/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_sub_8125C08(u32 addr, u32 bytes) {
    R0 = addr;
    R1 = bytes;
    GUEST_CALL(ZeroFillByWord);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_build_chip_filter_data *call_get_chip_data_sub_8125C08(u32 chip_id) {
    return G(Rec_build_chip_filter_data, chip_data_ptr_getChip8021DA8(chip_id).addr);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_event_flag_test(u32 flag, u32 *out_r3) {
    EventFlagByte result = story_flag_test(flag);
    *out_r3 = result.address;
    return !((result.value & result.mask) == 0);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_immediate(u32 page, u32 idx, u32 *out_r3) {
    EventFlagByte result = story_flag_test_from_immediate(page, idx);
    *out_r3 = result.address;
    return !((result.value & result.mask) == 0);
}

typedef struct {
    u32 count;
    u32 r2;
    u32 r3;
} FilterResult;

/* Build the COM-chip availability filter.
 * Scans chips 0x140..0x15E; for each COM-type chip whose event flag is set,
 * records the chip ID and a status byte in a packed slot.  Then compacts
 * the word array by shifting non-zero entries toward the front.
 * Returns chip count (r0), final r2 (compaction scratch), final r3 (loop scratch). */
static FilterResult build_chip_filter(void) {
    const u32 base = A_dword_201FC20;
    zero_fill_sub_8125C08(base, 0x578);

    u32 count = 0;
    Rec_build_chip_filter_r2 *r2 = 0;
    u32 r3 = 0x140;

    /* Main pass: scan 31 chips (0x140..0x15E) */
    for (s32 i = 0; i <= 0x1E; i++) {
        u32 chip_id = 0x140 + i;
        r3 = 0x140;

        Rec_build_chip_filter_data *data = call_get_chip_data_sub_8125C08(chip_id);

        u32 kind = data->unk_15;
        r2 = G(Rec_build_chip_filter_r2, ((kind - 1) << 2) + base);

        if (data->unk_07 != 4)
            continue;

        /* COM chip: check three flag ranges */
        if (call_event_flag_test(0x1F60 + i, &r3)) {
            count++;
            r3 = chip_id;
            r2->unk_00 = r3;
            r2->unk_02 = 0;
            continue;
        }

        u32 flag_a = 0x2220 + i + (0x1F60 - 0x1E20);
        if (call_event_flag_test(flag_a, &r3)) {
            count++;
            r3 = chip_id;
            r2->unk_00 = r3;
            r2->unk_02 = 1;
            continue;
        }

        u32 flag_b = 0x2020 + i + (0x1F60 - 0x1E20);
        if (!call_event_flag_test(flag_b, &r3))
            continue;

        count++;
        r3 = chip_id;
        r2->unk_00 = r3;

        u32 status = call_event_flag_immediate(0x17, 0x11, &r3) ? 2 : 1;
        r2->unk_02 = status;
    }

    /* Compaction pass: shift non-zero words forward, zero the tail */
    const u32 end = A_unk_2020198;
    for (s32 i = 0; i < 0x13F; i++) {
        u32 pos = base + i * 4;
        if (LD32(pos) != 0)
            continue;

        u32 dest = pos;
        for (u32 src = pos + 4; (s32)src < (s32)end; src += 4) {
            r2 = G(Rec_build_chip_filter_r2, LD32(src));
            if (r2 == 0)
                continue;
            ST32(dest, (u32)(uintptr_t)r2);
            ST32(src, 0);
            dest += 4;
            r2 = 0;
        }
    }

    FilterResult res = { count, (u32)(uintptr_t)r2, r3 };
    return res;
}

/* buildComChipFilter_8125C08(r2 r3 r4 r5 r6 r7 r10 lr in) -> (r0 r2 r3 r4 r5 r6 r7 out; r4-r7 preserved) */
Next buildComChipFilter_8125C08(void) {
    FilterResult res = build_chip_filter();
    R0 = res.count;
    R2 = res.r2;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── battle_drawCustFolderSlots_8125D10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { SubMenu *r7; } call_sub_81261FC_result;
/* register form: generated wrapper: battle_drawBcdRowNumbers_81261FC has no typed C interface yet */
static inline call_sub_81261FC_result call_sub_81261FC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_drawBcdRowNumbers_81261FC);
    return (call_sub_81261FC_result){ G(SubMenu, R7) };
}

typedef struct { u32 r7; } call_bg_drawTileStrip3Wide_result;
/* register form: generated wrapper: bg_drawTileStrip3Wide has no typed C interface yet */
static inline call_bg_drawTileStrip3Wide_result call_bg_drawTileStrip3Wide(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(bg_drawTileStrip3Wide);
    return (call_bg_drawTileStrip3Wide_result){ R7 };
}

typedef struct { u32 r7, r8, r9; } call_submenu_drawChipNameTiles_result;
/* register form: generated wrapper: submenu_drawChipNameTiles has no typed C interface yet */
static inline call_submenu_drawChipNameTiles_result call_submenu_drawChipNameTiles(u32 r0, Rec_unk_201DC20 *r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = (u32)(uintptr_t)r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(submenu_drawChipNameTiles);
    return (call_submenu_drawChipNameTiles_result){ R7, R8, R9 };
}

typedef struct { u32 r7; } call_bg_drawTileStripTileBlock2_8126404_result;
/* register form: generated wrapper: bg_drawTileStripTileBlock2_8126404 has no typed C interface yet */
static inline call_bg_drawTileStripTileBlock2_8126404_result call_bg_drawTileStripTileBlock2_8126404(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(bg_drawTileStripTileBlock2_8126404);
    return (call_bg_drawTileStripTileBlock2_8126404_result){ R7 };
}

typedef struct { SubMenu *r7; } call_battle_loadChipIconSprites_8126430_result;
/* register form: generated wrapper: battle_loadChipIconSprites_8126430 has no typed C interface yet */
static inline call_battle_loadChipIconSprites_8126430_result call_battle_loadChipIconSprites_8126430(u32 r0, Rec_unk_201DC20 *r1, u32 *r2, u32 *r3, u32 *r4) {
    R0 = r0;
    R1 = (u32)(uintptr_t)r1;
    R2 = (u32)(uintptr_t)r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = (u32)(uintptr_t)r4;
    GUEST_CALL(battle_loadChipIconSprites_8126430);
    return (call_battle_loadChipIconSprites_8126430_result){ G(SubMenu, R7) };
}

typedef struct { SubMenu *r7; } call_bg_drawTileRegion2x14_8126484_result;
/* register form: generated wrapper: bg_drawTileRegion2x14_8126484 has no typed C interface yet */
static inline call_bg_drawTileRegion2x14_8126484_result call_bg_drawTileRegion2x14_8126484(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(bg_drawTileRegion2x14_8126484);
    return (call_bg_drawTileRegion2x14_8126484_result){ G(SubMenu, R7) };
}

typedef struct { u32 r7; } call_packSelectionSlots_8126494_result;
/* register form: generated wrapper: packSelectionSlots_8126494 has no typed C interface yet */
static inline call_packSelectionSlots_8126494_result call_packSelectionSlots_8126494(u32 r0, Rec_unk_201DC20 *r1, u32 r2) {
    R0 = r0;
    R1 = (u32)(uintptr_t)r1;
    R2 = r2;
    GUEST_CALL(packSelectionSlots_8126494);
    return (call_packSelectionSlots_8126494_result){ R7 };
}

typedef struct { u32 r3; } call_bg_copyTilePatchBlock2_81264E4_result;
/* register form: generated wrapper: bg_copyTilePatchBlock2_81264E4 has no typed C interface yet */
static inline call_bg_copyTilePatchBlock2_81264E4_result call_bg_copyTilePatchBlock2_81264E4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(bg_copyTilePatchBlock2_81264E4);
    return (call_bg_copyTilePatchBlock2_81264E4_result){ R3 };
}

/* battle_drawCustFolderSlots_8125D10: 08125D10-08125D94 THUMB, bn6f asm33.s:5749.
 * Draws the custom folder slot panel for the folder object passed in r5.
 * Each drawing helper returns the object pointer in r7, which the next step reads. */
static void draw_cust_folder_slots(u32 folder) {
    SubMenu *base = G(SubMenu, folder);

    base = call_sub_81261FC((u16)base->ScrollX, A_byte_2017A00).r7;

    base = G(SubMenu, call_bg_drawTileStrip3Wide(base->FrameTimer - 0xA0 + 0xC, 4, A_byte_2017A00, 7).r7);

    base = G(SubMenu, call_submenu_drawChipNameTiles((u16)base->ScrollX, unk_201DC20, A_byte_2017A00,
                                          0xA, 0xB, 0x70).r7);

    base = G(SubMenu, call_bg_drawTileStripTileBlock2_8126404(base->FrameTimer - 0xA0 + 0x11, 4,
                                                   A_byte_2017A00, 0xE, (u32)(uintptr_t)base).r7);

    base = call_battle_loadChipIconSprites_8126430((u16)base->ScrollX, unk_201DC20,
                                                   byte_2017A00, byte_81249A4, G(u32, 0x6006C00)).r7;

    base = call_bg_drawTileRegion2x14_8126484(base->FrameTimer - 0xA0 + 0xF, 4,
                                              A_byte_2017A00).r7;

    base = G(SubMenu, call_packSelectionSlots_8126494((u16)base->ScrollX, unk_201DC20,
                                           A_byte_2017A00).r7);

    /* Last call: its r3 result is left in the guest register by the wrapper. */
    call_bg_copyTilePatchBlock2_81264E4(base->FrameTimer - 0xA0 + 0x19, 4, A_byte_2017A00);
}

/* 08125D10: push {r4-r7,lr} ... pop {r4-r7,pc} */
Next battle_drawCustFolderSlots_8125D10(void) {
    /* register form: the original's pop restores r4-r7 and lr saved on entry */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;

    /* register form: `mov r7, r5` puts the folder in the guest r7, which the first helper reads */
    R7 = saved_r5;
    draw_cust_folder_slots(saved_r5);

    /* register form: restore the entry values the original pops; r8, r9 and r3 keep the callees' results */
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── submenu_redrawFolderScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_battle_drawBcdRowNumbers_81261FC_result_submenu_redrawFolderScreen;
/* register form: generated wrapper: battle_drawBcdRowNumbers_81261FC has no typed C interface yet */
static inline call_battle_drawBcdRowNumbers_81261FC_result_submenu_redrawFolderScreen call_battle_drawBcdRowNumbers_81261FC_submenu_redrawFolderScreen(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_drawBcdRowNumbers_81261FC);
    return (call_battle_drawBcdRowNumbers_81261FC_result_submenu_redrawFolderScreen){ R7 };
}

typedef struct { u32 r7; } call_bg_drawTileStrip3Wide_result_submenu_redrawFolderScreen;
/* register form: generated wrapper: bg_drawTileStrip3Wide has no typed C interface yet */
static inline call_bg_drawTileStrip3Wide_result_submenu_redrawFolderScreen call_bg_drawTileStrip3Wide_submenu_redrawFolderScreen(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(bg_drawTileStrip3Wide);
    return (call_bg_drawTileStrip3Wide_result_submenu_redrawFolderScreen){ R7 };
}

typedef struct { u32 r7, r8, r9; } call_submenu_drawChipNameTiles_result_submenu_redrawFolderScreen;
/* register form: generated wrapper: submenu_drawChipNameTiles has no typed C interface yet */
static inline call_submenu_drawChipNameTiles_result_submenu_redrawFolderScreen call_submenu_drawChipNameTiles_submenu_redrawFolderScreen(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(submenu_drawChipNameTiles);
    return (call_submenu_drawChipNameTiles_result_submenu_redrawFolderScreen){ R7, R8, R9 };
}

typedef struct { u32 r7; } call_bg_drawTileStripTileBlock2_8126404_result_submenu_redrawFolderScreen;
/* register form: generated wrapper: bg_drawTileStripTileBlock2_8126404 has no typed C interface yet */
static inline call_bg_drawTileStripTileBlock2_8126404_result_submenu_redrawFolderScreen call_bg_drawTileStripTileBlock2_8126404_submenu_redrawFolderScreen(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(bg_drawTileStripTileBlock2_8126404);
    return (call_bg_drawTileStripTileBlock2_8126404_result_submenu_redrawFolderScreen){ R7 };
}

typedef struct { u32 r7; } call_battle_loadChipIconSprites_8126430_result_submenu_redrawFolderScreen;
/* register form: generated wrapper: battle_loadChipIconSprites_8126430 has no typed C interface yet */
static inline call_battle_loadChipIconSprites_8126430_result_submenu_redrawFolderScreen call_battle_loadChipIconSprites_8126430_submenu_redrawFolderScreen(u32 r0, u32 r1, u32 *r2, u32 *r3, u32 *r4) {
    R0 = r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = (u32)(uintptr_t)r4;
    GUEST_CALL(battle_loadChipIconSprites_8126430);
    return (call_battle_loadChipIconSprites_8126430_result_submenu_redrawFolderScreen){ R7 };
}

typedef struct { u32 r7; } call_bg_drawTileRegion2x14_8126484_result_submenu_redrawFolderScreen;
/* register form: generated wrapper: bg_drawTileRegion2x14_8126484 has no typed C interface yet */
static inline call_bg_drawTileRegion2x14_8126484_result_submenu_redrawFolderScreen call_bg_drawTileRegion2x14_8126484_submenu_redrawFolderScreen(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(bg_drawTileRegion2x14_8126484);
    return (call_bg_drawTileRegion2x14_8126484_result_submenu_redrawFolderScreen){ R7 };
}

void fill_chip_slots(u32 chipIndex, u32 baseAddr, u32 slotAddr);
/* generated wrapper: packSelectionSlots_8126494 calls its typed function fill_chip_slots directly (C values, no guest registers) */
static inline void call_packSelectionSlots_8126494_submenu_redrawFolderScreen(u32 chipIndex, u32 baseAddr, u32 slotAddr) {
    fill_chip_slots(chipIndex, baseAddr, slotAddr);
}

typedef struct { u32 r3; } call_bg_copyTilePatchBlock2_81264E4_result_submenu_redrawFolderScreen;
/* register form: generated wrapper: bg_copyTilePatchBlock2_81264E4 has no typed C interface yet */
static inline call_bg_copyTilePatchBlock2_81264E4_result_submenu_redrawFolderScreen call_bg_copyTilePatchBlock2_81264E4_submenu_redrawFolderScreen(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(bg_copyTilePatchBlock2_81264E4);
    return (call_bg_copyTilePatchBlock2_81264E4_result_submenu_redrawFolderScreen){ R3 };
}

void redraw_folder_screen(SubMenu *menu) {
    const u32 tileBuffer = A_byte_2017A00;
    const u32 chipList = A_dword_201E420;
    u32 mode = menu->PendingOperation;

    if (mode == 0)
        return;

    /* The numbered layout reserves three extra columns for row numbers. */
    bool numbered = mode == 0x27;
    u32 columnOffset = numbered ? 3 : 0;

    if (numbered) {
        call_battle_drawBcdRowNumbers_81261FC_submenu_redrawFolderScreen(menu->CursorAPrev, tileBuffer);
        call_bg_drawTileStrip3Wide_submenu_redrawFolderScreen(menu->FrameTimer - 0x83 + 1,
                                   4, tileBuffer, 7);
    }

    /* Draw the chip names. */
    call_submenu_drawChipNameTiles_submenu_redrawFolderScreen(menu->CursorAPrev, chipList, tileBuffer,
                                   10, 11, numbered ? 0x70 : 0x71);
    call_bg_drawTileStripTileBlock2_8126404_submenu_redrawFolderScreen(
        menu->FrameTimer - 0x83 + 3 + columnOffset,
        4, tileBuffer, 14, (u32)(uintptr_t)menu);

    /* Load and draw the chip icons. */
    call_battle_loadChipIconSprites_8126430_submenu_redrawFolderScreen(
        menu->CursorAPrev, chipList, G(u32, tileBuffer), byte_81249DC, G(u32, 0x06007000));
    call_bg_drawTileRegion2x14_8126484_submenu_redrawFolderScreen(
        menu->FrameTimer - 0x83 + 1 + columnOffset, 4, tileBuffer);

    /* Draw the selection slots beside the chip names. */
    call_packSelectionSlots_8126494_submenu_redrawFolderScreen(menu->CursorAPrev, chipList, tileBuffer);
    call_bg_copyTilePatchBlock2_81264E4_submenu_redrawFolderScreen(
        menu->FrameTimer - 0x83 + 11 + columnOffset, 4, tileBuffer);
}

Next submenu_redrawFolderScreen(void) {
    u32 saved4 = R4, saved5 = R5, saved7 = R7;
    redraw_folder_screen(G(SubMenu, R5));
    R4 = saved4;
    R5 = saved5;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── bg_drawArenaTiles_8125E78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_battle_drawBcdRowNumbers_81261FC_result_bg_drawArenaTiles_8125E78;
/* register form: generated wrapper: battle_drawBcdRowNumbers_81261FC has no typed C interface yet */
static inline call_battle_drawBcdRowNumbers_81261FC_result_bg_drawArenaTiles_8125E78 call_battle_drawBcdRowNumbers_81261FC_bg_drawArenaTiles_8125E78(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_drawBcdRowNumbers_81261FC);
    return (call_battle_drawBcdRowNumbers_81261FC_result_bg_drawArenaTiles_8125E78){ R7 };
}

typedef struct { u32 r7; } call_bg_drawTileStrip3Wide_result_bg_drawArenaTiles_8125E78;
/* register form: generated wrapper: bg_drawTileStrip3Wide has no typed C interface yet */
static inline call_bg_drawTileStrip3Wide_result_bg_drawArenaTiles_8125E78 call_bg_drawTileStrip3Wide_bg_drawArenaTiles_8125E78(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(bg_drawTileStrip3Wide);
    return (call_bg_drawTileStrip3Wide_result_bg_drawArenaTiles_8125E78){ R7 };
}

typedef struct { u32 r7, r8, r9; } call_submenu_drawChipNameTiles_result_bg_drawArenaTiles_8125E78;
/* register form: generated wrapper: submenu_drawChipNameTiles has no typed C interface yet */
static inline call_submenu_drawChipNameTiles_result_bg_drawArenaTiles_8125E78 call_submenu_drawChipNameTiles_bg_drawArenaTiles_8125E78(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(submenu_drawChipNameTiles);
    return (call_submenu_drawChipNameTiles_result_bg_drawArenaTiles_8125E78){ R7, R8, R9 };
}

typedef struct { u32 r7; } call_bg_drawTileStripTileBlock2_8126404_result_bg_drawArenaTiles_8125E78;
/* register form: generated wrapper: bg_drawTileStripTileBlock2_8126404 has no typed C interface yet */
static inline call_bg_drawTileStripTileBlock2_8126404_result_bg_drawArenaTiles_8125E78 call_bg_drawTileStripTileBlock2_8126404_bg_drawArenaTiles_8125E78(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(bg_drawTileStripTileBlock2_8126404);
    return (call_bg_drawTileStripTileBlock2_8126404_result_bg_drawArenaTiles_8125E78){ R7 };
}

typedef struct { u32 r7; } call_battle_loadChipIconSprites_8126430_result_bg_drawArenaTiles_8125E78;
/* register form: generated wrapper: battle_loadChipIconSprites_8126430 has no typed C interface yet */
static inline call_battle_loadChipIconSprites_8126430_result_bg_drawArenaTiles_8125E78 call_battle_loadChipIconSprites_8126430_bg_drawArenaTiles_8125E78(u32 r0, u32 r1, u32 *r2, u32 *r3, u32 *r4) {
    R0 = r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = (u32)(uintptr_t)r4;
    GUEST_CALL(battle_loadChipIconSprites_8126430);
    return (call_battle_loadChipIconSprites_8126430_result_bg_drawArenaTiles_8125E78){ R7 };
}

typedef struct { u32 r7; } call_bg_drawTileRegion2x14_8126484_result_bg_drawArenaTiles_8125E78;
/* register form: generated wrapper: bg_drawTileRegion2x14_8126484 has no typed C interface yet */
static inline call_bg_drawTileRegion2x14_8126484_result_bg_drawArenaTiles_8125E78 call_bg_drawTileRegion2x14_8126484_bg_drawArenaTiles_8125E78(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(bg_drawTileRegion2x14_8126484);
    return (call_bg_drawTileRegion2x14_8126484_result_bg_drawArenaTiles_8125E78){ R7 };
}

void fill_chip_slots(u32 chipIndex, u32 baseAddr, u32 slotAddr);
/* generated wrapper: packSelectionSlots_8126494 calls its typed function fill_chip_slots directly (C values, no guest registers) */
static inline void call_packSelectionSlots_8126494_bg_drawArenaTiles_8125E78(u32 chipIndex, u32 baseAddr, u32 slotAddr) {
    fill_chip_slots(chipIndex, baseAddr, slotAddr);
}

typedef struct { u32 r3; } call_bg_copyTilePatchBlock2_81264E4_result_bg_drawArenaTiles_8125E78;
/* register form: generated wrapper: bg_copyTilePatchBlock2_81264E4 has no typed C interface yet */
static inline call_bg_copyTilePatchBlock2_81264E4_result_bg_drawArenaTiles_8125E78 call_bg_copyTilePatchBlock2_81264E4_bg_drawArenaTiles_8125E78(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(bg_copyTilePatchBlock2_81264E4);
    return (call_bg_copyTilePatchBlock2_81264E4_result_bg_drawArenaTiles_8125E78){ R3 };
}

void draw_arena_tiles(SubMenu *arena) {
    const u32 tiles = A_byte_2017A00;
    const u32 chipList = A_dword_201EC20;
    u32 mode = arena->HistoryCursor;

    if (mode == 0)
        return;

    /* Mode 5 reserves three extra columns for row numbers. */
    bool showNumbers = mode == 5;
    u32 columnOffset = showNumbers ? 3 : 0;

    if (showNumbers) {
        call_battle_drawBcdRowNumbers_81261FC_bg_drawArenaTiles_8125E78(arena->PieceY, tiles);
        call_bg_drawTileStrip3Wide_bg_drawArenaTiles_8125E78(
            arena->FrameTimer - 0x71 + 1, 4, tiles, 5);
    }

    /* Draw the chip names. */
    call_submenu_drawChipNameTiles_bg_drawArenaTiles_8125E78(
        arena->PieceY, chipList, tiles, 10, 11,
        showNumbers ? 0x70 : 0x71);
    call_bg_drawTileStripTileBlock2_8126404_bg_drawArenaTiles_8125E78(
        arena->FrameTimer - 0x71 + 3 + columnOffset, 4, tiles, 10, (uintptr_t)arena);

    /* Load the chip icons and draw their two-column region. */
    call_battle_loadChipIconSprites_8126430_bg_drawArenaTiles_8125E78(
        arena->PieceY, chipList, G(u32, tiles), byte_8124A14, G(u32, 0x06007400));
    call_bg_drawTileRegion2x14_8126484_bg_drawArenaTiles_8125E78(
        arena->FrameTimer - 0x71 + 1 + columnOffset, 4, tiles);

    /* Draw the selection slots beside the chip names. */
    call_packSelectionSlots_8126494_bg_drawArenaTiles_8125E78(arena->PieceY, chipList, tiles);
    call_bg_copyTilePatchBlock2_81264E4_bg_drawArenaTiles_8125E78(
        arena->FrameTimer - 0x71 + 11 + columnOffset, 4, tiles);
}

Next bg_drawArenaTiles_8125E78(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    draw_arena_tiles(G(SubMenu, R5));
    R4 = savedR4;
    R5 = savedR5;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_redrawChipSelectScrollColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_battle_drawBcdRowNumbers_81261FC_result_battle_redrawChipSelectScrollColumn;
/* register form: generated wrapper: battle_drawBcdRowNumbers_81261FC has no typed C interface yet */
static inline call_battle_drawBcdRowNumbers_81261FC_result_battle_redrawChipSelectScrollColumn call_battle_drawBcdRowNumbers_81261FC_battle_redrawChipSelectScrollColumn(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_drawBcdRowNumbers_81261FC);
    return (call_battle_drawBcdRowNumbers_81261FC_result_battle_redrawChipSelectScrollColumn){ R7 };
}

typedef struct { u32 r7; } call_bg_drawTileStrip3Wide_result_battle_redrawChipSelectScrollColumn;
/* register form: generated wrapper: bg_drawTileStrip3Wide has no typed C interface yet */
static inline call_bg_drawTileStrip3Wide_result_battle_redrawChipSelectScrollColumn call_bg_drawTileStrip3Wide_battle_redrawChipSelectScrollColumn(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(bg_drawTileStrip3Wide);
    return (call_bg_drawTileStrip3Wide_result_battle_redrawChipSelectScrollColumn){ R7 };
}

typedef struct { u32 r7, r8, r9; } call_submenu_drawChipNameTiles_result_battle_redrawChipSelectScrollColumn;
/* register form: generated wrapper: submenu_drawChipNameTiles has no typed C interface yet */
static inline call_submenu_drawChipNameTiles_result_battle_redrawChipSelectScrollColumn call_submenu_drawChipNameTiles_battle_redrawChipSelectScrollColumn(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(submenu_drawChipNameTiles);
    return (call_submenu_drawChipNameTiles_result_battle_redrawChipSelectScrollColumn){ R7, R8, R9 };
}

typedef struct { u32 r7; } call_bg_drawTileStripTileBlock2_8126404_result_battle_redrawChipSelectScrollColumn;
/* register form: generated wrapper: bg_drawTileStripTileBlock2_8126404 has no typed C interface yet */
static inline call_bg_drawTileStripTileBlock2_8126404_result_battle_redrawChipSelectScrollColumn call_bg_drawTileStripTileBlock2_8126404_battle_redrawChipSelectScrollColumn(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(bg_drawTileStripTileBlock2_8126404);
    return (call_bg_drawTileStripTileBlock2_8126404_result_battle_redrawChipSelectScrollColumn){ R7 };
}

typedef struct { u32 r7; } call_battle_loadChipIconSprites_8126430_result_battle_redrawChipSelectScrollColumn;
/* register form: generated wrapper: battle_loadChipIconSprites_8126430 has no typed C interface yet */
static inline call_battle_loadChipIconSprites_8126430_result_battle_redrawChipSelectScrollColumn call_battle_loadChipIconSprites_8126430_battle_redrawChipSelectScrollColumn(u32 r0, u32 r1, u32 *r2, u32 *r3, u32 *r4) {
    R0 = r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = (u32)(uintptr_t)r4;
    GUEST_CALL(battle_loadChipIconSprites_8126430);
    return (call_battle_loadChipIconSprites_8126430_result_battle_redrawChipSelectScrollColumn){ R7 };
}

typedef struct { u32 r7; } call_bg_drawTileRegion2x14_8126484_result_battle_redrawChipSelectScrollColumn;
/* register form: generated wrapper: bg_drawTileRegion2x14_8126484 has no typed C interface yet */
static inline call_bg_drawTileRegion2x14_8126484_result_battle_redrawChipSelectScrollColumn call_bg_drawTileRegion2x14_8126484_battle_redrawChipSelectScrollColumn(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(bg_drawTileRegion2x14_8126484);
    return (call_bg_drawTileRegion2x14_8126484_result_battle_redrawChipSelectScrollColumn){ R7 };
}

void fill_chip_slots(u32 chipIndex, u32 baseAddr, u32 slotAddr);
/* generated wrapper: packSelectionSlots_8126494 calls its typed function fill_chip_slots directly (C values, no guest registers) */
static inline void call_packSelectionSlots_8126494_battle_redrawChipSelectScrollColumn(u32 chipIndex, u32 baseAddr, u32 slotAddr) {
    fill_chip_slots(chipIndex, baseAddr, slotAddr);
}

typedef struct { u32 r3; } call_bg_copyTilePatchBlock2_81264E4_result_battle_redrawChipSelectScrollColumn;
/* register form: generated wrapper: bg_copyTilePatchBlock2_81264E4 has no typed C interface yet */
static inline call_bg_copyTilePatchBlock2_81264E4_result_battle_redrawChipSelectScrollColumn call_bg_copyTilePatchBlock2_81264E4_battle_redrawChipSelectScrollColumn(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(bg_copyTilePatchBlock2_81264E4);
    return (call_bg_copyTilePatchBlock2_81264E4_result_battle_redrawChipSelectScrollColumn){ R3 };
}

/* battle_redrawChipSelectScrollColumn: 08125F5C-08126030
 * Redraws one column of the chip-select list. `scroll` is the scroll-state
 * object (r5 on entry). Mode 0 means idle; mode 0xF selects the special layout. */

#define SCROLL_MODE          0x64    /* word: 0 = idle, 0xF = special layout */
#define SCROLL_ROW           0x36    /* halfword: current row index */
#define SCROLL_TILE_POS      0x74    /* word: tile position, biased by -0x5F */
#define SCROLL_MODE_SPECIAL  0xF
#define SCROLL_TILE_BIAS     0x5F
#define CHIP_ICON_VRAM       0x6007800

/* Re-read from guest memory at each use, as the original does. */
static u32 scroll_row(SubMenu *scroll) {
    return scroll->Unk_36;
}

static u32 scroll_tile_origin(SubMenu *scroll) {
    return scroll->FrameTimer - SCROLL_TILE_BIAS;
}

/* Column layout used when the scroll mode is 0xF. */
static void draw_special_column(SubMenu *scroll) {
    call_battle_drawBcdRowNumbers_81261FC_battle_redrawChipSelectScrollColumn(scroll_row(scroll), A_byte_2017A00);
    call_bg_drawTileStrip3Wide_battle_redrawChipSelectScrollColumn(scroll_tile_origin(scroll) + 1, 4, A_byte_2017A00, 7);
    call_submenu_drawChipNameTiles_battle_redrawChipSelectScrollColumn(scroll_row(scroll), A_dword_201F420, A_byte_2017A00,
                                   0xA, 0xB, 0x71);
    call_bg_drawTileStripTileBlock2_8126404_battle_redrawChipSelectScrollColumn(scroll_tile_origin(scroll) + 6, 4,
                                            A_byte_2017A00, 0xE, (u32)(uintptr_t)scroll);
    call_battle_loadChipIconSprites_8126430_battle_redrawChipSelectScrollColumn(scroll_row(scroll), A_dword_201F420,
                                            byte_2017A00, byte_8124A4C, G(u32, CHIP_ICON_VRAM));
    call_bg_drawTileRegion2x14_8126484_battle_redrawChipSelectScrollColumn(scroll_tile_origin(scroll) + 4, 4, A_byte_2017A00);
    call_packSelectionSlots_8126494_battle_redrawChipSelectScrollColumn(scroll_row(scroll), A_dword_201F420, A_byte_2017A00);
    call_bg_copyTilePatchBlock2_81264E4_battle_redrawChipSelectScrollColumn(scroll_tile_origin(scroll) + 0xE, 4, A_byte_2017A00);
}

/* Column layout for any other nonzero mode. */
static void draw_normal_column(SubMenu *scroll) {
    call_submenu_drawChipNameTiles_battle_redrawChipSelectScrollColumn(scroll_row(scroll), A_dword_201F420, A_byte_2017A00,
                                   0xA, 0xB, 0x71);
    call_bg_drawTileStripTileBlock2_8126404_battle_redrawChipSelectScrollColumn(scroll_tile_origin(scroll) + 3, 4,
                                            A_byte_2017A00, 0xE, (u32)(uintptr_t)scroll);
    call_battle_loadChipIconSprites_8126430_battle_redrawChipSelectScrollColumn(scroll_row(scroll), A_dword_201F420,
                                            byte_2017A00, byte_8124A4C, G(u32, CHIP_ICON_VRAM));
    call_bg_drawTileRegion2x14_8126484_battle_redrawChipSelectScrollColumn(scroll_tile_origin(scroll) + 1, 4, A_byte_2017A00);
    call_packSelectionSlots_8126494_battle_redrawChipSelectScrollColumn(scroll_row(scroll), A_dword_201F420, A_byte_2017A00);
    call_bg_copyTilePatchBlock2_81264E4_battle_redrawChipSelectScrollColumn(scroll_tile_origin(scroll) + 0xB, 4, A_byte_2017A00);
}

void redraw_chip_select_scroll_column(SubMenu *scroll) {
    u32 mode = scroll->AltFlag;
    if (mode == 0)
        return;
    if (mode == SCROLL_MODE_SPECIAL)
        draw_special_column(scroll);
    else
        draw_normal_column(scroll);
}

Next battle_redrawChipSelectScrollColumn(void) {
    /* The original pushes and pops r4-r7, so the callees' register use must not leak out. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    redraw_chip_select_scroll_column(G(SubMenu, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipSelectScreen ── */
/*
 * battle_drawChipSelectScreen: Redraws the battle chip-selection screen (slot frame, chip icons, packed slot
 * data) in one of two layouts depending on a mode field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08126030-08126114
 * THUMB, bn6f asm33.s:6218). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_drawChipSelectScreen_typed) */
static Next L_battle_drawChipSelectScreen(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08126030: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08126032: mov r7, r5 */
    r7 = r5;
    /* 08126034: ldr r0, [r7,#0x64] */
    r0 = LD32(r7 + 0x64);
    /* 08126036: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_08126100;
    /* 08126038: beq locret_8126100 */
    /* 0812603A: cmp r0, #0xf */
    nz = SUBS(r0, 0xF);
    /* 0812603C: bne loc_81260AC */
    if (COND_NE) goto L_081260AC;
    /* 0812603E: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 08126040: ldr r1, off_8126104 // =byte_2017A00 */
    r1 = A_byte_2017A00;
    /* 08126042: bl battle_drawBcdRowNumbers_81261FC */
    { R0 = r0; R1 = r1; R7 = r7; SYNC_SNAP(R4, R5, R6) LR = (u32)0x8126046 | 1u; CALL_LEAF(battle_drawBcdRowNumbers_81261FC, 0x8126046); SYNC_CHECK(0x8126046, R4, R5, R6); lr = LR; RET_ASSERT(0x8126046); }
    /* 08126046: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 08126048: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 0812604A: add r0, #1 */
    r0 = r0 + 1;
    /* 0812604C: mov r1, #4 */
    r1 = 4;
    /* 0812604E: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 08126050: mov r3, #7 */
    r3 = 7;
    /* 08126052: bl bg_drawTileStrip3Wide */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8126056 | 1u; CALL_LEAF(bg_drawTileStrip3Wide, 0x8126056); SYNC_CHECK(0x8126056, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x8126056); }
    /* 08126056: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 08126058: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 0812605A: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 0812605C: mov r3, #0xa */
    r3 = 0xA;
    /* 0812605E: mov r4, #0xb */
    r4 = 0xB;
    /* 08126060: mov r5, #0x71 */
    r5 = 0x71;
    /* 08126062: bl submenu_drawChipNameTiles */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; SYNC_SNAP(R6, R7) LR = (u32)0x8126066 | 1u; CALL_LEAF(submenu_drawChipNameTiles, 0x8126066); SYNC_CHECK(0x8126066, R6, R7); lr = LR; RET_ASSERT(0x8126066); }
    /* 08126066: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 08126068: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 0812606A: add r0, #6 */
    r0 = r0 + 6;
    /* 0812606C: mov r1, #4 */
    r1 = 4;
    /* 0812606E: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 08126070: mov r3, #0xe */
    r3 = 0xE;
    /* 08126072: bl bg_drawTileStripTileBlock2_8126404 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8126076 | 1u; CALL_LEAF(bg_drawTileStripTileBlock2_8126404, 0x8126076); SYNC_CHECK(0x8126076, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x8126076); }
    /* 08126076: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 08126078: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 0812607A: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 0812607C: ldr r3, off_8126110 // =byte_8124A4C */
    r3 = A_byte_8124A4C;
    /* 0812607E: ldr r4, dword_812610C // =0x6007800 */
    r4 = 0x6007800;
    /* 08126080: bl battle_loadChipIconSprites_8126430 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; SYNC_SNAP(R5, R6, R7) LR = (u32)0x8126084 | 1u; CALL_LEAF(battle_loadChipIconSprites_8126430, 0x8126084); SYNC_CHECK(0x8126084, R5, R6, R7); lr = LR; RET_ASSERT(0x8126084); }
    /* 08126084: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 08126086: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 08126088: add r0, #4 */
    r0 = r0 + 4;
    /* 0812608A: mov r1, #4 */
    r1 = 4;
    /* 0812608C: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 0812608E: bl bg_drawTileRegion2x14_8126484 */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8126092 | 1u; CALL_LEAF(bg_drawTileRegion2x14_8126484, 0x8126092); SYNC_CHECK(0x8126092, R4, R5, R6, R7); r3 = R3; lr = LR; RET_ASSERT(0x8126092); }
    /* 08126092: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 08126094: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 08126096: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 08126098: bl packSelectionSlots_8126494 */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x812609C | 1u; CALL_LEAF(packSelectionSlots_8126494, 0x812609C); SYNC_CHECK(0x812609C, R3, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x812609C); }
    /* 0812609C: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 0812609E: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 081260A0: add r0, #0xe */
    r0 = r0 + 0xE;
    /* 081260A2: mov r1, #4 */
    r1 = 4;
    /* 081260A4: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260A6: bl bg_copyTilePatchBlock2_81264E4 */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x81260AA | 1u; CALL_LEAF(bg_copyTilePatchBlock2_81264E4, 0x81260AA); SYNC_CHECK(0x81260AA, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x81260AA); }
    /* 081260AA: b locret_8126100 */
    goto L_08126100;
L_081260AC:;
    /* 081260AC: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 081260AE: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 081260B0: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260B2: mov r3, #0xa */
    r3 = 0xA;
    /* 081260B4: mov r4, #0xb */
    r4 = 0xB;
    /* 081260B6: mov r5, #0x71 */
    r5 = 0x71;
    /* 081260B8: bl submenu_drawChipNameTiles */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R7 = r7; SYNC_SNAP(R6) LR = (u32)0x81260BC | 1u; CALL_LEAF(submenu_drawChipNameTiles, 0x81260BC); SYNC_CHECK(0x81260BC, R6); lr = LR; RET_ASSERT(0x81260BC); }
    /* 081260BC: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 081260BE: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 081260C0: add r0, #3 */
    r0 = r0 + 3;
    /* 081260C2: mov r1, #4 */
    r1 = 4;
    /* 081260C4: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260C6: mov r3, #0xe */
    r3 = 0xE;
    /* 081260C8: bl bg_drawTileStripTileBlock2_8126404 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x81260CC | 1u; CALL_LEAF(bg_drawTileStripTileBlock2_8126404, 0x81260CC); SYNC_CHECK(0x81260CC, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x81260CC); }
    /* 081260CC: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 081260CE: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 081260D0: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260D2: ldr r3, off_8126110 // =byte_8124A4C */
    r3 = A_byte_8124A4C;
    /* 081260D4: ldr r4, dword_812610C // =0x6007800 */
    r4 = 0x6007800;
    /* 081260D6: bl battle_loadChipIconSprites_8126430 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; SYNC_SNAP(R5, R6, R7) LR = (u32)0x81260DA | 1u; CALL_LEAF(battle_loadChipIconSprites_8126430, 0x81260DA); SYNC_CHECK(0x81260DA, R5, R6, R7); lr = LR; RET_ASSERT(0x81260DA); }
    /* 081260DA: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 081260DC: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 081260DE: add r0, #1 */
    r0 = r0 + 1;
    /* 081260E0: mov r1, #4 */
    r1 = 4;
    /* 081260E2: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260E4: bl bg_drawTileRegion2x14_8126484 */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x81260E8 | 1u; CALL_LEAF(bg_drawTileRegion2x14_8126484, 0x81260E8); SYNC_CHECK(0x81260E8, R4, R5, R6, R7); r3 = R3; lr = LR; RET_ASSERT(0x81260E8); }
    /* 081260E8: ldrh r0, [r7,#0x36] */
    r0 = LD16(r7 + 0x36);
    /* 081260EA: ldr r1, off_8126108 // =dword_201F420 */
    r1 = A_dword_201F420;
    /* 081260EC: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260EE: bl packSelectionSlots_8126494 */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x81260F2 | 1u; CALL_LEAF(packSelectionSlots_8126494, 0x81260F2); SYNC_CHECK(0x81260F2, R3, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x81260F2); }
    /* 081260F2: ldr r0, [r7,#0x74] */
    r0 = LD32(r7 + 0x74);
    /* 081260F4: sub r0, #0x4d */
    r0 = r0 - 0x4D;
    /* 081260F6: add r0, #0xb */
    r0 = r0 + 0xB;
    /* 081260F8: mov r1, #4 */
    r1 = 4;
    /* 081260FA: ldr r2, off_8126104 // =byte_2017A00 */
    r2 = A_byte_2017A00;
    /* 081260FC: bl bg_copyTilePatchBlock2_81264E4 */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8126100 | 1u; CALL_LEAF(bg_copyTilePatchBlock2_81264E4, 0x8126100); SYNC_CHECK(0x8126100, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x8126100); }
L_08126100:;
    /* 08126100: pop {r4-r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      r6 = LD32(a + 8);
      r7 = LD32(a + 12);
      u32 t = LD32(a + 16);
      SP = a + 20;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_drawChipSelectScreen_typed(u32 screen_work_struct) {
    R5 = screen_work_struct;
    u32 return_address = LR;
    run(L_battle_drawChipSelectScreen);
    LR = return_address;
}

/*
 * battle_drawChipSelectScreen(r5 = screen_work_struct) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_drawChipSelectScreen(void) {
    battle_drawChipSelectScreen_typed(R5);
    return DONE;
}

/* ── battle_drawChipSlotStripsTick_8126114 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_battle_drawBcdRowNumbers_81261FC_result;
/* register form: generated wrapper: battle_drawBcdRowNumbers_81261FC has no typed C interface yet */
static inline call_battle_drawBcdRowNumbers_81261FC_result call_battle_drawBcdRowNumbers_81261FC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_drawBcdRowNumbers_81261FC);
    return (call_battle_drawBcdRowNumbers_81261FC_result){ R7 };
}

typedef struct { u32 r7; } call_bg_drawTileStrip3Wide_result_battle_drawChipSlotStripsTick_8126114;
/* register form: generated wrapper: bg_drawTileStrip3Wide has no typed C interface yet */
static inline call_bg_drawTileStrip3Wide_result_battle_drawChipSlotStripsTick_8126114 call_bg_drawTileStrip3Wide_battle_drawChipSlotStripsTick_8126114(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(bg_drawTileStrip3Wide);
    return (call_bg_drawTileStrip3Wide_result_battle_drawChipSlotStripsTick_8126114){ R7 };
}

typedef struct { u32 r7, r8, r9; } call_submenu_drawChipNameTiles_result_battle_drawChipSlotStripsTick_8126114;
/* register form: generated wrapper: submenu_drawChipNameTiles has no typed C interface yet */
static inline call_submenu_drawChipNameTiles_result_battle_drawChipSlotStripsTick_8126114 call_submenu_drawChipNameTiles_battle_drawChipSlotStripsTick_8126114(u32 r0, Rec_dword_201FC20 *r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = (u32)(uintptr_t)r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(submenu_drawChipNameTiles);
    return (call_submenu_drawChipNameTiles_result_battle_drawChipSlotStripsTick_8126114){ R7, R8, R9 };
}

typedef struct { u32 r3; } call_bg_drawTileStripTileBlock2_8126404_result_battle_drawChipSlotStripsTick_8126114;
/* register form: generated wrapper: bg_drawTileStripTileBlock2_8126404 has no typed C interface yet */
static inline call_bg_drawTileStripTileBlock2_8126404_result_battle_drawChipSlotStripsTick_8126114 call_bg_drawTileStripTileBlock2_8126404_battle_drawChipSlotStripsTick_8126114(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(bg_drawTileStripTileBlock2_8126404);
    return (call_bg_drawTileStripTileBlock2_8126404_result_battle_drawChipSlotStripsTick_8126114){ R3 };
}

void draw_chip_slot_strips(SubMenu *slot) {
    u32 state = slot->SpawnState;
    if (state == 0)
        return;

    /* State 0x1D displays the row number before the chip name. */
    bool show_number = state == 0x1D;
    if (show_number) {
        call_battle_drawBcdRowNumbers_81261FC(slot->Unk_40, A_byte_2017A00);

        u32 number_x = slot->FrameTimer - 0x4D + 1;
        call_bg_drawTileStrip3Wide_battle_drawChipSlotStripsTick_8126114(number_x, 4, A_byte_2017A00, 7);
    }

    call_submenu_drawChipNameTiles_battle_drawChipSlotStripsTick_8126114(slot->Unk_40, dword_201FC20,
                                   A_byte_2017A00, 0xA, 0xB, 0x71);

    u32 name_x = slot->FrameTimer - (show_number ? 0x47 : 0x4B);
    call_bg_drawTileStripTileBlock2_8126404_battle_drawChipSlotStripsTick_8126114(name_x, 4, A_byte_2017A00, 0xE, (uintptr_t)slot);
}

Next battle_drawChipSlotStripsTick_8126114(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    draw_chip_slot_strips(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipSlotStripsAltTick_8126184 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_battle_drawBcdRowNumbers_81261FC_result_battle_drawChipSlotStripsAltTick_8126184;
/* register form: generated wrapper: battle_drawBcdRowNumbers_81261FC has no typed C interface yet */
static inline call_battle_drawBcdRowNumbers_81261FC_result_battle_drawChipSlotStripsAltTick_8126184 call_battle_drawBcdRowNumbers_81261FC_battle_drawChipSlotStripsAltTick_8126184(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_drawBcdRowNumbers_81261FC);
    return (call_battle_drawBcdRowNumbers_81261FC_result_battle_drawChipSlotStripsAltTick_8126184){ R7 };
}

typedef struct { u32 r7; } call_bg_drawTileStrip3Wide_result_battle_drawChipSlotStripsAltTick_8126184;
/* register form: generated wrapper: bg_drawTileStrip3Wide has no typed C interface yet */
static inline call_bg_drawTileStrip3Wide_result_battle_drawChipSlotStripsAltTick_8126184 call_bg_drawTileStrip3Wide_battle_drawChipSlotStripsAltTick_8126184(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(bg_drawTileStrip3Wide);
    return (call_bg_drawTileStrip3Wide_result_battle_drawChipSlotStripsAltTick_8126184){ R7 };
}

typedef struct { u32 r7, r8, r9; } call_submenu_drawChipNameTiles_result_battle_drawChipSlotStripsAltTick_8126184;
/* register form: generated wrapper: submenu_drawChipNameTiles has no typed C interface yet */
static inline call_submenu_drawChipNameTiles_result_battle_drawChipSlotStripsAltTick_8126184 call_submenu_drawChipNameTiles_battle_drawChipSlotStripsAltTick_8126184(u32 r0, Rec_dword_201FC20 *r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = (u32)(uintptr_t)r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(submenu_drawChipNameTiles);
    return (call_submenu_drawChipNameTiles_result_battle_drawChipSlotStripsAltTick_8126184){ R7, R8, R9 };
}

typedef struct { u32 r3; } call_bg_drawTileStripTileBlock2_8126404_result_battle_drawChipSlotStripsAltTick_8126184;
/* register form: generated wrapper: bg_drawTileStripTileBlock2_8126404 has no typed C interface yet */
static inline call_bg_drawTileStripTileBlock2_8126404_result_battle_drawChipSlotStripsAltTick_8126184 call_bg_drawTileStripTileBlock2_8126404_battle_drawChipSlotStripsAltTick_8126184(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(bg_drawTileStripTileBlock2_8126404);
    return (call_bg_drawTileStripTileBlock2_8126404_result_battle_drawChipSlotStripsAltTick_8126184){ R3 };
}

static void draw_chip_slot_strips_alt_tick(SubMenu *slot) {
    u32 tick = slot->SpawnState;
    if (tick == 0)
        return;

    /* On tick 29, draw the row number before the chip name. */
    bool showNumber = tick == 0x1D;
    if (showNumber) {
        call_battle_drawBcdRowNumbers_81261FC_battle_drawChipSlotStripsAltTick_8126184(slot->Unk_40, A_byte_2017A00);
        call_bg_drawTileStrip3Wide_battle_drawChipSlotStripsAltTick_8126184(slot->FrameTimer - 0x5E, 4,
                                   A_byte_2017A00, 7);
    }

    call_submenu_drawChipNameTiles_battle_drawChipSlotStripsAltTick_8126184(slot->Unk_40, dword_201FC20,
                                   A_byte_2017A00, 0xA, 0xB, 0x71);

    /* Leave room for the number when it is visible. */
    u32 nameX = slot->FrameTimer - (showNumber ? 0x59 : 0x5D);
    call_bg_drawTileStripTileBlock2_8126404_battle_drawChipSlotStripsAltTick_8126184(nameX, 4, A_byte_2017A00, 0xE, (uintptr_t)slot);
}

Next battle_drawChipSlotStripsAltTick_8126184(void) {
    u32 saved4 = R4, saved5 = R5, saved7 = R7;
    draw_chip_slot_strips_alt_tick(G(SubMenu, R5));
    R4 = saved4;
    R5 = saved5;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_drawBcdRowNumbers_81261FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyHalfwords calls its typed function copy_halfwords_CopyHalfwords directly (C values, no guest registers) */
static inline void call_CopyHalfwords_sub_81261FC(u32 src, u32 dest, u32 size) {
    copy_halfwords_CopyHalfwords(src, dest, size);
}

typedef struct { u32 r0, r4, r7; } call_memory_bcdConvert_result;
/* register form: generated wrapper: memory_bcdConvert has no typed C interface yet */
static inline call_memory_bcdConvert_result call_memory_bcdConvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcdConvert);
    return (call_memory_bcdConvert_result){ R0, R4, R7 };
}

/* battle_drawBcdRowNumbers_81261FC: 081261FC-0812625C THUMB, bn6f asm33.s:6357 */

/* Copies the 0x54-halfword tile table to dest, then draws seven rows. Row i shows
 * the BCD form of start_value + i + 1 as three digits, with leading zeros blanked.
 * Each digit writes a tile at dest and the next tile 6 bytes further on, then dest
 * advances 2 bytes per digit. A row ends 6 bytes past its last digit, so rows are
 * 12 bytes apart. memory_bcdConvert returns r4 and r7 unchanged, so tile_base and
 * dest stay in locals. The original pops the caller's r7 back on return, so this
 * function hands saved_r7 back unchanged. */
static SubMenu *draw_bcd_rows(u32 start_value, u32 dest, SubMenu *saved_r7) {
    const u32 tile_base = 0xA202;

    call_CopyHalfwords_sub_81261FC(A_byte_8124950, dest, 0x54);

    for (u32 row = 0; row < 7; row++) {
        call_memory_bcdConvert_result bcd = call_memory_bcdConvert(start_value + row + 1);
        bool started = 0;   /* set once the first nonzero digit is seen */

        /* Digits from high to low: bits 8-11, 4-7, 0-3. */
        for (s32 shift = 8; shift >= 0; shift -= 4) {
            u32 digit = (bcd.r0 >> shift) & 0xF;

            /* Blank leading zeros; the last digit of an all-zero row is blank too. */
            if (started || digit != 0) {
                started = 1;
                ST16(dest, tile_base + digit * 2);
                ST16(dest + 6, tile_base + digit * 2 + 1);
            }
            dest += 2;
        }
        dest += 6;
    }

    return saved_r7;
}

/* battle_drawBcdRowNumbers_81261FC(r0 = start value, r1 = destination) -> r7 (unchanged) */
Next battle_drawBcdRowNumbers_81261FC(void) {
    R7 = (u32)(uintptr_t)draw_bcd_rows(R0, R1, G(SubMenu, R7));
    RETURN_TO_CALLER();
}

/* ── bg_drawTileStrip3Wide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_bg_drawTileStrip3Wide(u32 start_x, u32 start_y, u32 tile_block, u32 tile_ids, u32 width_tiles, u32 byte_count) {
    R0 = start_x;
    R1 = start_y;
    R2 = tile_block;
    R3 = tile_ids;
    R4 = width_tiles;
    R5 = byte_count;
    GUEST_CALL(CopyBackgroundTiles);
}

enum {
    STRIP_TILE_BLOCK = 2,   /* 32x32 BG tile block the strip is copied into */
    STRIP_WIDTH_TILES = 3,  /* strip width in tiles */
};

/* bg_drawTileStrip3Wide: 0812625C-0812626C THUMB, bn6f asm33.s:6417
 * Copies a 3-tile-wide strip of tile ids into 32x32 tile block 2 at (start_x, start_y).
 * The count argument is in tiles and is doubled to a byte size, since each
 * tile id is a u16. */
static void draw_tile_strip_3_wide(u32 start_x, u32 start_y, u32 tile_ids, u32 count) {
    u32 strip_bytes = count << 1;
    call_CopyBackgroundTiles_bg_drawTileStrip3Wide(start_x, start_y, STRIP_TILE_BLOCK, tile_ids, STRIP_WIDTH_TILES, strip_bytes);
}

/* bg_drawTileStrip3Wide(r0 = start_x, r1 = start_y, r2 = tile_ids, r3 = count) -> r7 preserved.
 * register form: the generated wrapper leaves r4 and r5 set to its own arguments,
 * but the original restores the caller's r4 and r5 from its stack frame, so they
 * are saved here and written back after the call. */
Next bg_drawTileStrip3Wide(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    draw_tile_strip_3_wide(R0, R1, R2, R3);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_drawChipNameTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Encryption80070eResult encryption_80070e6_compare(u32 index, Toolkit *base_r10);
/* generated wrapper: encryption_80070e6 calls its typed function encryption_80070e6_compare directly (C values, no guest registers) */
static inline bool call_encryption_80070e6(u32 index) {
    Encryption80070eResult result = encryption_80070e6_compare(index, &eToolkit);
    return result.flags == 0;
}

typedef struct { u32 r2; Rec_clear_tile_row_dest *r3; u32 r4, r5; } call_text_decodeCharTiles8_801263D0_81263D0_result;
/* register form: generated wrapper: text_decodeCharTiles8_801263D0_81263D0 has no typed C interface yet */
static inline call_text_decodeCharTiles8_801263D0_81263D0_result call_text_decodeCharTiles8_801263D0_81263D0(u32 r0, u32 r2, u32 r3, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R6 = r6;
    GUEST_CALL(text_decodeCharTiles8_801263D0_81263D0);
    return (call_text_decodeCharTiles8_801263D0_81263D0_result){ R2, G(Rec_clear_tile_row_dest, R3), R4, R5 };
}

/* Value passed to the glyph decoder in r6: colour bank in bits 12+, plus 0x200 */
#define CHIP_NAME_STYLE_BASE 0x200

/* Chip list entries are 4 bytes: u16 chip id, then a u8 that selects the style */
#define CHIP_ENTRY_SIZE  4
#define CHIP_ENTRY_STATE 2

/* Index of the placeholder name in the fallback text table (off_81263C4) */
#define PLACEHOLDER_NAME_ID 4

/* Zero 16 bytes of tile data */
static void clear_tile_row(Rec_clear_tile_row_dest *dest) {
    dest->unk_00 = 0;
    dest->unk_04 = 0;
    dest->unk_08 = 0;
    dest->unk_0C = 0;
}

/* A chip id failed the check: flag it in the submenu state and wipe some of its fields */
static void reset_submenu_on_bad_chip(Toolkit *toolkit) {
    SubMenu *submenu = toolkit->SubmenuPtr;

    submenu->TileFlags = submenu->TileFlags | 1;

    submenu->SpriteSource = 0;
    submenu->PendingOperation = 0;
    submenu->HistoryCursor = 0;
    submenu->AltFlag = 0;
    submenu->SpawnState = 0;

    submenu->TileAttr12 = 0;
    submenu->SavedIndex = 0;
    submenu->CursorBPrev = 0;
    submenu->PageScroll = 0;
    submenu->TileIndexHigh = 0;
}

/* Draw the names of a run of chips in a submenu list as 8-pixel text tiles.
 * layout: low 4 bits = leave empty entries blank, the rest = number of rows. */
static void draw_chip_name_tiles(u32 first_index, u32 chip_list, u32 tiles,
                                 u32 normal_color, u32 alt_color, u32 layout,
                                 Toolkit *toolkit) {
    s32 row_count = layout >> 4;
    u32 blank_empty_rows = layout & 0xF;
    u32 normal_style = (normal_color << 12) | CHIP_NAME_STYLE_BASE;
    u32 alt_style = (alt_color << 12) | CHIP_NAME_STYLE_BASE;

    u32 entry = chip_list + first_index * CHIP_ENTRY_SIZE;
    u32 upper_tiles = tiles;
    u32 lower_tiles = tiles + 0x10;
    s32 row = 0;

    do {
        u32 style = normal_style;
        const u32 *name_table = TextScriptChipNamesPtrs;
        u32 name_id = LD16(entry);

        if (name_id == 0 && blank_empty_rows != 0) {
            clear_tile_row(G(Rec_clear_tile_row_dest, upper_tiles));
            clear_tile_row(G(Rec_clear_tile_row_dest, lower_tiles));
            upper_tiles += 0x10;
            lower_tiles += 0x10;
        } else {
            bool use_placeholder = true;

            if (name_id != 0) {
                /* Z clear means the chip id did not pass the check */
                if (!call_encryption_80070e6(name_id)) {
                    reset_submenu_on_bad_chip(toolkit);
                } else {
                    use_placeholder = false;
                    if (LD8(entry + CHIP_ENTRY_STATE) > 1)
                        style = alt_style;
                }
            }
            if (use_placeholder) {
                name_table = off_81263C4;
                name_id = PLACEHOLDER_NAME_ID;
            }

            /* The high byte picks a text archive, the low byte a string in it */
            u16 *archive = G(u16, name_table[(name_id >> 8)]);
            u32 name = (u32)(uintptr_t)archive + (u32)archive[(name_id & 0xFF)];

            /* The decoder returns the advanced tile pointers */
            call_text_decodeCharTiles8_801263D0_81263D0_result decoded =
                call_text_decodeCharTiles8_801263D0_81263D0(name, upper_tiles, lower_tiles, style);
            upper_tiles = decoded.r2;
            lower_tiles = (u32)(uintptr_t)decoded.r3;
        }

        entry += CHIP_ENTRY_SIZE;
        upper_tiles += 0x10;
        lower_tiles += 0x10;
        row++;
    } while (row < row_count);
}

/* submenu_drawChipNameTiles(r0 = first index, r1 = chip list, r2 = tile buffer,
 *                           r3 = colour, r4 = alternate colour, r5 = layout, r10 = toolkit)
 * r4-r6 are preserved for the caller, but the callees change them, so restore them. */
Next submenu_drawChipNameTiles(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    draw_chip_name_tiles(R0, R1, R2, R3, R4, R5, G(Toolkit, R10));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── text_renderChipNameEntries ── */
/*
 * text_renderChipNameEntries: Renders up to 5 chip-name strings from a list of chip-code entries into tilemap
 * buffers, zero-filling empty slots.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08126334-081263D0 THUMB, bn6f asm33.s:6639). Contract: inputs r0 r1 r2 r3 r4 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is text_renderChipNameEntries_typed) */
static Next L_text_renderChipNameEntries(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; R8 = r8; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r8 = R8; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR;
    /* 08126334: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08126336: mov r7, r8 */
    r7 = r8;
    /* 08126338: push {r7} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r7);
    }
    /* 0812633A: mov r8, r5 */
    r8 = r5;
    /* 0812633C: ldr r6, off_81263CC // =0x200 */
    r6 = 0x200;
    /* 0812633E: lsl r3, r3, #0xc */
    r3 = (r3 << 12);
    /* 08126340: lsl r4, r4, #0xc */
    r4 = (r4 << 12);
    /* 08126342: orr r3, r6 */
    r3 = r3 | r6;
    /* 08126344: orr r4, r6 */
    r4 = r4 | r6;
    /* 08126346: sub sp, sp, #8 */
    SP = SP - 8;
    /* 08126348: str r3, [sp] */
    ST32(SP, r3);
    /* 0812634A: str r4, [sp,#4] */
    ST32(SP + 4, r4);
    /* 0812634C: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0812634E: add r5, r0, r1 */
    r5 = r0 + r1;
    /* 08126350: mov r3, #0x10 */
    r3 = 0x10;
    /* 08126352: add r3, r3, r2 */
    r3 = r3 + r2;
    /* 08126354: mov r4, #0 */
    r4 = 0;
L_08126356:;
    /* 08126356: ldr r6, [sp] */
    r6 = LD32(SP);
    /* 08126358: ldr r0, TextScriptChipNamesPtrs_p // =TextScriptChipNamesPtrs */
    r0 = A_TextScriptChipNamesPtrs;
    /* 0812635A: ldrh r1, [r5] */
    r1 = LD16(r5);
    /* 0812635C: tst r1, r1 */
    if ((r1 & r1) != 0) goto L_0812636C;
    /* 0812635E: bne loc_812636C */
    /* 08126360: mov r7, r8 */
    r7 = r8;
    /* 08126362: tst r7, r7 */
    if ((r7 & r7) != 0) goto L_0812638A;
    /* 08126364: bne loc_812638A */
    /* 08126366: ldr r0, off_81263C0 // =off_81263C4 */
    r0 = A_off_81263C4;
    /* 08126368: mov r1, #4 */
    r1 = 4;
    /* 0812636A: b loc_8126374 */
    goto L_08126374;
L_0812636C:;
    /* 0812636C: ldrb r7, [r5,#2] */
    r7 = LD8(r5 + 2);
    /* 0812636E: cmp r7, #1 */
    if ((s32)r7 <= (s32)1) goto L_08126374;
    /* 08126370: ble loc_8126374 */
    /* 08126372: ldr r6, [sp,#4] */
    r6 = LD32(SP + 4);
L_08126374:;
    /* 08126374: lsr r7, r1, #8 */
    r7 = (r1 >> 8);
    /* 08126376: lsl r7, r7, #2 */
    r7 = (r7 << 2);
    /* 08126378: ldr r0, [r0,r7] */
    r0 = LD32(r0 + r7);
    /* 0812637A: lsl r1, r1, #0x18 */
    r1 = (r1 << 24);
    /* 0812637C: lsr r1, r1, #0x18 */
    r1 = (r1 >> 24);
    /* 0812637E: lsl r1, r1, #1 */
    r1 = (r1 << 1);
    /* 08126380: ldrh r1, [r0,r1] */
    r1 = LD16(r0 + r1);
    /* 08126382: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08126384: bl text_decodeCharTiles8_801263D0_81263D0 */
    { R0 = r0; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; SYNC_SNAP(R8) LR = (u32)0x8126388 | 1u; CALL_LEAF(text_decodeCharTiles8_801263D0_81263D0, 0x8126388); SYNC_CHECK(0x8126388, R8); r2 = R2; r3 = R3; lr = LR; RET_ASSERT(0x8126388); }
    /* 08126388: b loc_81263A0 */
    goto L_081263A0;
L_0812638A:;
    /* 0812638A: mov r1, #0 */
    r1 = 0;
    /* 0812638C: str r1, [r2] */
    ST32(r2, r1);
    /* 0812638E: str r1, [r2,#4] */
    ST32(r2 + 4, r1);
    /* 08126390: str r1, [r2,#8] */
    ST32(r2 + 8, r1);
    /* 08126392: str r1, [r2,#0xc] */
    ST32(r2 + 0xC, r1);
    /* 08126394: str r1, [r3] */
    ST32(r3, r1);
    /* 08126396: str r1, [r3,#4] */
    ST32(r3 + 4, r1);
    /* 08126398: str r1, [r3,#8] */
    ST32(r3 + 8, r1);
    /* 0812639A: str r1, [r3,#0xc] */
    ST32(r3 + 0xC, r1);
    /* 0812639C: add r2, #0x10 */
    r2 = r2 + 0x10;
    /* 0812639E: add r3, #0x10 */
    r3 = r3 + 0x10;
L_081263A0:;
    /* 081263A0: add r5, #4 */
    r5 = r5 + 4;
    /* 081263A2: add r2, #0x10 */
    r2 = r2 + 0x10;
    /* 081263A4: add r3, #0x10 */
    r3 = r3 + 0x10;
    /* 081263A6: add r4, #1 */
    r4 = r4 + 1;
    /* 081263A8: cmp r4, #5 */
    if ((s32)r4 < (s32)5) goto L_08126356;
    /* 081263AA: blt loc_8126356 */
    /* 081263AC: add sp, sp, #8 */
    SP = SP + 8;
    /* 081263AE: pop {r7} */
    { u32 a = SP;
      r7 = LD32(a);
      SP = a + 4;
    }
    /* 081263B0: mov r8, r7 */
    r8 = r7;
    /* 081263B2: pop {r4-r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      r6 = LD32(a + 8);
      r7 = LD32(a + 12);
      u32 t = LD32(a + 16);
      SP = a + 20;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r5, and LR is kept as GUEST_CALL keeps it
 */
static void text_renderChipNameEntries_typed(u32 a0, u32 array, u32 dest_tilemap_buffer, u32 a3, u32 decoder_words,
                                             u32 zero_fill_flag) {
    R0 = a0;
    R1 = array;
    R2 = dest_tilemap_buffer;
    R3 = a3;
    R4 = decoder_words;
    R5 = zero_fill_flag;
    u32 return_address = LR;
    run(L_text_renderChipNameEntries);
    LR = return_address;
}

/*
 * text_renderChipNameEntries(r0 = a0, r1 = array, r2 = dest_tilemap_buffer, r3 = a3, r4 = decoder_words, r5 =
 * zero_fill_flag) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next text_renderChipNameEntries(void) {
    text_renderChipNameEntries_typed(R0, R1, R2, R3, R4, R5);
    return DONE;
}
