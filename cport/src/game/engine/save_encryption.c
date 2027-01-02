/*
 * engine/save_encryption.c
 * The toolkit pointers, the encryption of save values in memory, and the checks against changed cards and money.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── SetPrimaryToolkitPointers ── */
/* CopyWords helper — the game's word-copy routine has no typed C interface yet. */
/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void copy_words_SetPrimaryToolkitPointers(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(CopyWords);
}

/* Bytes copied: ToolkitPointersEnd - ToolkitPointers (15 pointer entries). */
#define TOOLKIT_POINTERS_SIZE_SetPrimaryToolkitPointers 0x3C

/* Copy the primary toolkit pointer table (joypad, render info, camera, battle
 * state, chatbox, ...) from ROM into eToolkit.  This re-points every global
 * the toolkit uses at the start of the game's boot sequence.
 *
 * Returns the value the original leaves in r0: it pops its saved LR back off
 * the stack into r0 and returns through it, so r0 ends up holding this
 * function's own return address.  r1/r2 and the nz/c flags are simply left as
 * CopyWords left them. */
u32 set_primary_toolkit_pointers(u32 saved_return_address) {
    copy_words_SetPrimaryToolkitPointers(A_ToolkitPointers, A_eToolkit,
                                         TOOLKIT_POINTERS_SIZE_SetPrimaryToolkitPointers);
    return saved_return_address;
}

/* SetPrimaryToolkitPointers() -> ()
 * Also leaves r10 pointing at eToolkit; callers rely on that as the frame
 * pointer base for all toolkit globals.  LR is passed in because the original
 * hands it back in r0. */
Next SetPrimaryToolkitPointers(void) {
    R0 = set_primary_toolkit_pointers(LR);
    R10 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── SetPrimaryToolkitPointersWrapper ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 unused_result_a; /* second word the callee leaves in the result registers */
    u32 unused_result_b; /* third word the callee leaves in the result registers */
    u32 toolkit_base;    /* eToolkit base the callee sets for the toolkit code */
} call_SetPrimaryToolkitPointers_result;
/* register form: generated wrapper: SetPrimaryToolkitPointers has no typed C interface yet */
static inline call_SetPrimaryToolkitPointers_result call_SetPrimaryToolkitPointers(void) {
    GUEST_CALL(SetPrimaryToolkitPointers);
    return (call_SetPrimaryToolkitPointers_result){R2, R3, R10};
}

/* Calls SetPrimaryToolkitPointers and passes back the toolkit base it sets.
 * The original wrapper only forwards the call and returns to the saved caller. */
u32 set_primary_toolkit_pointers_SetPrimaryToolkitPointersWrapper(void) {
    return call_SetPrimaryToolkitPointers().toolkit_base;
}

/* SetPrimaryToolkitPointersWrapper: 08006C18, bn6f asm00_1.s:7981
 * inputs: lr; outputs: r10; preserved: r3 */
Next SetPrimaryToolkitPointersWrapper(void) {
    R10 = set_primary_toolkit_pointers_SetPrimaryToolkitPointersWrapper();
    RETURN_TO_CALLER();
}

/* ── RandomizeExtraToolkitPointers ── */
/* Layout constants from the disassembly. */
#define TOOLKIT_POINTERS_SIZE_RandomizeExtraToolkitPointers 0x3C   /* ToolkitPointersEnd - ToolkitPointers */
#define TOOLKIT_EXTRA_MEM_SIZE                              0x35BC /* ToolkitExtraPtrsMemorySize */

/* The original compares the byte counter after adding one word, so the last pass
 * runs at byte 0x54 and the counter is left at 0x58 when the loop exits. */
#define EXTRA_PTR_LOOP_BOUND 0x58 /* ToolkitExtraPtrsOffsetsEnd - ToolkitExtraPtrsOffsets + 4 */

enum {
    /* One more slot than the offsets table has entries: the last offset is the
     * ROM word that follows the table. */
    EXTRA_PTR_SLOTS = EXTRA_PTR_LOOP_BOUND / sizeof(u32)
};

/* The toolkit's pointer table, layout as this function uses it: the extra
 * pointer slots follow the main toolkit pointers. */
typedef struct {
    u8 pad_00[TOOLKIT_POINTERS_SIZE_RandomizeExtraToolkitPointers];
    u32 ExtraPtrs[EXTRA_PTR_SLOTS];
} ToolkitExtraPtrSlots;

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_get_rng_RandomizeExtraToolkitPointers(void) {
    return advance_rng_GetRNG().result;
}

u32 copy_words_copyWords_80014EC(const u32 *src, u32 *dst, u32 size, bool dst_above_src);
/* generated wrapper: copyWords_80014EC calls its typed function copy_words_copyWords_80014EC directly (C values, no guest registers) */
static inline void call_copy_words_RandomizeExtraToolkitPointers(u32 *src, u32 *dest, u32 size) {
    copy_words_copyWords_80014EC(src, dest, size, src < dest);
}

/* Refill the extra toolkit pointer slots at the end of the ToolkitPointers
 * table and return the address of the memory block they point into.
 * The "randomization" is disabled: both the old stored offset and the freshly
 * drawn RNG offset are ANDed with 0, so the offset saved to
 * eUnusedExtraToolkitPtrsOffset is always 0 and the block copy is a self-copy
 * of eGameState. GetRNG still runs, so the RNG state advances exactly as in
 * the original. */
u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void) {
    u32 new_offset = call_get_rng_RandomizeExtraToolkitPointers() & 0u; /* drawn offset, masked to zero */
    u32 old_offset = eUnusedExtraToolkitPtrsOffset.unk_00 & 0u;         /* read, then masked to zero */

    eUnusedExtraToolkitPtrsOffset.unk_00 = new_offset;

    call_copy_words_RandomizeExtraToolkitPointers(
        &eToolkitExtraPtrsMemory[old_offset / sizeof(*eToolkitExtraPtrsMemory)],
        &eToolkitExtraPtrsMemory[new_offset / sizeof(*eToolkitExtraPtrsMemory)], TOOLKIT_EXTRA_MEM_SIZE);

    ToolkitExtraPtrSlots *toolkit_slots = (ToolkitExtraPtrSlots *)&eToolkit;
    u32 block_base = A_eToolkitExtraPtrsMemory + eUnusedExtraToolkitPtrsOffset.unk_00;

    for (u32 slot = 0; slot < EXTRA_PTR_SLOTS; slot++) {
        toolkit_slots->ExtraPtrs[slot] = block_base + ToolkitExtraPtrsOffsets[slot];
    }

    return block_base;
}

/* RandomizeExtraToolkitPointers: rewrites the extra toolkit pointers after a game-state reload. The
 * loop counter and the offsets table address are also left behind. */
Next RandomizeExtraToolkitPointers(void) {
    R2 = randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
    RETURN_TO_CALLER();
}

/* ── SetExtraToolkitPointers ── */
enum {
    /* Toolkit words filled, from GameStatePtr through UnusedGarbage. This is one more
     * than the offset table holds: the game also reads the word that follows it. */
    TOOLKIT_EXTRA_PTR_COUNT = 22
};

/* Start of the extra toolkit memory. The game reads the stored extra offset and then
 * masks it to nothing, so the base is always the start of the memory block. */
static u32 extra_toolkit_memory_base(void) {
    u32 unused_offset = eUnusedExtraToolkitPtrsOffset.unk_00;
    return A_eToolkitExtraPtrsMemory + (unused_offset & 0);
}

/* Point each of the toolkit's extra pointers, starting at GameStatePtr, at its own
 * place in the extra toolkit memory. */
void set_extra_toolkit_pointers(void) {
    u32 base = extra_toolkit_memory_base();
    u32 *pointer_slots = (u32 *)&eToolkit.GameStatePtr;
    s32 i;

    for (i = 0; i < TOOLKIT_EXTRA_PTR_COUNT; i++) {
        pointer_slots[i] = ToolkitExtraPtrsOffsets[i] + base;
    }
}

Next SetExtraToolkitPointers(void) {
    set_extra_toolkit_pointers();
    RETURN_TO_CALLER();
}

/* ── encryption_initAll_8006d00 ── */
/* ── helpers for external game functions ── */

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_get_rng(void) {
    return advance_rng_GetRNG().result;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_encryption_initAll_8006d00(u32 addr, u32 num_bytes) {
    zero_fill_by_word(addr, num_bytes);
}

void update_zenny_checksum_encryption_zenny_8006f54(void);
/* generated wrapper: encryption_zenny_8006f54 calls its typed function update_zenny_checksum_encryption_zenny_8006f54 directly (C values, no guest registers) */
static inline void call_init_zenny_encryption(void) {
    update_zenny_checksum_encryption_zenny_8006f54();
}

void encryption_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fac calls its typed function encryption_bugfrags directly (C values, no guest registers) */
static inline void call_init_bugfrags_encryption(void) {
    encryption_bugfrags();
}

void init_mod_cards_anticheat(void);
/* generated wrapper: anticheat_modCardsInit_8007036 calls its typed function init_mod_cards_anticheat directly (C values, no guest registers) */
static inline void call_init_modcards_anticheat(void) {
    init_mod_cards_anticheat();
}

/* ── internal helpers ── */

enum {
    EXTRA_TOOLKIT_PTRS_SIZE = 0x80, /* bytes of the extra toolkit pointer area */
    LARGE_KEY_TABLE_SIZE = 0x200,
    SMALL_KEY_TABLE_SIZE = 4,
    FIRST_KEY_TABLE_XOR = 0x6F,
    SECOND_KEY_TABLE_XOR = 0x81,
    SMALL_KEY_TABLE_XOR = 0xFE,
    ZENNY_KEY_XOR = 0x802412C,
    BUGFRAG_KEY_XOR = 0x803ED90
};

/* Fill a key table with non-zero random bytes (XOR-keyed) and store the bitwise
 * complement of each in its mirror buffer.  A byte is rerolled until it is
 * non-zero.  Runs from the last entry down to the first to match RNG call order. */
static void fill_encryption_bytes(u8 *mirror, u8 *target, u32 count, u32 xor_key) {
    for (u32 i = count; i-- > 0;) {
        u32 val;
        do {
            val = (call_get_rng() & 0xFF) ^ xor_key;
        } while (val == 0);
        target[i] = val;
        mirror[i] = ~val;
    }
}

/* Produce a non-zero XOR encryption key from 20 random bits. */
static u32 make_encryption_key(u32 xor_const) {
    u32 val;
    do {
        val = ((call_get_rng() << 12) >> 12) ^ xor_const;
    } while (val == 0);
    return val;
}

/* ── main logic ── */

/* Initialize all encryption subsystems:
 *   - zero and seed the extra toolkit pointer area
 *   - fill three key tables with keyed random data mirrored into toolkit buffers
 *   - derive the Zenny and BugFrag obfuscation keys, then run their inits
 *   - run the mod-card anti-cheat initialization */
void encryption_init_all(void) {
    Rec_eUnusedExtraToolkitPtrsOffset *ptrs_addr = &eUnusedExtraToolkitPtrsOffset;

    /* Clear the extra-block pointer table and seed the RNG slot. */
    call_zero_fill_by_word_encryption_initAll_8006d00((uintptr_t)ptrs_addr, EXTRA_TOOLKIT_PTRS_SIZE);
    ptrs_addr->unk_00 = 0;
    ptrs_addr->unk_04 = call_get_rng();

    /* The two large key tables. */
    fill_encryption_bytes(eToolkit.Unk2004a8c_Ptr, byte_20004E0, LARGE_KEY_TABLE_SIZE, FIRST_KEY_TABLE_XOR);
    fill_encryption_bytes(eToolkit.Unk2004c20_Ptr, byte_20008A0, LARGE_KEY_TABLE_SIZE, SECOND_KEY_TABLE_XOR);

    /* The small key table. */
    fill_encryption_bytes(eToolkit.Unk2004e24_Ptr, byte_2001600, SMALL_KEY_TABLE_SIZE, SMALL_KEY_TABLE_XOR);

    /* Zenny obfuscation key → initialize Zenny encryption state. */
    dword_2000060 = make_encryption_key(ZENNY_KEY_XOR);
    call_init_zenny_encryption();

    /* BugFrag obfuscation key → initialize BugFrag encryption state. */
    dword_20018B8 = make_encryption_key(BUGFRAG_KEY_XOR);
    call_init_bugfrags_encryption();

    /* Mod-card anti-cheat tables. */
    call_init_modcards_anticheat();
}

/* ── thin adapter ── */

/* encryption_initAll_8006d00: takes no arguments and returns nothing. */
Next encryption_initAll_8006d00(void) {
    encryption_init_all();
    RETURN_TO_CALLER();
}

/* ── gameState_GetUnk74_8006DEC ── */
/* gameState_GetUnk74_8006DEC: 08006DEC-08006DF6 THUMB, bn6f asm00_1.s:8268
 *
 * Returns the anti-tamper flags of the current game state.
 * The original saves and restores the callee-saved registers with push/pop,
 * so the adapter leaves them alone. */

/* Follows the toolkit's game state pointer and reads its anti-tamper flags. */
u32 read_anti_tamper_flags(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    return game_state->AntiTamperFlags;
}

/* gameState_GetUnk74_8006DEC(toolkit = A_eToolkit) -> anti-tamper flags */
Next gameState_GetUnk74_8006DEC(void) {
    R0 = read_anti_tamper_flags();
    RETURN_TO_CALLER();
}

/* ── encryption_xorBufferWithKey_8006df6 ── */
/* XOR every byte of a buffer, from the last byte down to the first, with the
 * low byte of the cipher key word. The key word is written back afterwards,
 * unchanged. The loop always runs once, so a length of 0 touches the byte just
 * before the buffer, as the original does. */
void encryption_xor_buffer(u8 *buffer, u32 length) {
    /* Cipher key word, kept in the unused extra toolkit pointers block. */
    u32 key = eUnusedExtraToolkitPtrsOffset.unk_04;
    /* Signed index: a length of 0 gives -1, the byte before the buffer. */
    s32 index = length - 1;

    for (;;) {
        buffer[index] ^= key;
        if (index < 1) {
            break;
        }
        index--;
    }

    eUnusedExtraToolkitPtrsOffset.unk_04 = key;
}

/* encryption_xorBufferWithKey_8006df6(r0 = buffer, r1 = length) -> no results, no flags */
Next encryption_xorBufferWithKey_8006df6(void) {
    encryption_xor_buffer(G(u8, R0), R1);
    RETURN_TO_CALLER();
}

/* ── encryption_save_memSetFlags_8006E0E ── */
/* Toggle every byte in [0, size) of the buffer at base with the key stored in
 * the toolkit pointer block (eUnusedExtraToolkitPtrsOffset + 4). Processes
 * indices size-1 down to 0; a size of 0 still processes one byte at index
 * 0xFFFFFFFF, as the original loop does. The key is written back unchanged. */
void xor_buffer_with_key(u8 *base, u32 size) {
    u32 key = eUnusedExtraToolkitPtrsOffset.unk_04;
    u32 index = size - 1;
    for (;;) {
        base[index] = base[index] ^ key;
        if ((s32)index < 1) {
            break;
        }
        index--;
    }
    eUnusedExtraToolkitPtrsOffset.unk_04 = key;
}

/* encryption_save_memSetFlags_8006E0E(r0 = buffer, r1 = size) -> nothing */
Next encryption_save_memSetFlags_8006E0E(void) {
    xor_buffer_with_key(G(u8, R0), R1);
    RETURN_TO_CALLER();
}

/* ── rollRngSeedIntoExtraToolkitPtrs_8006e26 ── */
RngStep advance_rng_GetRNG(void);

/* Draw from the primary RNG until the bitwise NOT of the draw is non-zero, then
 * store that inverted value as a random seed in the extra toolkit pointer slot. */
static void roll_rng_into_extra_toolkit_ptrs(void) {
    u32 seed;
    do {
        seed = ~advance_rng_GetRNG().result;
    } while (seed == 0);
    eUnusedExtraToolkitPtrsOffset.unk_04 = seed;
}

/* rollRngSeedIntoExtraToolkitPtrs_8006e26: 08006E26-08006E3C THUMB, bn6f asm00_1.s:8324 */
Next rollRngSeedIntoExtraToolkitPtrs_8006e26(void) {
    roll_rng_into_extra_toolkit_ptrs();
    RETURN_TO_CALLER();
}

/* ── encryption_copyByteXor6fToToolkitBuffer_8006e3c ── */
/* XOR key applied to each table byte before it is stored in the toolkit buffer. */
enum { TABLE_XOR_KEY = 0x6F };

/* Copy one byte of the table byte_20004E0 into the toolkit's scratch buffer at
 * offset `index`, XORed with TABLE_XOR_KEY. */
void copy_byte_xor6f_to_toolkit_buffer(u32 index) {
    u8 *toolkit_buffer = eToolkit.Unk2004a8c_Ptr;
    u8 table_byte = byte_20004E0[index];
    toolkit_buffer[index] = table_byte ^ TABLE_XOR_KEY;
}

/* Entry point: the byte index arrives in the first argument register. The toolkit
 * is fixed at A_eToolkit, so only the index is passed on. The other registers the
 * original preserves are left alone. */
Next encryption_copyByteXor6fToToolkitBuffer_8006e3c(void) {
    copy_byte_xor6f_to_toolkit_buffer(R0);
    RETURN_TO_CALLER();
}

/* ── encryption_navicustMaybe_8006e50 ── */
/* encryption_navicustMaybe_8006e50: compares a navicust table byte, decoded with
 * an XOR key, with the byte at the same index of a second table found through the
 * toolkit. The result is 0 for a match and 1 for a mismatch; callers only branch
 * on its N/Z flags (Z set on a match). */

enum { NAVICUST_BYTE_XOR_KEY = 0x6F };

u32 navicust_check_byte(u32 index) {
    u32 navicust_byte = byte_20004E0[index] ^ NAVICUST_BYTE_XOR_KEY;
    u8 *toolkit_table = eToolkit.Unk2004a8c_Ptr;
    u32 toolkit_byte = toolkit_table[index];

    return navicust_byte != toolkit_byte;
}

/* encryption_navicustMaybe_8006e50(index) -> N/Z from the comparison result */
Next encryption_navicustMaybe_8006e50(void) {
    u32 mismatch = navicust_check_byte(R0);
    SET_FLAGS_NZ(mismatch);
    RETURN_TO_CALLER();
}

/* ── encryption_applyPack_8006e70 ── */
/* Key byte XORed into each pack byte before it is written to the toolkit buffer. */
#define PACK_XOR_KEY 0x81

/* Re-encrypt one byte of the pack data: take the byte at the given index of the
 * table byte_20008A0, XOR it with PACK_XOR_KEY, and store it at the same index
 * of the pack buffer that the toolkit points to. */
void encryption_apply_pack_byte(u32 index) {

    u8 *buffer = eToolkit.Unk2004c20_Ptr;
    u8 table_byte = byte_20008A0[index];
    buffer[index] = table_byte ^ PACK_XOR_KEY;
}

/* encryption_applyPack_8006e70: takes the pack byte index; the adapter writes no outputs. */
Next encryption_applyPack_8006e70(void) {
    encryption_apply_pack_byte(R0);
    RETURN_TO_CALLER();
}

/* ── encryption_testPack_8006e84 ── */
/* encryption_testPack_8006e84: 08006E84-08006EA4 THUMB, bn6f asm00_1.s:8406.
 * Compares the byte at table[index] (xor 0x81) with the byte at the same index
 * in the pack buffer that the toolkit's Unk2004c20 pointer refers to.
 * Match: the index is returned unchanged and the flags come from the CMP (Z set).
 * Mismatch: 1 is returned and the flags come from MOVS #1 (Z clear).
 * The original's push/pop of the other saved registers is not reproduced. */

enum {
    PACK_BYTE_XOR_KEY = 0x81 /* obfuscation key of the checked copy of the pack bytes */
};

PackByteCheck check_pack_byte(u32 index) {
    PackByteCheck result;
    u8 *pack_ptr = eToolkit.Unk2004c20_Ptr;
    u32 expected = byte_20008A0[index] ^ PACK_BYTE_XOR_KEY;
    u32 stored = pack_ptr[index];

    if (expected == stored) {
        result.return_value = index; /* match: the index comes back unchanged */
        result.flag_result = 0;      /* CMP of equal values: Z set, N clear */
    } else {
        result.return_value = 1; /* mismatch: return 1 */
        result.flag_result = 1;  /* MOVS of 1: Z clear, N clear */
    }
    return result;
}

/* encryption_testPack_8006e84(index) -> flags NZ.
 * The other saved registers are restored by the original, so the adapter leaves them alone. */
Next encryption_testPack_8006e84(void) {
    PackByteCheck check = check_pack_byte(R0);
    SET_FLAGS_NZ(check.flag_result);
    RETURN_TO_CALLER();
}

/* ── pack_hasChipOfCode_8006EA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_encryption_testPack_8006e84_pack_hasChipOfCode_8006EA4(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return result.flag_result == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
ChipCodeLookup lookup_chip_code_entry(u32 chip_id, u32 search_code);

/* The game code a chip may carry: 0xFF stands for "any code". */
#define CHIP_CODE_ANY   0xFF
#define CHIP_CODE_SLOTS 4 /* ChipData starts with the chip's 4 possible codes */

/* Is the chip in the player's pack with the given code (or any code when
 * code == CHIP_CODE_ANY)? Returns 0 if it is, 1 if not, as the original does. */
u32 pack_has_chip_of_code(u32 chip, u32 code) {
    /* The pack failed its integrity check: treat the chip as missing. */
    if (!call_encryption_testPack_8006e84_pack_hasChipOfCode_8006EA4(chip)) {
        return 1;
    }

    if (code == CHIP_CODE_ANY) {
        return 0;
    }

    /* The chip must be able to come in this code at all. */
    ChipDataPtr chip_data = chip_data_ptr_getChip8021DA8(chip);
    const u8 *possible_codes = (const u8 *)chip_data.addr;
    bool code_valid = false;
    for (u32 slot = 0; slot < CHIP_CODE_SLOTS; slot++) {
        if (possible_codes[slot] == code) {
            code_valid = true;
            break;
        }
    }
    if (!code_valid) {
        return 1;
    }

    /* And the pack must hold at least one copy in that code. */
    ChipCodeLookup stock = lookup_chip_code_entry(chip, code);
    return *stock.entry_address != 0 ? 0 : 1;
}

/* pack_hasChipOfCode_8006EA4(r0 = chip, r1 = code) -> r0 / Z set when the chip is held
 * r1-r7 end as they were on entry. */
Next pack_hasChipOfCode_8006EA4(void) {
    u32 code = R1, held_r2 = R2, held_r3 = R3, held_r4 = R4, held_r5 = R5, held_r6 = R6, held_r7 = R7;
    R0 = pack_has_chip_of_code(R0, code);
    R1 = code, R2 = held_r2, R3 = held_r3;
    R4 = held_r4, R5 = held_r5, R6 = held_r6, R7 = held_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── validateChipCode_8006EE8 ── */
enum {
    CHIP_CODE_NONE = 0xFF, /* empty code marker, accepted for any chip that passes the pack test */
    CHIP_CODE_COUNT_validateChipCode_8006EE8 = 4 /* code bytes at the start of a chip data record */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_encryption_testPack_8006e84_validateChipCode_8006EE8(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return result.flag_result == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_validateChipCode_8006EE8(u32 which_chip) {
    return G(u8, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Returns 1 if the chip at this index can't use this code, 0 if it can.
 * The chip must pass the pack test; the code is then accepted when it is
 * the empty code marker or one of the chip's code bytes. */
u32 validate_chip_code(u32 chipIndex, u32 code) {
    /* Pack test failed: nothing to check against. */
    if (!call_encryption_testPack_8006e84_validateChipCode_8006EE8(chipIndex)) {
        return 1;
    }

    /* The empty code marker is always valid. */
    if (code == CHIP_CODE_NONE) {
        return 0;
    }

    /* A code matching any of the chip's code bytes is valid. */
    u8 *chipData = call_getChip8021DA8_validateChipCode_8006EE8(chipIndex);
    for (u32 offset = 0; offset < CHIP_CODE_COUNT_validateChipCode_8006EE8; offset++) {
        if (chipData[offset] == code) {
            return 0;
        }
    }
    return 1;
}

/* validateChipCode_8006EE8(r0 = chip index, r1 = code) -> r0 (0 valid, 1 invalid).
 * The original pops r1-r7 back to their entry values, so r1 and r2 are restored here. */
Next validateChipCode_8006EE8(void) {
    u32 code = R1;
    u32 entryR2 = R2;
    R0 = validate_chip_code(R0, code);
    /* register form: the callees may change r1 and r2; the original's pop restores
     * them to their entry values, which C cannot express through the wrappers. */
    R1 = code;
    R2 = entryR2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chip_isChipCodeAcceptable_8006F1E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Encryption80070eResult encryption_80070e6_compare(u32 index);
/* generated wrapper: encryption_80070e6 calls its typed function encryption_80070e6_compare directly (C values, no guest registers) */
static inline bool call_encryption_80070e6(u32 index) {
    Encryption80070eResult result = encryption_80070e6_compare(index);
    return result.flags == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_sub_8006F1E(u32 which_chip) {
    return G(u8, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

#define CHIP_CODE_COUNT           4    /* codes listed at the start of each ChipData entry */
#define CHIP_CODE_ANY_sub_8006F1E 0xFF /* code that is accepted for every chip */

/* Check a chip/code pair. Returns 0 if it is acceptable, 1 if it is rejected:
 * either encryption_80070e6 reports non-zero for the chip, or the code is not
 * one of the chip's listed codes. */
u32 is_chip_code_invalid(u32 chip_id, u32 code) {
    if (!call_encryption_80070e6(chip_id)) {
        return 1;
    }

    if (code == CHIP_CODE_ANY_sub_8006F1E) {
        return 0;
    }

    u8 *chip_data = call_getChip8021DA8_sub_8006F1E(chip_id);
    for (u32 i = 0; i < CHIP_CODE_COUNT; i++) {
        if (chip_data[i] == code) {
            return 0;
        }
    }
    return 1;
}

/* chip_isChipCodeAcceptable_8006F1E(r0 = chip id, r1 = chip code) -> Z set if the pair is acceptable */
Next chip_isChipCodeAcceptable_8006F1E(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r5 = R5; /* the callees overwrite these */
    R0 = is_chip_code_invalid(R0, R1);
    R1 = saved_r1;
    R2 = saved_r2;
    R5 = saved_r5;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── encryption_zenny_8006f54 ── */
/* encryption_zenny_8006f54: 08006F54-08006F78 THUMB, bn6f asm00_1.s:8540.
 * Refreshes the Zenny checksum mirror (when the anti-tamper bit 0 is clear),
 * then XORs the protected Zenny value with the key at dword_2000060 and stores
 * the result through the toolkit's output pointer. None of the caller's
 * values change here. */
void update_zenny_checksum_encryption_zenny_8006f54(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_zenny = game_state->ProtectedZenny;
    u32 anti_tamper_flags = game_state->AntiTamperFlags;

    /* Store the inverted Zenny as a mirror unless the anti-tamper flag bit is set. */
    if ((anti_tamper_flags & 1) == 0) {
        game_state->ZennyChecksumMirror = ~protected_zenny;
    }

    /* Encrypt the Zenny value with the global key and publish it. */
    u32 key = dword_2000060;
    u32 *encrypted_zenny = eToolkit.Unk2005028_Ptr;
    *encrypted_zenny = protected_zenny ^ key;
}

/* Thin adapter. No outputs are written, so the caller's values and flags are
 * left as they were. */
Next encryption_zenny_8006f54(void) {
    update_zenny_checksum_encryption_zenny_8006f54();
    RETURN_TO_CALLER();
}

/* ── encryption_zenny_8006f78 ── */
/* Anti-tamper check on the protected Zenny value. If the protected copy doesn't match
 * the inverted checksum mirror, set bit 0 of the anti-tamper flags. Then compare the
 * protected value, XORed with the key at dword_2000060, against the expected value
 * held by the toolkit. Returns 0 if they match, 1 if not. */
u32 check_zenny_encryption(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_zenny = game_state->ProtectedZenny;
    u32 checksum_mirror = game_state->ZennyChecksumMirror;

    if (protected_zenny != ~checksum_mirror) {
        game_state->AntiTamperFlags |= 1;
    }

    u32 key = dword_2000060;
    u32 decrypted_zenny = protected_zenny ^ key;
    u32 expected_zenny = *eToolkit.Unk2005028_Ptr;

    if (decrypted_zenny == expected_zenny) {
        return 0;
    }
    return 1;
}

/* encryption_zenny_8006f78 -> flags only.
 * The toolkit is always A_eToolkit. Only the flags leave this function: Z is set when
 * the values match, N is always clear. Returning 0 or 1 from the typed function gives
 * exactly those flags through SET_FLAGS_NZ. */
Next encryption_zenny_8006f78(void) {
    u32 mismatch = check_zenny_encryption();
    SET_FLAGS_NZ(mismatch);
    RETURN_TO_CALLER();
}

/* ── encryption_bugfrags_8006fac ── */
enum {
    /* Anti-tamper flag bit that suppresses refreshing the obfuscated bugfrags copy. */
    ANTI_TAMPER_KEEP_BUGFRAGS_COPY = 1 << 1
};

/* Re-encrypt the protected bugfrags counter into the toolkit's output slot.
 * Refreshes the obfuscated copy (~value) unless the anti-tamper flag that keeps it is set.
 * Then writes (protected bugfrags XOR the key at dword_20018B8) to the pointer
 * stored at the toolkit's output pointer field. */
void encryption_bugfrags(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_bugfrags = game_state->ProtectedBugfrags;
    u32 anti_tamper_flags = game_state->AntiTamperFlags;

    if ((anti_tamper_flags & ANTI_TAMPER_KEEP_BUGFRAGS_COPY) == 0) {
        game_state->ProtectedBugfragsObfuscated = ~protected_bugfrags;
    }

    u32 key = dword_20018B8;
    u32 *output_ptr = eToolkit.Unk2005030_Ptr;
    *output_ptr = protected_bugfrags ^ key;
}

/* Entry point: the toolkit is always eToolkit, and there are no arguments or results. */
Next encryption_bugfrags_8006fac(void) {
    encryption_bugfrags();
    RETURN_TO_CALLER();
}

/* ── encryption_bugfrags_8006fd0 ── */
/* Result of the bugfrag check. The adapter sets the flags from the final compare
 * (cmp_a vs cmp_b) and then the mismatch flag, so N/Z come from the mismatch and
 * C/V from the compare. */

enum {
    /* bit of the anti-tamper flags: the two stored bugfrag copies disagree */
    ANTI_TAMPER_BUGFRAG_COPY_MISMATCH = 2
};

/* Verifies the protected bugfrags against their obfuscated copy and the XOR key.
 * If the two stored copies disagree, the anti-tamper flag (bit 1) is set. */
BugfragCheck verify_protected_bugfrags(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 protected_frags = game_state->ProtectedBugfrags;
    u32 obfuscated = game_state->ProtectedBugfragsObfuscated;

    /* The protected copy must be the bitwise inverse of the obfuscated copy. */
    if (protected_frags != ~obfuscated) {
        game_state->AntiTamperFlags |= ANTI_TAMPER_BUGFRAG_COPY_MISMATCH;
    }

    /* Decode with the global key and compare against the toolkit's expected value. */
    u32 key = dword_20018B8;
    u32 decoded = protected_frags ^ key;
    u32 expected = *eToolkit.Unk2005030_Ptr;

    BugfragCheck check;
    check.decoded_frags = decoded;
    check.expected_frags = expected;
    check.mismatch = (decoded != expected) ? 1 : 0;
    return check;
}

/* encryption_bugfrags_8006fd0: the result is only in the flags; the low registers
 * are restored by the original's pop and so are left unchanged. */
Next encryption_bugfrags_8006fd0(void) {
    BugfragCheck check = verify_protected_bugfrags();
    SET_FLAGS_CMP(check.decoded_frags, check.expected_frags);
    SET_FLAGS_NZ(check.mismatch);
    RETURN_TO_CALLER();
}

/* ── anticheat_modCardsSet_8007004 ── */
/*
 * anticheat_modCardsSet_8007004: Writes one decoded byte into a card-related buffer. The byte is read from a
 * scrambled table (XOR 0x8D) at an index supplied by encryption_800708c.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08007004-0800701C
 * THUMB, bn6f asm00_1.s:8769). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is anticheat_modCardsSet_8007004_typed) */
static Next L_anticheat_modCardsSet_8007004(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08007004: push {r1-r7,lr} */
    {
        u32 a = SP - 32;
        SP = a;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        ST32(a + 12, r4);
        ST32(a + 16, r5);
        ST32(a + 20, r6);
        ST32(a + 24, r7);
        ST32(a + 28, lr);
    }
    /* 08007006: bl encryption_800708c */
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x800700A | 1u;
        CALL_LEAF(encryption_800708c, 0x800700A);
        SYNC_CHECK(0x800700A, R1, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800700A);
    }
    /* 0800700A: ldr r5, off_8007088 // =byte_2000670 */
    r5 = A_byte_2000670;
    /* 0800700C: mov r7, r10 */
    r7 = r10;
    /* 0800700E: mov r1, #0x8c */
    r1 = 0x8C;
    /* 08007010: ldr r7, [r7,r1] */
    r7 = LD32(r7 + r1);
    /* 08007012: ldrb r1, [r5,r0] */
    r1 = LD8(r5 + r0);
    /* 08007014: mov r2, #0x8d */
    r2 = 0x8D;
    /* 08007016: eor r1, r2 */
    r1 = r1 ^ r2;
    /* 08007018: strb r1, [r7,r0] */
    ST8(r7 + r0, r1);
    /* 0800701A: pop {r1-r7,pc} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r4 = LD32(a + 12);
        r5 = LD32(a + 16);
        r6 = LD32(a + 20);
        r7 = LD32(a + 24);
        u32 t = LD32(a + 28);
        SP = a + 32;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void anticheat_modCardsSet_8007004_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_anticheat_modCardsSet_8007004);
    LR = return_address;
}

/*
 * anticheat_modCardsSet_8007004(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next anticheat_modCardsSet_8007004(void) {
    anticheat_modCardsSet_8007004_typed(R0, R1);
    return DONE;
}

/* ── anticheat_modCardsUnset_800701c ── */
/*
 * anticheat_modCardsUnset_800701c: Writes the inverted decoded byte into a second card-related buffer. It is
 * the counterpart of the Set version, using a different buffer pointer and the same scrambled table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800701C-08007036
 * THUMB, bn6f asm00_1.s:8786). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is anticheat_modCardsUnset_800701c_typed) */
static Next L_anticheat_modCardsUnset_800701c(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 0800701C: push {r1-r7,lr} */
    {
        u32 a = SP - 32;
        SP = a;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        ST32(a + 12, r4);
        ST32(a + 16, r5);
        ST32(a + 20, r6);
        ST32(a + 24, r7);
        ST32(a + 28, lr);
    }
    /* 0800701E: bl encryption_800708c */
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x8007022 | 1u;
        CALL_LEAF(encryption_800708c, 0x8007022);
        SYNC_CHECK(0x8007022, R1, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8007022);
    }
    /* 08007022: ldr r5, off_8007088 // =byte_2000670 */
    r5 = A_byte_2000670;
    /* 08007024: mov r7, r10 */
    r7 = r10;
    /* 08007026: mov r1, #oToolkit_Unk2005038_Ptr */
    r1 = oToolkit_Unk2005038_Ptr;
    /* 08007028: ldr r7, [r7,r1] */
    r7 = LD32(r7 + r1);
    /* 0800702A: ldrb r1, [r5,r0] */
    r1 = LD8(r5 + r0);
    /* 0800702C: mov r2, #0x8d */
    r2 = 0x8D;
    /* 0800702E: eor r1, r2 */
    r1 = r1 ^ r2;
    /* 08007030: mvn r1, r1 */
    r1 = ~r1;
    /* 08007032: strb r1, [r7,r0] */
    ST8(r7 + r0, r1);
    /* 08007034: pop {r1-r7,pc} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r4 = LD32(a + 12);
        r5 = LD32(a + 16);
        r6 = LD32(a + 20);
        r7 = LD32(a + 24);
        u32 t = LD32(a + 28);
        SP = a + 32;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void anticheat_modCardsUnset_800701c_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_anticheat_modCardsUnset_800701c);
    LR = return_address;
}

/*
 * anticheat_modCardsUnset_800701c(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next anticheat_modCardsUnset_800701c(void) {
    anticheat_modCardsUnset_800701c_typed(R0, R1);
    return DONE;
}

/* ── anticheat_modCardsInit_8007036 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_anticheat_modCardsInit_8007036(void) {
    return advance_rng_GetRNG().result;
}

#define MOD_CARDS_TABLE_SIZE     0x100
#define MOD_CARDS_FORBIDDEN_BYTE 0x8D

/* Fill the mod card anticheat table with random nonzero bytes, from the last
 * entry down to the first, and keep a bitwise-complemented shadow copy so the
 * two can be cross-checked later. */
void init_mod_cards_anticheat(void) {
    u8 *table = byte_2000670;
    u8 *shadow_table = eToolkit.Unk2005038_Ptr;

    for (s32 i = MOD_CARDS_TABLE_SIZE - 1; i >= 0; i--) {
        u8 entry;

        /* Reroll the one random byte that would make the entry zero. */
        do {
            entry = call_GetRNG_anticheat_modCardsInit_8007036() ^ MOD_CARDS_FORBIDDEN_BYTE;
        } while (entry == 0);

        table[i] = entry;
        shadow_table[i] = ~entry;
    }
}

/* anticheat_modCardsInit_8007036() */
Next anticheat_modCardsInit_8007036(void) {
    /* the original preserves r1-r3 across its GetRNG calls */
    u32 r1 = R1, r2 = R2, r3 = R3;
    init_mod_cards_anticheat();
    R1 = r1;
    R2 = r2;
    R3 = r3;
    RETURN_TO_CALLER();
}

/* ── anticheat_modCardsTest_8007068 ── */
/*
 * anticheat_modCardsTest_8007068: Checks one stored mod-card byte against an expected value. It returns 0 when
 * they match and 1 when they differ, which points to a tamper check.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08007068-0800708C
 * THUMB, bn6f asm00_1.s:8840). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is anticheat_modCardsTest_8007068_typed) */
static Next L_anticheat_modCardsTest_8007068(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08007068: push {r1-r7,lr} */
    {
        u32 a = SP - 32;
        SP = a;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        ST32(a + 12, r4);
        ST32(a + 16, r5);
        ST32(a + 20, r6);
        ST32(a + 24, r7);
        ST32(a + 28, lr);
    }
    /* 0800706A: bl encryption_800708c */
    {
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x800706E | 1u;
        CALL_LEAF(encryption_800708c, 0x800706E);
        SYNC_CHECK(0x800706E, R1, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800706E);
    }
    /* 0800706E: ldr r5, off_8007088 // =byte_2000670 */
    r5 = A_byte_2000670;
    /* 08007070: mov r7, r10 */
    r7 = r10;
    /* 08007072: mov r1, #oToolkit_Unk2005038_Ptr */
    r1 = oToolkit_Unk2005038_Ptr;
    /* 08007074: ldr r7, [r7,r1] */
    r7 = LD32(r7 + r1);
    /* 08007076: ldrb r1, [r5,r0] */
    r1 = LD8(r5 + r0);
    /* 08007078: mov r2, #0x8d */
    r2 = 0x8D;
    /* 0800707A: eor r1, r2 */
    r1 = r1 ^ r2;
    /* 0800707C: ldrb r2, [r7,r0] */
    r2 = LD8(r7 + r0);
    /* 0800707E: cmp r1, r2 */
    if (r1 == r2) {
        goto L_08007084;
    }
    /* 08007080: beq locret_8007084 */
    /* 08007082: mov r0, #1 */
    r0 = 1;
L_08007084:;
    /* 08007084: pop {r1-r7,pc} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r4 = LD32(a + 12);
        r5 = LD32(a + 16);
        r6 = LD32(a + 20);
        r7 = LD32(a + 24);
        u32 t = LD32(a + 28);
        SP = a + 32;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void anticheat_modCardsTest_8007068_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_anticheat_modCardsTest_8007068);
    LR = return_address;
}

/*
 * anticheat_modCardsTest_8007068(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next anticheat_modCardsTest_8007068(void) {
    anticheat_modCardsTest_8007068_typed(R0, R1);
    return DONE;
}

/* ── encryption_800708c ── */
/*
 * encryption_800708c: Looks up a 16-bit key in a fixed table of four key and value pairs. It returns the
 * matching value plus a given offset, and it loops forever if the key is missing.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800708C-080070BC
 * THUMB, bn6f asm00_1.s:8864). Contract: inputs r0 r1 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is encryption_800708c_typed) */
static Next L_encryption_800708c(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0800708C: push {r1-r7,lr} */
    {
        u32 a = SP - 32;
        SP = a;
        ST32(a, r1);
        ST32(a + 4, r2);
        ST32(a + 8, r3);
        ST32(a + 12, r4);
        ST32(a + 16, r5);
        ST32(a + 20, r6);
        ST32(a + 24, r7);
        ST32(a + 28, lr);
    }
    /* 0800708E: ldr r7, off_80070A8 // =word_80070AC */
    r7 = A_word_80070AC;
    /* 08007090: mov r4, #0 */
    r4 = 0;
L_08007092:;
    /* 08007092: ldrh r3, [r7] */
    r3 = LD16(r7);
    /* 08007094: cmp r3, r0 */
    if (r3 == r0) {
        goto L_080070A2;
    }
    /* 08007096: beq loc_80070A2 */
    /* 08007098: add r7, #4 */
    r7 = r7 + 4;
    /* 0800709A: add r4, #1 */
    r4 = r4 + 1;
    /* 0800709C: cmp r4, #4 */
    if ((s32)r4 < (s32)4) {
        goto L_08007092;
    }
    /* 0800709E: blt loc_8007092 */
L_080070A0:;
    /* 080070A0: b loc_80070A0 */
    goto L_080070A0;
L_080070A2:;
    /* 080070A2: ldrh r3, [r7,#2] */
    r3 = LD16(r7 + 2);
    /* 080070A4: add r0, r3, r1 */
    r0 = r3 + r1;
    /* 080070A6: pop {r1-r7,pc} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r4 = LD32(a + 12);
        r5 = LD32(a + 16);
        r6 = LD32(a + 20);
        r7 = LD32(a + 24);
        u32 t = LD32(a + 28);
        SP = a + 32;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 encryption_800708c_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_encryption_800708c);
    LR = return_address;
    return R0;
}

/*
 * encryption_800708c(r0 = a0, r1 = a1) -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next encryption_800708c(void) {
    R0 = encryption_800708c_typed(R0, R1);
    return DONE;
}

/* ── encryption_80070bc ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* encryption_80070bc: 080070BC-080070E6 THUMB, bn6f asm00_1.s:8892 */

#define ENCRYPT_FLAG_BASE 0x2020 /* first event flag of the scrambled range */
#define ENCRYPT_COUNT     0x200  /* number of flags, and of bytes, to process */
#define ENCRYPT_KEY       0xFE   /* XOR key applied to each source byte */

/* For each flag in the range that is set, copy the matching byte from
 * byte_2001600 into the toolkit's output buffer, XORed with the key. */
void encrypt_flagged_bytes(void) {
    for (u32 i = 0; i < ENCRYPT_COUNT; i++) {
        u32 flag = ENCRYPT_FLAG_BASE + i;

        /* TestEventFlag: Z is set when the flag is clear, so skip those. */
        if (call_TestEventFlag(flag)) {
            continue;
        }

        u8 *buffer = eToolkit.Unk2004e24_Ptr;
        u8 plain = byte_2001600[i];
        buffer[i] = plain ^ ENCRYPT_KEY;
    }
}

/* The TestEventFlag wrapper overwrites r1 and r3, but the original's
 * push/pop leaves them as they were on entry, so restore them here. */
Next encryption_80070bc(void) {
    u32 saved_r1 = R1;
    u32 saved_r3 = R3;
    encrypt_flagged_bytes();
    R1 = saved_r1;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── encryption_80070e6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_encryption_testPack_8006e84(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return result.flag_result == 0;
}

enum {
    PACK_COPY_XOR_KEY = 0xFE /* the stored copy of each pack byte is obfuscated with this */
};

/* Check one pack data entry: the flag value is 0 when it passes and 1 when the live byte differs
 * from the de-obfuscated stored copy. An entry for which the pack byte test reports Z passes
 * without the comparison. A passing result carries the index, a failing one carries 1. */
Encryption80070eResult encryption_80070e6_compare(u32 index) {
    Encryption80070eResult passed = {index, 0};

    if (call_encryption_testPack_8006e84(index)) {
        return passed;
    }

    u8 *live_pack = eToolkit.Unk2004e24_Ptr;
    u8 expected = byte_2001600[index] ^ PACK_COPY_XOR_KEY;
    u8 actual = live_pack[index];

    if (expected == actual) {
        return passed;
    }

    Encryption80070eResult failed = {1, 1};
    return failed;
}

Next encryption_80070e6(void) {
    Encryption80070eResult result = encryption_80070e6_compare(R0);
    SET_FLAGS_NZ(result.flags);
    RETURN_TO_CALLER();
}

/* ── encryption_800710a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_encryption_800710a(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

Encryption80070eResult encryption_80070e6_compare(u32 index);
/* generated wrapper: encryption_80070e6 calls its typed function encryption_80070e6_compare directly (C values, no guest registers) */
static inline bool call_encryption_80070e6_encryption_800710a(u32 index) {
    Encryption80070eResult result = encryption_80070e6_compare(index);
    return result.flags == 0;
}

PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_encryption_testPack_8006e84_encryption_800710a(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return result.flag_result == 0;
}

enum {
    ENCRYPTION_FLAG_COUNT = 0x200,
    ENCRYPTION_FLAGS_FIRST = 0x2020,
    ENCRYPTION_FLAGS_SECOND = 0x2220,
    ENCRYPTION_FLAGS_PACK = 0x1E20
};

/* For every set event flag in the block, run encryption_80070e6 on its index.
 * True as soon as one of those checks reports a non-zero result. */
static bool any_flagged_entry_fails(u32 firstFlag) {
    s32 i;

    for (i = 0; i < ENCRYPTION_FLAG_COUNT; i++) {
        if (!call_TestEventFlag_encryption_800710a(firstFlag + i) && !call_encryption_80070e6_encryption_800710a(i)) {
            return true;
        }
    }
    return false;
}

/* Same scan for the pack flags, checked with encryption_testPack_8006e84. */
static bool any_flagged_pack_entry_fails(u32 firstFlag) {
    s32 i;

    for (i = 0; i < ENCRYPTION_FLAG_COUNT; i++) {
        if (!call_TestEventFlag_encryption_800710a(firstFlag + i) &&
            !call_encryption_testPack_8006e84_encryption_800710a(i)) {
            return true;
        }
    }
    return false;
}

/* Run all three scans in order, stopping at the first failure.
 * Returns 1 if any check failed, else 0. */
u32 check_encryption_entries(void) {
    if (any_flagged_entry_fails(ENCRYPTION_FLAGS_FIRST)) {
        return 1;
    }
    if (any_flagged_entry_fails(ENCRYPTION_FLAGS_SECOND)) {
        return 1;
    }
    if (any_flagged_pack_entry_fails(ENCRYPTION_FLAGS_PACK)) {
        return 1;
    }
    return 0;
}

/* encryption_800710a() -> nz (NE if a check failed); r1-r7 keep their entry values */
Next encryption_800710a(void) {
    u32 entryR1 = R1, entryR2 = R2, entryR3 = R3, entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    u32 failed = check_encryption_entries();
    R1 = entryR1, R2 = entryR2, R3 = entryR3, R4 = entryR4, R5 = entryR5, R6 = entryR6, R7 = entryR7;
    SET_FLAGS_NZ(failed);
    RETURN_TO_CALLER();
}

/* ── testFlags20093A4_800718C ── */
/*
 * testFlags20093A4_800718C: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800718C-08007194
 * THUMB, bn6f asm00_1.s:9018). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800718C_typed) */
static Next L_testFlags20093A4_800718C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r1 = R1, lr = LR;
    /* 0800718C: ldr r1, off_80071BC // =flags32_20093A4 */
    r1 = A_flags32_20093A4;
    /* 0800718E: ldr r1, [r1] */
    r1 = LD32(r1);
    /* 08007190: tst r0, r1 */
    /* 08007192: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_800718C_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_testFlags20093A4_800718C);
    LR = return_address;
}

/*
 * testFlags20093A4_800718C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next testFlags20093A4_800718C(void) {
    sub_800718C_typed(R0);
    return DONE;
}

/* ── get_flags32_20093A4 ── */
/*
 * get_flags32_20093A4: Returns the 32-bit word stored at the flags32_20093A4 location in RAM. It is a plain
 * getter with no arguments.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08007194-0800719A
 * THUMB, bn6f asm00_1.s:9028). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is get_flags32_20093A4_typed) */
static Next L_get_flags32_20093A4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08007194: ldr r0, off_80071C0 // =flags32_20093A4 */
    r0 = A_flags32_20093A4;
    /* 08007196: ldr r0, [r0] */
    r0 = LD32(r0);
    /* 08007198: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void get_flags32_20093A4_typed(void) {
    u32 return_address = LR;
    run(L_get_flags32_20093A4);
    LR = return_address;
}

/*
 * get_flags32_20093A4() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next get_flags32_20093A4(void) {
    get_flags32_20093A4_typed();
    return DONE;
}

/* ── set_flags32_20093A4 ── */
/* Set the given bits in the global flags32 word.
 * The original's ORR also updates N/Z, but callers don't use them. */
void set_flags32_bits(u32 bits) {
    /* The header declares no global for this flags word */
    u32 flags = flags32_20093A4;
    flags32_20093A4 = flags | bits;
}

/* set_flags32_20093A4(r0 = flags) -> void */
Next set_flags32_20093A4(void) {
    set_flags32_bits(R0);
    RETURN_TO_CALLER();
}

/* ── clear_flags32_20093A4 ── */
/* Clear the bits set in mask from the global flags32 word. */
void clear_flags32(u32 mask) {
    u32 flags = flags32_20093A4;
    flags32_20093A4 = flags & ~mask;
}

/* clear_flags32_20093A4(r0 = mask) -> void */
Next clear_flags32_20093A4(void) {
    clear_flags32(R0);
    RETURN_TO_CALLER();
}

/* ── assign_flags32_20093A4 ── */
/*
 * assign_flags32_20093A4: Stores the value it is given into the global 32-bit flags word at flags32_20093A4.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080071AE-080071B4
 * THUMB, bn6f asm00_1.s:9062). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is assign_flags32_20093A4_typed) */
static Next L_assign_flags32_20093A4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080071AE: ldr r1, off_80071CC // =flags32_20093A4 */
    r1 = A_flags32_20093A4;
    /* 080071B0: str r0, [r1] */
    ST32(r1, r0);
    /* 080071B2: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void assign_flags32_20093A4_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_assign_flags32_20093A4);
    LR = return_address;
}

/*
 * assign_flags32_20093A4(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next assign_flags32_20093A4(void) {
    assign_flags32_20093A4_typed(R0);
    return DONE;
}

/* ── reset_flags32_20093A4 ── */
/* Clear the 32-bit flag word (all event/state bits off). */
void reset_flags32(void) {
    /* Standalone 32-bit flag word, not in the bn6f header */
    flags32_20093A4 = 0;
}

/* reset_flags32_20093A4: () -> void. Clears the flag word; no registers are returned. */
Next reset_flags32_20093A4(void) {
    reset_flags32();
    RETURN_TO_CALLER();
}
